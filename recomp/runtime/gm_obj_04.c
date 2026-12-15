/* gm_obj_04.c - d_basesNP's stage-object units (linked 0x807E38B0-0x807F0DAF), the profiles built
 * at 0x807E38B0-0x807EF7B0: daCircleRight_c (CIRCLE_RIGHT), daDokanCannon_c (AC_DOKAN_CANNON),
 * daDummyActor_c (DUMMY_ACTOR), daDummyDoor_c (DUMMY_DOOR), daDummyDoorChild_c (DUMMY_DOOR_CHILD),
 * daDummyDoorParent_c (DUMMY_DOOR_PARENT), daElasticKinoko_c (ELASTIC_KINOKO),
 * daElasticKinokoParent_c (ELASTIC_KINOKO_PARENT), daFallFire_c (FALL_FIRE), daFireBlitz_c
 * (FIRE_BLITZ), daFireBall_Bros_c (BROS_FIREBALL), daFireBall_Pakkun_c (PAKKUN_FIREBALL),
 * daFlagObj_c (AC_FLAGON, AC_4SWICHAND, AC_4SWICHOR, AC_RANDSWICH, AC_CHNGESWICH, AC_IFSWICH,
 * AC_RNSWICH), daFloorDokanEight_c (AC_FLOOR_DOKAN_EIGHT), daFloorGyration_c (AC_FLOOR_GYRATION),
 * daFloorHoleDokan_c (AC_FLOOR_HOLE_DOKAN): the game's own code (track B, gm.h, docs/DECOMP.md;
 * STOCK.md stage 6; HANDOFF_obj-04.md). Functions that were in gm_bs_bases.c (the module's
 * transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daCircleRight_c, daDummyActor_c, daDummyDoor_c, daDummyDoorChild_c,
 * daDummyDoorParent_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's
 * headers; dEn_c's from its d_enemy.hpp); the rest by use (a name whose comment starts "probably"
 * is a reading of its calls and fields, not of every branch; "not read further" lists what a
 * function calls and reads). Not here: the StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define CR_SIZE             1056        /* daCircleRight_c */
#define DC_SIZE             1624        /* daDokanCannon_c */
#define DA_SIZE             920         /* daDummyActor_c */
#define DD_SIZE             1016        /* daDummyDoor_c */
#define DDC_SIZE            920         /* daDummyDoorChild_c */
#define DDP_SIZE            920         /* daDummyDoorParent_c */
#define EK_SIZE             1336        /* daElasticKinoko_c */
#define EKP_SIZE            992         /* daElasticKinokoParent_c */
#define FF_SIZE             1448        /* daFallFire_c */
#define FBZ_SIZE            1344        /* daFireBlitz_c */
#define BF_SIZE             1368        /* daFireBall_Bros_c */
#define PF_SIZE             1376        /* daFireBall_Pakkun_c */
#define FL_SIZE             1016        /* daFlagObj_c */
#define FDE_SIZE            14168       /* daFloorDokanEight_c */
#define FG_SIZE             1272        /* daFloorGyration_c */
#define FHD_SIZE            2776        /* daFloorHoleDokan_c */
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
#define AC_ANGLE_X          256         /* dBaseActor_c: mAng3_c mAngle (s16 x, y + 2, z + 4) (NSMBW-Decomp's member order) */
#define AC_ANGLE_Y          258         /* dBaseActor_c: mAngle.y (NSMBW-Decomp's member order) */
#define AC_ANGLE_Z          260         /* dBaseActor_c: mAngle.z (NSMBW-Decomp's member order) */
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_MAX_FALL_SPEED   280         /* dBaseActor_c: float mMaxFallSpeed (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define BF_BSS_8370         0x80998370u /* (daFireBall_Bros_c's bss, by use) */
#define BF_BSS_8374         0x80998374u /* (daFireBall_Bros_c's bss, by use) */
#define BF_DATA_9A2C        0x80959A2Cu /* (daFireBall_Bros_c's data, by use) */
#define BF_DATA_9BD8        0x80959BD8u /* (daFireBall_Bros_c's data, by use) */
#define BF_PROFILE          0x80959A20u /* the profile BROS_FIREBALL (its build first) and the unit's data after it */
#define BF_RO_6B68          0x80936B68u /* (daFireBall_Bros_c's rodata, by use) */
#define BF_RO_6B6C          0x80936B6Cu /* (daFireBall_Bros_c's rodata, by use) */
#define BF_VTABLE           0x80959A40u /* daFireBall_Bros_c's vtable */
#define CD_P                0x80429E98u /* dCd_c::m_instance */
#define CR_VTABLE           0x80958784u /* daCircleRight_c's vtable */
#define DAPYMNG_C_MNUM      0x80429CA0u /* daPyMng_c::mNum */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DA_VTABLE           0x80958A94u /* daDummyActor_c's vtable */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DCIRCLELIGHTMASK_C___VT 0x80317860u /* dCircleLightMask_c::__vt */
#define DC_BSS_7EB0         0x80997EB0u /* (daDokanCannon_c's bss, by use) */
#define DC_DATA_8884        0x80958884u /* (daDokanCannon_c's data, by use) */
#define DC_DATA_88DC        0x809588DCu /* (daDokanCannon_c's data, by use) */
#define DC_DATA_88EC        0x809588ECu /* (daDokanCannon_c's data, by use) */
#define DC_DATA_8A54        0x80958A54u /* (daDokanCannon_c's data, by use) */
#define DC_MEMBER_VT_89E0   0x809589E0u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define DC_PROFILE          0x80958878u /* the profile AC_DOKAN_CANNON (its build first) and the unit's data after it */
#define DC_RO_6928          0x80936928u /* (daDokanCannon_c's rodata, by use) */
#define DC_SID_MOVE         0x80997EC0u /* daDokanCannon_c StateID_Move (sFStateID_c, its static init) */
#define DC_VTABLE           0x80958900u /* daDokanCannon_c's vtable */
#define DDC_VTABLE          0x80958CA4u /* daDummyDoorChild_c's vtable */
#define DDP_VTABLE          0x80958D84u /* daDummyDoorParent_c's vtable */
#define DD_DATA_8BB0        0x80958BB0u /* (daDummyDoor_c's data, by use) */
#define DD_PROFILE          0x80958B68u /* the profile DUMMY_DOOR (its build first) and the unit's data after it */
#define DD_RO_69E0          0x809369E0u /* (daDummyDoor_c's rodata, by use) */
#define DD_VTABLE           0x80958BC0u /* daDummyDoor_c's vtable */
#define D_800DB6F0          0x800DB6F0u /* (by use) */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_8016A2F0          0x8016A2F0u /* (by use) */
#define D_8016A340          0x8016A340u /* (by use) */
#define D_80306A20          0x80306A20u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80353A64          0x80353A64u /* (by use) */
#define D_80353F0C          0x80353F0Cu /* (by use) */
#define D_80355CD0          0x80355CD0u /* (by use) */
#define D_80355D0C          0x80355D0Cu /* (by use) */
#define D_80429D18          0x80429D18u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_807BE190          0x807BE190u /* (by use) */
#define D_807E4C40          0x807E4C40u /* (by use) */
#define D_807E99D0          0x807E99D0u /* (by use) */
#define D_807EA830          0x807EA830u /* (by use) */
#define D_807EEB10          0x807EEB10u /* (by use) */
#define D_807EF630          0x807EF630u /* (by use) */
#define D_807F0C30          0x807F0C30u /* (by use) */
#define EKP_BSS_8130        0x80998130u /* (daElasticKinokoParent_c's bss, by use) */
#define EKP_DATA_93E0       0x809593E0u /* (daElasticKinokoParent_c's data, by use) */
#define EKP_PROFILE         0x80959258u /* the profile ELASTIC_KINOKO_PARENT (its build first) and the unit's data after it */
#define EKP_SID_MOVE        0x80998140u /* daElasticKinokoParent_c StateID_Move (sFStateID_c, its static init) */
#define EKP_SID_WAIT        0x80998180u /* daElasticKinokoParent_c StateID_Wait (sFStateID_c, its static init) */
#define EKP_VTABLE          0x80959268u /* daElasticKinokoParent_c's vtable */
#define EK_BSS_7EF0         0x80997EF0u /* (daElasticKinoko_c's bss, by use) */
#define EK_DATA_8E64        0x80958E64u /* (daElasticKinoko_c's data, by use) */
#define EK_DATA_9220        0x80959220u /* (daElasticKinoko_c's data, by use) */
#define EK_PROFILE          0x80958E58u /* the profile ELASTIC_KINOKO (its build first) and the unit's data after it */
#define EK_RO_6A20          0x80936A20u /* (daElasticKinoko_c's rodata, by use) */
#define EK_SID_MOVEUNDER    0x80997F80u /* daElasticKinoko_c StateID_MoveUnder (sFStateID_c, its static init) */
#define EK_SID_MOVEUPPER    0x80997F00u /* daElasticKinoko_c StateID_MoveUpper (sFStateID_c, its static init) */
#define EK_SID_PARENTMOVEUNDER 0x809980C0u /* daElasticKinoko_c StateID_ParentMoveUnder (sFStateID_c, its static init) */
#define EK_SID_PARENTMOVEUPPER 0x80998040u /* daElasticKinoko_c StateID_ParentMoveUpper (sFStateID_c, its static init) */
#define EK_SID_PARENTWAITUNDER 0x80998100u /* daElasticKinoko_c StateID_ParentWaitUnder (sFStateID_c, its static init) */
#define EK_SID_PARENTWAITUPPER 0x80998080u /* daElasticKinoko_c StateID_ParentWaitUpper (sFStateID_c, its static init) */
#define EK_SID_WAITUNDER    0x80997FC0u /* daElasticKinoko_c StateID_WaitUnder (sFStateID_c, its static init) */
#define EK_SID_WAITUPPER    0x80997F40u /* daElasticKinoko_c StateID_WaitUpper (sFStateID_c, its static init) */
#define EK_VTABLE           0x80958E88u /* daElasticKinoko_c's vtable */
#define FBZ_BSS_8270        0x80998270u /* (daFireBlitz_c's bss, by use) */
#define FBZ_DATA_97BC       0x809597BCu /* (daFireBlitz_c's data, by use) */
#define FBZ_DATA_97D0       0x809597D0u /* (daFireBlitz_c's data, by use) */
#define FBZ_DATA_99E8       0x809599E8u /* (daFireBlitz_c's data, by use) */
#define FBZ_PROFILE         0x809597B0u /* the profile FIRE_BLITZ (its build first) and the unit's data after it */
#define FBZ_RO_6B08         0x80936B08u /* (daFireBlitz_c's rodata, by use) */
#define FBZ_RO_6B60         0x80936B60u /* (daFireBlitz_c's rodata, by use) */
#define FBZ_SID_EATIN       0x80998300u /* daFireBlitz_c StateID_EatIn (sFStateID_c, its static init) */
#define FBZ_SID_EATNOW      0x80998340u /* daFireBlitz_c StateID_EatNow (sFStateID_c, its static init) */
#define FBZ_SID_MOVE        0x80998280u /* daFireBlitz_c StateID_Move (sFStateID_c, its static init) */
#define FBZ_VTABLE          0x809597E8u /* daFireBlitz_c's vtable */
#define FDE_BSS_8640        0x80998640u /* (daFloorDokanEight_c's bss, by use) */
#define FDE_DATA_A1D8       0x8095A1D8u /* (daFloorDokanEight_c's data, by use) */
#define FDE_DATA_A2F8       0x8095A2F8u /* (daFloorDokanEight_c's data, by use) */
#define FDE_DATA_A490       0x8095A490u /* (daFloorDokanEight_c's data, by use) */
#define FDE_PROFILE         0x8095A1C8u /* the profile AC_FLOOR_DOKAN_EIGHT (its build first) and the unit's data after it */
#define FDE_RO_6CB0         0x80936CB0u /* (daFloorDokanEight_c's rodata, by use) */
#define FDE_SID_MOVE        0x80998650u /* daFloorDokanEight_c StateID_Move (sFStateID_c, its static init) */
#define FDE_VTABLE          0x8095A368u /* daFloorDokanEight_c's vtable */
#define FF_BSS_81B0         0x809981B0u /* (daFallFire_c's bss, by use) */
#define FF_DATA_94C0        0x809594C0u /* (daFallFire_c's data, by use) */
#define FF_DATA_94D0        0x809594D0u /* (daFallFire_c's data, by use) */
#define FF_DATA_9578        0x80959578u /* (daFallFire_c's data, by use) */
#define FF_DATA_95C8        0x809595C8u /* (daFallFire_c's data, by use) */
#define FF_DATA_9778        0x80959778u /* (daFallFire_c's data, by use) */
#define FF_PROFILE          0x80959418u /* the profile FALL_FIRE (its build first) and the unit's data after it */
#define FF_RO_6A98          0x80936A98u /* (daFallFire_c's rodata, by use) */
#define FF_SID_HIT          0x80998240u /* daFallFire_c StateID_Hit (sFStateID_c, its static init) */
#define FF_SID_MOVE         0x80998200u /* daFallFire_c StateID_Move (sFStateID_c, its static init) */
#define FF_SID_WAIT         0x809981C0u /* daFallFire_c StateID_Wait (sFStateID_c, its static init) */
#define FF_VTABLE           0x809595D8u /* daFallFire_c's vtable */
#define FG_BSS_8680         0x80998680u /* (daFloorGyration_c's bss, by use) */
#define FG_DATA_A780        0x8095A780u /* (daFloorGyration_c's data, by use) */
#define FG_PROFILE          0x8095A4C8u /* the profile AC_FLOOR_GYRATION (its build first) and the unit's data after it */
#define FG_RO_6D48          0x80936D48u /* (daFloorGyration_c's rodata, by use) */
#define FG_SID_MOVE         0x80998690u /* daFloorGyration_c StateID_Move (sFStateID_c, its static init) */
#define FG_VTABLE           0x8095A658u /* daFloorGyration_c's vtable */
#define FHD_BSS_86C0        0x809986C0u /* (daFloorHoleDokan_c's bss, by use) */
#define FHD_DATA_A7C4       0x8095A7C4u /* (daFloorHoleDokan_c's data, by use) */
#define FHD_DATA_A9D8       0x8095A9D8u /* (daFloorHoleDokan_c's data, by use) */
#define FHD_PROFILE         0x8095A7B8u /* the profile AC_FLOOR_HOLE_DOKAN (its build first) and the unit's data after it */
#define FHD_RO_6DA8         0x80936DA8u /* (daFloorHoleDokan_c's rodata, by use) */
#define FHD_SID_MOVE        0x809986D0u /* daFloorHoleDokan_c StateID_Move (sFStateID_c, its static init) */
#define FHD_VTABLE          0x8095A8B0u /* daFloorHoleDokan_c's vtable */
#define FL_BSS_8480         0x80998480u /* (daFlagObj_c's bss, by use) */
#define FL_DATA_A194        0x8095A194u /* (daFlagObj_c's data, by use) */
#define FL_PROFILE          0x80959E68u /* the profile AC_FLAGON (its build first) and the unit's data after it */
#define FL_RO_6CA0          0x80936CA0u /* (daFlagObj_c's rodata, by use) */
#define FL_VTABLE           0x80959EC0u /* daFlagObj_c's vtable */
#define FN_FDE_ECC60        0x807ECC60u /* fde_ecc60 (a function pointer) */
#define FN_FDE_ECCA0        0x807ECCA0u /* fde_ecca0 (a function pointer) */
#define F_0                 0x80936918u /* 0f */
#define F_0_00390625        0x80936D3Cu /* 0.00390625f */
#define F_0_00390625_6E2C   0x80936E2Cu /* 0.00390625f */
#define F_0_6A5C            0x80936A5Cu /* 0f */
#define F_0_6A90            0x80936A90u /* 0f */
#define F_0_6A98            0x80936A98u /* 0f */
#define F_0_6B08            0x80936B08u /* 0f */
#define F_0_6B68            0x80936B68u /* 0f */
#define F_0_6C00            0x80936C00u /* 0f */
#define F_0_6CF4            0x80936CF4u /* 0f */
#define F_0_6D8C            0x80936D8Cu /* 0f */
#define F_0_6DE8            0x80936DE8u /* 0f */
#define F_1                 0x80936954u /* 1f */
#define F_120               0x8093691Cu /* 120f */
#define F_120_6B58          0x80936B58u /* 120f */
#define F_120_6BF8          0x80936BF8u /* 120f */
#define F_120_6C74          0x80936C74u /* 120f */
#define F_1964              0x80936C5Cu /* 1964f */
#define F_1_6A30            0x80936A30u /* 1f */
#define F_1_6A94            0x80936A94u /* 1f */
#define F_1_6AE4            0x80936AE4u /* 1f */
#define F_2                 0x80936920u /* 2f */
#define F_200               0x80936C70u /* 200f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_32                0x80936A40u /* 32f */
#define F_4                 0x80936964u /* 4f */
#define F_400               0x80936CF0u /* 400f */
#define F_400_6DE4          0x80936DE4u /* 400f */
#define F_6                 0x80936C60u /* 6f */
#define F_8                 0x80936A44u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_M0_4375           0x8042B72Cu /* -0.4375f */
#define F_M4                0x8042B728u /* -4f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define PF_BSS_83B8         0x809983B8u /* (daFireBall_Pakkun_c's bss, by use) */
#define PF_DATA_9C4C        0x80959C4Cu /* (daFireBall_Pakkun_c's data, by use) */
#define PF_DATA_9DFC        0x80959DFCu /* (daFireBall_Pakkun_c's data, by use) */
#define PF_PROFILE          0x80959C40u /* the profile PAKKUN_FIREBALL (its build first) and the unit's data after it */
#define PF_RO_6C00          0x80936C00u /* (daFireBall_Pakkun_c's rodata, by use) */
#define PF_RO_6C34          0x80936C34u /* (daFireBall_Pakkun_c's rodata, by use) */
#define PF_RO_6C68          0x80936C68u /* (daFireBall_Pakkun_c's rodata, by use) */
#define PF_VTABLE           0x80959C60u /* daFireBall_Pakkun_c's vtable */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */

/* 0x807E38B0: the profile's build (CIRCLE_RIGHT): new daCircleRight_c, its constructor inlined (the vtable 0x80958784) */
static void cr_build(GM_CTX) {
    I2_FN(0x807E38B0u);
    R(3) = 1056;
    BL(0x807E38C8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E38D8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 1000;
        R(4) = CR_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807E38ECu, hle_fn_8016A740);
        R(3) = 0x80930000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(31) + 1028, R(4));
        LFS(0, F_0);
        R(0) = 0;
        STFS(R(31) + 1044, 0);
        gm_set_u32(R(31) + 1048, R(0));
        gm_set_u32(R(31) + 1052, R(0));
    }
    R(3) = R(31);
}

/* 0x807E3930: not read further (by use): no calls; fields + 96, + 172, + 176, + 180, + 1028 */
static void cr_e3930(GM_CTX) {
    I2_FN(0x807E3930u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 240);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E3954u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(3, R(31) + AC_POS_X);
    R(3) = R(31) + 1028;
    LFS(2, R(31) + AC_POS_Y);
    LFS(0, R(31) + AC_POS_Z);
    STFS(R(31) + 1032, 3);
    STFS(R(31) + 1036, 2);
    STFS(R(31) + 1040, 0);
    STFS(R(31) + 1044, 1);
    R(12) = gm_u32(R(31) + 1028);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E3984u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807E39A0: not read further (by use): no calls */
static void cr_e39a0(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_120);
}

/* 0x807E39B0: daCircleRight_c::create (vtable 0x80958784 + 0x8) */
static void cr_create(GM_CTX) {
    I2_FN(0x807E39B0u);
    NV_R(30, R(3));
    BL(0x807E39D4u, fn_80061820);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 240);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E39F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80930000u);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    LFS(0, F_2);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 240);
    FS(31, F(0) * F(1));
    ctx->ctr = R(12);
    { ctx->lr = 0x807E3A18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + 26912);
    R(3) = 0x80930000u;
    LFS(0, F_0);
    R(3) = R(30) + 1028;
    FS(1, F(2) * F(1));
    STFS(R(30) + 800, 0);
    R(4) = R(30) + 1000;
    R(5) = 2;
    STFS(R(30) + 804, 0);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 31);
    R(12) = gm_u32(R(30) + 1028);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E3A54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x807E3A5Cu, fn_80061950);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80355CD0;
        ctx->ctr = R(12);
        { ctx->lr = 0x807E3A80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(30);
        BL(0x807E3A8Cu, hle_fn_2_76180);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80355D0C;
        ctx->ctr = R(12);
        { ctx->lr = 0x807E3AA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x807E3AD0: daCircleRight_c::execute (vtable 0x80958784 + 0x20) */
static void cr_execute(GM_CTX) {
    I2_FN(0x807E3AD0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 976);
    if (CMPS(R(0), 0) != 0) {
        BL(0x807E3AF4u, fn_800618F0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            R(4) = 1;
            BL(0x807E3B08u, hle_Delete__13dStageActor_cFUc);
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E3B24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807E3B2Cu, hle_fn_2_76180);
    R(3) = 1;
}

/* 0x807E3B50: not read further (by use): no calls */
static void cr_e3b50(GM_CTX) {
    { uint32_t ea_ = R(3) + 1028; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807E3B60: the profile's build (AC_DOKAN_CANNON): new daDokanCannon_c, its constructor inlined (the vtable 0x80958900) */
static void dc_build(GM_CTX) {
    I2_FN(0x807E3B60u);
    R(3) = 1624;
    BL(0x807E3B78u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E3B88u, __ct__13dActorState_cFv_80066FC0);
        R(3) = DC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(4) = DC_MEMBER_VT_89E0;
        gm_set_u32(R(31) + 976, R(4));
        R(3) = R(31) + 984;
        gm_set_u32(R(31) + 980, R(31));
        BL(0x807E3BACu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1012, R(0));
        R(3) = R(31) + 1016;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x807E3BD4u, __construct_array_802DC9A0);
        R(3) = R(31) + 1236;
        BL(0x807E3BDCu, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x807E3C00: a member (vtable 0x809589E0)'s destructor (this, flags; vtable 0x809589E0) (by use) */
static void dc_mvt89E0_dtor(GM_CTX) {
    I2_FN(0x807E3C00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807E3C28u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807E3C40: daDokanCannon_c::create (vtable 0x80958900 + 0x8) */
static void dc_create(GM_CTX) {
    I2_FN(0x807E3C40u);
    gptr sp = gm_frame_sp;
    R(9) = 0x43300000u;
    R(10) = DC_RO_6928;
    R(0) = 0;
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + FB_PARAM);
    LFS(0, R(3) + AC_POS_X);
    R(8) = R(6) & 0xFu;
    R(4) = rotl32(R(6), 29) & 0x1Eu;
    R(4) = R(4) + R(8);
    LFS(3, R(3) + AC_POS_Z);
    R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(7) = rotl32(R(6), 28) & 0xFu;
    R(4) = R(10) + 24;
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(4) + R(5));
    R(5) = rotl32(R(6), 1) & 0x1Eu;
    R(4) = R(10) + 40;
    R(6) = rotl32(R(6), 24) & 0xFu;
    FS(1, F(2) + F(1));
    R(4) = (int16_t)ld16(base, (R(4) + R(5)));
    R(5) = R(6) + 1;
    cr_cmp_u(ctx, 0, R(7), 0x1u);
    gm_set_u32(sp + 8, R(9));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(R(3) + 1564, R(8));
    gm_set_u32(R(3) + 1580, R(7));
    gm_set_u32(R(3) + 1568, R(5));
    STFS(R(3) + 1476, 0);
    STFS(R(3) + 1484, 3);
    STFS(R(3) + 1480, 1);
    st16(base, (R(3) + 1500), R(0));
    st16(base, (R(3) + 1502), R(0));
    st16(base, (R(3) + 1504), R(4));
    STFS(R(3) + 1520, 0);
    STFS(R(3) + 1524, 1);
    STFS(R(3) + 1528, 3);
    STFS(R(3) + 1544, 0);
    STFS(R(3) + 1548, 1);
    STFS(R(3) + 1552, 3);
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_1 = 1;
    }
    int skip_2 = 0;
    if (!skip_1) {
        gm_set_u32(sp + 12, R(5));
        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
        LFS(2, R(10) + 44);
        { uint32_t ea_ = (R(10) + 80); FU(6) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        STFS(R(3) + 220, 2);
        FS(1, F(1) - F(6));
        STFS(R(3) + 224, 2);
        STFS(R(3) + 228, 2);
        STFS(R(3) + 1488, 2);
        STFS(R(3) + 1492, 2);
        STFS(R(3) + 1496, 2);
        STFS(R(3) + 1532, 2);
        STFS(R(3) + 1536, 2);
        STFS(R(3) + 1540, 2);
        STFS(R(3) + 1512, 2);
        STFS(R(3) + 1516, 2);
        STFS(R(3) + 1508, 1);
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(sp + 20, R(5));
            LFS(5, R(10) + 48);
            { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
            gm_set_u32(sp + 12, R(5));
            FS(4, F(1) - F(6));
            LFS(3, R(10) + 52);
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            LFS(2, R(10) + 56);
            FS(4, F(5) * F(4));
            FS(1, F(1) - F(6));
            FS(3, F(4) * F(3));
            FS(1, F(5) * F(1));
            FS(3, F(0) - F(3));
            FS(1, F(1) - F(5));
            FS(2, F(3) - F(2));
            FS(0, F(0) - F(1));
            STFS(R(3) + 1520, 2);
            STFS(R(3) + 1544, 0);
            skip_2 = 1;
        }
        if (!skip_2) {
            gm_set_u32(sp + 20, R(5));
            LFS(5, R(10) + 48);
            { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
            gm_set_u32(sp + 12, R(5));
            FS(4, F(1) - F(6));
            LFS(3, R(10) + 52);
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            LFS(2, R(10) + 56);
            FS(4, F(5) * F(4));
            FS(1, F(1) - F(6));
            FS(3, F(4) * F(3));
            FS(1, F(5) * F(1));
            FS(3, F(0) + F(3));
            FS(1, F(5) + F(1));
            FS(2, F(3) + F(2));
            FS(0, F(0) + F(1));
            STFS(R(3) + 1520, 2);
            STFS(R(3) + 1544, 0);
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        R(4) = rotl32(R(5), 1) & 0xFFFFFFFEu;
        LFS(6, R(10) + 52);
        R(0) = R(4) + 1;
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = (R(10) + 80); FU(5) = ld64(base, ea_); }
        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
        { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
        STFS(R(3) + 220, 6);
        FS(1, F(1) - F(5));
        STFS(R(3) + 224, 6);
        FS(1, F(6) * F(1));
        STFS(R(3) + 228, 6);
        STFS(R(3) + 1488, 6);
        STFS(R(3) + 1492, 6);
        STFS(R(3) + 1496, 6);
        STFS(R(3) + 1532, 6);
        STFS(R(3) + 1536, 6);
        STFS(R(3) + 1540, 6);
        STFS(R(3) + 1512, 6);
        STFS(R(3) + 1516, 6);
        gm_set_u32(R(3) + 1568, R(0));
        STFS(R(3) + 1508, 1);
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(sp + 12, R(0));
            LFS(4, R(10) + 56);
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            gm_set_u32(sp + 20, R(0));
            FS(3, F(1) - F(5));
            LFS(2, R(10) + 60);
            { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
            FS(3, F(4) * F(3));
            FS(1, F(1) - F(5));
            FS(3, F(3) * F(6));
            FS(1, F(4) * F(1));
            FS(3, F(0) - F(3));
            FS(1, F(1) - F(4));
            FS(2, F(3) - F(2));
            FS(0, F(0) - F(1));
            STFS(R(3) + 1520, 2);
            STFS(R(3) + 1544, 0);
            skip_2 = 1;
        }
        if (!skip_2) {
            gm_set_u32(sp + 12, R(0));
            LFS(4, R(10) + 56);
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            gm_set_u32(sp + 20, R(0));
            FS(3, F(1) - F(5));
            LFS(2, R(10) + 60);
            { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
            FS(3, F(4) * F(3));
            FS(1, F(1) - F(5));
            FS(3, F(3) * F(6));
            FS(1, F(4) * F(1));
            FS(3, F(0) + F(3));
            FS(1, F(4) + F(1));
            FS(2, F(3) + F(2));
            FS(0, F(0) + F(1));
            STFS(R(3) + 1520, 2);
            STFS(R(3) + 1544, 0);
        }
    }
    R(0) = gm_u32(R(3) + 1580);
    R(4) = 0;
    LFS(0, R(3) + 1488);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(3) + 1592, 0);
    gm_set_u32(R(3) + 1224, R(4));
    gm_set_u32(R(3) + 1228, R(4));
    gm_set_u32(R(3) + 1232, R(4));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1564);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(3) + 1568);
            gm_set_u32(sp + 12, R(0));
            LFS(0, R(10) + 56);
            { uint32_t ea_ = (R(10) + 80); FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            LFS(3, R(10) + 44);
            FS(4, F(1) - F(2));
            STFS(R(3) + 1216, 0);
            LFS(2, R(10) + 48);
            LFS(1, R(10) + 64);
            FS(0, F(3) + F(4));
            FS(0, F(2) * F(0));
            FS(0, F(1) - F(0));
            STFS(R(3) + 1208, 0);
        } else {
            R(0) = gm_u32(R(3) + 1568);
            gm_set_u32(sp + 20, R(0));
            LFS(4, R(10) + 64);
            { uint32_t ea_ = (R(10) + 80); FU(1) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            LFS(2, R(10) + 44);
            FS(3, F(0) - F(1));
            LFS(1, R(10) + 48);
            LFS(0, R(10) + 56);
            STFS(R(3) + 1208, 4);
            FS(2, F(2) + F(3));
            FS(1, F(1) * F(2));
            FS(0, F(0) + F(1));
            STFS(R(3) + 1216, 0);
        }
        LFS(1, R(10) + 48);
        LFS(0, R(10) + 68);
        STFS(R(3) + 1212, 1);
        STFS(R(3) + 1220, 0);
    } else {
        R(0) = gm_u32(R(3) + 1564);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(3) + 1568);
            gm_set_u32(sp + 12, R(0));
            LFS(0, R(10) + 56);
            { uint32_t ea_ = (R(10) + 80); FU(3) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            LFS(2, R(10) + 44);
            FS(3, F(1) - F(3));
            STFS(R(3) + 1216, 0);
            LFS(1, R(10) + 48);
            FS(0, F(2) + F(3));
            FS(0, F(1) * F(0));
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(3) + 1208, 0);
        } else {
            R(0) = gm_u32(R(3) + 1568);
            gm_set_u32(sp + 20, R(0));
            LFS(3, R(10) + 64);
            { uint32_t ea_ = (R(10) + 80); FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            LFS(1, R(10) + 44);
            FS(2, F(0) - F(2));
            LFS(0, R(10) + 48);
            STFS(R(3) + 1208, 3);
            FS(1, F(1) + F(2));
            FS(0, F(0) * F(1));
            STFS(R(3) + 1216, 0);
        }
        LFS(1, R(10) + 72);
        LFS(0, R(10) + 76);
        STFS(R(3) + 1212, 1);
        STFS(R(3) + 1220, 0);
    }
    R(7) = gm_u8(R(3) + 911);
    R(4) = R(31);
    R(5) = R(3) + 1208;
    R(8) = R(3) + 1488;
    R(6) = 3;
    R(3) = R(3) + 1236;
    BL(0x807E4018u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(31) + 1236;
    BL(0x807E4020u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x807E4028u, hle_fn_2_76CF0);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = DC_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x807E4044u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807E4060: daDokanCannon_c::execute (vtable 0x80958900 + 0x20) */
static void dc_execute(GM_CTX) {
    I2_FN(0x807E4060u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807E4088u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1236;
    BL(0x807E4090u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x807E4098u, hle_fn_2_770A0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807E40B0: daDokanCannon_c::draw (vtable 0x80958900 + 0x2C) */
static void dc_draw(GM_CTX) {
    I2_FN(0x807E40B0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 44;
    NV_R(31, DC_RO_6928);
    NV_R(30, R(3));
    LFS(0, R(3) + 1484);
    LFS(1, R(3) + 1480);
    LFS(2, R(3) + 1476);
    STFS(sp + 64, 2);
    STFS(sp + 68, 1);
    STFS(sp + 72, 0);
    R(0) = (int16_t)ld16(base, (R(3) + 1500));
    st16(base, sp + 44, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 1502));
    st16(base, sp + 46, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 1504));
    R(3) = sp + 64;
    st16(base, sp + 48, R(0));
    BL(0x807E4110u, hle_fn_80064AF0);
    LFS(3, sp + 72);
    R(3) = R(30) + 124;
    LFS(2, sp + 68);
    LFS(1, sp + 64);
    BL(0x807E4124u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 46);
    R(3) = R(30) + 124;
    st16(base, sp + 40, R(0));
    R(4) = sp + 40;
    BL(0x807E4138u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 44);
    R(3) = R(30) + 124;
    st16(base, sp + 36, R(0));
    R(4) = sp + 36;
    BL(0x807E414Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 48);
    R(3) = R(30) + 124;
    st16(base, sp + 32, R(0));
    R(4) = sp + 32;
    BL(0x807E4160u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1016;
    R(4) = R(30) + 124;
    BL(0x807E416Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1016;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x807E4178u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1016;
    R(4) = 0;
    BL(0x807E4184u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1016);
    R(3) = R(30) + 1016;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E4198u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1016;
    R(5) = sp + 176;
    R(4) = 1;
    BL(0x807E41A8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(0) = gm_u32(R(30) + 1564);
    if (CMPS(R(0), 0) == 0) {
        LFS(2, R(31) + 76);
        R(3) = sp + 128;
        LFS(1, R(31) + 88);
        FU(3) = FU(2);
        BL(0x807E41C8u, PSMTXTrans_801C0BD0);
        R(3) = sp + 176;
        R(4) = sp + 128;
        R(5) = R(3);
        BL(0x807E41D8u, PSMTXConcat_801C0540);
    } else {
        LFS(2, R(31) + 76);
        R(3) = sp + 80;
        LFS(1, R(31) + 92);
        FU(3) = FU(2);
        BL(0x807E41F0u, PSMTXTrans_801C0BD0);
        R(3) = sp + 176;
        R(4) = sp + 80;
        R(5) = R(3);
        BL(0x807E4200u, PSMTXConcat_801C0540);
    }
    LFS(2, sp + 220);
    NV_R(31, 0);
    LFS(1, sp + 204);
    R(3) = sp + 64;
    LFS(0, sp + 188);
    R(4) = sp + 44;
    STFS(R(30) + 1464, 0);
    R(5) = 1;
    LFS(0, R(30) + 1520);
    STFS(R(30) + 1468, 1);
    STFS(R(30) + 1472, 2);
    STFS(sp + 64, 0);
    LFS(0, R(30) + 1524);
    STFS(sp + 68, 0);
    LFS(0, R(30) + 1528);
    STFS(sp + 72, 0);
    st16(base, sp + 44, R(31));
    st16(base, sp + 46, R(31));
    st16(base, sp + 48, R(31));
    LFS(0, R(30) + AC_SCALE_Z);
    LFS(1, R(30) + AC_SCALE_Y);
    LFS(2, R(30) + AC_SCALE_X);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    LFS(0, R(30) + 1508);
    STFS(sp + 52, 0);
    BL(0x807E4270u, hle_fn_80064AF0);
    LFS(3, sp + 72);
    R(3) = R(30) + 124;
    LFS(2, sp + 68);
    LFS(1, sp + 64);
    BL(0x807E4284u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 46);
    R(3) = R(30) + 124;
    st16(base, sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x807E4298u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 44);
    R(3) = R(30) + 124;
    st16(base, sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x807E42ACu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 48);
    R(3) = R(30) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x807E42C0u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1080;
    R(4) = R(30) + 124;
    BL(0x807E42CCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1080;
    R(4) = sp + 52;
    BL(0x807E42D8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1080;
    R(4) = 0;
    BL(0x807E42E4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1080);
    R(3) = R(30) + 1080;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E42F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 1544);
    R(3) = sp + 64;
    STFS(sp + 64, 0);
    R(4) = sp + 44;
    R(5) = 1;
    LFS(0, R(30) + 1548);
    STFS(sp + 68, 0);
    LFS(0, R(30) + 1552);
    STFS(sp + 72, 0);
    st16(base, sp + 44, R(31));
    st16(base, sp + 46, R(31));
    st16(base, sp + 48, R(31));
    BL(0x807E432Cu, hle_fn_80064AF0);
    LFS(3, sp + 72);
    R(3) = R(30) + 124;
    LFS(2, sp + 68);
    LFS(1, sp + 64);
    BL(0x807E4340u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 46);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807E4354u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 44);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807E4368u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 48);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807E437Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1144;
    R(4) = R(30) + 124;
    BL(0x807E4388u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1144;
    R(4) = R(30) + 1532;
    BL(0x807E4394u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1144;
    R(4) = 0;
    BL(0x807E43A0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1144);
    R(3) = R(30) + 1144;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E43B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 236));
    R(3) = 1;
}

/* 0x807E43D0: daDokanCannon_c::doDelete (vtable 0x80958900 + 0x14) */
static void dc_doDelete(GM_CTX) {
    I2_FN(0x807E43D0u);
    R(3) = R(3) + 1236;
    BL(0x807E43E4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x807E4400: a member's virtual (its vtable 0x809589E0 + 0xC) (by use) */
static void dc_mvt89E0_C(GM_CTX) {
    I2_FN(0x807E4400u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x807E4424u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = DC_DATA_8884;
    BL(0x807E4448u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(30) + FB_PARAM);
        R(3) = 0x80930000u;
        LFS(0, F_1);
        R(3) = R(31);
        LFS(1, R(5) + 1492);
        R(4) = sp + 8;
        LFS(2, R(5) + 1488);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x807E447Cu, fn_80241A00);
    }
}

/* 0x807E44A0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 .. (by use) */
static void dc_createModel_44a0(GM_CTX) {
    I2_FN(0x807E44A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, DC_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 984;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807E44DCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 32;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 52;
    R(3) = R(3) + 4;
    BL(0x807E44F4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1012, R(3));
    R(3) = R(30) + 1012;
    R(4) = R(31) + 60;
    BL(0x807E4504u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(30) + 1016;
    R(4) = sp + 16;
    R(5) = R(30) + 984;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807E4524u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1016;
    BL(0x807E452Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1016;
    R(4) = R(30) + 976;
    BL(0x807E4538u, hle_fn_8016A000);
    R(3) = R(30) + 1012;
    R(4) = R(31) + 76;
    BL(0x807E4544u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1080;
    R(4) = sp + 12;
    R(5) = R(30) + 984;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807E4564u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1080;
    BL(0x807E456Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1012;
    R(4) = R(31) + 88;
    BL(0x807E4578u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1144;
    R(4) = sp + 8;
    R(5) = R(30) + 984;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807E4598u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1144;
    BL(0x807E45A0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 984;
    BL(0x807E45A8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807E45C0: probably a sound at a position (startSound / holdSound); calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 4, + 172, + 176, + 1464, + 1468, + 1564, + 1580 (by use) */
static void dc_playSound_45c0(GM_CTX) {
    I2_FN(0x807E45C0u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = 0;
    NV_R(31, DC_RO_6928);
    R(5) = R(31) + 96;
    NV_R(30, R(3));
    R(8) = gm_u32(R(3) + 1580);
    R(0) = gm_u32(R(3) + 1564);
    R(4) = rotl32(R(8), 1) & 0xFFFFFFFEu;
    LFS(1, R(3) + AC_POS_Y);
    R(0) = R(4) + R(0);
    LFS(3, R(3) + AC_POS_X);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(31) + 112;
    LFS(0, R(4) + R(0));
    R(4) = R(31) + 128;
    LFS(2, R(5) + R(0));
    R(5) = sp + 36;
    FS(1, F(1) + F(0));
    LFS(0, R(31) + 76);
    FS(2, F(3) + F(2));
    R(0) = gm_u32(R(4) + R(0));
    STFS(sp + 40, 1);
    R(4) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    STFS(sp + 36, 2);
    STFS(sp + 44, 0);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(3) = 347;
    R(0) = R(0) & 0x300000u;
    R(0) = R(4) | R(0);
    R(0) = R(0) | 0x100u;
    R(4) = R(0) | R(8);
    BL(0x807E4658u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    LFS(1, R(30) + 1468);
    LFS(2, R(30) + 1464);
    LFS(0, R(31) + 144);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    R(0) = gm_u32(R(30) + 1580);
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        BL(0x807E4690u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 675;
        R(6) = 0;
        BL(0x807E46A4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(5) = sp + 24;
        R(3) = DC_DATA_88DC;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x807E46C0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 36;
        BL(0x807E46D8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 674;
        R(6) = 0;
        BL(0x807E46ECu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(5) = sp + 24;
        R(3) = DC_DATA_88EC;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x807E4708u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x807E4720: not read further (by use): no calls; fields + 172, + 176 */
static void dc_e4720(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80930000u;
    R(5) = gm_u32(R(5) - 25088);
    R(6) = 0;
    LFS(1, F_4);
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

/* 0x807E47A0: not read further (by use): no calls */
static void dc_e47a0(GM_CTX) {
    R(4) = 0x80930000u;
    R(0) = 0;
    LFS(0, F_1);
    R(4) = 1;
    gm_set_u32(R(3) + 1572, R(4));
    gm_set_u8(R(3) + 1620, (uint8_t)R(0));
    gm_set_u32(R(3) + 1576, R(0));
    gm_set_u8(R(3) + 1588, (uint8_t)R(0));
    STFS(R(3) + 1556, 0);
    STFS(R(3) + 1560, 0);
    gm_set_u32(R(3) + 1612, R(0));
    gm_set_u32(R(3) + 1616, R(0));
    STFS(R(3) + 1596, 0);
    STFS(R(3) + 1600, 0);
    STFS(R(3) + 1604, 0);
    STFS(R(3) + 1608, 0);
}

/* 0x807E47F0: not read further (by use): no calls; fields + 1588 */
static void dc_e47f0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1588);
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
    R(5) = 0x80930000u;
    FS(3, F(3) - F(2));
    LFS(0, F_1);
    if (wm_fle(GM_PASS, 3, 0)) {
        FU(3) = FU(0);
        R(3) = 1;
    }
    STFS(R(4) + 0, 3);
}

/* 0x807E4850: not read further (by use): calls dc_e47f0; fields + 1556, + 1560, + 1572, + 1588, + 1612, + 1616, + 1620 */
static void dc_e4850(GM_CTX) {
    I2_FN(0x807E4850u);
    NV_R(31, R(3));
    NV_R(30, DC_RO_6928);
    R(0) = gm_u32(R(3) + 1572);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_5 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1616);
        NV_R(29, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_3 = 0;
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 148);
            R(4) = R(3) + 1560;
            LFS(2, R(30) + 152);
            BL(0x807E48A8u, hle_fn_2_77040);
            if (CMPS(R(3), 0) == 0) {
                skip_3 = 1;
            }
            if (!skip_3) {
                R(0) = 1;
                gm_set_u32(R(31) + 1616, R(0));
                NV_R(29, 1);
                skip_3 = 1;
            }
        }
        if (!skip_3) {
            NV_R(29, 1);
        }
        R(0) = gm_u32(R(31) + 1612);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_4 = 0;
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 156);
            R(3) = R(31);
            LFS(2, R(30) + 160);
            R(4) = R(31) + 1556;
            BL(0x807E48E4u, hle_fn_2_77040);
            if (CMPS(R(3), 0) == 0) {
                skip_4 = 1;
            }
            if (!skip_4) {
                R(0) = 1;
                gm_set_u32(R(31) + 1612, R(0));
                NV_R(29, R(29) + 1);
                skip_4 = 1;
            }
        }
        if (!skip_4) {
            NV_R(29, R(29) + 1);
        }
        if (CMPS(R(29), 2) != 0) {
            skip_5 = 1;
        }
        if (!skip_5) {
            R(0) = gm_u8(R(31) + 1588);
            R(3) = 0;
            gm_set_u32(R(31) + 1612, R(3));
            R(0) = R(0) ^ 0x1u;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            gm_set_u32(R(31) + 1616, R(3));
            gm_set_u8(R(31) + 1588, (uint8_t)R(0));
            if (!CR_BIT(ctx, 2)) {
                skip_5 = 1;
            }
            if (!skip_5) {
                R(0) = 2;
                gm_set_u32(R(31) + 1572, R(0));
                skip_5 = 1;
            }
        }
    }
    if (!skip_5) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u8(R(3) + 1588);
            if (CMPS(R(0), 0) == 0) {
                LFS(1, R(30) + 164);
                R(0) = R(0) ^ 0x1u;
                LFS(0, R(30) + 168);
                STFS(R(3) + 1560, 1);
                STFS(R(3) + 1556, 0);
                gm_set_u8(R(3) + 1588, (uint8_t)R(0));
            } else {
                R(4) = gm_u32(R(3) + 1576);
                R(5) = R(0) ^ 0x1u;
                LFS(0, R(30) + 44);
                R(0) = R(4) + 1;
                STFS(R(3) + 1560, 0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                STFS(R(3) + 1556, 0);
                gm_set_u8(R(3) + 1588, (uint8_t)R(5));
                gm_set_u32(R(3) + 1576, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 1572, R(0));
                    STFS(R(3) + 1488, 0);
                    STFS(R(3) + 1492, 0);
                    return;
                }
            }
        }
    }
    R(0) = gm_u8(R(31) + 1620);
    LFS(0, R(31) + 1556);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(31) + 1488, 0);
    R(3) = R(31) + R(0);
    LFS(0, R(31) + 1560);
    STFS(R(3) + 1596, 0);
    R(4) = gm_u8(R(31) + 1620);
    R(3) = R(4) - 2;
    R(0) = R(4) + 1;
    R(3) = rotl32(R(3), 2) & 0xCu;
    R(3) = R(31) + R(3);
    R(0) = R(0) & 0x3u;
    LFS(0, R(3) + 1596);
    STFS(R(31) + 1492, 0);
    gm_set_u8(R(31) + 1620, (uint8_t)R(0));
}

/* 0x807E4A00: daDokanCannon_c::initializeState_Move (its StateID's, sinit) */
static void dc_initializeState_Move(GM_CTX) {
    R(0) = 30;
    gm_set_u32(R(3) + 1584, R(0));
}

/* 0x807E4A10: daDokanCannon_c::finalizeState_Move (its StateID's, sinit) */
static void dc_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807E4A20: daDokanCannon_c::executeState_Move (its StateID's, sinit) */
static void dc_executeState_Move(GM_CTX) {
    I2_FN(0x807E4A20u);
    NV_R(31, R(3));
    BL(0x807E4A38u, hle_fn_2_76F70);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 1584);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 1584, R(0));
        }
        R(0) = gm_u32(R(31) + 1584);
        if (CMPU(R(0), 0x3u) == 0) {
            R(3) = R(31);
            BL(0x807E4A68u, hle_fn_2_76FF0);
        }
        R(0) = gm_u32(R(31) + 1584);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 180;
            gm_set_u32(R(31) + 1584, R(0));
            R(3) = R(31);
            BL(0x807E4A84u, hle_fn_2_76E10);
        }
    }
}

/* 0x807E4AA0: daDokanCannon_c::dtor (vtable 0x80958900 + 0x48) */
static void dc_dtor(GM_CTX) {
    I2_FN(0x807E4AA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1236;
        BL(0x807E4AD0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1016;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 3;
        BL(0x807E4AE8u, __destroy_arr_802DCA98);
        R(3) = R(30) + 984;
        R(4) = -1;
        BL(0x807E4AF4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807E4B00u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E4B10u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807E4B30: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void dc_sinit(GM_CTX) {
    I2_FN(0x807E4B30u);
    gptr sp = gm_frame_sp;
    R(7) = DC_PROFILE;
    R(3) = R(7) + 408;
    R(6) = R(7) + 420;
    R(5) = R(7) + 432;
    R(4) = R(7) + 444;
    NV_R(29, 0x80990000u);
    NV_R(30, gm_u32(R(7) + 408));
    R(10) = gm_u32(R(7) + 420);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 32448;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 432);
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
    BL(0x807E4BB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 32448;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, DC_DATA_8A54);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_807E4C40;
    R(9) = gm_u32(sp + 24);
    R(5) = DC_BSS_7EB0;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 32448, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807E4C20u, __register_global_object_8076D820);
}

/* 0x807E4DC0: the profile's build (DUMMY_ACTOR): new daDummyActor_c, its constructor inlined (the vtable 0x80958A94) */
static void da_build(GM_CTX) {
    I2_FN(0x807E4DC0u);
    R(3) = 920;
    BL(0x807E4DD8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E4DE8u, hle___ct__13dStageActor_cFv);
        R(3) = DA_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807E4E10: daDummyActor_c::draw (vtable 0x80958A94 + 0x2C) */
static void da_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x807E4E20: daDummyActor_c::execute (vtable 0x80958A94 + 0x20) */
static void da_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x807E4E30: daDummyActor_c::dtor (vtable 0x80958A94 + 0x48) */
static void da_dtor(GM_CTX) {
    I2_FN(0x807E4E30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807E4E5Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E4E6Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807E4E90: the profile's build (DUMMY_DOOR): new daDummyDoor_c, its constructor inlined (the vtable 0x80958BC0) */
static void dd_build(GM_CTX) {
    I2_FN(0x807E4E90u);
    R(3) = 1016;
    BL(0x807E4EA8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E4EB8u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = DD_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807E4ECCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x807E4EDCu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x807E4F00: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void dd_createModel_4f00(GM_CTX) {
    I2_FN(0x807E4F00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, DD_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807E4F3Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 40;
    R(3) = R(3) + 4;
    BL(0x807E4F54u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 944, R(3));
    R(3) = R(30) + 944;
    R(4) = R(31) + 56;
    BL(0x807E4F64u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 948;
    R(4) = sp + 8;
    R(5) = R(30) + 916;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807E4F84u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 948;
    BL(0x807E4F8Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 916;
    BL(0x807E4F94u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807E4FB0: not read further (by use): calls fn_8013F100; fields + 4 */
static void dd_e4fb0(GM_CTX) {
    I2_FN(0x807E4FB0u);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        NV_R(31, gm_u32(R(3) + 4));
        R(3) = R(4);
        BL(0x807E4FDCu, hle_fn_8013F100);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 1012, (uint8_t)R(0));
        }
    }
}

/* 0x807E5000: daDummyDoor_c::create (vtable 0x80958BC0 + 0x8) */
static void dd_create(GM_CTX) {
    I2_FN(0x807E5000u);
    gptr sp = gm_frame_sp;
    R(6) = DD_RO_69E0;
    LFS(4, R(6) + 36);
    R(5) = R(6) + 0;
    NV_R(31, R(3));
    LFS(3, R(6) + 40);
    R(4) = R(31);
    LFS(2, R(6) + 44);
    LFS(1, R(6) + 48);
    LFS(0, R(6) + 52);
    STFS(R(3) + AC_SCALE_X, 4);
    STFS(R(3) + AC_SCALE_Y, 4);
    STFS(R(3) + AC_SCALE_Z, 4);
    STFS(R(3) + 800, 3);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 0);
    STFS(R(3) + 208, 3);
    STFS(R(3) + 212, 2);
    STFS(R(3) + 216, 3);
    R(3) = R(3) + 328;
    BL(0x807E5068u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x807E5070u, hle_ActivePhysics_AddToList);
    R(3) = R(31);
    BL(0x807E5078u, hle_fn_2_77750);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807E5090: daDummyDoor_c::execute (vtable 0x80958BC0 + 0x20) */
static void dd_execute(GM_CTX) {
    I2_FN(0x807E5090u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(30, R(3));
    BL(0x807E50B0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(30) + 1012);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x807E50E0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 661;
        R(6) = 0;
        BL(0x807E50F4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(4) = R(30);
        R(3) = sp + 28;
        BL(0x807E5100u, hle_Actor_GetVec3WithValuesAdded);
        R(5) = sp + 28;
        R(3) = DD_DATA_8BB0;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x807E511Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(4) = R(30);
        R(3) = sp + 16;
        BL(0x807E5128u, hle_Actor_GetVec3WithValuesAdded);
        R(3) = 0x80430000u;
        R(4) = sp + 16;
        R(3) = gm_u32(R(3) - 25280);
        R(5) = 0;
        R(6) = 1;
        R(7) = 0;
        BL(0x807E5144u, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
        R(3) = R(30);
        R(4) = 1;
        BL(0x807E5150u, hle_Delete__13dStageActor_cFUc);
        R(3) = 1;
        return;
    }
    R(3) = 1;
}

/* 0x807E5180: daDummyDoor_c::draw (vtable 0x80958BC0 + 0x2C) */
static void dd_draw(GM_CTX) {
    I2_FN(0x807E5180u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x807E51A8u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 948;
    R(4) = R(31) + 124;
    BL(0x807E51B4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 948;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807E51C0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 948);
    R(3) = R(31) + 948;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E51D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807E51F0: daDummyDoor_c::dtor (vtable 0x80958BC0 + 0x48) */
static void dd_dtor(GM_CTX) {
    I2_FN(0x807E51F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 948;
        BL(0x807E5220u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x807E522Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807E5238u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E5248u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807E5270: the profile's build (DUMMY_DOOR_CHILD): new daDummyDoorChild_c, its constructor inlined (the vtable 0x80958CA4) */
static void ddc_build(GM_CTX) {
    I2_FN(0x807E5270u);
    R(3) = 920;
    BL(0x807E5288u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E5298u, hle___ct__13dStageActor_cFv);
        R(3) = DDC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807E52C0: daDummyDoorChild_c::dtor (vtable 0x80958CA4 + 0x48) */
static void ddc_dtor(GM_CTX) {
    I2_FN(0x807E52C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807E52ECu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E52FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807E5320: the profile's build (DUMMY_DOOR_PARENT): new daDummyDoorParent_c, its constructor inlined (the vtable 0x80958D84) */
static void ddp_build(GM_CTX) {
    I2_FN(0x807E5320u);
    R(3) = 920;
    BL(0x807E5338u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E5348u, hle___ct__13dStageActor_cFv);
        R(3) = DDP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807E5370: daDummyDoorParent_c::dtor (vtable 0x80958D84 + 0x48) */
static void ddp_dtor(GM_CTX) {
    I2_FN(0x807E5370u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807E539Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E53ACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807E53D0: the profile's build (ELASTIC_KINOKO): new daElasticKinoko_c, its constructor inlined (the vtable 0x80958E88) */
static void ek_build(GM_CTX) {
    I2_FN(0x807E53D0u);
    R(3) = 1336;
    BL(0x807E53E8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E53F8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = EK_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807E540Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        R(4) = D_8016A2F0;
        R(5) = D_8016A340;
        R(6) = 12;
        R(7) = 15;
        BL(0x807E5434u, __construct_array_802DC9A0);
        R(3) = R(31) + 1228;
        BL(0x807E543Cu, hle___ct__18StandOnTopColliderFv);
    }
    R(3) = R(31);
}

/* 0x807E5460: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ek_createModel_5460(GM_CTX) {
    I2_FN(0x807E5460u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = 32;
    R(0) = ((int32_t)R(4) * 12);
    NV_R(28, R(3));
    gm_set_u8(R(3) + 1328, (uint8_t)R(4));
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = R(3) + R(0);
    NV_R(30, R(4) + 1008);
    R(3) = R(3) + 976;
    R(4) = -1;
    BL(0x807E54ACu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80960000u);
    R(5) = EK_DATA_8E64;
    R(4) = R(31) - 29060;
    R(3) = R(3) + 4;
    BL(0x807E54CCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1004, R(3));
    NV_R(29, R(28) + 1008);
    for (;;) {
        R(3) = R(28) + 1004;
        R(4) = R(31) - 29060;
        BL(0x807E54E0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29);
        R(4) = sp + 8;
        R(5) = R(28) + 976;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x807E5500u, hle_fn_8016A3A0);
        R(3) = R(29);
        BL(0x807E5508u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(29, R(29) + 12);
        if (CMPU(R(29), R(30)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(28) + 976;
    BL(0x807E551Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807E5540: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void ek_e5540(GM_CTX) {
    I2_FN(0x807E5540u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 522;
        BL(0x807E5578u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 988);
        if (CMPU(R(31), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x807E55A0: not read further (by use): no calls; fields + 916, + 1196, + 1200, + 1326 */
static void ek_e55a0(GM_CTX) {
    I2_FN(0x807E55A0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, EK_BSS_7EF0);
    NV_R(29, R(3));
    R(5) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 1188, R(5));
    R(5) = 0x80930000u;
    LFS(1, R(3) + 1196);
    LFS(0, R(3) + 1200);
    R(6) = ld16(base, (R(4) + 984));
    FS(0, F(1) - F(0));
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(5) + 27192); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(6));
    FU(2) = FU(0) & ~0x8000000000000000ull;
    R(0) = gm_u8(R(3) + 1326);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    NV_R(30, R(0) ^ 0x1u);
    F(2) = frsp(F(2));
    FS(0, F(0) - F(1));
    FS(0, F(2) / F(0));
    STFS(R(3) + 1212, 0);
    R(3) = R(4) + 916;
    R(12) = gm_u32(R(4) + 916);
    R(0) = gm_u8(R(4) + 989);
    R(12) = gm_u32(R(12) + 40);
    NV_R(30, R(30) ^R(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x807E562Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EKP_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E5644u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(30), 0) != 0) {
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(4) = R(31) + 400;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E5674u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(4) = R(31) + 528;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E5690u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E56B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(4) = R(31) + 464;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E56D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807E56F0: not read further (by use): calls ek_e5540, ek_e55a0; fields + 1327 */
static void ek_e56f0(GM_CTX) {
    I2_FN(0x807E56F0u);
    NV_R(30, R(3));
    R(3) = gm_u8(R(3) + 1327);
    BL(0x807E5710u, hle_fn_2_77D90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x807E5728u, hle_fn_2_77DF0);
    }
    R(3) = R(31);
}

/* 0x807E5750: not read further (by use): no calls; fields + 176, + 1196, + 1200, + 1212, + 1220, + 1326 */
static void ek_e5750(GM_CTX) {
    GM_FN(0x807E5750u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 1326);
    LFS(0, R(3) + 1220);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + AC_POS_Y, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(4) + 976);
        FS(0, F(0) - F(1));
        STFS(R(3) + 176, 0);
    }
    LFS(1, R(4) + 980);
    LFS(0, R(3) + 176);
    LFS(4, R(3) + 1200);
    LFS(3, R(3) + 1196);
    FS(0, F(0) + F(1));
    STFS(R(3) + 220, 4);
    cr_fcmp(ctx, 0, F(4), F(3));
    STFS(R(3) + 176, 0);
    if (CR_BIT(ctx, 1)) {
        R(4) = ld16(base, (R(4) + 986));
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        R(4) = 0x80930000u;
        { uint32_t ea_ = (R(4) + 27192); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(3) + 1212);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        FS(0, F(4) - F(0));
        STFS(R(3) + 220, 0);
        if (!wm_fle(GM_PASS, 0, 3)) {
            return;
        }
        STFS(R(3) + 220, 3);
        return;
    }
    if (CR_BIT(ctx, 0)) {
        R(4) = ld16(base, (R(4) + 986));
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        R(4) = 0x80930000u;
        { uint32_t ea_ = (R(4) + 27192); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(3) + 1212);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        FS(0, F(4) + F(0));
        STFS(R(3) + 220, 0);
        if (wm_fge(GM_PASS, 0, 3)) {
            STFS(R(3) + 220, 3);
        }
    }
}

/* 0x807E5830: not read further (by use): no calls; fields + 176, + 1196, + 1200, + 1212, + 1220, + 1326 */
static void ek_e5830(GM_CTX) {
    GM_FN(0x807E5830u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 1326);
    LFS(0, R(3) + 1220);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + AC_POS_Y, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(4) + 976);
        FS(0, F(0) + F(1));
        STFS(R(3) + 176, 0);
    }
    LFS(1, R(4) + 980);
    LFS(0, R(3) + 176);
    LFS(4, R(3) + 1196);
    LFS(3, R(3) + 1200);
    FS(0, F(0) - F(1));
    STFS(R(3) + 220, 4);
    cr_fcmp(ctx, 0, F(4), F(3));
    STFS(R(3) + 176, 0);
    if (CR_BIT(ctx, 1)) {
        R(4) = ld16(base, (R(4) + 986));
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        R(4) = 0x80930000u;
        { uint32_t ea_ = (R(4) + 27192); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(3) + 1212);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        FS(0, F(4) - F(0));
        STFS(R(3) + 220, 0);
        if (!wm_fle(GM_PASS, 0, 3)) {
            return;
        }
        STFS(R(3) + 220, 3);
        return;
    }
    if (CR_BIT(ctx, 0)) {
        R(4) = ld16(base, (R(4) + 986));
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        R(4) = 0x80930000u;
        { uint32_t ea_ = (R(4) + 27192); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(3) + 1212);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        FS(0, F(4) + F(0));
        STFS(R(3) + 220, 0);
        if (wm_fge(GM_PASS, 0, 3)) {
            STFS(R(3) + 220, 3);
        }
    }
}

/* 0x807E5910: not read further (by use): no calls; fields + 4 */
static void ek_e5910(GM_CTX) {
    I2_FN(0x807E5910u);
    R(3) = gm_u32(R(3) + FB_PARAM);
    R(0) = gm_u8(R(3) + 908);
    if (CMPU(R(0), 0x3u) == 0) {
        R(0) = gm_u32(R(3) + 1276);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E5948u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80353A64;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E5960u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x807E5990: not read further (by use): calls ek_e5910; fields + 220, + 1224, + 1244 */
static void ek_e5990(GM_CTX) {
    I2_FN(0x807E5990u);
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(2, F_32);
    LFS(0, F_8);
    NV_R(30, R(3));
    LFS(1, R(3) + AC_SCALE_X);
    NV_R(31, gm_u32(R(3) + 1244));
    FS(31, F(2) * F(1));
    FS(31, F(31) + F(0));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x807E59DCu, hle_fn_2_78160);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(31) + 48);
            R(0) = R(0) | 0x8u;
            gm_set_u8(R(31) + 48, (uint8_t)R(0));
        } else {
            R(3) = gm_u32(R(31) + 4);
            R(4) = 1;
            R(0) = gm_u8(R(3) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            int skip_6 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(0), 0) != 0) {
                    skip_6 = 1;
                }
            }
            if (!skip_6) {
                R(0) = gm_u32(R(3) + 628);
                R(0) = R(0) & 0x3Fu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(31) + 48);
                    R(4) = 0;
                    R(0) = R(0) | 0x8u;
                    gm_set_u8(R(31) + 48, (uint8_t)R(0));
                    skip_6 = 1;
                }
                if (!skip_6) {
                    R(0) = gm_u8(R(31) + 48);
                    R(0) = R(0) & 0xF7u;
                    CR0(ctx, R(0));
                    gm_set_u8(R(31) + 48, (uint8_t)R(0));
                }
            }
            if (CMPS(R(4), 0) != 0) {
                LFS(0, R(30) + 1224);
                LFS(1, R(31) + 36);
                FS(0, F(31) / F(0));
                FS(0, F(0) * F(1));
                STFS(R(31) + 36, 0);
            }
        }
        NV_R(31, gm_u32(R(31) + 12));
    }
    STFS(R(30) + 1224, 31);
}

/* 0x807E5A90: not read further (by use): calls ek_e5990, hle_fn_800DB2B0; fields + 220 */
static void ek_e5a90(GM_CTX) {
    I2_FN(0x807E5A90u);
    NV_R(31, EK_RO_6A20);
    NV_R(30, R(3));
    BL(0x807E5AB4u, hle_fn_2_781E0);
    LFS(1, R(31) + 40);
    R(3) = R(30) + 1228;
    LFS(3, R(30) + AC_SCALE_X);
    LFS(0, R(31) + 48);
    FS(1, F(1) * F(3));
    LFS(2, R(31) + 44);
    FS(0, F(0) * F(3));
    FS(1, F(1) - F(2));
    FS(2, F(2) + F(0));
    BL(0x807E5ADCu, hle_fn_800DB2B0);
}

/* 0x807E5B00: daElasticKinoko_c::create (vtable 0x80958E88 + 0x8) */
static void ek_create(GM_CTX) {
    I2_FN(0x807E5B00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(2, F_256);
    LFS(0, F_80);
    NV_R(31, EK_BSS_7EF0);
    NV_R(30, EK_RO_6A20);
    NV_R(29, R(3));
    LFS(1, R(30) + 52);
    R(0) = gm_u32(R(3) + FB_PARAM);
    FS(0, F(1) + F(0));
    LFS(1, R(30) + 48);
    R(6) = rotl32(R(0), 28) & 0xFu;
    CR0(ctx, R(6));
    R(0) = 0;
    STFS(R(3) + AC_POS_Z, 1);
    gm_set_u32(R(3) + 1188, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(3) + 824, 2);
    STFS(R(3) + 828, 2);
    STFS(R(3) + 832, 0);
    STFS(R(3) + 836, 0);
    if (CR_BIT(ctx, 2)) {
        R(6) = 8;
    }
    R(4) = 0x43300000u;
    gm_set_u32(sp + 28, R(6));
    { uint32_t ea_ = (R(30) + 24); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 24, R(4));
    R(0) = gm_u32(R(3) + 4);
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    LFS(1, R(30) + 48);
    R(4) = R(0) & 0xFu;
    CR0(ctx, R(4));
    FS(2, F(0) - F(2));
    LFS(0, R(30) + 56);
    FS(1, F(1) * F(2));
    FS(0, F(1) * F(0));
    STFS(R(3) + 1196, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 8;
    }
    R(0) = 0x43300000u;
    gm_set_u32(sp + 36, R(4));
    { uint32_t ea_ = (R(30) + 24); FU(3) = ld64(base, ea_); }
    cr_cmp_u(ctx, 0, R(6), R(4));
    gm_set_u32(sp + 32, R(0));
    LFS(1, R(30) + 48);
    { uint32_t ea_ = sp + 32; FU(2) = ld64(base, ea_); }
    LFS(0, R(30) + 56);
    FS(2, F(2) - F(3));
    FS(1, F(1) * F(2));
    FS(0, F(1) * F(0));
    STFS(R(3) + 1200, 0);
    R(3) = R(29);
    if (CR_BIT(ctx, 1)) {
        R(4) = R(6);
    }
    BL(0x807E5C00u, hle_fn_2_77CB0);
    R(3) = gm_u32(R(29) + FB_PARAM);
    R(0) = 0x43300000u;
    LFS(1, R(30) + 60);
    R(4) = R(29);
    R(3) = rotl32(R(3), 24) & 0xFu;
    gm_set_u32(sp + 44, R(3));
    { uint32_t ea_ = (R(30) + 24); FU(5) = ld64(base, ea_); }
    FU(3) = FU(1);
    gm_set_u32(sp + 40, R(0));
    R(3) = R(29) + 1228;
    LFS(0, R(30) + 48);
    R(5) = 0;
    { uint32_t ea_ = sp + 40; FU(4) = ld64(base, ea_); }
    LFS(2, R(30) + 36);
    R(6) = 1;
    FS(6, F(4) - F(5));
    LFS(4, R(30) + 64);
    LFS(5, R(30) + 68);
    R(7) = 0;
    FS(0, F(0) * F(6));
    STFS(R(29) + 1216, 0);
    BL(0x807E5C58u, hle_init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d);
    R(0) = 384;
    R(3) = 10;
    R(0) = R(0) | 0xC00u;
    gm_set_u8(R(29) + 1299, (uint8_t)R(3));
    R(3) = R(29) + 1228;
    gm_set_u32(R(29) + 1288, R(0));
    BL(0x807E5C74u, hle_addToList__13BasicColliderFv);
    R(0) = gm_u32(R(29) + FB_PARAM);
    R(3) = rotl32(R(0), 4) & 0xFu;
    CR0(ctx, R(3));
    R(0) = rotl32(R(0), 20) & 0x1u;
    gm_set_u8(R(29) + 1326, (uint8_t)R(0));
    gm_set_u8(R(29) + 1327, (uint8_t)R(3));
    int skip_7 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(30) + 60);
        R(3) = R(29);
        LFS(2, R(30) + 72);
        LFS(1, R(30) + 76);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(29) + AC_SCALE_X, 3);
        STFS(R(29) + AC_SCALE_Y, 2);
        STFS(R(29) + AC_SCALE_Z, 1);
        STFS(R(29) + 1220, 0);
        BL(0x807E5CB4u, hle_fn_2_77F40);
        if (CMPS(R(3), 0) != 0) {
            skip_7 = 1;
        }
        if (!skip_7) {
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(4) = R(31) + 272;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E5CD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_7 = 1;
        }
    }
    if (!skip_7) {
        if (CMPS(R(0), 0) != 0) {
            LFS(1, R(29) + AC_POS_Y);
            R(3) = R(29) + 916;
            LFS(0, R(29) + 1216);
            R(4) = R(31) + 144;
            LFS(4, R(29) + 1196);
            FS(0, F(1) - F(0));
            LFS(3, R(30) + 72);
            LFS(2, R(30) + 76);
            STFS(R(29) + AC_SCALE_X, 4);
            STFS(R(29) + AC_SCALE_Y, 3);
            STFS(R(29) + AC_SCALE_Z, 2);
            STFS(R(29) + 1204, 1);
            STFS(R(29) + 1208, 0);
            R(12) = gm_u32(R(29) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E5D24u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_7 = 1;
        }
        if (!skip_7) {
            LFS(1, R(29) + AC_POS_Y);
            R(3) = R(29) + 916;
            LFS(0, R(29) + 1216);
            R(4) = R(31) + 16;
            LFS(4, R(29) + 1200);
            FS(0, F(1) + F(0));
            LFS(3, R(30) + 72);
            LFS(2, R(30) + 76);
            STFS(R(29) + AC_SCALE_X, 4);
            STFS(R(29) + AC_SCALE_Y, 3);
            STFS(R(29) + AC_SCALE_Z, 2);
            STFS(R(29) + 1204, 0);
            STFS(R(29) + 1208, 1);
            R(12) = gm_u32(R(29) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E5D6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    LFS(2, R(30) + 32);
    R(3) = 1;
    LFS(1, R(29) + AC_SCALE_X);
    LFS(0, R(30) + 36);
    FS(1, F(2) * F(1));
    FS(0, F(1) + F(0));
    STFS(R(29) + 1224, 0);
}

/* 0x807E5DB0: daElasticKinoko_c::execute (vtable 0x80958E88 + 0x20) */
static void ek_execute(GM_CTX) {
    I2_FN(0x807E5DB0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1327);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
        BL(0x807E5DD8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E5DFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 1325);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x807E5E14u, hle_Delete__13dStageActor_cFUc);
        R(3) = 1;
        return;
    }
    R(3) = R(31);
    BL(0x807E5E24u, hle_fn_2_782E0);
    R(12) = gm_u32(R(31) + 1228);
    R(3) = R(31) + 1228;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E5E38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807E5E50: daElasticKinoko_c::draw (vtable 0x80958E88 + 0x2C) */
static void ek_draw(GM_CTX) {
    I2_FN(0x807E5E50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    LFS(2, R(3) + 1196);
    LFS(0, R(3) + 1200);
    NV_R(26, R(3));
    NV_R(30, EK_RO_6A20);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(2) = FU(0);
    }
    LFS(1, R(30) + 72);
    LFS(3, R(3) + 220);
    FS(2, F(2) - F(1));
    LFS(0, R(30) + 80);
    FS(3, F(3) - F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(29, R(30) + 60);
    } else {
        LFS(0, R(30) + 48);
        FS(0, F(0) * F(3));
        FS(29, F(0) / F(2));
    }
    LFS(0, R(30) + 48);
    NV_R(28, R(3) + 1008);
    LFS(27, R(3) + 180);
    NV_R(27, 0);
    FS(28, F(0) * F(3));
    NV_R(29, gm_u8(R(3) + 1328));
    LFS(31, R(30) + 84);
    NV_R(31, 0x43300000u);
    { uint32_t ea_ = (R(30) + 24); FU(30) = ld64(base, ea_); }
    for (;;) {
        R(0) = rotl32(R(27), 31) & 0x7FFFFFFFu;
        gm_set_u32(sp + 12, R(0));
        R(0) = R(27) & 0x1u;
        CR0(ctx, R(0));
        LFS(1, R(26) + AC_POS_X);
        gm_set_u32(sp + 8, R(31));
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(30));
        FS(0, F(0) * F(29));
        if (!CR_BIT(ctx, 2)) {
            FS(1, F(1) - F(28));
            FS(1, F(1) + F(0));
        } else {
            FS(1, F(1) + F(28));
            FS(1, F(1) - F(0));
        }
        FU(3) = FU(27);
        LFS(2, R(26) + AC_POS_Y);
        R(3) = R(26) + 124;
        BL(0x807E5F4Cu, PSMTXTrans_801C0BD0);
        R(3) = R(28);
        R(4) = R(26) + 124;
        BL(0x807E5F58u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        LFS(1, R(30) + 76);
        R(3) = R(28);
        FU(2) = FU(1);
        FU(3) = FU(1);
        BL(0x807E5F6Cu, hle_setScale__Q23m3d5mdl_cFfff);
        R(12) = gm_u32(R(28) + 0);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E5F80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(27, R(27) + 1);
        FS(27, F(27) + F(31));
        cr_cmp_u(ctx, 0, R(27), R(29));
        NV_R(28, R(28) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)sp + 120; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 112; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[28].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 27, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[27].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x807E5FE0: daElasticKinoko_c::doDelete (vtable 0x80958E88 + 0x14) */
static void ek_doDelete(GM_CTX) {
    I2_FN(0x807E5FE0u);
    R(3) = R(3) + 1228;
    BL(0x807E5FF4u, hle_fn_800DAED0);
    R(3) = 1;
}

/* 0x807E6010: daElasticKinoko_c::initializeState_MoveUpper (its StateID's, sinit) */
static void ek_initializeState_MoveUpper(GM_CTX) {
    GM_FN(0x807E6010u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(5, F_1_6A30);
    R(0) = 0x43300000u;
    LFS(0, R(3) + 1216);
    R(4) = 0x80930000u;
    R(5) = 0x80930000u;
    LFS(2, R(3) + 1196);
    FS(3, F(0) / F(5));
    LFS(4, F_0_6A5C);
    LFS(0, R(3) + 1200);
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = (R(4) + 27256); FU(1) = ld64(base, ea_); }
    STFS(R(3) + 232, 4);
    FU(3) = fctiw_bits(F(3), 1);
    STFS(R(3) + 236, 5);
    FS(0, F(2) - F(0));
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 12);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    STFS(R(3) + 240, 4);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    F(2) = frsp(F(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    FS(0, F(2) / F(0));
    STFS(R(3) + 1212, 0);
}

/* 0x807E6090: daElasticKinoko_c::finalizeState_MoveUpper (its StateID's, sinit) */
static void ek_finalizeState_MoveUpper(GM_CTX) {
    return;
}

/* 0x807E60A0: daElasticKinoko_c::executeState_MoveUpper (its StateID's, sinit) */
static void ek_executeState_MoveUpper(GM_CTX) {
    I2_FN(0x807E60A0u);
    NV_R(31, R(3));
    BL(0x807E60B8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1204);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = EK_SID_WAITUPPER;
        ctx->ctr = R(12);
        { ctx->lr = 0x807E60E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(2, R(31) + AC_SCALE_X);
    LFS(1, R(31) + 1196);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + 1212);
        FS(0, F(2) - F(0));
        STFS(R(31) + AC_SCALE_X, 0);
        if (!wm_fle(GM_PASS, 0, 1)) {
            return;
        }
        STFS(R(31) + AC_SCALE_X, 1);
        return;
    }
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(31) + 1212);
        FS(0, F(2) + F(0));
        STFS(R(31) + AC_SCALE_X, 0);
        if (wm_fge(GM_PASS, 0, 1)) {
            STFS(R(31) + AC_SCALE_X, 1);
        }
    }
}

/* 0x807E6150: daElasticKinoko_c::initializeState_WaitUpper (its StateID's, sinit) */
static void ek_initializeState_WaitUpper(GM_CTX) {
    LFS(1, R(3) + 1204);
    R(0) = 120;
    LFS(0, R(3) + 1196);
    st16(base, (R(3) + 1192), R(0));
    STFS(R(3) + AC_POS_Y, 1);
    STFS(R(3) + AC_SCALE_X, 0);
}

/* 0x807E6170: daElasticKinoko_c::finalizeState_WaitUpper (its StateID's, sinit) */
static void ek_finalizeState_WaitUpper(GM_CTX) {
    return;
}

/* 0x807E6180: daElasticKinoko_c::executeState_WaitUpper (its StateID's, sinit) */
static void ek_executeState_WaitUpper(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + 1192));
    R(0) = R(4) - 1;
    st16(base, (R(3) + 1192), R(0));
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = EK_SID_MOVEUNDER;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807E61AC: (empty; no StateID or vtable here refers to it) (by use) */
static void ek_noop_e61ac(GM_CTX) {
    return;
}

/* 0x807E61B0: daElasticKinoko_c::initializeState_MoveUnder (its StateID's, sinit) */
static void ek_initializeState_MoveUnder(GM_CTX) {
    GM_FN(0x807E61B0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(1, F_1_6A30);
    R(0) = 0x43300000u;
    LFS(0, R(3) + 1216);
    R(5) = 0x80930000u;
    LFS(4, F_0_6A5C);
    FU(5) = FU(1) ^ 0x8000000000000000ull;
    FS(3, F(0) / F(1));
    R(4) = 0x80930000u;
    LFS(2, R(3) + 1196);
    LFS(0, R(3) + 1200);
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = (R(4) + 27256); FU(1) = ld64(base, ea_); }
    FU(3) = fctiw_bits(F(3), 1);
    STFS(R(3) + 232, 4);
    FS(0, F(2) - F(0));
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 12);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    STFS(R(3) + 236, 5);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    F(2) = frsp(F(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    STFS(R(3) + 240, 4);
    FS(0, F(0) - F(1));
    FS(0, F(2) / F(0));
    STFS(R(3) + 1212, 0);
}

/* 0x807E6230: daElasticKinoko_c::finalizeState_MoveUnder (its StateID's, sinit) */
static void ek_finalizeState_MoveUnder(GM_CTX) {
    return;
}

/* 0x807E6240: daElasticKinoko_c::executeState_MoveUnder (its StateID's, sinit) */
static void ek_executeState_MoveUnder(GM_CTX) {
    I2_FN(0x807E6240u);
    NV_R(31, R(3));
    BL(0x807E6258u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1208);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = EK_SID_WAITUNDER;
        ctx->ctr = R(12);
        { ctx->lr = 0x807E6288u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(2, R(31) + AC_SCALE_X);
    LFS(1, R(31) + 1200);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + 1212);
        FS(0, F(2) - F(0));
        STFS(R(31) + AC_SCALE_X, 0);
        if (!wm_fle(GM_PASS, 0, 1)) {
            return;
        }
        STFS(R(31) + AC_SCALE_X, 1);
        return;
    }
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(31) + 1212);
        FS(0, F(2) + F(0));
        STFS(R(31) + AC_SCALE_X, 0);
        if (wm_fge(GM_PASS, 0, 1)) {
            STFS(R(31) + AC_SCALE_X, 1);
        }
    }
}

/* 0x807E62F0: daElasticKinoko_c::initializeState_WaitUnder (its StateID's, sinit) */
static void ek_initializeState_WaitUnder(GM_CTX) {
    LFS(1, R(3) + 1208);
    R(0) = 120;
    LFS(0, R(3) + 1200);
    st16(base, (R(3) + 1192), R(0));
    STFS(R(3) + AC_POS_Y, 1);
    STFS(R(3) + AC_SCALE_X, 0);
}

/* 0x807E6310: daElasticKinoko_c::finalizeState_WaitUnder (its StateID's, sinit) */
static void ek_finalizeState_WaitUnder(GM_CTX) {
    return;
}

/* 0x807E6320: daElasticKinoko_c::executeState_WaitUnder (its StateID's, sinit) */
static void ek_executeState_WaitUnder(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + 1192));
    R(0) = R(4) - 1;
    st16(base, (R(3) + 1192), R(0));
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = EK_SID_MOVEUPPER;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807E634C: (empty; no StateID or vtable here refers to it) (by use) */
static void ek_noop_e634c(GM_CTX) {
    return;
}

/* 0x807E6350: daElasticKinoko_c::initializeState_SearchID (its StateID's, sinit) */
static void ek_initializeState_SearchID(GM_CTX) {
    return;
}

/* 0x807E6360: daElasticKinoko_c::finalizeState_SearchID (its StateID's, sinit) */
static void ek_finalizeState_SearchID(GM_CTX) {
    return;
}

/* 0x807E6370: daElasticKinoko_c::executeState_SearchID (its StateID's, sinit) */
static void ek_executeState_SearchID(GM_CTX) {
    hle_fn_2_77F40(ctx, base); return;
}

/* 0x807E6380: daElasticKinoko_c::initializeState_ParentMoveUpper (its StateID's, sinit) */
static void ek_initializeState_ParentMoveUpper(GM_CTX) {
    I2_FN(0x807E6380u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1188);
    BL(0x807E639Cu, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x807E63B0u, hle_fn_2_77FA0);
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 1325, (uint8_t)R(0));
    }
}

/* 0x807E63D0: daElasticKinoko_c::finalizeState_ParentMoveUpper (its StateID's, sinit) */
static void ek_finalizeState_ParentMoveUpper(GM_CTX) {
    return;
}

/* 0x807E63E0: daElasticKinoko_c::executeState_ParentMoveUpper (its StateID's, sinit) */
static void ek_executeState_ParentMoveUpper(GM_CTX) {
    I2_FN(0x807E63E0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1188);
    BL(0x807E6400u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, R(3));
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E641Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EKP_SID_WAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E6434u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = EK_SID_PARENTWAITUPPER;
            ctx->ctr = R(12);
            { ctx->lr = 0x807E6460u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(3) = R(30);
        R(4) = R(31);
        BL(0x807E6470u, hle_fn_2_77FA0);
        return;
    }
    R(0) = 1;
    gm_set_u8(R(30) + 1325, (uint8_t)R(0));
}

/* 0x807E64A0: daElasticKinoko_c::initializeState_ParentWaitUpper (its StateID's, sinit) */
static void ek_initializeState_ParentWaitUpper(GM_CTX) {
    I2_FN(0x807E64A0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1188);
    BL(0x807E64BCu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1326);
        LFS(1, R(31) + 1196);
        LFS(0, R(31) + 1220);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(31) + AC_SCALE_X, 1);
        STFS(R(31) + AC_POS_Y, 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        LFS(1, R(3) + 976);
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_Y, 0);
        return;
    }
    R(0) = 1;
    gm_set_u8(R(31) + 1325, (uint8_t)R(0));
}

/* 0x807E6510: daElasticKinoko_c::finalizeState_ParentWaitUpper (its StateID's, sinit) */
static void ek_finalizeState_ParentWaitUpper(GM_CTX) {
    return;
}

/* 0x807E6520: daElasticKinoko_c::executeState_ParentWaitUpper (its StateID's, sinit) */
static void ek_executeState_ParentWaitUpper(GM_CTX) {
    I2_FN(0x807E6520u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1188);
    BL(0x807E653Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E6554u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EKP_SID_MOVE;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E656Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = EK_SID_PARENTMOVEUNDER;
        ctx->ctr = R(12);
        { ctx->lr = 0x807E6598u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = 1;
    gm_set_u8(R(31) + 1325, (uint8_t)R(0));
}

/* 0x807E65C0: daElasticKinoko_c::initializeState_ParentMoveUnder (its StateID's, sinit) */
static void ek_initializeState_ParentMoveUnder(GM_CTX) {
    I2_FN(0x807E65C0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1188);
    BL(0x807E65DCu, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x807E65F0u, hle_fn_2_78080);
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 1325, (uint8_t)R(0));
    }
}

/* 0x807E6610: daElasticKinoko_c::finalizeState_ParentMoveUnder (its StateID's, sinit) */
static void ek_finalizeState_ParentMoveUnder(GM_CTX) {
    return;
}

/* 0x807E6620: daElasticKinoko_c::executeState_ParentMoveUnder (its StateID's, sinit) */
static void ek_executeState_ParentMoveUnder(GM_CTX) {
    I2_FN(0x807E6620u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1188);
    BL(0x807E6640u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, R(3));
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E665Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EKP_SID_WAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E6674u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = EK_SID_PARENTWAITUNDER;
            ctx->ctr = R(12);
            { ctx->lr = 0x807E66A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(3) = R(30);
        R(4) = R(31);
        BL(0x807E66B0u, hle_fn_2_78080);
        return;
    }
    R(0) = 1;
    gm_set_u8(R(30) + 1325, (uint8_t)R(0));
}

/* 0x807E66E0: daElasticKinoko_c::initializeState_ParentWaitUnder (its StateID's, sinit) */
static void ek_initializeState_ParentWaitUnder(GM_CTX) {
    I2_FN(0x807E66E0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1188);
    BL(0x807E66FCu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1326);
        LFS(1, R(31) + 1200);
        LFS(0, R(31) + 1220);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(31) + AC_SCALE_X, 1);
        STFS(R(31) + AC_POS_Y, 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        LFS(1, R(3) + 976);
        FS(0, F(0) - F(1));
        STFS(R(31) + AC_POS_Y, 0);
        return;
    }
    R(0) = 1;
    gm_set_u8(R(31) + 1325, (uint8_t)R(0));
}

/* 0x807E6750: daElasticKinoko_c::finalizeState_ParentWaitUnder (its StateID's, sinit) */
static void ek_finalizeState_ParentWaitUnder(GM_CTX) {
    return;
}

/* 0x807E6760: daElasticKinoko_c::executeState_ParentWaitUnder (its StateID's, sinit) */
static void ek_executeState_ParentWaitUnder(GM_CTX) {
    I2_FN(0x807E6760u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1188);
    BL(0x807E677Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E6794u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EKP_SID_MOVE;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E67ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = EK_SID_PARENTMOVEUPPER;
        ctx->ctr = R(12);
        { ctx->lr = 0x807E67D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = 1;
    gm_set_u8(R(31) + 1325, (uint8_t)R(0));
}

/* 0x807E6800: daElasticKinoko_c::dtor (vtable 0x80958E88 + 0x48) */
static void ek_dtor(GM_CTX) {
    I2_FN(0x807E6800u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x4CCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807E6834u, hle___dt__13BasicColliderFv);
        }
        R(3) = R(30) + 1008;
        R(4) = D_8016A340;
        R(5) = 12;
        R(6) = 15;
        BL(0x807E684Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x807E6858u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807E6864u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E6874u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807E6890: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ek_sinit(GM_CTX) {
    I2_FN(0x807E6890u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 368;
    NV_R(28, EK_PROFILE);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(R(28) + 272));
    R(6) = R(28) + 284;
    R(5) = R(28) + 296;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, EK_BSS_7EF0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 596;
    R(10) = gm_u32(R(28) + 284);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 296);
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
    BL(0x807E6914u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 320));
    NV_R(30, EK_DATA_9220);
    R(12) = gm_u32(sp + 324);
    NV_R(31, 0x807E0000u);
    R(11) = gm_u32(sp + 328);
    R(4) = R(31) + 28544;
    R(10) = gm_u32(sp + 308);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x807E697Cu, __register_global_object_8076D820);
    R(3) = R(28) + 308;
    R(6) = R(28) + 320;
    R(5) = R(28) + 332;
    NV_R(27, gm_u32(R(28) + 308));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 636;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 320);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 332);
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
    BL(0x807E69DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 28544;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x807E6A38u, __register_global_object_8076D820);
    R(3) = R(28) + 344;
    R(6) = R(28) + 356;
    R(5) = R(28) + 368;
    NV_R(27, gm_u32(R(28) + 344));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 676;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 356);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 368);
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
    BL(0x807E6A98u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 28544;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x807E6AF4u, __register_global_object_8076D820);
    R(3) = R(28) + 380;
    R(6) = R(28) + 392;
    R(5) = R(28) + 404;
    NV_R(27, gm_u32(R(28) + 380));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 716;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 392);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 404);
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
    BL(0x807E6B54u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 28544;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x807E6BB0u, __register_global_object_8076D820);
    R(3) = R(28) + 416;
    R(6) = R(28) + 428;
    R(5) = R(28) + 440;
    NV_R(27, gm_u32(R(28) + 416));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 756;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 428);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 440);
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
    BL(0x807E6C10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 28544;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x807E6C6Cu, __register_global_object_8076D820);
    R(3) = R(28) + 452;
    R(6) = R(28) + 464;
    R(5) = R(28) + 476;
    NV_R(27, gm_u32(R(28) + 452));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 792;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 464);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 476);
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
    BL(0x807E6CCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 28544;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x807E6D28u, __register_global_object_8076D820);
    R(3) = R(28) + 488;
    R(6) = R(28) + 500;
    R(5) = R(28) + 512;
    NV_R(27, gm_u32(R(28) + 488));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 836;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 500);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 512);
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
    BL(0x807E6D88u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 28544;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x807E6DE4u, __register_global_object_8076D820);
    R(3) = R(28) + 524;
    R(6) = R(28) + 536;
    R(5) = R(28) + 548;
    NV_R(27, gm_u32(R(28) + 524));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 880;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 536);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 548);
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
    BL(0x807E6E44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 28544;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 448;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x807E6EA0u, __register_global_object_8076D820);
    R(3) = R(28) + 560;
    R(6) = R(28) + 572;
    R(5) = R(28) + 584;
    NV_R(27, gm_u32(R(28) + 560));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 924;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 528;
    R(10) = gm_u32(R(28) + 572);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 584);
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
    BL(0x807E6F00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 528;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 28544;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 512;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 528, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807E6F5Cu, __register_global_object_8076D820);
    R(11) = sp + 368;
}

/* 0x807E7100: the profile's build (ELASTIC_KINOKO_PARENT): new daElasticKinokoParent_c, its constructor inlined (the vtable 0x80959268) */
static void ekp_build(GM_CTX) {
    I2_FN(0x807E7100u);
    R(3) = 992;
    BL(0x807E7118u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E7128u, __ct__13dActorState_cFv_80066FC0);
        R(3) = EKP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807E7150: daElasticKinokoParent_c::create (vtable 0x80959268 + 0x8) */
static void ekp_create(GM_CTX) {
    I2_FN(0x807E7150u);
    gptr sp = gm_frame_sp;
    R(6) = 0x43300000u;
    R(7) = 0x80930000u;
    R(5) = 0x80930000u;
    { uint32_t ea_ = (R(7) + 27272); FU(2) = ld64(base, ea_); }
    R(4) = gm_u32(R(3) + 4);
    gm_set_u32(sp + 8, R(6));
    R(0) = rotl32(R(4), 24) & 0xFu;
    LFS(0, R(5) + 27264);
    gm_set_u32(sp + 12, R(0));
    R(0) = rotl32(R(4), 4) & 0xFu;
    R(4) = 0x809A0000u;
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    R(4) = R(4) - 32448;
    gm_set_u8(R(3) + 988, (uint8_t)R(0));
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(R(3) + 976, 0);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(3) + 984), R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E71C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807E71E0: daElasticKinokoParent_c::execute (vtable 0x80959268 + 0x20) */
static void ekp_execute(GM_CTX) {
    I2_FN(0x807E71E0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E71FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807E7210: daElasticKinokoParent_c::initializeState_Move (its StateID's, sinit) */
static void ekp_initializeState_Move(GM_CTX) {
    R(4) = 0x80930000u;
    R(0) = 0;
    LFS(0, F_0_6A90);
    STFS(R(3) + 980, 0);
    st16(base, (R(3) + 986), R(0));
}

/* 0x807E7230: daElasticKinokoParent_c::finalizeState_Move (its StateID's, sinit) */
static void ekp_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807E7240: daElasticKinokoParent_c::executeState_Move (its StateID's, sinit) */
static void ekp_executeState_Move(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(2, R(3) + 980);
    LFS(1, F_1_6A94);
    LFS(0, R(3) + 976);
    FS(2, F(2) + F(1));
    if (wm_fge(GM_PASS, 2, 0)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = EKP_SID_WAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    R(4) = ld16(base, (R(3) + 986));
    STFS(R(3) + 980, 2);
    R(0) = R(4) + 1;
    st16(base, (R(3) + 986), R(0));
}

/* 0x807E7290: daElasticKinokoParent_c::initializeState_Wait (its StateID's, sinit) */
static void ekp_initializeState_Wait(GM_CTX) {
    LFS(0, R(3) + 976);
    R(0) = 120;
    STFS(R(3) + 980, 0);
    st16(base, (R(3) + 986), R(0));
}

/* 0x807E72B0: daElasticKinokoParent_c::finalizeState_Wait (its StateID's, sinit) */
static void ekp_finalizeState_Wait(GM_CTX) {
    R(0) = gm_u8(R(3) + 989);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 989, (uint8_t)R(0));
}

/* 0x807E72C0: daElasticKinokoParent_c::executeState_Wait (its StateID's, sinit) */
static void ekp_executeState_Wait(GM_CTX) {
    R(4) = ld16(base, (R(3) + 986));
    R(0) = R(4) - 1;
    st16(base, (R(3) + 986), R(0));
    R(0) = R(0) & 0xFFFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = EKP_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807E72EC: (empty; no StateID or vtable here refers to it) (by use) */
static void ekp_noop_e72ec(GM_CTX) {
    return;
}

/* 0x807E72F0: daElasticKinokoParent_c::dtor (vtable 0x80959268 + 0x48) */
static void ekp_dtor(GM_CTX) {
    I2_FN(0x807E72F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807E731Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E732Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807E7350: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ekp_sinit(GM_CTX) {
    I2_FN(0x807E7350u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, EKP_PROFILE);
    R(3) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 240));
    R(6) = R(29) + 252;
    R(5) = R(29) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EKP_BSS_8130);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 312;
    R(10) = gm_u32(R(29) + 252);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 264);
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
    BL(0x807E73D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, EKP_DATA_93E0);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x807E0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 29968;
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
    BL(0x807E743Cu, __register_global_object_8076D820);
    R(3) = R(29) + 276;
    R(6) = R(29) + 288;
    R(5) = R(29) + 300;
    NV_R(27, gm_u32(R(29) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 352;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 288);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 300);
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
    BL(0x807E749Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 29968;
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
    BL(0x807E74F8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x807E7690: the profile's build (FALL_FIRE): new daFallFire_c, its constructor inlined (the vtable 0x809595D8) */
static void ff_build(GM_CTX) {
    I2_FN(0x807E7690u);
    R(3) = 1448;
    BL(0x807E76B0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E76C0u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = FF_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807E76D4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x807E76E4u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(30) + 1072, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1076, R(3));
        R(3) = R(30) + 1088;
        gm_set_u32(R(30) + 1080, R(31));
        gm_set_u32(R(30) + 1084, R(31));
        BL(0x807E7704u, hle___ct__12mAllocator_cFv);
        NV_R(29, R(30) + 1148);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1076, R(3));
        R(3) = R(29);
        gm_set_u32(R(30) + 1116, R(31));
        BL(0x807E7720u, hle___ct__Q23EGG6EffectFv);
        R(3) = 0x80930000u;
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(4));
        LFS(0, F_0_6A98);
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        STFS(R(30) + 1120, 0);
        STFS(R(30) + 1124, 0);
        STFS(R(30) + 1128, 0);
    }
    R(3) = R(30);
}

/* 0x807E7780: daFallFire_c::create (vtable 0x809595D8 + 0x8) */
static void ff_create(GM_CTX) {
    I2_FN(0x807E7780u);
    gptr sp = gm_frame_sp;
    NV_R(31, FF_RO_6A98);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 28) & 0x3u;
    gm_set_u32(R(3) + 1144, R(0));
    BL(0x807E77B0u, hle_fn_2_7A0C0);
    LFS(1, R(31) + 76);
    R(4) = R(30);
    LFS(0, R(31) + 80);
    R(3) = R(30) + 492;
    STFS(R(30) + AC_SCALE_X, 1);
    R(5) = R(31) + 52;
    R(6) = R(31) + 40;
    R(7) = R(31) + 64;
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + AC_SCALE_Z, 1);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    BL(0x807E77E4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 4;
    BL(0x807E77F4u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x807E77FCu, hle_ActivePhysics_AddToList);
    LFS(0, R(31) + 84);
    LFS(1, R(31) + 0);
    R(3) = R(30) + 916;
    STFS(R(30) + 800, 1);
    R(4) = FF_SID_WAIT;
    STFS(R(30) + 804, 1);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    STFS(R(30) + 808, 0);
    STFS(R(30) + 812, 0);
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E7838u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E784Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807E7870: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064BE0, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1072, + 1144 (by use) */
static void ff_createModel_7870(GM_CTX) {
    I2_FN(0x807E7870u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, FF_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807E78B4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(28) + 1144);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    R(3) = R(30) + 32;
    NV_R(29, rotl32(R(0), 2) & 0xFFFFFFFCu);
    R(5) = R(30) + 80;
    R(4) = gm_u32(R(3) + R(29));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(29));
    BL(0x807E78DCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(30) + 136;
    gm_set_u32(R(28) + 1004, R(3));
    R(4) = gm_u32(R(4) + R(29));
    R(3) = R(28) + 1004;
    BL(0x807E78F0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1008;
    R(4) = sp + 16;
    R(5) = R(28) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x807E7914u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1008;
    BL(0x807E791Cu, hle_fn_80064BE0);
    R(4) = R(30) + 152;
    R(3) = R(28) + 1004;
    R(4) = gm_u32(R(4) + R(29));
    BL(0x807E792Cu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1072, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x807E7954u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1072);
    R(3) = R(28) + 1076;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(28) + 1008;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x807E7974u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(28) + 1076;
    R(4) = 0;
    R(5) = 0;
    BL(0x807E7984u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    R(4) = 0x80930000u;
    R(3) = R(28) + 1008;
    LFS(1, F_1_6AE4);
    R(4) = R(28) + 1076;
    BL(0x807E7998u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 976;
    BL(0x807E79A0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807E79C0: daFallFire_c::execute (vtable 0x809595D8 + 0x20) */
static void ff_execute(GM_CTX) {
    I2_FN(0x807E79C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807E79E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807E79F0u, hle_fn_2_7A2C0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x807E79FCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807E7A20: daFallFire_c::draw (vtable 0x809595D8 + 0x2C) */
static void ff_draw(GM_CTX) {
    I2_FN(0x807E7A20u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E7A3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807E7A50: daFallFire_c::deleteReady (vtable 0x809595D8 + 0x38) */
static void ff_deleteReady(GM_CTX) {
    return;
}

/* 0x807E7A60: daFallFire_c::doDelete (vtable 0x809595D8 + 0x14) */
static void ff_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807E7A70: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ff_calcModel_7a70(GM_CTX) {
    I2_FN(0x807E7A70u);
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
    BL(0x807E7AC4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807E7AD8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807E7AECu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807E7B00u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807E7B14u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807E7B20u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807E7B2Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x807E7B38u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x807E7B40u, hle_fn_2_7A3B0);
}

/* 0x807E7B60: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ff_e7b60(GM_CTX) {
    I2_FN(0x807E7B60u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x807E7B84u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1132;
    BL(0x807E7B90u, hle_fn_8016F130);
}

/* 0x807E7BB0: not read further (by use): calls fn_801611C0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 4, + 172, + 176, + 180, + 260, + 1120, + 1124, + 1128 */
static void ff_e7bb0(GM_CTX) {
    I2_FN(0x807E7BB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, FF_RO_6A98);
    NV_R(29, R(3));
    LFS(1, R(3) + 1124);
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(3) + 1120);
    FS(1, F(1) - F(0));
    LFS(0, R(3) + AC_POS_X);
    LFS(3, R(3) + 1128);
    FS(2, F(2) - F(0));
    LFS(0, R(3) + AC_POS_Z);
    STFS(sp + 16, 1);
    FS(0, F(3) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 20, 0);
    BL(0x807E7C10u, hle_fn_801611C0);
    NV_R(30, (int16_t)R(3));
    R(0) = gm_u32(R(29) + FB_PARAM);
    R(4) = R(30) - 16384;
    st16(base, (R(29) + AC_ANGLE_Z), R(4));
    R(0) = rotl32(R(0), 2) & 0x4u;
    st16(base, sp + 10, R(3));
    R(4) = R(31) + 88;
    R(3) = sp + 10;
    LFS(31, R(4) + R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 96);
    FS(1, F(0) * F(1));
    BL(0x807E7C44u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(0, F(31) * F(1));
    R(3) = sp + 8;
    STFS(R(29) + AC_SPEED_X, 0);
    st16(base, sp + 8, R(30));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 96);
    FS(1, F(0) * F(1));
    BL(0x807E7C64u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(1, F(31) * F(1));
    LFS(0, R(31) + 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    STFS(R(29) + AC_SPEED_Y, 1);
}

/* 0x807E7CA0: not read further (by use): calls ff_e7d40; fields + 4 */
static void ff_e7ca0(GM_CTX) {
    I2_FN(0x807E7CA0u);
    R(5) = gm_u32(R(4) + 4);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(5) + 96);
        R(3) = R(5);
        R(4) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E7CE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FF_SID_HIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807E7CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPU(R(0), 0x3u) != 0) {
        R(0) = gm_u8(R(4) + 45);
        if (CMPU(R(0), 0x2u) == 0) {
            R(0) = gm_u8(R(3) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(3) + 161, (uint8_t)R(0));
            R(3) = R(31);
            BL(0x807E7D28u, hle_fn_2_7A590);
        }
    }
}

/* 0x807E7D40: probably a sound at a position (startSound / holdSound); calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, Delete__7fBase_cFv (by use) */
static void ff_playSound_7d40(GM_CTX) {
    I2_FN(0x807E7D40u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(6) = 0;
    NV_R(30, R(3));
    R(3) = FF_DATA_94C0;
    R(5) = R(30) + AC_POS_X;
    R(7) = R(30) + AC_SCALE_X;
    BL(0x807E7D74u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = R(30) + AC_POS_X;
    R(3) = FF_DATA_94D0;
    R(7) = R(30) + AC_SCALE_X;
    R(4) = 0;
    R(6) = 0;
    BL(0x807E7D90u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x807E7DA4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1311;
    R(6) = 0;
    BL(0x807E7DB8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(30);
    BL(0x807E7DC0u, hle_Delete__7fBase_cFv);
}

/* 0x807E7DE0: not read further (by use): no calls; fields + 1144, + 1148 */
static void ff_e7de0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1148);
    R(0) = gm_u32(R(3) + 1144);
    R(4) = FF_DATA_9578;
    R(12) = gm_u32(R(12) + 160);
    R(6) = R(3) + 1132;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(8) = R(3) + AC_SCALE_X;
    R(4) = gm_u32(R(4) + R(0));
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1148;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807E7E20: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 1144 (by use) */
static void ff_effect_7e20(GM_CTX) {
    R(0) = gm_u32(R(3) + 1144);
    R(5) = FF_DATA_95C8;
    R(6) = R(3);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = 0;
    R(3) = gm_u32(R(5) + R(0));
    R(5) = R(6) + 172;
    R(6) = 0;
    R(7) = 0;
    hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ctx, base); return;
}

/* 0x807E7E50: daFallFire_c::initializeState_Wait (its StateID's, sinit) */
static void ff_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x807E7E60: daFallFire_c::finalizeState_Wait (its StateID's, sinit) */
static void ff_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807E7E70: daFallFire_c::executeState_Wait (its StateID's, sinit) */
static void ff_executeState_Wait(GM_CTX) {
    I2_FN(0x807E7E70u);
    NV_R(31, R(3));
    R(3) = R(3) + 1120;
    BL(0x807E7E8Cu, PSVECMag_801C14C0);
    R(3) = 0x80930000u;
    LFS(0, F_0_6A98);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FF_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807E7EB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807E7ED0: daFallFire_c::initializeState_Move (its StateID's, sinit) */
static void ff_initializeState_Move(GM_CTX) {
    I2_FN(0x807E7ED0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x807E7EECu, hle_fn_2_7A400);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x807E7F00u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1309;
    R(6) = 0;
    BL(0x807E7F14u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x807E7F30: daFallFire_c::finalizeState_Move (its StateID's, sinit) */
static void ff_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807E7F40: daFallFire_c::executeState_Move (its StateID's, sinit) */
static void ff_executeState_Move(GM_CTX) {
    I2_FN(0x807E7F40u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1076);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1076;
    { ctx->lr = 0x807E7F68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807E7F70u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x807E7F78u, hle_fn_2_7A630);
}

/* 0x807E7F90: daFallFire_c::initializeState_Hit (its StateID's, sinit) */
static void ff_initializeState_Hit(GM_CTX) {
    I2_FN(0x807E7F90u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x807E7FACu, hle_fn_2_7A670);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x807E7FC0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1310;
    R(6) = 0;
    BL(0x807E7FD4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(30);
    BL(0x807E7FDCu, hle_Delete__7fBase_cFv);
}

/* 0x807E8000: daFallFire_c::finalizeState_Hit (its StateID's, sinit) */
static void ff_finalizeState_Hit(GM_CTX) {
    return;
}

/* 0x807E8010: daFallFire_c::executeState_Hit (its StateID's, sinit) */
static void ff_executeState_Hit(GM_CTX) {
    return;
}

/* 0x807E8020: daFallFire_c::dtor (vtable 0x809595D8 + 0x48) */
static void ff_dtor(GM_CTX) {
    I2_FN(0x807E8020u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x47Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x807E8064u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x807E8078u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1076;
    R(4) = -1;
    BL(0x807E8084u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1008;
    R(4) = -1;
    BL(0x807E8090u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x807E809Cu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x807E80A8u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807E80B8u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807E80E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ff_sinit(GM_CTX) {
    I2_FN(0x807E80E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, FF_PROFILE);
    R(3) = R(29) + 672;
    NV_R(27, gm_u32(R(29) + 672));
    R(6) = R(29) + 684;
    R(5) = R(29) + 696;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, FF_BSS_81B0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 780;
    R(10) = gm_u32(R(29) + 684);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 696);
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
    BL(0x807E8164u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, FF_DATA_9778);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x807F0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 31904;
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
    BL(0x807E81CCu, __register_global_object_8076D820);
    R(3) = R(29) + 708;
    R(6) = R(29) + 720;
    R(5) = R(29) + 732;
    NV_R(27, gm_u32(R(29) + 708));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 808;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 720);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 732);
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
    BL(0x807E822Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 31904;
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
    BL(0x807E8288u, __register_global_object_8076D820);
    R(3) = R(29) + 744;
    R(6) = R(29) + 756;
    R(5) = R(29) + 768;
    NV_R(27, gm_u32(R(29) + 744));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 836;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 756);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 768);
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
    BL(0x807E82E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 31904;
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
    BL(0x807E8344u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x807E84E0: the profile's build (FIRE_BLITZ): new daFireBlitz_c, its constructor inlined (the vtable 0x809597E8) */
static void fbz_build(GM_CTX) {
    I2_FN(0x807E84E0u);
    R(3) = 1344;
    BL(0x807E8500u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E8510u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = FBZ_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807E8524u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = 0x80930000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(30) + 1004, R(4));
        LFS(0, F_0_6B08);
        NV_R(29, R(30) + 1044);
        STFS(R(30) + 1020, 0);
        NV_R(31, 0);
        R(3) = R(29);
        gm_set_u32(R(30) + 1024, R(31));
        gm_set_u32(R(30) + 1028, R(31));
        gm_set_u32(R(30) + 1036, R(31));
        gm_set_u32(R(30) + 1040, R(31));
        BL(0x807E855Cu, hle___ct__Q23EGG6EffectFv);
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

/* 0x807E85A0: daFireBlitz_c::create (vtable 0x809597E8 + 0x8) */
static void fbz_create(GM_CTX) {
    I2_FN(0x807E85A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, FBZ_RO_6B08);
    NV_R(30, R(3));
    BL(0x807E85C4u, hle_fn_2_7B020);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(31) + 4;
    R(0) = R(0) & 0x1u;
    R(6) = R(31) + 16;
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
    R(7) = R(31) + 28;
    BL(0x807E85ECu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = R(30) + 732;
    gm_set_u32(R(30) + 572, R(0));
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 40;
    BL(0x807E8604u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x807E860Cu, hle_ActivePhysics_AddToList);
    LFS(1, R(31) + 0);
    R(0) = 4;
    LFS(0, R(31) + 76);
    STFS(R(30) + 208, 1);
    R(3) = R(30) + 916;
    R(4) = FBZ_SID_MOVE;
    STFS(R(30) + 212, 1);
    STFS(R(30) + 216, 1);
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E864Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807E8670: daFireBlitz_c::execute (vtable 0x809597E8 + 0x20) */
static void fbz_execute(GM_CTX) {
    I2_FN(0x807E8670u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807E869Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    NV_R(31, 0x809A0000u);
    R(4) = R(31) - 32064;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E86B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1036);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) - 32064;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E86E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E86FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x807E8704u, hle_fn_2_7B040);
    R(12) = gm_u32(R(30) + 1044);
    R(3) = R(30) + 1044;
    R(6) = R(30) + AC_POS_X;
    R(12) = gm_u32(R(12) + 160);
    R(4) = FBZ_DATA_97BC;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x807E8730u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1040);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x807E8748u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    } else {
        R(3) = R(30);
        BL(0x807E8754u, hle_fn_2_7B0A0);
        gm_set_u32(R(30) + 1040, R(3));
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807E8780: daFireBlitz_c::draw (vtable 0x809597E8 + 0x2C) */
static void fbz_draw(GM_CTX) {
    I2_FN(0x807E8780u);
    { uint32_t ea_ = R(3) + 1004; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E879Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807E87B0: daFireBlitz_c::deleteReady (vtable 0x809597E8 + 0x38) */
static void fbz_deleteReady(GM_CTX) {
    return;
}

/* 0x807E87C0: daFireBlitz_c::doDelete (vtable 0x809597E8 + 0x14) */
static void fbz_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807E87D0: not read further (by use): no calls; fields + 1004 */
static void fbz_e87d0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1004);
    R(4) = R(3) + 976;
    R(5) = 2;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    R(3) = R(3) + 1004;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807E87F0: not read further (by use): no calls; fields + 172, + 176, + 180 */
static void fbz_e87f0(GM_CTX) {
    I2_FN(0x807E87F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(0, F_120_6B58);
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    STFS(R(3) + 1008, 1);
    STFS(R(3) + 1012, 2);
    STFS(R(3) + 1016, 3);
    STFS(R(3) + 1020, 0);
    { uint32_t ea_ = R(3) + 1004; R(12) = ld32(base, ea_); R(3) = ea_; }
    STFS(sp + 8, 1);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E883Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807E8850: not read further (by use): no calls; fields + 172 */
static void fbz_e8850(GM_CTX) {
    R(4) = 0x80430000u;
    LFS(0, R(3) + AC_POS_X);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + 56);
    LFS(2, R(3) + 64);
    cr_fcmp(ctx, 0, F(0), F(1));
    FS(1, F(1) + F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        if (wm_fle(GM_PASS, 0, 1)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x807E8890: daFireBlitz_c::setEatTongue (vtable 0x809597E8 + 0x80) */
static void fbz_setEatTongue(GM_CTX) {
    I2_FN(0x807E8890u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E88B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = FBZ_SID_EATIN;
    ctx->ctr = R(12);
    { ctx->lr = 0x807E88D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807E88F0: not read further (by use): calls fbz_e8a10; fields + 4, + 161 */
static void fbz_e88f0(GM_CTX) {
    I2_FN(0x807E88F0u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(30) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) == 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E8998u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(29) + 45);
            if (CMPU(R(0), 0xFu) != 0) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 1008);
                ctx->ctr = R(12);
                { ctx->lr = 0x807E89B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(4) = R(31);
                    R(5) = 0;
                    R(12) = gm_u32(R(12) + 1012);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807E89DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                R(0) = gm_u8(R(28) + 161);
                R(3) = R(31);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(28) + 161, (uint8_t)R(0));
                BL(0x807E89F0u, hle_fn_2_7B260);
            }
            return;
        }
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E8948u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E896Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(28) + 161);
    R(3) = R(31);
    R(0) = R(0) | 0x2u;
    gm_set_u8(R(28) + 161, (uint8_t)R(0));
    BL(0x807E8980u, hle_fn_2_7B260);
}

/* 0x807E8A10: probably an effect created; calls createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c (by use) */
static void fbz_effect_8a10(GM_CTX) {
    I2_FN(0x807E8A10u);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    NV_R(31, R(3));
    R(3) = FBZ_DATA_97D0;
    R(5) = R(31) + AC_POS_X;
    BL(0x807E8A40u, createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0);
    R(0) = 1;
    gm_set_u32(R(31) + 1036, R(0));
}

/* 0x807E8A60: daFireBlitz_c::initializeState_Move (its StateID's, sinit) */
static void fbz_initializeState_Move(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80930000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = FBZ_RO_6B60;
    LFS(0, F_0_6B08);
    LFS(1, R(5) + R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x807E8A90: daFireBlitz_c::finalizeState_Move (its StateID's, sinit) */
static void fbz_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807E8AA0: daFireBlitz_c::executeState_Move (its StateID's, sinit) */
static void fbz_executeState_Move(GM_CTX) {
    hle_UpdateObjectPosBasedOnSpeedValues_real(ctx, base); return;
}

/* 0x807E8AB0: daFireBlitz_c::initializeState_Vanish (its StateID's, sinit) */
static void fbz_initializeState_Vanish(GM_CTX) {
    I2_FN(0x807E8AB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E8AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 10;
    gm_set_u32(R(31) + 1032, R(0));
}

/* 0x807E8AF0: daFireBlitz_c::finalizeState_Vanish (its StateID's, sinit) */
static void fbz_finalizeState_Vanish(GM_CTX) {
    return;
}

/* 0x807E8B00: daFireBlitz_c::executeState_Vanish (its StateID's, sinit) */
static void fbz_executeState_Vanish(GM_CTX) {
    R(4) = gm_u32(R(3) + 1032);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1032, R(0));
    if ((CR_BIT(ctx, 1))) return;
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x807E8B14: (empty; no StateID or vtable here refers to it) (by use) */
static void fbz_noop_e8b14(GM_CTX) {
    return;
}

/* 0x807E8B20: daFireBlitz_c::initializeState_EatIn (its StateID's, sinit) */
static void fbz_initializeState_EatIn(GM_CTX) {
    return;
}

/* 0x807E8B30: daFireBlitz_c::finalizeState_EatIn (its StateID's, sinit) */
static void fbz_finalizeState_EatIn(GM_CTX) {
    return;
}

/* 0x807E8B40: daFireBlitz_c::executeState_EatIn (its StateID's, sinit) */
static void fbz_executeState_EatIn(GM_CTX) {
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 0x2u) != 0) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = FBZ_SID_EATNOW;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807E8B64: (empty; no StateID or vtable here refers to it) (by use) */
static void fbz_noop_e8b64(GM_CTX) {
    return;
}

/* 0x807E8B70: daFireBlitz_c::initializeState_EatNow (its StateID's, sinit) */
static void fbz_initializeState_EatNow(GM_CTX) {
    return;
}

/* 0x807E8B80: daFireBlitz_c::finalizeState_EatNow (its StateID's, sinit) */
static void fbz_finalizeState_EatNow(GM_CTX) {
    return;
}

/* 0x807E8B90: daFireBlitz_c::executeState_EatNow (its StateID's, sinit) */
static void fbz_executeState_EatNow(GM_CTX) {
    return;
}

/* 0x807E8BA0: daFireBlitz_c::dtor (vtable 0x809597E8 + 0x48) */
static void fbz_dtor(GM_CTX) {
    I2_FN(0x807E8BA0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x414u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x807E8BE4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x807E8BF8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x807E8C04u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x807E8C10u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807E8C20u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807E8C40: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void fbz_sinit(GM_CTX) {
    I2_FN(0x807E8C40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, FBZ_PROFILE);
    R(3) = R(29) + 300;
    NV_R(27, gm_u32(R(29) + 300));
    R(6) = R(29) + 312;
    R(5) = R(29) + 324;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, FBZ_BSS_8270);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 444;
    R(10) = gm_u32(R(29) + 312);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 324);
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
    BL(0x807E8CC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, FBZ_DATA_99E8);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x807F0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 28800;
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
    BL(0x807E8D2Cu, __register_global_object_8076D820);
    R(3) = R(29) + 336;
    R(6) = R(29) + 348;
    R(5) = R(29) + 360;
    NV_R(27, gm_u32(R(29) + 336));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 472;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 348);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 360);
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
    BL(0x807E8D8Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 28800;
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
    BL(0x807E8DE8u, __register_global_object_8076D820);
    R(3) = R(29) + 372;
    R(6) = R(29) + 384;
    R(5) = R(29) + 396;
    NV_R(27, gm_u32(R(29) + 372));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 504;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 384);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 396);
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
    BL(0x807E8E48u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 28800;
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
    BL(0x807E8EA4u, __register_global_object_8076D820);
    R(3) = R(29) + 408;
    R(6) = R(29) + 420;
    R(5) = R(29) + 432;
    NV_R(27, gm_u32(R(29) + 408));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 536;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 420);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 432);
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
    BL(0x807E8F04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 28800;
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
    BL(0x807E8F60u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x807E9100: the profile's build (BROS_FIREBALL): new daFireBall_Bros_c, its constructor inlined (the vtable 0x80959A40) */
static void bf_build(GM_CTX) {
    I2_FN(0x807E9100u);
    R(3) = 1368;
    BL(0x807E9120u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E9130u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = D_80306A20;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807E9144u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = 0x80930000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(30) + 1004, R(4));
        LFS(0, F_0_6B68);
        NV_R(29, R(30) + 1068);
        STFS(R(30) + 1020, 0);
        NV_R(31, 0);
        R(0) = 1;
        R(3) = R(29);
        gm_set_u32(R(30) + 1024, R(31));
        gm_set_u32(R(30) + 1028, R(31));
        gm_set_u32(R(30) + 1032, R(31));
        gm_set_u32(R(30) + 1040, R(31));
        gm_set_u32(R(30) + 1044, R(0));
        gm_set_u32(R(30) + 1064, R(31));
        BL(0x807E9188u, hle___ct__Q23EGG6EffectFv);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = BF_VTABLE;
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(30) + 96, R(3));
    }
    R(3) = R(30);
}

/* 0x807E91E0: (empty; no StateID or vtable here refers to it) (by use) */
static void bf_noop_e91e0(GM_CTX) {
    return;
}

/* 0x807E91F0: (empty; no StateID or vtable here refers to it) (by use) */
static void bf_noop_e91f0(GM_CTX) {
    return;
}

/* 0x807E9200: not read further (by use): no calls */
static void bf_e9200(GM_CTX) {
    R(6) = 0x809A0000u;
    R(0) = 6;
    R(3) = gm_u32(BF_BSS_8370);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (v_ >> 31); }
    R(5) = R(3) + 1;
    gm_set_u32(R(6) - 31888, R(5));
    R(3) = rotl32(R(5), 1) & 0x1u;
    { uint64_t t_ = (uint64_t)(~R(5)) + (R(0)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    { uint64_t t_ = (uint64_t)(R(4)) + (R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
}

/* 0x807E9230: not read further (by use): no calls; fields + 4 */
static void bf_e9230(GM_CTX) {
    R(7) = gm_u32(R(3) + FB_PARAM);
    R(8) = BF_RO_6B68;
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    R(0) = rotl32(R(7), 2) & 0x4u;
    LFS(2, F_M4);
    R(4) = R(8) + 40;
    LFS(3, F_M0_4375);
    R(5) = R(7) & 0x1u;
    LFS(4, R(4) + R(0));
    LFS(1, R(8) + 48);
    LFS(0, R(8) + 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(5));
    STFS(R(3) + AC_ACCEL_Y, 3);
    STFS(R(3) + AC_MAX_FALL_SPEED, 2);
    STFS(R(3) + AC_SPEED_X, 4);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
    R(3) = 1;
}

/* 0x807E9290: not read further (by use): no calls; fields + 1068 */
static void bf_e9290(GM_CTX) {
    R(12) = gm_u32(R(3) + 1068);
    R(4) = BF_DATA_9A2C;
    R(6) = R(3) + AC_POS_X;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1068;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807E92C0: not read further (by use): calls checkFoot__5dBc_cFv, check__5dRc_cFUlUlUl, checkWall__5dBc_cFPf, checkHead__5dBc_cFUl; fields + 628 */
static void bf_e92c0(GM_CTX) {
    I2_FN(0x807E92C0u);
    NV_R(31, R(3));
    R(3) = R(3) + 492;
    BL(0x807E92DCu, checkFoot__5dBc_cFv_8006DB30);
    R(4) = R(3);
    R(3) = R(31) + 732;
    R(5) = 0;
    R(6) = 0;
    BL(0x807E92F0u, hle_check__5dRc_cFUlUlUl);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) | 0x8000u;
        gm_set_u32(R(31) + 628, R(0));
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807E9310u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807E931Cu, checkHead__5dBc_cFUl_8006EF40);
    R(3) = gm_u32(R(31) + 628);
}

/* 0x807E9340: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList */
static void bf_e9340(GM_CTX) {
    I2_FN(0x807E9340u);
    R(5) = BF_RO_6B6C;
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = R(3) + 328;
    BL(0x807E9368u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x807E9370u, hle_ActivePhysics_AddToList);
}

/* 0x807E9390: not read further (by use): no calls; fields + 840 */
static void bf_e9390(GM_CTX) {
    GM_FN(0x807E9390u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = BF_RO_6B68;
    R(8) = 0;
    R(7) = gm_u8(R(3) + 840);
    if (CMPU(R(7), R(5)) == 0) {
        R(8) = 1;
    }
    R(0) = 0x43300000u;
    R(5) = D_8042C1A0;
    LFS(0, R(6) + 0);
    R(5) = gm_u8(R(5) + R(7));
    R(7) = rotl32(R(8), 2) & 0x3FCu;
    gm_set_u32(sp + 8, R(0));
    R(4) = rotl32(R(4), 3) & 0x7F8u;
    R(0) = (int8_t)R(5);
    { uint32_t ea_ = (R(6) + 136); FU(2) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    R(0) = R(7) + R(4);
    R(5) = R(6) + 96;
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    R(4) = R(6) + 56;
    LFS(3, R(5) + R(0));
    FS(2, F(1) - F(2));
    LFS(1, R(4) + R(0));
    STFS(R(3) + 236, 3);
    FS(1, F(2) * F(1));
    STFS(R(3) + 240, 0);
    STFS(R(3) + 232, 1);
}

/* 0x807E9420: probably a sound at a position (startSound / holdSound); calls fn_80096300, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, fn_80040EC0; fields + 4, + 161 (by use) */
static void bf_playSound_9420(GM_CTX) {
    I2_FN(0x807E9420u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(31) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E951Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(29) + 45);
            if (CMPU(R(0), 0xFu) != 0) {
                LFS(1, R(30) + 176);
                R(3) = R(28);
                BL(0x807E9534u, hle_fn_80096300);
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 1008);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807E9550u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) == 0) {
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(4) = R(30);
                        R(5) = 0;
                        R(12) = gm_u32(R(12) + 1012);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x807E9574u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 980);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807E9588u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = 0x80430000u;
                        R(3) = sp + 8;
                        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                        R(4) = R(30) + 172;
                        BL(0x807E95A4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(31);
                        R(5) = sp + 8;
                        R(4) = 616;
                        R(6) = 0;
                        BL(0x807E95B8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    }
                    R(0) = gm_u8(R(28) + 161);
                    R(3) = R(30);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(28) + 161, (uint8_t)R(0));
                    BL(0x807E95CCu, fn_80040EC0);
                }
            }
            return;
        }
        return;
    }
    LFS(1, R(30) + 176);
    BL(0x807E946Cu, hle_fn_80096300);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E9488u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E94ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 980);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E94C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + 172;
        BL(0x807E94DCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 616;
        R(6) = 0;
        BL(0x807E94F0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    R(0) = gm_u8(R(28) + 161);
    R(3) = R(30);
    R(0) = R(0) | 0x2u;
    gm_set_u8(R(28) + 161, (uint8_t)R(0));
    BL(0x807E9504u, fn_80040EC0);
}

/* 0x807E95F0: daFireBall_Bros_c::doDelete (vtable 0x80959A40 + 0x14) */
static void bf_doDelete(GM_CTX) {
    R(5) = 0x809A0000u;
    R(4) = gm_u32(BF_BSS_8370);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(5) - 31888, R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u32(R(5) - 31888, R(0));
    }
    fn_80040DD0(ctx, base); return;
}

/* 0x807E9610: a tail call to fn_800412B0 (no StateID or vtable here refers to it) (by use) */
static void bf_thunk_e9610(GM_CTX) {
    fn_800412B0(ctx, base); return;
}

/* 0x807E9620: a tail call to fn_800412C0 (no StateID or vtable here refers to it) (by use) */
static void bf_thunk_e9620(GM_CTX) {
    fn_800412C0(ctx, base); return;
}

/* 0x807E9630: not read further (by use): calls fn_8006CE70, UpdateObjectPosBasedOnSpeedValues_real, bf_e92c0, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, fn_80040EC0 ..; fields + 628, + 840 */
static void bf_e9630(GM_CTX) {
    I2_FN(0x807E9630u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x807E964Cu, hle_fn_8006CE70);
    R(3) = R(30);
    BL(0x807E9654u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x807E965Cu, hle_fn_2_7BB10);
    R(3) = 0x3C200000u;
    R(4) = gm_u32(R(30) + 628);
    R(0) = R(3) - 8129;
    R(0) = R(4) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x3C000000u;
        R(0) = (rotl32(R(4), 0) & 0x3Fu) | (R(0) & ~0x3Fu);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(30) + AC_POS_X;
            BL(0x807E9690u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 616;
            R(6) = 0;
            BL(0x807E96A4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(3) = R(30);
            BL(0x807E96ACu, fn_80040EC0);
        } else {
            R(3) = R(30) + 492;
            BL(0x807E96B8u, isFoot__5dBc_cFv_80070CB0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30) + 492;
                BL(0x807E96C8u, getFootAttr__5dBc_cFv_80070720);
                R(0) = R(3) & 0xFFFFu;
                if (CMPU(R(0), 0x3u) != 0) {
                    R(4) = gm_u8(R(30) + 840);
                    R(3) = R(30) + 492;
                    BL(0x807E96E0u, getSakaAngle__5dBc_cFUc_800708C0);
                    R(0) = (int16_t)R(3);
                    if (CMPS(R(0), 11542) >= 0) {
                        R(4) = 0x80430000u;
                        R(3) = sp + 8;
                        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                        R(4) = R(30) + AC_POS_X;
                        BL(0x807E9700u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(31);
                        R(5) = sp + 8;
                        R(4) = 616;
                        R(6) = 0;
                        BL(0x807E9714u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                        R(3) = R(30);
                        BL(0x807E971Cu, fn_80040EC0);
                    } else {
                        R(3) = R(30) + 492;
                        BL(0x807E9728u, getSakaDir__5dBc_cFv_800707E0);
                        NV_R(31, R(3) & 0xFFu);
                        R(3) = R(30) + 492;
                        BL(0x807E9734u, getSakaType__5dBc_cFv_80070760);
                        R(4) = R(3) & 0xFFu;
                        R(3) = R(30);
                        R(5) = R(31);
                        BL(0x807E9744u, hle_fn_2_7BBE0);
                    }
                }
            }
        }
    }
}

/* 0x807E9760: daFireBall_Bros_c::setEatTongueOff (vtable 0x80959A40 + 0x84) */
static void bf_setEatTongueOff(GM_CTX) {
    fn_80040EC0(ctx, base); return;
}

/* 0x807E9770: not read further (by use): no calls */
static void bf_e9770(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_120_6BF8);
}

/* 0x807E9780: (empty; no StateID or vtable here refers to it) (by use) */
static void bf_noop_e9780(GM_CTX) {
    return;
}

/* 0x807E9790: daFireBall_Bros_c::dtor (vtable 0x80959A40 + 0x48) */
static void bf_dtor(GM_CTX) {
    I2_FN(0x807E9790u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x42Cu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x807E97D8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x807E97ECu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 976;
        R(4) = -1;
        BL(0x807E97F8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x807E9804u, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807E9814u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807E9840: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bf_sinit(GM_CTX) {
    I2_FN(0x807E9840u);
    gptr sp = gm_frame_sp;
    R(12) = BF_PROFILE;
    R(5) = R(12) + 372;
    R(4) = R(12) + 384;
    R(3) = R(12) + 396;
    NV_R(30, R(12) + 408);
    R(11) = gm_u32(R(12) + 372);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 384);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 396);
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
    BL(0x807E98C0u, hle_fn_2_7C280);
    NV_R(29, 0x809A0000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) - 31872;
    BL(0x807E98D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 31872;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = BF_DATA_9BD8;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_807E99D0;
    R(8) = gm_u32(sp + 8);
    R(5) = BF_BSS_8374;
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
    gm_set_u32(R(29) - 31872, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x807E9944u, __register_global_object_8076D820);
}

/* 0x807E9A30: not read further (by use): no calls */
static void bf_e9a30(GM_CTX) {
    R(3) = D_80353F0C;
}

/* 0x807E9D20: the profile's build (PAKKUN_FIREBALL): new daFireBall_Pakkun_c, its constructor inlined (the vtable 0x80959C60) */
static void pf_build(GM_CTX) {
    I2_FN(0x807E9D20u);
    R(3) = 1376;
    BL(0x807E9D40u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E9D50u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = D_80306A20;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807E9D64u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = 0x80930000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(30) + 1004, R(4));
        LFS(0, F_0_6C00);
        NV_R(29, R(30) + 1068);
        STFS(R(30) + 1020, 0);
        NV_R(31, 0);
        R(0) = 1;
        R(3) = R(29);
        gm_set_u32(R(30) + 1024, R(31));
        gm_set_u32(R(30) + 1028, R(31));
        gm_set_u32(R(30) + 1032, R(31));
        gm_set_u32(R(30) + 1040, R(31));
        gm_set_u32(R(30) + 1044, R(0));
        gm_set_u32(R(30) + 1064, R(31));
        BL(0x807E9DA8u, hle___ct__Q23EGG6EffectFv);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = PF_VTABLE;
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(30) + 96, R(3));
    }
    R(3) = R(30);
}

/* 0x807E9E00: (empty; no StateID or vtable here refers to it) (by use) */
static void pf_noop_e9e00(GM_CTX) {
    return;
}

/* 0x807E9E10: (empty; no StateID or vtable here refers to it) (by use) */
static void pf_noop_e9e10(GM_CTX) {
    return;
}

/* 0x807E9E20: not read further (by use): no calls */
static void pf_e9e20(GM_CTX) {
    R(6) = 0x809A0000u;
    R(0) = 12;
    R(3) = gm_u32(PF_BSS_83B8);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (v_ >> 31); }
    R(5) = R(3) + 1;
    gm_set_u32(R(6) - 31816, R(5));
    R(3) = rotl32(R(5), 1) & 0x1u;
    { uint64_t t_ = (uint64_t)(~R(5)) + (R(0)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    { uint64_t t_ = (uint64_t)(R(4)) + (R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
}

/* 0x807E9E50: not read further (by use): calls getPlayer__9daPyMng_cFi, Actor_GetVec3WithValuesAdded, normalise__Q23EGG8Vector2fFv; fields + 4, + 172, + 176 */
static void pf_e9e50(GM_CTX) {
    I2_FN(0x807E9E50u);
    gptr sp = gm_frame_sp;
    R(8) = PF_BSS_83B8;
    NV_R(31, PF_RO_6C00);
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(5), 20) & 0x1u;
    CR0(ctx, R(0));
    R(4) = R(5) & 0x7u;
    R(0) = rotl32(R(5), 24) & 0x1u;
    R(7) = rotl32(R(5), 28) & 0x3u;
    gm_set_u32(R(3) + 1368, R(4));
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    gm_set_u32(R(3) + 1372, R(7));
    int skip_11 = 0;
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, rotl32(R(5), 16) & 0x3u);
        R(3) = R(29);
        BL(0x807E9EB0u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(28, R(3));
        if (CR_BIT(ctx, 2)) {
            skip_11 = 1;
        }
        if (!skip_11) {
            R(3) = 0x80430000u;
            R(0) = 1;
            R(3) = gm_u8(R(3) - 25432);
            { uint32_t s_ = R(29) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                skip_11 = 1;
            }
            if (!skip_11) {
                R(4) = R(28);
                R(3) = sp + 28;
                BL(0x807E9EE0u, hle_Actor_GetVec3WithValuesAdded);
                LFS(1, sp + 28);
                R(4) = R(28);
                LFS(0, R(30) + AC_POS_X);
                R(3) = sp + 16;
                FS(0, F(1) - F(0));
                STFS(sp + 8, 0);
                BL(0x807E9EFCu, hle_Actor_GetVec3WithValuesAdded);
                LFS(1, sp + 20);
                R(3) = sp + 8;
                LFS(0, R(30) + AC_POS_Y);
                FS(0, F(1) - F(0));
                STFS(sp + 12, 0);
                BL(0x807E9F14u, hle_normalise__Q23EGG8Vector2fFv);
                LFS(1, R(31) + 88);
                LFS(0, sp + 8);
                FS(0, F(1) * F(0));
                STFS(R(30) + AC_SPEED_X, 0);
                LFS(0, sp + 12);
                FS(0, F(1) * F(0));
                STFS(R(30) + AC_SPEED_Y, 0);
                skip_11 = 1;
            }
        }
    }
    if (!skip_11) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
        int skip_8 = 0;
        int skip_9 = 0;
        int skip_10 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(4), 3) == 0) {
                skip_8 = 1;
            }
            if (!skip_8) {
                if (CMPS(R(4), 1) == 0) {
                    skip_9 = 1;
                }
                if (!skip_9) skip_10 = 1;
            }
        }
        if (!skip_10) {
            if (!skip_9) {
                if (!skip_8) {
                    R(5) = rotl32(R(7), 3) & 0xFFFFFFF8u;
                    R(4) = R(8) + 72;
                    LFS(0, R(4) + R(5));
                    R(0) = R(0) ^ 0x1u;
                    STFS(R(3) + 232, 0);
                    R(4) = R(4) + R(5);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(5) = R(31) + 8;
                    LFS(1, R(5) + R(0));
                    LFS(0, R(4) + 4);
                    FS(0, F(1) * F(0));
                    STFS(R(3) + 236, 0);
                    skip_11 = 1;
                }
                if (!skip_11) {
                    R(6) = rotl32(R(7), 3) & 0xFFFFFFF8u;
                    R(4) = R(8) + 104;
                    LFS(0, R(4) + R(6));
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    STFS(R(3) + 232, 0);
                    R(5) = R(31) + 8;
                    R(4) = R(4) + R(6);
                    LFS(1, R(5) + R(0));
                    LFS(0, R(4) + 4);
                    FS(0, F(1) * F(0));
                    STFS(R(3) + 236, 0);
                    skip_11 = 1;
                }
            }
            if (!skip_11) {
                R(0) = R(0) ^ 0x1u;
                R(5) = R(31) + 8;
                R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(4) = R(8) + 40;
                R(0) = rotl32(R(7), 3) & 0xFFFFFFF8u;
                LFS(1, R(5) + R(6));
                LFS(0, R(4) + R(0));
                R(4) = R(4) + R(0);
                FS(0, F(1) * F(0));
                STFS(R(3) + 232, 0);
                LFS(0, R(4) + 4);
                STFS(R(3) + 236, 0);
                skip_11 = 1;
            }
        }
        if (!skip_11) {
            R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(31) + 8;
            R(0) = rotl32(R(7), 3) & 0xFFFFFFF8u;
            R(5) = R(8) + 8;
            LFS(1, R(4) + R(6));
            R(4) = R(5) + R(0);
            LFS(0, R(5) + R(0));
            FS(0, F(1) * F(0));
            STFS(R(3) + 232, 0);
            LFS(0, R(4) + 4);
            STFS(R(3) + 236, 0);
        }
    }
    LFS(0, R(31) + 0);
    R(0) = 14;
    STFS(R(30) + AC_SPEED_Z, 0);
    R(3) = 1;
    STFS(R(30) + AC_ACCEL_Y, 0);
    STFS(R(30) + AC_MAX_FALL_SPEED, 0);
    gm_set_u32(R(30) + 1364, R(0));
}

/* 0x807EA050: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void pf_ea050(GM_CTX) {
    I2_FN(0x807EA050u);
    R(7) = PF_RO_6C00;
    R(5) = R(7) + 16;
    NV_R(31, R(3));
    R(6) = R(7) + 28;
    R(7) = R(7) + 40;
    R(4) = R(31);
    R(3) = R(3) + 492;
    BL(0x807EA084u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = R(31) + 732;
    gm_set_u32(R(31) + 572, R(0));
}

/* 0x807EA0A0: not read further (by use): no calls; fields + 1364 */
static void pf_ea0a0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1364);
    if (CMPS(R(0), 0) <= 0) return;
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1364, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(4) = 0x80930000u;
    LFS(0, F_1964);
    STFS(R(3) + 180, 0);
}

/* 0x807EA0D0: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 4 */
static void pf_ea0d0(GM_CTX) {
    I2_FN(0x807EA0D0u);
    R(5) = PF_RO_6C34;
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = R(3) + 328;
    BL(0x807EA0F8u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x807EA100u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80930000u;
        LFS(0, F_6);
        STFS(R(31) + 364, 0);
        STFS(R(31) + 368, 0);
    }
}

/* 0x807EA130: not read further (by use): no calls; fields + 4 */
static void pf_ea130(GM_CTX) {
    I2_FN(0x807EA130u);
    gptr sp = gm_frame_sp;
    R(5) = PF_RO_6C68;
    R(6) = R(3) + AC_POS_X;
    R(4) = PF_DATA_9C4C;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(8) = sp + 8;
    R(7) = 0;
    R(0) = rotl32(R(0), 14) & 0x4u;
    LFS(0, R(5) + R(0));
    R(5) = 0;
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 1068; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EA184u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807EA1A0: probably a sound at a position (startSound / holdSound); calls fn_80096300, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, fn_80040EC0; fields + 4, + 161 (by use) */
static void pf_playSound_a1a0(GM_CTX) {
    I2_FN(0x807EA1A0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(31) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x807EA29Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            if (CMPU(R(0), 0x4u) < 0) {
                R(0) = gm_u8(R(29) + 45);
                if (CMPU(R(0), 0xFu) != 0) {
                    LFS(1, R(30) + 176);
                    R(3) = R(28);
                    BL(0x807EA2C0u, hle_fn_80096300);
                    if (CMPS(R(3), 0) == 0) {
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 1008);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x807EA2DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        if (CMPS(R(3), 0) == 0) {
                            R(12) = gm_u32(R(31) + 96);
                            R(3) = R(31);
                            R(4) = R(30);
                            R(5) = 0;
                            R(12) = gm_u32(R(12) + 1012);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x807EA300u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 980);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x807EA314u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        if (CMPS(R(3), 0) != 0) {
                            R(4) = 0x80430000u;
                            R(3) = sp + 8;
                            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                            R(4) = R(30) + 172;
                            BL(0x807EA330u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                            R(3) = R(31);
                            R(5) = sp + 8;
                            R(4) = 616;
                            R(6) = 0;
                            BL(0x807EA344u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                        }
                        R(0) = gm_u8(R(28) + 161);
                        R(3) = R(30);
                        R(0) = R(0) | 0x2u;
                        gm_set_u8(R(28) + 161, (uint8_t)R(0));
                        BL(0x807EA358u, fn_80040EC0);
                    }
                }
            }
            return;
        }
        return;
    }
    LFS(1, R(30) + 176);
    BL(0x807EA1ECu, hle_fn_80096300);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EA208u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x807EA22Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 980);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EA240u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + 172;
        BL(0x807EA25Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 616;
        R(6) = 0;
        BL(0x807EA270u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    R(0) = gm_u8(R(28) + 161);
    R(3) = R(30);
    R(0) = R(0) | 0x2u;
    gm_set_u8(R(28) + 161, (uint8_t)R(0));
    BL(0x807EA284u, fn_80040EC0);
}

/* 0x807EA380: daFireBall_Pakkun_c::doDelete (vtable 0x80959C60 + 0x14) */
static void pf_doDelete(GM_CTX) {
    R(5) = 0x809A0000u;
    R(4) = gm_u32(PF_BSS_83B8);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(5) - 31816, R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u32(R(5) - 31816, R(0));
    }
    fn_80040DD0(ctx, base); return;
}

/* 0x807EA3A0: not read further (by use): calls checkFoot__5dBc_cFv, checkWall__5dBc_cFPf, checkHead__5dBc_cFUl; fields + 628 */
static void pf_ea3a0(GM_CTX) {
    I2_FN(0x807EA3A0u);
    NV_R(31, R(3));
    R(3) = R(3) + 492;
    BL(0x807EA3BCu, checkFoot__5dBc_cFv_8006DB30);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807EA3C8u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807EA3D4u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = gm_u32(R(31) + 628);
}

/* 0x807EA3F0: not read further (by use): calls isFoot__5dBc_cFv, getFootAttr__5dBc_cFv; fields + 628 */
static void pf_ea3f0(GM_CTX) {
    I2_FN(0x807EA3F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 628);
    R(0) = R(0) & 0x200000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 492;
        BL(0x807EA418u, isFoot__5dBc_cFv_80070CB0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
        R(3) = gm_u32(R(31) + 628);
        R(0) = R(3) & 0x3C000000u;
        R(0) = (rotl32(R(3), 0) & 0x3Fu) | (R(0) & ~0x3Fu);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = R(31) + 492;
    BL(0x807EA448u, getFootAttr__5dBc_cFv_80070720);
    R(0) = R(3) & 0xFFFFu;
    if (CMPU(R(0), 0x3u) == 0) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x807EA480: not read further (by use): no calls; fields + 4 */
static void pf_ea480(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80930000u;
        LFS(1, F_200);
        return;
    }
    R(3) = 0x80930000u;
    LFS(1, F_120_6C74);
}

/* 0x807EA4B0: a tail call to fn_800412B0 (no StateID or vtable here refers to it) (by use) */
static void pf_thunk_ea4b0(GM_CTX) {
    fn_800412B0(ctx, base); return;
}

/* 0x807EA4C0: a tail call to fn_800412C0 (no StateID or vtable here refers to it) (by use) */
static void pf_thunk_ea4c0(GM_CTX) {
    fn_800412C0(ctx, base); return;
}

/* 0x807EA4D0: not read further (by use): calls UpdateObjectPosBasedOnSpeedValues_real, pf_ea3a0, pf_ea3f0, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, fn_80040EC0 */
static void pf_ea4d0(GM_CTX) {
    I2_FN(0x807EA4D0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x807EA4ECu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x807EA4F4u, hle_fn_2_7CBF0);
    R(3) = R(30);
    BL(0x807EA4FCu, hle_fn_2_7CC40);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x807EA518u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 616;
        R(6) = 0;
        BL(0x807EA52Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = R(30);
        BL(0x807EA534u, fn_80040EC0);
    }
}

/* 0x807EA550: daFireBall_Pakkun_c::dtor (vtable 0x80959C60 + 0x48) */
static void pf_dtor(GM_CTX) {
    I2_FN(0x807EA550u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x42Cu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x807EA598u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x807EA5ACu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 976;
        R(4) = -1;
        BL(0x807EA5B8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x807EA5C4u, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807EA5D4u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807EA600: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void pf_sinit(GM_CTX) {
    I2_FN(0x807EA600u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(26, PF_PROFILE);
    R(6) = PF_RO_6C00;
    R(11) = gm_u32(R(26) + 372);
    NV_R(31, PF_BSS_83B8);
    LFS(8, R(6) + 120);
    R(5) = R(26) + 372;
    R(4) = R(26) + 384;
    NV_R(27, R(31) + 8);
    NV_R(29, R(31) + 40);
    LFS(6, R(6) + 128);
    NV_R(28, R(31) + 72);
    R(12) = R(31) + 104;
    LFS(7, R(6) + 124);
    LFS(5, R(6) + 132);
    R(3) = R(26) + 396;
    LFS(4, R(6) + 136);
    NV_R(30, R(26) + 408);
    LFS(3, R(6) + 140);
    LFS(2, R(6) + 144);
    LFS(1, R(6) + 148);
    LFS(0, R(6) + 152);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(26) + 384);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(26) + 396);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    STFS(R(31) + 8, 8);
    STFS(R(27) + 4, 7);
    STFS(R(27) + 8, 8);
    STFS(R(27) + 12, 8);
    STFS(R(27) + 16, 6);
    STFS(R(27) + 20, 5);
    STFS(R(27) + 24, 6);
    STFS(R(27) + 28, 4);
    STFS(R(31) + 40, 8);
    STFS(R(29) + 4, 8);
    STFS(R(29) + 8, 8);
    STFS(R(29) + 12, 7);
    STFS(R(29) + 16, 6);
    STFS(R(29) + 20, 4);
    STFS(R(29) + 24, 6);
    STFS(R(29) + 28, 5);
    STFS(R(31) + 72, 7);
    STFS(R(28) + 4, 8);
    STFS(R(28) + 8, 3);
    STFS(R(28) + 12, 8);
    STFS(R(28) + 16, 5);
    STFS(R(28) + 20, 6);
    STFS(R(28) + 24, 2);
    STFS(R(28) + 28, 6);
    STFS(R(31) + 104, 8);
    STFS(R(12) + 4, 8);
    STFS(R(12) + 8, 1);
    STFS(R(12) + 12, 8);
    STFS(R(12) + 16, 4);
    STFS(R(12) + 20, 6);
    STFS(R(12) + 24, 0);
    STFS(R(12) + 28, 6);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x807EA73Cu, hle_fn_2_7D0E0);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(31) + 148;
    BL(0x807EA74Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(31) + 148;
    NV_R(29, gm_u32(sp + 32));
    NV_R(30, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = PF_DATA_9DFC;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_807EA830;
    R(9) = gm_u32(sp + 28);
    R(5) = R(31) + 136;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(30));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(31) + 148, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x807EA7B8u, __register_global_object_8076D820);
    R(11) = sp + 80;
}

/* 0x807EA890: not read further (by use): no calls */
static void pf_ea890(GM_CTX) {
    R(3) = D_80353F0C;
}

/* 0x807EAB80: the profile's build (AC_FLAGON): new daFlagObj_c, its constructor inlined (the vtable 0x80959EC0) */
static void fl_build(GM_CTX) {
    I2_FN(0x807EAB80u);
    R(3) = 1016;
    BL(0x807EAB98u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807EABA8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = FL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807EABD0: the profile's build (AC_4SWICHAND): new daFlagObj_c, as 0x807EAB80's (the same code) */
static void fl_build_4swichand(GM_CTX) {
    I2_FN(0x807EABD0u);
    R(3) = 1016;
    BL(0x807EABE8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807EABF8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = FL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807EAC20: the profile's build (AC_4SWICHOR): new daFlagObj_c, as 0x807EAB80's (the same code) */
static void fl_build_4swichor(GM_CTX) {
    I2_FN(0x807EAC20u);
    R(3) = 1016;
    BL(0x807EAC38u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807EAC48u, __ct__13dActorState_cFv_80066FC0);
        R(3) = FL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807EAC70: the profile's build (AC_RANDSWICH): new daFlagObj_c, as 0x807EAB80's (the same code) */
static void fl_build_randswich(GM_CTX) {
    I2_FN(0x807EAC70u);
    R(3) = 1016;
    BL(0x807EAC88u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807EAC98u, __ct__13dActorState_cFv_80066FC0);
        R(3) = FL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807EACC0: the profile's build (AC_CHNGESWICH): new daFlagObj_c, as 0x807EAB80's (the same code) */
static void fl_build_chngeswich(GM_CTX) {
    I2_FN(0x807EACC0u);
    R(3) = 1016;
    BL(0x807EACD8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807EACE8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = FL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807EAD10: the profile's build (AC_IFSWICH): new daFlagObj_c, as 0x807EAB80's (the same code) */
static void fl_build_ifswich(GM_CTX) {
    I2_FN(0x807EAD10u);
    R(3) = 1016;
    BL(0x807EAD28u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807EAD38u, __ct__13dActorState_cFv_80066FC0);
        R(3) = FL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807EAD60: the profile's build (AC_RNSWICH): new daFlagObj_c, as 0x807EAB80's (the same code) */
static void fl_build_rnswich(GM_CTX) {
    I2_FN(0x807EAD60u);
    R(3) = 1016;
    BL(0x807EAD78u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807EAD88u, __ct__13dActorState_cFv_80066FC0);
        R(3) = FL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807EADB0: daFlagObj_c::create (vtable 0x80959EC0 + 0x8) */
static void fl_create(GM_CTX) {
    I2_FN(0x807EADB0u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80430000u;
    R(0) = 0;
    R(4) = R(7) - 25320;
    NV_R(31, FL_BSS_8480);
    NV_R(30, R(3));
    R(9) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(R(3) + 992, R(9));
    R(6) = ld16(base, (R(3) + FB_PROF_NAME));
    gm_set_u32(R(3) + 980, R(0));
    cr_cmp_u(ctx, 0, R(6), 0x41u);
    gm_set_u32(R(3) + 976, R(0));
    gm_set_u32(R(3) + 988, R(0));
    gm_set_u32(R(3) + 984, R(0));
    R(4) = gm_u8(R(4) + 1);
    R(5) = R(4) - 1;
    gm_set_u8(R(3) + 1004, (uint8_t)R(5));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(7) - 25320);
        if (CMPS(R(3), 0) != 0) {
            R(5) = R(3) - 1;
            R(4) = 1;
            R(3) = 0;
            BL(0x807EAE2Cu, hle___shl2i);
            R(0) = gm_u32(R(30) + 976);
            R(5) = gm_u32(R(30) + 980);
            R(0) = R(0) | R(3);
            gm_set_u32(R(30) + 976, R(0));
            R(0) = R(5) | R(4);
            gm_set_u32(R(30) + 980, R(0));
        }
        R(0) = gm_u32(R(30) + 992);
        R(3) = rotl32(R(0), 8) & 0xFFu;
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(3) - 1;
            R(4) = 1;
            R(3) = 0;
            BL(0x807EAE60u, hle___shl2i);
            R(0) = gm_u32(R(30) + 976);
            R(5) = gm_u32(R(30) + 980);
            R(0) = R(0) | R(3);
            gm_set_u32(R(30) + 976, R(0));
            R(0) = R(5) | R(4);
            gm_set_u32(R(30) + 980, R(0));
        }
        R(0) = gm_u32(R(30) + 992);
        R(3) = rotl32(R(0), 16) & 0xFFu;
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(3) - 1;
            R(4) = 1;
            R(3) = 0;
            BL(0x807EAE94u, hle___shl2i);
            R(0) = gm_u32(R(30) + 976);
            R(5) = gm_u32(R(30) + 980);
            R(0) = R(0) | R(3);
            gm_set_u32(R(30) + 976, R(0));
            R(0) = R(5) | R(4);
            gm_set_u32(R(30) + 980, R(0));
        }
        R(0) = gm_u32(R(30) + 992);
        R(3) = rotl32(R(0), 24) & 0xFFu;
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(3) - 1;
            R(4) = 1;
            R(3) = 0;
            BL(0x807EAEC8u, hle___shl2i);
            R(0) = gm_u32(R(30) + 976);
            R(5) = gm_u32(R(30) + 980);
            R(0) = R(0) | R(3);
            gm_set_u32(R(30) + 976, R(0));
            R(0) = R(5) | R(4);
            gm_set_u32(R(30) + 980, R(0));
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 80;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807EAEF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    if (CMPU(R(6), 0x42u) == 0) {
        R(3) = gm_u8(R(7) - 25320);
        if (CMPS(R(3), 0) != 0) {
            R(5) = R(3) - 1;
            R(4) = 1;
            R(3) = 0;
            BL(0x807EAF20u, hle___shl2i);
            R(0) = gm_u32(R(30) + 976);
            R(5) = gm_u32(R(30) + 980);
            R(0) = R(0) | R(3);
            gm_set_u32(R(30) + 976, R(0));
            R(0) = R(5) | R(4);
            gm_set_u32(R(30) + 980, R(0));
        }
        R(0) = gm_u32(R(30) + 992);
        R(3) = rotl32(R(0), 8) & 0xFFu;
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(3) - 1;
            R(4) = 1;
            R(3) = 0;
            BL(0x807EAF54u, hle___shl2i);
            R(0) = gm_u32(R(30) + 976);
            R(5) = gm_u32(R(30) + 980);
            R(0) = R(0) | R(3);
            gm_set_u32(R(30) + 976, R(0));
            R(0) = R(5) | R(4);
            gm_set_u32(R(30) + 980, R(0));
        }
        R(0) = gm_u32(R(30) + 992);
        R(3) = rotl32(R(0), 16) & 0xFFu;
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(3) - 1;
            R(4) = 1;
            R(3) = 0;
            BL(0x807EAF88u, hle___shl2i);
            R(0) = gm_u32(R(30) + 976);
            R(5) = gm_u32(R(30) + 980);
            R(0) = R(0) | R(3);
            gm_set_u32(R(30) + 976, R(0));
            R(0) = R(5) | R(4);
            gm_set_u32(R(30) + 980, R(0));
        }
        R(0) = gm_u32(R(30) + 992);
        R(3) = rotl32(R(0), 24) & 0xFFu;
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(3) - 1;
            R(4) = 1;
            R(3) = 0;
            BL(0x807EAFBCu, hle___shl2i);
            R(0) = gm_u32(R(30) + 976);
            R(5) = gm_u32(R(30) + 980);
            R(0) = R(0) | R(3);
            gm_set_u32(R(30) + 976, R(0));
            R(0) = R(5) | R(4);
            gm_set_u32(R(30) + 980, R(0));
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 144;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807EAFECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    if (CMPU(R(6), 0x43u) == 0) {
        R(0) = 255;
        gm_set_u8(R(3) + 1008, (uint8_t)R(0));
        gm_set_u8(R(3) + 1007, (uint8_t)R(0));
        gm_set_u8(R(3) + 1006, (uint8_t)R(0));
        gm_set_u8(R(3) + 1005, (uint8_t)R(0));
        R(4) = gm_u8(R(7) - 25320);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u8(R(3) + 1005, (uint8_t)R(0));
        }
        R(0) = gm_u32(R(3) + 992);
        R(4) = rotl32(R(0), 8) & 0xFFu;
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(4) - 1;
            gm_set_u8(R(3) + 1006, (uint8_t)R(0));
        }
        R(0) = gm_u32(R(3) + 992);
        R(4) = rotl32(R(0), 16) & 0xFFu;
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(4) - 1;
            gm_set_u8(R(3) + 1007, (uint8_t)R(0));
        }
        R(0) = gm_u32(R(3) + 992);
        R(4) = rotl32(R(0), 24) & 0xFFu;
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(4) - 1;
            gm_set_u8(R(3) + 1008, (uint8_t)R(0));
        }
        R(5) = gm_u8(R(30) + 1004);
        R(4) = 1;
        R(3) = 0;
        BL(0x807EB06Cu, hle___shl2i);
        R(0) = gm_u32(R(30) + 976);
        R(5) = gm_u32(R(30) + 980);
        R(0) = R(0) | R(3);
        gm_set_u32(R(30) + 976, R(0));
        R(0) = R(5) | R(4);
        R(3) = R(30) + 916;
        gm_set_u32(R(30) + 980, R(0));
        R(4) = R(31) + 208;
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807EB09Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    if (CMPU(R(6), 0x44u) == 0) {
        R(4) = rotl32(R(9), 8) & 0xFFu;
        R(5) = rotl32(R(9), 16) & 0xFu;
        R(0) = rotl32(R(9), 12) & 0xFu;
        st16(base, (R(3) + 996), R(4));
        R(4) = 1;
        gm_set_u8(R(3) + 1007, (uint8_t)R(5));
        gm_set_u8(R(3) + 1006, (uint8_t)R(0));
        R(5) = gm_u8(R(7) - 25320);
        R(0) = R(5) - 1;
        gm_set_u8(R(3) + 1005, (uint8_t)R(0));
        R(5) = R(0) & 0xFFu;
        R(3) = 0;
        BL(0x807EB0DCu, hle___shl2i);
        R(0) = gm_u32(R(30) + 976);
        R(5) = gm_u32(R(30) + 980);
        R(0) = R(0) | R(3);
        gm_set_u32(R(30) + 976, R(0));
        R(0) = R(5) | R(4);
        R(3) = R(30) + 916;
        gm_set_u32(R(30) + 980, R(0));
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807EB10Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    if (CMPU(R(6), 0x45u) == 0) {
        R(4) = gm_u8(R(7) - 25320);
        R(8) = rotl32(R(9), 8) & 0xFFu;
        R(7) = rotl32(R(9), 16) & 0xFFu;
        R(6) = rotl32(R(9), 20) & 0xFu;
        R(0) = rotl32(R(9), 24) & 0xFu;
        gm_set_u8(R(3) + 1009, (uint8_t)R(4));
        R(5) = R(5) & 0xFFu;
        R(4) = 1;
        gm_set_u8(R(3) + 1005, (uint8_t)R(8));
        gm_set_u8(R(3) + 1006, (uint8_t)R(7));
        gm_set_u8(R(3) + 1007, (uint8_t)R(6));
        gm_set_u8(R(3) + 1008, (uint8_t)R(0));
        R(3) = 0;
        BL(0x807EB150u, hle___shl2i);
        R(0) = gm_u32(R(30) + 976);
        R(5) = gm_u32(R(30) + 980);
        R(0) = R(0) | R(3);
        gm_set_u32(R(30) + 976, R(0));
        R(0) = R(5) | R(4);
        R(3) = R(30) + 916;
        gm_set_u32(R(30) + 980, R(0));
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807EB180u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    if (CMPU(R(6), 0x46u) == 0) {
        R(6) = rotl32(R(9), 8) & 0xFFu;
        R(4) = gm_u8(R(7) - 25320);
        R(0) = ((int32_t)R(6) * 10);
        R(5) = rotl32(R(9), 28) & 0xFu;
        R(7) = R(4) - 1;
        gm_set_u8(R(3) + 1009, (uint8_t)R(7));
        R(4) = R(31) + 400;
        gm_set_u8(R(3) + 1005, (uint8_t)R(6));
        gm_set_u8(R(3) + 1003, (uint8_t)R(7));
        gm_set_u8(R(3) + 1006, (uint8_t)R(5));
        st16(base, (R(3) + 998), R(0));
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807EB1C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    R(0) = R(9) & 0x1u;
    CR0(ctx, R(0));
    NV_R(31, 0);
    NV_R(29, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(9), 28) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(29, 1);
            NV_R(31, rotl32(R(9), 8) & 0xFFu);
        }
        R(3) = D_80429D18;
        R(4) = gm_u8(R(3) + 1);
        if (CMPS(R(4), 0) != 0) {
            R(3) = 0x80430000u;
            R(0) = R(4) - 1;
            R(3) = gm_u32(R(3) - 24456);
            R(5) = R(31);
            R(6) = R(29);
            R(4) = R(0) & 0xFFu;
            R(7) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x807EB228u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        }
        R(3) = 0x80430000u;
        R(4) = gm_u8(D_80429D18);
        if (CMPS(R(4), 0) != 0) {
            R(3) = 0x80430000u;
            R(0) = R(4) - 1;
            R(3) = gm_u32(R(3) - 24456);
            R(5) = R(31);
            R(6) = R(29);
            R(4) = R(0) & 0xFFu;
            R(7) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x807EB260u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        }
    }
    R(3) = R(30);
    BL(0x807EB268u, hle_Delete__7fBase_cFv);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807EB290: daFlagObj_c::execute (vtable 0x80959EC0 + 0x20) */
static void fl_execute(GM_CTX) {
    I2_FN(0x807EB290u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807EB2B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807EB2C0u, hle_fn_2_7EBA0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807EB2E0: not read further (by use): calls getPlayer__9daPyMng_cFi */
static void fl_eb2e0(GM_CTX) {
    I2_FN(0x807EB2E0u);
    NV_R(31, 1);
    NV_R(30, 0x80430000u);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(29);
        BL(0x807EB310u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(28, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x807EB32Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(3) = gm_u8(R(30) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                return;
            }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
    BL(0x807EB35Cu, hle_getPlayer__9daPyMng_cFi);
}

/* 0x807EB380: not read further (by use): no calls */
static void fl_eb380(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        LFS(4, R(5) + 0);
        LFS(0, R(4) + 172);
        LFS(3, R(5) + 8);
        LFS(2, R(5) + 4);
        cr_fcmp(ctx, 0, F(4), F(0));
        LFS(1, R(5) + 12);
        FS(3, F(4) + F(3));
        FS(1, F(2) - F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            if (wm_fle(GM_PASS, 0, 3)) {
                LFS(0, R(4) + 176);
                if (wm_fge(GM_PASS, 2, 0)) {
                    if (wm_fge(GM_PASS, 0, 1)) {
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x807EB3F0: not read further (by use): calls isFoot__5dBc_cFv, testFlag__10daPlBase_cFi */
static void fl_eb3f0(GM_CTX) {
    I2_FN(0x807EB3F0u);
    cr_cmp_u(ctx, 0, R(5), 0x1u);
    NV_R(31, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(4) + 492;
        BL(0x807EB414u, isFoot__5dBc_cFv_80070CB0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            return;
        }
        NV_R(31, R(31) | 0x8u);
        R(3) = R(31);
        return;
    }
    if (CMPU(R(5), 0x2u) == 0) {
        R(3) = R(4) + 492;
        BL(0x807EB434u, isFoot__5dBc_cFv_80070CB0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            return;
        }
        NV_R(31, R(31) | 0x8u);
        R(3) = R(31);
        return;
    }
    if (CMPU(R(5), 0x3u) == 0) {
        R(3) = R(4);
        R(4) = 51;
        BL(0x807EB458u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, R(31) | 0x8u);
        }
    }
    R(3) = R(31);
}

/* 0x807EB480: daFlagObj_c::initializeState_NonMove (its StateID's, sinit) */
static void fl_initializeState_NonMove(GM_CTX) {
    return;
}

/* 0x807EB490: daFlagObj_c::finalizeState_NonMove (its StateID's, sinit) */
static void fl_finalizeState_NonMove(GM_CTX) {
    return;
}

/* 0x807EB4A0: daFlagObj_c::executeState_NonMove (its StateID's, sinit) */
static void fl_executeState_NonMove(GM_CTX) {
    return;
}

/* 0x807EB4B0: daFlagObj_c::initializeState_Swich4andMove (its StateID's, sinit) */
static void fl_initializeState_Swich4andMove(GM_CTX) {
    return;
}

/* 0x807EB4C0: daFlagObj_c::finalizeState_Swich4andMove (its StateID's, sinit) */
static void fl_finalizeState_Swich4andMove(GM_CTX) {
    return;
}

/* 0x807EB4D0: daFlagObj_c::executeState_Swich4andMove (its StateID's, sinit) */
static void fl_executeState_Swich4andMove(GM_CTX) {
    I2_FN(0x807EB4D0u);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(8) = gm_u32(SWITCHFLAGMNG_P);
    R(7) = gm_u32(R(3) + 992);
    R(5) = gm_u32(R(3) + 976);
    R(0) = gm_u32(R(8) + 0);
    NV_R(28, rotl32(R(7), 28) & 0xFu);
    R(6) = gm_u32(R(3) + 980);
    R(4) = gm_u32(R(8) + 4);
    NV_R(31, R(5) & R(0));
    R(0) = R(31) ^R(5);
    NV_R(30, R(6) & R(4));
    R(4) = R(30) ^R(6);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 984);
        R(4) = gm_u32(R(3) + 988);
        R(0) = R(0) ^R(31);
        R(4) = R(4) ^R(30);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = R(7) & 0x1u;
        CR0(ctx, R(0));
        gm_set_u32(R(3) + 988, R(30));
        gm_set_u32(R(3) + 984, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(29) + 1004);
            R(3) = R(8);
            R(5) = 0;
            R(6) = 0;
            R(7) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x807EB570u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        } else {
            R(4) = gm_u8(R(29) + 1004);
            R(3) = R(8);
            R(5) = 0;
            R(6) = 1;
            R(7) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x807EB594u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        }
        if (CMPS(R(28), 0) != 0) {
            return;
        }
        R(3) = R(29);
        BL(0x807EB5A4u, hle_Delete__7fBase_cFv);
        return;
    }
    if (CMPU(R(28), 0x2u) == 0) {
        R(0) = gm_u32(R(3) + 984);
        R(3) = gm_u32(R(3) + 988);
        R(0) = R(0) ^R(31);
        R(3) = R(3) ^R(30);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(7) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u8(R(29) + 1004);
                R(3) = R(8);
                R(5) = 0;
                R(6) = 1;
                R(7) = 0;
                R(8) = 0;
                R(9) = 0;
                BL(0x807EB5F0u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
            } else {
                R(4) = gm_u8(R(29) + 1004);
                R(3) = R(8);
                R(5) = 0;
                R(6) = 0;
                R(7) = 0;
                R(8) = 0;
                R(9) = 0;
                BL(0x807EB614u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
            }
        }
    }
    gm_set_u32(R(29) + 988, R(30));
    gm_set_u32(R(29) + 984, R(31));
}

/* 0x807EB640: daFlagObj_c::initializeState_Swich4orMove (its StateID's, sinit) */
static void fl_initializeState_Swich4orMove(GM_CTX) {
    return;
}

/* 0x807EB650: daFlagObj_c::finalizeState_Swich4orMove (its StateID's, sinit) */
static void fl_finalizeState_Swich4orMove(GM_CTX) {
    return;
}

/* 0x807EB660: daFlagObj_c::executeState_Swich4orMove (its StateID's, sinit) */
static void fl_executeState_Swich4orMove(GM_CTX) {
    I2_FN(0x807EB660u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(8) = gm_u32(SWITCHFLAGMNG_P);
    R(7) = gm_u32(R(3) + 992);
    R(5) = gm_u32(R(3) + 976);
    R(0) = gm_u32(R(8) + 0);
    NV_R(29, rotl32(R(7), 28) & 0xFu);
    R(6) = gm_u32(R(3) + 980);
    R(4) = gm_u32(R(8) + 4);
    NV_R(31, R(5) & R(0));
    NV_R(28, R(6) & R(4));
    R(0) = R(28) | R(31);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 984);
        R(4) = gm_u32(R(3) + 988);
        R(0) = R(0) ^R(31);
        R(4) = R(4) ^R(28);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = R(7) & 0x1u;
        CR0(ctx, R(0));
        gm_set_u32(R(3) + 988, R(28));
        gm_set_u32(R(3) + 984, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(30) + 1004);
            R(3) = R(8);
            R(5) = 0;
            R(6) = 0;
            R(7) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x807EB6F8u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        } else {
            R(4) = gm_u8(R(30) + 1004);
            R(3) = R(8);
            R(5) = 0;
            R(6) = 1;
            R(7) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x807EB71Cu, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        }
        if (CMPS(R(29), 0) != 0) {
            return;
        }
        R(3) = R(30);
        BL(0x807EB72Cu, hle_Delete__7fBase_cFv);
        return;
    }
    if (CMPU(R(29), 0x2u) == 0) {
        R(0) = gm_u32(R(3) + 984);
        R(3) = gm_u32(R(3) + 988);
        R(0) = R(0) ^R(31);
        R(3) = R(3) ^R(28);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(7) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u8(R(30) + 1004);
                R(3) = R(8);
                R(5) = 0;
                R(6) = 1;
                R(7) = 0;
                R(8) = 0;
                R(9) = 0;
                BL(0x807EB778u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
            } else {
                R(4) = gm_u8(R(30) + 1004);
                R(3) = R(8);
                R(5) = 0;
                R(6) = 0;
                R(7) = 0;
                R(8) = 0;
                R(9) = 0;
                BL(0x807EB79Cu, set__10dFlagMgr_cFUcibbbUi_800E41C0);
            }
        }
    }
    gm_set_u32(R(30) + 988, R(28));
    gm_set_u32(R(30) + 984, R(31));
}

/* 0x807EB7D0: daFlagObj_c::initializeState_RandSwichMove (its StateID's, sinit) */
static void fl_initializeState_RandSwichMove(GM_CTX) {
    return;
}

/* 0x807EB7E0: daFlagObj_c::finalizeState_RandSwichMove (its StateID's, sinit) */
static void fl_finalizeState_RandSwichMove(GM_CTX) {
    return;
}

/* 0x807EB7F0: daFlagObj_c::executeState_RandSwichMove (its StateID's, sinit) */
static void fl_executeState_RandSwichMove(GM_CTX) {
    I2_FN(0x807EB7F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    R(0) = gm_u32(R(3) + 992);
    R(6) = gm_u32(SWITCHFLAGMNG_P);
    NV_R(31, R(3));
    NV_R(30, rotl32(R(0), 28) & 0xFu);
    R(5) = gm_u32(R(3) + 976);
    NV_R(29, gm_u32(R(6) + 0));
    R(4) = 1;
    R(0) = gm_u32(R(3) + 980);
    R(3) = 0;
    NV_R(28, gm_u32(R(6) + 4));
    NV_R(27, R(5) & R(29));
    R(5) = gm_u8(R(31) + 1004);
    NV_R(26, R(0) & R(28));
    BL(0x807EB840u, hle___shl2i);
    R(4) = R(28) & R(4);
    R(0) = R(29) & R(3);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(31) + 988, R(26));
        gm_set_u32(R(31) + 984, R(27));
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u32(R(31) + 984);
    R(3) = gm_u32(R(31) + 988);
    R(0) = R(0) ^R(27);
    R(3) = R(3) ^R(26);
    R(0) = R(3) | R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 32;
        return;
    }
    gm_set_u32(R(31) + 988, R(26));
    R(3) = 4;
    gm_set_u32(R(31) + 984, R(27));
    BL(0x807EB878u, rndInt__8dGameComFUl_800B2EE0);
    R(8) = gm_u8(R(31) + 1005);
    R(4) = gm_u8(R(31) + 1006);
    cr_cmp_u(ctx, 0, R(8), 0xFFu);
    R(5) = gm_u8(R(31) + 1007);
    R(6) = gm_u8(R(31) + 1008);
    if (!CR_BIT(ctx, 2)) {
        R(7) = R(8);
    }
    R(0) = R(4) & 0xFFu;
    if (CMPU(R(0), 0xFFu) != 0) {
        R(7) = R(0);
    }
    R(0) = R(5) & 0xFFu;
    if (CMPU(R(0), 0xFFu) != 0) {
        R(7) = R(0);
    }
    R(0) = R(6) & 0xFFu;
    if (CMPU(R(0), 0xFFu) != 0) {
        R(7) = R(0);
    }
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    int skip_12 = 0;
    if (CR_BIT(ctx, 2)) {
        R(8) = R(4);
        skip_12 = 1;
    }
    if (!skip_12) {
        if (CMPU(R(3), 0x2u) == 0) {
            R(8) = R(5);
            skip_12 = 1;
        }
        if (!skip_12) {
            if (CMPU(R(3), 0x3u) == 0) {
                R(8) = R(6);
            }
        }
    }
    R(0) = R(8) & 0xFFu;
    if (CMPU(R(0), 0xFFu) != 0) {
        R(7) = R(8);
    }
    R(0) = gm_u32(R(31) + 992);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = R(7) & 0xFFu;
        R(3) = gm_u32(R(3) - 24456);
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        R(8) = 0;
        R(9) = 0;
        BL(0x807EB930u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
    } else {
        R(3) = 0x80430000u;
        R(4) = R(7) & 0xFFu;
        R(3) = gm_u32(R(3) - 24456);
        R(5) = 0;
        R(6) = 1;
        R(7) = 0;
        R(8) = 0;
        R(9) = 0;
        BL(0x807EB958u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
    }
    if (CMPS(R(30), 0) != 0) {
        R(11) = sp + 32;
        return;
    }
    R(3) = R(31);
    BL(0x807EB968u, hle_Delete__7fBase_cFv);
    R(11) = sp + 32;
}

/* 0x807EB990: daFlagObj_c::initializeState_ChngeSwichMove (its StateID's, sinit) */
static void fl_initializeState_ChngeSwichMove(GM_CTX) {
    return;
}

/* 0x807EB9A0: daFlagObj_c::finalizeState_ChngeSwichMove (its StateID's, sinit) */
static void fl_finalizeState_ChngeSwichMove(GM_CTX) {
    return;
}

/* 0x807EB9B0: daFlagObj_c::executeState_ChngeSwichMove (its StateID's, sinit) */
static void fl_executeState_ChngeSwichMove(GM_CTX) {
    I2_FN(0x807EB9B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u8(R(3) + 1007);
    R(4) = 0x80430000u;
    NV_R(28, gm_u32(SWITCHFLAGMNG_P));
    NV_R(24, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = gm_u8(R(3) + 1006);
    NV_R(29, gm_u32(R(3) + 992));
    NV_R(25, 0);
    NV_R(31, R(0) ^ 0x1u);
    NV_R(23, gm_u32(R(28) + 0));
    R(4) = gm_u32(R(3) + 976);
    NV_R(30, rotl32(R(29), 28) & 0xFu);
    NV_R(22, gm_u32(R(28) + 4));
    R(0) = gm_u32(R(3) + 980);
    NV_R(27, R(4) & R(23));
    NV_R(26, R(0) & R(22));
    int skip_13 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u8(R(24) + 1005);
        R(4) = 1;
        R(3) = 0;
        BL(0x807EBA18u, hle___shl2i);
        R(4) = R(22) & R(4);
        R(0) = R(23) & R(3);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            skip_13 = 1;
        }
        if (!skip_13) {
            NV_R(25, 1);
            skip_13 = 1;
        }
    }
    if (!skip_13) {
        R(5) = gm_u8(R(24) + 1005);
        R(4) = 1;
        R(3) = 0;
        BL(0x807EBA40u, hle___shl2i);
        R(0) = 0;
        R(3) = R(23) & R(3);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (v_ >> 31); }
        R(4) = R(22) & R(4);
        R(0) = R(3) ^R(0);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(25, 1);
        }
    }
    if (CMPS(R(25), 0) != 0) {
        R(0) = gm_u32(R(24) + 984);
        R(3) = gm_u32(R(24) + 988);
        R(0) = R(0) ^R(27);
        R(3) = R(3) ^R(26);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 48;
            return;
        }
        R(0) = gm_u32(R(24) + 992);
        gm_set_u32(R(24) + 988, R(26));
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        gm_set_u32(R(24) + 984, R(27));
        if (!CR_BIT(ctx, 2)) {
            R(0) = ld16(base, (R(24) + 996));
            R(3) = R(28);
            R(4) = gm_u8(R(24) + 1004);
            R(7) = R(31);
            R(5) = R(0) & 0xFFu;
            R(6) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x807EBAB8u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        } else {
            R(0) = ld16(base, (R(24) + 996));
            R(3) = R(28);
            R(4) = gm_u8(R(24) + 1004);
            R(7) = R(31);
            R(5) = R(0) & 0xFFu;
            R(6) = 1;
            R(8) = 0;
            R(9) = 0;
            BL(0x807EBAE0u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        }
        if (CMPS(R(30), 0) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = R(24);
        BL(0x807EBAF0u, hle_Delete__7fBase_cFv);
        R(11) = sp + 48;
        return;
    }
    if (CMPU(R(30), 0x2u) == 0) {
        R(0) = gm_u32(R(24) + 984);
        R(3) = gm_u32(R(24) + 988);
        R(0) = R(0) ^R(27);
        R(3) = R(3) ^R(26);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(29) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = ld16(base, (R(24) + 996));
                R(3) = R(28);
                R(4) = gm_u8(R(24) + 1004);
                R(7) = R(31);
                R(5) = R(0) & 0xFFu;
                R(6) = 1;
                R(8) = 0;
                R(9) = 0;
                BL(0x807EBB40u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
            } else {
                R(0) = ld16(base, (R(24) + 996));
                R(3) = R(28);
                R(4) = gm_u8(R(24) + 1004);
                R(7) = R(31);
                R(5) = R(0) & 0xFFu;
                R(6) = 0;
                R(8) = 0;
                R(9) = 0;
                BL(0x807EBB68u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
            }
        }
    }
    gm_set_u32(R(24) + 988, R(26));
    gm_set_u32(R(24) + 984, R(27));
    R(11) = sp + 48;
}

/* 0x807EBB90: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, searchByBaseType__7fBase_cFiP7fBase_c; fields + 1006 */
static void fl_ebb90(GM_CTX) {
    I2_FN(0x807EBB90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24120);
    R(6) = R(3);
    R(3) = gm_u32(CD_P);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(6) + 1006);
    R(5) = sp + 8;
    BL(0x807EBBECu, hle_getRectByID__9dCourse_cFUcP5mRect);
    LFS(3, sp + 8);
    R(4) = 0;
    LFS(2, sp + 16);
    LFS(1, sp + 12);
    LFS(0, sp + 20);
    FS(31, F(3) + F(2));
    FS(30, F(1) - F(0));
    for (;;) {
        R(3) = 2;
        BL(0x807EBC7Cu, hle_searchByBaseType__7fBase_cFiP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        if (CMPS(R(3), 0) == 0) break;
        R(0) = gm_u8(R(3) + 908);
        if (CMPU(R(0), 0x3u) == 0) {
            R(0) = ld16(base, (R(3) + 868));
            R(0) = R(0) & 0xAu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                LFS(1, sp + 8);
                LFS(0, R(3) + 172);
                if (wm_fle(GM_PASS, 1, 0)) {
                    if (wm_fle(GM_PASS, 0, 31)) {
                        LFS(1, sp + 12);
                        LFS(0, R(3) + 176);
                        if (wm_fge(GM_PASS, 1, 0)) {
                            if (wm_fge(GM_PASS, 0, 30)) {
                                R(3) = 0;
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
    R(3) = 1;
}

/* 0x807EBCB0: daFlagObj_c::initializeState_IfSwichMove (its StateID's, sinit) */
static void fl_initializeState_IfSwichMove(GM_CTX) {
    return;
}

/* 0x807EBCC0: daFlagObj_c::finalizeState_IfSwichMove (its StateID's, sinit) */
static void fl_finalizeState_IfSwichMove(GM_CTX) {
    return;
}

/* 0x807EBCD0: daFlagObj_c::executeState_IfSwichMove (its StateID's, sinit) */
static void fl_executeState_IfSwichMove(GM_CTX) {
    I2_FN(0x807EBCD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = gm_u8(R(3) + 1005);
    NV_R(29, R(3));
    NV_R(31, 0);
    NV_R(30, 0);
    if (CMPU(R(4), 0xFFu) == 0) {
        NV_R(31, R(31) | 0x1u);
    } else {
        R(3) = 0x80430000u;
        R(5) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24120);
        R(5) = gm_u32(R(5) - 24936);
        R(0) = gm_u8(R(3) + 4622);
        R(0) = ((int32_t)R(0) * 944);
        R(3) = R(5) + R(0);
        R(0) = gm_u32(R(3) + 44);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        }
        R(5) = sp + 8;
        BL(0x807EBD3Cu, hle_getRectByID__9dCourse_cFUcP5mRect);
        NV_R(26, 0);
        NV_R(28, 1);
        NV_R(27, 0x80430000u);
        for (;;) {
            R(3) = R(26);
            BL(0x807EBD50u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(25, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x807EBD6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(3) = gm_u8(R(27) - 25432);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(28) << s_; }
                R(0) = R(3) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    R(4) = R(25);
                    R(5) = sp + 8;
                    BL(0x807EBD90u, hle_fn_2_7DBD0);
                    R(0) = R(3) & 0xFFu;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t s_ = R(26) & 63; R(0) = s_ > 31 ? 0 : R(28) << s_; }
                        NV_R(31, R(31) | R(3));
                        R(0) = R(0) & 0xFFu;
                        NV_R(30, R(30) | R(0));
                    }
                }
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(0) = gm_u8(R(29) + 1006);
    if (CMPU(R(0), 0xFFu) == 0) {
        NV_R(31, R(31) | 0x2u);
    } else {
        R(3) = R(29);
        BL(0x807EBDD0u, hle_fn_2_7E3E0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(31) | 0x2u;
            NV_R(31, R(0) & 0xFFu);
        }
    }
    R(0) = gm_u8(R(29) + 1007);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_15 = 0;
    if (CR_BIT(ctx, 2)) {
        NV_R(31, R(31) | 0x4u);
        skip_15 = 1;
    }
    if (!skip_15) {
        R(4) = gm_u8(R(29) + 1009);
        if (CMPS(R(4), 0) != 0) {
            R(3) = 0x80430000u;
            R(4) = R(4) - 1;
            R(0) = gm_u32(DAPYMNG_C_MNUM);
            NV_R(27, R(4) & 0xFFu);
            if (CMPS(R(0), 2) >= 0) {
                NV_R(25, 0);
                NV_R(28, FL_RO_6CA0);
                for (;;) {
                    R(3) = R(25);
                    BL(0x807EBE2Cu, hle_getPlayer__9daPyMng_cFi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    NV_R(26, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(3) + 96);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x807EBE48u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 0);
                        R(0) = (int8_t)R(0);
                        if (CMPS(R(27), R(0)) == 0) {
                            R(3) = gm_u8(R(29) + 1007);
                            R(0) = gm_u32(R(26) + 4240);
                            R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                            R(3) = R(28) + R(3);
                            R(3) = ld16(base, (R(3) - 2));
                            if (CMPS(R(3), R(0)) == 0) {
                                R(0) = R(31) | 0x4u;
                                NV_R(31, R(0) & 0xFFu);
                            }
                        }
                    }
                    NV_R(25, R(25) + 1);
                    if (CMPS(R(25), 4) >= 0) break;
                    GM_LOOP();
                }
                skip_15 = 1;
            }
            if (!skip_15) {
                R(3) = R(29);
                BL(0x807EBE94u, hle_fn_2_7DB30);
                R(0) = gm_u8(R(29) + 1007);
                NV_R(28, R(3));
                if (CMPU(R(0), 0x7u) >= 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 980);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807EBEB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) == 0) {
                        skip_15 = 1;
                    }
                    if (!skip_15) {
                        NV_R(31, R(31) | 0x4u);
                        skip_15 = 1;
                    }
                }
                if (!skip_15) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807EBED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    if (CMPS(R(27), R(0)) != 0) {
                        skip_15 = 1;
                    }
                    if (!skip_15) {
                        R(4) = gm_u8(R(29) + 1007);
                        R(3) = FL_RO_6CA0;
                        R(0) = gm_u32(R(28) + 4240);
                        R(4) = R(4) - 1;
                        R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
                        R(3) = ld16(base, (R(3) + R(4)));
                        if (CMPS(R(3), R(0)) != 0) {
                            skip_15 = 1;
                        }
                        if (!skip_15) {
                            NV_R(31, R(31) | 0x4u);
                            skip_15 = 1;
                        }
                    }
                }
            }
        }
        if (!skip_15) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(DAPYMNG_C_MNUM);
            if (CMPS(R(0), 2) >= 0) {
                NV_R(25, 0);
                NV_R(28, FL_RO_6CA0);
                for (;;) {
                    R(3) = R(25);
                    BL(0x807EBF34u, hle_getPlayer__9daPyMng_cFi);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = gm_u8(R(29) + 1007);
                        R(0) = gm_u32(R(3) + 4240);
                        R(3) = rotl32(R(4), 1) & 0xFFFFFFFEu;
                        R(3) = R(28) + R(3);
                        R(3) = ld16(base, (R(3) - 2));
                        if (CMPS(R(3), R(0)) == 0) {
                            R(0) = R(31) | 0x4u;
                            NV_R(31, R(0) & 0xFFu);
                        }
                    }
                    NV_R(25, R(25) + 1);
                    if (CMPS(R(25), 4) >= 0) break;
                    GM_LOOP();
                }
                skip_15 = 1;
            }
            if (!skip_15) {
                R(3) = R(29);
                BL(0x807EBF78u, hle_fn_2_7DB30);
                R(4) = gm_u8(R(29) + 1007);
                if (CMPU(R(4), 0x7u) >= 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 980);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807EBF94u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) == 0) {
                        skip_15 = 1;
                    }
                    if (!skip_15) {
                        NV_R(31, R(31) | 0x4u);
                        skip_15 = 1;
                    }
                }
                if (!skip_15) {
                    R(0) = R(4) - 1;
                    R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(0) = gm_u32(R(3) + 4240);
                    R(4) = FL_RO_6CA0;
                    R(3) = ld16(base, (R(4) + R(5)));
                    if (CMPS(R(3), R(0)) == 0) {
                        R(0) = R(31) | 0x4u;
                        NV_R(31, R(0) & 0xFFu);
                    }
                }
            }
        }
    }
    R(0) = gm_u8(R(29) + 1008);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, R(31) | 0x8u);
    } else {
        R(0) = R(31) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(28, R(30) & 0xFFu);
            NV_R(25, 0);
            NV_R(30, 1);
            for (;;) {
                { uint32_t s_ = R(25) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
                R(0) = R(28) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(25);
                    BL(0x807EC008u, hle_getPlayer__9daPyMng_cFi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = R(3);
                    if (!CR_BIT(ctx, 2)) {
                        R(5) = gm_u8(R(29) + 1008);
                        R(3) = R(29);
                        BL(0x807EC020u, hle_fn_2_7DC40);
                        R(0) = R(31) | R(3);
                        NV_R(31, R(0) & 0xFFu);
                    }
                }
                NV_R(25, R(25) + 1);
                if (CMPS(R(25), 4) >= 0) break;
                GM_LOOP();
            }
        }
    }
    R(3) = 0x80430000u;
    R(0) = R(31) & 0xFFu;
    R(3) = gm_u32(R(3) - 24456);
    cr_cmp_u(ctx, 0, R(0), 0xFu);
    R(7) = gm_u32(R(29) + 992);
    R(8) = 0;
    R(5) = gm_u32(R(29) + 976);
    R(0) = gm_u32(R(3) + 0);
    NV_R(27, rotl32(R(7), 28) & 0xFu);
    R(6) = gm_u32(R(29) + 980);
    R(4) = gm_u32(R(3) + 4);
    R(5) = R(5) & R(0);
    R(4) = R(6) & R(4);
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(27), 0x2u) == 0) {
            R(0) = R(7) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) | R(5);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(4) = gm_u8(R(29) + 1004);
                    R(5) = 0;
                    R(6) = 1;
                    R(7) = 0;
                    R(8) = 0;
                    R(9) = 0;
                    BL(0x807EC118u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
                }
            } else {
                R(0) = R(4) | R(5);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = gm_u8(R(29) + 1004);
                    R(5) = 0;
                    R(6) = 0;
                    R(7) = 0;
                    R(8) = 0;
                    R(9) = 0;
                    BL(0x807EC140u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
                }
            }
        }
        R(11) = sp + 64;
        return;
    }
    R(0) = R(7) & 0x1u;
    CR0(ctx, R(0));
    int skip_16 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) | R(5);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            skip_16 = 1;
        }
        if (!skip_16) {
            R(4) = gm_u8(R(29) + 1004);
            R(5) = 0;
            R(6) = 0;
            R(7) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x807EC098u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
            R(8) = 1;
            skip_16 = 1;
        }
    }
    if (!skip_16) {
        R(0) = R(4) | R(5);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(29) + 1004);
            R(5) = 0;
            R(6) = 1;
            R(7) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x807EC0C4u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
            R(8) = 1;
        }
    }
    if (CMPS(R(27), 0) != 0) {
        R(11) = sp + 64;
        return;
    }
    if (CMPS(R(8), 0) == 0) {
        R(11) = sp + 64;
        return;
    }
    R(3) = R(29);
    BL(0x807EC0E0u, hle_Delete__7fBase_cFv);
    R(11) = sp + 64;
}

/* 0x807EC160: daFlagObj_c::initializeState_RenzokuOnMove (its StateID's, sinit) */
static void fl_initializeState_RenzokuOnMove(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1002, (uint8_t)R(0));
}

/* 0x807EC170: daFlagObj_c::finalizeState_RenzokuOnMove (its StateID's, sinit) */
static void fl_finalizeState_RenzokuOnMove(GM_CTX) {
    return;
}

/* 0x807EC180: daFlagObj_c::executeState_RenzokuOnMove (its StateID's, sinit) */
static void fl_executeState_RenzokuOnMove(GM_CTX) {
    I2_FN(0x807EC180u);
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 996));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 996), R(0));
    }
    R(0) = gm_u8(R(3) + 1002);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u8(R(31) + 1009);
        R(4) = 1;
        R(3) = 0;
        BL(0x807EC1C4u, hle___shl2i);
        R(5) = 0x80430000u;
        R(5) = gm_u32(R(5) - 24456);
        R(0) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(0) = R(0) & R(3);
        R(3) = R(5) & R(4);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = gm_u8(R(31) + 1009);
        R(5) = 1;
        R(4) = ld16(base, (R(31) + 998));
        R(0) = R(3) + 1;
        gm_set_u8(R(31) + 1002, (uint8_t)R(5));
        st16(base, (R(31) + 996), R(4));
        gm_set_u8(R(31) + 1003, (uint8_t)R(0));
        return;
    }
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = ld16(base, (R(3) + 996));
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = ld16(base, (R(3) + 998));
        R(7) = 0x80430000u;
        st16(base, (R(3) + 996), R(0));
        R(5) = 0;
        R(4) = gm_u8(R(31) + 1003);
        R(6) = 1;
        R(3) = gm_u32(SWITCHFLAGMNG_P);
        R(7) = 0;
        R(8) = 0;
        R(9) = 0;
        BL(0x807EC244u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        R(3) = gm_u8(R(31) + 1003);
        R(0) = gm_u8(R(31) + 1004);
        R(3) = R(3) + 1;
        gm_set_u8(R(31) + 1003, (uint8_t)R(3));
        R(3) = R(3) & 0xFFu;
        if (CMPU(R(3), R(0)) <= 0) {
            return;
        }
        R(0) = gm_u8(R(31) + 1006);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31);
            BL(0x807EC274u, hle_Delete__7fBase_cFv);
            return;
        }
        R(0) = 2;
        gm_set_u8(R(31) + 1002, (uint8_t)R(0));
        return;
    }
    if (CMPU(R(0), 0x2u) == 0) {
        R(5) = gm_u8(R(31) + 1009);
        R(4) = 1;
        R(3) = 0;
        BL(0x807EC29Cu, hle___shl2i);
        R(5) = 0x80430000u;
        R(5) = gm_u32(R(5) - 24456);
        R(0) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(0) = R(0) & R(3);
        R(3) = R(5) & R(4);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = gm_u8(R(31) + 1009);
        R(5) = 3;
        R(4) = ld16(base, (R(31) + 998));
        R(0) = R(3) + 1;
        gm_set_u8(R(31) + 1002, (uint8_t)R(5));
        st16(base, (R(31) + 996), R(4));
        gm_set_u8(R(31) + 1003, (uint8_t)R(0));
        return;
    }
    R(0) = ld16(base, (R(3) + 996));
    if (CMPS(R(0), 0) == 0) {
        R(0) = ld16(base, (R(3) + 998));
        R(7) = 0x80430000u;
        st16(base, (R(3) + 996), R(0));
        R(5) = 0;
        R(4) = gm_u8(R(31) + 1003);
        R(6) = 0;
        R(3) = gm_u32(SWITCHFLAGMNG_P);
        R(7) = 0;
        R(8) = 0;
        R(9) = 0;
        BL(0x807EC314u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        R(3) = gm_u8(R(31) + 1003);
        R(0) = gm_u8(R(31) + 1004);
        R(3) = R(3) + 1;
        gm_set_u8(R(31) + 1003, (uint8_t)R(3));
        R(3) = R(3) & 0xFFu;
        if (CMPU(R(3), R(0)) > 0) {
            R(0) = 0;
            gm_set_u8(R(31) + 1002, (uint8_t)R(0));
        }
    }
}

/* 0x807EC350: not read further (by use): calls fl_eb2e0, Delete__13dStageActor_cFUc, getPlayer__9daPyMng_cFi; fields + 841 */
static void fl_ec350(GM_CTX) {
    I2_FN(0x807EC350u);
    R(4) = 0x80430000u;
    NV_R(28, R(3));
    R(0) = gm_u32(DAPYMNG_C_MNUM);
    NV_R(31, gm_u8(R(3) + 841));
    if (CMPS(R(0), 1) == 0) {
        BL(0x807EC388u, hle_fn_2_7DB30);
        R(0) = gm_u8(R(3) + 841);
        if (CMPU(R(31), R(0)) == 0) {
            return;
        }
        R(3) = R(28);
        R(4) = 0;
        BL(0x807EC3A0u, hle_Delete__13dStageActor_cFUc);
        return;
    }
    NV_R(30, 0);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(29);
        BL(0x807EC3B4u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(3) + 841);
            if (CMPU(R(31), R(0)) == 0) {
                NV_R(30, 1);
            }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 0) == 0) {
        R(3) = R(28);
        R(4) = 0;
        BL(0x807EC3ECu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x807EC410: daFlagObj_c::dtor (vtable 0x80959EC0 + 0x48) */
static void fl_dtor(GM_CTX) {
    I2_FN(0x807EC410u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807EC43Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807EC44Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807EC470: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void fl_sinit(GM_CTX) {
    I2_FN(0x807EC470u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(28, FL_PROFILE);
    R(3) = R(28) + 312;
    NV_R(27, gm_u32(R(28) + 312));
    R(6) = R(28) + 324;
    R(5) = R(28) + 336;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, FL_BSS_8480);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 564;
    R(10) = gm_u32(R(28) + 324);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 336);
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
    BL(0x807EC4F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, FL_DATA_A194);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x807F0000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) - 13856;
    R(10) = gm_u32(sp + 236);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x807EC55Cu, __register_global_object_8076D820);
    R(3) = R(28) + 348;
    R(6) = R(28) + 360;
    R(5) = R(28) + 372;
    NV_R(27, gm_u32(R(28) + 348));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 596;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 360);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 372);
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
    BL(0x807EC5BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 13856;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x807EC618u, __register_global_object_8076D820);
    R(3) = R(28) + 384;
    R(6) = R(28) + 396;
    R(5) = R(28) + 408;
    NV_R(27, gm_u32(R(28) + 384));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 632;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 396);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 408);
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
    BL(0x807EC678u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 13856;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x807EC6D4u, __register_global_object_8076D820);
    R(3) = R(28) + 420;
    R(6) = R(28) + 432;
    R(5) = R(28) + 444;
    NV_R(27, gm_u32(R(28) + 420));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 668;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 432);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 444);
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
    BL(0x807EC734u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 13856;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x807EC790u, __register_global_object_8076D820);
    R(3) = R(28) + 456;
    R(6) = R(28) + 468;
    R(5) = R(28) + 480;
    NV_R(27, gm_u32(R(28) + 456));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 704;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 468);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 480);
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
    BL(0x807EC7F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 13856;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x807EC84Cu, __register_global_object_8076D820);
    R(3) = R(28) + 492;
    R(6) = R(28) + 504;
    R(5) = R(28) + 516;
    NV_R(27, gm_u32(R(28) + 492));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 740;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 504);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 516);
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
    BL(0x807EC8ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 13856;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x807EC908u, __register_global_object_8076D820);
    R(3) = R(28) + 528;
    R(6) = R(28) + 540;
    R(5) = R(28) + 552;
    NV_R(27, gm_u32(R(28) + 528));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 776;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 540);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 552);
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
    BL(0x807EC968u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 13856;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 384;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 400, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807EC9C4u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x807ECB60: the profile's build (AC_FLOOR_DOKAN_EIGHT): new daFloorDokanEight_c, its constructor inlined (the vtable 0x8095A368) */
static void fde_build(GM_CTX) {
    I2_FN(0x807ECB60u);
    gptr sp = gm_frame_sp;
    R(3) = 14168;
    BL(0x807ECB80u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807ECB90u, __ct__13dActorState_cFv_80066FC0);
        R(3) = FDE_VTABLE;
        gm_set_u32(R(29) + 96, R(3));
        R(3) = R(29) + 980;
        R(4) = D_800DB6F0;
        R(5) = D_807BE190;
        R(6) = 116;
        R(7) = 8;
        BL(0x807ECBBCu, __construct_array_802DC9A0);
        R(3) = R(29) + 1908;
        BL(0x807ECBC4u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(29) + 1936;
        BL(0x807ECBCCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(29) + 1964, R(0));
        R(3) = R(29) + 1972;
        gm_set_u32(R(29) + 1968, R(0));
        BL(0x807ECBE0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2036;
        R(6) = 136;
        R(4) = FN_FDE_ECC60;
        R(5) = FN_FDE_ECCA0;
        R(7) = 8;
        BL(0x807ECC00u, __construct_array_802DC9A0);
        NV_R(30, 0x80080000u);
        NV_R(31, 0x80080000u);
        R(3) = R(29) + 3124;
        R(6) = 228;
        R(4) = R(30) - 2144;
        R(5) = R(31) - 2032;
        R(7) = 24;
        BL(0x807ECC20u, __construct_array_802DC9A0);
        R(3) = R(29) + 8596;
        R(4) = R(30) - 2144;
        R(5) = R(31) - 2032;
        R(6) = 228;
        R(7) = 24;
        BL(0x807ECC38u, __construct_array_802DC9A0);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807ECC60: not read further (by use): calls __ct__Q23m3d5mdl_cFv */
static void fde_ecc60(GM_CTX) {
    I2_FN(0x807ECC60u);
    NV_R(31, R(3));
    BL(0x807ECC78u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31) + 64;
    BL(0x807ECC80u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31);
}

/* 0x807ECCA0: not read further (by use): calls __dt__Q23m3d5mdl_cFv, __dl__FPv */
static void fde_ecca0(GM_CTX) {
    I2_FN(0x807ECCA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 64;
        BL(0x807ECCD0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30);
        R(4) = -1;
        BL(0x807ECCDCu, hle___dt__Q23m3d5mdl_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807ECCECu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807ECD10: not read further (by use): calls fde_ee2c0 */
static void fde_ecd10(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 23;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECD30: not read further (by use): calls fde_ee240 */
static void fde_ecd30(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 23;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ECD40: not read further (by use): calls fde_ee140 */
static void fde_ecd40(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 23;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ECD50: not read further (by use): calls fde_ee2c0 */
static void fde_ecd50(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 22;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECD70: not read further (by use): calls fde_ee240 */
static void fde_ecd70(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 22;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ECD80: not read further (by use): calls fde_ee140 */
static void fde_ecd80(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 22;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ECD90: not read further (by use): calls fde_ee2c0 */
static void fde_ecd90(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 21;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECDB0: not read further (by use): calls fde_ee240 */
static void fde_ecdb0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 21;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ECDC0: not read further (by use): calls fde_ee140 */
static void fde_ecdc0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 21;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ECDD0: not read further (by use): calls fde_ee2c0 */
static void fde_ecdd0(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 20;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECDF0: not read further (by use): calls fde_ee240 */
static void fde_ecdf0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 20;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ECE00: not read further (by use): calls fde_ee140 */
static void fde_ece00(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 20;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ECE10: not read further (by use): calls fde_ee2c0 */
static void fde_ece10(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 19;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECE30: not read further (by use): calls fde_ee240 */
static void fde_ece30(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 19;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ECE40: not read further (by use): calls fde_ee140 */
static void fde_ece40(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 19;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ECE50: not read further (by use): calls fde_ee2c0 */
static void fde_ece50(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 18;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECE70: not read further (by use): calls fde_ee240 */
static void fde_ece70(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 18;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ECE80: not read further (by use): calls fde_ee140 */
static void fde_ece80(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 18;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ECE90: not read further (by use): calls fde_ee2c0 */
static void fde_ece90(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 17;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECEB0: not read further (by use): calls fde_ee240 */
static void fde_eceb0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 17;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ECEC0: not read further (by use): calls fde_ee140 */
static void fde_ecec0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 17;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ECED0: not read further (by use): calls fde_ee2c0 */
static void fde_eced0(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 16;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECEF0: not read further (by use): calls fde_ee240 */
static void fde_ecef0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 16;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ECF00: not read further (by use): calls fde_ee140 */
static void fde_ecf00(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 16;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ECF10: not read further (by use): calls fde_ee2c0 */
static void fde_ecf10(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 15;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECF30: not read further (by use): calls fde_ee240 */
static void fde_ecf30(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 15;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ECF40: not read further (by use): calls fde_ee140 */
static void fde_ecf40(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 15;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ECF50: not read further (by use): calls fde_ee2c0 */
static void fde_ecf50(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 14;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECF70: not read further (by use): calls fde_ee240 */
static void fde_ecf70(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 14;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ECF80: not read further (by use): calls fde_ee140 */
static void fde_ecf80(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 14;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ECF90: not read further (by use): calls fde_ee2c0 */
static void fde_ecf90(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 13;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECFB0: not read further (by use): calls fde_ee240 */
static void fde_ecfb0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 13;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ECFC0: not read further (by use): calls fde_ee140 */
static void fde_ecfc0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 13;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ECFD0: not read further (by use): calls fde_ee2c0 */
static void fde_ecfd0(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 12;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ECFF0: not read further (by use): calls fde_ee240 */
static void fde_ecff0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 12;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED000: not read further (by use): calls fde_ee140 */
static void fde_ed000(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 12;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED010: not read further (by use): calls fde_ee2c0 */
static void fde_ed010(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 11;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED030: not read further (by use): calls fde_ee240 */
static void fde_ed030(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 11;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED040: not read further (by use): calls fde_ee140 */
static void fde_ed040(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 11;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED050: not read further (by use): calls fde_ee2c0 */
static void fde_ed050(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 10;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED070: not read further (by use): calls fde_ee240 */
static void fde_ed070(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 10;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED080: not read further (by use): calls fde_ee140 */
static void fde_ed080(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 10;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED090: not read further (by use): calls fde_ee2c0 */
static void fde_ed090(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 9;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED0B0: not read further (by use): calls fde_ee240 */
static void fde_ed0b0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 9;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED0C0: not read further (by use): calls fde_ee140 */
static void fde_ed0c0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 9;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED0D0: not read further (by use): calls fde_ee2c0 */
static void fde_ed0d0(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 8;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED0F0: not read further (by use): calls fde_ee240 */
static void fde_ed0f0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 8;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED100: not read further (by use): calls fde_ee140 */
static void fde_ed100(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 8;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED110: not read further (by use): calls fde_ee2c0 */
static void fde_ed110(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 7;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED130: not read further (by use): calls fde_ee240 */
static void fde_ed130(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 7;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED140: not read further (by use): calls fde_ee140 */
static void fde_ed140(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 7;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED150: not read further (by use): calls fde_ee2c0 */
static void fde_ed150(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 6;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED170: not read further (by use): calls fde_ee240 */
static void fde_ed170(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 6;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED180: not read further (by use): calls fde_ee140 */
static void fde_ed180(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 6;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED190: not read further (by use): calls fde_ee2c0 */
static void fde_ed190(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 5;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED1B0: not read further (by use): calls fde_ee240 */
static void fde_ed1b0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 5;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED1C0: not read further (by use): calls fde_ee140 */
static void fde_ed1c0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 5;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED1D0: not read further (by use): calls fde_ee2c0 */
static void fde_ed1d0(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 4;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED1F0: not read further (by use): calls fde_ee240 */
static void fde_ed1f0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 4;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED200: not read further (by use): calls fde_ee140 */
static void fde_ed200(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 4;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED210: not read further (by use): calls fde_ee2c0 */
static void fde_ed210(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 3;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED230: not read further (by use): calls fde_ee240 */
static void fde_ed230(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 3;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED240: not read further (by use): calls fde_ee140 */
static void fde_ed240(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 3;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED250: not read further (by use): calls fde_ee2c0 */
static void fde_ed250(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 2;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED270: not read further (by use): calls fde_ee240 */
static void fde_ed270(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 2;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED280: not read further (by use): calls fde_ee140 */
static void fde_ed280(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 2;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED290: not read further (by use): calls fde_ee2c0 */
static void fde_ed290(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 1;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED2B0: not read further (by use): calls fde_ee240 */
static void fde_ed2b0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 1;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED2C0: not read further (by use): calls fde_ee140 */
static void fde_ed2c0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 1;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED2D0: not read further (by use): calls fde_ee2c0 */
static void fde_ed2d0(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 0;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_80B10(ctx, base); return;
}

/* 0x807ED2F0: not read further (by use): calls fde_ee240 */
static void fde_ed2f0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 0;
    hle_fn_2_80A90(ctx, base); return;
}

/* 0x807ED300: not read further (by use): calls fde_ee140 */
static void fde_ed300(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 0;
    hle_fn_2_80990(ctx, base); return;
}

/* 0x807ED310: daFloorDokanEight_c::create (vtable 0x8095A368 + 0x8) */
static void fde_create(GM_CTX) {
    I2_FN(0x807ED310u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    R(9) = gm_u32(R(3) + FB_PARAM);
    NV_R(29, FDE_RO_6CB0);
    R(4) = 0x43300000u;
    LFS(4, R(29) + 40);
    R(5) = rotl32(R(9), 28) & 0xFu;
    LFS(0, R(29) + 44);
    R(6) = rotl32(R(9), 20) & 0xF000u;
    R(0) = gm_u8(R(3) + 911);
    R(6) = (int16_t)R(6);
    FS(2, F(4) / F(0));
    R(6) = (uint32_t)-(int32_t)R(6);
    LFS(1, R(29) + 48);
    R(8) = R(9) & 0x1u;
    LFS(0, R(29) + 56);
    R(7) = rotl32(R(9), 24) & 0xFu;
    FS(5, F(1) * F(2));
    gm_set_u32(sp + 180, R(5));
    { uint32_t ea_ = (R(29) + 120); FU(3) = ld64(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u32(sp + 176, R(4));
    NV_R(19, R(3));
    { uint32_t ea_ = sp + 176; FU(2) = ld64(base, ea_); }
    LFS(1, R(29) + 52);
    FS(2, F(2) - F(3));
    STFS(R(3) + 220, 4);
    STFS(R(3) + 224, 4);
    FS(2, F(4) + F(2));
    STFS(R(3) + 228, 4);
    FS(1, F(1) * F(2));
    gm_set_u8(R(3) + 840, (uint8_t)R(8));
    gm_set_u8(R(3) + 14156, (uint8_t)R(7));
    FS(1, F(5) * F(1));
    st16(base, (R(3) + 14128), R(6));
    FU(1) = fctiw_bits(F(1), 1);
    st16(base, (R(3) + 260), R(6));
    { uint32_t ea_ = sp + 184; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 188);
    STFS(R(3) + 180, 0);
    st16(base, (R(3) + 14130), R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(29) + 60);
        STFS(R(3) + 180, 0);
    }
    R(4) = rotl32(R(9), 16) & 0xFu;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 188, R(4));
    { uint32_t ea_ = (R(29) + 120); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 184, R(0));
    LFS(1, R(29) + 48);
    { uint32_t ea_ = sp + 184; FU(2) = ld64(base, ea_); }
    LFS(0, R(3) + 180);
    FS(2, F(2) - F(3));
    FS(1, F(1) * F(2));
    FS(0, F(0) - F(1));
    STFS(R(3) + 180, 0);
    R(3) = R(19);
    BL(0x807ED420u, hle_fn_2_80440);
    R(3) = R(19);
    BL(0x807ED428u, hle_fn_2_804F0);
    R(3) = R(29) + 24;
    LFS(31, R(29) + 64);
    LFS(0, R(3) + 12);
    NV_R(24, R(19));
    LFS(1, R(3) + 4);
    NV_R(23, R(19) + 980);
    FU(2) = fctiw_bits(F(0), 1);
    LFS(0, R(3) + 8);
    FU(29) = fctiw_bits(F(1), 1);
    NV_R(26, 0);
    { uint32_t ea_ = sp + 176; st64(base, ea_, FU(2)); }
    FU(30) = fctiw_bits(F(0), 1);
    NV_R(25, gm_u32(sp + 180));
    NV_R(22, 0x80430000u);
    NV_R(21, 13);
    NV_R(20, 0x10000u);
    for (;;) {
        FU(3) = FU(31) ^ 0x8000000000000000ull;
        LFS(2, R(29) + 68);
        { uint32_t ea_ = (uint32_t)sp + 184; st64(base, ea_, ctx->f[29].u); }
        FU(1) = FU(31);
        R(0) = (int16_t)ld16(base, (R(19) + 14128));
        FU(4) = FU(2);
        { uint32_t ea_ = (uint32_t)sp + 176; st64(base, ea_, ctx->f[30].u); }
        R(0) = R(25) + R(0);
        FU(5) = FU(3);
        R(6) = gm_u32(sp + 188);
        R(7) = gm_u32(sp + 180);
        R(3) = R(23);
        R(4) = R(19);
        R(5) = (int16_t)R(0);
        R(8) = 1;
        R(9) = 1;
        BL(0x807ED4ACu, hle_fn_800DB740);
        R(0) = gm_u8(R(22) - 25304);
        R(3) = R(23);
        gm_set_u8(R(24) + 1054, (uint8_t)R(0));
        gm_set_u8(R(24) + 1051, (uint8_t)R(21));
        gm_set_u32(R(24) + 1040, R(20));
        BL(0x807ED4C4u, hle_addToList__13BasicColliderFv);
        NV_R(26, R(26) + 1);
        NV_R(23, R(23) + 116);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 8);
        NV_R(24, R(24) + 116);
        NV_R(25, R(25) + 8192);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(0, R(29) + 72);
    R(3) = R(19) + 2036;
    R(4) = R(19) + 3124;
    R(5) = 0;
    FS(0, F(31) - F(0));
    cr_cmp_u(ctx, 1, R(3), R(4));
    STFS(R(19) + 14116, 0);
    if (CR_BIT(ctx, 4)) {
        R(8) = R(4) - R(3);
        R(6) = 0x78780000u;
        R(9) = R(8) + 135;
        R(7) = R(4) - 1088;
        R(0) = R(6) + 30841;
        R(0) = (((int64_t)(int32_t)R(0) * (int32_t)R(9)) >> 32);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (v_ >> 6); }
        R(6) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) + R(6);
        if (CMPS(R(0), 8) > 0) {
            R(6) = 0;
            if (!CR_BIT(ctx, 5)) {
                R(0) = R(8) & 0x80000000u;
                CR0(ctx, R(0));
                R(8) = 1;
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(9) & 0x80000000u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(8) = 0;
                    }
                }
                if (CMPS(R(8), 0) != 0) {
                    R(6) = 1;
                }
            }
            if (CMPS(R(6), 0) != 0) {
                R(6) = R(7) + 1087;
                R(0) = 1088;
                R(6) = R(6) - R(3);
                R(6) = divwu(R(6), R(0));
                ctx->ctr = R(6);
                if (CMPU(R(3), R(7)) < 0) {
                    for (;;) {
                        R(0) = (int16_t)ld16(base, (R(19) + 256));
                        st16(base, (R(3) + 128), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 258));
                        st16(base, (R(3) + 130), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 260));
                        R(0) = R(0) - R(5);
                        st16(base, (R(3) + 132), R(0));
                        R(5) = R(5) + 8192;
                        R(0) = (int16_t)ld16(base, (R(19) + 256));
                        st16(base, (R(3) + 264), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 258));
                        st16(base, (R(3) + 266), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 260));
                        R(0) = R(0) - R(5);
                        st16(base, (R(3) + 268), R(0));
                        R(5) = R(5) + 8192;
                        R(0) = (int16_t)ld16(base, (R(19) + 256));
                        st16(base, (R(3) + 400), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 258));
                        st16(base, (R(3) + 402), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 260));
                        R(0) = R(0) - R(5);
                        st16(base, (R(3) + 404), R(0));
                        R(5) = R(5) + 8192;
                        R(0) = (int16_t)ld16(base, (R(19) + 256));
                        st16(base, (R(3) + 536), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 258));
                        st16(base, (R(3) + 538), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 260));
                        R(0) = R(0) - R(5);
                        st16(base, (R(3) + 540), R(0));
                        R(5) = R(5) + 8192;
                        R(0) = (int16_t)ld16(base, (R(19) + 256));
                        st16(base, (R(3) + 672), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 258));
                        st16(base, (R(3) + 674), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 260));
                        R(0) = R(0) - R(5);
                        st16(base, (R(3) + 676), R(0));
                        R(5) = R(5) + 8192;
                        R(0) = (int16_t)ld16(base, (R(19) + 256));
                        st16(base, (R(3) + 808), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 258));
                        st16(base, (R(3) + 810), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 260));
                        R(0) = R(0) - R(5);
                        st16(base, (R(3) + 812), R(0));
                        R(5) = R(5) + 8192;
                        R(0) = (int16_t)ld16(base, (R(19) + 256));
                        st16(base, (R(3) + 944), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 258));
                        st16(base, (R(3) + 946), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 260));
                        R(0) = R(0) - R(5);
                        st16(base, (R(3) + 948), R(0));
                        R(5) = R(5) + 8192;
                        R(0) = (int16_t)ld16(base, (R(19) + 256));
                        st16(base, (R(3) + 1080), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 258));
                        st16(base, (R(3) + 1082), R(0));
                        R(0) = (int16_t)ld16(base, (R(19) + 260));
                        R(0) = R(0) - R(5);
                        st16(base, (R(3) + 1084), R(0));
                        R(5) = R(5) + 8192;
                        R(3) = R(3) + 1088;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(6) = R(4) + 135;
        R(0) = 136;
        R(6) = R(6) - R(3);
        R(6) = divwu(R(6), R(0));
        ctx->ctr = R(6);
        if (CMPU(R(3), R(4)) < 0) {
            for (;;) {
                R(0) = (int16_t)ld16(base, (R(19) + 256));
                st16(base, (R(3) + 128), R(0));
                R(0) = (int16_t)ld16(base, (R(19) + 258));
                st16(base, (R(3) + 130), R(0));
                R(0) = (int16_t)ld16(base, (R(19) + 260));
                R(0) = R(0) - R(5);
                st16(base, (R(3) + 132), R(0));
                R(5) = R(5) + 8192;
                R(3) = R(3) + 136;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    FU(0) = FU(31) ^ 0x8000000000000000ull;
    LFS(11, R(29) + 76);
    LFS(5, R(29) + 96);
    LFS(10, R(29) + 68);
    NV_R(25, R(19));
    STFS(R(19) + 212, 0);
    NV_R(23, R(19));
    LFS(9, R(29) + 80);
    NV_R(28, FDE_DATA_A1D8);
    LFS(8, R(29) + 84);
    NV_R(27, R(19) + 3124);
    LFS(7, R(29) + 88);
    NV_R(26, R(19) + 8596);
    LFS(4, R(29) + 100);
    NV_R(24, R(19) + 14068);
    LFS(3, R(29) + 104);
    NV_R(30, sp + 64);
    LFS(6, R(29) + 92);
    NV_R(21, 0);
    LFS(2, R(29) + 108);
    NV_R(20, 0);
    LFS(1, R(29) + 112);
    NV_R(31, 10);
    LFS(0, R(29) + 52);
    STFS(R(19) + 208, 10);
    STFS(R(19) + 216, 10);
    LFS(10, R(29) + 40);
    STFS(sp + 64, 10);
    STFS(sp + 68, 10);
    STFS(sp + 72, 10);
    STFS(sp + 152, 9);
    NV_R(22, (int16_t)ld16(base, (R(19) + 14128)));
    STFS(sp + 156, 8);
    STFS(sp + 128, 7);
    STFS(sp + 132, 11);
    STFS(sp + 160, 6);
    STFS(sp + 164, 5);
    STFS(sp + 136, 4);
    STFS(sp + 140, 11);
    STFS(sp + 168, 3);
    STFS(sp + 172, 5);
    STFS(sp + 144, 2);
    STFS(sp + 148, 11);
    STFS(sp + 104, 9);
    STFS(sp + 108, 8);
    STFS(sp + 80, 7);
    STFS(sp + 84, 11);
    STFS(sp + 112, 1);
    STFS(sp + 116, 5);
    STFS(sp + 88, 4);
    STFS(sp + 92, 11);
    STFS(sp + 120, 3);
    STFS(sp + 124, 5);
    STFS(sp + 96, 0);
    STFS(sp + 100, 11);
    for (;;) {
        NV_R(29, rotl32(R(21), 3) & 0xFFFFFFF8u);
        R(3) = sp + 152;
        R(3) = R(3) + R(29);
        R(5) = sp + 128;
        R(5) = R(5) + R(29);
        LFS(0, R(3) + 4);
        LFS(1, R(3) + 0);
        R(3) = R(27);
        LFS(2, R(5) + 4);
        R(4) = R(19);
        LFS(3, R(5) + 0);
        R(5) = sp + 40;
        STFS(sp + 40, 1);
        R(6) = sp + 32;
        R(7) = gm_u32(R(28) + 0);
        R(10) = 1;
        STFS(sp + 44, 0);
        R(8) = gm_u32(R(28) + 4);
        STFS(sp + 32, 3);
        R(9) = gm_u32(R(28) + 8);
        STFS(sp + 36, 2);
        R(0) = gm_u8(R(19) + 911);
        gm_set_u32(sp + 8, R(0));
        gm_set_u32(sp + 12, R(30));
        BL(0x807ED808u, hle_fn_8007FAD0);
        R(3) = sp + 104;
        R(5) = sp + 80;
        R(3) = R(3) + R(29);
        R(7) = gm_u32(R(28) + 0);
        R(5) = R(5) + R(29);
        LFS(0, R(3) + 4);
        LFS(1, R(3) + 0);
        R(3) = R(26);
        LFS(2, R(5) + 4);
        R(4) = R(19);
        LFS(3, R(5) + 0);
        R(5) = sp + 24;
        STFS(sp + 24, 1);
        R(6) = sp + 16;
        R(8) = gm_u32(R(28) + 4);
        R(10) = 1;
        STFS(sp + 28, 0);
        R(9) = gm_u32(R(28) + 8);
        STFS(sp + 16, 3);
        STFS(sp + 20, 2);
        R(0) = gm_u8(R(19) + 911);
        gm_set_u32(sp + 8, R(0));
        gm_set_u32(sp + 12, R(30));
        BL(0x807ED868u, hle_fn_8007FAD0);
        st16(base, (R(25) + 14068), R(22));
        R(3) = R(27);
        R(4) = R(24);
        BL(0x807ED878u, hle_setPtrToRotation__7PhysicsFPs);
        R(3) = R(26);
        R(4) = R(24);
        BL(0x807ED884u, hle_setPtrToRotation__7PhysicsFPs);
        if (CMPS(R(21), 0) == 0) {
            gm_set_u32(R(23) + 3328, R(31));
            gm_set_u32(R(23) + 8800, R(31));
        } else {
            R(0) = gm_u32(R(23) + 3332);
            R(0) = R(0) | 0x800000u;
            gm_set_u32(R(23) + 3332, R(0));
            R(0) = gm_u32(R(23) + 8804);
            R(0) = R(0) | 0x800000u;
            gm_set_u32(R(23) + 8804, R(0));
        }
        R(0) = gm_u32(R(23) + 3332);
        R(3) = R(27);
        R(0) = R(0) | 0x380000u;
        gm_set_u32(R(23) + 3332, R(0));
        BL(0x807ED8C4u, hle_entry__9dBg_ctr_cFv);
        R(0) = gm_u32(R(23) + 8804);
        R(3) = R(26);
        R(0) = R(0) | 0x4380000u;
        gm_set_u32(R(23) + 8804, R(0));
        BL(0x807ED8D8u, hle_entry__9dBg_ctr_cFv);
        NV_R(21, R(21) + 1);
        if (CMPS(R(21), 3) >= 0) {
            NV_R(21, 0);
            NV_R(22, R(22) + 8192);
        }
        NV_R(20, R(20) + 1);
        NV_R(27, R(27) + 228);
        cr_cmp_s(ctx, 0, (int32_t)R(20), 24);
        NV_R(26, R(26) + 228);
        NV_R(25, R(25) + 2);
        NV_R(24, R(24) + 2);
        NV_R(23, R(23) + 228);
        NV_R(28, R(28) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = -1;
    gm_set_u8(R(19) + 14157, (uint8_t)R(0));
    LFS(0, R(19) + 172);
    R(3) = 0x80430000u;
    STFS(sp + 48, 0);
    R(0) = 0;
    R(3) = gm_u32(R(3) - 25280);
    R(4) = sp + 48;
    LFS(0, R(19) + 176);
    FS(0, F(0) - F(31));
    STFS(sp + 56, 31);
    STFS(sp + 52, 0);
    gm_set_u32(sp + 60, R(0));
    BL(0x807ED948u, fn_80066890);
    gm_set_u32(R(19) + 14120, R(3));
    R(3) = R(19) + 916;
    R(12) = gm_u32(R(19) + 916);
    R(4) = FDE_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807ED968u; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 296; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 288; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 280; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 272; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 264; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 256; ctx->f[29].u = ld64(base, ea_); }
    R(11) = sp + 256;
}

/* 0x807ED9A0: daFloorDokanEight_c::execute (vtable 0x8095A368 + 0x20) */
static void fde_execute(GM_CTX) {
    I2_FN(0x807ED9A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807ED9C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = -1;
    gm_set_u8(R(31) + 14157, (uint8_t)R(0));
    R(3) = R(31);
    R(4) = 0;
    BL(0x807ED9DCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807EDA00: daFloorDokanEight_c::draw (vtable 0x8095A368 + 0x2C) */
static void fde_draw(GM_CTX) {
    I2_FN(0x807EDA00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(2, F_400);
    NV_R(28, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_X);
    FS(2, F(0) - F(2));
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x807EDA64u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(28) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807EDA78u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(28) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807EDA8Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(28) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807EDAA0u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(28) + 1972;
    R(4) = R(28) + 124;
    BL(0x807EDAACu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(28) + 1972;
    R(4) = R(28) + AC_SCALE_X;
    BL(0x807EDAB8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(28) + 1972;
    R(4) = 0;
    BL(0x807EDAC4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(28) + 1972);
    R(3) = R(28) + 1972;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EDAD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)ld16(base, (R(28) + 14128));
    NV_R(30, R(28) + 2036);
    NV_R(29, R(28) + 3124);
    { uint32_t a_ = R(0); R(0) = 0xFFFFC000u - a_; ctx->xer_ca = 0xFFFFC000u >= a_; }
    NV_R(31, (int16_t)R(0));
    for (;;) {
        if (CMPU(R(30), R(29)) >= 0) break;
        GM_LOOP();
        R(3) = R(28);
        R(4) = R(30);
        R(5) = (int16_t)R(31);
        BL(0x807EDB00u, hle_fn_2_80600);
        NV_R(31, R(31) + 8192);
        NV_R(30, R(30) + 136);
    }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x807EDB40: daFloorDokanEight_c::doDelete (vtable 0x8095A368 + 0x14) */
static void fde_doDelete(GM_CTX) {
    I2_FN(0x807EDB40u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3) + 980);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(30);
        BL(0x807EDB70u, hle_fn_800DAED0);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 116);
        if (CMPS(R(31), 8) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, R(28) + 3124);
    NV_R(30, R(28) + 8596);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x807EDB94u, hle_release__9dBg_ctr_cFv);
        R(3) = R(30);
        BL(0x807EDB9Cu, hle_release__9dBg_ctr_cFv);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 228);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 24);
        NV_R(31, R(31) + 228);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(28) + 14120);
    if (CMPS(R(4), -1) != 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25280);
        BL(0x807EDBC8u, fn_80066860);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807EDBF0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void fde_createModel_dbf0(GM_CTX) {
    I2_FN(0x807EDBF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1908;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807EDC24u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80960000u);
    R(5) = FDE_DATA_A2F8;
    R(4) = R(31) - 23784;
    R(3) = R(3) + 4;
    BL(0x807EDC44u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1964, R(3));
    R(3) = R(30) + 1964;
    R(4) = R(31) - 23784;
    BL(0x807EDC54u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1972;
    R(4) = sp + 8;
    R(5) = R(30) + 1908;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807EDC74u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1908;
    BL(0x807EDC7Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807EDCA0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void fde_createModel_dca0(GM_CTX) {
    I2_FN(0x807EDCA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, FDE_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1936;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807EDCE4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 360;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 380;
    R(3) = R(3) + 4;
    BL(0x807EDCFCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1968, R(3));
    NV_R(30, R(28) + 2036);
    NV_R(29, R(28) + 3124);
    for (;;) {
        if (CMPU(R(30), R(29)) >= 0) break;
        GM_LOOP();
        R(3) = R(28) + 1968;
        R(4) = R(31) + 392;
        BL(0x807EDD18u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(30);
        R(4) = sp + 12;
        R(5) = R(28) + 1936;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x807EDD38u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(30);
        BL(0x807EDD40u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1968;
        R(4) = R(31) + 404;
        BL(0x807EDD4Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 64;
        R(4) = sp + 8;
        R(5) = R(28) + 1936;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x807EDD6Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(30) + 64;
        BL(0x807EDD74u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(30, R(30) + 136);
    }
    R(3) = R(28) + 1936;
    BL(0x807EDD88u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807EDDB0: probably the model's matrix (setDrawMatrix / calcWorld); calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 260 (by use) */
static void fde_calcModel_ddb0(GM_CTX) {
    I2_FN(0x807EDDB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    LFS(6, R(3) + AC_POS_X);
    NV_R(31, FDE_RO_6CB0);
    LFS(4, R(3) + AC_POS_Z);
    LFS(5, R(3) + AC_POS_Y);
    NV_R(29, R(4));
    R(7) = (int16_t)ld16(base, (R(4) + 128));
    R(8) = sp + 14;
    R(6) = (int16_t)ld16(base, (R(4) + 130));
    NV_R(28, R(3));
    R(0) = ld16(base, (R(3) + AC_ANGLE_Z));
    NV_R(30, R(5));
    LFS(1, R(31) + 128);
    R(4) = (int16_t)ld16(base, (R(4) + 132));
    R(0) = (int16_t)R(0);
    LFS(2, R(31) + 40);
    FS(3, F(4) - F(1));
    LFS(0, R(31) + 64);
    R(4) = R(4) + R(0);
    STFS(sp + 60, 2);
    FS(1, F(5) - F(0));
    LFS(30, R(31) + 132);
    LFS(0, R(31) + 136);
    STFS(sp + 64, 2);
    FS(31, F(30) - F(0));
    STFS(sp + 68, 2);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    STFS(sp + 72, 6);
    R(0) = R(0) - R(5);
    st16(base, sp + 14, R(0));
    STFS(sp + 76, 5);
    STFS(sp + 80, 3);
    st16(base, sp + 40, R(7));
    st16(base, sp + 42, R(6));
    st16(base, sp + 44, R(4));
    STFS(sp + 48, 6);
    STFS(sp + 56, 4);
    STFS(sp + 52, 1);
    { uint32_t ea_ = (R(8) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 140);
    FS(1, F(0) * F(1));
    BL(0x807EDE7Cu, hle_CosFIdx__Q24nw4r4mathFf);
    FS(1, F(30) * F(1));
    LFS(0, sp + 48);
    R(0) = (int16_t)ld16(base, (R(28) + AC_ANGLE_Z));
    R(3) = sp + 12;
    FS(0, F(0) + F(1));
    R(0) = R(0) - R(30);
    st16(base, sp + 12, R(0));
    STFS(sp + 72, 0);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 140);
    FS(1, F(0) * F(1));
    BL(0x807EDEACu, hle_SinFIdx__Q24nw4r4mathFf);
    FS(2, F(30) * F(1));
    LFS(0, sp + 52);
    LFS(3, sp + 80);
    R(3) = R(28) + 124;
    LFS(1, sp + 72);
    FS(2, F(0) + F(2));
    STFS(sp + 76, 2);
    BL(0x807EDECCu, PSMTXTrans_801C0BD0);
    NV_R(26, ld16(base, sp + 42));
    R(3) = R(28) + 124;
    st16(base, sp + 36, R(26));
    R(4) = sp + 36;
    BL(0x807EDEE0u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 40);
    R(3) = R(28) + 124;
    st16(base, sp + 32, R(0));
    R(4) = sp + 32;
    BL(0x807EDEF4u, hle_applyRotationX__4mMtxFPs);
    NV_R(27, ld16(base, sp + 44));
    R(3) = R(28) + 124;
    st16(base, sp + 28, R(27));
    R(4) = sp + 28;
    BL(0x807EDF08u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(29);
    R(4) = R(28) + 124;
    BL(0x807EDF14u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29);
    R(4) = sp + 60;
    BL(0x807EDF20u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29);
    R(4) = 0;
    BL(0x807EDF2Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EDF40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)ld16(base, (R(28) + AC_ANGLE_Z));
    R(3) = sp + 10;
    R(0) = R(0) - R(30);
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 140);
    FS(1, F(0) * F(1));
    BL(0x807EDF60u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(1, F(31) * F(1));
    LFS(0, sp + 48);
    R(0) = (int16_t)ld16(base, (R(28) + AC_ANGLE_Z));
    R(3) = sp + 8;
    FS(0, F(0) + F(1));
    R(0) = R(0) - R(30);
    st16(base, sp + 8, R(0));
    STFS(sp + 72, 0);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 140);
    FS(1, F(0) * F(1));
    BL(0x807EDF90u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(2, F(31) * F(1));
    LFS(0, sp + 52);
    LFS(3, sp + 80);
    R(3) = R(28) + 124;
    LFS(1, sp + 72);
    FS(2, F(0) + F(2));
    STFS(sp + 76, 2);
    BL(0x807EDFB0u, PSMTXTrans_801C0BD0);
    st16(base, sp + 24, R(26));
    R(3) = R(28) + 124;
    R(4) = sp + 24;
    BL(0x807EDFC0u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 40);
    R(3) = R(28) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x807EDFD4u, hle_applyRotationX__4mMtxFPs);
    st16(base, sp + 16, R(27));
    R(3) = R(28) + 124;
    R(4) = sp + 16;
    BL(0x807EDFE4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(29) + 64;
    R(4) = R(28) + 124;
    BL(0x807EDFF0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 64;
    R(4) = sp + 60;
    BL(0x807EDFFCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 64;
    R(4) = 0;
    BL(0x807EE008u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(29) + 64);
    R(3) = R(29) + 64;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EE01Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 112;
}

/* 0x807EE050: not read further (by use): no calls */
static void fde_ee050(GM_CTX) {
    cr_cmp_s(ctx, 1, (int32_t)R(3), 3);
    if ((CR_BIT(ctx, 4))) return;
    R(4) = 0x55550000u;
    R(0) = R(4) + 21846;
    R(4) = (((int64_t)(int32_t)R(0) * (int32_t)R(3)) >> 32);
    R(0) = rotl32(R(4), 1) & 0x1u;
    R(0) = R(4) + R(0);
    if (CMPS(R(0), 8) > 0) {
        R(4) = 0;
        R(5) = 0;
        R(0) = 0;
        if (!CR_BIT(ctx, 4)) {
            R(0) = 1;
        }
        if (CMPS(R(0), 0) != 0) {
            R(7) = R(3) & 0x80000000u;
            R(6) = 1;
            R(0) = R(7) + 0x80000000u;
            if (CMPU(R(0), 0x0u) == 0) {
                R(0) = R(3) - 3;
                R(0) = R(0) & 0x80000000u;
                if (CMPS(R(7), R(0)) != 0) {
                    R(6) = 0;
                }
            }
            if (CMPS(R(6), 0) != 0) {
                R(5) = 1;
            }
        }
        if (CMPS(R(5), 0) != 0) {
            R(0) = R(3) - 3;
            R(5) = 1;
            R(0) = R(0) & 0x80000000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) & 0x80000000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = 0;
                }
            }
            if (CMPS(R(5), 0) != 0) {
                R(4) = 1;
            }
        }
        if (CMPS(R(4), 0) != 0) {
            R(4) = R(3) - 3;
            R(0) = 24;
            R(4) = divwu(R(4), R(0));
            ctx->ctr = R(4);
            if (CMPS(R(3), 27) >= 0) {
                for (;;) {
                    R(3) = R(3) - 24;
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
    }
    R(0) = 3;
    R(0) = divwu(R(3), R(0));
    ctx->ctr = R(0);
    if (CMPS(R(3), 3) < 0) return;
    for (;;) {
        R(3) = R(3) - 3;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x807EE140: not read further (by use): calls fde_ee050, testFlag__10daPlBase_cFi, HurtMarioBecauseOfBeingSquashed */
static void fde_ee140(GM_CTX) {
    I2_FN(0x807EE140u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(3) = R(29);
    BL(0x807EE180u, hle_fn_2_808A0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = ((int32_t)R(29) * 228);
        R(3) = R(30) + R(0);
        R(0) = gm_u32(R(3) + 3340);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 164;
            BL(0x807EE1A8u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x807EE1C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                gm_set_u8(R(30) + 14157, (uint8_t)R(0));
                gm_set_u32(R(30) + 14160, R(29));
            }
        }
    }
    R(0) = ((int32_t)R(29) * 228);
    R(3) = 0x80930000u;
    LFS(0, F_0_6CF4);
    R(3) = R(30) + R(0);
    LFS(3, R(3) + 3288);
    LFS(1, R(3) + 3296);
    LFS(2, R(3) + 3284);
    FS(3, F(3) - F(1));
    LFS(1, R(3) + 3292);
    FS(1, F(2) - F(1));
    STFS(sp + 12, 3);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(sp + 8, 1);
    if (CR_BIT(ctx, 1)) {
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 1;
        BL(0x807EE218u, hle_HurtMarioBecauseOfBeingSquashed);
    }
}

/* 0x807EE240: not read further (by use): calls HurtMarioBecauseOfBeingSquashed */
static void fde_ee240(GM_CTX) {
    I2_FN(0x807EE240u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(0) = ((int32_t)R(3) * 228);
    R(3) = 0x80930000u;
    LFS(0, F_0_6CF4);
    R(3) = R(4) + R(0);
    LFS(3, R(3) + 3288);
    LFS(1, R(3) + 3296);
    LFS(2, R(3) + 3284);
    FS(3, F(3) - F(1));
    LFS(1, R(3) + 3292);
    FS(1, F(2) - F(1));
    STFS(sp + 12, 3);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(sp + 8, 1);
    if (CR_BIT(ctx, 0)) {
        R(3) = R(5);
        R(5) = 2;
        BL(0x807EE2A4u, hle_HurtMarioBecauseOfBeingSquashed);
    }
}

/* 0x807EE2C0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed */
static void fde_ee2c0(GM_CTX) {
    I2_FN(0x807EE2C0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(0) = ((int32_t)R(3) * 228);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    R(3) = R(4) + R(0);
    LFS(3, R(3) + 3288);
    LFS(2, R(3) + 3296);
    LFS(1, R(3) + 3284);
    LFS(0, R(3) + 3292);
    FS(2, F(3) - F(2));
    FS(1, F(1) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 8, 1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80930000u;
        LFS(0, F_0_6CF4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(3) = R(5);
        R(5) = 6;
        BL(0x807EE32Cu, hle_HurtMarioBecauseOfBeingSquashed);
        return;
    }
    R(3) = 0x80930000u;
    LFS(0, F_0_6CF4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(5);
        R(5) = 5;
        BL(0x807EE34Cu, hle_HurtMarioBecauseOfBeingSquashed);
    }
}

/* 0x807EE360: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 840, + 14130, + 14148, + 14149, + 14150, + 14151 */
static void fde_ee360(GM_CTX) {
    I2_FN(0x807EE360u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = 0;
    NV_R(29, FDE_RO_6CB0);
    NV_R(31, R(3));
    LFS(0, R(29) + 68);
    NV_R(27, R(31));
    gm_set_u32(R(3) + 14124, R(0));
    NV_R(28, 0);
    NV_R(30, 1);
    gm_set_u8(R(3) + 14148, (uint8_t)R(0));
    STFS(R(3) + 14132, 0);
    gm_set_u8(R(3) + 14149, (uint8_t)R(0));
    STFS(R(3) + 14136, 0);
    gm_set_u8(R(3) + 14150, (uint8_t)R(0));
    STFS(R(3) + 14140, 0);
    gm_set_u8(R(3) + 14151, (uint8_t)R(0));
    STFS(R(3) + 14144, 0);
    for (;;) {
        NV_R(26, gm_u32(R(27) + 996));
        for (;;) {
            if (CMPS(R(26), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(26) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_17 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 908);
                if (CMPU(R(0), 0x1u) != 0) {
                    if (CMPU(R(0), 0x2u) != 0) {
                        skip_17 = 1;
                    }
                }
                if (!skip_17) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807EE408u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    if (CMPS(R(0), -1) != 0) {
                        R(3) = R(31) + R(0);
                        gm_set_u8(R(3) + 14148, (uint8_t)R(30));
                    }
                }
            }
            NV_R(26, gm_u32(R(26) + 12));
        }
        NV_R(28, R(28) + 1);
        NV_R(27, R(27) + 116);
        if (CMPS(R(28), 8) >= 0) break;
        GM_LOOP();
    }
    LFS(29, R(29) + 64);
    NV_R(27, R(31));
    LFS(30, R(29) + 140);
    NV_R(28, sp + 8);
    LFS(31, R(29) + 144);
    NV_R(26, 0);
    NV_R(30, 1);
    for (;;) {
        R(3) = R(31) + R(26);
        R(0) = gm_u8(R(3) + 14152);
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = gm_u8(R(3) + 14148);
            if (CMPS(R(0), 0) == 0) {
                R(0) = (int16_t)ld16(base, (R(31) + 14130));
                st16(base, sp + 8, R(0));
                { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(30) * F(0));
                BL(0x807EE488u, hle_SinFIdx__Q24nw4r4mathFf);
                R(0) = gm_u8(R(31) + 840);
                FS(0, F(29) * F(1));
                if (CMPS(R(0), 0) == 0) {
                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                }
                FS(0, F(31) * F(0));
                STFS(R(27) + 14132, 0);
                gm_set_u32(R(31) + 14124, R(30));
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(27, R(27) + 4);
        if (CMPS(R(26), 4) >= 0) break;
        GM_LOOP();
    }
    R(5) = gm_u8(R(31) + 14148);
    R(4) = gm_u8(R(31) + 14149);
    R(3) = gm_u8(R(31) + 14150);
    R(0) = gm_u8(R(31) + 14151);
    gm_set_u8(R(31) + 14152, (uint8_t)R(5));
    gm_set_u8(R(31) + 14153, (uint8_t)R(4));
    gm_set_u8(R(31) + 14154, (uint8_t)R(3));
    gm_set_u8(R(31) + 14155, (uint8_t)R(0));
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[29].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x807EE510: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, getPlayer__9daPyMng_cFi, fn_80050D40; fields + 172, + 176, + 180, + 14116, + 14156, + 14157, + 14160 */
static void fde_ee510(GM_CTX) {
    I2_FN(0x807EE510u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 14157);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        LFS(1, R(3) + 180);
        R(4) = 0x80930000u;
        LFS(3, R(3) + 172);
        R(5) = sp + 10;
        LFS(2, R(3) + 176);
        STFS(sp + 28, 2);
        LFS(0, F_400);
        STFS(sp + 24, 3);
        FS(0, F(2) - F(0));
        STFS(sp + 32, 1);
        R(0) = gm_u32(R(3) + 14160);
        STFS(sp + 12, 3);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(3) + R(0);
        STFS(sp + 20, 1);
        R(3) = (int16_t)ld16(base, (R(3) + 14068));
        STFS(sp + 16, 0);
        R(0) = R(3) + 16384;
        st16(base, sp + 10, R(0));
        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        NV_R(30, 0x80930000u);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x807EE598u, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(2, R(31) + 14116);
        R(4) = sp + 8;
        LFS(0, sp + 12);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(sp + 24, 0);
        R(0) = gm_u32(R(31) + 14160);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(31) + R(0);
        R(3) = (int16_t)ld16(base, (R(3) + 14068));
        R(0) = R(3) + 16384;
        st16(base, sp + 8, R(0));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(30) + 27964);
        FS(1, F(0) * F(1));
        BL(0x807EE5D8u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(2, R(31) + 14116);
        LFS(0, sp + 16);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(sp + 28, 0);
        R(3) = gm_u8(R(31) + 14157);
        R(3) = (int8_t)R(3);
        BL(0x807EE5F8u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 14160);
            R(5) = sp + 24;
            R(6) = gm_u8(R(31) + 14156);
            R(0) = ((int32_t)R(0) * 228);
            R(4) = R(31) + R(0);
            R(4) = R(4) + 8596;
            BL(0x807EE61Cu, hle_fn_80050D40);
        }
    }
}

/* 0x807EE640: daFloorDokanEight_c::initializeState_Move (its StateID's, sinit) */
static void fde_initializeState_Move(GM_CTX) {
    return;
}

/* 0x807EE650: daFloorDokanEight_c::finalizeState_Move (its StateID's, sinit) */
static void fde_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807EE660: daFloorDokanEight_c::executeState_Move (its StateID's, sinit) */
static void fde_executeState_Move(GM_CTX) {
    I2_FN(0x807EE660u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(30, R(3));
    NV_R(31, FDE_RO_6CB0);
    BL(0x807EE68Cu, hle_fn_2_80BB0);
    R(3) = R(30);
    BL(0x807EE694u, hle_fn_2_80D60);
    R(0) = gm_u8(R(30) + 840);
    if (CMPS(R(0), 0) != 0) {
        R(5) = (int16_t)ld16(base, (R(30) + 14130));
        R(0) = 3;
        R(4) = (int16_t)ld16(base, (R(30) + 260));
        R(3) = R(30);
        R(4) = R(4) - R(5);
        st16(base, (R(30) + 260), R(4));
        ctx->ctr = R(0);
        for (;;) {
            R(4) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = (int16_t)ld16(base, (R(3) + 14068));
            R(0) = R(0) - R(4);
            st16(base, (R(3) + 14068), R(0));
            R(4) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = (int16_t)ld16(base, (R(3) + 14070));
            R(0) = R(0) - R(4);
            st16(base, (R(3) + 14070), R(0));
            R(4) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = (int16_t)ld16(base, (R(3) + 14072));
            R(0) = R(0) - R(4);
            st16(base, (R(3) + 14072), R(0));
            R(4) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = (int16_t)ld16(base, (R(3) + 14074));
            R(0) = R(0) - R(4);
            st16(base, (R(3) + 14074), R(0));
            R(4) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = (int16_t)ld16(base, (R(3) + 14076));
            R(0) = R(0) - R(4);
            st16(base, (R(3) + 14076), R(0));
            R(4) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = (int16_t)ld16(base, (R(3) + 14078));
            R(0) = R(0) - R(4);
            st16(base, (R(3) + 14078), R(0));
            R(4) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = (int16_t)ld16(base, (R(3) + 14080));
            R(0) = R(0) - R(4);
            st16(base, (R(3) + 14080), R(0));
            R(4) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = (int16_t)ld16(base, (R(3) + 14082));
            R(0) = R(0) - R(4);
            st16(base, (R(3) + 14082), R(0));
            R(3) = R(3) + 16;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    } else {
        R(5) = (int16_t)ld16(base, (R(30) + 260));
        R(0) = 3;
        R(4) = (int16_t)ld16(base, (R(30) + 14130));
        R(3) = R(30);
        R(4) = R(5) + R(4);
        st16(base, (R(30) + 260), R(4));
        ctx->ctr = R(0);
        for (;;) {
            R(4) = (int16_t)ld16(base, (R(3) + 14068));
            R(0) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = R(4) + R(0);
            st16(base, (R(3) + 14068), R(0));
            R(4) = (int16_t)ld16(base, (R(3) + 14070));
            R(0) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = R(4) + R(0);
            st16(base, (R(3) + 14070), R(0));
            R(4) = (int16_t)ld16(base, (R(3) + 14072));
            R(0) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = R(4) + R(0);
            st16(base, (R(3) + 14072), R(0));
            R(4) = (int16_t)ld16(base, (R(3) + 14074));
            R(0) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = R(4) + R(0);
            st16(base, (R(3) + 14074), R(0));
            R(4) = (int16_t)ld16(base, (R(3) + 14076));
            R(0) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = R(4) + R(0);
            st16(base, (R(3) + 14076), R(0));
            R(4) = (int16_t)ld16(base, (R(3) + 14078));
            R(0) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = R(4) + R(0);
            st16(base, (R(3) + 14078), R(0));
            R(4) = (int16_t)ld16(base, (R(3) + 14080));
            R(0) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = R(4) + R(0);
            st16(base, (R(3) + 14080), R(0));
            R(4) = (int16_t)ld16(base, (R(3) + 14082));
            R(0) = (int16_t)ld16(base, (R(30) + 14130));
            R(0) = R(4) + R(0);
            st16(base, (R(3) + 14082), R(0));
            R(3) = R(3) + 16;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(3) = R(31) + 24;
    LFS(31, R(31) + 64);
    LFS(0, R(3) + 12);
    NV_R(28, R(30) + 980);
    NV_R(27, 0);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    NV_R(29, gm_u32(sp + 12));
    for (;;) {
        FU(3) = FU(31) ^ 0x8000000000000000ull;
        LFS(2, R(31) + 68);
        R(0) = (int16_t)ld16(base, (R(30) + 260));
        FU(1) = FU(31);
        FU(4) = FU(2);
        R(3) = R(28);
        FU(5) = FU(3);
        R(4) = R(29) + R(0);
        BL(0x807EE830u, hle_fn_800DB7D0);
        R(12) = gm_u32(R(28) + 0);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x807EE844u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(28) + 0);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807EE858u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 116);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 8);
        NV_R(29, R(29) + 8192);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(29, R(30) + 3124);
    NV_R(28, R(30) + 8596);
    NV_R(27, 0);
    for (;;) {
        R(3) = R(29);
        BL(0x807EE880u, hle_calc__9dBg_ctr_cFv);
        R(3) = R(28);
        BL(0x807EE888u, hle_calc__9dBg_ctr_cFv);
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 228);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 24);
        NV_R(29, R(29) + 228);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(30) + 14124);
    if (CMPS(R(0), 0) != 0) {
        LFS(31, R(31) + 68);
        NV_R(27, 0);
        for (;;) {
            LFS(0, R(30) + 14132);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(27);
                BL(0x807EE8C4u, hle_getPlayer__9daPyMng_cFi);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, R(30) + 14132);
                    BL(0x807EE8D4u, hle_modifyPlayerPropertiesWithRollingObject);
                }
            }
            NV_R(27, R(27) + 1);
            NV_R(30, R(30) + 4);
            if (CMPS(R(27), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 48;
}

/* 0x807EE910: daFloorDokanEight_c::dtor (vtable 0x8095A368 + 0x48) */
static void fde_dtor(GM_CTX) {
    I2_FN(0x807EE910u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x80080000u);
        R(5) = 228;
        R(4) = R(31) - 2032;
        R(6) = 24;
        R(3) = R(3) + 8596;
        BL(0x807EE950u, __destroy_arr_802DCA98);
        R(3) = R(29) + 3124;
        R(4) = R(31) - 2032;
        R(5) = 228;
        R(6) = 24;
        BL(0x807EE964u, __destroy_arr_802DCA98);
        R(3) = R(29) + 2036;
        R(4) = FN_FDE_ECCA0;
        R(5) = 136;
        R(6) = 8;
        BL(0x807EE97Cu, __destroy_arr_802DCA98);
        R(3) = R(29) + 1972;
        R(4) = -1;
        BL(0x807EE988u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1936;
        R(4) = -1;
        BL(0x807EE994u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29) + 1908;
        R(4) = -1;
        BL(0x807EE9A0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29) + 980;
        R(4) = D_807BE190;
        R(5) = 116;
        R(6) = 8;
        BL(0x807EE9B8u, __destroy_arr_802DCA98);
        R(3) = R(29);
        R(4) = 0;
        BL(0x807EE9C4u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x807EE9D4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807EEA00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void fde_sinit(GM_CTX) {
    I2_FN(0x807EEA00u);
    gptr sp = gm_frame_sp;
    R(7) = FDE_PROFILE;
    R(3) = R(7) + 640;
    R(6) = R(7) + 652;
    R(5) = R(7) + 664;
    R(4) = R(7) + 676;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 640));
    R(10) = gm_u32(R(7) + 652);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 31152;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 664);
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
    BL(0x807EEA84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 31152;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, FDE_DATA_A490);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_807EEB10;
    R(9) = gm_u32(sp + 24);
    R(5) = FDE_BSS_8640;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 31152, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807EEAF0u, __register_global_object_8076D820);
}

/* 0x807EEC90: the profile's build (AC_FLOOR_GYRATION): new daFloorGyration_c, its constructor inlined (the vtable 0x8095A658) */
static void fg_build(GM_CTX) {
    I2_FN(0x807EEC90u);
    R(3) = 1272;
    BL(0x807EECA8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807EECB8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 996;
        R(4) = FG_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807EECCCu, hle_fn_800DB6F0);
        R(3) = R(31) + 1112;
        BL(0x807EECD4u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1140, R(0));
        R(3) = R(31) + 1144;
        BL(0x807EECE4u, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x807EED00: daFloorGyration_c::create (vtable 0x8095A658 + 0x8) */
static void fg_create(GM_CTX) {
    I2_FN(0x807EED00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, FG_RO_6D48);
    R(6) = gm_u32(R(3) + FB_PARAM);
    R(5) = rotl32(R(6), 12) & 0xFu;
    CR0(ctx, R(5));
    R(4) = R(6) & 0x1u;
    R(0) = rotl32(R(6), 8) & 0xFFu;
    gm_set_u8(R(3) + 840, (uint8_t)R(4));
    gm_set_u32(R(3) + 1220, R(5));
    gm_set_u8(R(3) + 1268, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(30) + 16;
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + R(0);
        LFS(0, R(30) + 44);
        LFS(1, R(4) - 4);
        STFS(R(3) + 1240, 1);
        FS(1, F(0) * F(1));
    } else {
        R(4) = rotl32(R(6), 24) & 0xFFu;
        R(0) = 0x43300000u;
        R(4) = R(4) + 1;
        gm_set_u32(sp + 28, R(4));
        { uint32_t ea_ = (R(30) + 72); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 24, R(0));
        LFS(0, R(30) + 44);
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(1) / F(0));
        STFS(R(3) + 1240, 0);
    }
    LFS(4, R(30) + 48);
    R(5) = rotl32(R(6), 28) & 0xFu;
    R(4) = 0x43300000u;
    LFS(0, R(30) + 56);
    FS(2, F(4) / F(1));
    LFS(1, R(30) + 44);
    R(0) = gm_u8(R(3) + 911);
    gm_set_u32(sp + 28, R(5));
    { uint32_t ea_ = (R(30) + 72); FU(3) = ld64(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    FS(5, F(1) * F(2));
    gm_set_u32(sp + 24, R(4));
    LFS(1, R(30) + 52);
    { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
    STFS(R(3) + 180, 0);
    FS(0, F(2) - F(3));
    FS(0, F(4) + F(0));
    FS(0, F(1) * F(0));
    FS(0, F(5) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    st16(base, (R(3) + 1232), R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 60);
        STFS(R(3) + 180, 0);
    }
    R(4) = rotl32(R(6), 16) & 0xFu;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 36, R(4));
    { uint32_t ea_ = (R(30) + 72); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 32, R(0));
    LFS(1, R(3) + 172);
    { uint32_t ea_ = sp + 32; FU(2) = ld64(base, ea_); }
    LFS(0, R(30) + 44);
    FS(5, F(2) - F(3));
    LFS(3, R(30) + 64);
    LFS(2, R(3) + 1240);
    LFS(4, R(3) + 180);
    FS(5, F(0) * F(5));
    STFS(R(3) + 1208, 1);
    FS(2, F(3) * F(2));
    LFS(0, R(3) + 176);
    FS(1, F(4) - F(5));
    STFS(R(3) + 1236, 2);
    FS(0, F(0) - F(2));
    STFS(R(3) + 180, 1);
    STFS(R(3) + 1216, 1);
    STFS(R(3) + 1212, 0);
    R(3) = R(31);
    BL(0x807EEE54u, hle_fn_2_81A70);
    LFS(1, R(31) + 1236);
    R(4) = R(31);
    LFS(2, R(30) + 68);
    R(3) = R(31) + 996;
    FU(3) = FU(1) ^ 0x8000000000000000ull;
    R(5) = -16384;
    FU(4) = FU(2);
    R(6) = 0;
    R(7) = 0x10000u;
    R(8) = 1;
    FU(5) = FU(3);
    R(9) = 1;
    BL(0x807EEE88u, hle_fn_800DB740);
    R(4) = gm_u32(R(31) + 1220);
    R(3) = 0x80430000u;
    R(3) = gm_u8(R(3) - 25304);
    R(0) = R(4) - 1;
    gm_set_u8(R(31) + 1070, (uint8_t)R(3));
    if (CMPU(R(0), 0x2u) <= 0) {
        R(0) = 13;
        gm_set_u8(R(31) + 1067, (uint8_t)R(0));
    }
    R(4) = 0x10000u;
    R(3) = R(31) + 996;
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 1056, R(0));
    BL(0x807EEEC0u, hle_addToList__13BasicColliderFv);
    LFS(0, R(31) + 1208);
    R(3) = 0x80430000u;
    STFS(sp + 8, 0);
    R(0) = 0;
    R(3) = gm_u32(R(3) - 25280);
    R(4) = sp + 8;
    LFS(0, R(31) + 1212);
    STFS(sp + 12, 0);
    LFS(0, R(31) + 1236);
    STFS(sp + 16, 0);
    gm_set_u32(sp + 20, R(0));
    BL(0x807EEEF0u, fn_80066890);
    gm_set_u32(R(31) + 1224, R(3));
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(31) + 916);
    R(4) = FG_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EEF10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x807EEF30: daFloorGyration_c::execute (vtable 0x8095A658 + 0x20) */
static void fg_execute(GM_CTX) {
    I2_FN(0x807EEF30u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807EEF68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x807EEF70u, hle_fn_2_81B30);
    R(0) = gm_u8(R(29) + 840);
    if (CMPS(R(0), 0) != 0) {
        R(3) = (int16_t)ld16(base, (R(29) + 1232));
        R(0) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Z));
        R(0) = R(0) - R(3);
        st16(base, (R(29) + AC_ANGLE_Z), R(0));
    } else {
        R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Z));
        R(0) = (int16_t)ld16(base, (R(29) + 1232));
        R(0) = R(3) + R(0);
        st16(base, (R(29) + AC_ANGLE_Z), R(0));
    }
    LFS(1, R(29) + 1236);
    NV_R(31, 0x80930000u);
    LFS(2, F_0_6D8C);
    R(3) = R(29) + 996;
    FU(3) = FU(1) ^ 0x8000000000000000ull;
    R(4) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Z));
    FU(4) = FU(2);
    FU(5) = FU(3);
    BL(0x807EEFC4u, hle_fn_800DB7D0);
    R(12) = gm_u32(R(29) + 996);
    R(3) = R(29) + 996;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EEFD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 996);
    R(3) = R(29) + 996;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EEFECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 1228);
    if (CMPS(R(0), 0) != 0) {
        LFS(31, R(31) + 28044);
        NV_R(31, R(29));
        NV_R(30, 0);
        for (;;) {
            LFS(0, R(31) + 1244);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x807EF018u, hle_getPlayer__9daPyMng_cFi);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, R(31) + 1244);
                    BL(0x807EF028u, hle_modifyPlayerPropertiesWithRollingObject);
                }
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x807EF044u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x807EF070: daFloorGyration_c::draw (vtable 0x8095A658 + 0x2C) */
static void fg_draw(GM_CTX) {
    I2_FN(0x807EF070u);
    gptr sp = gm_frame_sp;
    NV_R(31, FG_RO_6D48);
    R(0) = gm_u8(R(31) + 12);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 996; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = 0;
        LFS(1, R(31) + 80);
        R(5) = 8;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807EF0B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(30) + 1220);
    LFS(0, R(30) + AC_POS_Z);
    LFS(1, R(30) + AC_POS_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(30) + AC_POS_X);
    R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    STFS(sp + 40, 2);
    LFS(2, R(30) + 1240);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    st16(base, sp + 20, R(4));
    st16(base, sp + 22, R(3));
    st16(base, sp + 24, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 48);
        STFS(sp + 28, 0);
        STFS(sp + 32, 0);
        STFS(sp + 36, 0);
    } else {
        LFS(0, R(31) + 48);
        STFS(sp + 28, 2);
        STFS(sp + 32, 2);
        STFS(sp + 36, 0);
    }
    LFS(0, R(31) + 64);
    R(3) = R(30) + 124;
    LFS(3, sp + 48);
    FS(2, F(0) * F(2));
    LFS(0, sp + 44);
    LFS(1, sp + 40);
    FS(2, F(0) - F(2));
    BL(0x807EF13Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807EF150u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807EF164u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807EF178u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1144;
    R(4) = R(30) + 124;
    BL(0x807EF184u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1144;
    R(4) = sp + 28;
    BL(0x807EF190u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1144;
    R(4) = 0;
    BL(0x807EF19Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1144);
    R(3) = R(30) + 1144;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EF1B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x807EF1D0: daFloorGyration_c::doDelete (vtable 0x8095A658 + 0x14) */
static void fg_doDelete(GM_CTX) {
    I2_FN(0x807EF1D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 996;
    BL(0x807EF1ECu, hle_fn_800DAED0);
    R(4) = gm_u32(R(31) + 1224);
    if (CMPS(R(4), -1) != 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25280);
        BL(0x807EF204u, fn_80066860);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807EF220: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, adjustFrmHeap__16dHeapAllocator_cFv; fields + 1220 (by use) */
static void fg_createModel_f220(GM_CTX) {
    I2_FN(0x807EF220u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, FG_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1112;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807EF25Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(30) + 1220);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    R(3) = R(31) + 72;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(31) + 192;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(0));
    BL(0x807EF284u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1220);
    R(4) = R(31) + 368;
    gm_set_u32(R(30) + 1140, R(3));
    R(3) = R(30) + 1140;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x807EF2A0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1144;
    R(4) = sp + 8;
    R(5) = R(30) + 1112;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807EF2C0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1112;
    BL(0x807EF2C8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807EF2E0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 840, + 1012, + 1232, + 1236, + 1260, + 1261, + 1262, + 1263 */
static void fg_ef2e0(GM_CTX) {
    I2_FN(0x807EF2E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = 0;
    NV_R(29, FG_RO_6D48);
    gm_set_u32(R(3) + 1228, R(0));
    LFS(0, R(29) + 68);
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1260, (uint8_t)R(0));
    NV_R(30, 1);
    NV_R(28, gm_u32(R(3) + 1012));
    STFS(R(3) + 1244, 0);
    gm_set_u8(R(3) + 1261, (uint8_t)R(0));
    STFS(R(3) + 1248, 0);
    gm_set_u8(R(3) + 1262, (uint8_t)R(0));
    STFS(R(3) + 1252, 0);
    gm_set_u8(R(3) + 1263, (uint8_t)R(0));
    STFS(R(3) + 1256, 0);
    for (;;) {
        if (CMPS(R(28), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(28) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_18 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 908);
            if (CMPU(R(0), 0x1u) != 0) {
                if (CMPU(R(0), 0x2u) != 0) {
                    skip_18 = 1;
                }
            }
            if (!skip_18) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x807EF378u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(0) = (int8_t)R(0);
                if (CMPS(R(0), -1) != 0) {
                    R(3) = R(31) + R(0);
                    gm_set_u8(R(3) + 1260, (uint8_t)R(30));
                }
            }
        }
        NV_R(28, gm_u32(R(28) + 12));
    }
    LFS(30, R(29) + 84);
    NV_R(28, R(31));
    LFS(31, R(29) + 88);
    NV_R(29, sp + 8);
    NV_R(27, 0);
    NV_R(30, 1);
    for (;;) {
        R(3) = R(31) + R(27);
        R(0) = gm_u8(R(3) + 1264);
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = gm_u8(R(3) + 1260);
            if (CMPS(R(0), 0) == 0) {
                R(0) = (int16_t)ld16(base, (R(31) + 1232));
                st16(base, sp + 8, R(0));
                { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(30) * F(0));
                BL(0x807EF3E4u, hle_SinFIdx__Q24nw4r4mathFf);
                LFS(0, R(31) + 1236);
                R(0) = gm_u8(R(31) + 840);
                FS(0, F(0) * F(1));
                if (CMPS(R(0), 0) == 0) {
                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                }
                FS(0, F(31) * F(0));
                STFS(R(28) + 1244, 0);
                gm_set_u32(R(31) + 1228, R(30));
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(5) = gm_u8(R(31) + 1260);
    R(4) = gm_u8(R(31) + 1261);
    R(3) = gm_u8(R(31) + 1262);
    R(0) = gm_u8(R(31) + 1263);
    gm_set_u8(R(31) + 1264, (uint8_t)R(5));
    gm_set_u8(R(31) + 1265, (uint8_t)R(4));
    gm_set_u8(R(31) + 1266, (uint8_t)R(3));
    gm_set_u8(R(31) + 1267, (uint8_t)R(0));
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x807EF460: daFloorGyration_c::initializeState_Move (its StateID's, sinit) */
static void fg_initializeState_Move(GM_CTX) {
    return;
}

/* 0x807EF470: daFloorGyration_c::finalizeState_Move (its StateID's, sinit) */
static void fg_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807EF480: daFloorGyration_c::executeState_Move (its StateID's, sinit) */
static void fg_executeState_Move(GM_CTX) {
    return;
}

/* 0x807EF490: daFloorGyration_c::dtor (vtable 0x8095A658 + 0x48) */
static void fg_dtor(GM_CTX) {
    I2_FN(0x807EF490u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1144;
        BL(0x807EF4C0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1112;
        R(4) = -1;
        BL(0x807EF4CCu, __dt__16dHeapAllocator_cFv_80069060);
        { uint32_t a_ = R(30); R(3) = a_ + 0x3E4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807EF4DCu, hle___dt__13BasicColliderFv);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x807EF4E8u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807EF4F8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807EF520: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void fg_sinit(GM_CTX) {
    I2_FN(0x807EF520u);
    gptr sp = gm_frame_sp;
    R(7) = FG_PROFILE;
    R(3) = R(7) + 624;
    R(6) = R(7) + 636;
    R(5) = R(7) + 648;
    R(4) = R(7) + 664;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 624));
    R(10) = gm_u32(R(7) + 636);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 31088;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 648);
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
    BL(0x807EF5A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 31088;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, FG_DATA_A780);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_807EF630;
    R(9) = gm_u32(sp + 24);
    R(5) = FG_BSS_8680;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 31088, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807EF610u, __register_global_object_8076D820);
}

/* 0x807EF7B0: the profile's build (AC_FLOOR_HOLE_DOKAN): new daFloorHoleDokan_c, its constructor inlined (the vtable 0x8095A8B0) */
static void fhd_build(GM_CTX) {
    I2_FN(0x807EF7B0u);
    gptr sp = gm_frame_sp;
    R(3) = 2776;
    BL(0x807EF7D0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807EF7E0u, __ct__13dActorState_cFv_80066FC0);
        NV_R(30, 0x80080000u);
        R(3) = FHD_VTABLE;
        NV_R(31, 0x80080000u);
        gm_set_u32(R(29) + 96, R(3));
        R(3) = R(29) + 980;
        R(4) = R(30) - 2144;
        R(5) = R(31) - 2032;
        R(6) = 228;
        R(7) = 3;
        BL(0x807EF80Cu, __construct_array_802DC9A0);
        R(3) = R(29) + 1664;
        R(4) = R(30) - 2144;
        R(5) = R(31) - 2032;
        R(6) = 228;
        R(7) = 3;
        BL(0x807EF824u, __construct_array_802DC9A0);
        R(3) = R(29) + 2348;
        BL(0x807EF82Cu, hle_fn_800DB6F0);
        R(3) = R(29) + 2464;
        BL(0x807EF834u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(29) + 2492;
        BL(0x807EF83Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(29) + 2520, R(0));
        R(3) = R(29) + 2528;
        gm_set_u32(R(29) + 2524, R(0));
        BL(0x807EF850u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2592;
        BL(0x807EF858u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2656;
        BL(0x807EF860u, hle___ct__Q23m3d5mdl_cFv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807EF880: not read further (by use): calls fhd_f0530 */
static void fhd_ef880(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 2;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_82D80(ctx, base); return;
}

/* 0x807EF8A0: not read further (by use): calls fhd_f04b0 */
static void fhd_ef8a0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 2;
    hle_fn_2_82D00(ctx, base); return;
}

/* 0x807EF8B0: not read further (by use): calls fhd_f03c0 */
static void fhd_ef8b0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 2;
    hle_fn_2_82C10(ctx, base); return;
}

/* 0x807EF8C0: not read further (by use): calls fhd_f0530 */
static void fhd_ef8c0(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 1;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_82D80(ctx, base); return;
}

/* 0x807EF8E0: not read further (by use): calls fhd_f04b0 */
static void fhd_ef8e0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 1;
    hle_fn_2_82D00(ctx, base); return;
}

/* 0x807EF8F0: not read further (by use): calls fhd_f03c0 */
static void fhd_ef8f0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 1;
    hle_fn_2_82C10(ctx, base); return;
}

/* 0x807EF900: not read further (by use): calls fhd_f0530 */
static void fhd_ef900(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 0;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_82D80(ctx, base); return;
}

/* 0x807EF920: not read further (by use): calls fhd_f04b0 */
static void fhd_ef920(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 0;
    hle_fn_2_82D00(ctx, base); return;
}

/* 0x807EF930: not read further (by use): calls fhd_f03c0 */
static void fhd_ef930(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 0;
    hle_fn_2_82C10(ctx, base); return;
}

/* 0x807EF940: daFloorHoleDokan_c::create (vtable 0x8095A8B0 + 0x8) */
static void fhd_create(GM_CTX) {
    I2_FN(0x807EF940u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    R(9) = gm_u32(R(3) + FB_PARAM);
    NV_R(30, FHD_RO_6DA8);
    R(4) = 0x43300000u;
    LFS(4, R(30) + 36);
    R(5) = rotl32(R(9), 28) & 0xFu;
    LFS(0, R(30) + 40);
    R(6) = rotl32(R(9), 20) & 0xF000u;
    gm_set_u32(sp + 180, R(5));
    R(6) = (int16_t)R(6);
    FS(2, F(4) / F(0));
    R(6) = (uint32_t)-(int32_t)R(6);
    LFS(1, R(30) + 44);
    R(8) = R(9) & 0x1u;
    R(0) = gm_u8(R(3) + 911);
    R(7) = rotl32(R(9), 24) & 0xFu;
    FS(5, F(1) * F(2));
    gm_set_u32(sp + 176, R(4));
    { uint32_t ea_ = (R(30) + 112); FU(3) = ld64(base, ea_); }
    R(5) = rotl32(R(9), 12) & 0xFu;
    { uint32_t ea_ = sp + 176; FU(2) = ld64(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    FS(2, F(2) - F(3));
    LFS(1, R(30) + 48);
    LFS(0, R(30) + 52);
    NV_R(18, R(3));
    STFS(R(3) + 220, 4);
    FS(2, F(4) + F(2));
    STFS(R(3) + 224, 4);
    FS(1, F(1) * F(2));
    STFS(R(3) + 228, 4);
    gm_set_u8(R(3) + 840, (uint8_t)R(8));
    FS(1, F(5) * F(1));
    gm_set_u8(R(3) + 2772, (uint8_t)R(7));
    FU(1) = fctiw_bits(F(1), 1);
    gm_set_u32(R(3) + 2732, R(5));
    { uint32_t ea_ = sp + 184; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 188);
    st16(base, (R(3) + 2736), R(6));
    st16(base, (R(3) + 260), R(6));
    st16(base, (R(3) + 2738), R(0));
    STFS(R(3) + 180, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 56);
        STFS(R(3) + 180, 0);
    }
    R(4) = rotl32(R(9), 16) & 0xFu;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 188, R(4));
    { uint32_t ea_ = (R(30) + 112); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 184, R(0));
    LFS(1, R(30) + 44);
    { uint32_t ea_ = sp + 184; FU(2) = ld64(base, ea_); }
    LFS(0, R(3) + 180);
    FS(2, F(2) - F(3));
    FS(1, F(1) * F(2));
    FS(0, F(0) - F(1));
    STFS(R(3) + 180, 0);
    R(3) = R(18);
    BL(0x807EFA48u, hle_fn_2_827E0);
    R(3) = R(18);
    BL(0x807EFA50u, hle_fn_2_828A0);
    R(3) = R(30) + 24;
    LFS(31, R(30) + 60);
    LFS(1, R(3) + 4);
    R(4) = R(18);
    LFS(0, R(3) + 8);
    FU(3) = FU(31) ^ 0x8000000000000000ull;
    FU(1) = fctiw_bits(F(1), 1);
    LFS(2, R(30) + 64);
    FU(0) = fctiw_bits(F(0), 1);
    R(3) = (int16_t)ld16(base, (R(18) + 2736));
    { uint32_t ea_ = sp + 176; st64(base, ea_, FU(1)); }
    FU(1) = FU(31);
    R(0) = R(3) + 16099;
    { uint32_t ea_ = sp + 192; st64(base, ea_, FU(0)); }
    FU(4) = FU(2);
    R(6) = gm_u32(sp + 180);
    FU(5) = FU(3);
    R(7) = gm_u32(sp + 196);
    R(3) = R(18) + 2348;
    R(5) = (int16_t)R(0);
    R(8) = 1;
    R(9) = 1;
    BL(0x807EFAACu, hle_fn_800DB740);
    R(0) = gm_u32(R(18) + 2732);
    R(3) = 0x80430000u;
    R(4) = gm_u8(D_80429D28);
    R(3) = 0x10000u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u8(R(18) + 2422, (uint8_t)R(4));
    gm_set_u32(R(18) + 2408, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = 13;
        gm_set_u8(R(18) + 2419, (uint8_t)R(0));
    }
    R(3) = R(18) + 2348;
    BL(0x807EFADCu, hle_addToList__13BasicColliderFv);
    LFS(0, R(30) + 68);
    FU(11) = FU(31) ^ 0x8000000000000000ull;
    LFS(13, R(30) + 72);
    FS(0, F(31) - F(0));
    LFS(5, R(30) + 92);
    LFS(12, R(30) + 64);
    STFS(R(18) + 2720, 0);
    NV_R(22, R(18));
    LFS(9, R(30) + 76);
    LFS(8, R(30) + 80);
    NV_R(20, R(18));
    LFS(7, R(30) + 84);
    NV_R(29, sp + 152);
    LFS(4, R(30) + 96);
    NV_R(28, sp + 128);
    LFS(3, R(30) + 100);
    NV_R(27, FHD_DATA_A7C4);
    LFS(6, R(30) + 88);
    NV_R(26, R(18) + 980);
    LFS(2, R(30) + 104);
    NV_R(25, sp + 104);
    LFS(1, R(30) + 108);
    NV_R(24, sp + 80);
    LFS(0, R(30) + 48);
    NV_R(23, R(18) + 1664);
    LFS(10, R(30) + 36);
    NV_R(21, R(18) + 2740);
    STFS(R(18) + 208, 12);
    NV_R(30, sp + 64);
    NV_R(19, 0);
    NV_R(31, 10);
    STFS(R(18) + 212, 11);
    STFS(R(18) + 216, 12);
    STFS(sp + 64, 10);
    STFS(sp + 68, 10);
    STFS(sp + 72, 10);
    STFS(sp + 152, 9);
    STFS(sp + 156, 8);
    STFS(sp + 128, 7);
    STFS(sp + 132, 13);
    STFS(sp + 160, 6);
    STFS(sp + 164, 5);
    STFS(sp + 136, 4);
    STFS(sp + 140, 13);
    STFS(sp + 168, 3);
    STFS(sp + 172, 5);
    STFS(sp + 144, 2);
    STFS(sp + 148, 13);
    STFS(sp + 104, 9);
    STFS(sp + 108, 8);
    STFS(sp + 80, 7);
    STFS(sp + 84, 13);
    STFS(sp + 112, 1);
    STFS(sp + 116, 5);
    STFS(sp + 88, 4);
    STFS(sp + 92, 13);
    STFS(sp + 120, 3);
    STFS(sp + 124, 5);
    STFS(sp + 96, 0);
    STFS(sp + 100, 13);
    for (;;) {
        LFS(0, R(29) + 4);
        R(3) = R(26);
        LFS(1, R(29) + 0);
        R(4) = R(18);
        LFS(2, R(28) + 4);
        R(5) = sp + 40;
        LFS(3, R(28) + 0);
        R(6) = sp + 32;
        STFS(sp + 40, 1);
        R(10) = 1;
        R(7) = gm_u32(R(27) + 0);
        STFS(sp + 44, 0);
        R(8) = gm_u32(R(27) + 4);
        STFS(sp + 32, 3);
        R(9) = gm_u32(R(27) + 8);
        STFS(sp + 36, 2);
        R(0) = gm_u8(R(18) + 911);
        gm_set_u32(sp + 8, R(0));
        gm_set_u32(sp + 12, R(30));
        BL(0x807EFC20u, hle_fn_8007FAD0);
        LFS(0, R(25) + 4);
        R(3) = R(23);
        LFS(1, R(25) + 0);
        R(4) = R(18);
        LFS(2, R(24) + 4);
        R(5) = sp + 24;
        LFS(3, R(24) + 0);
        R(6) = sp + 16;
        STFS(sp + 24, 1);
        R(10) = 1;
        R(7) = gm_u32(R(27) + 0);
        STFS(sp + 28, 0);
        R(8) = gm_u32(R(27) + 4);
        STFS(sp + 16, 3);
        R(9) = gm_u32(R(27) + 8);
        STFS(sp + 20, 2);
        R(0) = gm_u8(R(18) + 911);
        gm_set_u32(sp + 8, R(0));
        gm_set_u32(sp + 12, R(30));
        BL(0x807EFC70u, hle_fn_8007FAD0);
        R(0) = (int16_t)ld16(base, (R(18) + 2736));
        R(3) = R(26);
        st16(base, (R(22) + 2740), R(0));
        R(4) = R(21);
        BL(0x807EFC84u, hle_setPtrToRotation__7PhysicsFPs);
        R(3) = R(23);
        R(4) = R(21);
        BL(0x807EFC90u, hle_setPtrToRotation__7PhysicsFPs);
        if (CMPS(R(19), 0) == 0) {
            gm_set_u32(R(20) + 1184, R(31));
            gm_set_u32(R(20) + 1868, R(31));
        } else {
            R(0) = gm_u32(R(20) + 1188);
            R(0) = R(0) | 0x800000u;
            gm_set_u32(R(20) + 1188, R(0));
            R(0) = gm_u32(R(20) + 1872);
            R(0) = R(0) | 0x800000u;
            gm_set_u32(R(20) + 1872, R(0));
        }
        R(0) = gm_u32(R(20) + 1188);
        R(3) = R(26);
        R(0) = R(0) | 0x380000u;
        gm_set_u32(R(20) + 1188, R(0));
        BL(0x807EFCD0u, hle_entry__9dBg_ctr_cFv);
        R(0) = gm_u32(R(20) + 1872);
        R(3) = R(23);
        R(0) = R(0) | 0x4380000u;
        gm_set_u32(R(20) + 1872, R(0));
        BL(0x807EFCE4u, hle_entry__9dBg_ctr_cFv);
        NV_R(19, R(19) + 1);
        NV_R(28, R(28) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(19), 3);
        NV_R(27, R(27) + 12);
        NV_R(26, R(26) + 228);
        NV_R(25, R(25) + 8);
        NV_R(24, R(24) + 8);
        NV_R(23, R(23) + 228);
        NV_R(22, R(22) + 2);
        NV_R(21, R(21) + 2);
        NV_R(20, R(20) + 228);
        NV_R(29, R(29) + 8);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = -1;
    gm_set_u8(R(18) + 2773, (uint8_t)R(0));
    LFS(0, R(18) + 172);
    R(3) = 0x80430000u;
    STFS(sp + 48, 0);
    R(0) = 0;
    R(3) = gm_u32(R(3) - 25280);
    R(4) = sp + 48;
    LFS(0, R(18) + 176);
    FS(0, F(0) - F(31));
    STFS(sp + 56, 31);
    STFS(sp + 52, 0);
    gm_set_u32(sp + 60, R(0));
    BL(0x807EFD50u, fn_80066890);
    gm_set_u32(R(18) + 2724, R(3));
    R(3) = R(18) + 916;
    R(12) = gm_u32(R(18) + 916);
    R(4) = FHD_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EFD70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 264; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 256; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 256;
}

/* 0x807EFDA0: daFloorHoleDokan_c::execute (vtable 0x8095A8B0 + 0x20) */
static void fhd_execute(GM_CTX) {
    I2_FN(0x807EFDA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807EFDC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = -1;
    gm_set_u8(R(31) + 2773, (uint8_t)R(0));
    R(3) = R(31);
    R(4) = 0;
    BL(0x807EFDDCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807EFE00: daFloorHoleDokan_c::draw (vtable 0x8095A8B0 + 0x2C) */
static void fhd_draw(GM_CTX) {
    I2_FN(0x807EFE00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(2, F_400_6DE4);
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_X);
    FS(2, F(0) - F(2));
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x807EFE58u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807EFE6Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807EFE80u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807EFE94u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 2528;
    R(4) = R(31) + 124;
    BL(0x807EFEA0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 2528;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807EFEACu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 2528;
    R(4) = 0;
    BL(0x807EFEB8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 2528);
    R(3) = R(31) + 2528;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807EFECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807EFED4u, hle_fn_2_82980);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x807EFEF0: daFloorHoleDokan_c::doDelete (vtable 0x8095A8B0 + 0x14) */
static void fhd_doDelete(GM_CTX) {
    I2_FN(0x807EFEF0u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    R(3) = R(3) + 2348;
    BL(0x807EFF18u, hle_fn_800DAED0);
    NV_R(31, R(28) + 980);
    NV_R(30, R(28) + 1664);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x807EFF2Cu, hle_release__9dBg_ctr_cFv);
        R(3) = R(30);
        BL(0x807EFF34u, hle_release__9dBg_ctr_cFv);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 228);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 3);
        NV_R(31, R(31) + 228);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(28) + 2724);
    if (CMPS(R(4), -1) != 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25280);
        BL(0x807EFF60u, fn_80066860);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807EFF90: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, adjustFrmHeap__16dHeapAllocator_cFv; fields + 2732 (by use) */
static void fhd_createModel_ff90(GM_CTX) {
    I2_FN(0x807EFF90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, FHD_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 2464;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807EFFCCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(30) + 2732);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    R(3) = R(31) + 96;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(31) + 176;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(0));
    BL(0x807EFFF4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 2732);
    R(4) = R(31) + 184;
    gm_set_u32(R(30) + 2520, R(3));
    R(3) = R(30) + 2520;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x807F0010u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 2528;
    R(4) = sp + 8;
    R(5) = R(30) + 2464;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807F0030u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 2464;
    BL(0x807F0038u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807F0050: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void fhd_createModel_50(GM_CTX) {
    I2_FN(0x807F0050u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, FHD_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 2492;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807F008Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 192;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 212;
    R(3) = R(3) + 4;
    BL(0x807F00A4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 2524, R(3));
    R(3) = R(30) + 2524;
    R(4) = R(31) + 224;
    BL(0x807F00B4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 2592;
    R(4) = sp + 12;
    R(5) = R(30) + 2492;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807F00D4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 2592;
    BL(0x807F00DCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 2524;
    R(4) = R(31) + 236;
    BL(0x807F00E8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 2656;
    R(4) = sp + 8;
    R(5) = R(30) + 2492;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807F0108u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 2656;
    BL(0x807F0110u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 2492;
    BL(0x807F0118u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807F0130: probably the model's matrix (setDrawMatrix / calcWorld); calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 2592, + 2656 (by use) */
static void fhd_calcModel_130(GM_CTX) {
    I2_FN(0x807F0130u);
    gptr sp = gm_frame_sp;
    R(7) = sp + 14;
    NV_R(31, R(3));
    NV_R(28, FHD_RO_6DA8);
    LFS(6, R(3) + AC_POS_X);
    LFS(4, R(3) + AC_POS_Z);
    LFS(5, R(3) + AC_POS_Y);
    R(6) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    LFS(2, R(28) + 36);
    LFS(1, R(28) + 120);
    STFS(sp + 60, 2);
    FS(3, F(4) - F(1));
    LFS(0, R(28) + 60);
    STFS(sp + 64, 2);
    FS(1, F(5) - F(0));
    LFS(30, R(28) + 124);
    STFS(sp + 68, 2);
    LFS(0, R(28) + 128);
    R(3) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    FS(31, F(30) - F(0));
    STFS(sp + 72, 6);
    R(0) = R(3) + 16384;
    st16(base, sp + 14, R(0));
    STFS(sp + 76, 5);
    STFS(sp + 80, 3);
    st16(base, sp + 40, R(6));
    st16(base, sp + 42, R(5));
    st16(base, sp + 44, R(4));
    STFS(sp + 48, 6);
    STFS(sp + 56, 4);
    STFS(sp + 52, 1);
    { uint32_t ea_ = (R(7) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(28) + 132);
    FS(1, F(0) * F(1));
    BL(0x807F01F0u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(1, F(30) * F(1));
    LFS(0, sp + 48);
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(4) = sp + 12;
    FS(0, F(0) + F(1));
    R(0) = R(3) + 16384;
    st16(base, sp + 12, R(0));
    STFS(sp + 72, 0);
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(28) + 132);
    FS(1, F(0) * F(1));
    BL(0x807F0220u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(2, F(30) * F(1));
    LFS(0, sp + 52);
    LFS(3, sp + 80);
    R(3) = R(31) + 124;
    LFS(1, sp + 72);
    FS(2, F(0) + F(2));
    STFS(sp + 76, 2);
    BL(0x807F0240u, PSMTXTrans_801C0BD0);
    NV_R(29, ld16(base, sp + 42));
    R(3) = R(31) + 124;
    st16(base, sp + 36, R(29));
    R(4) = sp + 36;
    BL(0x807F0254u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 40);
    R(3) = R(31) + 124;
    st16(base, sp + 32, R(0));
    R(4) = sp + 32;
    BL(0x807F0268u, hle_applyRotationX__4mMtxFPs);
    NV_R(30, ld16(base, sp + 44));
    R(3) = R(31) + 124;
    st16(base, sp + 28, R(30));
    R(4) = sp + 28;
    BL(0x807F027Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 2592;
    R(4) = R(31) + 124;
    BL(0x807F0288u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 2592;
    R(4) = sp + 60;
    BL(0x807F0294u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 2592;
    R(4) = 0;
    BL(0x807F02A0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 2592);
    R(3) = R(31) + 2592;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F02B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(4) = sp + 10;
    R(0) = R(3) + 16384;
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(28) + 132);
    FS(1, F(0) * F(1));
    BL(0x807F02D4u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(1, F(31) * F(1));
    LFS(0, sp + 48);
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(4) = sp + 8;
    FS(0, F(0) + F(1));
    R(0) = R(3) + 16384;
    st16(base, sp + 8, R(0));
    STFS(sp + 72, 0);
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(28) + 132);
    FS(1, F(0) * F(1));
    BL(0x807F0304u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(2, F(31) * F(1));
    LFS(0, sp + 52);
    LFS(3, sp + 80);
    R(3) = R(31) + 124;
    LFS(1, sp + 72);
    FS(2, F(0) + F(2));
    STFS(sp + 76, 2);
    BL(0x807F0324u, PSMTXTrans_801C0BD0);
    st16(base, sp + 24, R(29));
    R(3) = R(31) + 124;
    R(4) = sp + 24;
    BL(0x807F0334u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 40);
    R(3) = R(31) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x807F0348u, hle_applyRotationX__4mMtxFPs);
    st16(base, sp + 16, R(30));
    R(3) = R(31) + 124;
    R(4) = sp + 16;
    BL(0x807F0358u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 2656;
    R(4) = R(31) + 124;
    BL(0x807F0364u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 2656;
    R(4) = sp + 60;
    BL(0x807F0370u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 2656;
    R(4) = 0;
    BL(0x807F037Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 2656);
    R(3) = R(31) + 2656;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F0390u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807F03C0: not read further (by use): calls testFlag__10daPlBase_cFi, HurtMarioBecauseOfBeingSquashed */
static void fhd_f03c0(GM_CTX) {
    I2_FN(0x807F03C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    if (CMPS(R(3), 0) == 0) {
        R(0) = ((int32_t)R(3) * 228);
        R(3) = R(4) + R(0);
        R(0) = gm_u32(R(3) + 1196);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 164;
            BL(0x807F0420u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F043Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                gm_set_u8(R(30) + 2773, (uint8_t)R(0));
            }
        }
    }
    R(0) = ((int32_t)R(29) * 228);
    R(3) = 0x80930000u;
    LFS(0, F_0_6DE8);
    R(3) = R(30) + R(0);
    LFS(3, R(3) + 1144);
    LFS(1, R(3) + 1152);
    LFS(2, R(3) + 1140);
    FS(3, F(3) - F(1));
    LFS(1, R(3) + 1148);
    FS(1, F(2) - F(1));
    STFS(sp + 12, 3);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(sp + 8, 1);
    if (CR_BIT(ctx, 1)) {
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 1;
        BL(0x807F048Cu, hle_HurtMarioBecauseOfBeingSquashed);
    }
}

/* 0x807F04B0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed */
static void fhd_f04b0(GM_CTX) {
    I2_FN(0x807F04B0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(0) = ((int32_t)R(3) * 228);
    R(3) = 0x80930000u;
    LFS(0, F_0_6DE8);
    R(3) = R(4) + R(0);
    LFS(3, R(3) + 1144);
    LFS(1, R(3) + 1152);
    LFS(2, R(3) + 1140);
    FS(3, F(3) - F(1));
    LFS(1, R(3) + 1148);
    FS(1, F(2) - F(1));
    STFS(sp + 12, 3);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(sp + 8, 1);
    if (CR_BIT(ctx, 0)) {
        R(3) = R(5);
        R(5) = 2;
        BL(0x807F0514u, hle_HurtMarioBecauseOfBeingSquashed);
    }
}

/* 0x807F0530: not read further (by use): calls HurtMarioBecauseOfBeingSquashed */
static void fhd_f0530(GM_CTX) {
    I2_FN(0x807F0530u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(0) = ((int32_t)R(3) * 228);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    R(3) = R(4) + R(0);
    LFS(3, R(3) + 1144);
    LFS(2, R(3) + 1152);
    LFS(1, R(3) + 1140);
    LFS(0, R(3) + 1148);
    FS(2, F(3) - F(2));
    FS(1, F(1) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 8, 1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80930000u;
        LFS(0, F_0_6DE8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(3) = R(5);
        R(5) = 6;
        BL(0x807F059Cu, hle_HurtMarioBecauseOfBeingSquashed);
        return;
    }
    R(3) = 0x80930000u;
    LFS(0, F_0_6DE8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(5);
        R(5) = 5;
        BL(0x807F05BCu, hle_HurtMarioBecauseOfBeingSquashed);
    }
}

/* 0x807F05D0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 840, + 2364, + 2738, + 2764, + 2765, + 2766, + 2767 */
static void fhd_f05d0(GM_CTX) {
    I2_FN(0x807F05D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = 0;
    NV_R(29, FHD_RO_6DA8);
    gm_set_u32(R(3) + 2728, R(0));
    LFS(0, R(29) + 64);
    NV_R(31, R(3));
    gm_set_u8(R(3) + 2764, (uint8_t)R(0));
    NV_R(30, 1);
    NV_R(27, gm_u32(R(3) + 2364));
    STFS(R(3) + 2748, 0);
    gm_set_u8(R(3) + 2765, (uint8_t)R(0));
    STFS(R(3) + 2752, 0);
    gm_set_u8(R(3) + 2766, (uint8_t)R(0));
    STFS(R(3) + 2756, 0);
    gm_set_u8(R(3) + 2767, (uint8_t)R(0));
    STFS(R(3) + 2760, 0);
    for (;;) {
        if (CMPS(R(27), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(27) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_19 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 908);
            if (CMPU(R(0), 0x1u) != 0) {
                if (CMPU(R(0), 0x2u) != 0) {
                    skip_19 = 1;
                }
            }
            if (!skip_19) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F0670u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(0) = (int8_t)R(0);
                if (CMPS(R(0), -1) != 0) {
                    R(3) = R(31) + R(0);
                    gm_set_u8(R(3) + 2764, (uint8_t)R(30));
                }
            }
        }
        NV_R(27, gm_u32(R(27) + 12));
    }
    LFS(29, R(29) + 60);
    NV_R(27, R(31));
    LFS(30, R(29) + 132);
    NV_R(28, sp + 8);
    LFS(31, R(29) + 136);
    NV_R(29, 0);
    NV_R(30, 1);
    for (;;) {
        R(3) = R(31) + R(29);
        R(0) = gm_u8(R(3) + 2768);
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = gm_u8(R(3) + 2764);
            if (CMPS(R(0), 0) == 0) {
                R(0) = (int16_t)ld16(base, (R(31) + 2738));
                st16(base, sp + 8, R(0));
                { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(30) * F(0));
                BL(0x807F06E0u, hle_SinFIdx__Q24nw4r4mathFf);
                R(0) = gm_u8(R(31) + 840);
                FS(0, F(29) * F(1));
                if (CMPS(R(0), 0) == 0) {
                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                }
                FS(0, F(31) * F(0));
                STFS(R(27) + 2748, 0);
                gm_set_u32(R(31) + 2728, R(30));
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(27, R(27) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(5) = gm_u8(R(31) + 2764);
    R(4) = gm_u8(R(31) + 2765);
    R(3) = gm_u8(R(31) + 2766);
    R(0) = gm_u8(R(31) + 2767);
    gm_set_u8(R(31) + 2768, (uint8_t)R(5));
    gm_set_u8(R(31) + 2769, (uint8_t)R(4));
    gm_set_u8(R(31) + 2770, (uint8_t)R(3));
    gm_set_u8(R(31) + 2771, (uint8_t)R(0));
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[29].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x807F0760: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, getPlayer__9daPyMng_cFi, fn_80050D40; fields + 172, + 176, + 180, + 2720, + 2740, + 2772, + 2773 */
static void fhd_f0760(GM_CTX) {
    I2_FN(0x807F0760u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 2773);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        LFS(1, R(3) + 180);
        R(4) = 0x80930000u;
        LFS(3, R(3) + 172);
        R(5) = sp + 10;
        LFS(2, R(3) + 176);
        STFS(sp + 28, 2);
        LFS(0, F_400_6DE4);
        STFS(sp + 24, 3);
        FS(0, F(2) - F(0));
        STFS(sp + 32, 1);
        R(3) = (int16_t)ld16(base, (R(3) + 2740));
        STFS(sp + 12, 3);
        R(3) = R(3) + 0xFFFF0000u;
        R(0) = R(3) + 16384;
        st16(base, sp + 10, R(0));
        STFS(sp + 20, 1);
        STFS(sp + 16, 0);
        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        NV_R(31, 0x80930000u);
        LFS(0, F_0_00390625_6E2C);
        FS(1, F(0) * F(1));
        BL(0x807F07E0u, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(2, R(30) + 2720);
        R(4) = sp + 8;
        LFS(0, sp + 12);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(sp + 24, 0);
        R(3) = (int16_t)ld16(base, (R(30) + 2740));
        R(3) = R(3) + 0xFFFF0000u;
        R(0) = R(3) + 16384;
        st16(base, sp + 8, R(0));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 28204);
        FS(1, F(0) * F(1));
        BL(0x807F0818u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(2, R(30) + 2720);
        LFS(0, sp + 16);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(sp + 28, 0);
        R(3) = gm_u8(R(30) + 2773);
        R(3) = (int8_t)R(3);
        BL(0x807F0838u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(6) = gm_u8(R(30) + 2772);
            R(4) = R(30) + 1664;
            R(5) = sp + 24;
            BL(0x807F0850u, hle_fn_80050D40);
        }
    }
}

/* 0x807F0870: daFloorHoleDokan_c::initializeState_Move (its StateID's, sinit) */
static void fhd_initializeState_Move(GM_CTX) {
    return;
}

/* 0x807F0880: daFloorHoleDokan_c::finalizeState_Move (its StateID's, sinit) */
static void fhd_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807F0890: daFloorHoleDokan_c::executeState_Move (its StateID's, sinit) */
static void fhd_executeState_Move(GM_CTX) {
    I2_FN(0x807F0890u);
    NV_R(31, R(3));
    BL(0x807F08BCu, hle_fn_2_82E20);
    R(3) = R(31);
    BL(0x807F08C4u, hle_fn_2_82FB0);
    R(0) = gm_u8(R(31) + 840);
    if (CMPS(R(0), 0) != 0) {
        R(6) = (int16_t)ld16(base, (R(31) + 2738));
        R(0) = (int16_t)ld16(base, (R(31) + 260));
        R(4) = (int16_t)ld16(base, (R(31) + 2740));
        R(5) = R(0) - R(6);
        R(3) = (int16_t)ld16(base, (R(31) + 2742));
        R(0) = (int16_t)ld16(base, (R(31) + 2744));
        R(4) = R(4) - R(6);
        R(3) = R(3) - R(6);
        st16(base, (R(31) + 260), R(5));
        R(0) = R(0) - R(6);
        st16(base, (R(31) + 2740), R(4));
        st16(base, (R(31) + 2742), R(3));
        st16(base, (R(31) + 2744), R(0));
    } else {
        R(0) = (int16_t)ld16(base, (R(31) + 260));
        R(6) = (int16_t)ld16(base, (R(31) + 2738));
        R(4) = (int16_t)ld16(base, (R(31) + 2740));
        R(5) = R(0) + R(6);
        R(3) = (int16_t)ld16(base, (R(31) + 2742));
        R(0) = (int16_t)ld16(base, (R(31) + 2744));
        R(4) = R(4) + R(6);
        R(3) = R(3) + R(6);
        st16(base, (R(31) + 260), R(5));
        R(0) = R(0) + R(6);
        st16(base, (R(31) + 2740), R(4));
        st16(base, (R(31) + 2742), R(3));
        st16(base, (R(31) + 2744), R(0));
    }
    R(3) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(1, F_400_6DE4);
    R(3) = R(31) + 2348;
    LFS(2, F_0_6DE8);
    FU(3) = FU(1) ^ 0x8000000000000000ull;
    R(4) = (int16_t)ld16(base, (R(31) + 260));
    FU(4) = FU(2);
    R(4) = R(4) + 16099;
    FU(5) = FU(3);
    BL(0x807F0968u, hle_fn_800DB7D0);
    R(12) = gm_u32(R(31) + 2348);
    R(3) = R(31) + 2348;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F097Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 2348);
    R(3) = R(31) + 2348;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F0990u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, R(31) + 980);
    NV_R(29, R(31) + 1664);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(30);
        BL(0x807F09A4u, hle_calc__9dBg_ctr_cFv);
        R(3) = R(29);
        BL(0x807F09ACu, hle_calc__9dBg_ctr_cFv);
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 228);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 3);
        NV_R(30, R(30) + 228);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(31) + 2728);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80930000u;
        NV_R(28, 0);
        LFS(31, F_0_6DE8);
        for (;;) {
            LFS(0, R(31) + 2748);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x807F09ECu, hle_getPlayer__9daPyMng_cFi);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, R(31) + 2748);
                    BL(0x807F09FCu, hle_modifyPlayerPropertiesWithRollingObject);
                }
            }
            NV_R(28, R(28) + 1);
            NV_R(31, R(31) + 4);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
    }
}

/* 0x807F0A40: daFloorHoleDokan_c::dtor (vtable 0x8095A8B0 + 0x48) */
static void fhd_dtor(GM_CTX) {
    I2_FN(0x807F0A40u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 2656;
        BL(0x807F0A74u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2592;
        R(4) = -1;
        BL(0x807F0A80u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2528;
        R(4) = -1;
        BL(0x807F0A8Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2492;
        R(4) = -1;
        BL(0x807F0A98u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29) + 2464;
        R(4) = -1;
        BL(0x807F0AA4u, __dt__16dHeapAllocator_cFv_80069060);
        { uint32_t a_ = R(29); R(3) = a_ + 0x92Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807F0AB4u, hle___dt__13BasicColliderFv);
        }
        NV_R(31, 0x80080000u);
        R(3) = R(29) + 1664;
        R(4) = R(31) - 2032;
        R(5) = 228;
        R(6) = 3;
        BL(0x807F0ACCu, __destroy_arr_802DCA98);
        R(3) = R(29) + 980;
        R(4) = R(31) - 2032;
        R(5) = 228;
        R(6) = 3;
        BL(0x807F0AE0u, __destroy_arr_802DCA98);
        R(3) = R(29);
        R(4) = 0;
        BL(0x807F0AECu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x807F0AFCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807F0B20: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void fhd_sinit(GM_CTX) {
    I2_FN(0x807F0B20u);
    gptr sp = gm_frame_sp;
    R(7) = FHD_PROFILE;
    R(3) = R(7) + 472;
    R(6) = R(7) + 484;
    R(5) = R(7) + 496;
    R(4) = R(7) + 508;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 472));
    R(10) = gm_u32(R(7) + 484);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 31024;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 496);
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
    BL(0x807F0BA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 31024;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, FHD_DATA_A9D8);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_807F0C30;
    R(9) = gm_u32(sp + 24);
    R(5) = FHD_BSS_86C0;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 31024, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807F0C10u, __register_global_object_8076D820);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o4_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj04) */
GM_HLE_INT (fn_2_76100, A(0), CR_SIZE) { cr_build(GM_PASS); }
GM_HLE_VOID(fn_2_76180, A(0), CR_SIZE) { cr_e3930(GM_PASS); }
GM_HLE_VOID(fn_2_761F0, A(0), CR_SIZE) { cr_e39a0(GM_PASS); }
GM_HLE_INT (fn_2_76200, A(0), CR_SIZE) { cr_create(GM_PASS); }
GM_HLE_INT (fn_2_76320, A(0), CR_SIZE) { cr_execute(GM_PASS); }
GM_HLE_VOID(fn_2_763A0, A(0), CR_SIZE) { cr_e3b50(GM_PASS); }
GM_HLE_INT (fn_2_763B0, A(0), DC_SIZE) { dc_build(GM_PASS); }
GM_HLE_INT (fn_2_76450, A(0), DC_SIZE) { dc_mvt89E0_dtor(GM_PASS); }
GM_HLE_INT (fn_2_76490, A(0), DC_SIZE) { dc_create(GM_PASS); }
GM_HLE_INT (fn_2_768B0, A(0), DC_SIZE) { dc_execute(GM_PASS); }
GM_HLE_INT (fn_2_76900, A(0), DC_SIZE) { dc_draw(GM_PASS); }
GM_HLE_INT (fn_2_76C20, A(0), DC_SIZE) { dc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_76C50, A(0), DC_SIZE) { dc_mvt89E0_C(GM_PASS); }
GM_HLE_VOID(fn_2_76CF0, A(0), DC_SIZE) { dc_createModel_44a0(GM_PASS); }
GM_HLE_VOID(fn_2_76E10, A(0), DC_SIZE) { dc_playSound_45c0(GM_PASS); }
GM_HLE_INT (fn_2_76F70, A(0), DC_SIZE) { dc_e4720(GM_PASS); }
GM_HLE_VOID(fn_2_76FF0, A(0), DC_SIZE) { dc_e47a0(GM_PASS); }
GM_HLE_VOID(fn_2_77040, A(0), DC_SIZE) { dc_e47f0(GM_PASS); }
GM_HLE_VOID(fn_2_770A0, A(0), DC_SIZE) { dc_e4850(GM_PASS); }
GM_HLE_VOID(fn_2_77250, A(0), DC_SIZE) { dc_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_77260, A(0), DC_SIZE) { dc_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_77270, A(0), DC_SIZE) { dc_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_772F0, A(0), DC_SIZE) { dc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_77380, A(0), DC_SIZE) { dc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_77610, A(0), DA_SIZE) { da_build(GM_PASS); }
GM_HLE_INT (fn_2_77660, A(0), DA_SIZE) { da_draw(GM_PASS); }
GM_HLE_INT (fn_2_77670, A(0), DA_SIZE) { o4_selftest(GM_PASS); da_execute(GM_PASS); }
GM_HLE_INT (fn_2_77680, A(0), DA_SIZE) { da_dtor(GM_PASS); }
GM_HLE_INT (fn_2_776E0, A(0), DD_SIZE) { dd_build(GM_PASS); }
GM_HLE_VOID(fn_2_77750, A(0), DD_SIZE) { dd_createModel_4f00(GM_PASS); }
GM_HLE_VOID(fn_2_77800, A(0), DD_SIZE) { dd_e4fb0(GM_PASS); }
GM_HLE_INT (fn_2_77850, A(0), DD_SIZE) { dd_create(GM_PASS); }
GM_HLE_INT (fn_2_778E0, A(0), DD_SIZE) { dd_execute(GM_PASS); }
GM_HLE_INT (fn_2_779D0, A(0), DD_SIZE) { dd_draw(GM_PASS); }
GM_HLE_INT (fn_2_77A40, A(0), DD_SIZE) { dd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_77AC0, A(0), DDC_SIZE) { ddc_build(GM_PASS); }
GM_HLE_INT (fn_2_77B10, A(0), DDC_SIZE) { ddc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_77B70, A(0), DDP_SIZE) { ddp_build(GM_PASS); }
GM_HLE_INT (fn_2_77BC0, A(0), DDP_SIZE) { ddp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_77C20, A(0), EK_SIZE) { ek_build(GM_PASS); }
GM_HLE_VOID(fn_2_77CB0, A(0), EK_SIZE) { ek_createModel_5460(GM_PASS); }
GM_HLE_INT (fn_2_77D90, A(0), EK_SIZE) { ek_e5540(GM_PASS); }
GM_HLE_VOID(fn_2_77DF0, A(0), EK_SIZE) { ek_e55a0(GM_PASS); }
GM_HLE_INT (fn_2_77F40, A(0), EK_SIZE) { ek_e56f0(GM_PASS); }
GM_HLE_VOID(fn_2_77FA0, A(0), EK_SIZE) { ek_e5750(GM_PASS); }
GM_HLE_VOID(fn_2_78080, A(0), EK_SIZE) { ek_e5830(GM_PASS); }
GM_HLE_INT (fn_2_78160, A(0), EK_SIZE) { ek_e5910(GM_PASS); }
GM_HLE_VOID(fn_2_781E0, A(0), EK_SIZE) { ek_e5990(GM_PASS); }
GM_HLE_VOID(fn_2_782E0, A(0), EK_SIZE) { ek_e5a90(GM_PASS); }
GM_HLE_VOID(fn_2_78350, A(0), EK_SIZE) { ek_create(GM_PASS); }
GM_HLE_INT (fn_2_78600, A(0), EK_SIZE) { ek_execute(GM_PASS); }
GM_HLE_VOID(fn_2_786A0, A(0), EK_SIZE) { ek_draw(GM_PASS); }
GM_HLE_INT (fn_2_78830, A(0), EK_SIZE) { ek_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_78860, A(0), EK_SIZE) { ek_initializeState_MoveUpper(GM_PASS); }
GM_HLE_VOID(fn_2_788E0, A(0), EK_SIZE) { ek_finalizeState_MoveUpper(GM_PASS); }
GM_HLE_VOID(fn_2_788F0, A(0), EK_SIZE) { ek_executeState_MoveUpper(GM_PASS); }
GM_HLE_VOID(fn_2_789A0, A(0), EK_SIZE) { ek_initializeState_WaitUpper(GM_PASS); }
GM_HLE_VOID(fn_2_789C0, A(0), EK_SIZE) { ek_finalizeState_WaitUpper(GM_PASS); }
GM_HLE_VOID(fn_2_789D0, A(0), EK_SIZE) { ek_executeState_WaitUpper(GM_PASS); }
GM_HLE_VOID(fn_2_789FC, A(0), EK_SIZE) { ek_noop_e61ac(GM_PASS); }
GM_HLE_VOID(fn_2_78A00, A(0), EK_SIZE) { ek_initializeState_MoveUnder(GM_PASS); }
GM_HLE_VOID(fn_2_78A80, A(0), EK_SIZE) { ek_finalizeState_MoveUnder(GM_PASS); }
GM_HLE_VOID(fn_2_78A90, A(0), EK_SIZE) { ek_executeState_MoveUnder(GM_PASS); }
GM_HLE_VOID(fn_2_78B40, A(0), EK_SIZE) { ek_initializeState_WaitUnder(GM_PASS); }
GM_HLE_VOID(fn_2_78B60, A(0), EK_SIZE) { ek_finalizeState_WaitUnder(GM_PASS); }
GM_HLE_VOID(fn_2_78B70, A(0), EK_SIZE) { ek_executeState_WaitUnder(GM_PASS); }
GM_HLE_VOID(fn_2_78B9C, A(0), EK_SIZE) { ek_noop_e634c(GM_PASS); }
GM_HLE_VOID(fn_2_78BA0, A(0), EK_SIZE) { ek_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_78BB0, A(0), EK_SIZE) { ek_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_78BC0, A(0), EK_SIZE) { ek_executeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_78BD0, A(0), EK_SIZE) { ek_initializeState_ParentMoveUpper(GM_PASS); }
GM_HLE_VOID(fn_2_78C20, A(0), EK_SIZE) { ek_finalizeState_ParentMoveUpper(GM_PASS); }
GM_HLE_VOID(fn_2_78C30, A(0), EK_SIZE) { ek_executeState_ParentMoveUpper(GM_PASS); }
GM_HLE_VOID(fn_2_78CF0, A(0), EK_SIZE) { ek_initializeState_ParentWaitUpper(GM_PASS); }
GM_HLE_VOID(fn_2_78D60, A(0), EK_SIZE) { ek_finalizeState_ParentWaitUpper(GM_PASS); }
GM_HLE_VOID(fn_2_78D70, A(0), EK_SIZE) { ek_executeState_ParentWaitUpper(GM_PASS); }
GM_HLE_VOID(fn_2_78E10, A(0), EK_SIZE) { ek_initializeState_ParentMoveUnder(GM_PASS); }
GM_HLE_VOID(fn_2_78E60, A(0), EK_SIZE) { ek_finalizeState_ParentMoveUnder(GM_PASS); }
GM_HLE_VOID(fn_2_78E70, A(0), EK_SIZE) { ek_executeState_ParentMoveUnder(GM_PASS); }
GM_HLE_VOID(fn_2_78F30, A(0), EK_SIZE) { ek_initializeState_ParentWaitUnder(GM_PASS); }
GM_HLE_VOID(fn_2_78FA0, A(0), EK_SIZE) { ek_finalizeState_ParentWaitUnder(GM_PASS); }
GM_HLE_VOID(fn_2_78FB0, A(0), EK_SIZE) { ek_executeState_ParentWaitUnder(GM_PASS); }
GM_HLE_INT (fn_2_79050, A(0), EK_SIZE) { ek_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_790E0, A(0), EK_SIZE) { ek_sinit(GM_PASS); }
GM_HLE_INT (fn_2_79950, A(0), EKP_SIZE) { ekp_build(GM_PASS); }
GM_HLE_INT (fn_2_799A0, A(0), EKP_SIZE) { ekp_create(GM_PASS); }
GM_HLE_INT (fn_2_79A30, A(0), EKP_SIZE) { ekp_execute(GM_PASS); }
GM_HLE_VOID(fn_2_79A60, A(0), EKP_SIZE) { ekp_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_79A80, A(0), EKP_SIZE) { ekp_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_79A90, A(0), EKP_SIZE) { ekp_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_79AE0, A(0), EKP_SIZE) { ekp_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_79B00, A(0), EKP_SIZE) { ekp_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_79B10, A(0), EKP_SIZE) { ekp_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_79B3C, A(0), EKP_SIZE) { ekp_noop_e72ec(GM_PASS); }
GM_HLE_INT (fn_2_79B40, A(0), EKP_SIZE) { ekp_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_79BA0, A(0), EKP_SIZE) { ekp_sinit(GM_PASS); }
GM_HLE_INT (fn_2_79EE0, A(0), FF_SIZE) { ff_build(GM_PASS); }
GM_HLE_INT (fn_2_79FD0, A(0), FF_SIZE) { ff_create(GM_PASS); }
GM_HLE_VOID(fn_2_7A0C0, A(0), FF_SIZE) { ff_createModel_7870(GM_PASS); }
GM_HLE_INT (fn_2_7A210, A(0), FF_SIZE) { ff_execute(GM_PASS); }
GM_HLE_INT (fn_2_7A270, A(0), FF_SIZE) { ff_draw(GM_PASS); }
GM_HLE_VOID(fn_2_7A2A0, A(0), FF_SIZE) { ff_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_7A2B0, A(0), FF_SIZE) { ff_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_7A2C0, A(0), FF_SIZE) { ff_calcModel_7a70(GM_PASS); }
GM_HLE_VOID(fn_2_7A3B0, A(0), FF_SIZE) { ff_e7b60(GM_PASS); }
GM_HLE_VOID(fn_2_7A400, A(0), FF_SIZE) { ff_e7bb0(GM_PASS); }
GM_HLE_VOID(fn_2_7A4F0, A(0), FF_SIZE) { ff_e7ca0(GM_PASS); }
GM_HLE_VOID(fn_2_7A590, A(0), FF_SIZE) { ff_playSound_7d40(GM_PASS); }
GM_HLE_VOID(fn_2_7A630, A(0), FF_SIZE) { ff_e7de0(GM_PASS); }
GM_HLE_VOID(fn_2_7A670, A(0), FF_SIZE) { ff_effect_7e20(GM_PASS); }
GM_HLE_VOID(fn_2_7A6A0, A(0), FF_SIZE) { ff_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_7A6B0, A(0), FF_SIZE) { ff_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_7A6C0, A(0), FF_SIZE) { ff_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_7A720, A(0), FF_SIZE) { ff_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_7A780, A(0), FF_SIZE) { ff_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_7A790, A(0), FF_SIZE) { ff_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_7A7E0, A(0), FF_SIZE) { ff_initializeState_Hit(GM_PASS); }
GM_HLE_VOID(fn_2_7A850, A(0), FF_SIZE) { ff_finalizeState_Hit(GM_PASS); }
GM_HLE_VOID(fn_2_7A860, A(0), FF_SIZE) { ff_executeState_Hit(GM_PASS); }
GM_HLE_INT (fn_2_7A870, A(0), FF_SIZE) { ff_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_7A930, A(0), FF_SIZE) { ff_sinit(GM_PASS); }
GM_HLE_INT (fn_2_7AD30, A(0), FBZ_SIZE) { fbz_build(GM_PASS); }
GM_HLE_INT (fn_2_7ADF0, A(0), FBZ_SIZE) { fbz_create(GM_PASS); }
GM_HLE_INT (fn_2_7AEC0, A(0), FBZ_SIZE) { fbz_execute(GM_PASS); }
GM_HLE_INT (fn_2_7AFD0, A(0), FBZ_SIZE) { fbz_draw(GM_PASS); }
GM_HLE_VOID(fn_2_7B000, A(0), FBZ_SIZE) { fbz_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_7B010, A(0), FBZ_SIZE) { fbz_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_7B020, A(0), FBZ_SIZE) { fbz_e87d0(GM_PASS); }
GM_HLE_VOID(fn_2_7B040, A(0), FBZ_SIZE) { fbz_e87f0(GM_PASS); }
GM_HLE_INT (fn_2_7B0A0, A(0), FBZ_SIZE) { fbz_e8850(GM_PASS); }
GM_HLE_VOID(fn_2_7B0E0, A(0), FBZ_SIZE) { fbz_setEatTongue(GM_PASS); }
GM_HLE_VOID(fn_2_7B140, A(0), FBZ_SIZE) { fbz_e88f0(GM_PASS); }
GM_HLE_VOID(fn_2_7B260, A(0), FBZ_SIZE) { fbz_effect_8a10(GM_PASS); }
GM_HLE_VOID(fn_2_7B2B0, A(0), FBZ_SIZE) { fbz_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_7B2E0, A(0), FBZ_SIZE) { fbz_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_7B2F0, A(0), FBZ_SIZE) { fbz_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_7B300, A(0), FBZ_SIZE) { fbz_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_7B340, A(0), FBZ_SIZE) { fbz_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_7B350, A(0), FBZ_SIZE) { fbz_executeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_7B364, A(0), FBZ_SIZE) { fbz_noop_e8b14(GM_PASS); }
GM_HLE_VOID(fn_2_7B370, A(0), FBZ_SIZE) { fbz_initializeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_2_7B380, A(0), FBZ_SIZE) { fbz_finalizeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_2_7B390, A(0), FBZ_SIZE) { fbz_executeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_2_7B3B4, A(0), FBZ_SIZE) { fbz_noop_e8b64(GM_PASS); }
GM_HLE_VOID(fn_2_7B3C0, A(0), FBZ_SIZE) { fbz_initializeState_EatNow(GM_PASS); }
GM_HLE_VOID(fn_2_7B3D0, A(0), FBZ_SIZE) { fbz_finalizeState_EatNow(GM_PASS); }
GM_HLE_VOID(fn_2_7B3E0, A(0), FBZ_SIZE) { fbz_executeState_EatNow(GM_PASS); }
GM_HLE_INT (fn_2_7B3F0, A(0), FBZ_SIZE) { fbz_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_7B490, A(0), FBZ_SIZE) { fbz_sinit(GM_PASS); }
GM_HLE_INT (fn_2_7B950, A(0), BF_SIZE) { bf_build(GM_PASS); }
GM_HLE_VOID(fn_2_7BA30, A(0), BF_SIZE) { bf_noop_e91e0(GM_PASS); }
GM_HLE_VOID(fn_2_7BA40, A(0), BF_SIZE) { bf_noop_e91f0(GM_PASS); }
GM_HLE_VOID(fn_2_7BA50, A(0), BF_SIZE) { bf_e9200(GM_PASS); }
GM_HLE_INT (fn_2_7BA80, A(0), BF_SIZE) { bf_e9230(GM_PASS); }
GM_HLE_VOID(fn_2_7BAE0, A(0), BF_SIZE) { bf_e9290(GM_PASS); }
GM_HLE_INT (fn_2_7BB10, A(0), BF_SIZE) { bf_e92c0(GM_PASS); }
GM_HLE_VOID(fn_2_7BB90, A(0), BF_SIZE) { bf_e9340(GM_PASS); }
GM_HLE_VOID(fn_2_7BBE0, A(0), BF_SIZE) { bf_e9390(GM_PASS); }
GM_HLE_VOID(fn_2_7BC70, A(0), BF_SIZE) { bf_playSound_9420(GM_PASS); }
GM_HLE_VOID(fn_2_7BE40, A(0), BF_SIZE) { bf_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_7BE60, A(0), BF_SIZE) { bf_thunk_e9610(GM_PASS); }
GM_HLE_VOID(fn_2_7BE70, A(0), BF_SIZE) { bf_thunk_e9620(GM_PASS); }
GM_HLE_VOID(fn_2_7BE80, A(0), BF_SIZE) { bf_e9630(GM_PASS); }
GM_HLE_VOID(fn_2_7BFB0, A(0), BF_SIZE) { bf_setEatTongueOff(GM_PASS); }
GM_HLE_VOID(fn_2_7BFC0, A(0), BF_SIZE) { bf_e9770(GM_PASS); }
GM_HLE_VOID(fn_2_7BFD0, A(0), BF_SIZE) { bf_noop_e9780(GM_PASS); }
GM_HLE_INT (fn_2_7BFE0, A(0), BF_SIZE) { bf_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_7C090, A(0), BF_SIZE) { bf_sinit(GM_PASS); }
GM_HLE_INT (fn_2_7C280, A(0), BF_SIZE) { bf_e9a30(GM_PASS); }
GM_HLE_INT (fn_2_7C570, A(0), PF_SIZE) { pf_build(GM_PASS); }
GM_HLE_VOID(fn_2_7C650, A(0), PF_SIZE) { pf_noop_e9e00(GM_PASS); }
GM_HLE_VOID(fn_2_7C660, A(0), PF_SIZE) { pf_noop_e9e10(GM_PASS); }
GM_HLE_VOID(fn_2_7C670, A(0), PF_SIZE) { pf_e9e20(GM_PASS); }
GM_HLE_VOID(fn_2_7C6A0, A(0), PF_SIZE) { pf_e9e50(GM_PASS); }
GM_HLE_VOID(fn_2_7C8A0, A(0), PF_SIZE) { pf_ea050(GM_PASS); }
GM_HLE_VOID(fn_2_7C8F0, A(0), PF_SIZE) { pf_ea0a0(GM_PASS); }
GM_HLE_VOID(fn_2_7C920, A(0), PF_SIZE) { pf_ea0d0(GM_PASS); }
GM_HLE_VOID(fn_2_7C980, A(0), PF_SIZE) { pf_ea130(GM_PASS); }
GM_HLE_VOID(fn_2_7C9F0, A(0), PF_SIZE) { pf_playSound_a1a0(GM_PASS); }
GM_HLE_VOID(fn_2_7CBD0, A(0), PF_SIZE) { pf_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_7CBF0, A(0), PF_SIZE) { pf_ea3a0(GM_PASS); }
GM_HLE_INT (fn_2_7CC40, A(0), PF_SIZE) { pf_ea3f0(GM_PASS); }
GM_HLE_VOID(fn_2_7CCD0, A(0), PF_SIZE) { pf_ea480(GM_PASS); }
GM_HLE_VOID(fn_2_7CD00, A(0), PF_SIZE) { pf_thunk_ea4b0(GM_PASS); }
GM_HLE_VOID(fn_2_7CD10, A(0), PF_SIZE) { pf_thunk_ea4c0(GM_PASS); }
GM_HLE_VOID(fn_2_7CD20, A(0), PF_SIZE) { pf_ea4d0(GM_PASS); }
GM_HLE_INT (fn_2_7CDA0, A(0), PF_SIZE) { pf_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_7CE50, A(0), PF_SIZE) { pf_sinit(GM_PASS); }
GM_HLE_INT (fn_2_7D0E0, A(0), PF_SIZE) { pf_ea890(GM_PASS); }
GM_HLE_INT (fn_2_7D3D0, A(0), FL_SIZE) { fl_build(GM_PASS); }
GM_HLE_INT (fn_2_7D420, A(0), FL_SIZE) { fl_build_4swichand(GM_PASS); }
GM_HLE_INT (fn_2_7D470, A(0), FL_SIZE) { fl_build_4swichor(GM_PASS); }
GM_HLE_INT (fn_2_7D4C0, A(0), FL_SIZE) { fl_build_randswich(GM_PASS); }
GM_HLE_INT (fn_2_7D510, A(0), FL_SIZE) { fl_build_chngeswich(GM_PASS); }
GM_HLE_INT (fn_2_7D560, A(0), FL_SIZE) { fl_build_ifswich(GM_PASS); }
GM_HLE_INT (fn_2_7D5B0, A(0), FL_SIZE) { fl_build_rnswich(GM_PASS); }
GM_HLE_INT (fn_2_7D600, A(0), FL_SIZE) { fl_create(GM_PASS); }
GM_HLE_INT (fn_2_7DAE0, A(0), FL_SIZE) { fl_execute(GM_PASS); }
GM_HLE_INT (fn_2_7DB30, A(0), FL_SIZE) { fl_eb2e0(GM_PASS); }
GM_HLE_INT (fn_2_7DBD0, A(0), FL_SIZE) { fl_eb380(GM_PASS); }
GM_HLE_INT (fn_2_7DC40, A(0), FL_SIZE) { fl_eb3f0(GM_PASS); }
GM_HLE_VOID(fn_2_7DCD0, A(0), FL_SIZE) { fl_initializeState_NonMove(GM_PASS); }
GM_HLE_VOID(fn_2_7DCE0, A(0), FL_SIZE) { fl_finalizeState_NonMove(GM_PASS); }
GM_HLE_VOID(fn_2_7DCF0, A(0), FL_SIZE) { fl_executeState_NonMove(GM_PASS); }
GM_HLE_VOID(fn_2_7DD00, A(0), FL_SIZE) { fl_initializeState_Swich4andMove(GM_PASS); }
GM_HLE_VOID(fn_2_7DD10, A(0), FL_SIZE) { fl_finalizeState_Swich4andMove(GM_PASS); }
GM_HLE_VOID(fn_2_7DD20, A(0), FL_SIZE) { fl_executeState_Swich4andMove(GM_PASS); }
GM_HLE_VOID(fn_2_7DE90, A(0), FL_SIZE) { fl_initializeState_Swich4orMove(GM_PASS); }
GM_HLE_VOID(fn_2_7DEA0, A(0), FL_SIZE) { fl_finalizeState_Swich4orMove(GM_PASS); }
GM_HLE_VOID(fn_2_7DEB0, A(0), FL_SIZE) { fl_executeState_Swich4orMove(GM_PASS); }
GM_HLE_VOID(fn_2_7E020, A(0), FL_SIZE) { fl_initializeState_RandSwichMove(GM_PASS); }
GM_HLE_VOID(fn_2_7E030, A(0), FL_SIZE) { fl_finalizeState_RandSwichMove(GM_PASS); }
GM_HLE_VOID(fn_2_7E040, A(0), FL_SIZE) { fl_executeState_RandSwichMove(GM_PASS); }
GM_HLE_VOID(fn_2_7E1E0, A(0), FL_SIZE) { fl_initializeState_ChngeSwichMove(GM_PASS); }
GM_HLE_VOID(fn_2_7E1F0, A(0), FL_SIZE) { fl_finalizeState_ChngeSwichMove(GM_PASS); }
GM_HLE_VOID(fn_2_7E200, A(0), FL_SIZE) { fl_executeState_ChngeSwichMove(GM_PASS); }
GM_HLE_INT (fn_2_7E3E0, A(0), FL_SIZE) { fl_ebb90(GM_PASS); }
GM_HLE_VOID(fn_2_7E500, A(0), FL_SIZE) { fl_initializeState_IfSwichMove(GM_PASS); }
GM_HLE_VOID(fn_2_7E510, A(0), FL_SIZE) { fl_finalizeState_IfSwichMove(GM_PASS); }
GM_HLE_VOID(fn_2_7E520, A(0), FL_SIZE) { fl_executeState_IfSwichMove(GM_PASS); }
GM_HLE_VOID(fn_2_7E9B0, A(0), FL_SIZE) { fl_initializeState_RenzokuOnMove(GM_PASS); }
GM_HLE_VOID(fn_2_7E9C0, A(0), FL_SIZE) { fl_finalizeState_RenzokuOnMove(GM_PASS); }
GM_HLE_VOID(fn_2_7E9D0, A(0), FL_SIZE) { fl_executeState_RenzokuOnMove(GM_PASS); }
GM_HLE_VOID(fn_2_7EBA0, A(0), FL_SIZE) { fl_ec350(GM_PASS); }
GM_HLE_INT (fn_2_7EC60, A(0), FL_SIZE) { fl_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_7ECC0, A(0), FL_SIZE) { fl_sinit(GM_PASS); }
GM_HLE_INT (fn_2_7F3B0, A(0), FDE_SIZE) { fde_build(GM_PASS); }
GM_HLE_INT (fn_2_7F4B0, A(0), FDE_SIZE) { fde_ecc60(GM_PASS); }
GM_HLE_INT (fn_2_7F4F0, A(0), FDE_SIZE) { fde_ecca0(GM_PASS); }
GM_HLE_VOID(fn_2_7F560, A(0), FDE_SIZE) { fde_ecd10(GM_PASS); }
GM_HLE_VOID(fn_2_7F580, A(0), FDE_SIZE) { fde_ecd30(GM_PASS); }
GM_HLE_VOID(fn_2_7F590, A(0), FDE_SIZE) { fde_ecd40(GM_PASS); }
GM_HLE_VOID(fn_2_7F5A0, A(0), FDE_SIZE) { fde_ecd50(GM_PASS); }
GM_HLE_VOID(fn_2_7F5C0, A(0), FDE_SIZE) { fde_ecd70(GM_PASS); }
GM_HLE_VOID(fn_2_7F5D0, A(0), FDE_SIZE) { fde_ecd80(GM_PASS); }
GM_HLE_VOID(fn_2_7F5E0, A(0), FDE_SIZE) { fde_ecd90(GM_PASS); }
GM_HLE_VOID(fn_2_7F600, A(0), FDE_SIZE) { fde_ecdb0(GM_PASS); }
GM_HLE_VOID(fn_2_7F610, A(0), FDE_SIZE) { fde_ecdc0(GM_PASS); }
GM_HLE_VOID(fn_2_7F620, A(0), FDE_SIZE) { fde_ecdd0(GM_PASS); }
GM_HLE_VOID(fn_2_7F640, A(0), FDE_SIZE) { fde_ecdf0(GM_PASS); }
GM_HLE_VOID(fn_2_7F650, A(0), FDE_SIZE) { fde_ece00(GM_PASS); }
GM_HLE_VOID(fn_2_7F660, A(0), FDE_SIZE) { fde_ece10(GM_PASS); }
GM_HLE_VOID(fn_2_7F680, A(0), FDE_SIZE) { fde_ece30(GM_PASS); }
GM_HLE_VOID(fn_2_7F690, A(0), FDE_SIZE) { fde_ece40(GM_PASS); }
GM_HLE_VOID(fn_2_7F6A0, A(0), FDE_SIZE) { fde_ece50(GM_PASS); }
GM_HLE_VOID(fn_2_7F6C0, A(0), FDE_SIZE) { fde_ece70(GM_PASS); }
GM_HLE_VOID(fn_2_7F6D0, A(0), FDE_SIZE) { fde_ece80(GM_PASS); }
GM_HLE_VOID(fn_2_7F6E0, A(0), FDE_SIZE) { fde_ece90(GM_PASS); }
GM_HLE_VOID(fn_2_7F700, A(0), FDE_SIZE) { fde_eceb0(GM_PASS); }
GM_HLE_VOID(fn_2_7F710, A(0), FDE_SIZE) { fde_ecec0(GM_PASS); }
GM_HLE_VOID(fn_2_7F720, A(0), FDE_SIZE) { fde_eced0(GM_PASS); }
GM_HLE_VOID(fn_2_7F740, A(0), FDE_SIZE) { fde_ecef0(GM_PASS); }
GM_HLE_VOID(fn_2_7F750, A(0), FDE_SIZE) { fde_ecf00(GM_PASS); }
GM_HLE_VOID(fn_2_7F760, A(0), FDE_SIZE) { fde_ecf10(GM_PASS); }
GM_HLE_VOID(fn_2_7F780, A(0), FDE_SIZE) { fde_ecf30(GM_PASS); }
GM_HLE_VOID(fn_2_7F790, A(0), FDE_SIZE) { fde_ecf40(GM_PASS); }
GM_HLE_VOID(fn_2_7F7A0, A(0), FDE_SIZE) { fde_ecf50(GM_PASS); }
GM_HLE_VOID(fn_2_7F7C0, A(0), FDE_SIZE) { fde_ecf70(GM_PASS); }
GM_HLE_VOID(fn_2_7F7D0, A(0), FDE_SIZE) { fde_ecf80(GM_PASS); }
GM_HLE_VOID(fn_2_7F7E0, A(0), FDE_SIZE) { fde_ecf90(GM_PASS); }
GM_HLE_VOID(fn_2_7F800, A(0), FDE_SIZE) { fde_ecfb0(GM_PASS); }
GM_HLE_VOID(fn_2_7F810, A(0), FDE_SIZE) { fde_ecfc0(GM_PASS); }
GM_HLE_VOID(fn_2_7F820, A(0), FDE_SIZE) { fde_ecfd0(GM_PASS); }
GM_HLE_VOID(fn_2_7F840, A(0), FDE_SIZE) { fde_ecff0(GM_PASS); }
GM_HLE_VOID(fn_2_7F850, A(0), FDE_SIZE) { fde_ed000(GM_PASS); }
GM_HLE_VOID(fn_2_7F860, A(0), FDE_SIZE) { fde_ed010(GM_PASS); }
GM_HLE_VOID(fn_2_7F880, A(0), FDE_SIZE) { fde_ed030(GM_PASS); }
GM_HLE_VOID(fn_2_7F890, A(0), FDE_SIZE) { fde_ed040(GM_PASS); }
GM_HLE_VOID(fn_2_7F8A0, A(0), FDE_SIZE) { fde_ed050(GM_PASS); }
GM_HLE_VOID(fn_2_7F8C0, A(0), FDE_SIZE) { fde_ed070(GM_PASS); }
GM_HLE_VOID(fn_2_7F8D0, A(0), FDE_SIZE) { fde_ed080(GM_PASS); }
GM_HLE_VOID(fn_2_7F8E0, A(0), FDE_SIZE) { fde_ed090(GM_PASS); }
GM_HLE_VOID(fn_2_7F900, A(0), FDE_SIZE) { fde_ed0b0(GM_PASS); }
GM_HLE_VOID(fn_2_7F910, A(0), FDE_SIZE) { fde_ed0c0(GM_PASS); }
GM_HLE_VOID(fn_2_7F920, A(0), FDE_SIZE) { fde_ed0d0(GM_PASS); }
GM_HLE_VOID(fn_2_7F940, A(0), FDE_SIZE) { fde_ed0f0(GM_PASS); }
GM_HLE_VOID(fn_2_7F950, A(0), FDE_SIZE) { fde_ed100(GM_PASS); }
GM_HLE_VOID(fn_2_7F960, A(0), FDE_SIZE) { fde_ed110(GM_PASS); }
GM_HLE_VOID(fn_2_7F980, A(0), FDE_SIZE) { fde_ed130(GM_PASS); }
GM_HLE_VOID(fn_2_7F990, A(0), FDE_SIZE) { fde_ed140(GM_PASS); }
GM_HLE_VOID(fn_2_7F9A0, A(0), FDE_SIZE) { fde_ed150(GM_PASS); }
GM_HLE_VOID(fn_2_7F9C0, A(0), FDE_SIZE) { fde_ed170(GM_PASS); }
GM_HLE_VOID(fn_2_7F9D0, A(0), FDE_SIZE) { fde_ed180(GM_PASS); }
GM_HLE_VOID(fn_2_7F9E0, A(0), FDE_SIZE) { fde_ed190(GM_PASS); }
GM_HLE_VOID(fn_2_7FA00, A(0), FDE_SIZE) { fde_ed1b0(GM_PASS); }
GM_HLE_VOID(fn_2_7FA10, A(0), FDE_SIZE) { fde_ed1c0(GM_PASS); }
GM_HLE_VOID(fn_2_7FA20, A(0), FDE_SIZE) { fde_ed1d0(GM_PASS); }
GM_HLE_VOID(fn_2_7FA40, A(0), FDE_SIZE) { fde_ed1f0(GM_PASS); }
GM_HLE_VOID(fn_2_7FA50, A(0), FDE_SIZE) { fde_ed200(GM_PASS); }
GM_HLE_VOID(fn_2_7FA60, A(0), FDE_SIZE) { fde_ed210(GM_PASS); }
GM_HLE_VOID(fn_2_7FA80, A(0), FDE_SIZE) { fde_ed230(GM_PASS); }
GM_HLE_VOID(fn_2_7FA90, A(0), FDE_SIZE) { fde_ed240(GM_PASS); }
GM_HLE_VOID(fn_2_7FAA0, A(0), FDE_SIZE) { fde_ed250(GM_PASS); }
GM_HLE_VOID(fn_2_7FAC0, A(0), FDE_SIZE) { fde_ed270(GM_PASS); }
GM_HLE_VOID(fn_2_7FAD0, A(0), FDE_SIZE) { fde_ed280(GM_PASS); }
GM_HLE_VOID(fn_2_7FAE0, A(0), FDE_SIZE) { fde_ed290(GM_PASS); }
GM_HLE_VOID(fn_2_7FB00, A(0), FDE_SIZE) { fde_ed2b0(GM_PASS); }
GM_HLE_VOID(fn_2_7FB10, A(0), FDE_SIZE) { fde_ed2c0(GM_PASS); }
GM_HLE_VOID(fn_2_7FB20, A(0), FDE_SIZE) { fde_ed2d0(GM_PASS); }
GM_HLE_VOID(fn_2_7FB40, A(0), FDE_SIZE) { fde_ed2f0(GM_PASS); }
GM_HLE_VOID(fn_2_7FB50, A(0), FDE_SIZE) { fde_ed300(GM_PASS); }
GM_HLE_VOID(fn_2_7FB60, A(0), FDE_SIZE) { fde_create(GM_PASS); }
GM_HLE_INT (fn_2_801F0, A(0), FDE_SIZE) { fde_execute(GM_PASS); }
GM_HLE_INT (fn_2_80250, A(0), FDE_SIZE) { fde_draw(GM_PASS); }
GM_HLE_INT (fn_2_80390, A(0), FDE_SIZE) { fde_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_80440, A(0), FDE_SIZE) { fde_createModel_dbf0(GM_PASS); }
GM_HLE_VOID(fn_2_804F0, A(0), FDE_SIZE) { fde_createModel_dca0(GM_PASS); }
GM_HLE_VOID(fn_2_80600, A(0), FDE_SIZE) { fde_calcModel_ddb0(GM_PASS); }
GM_HLE_VOID(fn_2_808A0, A(0), FDE_SIZE) { fde_ee050(GM_PASS); }
GM_HLE_VOID(fn_2_80990, A(0), FDE_SIZE) { fde_ee140(GM_PASS); }
GM_HLE_VOID(fn_2_80A90, A(0), FDE_SIZE) { fde_ee240(GM_PASS); }
GM_HLE_VOID(fn_2_80B10, A(0), FDE_SIZE) { fde_ee2c0(GM_PASS); }
GM_HLE_VOID(fn_2_80BB0, A(0), FDE_SIZE) { fde_ee360(GM_PASS); }
GM_HLE_VOID(fn_2_80D60, A(0), FDE_SIZE) { fde_ee510(GM_PASS); }
GM_HLE_VOID(fn_2_80E90, A(0), FDE_SIZE) { fde_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_80EA0, A(0), FDE_SIZE) { fde_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_80EB0, A(0), FDE_SIZE) { fde_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_81160, A(0), FDE_SIZE) { fde_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_81250, A(0), FDE_SIZE) { fde_sinit(GM_PASS); }
GM_HLE_INT (fn_2_814E0, A(0), FG_SIZE) { fg_build(GM_PASS); }
GM_HLE_INT (fn_2_81550, A(0), FG_SIZE) { fg_create(GM_PASS); }
GM_HLE_INT (fn_2_81780, A(0), FG_SIZE) { fg_execute(GM_PASS); }
GM_HLE_INT (fn_2_818C0, A(0), FG_SIZE) { fg_draw(GM_PASS); }
GM_HLE_INT (fn_2_81A20, A(0), FG_SIZE) { fg_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_81A70, A(0), FG_SIZE) { fg_createModel_f220(GM_PASS); }
GM_HLE_VOID(fn_2_81B30, A(0), FG_SIZE) { fg_ef2e0(GM_PASS); }
GM_HLE_VOID(fn_2_81CB0, A(0), FG_SIZE) { fg_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_81CC0, A(0), FG_SIZE) { fg_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_81CD0, A(0), FG_SIZE) { fg_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_81CE0, A(0), FG_SIZE) { fg_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_81D70, A(0), FG_SIZE) { fg_sinit(GM_PASS); }
GM_HLE_INT (fn_2_82000, A(0), FHD_SIZE) { fhd_build(GM_PASS); }
GM_HLE_VOID(fn_2_820D0, A(0), FHD_SIZE) { fhd_ef880(GM_PASS); }
GM_HLE_VOID(fn_2_820F0, A(0), FHD_SIZE) { fhd_ef8a0(GM_PASS); }
GM_HLE_VOID(fn_2_82100, A(0), FHD_SIZE) { fhd_ef8b0(GM_PASS); }
GM_HLE_VOID(fn_2_82110, A(0), FHD_SIZE) { fhd_ef8c0(GM_PASS); }
GM_HLE_VOID(fn_2_82130, A(0), FHD_SIZE) { fhd_ef8e0(GM_PASS); }
GM_HLE_VOID(fn_2_82140, A(0), FHD_SIZE) { fhd_ef8f0(GM_PASS); }
GM_HLE_VOID(fn_2_82150, A(0), FHD_SIZE) { fhd_ef900(GM_PASS); }
GM_HLE_VOID(fn_2_82170, A(0), FHD_SIZE) { fhd_ef920(GM_PASS); }
GM_HLE_VOID(fn_2_82180, A(0), FHD_SIZE) { fhd_ef930(GM_PASS); }
GM_HLE_VOID(fn_2_82190, A(0), FHD_SIZE) { fhd_create(GM_PASS); }
GM_HLE_INT (fn_2_825F0, A(0), FHD_SIZE) { fhd_execute(GM_PASS); }
GM_HLE_INT (fn_2_82650, A(0), FHD_SIZE) { fhd_draw(GM_PASS); }
GM_HLE_INT (fn_2_82740, A(0), FHD_SIZE) { fhd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_827E0, A(0), FHD_SIZE) { fhd_createModel_ff90(GM_PASS); }
GM_HLE_VOID(fn_2_828A0, A(0), FHD_SIZE) { fhd_createModel_50(GM_PASS); }
GM_HLE_VOID(fn_2_82980, A(0), FHD_SIZE) { fhd_calcModel_130(GM_PASS); }
GM_HLE_VOID(fn_2_82C10, A(0), FHD_SIZE) { fhd_f03c0(GM_PASS); }
GM_HLE_VOID(fn_2_82D00, A(0), FHD_SIZE) { fhd_f04b0(GM_PASS); }
GM_HLE_VOID(fn_2_82D80, A(0), FHD_SIZE) { fhd_f0530(GM_PASS); }
GM_HLE_VOID(fn_2_82E20, A(0), FHD_SIZE) { fhd_f05d0(GM_PASS); }
GM_HLE_VOID(fn_2_82FB0, A(0), FHD_SIZE) { fhd_f0760(GM_PASS); }
GM_HLE_VOID(fn_2_830C0, A(0), FHD_SIZE) { fhd_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_830D0, A(0), FHD_SIZE) { fhd_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_830E0, A(0), FHD_SIZE) { fhd_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_83290, A(0), FHD_SIZE) { fhd_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_83370, A(0), FHD_SIZE) { fhd_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj04)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-04.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O4_SCRATCH          0x80380000u
#define O4_SCRATCH_LEN      0x2000
#define O4_S_PTR            (O4_SCRATCH + 0x1FF0)
#define O4_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O4_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O4_LOWMEM_LEN       0x20000
static const gm_test_t o4_tests[] = {
    GM_TEST(fn_2_761F0, 0, ""), GM_TEST(fn_2_76F70, 0, "iP"), GM_TEST(fn_2_76FF0, 0, "i"), GM_TEST(fn_2_77040, 0, "Pi"),
    GM_TEST(fn_2_77250, 0, ""), GM_TEST(fn_2_77260, 0, ""), GM_TEST(fn_2_77660, 0, ""), GM_TEST(fn_2_77670, 0, ""),
    GM_TEST(fn_2_788E0, 0, ""), GM_TEST(fn_2_789C0, 0, ""), GM_TEST(fn_2_789FC, 0, ""), GM_TEST(fn_2_78A80, 0, ""),
    GM_TEST(fn_2_78B60, 0, ""), GM_TEST(fn_2_78B9C, 0, ""), GM_TEST(fn_2_78BA0, 0, ""), GM_TEST(fn_2_78BB0, 0, ""),
    GM_TEST(fn_2_78C20, 0, ""), GM_TEST(fn_2_78D60, 0, ""), GM_TEST(fn_2_78E60, 0, ""), GM_TEST(fn_2_78FA0, 0, ""),
    GM_TEST(fn_2_79A80, 0, ""), GM_TEST(fn_2_79B00, 0, ""), GM_TEST(fn_2_79B3C, 0, ""), GM_TEST(fn_2_7A2A0, 0, ""),
    GM_TEST(fn_2_7A2B0, 0, ""), GM_TEST(fn_2_7A6A0, 0, ""), GM_TEST(fn_2_7A6B0, 0, ""), GM_TEST(fn_2_7A780, 0, ""),
    GM_TEST(fn_2_7A850, 0, ""), GM_TEST(fn_2_7A860, 0, ""), GM_TEST(fn_2_7B000, 0, ""), GM_TEST(fn_2_7B010, 0, ""),
    GM_TEST(fn_2_7B0A0, 0, "i"), GM_TEST(fn_2_7B2B0, 0, "ii"), GM_TEST(fn_2_7B2E0, 0, ""), GM_TEST(fn_2_7B340, 0, ""),
    GM_TEST(fn_2_7B364, 0, ""), GM_TEST(fn_2_7B370, 0, ""), GM_TEST(fn_2_7B380, 0, ""), GM_TEST(fn_2_7B3B4, 0, ""),
    GM_TEST(fn_2_7B3C0, 0, ""), GM_TEST(fn_2_7B3D0, 0, ""), GM_TEST(fn_2_7B3E0, 0, ""), GM_TEST(fn_2_7BA30, 0, ""),
    GM_TEST(fn_2_7BA40, 0, ""), GM_TEST(fn_2_7BA50, 0, "ii"), GM_TEST(fn_2_7BA80, 0, "ii"), GM_TEST(fn_2_7BFC0, 0, ""),
    GM_TEST(fn_2_7BFD0, 0, ""), GM_TEST(fn_2_7C280, 0, ""), GM_TEST(fn_2_7C650, 0, ""), GM_TEST(fn_2_7C660, 0, ""),
    GM_TEST(fn_2_7C670, 0, "ii"), GM_TEST(fn_2_7C8F0, 0, "i"), GM_TEST(fn_2_7CCD0, 0, ""), GM_TEST(fn_2_7D0E0, 0, ""),
    GM_TEST(fn_2_7DBD0, 0, "PP"), GM_TEST(fn_2_7DCD0, 0, ""), GM_TEST(fn_2_7DCE0, 0, ""), GM_TEST(fn_2_7DCF0, 0, ""),
    GM_TEST(fn_2_7DD00, 0, ""), GM_TEST(fn_2_7DD10, 0, ""), GM_TEST(fn_2_7DE90, 0, ""), GM_TEST(fn_2_7DEA0, 0, ""),
    GM_TEST(fn_2_7E020, 0, ""), GM_TEST(fn_2_7E030, 0, ""), GM_TEST(fn_2_7E1E0, 0, ""), GM_TEST(fn_2_7E1F0, 0, ""),
    GM_TEST(fn_2_7E500, 0, ""), GM_TEST(fn_2_7E510, 0, ""), GM_TEST(fn_2_7E9B0, 0, ""), GM_TEST(fn_2_7E9C0, 0, ""),
    GM_TEST(fn_2_80E90, 0, ""), GM_TEST(fn_2_80EA0, 0, ""), GM_TEST(fn_2_81CB0, 0, ""), GM_TEST(fn_2_81CC0, 0, ""),
    GM_TEST(fn_2_81CD0, 0, ""), GM_TEST(fn_2_830C0, 0, ""), GM_TEST(fn_2_830D0, 0, ""),
};
static void o4_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O4_SCRATCH_LEN; a += 4)
        gm_set_u32(O4_SCRATCH + a, gm_rand() % 2 ? O4_SCRATCH + (gm_rand() % O4_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o4_arg(char k) {
    if (k == 'P') return O4_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o4_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj04")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O4_SCRATCH, O4_SCRATCH_LEN, O4_LOWMEM, O4_LOWMEM_LEN };
    const gm_selftest_t t = { "obj04", o4_tests, (int)(sizeof o4_tests / sizeof *o4_tests), 300, r, 2, o4_randomize, o4_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
