/* gm_en_06.c - d_enemiesNP's enemy units (linked 0x809F5660-0x80A0414F), the profiles built at
 * 0x809F5660-0x80A024F0: daEnDoor_c (EN_DOOR), daEnDosun_c (EN_DOSUN, EN_BIGDOSUN), daEnEatJugem_c
 * (EN_EATJUGEM), daEnEnv_c (EN_ENV), daEnFirebros_c (EN_FIREBROS), daEnFireBar_c (EN_FIREBAR),
 * daEnFireSnake_c (EN_FIRESNAKE), daEnFixationIcicle_c (EN_FIXATION_ICICLE), daEnFruit_c
 * (EN_FRUIT), daEnGabon_c (EN_GABON), daEnGakeNoko_c (EN_GAKE_NOKO): the game's own code (track B,
 * gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-06.md). Functions that were in
 * gm_en_enemies.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daEnDoor_c, daEnEnv_c, daEnFirebros_c); the virtuals by their vtable slots (fBase_c ..
 * dActor_c, NSMBW-Decomp's headers; dEn_c's from its d_enemy.hpp); the rest by use (a name whose
 * comment starts "probably" is a reading of its calls and fields, not of every branch; "not read
 * further" lists what a function calls and reads). Not here: the StateID template copies
 * (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define ED_SIZE             1504        /* daEnDoor_c */
#define EN_SIZE             1520        /* daEnDosun_c */
#define EE_SIZE             1520        /* daEnEatJugem_c */
#define ENE_SIZE            1352        /* daEnEnv_c */
#define EF_SIZE             2128        /* daEnFirebros_c */
#define ENF_SIZE            9360        /* daEnFireBar_c */
#define EF2_SIZE            5344        /* daEnFireSnake_c */
#define EFI_SIZE            1464        /* daEnFixationIcicle_c */
#define EF3_SIZE            1664        /* daEnFruit_c */
#define EG_SIZE             1640        /* daEnGabon_c */
#define EGN_SIZE            1824        /* daEnGakeNoko_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_PROF_NAME        8           /* u16 fBase_c::mProfName */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define AC_POS_X            172         /* dBaseActor_c: mVec3_c dBaseActor_c::mPos (x, y + 4, z + 8) (NSMBW-Decomp's member order) */
#define AC_POS_Y            176         /* dBaseActor_c: mPos.y (NSMBW-Decomp's member order) */
#define AC_POS_Z            180         /* dBaseActor_c: mPos.z (NSMBW-Decomp's member order) */
#define AC_LAST_POS_Y       188         /* dBaseActor_c: mLastPos.y (NSMBW-Decomp's member order) */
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
/* the constants (r2), addresses and fields the bodies use */
#define ACTIVEPHYSICS___CT  0x8008C200u /* ActivePhysics::__ct */
#define ACTIVEPHYSICS___DT  0x8008C260u /* ActivePhysics::__dt */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DCIRCLELIGHTMASK_C___VT 0x80317860u /* dCircleLightMask_c::__vt */
#define DEN_C_STATEID_DIEFALL 0x80357BF4u /* dEn_c::StateID_DieFall */
#define DEN_C_STATEID_DIEFUMI 0x80357BB4u /* dEn_c::StateID_DieFumi */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define D_80302414          0x80302414u /* (by use) */
#define D_80302738          0x80302738u /* (by use) */
#define D_80303658          0x80303658u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_8032989C          0x8032989Cu /* (by use) */
#define D_80353090          0x80353090u /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80358084          0x80358084u /* (by use) */
#define D_80358104          0x80358104u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042BB20          0x8042BB20u /* (by use) */
#define D_8042C1B0          0x8042C1B0u /* (by use) */
#define D_80998B98          0x80998B98u /* (by use) */
#define D_80998BD8          0x80998BD8u /* (by use) */
#define D_809A2EE0          0x809A2EE0u /* (by use) */
#define D_809A2F20          0x809A2F20u /* (by use) */
#define D_809AE280          0x809AE280u /* (by use) */
#define D_809D2910          0x809D2910u /* (by use) */
#define D_809D2930          0x809D2930u /* (by use) */
#define D_809F8230          0x809F8230u /* (by use) */
#define D_809F9D80          0x809F9D80u /* (by use) */
#define D_809FDB70          0x809FDB70u /* (by use) */
#define D_809FE6F0          0x809FE6F0u /* (by use) */
#define D_809FFE90          0x809FFE90u /* (by use) */
#define D_80A03E00          0x80A03E00u /* (by use) */
#define ED_DATA_5DC0        0x80AD5DC0u /* (daEnDoor_c's data, by use) */
#define ED_DATA_7EBC        0x80AE7EBCu /* (daEnDoor_c's data, by use) */
#define ED_PROFILE          0x80AE7E90u /* the profile EN_DOOR (its build first) and the unit's data after it */
#define ED_RO_F960          0x80ACF960u /* (daEnDoor_c's rodata, by use) */
#define ED_VTABLE           0x80AE7EC8u /* daEnDoor_c's vtable */
#define EE_BSS_45C0         0x80B145C0u /* (daEnEatJugem_c's bss, by use) */
#define EE_DATA_5DC0        0x80AD5DC0u /* (daEnEatJugem_c's data, by use) */
#define EE_DATA_8ADC        0x80AE8ADCu /* (daEnEatJugem_c's data, by use) */
#define EE_PROFILE          0x80AE87D0u /* the profile EN_EATJUGEM (its build first) and the unit's data after it */
#define EE_VTABLE           0x80AE8800u /* daEnEatJugem_c's vtable */
#define EF2_BSS_4640        0x80B14640u /* (daEnFireSnake_c's bss, by use) */
#define EF2_BSS_464C        0x80B1464Cu /* (daEnFireSnake_c's bss, by use) */
#define EF2_DATA_5DC0       0x80AD5DC0u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_94E0       0x80AE94E0u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_94F8       0x80AE94F8u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_9518       0x80AE9518u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_9558       0x80AE9558u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_9570       0x80AE9570u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_95A4       0x80AE95A4u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_95A8       0x80AE95A8u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_95B4       0x80AE95B4u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_95CC       0x80AE95CCu /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_95E4       0x80AE95E4u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_9600       0x80AE9600u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_9608       0x80AE9608u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_9CE0       0x80AE9CE0u /* (daEnFireSnake_c's data, by use) */
#define EF2_DATA_9D14       0x80AE9D14u /* (daEnFireSnake_c's data, by use) */
#define EF2_MEMBER_VT_98A0  0x80AE98A0u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define EF2_PROFILE         0x80AE94B8u /* the profile EN_FIRESNAKE (its build first) and the unit's data after it */
#define EF2_RO_FBE8         0x80ACFBE8u /* (daEnFireSnake_c's rodata, by use) */
#define EF2_RO_FC7C         0x80ACFC7Cu /* (daEnFireSnake_c's rodata, by use) */
#define EF2_SID_APPEAR      0x80B148E8u /* daEnFireSnake_c StateID_Appear (sFStateID_c, its static init) */
#define EF2_SID_LARGEWAIT   0x80B147A8u /* daEnFireSnake_c StateID_LargeWait (sFStateID_c, its static init) */
#define EF2_SID_MOVE_ED     0x80B14728u /* daEnFireSnake_c StateID_Move_Ed (sFStateID_c, its static init) */
#define EF2_SID_MOVE_ST     0x80B146A8u /* daEnFireSnake_c StateID_Move_St (sFStateID_c, its static init) */
#define EF2_SID_VANISH      0x80B14928u /* daEnFireSnake_c StateID_Vanish (sFStateID_c, its static init) */
#define EF2_SID_VANISH_ED   0x80B14968u /* daEnFireSnake_c StateID_Vanish_Ed (sFStateID_c, its static init) */
#define EF2_VTABLE          0x80AE9620u /* daEnFireSnake_c's vtable */
#define EF3_BSS_4A18        0x80B14A18u /* (daEnFruit_c's bss, by use) */
#define EF3_BSS_4A58        0x80B14A58u /* (daEnFruit_c's bss, by use) */
#define EF3_BSS_4A6C        0x80B14A6Cu /* (daEnFruit_c's bss, by use) */
#define EF3_DATA_5DC0       0x80AD5DC0u /* (daEnFruit_c's data, by use) */
#define EF3_DATA_A170       0x80AEA170u /* (daEnFruit_c's data, by use) */
#define EF3_DATA_A400       0x80AEA400u /* (daEnFruit_c's data, by use) */
#define EF3_DATA_A440       0x80AEA440u /* (daEnFruit_c's data, by use) */
#define EF3_DATA_A4D8       0x80AEA4D8u /* (daEnFruit_c's data, by use) */
#define EF3_PROFILE         0x80AEA0F8u /* the profile EN_FRUIT (its build first) and the unit's data after it */
#define EF3_RO_FDA0         0x80ACFDA0u /* (daEnFruit_c's rodata, by use) */
#define EF3_RO_FDAC         0x80ACFDACu /* (daEnFruit_c's rodata, by use) */
#define EF3_RO_FDE0         0x80ACFDE0u /* (daEnFruit_c's rodata, by use) */
#define EF3_SID_WAIT        0x80B14A28u /* daEnFruit_c StateID_Wait (sFStateID_c, its static init) */
#define EF3_VTABLE          0x80AEA180u /* daEnFruit_c's vtable */
#define EFI_BSS_49D8        0x80B149D8u /* (daEnFixationIcicle_c's bss, by use) */
#define EFI_DATA_A0C0       0x80AEA0C0u /* (daEnFixationIcicle_c's data, by use) */
#define EFI_PROFILE         0x80AE9D80u /* the profile EN_FIXATION_ICICLE (its build first) and the unit's data after it */
#define EFI_RO_FD30         0x80ACFD30u /* (daEnFixationIcicle_c's rodata, by use) */
#define EFI_SID_WAIT        0x80B149E8u /* daEnFixationIcicle_c StateID_Wait (sFStateID_c, its static init) */
#define EFI_VTABLE          0x80AE9DF8u /* daEnFixationIcicle_c's vtable */
#define EF_DATA_5DC0        0x80AD5DC0u /* (daEnFirebros_c's data, by use) */
#define EF_RO_FB58          0x80ACFB58u /* (daEnFirebros_c's rodata, by use) */
#define EF_RO_FB68          0x80ACFB68u /* (daEnFirebros_c's rodata, by use) */
#define EF_VTABLE           0x80AE8DF4u /* daEnFirebros_c's vtable */
#define EGN_BSS_4BF0        0x80B14BF0u /* (daEnGakeNoko_c's bss, by use) */
#define EGN_BSS_4DF0        0x80B14DF0u /* (daEnGakeNoko_c's bss, by use) */
#define EGN_BSS_4DF8        0x80B14DF8u /* (daEnGakeNoko_c's bss, by use) */
#define EGN_DATA_5DC0       0x80AD5DC0u /* (daEnGakeNoko_c's data, by use) */
#define EGN_DATA_AA6C       0x80AEAA6Cu /* (daEnGakeNoko_c's data, by use) */
#define EGN_DATA_AF58       0x80AEAF58u /* (daEnGakeNoko_c's data, by use) */
#define EGN_DATA_AF8C       0x80AEAF8Cu /* (daEnGakeNoko_c's data, by use) */
#define EGN_PROFILE         0x80AEAA38u /* the profile EN_GAKE_NOKO (its build first) and the unit's data after it */
#define EGN_RO_FF08         0x80ACFF08u /* (daEnGakeNoko_c's rodata, by use) */
#define EGN_RO_FF10         0x80ACFF10u /* (daEnGakeNoko_c's rodata, by use) */
#define EGN_SID_AWAKE       0x80B14CC0u /* daEnGakeNoko_c StateID_Awake (sFStateID_c, its static init) */
#define EGN_SID_FALL        0x80B14D00u /* daEnGakeNoko_c StateID_Fall (sFStateID_c, its static init) */
#define EGN_SID_FOOLMOVE    0x80B14C00u /* daEnGakeNoko_c StateID_FoolMove (sFStateID_c, its static init) */
#define EGN_SID_HANG        0x80B14D80u /* daEnGakeNoko_c StateID_Hang (sFStateID_c, its static init) */
#define EGN_VTABLE          0x80AEAAA0u /* daEnGakeNoko_c's vtable */
#define EG_BSS_4A70         0x80B14A70u /* (daEnGabon_c's bss, by use) */
#define EG_DATA_5DC0        0x80AD5DC0u /* (daEnGabon_c's data, by use) */
#define EG_DATA_A578        0x80AEA578u /* (daEnGabon_c's data, by use) */
#define EG_DATA_A58C        0x80AEA58Cu /* (daEnGabon_c's data, by use) */
#define EG_DATA_A5A8        0x80AEA5A8u /* (daEnGabon_c's data, by use) */
#define EG_DATA_A9D0        0x80AEA9D0u /* (daEnGabon_c's data, by use) */
#define EG_DATA_AA04        0x80AEAA04u /* (daEnGabon_c's data, by use) */
#define EG_PROFILE          0x80AEA510u /* the profile EN_GABON (its build first) and the unit's data after it */
#define EG_RO_FE30          0x80ACFE30u /* (daEnGabon_c's rodata, by use) */
#define EG_RO_FE70          0x80ACFE70u /* (daEnGabon_c's rodata, by use) */
#define EG_RO_FE90          0x80ACFE90u /* (daEnGabon_c's rodata, by use) */
#define EG_SID_APPEAR       0x80B14A80u /* daEnGabon_c StateID_Appear (sFStateID_c, its static init) */
#define EG_SID_ATTACK       0x80B14B40u /* daEnGabon_c StateID_Attack (sFStateID_c, its static init) */
#define EG_SID_MOVE         0x80B14AC0u /* daEnGabon_c StateID_Move (sFStateID_c, its static init) */
#define EG_VTABLE           0x80AEA5B0u /* daEnGabon_c's vtable */
#define ENEMYMNG_P          0x80429F10u /* dEnemyMng_c::m_instance */
#define ENE_DATA_8B54       0x80AE8B54u /* (daEnEnv_c's data, by use) */
#define ENE_VTABLE          0x80AE8B68u /* daEnEnv_c's vtable */
#define ENF_BSS_4600        0x80B14600u /* (daEnFireBar_c's bss, by use) */
#define ENF_DATA_9448       0x80AE9448u /* (daEnFireBar_c's data, by use) */
#define ENF_PROFILE         0x80AE9118u /* the profile EN_FIREBAR (its build first) and the unit's data after it */
#define ENF_RO_FB98         0x80ACFB98u /* (daEnFireBar_c's rodata, by use) */
#define ENF_SID_ROLL        0x80B14610u /* daEnFireBar_c StateID_Roll (sFStateID_c, its static init) */
#define ENF_VTABLE          0x80AE9188u /* daEnFireBar_c's vtable */
#define EN_BSS_4380         0x80B14380u /* (daEnDosun_c's bss, by use) */
#define EN_DATA_8198        0x80AD8198u /* (daEnDosun_c's data, by use) */
#define EN_DATA_8258        0x80AE8258u /* (daEnDosun_c's data, by use) */
#define EN_DATA_8764        0x80AE8764u /* (daEnDosun_c's data, by use) */
#define EN_DATA_8798        0x80AE8798u /* (daEnDosun_c's data, by use) */
#define EN_PROFILE          0x80AE8198u /* the profile EN_DOSUN (its build first) and the unit's data after it */
#define EN_RO_F990          0x80ACF990u /* (daEnDosun_c's rodata, by use) */
#define EN_RO_FAE0          0x80ACFAE0u /* (daEnDosun_c's rodata, by use) */
#define EN_RO_FAF8          0x80ACFAF8u /* (daEnDosun_c's rodata, by use) */
#define EN_RO_FB00          0x80ACFB00u /* (daEnDosun_c's rodata, by use) */
#define EN_SID_DOWNMOVE     0x80B14490u /* daEnDosun_c StateID_DownMove (sFStateID_c, its static init) */
#define EN_SID_DOWNMOVEWAIT 0x80B143D0u /* daEnDosun_c StateID_DownMoveWait (sFStateID_c, its static init) */
#define EN_SID_DOWNMOVE_KAMECK 0x80B14450u /* daEnDosun_c StateID_DownMove_Kameck (sFStateID_c, its static init) */
#define EN_SID_DOWNWAIT     0x80B144D0u /* daEnDosun_c StateID_DownWait (sFStateID_c, its static init) */
#define EN_SID_PURUMOVE     0x80B14410u /* daEnDosun_c StateID_PuruMove (sFStateID_c, its static init) */
#define EN_SID_UPMOVE       0x80B14510u /* daEnDosun_c StateID_UpMove (sFStateID_c, its static init) */
#define EN_SID_UPWAIT       0x80B14390u /* daEnDosun_c StateID_UpWait (sFStateID_c, its static init) */
#define EN_VTABLE           0x80AE8268u /* daEnDosun_c's vtable */
#define FN_EF2_FA0E0        0x809FA0E0u /* ef2_fa0e0 (a function pointer) */
#define FN_EF2_FA1A0        0x809FA1A0u /* ef2_fa1a0 (a function pointer) */
#define FN_EF3_FE9A0        0x809FE9A0u /* ef3_fe9a0 (a function pointer) */
#define FN_EF3_FE9C0        0x809FE9C0u /* ef3_fe9c0 (a function pointer) */
#define F_0                 0x80ACF984u /* 0f */
#define F_0_00390625        0x80ACFE9Cu /* 0.00390625f */
#define F_0_2               0x80ACFEFCu /* 0.2f */
#define F_0_5               0x80ACFADCu /* 0.5f */
#define F_0_5_FEBC          0x80ACFEBCu /* 0.5f */
#define F_0_6               0x80ACFAC8u /* 0.6f */
#define F_0_75              0x80ACFCF4u /* 0.75f */
#define F_0_875             0x80ACFAE8u /* 0.875f */
#define F_0_FA48            0x80ACFA48u /* 0f */
#define F_0_FB48            0x80ACFB48u /* 0f */
#define F_0_FB60            0x80ACFB60u /* 0f */
#define F_0_FBE8            0x80ACFBE8u /* 0f */
#define F_0_FD98            0x80ACFD98u /* 0f */
#define F_0_FDA8            0x80ACFDA8u /* 0f */
#define F_0_FE7C            0x80ACFE7Cu /* 0f */
#define F_0_FF18            0x80ACFF18u /* 0f */
#define F_1                 0x80ACF988u /* 1f */
#define F_12                0x80ACFE80u /* 12f */
#define F_16                0x80ACFB54u /* 16f */
#define F_1_FB40            0x80ACFB40u /* 1f */
#define F_1_FC9C            0x80ACFC9Cu /* 1f */
#define F_1_FD7C            0x80ACFD7Cu /* 1f */
#define F_1_FDA4            0x80ACFDA4u /* 1f */
#define F_1_FE78            0x80ACFE78u /* 1f */
#define F_2                 0x80ACFB50u /* 2f */
#define F_20                0x80ACFF70u /* 20f */
#define F_24                0x80ACFF5Cu /* 24f */
#define F_25                0x80ACFB90u /* 25f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_2_5               0x80ACFB8Cu /* 2.5f */
#define F_2_FEC0            0x80ACFEC0u /* 2f */
#define F_3                 0x80ACFF48u /* 3f */
#define F_32                0x80ACFBE0u /* 32f */
#define F_3_5               0x80ACFB88u /* 3.5f */
#define F_3_9               0x8042C2D4u /* 3.9f */
#define F_4                 0x80ACFCBCu /* 4f */
#define F_40                0x80ACFE00u /* 40f */
#define F_4_FEE0            0x80ACFEE0u /* 4f */
#define F_5500              0x80ACFA98u /* 5500f */
#define F_5500_FEC4         0x80ACFEC4u /* 5500f */
#define F_6                 0x80ACFF68u /* 6f */
#define F_8                 0x80ACFBD0u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_96                0x80ACFCACu /* 96f */
#define F_M0_2              0x80ACFD20u /* -0.2f */
#define F_M0_24375          0x8042C2D0u /* -0.24375f */
#define F_M1000             0x80ACFB4Cu /* -1000f */
#define F_M4                0x8042C2D8u /* -4f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */

/* 0x809F5660: the profile's build (EN_DOOR): new daEnDoor_c, its constructor inlined (the vtable 0x80AE7EC8) */
static void ed_build(GM_CTX) {
    I2_FN(0x809F5660u);
    R(3) = 1504;
    BL(0x809F5680u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F5690u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = D_80303658;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809F56A4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809F56B4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x809F56C0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = ED_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = ED_VTABLE;
        gm_set_u32(R(30) + 1488, R(31));
        gm_set_u32(R(30) + 96, R(3));
    }
    R(3) = R(30);
}

/* 0x809F5700: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi (by use) */
static void ed_createModel_5700(GM_CTX) {
    I2_FN(0x809F5700u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, ED_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 12;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 32;
    R(3) = R(6) + 4;
    BL(0x809F573Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 44;
    BL(0x809F574Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809F5770u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809F5778u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 44;
    BL(0x809F5784u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809F57A4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x809F57C0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ed_setAnim_57c0(GM_CTX) {
    I2_FN(0x809F57C0u);
    gptr sp = gm_frame_sp;
    R(4) = ED_DATA_7EBC;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x809F57E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x809F5800u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, F_0);
    R(4) = R(30) + 1412;
    BL(0x809F5814u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 1660);
    R(3) = R(30) + 1412;
    BL(0x809F5820u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x809F5840: not read further (by use): calls ActivePhysics_InitWithStruct */
static void ed_f5840(GM_CTX) {
    R(4) = R(3);
    R(3) = R(3) + 328;
    R(5) = ED_RO_F960;
    hle_ActivePhysics_InitWithStruct(ctx, base); return;
}

/* 0x809F5860: not read further (by use): calls setUpdateRate__Q23m3d6banm_cFf */
static void ed_f5860(GM_CTX) {
    I2_FN(0x809F5860u);
    R(4) = 0x80AD0000u;
    LFS(1, F_1);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x809F5884u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u8(R(31) + 1464, (uint8_t)R(0));
}

/* 0x809F58A0: not read further (by use): calls setUpdateRate__Q23m3d6banm_cFf */
static void ed_f58a0(GM_CTX) {
    I2_FN(0x809F58A0u);
    R(4) = 0x80AD0000u;
    LFS(1, F_1);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x809F58C4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 3;
    gm_set_u8(R(31) + 1464, (uint8_t)R(0));
}

/* 0x809F58E0: not read further (by use): calls setUpdateRate__Q23m3d6banm_cFf, setCurrentFrame__Q23m3d6fanm_cFf */
static void ed_f58e0(GM_CTX) {
    I2_FN(0x809F58E0u);
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0);
    NV_R(30, R(3));
    R(3) = R(3) + 1412;
    BL(0x809F5908u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 1660);
    R(3) = R(30) + 1412;
    BL(0x809F5914u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x809F5930: (empty; no StateID or vtable here refers to it) (by use) */
static void ed_noop_f5930(GM_CTX) {
    return;
}

/* 0x809F5940: not read further (by use): calls ActivePhysics_AddToList */
static void ed_f5940(GM_CTX) {
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x809F5950: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ed_playSound_5950(GM_CTX) {
    I2_FN(0x809F5950u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x809F5978u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 654;
    R(6) = 0;
    BL(0x809F598Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x809F59A0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ed_playSound_59a0(GM_CTX) {
    I2_FN(0x809F59A0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x809F59C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 653;
    R(6) = 0;
    BL(0x809F59DCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x809F59F0: not read further (by use): no calls; fields + 0 */
static void ed_f59f0(GM_CTX) {
    I2_FN(0x809F59F0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809F5A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353090;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809F5A24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x809F5A40: daEnDoor_c::dtor (vtable 0x80AE7EC8 + 0x48) */
static void ed_dtor(GM_CTX) {
    I2_FN(0x809F5A40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809F5A78u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x809F5A84u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x809F5A90u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809F5A9Cu, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809F5AACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809F5AD0: the profile's build (EN_DOSUN): new daEnDosun_c, its constructor inlined (the vtable 0x80AE8268) */
static void en_build(GM_CTX) {
    I2_FN(0x809F5AD0u);
    R(3) = 1520;
    BL(0x809F5AECu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F5AFCu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = EN_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809F5B10u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809F5B20u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x809F5B2Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EN_DATA_8198;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x809F5B60: the profile's build (EN_BIGDOSUN): new daEnDosun_c, as 0x809F5AD0's (the same code) */
static void en_build_bigdosun(GM_CTX) {
    I2_FN(0x809F5B60u);
    R(3) = 1520;
    BL(0x809F5B7Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F5B8Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = EN_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809F5BA0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809F5BB0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x809F5BBCu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EN_DATA_8198;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x809F5BF0: daEnDosun_c::create (vtable 0x80AE8268 + 0x8) */
static void en_create(GM_CTX) {
    I2_FN(0x809F5BF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_F990);
    NV_R(30, R(3));
    R(0) = ld16(base, (R(3) + FB_PROF_NAME));
    if (CMPU(R(0), 0x51u) == 0) {
        R(0) = 0;
        gm_set_u32(R(3) + 1488, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(3) + 1488, R(0));
    }
    R(3) = R(30);
    BL(0x809F5C38u, hle_setupBodyModel__11daEnDosun_cFv);
    R(4) = gm_u32(R(30) + FB_PARAM);
    R(0) = 0;
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    R(3) = R(30) + 1156;
    R(0) = R(4) & 0xFu;
    R(4) = 1;
    gm_set_u32(R(30) + 1492, R(0));
    R(5) = 1;
    R(6) = 1;
    BL(0x809F5C60u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(0) = gm_u32(R(30) + 1488);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(30) + AC_POS_Y);
        R(4) = R(30);
        LFS(0, R(31) + 180);
        R(3) = R(30) + 328;
        LFS(2, R(31) + 176);
        R(5) = R(31) + 104;
        FS(0, F(1) - F(0));
        STFS(R(30) + AC_POS_Z, 2);
        STFS(R(30) + AC_POS_Y, 0);
        BL(0x809F5C94u, hle_ActivePhysics_InitWithStruct);
        R(0) = gm_u32(R(30) + 1492);
        if (CMPS(R(0), 2) == 0) {
            R(4) = R(30);
            R(3) = R(30) + 492;
            R(5) = R(31) + 56;
            R(6) = R(31) + 72;
            R(7) = 0;
            BL(0x809F5CB8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        } else {
            R(4) = R(30);
            R(3) = R(30) + 492;
            R(5) = R(31) + 40;
            R(6) = R(31) + 72;
            R(7) = 0;
            BL(0x809F5CD4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        }
        R(3) = R(31) + 24;
        LFS(1, R(31) + 184);
        LFS(0, R(31) + 188);
        LFS(4, R(3) + 4);
        LFS(5, R(31) + 24);
        LFS(2, R(3) + 12);
        LFS(3, R(3) + 8);
        STFS(R(30) + 208, 1);
        STFS(R(30) + 212, 0);
        STFS(R(30) + 216, 1);
        STFS(R(30) + 800, 5);
        STFS(R(30) + 804, 4);
        STFS(R(30) + 792, 3);
        STFS(R(30) + 796, 2);
    } else {
        LFS(2, R(30) + AC_POS_Y);
        R(5) = 0x11800000u;
        LFS(1, R(31) + 192);
        R(8) = R(5) + 16641;
        R(4) = 0xFFFE0000u;
        LFS(0, R(31) + 196);
        FS(1, F(2) - F(1));
        R(3) = 0x20000u;
        R(7) = R(4) + 4096;
        R(0) = 20480;
        R(6) = R(3) - 4096;
        STFS(R(30) + AC_POS_Y, 1);
        STFS(R(30) + AC_POS_Z, 0);
        R(4) = R(30);
        R(3) = R(30) + 328;
        R(5) = R(31) + 140;
        gm_set_u32(R(30) + 1468, R(8));
        gm_set_u32(R(30) + 1472, R(7));
        gm_set_u32(R(30) + 1476, R(6));
        gm_set_u32(R(30) + 1480, R(0));
        BL(0x809F5D64u, hle_ActivePhysics_InitWithStruct);
        R(4) = R(30);
        R(3) = R(30) + 492;
        R(5) = R(30) + 1468;
        R(6) = R(31) + 88;
        R(7) = 0;
        BL(0x809F5D7Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        LFS(2, R(31) + 184);
        LFS(1, R(31) + 200);
        LFS(0, R(31) + 204);
        STFS(R(30) + 208, 2);
        STFS(R(30) + 212, 1);
        STFS(R(30) + 216, 2);
        STFS(R(30) + 800, 2);
        STFS(R(30) + 804, 0);
    }
    R(3) = R(30) + 328;
    BL(0x809F5DA4u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + 1492);
    R(3) = 0;
    LFS(3, R(31) + 208);
    LFS(2, R(31) + 184);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    LFS(1, R(31) + 212);
    LFS(0, R(31) + 216);
    STFS(R(30) + AC_SCALE_X, 3);
    STFS(R(30) + AC_SCALE_Y, 3);
    STFS(R(30) + AC_SCALE_Z, 3);
    STFS(R(30) + AC_SPEED_MAX_X, 2);
    STFS(R(30) + AC_SPEED_MAX_Y, 1);
    STFS(R(30) + 252, 2);
    STFS(R(30) + AC_ACCEL_Y, 0);
    st16(base, (R(30) + AC_ANGLE_X), R(3));
    st16(base, (R(30) + AC_ANGLE_Y), R(3));
    st16(base, (R(30) + AC_ANGLE_Z), R(3));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_DOWNMOVE_KAMECK;
        ctx->ctr = R(12);
        { ctx->lr = 0x809F5E08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_UPWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809F5E28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809F5E50: daEnDosun_c::execute (vtable 0x80AE8268 + 0x20) */
static void en_execute(GM_CTX) {
    I2_FN(0x809F5E50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809F5E78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809F5E84u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809F5EA0: daEnDosun_c::draw (vtable 0x80AE8268 + 0x2C) */
static void en_draw(GM_CTX) {
    I2_FN(0x809F5EA0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 1484);
    LFS(4, R(3) + AC_POS_Y);
    FS(1, F(1) + F(0));
    LFS(0, R(3) + 1508);
    LFS(2, R(3) + 1512);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    FS(2, F(4) + F(2));
    FS(1, F(0) + F(1));
    BL(0x809F5EE4u, PSMTXTrans_801C0BD0);
    NV_R(31, 0x80AD0000u);
    LFS(2, R(30) + 212);
    LFS(1, F_0_FA48);
    R(3) = sp + 72;
    FU(3) = FU(1);
    BL(0x809F5EFCu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 72;
    R(5) = R(3);
    BL(0x809F5F0Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, (R(30) + AC_ANGLE_X));
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809F5F20u, hle_applyRotationX__4mMtxFPs);
    LFS(0, R(30) + 212);
    R(3) = sp + 24;
    LFS(1, R(31) - 1464);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FU(3) = FU(1);
    BL(0x809F5F38u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 24;
    R(5) = R(3);
    BL(0x809F5F48u, PSMTXConcat_801C0540);
    R(0) = ld16(base, (R(30) + AC_ANGLE_Y));
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809F5F5Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809F5F70u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x809F5F7Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x809F5F88u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x809F5F94u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809F5FA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 124));
    R(3) = 1;
}

/* 0x809F5FD0: daEnDosun_c::doDelete (vtable 0x80AE8268 + 0x14) */
static void en_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809F5FE0: daEnDosun_c::hitCallback_Large (vtable 0x80AE8268 + 0x108; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_hitCallback_Large(GM_CTX) {
    I2_FN(0x809F5FE0u);
    NV_R(31, EN_RO_F990);
    NV_R(30, R(3));
    BL(0x809F6004u, _vf108__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009FE40);
    LFS(1, R(30) + 1044);
    LFS(0, R(31) + 220);
    LFS(2, R(31) + 224);
    FS(3, F(0) * F(1));
    LFS(1, R(31) + 212);
    LFS(0, R(31) + 228);
    STFS(R(30) + 1044, 3);
    STFS(R(30) + 1048, 2);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
}

/* 0x809F6050: daEnDosun_c::hitCallback_Star (vtable 0x80AE8268 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_hitCallback_Star(GM_CTX) {
    I2_FN(0x809F6050u);
    NV_R(31, R(3));
    BL(0x809F6068u, collisionCat3_StarPower__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009F840);
    R(0) = 0;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x809F6090: daEnDosun_c::hitCallback_Rolling (vtable 0x80AE8268 + 0x110; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_hitCallback_Rolling(GM_CTX) {
    I2_FN(0x809F6090u);
    R(7) = R(3);
    LFS(0, R(4) + 84);
    LFS(1, R(4) + 116);
    FU(2) = FU(0) & ~0x8000000000000000ull;
    R(3) = gm_u32(R(5) + 4);
    FU(0) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(2));
    F(0) = frsp(F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        R(6) = 0x80AD0000u;
        LFS(0, F_0_FA48);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(3) + 4308);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 96);
                R(4) = R(7);
                R(5) = 0;
                R(12) = gm_u32(R(12) + 1012);
                ctx->ctr = R(12);
                { ctx->lr = 0x809F60F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = R(7);
    BL(0x809F6108u, hle__vf110__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    R(3) = 1;
}

/* 0x809F6120: daEnDosun_c::setDeathInfo_Quake (vtable 0x80AE8268 + 0x144; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_setDeathInfo_Quake(GM_CTX) {
    I2_FN(0x809F6120u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Y);
    LFS(0, R(3) + 212);
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + 208);
    FS(3, F(3) + F(0));
    LFS(0, F_5500);
    FS(1, F(2) + F(1));
    STFS(sp + 12, 3);
    STFS(sp + 8, 1);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = sp + 8;
        BL(0x809F6174u, SetVsHitEffect__15EffectManager_cFP7mVec3_c_800943D0);
    }
    NV_R(30, 0x80430000u);
    R(5) = R(31) + AC_POS_X;
    R(3) = gm_u32(ENEMYMNG_P);
    R(4) = gm_u32(R(3) + 340);
    BL(0x809F6188u, breakdownSE__11dEnemyMng_cFiRC7mVec3_c_800A7C60);
    R(3) = gm_u32(R(30) - 24816);
    R(4) = 0;
    BL(0x809F6194u, incQuakeComboCount__11dEnemyMng_cFi_800A7C00);
    R(4) = gm_u32(R(30) - 24816);
    R(3) = R(31) + 1296;
    R(4) = gm_u32(R(4) + 340);
    BL(0x809F61A4u, getQuakeScore__10dEnCombo_cCFi_8009F6F0);
    NV_R(30, 0x80AD0000u);
    { uint32_t ea_ = R(30) - 1416; R(5) = ld32(base, ea_); R(30) = ea_; }
    gm_set_u32(sp + 24, R(5));
    R(8) = 0x80430000u;
    R(0) = gm_u32(R(30) + 28);
    R(7) = 0x80430000u;
    gm_set_u32(sp + 52, R(0));
    R(6) = 0x80430000u;
    R(0) = gm_u32(R(30) + 12);
    R(4) = 1;
    R(10) = gm_u32(R(30) + 16);
    R(9) = gm_u32(R(30) + 24);
    R(5) = gm_u8(R(31) + 840);
    LFS(2, F_3_9);
    LFS(1, F_M4);
    LFS(0, F_M0_24375);
    gm_set_u32(sp + 36, R(0));
    LFS(3, sp + 24);
    R(0) = gm_u8(sp + 53);
    R(12) = gm_u32(R(30) + 4);
    R(11) = gm_u32(R(30) + 8);
    gm_set_u32(sp + 28, R(12));
    gm_set_u32(sp + 32, R(11));
    gm_set_u8(R(31) + 1074, (uint8_t)R(4));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(10));
    gm_set_u32(R(31) + 1064, R(3));
    gm_set_u32(R(31) + 1068, R(9));
    gm_set_u8(R(31) + 1072, (uint8_t)R(5));
    gm_set_u8(R(31) + 1073, (uint8_t)R(0));
    NV_R(31, gm_u32(sp + 60));
    NV_R(30, gm_u32(sp + 56));
    gm_set_u32(sp + 40, R(10));
    gm_set_u32(sp + 48, R(9));
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    gm_set_u32(sp + 44, R(3));
    gm_set_u8(sp + 52, (uint8_t)R(5));
}

/* 0x809F6260: daEnDosun_c::createIceActor (vtable 0x80AE8268 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_createIceActor(GM_CTX) {
    I2_FN(0x809F6260u);
    gptr sp = gm_frame_sp;
    R(7) = EN_RO_F990;
    R(0) = gm_u32(R(3) + 1488);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(3) + 176);
        R(0) = 0;
        LFS(0, R(7) + 268);
        LFS(5, R(3) + 180);
        FS(4, F(1) - F(0));
        LFS(3, R(3) + 172);
        LFS(2, R(7) + 272);
        LFS(1, R(7) + 276);
        LFS(0, R(7) + 280);
        STFS(sp + 32, 3);
        STFS(sp + 36, 4);
        STFS(sp + 40, 5);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
    } else {
        LFS(1, R(3) + 176);
        R(0) = 1;
        LFS(0, R(7) + 284);
        LFS(5, R(3) + 180);
        FS(4, F(1) - F(0));
        LFS(3, R(3) + 172);
        LFS(2, R(7) + 288);
        LFS(1, R(7) + 292);
        LFS(0, R(7) + 208);
        STFS(sp + 32, 3);
        STFS(sp + 36, 4);
        STFS(sp + 40, 5);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
    }
    R(6) = 0;
    gm_set_u32(sp + 48, R(6));
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    LFS(3, sp + 32);
    LFS(6, sp + 28);
    R(0) = R(0) | 0x104u;
    gm_set_u32(sp + 68, R(6));
    R(4) = sp + 44;
    LFS(5, sp + 24);
    R(5) = 1;
    gm_set_u32(sp + 64, R(6));
    R(3) = R(3) + 1156;
    LFS(4, sp + 20);
    gm_set_u32(sp + 60, R(6));
    LFS(1, sp + 40);
    gm_set_u32(sp + 56, R(6));
    LFS(2, sp + 36);
    gm_set_u32(sp + 52, R(6));
    LFS(0, R(7) + 184);
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 92, R(6));
    gm_set_u32(sp + 96, R(6));
    gm_set_u32(sp + 100, R(6));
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
    BL(0x809F63B8u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 44;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809F63D4u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809F63F0: setupBodyModel__11daEnDosun_cFv (the symbol's name) */
static void en_setupBodyModel__11daEnDosun_cFv(GM_CTX) {
    I2_FN(0x809F63F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EN_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809F6430u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 64;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 84;
    R(3) = R(3) + 4;
    BL(0x809F6448u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(29) + 1488);
    R(4) = R(31) + 48;
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809F6464u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 96;
    R(7) = 1;
    R(8) = 0;
    BL(0x809F6488u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809F6490u, hle_sub_80064BD0);
    R(0) = gm_u32(R(29) + 1488);
    R(4) = R(31) + 56;
    R(3) = R(29) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809F64A8u, hle_GetResAnmVis);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809F64CCu, setup__Q23m3d8anmVis_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmVisP12mAllocator_cPUi_80167C40);
    R(3) = R(29) + 1316;
    BL(0x809F64D4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 1;
    BL(0x809F64ECu, bind__Q23m3d8anmVis_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmVisb_80167D60);
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1348;
    LFS(1, F_0_FA48);
    R(4) = R(29) + 1412;
    BL(0x809F6500u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 1464);
    R(3) = R(29) + 1412;
    BL(0x809F650Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x809F6530: s_809F6530__11daEnDosun_cFv (the symbol's name) */
static void en_s_809F6530__11daEnDosun_cFv(GM_CTX) {
    I2_FN(0x809F6530u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    R(5) = sp + 24;
    R(6) = sp + 12;
    NV_R(31, EN_RO_F990);
    R(7) = sp + 8;
    NV_R(30, 0);
    NV_R(29, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    R(3) = 0x80430000u;
    STFS(sp + 16, 0);
    R(3) = gm_u32(R(3) - 24320);
    STFS(sp + 20, 1);
    R(8) = gm_u8(R(29) + 911);
    BL(0x809F6588u, queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi_800EB930);
    R(0) = (int8_t)R(3);
    if (CMPS(R(0), 1) == 0) {
        NV_R(30, R(30) | 0x1u);
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25136);
    R(3) = R(3) + 0x90000u;
    R(0) = gm_u8(R(3) + 44);
    if (CMPU(R(0), 0x3u) == 0) {
        LFS(1, R(3) - 316);
        NV_R(30, R(30) | 0x2u);
    }
    if (CMPS(R(30), 2) == 0) {
        STFS(sp + 12, 1);
    } else {
        if (CMPS(R(30), 3) == 0) {
            LFS(0, sp + 12);
            if (wm_fle(GM_PASS, 0, 1)) {
                STFS(sp + 12, 1);
            }
        }
    }
    if (CMPS(R(30), 0) == 0) {
        return;
    }
    LFS(0, R(29) + AC_LAST_POS_Y);
    LFS(1, sp + 12);
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(29) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) skip_1 = 1;
    }
    if (!skip_1) {
        LFS(0, R(29) + AC_POS_Y);
        LFS(1, sp + 12);
        if (!wm_fle(GM_PASS, 0, 1)) {
            return;
        }
        LFS(0, R(29) + AC_LAST_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
    }
    R(0) = gm_u32(R(29) + 1488);
    LFS(1, R(31) + 296);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(4, R(31) + 300);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 208);
        LFS(4, R(31) + 304);
    }
    LFS(2, R(29) + AC_SPEED_X);
    LFS(0, R(31) + 184);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(4) ^ 0x8000000000000000ull;
    }
    LFS(0, R(29) + AC_POS_X);
    R(3) = R(29);
    LFS(3, sp + 12);
    R(4) = sp + 32;
    FS(2, F(0) + F(4));
    LFS(0, R(31) + 308);
    STFS(sp + 36, 3);
    STFS(sp + 32, 2);
    STFS(sp + 40, 0);
    BL(0x809F6684u, _vfCC__13dStageActor_cFP7Point2df_80065DC0);
}

/* 0x809F66A0: spawnEffects__11daEnDosun_cFv (the symbol's name) */
static void en_spawnEffects__11daEnDosun_cFv(GM_CTX) {
    I2_FN(0x809F66A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, F_5500);
    NV_R(31, EN_PROFILE);
    NV_R(30, R(3));
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 0);
    R(0) = gm_u32(R(3) + 1488);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(31) + 92;
        LFS(0, F_0_6);
        R(5) = sp + 20;
        STFS(sp + 8, 0);
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        BL(0x809F6714u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = R(30) + 492;
        BL(0x809F671Cu, getFootAttr__5dBc_cFv_80070720);
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0xCu) == 0) {
            R(3) = R(31) + 112;
            R(5) = sp + 20;
            R(7) = sp + 8;
            R(4) = 0;
            R(6) = 0;
            BL(0x809F6740u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            return;
        }
        R(3) = R(31) + 136;
        R(5) = sp + 20;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x809F675Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        return;
    }
    R(3) = R(31) + 92;
    R(5) = sp + 20;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809F6778u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(31) + 152;
    R(5) = sp + 20;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809F6790u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(31) + 172;
    R(5) = sp + 20;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809F67A8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(30) + 492;
    BL(0x809F67B0u, getFootAttr__5dBc_cFv_80070720);
    R(0) = R(3) & 0xFFFFu;
    if (CMPU(R(0), 0xCu) == 0) {
        R(3) = R(31) + 112;
        R(5) = sp + 20;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x809F67D4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        return;
    }
    R(3) = R(31) + 136;
    R(5) = sp + 20;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809F67F0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x809F6810: daEnDosun_c::allEnemyDeathEffSet (vtable 0x80AE8268 + 0xB0) */
static void en_allEnemyDeathEffSet(GM_CTX) {
    I2_FN(0x809F6810u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x809F6830u, hle_Actor_GetVec3WithValuesAdded);
    R(0) = gm_u32(R(31) + 1488);
    if (CMPS(R(0), 0) == 0) {
        R(5) = sp + 8;
        R(3) = EN_DATA_8258;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x809F6858u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x809F6870: daEnDosun_c::initializeState_UpWait (its StateID's, sinit) */
static void en_initializeState_UpWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 1488);
    R(4) = 0;
    gm_set_u8(R(3) + 1500, (uint8_t)R(4));
    if (CMPU(R(0), 0x1u) != 0) return;
    R(4) = 0x11800000u;
    R(0) = R(4) + 16641;
    gm_set_u32(R(3) + 1468, R(0));
}

/* 0x809F68A0: daEnDosun_c::finalizeState_UpWait (its StateID's, sinit) */
static void en_finalizeState_UpWait(GM_CTX) {
    return;
}

/* 0x809F68B0: daEnDosun_c::executeState_UpWait (its StateID's, sinit) */
static void en_executeState_UpWait(GM_CTX) {
    I2_FN(0x809F68B0u);
    NV_R(31, EN_RO_F990);
    NV_R(30, R(3));
    R(4) = gm_u8(R(3) + 1500);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u8(R(3) + 1500, (uint8_t)R(0));
        return;
    }
    R(0) = gm_u32(R(3) + 1488);
    R(4) = R(31) + 320;
    LFS(2, R(31) + 328);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(4) + R(0));
    BL(0x809F6900u, CheckIfPlayerBelow__5dEn_cFff_800978C0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_DOWNMOVEWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809F6924u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(31) + 184);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
}

/* 0x809F6950: daEnDosun_c::initializeState_DownMoveWait (its StateID's, sinit) */
static void en_initializeState_DownMoveWait(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(0) = 1;
    gm_set_u8(R(3) + 1464, (uint8_t)R(0));
    R(4) = R(3) + 1412;
    LFS(1, F_0_5);
    R(3) = R(3) + 1348;
    hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf(ctx, base); return;
}

/* 0x809F6970: daEnDosun_c::finalizeState_DownMoveWait (its StateID's, sinit) */
static void en_finalizeState_DownMoveWait(GM_CTX) {
    return;
}

/* 0x809F6980: daEnDosun_c::executeState_DownMoveWait (its StateID's, sinit) */
static void en_executeState_DownMoveWait(GM_CTX) {
    I2_FN(0x809F6980u);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x809F699Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_PURUMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809F69C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1412);
    R(3) = R(31) + 1412;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809F69D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809F69F0: daEnDosun_c::initializeState_PuruMove (its StateID's, sinit) */
static void en_initializeState_PuruMove(GM_CTX) {
    R(4) = 8;
    R(0) = 0;
    st16(base, (R(3) + 1496), R(4));
    st16(base, (R(3) + 1498), R(0));
}

/* 0x809F6A10: daEnDosun_c::finalizeState_PuruMove (its StateID's, sinit) */
static void en_finalizeState_PuruMove(GM_CTX) {
    return;
}

/* 0x809F6A20: daEnDosun_c::executeState_PuruMove (its StateID's, sinit) */
static void en_executeState_PuruMove(GM_CTX) {
    R(4) = ld16(base, (R(3) + 1496));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 1496), R(0));
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if ((CR_BIT(ctx, 2))) return;
        R(0) = ld16(base, (R(3) + 1498));
        R(4) = EN_RO_FAE0;
        R(0) = R(0) ^ 0x1u;
        st16(base, (R(3) + 1498), R(0));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(4) + R(0));
        STFS(R(3) + 1484, 0);
        return;
    }
    R(5) = 0x80AD0000u;
    LFS(0, F_0_FA48);
    R(4) = EN_SID_DOWNMOVE;
    STFS(R(3) + 1484, 0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809F6A84: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_f6a84(GM_CTX) {
    return;
}

/* 0x809F6A90: daEnDosun_c::initializeState_DownMove_Kameck (its StateID's, sinit) */
static void en_initializeState_DownMove_Kameck(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(0) = 1;
    gm_set_u8(R(3) + 1464, (uint8_t)R(0));
    R(4) = R(3) + 1412;
    LFS(1, F_0_5);
    R(3) = R(3) + 1348;
    hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf(ctx, base); return;
}

/* 0x809F6AB0: daEnDosun_c::finalizeState_DownMove_Kameck (its StateID's, sinit) */
static void en_finalizeState_DownMove_Kameck(GM_CTX) {
    return;
}

/* 0x809F6AC0: daEnDosun_c::executeState_DownMove_Kameck (its StateID's, sinit) */
static void en_executeState_DownMove_Kameck(GM_CTX) {
    I2_FN(0x809F6AC0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x809F6ADCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_DOWNMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809F6B00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1412);
    R(3) = R(31) + 1412;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809F6B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809F6B30: daEnDosun_c::initializeState_DownMove (its StateID's, sinit) */
static void en_initializeState_DownMove(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_FA48);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x809F6B40: daEnDosun_c::finalizeState_DownMove (its StateID's, sinit) */
static void en_finalizeState_DownMove(GM_CTX) {
    return;
}

/* 0x809F6B50: daEnDosun_c::executeState_DownMove (its StateID's, sinit) */
static void en_executeState_DownMove(GM_CTX) {
    I2_FN(0x809F6B50u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x809F6B6Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809F6B74u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30) + 492;
    BL(0x809F6B7Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = gm_u32(R(30) + 1492);
    if (CMPS(R(0), 1) == 0) {
        R(0) = R(3) & 0x8000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            LFS(0, F_0_FA48);
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(0) = gm_u32(R(30) + 1492);
    if (CMPS(R(0), 2) == 0) {
        R(3) = R(3) | 0x400000u;
    }
    R(0) = R(3) & 0x400000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        R(0) = 1;
        LFS(0, F_0_FA48);
        R(3) = 0x80430000u;
        gm_set_u32(R(30) + 1468, R(0));
        R(4) = 0;
        R(5) = 1;
        R(6) = 0;
        STFS(R(30) + AC_SPEED_Y, 0);
        R(7) = 0;
        R(3) = gm_u32(R(3) - 24568);
        BL(0x809F6BECu, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
        R(3) = R(30) + 492;
        BL(0x809F6BF4u, clear2__14collisionMgr_cFv_8006D000);
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_DOWNWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809F6C14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0x80AD0000u;
        R(0) = 64;
        LFS(0, F_0_FA48);
        R(3) = 0x80430000u;
        gm_set_u8(R(30) + 1500, (uint8_t)R(0));
        R(4) = 0;
        R(5) = 1;
        R(6) = 0;
        STFS(R(30) + AC_SPEED_Y, 0);
        R(7) = 0;
        R(3) = gm_u32(R(3) - 24568);
        BL(0x809F6C44u, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
    }
    R(3) = R(30);
    BL(0x809F6C4Cu, hle_spawnEffects__11daEnDosun_cFv);
    R(0) = gm_u32(R(30) + 1488);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(30) + AC_POS_X;
        BL(0x809F6C6Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 529;
        R(6) = 0;
        BL(0x809F6C80u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        return;
    }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x809F6C98u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 530;
    R(6) = 0;
    BL(0x809F6CACu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809F6CD0: daEnDosun_c::initializeState_DownWait (its StateID's, sinit) */
static void en_initializeState_DownWait(GM_CTX) {
    return;
}

/* 0x809F6CE0: daEnDosun_c::finalizeState_DownWait (its StateID's, sinit) */
static void en_finalizeState_DownWait(GM_CTX) {
    return;
}

/* 0x809F6CF0: daEnDosun_c::executeState_DownWait (its StateID's, sinit) */
static void en_executeState_DownWait(GM_CTX) {
    I2_FN(0x809F6CF0u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 1500);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int skip_2 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u8(R(3) + 1500, (uint8_t)R(0));
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x20u) != 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            R(0) = 3;
            gm_set_u8(R(3) + 1464, (uint8_t)R(0));
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = EN_SID_UPMOVE;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F6D48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1412);
    R(3) = R(31) + 1412;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809F6D5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809F6D70: daEnDosun_c::initializeState_UpMove (its StateID's, sinit) */
static void en_initializeState_UpMove(GM_CTX) {
    R(3) = R(3) + 492;
    clear2__14collisionMgr_cFv_8006D000(ctx, base); return;
}

/* 0x809F6D80: daEnDosun_c::finalizeState_UpMove (its StateID's, sinit) */
static void en_finalizeState_UpMove(GM_CTX) {
    return;
}

/* 0x809F6D90: daEnDosun_c::executeState_UpMove (its StateID's, sinit) */
static void en_executeState_UpMove(GM_CTX) {
    I2_FN(0x809F6D90u);
    R(4) = 0x80AD0000u;
    LFS(0, F_0_875);
    NV_R(31, R(3));
    STFS(R(3) + AC_SPEED_Y, 0);
    BL(0x809F6DB4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x809F6DC0u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_UPWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809F6DE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 12;
        gm_set_u8(R(31) + 1500, (uint8_t)R(0));
    }
}

/* 0x809F6E00: daEnDosun_c::initializeState_DieFall (vtable 0x80AE8268 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_initializeState_DieFall(GM_CTX) {
    I2_FN(0x809F6E00u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_F990);
    NV_R(29, R(3));
    BL(0x809F6E28u, hle_dieFall_Begin__5dEn_cFv);
    R(0) = gm_u32(R(29) + 1488);
    R(3) = 0;
    st16(base, (R(29) + AC_ANGLE_X), R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    st16(base, (R(29) + AC_ANGLE_Y), R(3));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(29) + AC_POS_X;
        BL(0x809F6E54u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 16;
        R(4) = 527;
        R(6) = 0;
        BL(0x809F6E68u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(29) + AC_POS_X;
        BL(0x809F6E80u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 528;
        R(6) = 0;
        BL(0x809F6E94u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(3) = R(29) + 328;
    BL(0x809F6E9Cu, hle_removeFromList__13ActivePhysicsFv);
    R(0) = gm_u32(R(29) + 1488);
    LFS(0, R(31) + 348);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(29) + AC_POS_Z, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 216);
        STFS(R(29) + AC_ACCEL_Y, 0);
    } else {
        LFS(0, R(31) + 352);
        STFS(R(29) + AC_ACCEL_Y, 0);
    }
    LFS(1, R(31) + 212);
    R(0) = 13;
    LFS(0, R(31) + 356);
    STFS(R(29) + AC_SPEED_MAX_Y, 1);
    STFS(R(29) + AC_SPEED_Y, 0);
    st16(base, (R(29) + 1280), R(0));
}

/* 0x809F6F00: daEnDosun_c::finalizeState_DieFall (vtable 0x80AE8268 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_finalizeState_DieFall(GM_CTX) {
    return;
}

/* 0x809F6F10: daEnDosun_c::executeState_DieFall (vtable 0x80AE8268 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_executeState_DieFall(GM_CTX) {
    I2_FN(0x809F6F10u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1113);
    if (CMPS(R(0), 0) != 0) {
        R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = EN_RO_FAF8;
        R(6) = (int16_t)ld16(base, (R(3) + 260));
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        R(4) = (int16_t)ld16(base, (R(4) + R(5)));
        R(6) = R(6) + 128;
        st16(base, (R(3) + 260), R(6));
        R(0) = R(0) - R(4);
        st16(base, (R(3) + 258), R(0));
    } else {
        R(6) = (int16_t)ld16(base, (R(3) + 260));
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(5) = (int16_t)ld16(base, (R(3) + 258));
        R(4) = EN_RO_FAF8;
        R(6) = R(6) - 128;
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        st16(base, (R(3) + 260), R(6));
        R(0) = R(5) + R(0);
        st16(base, (R(3) + 258), R(0));
    }
    R(3) = R(31);
    BL(0x809F6F8Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809F6F94u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 1113);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(31) + 1504);
            R(3) = EN_RO_FB00;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(0));
            STFS(R(31) + 1508, 0);
        } else {
            R(0) = gm_u32(R(31) + 1504);
            R(3) = EN_RO_FB00;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(0));
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(31) + 1508, 0);
        }
        R(3) = gm_u32(R(31) + 1504);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 1504, R(0));
        if (CMPS(R(0), 12) >= 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 1504, R(0));
        }
    }
    R(3) = R(31);
    BL(0x809F7008u, hle_s_809F6530__11daEnDosun_cFv);
}

/* 0x809F7020: daEnDosun_c::initializeState_Ice (vtable 0x80AE8268 + 0x1FC; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_initializeState_Ice(GM_CTX) {
    I2_FN(0x809F7020u);
    NV_R(31, R(3));
    BL(0x809F7038u, hle_ice_Begin__5dEn_cFv);
    R(0) = gm_u32(R(31) + 1488);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = 60;
        gm_set_u32(R(31) + 1160, R(0));
        gm_set_u32(R(31) + 1164, R(0));
    } else {
        R(0) = 150;
        gm_set_u32(R(31) + 1160, R(0));
        gm_set_u32(R(31) + 1164, R(0));
    }
}

/* 0x809F7080: daEnDosun_c::finalizeState_Ice (vtable 0x80AE8268 + 0x204; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_finalizeState_Ice(GM_CTX) {
    hle_ice_End__5dEn_cFv(ctx, base); return;
}

/* 0x809F7090: daEnDosun_c::executeState_Ice (vtable 0x80AE8268 + 0x200; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_executeState_Ice(GM_CTX) {
    hle_ice_Execute__5dEn_cFv(ctx, base); return;
}

/* 0x809F70A0: daEnDosun_c::hitCallback_Shell (vtable 0x80AE8268 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_hitCallback_Shell(GM_CTX) {
    R(3) = 0;
}

/* 0x809F70B0: daEnDosun_c::hitCallback_Ice (vtable 0x80AE8268 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_hitCallback_Ice(GM_CTX) {
    I2_FN(0x809F70B0u);
    BL(0x809F70C0u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x809F70E0: daEnDosun_c::hitCallback_Fire (vtable 0x80AE8268 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_hitCallback_Fire(GM_CTX) {
    I2_FN(0x809F70E0u);
    BL(0x809F70F0u, fn_80097E50);
    R(3) = 1;
}

/* 0x809F7110: daEnDosun_c::block_hit_init (vtable 0x80AE8268 + 0x64) */
static void en_block_hit_init(GM_CTX) {
    return;
}

/* 0x809F7120: daEnDosun_c::hitCallback_HipAttk (vtable 0x80AE8268 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x809F7130: daEnDosun_c::hitCallback_Spin (vtable 0x80AE8268 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x809F7140: daEnDosun_c::dtor (vtable 0x80AE8268 + 0x48) */
static void en_dtor(GM_CTX) {
    I2_FN(0x809F7140u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809F7174u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809F7180u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809F718Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809F7198u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809F71A8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809F71D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void en_sinit(GM_CTX) {
    I2_FN(0x809F71D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 368;
    NV_R(29, EN_PROFILE);
    R(3) = R(29) + 872;
    NV_R(26, gm_u32(R(29) + 872));
    R(6) = R(29) + 884;
    R(5) = R(29) + 896;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EN_BSS_4380);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1196;
    R(10) = gm_u32(R(29) + 884);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 896);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 296, R(26));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x809F7254u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 320));
    NV_R(31, EN_DATA_8798);
    R(12) = gm_u32(sp + 324);
    NV_R(30, 0x809F0000u);
    R(11) = gm_u32(sp + 328);
    R(4) = R(30) + 30944;
    R(10) = gm_u32(sp + 308);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x809F72BCu, __register_global_object_809A2E40);
    R(3) = R(29) + 908;
    R(6) = R(29) + 920;
    R(5) = R(29) + 932;
    NV_R(26, gm_u32(R(29) + 908));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1224;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 920);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 932);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 260, R(26));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x809F731Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(30) + 30944;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x809F7378u, __register_global_object_809A2E40);
    R(3) = R(29) + 944;
    R(6) = R(29) + 956;
    R(5) = R(29) + 968;
    NV_R(26, gm_u32(R(29) + 944));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1260;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 956);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 968);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 224, R(26));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x809F73D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(30) + 30944;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x809F7434u, __register_global_object_809A2E40);
    R(3) = R(29) + 980;
    R(6) = R(29) + 992;
    R(5) = R(29) + 1004;
    NV_R(26, gm_u32(R(29) + 980));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1292;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 992);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1004);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x809F7494u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(30) + 30944;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 208, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809F74F0u, __register_global_object_809A2E40);
    R(3) = R(29) + 1016;
    R(6) = R(29) + 1028;
    R(5) = R(29) + 1040;
    NV_R(26, gm_u32(R(29) + 1016));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1332;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1028);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1040);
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
    BL(0x809F7550u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(30) + 30944;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 272, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809F75ACu, __register_global_object_809A2E40);
    R(3) = R(29) + 1052;
    R(6) = R(29) + 1064;
    R(5) = R(29) + 1076;
    NV_R(26, gm_u32(R(29) + 1052));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1364;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1064);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1076);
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
    BL(0x809F760Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) + 30944;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 336, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809F7668u, __register_global_object_809A2E40);
    R(3) = R(29) + 1088;
    R(6) = R(29) + 1100;
    R(5) = R(29) + 1112;
    NV_R(26, gm_u32(R(29) + 1088));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1396;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1100);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1112);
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
    BL(0x809F76C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) + 30944;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 400, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809F7724u, __register_global_object_809A2E40);
    R(5) = R(29) + 1124;
    R(4) = R(29) + 1136;
    R(3) = R(29) + 1148;
    R(11) = gm_u32(R(29) + 1124);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1424);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1136);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1148);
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
    BL(0x809F7780u, hle_fn_3_54BE0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x809F7790u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EN_DATA_8764);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x809F0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) + 31040;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 448;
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
    gm_set_u32(R(28) + 460, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x809F77FCu, __register_global_object_809A2E40);
    R(5) = R(29) + 1160;
    R(4) = R(29) + 1172;
    R(3) = R(29) + 1184;
    R(11) = gm_u32(R(29) + 1160);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1456);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1172);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1184);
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
    BL(0x809F7858u, hle_fn_3_54BD0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 524;
    BL(0x809F7868u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 524;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 31040;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 512;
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
    gm_set_u32(R(28) + 524, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x809F78C8u, __register_global_object_809A2E40);
    R(11) = sp + 368;
}

/* 0x809F79A0: not read further (by use): no calls */
static void en_f79a0(GM_CTX) {
    R(3) = D_80358004;
}

/* 0x809F79B0: not read further (by use): no calls */
static void en_f79b0(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809F7CA0: the profile's build (EN_EATJUGEM): new daEnEatJugem_c, its constructor inlined (the vtable 0x80AE8800) */
static void ee_build(GM_CTX) {
    I2_FN(0x809F7CA0u);
    R(3) = 1520;
    BL(0x809F7CBCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F7CCCu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = EE_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809F7CE0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809F7CF0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x809F7CFCu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EE_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x809F7D30: daEnEatJugem_c::create (vtable 0x80AE8800 + 0x8) */
static void ee_create(GM_CTX) {
    I2_FN(0x809F7D30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809F7D48u, hle_fn_3_55130);
    R(3) = 0x80AD0000u;
    R(0) = 2;
    LFS(0, F_1_FB40);
    gm_set_u8(R(31) + 877, (uint8_t)R(0));
    R(3) = R(31);
    R(4) = D_80358084;
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809F7D80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809F7DA0: daEnEatJugem_c::execute (vtable 0x80AE8800 + 0x20) */
static void ee_execute(GM_CTX) {
    I2_FN(0x809F7DA0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809F7DBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809F7DD0: daEnEatJugem_c::draw (vtable 0x80AE8800 + 0x2C) */
static void ee_draw(GM_CTX) {
    I2_FN(0x809F7DD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + AC_SCALE_Z);
    LFS(4, R(3) + AC_SCALE_Y);
    LFS(5, R(3) + AC_SCALE_X);
    STFS(sp + 28, 5);
    STFS(sp + 32, 4);
    STFS(sp + 36, 0);
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = R(3) + 1468;
    STFS(sp + 40, 1);
    STFS(sp + 44, 2);
    STFS(sp + 48, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x809F7E34u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 1468;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809F7E48u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 1468;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809F7E5Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 1468;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809F7E70u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1468;
    BL(0x809F7E7Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = sp + 28;
    BL(0x809F7E88u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809F7E94u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809F7EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x809F7EC0: daEnEatJugem_c::doDelete (vtable 0x80AE8800 + 0x14) */
static void ee_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809F7ED0: daEnEatJugem_c::initializeState_EatOut (vtable 0x80AE8800 + 0x1E4; the slot's name from NSMBW-Decomp's dEn_c) */
static void ee_initializeState_EatOut(GM_CTX) {
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x809F7EE0: daEnEatJugem_c::finalizeState_EatOut (vtable 0x80AE8800 + 0x1EC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ee_finalizeState_EatOut(GM_CTX) {
    return;
}

/* 0x809F7EF0: daEnEatJugem_c::executeState_EatOut (vtable 0x80AE8800 + 0x1E8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ee_executeState_EatOut(GM_CTX) {
    return;
}

/* 0x809F7F00: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ee_createModel_7f00(GM_CTX) {
    I2_FN(0x809F7F00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EE_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809F7F40u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 16;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x809F7F58u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) + 32;
    BL(0x809F7F68u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 20;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809F7F8Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809F7F94u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 40;
    BL(0x809F7FA0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 16;
    gm_set_u32(sp + 16, R(30));
    R(5) = sp + 12;
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809F7FC4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 8, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x809F7FDCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, F_1_FB40);
    R(4) = R(29) + 1412;
    BL(0x809F7FF0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x809F8010: daEnEatJugem_c::dtor (vtable 0x80AE8800 + 0x48) */
static void ee_dtor(GM_CTX) {
    I2_FN(0x809F8010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809F8044u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809F8050u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809F805Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809F8068u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809F8078u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809F80A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ee_sinit(GM_CTX) {
    I2_FN(0x809F80A0u);
    gptr sp = gm_frame_sp;
    R(12) = EE_PROFILE;
    R(5) = R(12) + 712;
    R(4) = R(12) + 724;
    R(3) = R(12) + 736;
    NV_R(30, R(12) + 748);
    R(11) = gm_u32(R(12) + 712);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 724);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 736);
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
    BL(0x809F8120u, hle_fn_3_554C0);
    NV_R(29, 0x80B10000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 17868;
    BL(0x809F8134u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 17868;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EE_DATA_8ADC;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_809F8230;
    R(8) = gm_u32(sp + 8);
    R(5) = EE_BSS_45C0;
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
    gm_set_u32(R(29) + 17868, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809F81A4u, __register_global_object_809A2E40);
}

/* 0x809F8290: not read further (by use): no calls */
static void ee_f8290(GM_CTX) {
    R(3) = D_80358104;
}

/* 0x809F8580: the profile's build (EN_ENV): new daEnEnv_c, its constructor inlined (the vtable 0x80AE8B68) */
static void ene_build(GM_CTX) {
    I2_FN(0x809F8580u);
    R(3) = 1352;
    BL(0x809F8598u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F85A8u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = ENE_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809F85BCu, __ct__16dHeapAllocator_cFv_80069020);
    }
    R(3) = R(31);
}

/* 0x809F85E0: daEnEnv_c::create (vtable 0x80AE8B68 + 0x8) */
static void ene_create(GM_CTX) {
    I2_FN(0x809F85E0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        R(4) = 0x80AD0000u;
        LFS(1, F_0_FB48);
        LFS(0, F_M1000);
        R(3) = ENE_DATA_8B54;
        STFS(sp + 8, 1);
        R(5) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        STFS(sp + 12, 1);
        R(7) = 0;
        STFS(sp + 16, 0);
        BL(0x809F8630u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
    R(3) = 1;
}

/* 0x809F8650: daEnEnv_c::execute (vtable 0x80AE8B68 + 0x20) */
static void ene_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x809F8660: daEnEnv_c::draw (vtable 0x80AE8B68 + 0x2C) */
static void ene_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809F8670: daEnEnv_c::doDelete (vtable 0x80AE8B68 + 0x14) */
static void ene_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809F8680: daEnEnv_c::dtor (vtable 0x80AE8B68 + 0x48) */
static void ene_dtor(GM_CTX) {
    I2_FN(0x809F8680u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1316;
        BL(0x809F86B0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809F86BCu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809F86CCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809F86F0: the profile's build (EN_FIREBROS): new daEnFirebros_c, its constructor inlined (the vtable 0x80AE8DF4) */
static void ef_build(GM_CTX) {
    I2_FN(0x809F86F0u);
    R(3) = 2128;
    BL(0x809F8710u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F8720u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = D_80302414;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809F8734u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809F8744u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x809F8750u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EF_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x809F877Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        NV_R(29, R(30) + 1828);
        R(4) = D_80302738;
        gm_set_u32(R(30) + 1512, R(31));
        R(3) = R(29);
        st16(base, (R(30) + 1796), R(31));
        st16(base, (R(30) + 1798), R(31));
        gm_set_u32(R(30) + 1816, R(31));
        gm_set_u32(R(30) + 1820, R(4));
        gm_set_u32(R(30) + 1824, R(30));
        BL(0x809F87B4u, hle___ct__Q23EGG6EffectFv);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = EF_VTABLE;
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

/* 0x809F8810: not read further (by use): no calls; fields + 176, + 792, + 796 */
static void ef_f8810(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80AD0000u;
    R(6) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(5) = 0x80AD0000u;
    LFS(2, F_16);
    LFS(3, R(6) + 60);
    LFS(4, R(6) + 68);
    FS(0, F(3) - F(2));
    LFS(1, R(3) + AC_POS_Y);
    FS(7, F(3) - F(4));
    LFS(5, R(6) + 56);
    LFS(6, R(6) + 64);
    LFS(4, F_2);
    LFS(3, R(3) + 796);
    cr_fcmp(ctx, 0, F(1), F(0));
    FS(6, F(5) + F(6));
    LFS(8, R(3) + 792);
    FS(0, F(4) * F(3));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    FS(1, F(1) + F(0));
    FS(0, F(7) - F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(3) + 172);
    FS(0, F(1) + F(8));
    cr_fcmp(ctx, 0, F(0), F(5));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    FS(0, F(1) - F(8));
    cr_fcmp(ctx, 0, F(0), F(6));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 2) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x809F88B0: not read further (by use): no calls; fields + 1812 */
static void ef_f88b0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1812);
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = EF_RO_FB58;
    LFS(0, F_0_FB60);
    LFS(1, R(5) + R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x809F88E0: not read further (by use): calls rndInt__8dGameComFUl */
static void ef_f88e0(GM_CTX) {
    I2_FN(0x809F88E0u);
    NV_R(31, R(3));
    R(3) = 8;
    BL(0x809F88FCu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = EF_RO_FB68;
    R(3) = gm_u32(R(4) + R(0));
    R(0) = R(3) + 60;
    gm_set_u32(R(31) + 1760, R(0));
}

/* 0x809F8930: not read further (by use): calls rndInt__8dGameComFUl */
static void ef_f8930(GM_CTX) {
    I2_FN(0x809F8930u);
    NV_R(31, R(3));
    R(3) = 7;
    BL(0x809F894Cu, rndInt__8dGameComFUl_800B2EE0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_3_5);
        STFS(R(31) + AC_SPEED_Y, 0);
    } else {
        R(3) = 0x80AD0000u;
        LFS(0, F_2_5);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x809F8990: not read further (by use): calls fn_8016F130, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 840 */
static void ef_f8990(GM_CTX) {
    I2_FN(0x809F8990u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1516;
    BL(0x809F89B0u, hle_fn_8016F130);
    R(0) = gm_u8(R(31) + 840);
    R(5) = sp + 8;
    R(3) = 107;
    R(6) = 0;
    R(4) = R(0) & 0x1u;
    R(7) = 0;
    BL(0x809F89CCu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x809F89E0: (empty; no StateID or vtable here refers to it) (by use) */
static void ef_noop_f89e0(GM_CTX) {
    return;
}

/* 0x809F89F0: (empty; no StateID or vtable here refers to it) (by use) */
static void ef_noop_f89f0(GM_CTX) {
    return;
}

/* 0x809F8A00: (empty; no StateID or vtable here refers to it) (by use) */
static void ef_noop_f8a00(GM_CTX) {
    return;
}

/* 0x809F8A10: (empty; no StateID or vtable here refers to it) (by use) */
static void ef_noop_f8a10(GM_CTX) {
    return;
}

/* 0x809F8A20: not read further (by use): no calls */
static void ef_f8a20(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_FB60);
    STFS(R(3) + 0, 0);
    STFS(R(3) + FB_PARAM, 0);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x809F8A40: not read further (by use): no calls */
static void ef_f8a40(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, F_0_FB60);
}

/* 0x809F8A50: not read further (by use): no calls */
static void ef_f8a50(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, F_25);
}

/* 0x809F8A60: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul, ef_f8990 (by use) */
static void ef_playSound_8a60(GM_CTX) {
    I2_FN(0x809F8A60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x809F8A8Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 490;
    R(6) = 0;
    BL(0x809F8AA0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = R(30);
    BL(0x809F8AA8u, hle_fn_3_55BC0);
}

/* 0x809F8AC0: not read further (by use): calls rndInt__8dGameComFUl */
static void ef_f8ac0(GM_CTX) {
    I2_FN(0x809F8AC0u);
    NV_R(31, R(3));
    R(3) = 110;
    BL(0x809F8ADCu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = R(3) + 10;
    gm_set_u32(R(31) + 1756, R(0));
}

/* 0x809F8B00: not read further (by use): no calls */
static void ef_f8b00(GM_CTX) {
    R(3) = 1;
}

/* 0x809F8B10: daEnFirebros_c::dtor (vtable 0x80AE8DF4 + 0x48) */
static void ef_dtor(GM_CTX) {
    I2_FN(0x809F8B10u);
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
        { uint32_t a_ = R(3); R(31) = a_ + 0x724u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x809F8B58u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x809F8B6Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1472;
        R(4) = -1;
        BL(0x809F8B78u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809F8B88u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x809F8B94u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x809F8BA0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x809F8BACu, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809F8BBCu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809F8BE0: the profile's build (EN_FIREBAR): new daEnFireBar_c, its constructor inlined (the vtable 0x80AE9188) */
static void enf_build(GM_CTX) {
    I2_FN(0x809F8BE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 9360;
    BL(0x809F8BFCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F8C0Cu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = ENF_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809F8C20u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x809F8C30u, hle_fn_8016A2F0);
        R(3) = R(29) + 1360;
        R(6) = 164;
        R(4) = ACTIVEPHYSICS___CT;
        R(5) = ACTIVEPHYSICS___DT;
        R(7) = 40;
        BL(0x809F8C50u, __construct_array_802DC9A0);
        R(3) = R(29) + 7920;
        R(6) = 12;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(7) = 40;
        BL(0x809F8C70u, __construct_array_802DC9A0);
        NV_R(27, R(29) + 8400);
        R(3) = R(27);
        BL(0x809F8C7Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 276, R(30));
        NV_R(31, D_8032989C);
        R(3) = R(27);
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(27) + 0, R(31));
        R(12) = gm_u32(R(27) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F8CB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(28, R(27) + 312);
        R(3) = R(28);
        BL(0x809F8CC0u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 276, R(30));
        R(3) = R(28);
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(28) + 0, R(31));
        R(12) = gm_u32(R(28) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F8CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(28, R(27) + 624);
        R(3) = R(28);
        BL(0x809F8CFCu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 276, R(30));
        R(3) = R(28);
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(28) + 0, R(31));
        R(12) = gm_u32(R(28) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F8D2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x809F8D50: daEnFireBar_c::create (vtable 0x80AE9188 + 0x8) */
static void enf_create(GM_CTX) {
    I2_FN(0x809F8D50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u32(R(3) + FB_PARAM);
    NV_R(31, 0x80AD0000u);
    NV_R(25, R(3));
    R(6) = R(0) & 0xFu;
    R(5) = rotl32(R(0), 28) & 0x1u;
    { uint32_t s_ = R(5) & 63; R(4) = s_ > 31 ? 0 : R(6) << s_; }
    R(0) = rotl32(R(0), 12) & 0x1u;
    R(4) = R(4) + 1;
    st16(base, (R(3) + 9348), R(6));
    NV_R(31, R(31) - 1128);
    st16(base, (R(3) + 9350), R(5));
    gm_set_u32(R(3) + 9336, R(4));
    gm_set_u32(R(3) + 9340, R(0));
    BL(0x809F8DB4u, hle_fn_3_563B0);
    R(5) = 0x80430000u;
    LFS(0, R(31) + 52);
    R(4) = gm_u32(R(25) + FB_PARAM);
    LFS(2, R(31) + 48);
    R(6) = 0x80430000u;
    LFS(1, F_80);
    R(0) = rotl32(R(4), 18) & 0x4u;
    LFS(3, F_256);
    R(3) = D_8042BB20;
    FS(2, F(2) + F(1));
    LFS(1, R(3) + R(0));
    LFS(4, R(31) + 44);
    R(4) = rotl32(R(4), 16) & 0x1u;
    R(0) = 0;
    STFS(R(25) + 800, 4);
    STFS(R(25) + 804, 4);
    R(3) = R(25);
    STFS(sp + 16, 3);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 2);
    STFS(R(25) + 824, 3);
    STFS(R(25) + 828, 3);
    STFS(R(25) + 832, 2);
    STFS(R(25) + 836, 2);
    gm_set_u8(R(25) + 913, (uint8_t)R(4));
    STFS(R(25) + AC_POS_Z, 1);
    st16(base, (R(25) + 9344), R(0));
    STFS(R(25) + AC_SCALE_X, 0);
    STFS(R(25) + AC_SCALE_Y, 0);
    STFS(R(25) + AC_SCALE_Z, 0);
    BL(0x809F8E38u, hle_fn_3_56380);
    R(0) = ld16(base, (R(25) + 9350));
    NV_R(27, ld16(base, (R(25) + 9348)));
    if (CMPU(R(0), 0x1u) == 0) {
        NV_R(27, rotl32(R(27), 1) & 0xFFFEu);
    }
    R(4) = R(25);
    R(3) = R(25) + 328;
    R(5) = R(31) + 0;
    BL(0x809F8E5Cu, hle_ActivePhysics_InitWithStruct);
    LFS(0, R(31) + 60);
    R(3) = R(25) + 328;
    LFS(2, R(31) + 44);
    LFS(1, R(31) + 56);
    STFS(R(25) + 356, 2);
    STFS(R(25) + 360, 1);
    STFS(R(25) + 364, 0);
    STFS(R(25) + 368, 0);
    BL(0x809F8E80u, hle_ActivePhysics_AddToList);
    NV_R(26, R(25) + 1360);
    NV_R(28, 0);
    for (;;) {
        if (CMPS(R(28), R(27)) >= 0) break;
        GM_LOOP();
        R(3) = R(26);
        R(4) = R(25);
        R(5) = R(31) + 0;
        BL(0x809F8E9Cu, hle_ActivePhysics_InitWithStruct);
        R(3) = R(26);
        BL(0x809F8EA4u, hle_ActivePhysics_AddToList);
        NV_R(26, R(26) + 164);
        NV_R(28, R(28) + 1);
    }
    R(0) = ld16(base, (R(25) + 9348));
    NV_R(26, 0);
    LFS(29, R(31) + 64);
    if (CMPS(R(0), 0) > 0) {
        FU(31) = FU(29);
        LFS(30, R(31) + 68);
        NV_R(27, R(25));
        NV_R(31, sp + 14);
        NV_R(30, sp + 12);
        NV_R(29, sp + 10);
        NV_R(28, sp + 8);
        for (;;) {
            R(0) = ld16(base, (R(25) + 9348));
            if (CMPS(R(26), R(0)) >= 0) break;
            GM_LOOP();
            R(0) = ld16(base, (R(25) + 9344));
            st16(base, sp + 14, R(0));
            { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(30) * F(0));
            BL(0x809F8EFCu, hle_CosFIdx__Q24nw4r4mathFf);
            FS(0, F(29) * F(1));
            STFS(R(27) + 7920, 0);
            R(0) = ld16(base, (R(25) + 9344));
            st16(base, sp + 12, R(0));
            { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(30) * F(0));
            BL(0x809F8F18u, hle_SinFIdx__Q24nw4r4mathFf);
            FS(0, F(29) * F(1));
            STFS(R(27) + 7924, 0);
            R(0) = ld16(base, (R(25) + 9350));
            if (CMPU(R(0), 0x1u) == 0) {
                R(3) = (int16_t)ld16(base, (R(25) + 9344));
                R(3) = R(3) + 0x10000u;
                R(0) = R(3) - 32768;
                st16(base, sp + 10, R(0));
                NV_R(24, (int16_t)R(0));
                { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(30) * F(0));
                BL(0x809F8F4Cu, hle_CosFIdx__Q24nw4r4mathFf);
                R(0) = ld16(base, (R(25) + 9348));
                FS(0, F(29) * F(1));
                R(0) = R(26) + R(0);
                R(0) = ((int32_t)R(0) * 12);
                R(3) = R(25) + R(0);
                STFS(R(3) + 7920, 0);
                st16(base, sp + 8, R(24));
                { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(30) * F(0));
                BL(0x809F8F74u, hle_SinFIdx__Q24nw4r4mathFf);
                R(0) = ld16(base, (R(25) + 9348));
                FS(0, F(29) * F(1));
                R(0) = R(26) + R(0);
                R(0) = ((int32_t)R(0) * 12);
                R(3) = R(25) + R(0);
                STFS(R(3) + 7924, 0);
            }
            FS(29, F(29) + F(31));
            NV_R(27, R(27) + 12);
            NV_R(26, R(26) + 1);
        }
    }
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(3) = R(25);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ENF_SID_ROLL;
    ctx->ctr = R(12);
    { ctx->lr = 0x809F8FC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(25);
    BL(0x809F8FC8u, hle_fn_3_56A10);
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    R(11) = sp + 64;
}

/* 0x809F9000: daEnFireBar_c::preExecute (vtable 0x80AE9188 + 0x24) */
static void enf_preExecute(GM_CTX) {
    I2_FN(0x809F9000u);
    BL(0x809F9010u, beforeExecute__5dEn_cFv_80095240);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x809F9030: daEnFireBar_c::execute (vtable 0x80AE9188 + 0x20) */
static void enf_execute(GM_CTX) {
    I2_FN(0x809F9030u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809F9058u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809F9060u, hle_fn_3_56A20);
    R(3) = R(31);
    BL(0x809F9068u, hle_fn_3_56530);
    R(3) = R(31);
    BL(0x809F9070u, hle_fn_3_56470);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809F907Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809F90A0: daEnFireBar_c::draw (vtable 0x80AE9188 + 0x2C) */
static void enf_draw(GM_CTX) {
    I2_FN(0x809F90A0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809F90BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809F90D0: daEnFireBar_c::deleteReady (vtable 0x80AE9188 + 0x38) */
static void enf_deleteReady(GM_CTX) {
    return;
}

/* 0x809F90E0: daEnFireBar_c::doDelete (vtable 0x80AE9188 + 0x14) */
static void enf_doDelete(GM_CTX) {
    I2_FN(0x809F90E0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x809F9100u, hle_fn_3_56CC0);
    NV_R(31, R(29) + 1360);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + 9336);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x809F9114u, hle_removeFromList__13ActivePhysicsFv);
        NV_R(31, R(31) + 164);
        NV_R(30, R(30) + 1);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809F9150: not read further (by use): no calls; fields + 4, + 9346 */
static void enf_f9150(GM_CTX) {
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(5) = 256;
    R(0) = rotl32(R(4), 24) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 192;
    }
    R(0) = rotl32(R(4), 20) & 0x1u;
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = (uint32_t)-(int32_t)R(5);
        R(5) = (int16_t)R(0);
    }
    st16(base, (R(3) + 9346), R(5));
}

/* 0x809F9180: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv; fields + 9340 (by use) */
static void enf_createModel_9180(GM_CTX) {
    I2_FN(0x809F9180u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, ENF_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809F91BCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 64;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 92;
    R(3) = R(3) + 4;
    BL(0x809F91D4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 9340);
    R(4) = R(31) + 56;
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809F91F0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809F9210u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x809F9218u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x809F9220u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809F9240: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180 (by use) */
static void enf_calcModel_9240(GM_CTX) {
    I2_FN(0x809F9240u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(2, F_32);
    R(4) = 0;
    NV_R(31, R(3));
    LFS(1, F_8);
    R(5) = 1;
    LFS(3, R(3) + AC_POS_Z);
    LFS(0, R(3) + AC_POS_Y);
    FS(3, F(3) - F(2));
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    STFS(sp + 8, 2);
    R(3) = sp + 8;
    STFS(sp + 12, 0);
    STFS(sp + 16, 3);
    BL(0x809F9294u, hle_fn_80064AF0);
    LFS(3, sp + 16);
    R(3) = R(31) + 124;
    LFS(2, sp + 12);
    LFS(1, sp + 8);
    BL(0x809F92A8u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809F92B4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809F92C0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809F92CCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809F92E0: daEnFireBar_c::Normal_VsPlHitCheck (vtable 0x80AE9188 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void enf_Normal_VsPlHitCheck(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(5) + 4);
    R(5) = 0;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809F9300: not read further (by use): calls getUnitType__5dBc_cFffUc, getUnitKind__5dBc_cFffUc; fields + 4, + 172, + 176, + 911, + 9348, + 9350 */
static void enf_f9300(GM_CTX) {
    I2_FN(0x809F9300u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    LFS(31, R(3) + AC_POS_Y);
    R(4) = ENF_RO_FB98;
    LFS(30, R(3) + AC_POS_X);
    LFS(29, R(4) + 8);
    NV_R(25, R(3));
    FU(2) = FU(31);
    R(3) = gm_u8(R(3) + 911);
    FS(1, F(30) + F(29));
    BL(0x809F9354u, hle_getUnitType__5dBc_cFffUc);
    FU(2) = FU(31);
    NV_R(24, R(3));
    FS(1, F(30) + F(29));
    R(3) = gm_u8(R(25) + 911);
    BL(0x809F9368u, hle_getUnitKind__5dBc_cFffUc);
    FU(2) = FU(31);
    NV_R(23, R(3) & 0xFFu);
    FS(1, F(30) - F(29));
    R(3) = gm_u8(R(25) + 911);
    BL(0x809F937Cu, hle_getUnitType__5dBc_cFffUc);
    FU(2) = FU(31);
    NV_R(22, R(3));
    FS(1, F(30) - F(29));
    R(3) = gm_u8(R(25) + 911);
    BL(0x809F9390u, hle_getUnitKind__5dBc_cFffUc);
    R(0) = R(24) & 0x400u;
    CR0(ctx, R(0));
    R(3) = R(3) & 0xFFu;
    int skip_3 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(23), 0x2u) >= 0) skip_3 = 1;
    }
    int skip_6 = 0;
    if (!skip_3) {
        R(0) = R(22) & 0x400u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            skip_6 = 1;
        }
        if (!skip_6) {
            if (CMPU(R(3), 0x2u) < 0) {
                skip_6 = 1;
            }
        }
    }
    int skip_7 = 0;
    if (!skip_6) {
        R(0) = gm_u32(R(25) + FB_PARAM);
        R(0) = rotl32(R(0), 16) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(25) + 487, (uint8_t)R(0));
            skip_7 = 1;
        }
        if (!skip_7) {
            R(0) = 2;
            gm_set_u8(R(25) + 487, (uint8_t)R(0));
            skip_7 = 1;
        }
    }
    if (!skip_7) {
        R(0) = 3;
        gm_set_u8(R(25) + 487, (uint8_t)R(0));
    }
    NV_R(28, R(25));
    NV_R(27, R(25));
    NV_R(26, 0);
    NV_R(31, 3);
    NV_R(30, 2);
    NV_R(29, 1);
    for (;;) {
        R(0) = ld16(base, (R(25) + 9348));
        if (CMPS(R(26), R(0)) >= 0) break;
        GM_LOOP();
        LFS(3, R(25) + AC_POS_X);
        LFS(2, R(28) + 7920);
        LFS(1, R(25) + AC_POS_Y);
        LFS(0, R(28) + 7924);
        FS(31, F(3) + F(2));
        R(3) = gm_u8(R(25) + 911);
        FS(30, F(1) + F(0));
        FS(1, F(31) + F(29));
        FU(2) = FU(30);
        BL(0x809F9424u, hle_getUnitType__5dBc_cFffUc);
        FU(2) = FU(30);
        NV_R(24, R(3));
        FS(1, F(31) + F(29));
        R(3) = gm_u8(R(25) + 911);
        BL(0x809F9438u, hle_getUnitKind__5dBc_cFffUc);
        FU(2) = FU(30);
        NV_R(23, R(3) & 0xFFu);
        FS(1, F(31) - F(29));
        R(3) = gm_u8(R(25) + 911);
        BL(0x809F944Cu, hle_getUnitType__5dBc_cFffUc);
        FU(2) = FU(30);
        NV_R(22, R(3));
        FS(1, F(31) - F(29));
        R(3) = gm_u8(R(25) + 911);
        BL(0x809F9460u, hle_getUnitKind__5dBc_cFffUc);
        R(0) = R(24) & 0x400u;
        CR0(ctx, R(0));
        R(3) = R(3) & 0xFFu;
        int skip_4 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(23), 0x2u) >= 0) skip_4 = 1;
        }
        int skip_8 = 0;
        if (!skip_4) {
            R(0) = R(22) & 0x400u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                skip_8 = 1;
            }
            if (!skip_8) {
                if (CMPU(R(3), 0x2u) < 0) {
                    skip_8 = 1;
                }
            }
        }
        int skip_9 = 0;
        if (!skip_8) {
            R(0) = gm_u32(R(25) + FB_PARAM);
            R(0) = rotl32(R(0), 16) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                gm_set_u8(R(27) + 1519, (uint8_t)R(29));
                skip_9 = 1;
            }
            if (!skip_9) {
                gm_set_u8(R(27) + 1519, (uint8_t)R(30));
                skip_9 = 1;
            }
        }
        if (!skip_9) {
            gm_set_u8(R(27) + 1519, (uint8_t)R(31));
        }
        R(0) = ld16(base, (R(25) + 9350));
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = ld16(base, (R(25) + 9348));
            LFS(3, R(25) + AC_POS_X);
            R(0) = R(26) + R(0);
            LFS(1, R(25) + AC_POS_Y);
            R(0) = ((int32_t)R(0) * 12);
            R(3) = gm_u8(R(25) + 911);
            R(4) = R(25) + R(0);
            LFS(2, R(4) + 7920);
            LFS(0, R(4) + 7924);
            FS(31, F(3) + F(2));
            FS(30, F(1) + F(0));
            FS(1, F(31) + F(29));
            FU(2) = FU(30);
            BL(0x809F94E8u, hle_getUnitType__5dBc_cFffUc);
            FU(2) = FU(30);
            NV_R(22, R(3));
            FS(1, F(31) + F(29));
            R(3) = gm_u8(R(25) + 911);
            BL(0x809F94FCu, hle_getUnitKind__5dBc_cFffUc);
            FU(2) = FU(30);
            NV_R(23, R(3) & 0xFFu);
            FS(1, F(31) - F(29));
            R(3) = gm_u8(R(25) + 911);
            BL(0x809F9510u, hle_getUnitType__5dBc_cFffUc);
            FU(2) = FU(30);
            NV_R(24, R(3));
            FS(1, F(31) - F(29));
            R(3) = gm_u8(R(25) + 911);
            BL(0x809F9524u, hle_getUnitKind__5dBc_cFffUc);
            R(0) = R(22) & 0x400u;
            CR0(ctx, R(0));
            R(3) = R(3) & 0xFFu;
            int skip_5 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPU(R(23), 0x2u) >= 0) skip_5 = 1;
            }
            int skip_10 = 0;
            if (!skip_5) {
                R(0) = R(24) & 0x400u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    skip_10 = 1;
                }
                if (!skip_10) {
                    if (CMPU(R(3), 0x2u) < 0) {
                        skip_10 = 1;
                    }
                }
            }
            if (!skip_10) {
                R(0) = gm_u32(R(25) + FB_PARAM);
                R(0) = rotl32(R(0), 16) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = ld16(base, (R(25) + 9348));
                    R(0) = R(26) + R(0);
                    R(0) = ((int32_t)R(0) * 164);
                    R(3) = R(25) + R(0);
                    gm_set_u8(R(3) + 1519, (uint8_t)R(29));
                } else {
                    R(0) = ld16(base, (R(25) + 9348));
                    R(0) = R(26) + R(0);
                    R(0) = ((int32_t)R(0) * 164);
                    R(3) = R(25) + R(0);
                    gm_set_u8(R(3) + 1519, (uint8_t)R(30));
                }
            } else {
                R(0) = ld16(base, (R(25) + 9348));
                R(0) = R(26) + R(0);
                R(0) = ((int32_t)R(0) * 164);
                R(3) = R(25) + R(0);
                gm_set_u8(R(3) + 1519, (uint8_t)R(31));
            }
        }
        NV_R(28, R(28) + 12);
        NV_R(27, R(27) + 164);
        NV_R(26, R(26) + 1);
    }
    R(11) = sp + 48;
}

/* 0x809F95E0: daEnFireBar_c::initializeState_Roll (its StateID's, sinit) */
static void enf_initializeState_Roll(GM_CTX) {
    return;
}

/* 0x809F95F0: daEnFireBar_c::finalizeState_Roll (its StateID's, sinit) */
static void enf_finalizeState_Roll(GM_CTX) {
    return;
}

/* 0x809F9600: daEnFireBar_c::executeState_Roll (its StateID's, sinit) */
static void enf_executeState_Roll(GM_CTX) {
    I2_FN(0x809F9600u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = ld16(base, (R(3) + 9348));
    R(5) = (int16_t)ld16(base, (R(3) + 9344));
    R(6) = ENF_RO_FB98;
    R(4) = (int16_t)ld16(base, (R(3) + 9346));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(28, R(6) + 64);
    NV_R(23, R(3));
    R(0) = R(5) + R(4);
    st16(base, (R(3) + 9344), R(0));
    NV_R(24, 0);
    if (CR_BIT(ctx, 1)) {
        FU(31) = FU(28);
        LFS(29, R(6) + 68);
        LFS(30, R(6) + 56);
        NV_R(26, R(23));
        NV_R(25, R(23));
        NV_R(30, sp + 14);
        NV_R(29, sp + 12);
        NV_R(28, sp + 10);
        NV_R(27, sp + 8);
        NV_R(31, 0);
        for (;;) {
            R(0) = ld16(base, (R(23) + 9348));
            if (CMPS(R(24), R(0)) >= 0) break;
            GM_LOOP();
            st16(base, (R(26) + 1512), R(31));
            R(0) = ld16(base, (R(23) + 9344));
            st16(base, sp + 14, R(0));
            { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(29) * F(0));
            BL(0x809F96A8u, hle_CosFIdx__Q24nw4r4mathFf);
            FS(0, F(28) * F(1));
            STFS(R(25) + 7920, 0);
            R(0) = ld16(base, (R(23) + 9344));
            st16(base, sp + 12, R(0));
            { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(29) * F(0));
            BL(0x809F96C4u, hle_SinFIdx__Q24nw4r4mathFf);
            FS(0, F(28) * F(1));
            STFS(R(25) + 7924, 0);
            FS(1, F(30) + F(0));
            LFS(0, R(25) + 7920);
            STFS(R(26) + 1388, 0);
            STFS(R(26) + 1392, 1);
            R(0) = ld16(base, (R(23) + 9350));
            if (CMPU(R(0), 0x1u) == 0) {
                R(0) = ld16(base, (R(23) + 9348));
                R(0) = R(24) + R(0);
                R(0) = ((int32_t)R(0) * 164);
                R(3) = R(23) + R(0);
                st16(base, (R(3) + 1512), R(31));
                R(3) = (int16_t)ld16(base, (R(23) + 9344));
                R(3) = R(3) + 0x10000u;
                R(0) = R(3) - 32768;
                st16(base, sp + 10, R(0));
                NV_R(22, (int16_t)R(0));
                { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(29) * F(0));
                BL(0x809F971Cu, hle_CosFIdx__Q24nw4r4mathFf);
                R(0) = ld16(base, (R(23) + 9348));
                FS(0, F(28) * F(1));
                R(0) = R(24) + R(0);
                R(0) = ((int32_t)R(0) * 12);
                R(3) = R(23) + R(0);
                STFS(R(3) + 7920, 0);
                st16(base, sp + 8, R(22));
                { uint32_t ea_ = (R(27) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(29) * F(0));
                BL(0x809F9744u, hle_SinFIdx__Q24nw4r4mathFf);
                R(0) = ld16(base, (R(23) + 9348));
                FS(0, F(28) * F(1));
                R(0) = R(24) + R(0);
                R(0) = ((int32_t)R(0) * 12);
                R(3) = R(23) + R(0);
                STFS(R(3) + 7924, 0);
                R(0) = ld16(base, (R(23) + 9348));
                R(3) = R(24) + R(0);
                R(0) = ((int32_t)R(3) * 12);
                R(4) = R(23) + R(0);
                R(0) = ((int32_t)R(3) * 164);
                LFS(0, R(4) + 7924);
                LFS(1, R(4) + 7920);
                FS(0, F(30) + F(0));
                R(3) = R(23) + R(0);
                STFS(R(3) + 1388, 1);
                STFS(R(3) + 1392, 0);
            }
            FS(28, F(28) + F(31));
            NV_R(26, R(26) + 164);
            NV_R(25, R(25) + 12);
            NV_R(24, R(24) + 1);
        }
    }
    R(11) = sp + 64;
}

/* 0x809F97E0: (empty; no StateID or vtable here refers to it) (by use) */
static void enf_noop_f97e0(GM_CTX) {
    return;
}

/* 0x809F97F0: not read further (by use): no calls; fields + 172, + 176, + 180, + 8400, + 8712, + 9024, + 9348, + 9350 */
static void enf_f97f0(GM_CTX) {
    I2_FN(0x809F97F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(29, 0x80AF0000u);
    NV_R(28, ENF_RO_FB98);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(28) + 56);
    NV_R(25, R(3));
    LFS(2, R(3) + AC_POS_Z);
    R(4) = R(29) - 27484;
    LFS(3, R(3) + AC_POS_X);
    FS(1, F(1) + F(0));
    LFS(0, R(28) + 40);
    R(6) = sp + 20;
    STFS(sp + 20, 3);
    R(8) = sp + 8;
    R(5) = 0;
    STFS(sp + 28, 2);
    R(7) = 0;
    STFS(sp + 24, 1);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 8400; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x809F9870u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(25) + 8712);
    NV_R(30, 0x80AF0000u);
    R(3) = R(25) + 8712;
    R(6) = sp + 20;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(30) - 27504;
    R(8) = sp + 8;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809F989Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(25) + 9024);
    NV_R(31, 0x80AF0000u);
    R(3) = R(25) + 9024;
    R(6) = sp + 20;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(31) - 27524;
    R(8) = sp + 8;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809F98C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(28) + 52);
    NV_R(27, R(25));
    STFS(sp + 8, 0);
    NV_R(26, 0);
    LFS(31, R(28) + 56);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    for (;;) {
        R(0) = ld16(base, (R(25) + 9348));
        if (CMPS(R(26), R(0)) >= 0) break;
        GM_LOOP();
        LFS(2, R(25) + AC_POS_X);
        R(3) = R(25) + 8400;
        STFS(sp + 20, 2);
        R(4) = R(29) - 27484;
        R(6) = sp + 20;
        R(8) = sp + 8;
        LFS(1, R(25) + AC_POS_Y);
        R(5) = 0;
        STFS(sp + 24, 1);
        R(7) = 0;
        LFS(0, R(25) + AC_POS_Z);
        STFS(sp + 28, 0);
        LFS(0, R(27) + 7920);
        FS(0, F(2) + F(0));
        STFS(sp + 20, 0);
        LFS(0, R(27) + 7924);
        FS(0, F(31) + F(0));
        FS(0, F(1) + F(0));
        STFS(sp + 24, 0);
        R(12) = gm_u32(R(25) + 8400);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F9944u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(25) + 8712);
        R(3) = R(25) + 8712;
        R(4) = R(30) - 27504;
        R(6) = sp + 20;
        R(12) = gm_u32(R(12) + 160);
        R(8) = sp + 8;
        R(5) = 0;
        R(7) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x809F996Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(25) + 9024);
        R(3) = R(25) + 9024;
        R(4) = R(31) - 27524;
        R(6) = sp + 20;
        R(12) = gm_u32(R(12) + 160);
        R(8) = sp + 8;
        R(5) = 0;
        R(7) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x809F9994u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = ld16(base, (R(25) + 9350));
        if (CMPU(R(0), 0x1u) == 0) {
            LFS(2, R(25) + AC_POS_X);
            R(3) = R(25) + 8400;
            STFS(sp + 20, 2);
            R(4) = R(29) - 27484;
            R(6) = sp + 20;
            R(8) = sp + 8;
            LFS(1, R(25) + AC_POS_Y);
            R(5) = 0;
            STFS(sp + 24, 1);
            R(7) = 0;
            LFS(0, R(25) + AC_POS_Z);
            STFS(sp + 28, 0);
            R(0) = ld16(base, (R(25) + 9348));
            R(0) = R(26) + R(0);
            R(0) = ((int32_t)R(0) * 12);
            R(9) = R(25) + R(0);
            LFS(0, R(9) + 7920);
            FS(0, F(2) + F(0));
            STFS(sp + 20, 0);
            LFS(0, R(9) + 7924);
            FS(0, F(31) + F(0));
            FS(0, F(1) + F(0));
            STFS(sp + 24, 0);
            R(12) = gm_u32(R(25) + 8400);
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x809F9A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(25) + 8712);
            R(3) = R(25) + 8712;
            R(4) = R(30) - 27504;
            R(6) = sp + 20;
            R(12) = gm_u32(R(12) + 160);
            R(8) = sp + 8;
            R(5) = 0;
            R(7) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x809F9A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(25) + 9024);
            R(3) = R(25) + 9024;
            R(4) = R(31) - 27524;
            R(6) = sp + 20;
            R(12) = gm_u32(R(12) + 160);
            R(8) = sp + 8;
            R(5) = 0;
            R(7) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x809F9A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(27, R(27) + 12);
        NV_R(26, R(26) + 1);
    }
    R(11) = sp + 64;
}

/* 0x809F9A90: (empty; no StateID or vtable here refers to it) (by use) */
static void enf_noop_f9a90(GM_CTX) {
    return;
}

/* 0x809F9AA0: daEnFireBar_c::hitCallback_Fire (vtable 0x80AE9188 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void enf_hitCallback_Fire(GM_CTX) {
    R(3) = 0;
}

/* 0x809F9AB0: daEnFireBar_c::hitCallback_HipAttk (vtable 0x80AE9188 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void enf_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x809F9AC0: daEnFireBar_c::hitCallback_WireNet (vtable 0x80AE9188 + 0x114; the slot's name from NSMBW-Decomp's dEn_c) */
static void enf_hitCallback_WireNet(GM_CTX) {
    R(3) = 0;
}

/* 0x809F9AD0: daEnFireBar_c::hitCallback_Spin (vtable 0x80AE9188 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enf_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x809F9AE0: daEnFireBar_c::hitCallback_Large (vtable 0x80AE9188 + 0x108; the slot's name from NSMBW-Decomp's dEn_c) */
static void enf_hitCallback_Large(GM_CTX) {
    R(3) = 0;
}

/* 0x809F9AF0: daEnFireBar_c::hitCallback_Slip (vtable 0x80AE9188 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void enf_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x809F9B00: daEnFireBar_c::hitCallback_Star (vtable 0x80AE9188 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void enf_hitCallback_Star(GM_CTX) {
    R(3) = 0;
}

/* 0x809F9B10: daEnFireBar_c::dtor (vtable 0x80AE9188 + 0x48) */
static void enf_dtor(GM_CTX) {
    I2_FN(0x809F9B10u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x20D0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(31); R(30) = a_ + 0x270u; ctx->xer_ca = R(30) < a_; }
        CR0(ctx, R(30));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = LEVEL_EFFECT_VT;
                gm_set_u32(R(30) + 0, R(4));
                BL(0x809F9B64u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x809F9B78u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        { uint32_t a_ = R(31); R(30) = a_ + 0x138u; ctx->xer_ca = R(30) < a_; }
        CR0(ctx, R(30));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = LEVEL_EFFECT_VT;
                gm_set_u32(R(30) + 0, R(4));
                BL(0x809F9B98u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x809F9BACu, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        if (CMPS(R(31), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = LEVEL_EFFECT_VT;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x809F9BCCu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                if (CMPS(R(31), 0) != 0) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x809F9BE0u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
    }
    R(3) = R(28) + 7920;
    R(4) = D_809A2EE0;
    R(5) = 12;
    R(6) = 40;
    BL(0x809F9BF8u, __destroy_arr_802DCA98);
    R(3) = R(28) + 1360;
    R(4) = ACTIVEPHYSICS___DT;
    R(5) = 164;
    R(6) = 40;
    BL(0x809F9C10u, __destroy_arr_802DCA98);
    R(3) = R(28) + 1348;
    R(4) = -1;
    BL(0x809F9C1Cu, hle_fn_8016A340);
    R(3) = R(28) + 1316;
    R(4) = -1;
    BL(0x809F9C28u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x809F9C34u, hle___dt__5dEn_cFv);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x809F9C44u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x809F9C70: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void enf_sinit(GM_CTX) {
    I2_FN(0x809F9C70u);
    gptr sp = gm_frame_sp;
    R(7) = ENF_PROFILE;
    R(3) = R(7) + 752;
    R(6) = R(7) + 764;
    R(5) = R(7) + 776;
    R(4) = R(7) + 788;
    NV_R(29, 0x80B10000u);
    NV_R(30, gm_u32(R(7) + 752));
    R(10) = gm_u32(R(7) + 764);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 17936;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 776);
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
    BL(0x809F9CF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 17936;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, ENF_DATA_9448);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_809F9D80;
    R(9) = gm_u32(sp + 24);
    R(5) = ENF_BSS_4600;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 17936, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809F9D60u, __register_global_object_809A2E40);
}

/* 0x809F9F00: the profile's build (EN_FIRESNAKE): new daEnFireSnake_c, its constructor inlined (the vtable 0x80AE9620) */
static void ef2_build(GM_CTX) {
    I2_FN(0x809F9F00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 5344;
    BL(0x809F9F1Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F9F2Cu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = EF2_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809F9F40u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(29) + 1344;
        BL(0x809F9F48u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1372, R(30));
        R(3) = R(29) + 1376;
        BL(0x809F9F58u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1440);
        R(3) = R(27);
        BL(0x809F9F64u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EF2_DATA_5DC0;
        gm_set_u32(R(27) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1496, R(30));
        R(3) = R(29) + 1512;
        gm_set_u32(R(29) + 1500, R(31));
        gm_set_u32(R(29) + 1504, R(30));
        gm_set_u32(R(29) + 1508, R(30));
        BL(0x809F9F90u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1500, R(3));
        R(3) = R(29) + 1560;
        gm_set_u32(R(29) + 1540, R(30));
        gm_set_u32(R(29) + 1544, R(30));
        gm_set_u32(R(29) + 1548, R(31));
        gm_set_u32(R(29) + 1552, R(30));
        gm_set_u32(R(29) + 1556, R(30));
        BL(0x809F9FB8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1548, R(3));
        R(4) = D_809D2910;
        gm_set_u32(R(29) + 1588, R(30));
        R(3) = R(29) + 1592;
        R(5) = D_809A2F20;
        R(6) = 8;
        R(7) = 41;
        BL(0x809F9FE8u, __construct_array_802DC9A0);
        gm_set_u32(R(29) + 1940, R(30));
        R(4) = DCIRCLELIGHTMASK_C___VT;
        R(3) = 0x80AD0000u;
        gm_set_u32(R(29) + 1948, R(4));
        LFS(0, F_0_FBE8);
        STFS(R(29) + 1964, 0);
        R(3) = R(29) + 1976;
        R(4) = FN_EF2_FA0E0;
        R(5) = FN_EF2_FA1A0;
        gm_set_u32(R(29) + 1968, R(30));
        R(6) = 608;
        R(7) = 4;
        gm_set_u32(R(29) + 1972, R(30));
        BL(0x809FA02Cu, __construct_array_802DC9A0);
        NV_R(28, R(29) + 4440);
        R(0) = 1;
        gm_set_u32(R(29) + 4432, R(0));
        R(3) = R(28);
        BL(0x809FA040u, hle___ct__Q23EGG6EffectFv);
        NV_R(27, R(29) + 4736);
        NV_R(31, LEVEL_EFFECT_VT);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x809FA070u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        NV_R(28, R(29) + 5032);
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x809FA098u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = EF2_MEMBER_VT_98A0;
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(29) + 5328, R(3));
        gm_set_u32(R(29) + 5332, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x809FA0E0: not read further (by use): calls __ct__Q23m3d5mdl_cFv, __ct__12mAllocator_cFv, __ct__Q23EGG6EffectFv, __ct__13ActivePhysicsFv */
static void ef2_fa0e0(GM_CTX) {
    I2_FN(0x809FA0E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(29, R(3));
    gm_set_u32(R(3) + 0, R(31));
    R(3) = R(3) + FB_PARAM;
    BL(0x809FA10Cu, hle___ct__Q23m3d5mdl_cFv);
    gm_set_u32(R(29) + 68, R(31));
    R(3) = D_803295D8;
    gm_set_u32(R(29) + 72, R(3));
    R(3) = R(29) + 84;
    gm_set_u32(R(29) + 76, R(31));
    gm_set_u32(R(29) + 80, R(31));
    BL(0x809FA12Cu, hle___ct__12mAllocator_cFv);
    NV_R(30, R(29) + 116);
    R(3) = D_80329578;
    gm_set_u32(R(29) + 72, R(3));
    R(3) = R(30);
    gm_set_u32(R(29) + 112, R(31));
    BL(0x809FA148u, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(30) + 276, R(31));
    R(3) = LEVEL_EFFECT_VT;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(29) + 428;
    gm_set_u32(R(30) + 280, R(31));
    gm_set_u8(R(30) + 284, (uint8_t)R(31));
    gm_set_u8(R(30) + 285, (uint8_t)R(31));
    gm_set_u32(R(30) + 288, R(31));
    gm_set_u32(R(30) + 292, R(31));
    BL(0x809FA174u, hle___ct__13ActivePhysicsFv);
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809FA1A0: not read further (by use): calls removeFromList__13ActivePhysicsFv, __dt__13ActivePhysicsFv, cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d5mdl_cFv .. */
static void ef2_fa1a0(GM_CTX) {
    I2_FN(0x809FA1A0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    R(3) = R(3) + 428;
    BL(0x809FA1D0u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29) + 428;
    R(4) = -1;
    BL(0x809FA1DCu, hle___dt__13ActivePhysicsFv);
    { uint32_t a_ = R(29); R(31) = a_ + 0x74u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809FA1F8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809FA20Cu, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 72;
    R(4) = -1;
    BL(0x809FA218u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + FB_PARAM;
    R(4) = -1;
    BL(0x809FA224u, hle___dt__Q23m3d5mdl_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809FA234u, __dl__FPv_802B9280);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809FA260: a member (vtable 0x80AE98A0)'s destructor (this, flags; vtable 0x80AE98A0) (by use) */
static void ef2_mvt98A0_dtor(GM_CTX) {
    I2_FN(0x809FA260u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809FA288u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x809FA2A0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii (by use) */
static void ef2_createModel_a2a0(GM_CTX) {
    I2_FN(0x809FA2A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(30, EF2_PROFILE);
    NV_R(29, R(4));
    R(4) = R(30) + 128;
    NV_R(28, R(3));
    R(6) = gm_u32(D_8042A038);
    R(5) = R(30) + 104;
    R(3) = R(6) + 4;
    BL(0x809FA2E4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 0, R(3));
    R(3) = R(28);
    R(4) = R(30) + 144;
    BL(0x809FA2F4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(5) = R(29);
    R(3) = R(28) + FB_PARAM;
    R(4) = sp + 16;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x809FA318u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + FB_PARAM;
    BL(0x809FA320u, hle_sub_80064BD0);
    R(3) = R(28);
    R(4) = R(30) + 144;
    BL(0x809FA32Cu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 68, R(3));
    R(6) = R(29);
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 72;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x809FA354u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
}

/* 0x809FA380: probably an animation bound (bind / bindAnim); calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList, setEntryByte34__Q23m3d11anmTexSrt_cFUci, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf (by use) */
static void ef2_setAnim_a380(GM_CTX) {
    I2_FN(0x809FA380u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80B10000u;
    R(0) = R(5) + 1;
    R(8) = R(0) ^ 0x80000000u;
    R(6) = R(7) + 17996;
    NV_R(31, EF2_RO_FBE8);
    R(0) = 0x43300000u;
    NV_R(30, R(3));
    { uint32_t ea_ = (R(31) + 184); FU(2) = ld64(base, ea_); }
    gm_set_u32(R(3) + 412, R(5));
    R(5) = R(31) + 40;
    LFS(0, R(31) + 176);
    gm_set_u32(R(3) + 604, R(4));
    LFS(1, R(4) + 172);
    STFS(R(3) + 416, 1);
    LFS(1, R(4) + 176);
    STFS(R(3) + 420, 1);
    gm_set_u32(sp + 12, R(8));
    LFS(3, R(4) + 180);
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    FS(0, F(3) - F(0));
    STFS(R(3) + 424, 0);
    LFS(0, R(7) + 17996);
    STFS(R(3) + 592, 0);
    LFS(0, R(6) + 4);
    STFS(R(3) + 596, 0);
    LFS(0, R(6) + 8);
    STFS(R(3) + 600, 0);
    R(3) = R(3) + 428;
    BL(0x809FA418u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 428;
    BL(0x809FA420u, hle_ActivePhysics_AddToList);
    R(3) = R(30) + 72;
    R(4) = 0;
    R(5) = 0;
    BL(0x809FA430u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, R(31) + 180);
    R(3) = R(30) + FB_PARAM;
    R(4) = R(30) + 72;
    BL(0x809FA440u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x809FA460: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 416, + 420, + 424 (by use) */
static void ef2_calcModel_a460(GM_CTX) {
    I2_FN(0x809FA460u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = 1;
    NV_R(31, R(3));
    LFS(0, R(3) + 424);
    LFS(1, R(3) + 420);
    LFS(2, R(3) + 416);
    R(3) = sp + 8;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x809FA49Cu, hle_fn_80064AF0);
    LFS(3, sp + 16);
    R(3) = sp + 24;
    LFS(2, sp + 12);
    LFS(1, sp + 8);
    BL(0x809FA4B0u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + FB_PARAM;
    R(4) = sp + 24;
    BL(0x809FA4BCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + FB_PARAM;
    R(4) = R(31) + 592;
    BL(0x809FA4C8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + FB_PARAM;
    R(4) = 0;
    BL(0x809FA4D4u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809FA4F0: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 116 */
static void ef2_fa4f0(GM_CTX) {
    I2_FN(0x809FA4F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + FB_PARAM;
    BL(0x809FA50Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = EF2_DATA_9558;
    BL(0x809FA520u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + FB_PARAM;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 24;
    BL(0x809FA540u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 12;
    BL(0x809FA54Cu, hle_fn_8016F130);
    R(12) = gm_u32(R(31) + 116);
    R(3) = R(31) + 116;
    R(6) = sp + 12;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EF2_DATA_9570;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809FA578u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809FA590: not read further (by use): no calls */
static void ef2_fa590(GM_CTX) {
    { uint32_t ea_ = R(3) + FB_PARAM; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809FA5A0: daEnFireSnake_c::create (vtable 0x80AE9620 + 0x8) */
static void ef2_create(GM_CTX) {
    I2_FN(0x809FA5A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    NV_R(30, EF2_BSS_4640);
    NV_R(31, EF2_RO_FBE8);
    BL(0x809FA5CCu, hle_fn_3_57A60);
    R(3) = R(27) + 1376;
    R(4) = R(27) + 5328;
    BL(0x809FA5D8u, hle_fn_8016A000);
    R(3) = R(27);
    R(4) = R(27) + AC_POS_X;
    BL(0x809FA5E4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(27) + 840, (uint8_t)R(3));
    R(6) = R(30) + 0;
    R(4) = R(27);
    R(3) = R(27) + 328;
    LFS(0, R(30) + 0);
    R(5) = R(31) + 4;
    STFS(R(27) + AC_SCALE_X, 0);
    LFS(0, R(6) + 4);
    STFS(R(27) + AC_SCALE_Y, 0);
    LFS(0, R(6) + 8);
    STFS(R(27) + AC_SCALE_Z, 0);
    BL(0x809FA614u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(27) + 328;
    BL(0x809FA61Cu, hle_ActivePhysics_AddToList);
    R(4) = R(27);
    R(3) = R(27) + 492;
    R(5) = R(31) + 76;
    R(6) = R(31) + 88;
    R(7) = R(31) + 100;
    BL(0x809FA634u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, R(31) + 192);
    R(3) = R(27) + 1548;
    STFS(R(27) + AC_ACCEL_Y, 0);
    R(4) = 0;
    R(5) = 0;
    BL(0x809FA64Cu, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, R(31) + 180);
    R(3) = R(27) + 1376;
    R(4) = R(27) + 1548;
    BL(0x809FA65Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80430000u;
    LFS(1, R(31) + 196);
    LFS(0, F_256);
    R(3) = 0x80430000u;
    LFS(2, R(31) + 200);
    R(0) = 5;
    FS(3, F(1) + F(0));
    LFS(1, F_80);
    LFS(0, R(31) + 204);
    R(5) = R(27);
    FS(1, F(2) + F(1));
    R(4) = 0;
    STFS(sp + 8, 3);
    STFS(sp + 12, 3);
    STFS(sp + 16, 1);
    STFS(sp + 20, 1);
    STFS(R(27) + 800, 0);
    STFS(R(27) + 804, 0);
    STFS(R(27) + 792, 0);
    STFS(R(27) + 796, 0);
    STFS(R(27) + 824, 3);
    STFS(R(27) + 828, 3);
    STFS(R(27) + 832, 1);
    STFS(R(27) + 836, 1);
    ctx->ctr = R(0);
    for (;;) {
        LFS(0, R(27) + AC_POS_Y);
        R(4) = R(4) + 8;
        LFS(1, R(27) + AC_POS_X);
        STFS(R(5) + 1592, 1);
        STFS(R(5) + 1596, 0);
        LFS(0, R(27) + AC_POS_Y);
        LFS(1, R(27) + AC_POS_X);
        STFS(R(5) + 1600, 1);
        STFS(R(5) + 1604, 0);
        LFS(0, R(27) + AC_POS_Y);
        LFS(1, R(27) + AC_POS_X);
        STFS(R(5) + 1608, 1);
        STFS(R(5) + 1612, 0);
        LFS(0, R(27) + AC_POS_Y);
        LFS(1, R(27) + AC_POS_X);
        STFS(R(5) + 1616, 1);
        STFS(R(5) + 1620, 0);
        LFS(0, R(27) + AC_POS_Y);
        LFS(1, R(27) + AC_POS_X);
        STFS(R(5) + 1624, 1);
        STFS(R(5) + 1628, 0);
        LFS(0, R(27) + AC_POS_Y);
        LFS(1, R(27) + AC_POS_X);
        STFS(R(5) + 1632, 1);
        STFS(R(5) + 1636, 0);
        LFS(0, R(27) + AC_POS_Y);
        LFS(1, R(27) + AC_POS_X);
        STFS(R(5) + 1640, 1);
        STFS(R(5) + 1644, 0);
        LFS(0, R(27) + AC_POS_Y);
        LFS(1, R(27) + AC_POS_X);
        STFS(R(5) + 1648, 1);
        STFS(R(5) + 1652, 0);
        R(5) = R(5) + 64;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
    LFS(0, R(27) + AC_POS_Y);
    R(3) = R(27) + R(0);
    LFS(1, R(27) + AC_POS_X);
    STFS(R(3) + 1592, 1);
    NV_R(28, R(27) + 1976);
    NV_R(29, 0);
    STFS(R(3) + 1596, 0);
    for (;;) {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        BL(0x809FA77Cu, hle_fn_3_575B0);
        NV_R(29, R(29) + 1);
        NV_R(28, R(28) + 608);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    LFS(1, R(31) + 0);
    R(0) = -1;
    LFS(0, R(31) + 208);
    R(4) = 4;
    STFS(R(27) + 800, 1);
    R(3) = R(27);
    STFS(R(27) + 804, 0);
    STFS(R(27) + 208, 1);
    STFS(R(27) + 212, 0);
    STFS(R(27) + 216, 1);
    gm_set_u8(R(27) + 877, (uint8_t)R(4));
    gm_set_u32(R(27) + 4408, R(0));
    gm_set_u32(R(27) + 4412, R(0));
    gm_set_u32(R(27) + 4416, R(0));
    BL(0x809FA7C8u, hle_fn_3_58870);
    R(0) = gm_u32(R(27) + FB_PARAM);
    R(0) = R(0) & 0x1u;
    if (CMPS(R(0), 1) == 0) {
        R(12) = gm_u32(R(27) + FB_VTABLE);
        R(3) = R(27);
        R(4) = R(30) + 616;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FA7F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(27) + FB_VTABLE);
        R(3) = R(27);
        R(4) = R(30) + 104;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FA80Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 48;
    R(3) = 1;
}

/* 0x809FA830: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1376, + 1496 (by use) */
static void ef2_createModel_a830(GM_CTX) {
    I2_FN(0x809FA830u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EF2_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809FA870u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 104;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 128;
    R(3) = R(3) + 4;
    BL(0x809FA888u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1372, R(3));
    R(3) = R(29) + 1372;
    R(4) = R(30) + 208;
    BL(0x809FA898u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1376;
    R(4) = sp + 32;
    R(5) = R(29) + 1316;
    R(6) = 567;
    R(7) = 1;
    R(8) = 0;
    BL(0x809FA8BCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1376;
    BL(0x809FA8C4u, hle_sub_80064BD0);
    R(3) = R(29) + 1372;
    R(4) = R(30) + 224;
    BL(0x809FA8D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(29) + 1440;
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 28, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809FA8F0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1372;
    R(4) = R(30) + 208;
    BL(0x809FA8FCu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1544, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1548;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(31));
    BL(0x809FA924u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = R(29) + 1372;
    R(4) = R(30) + 236;
    BL(0x809FA930u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1496, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1500;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x809FA958u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1496);
    R(3) = R(29) + 1500;
    gm_set_u32(sp + 36, R(0));
    R(4) = R(29) + 1376;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 1;
    BL(0x809FA978u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1376);
    R(3) = R(29) + 1376;
    R(4) = R(29) + 1500;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FA990u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1500;
    LFS(1, F_0_FBE8);
    R(4) = 0;
    BL(0x809FA9A4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) - 1048);
    R(3) = R(29) + 1500;
    R(4) = 0;
    BL(0x809FA9B4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    NV_R(30, R(29) + 1976);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(30);
        R(4) = R(29) + 1316;
        BL(0x809FA9C8u, hle_fn_3_574D0);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 608);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29) + 1316;
    BL(0x809FA9E0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(3) = R(29);
    R(4) = R(29) + 1344;
    BL(0x809FA9ECu, hle_fn_3_57C40);
}

/* 0x809FAA10: not read further (by use): no calls */
static void ef2_faa10(GM_CTX) {
    { uint32_t ea_ = R(3) + 1948; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(5) = 2;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809FAA30: daEnFireSnake_c::execute (vtable 0x80AE9620 + 0x20) */
static void ef2_execute(GM_CTX) {
    I2_FN(0x809FAA30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809FAA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809FAA60u, hle_fn_3_581A0);
    R(0) = gm_u8(R(31) + 912);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x809FAA74u, hle_fn_3_583F0);
    }
    R(3) = R(31);
    BL(0x809FAA7Cu, hle_fn_3_58520);
    R(3) = R(31);
    BL(0x809FAA84u, hle_fn_3_580F0);
    R(3) = R(31);
    BL(0x809FAA8Cu, hle_fn_3_58270);
    R(3) = R(31);
    BL(0x809FAA94u, hle_fn_3_58320);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809FAAA0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809FAAC0: daEnFireSnake_c::draw (vtable 0x80AE9620 + 0x2C) */
static void ef2_draw(GM_CTX) {
    I2_FN(0x809FAAC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EF2_BSS_4640);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1948);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 1948;
    { ctx->lr = 0x809FAAF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FAB08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 616;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FAB1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FAB40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 680;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FAB54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809FAB78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 808;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809FAB8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 1376);
                R(3) = R(30) + 1376;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x809FABB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u32(R(30) + 4432);
                if (CMPS(R(0), 0) != 0) {
                    NV_R(31, R(30) + 1976);
                    NV_R(30, 0);
                    for (;;) {
                        R(3) = R(31);
                        BL(0x809FABCCu, hle_fn_3_577C0);
                        NV_R(30, R(30) + 1);
                        NV_R(31, R(31) + 608);
                        if (CMPS(R(30), 4) >= 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809FAC00: daEnFireSnake_c::deleteReady (vtable 0x80AE9620 + 0x38) */
static void ef2_deleteReady(GM_CTX) {
    return;
}

/* 0x809FAC10: daEnFireSnake_c::doDelete (vtable 0x80AE9620 + 0x14) */
static void ef2_doDelete(GM_CTX) {
    I2_FN(0x809FAC10u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FAC2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809FAC40: daEnFireSnake_c::finalUpdate (vtable 0x80AE9620 + 0x5C) */
static void ef2_finalUpdate(GM_CTX) {
    I2_FN(0x809FAC40u);
    NV_R(31, R(3));
    BL(0x809FAC58u, hle_fn_3_57EB0);
    R(3) = R(31);
    BL(0x809FAC60u, hle_fn_3_57FC0);
}

/* 0x809FAC80: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ef2_calcModel_ac80(GM_CTX) {
    I2_FN(0x809FAC80u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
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
    BL(0x809FACD8u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809FACECu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809FAD00u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809FAD14u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809FAD28u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1376;
    R(4) = R(30) + 124;
    BL(0x809FAD34u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1376;
    R(4) = R(30) + 220;
    BL(0x809FAD40u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1376;
    R(4) = 0;
    BL(0x809FAD4Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    NV_R(31, R(30) + 1976);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x809FAD5Cu, hle_fn_3_57690);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 608);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809FAD90: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, ef2_fa4f0; fields + 916, + 5032 */
static void ef2_fad90(GM_CTX) {
    I2_FN(0x809FAD90u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = R(3) + 1376;
    BL(0x809FADB0u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = EF2_DATA_95A8;
    BL(0x809FADC4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(30) + 1376;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 40;
    BL(0x809FADE4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 40;
    R(4) = sp + 24;
    BL(0x809FADF0u, hle_fn_8016F130);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 916;
    LFS(0, F_1_FC9C);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FAE18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EF2_SID_LARGEWAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FAE30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) - 868);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(sp + 20, 0);
    }
    R(12) = gm_u32(R(30) + 5032);
    R(3) = R(30) + 5032;
    R(6) = sp + 24;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EF2_DATA_95B4;
    R(8) = sp + 12;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809FAE7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(30) + 1976);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x809FAE8Cu, hle_fn_3_57720);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 608);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809FAEC0: not read further (by use): no calls; fields + 172, + 176, + 180, + 224 */
static void ef2_faec0(GM_CTX) {
    I2_FN(0x809FAEC0u);
    gptr sp = gm_frame_sp;
    R(5) = EF2_RO_FBE8;
    R(4) = EF2_BSS_4640;
    LFS(1, R(5) + 216);
    LFS(4, R(3) + AC_SCALE_Y);
    LFS(3, R(4) + 4);
    LFS(5, R(5) + 212);
    FS(2, F(4) - F(3));
    LFS(0, R(5) + 220);
    FS(5, F(5) * F(4));
    LFS(4, R(3) + AC_POS_Y);
    LFS(6, R(3) + AC_POS_Z);
    FS(0, F(0) * F(3));
    FS(1, F(1) * F(2));
    LFS(2, R(3) + AC_POS_X);
    FS(4, F(4) + F(5));
    STFS(sp + 8, 2);
    FS(1, F(3) + F(1));
    STFS(sp + 12, 4);
    STFS(sp + 16, 6);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    LFS(0, R(5) + 148);
    LFS(2, sp + 8);
    FS(3, F(1) * F(0));
    LFS(1, sp + 12);
    LFS(0, sp + 16);
    STFS(R(3) + 1952, 2);
    STFS(R(3) + 1956, 1);
    STFS(R(3) + 1960, 0);
    STFS(R(3) + 1964, 3);
    { uint32_t ea_ = R(3) + 1948; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FAF60u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809FAF70: not read further (by use): no calls; fields + 1548 */
static void ef2_faf70(GM_CTX) {
    I2_FN(0x809FAF70u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1548);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1548;
    { ctx->lr = 0x809FAF9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(30) + 1976);
    NV_R(30, 0);
    for (;;) {
        R(12) = gm_u32(R(31) + 72);
        R(3) = R(31) + 72;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FAFB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 608);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809FAFE0: daEnFireSnake_c::removeCc (vtable 0x80AE9620 + 0x98) */
static void ef2_removeCc(GM_CTX) {
    I2_FN(0x809FAFE0u);
    NV_R(30, R(3));
    R(3) = R(3) + 328;
    BL(0x809FB000u, hle_removeFromList__13ActivePhysicsFv);
    NV_R(31, R(30) + 1976);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31) + 428;
        BL(0x809FB010u, hle_removeFromList__13ActivePhysicsFv);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 608);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809FB040: not read further (by use): no calls; fields + 172, + 176 */
static void ef2_fb040(GM_CTX) {
    R(0) = 5;
    R(4) = R(3) + 1912;
    R(5) = R(3) + 1904;
    ctx->ctr = R(0);
    for (;;) {
        LFS(0, R(5) + 0);
        STFS(R(4) + 0, 0);
        LFS(0, R(5) + 4);
        STFS(R(4) + 4, 0);
        LFS(0, R(5) - 8);
        STFS(R(4) - 8, 0);
        LFS(0, R(5) - 4);
        STFS(R(4) - 4, 0);
        LFS(0, R(5) - 16);
        STFS(R(4) - 16, 0);
        LFS(0, R(5) - 12);
        STFS(R(4) - 12, 0);
        LFS(0, R(5) - 24);
        STFS(R(4) - 24, 0);
        LFS(0, R(5) - 20);
        STFS(R(4) - 20, 0);
        LFS(0, R(5) - 32);
        STFS(R(4) - 32, 0);
        LFS(0, R(5) - 28);
        STFS(R(4) - 28, 0);
        LFS(0, R(5) - 40);
        STFS(R(4) - 40, 0);
        LFS(0, R(5) - 36);
        STFS(R(4) - 36, 0);
        LFS(0, R(5) - 48);
        STFS(R(4) - 48, 0);
        LFS(0, R(5) - 44);
        STFS(R(4) - 44, 0);
        LFS(0, R(5) - 56);
        STFS(R(4) - 56, 0);
        LFS(0, R(5) - 52);
        R(5) = R(5) - 64;
        STFS(R(4) - 52, 0);
        R(4) = R(4) - 64;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    LFS(1, R(3) + 176);
    LFS(0, R(3) + 172);
    STFS(R(3) + 1592, 0);
    STFS(R(3) + 1596, 1);
}

/* 0x809FB0F0: not read further (by use): no calls; fields + 912 */
static void ef2_fb0f0(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(0) = 2;
    R(5) = R(3) + 1976;
    R(6) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = R(6) + 1;
        R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
        R(4) = R(3) + R(0);
        LFS(0, R(4) + 1596);
        LFS(1, R(4) + 1592);
        STFS(R(5) + 416, 1);
        STFS(R(5) + 420, 0);
        R(0) = gm_u8(R(3) + 912);
        STFS(sp + 8, 1);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(sp + 12, 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(5) + 604);
            LFS(1, R(5) + 416);
            LFS(0, R(4) + 172);
            LFS(3, R(5) + 420);
            LFS(2, R(4) + 176);
            FS(0, F(1) - F(0));
            STFS(R(5) + 456, 0);
            FS(0, F(3) - F(2));
            STFS(R(5) + 460, 0);
        }
        R(0) = R(6) + 2;
        R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
        R(4) = R(3) + R(0);
        LFS(0, R(4) + 1596);
        LFS(1, R(4) + 1592);
        STFS(R(5) + 1024, 1);
        STFS(R(5) + 1028, 0);
        R(0) = gm_u8(R(3) + 912);
        STFS(sp + 8, 1);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(sp + 12, 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(5) + 1212);
            LFS(1, R(5) + 1024);
            LFS(0, R(4) + 172);
            LFS(3, R(5) + 1028);
            LFS(2, R(4) + 176);
            FS(0, F(1) - F(0));
            STFS(R(5) + 1064, 0);
            FS(0, F(3) - F(2));
            STFS(R(5) + 1068, 0);
        }
        R(5) = R(5) + 1216;
        R(6) = R(6) + 2;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x809FB1C0: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer, fn_801611C0, SinFIdx__Q24nw4r4mathFf, CosFIdx__Q24nw4r4mathFf; fields + 1920, + 1922, + 1924 */
static void ef2_fb1c0(GM_CTX) {
    I2_FN(0x809FB1C0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    NV_R(30, EF2_RO_FBE8);
    NV_R(29, R(3));
    BL(0x809FB1F4u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) == 0) {
        LFS(0, R(30) + 0);
        STFS(sp + 16, 0);
        STFS(sp + 20, 0);
    }
    LFS(1, sp + 20);
    LFS(2, sp + 16);
    BL(0x809FB214u, hle_fn_801611C0);
    st16(base, sp + 10, R(3));
    R(4) = sp + 10;
    NV_R(31, R(3));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 224);
    FS(1, F(0) * F(1));
    BL(0x809FB230u, hle_SinFIdx__Q24nw4r4mathFf);
    st16(base, sp + 8, R(31));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 224);
    FS(1, F(0) * F(1));
    BL(0x809FB24Cu, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, R(30) + 228);
    R(0) = 0;
    LFS(0, R(30) + 232);
    FS(1, F(2) * F(1));
    st16(base, (R(29) + 1924), R(0));
    FS(0, F(0) * F(31));
    FU(1) = fctiw_bits(F(1), 1);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 36);
    st16(base, (R(29) + 1922), R(3));
    st16(base, (R(29) + 1920), R(0));
}

/* 0x809FB2B0: not read further (by use): calls rndInt__8dGameComFUl */
static void ef2_fb2b0(GM_CTX) {
    I2_FN(0x809FB2B0u);
    R(3) = 3;
    BL(0x809FB2C4u, rndInt__8dGameComFUl_800B2EE0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(3) = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
    }
}

/* 0x809FB2F0: not read further (by use): no calls; fields + 220, + 224 */
static void ef2_fb2f0(GM_CTX) {
    LFS(2, R(3) + AC_SCALE_Y);
    R(4) = EF2_RO_FBE8;
    LFS(0, R(3) + AC_SCALE_X);
    LFS(3, R(4) + 236);
    LFS(1, R(4) + 212);
    FS(3, F(3) * F(2));
    LFS(2, R(4) + 0);
    FS(0, F(1) * F(0));
    STFS(R(3) + 356, 2);
    STFS(R(3) + 360, 3);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 3);
}

/* 0x809FB330: daEnFireSnake_c::calcEatInScale (vtable 0x80AE9620 + 0xAC) */
static void ef2_calcEatInScale(GM_CTX) {
    I2_FN(0x809FB330u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 168);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FB354u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80AD0000u;
    R(6) = 0x80B10000u;
    R(4) = 0x80B10000u;
    LFS(0, F_1_FC9C);
    R(5) = R(6) + 17984;
    LFS(2, EF2_BSS_4640);
    R(3) = R(4) + 17996;
    LFS(3, R(5) + 8);
    LFS(4, R(5) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(5, R(3) + 8);
    LFS(6, R(3) + 4);
    LFS(7, EF2_BSS_464C);
    STFS(sp + 32, 2);
    STFS(sp + 36, 4);
    STFS(sp + 40, 3);
    STFS(sp + 20, 7);
    STFS(sp + 24, 6);
    STFS(sp + 28, 5);
    if (CR_BIT(ctx, 0)) {
        FS(0, F(4) * F(1));
        FS(2, F(2) * F(1));
        FS(4, F(3) * F(1));
        STFS(sp + 36, 0);
        FS(3, F(7) * F(1));
        STFS(sp + 32, 2);
        FS(2, F(6) * F(1));
        FS(0, F(5) * F(1));
        STFS(sp + 40, 4);
        STFS(sp + 20, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 0);
    }
    LFS(2, sp + 32);
    LFS(1, sp + 36);
    LFS(0, sp + 40);
    STFS(R(31) + AC_SCALE_X, 2);
    LFS(4, sp + 20);
    LFS(3, sp + 24);
    LFS(2, sp + 28);
    STFS(R(31) + AC_SCALE_Y, 1);
    STFS(R(31) + AC_SCALE_Z, 0);
    STFS(R(31) + 2568, 4);
    STFS(R(31) + 2572, 3);
    STFS(R(31) + 2576, 2);
    STFS(R(31) + 3176, 4);
    STFS(R(31) + 3180, 3);
    STFS(R(31) + 3184, 2);
    STFS(R(31) + 3784, 4);
    STFS(R(31) + 3788, 3);
    STFS(R(31) + 3792, 2);
    STFS(R(31) + 4392, 4);
    STFS(R(31) + 4396, 3);
    STFS(R(31) + 4400, 2);
    NV_R(31, gm_u32(sp + 60));
    STFS(sp + 8, 4);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
}

/* 0x809FB450: daEnFireSnake_c::hitCallback_Ice (vtable 0x80AE9620 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void ef2_hitCallback_Ice(GM_CTX) {
    I2_FN(0x809FB450u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FB478u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(6) = gm_u8(R(3) + 0);
    R(6) = (int8_t)R(6);
    if (CMPU(R(6), 0x3u) <= 0) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(5) = 0x80430000u;
        LFS(1, DSCOREMNG_C_SMC_SCORE_X);
        LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
        R(4) = R(31);
        R(3) = gm_u32(R(3) - 24496);
        R(5) = 1;
        BL(0x809FB4ACu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EF2_SID_VANISH;
    ctx->ctr = R(12);
    { ctx->lr = 0x809FB4C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809FB4E0: probably a sound at a position (startSound / holdSound); calls ef2_fb550, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul, Delete__13dStageActor_cFUc (by use) */
static void ef2_playSound_b4e0(GM_CTX) {
    I2_FN(0x809FB4E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x809FB4FCu, hle_fn_3_58780);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x809FB510u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 439;
    R(6) = 0;
    BL(0x809FB524u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(0) = 1;
    gm_set_u8(R(30) + 912, (uint8_t)R(0));
    R(3) = R(30);
    R(4) = 1;
    BL(0x809FB538u, hle_Delete__13dStageActor_cFUc);
}

/* 0x809FB550: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 4440 (by use) */
static void ef2_effect_b550(GM_CTX) {
    I2_FN(0x809FB550u);
    R(6) = R(3) + AC_POS_X;
    R(4) = EF2_DATA_95CC;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 4440);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    R(3) = R(3) + 4440;
    { ctx->lr = 0x809FB59Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 4440);
    R(3) = R(28) + 4440;
    R(6) = R(28) + 172;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EF2_DATA_95E4;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809FB5C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(29, R(28) + 1976);
    NV_R(28, 0);
    NV_R(30, 0x80AF0000u);
    NV_R(31, 0x80AF0000u);
    for (;;) {
        R(3) = R(30) - 25244;
        R(5) = R(29) + 416;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x809FB5F0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = R(31) - 25272;
        R(5) = R(29) + 416;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x809FB608u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 608);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x809FB640: not read further (by use): calls rndInt__8dGameComFUl */
static void ef2_fb640(GM_CTX) {
    I2_FN(0x809FB640u);
    NV_R(31, R(3));
    R(3) = 2;
    BL(0x809FB65Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = R(3) + 3;
    gm_set_u32(R(31) + 4436, R(0));
}

/* 0x809FB680: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172 */
static void ef2_fb680(GM_CTX) {
    I2_FN(0x809FB680u);
    R(4) = 0x80AD0000u;
    LFS(31, F_96);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x809FB6B4u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(3) + 172);
            LFS(0, R(30) + AC_POS_X);
            FS(0, F(1) - F(0));
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            cr_fcmp(ctx, 0, F(0), F(31));
            if (CR_BIT(ctx, 0)) {
                R(3) = 1;
                return;
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x809FB710: daEnFireSnake_c::initializeState_DieFall (vtable 0x80AE9620 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void ef2_initializeState_DieFall(GM_CTX) {
    I2_FN(0x809FB710u);
    NV_R(31, EF2_RO_FBE8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FB740u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = gm_u32(R(30) + 1064);
    R(0) = 0;
    LFS(1, R(31) + 0);
    LFS(2, R(31) + 244);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    LFS(0, R(31) + 248);
    R(6) = gm_u8(R(30) + 1073);
    gm_set_u32(R(30) + 628, R(0));
    R(6) = (int8_t)R(6);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    STFS(R(30) + 252, 1);
    STFS(R(30) + AC_ACCEL_F, 1);
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, DSCOREMNG_C_SMC_SCORE_X);
            R(3) = gm_u32(R(3) - 24496);
            R(4) = R(30);
            LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
            BL(0x809FB7ACu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        } else {
            if (CMPS(R(6), 50) == 0) {
                R(3) = 0x80430000u;
                LFS(2, R(31) + 252);
                R(3) = gm_u32(R(3) - 24496);
                R(4) = R(30);
                BL(0x809FB7CCu, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
            }
        }
    }
    R(0) = gm_u8(R(30) + 913);
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(0, R(31) + 256);
        STFS(R(30) + AC_POS_Z, 0);
    } else {
        LFS(0, R(31) + 260);
        STFS(R(30) + AC_POS_Z, 0);
    }
    R(5) = R(31) + 148;
    R(4) = 0x80B10000u;
    LFS(1, R(5) + 4);
    R(3) = R(4) + 17984;
    LFS(0, EF2_BSS_4640);
    LFS(3, R(31) + 264);
    FS(1, F(1) - F(0));
    LFS(2, R(5) + 8);
    LFS(0, R(31) + 0);
    FS(1, F(1) / F(3));
    STFS(R(30) + 1928, 1);
    LFS(1, R(3) + 4);
    FS(1, F(2) - F(1));
    STFS(R(30) + 1936, 0);
    FS(0, F(1) / F(3));
    STFS(R(30) + 1932, 0);
}

/* 0x809FB850: daEnFireSnake_c::finalizeState_DieFall (vtable 0x80AE9620 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void ef2_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x809FB860: daEnFireSnake_c::executeState_DieFall (vtable 0x80AE9620 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ef2_executeState_DieFall(GM_CTX) {
    I2_FN(0x809FB860u);
    NV_R(31, R(3));
    BL(0x809FB878u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809FB880u, hle_doSpriteMovement);
    LFS(1, R(31) + AC_SCALE_X);
    R(3) = 0x80B10000u;
    LFS(0, R(31) + 1928);
    LFS(3, R(31) + AC_SCALE_Y);
    FS(4, F(1) - F(0));
    LFS(2, R(31) + 1932);
    LFS(1, R(31) + AC_SCALE_Z);
    LFS(0, R(31) + 1936);
    FS(2, F(3) - F(2));
    STFS(R(31) + AC_SCALE_X, 4);
    FS(0, F(1) - F(0));
    STFS(R(31) + AC_SCALE_Y, 2);
    STFS(R(31) + AC_SCALE_Z, 0);
    LFS(0, EF2_BSS_4640);
    cr_fcmp(ctx, 0, F(4), F(0));
    if (!CR_BIT(ctx, 0)) {
        R(3) = R(3) + 17984;
        LFS(0, R(3) + 4);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
    }
    R(3) = 0x80B10000u;
    LFS(0, EF2_BSS_4640);
    R(3) = R(3) + 17984;
    STFS(R(31) + AC_SCALE_X, 0);
    LFS(0, R(3) + 4);
    STFS(R(31) + AC_SCALE_Y, 0);
    LFS(0, R(3) + 8);
    STFS(R(31) + AC_SCALE_Z, 0);
}

/* 0x809FB910: daEnFireSnake_c::initializeState_Wait (its StateID's, sinit) */
static void ef2_initializeState_Wait(GM_CTX) {
    R(5) = gm_u32(R(3) + 4436);
    R(4) = 0x80AD0000u;
    LFS(0, F_0_FBE8);
    { uint32_t a_ = R(5); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    STFS(R(3) + 232, 0);
    gm_set_u32(R(3) + 4436, R(0));
    STFS(R(3) + 236, 0);
    STFS(R(3) + 240, 0);
    if (CR_BIT(ctx, 1)) {
        R(0) = 16;
        st16(base, (R(3) + 1280), R(0));
        return;
    }
    R(0) = 1;
    st16(base, (R(3) + 1280), R(0));
}

/* 0x809FB950: daEnFireSnake_c::finalizeState_Wait (its StateID's, sinit) */
static void ef2_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809FB960: daEnFireSnake_c::executeState_Wait (its StateID's, sinit) */
static void ef2_executeState_Wait(GM_CTX) {
    I2_FN(0x809FB960u);
    NV_R(31, R(3));
    BL(0x809FB978u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809FB980u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809FB988u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        R(4) = R(31) + AC_POS_X;
        BL(0x809FB9B4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = EF2_SID_MOVE_ST;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FB9D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809FB9F0: daEnFireSnake_c::initializeState_Shake (its StateID's, sinit) */
static void ef2_initializeState_Shake(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(2, F_0_FBE8);
    R(6) = 60;
    LFS(1, R(3) + AC_POS_X);
    R(5) = 0;
    LFS(0, F_0_75);
    R(0) = 2048;
    st16(base, (R(3) + 1280), R(6));
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + 4428, 1);
    st16(base, (R(3) + 4420), R(5));
    st16(base, (R(3) + 4422), R(0));
    STFS(R(3) + 4424, 0);
}

/* 0x809FBA40: daEnFireSnake_c::finalizeState_Shake (its StateID's, sinit) */
static void ef2_finalizeState_Shake(GM_CTX) {
    return;
}

/* 0x809FBA50: daEnFireSnake_c::executeState_Shake (its StateID's, sinit) */
static void ef2_executeState_Shake(GM_CTX) {
    I2_FN(0x809FBA50u);
    gptr sp = gm_frame_sp;
    NV_R(31, EF2_RO_FBE8);
    NV_R(30, R(3));
    BL(0x809FBA74u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809FBA7Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x809FBA84u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = ld16(base, (R(30) + 1280));
        LFS(0, R(31) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(30) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(30) + 4428);
            STFS(R(30) + AC_POS_X, 0);
            return;
        }
    }
    R(3) = (int16_t)ld16(base, (R(30) + 4422));
    R(0) = R(3) + 512;
    st16(base, (R(30) + 4422), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), 6144) > 0) {
        R(0) = 6144;
        st16(base, (R(30) + 4422), R(0));
    }
    LFS(2, R(30) + 4424);
    LFS(1, R(31) + 272);
    LFS(0, R(31) + 208);
    FS(1, F(2) + F(1));
    R(3) = (int16_t)ld16(base, (R(30) + 4420));
    R(0) = (int16_t)ld16(base, (R(30) + 4422));
    STFS(R(30) + 4424, 1);
    R(0) = R(3) + R(0);
    cr_fcmp(ctx, 0, F(1), F(0));
    st16(base, (R(30) + 4420), R(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + 4424, 0);
    }
    R(0) = (int16_t)ld16(base, (R(30) + 4420));
    R(3) = sp + 8;
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 224);
    FS(1, F(0) * F(1));
    BL(0x809FBB18u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(3, R(30) + 4424);
    LFS(2, R(30) + AC_SCALE_Y);
    FS(4, F(3) * F(1));
    LFS(0, R(31) + 276);
    LFS(3, R(30) + 4428);
    FS(1, F(2) - F(0));
    LFS(0, R(31) + 280);
    FS(2, F(3) + F(4));
    STFS(R(30) + AC_SCALE_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(30) + AC_POS_X, 2);
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + AC_SCALE_Y, 0);
    }
    LFS(2, R(30) + AC_SCALE_X);
    LFS(1, R(31) + 284);
    LFS(0, R(31) + 288);
    FS(1, F(2) + F(1));
    STFS(R(30) + AC_SCALE_X, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + AC_SCALE_X, 0);
    }
}

/* 0x809FBB90: daEnFireSnake_c::initializeState_LargeWait (its StateID's, sinit) */
static void ef2_initializeState_LargeWait(GM_CTX) {
    I2_FN(0x809FBB90u);
    gptr sp = gm_frame_sp;
    R(4) = EF2_DATA_9600;
    NV_R(31, EF2_RO_FBE8);
    NV_R(30, R(3));
    R(3) = R(3) + 1372;
    BL(0x809FBBC0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1440;
    R(4) = R(30) + 1376;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809FBBD8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 244);
    R(3) = R(30) + 1376;
    R(4) = R(30) + 1440;
    BL(0x809FBBE8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 208);
    R(3) = R(30) + 1440;
    BL(0x809FBBF4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 208);
    R(3) = R(30) + 1548;
    R(4) = 0;
    BL(0x809FBC04u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    LFS(0, R(31) + 0);
    R(0) = 1;
    R(3) = 10;
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    st16(base, (R(30) + 1280), R(3));
    gm_set_u32(R(30) + 4432, R(0));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x809FBC40: daEnFireSnake_c::finalizeState_LargeWait (its StateID's, sinit) */
static void ef2_finalizeState_LargeWait(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 1;
    gm_set_u32(R(3) + 4432, R(0));
    R(3) = R(3) + 1548;
    LFS(1, F_1_FC9C);
    R(4) = 0;
    hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi(ctx, base); return;
}

/* 0x809FBC60: daEnFireSnake_c::executeState_LargeWait (its StateID's, sinit) */
static void ef2_executeState_LargeWait(GM_CTX) {
    I2_FN(0x809FBC60u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1376);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1376;
    { ctx->lr = 0x809FBC90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x809FBC98u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x809FBCA0u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    BL(0x809FBCA8u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x809FBCD4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 438;
    R(7) = 0;
    BL(0x809FBCECu, fn_80198660);
    R(0) = ld16(base, (R(29) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EF2_SID_MOVE_ST;
        ctx->ctr = R(12);
        { ctx->lr = 0x809FBD14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(29) + 4432, R(0));
    }
}

/* 0x809FBD40: daEnFireSnake_c::initializeState_Vanish (its StateID's, sinit) */
static void ef2_initializeState_Vanish(GM_CTX) {
    R(4) = 0x80B10000u;
    R(6) = EF2_RO_FBE8;
    LFS(0, EF2_BSS_4640);
    R(5) = R(6) + 148;
    LFS(3, R(6) + 292);
    LFS(1, R(5) + 4);
    R(4) = R(4) + 17984;
    LFS(2, R(5) + 8);
    FS(1, F(1) - F(0));
    LFS(0, R(6) + 0);
    FS(1, F(1) / F(3));
    STFS(R(3) + 1928, 1);
    LFS(1, R(4) + 4);
    FS(1, F(2) - F(1));
    STFS(R(3) + 1936, 0);
    FS(0, F(1) / F(3));
    STFS(R(3) + 1932, 0);
}

/* 0x809FBD90: daEnFireSnake_c::finalizeState_Vanish (its StateID's, sinit) */
static void ef2_finalizeState_Vanish(GM_CTX) {
    return;
}

/* 0x809FBDA0: daEnFireSnake_c::executeState_Vanish (its StateID's, sinit) */
static void ef2_executeState_Vanish(GM_CTX) {
    I2_FN(0x809FBDA0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FBDC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + AC_SCALE_X);
    R(3) = 0x80B10000u;
    LFS(0, R(31) + 1928);
    LFS(3, R(31) + AC_SCALE_Y);
    FS(4, F(1) - F(0));
    LFS(2, R(31) + 1932);
    LFS(1, R(31) + AC_SCALE_Z);
    LFS(0, R(31) + 1936);
    FS(2, F(3) - F(2));
    STFS(R(31) + AC_SCALE_X, 4);
    FS(0, F(1) - F(0));
    STFS(R(31) + AC_SCALE_Y, 2);
    STFS(R(31) + AC_SCALE_Z, 0);
    LFS(0, EF2_BSS_4640);
    if (!wm_fle(GM_PASS, 4, 0)) {
        R(3) = R(3) + 17984;
        LFS(0, R(3) + 4);
        if (!wm_fle(GM_PASS, 2, 0)) {
            return;
        }
    }
    R(3) = 0x80B10000u;
    LFS(0, EF2_BSS_4640);
    R(5) = R(3) + 17984;
    STFS(R(31) + AC_SCALE_X, 0);
    R(3) = R(31);
    R(4) = EF2_SID_VANISH_ED;
    LFS(0, R(5) + 4);
    STFS(R(31) + AC_SCALE_Y, 0);
    LFS(0, R(5) + 8);
    STFS(R(31) + AC_SCALE_Z, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FBE58u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809FBE70: daEnFireSnake_c::initializeState_Vanish_Ed (its StateID's, sinit) */
static void ef2_initializeState_Vanish_Ed(GM_CTX) {
    I2_FN(0x809FBE70u);
    NV_R(31, R(3));
    BL(0x809FBE88u, hle_fn_3_58710);
    R(0) = 30;
    st16(base, (R(31) + 1280), R(0));
}

/* 0x809FBEB0: daEnFireSnake_c::finalizeState_Vanish_Ed (its StateID's, sinit) */
static void ef2_finalizeState_Vanish_Ed(GM_CTX) {
    return;
}

/* 0x809FBEC0: daEnFireSnake_c::executeState_Vanish_Ed (its StateID's, sinit) */
static void ef2_executeState_Vanish_Ed(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1280));
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x809FBED4: (empty; no StateID or vtable here refers to it) (by use) */
static void ef2_noop_fbed4(GM_CTX) {
    return;
}

/* 0x809FBEE0: daEnFireSnake_c::initializeState_Hide (its StateID's, sinit) */
static void ef2_initializeState_Hide(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = -32768;
    LFS(0, F_0_FBE8);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
}

/* 0x809FBF00: daEnFireSnake_c::finalizeState_Hide (its StateID's, sinit) */
static void ef2_finalizeState_Hide(GM_CTX) {
    return;
}

/* 0x809FBF10: daEnFireSnake_c::executeState_Hide (its StateID's, sinit) */
static void ef2_executeState_Hide(GM_CTX) {
    I2_FN(0x809FBF10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809FBF28u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809FBF30u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809FBF38u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = 0x80AD0000u;
    LFS(1, F_4);
    R(3) = R(31) + 4736;
    LFS(0, R(31) + AC_POS_Y);
    R(4) = EF2_DATA_9608;
    LFS(3, R(31) + AC_POS_Z);
    R(6) = sp + 8;
    LFS(2, R(31) + AC_POS_X);
    FS(0, F(1) + F(0));
    STFS(sp + 8, 2);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 12, 0);
    STFS(sp + 16, 3);
    R(12) = gm_u32(R(31) + 4736);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FBF9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809FBFA4u, hle_fn_3_588B0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EF2_SID_APPEAR;
        ctx->ctr = R(12);
        { ctx->lr = 0x809FBFC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809FBFE0: daEnFireSnake_c::initializeState_Appear (its StateID's, sinit) */
static void ef2_initializeState_Appear(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_FBE8);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x809FC000: daEnFireSnake_c::finalizeState_Appear (its StateID's, sinit) */
static void ef2_finalizeState_Appear(GM_CTX) {
    return;
}

/* 0x809FC010: daEnFireSnake_c::executeState_Appear (its StateID's, sinit) */
static void ef2_executeState_Appear(GM_CTX) {
    I2_FN(0x809FC010u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809FC028u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809FC030u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809FC038u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = 0x80AD0000u;
    LFS(1, F_4);
    R(3) = R(31) + 4736;
    LFS(0, R(31) + AC_POS_Y);
    R(4) = EF2_DATA_9608;
    LFS(3, R(31) + AC_POS_Z);
    R(6) = sp + 8;
    LFS(2, R(31) + AC_POS_X);
    FS(0, F(1) + F(0));
    STFS(sp + 8, 2);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 12, 0);
    STFS(sp + 16, 3);
    R(12) = gm_u32(R(31) + 4736);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FC09Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = R(3) + 1024;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(3) = (int16_t)R(0);
    BL(0x809FC0B0u, abs_802DE514);
    if (CMPS(R(3), 1024) < 0) {
        R(0) = 0;
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        R(3) = R(31);
        R(4) = R(31) + AC_POS_X;
        BL(0x809FC0CCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = EF2_SID_MOVE_ST;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FC0ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809FC100: daEnFireSnake_c::initializeState_Move_St (its StateID's, sinit) */
static void ef2_initializeState_Move_St(GM_CTX) {
    I2_FN(0x809FC100u);
    gptr sp = gm_frame_sp;
    R(4) = EF2_DATA_94E0;
    NV_R(31, EF2_RO_FBE8);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(3) = R(3) + 1372;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809FC13Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1440;
    R(4) = R(30) + 1376;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x809FC154u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 244);
    R(3) = R(30) + 1376;
    R(4) = R(30) + 1440;
    BL(0x809FC164u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 180);
    R(3) = R(30) + 1440;
    BL(0x809FC170u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x809FC17Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = gm_u32(R(30) + 4436);
    LFS(0, R(31) + 0);
    R(0) = R(4) - 1;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    gm_set_u32(R(30) + 4436, R(0));
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x809FC1C0: daEnFireSnake_c::finalizeState_Move_St (its StateID's, sinit) */
static void ef2_finalizeState_Move_St(GM_CTX) {
    return;
}

/* 0x809FC1D0: daEnFireSnake_c::executeState_Move_St (its StateID's, sinit) */
static void ef2_executeState_Move_St(GM_CTX) {
    I2_FN(0x809FC1D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EF2_BSS_4640);
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1376);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1376;
    { ctx->lr = 0x809FC20Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    BL(0x809FC214u, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x809FC21Cu, hle_doSpriteMovement);
    R(3) = R(28) + 492;
    BL(0x809FC224u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(28) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FC24Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 360;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FC260u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        NV_R(30, gm_u32(R(28) + 0));
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(3) = sp + 8;
        R(4) = R(28) + AC_POS_X;
        BL(0x809FC280u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(5) = R(30);
        R(6) = sp + 8;
        R(4) = 438;
        R(7) = 0;
        BL(0x809FC298u, fn_80198660);
    }
    R(3) = R(28) + 1440;
    BL(0x809FC2A0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = gm_u32(R(28) + 4436);
    if (CMPS(R(0), 0) > 0) {
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FC2C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 360;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FC2DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(4) = R(31) + 488;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809FC2FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(4) = R(31) + 168;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FC318u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(28);
    BL(0x809FC324u, hle_fn_3_58870);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(4) = R(31) + 424;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FC33Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809FC360: daEnFireSnake_c::initializeState_Move (its StateID's, sinit) */
static void ef2_initializeState_Move(GM_CTX) {
    I2_FN(0x809FC360u);
    gptr sp = gm_frame_sp;
    R(4) = EF2_DATA_94F8;
    NV_R(31, EF2_RO_FBE8);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(3) = R(3) + 1372;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809FC39Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1440;
    R(4) = R(30) + 1376;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x809FC3B4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 244);
    R(3) = R(30) + 1376;
    R(4) = R(30) + 1440;
    BL(0x809FC3C4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 180);
    R(3) = R(30) + 1440;
    BL(0x809FC3D0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(30) + AC_POS_Y);
    R(0) = 0;
    gm_set_u32(R(30) + 1940, R(0));
    R(3) = R(30) + 492;
    STFS(R(30) + 1944, 0);
    BL(0x809FC3E8u, checkFootEnm__5dBc_cFv_80072BC0);
    R(0) = gm_u32(R(30) + 628);
    R(0) = R(0) & 0x200000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x809FC3FCu, hle_fn_3_584E0);
        gm_set_u32(R(30) + 1940, R(3));
    }
    R(4) = gm_u8(R(30) + 840);
    R(3) = R(31) + 296;
    R(0) = gm_u32(R(30) + 1940);
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(1, R(31) + 248);
    LFS(2, R(3) + R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(31) + 0);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_MAX_X, 2);
    STFS(R(30) + AC_SPEED_MAX_Y, 1);
    STFS(R(30) + 252, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 2;
        BL(0x809FC43Cu, rndInt__8dGameComFUl_800B2EE0);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + 304;
        LFS(0, R(3) + R(0));
        STFS(R(30) + AC_SPEED_Y, 0);
    } else {
        LFS(0, R(31) + 208);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
}

/* 0x809FC470: daEnFireSnake_c::finalizeState_Move (its StateID's, sinit) */
static void ef2_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x809FC480: daEnFireSnake_c::executeState_Move (its StateID's, sinit) */
static void ef2_executeState_Move(GM_CTX) {
    I2_FN(0x809FC480u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1376);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1376;
    { ctx->lr = 0x809FC4A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809FC4B0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809FC4B8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x809FC4C4u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_FBE8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = 0x80AD0000u;
            LFS(0, F_M0_2);
            FS(0, F(1) * F(0));
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 492;
    BL(0x809FC4F8u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x809FC518u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(3) = R(31) + 492;
    BL(0x809FC534u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EF2_SID_MOVE_ED;
        ctx->ctr = R(12);
        { ctx->lr = 0x809FC558u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809FC570: daEnFireSnake_c::initializeState_Move_Ed (its StateID's, sinit) */
static void ef2_initializeState_Move_Ed(GM_CTX) {
    I2_FN(0x809FC570u);
    gptr sp = gm_frame_sp;
    R(4) = EF2_DATA_9518;
    NV_R(31, EF2_RO_FBE8);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(3) = R(3) + 1372;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809FC5ACu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1440;
    R(4) = R(30) + 1376;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x809FC5C4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 244);
    R(3) = R(30) + 1376;
    R(4) = R(30) + 1440;
    BL(0x809FC5D4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 180);
    R(3) = R(30) + 1440;
    BL(0x809FC5E0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 0);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x809FC610: daEnFireSnake_c::finalizeState_Move_Ed (its StateID's, sinit) */
static void ef2_finalizeState_Move_Ed(GM_CTX) {
    return;
}

/* 0x809FC620: daEnFireSnake_c::executeState_Move_Ed (its StateID's, sinit) */
static void ef2_executeState_Move_Ed(GM_CTX) {
    I2_FN(0x809FC620u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1376);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1376;
    { ctx->lr = 0x809FC648u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809FC650u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809FC658u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809FC660u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1440;
    BL(0x809FC67Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EF2_SID_MOVE_ST;
        ctx->ctr = R(12);
        { ctx->lr = 0x809FC6A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809FC6C0: daEnFireSnake_c::initializeState_LargeMove (its StateID's, sinit) */
static void ef2_initializeState_LargeMove(GM_CTX) {
    I2_FN(0x809FC6C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EF2_RO_FBE8);
    NV_R(30, R(3));
    BL(0x809FC6E4u, hle_fn_3_59590);
    LFS(1, R(31) + 180);
    R(3) = R(30) + 1440;
    BL(0x809FC6F0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 208);
    R(3) = R(30) + 1548;
    R(4) = 0;
    BL(0x809FC700u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    LFS(1, R(31) + 180);
    R(3) = R(30) + 1500;
    R(4) = 0;
    BL(0x809FC710u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(9) = 25;
    R(8) = R(31) + 148;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    R(5) = R(9) ^ 0x80000000u;
    LFS(2, R(8) + 4);
    LFS(1, R(30) + AC_SCALE_X);
    R(4) = R(30);
    gm_set_u32(sp + 12, R(5));
    R(3) = R(30) + 492;
    FS(6, F(2) - F(1));
    { uint32_t ea_ = (R(31) + 184); FU(5) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(5));
    R(5) = R(31) + 112;
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    R(6) = R(31) + 124;
    gm_set_u32(sp + 16, R(0));
    FS(4, F(2) - F(5));
    LFS(0, R(31) + 0);
    R(7) = R(31) + 136;
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    LFS(3, R(8) + 8);
    LFS(2, R(30) + AC_SCALE_Y);
    FS(1, F(1) - F(5));
    STFS(R(30) + 1936, 0);
    FS(2, F(3) - F(2));
    FS(3, F(6) / F(4));
    st16(base, (R(30) + 1280), R(9));
    STFS(R(30) + 1928, 3);
    FS(0, F(2) / F(1));
    STFS(R(30) + 1932, 0);
    BL(0x809FC790u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
}

/* 0x809FC7B0: daEnFireSnake_c::finalizeState_LargeMove (its StateID's, sinit) */
static void ef2_finalizeState_LargeMove(GM_CTX) {
    return;
}

/* 0x809FC7C0: daEnFireSnake_c::executeState_LargeMove (its StateID's, sinit) */
static void ef2_executeState_LargeMove(GM_CTX) {
    I2_FN(0x809FC7C0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1376);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1376;
    { ctx->lr = 0x809FC7F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x809FC7F8u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x809FC800u, hle_doSpriteMovement);
    R(0) = ld16(base, (R(29) + 1280));
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(29) + AC_SCALE_X);
        LFS(0, R(29) + 1928);
        LFS(3, R(29) + AC_SCALE_Y);
        FS(4, F(1) + F(0));
        LFS(2, R(29) + 1932);
        LFS(1, R(29) + AC_SCALE_Z);
        LFS(0, R(29) + 1936);
        FS(2, F(3) + F(2));
        STFS(R(29) + AC_SCALE_X, 4);
        FS(0, F(1) + F(0));
        STFS(R(29) + AC_SCALE_Y, 2);
        STFS(R(29) + AC_SCALE_Z, 0);
    } else {
        R(3) = EF2_RO_FC7C;
        LFS(1, R(3) + 4);
        LFS(0, R(3) + 8);
        STFS(R(29) + AC_SCALE_X, 1);
        STFS(R(29) + AC_SCALE_Y, 0);
    }
    R(3) = R(29) + 492;
    BL(0x809FC860u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x809FC880u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x809FC8A0u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x809FC8CCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 438;
    R(7) = 0;
    BL(0x809FC8E4u, fn_80198660);
    R(3) = R(29) + 492;
    BL(0x809FC8ECu, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = ld16(base, (R(29) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EF2_SID_LARGEWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x809FC91Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809FC940: daEnFireSnake_c::initializeState_SmallMove (its StateID's, sinit) */
static void ef2_initializeState_SmallMove(GM_CTX) {
    I2_FN(0x809FC940u);
    gptr sp = gm_frame_sp;
    NV_R(31, EF2_RO_FBE8);
    NV_R(30, R(3));
    BL(0x809FC964u, hle_fn_3_59590);
    R(3) = 45;
    R(0) = 0x43300000u;
    R(6) = R(3) ^ 0x80000000u;
    st16(base, (R(30) + 1280), R(3));
    R(7) = R(31) + 148;
    R(3) = 0x80B10000u;
    gm_set_u32(sp + 12, R(6));
    R(8) = R(3) + 17984;
    LFS(1, EF2_BSS_4640);
    R(4) = R(30);
    gm_set_u32(sp + 8, R(0));
    R(3) = R(30) + 492;
    LFS(2, R(7) + 4);
    R(5) = R(31) + 76;
    { uint32_t ea_ = (R(31) + 184); FU(4) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(2, F(2) - F(1));
    gm_set_u32(sp + 20, R(6));
    R(6) = R(31) + 88;
    FS(1, F(0) - F(4));
    LFS(3, R(7) + 8);
    gm_set_u32(sp + 16, R(0));
    LFS(0, R(31) + 0);
    R(7) = R(31) + 100;
    FS(2, F(2) / F(1));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    STFS(R(30) + 1928, 2);
    FS(1, F(1) - F(4));
    LFS(2, R(8) + 4);
    FS(2, F(3) - F(2));
    STFS(R(30) + 1936, 0);
    FS(0, F(2) / F(1));
    STFS(R(30) + 1932, 0);
    BL(0x809FC9ECu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
}

/* 0x809FCA10: daEnFireSnake_c::finalizeState_SmallMove (its StateID's, sinit) */
static void ef2_finalizeState_SmallMove(GM_CTX) {
    return;
}

/* 0x809FCA20: daEnFireSnake_c::executeState_SmallMove (its StateID's, sinit) */
static void ef2_executeState_SmallMove(GM_CTX) {
    I2_FN(0x809FCA20u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1376);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1376;
    { ctx->lr = 0x809FCA50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x809FCA58u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x809FCA60u, hle_doSpriteMovement);
    R(0) = ld16(base, (R(29) + 1280));
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(29) + AC_SCALE_X);
        LFS(0, R(29) + 1928);
        LFS(3, R(29) + AC_SCALE_Y);
        FS(4, F(1) - F(0));
        LFS(2, R(29) + 1932);
        LFS(1, R(29) + AC_SCALE_Z);
        LFS(0, R(29) + 1936);
        FS(2, F(3) - F(2));
        STFS(R(29) + AC_SCALE_X, 4);
        FS(0, F(1) - F(0));
        STFS(R(29) + AC_SCALE_Y, 2);
        STFS(R(29) + AC_SCALE_Z, 0);
    } else {
        R(4) = 0x80AD0000u;
        R(3) = R(29) + 1500;
        LFS(1, F_0_FBE8);
        R(4) = 0;
        BL(0x809FCAB4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        R(3) = 0x80B10000u;
        LFS(0, EF2_BSS_4640);
        R(3) = R(3) + 17984;
        STFS(R(29) + AC_SCALE_X, 0);
        LFS(0, R(3) + 4);
        STFS(R(29) + AC_SCALE_Y, 0);
    }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x809FCAE4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 438;
    R(7) = 0;
    BL(0x809FCAFCu, fn_80198660);
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x809FCB08u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, F_0_FBE8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = 0x80AD0000u;
            LFS(0, F_M0_2);
            FS(0, F(1) * F(0));
            STFS(R(29) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(29) + 492;
    BL(0x809FCB3Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x809FCB5Cu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(3) = R(29) + 492;
    BL(0x809FCB78u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EF2_SID_MOVE_ED;
        ctx->ctr = R(12);
        { ctx->lr = 0x809FCB9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809FCBC0: daEnFireSnake_c::initializeState_SmallMove_Ed (its StateID's, sinit) */
static void ef2_initializeState_SmallMove_Ed(GM_CTX) {
    hle_fn_3_597A0(ctx, base); return;
}

/* 0x809FCBD0: daEnFireSnake_c::finalizeState_SmallMove_Ed (its StateID's, sinit) */
static void ef2_finalizeState_SmallMove_Ed(GM_CTX) {
    return;
}

/* 0x809FCBE0: daEnFireSnake_c::executeState_SmallMove_Ed (its StateID's, sinit) */
static void ef2_executeState_SmallMove_Ed(GM_CTX) {
    I2_FN(0x809FCBE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1376);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1376;
    { ctx->lr = 0x809FCC08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809FCC10u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809FCC18u, hle_doSpriteMovement);
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(31) + AC_SCALE_X);
        LFS(0, R(31) + 1928);
        LFS(3, R(31) + AC_SCALE_Y);
        FS(4, F(1) - F(0));
        LFS(2, R(31) + 1932);
        LFS(1, R(31) + AC_SCALE_Z);
        LFS(0, R(31) + 1936);
        FS(2, F(3) - F(2));
        STFS(R(31) + AC_SCALE_X, 4);
        FS(0, F(1) - F(0));
        STFS(R(31) + AC_SCALE_Y, 2);
        STFS(R(31) + AC_SCALE_Z, 0);
    } else {
        R(4) = 0x80AD0000u;
        R(3) = R(31) + 1500;
        LFS(1, F_0_FBE8);
        R(4) = 0;
        BL(0x809FCC6Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        R(3) = 0x80B10000u;
        LFS(0, EF2_BSS_4640);
        R(3) = R(3) + 17984;
        STFS(R(31) + AC_SCALE_X, 0);
        LFS(0, R(3) + 4);
        STFS(R(31) + AC_SCALE_Y, 0);
    }
    R(3) = R(31) + 492;
    BL(0x809FCC8Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FBE8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1440;
    BL(0x809FCCA8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = ld16(base, (R(31) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EF2_SID_MOVE_ST;
            ctx->ctr = R(12);
            { ctx->lr = 0x809FCCD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809FCCF0: a member's virtual (its vtable 0x80AE98A0 + 0xC) (by use) */
static void ef2_mvt98A0_C(GM_CTX) {
    I2_FN(0x809FCCF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x809FCD2Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = EF2_DATA_95A4;
    BL(0x809FCD50u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(7) = gm_u32(R(30) + 4);
        R(0) = 0x43300000u;
        R(5) = 0x80AD0000u;
        gm_set_u32(sp + 48, R(0));
        R(9) = (int16_t)ld16(base, (R(7) + 1920));
        R(3) = R(31);
        R(8) = (int16_t)ld16(base, (R(7) + 1922));
        R(4) = sp + 32;
        R(6) = ((int32_t)R(9) * 90);
        R(7) = (int16_t)ld16(base, (R(7) + 1924));
        { uint32_t ea_ = (R(5) - 864); FU(1) = ld64(base, ea_); }
        gm_set_u32(sp + 56, R(0));
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(5) = (v_ >> 14); }
        gm_set_u32(sp + 64, R(0));
        { uint64_t t_ = (uint64_t)(R(5)) + (0) + ctx->xer_ca; R(5) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = ((int32_t)R(8) * 90);
        R(5) = R(5) ^ 0x80000000u;
        gm_set_u32(sp + 52, R(5));
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(5) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        st16(base, sp + 24, R(9));
        R(0) = ((int32_t)R(7) * 90);
        FS(31, F(0) - F(1));
        R(5) = R(5) ^ 0x80000000u;
        gm_set_u32(sp + 60, R(5));
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        st16(base, sp + 26, R(8));
        R(0) = R(0) ^ 0x80000000u;
        FS(30, F(0) - F(1));
        gm_set_u32(sp + 68, R(0));
        { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
        st16(base, sp + 28, R(7));
        FS(29, F(0) - F(1));
        st16(base, sp + 16, R(9));
        st16(base, sp + 18, R(8));
        st16(base, sp + 20, R(7));
        st16(base, sp + 8, R(9));
        st16(base, sp + 10, R(8));
        st16(base, sp + 12, R(7));
        BL(0x809FCE04u, hle_fn_80241710);
        LFS(2, sp + 40);
        R(3) = R(31);
        LFS(1, sp + 32);
        R(4) = sp + 32;
        LFS(0, sp + 36);
        FS(2, F(2) + F(29));
        FS(1, F(1) + F(31));
        FS(0, F(0) + F(30));
        STFS(sp + 40, 2);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        BL(0x809FCE34u, hle_fn_80241AA0);
    }
}

/* 0x809FCE70: daEnFireSnake_c::quakeAction (vtable 0x80AE9620 + 0x214; the slot's name from NSMBW-Decomp's dEn_c) */
static void ef2_quakeAction(GM_CTX) {
    return;
}

/* 0x809FCE80: daEnFireSnake_c::hitCallback_HipAttk (vtable 0x80AE9620 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ef2_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x809FCE90: daEnFireSnake_c::hitCallback_Fire (vtable 0x80AE9620 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void ef2_hitCallback_Fire(GM_CTX) {
    I2_FN(0x809FCE90u);
    BL(0x809FCEA0u, fn_80097E50);
    R(3) = 0;
}

/* 0x809FCEC0: daEnFireSnake_c::dtor (vtable 0x80AE9620 + 0x48) */
static void ef2_dtor(GM_CTX) {
    I2_FN(0x809FCEC0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x13A8u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809FCF04u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809FCF18u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x1280u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809FCF34u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809FCF48u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x1158u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809FCF64u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809FCF78u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1976;
    R(4) = FN_EF2_FA1A0;
    R(5) = 608;
    R(6) = 4;
    BL(0x809FCF90u, __destroy_arr_802DCA98);
    R(3) = R(29) + 1592;
    R(4) = D_809A2F20;
    R(5) = 8;
    R(6) = 41;
    BL(0x809FCFA8u, __destroy_arr_802DCA98);
    R(3) = R(29) + 1548;
    R(4) = -1;
    BL(0x809FCFB4u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1500;
    R(4) = -1;
    BL(0x809FCFC0u, hle___dt__Q23m3d11anmTexPat_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x5A0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809FCFD0u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1376;
    R(4) = -1;
    BL(0x809FCFDCu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = -1;
    BL(0x809FCFE8u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x809FCFF4u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x809FD000u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809FD010u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809FD030: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ef2_sinit(GM_CTX) {
    I2_FN(0x809FD030u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 544;
    NV_R(29, EF2_PROFILE);
    R(3) = 0x80AD0000u;
    NV_R(28, EF2_BSS_4640);
    LFS(0, F_1_FC9C);
    R(3) = R(29) + 1096;
    R(6) = R(29) + 1108;
    NV_R(31, R(28) + 0);
    NV_R(30, R(28) + 12);
    R(5) = R(29) + 1120;
    NV_R(27, gm_u32(R(29) + 1096));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1600;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 40;
    R(10) = gm_u32(R(29) + 1108);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1120);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(28) + 0, 0);
    STFS(R(31) + 4, 0);
    STFS(R(31) + 8, 0);
    STFS(R(28) + 12, 0);
    STFS(R(30) + 4, 0);
    STFS(R(30) + 8, 0);
    gm_set_u32(sp + 476, R(27));
    gm_set_u32(sp + 480, R(12));
    gm_set_u32(sp + 484, R(11));
    gm_set_u32(sp + 488, R(10));
    gm_set_u32(sp + 492, R(9));
    gm_set_u32(sp + 496, R(8));
    gm_set_u32(sp + 500, R(7));
    gm_set_u32(sp + 504, R(6));
    gm_set_u32(sp + 508, R(0));
    BL(0x809FD0DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 40;
    NV_R(27, gm_u32(sp + 500));
    NV_R(30, EF2_DATA_9D14);
    R(12) = gm_u32(sp + 504);
    NV_R(31, 0x80A00000u);
    R(11) = gm_u32(sp + 508);
    R(4) = R(31) - 9456;
    R(10) = gm_u32(sp + 488);
    R(5) = R(28) + 24;
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(28) + 40, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD144u, __register_global_object_809A2E40);
    R(3) = R(29) + 1132;
    R(6) = R(29) + 1144;
    R(5) = R(29) + 1156;
    NV_R(27, gm_u32(R(29) + 1132));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1632;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 104;
    R(10) = gm_u32(R(29) + 1144);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1156);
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
    BL(0x809FD1A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 104;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 472);
    R(5) = R(28) + 88;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(28) + 104, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD200u, __register_global_object_809A2E40);
    R(3) = R(29) + 1168;
    R(6) = R(29) + 1180;
    R(5) = R(29) + 1192;
    NV_R(27, gm_u32(R(29) + 1168));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1668;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 168;
    R(10) = gm_u32(R(29) + 1180);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1192);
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
    BL(0x809FD260u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 168;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 436);
    R(5) = R(28) + 152;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(28) + 168, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD2BCu, __register_global_object_809A2E40);
    R(3) = R(29) + 1204;
    R(6) = R(29) + 1216;
    R(5) = R(29) + 1228;
    NV_R(27, gm_u32(R(29) + 1204));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1700;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 232;
    R(10) = gm_u32(R(29) + 1216);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1228);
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
    BL(0x809FD31Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 232;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 400);
    R(5) = R(28) + 216;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(28) + 232, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD378u, __register_global_object_809A2E40);
    R(3) = R(29) + 1240;
    R(6) = R(29) + 1252;
    R(5) = R(29) + 1264;
    NV_R(27, gm_u32(R(29) + 1240));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1736;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 296;
    R(10) = gm_u32(R(29) + 1252);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1264);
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
    BL(0x809FD3D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 296;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 364);
    R(5) = R(28) + 280;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(28) + 296, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD434u, __register_global_object_809A2E40);
    R(3) = R(29) + 1276;
    R(6) = R(29) + 1288;
    R(5) = R(29) + 1300;
    NV_R(27, gm_u32(R(29) + 1276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1768;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 360;
    R(10) = gm_u32(R(29) + 1288);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1300);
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
    BL(0x809FD494u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 360;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 344;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(28) + 360, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD4F0u, __register_global_object_809A2E40);
    R(3) = R(29) + 1312;
    R(6) = R(29) + 1324;
    R(5) = R(29) + 1336;
    NV_R(27, gm_u32(R(29) + 1312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1804;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 424;
    R(10) = gm_u32(R(29) + 1324);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1336);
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
    BL(0x809FD550u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 424;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 408;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(28) + 424, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD5ACu, __register_global_object_809A2E40);
    R(3) = R(29) + 1348;
    R(6) = R(29) + 1360;
    R(5) = R(29) + 1372;
    NV_R(27, gm_u32(R(29) + 1348));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1840;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 488;
    R(10) = gm_u32(R(29) + 1360);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1372);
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
    BL(0x809FD60Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 488;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 472;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 488, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD668u, __register_global_object_809A2E40);
    R(3) = R(29) + 1384;
    R(6) = R(29) + 1396;
    R(5) = R(29) + 1408;
    NV_R(27, gm_u32(R(29) + 1384));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1876;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 552;
    R(10) = gm_u32(R(29) + 1396);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1408);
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
    BL(0x809FD6C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 552;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 536;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 552, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD724u, __register_global_object_809A2E40);
    R(3) = R(29) + 1420;
    R(6) = R(29) + 1432;
    R(5) = R(29) + 1444;
    NV_R(27, gm_u32(R(29) + 1420));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1916;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 616;
    R(10) = gm_u32(R(29) + 1432);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1444);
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
    BL(0x809FD784u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 616;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 600;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 616, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD7E0u, __register_global_object_809A2E40);
    R(3) = R(29) + 1456;
    R(6) = R(29) + 1468;
    R(5) = R(29) + 1480;
    NV_R(27, gm_u32(R(29) + 1456));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1952;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 680;
    R(10) = gm_u32(R(29) + 1468);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1480);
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
    BL(0x809FD840u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 680;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 664;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 680, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD89Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 1492;
    R(6) = R(29) + 1504;
    R(5) = R(29) + 1516;
    NV_R(27, gm_u32(R(29) + 1492));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1984;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 744;
    R(10) = gm_u32(R(29) + 1504);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1516);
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
    BL(0x809FD8FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 744;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 728;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 744, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FD958u, __register_global_object_809A2E40);
    R(3) = R(29) + 1528;
    R(6) = R(29) + 1540;
    R(5) = R(29) + 1552;
    NV_R(27, gm_u32(R(29) + 1528));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2016;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 808;
    R(10) = gm_u32(R(29) + 1540);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1552);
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
    BL(0x809FD9B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 808;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 9456;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 792;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 808, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FDA14u, __register_global_object_809A2E40);
    R(5) = R(29) + 1564;
    R(4) = R(29) + 1576;
    R(3) = R(29) + 1588;
    R(11) = gm_u32(R(29) + 1564);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 2052);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1576);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1588);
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
    BL(0x809FDA70u, hle_fn_3_5AE00);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = R(28) + 868;
    BL(0x809FDA80u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 868;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EF2_DATA_9CE0;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_809FDB70;
    R(9) = gm_u32(sp + 28);
    R(5) = R(28) + 856;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(30));
    gm_set_u32(R(3) + 16, R(29));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 868, R(6));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x809FDAECu, __register_global_object_809A2E40);
    R(11) = sp + 544;
}

/* 0x809FDBD0: not read further (by use): no calls */
static void ef2_fdbd0(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809FDEC0: the profile's build (EN_FIXATION_ICICLE): new daEnFixationIcicle_c, its constructor inlined (the vtable 0x80AE9DF8) */
static void efi_build(GM_CTX) {
    I2_FN(0x809FDEC0u);
    R(3) = 1464;
    BL(0x809FDEDCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809FDEECu, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EFI_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809FDF00u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809FDF10u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1412, R(3));
        R(3) = R(30) + 1424;
        gm_set_u32(R(30) + 1416, R(31));
        gm_set_u32(R(30) + 1420, R(31));
        BL(0x809FDF2Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1412, R(3));
        gm_set_u32(R(30) + 1452, R(31));
    }
    R(3) = R(30);
}

/* 0x809FDF60: daEnFixationIcicle_c::create (vtable 0x80AE9DF8 + 0x8) */
static void efi_create(GM_CTX) {
    I2_FN(0x809FDF60u);
    gptr sp = gm_frame_sp;
    NV_R(31, EFI_RO_FD30);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1456, R(0));
    BL(0x809FDF90u, hle_fn_3_5B610);
    R(0) = gm_u32(R(30) + 1456);
    LFS(1, R(31) + 76);
    LFS(0, R(31) + 80);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(30) + AC_SCALE_X, 1);
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + AC_SCALE_Z, 1);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = R(30);
        R(3) = R(30) + 328;
        R(5) = R(31) + 4;
        BL(0x809FDFC8u, hle_ActivePhysics_InitWithStruct);
    } else {
        R(4) = R(30);
        R(3) = R(30) + 328;
        R(5) = R(31) + 40;
        BL(0x809FDFDCu, hle_ActivePhysics_InitWithStruct);
    }
    LFS(3, R(31) + 84);
    R(0) = 3;
    LFS(2, R(31) + 88);
    R(3) = R(30) + 328;
    LFS(1, R(31) + 92);
    LFS(0, R(31) + 76);
    gm_set_u8(R(30) + 486, (uint8_t)R(0));
    STFS(R(30) + 392, 3);
    STFS(R(30) + 396, 2);
    STFS(R(30) + 400, 1);
    STFS(R(30) + 404, 0);
    BL(0x809FE00Cu, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EFI_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809FE028u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809FE050: daEnFixationIcicle_c::execute (vtable 0x80AE9DF8 + 0x20) */
static void efi_execute(GM_CTX) {
    I2_FN(0x809FE050u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809FE078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1412);
    R(3) = R(31) + 1412;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FE08Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809FE094u, hle_fn_3_5B530);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809FE0A0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809FE0C0: daEnFixationIcicle_c::draw (vtable 0x80AE9DF8 + 0x2C) */
static void efi_draw(GM_CTX) {
    I2_FN(0x809FE0C0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FE0DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809FE0F0: daEnFixationIcicle_c::doDelete (vtable 0x80AE9DF8 + 0x14) */
static void efi_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809FE100: not read further (by use): no calls */
static void efi_fe100(GM_CTX) {
    I2_FN(0x809FE100u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) + 4));
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FE130u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FE154u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809FE170: daEnFixationIcicle_c::Normal_VsPlHitCheck (vtable 0x80AE9DF8 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void efi_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x809FE170u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FE1A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FE1C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809FE1E0: daEnFixationIcicle_c::hitCallback_Slip (vtable 0x80AE9DF8 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void efi_hitCallback_Slip(GM_CTX) {
    I2_FN(0x809FE1E0u);
    R(4) = R(5);
    BL(0x809FE1F4u, hle_fn_3_5B330);
    R(3) = 1;
}

/* 0x809FE210: daEnFixationIcicle_c::hitCallback_Shell (vtable 0x80AE9DF8 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void efi_hitCallback_Shell(GM_CTX) {
    I2_FN(0x809FE210u);
    R(3) = gm_u32(R(5) + 4);
    R(0) = ld16(base, (R(3) + 8));
    if (CMPU(R(0), 0x1A2u) == 0) {
        BL(0x809FE230u, hle_fn_2_545E0);
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x809FE250: daEnFixationIcicle_c::hitCallback_HipAttk (vtable 0x80AE9DF8 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void efi_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x809FE250u);
    R(4) = R(5);
    BL(0x809FE264u, hle_fn_3_5B330);
    R(3) = 1;
}

/* 0x809FE280: daEnFixationIcicle_c::hitCallback_YoshiHipAttk (vtable 0x80AE9DF8 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void efi_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x809FE280u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FE2B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FE2DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x809FE300: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void efi_calcModel_e300(GM_CTX) {
    I2_FN(0x809FE300u);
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
    BL(0x809FE354u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809FE368u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809FE37Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809FE390u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809FE3A4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809FE3B0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809FE3BCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809FE3C8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809FE3E0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1456 (by use) */
static void efi_createModel_e3e0(GM_CTX) {
    I2_FN(0x809FE3E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EFI_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809FE420u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 72;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 100;
    R(3) = R(3) + 4;
    BL(0x809FE438u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(29) + 1456);
    R(4) = R(31) + 56;
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809FE454u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x809FE478u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809FE480u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(29) + 1456);
    R(4) = R(31) + 64;
    R(3) = R(29) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809FE498u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x809FE4C0u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x809FE4DCu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, F_1_FD7C);
    R(4) = R(29) + 1412;
    BL(0x809FE4F0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1412;
    LFS(1, F_0_FD98);
    R(4) = 0;
    BL(0x809FE504u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(29) + 1316;
    BL(0x809FE50Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809FE530: daEnFixationIcicle_c::initializeState_Wait (its StateID's, sinit) */
static void efi_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809FE540: daEnFixationIcicle_c::finalizeState_Wait (its StateID's, sinit) */
static void efi_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809FE550: daEnFixationIcicle_c::executeState_Wait (its StateID's, sinit) */
static void efi_executeState_Wait(GM_CTX) {
    return;
}

/* 0x809FE560: daEnFixationIcicle_c::dtor (vtable 0x80AE9DF8 + 0x48) */
static void efi_dtor(GM_CTX) {
    I2_FN(0x809FE560u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1412;
        BL(0x809FE590u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809FE59Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809FE5A8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809FE5B4u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809FE5C4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809FE5E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void efi_sinit(GM_CTX) {
    I2_FN(0x809FE5E0u);
    gptr sp = gm_frame_sp;
    R(7) = EFI_PROFILE;
    R(3) = R(7) + 760;
    R(6) = R(7) + 772;
    R(5) = R(7) + 784;
    R(4) = R(7) + 796;
    NV_R(29, 0x80B10000u);
    NV_R(30, gm_u32(R(7) + 760));
    R(10) = gm_u32(R(7) + 772);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 18920;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 784);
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
    BL(0x809FE664u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 18920;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, EFI_DATA_A0C0);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_809FE6F0;
    R(9) = gm_u32(sp + 24);
    R(5) = EFI_BSS_49D8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 18920, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FE6D0u, __register_global_object_809A2E40);
}

/* 0x809FE870: the profile's build (EN_FRUIT): new daEnFruit_c, its constructor inlined (the vtable 0x80AEA180) */
static void ef3_build(GM_CTX) {
    I2_FN(0x809FE870u);
    R(3) = 1664;
    BL(0x809FE894u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809FE8A4u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EF3_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809FE8B8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809FE8C8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(30) + 1412);
        R(3) = R(28);
        BL(0x809FE8D4u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(29, R(30) + 1468);
        R(3) = EF3_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = 0x80430000u;
        R(4) = 0;
        R(5) = gm_u32(SND_AUDIO_MGR_P);
        R(3) = R(29);
        R(5) = gm_u32(R(5) + 1468);
        BL(0x809FE8FCu, __ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer_80197300);
        R(3) = 0x80AD0000u;
        R(4) = EF3_DATA_A440;
        gm_set_u32(R(29) + 0, R(4));
        LFS(1, F_1_FDA4);
        R(3) = 0x80AD0000u;
        STFS(R(29) + 100, 1);
        LFS(0, F_0_FDA8);
        gm_set_u32(R(29) + 104, R(31));
        R(3) = R(29) + 116;
        R(4) = FN_EF3_FE9A0;
        R(5) = FN_EF3_FE9C0;
        STFS(R(29) + 108, 1);
        R(6) = 8;
        R(7) = 6;
        STFS(R(29) + 112, 0);
        BL(0x809FE948u, __construct_array_802DC9A0);
        R(3) = R(29);
        R(4) = 0;
        R(5) = 4;
        BL(0x809FE958u, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
        R(0) = 6;
        gm_set_u32(R(29) + 84, R(0));
        R(0) = 1;
        gm_set_u32(R(29) + 88, R(0));
        R(3) = EF3_DATA_A400;
        gm_set_u32(R(29) + 0, R(3));
    }
    R(3) = R(30);
}

/* 0x809FE9A0: not read further (by use): no calls */
static void ef3_fe9a0(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, F_1_FDA4);
    gm_set_u32(R(3) + 0, R(0));
    STFS(R(3) + FB_PARAM, 0);
}

/* 0x809FE9C0: not read further (by use): calls DetachSound__Q34nw4r3snd11SoundHandleFv, __dl__FPv */
static void ef3_fe9c0(GM_CTX) {
    I2_FN(0x809FE9C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            BL(0x809FE9ECu, DetachSound__Q34nw4r3snd11SoundHandleFv_8027A200);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809FE9FCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809FEA20: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80AEA440) (by use) */
static void ef3_stateIfA440_dtor(GM_CTX) {
    I2_FN(0x809FEA20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 8;
        R(4) = FN_EF3_FE9C0;
        R(6) = 6;
        R(3) = R(3) + 116;
        BL(0x809FEA5Cu, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809FEA68u, __dt__15NMSndObjectBaseFv_80197380);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809FEA78u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809FEAA0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80AEA400) (by use) */
static void ef3_stateIfA400_dtor(GM_CTX) {
    I2_FN(0x809FEAA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(5) = 8;
            R(4) = FN_EF3_FE9C0;
            R(6) = 6;
            R(3) = R(3) + 116;
            BL(0x809FEAE4u, __destroy_arr_802DCA98);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809FEAF0u, __dt__15NMSndObjectBaseFv_80197380);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809FEB00u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x809FEB20: daEnFruit_c::create (vtable 0x80AEA180 + 0x8) */
static void ef3_create(GM_CTX) {
    I2_FN(0x809FEB20u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80430000u;
    NV_R(31, 0x80430000u);
    NV_R(30, R(3));
    LFS(3, R(3) + AC_POS_Y);
    LFS(4, R(3) + AC_POS_X);
    FU(0) = FU(3) ^ 0x8000000000000000ull;
    R(0) = gm_u32(R(3) + FB_PARAM);
    FU(1) = fctiw_bits(F(4), 1);
    LFS(2, R(3) + AC_POS_Z);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1656, R(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    R(5) = gm_u32(sp + 20);
    STFS(R(3) + 1640, 4);
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    STFS(R(3) + 1644, 3);
    STFS(R(3) + 1648, 2);
    R(3) = gm_u32(R(6) - 25136);
    R(6) = gm_u8(R(31) - 25304);
    BL(0x809FEB94u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = 2;
        R(4) = gm_u32(R(4) - 25324);
        R(0) = gm_u8(R(4) + 0);
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 0, (uint8_t)R(0));
    } else {
        R(4) = 0x80AD0000u;
        R(3) = R(30);
        LFS(0, F_1_FDA4);
        STFS(R(30) + AC_SCALE_X, 0);
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
        BL(0x809FEBD4u, hle_fn_3_5BFD0);
        R(4) = R(30);
        R(3) = R(30) + 328;
        R(5) = EF3_RO_FDAC;
        BL(0x809FEBE8u, hle_ActivePhysics_InitWithStruct);
        R(3) = R(30) + 328;
        BL(0x809FEBF0u, hle_ActivePhysics_AddToList);
        R(3) = gm_u8(R(31) - 25304);
        R(0) = 3;
        gm_set_u8(R(30) + 488, (uint8_t)R(3));
        R(3) = R(30);
        gm_set_u8(R(30) + 877, (uint8_t)R(0));
        R(4) = EF3_SID_WAIT;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809FEC1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x809FEC40: daEnFruit_c::execute (vtable 0x80AEA180 + 0x20) */
static void ef3_execute(GM_CTX) {
    I2_FN(0x809FEC40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809FEC68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809FEC74u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809FEC90: daEnFruit_c::draw (vtable 0x80AEA180 + 0x2C) */
static void ef3_draw(GM_CTX) {
    I2_FN(0x809FEC90u);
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
    LFS(0, R(3) + 1652);
    FS(0, F(1) + F(0));
    STFS(sp + 32, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x809FECF0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809FED04u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809FED18u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809FED2Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809FED40u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809FED4Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809FED58u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809FED64u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FED78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x809FED90: daEnFruit_c::doDelete (vtable 0x80AEA180 + 0x14) */
static void ef3_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809FEDA0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1656 (by use) */
static void ef3_createModel_eda0(GM_CTX) {
    I2_FN(0x809FEDA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EF3_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809FEDE0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(29) + 1656);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    R(3) = R(31) + 40;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(31) + 88;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(0));
    BL(0x809FEE08u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(29) + 1656);
    R(4) = R(31) + 96;
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809FEE24u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809FEE48u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809FEE50u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(29) + 1656);
    R(4) = R(31) + 112;
    R(3) = R(29) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809FEE68u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809FEE8Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x809FEEA4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, F_1_FDA4);
    R(4) = R(29) + 1412;
    BL(0x809FEEB8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29);
    BL(0x809FEEC0u, hle_fn_3_5C120);
    R(3) = R(29) + 1316;
    BL(0x809FEEC8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809FEEF0: not read further (by use): calls __cvt_fp2unsigned, setCurrentFrame__Q23m3d6fanm_cFf, __CARDGetFontEncode, setUpdateRate__Q23m3d6banm_cFf; fields + 1452 */
static void ef3_feef0(GM_CTX) {
    I2_FN(0x809FEEF0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    LFS(1, R(3) + 1452);
    BL(0x809FEF14u, __cvt_fp2unsigned_802DCC4C);
    R(4) = 0x80430000u;
    NV_R(31, 0x43300000u);
    R(4) = gm_u32(R(4) - 24064);
    NV_R(30, 0x80AD0000u);
    gm_set_u32(sp + 8, R(31));
    R(0) = divwu(R(4), R(3));
    { uint32_t ea_ = (R(30) - 552); FU(1) = ld64(base, ea_); }
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(29) + 1412;
    R(0) = R(4) - R(0);
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x809FEF4Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    BL(0x809FEF50u, __CARDGetFontEncode_8006A230);
    R(0) = R(3) & 0xFFFFu;
    gm_set_u32(sp + 20, R(0));
    R(3) = 0x80AD0000u;
    { uint32_t ea_ = (R(30) - 552); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(31));
    LFS(0, R(3) - 560);
    R(3) = R(29) + 1412;
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(1, F(1) / F(0));
    BL(0x809FEF7Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x809FEFA0: daEnFruit_c::setEatTongue (vtable 0x80AEA180 + 0x80) */
static void ef3_setEatTongue(GM_CTX) {
    I2_FN(0x809FEFA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 328;
    BL(0x809FEFC4u, hle_removeFromList__13ActivePhysicsFv);
    R(5) = R(30) + AC_POS_X;
    R(3) = EF3_DATA_A170;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809FEFE0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(31);
    BL(0x809FEFE8u, hle_fn_80150680);
}

/* 0x809FF000: daEnFruit_c::setEatMouth (vtable 0x80AEA180 + 0x88) */
static void ef3_setEatMouth(GM_CTX) {
    return;
}

/* 0x809FF010: daEnFruit_c::setEatGlupDown (vtable 0x80AEA180 + 0x90) */
static void ef3_setEatGlupDown(GM_CTX) {
    I2_FN(0x809FF010u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    LFS(0, F_40);
    NV_R(31, R(3));
    R(3) = R(4);
    LFS(2, R(4) + 176);
    R(6) = gm_u32(R(4) + 5476);
    LFS(1, R(4) + 180);
    FS(0, F(2) + F(0));
    LFS(3, R(4) + 172);
    R(0) = R(6) - 1;
    STFS(sp + 8, 3);
    NV_R(30, rotl32(R(0), 2) & 0xFFFFFFFCu);
    STFS(sp + 16, 1);
    STFS(sp + 12, 0);
    R(12) = gm_u32(R(4) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FF06Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(4) = EF3_RO_FDE0;
    R(3) = sp + 8;
    R(4) = gm_u32(R(4) + R(30));
    R(5) = (int8_t)R(0);
    R(6) = 0;
    BL(0x809FF08Cu, CreateSmallScore__8dGameComFRC7mVec3_ciib_800B3540);
    R(10) = 0x80B10000u;
    R(0) = gm_u8(EF3_BSS_4A6C);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(8) = 0x80B10000u;
        R(9) = 607;
        R(6) = R(8) + 19032;
        R(7) = 608;
        R(5) = 609;
        R(4) = 610;
        R(3) = 611;
        R(0) = 1;
        gm_set_u32(EF3_BSS_4A58, R(9));
        gm_set_u32(R(6) + 4, R(7));
        gm_set_u32(R(6) + 8, R(5));
        gm_set_u32(R(6) + 12, R(4));
        gm_set_u32(R(6) + 16, R(3));
        gm_set_u8(R(10) + 19052, (uint8_t)R(0));
    }
    LFS(0, R(31) + 1644);
    R(3) = 0x80430000u;
    LFS(1, R(31) + 1640);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(3) = gm_u32(R(3) - 25136);
    FU(1) = fctiw_bits(F(1), 1);
    R(6) = gm_u8(R(31) + 911);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 28);
    R(5) = gm_u32(sp + 36);
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    BL(0x809FF110u, hle_CoinGetBitSet__5dBg_cFUsUsi);
    R(12) = gm_u32(R(31) + 1468);
    R(4) = EF3_BSS_4A58;
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 36);
    R(5) = 0;
    R(4) = gm_u32(R(4) + R(30));
    ctx->ctr = R(12);
    { ctx->lr = 0x809FF134u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809FF13Cu, hle_Delete__7fBase_cFv);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x809FF160: a tail call to startSound__11SndObjctEmyFUlUl (no StateID or vtable here refers to it) (by use) */
static void ef3_thunk_ff160(GM_CTX) {
    startSound__11SndObjctEmyFUlUl_80197650(ctx, base); return;
}

/* 0x809FF170: daEnFruit_c::initializeState_Wait (its StateID's, sinit) */
static void ef3_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809FF180: daEnFruit_c::finalizeState_Wait (its StateID's, sinit) */
static void ef3_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809FF190: daEnFruit_c::executeState_Wait (its StateID's, sinit) */
static void ef3_executeState_Wait(GM_CTX) {
    I2_FN(0x809FF190u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, EF3_RO_FDA0);
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) - 24568);
    R(0) = gm_u8(R(4) + 56);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u8(R(3) + 1660);
        R(4) = R(31) + 104;
        R(0) = R(5) + 1;
        gm_set_u8(R(3) + 1660, (uint8_t)R(0));
        R(0) = rotl32(R(0), 2) & 0xCu;
        LFS(0, R(4) + R(0));
        STFS(R(3) + 1652, 0);
    } else {
        LFS(0, R(31) + 8);
        R(0) = 0;
        gm_set_u8(R(3) + 1660, (uint8_t)R(0));
        STFS(R(3) + 1652, 0);
    }
    BL(0x809FF1F8u, __CARDGetFontEncode_8006A230);
    R(3) = R(3) & 0xFFFFu;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1412;
    { uint32_t ea_ = (R(31) + 56); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(0, R(31) + 48);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(1, F(1) / F(0));
    BL(0x809FF224u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809FF238u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809FF250: daEnFruit_c::YoshiDamageCheck (vtable 0x80AEA180 + 0xEC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ef3_YoshiDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x809FF260: daEnFruit_c::Normal_VsYoshiHitCheck (vtable 0x80AEA180 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ef3_Normal_VsYoshiHitCheck(GM_CTX) {
    return;
}

/* 0x809FF270: daEnFruit_c::Normal_VsPlHitCheck (vtable 0x80AEA180 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ef3_Normal_VsPlHitCheck(GM_CTX) {
    return;
}

/* 0x809FF280: daEnFruit_c::dtor (vtable 0x80AEA180 + 0x48) */
static void ef3_dtor(GM_CTX) {
    I2_FN(0x809FF280u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x5BCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + 116;
                R(4) = FN_EF3_FE9C0;
                R(5) = 8;
                R(6) = 6;
                BL(0x809FF2D0u, __destroy_arr_802DCA98);
                R(3) = R(31);
                R(4) = 0;
                BL(0x809FF2DCu, __dt__15NMSndObjectBaseFv_80197380);
            }
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809FF2ECu, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x809FF2F8u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x809FF304u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x809FF310u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809FF320u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809FF340: not read further (by use): calls GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi, fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul, get3DCtrlFlag__11SndAudioMgrFUl, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi ..; fields + 84, + 92, + 100, + 104, + 112 */
static void ef3_ff340(GM_CTX) {
    I2_FN(0x809FF340u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    LFS(1, R(4) + 0);
    NV_R(31, R(3));
    LFS(0, R(4) + 4);
    NV_R(28, 0);
    STFS(R(3) + 164, 1);
    STFS(R(3) + 168, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(28);
        BL(0x809FF378u, GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi_80275560);
        if (CMPS(R(3), 0) > 0) {
            R(3) = gm_u32(R(31) + 92);
            R(4) = R(31) + 100;
            R(5) = R(31) + 164;
            R(6) = 0;
            BL(0x809FF394u, fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul_8019ECE0);
            NV_R(27, R(31));
            NV_R(28, 0);
            NV_R(29, 0x80430000u);
            NV_R(30, 0x80430000u);
            for (;;) {
                R(0) = gm_u32(R(31) + 84);
                if (CMPU(R(28), R(0)) >= 0) break;
                GM_LOOP();
                R(4) = gm_u32(R(27) + 116);
                if (CMPS(R(4), 0) != 0) {
                    R(3) = gm_u32(R(29) - 23416);
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = gm_u32(R(4) + 156);
                    } else {
                        R(4) = -1;
                    }
                    BL(0x809FF3CCu, get3DCtrlFlag__11SndAudioMgrFUl_80196660);
                    NV_R(26, ~(R(3) | R(3)));
                    R(0) = R(26) & 0x1u;
                    CR0(ctx, R(0));
                    int skip_11 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(27) + 116);
                        LFS(1, R(31) + 100);
                        if (CMPS(R(3), 0) == 0) {
                            skip_11 = 1;
                        }
                        if (!skip_11) {
                            R(4) = 0;
                            BL(0x809FF3F0u, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                            skip_11 = 1;
                        }
                    }
                    if (!skip_11) {
                        R(3) = gm_u32(R(30) - 23384);
                        R(0) = gm_u32(R(3) + 20);
                        if (CMPS(R(0), 3) != 0) {
                            if (CMPS(R(0), 2) != 0) {
                                skip_11 = 1;
                            }
                            if (!skip_11) {
                                R(0) = gm_u32(R(3) + 16);
                                if (CMPS(R(0), 3) != 0) {
                                    skip_11 = 1;
                                }
                            }
                        }
                        if (!skip_11) {
                            R(3) = gm_u32(R(27) + 116);
                            LFS(1, R(31) + 100);
                            if (CMPS(R(3), 0) != 0) {
                                R(4) = 0;
                                BL(0x809FF430u, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                            }
                        }
                    }
                    R(0) = R(26) & 0x8u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = gm_u32(R(27) + 116);
                        R(3) = gm_u32(R(29) - 23416);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        R(3) = gm_u32(R(3) + 256);
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = gm_u32(R(4) + 156);
                        } else {
                            R(4) = -1;
                        }
                        R(5) = sp + 8;
                        BL(0x809FF460u, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo_80275780);
                        R(4) = gm_u32(R(31) + 104);
                        if (CMPS(R(4), 0) < 0) {
                            R(3) = gm_u32(R(27) + 116);
                            R(0) = gm_u32(sp + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            R(4) = R(0) + R(4);
                            if (!CR_BIT(ctx, 2)) {
                                BL(0x809FF484u, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                            }
                        } else {
                            R(3) = gm_u32(R(27) + 116);
                            R(4) = gm_u32(sp + 20);
                            if (CMPS(R(3), 0) != 0) {
                                BL(0x809FF49Cu, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                            }
                        }
                    }
                    R(0) = R(26) & 0x2u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(27) + 116);
                        LFS(1, R(31) + 112);
                        if (CMPS(R(3), 0) != 0) {
                            BL(0x809FF4B8u, SetPan__Q44nw4r3snd6detail10BasicSoundFf_802674C0);
                        }
                    }
                }
                NV_R(27, R(27) + 8);
                NV_R(28, R(28) + 1);
            }
        } else {
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) < 0) { GM_LOOP(); continue; }
        }
        R(11) = sp + 64;
        return;
    }
}

/* 0x809FF500: a tail call to holdSound__11SndObjctEmyFUlUl (no StateID or vtable here refers to it) (by use) */
static void ef3_thunk_ff500(GM_CTX) {
    holdSound__11SndObjctEmyFUlUl_801977A0(ctx, base); return;
}

/* 0x809FF510: probably a sound at a position (startSound / holdSound); calls holdSound__11SndObjctEmyFUlsUl (by use) */
static void ef3_playSound_f510(GM_CTX) {
    R(5) = (int16_t)R(5);
    holdSound__11SndObjctEmyFUlsUl_80197A70(ctx, base); return;
}

/* 0x809FF520: probably a sound at a position (startSound / holdSound); calls startSound__11SndObjctEmyFUlsUl (by use) */
static void ef3_playSound_f520(GM_CTX) {
    R(5) = (int16_t)R(5);
    startSound__11SndObjctEmyFUlsUl_801978F0(ctx, base); return;
}

/* 0x809FF530: not read further (by use): calls detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl; fields + 84 */
static void ef3_ff530(GM_CTX) {
    I2_FN(0x809FF530u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = 0;
    NV_R(28, R(3));
    R(5) = R(28);
    R(0) = gm_u32(R(3) + 84);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    int skip_12 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_12 = 1;
    }
    int skip_13 = 0;
    if (!skip_12) {
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                R(4) = 0x80AD0000u;
                R(3) = R(3) + R(0);
                LFS(0, F_1_FDA4);
                STFS(R(3) + 120, 0);
                NV_R(31, R(3) + 116);
                skip_13 = 1;
                break;
            }
            if (skip_13) break;
            R(5) = R(5) + 8;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_13) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x809FF5C4u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x809FF5ECu, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = R(31);
        return;
    }
    R(3) = 0;
}

/* 0x809FF620: not read further (by use): calls detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl, GetSoundType__Q34nw4r3snd12SoundArchiveCFUl, __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle, WriteVariable__Q44nw4r3snd6detail8SeqSoundFis, DetachSound__Q34nw4r3snd14SeqSoundHandleFv; fields + 84 */
static void ef3_ff620(GM_CTX) {
    I2_FN(0x809FF620u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + 84);
    NV_R(28, R(4));
    NV_R(27, R(3));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(4) = 0;
    R(5) = R(27);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    int skip_14 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_14 = 1;
    }
    int skip_15 = 0;
    if (!skip_14) {
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                R(4) = 0x80AD0000u;
                R(3) = R(3) + R(0);
                LFS(0, F_1_FDA4);
                STFS(R(3) + 120, 0);
                NV_R(31, R(3) + 116);
                skip_15 = 1;
                break;
            }
            if (skip_15) break;
            R(5) = R(5) + 8;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_15) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x809FF6B4u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 48;
            return;
        }
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = R(30);
        BL(0x809FF6DCu, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = 0x80430000u;
        R(4) = R(28);
        R(3) = gm_u32(R(3) - 23416);
        R(3) = gm_u32(R(3) + 256);
        BL(0x809FF6F0u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
        if (CMPS(R(3), 1) == 0) {
            R(4) = R(31);
            R(3) = sp + 8;
            BL(0x809FF704u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
            R(3) = gm_u32(sp + 8);
            if (CMPS(R(3), 0) != 0) {
                R(5) = R(29);
                R(4) = 0;
                BL(0x809FF71Cu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
            }
            R(3) = sp + 8;
            BL(0x809FF724u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
        }
        R(3) = R(31);
        R(11) = sp + 48;
        return;
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x809FF750: not read further (by use): calls detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl; fields + 84 */
static void ef3_ff750(GM_CTX) {
    I2_FN(0x809FF750u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(3) + 84);
    NV_R(28, R(4));
    NV_R(27, R(3));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(4) = 0;
    R(5) = R(27);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    int skip_16 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_16 = 1;
    }
    int skip_17 = 0;
    if (!skip_16) {
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                R(4) = 0x80AD0000u;
                R(3) = R(3) + R(0);
                LFS(0, F_1_FDA4);
                STFS(R(3) + 120, 0);
                NV_R(31, R(3) + 116);
                skip_17 = 1;
                break;
            }
            if (skip_17) break;
            R(5) = R(5) + 8;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_17) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x809FF7E4u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(3) = 0x80430000u;
        R(4) = R(31);
        R(3) = gm_u32(R(3) - 23416);
        R(5) = R(29);
        BL(0x809FF80Cu, setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2_80196190);
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = R(30);
        BL(0x809FF820u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = R(31);
        R(11) = sp + 32;
        return;
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x809FF850: not read further (by use): calls detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl; fields + 84 */
static void ef3_ff850(GM_CTX) {
    I2_FN(0x809FF850u);
    NV_R(31, R(5));
    R(5) = 0;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(6) = R(29);
    R(8) = gm_u32(R(3) + 84);
    ctx->ctr = R(8);
    cr_cmp_u(ctx, 0, R(8), 0x0u);
    int skip_18 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_18 = 1;
    }
    int skip_19 = 0;
    if (!skip_18) {
        for (;;) {
            R(7) = gm_u32(R(6) + 116);
            if (CMPS(R(7), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(7) + 156);
                } else {
                    R(0) = -1;
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                    R(4) = R(3) + R(0);
                    NV_R(28, R(4) + 116);
                    skip_19 = 1;
                    break;
                }
                if (skip_19) break;
            }
            if (skip_19) break;
            R(6) = R(6) + 8;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_19) {
        NV_R(28, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    int skip_21 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = R(29);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    R(4) = 0x80AD0000u;
                    R(3) = R(3) + R(0);
                    LFS(0, F_1_FDA4);
                    STFS(R(3) + 120, 0);
                    NV_R(28, R(3) + 116);
                    skip_21 = 1;
                    break;
                }
                if (skip_21) break;
                R(5) = R(5) + 8;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        if (!skip_21) {
            NV_R(28, 0);
        }
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(29);
        R(4) = R(28);
        R(5) = R(30);
        R(6) = 0;
        BL(0x809FF944u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(28) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = R(29);
        R(4) = R(28);
        R(5) = R(30);
        R(6) = R(31);
        BL(0x809FF96Cu, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = R(28);
        return;
    }
    R(3) = 0;
}

/* 0x809FF9A0: not read further (by use): calls detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl, GetSoundType__Q34nw4r3snd12SoundArchiveCFUl, __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle, WriteVariable__Q44nw4r3snd6detail8SeqSoundFis, DetachSound__Q34nw4r3snd14SeqSoundHandleFv; fields + 84 */
static void ef3_ff9a0(GM_CTX) {
    I2_FN(0x809FF9A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(8) = gm_u32(R(3) + 84);
    NV_R(30, R(5));
    NV_R(28, R(3));
    NV_R(31, R(6));
    NV_R(29, R(4));
    R(5) = 0;
    R(6) = R(28);
    ctx->ctr = R(8);
    cr_cmp_u(ctx, 0, R(8), 0x0u);
    int skip_22 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_22 = 1;
    }
    int skip_23 = 0;
    if (!skip_22) {
        for (;;) {
            R(7) = gm_u32(R(6) + 116);
            if (CMPS(R(7), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(7) + 156);
                } else {
                    R(0) = -1;
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                    R(4) = R(3) + R(0);
                    NV_R(27, R(4) + 116);
                    skip_23 = 1;
                    break;
                }
                if (skip_23) break;
            }
            if (skip_23) break;
            R(6) = R(6) + 8;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_23) {
        NV_R(27, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    int skip_25 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    R(4) = 0x80AD0000u;
                    R(3) = R(3) + R(0);
                    LFS(0, F_1_FDA4);
                    STFS(R(3) + 120, 0);
                    NV_R(27, R(3) + 116);
                    skip_25 = 1;
                    break;
                }
                if (skip_25) break;
                R(5) = R(5) + 8;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        if (!skip_25) {
            NV_R(27, 0);
        }
    }
    if (CMPS(R(27), 0) != 0) {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x809FFA94u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(27) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 48;
            return;
        }
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = R(31);
        BL(0x809FFABCu, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = 0x80430000u;
        R(4) = R(29);
        R(3) = gm_u32(R(3) - 23416);
        R(3) = gm_u32(R(3) + 256);
        BL(0x809FFAD0u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
        if (CMPS(R(3), 1) == 0) {
            R(4) = R(27);
            R(3) = sp + 8;
            BL(0x809FFAE4u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
            R(3) = gm_u32(sp + 8);
            if (CMPS(R(3), 0) != 0) {
                R(5) = R(30);
                R(4) = 0;
                BL(0x809FFAFCu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
            }
            R(3) = sp + 8;
            BL(0x809FFB04u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
        }
        R(3) = R(27);
        R(11) = sp + 48;
        return;
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x809FFB30: not read further (by use): calls detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl; fields + 84 */
static void ef3_ffb30(GM_CTX) {
    I2_FN(0x809FFB30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(8) = gm_u32(R(3) + 84);
    NV_R(30, R(5));
    NV_R(28, R(3));
    NV_R(31, R(6));
    NV_R(29, R(4));
    R(5) = 0;
    R(6) = R(28);
    ctx->ctr = R(8);
    cr_cmp_u(ctx, 0, R(8), 0x0u);
    int skip_26 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_26 = 1;
    }
    int skip_27 = 0;
    if (!skip_26) {
        for (;;) {
            R(7) = gm_u32(R(6) + 116);
            if (CMPS(R(7), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(7) + 156);
                } else {
                    R(0) = -1;
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                    R(4) = R(3) + R(0);
                    NV_R(27, R(4) + 116);
                    skip_27 = 1;
                    break;
                }
                if (skip_27) break;
            }
            if (skip_27) break;
            R(6) = R(6) + 8;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_27) {
        NV_R(27, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    int skip_29 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    R(4) = 0x80AD0000u;
                    R(3) = R(3) + R(0);
                    LFS(0, F_1_FDA4);
                    STFS(R(3) + 120, 0);
                    NV_R(27, R(3) + 116);
                    skip_29 = 1;
                    break;
                }
                if (skip_29) break;
                R(5) = R(5) + 8;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        if (!skip_29) {
            NV_R(27, 0);
        }
    }
    if (CMPS(R(27), 0) != 0) {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x809FFC24u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(27) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(3) = 0x80430000u;
        R(4) = R(27);
        R(3) = gm_u32(R(3) - 23416);
        R(5) = R(30);
        BL(0x809FFC4Cu, setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2_80196190);
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = R(31);
        BL(0x809FFC60u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = R(27);
        R(11) = sp + 32;
        return;
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x809FFC90: not read further (by use): calls detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl; fields + 84 */
static void ef3_ffc90(GM_CTX) {
    I2_FN(0x809FFC90u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = 0;
    NV_R(28, R(3));
    R(5) = R(28);
    R(0) = gm_u32(R(3) + 84);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    int skip_30 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_30 = 1;
    }
    int skip_31 = 0;
    if (!skip_30) {
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                R(4) = 0x80AD0000u;
                R(3) = R(3) + R(0);
                LFS(0, F_1_FDA4);
                STFS(R(3) + 120, 0);
                NV_R(31, R(3) + 116);
                skip_31 = 1;
                break;
            }
            if (skip_31) break;
            R(5) = R(5) + 8;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_31) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x809FFD24u, hle_detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x809FFD4Cu, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = R(31);
        return;
    }
    R(3) = 0;
}

/* 0x809FFD80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ef3_sinit(GM_CTX) {
    I2_FN(0x809FFD80u);
    gptr sp = gm_frame_sp;
    R(7) = EF3_PROFILE;
    R(3) = R(7) + 928;
    R(6) = R(7) + 940;
    R(5) = R(7) + 952;
    R(4) = R(7) + 964;
    NV_R(29, 0x80B10000u);
    NV_R(30, gm_u32(R(7) + 928));
    R(10) = gm_u32(R(7) + 940);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 18984;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 952);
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
    BL(0x809FFE04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 18984;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, EF3_DATA_A4D8);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_809FFE90;
    R(9) = gm_u32(sp + 24);
    R(5) = EF3_BSS_4A18;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 18984, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809FFE70u, __register_global_object_809A2E40);
}

/* 0x80A00010: the profile's build (EN_GABON): new daEnGabon_c, its constructor inlined (the vtable 0x80AEA5B0) */
static void eg_build(GM_CTX) {
    I2_FN(0x80A00010u);
    R(3) = 1640;
    BL(0x80A00030u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A00040u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EG_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A00054u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A00064u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A00070u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EG_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A0009Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        gm_set_u32(R(30) + 1512, R(31));
    }
    R(3) = R(30);
}

/* 0x80A000D0: daEnGabon_c::create (vtable 0x80AEA5B0 + 0x8) */
static void eg_create(GM_CTX) {
    I2_FN(0x80A000D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EG_RO_FE30);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0x1u;
    gm_set_u32(R(3) + 1588, R(0));
    BL(0x80A00100u, hle_fn_3_5D4A0);
    R(0) = gm_u32(R(31) + FB_PARAM);
    LFS(0, R(30) + 72);
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    } else {
        R(3) = R(31);
        R(4) = R(31) + AC_POS_X;
        BL(0x80A00134u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
    }
    R(3) = gm_u32(R(31) + 1588);
    R(0) = R(30) + 64;
    R(8) = gm_u8(R(31) + 840);
    R(4) = R(31);
    R(5) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    LFS(1, R(30) + 76);
    R(0) = R(0) + R(5);
    R(3) = rotl32(R(8), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    R(3) = R(31) + 492;
    LFS(4, R(31) + AC_POS_X);
    R(5) = R(30) + 4;
    LFS(3, R(31) + AC_POS_Y);
    R(7) = R(30) + 16;
    LFS(2, R(31) + AC_POS_Z);
    R(6) = 0;
    LFS(0, R(30) + 80);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    gm_set_u32(R(31) + 1516, R(8));
    STFS(R(31) + 1520, 4);
    STFS(R(31) + 1524, 3);
    STFS(R(31) + 1528, 2);
    STFS(R(31) + 208, 1);
    STFS(R(31) + 212, 0);
    STFS(R(31) + 216, 1);
    BL(0x80A001A0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(31);
    R(3) = R(31) + 328;
    R(5) = R(30) + 28;
    BL(0x80A001B0u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80A001B8u, hle_ActivePhysics_AddToList);
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(31) + 1588);
    LFS(0, F_80);
    R(5) = 0x80430000u;
    LFS(1, R(30) + 84);
    R(4) = 2;
    LFS(2, F_256);
    R(3) = 3250;
    FS(0, F(1) + F(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(31) + 824, 2);
    STFS(R(31) + 828, 2);
    STFS(R(31) + 832, 0);
    STFS(R(31) + 836, 0);
    gm_set_u8(R(31) + 877, (uint8_t)R(4));
    st16(base, (R(31) + 1632), R(3));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_APPEAR;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A00228u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_ATTACK;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A00248u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80A00250u, hle_fn_3_5D680);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A00270: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1588 (by use) */
static void eg_createModel_270(GM_CTX) {
    I2_FN(0x80A00270u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EG_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A002B0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(29) + 1588);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    R(3) = R(30) + 32;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(30) + 80;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(0));
    BL(0x80A002D8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(29) + 1588);
    R(4) = R(30) + 88;
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A002F4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 24;
    R(5) = R(29) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A00318u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A00320u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 96;
    BL(0x80A0032Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A0034Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 96;
    BL(0x80A00358u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1468, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x80A00380u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(29) + 1316;
    BL(0x80A00388u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A003B0: daEnGabon_c::execute (vtable 0x80AEA5B0 + 0x20) */
static void eg_execute(GM_CTX) {
    I2_FN(0x80A003B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A003D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A003E4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A00400: daEnGabon_c::draw (vtable 0x80AEA5B0 + 0x2C) */
static void eg_draw(GM_CTX) {
    I2_FN(0x80A00400u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0041Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A00430: daEnGabon_c::deleteReady (vtable 0x80AEA5B0 + 0x38) */
static void eg_deleteReady(GM_CTX) {
    return;
}

/* 0x80A00440: daEnGabon_c::doDelete (vtable 0x80AEA5B0 + 0x14) */
static void eg_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A00450: not read further (by use): calls eg_7d0, eg_8a0, fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat ..; fields + 172, + 176, + 180, + 256, + 258, + 260 */
static void eg_450(GM_CTX) {
    I2_FN(0x80A00450u);
    gptr sp = gm_frame_sp;
    NV_R(31, EG_RO_FE30);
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
    st16(base, sp + 24, R(0));
    BL(0x80A004A4u, hle_fn_3_5DA00);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x80A004B4u, hle_fn_3_5DAD0);
        R(0) = (int16_t)ld16(base, sp + 22);
        R(0) = R(0) + R(3);
        st16(base, sp + 22, R(0));
    }
    R(3) = sp + 28;
    R(4) = sp + 20;
    R(5) = 1;
    BL(0x80A004D0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A004E4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A004F8u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 76);
    R(3) = sp + 88;
    LFS(2, R(31) + 80);
    FU(3) = FU(1);
    BL(0x80A0050Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80A0051Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A00530u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 76);
    R(3) = sp + 40;
    LFS(2, R(31) + 88);
    FU(3) = FU(1);
    BL(0x80A00544u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80A00554u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A00568u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x80A00574u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80A00580u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80A0058Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A005B0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void eg_5b0(GM_CTX) {
    I2_FN(0x80A005B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A005D4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1596;
    BL(0x80A005E0u, hle_fn_8016F130);
    R(3) = R(31) + 1348;
    R(5) = sp + 8;
    R(4) = 6;
    BL(0x80A005F0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1608;
    BL(0x80A005FCu, hle_fn_8016F130);
    R(3) = R(31) + 1348;
    R(5) = sp + 8;
    R(4) = 3;
    BL(0x80A0060Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1620;
    BL(0x80A00618u, hle_fn_8016F130);
}

/* 0x80A00630: not read further (by use): no calls; fields + 258, + 840, + 1588 */
static void eg_630(GM_CTX) {
    R(5) = gm_u8(R(3) + 840);
    R(0) = gm_u32(R(3) + 1588);
    R(4) = EG_RO_FE90;
    R(6) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(5) = R(6) + R(0);
    R(6) = 0;
    R(0) = (int16_t)ld16(base, (R(4) + R(5)));
    R(8) = R(7) + R(0);
    if (CR_BIT(ctx, 2)) {
        R(0) = (int16_t)R(8);
        R(4) = EG_RO_FE70;
        R(4) = (int16_t)ld16(base, (R(4) + R(5)));
        if (CMPS(R(0), R(4)) < 0) {
            st16(base, (R(3) + 258), R(8));
            R(3) = R(6);
            return;
        }
        R(8) = R(4);
        R(6) = 1;
        st16(base, (R(3) + 258), R(8));
        R(3) = R(6);
        return;
    }
    R(4) = EG_RO_FE70;
    R(0) = (int16_t)ld16(base, (R(4) + R(5)));
    if (CMPS(R(7), R(0)) <= 0) {
        R(8) = R(0);
        R(6) = 1;
    }
    st16(base, (R(3) + 258), R(8));
    R(3) = R(6);
}

/* 0x80A006B0: not read further (by use): calls SmoothRotation__FPsss, SmoothRotation__FPsss; fields + 1588 */
static void eg_6b0(GM_CTX) {
    R(4) = gm_u32(R(3) + 1588);
    if (CMPS(R(4), 0) == 0) {
        R(4) = 0;
        R(5) = 1024;
        R(3) = R(3) + 258;
        hle_SmoothRotation__FPsss(ctx, base); return;
    }
    R(0) = gm_u8(R(3) + 840);
    R(6) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + 258;
    R(5) = EG_RO_FE70;
    R(4) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = R(5) + R(6);
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    R(5) = 1024;
    hle_SmoothRotation__FPsss(ctx, base); return;
}

/* 0x80A00700: daEnGabon_c::checkDispIn (vtable 0x80AEA5B0 + 0x218; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_checkDispIn(GM_CTX) {
    I2_FN(0x80A00700u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(4) = R(31);
    BL(0x80A00728u, hle_Actor_GetVec3WithValuesAdded);
    LFS(31, sp + 20);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80A00738u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80AD0000u;
    R(4) = 0x80430000u;
    LFS(1, F_12);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    FS(0, F(1) + F(31));
    LFS(5, sp + 12);
    LFS(2, R(3) + 56);
    LFS(3, R(3) + 64);
    cr_fcmp(ctx, 0, F(0), F(2));
    LFS(4, R(3) + 60);
    LFS(0, R(3) + 68);
    FS(2, F(2) + F(3));
    FS(3, F(4) - F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    FS(0, F(31) - F(1));
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    cr_fcmp(ctx, 0, F(5), F(4));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    cr_fcmp(ctx, 0, F(5), F(3));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A007D0: not read further (by use): calls abs; fields + 258, + 840, + 916, + 1588 */
static void eg_7d0(GM_CTX) {
    I2_FN(0x80A007D0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A007FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EG_SID_MOVE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A00814u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(30) + 1588);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(30) + 840);
    R(5) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = EG_RO_FE70;
    R(3) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = R(4) + R(5);
    R(3) = (int16_t)ld16(base, (R(3) + R(0)));
    BL(0x80A00860u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
    BL(0x80A0086Cu, abs_802DE514);
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (v_ >> 31); }
    R(4) = rotl32(R(31), 1) & 0x1u;
    { uint64_t t_ = (uint64_t)(~R(31)) + (R(3)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    { uint64_t t_ = (uint64_t)(R(5)) + (R(4)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
}

/* 0x80A008A0: not read further (by use): calls getCurrentFrame__Q23m3d6banm_cFv, SinFIdx__Q24nw4r4mathFf; fields + 1452, + 1632 */
static void eg_8a0(GM_CTX) {
    I2_FN(0x80A008A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x10000u;
    NV_R(29, R(3));
    LFS(0, R(3) + 1452);
    R(3) = R(3) + 1412;
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = divw((int32_t)R(4), (int32_t)R(0));
    NV_R(30, (int16_t)R(0));
    BL(0x80A008E0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(0) = R(30) ^ 0x80000000u;
    NV_R(31, 0x43300000u);
    NV_R(30, 0x80AD0000u);
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = (R(30) - 352); FU(2) = ld64(base, ea_); }
    R(3) = sp + 8;
    gm_set_u32(sp + 24, R(31));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80AD0000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80A0092Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = (int16_t)ld16(base, (R(29) + 1632));
    gm_set_u32(sp + 40, R(31));
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (R(30) - 352); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 44, R(0));
    NV_R(31, gm_u32(sp + 76));
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    NV_R(30, gm_u32(sp + 72));
    FS(0, F(0) - F(2));
    NV_R(29, gm_u32(sp + 68));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 52);
}

/* 0x80A00980: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, fn_2_8B740; fields + 0, + 4, + 172, + 176, + 180, + 1588 */
static void eg_980(GM_CTX) {
    I2_FN(0x80A00980u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(3) = 374;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(4) = gm_u32(R(31) + FB_PARAM);
    R(0) = gm_u32(R(31) + 1588);
    R(4) = R(4) & 0x10000000u;
    R(4) = R(4) | R(0);
    BL(0x80A009D0u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(31) + 1584, R(0));
        R(0) = gm_u32(R(31) + 0);
        gm_set_u32(R(3) + 1128, R(0));
        BL(0x80A009ECu, hle_fn_2_8B740);
    }
}

/* 0x80A00A00: not read further (by use): calls search__7fBase_cFUi; fields + 1584, + 1588 */
static void eg_a00(GM_CTX) {
    I2_FN(0x80A00A00u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1584);
    BL(0x80A00A1Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1588);
        if (CMPS(R(0), 0) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = D_80998BD8;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A00A48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = D_80998B98;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A00A64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A00A80: daEnGabon_c::createIceActor (vtable 0x80AEA5B0 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_createIceActor(GM_CTX) {
    I2_FN(0x80A00A80u);
    gptr sp = gm_frame_sp;
    NV_R(31, EG_RO_FE30);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A00AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EG_SID_ATTACK;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A00ACCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(31) + 124);
        R(6) = 1;
        LFS(0, R(30) + AC_POS_Y);
        LFS(3, R(31) + 120);
        FS(5, F(0) - F(2));
        LFS(1, R(30) + AC_POS_Z);
        LFS(4, R(30) + AC_POS_X);
        FS(3, F(3) + F(1));
        LFS(1, R(31) + 128);
        LFS(0, R(31) + 72);
        STFS(sp + 20, 4);
        STFS(sp + 24, 5);
        STFS(sp + 28, 3);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(sp + 16, 2);
    } else {
        LFS(3, R(31) + 120);
        R(6) = 0;
        LFS(0, R(30) + AC_POS_Z);
        LFS(2, R(30) + AC_POS_Y);
        FS(4, F(3) + F(0));
        LFS(0, R(31) + 124);
        LFS(1, R(31) + 132);
        FS(2, F(2) - F(0));
        LFS(3, R(30) + AC_POS_X);
        LFS(0, R(31) + 136);
        STFS(sp + 20, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 4);
        STFS(sp + 8, 1);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
    }
    R(0) = 0;
    gm_set_u32(sp + 36, R(0));
    LFS(3, sp + 20);
    R(3) = R(30) + 1156;
    gm_set_u32(sp + 40, R(0));
    R(4) = sp + 32;
    LFS(2, sp + 24);
    R(5) = 1;
    gm_set_u32(sp + 44, R(0));
    LFS(1, sp + 28);
    gm_set_u32(sp + 48, R(0));
    LFS(6, sp + 8);
    gm_set_u32(sp + 52, R(0));
    LFS(5, sp + 12);
    gm_set_u32(sp + 56, R(0));
    LFS(4, sp + 16);
    gm_set_u32(sp + 60, R(0));
    LFS(0, R(31) + 76);
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    gm_set_u32(sp + 32, R(6));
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
    BL(0x80A00BFCu, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A00C18u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A00C40: daEnGabon_c::Normal_VsPlHitCheck (vtable 0x80AEA5B0 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A00C40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, gm_u32(R(5) + 4));
    NV_R(27, R(3));
    LFS(1, R(3) + AC_POS_X);
    NV_R(28, R(4));
    LFS(0, R(3) + 208);
    NV_R(29, R(5));
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80A00C80u, hle_fn_80064A30);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(27);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = 0;
    BL(0x80A00C98u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        BL(0x80A00CB0u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
        R(11) = sp + 48;
        return;
    }
    if (CMPS(R(3), 1) == 0) {
        R(4) = 0x80AD0000u;
        R(0) = rotl32(R(30), 2) & 0x3FCu;
        LFS(2, F_0_5_FEBC);
        R(5) = D_8042C1B0;
        R(3) = 0x80AD0000u;
        LFS(1, R(5) + R(0));
        LFS(0, F_2_FEC0);
        R(3) = R(27);
        FS(1, F(2) * F(1));
        STFS(sp + 12, 0);
        R(4) = R(31);
        R(5) = sp + 8;
        STFS(sp + 8, 1);
        R(6) = DEN_C_STATEID_DIEFUMI;
        R(7) = 1;
        BL(0x80A00D04u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
        R(11) = sp + 48;
        return;
    }
    if (CMPS(R(3), 3) == 0) {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = 1;
        BL(0x80A00D20u, killByDieFall__5dEn_cFP13dStageActor_c_800A1190);
    }
    R(11) = sp + 48;
}

/* 0x80A00D40: daEnGabon_c::Normal_VsYoshiHitCheck (vtable 0x80AEA5B0 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A00D40u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80A00D74u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80A00D8Cu, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
        return;
    }
    if (CMPS(R(3), 1) == 0) {
        R(3) = R(28);
        R(4) = R(31);
        BL(0x80A00DA4u, fn_800A0FB0);
    }
}

/* 0x80A00DD0: daEnGabon_c::hitCallback_Shell (vtable 0x80AEA5B0 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_hitCallback_Shell(GM_CTX) {
    R(6) = gm_u32(R(5) + 4);
    R(7) = gm_u32(R(3) + 1584);
    R(0) = gm_u32(R(6) + 0);
    if (CMPS(R(7), R(0)) == 0) {
        R(3) = 0;
        return;
    }
    collisionCat9_RollingObject__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0700(ctx, base); return;
}

/* 0x80A00DF0: (empty; no StateID or vtable here refers to it) (by use) */
static void eg_noop_df0(GM_CTX) {
    return;
}

/* 0x80A00E00: daEnGabon_c::hitCallback_Ice (vtable 0x80AEA5B0 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A00E00u);
    R(0) = gm_u32(R(3) + 1168);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(R(5) + 4);
        R(4) = 0x80AD0000u;
        LFS(0, F_0_FE7C);
        LFS(1, R(5) + 232);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 0;
            gm_set_u8(R(3) + 1152, (uint8_t)R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(3) + 1152, (uint8_t)R(0));
        }
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_80358004;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A00E60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A00E80: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void eg_setAnim_e80(GM_CTX) {
    I2_FN(0x80A00E80u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A00EB0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x80A00EC8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A00ED8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1412;
    LFS(1, F_1_FE78);
    BL(0x80A00EE8u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A00F10: probably an animation bound (bind / bindAnim); calls GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi (by use) */
static void eg_setAnim_f10(GM_CTX) {
    I2_FN(0x80A00F10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A00F34u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1468, R(3));
    R(7) = R(31);
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1472;
    R(6) = 0;
    BL(0x80A00F54u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1348;
    LFS(1, F_0_FE7C);
    R(4) = R(30) + 1472;
    BL(0x80A00F68u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1472;
    LFS(1, F_1_FE78);
    R(4) = 0;
    BL(0x80A00F7Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80A00FA0: probably an effect created; calls getFootAttr__5dBc_cFv, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c (by use) */
static void eg_effect_fa0(GM_CTX) {
    I2_FN(0x80A00FA0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    LFS(3, R(4) + 0);
    R(3) = R(3) + 492;
    LFS(2, R(4) + 4);
    LFS(0, F_5500_FEC4);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 0);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
    BL(0x80A00FDCu, getFootAttr__5dBc_cFv_80070720);
    R(0) = R(3) & 0xFFFFu;
    if (CMPU(R(0), 0xCu) == 0) {
        R(5) = sp + 20;
        R(3) = EG_DATA_A578;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x80A01004u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        R(5) = sp + 20;
        R(3) = EG_DATA_A58C;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x80A01024u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80A01040: daEnGabon_c::initializeState_Appear (its StateID's, sinit) */
static void eg_initializeState_Appear(GM_CTX) {
    I2_FN(0x80A01040u);
    R(5) = 0;
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0_FE7C);
    NV_R(30, 0x80AF0000u);
    R(4) = R(30) - 23184;
    NV_R(29, R(3));
    BL(0x80A01074u, hle_fn_3_5E0B0);
    R(3) = R(29);
    R(4) = R(30) - 23184;
    R(5) = 0;
    BL(0x80A01084u, hle_fn_3_5E140);
    LFS(0, R(31) - 388);
    STFS(R(29) + AC_SPEED_X, 0);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
}

/* 0x80A010B0: daEnGabon_c::finalizeState_Appear (its StateID's, sinit) */
static void eg_finalizeState_Appear(GM_CTX) {
    return;
}

/* 0x80A010C0: daEnGabon_c::executeState_Appear (its StateID's, sinit) */
static void eg_executeState_Appear(GM_CTX) {
    I2_FN(0x80A010C0u);
    NV_R(31, EG_RO_FE30);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1472);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ctx->lr = 0x80A010F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A01108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A01110u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A01118u, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
    } else {
        R(3) = R(30);
        R(4) = R(30) + AC_POS_X;
        BL(0x80A0113Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(30) + 840, (uint8_t)R(3));
    }
    R(3) = R(30);
    BL(0x80A01148u, hle_fn_3_5D860);
    R(3) = R(30) + 492;
    BL(0x80A01150u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 76);
        R(3) = R(30) + 1412;
        STFS(R(30) + AC_SPEED_Y, 1);
        BL(0x80A01168u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(31) + 152);
            R(3) = R(30);
            R(4) = R(30) + 1620;
            BL(0x80A01180u, hle_fn_3_5E1D0);
        } else {
            LFS(1, R(31) + 156);
            R(3) = R(30) + 1412;
            BL(0x80A01190u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 152);
                R(3) = R(30);
                R(4) = R(30) + 1608;
                BL(0x80A011A8u, hle_fn_3_5E1D0);
            }
        }
    }
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25136);
    R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(3) = R(4) + 0x90000u;
    LFS(0, R(31) + 76);
    LFS(1, R(3) - 344);
    LFS(2, R(5) + 56);
    FS(1, F(2) - F(1));
    if (wm_fge(GM_PASS, 1, 0)) {
        LFS(3, R(5) + 64);
        LFS(1, R(30) + AC_POS_X);
        LFS(0, R(31) + 160);
        FS(2, F(2) + F(3));
        FS(0, F(1) - F(0));
        if (!wm_fle(GM_PASS, 0, 2)) {
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_ATTACK;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A01214u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 160);
    LFS(0, R(30) + AC_POS_X);
    FS(0, F(1) + F(0));
    if (wm_fge(GM_PASS, 0, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_ATTACK;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0124Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A01270: daEnGabon_c::initializeState_Move (its StateID's, sinit) */
static void eg_initializeState_Move(GM_CTX) {
    I2_FN(0x80A01270u);
    NV_R(30, EG_RO_FE30);
    NV_R(29, R(3));
    LFS(31, R(30) + 120);
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A012B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A012CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(31, R(30) + 164);
    }
    FU(1) = FU(31);
    NV_R(31, 0x80AF0000u);
    R(3) = R(29);
    R(5) = 0;
    R(4) = R(31) - 23184;
    BL(0x80A012F0u, hle_fn_3_5E0B0);
    R(3) = R(29);
    R(4) = R(31) - 23184;
    R(5) = 1;
    BL(0x80A01300u, hle_fn_3_5E140);
    LFS(1, R(30) + 76);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x80A01310u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(0, R(30) + 76);
    R(3) = 60;
    STFS(R(29) + AC_SPEED_X, 0);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    BL(0x80A01328u, rndInt__8dGameComFUl_800B2EE0);
    R(0) = R(3) + 12;
    gm_set_u32(R(29) + 1592, R(0));
    R(3) = 60;
    BL(0x80A01338u, rndInt__8dGameComFUl_800B2EE0);
    R(3) = R(3) + 90;
    R(0) = 1;
    gm_set_u32(R(29) + 1532, R(3));
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80A01370: daEnGabon_c::finalizeState_Move (its StateID's, sinit) */
static void eg_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80A01380: daEnGabon_c::executeState_Move (its StateID's, sinit) */
static void eg_executeState_Move(GM_CTX) {
    I2_FN(0x80A01380u);
    NV_R(31, EG_RO_FE30);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1472);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ctx->lr = 0x80A013B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A013C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1472;
    R(4) = 0;
    BL(0x80A013D4u, hle_isEntryAnimationDone__Q23m3d11anmTexPat_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 76);
        R(3) = R(30) + 1472;
        R(4) = 0;
        BL(0x80A013ECu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, R(31) + 76);
        R(3) = R(30) + 1472;
        R(4) = 0;
        BL(0x80A013FCu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(30);
    BL(0x80A01404u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A0140Cu, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
    } else {
        R(3) = R(30);
        R(4) = R(30) + AC_POS_X;
        BL(0x80A01430u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(30) + 840, (uint8_t)R(3));
    }
    R(3) = R(30);
    BL(0x80A0143Cu, hle_fn_3_5D860);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_32 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 76);
        R(3) = R(30) + 1412;
        BL(0x80A01450u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            LFS(1, R(31) + 168);
            R(3) = R(30) + 1412;
            BL(0x80A01464u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                skip_32 = 1;
            }
        }
        if (!skip_32) {
            R(0) = 3250;
            st16(base, (R(30) + 1632), R(0));
        }
    }
    R(3) = R(30) + 492;
    BL(0x80A0147Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 76);
        R(3) = R(30) + 1412;
        STFS(R(30) + AC_SPEED_Y, 1);
        BL(0x80A01494u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(31) + 152);
            R(3) = R(30);
            R(4) = R(30) + 1620;
            BL(0x80A014ACu, hle_fn_3_5E1D0);
        } else {
            LFS(1, R(31) + 156);
            R(3) = R(30) + 1412;
            BL(0x80A014BCu, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 152);
                R(3) = R(30);
                R(4) = R(30) + 1608;
                BL(0x80A014D4u, hle_fn_3_5E1D0);
            }
        }
    }
    R(3) = gm_u32(R(30) + 1532);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 1532, R(0));
        if (CMPS(R(0), 24) < 0) {
            return;
        }
        R(0) = gm_u32(R(30) + 1592);
        if (CMPS(R(0), 0) <= 0) {
            return;
        }
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(30) + 1592, R(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        LFS(1, R(31) + 72);
        R(3) = R(30) + 1472;
        R(4) = 0;
        BL(0x80A01518u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
        return;
    }
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        LFS(1, R(31) + 172);
        LFS(0, R(30) + AC_POS_Y);
        R(3) = gm_u32(R(3) - 25088);
        FS(0, F(1) + F(0));
        LFS(1, R(3) + 60);
        if (!wm_fle(GM_PASS, 0, 1)) {
            return;
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EG_SID_ATTACK;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A01568u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A01580: daEnGabon_c::initializeState_MoveEd (its StateID's, sinit) */
static void eg_initializeState_MoveEd(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1464, (uint8_t)R(0));
}

/* 0x80A01590: daEnGabon_c::finalizeState_MoveEd (its StateID's, sinit) */
static void eg_finalizeState_MoveEd(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1632), R(0));
}

/* 0x80A015A0: daEnGabon_c::executeState_MoveEd (its StateID's, sinit) */
static void eg_executeState_MoveEd(GM_CTX) {
    I2_FN(0x80A015A0u);
    NV_R(31, EG_RO_FE30);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1472);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ctx->lr = 0x80A015D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A015E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1472;
    R(4) = 0;
    BL(0x80A015F4u, hle_isEntryAnimationDone__Q23m3d11anmTexPat_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 76);
        R(3) = R(30) + 1472;
        R(4) = 0;
        BL(0x80A0160Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, R(31) + 76);
        R(3) = R(30) + 1472;
        R(4) = 0;
        BL(0x80A0161Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(30);
    BL(0x80A01624u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A0162Cu, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
    } else {
        R(3) = R(30);
        R(4) = R(30) + AC_POS_X;
        BL(0x80A01650u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(30) + 840, (uint8_t)R(3));
    }
    R(3) = R(30);
    BL(0x80A0165Cu, hle_fn_3_5D860);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 840);
        if (CMPS(R(0), 0) == 0) {
            LFS(1, R(31) + 76);
            R(3) = R(30) + 1412;
            BL(0x80A0167Cu, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 3250;
                st16(base, (R(30) + 1632), R(0));
            }
        } else {
            LFS(1, R(31) + 168);
            R(3) = R(30) + 1412;
            BL(0x80A0169Cu, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 3250;
                st16(base, (R(30) + 1632), R(0));
            }
        }
    }
    R(3) = R(30) + 492;
    BL(0x80A016B4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 76);
        R(3) = R(30) + 1412;
        STFS(R(30) + AC_SPEED_Y, 1);
        BL(0x80A016CCu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(31) + 152);
            R(3) = R(30);
            R(4) = R(30) + 1620;
            BL(0x80A016E4u, hle_fn_3_5E1D0);
        } else {
            LFS(1, R(31) + 156);
            R(3) = R(30) + 1412;
            BL(0x80A016F4u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 152);
                R(3) = R(30);
                R(4) = R(30) + 1608;
                BL(0x80A0170Cu, hle_fn_3_5E1D0);
            }
        }
    }
    R(3) = R(30) + 1412;
    BL(0x80A01714u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(31) + 168);
        R(3) = R(30) + 1412;
        BL(0x80A01728u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EG_SID_ATTACK;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0174Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A01770: daEnGabon_c::initializeState_Attack (its StateID's, sinit) */
static void eg_initializeState_Attack(GM_CTX) {
    I2_FN(0x80A01770u);
    R(4) = 0x80AD0000u;
    R(5) = 1;
    LFS(1, F_4_FEE0);
    NV_R(31, 0x80AF0000u);
    R(4) = R(31) - 23136;
    NV_R(30, R(3));
    BL(0x80A017A0u, hle_fn_3_5E0B0);
    R(3) = R(30);
    R(4) = R(31) - 23136;
    R(5) = 1;
    BL(0x80A017B0u, hle_fn_3_5E140);
    R(3) = R(30);
    BL(0x80A017B8u, hle_fn_3_5DBB0);
}

/* 0x80A017D0: daEnGabon_c::finalizeState_Attack (its StateID's, sinit) */
static void eg_finalizeState_Attack(GM_CTX) {
    return;
}

/* 0x80A017E0: daEnGabon_c::executeState_Attack (its StateID's, sinit) */
static void eg_executeState_Attack(GM_CTX) {
    I2_FN(0x80A017E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EG_RO_FE30);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1472);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ctx->lr = 0x80A01814u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A01828u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A01830u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A01838u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A01840u, hle_fn_3_5D8E0);
    R(3) = R(30) + 492;
    BL(0x80A01848u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 76);
        R(3) = R(30) + 1412;
        STFS(R(30) + AC_SPEED_Y, 0);
        LFS(1, R(31) + 180);
        BL(0x80A01864u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(3, R(30) + 1604);
            R(3) = R(30);
            LFS(2, R(30) + AC_POS_Y);
            R(4) = sp + 24;
            LFS(0, R(30) + 1596);
            STFS(sp + 24, 0);
            LFS(1, R(31) + 72);
            STFS(sp + 28, 2);
            STFS(sp + 32, 3);
            BL(0x80A01894u, hle_fn_3_5E1D0);
        } else {
            LFS(1, R(31) + 184);
            R(3) = R(30) + 1412;
            BL(0x80A018A4u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 152);
                R(3) = R(30);
                R(4) = R(30) + 1608;
                BL(0x80A018BCu, hle_fn_3_5E1D0);
            }
        }
    }
    R(3) = R(30) + 1412;
    BL(0x80A018C4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EG_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A018E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 188);
    R(3) = R(30) + 1412;
    BL(0x80A018F8u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x80A01908u, hle_fn_3_5DC30);
        return;
    }
    LFS(1, R(31) + 192);
    R(3) = R(30) + 1412;
    BL(0x80A01918u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(30) + AC_POS_X;
        BL(0x80A01934u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 534;
        R(6) = 0;
        BL(0x80A01948u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        return;
    }
    LFS(1, R(31) + 196);
    R(3) = R(30) + 1412;
    BL(0x80A01958u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(30) + AC_POS_X;
        BL(0x80A01974u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 533;
        R(6) = 0;
        BL(0x80A01988u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
}

/* 0x80A019A0: daEnGabon_c::initializeState_DieFumi (vtable 0x80AEA5B0 + 0x16C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80A019A0u);
    R(5) = 0x80AD0000u;
    R(4) = EG_DATA_A5A8;
    LFS(1, F_2_FEC0);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A019CCu, hle_fn_3_5E0B0);
    R(3) = R(31);
    BL(0x80A019D4u, dieFumi_Begin__5dEn_cFv_800A1470);
}

/* 0x80A019F0: daEnGabon_c::finalizeState_DieFumi (vtable 0x80AEA5B0 + 0x174; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_finalizeState_DieFumi(GM_CTX) {
    return;
}

/* 0x80A01A00: daEnGabon_c::executeState_DieFumi (vtable 0x80AEA5B0 + 0x170; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80A01A00u);
    NV_R(31, 2048);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1117);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(3) + 1412;
        LFS(1, F_0_2);
        BL(0x80A01A38u, hle_setUpdateRate__Q23m3d6banm_cFf);
        NV_R(31, 768);
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A01A50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
    R(3) = R(30);
    R(0) = R(0) + R(31);
    st16(base, (R(30) + AC_ANGLE_X), R(0));
    BL(0x80A01A64u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A01A6Cu, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(30);
    LFS(1, F_1_FE78);
    R(4) = R(30) + AC_POS_X;
    BL(0x80A01A80u, hle_DoStuffAndMarkDead);
}

/* 0x80A01AA0: daEnGabon_c::initializeState_DieFall (vtable 0x80AEA5B0 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A01AA0u);
    R(5) = 0x80AD0000u;
    R(4) = EG_DATA_A5A8;
    LFS(1, F_2_FEC0);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A01ACCu, hle_fn_3_5E0B0);
    R(3) = R(31);
    BL(0x80A01AD4u, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x80A01AF0: daEnGabon_c::finalizeState_DieFall (vtable 0x80AEA5B0 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_finalizeState_DieFall(GM_CTX) {
    return;
}

/* 0x80A01B00: daEnGabon_c::executeState_DieFall (vtable 0x80AEA5B0 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A01B00u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1117);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(3) + 1412;
        LFS(1, F_0_2);
        BL(0x80A01B30u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A01B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A01B4Cu, dieFall_Execute__5dEn_cFv_800A1830);
}

/* 0x80A01B60: daEnGabon_c::finalUpdate (vtable 0x80AEA5B0 + 0x5C) */
static void eg_finalUpdate(GM_CTX) {
    I2_FN(0x80A01B60u);
    NV_R(31, R(3));
    BL(0x80A01B78u, hle_fn_3_5D680);
    R(3) = R(31);
    BL(0x80A01B80u, hle_fn_3_5D7E0);
}

/* 0x80A01BA0: daEnGabon_c::returnState_Ice (vtable 0x80AEA5B0 + 0x238; the slot's name from NSMBW-Decomp's dEn_c) */
static void eg_returnState_Ice(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EG_SID_MOVE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A01BC0: daEnGabon_c::dtor (vtable 0x80AEA5B0 + 0x48) */
static void eg_dtor(GM_CTX) {
    I2_FN(0x80A01BC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1472;
        BL(0x80A01BF0u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A01C00u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A01C0Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A01C18u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A01C24u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A01C34u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A01C50: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eg_sinit(GM_CTX) {
    I2_FN(0x80A01C50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(29, EG_PROFILE);
    R(3) = R(29) + 824;
    NV_R(26, gm_u32(R(29) + 824));
    R(6) = R(29) + 836;
    R(5) = R(29) + 848;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EG_BSS_4A70);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1040;
    R(10) = gm_u32(R(29) + 836);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 848);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A01CD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 212));
    NV_R(31, EG_DATA_AA04);
    R(12) = gm_u32(sp + 216);
    NV_R(30, 0x80A00000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(30) + 8496;
    R(10) = gm_u32(sp + 200);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x80A01D3Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 860;
    R(6) = R(29) + 872;
    R(5) = R(29) + 884;
    NV_R(26, gm_u32(R(29) + 860));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1068;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 872);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 884);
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
    BL(0x80A01D9Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(30) + 8496;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80A01DF8u, __register_global_object_809A2E40);
    R(3) = R(29) + 896;
    R(6) = R(29) + 908;
    R(5) = R(29) + 920;
    NV_R(26, gm_u32(R(29) + 896));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1096;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 908);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 920);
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
    BL(0x80A01E58u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) + 8496;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80A01EB4u, __register_global_object_809A2E40);
    R(3) = R(29) + 932;
    R(6) = R(29) + 944;
    R(5) = R(29) + 956;
    NV_R(26, gm_u32(R(29) + 932));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1124;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 944);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 956);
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
    BL(0x80A01F14u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) + 8496;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 208, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A01F70u, __register_global_object_809A2E40);
    R(5) = R(29) + 968;
    R(4) = R(29) + 980;
    R(3) = R(29) + 992;
    R(11) = gm_u32(R(29) + 968);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1152);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 980);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 992);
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
    BL(0x80A01FCCu, hle_fn_3_5F430);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x80A01FDCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EG_DATA_A9D0);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A00000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) + 8592;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 256;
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
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80A02048u, __register_global_object_809A2E40);
    R(5) = R(29) + 1004;
    R(4) = R(29) + 1016;
    R(3) = R(29) + 1028;
    R(11) = gm_u32(R(29) + 1004);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1184);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1016);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1028);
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
    BL(0x80A020A4u, hle_fn_3_5F420);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x80A020B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 8592;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 320;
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
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80A02114u, __register_global_object_809A2E40);
    R(11) = sp + 256;
}

/* 0x80A021F0: not read further (by use): no calls */
static void eg_21f0(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x80A02200: not read further (by use): no calls */
static void eg_2200(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFUMI;
}

/* 0x80A024F0: the profile's build (EN_GAKE_NOKO): new daEnGakeNoko_c, its constructor inlined (the vtable 0x80AEAAA0) */
static void egn_build(GM_CTX) {
    I2_FN(0x80A024F0u);
    R(3) = 1824;
    BL(0x80A02510u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A02520u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EGN_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A02534u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A02544u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A02550u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EGN_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A0257Cu, hle___ct__12mAllocator_cFv);
        NV_R(29, R(30) + 1524);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        R(3) = R(29);
        gm_set_u32(R(30) + 1512, R(31));
        BL(0x80A02598u, hle___ct__Q23EGG6EffectFv);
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

/* 0x80A025E0: daEnGakeNoko_c::create (vtable 0x80AEAAA0 + 0x8) */
static void egn_create(GM_CTX) {
    I2_FN(0x80A025E0u);
    BL(0x80A025F0u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x80A02610: daEnGakeNoko_c::execute (vtable 0x80AEAAA0 + 0x20) */
static void egn_execute(GM_CTX) {
    I2_FN(0x80A02610u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A02638u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A02644u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A02660: daEnGakeNoko_c::draw (vtable 0x80AEAAA0 + 0x2C) */
static void egn_draw(GM_CTX) {
    I2_FN(0x80A02660u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EGN_RO_FF08);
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
    BL(0x80A026C0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A026D4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A026E8u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 16);
    R(3) = sp + 88;
    LFS(2, R(31) + 20);
    FU(3) = FU(1);
    BL(0x80A026FCu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80A0270Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A02720u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 16);
    R(3) = sp + 40;
    LFS(2, R(31) + 24);
    FU(3) = FU(1);
    BL(0x80A02734u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80A02744u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A02758u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x80A02764u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80A02770u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80A0277Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A02790u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 140));
    R(3) = 1;
}

/* 0x80A027B0: daEnGakeNoko_c::deleteReady (vtable 0x80AEAAA0 + 0x38) */
static void egn_deleteReady(GM_CTX) {
    return;
}

/* 0x80A027C0: daEnGakeNoko_c::doDelete (vtable 0x80AEAAA0 + 0x14) */
static void egn_doDelete(GM_CTX) {
    I2_FN(0x80A027C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A027D8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1472);
        R(3) = R(31) + 1472;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A027F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1412);
        R(3) = R(31) + 1412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A0280Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A02820u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A02840: daEnGakeNoko_c::Normal_VsPlHitCheck (vtable 0x80AEAAA0 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void egn_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A02840u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = 56;
    NV_R(29, R(3));
    R(3) = gm_u32(R(5) + 4);
    BL(0x80A02870u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(12) = gm_u32(R(12) + 256);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A02894u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    R(6) = 0;
    BL(0x80A028ACu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 1) != 0) {
        if (CMPS(R(3), 3) != 0) {
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(29);
                R(4) = R(30);
                R(5) = R(31);
                BL(0x80A028E8u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
                return;
            }
            return;
        }
    }
    R(4) = gm_u8(R(29) + 840);
    R(3) = R(29);
    BL(0x80A028D4u, hle_fn_3_5FD00);
}

/* 0x80A02910: daEnGakeNoko_c::Normal_VsEnHitCheck (vtable 0x80AEAAA0 + 0xF4; the slot's name from NSMBW-Decomp's dEn_c) */
static void egn_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80A02910u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EGN_BSS_4BF0);
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(6) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(6) + 916);
    R(3) = R(6) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A02958u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(30) + 272;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A0296Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(29) + 4);
        LFS(0, R(31) + AC_POS_X);
        LFS(1, R(3) + 172);
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = ctx->cr;
        R(3) = 0x80430000u;
        R(0) = rotl32(R(0), 1) & 0x1u;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(0) = cntlzw(R(0));
        R(3) = sp + 8;
        NV_R(29, rotl32(R(0), 27) & 0xFFu);
        R(4) = R(31) + AC_POS_X;
        BL(0x80A029B0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 379;
        R(6) = 0;
        BL(0x80A029C4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(3) = R(31);
        R(4) = R(29);
        BL(0x80A029D0u, hle_fn_3_5FD00);
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A029E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(30) + 80;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A029FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A02A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30) + 16;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A02A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(0) = gm_u8(R(31) + 840);
    LFS(1, R(28) + 92);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_33 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FF18);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) skip_33 = 1;
    }
    if (!skip_33) {
        if (CMPU(R(0), 0x1u) != 0) {
            return;
        }
        R(3) = 0x80AD0000u;
        LFS(0, F_0_FF18);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            return;
        }
    }
    R(0) = gm_u8(R(31) + 840);
    LFS(0, R(31) + AC_SPEED_X);
    R(3) = EGN_RO_FF10;
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    STFS(R(31) + AC_SPEED_X, 0);
    gm_set_u8(R(31) + 1464, (uint8_t)R(0));
}

/* 0x80A02AD0: not read further (by use): no calls */
static void egn_2ad0(GM_CTX) {
    GM_FN(0x80A02AD0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(12) = 0x80AD0000u;
    { uint32_t ea_ = R(12) - 216; R(11) = ld32(base, ea_); R(12) = ea_; }
    R(0) = 1;
    gm_set_u8(R(3) + 1074, (uint8_t)R(0));
    R(10) = gm_u32(R(12) + 4);
    R(9) = gm_u32(R(12) + 8);
    R(7) = gm_u32(R(12) + 16);
    R(6) = gm_u32(R(12) + 20);
    R(5) = gm_u32(R(12) + 24);
    R(8) = gm_u32(R(12) + 12);
    R(0) = gm_u32(R(12) + 28);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 8, R(11));
    R(0) = gm_u8(sp + 37);
    gm_set_u32(sp + 12, R(10));
    LFS(3, sp + 8);
    gm_set_u32(sp + 16, R(9));
    LFS(2, sp + 12);
    gm_set_u32(sp + 20, R(8));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u8(sp + 36, (uint8_t)R(4));
    STFS(R(3) + 1044, 3);
    STFS(R(3) + 1048, 2);
    STFS(R(3) + 1052, 1);
    STFS(R(3) + 1056, 0);
    gm_set_u32(R(3) + 1060, R(7));
    gm_set_u32(R(3) + 1064, R(6));
    gm_set_u32(R(3) + 1068, R(5));
    gm_set_u8(R(3) + 1072, (uint8_t)R(4));
    gm_set_u8(R(3) + 1073, (uint8_t)R(0));
}

/* 0x80A02B70: not read further (by use): calls getUnitKind__5dBc_cFffUc; fields + 172, + 176, + 911 */
static void egn_2b70(GM_CTX) {
    I2_FN(0x80A02B70u);
    LFS(1, R(4) + 0);
    LFS(0, R(5) + 0);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    FS(1, F(3) + F(1));
    R(3) = gm_u8(R(3) + 911);
    FS(2, F(2) + F(0));
    BL(0x80A02B9Cu, hle_getUnitKind__5dBc_cFffUc);
    R(3) = rotl32(R(3), 16) & 0xFFu;
    R(0) = R(3) - 8;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A02BC0: daEnGakeNoko_c::createIceActor (vtable 0x80AEAAA0 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void egn_createIceActor(GM_CTX) {
    I2_FN(0x80A02BC0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(6) = EGN_RO_FF08;
    LFS(3, R(6) + 68);
    R(0) = 0;
    R(4) = sp + 56;
    LFS(2, R(6) + 72);
    LFS(6, R(3) + AC_POS_Z);
    LFS(4, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(6) + 64);
    gm_set_u32(sp + 60, R(0));
    FS(5, F(1) - F(0));
    LFS(1, R(6) + 76);
    gm_set_u32(sp + 64, R(0));
    LFS(0, R(6) + 16);
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    gm_set_u32(sp + 92, R(0));
    gm_set_u32(sp + 96, R(0));
    gm_set_u32(sp + 100, R(0));
    gm_set_u32(sp + 104, R(0));
    gm_set_u32(sp + 108, R(0));
    gm_set_u32(sp + 112, R(0));
    gm_set_u32(sp + 56, R(0));
    LFS(7, R(3) + AC_POS_Z);
    LFS(8, R(3) + AC_POS_Y);
    LFS(9, R(3) + AC_POS_X);
    R(3) = R(3) + 1156;
    STFS(sp + 44, 4);
    STFS(sp + 12, 5);
    STFS(sp + 28, 6);
    STFS(sp + 60, 9);
    STFS(sp + 64, 8);
    STFS(sp + 68, 7);
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 72, 3);
    STFS(sp + 76, 2);
    STFS(sp + 80, 1);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    STFS(sp + 100, 0);
    STFS(sp + 104, 0);
    STFS(sp + 108, 0);
    STFS(sp + 112, 0);
    BL(0x80A02CA8u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 56;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A02CC4u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A02CE0: daEnGakeNoko_c::initializeState_Move (its StateID's, sinit) */
static void egn_initializeState_Move(GM_CTX) {
    I2_FN(0x80A02CE0u);
    gptr sp = gm_frame_sp;
    R(4) = EGN_DATA_AA6C;
    NV_R(31, EGN_RO_FF08);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A02D10u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31) + 8;
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(0) = gm_u8(R(30) + 840);
    R(5) = sp + 8;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = gm_u32(R(6) + R(0));
    BL(0x80A02D34u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 16);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A02D44u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u8(R(30) + 840);
    R(3) = R(31) + 0;
    LFS(0, R(31) + 16);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(30) + AC_SPEED_Y, 0);
    LFS(1, R(3) + R(0));
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x80A02D80: daEnGakeNoko_c::finalizeState_Move (its StateID's, sinit) */
static void egn_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80A02D90: daEnGakeNoko_c::executeState_Move (its StateID's, sinit) */
static void egn_executeState_Move(GM_CTX) {
    I2_FN(0x80A02D90u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80B10000u;
    NV_R(31, EGN_RO_FF08);
    NV_R(30, R(3));
    R(0) = gm_u8(EGN_BSS_4DF0);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B10000u;
        LFS(2, R(31) + 80);
        R(4) = R(5) + 19960;
        LFS(1, R(31) + 84);
        LFS(0, R(31) + 88);
        R(0) = 1;
        STFS(EGN_BSS_4DF8, 2);
        STFS(R(4) + 4, 1);
        STFS(R(4) + 8, 0);
        STFS(R(4) + 12, 1);
        gm_set_u8(R(6) + 19952, (uint8_t)R(0));
    }
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A02DFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A02E04u, hle_doSpriteMovement);
    R(0) = gm_u8(R(30) + 840);
    R(5) = EGN_BSS_4DF8;
    R(3) = R(30);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(4) = sp + 8;
    R(6) = R(5) + R(0);
    R(5) = sp + 12;
    LFS(0, R(6) + 4);
    LFS(1, R(6) + 0);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x80A02E38u, hle_fn_3_5FDA0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = R(31) + 8;
        LFS(0, R(30) + AC_SPEED_X);
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(3) + R(0));
        STFS(R(30) + AC_SPEED_X, 0);
        gm_set_u8(R(30) + 1464, (uint8_t)R(0));
    }
}

/* 0x80A02E80: daEnGakeNoko_c::initializeState_FoolMove (its StateID's, sinit) */
static void egn_initializeState_FoolMove(GM_CTX) {
    I2_FN(0x80A02E80u);
    gptr sp = gm_frame_sp;
    R(4) = EGN_DATA_AA6C;
    NV_R(31, EGN_RO_FF08);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A02EB0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31) + 8;
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(0) = gm_u8(R(30) + 840);
    R(5) = sp + 8;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = gm_u32(R(6) + R(0));
    BL(0x80A02ED4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 16);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A02EE4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u8(R(30) + 840);
    R(3) = R(31) + 0;
    LFS(0, R(31) + 16);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(30) + AC_SPEED_Y, 0);
    LFS(1, R(3) + R(0));
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x80A02F20: daEnGakeNoko_c::finalizeState_FoolMove (its StateID's, sinit) */
static void egn_finalizeState_FoolMove(GM_CTX) {
    return;
}

/* 0x80A02F30: daEnGakeNoko_c::executeState_FoolMove (its StateID's, sinit) */
static void egn_executeState_FoolMove(GM_CTX) {
    I2_FN(0x80A02F30u);
    gptr sp = gm_frame_sp;
    R(5) = EGN_RO_FF08;
    NV_R(31, EGN_BSS_4BF0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(31) + 536);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(5) + 92);
        R(4) = R(31) + 544;
        LFS(1, R(5) + 84);
        R(0) = 1;
        LFS(0, R(5) + 96);
        STFS(R(31) + 544, 2);
        STFS(R(4) + 4, 1);
        STFS(R(4) + 8, 0);
        STFS(R(4) + 12, 1);
        gm_set_u8(R(31) + 536, (uint8_t)R(0));
    }
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A02F9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A02FA4u, hle_doSpriteMovement);
    R(5) = gm_u8(R(30) + 840);
    R(0) = R(31) + 544;
    R(3) = R(30);
    R(4) = sp + 8;
    R(6) = rotl32(R(5), 3) & 0xFFFFFFF8u;
    R(5) = sp + 12;
    R(6) = R(0) + R(6);
    LFS(0, R(6) + 4);
    LFS(1, R(6) + 0);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x80A02FD4u, hle_fn_3_5FDA0);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A02FF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A03010: daEnGakeNoko_c::initializeState_Air (its StateID's, sinit) */
static void egn_initializeState_Air(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 40;
    LFS(0, F_0_FF18);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    gm_set_u32(R(3) + 1520, R(0));
}

/* 0x80A03030: daEnGakeNoko_c::finalizeState_Air (its StateID's, sinit) */
static void egn_finalizeState_Air(GM_CTX) {
    return;
}

/* 0x80A03040: daEnGakeNoko_c::executeState_Air (its StateID's, sinit) */
static void egn_executeState_Air(GM_CTX) {
    I2_FN(0x80A03040u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A03068u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 1520);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1520, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EGN_SID_AWAKE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A03094u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A030B0: daEnGakeNoko_c::initializeState_Awake (its StateID's, sinit) */
static void egn_initializeState_Awake(GM_CTX) {
    I2_FN(0x80A030B0u);
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0_FF18);
    NV_R(30, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A030D8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) - 232);
    R(3) = 30;
    R(0) = 1;
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 1520, R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A03110: daEnGakeNoko_c::finalizeState_Awake (its StateID's, sinit) */
static void egn_finalizeState_Awake(GM_CTX) {
    return;
}

/* 0x80A03120: daEnGakeNoko_c::executeState_Awake (its StateID's, sinit) */
static void egn_executeState_Awake(GM_CTX) {
    I2_FN(0x80A03120u);
    NV_R(31, EGN_RO_FF08);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A03154u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A0315Cu, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u32(R(30) + 1520);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(30) + 1520, R(0));
            if (!CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EGN_SID_FALL;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A031E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = gm_u32(R(30) + 1520);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 1520, R(0));
    if (CR_BIT(ctx, 1)) {
        return;
    }
    LFS(1, R(31) + 64);
    R(3) = R(30) + 1412;
    BL(0x80A03190u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 16);
    R(3) = 60;
    LFS(0, R(31) + 100);
    R(0) = 2;
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 1);
    gm_set_u32(R(30) + 1520, R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A03200: daEnGakeNoko_c::initializeState_Fall (its StateID's, sinit) */
static void egn_initializeState_Fall(GM_CTX) {
    I2_FN(0x80A03200u);
    R(4) = 0x80AD0000u;
    LFS(1, F_20);
    NV_R(31, 0x80AD0000u);
    LFS(0, F_0_FF18);
    NV_R(30, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    R(3) = R(3) + 1412;
    BL(0x80A0323Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(31) - 232);
    R(3) = R(30) + 1412;
    BL(0x80A03248u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A03260: daEnGakeNoko_c::finalizeState_Fall (its StateID's, sinit) */
static void egn_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x80A03270: daEnGakeNoko_c::executeState_Fall (its StateID's, sinit) */
static void egn_executeState_Fall(GM_CTX) {
    I2_FN(0x80A03270u);
    gptr sp = gm_frame_sp;
    NV_R(31, EGN_PROFILE);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A032A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A032ACu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A032B4u, hle_doSpriteMovement);
    R(3) = 0x80AD0000u;
    LFS(0, R(30) + AC_POS_Y);
    LFS(1, F_24);
    R(3) = R(30) + 1524;
    LFS(3, R(30) + AC_POS_Z);
    R(4) = R(31) + 72;
    LFS(2, R(30) + AC_POS_X);
    FS(0, F(1) + F(0));
    STFS(sp + 8, 2);
    R(6) = sp + 8;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 12, 0);
    R(8) = 0;
    STFS(sp + 16, 3);
    R(12) = gm_u32(R(30) + 1524);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A03300u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    R(4) = R(31) + 64;
    R(5) = R(31) + 68;
    BL(0x80A03310u, hle_fn_3_5FDA0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EGN_SID_HANG;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A03334u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A03350: daEnGakeNoko_c::initializeState_Fall2 (its StateID's, sinit) */
static void egn_initializeState_Fall2(GM_CTX) {
    I2_FN(0x80A03350u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(0, F_0_FF18);
    NV_R(31, R(3));
    LFS(1, F_3);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    R(3) = R(3) + 1412;
    BL(0x80A03388u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 25;
    gm_set_u32(R(31) + 1520, R(0));
}

/* 0x80A033B0: daEnGakeNoko_c::finalizeState_Fall2 (its StateID's, sinit) */
static void egn_finalizeState_Fall2(GM_CTX) {
    return;
}

/* 0x80A033C0: daEnGakeNoko_c::executeState_Fall2 (its StateID's, sinit) */
static void egn_executeState_Fall2(GM_CTX) {
    I2_FN(0x80A033C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EGN_PROFILE);
    NV_R(30, EGN_RO_FF08);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A03400u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A03408u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A03410u, hle_doSpriteMovement);
    R(3) = gm_u32(R(29) + 1520);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(29) + 1520, R(0));
    } else {
        LFS(1, R(30) + 104);
        R(3) = R(29) + 1412;
        BL(0x80A03434u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        LFS(1, R(30) + 16);
        R(3) = R(29) + 1412;
        BL(0x80A03440u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(30) + 84);
        R(3) = R(29) + 1524;
        LFS(0, R(29) + AC_POS_Y);
        R(4) = R(31) + 72;
        LFS(3, R(29) + AC_POS_Z);
        R(6) = sp + 8;
        LFS(2, R(29) + AC_POS_X);
        FS(0, F(1) + F(0));
        STFS(sp + 8, 2);
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 12, 0);
        STFS(sp + 16, 3);
        R(12) = gm_u32(R(29) + 1524);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A03488u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    R(4) = R(31) + 92;
    R(5) = R(31) + 96;
    BL(0x80A03498u, hle_fn_3_5FDA0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EGN_SID_HANG;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A034BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A034E0: daEnGakeNoko_c::initializeState_Hang (its StateID's, sinit) */
static void egn_initializeState_Hang(GM_CTX) {
    I2_FN(0x80A034E0u);
    R(4) = 0x80AD0000u;
    LFS(1, F_6);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A03504u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(0) = 60;
    gm_set_u32(R(31) + 1520, R(0));
}

/* 0x80A03520: daEnGakeNoko_c::finalizeState_Hang (its StateID's, sinit) */
static void egn_finalizeState_Hang(GM_CTX) {
    return;
}

/* 0x80A03530: daEnGakeNoko_c::executeState_Hang (its StateID's, sinit) */
static void egn_executeState_Hang(GM_CTX) {
    R(4) = gm_u32(R(3) + 1520);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1520, R(0));
    if ((CR_BIT(ctx, 1))) return;
    R(12) = gm_u32(R(3) + 96);
    R(4) = EGN_SID_FOOLMOVE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A03558: (empty; no StateID or vtable here refers to it) (by use) */
static void egn_noop_3558(GM_CTX) {
    return;
}

/* 0x80A03560: daEnGakeNoko_c::initializeState_DieFumi (vtable 0x80AEAAA0 + 0x16C; the slot's name from NSMBW-Decomp's dEn_c) */
static void egn_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80A03560u);
    NV_R(31, EGN_RO_FF08);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A03590u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(30) + 1072);
    R(7) = 0;
    R(5) = gm_u32(R(30) + 1064);
    R(3) = R(31) + 112;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(1, R(31) + 16);
    LFS(4, R(3) + R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
    LFS(3, R(31) + 64);
    LFS(2, R(31) + 120);
    LFS(0, R(31) + 124);
    R(6) = gm_u8(R(30) + 1073);
    gm_set_u32(R(30) + 628, R(7));
    R(6) = (int8_t)R(6);
    gm_set_u8(R(30) + 840, (uint8_t)R(4));
    STFS(R(30) + AC_SPEED_X, 4);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    STFS(R(30) + 252, 1);
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, DSCOREMNG_C_SMC_SCORE_X);
            R(3) = gm_u32(R(3) - 24496);
            R(4) = R(30);
            LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
            BL(0x80A03610u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        }
    }
}

/* 0x80A03630: daEnGakeNoko_c::finalizeState_DieFumi (vtable 0x80AEAAA0 + 0x174; the slot's name from NSMBW-Decomp's dEn_c) */
static void egn_finalizeState_DieFumi(GM_CTX) {
    return;
}

/* 0x80A03640: daEnGakeNoko_c::executeState_DieFumi (vtable 0x80AEAAA0 + 0x170; the slot's name from NSMBW-Decomp's dEn_c) */
static void egn_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80A03640u);
    NV_R(31, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(0) = R(4) - 768;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    BL(0x80A03664u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A0366Cu, hle_doSpriteMovement);
}

/* 0x80A03680: daEnGakeNoko_c::dtor (vtable 0x80AEAAA0 + 0x48) */
static void egn_dtor(GM_CTX) {
    I2_FN(0x80A03680u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x5F4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A036C4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80A036D8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1472;
    R(4) = -1;
    BL(0x80A036E4u, hle___dt__Q23m3d11anmTexPat_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A036F4u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x80A03700u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x80A0370Cu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80A03718u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80A03728u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A03750: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void egn_sinit(GM_CTX) {
    I2_FN(0x80A03750u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(29, EGN_PROFILE);
    R(3) = R(29) + 768;
    NV_R(27, gm_u32(R(29) + 768));
    R(6) = R(29) + 780;
    R(5) = R(29) + 792;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EGN_BSS_4BF0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1056;
    R(10) = gm_u32(R(29) + 780);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 792);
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
    BL(0x80A037D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, EGN_DATA_AF8C);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x80A00000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) + 15776;
    R(10) = gm_u32(sp + 272);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x80A0383Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 804;
    R(6) = R(29) + 816;
    R(5) = R(29) + 828;
    NV_R(27, gm_u32(R(29) + 804));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1092;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 816);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 828);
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
    BL(0x80A0389Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 15776;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x80A038F8u, __register_global_object_809A2E40);
    R(3) = R(29) + 840;
    R(6) = R(29) + 852;
    R(5) = R(29) + 864;
    NV_R(27, gm_u32(R(29) + 840));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1124;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 852);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 864);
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
    BL(0x80A03958u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 15776;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x80A039B4u, __register_global_object_809A2E40);
    R(3) = R(29) + 876;
    R(6) = R(29) + 888;
    R(5) = R(29) + 900;
    NV_R(27, gm_u32(R(29) + 876));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1152;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 888);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 900);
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
    BL(0x80A03A14u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 15776;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80A03A70u, __register_global_object_809A2E40);
    R(3) = R(29) + 912;
    R(6) = R(29) + 924;
    R(5) = R(29) + 936;
    NV_R(27, gm_u32(R(29) + 912));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1184;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 924);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 936);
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
    BL(0x80A03AD0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 15776;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 272, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A03B2Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 948;
    R(6) = R(29) + 960;
    R(5) = R(29) + 972;
    NV_R(27, gm_u32(R(29) + 948));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1216;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 960);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 972);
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
    BL(0x80A03B8Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 15776;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 336, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A03BE8u, __register_global_object_809A2E40);
    R(3) = R(29) + 984;
    R(6) = R(29) + 996;
    R(5) = R(29) + 1008;
    NV_R(27, gm_u32(R(29) + 984));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 996);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1008);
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
    BL(0x80A03C48u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 15776;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 400, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A03CA4u, __register_global_object_809A2E40);
    R(5) = R(29) + 1020;
    R(4) = R(29) + 1032;
    R(3) = R(29) + 1044;
    R(11) = gm_u32(R(29) + 1020);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1280);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1032);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1044);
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
    BL(0x80A03D00u, hle_fn_3_61090);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x80A03D10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EGN_DATA_AF58;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_80A03E00;
    R(9) = gm_u32(sp + 28);
    R(5) = R(28) + 448;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(30));
    gm_set_u32(R(3) + 16, R(29));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 460, R(6));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x80A03D7Cu, __register_global_object_809A2E40);
    R(11) = sp + 320;
}

/* 0x80A03E60: not read further (by use): no calls */
static void egn_3e60(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFUMI;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void e6_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=en06) */
GM_HLE_INT (fn_3_52890, A(0), ED_SIZE) { ed_build(GM_PASS); }
GM_HLE_VOID(fn_3_52930, A(0), ED_SIZE) { ed_createModel_5700(GM_PASS); }
GM_HLE_VOID(fn_3_529F0, A(0), ED_SIZE) { ed_setAnim_57c0(GM_PASS); }
GM_HLE_VOID(fn_3_52A70, A(0), ED_SIZE) { ed_f5840(GM_PASS); }
GM_HLE_VOID(fn_3_52A90, A(0), ED_SIZE) { ed_f5860(GM_PASS); }
GM_HLE_VOID(fn_3_52AD0, A(0), ED_SIZE) { ed_f58a0(GM_PASS); }
GM_HLE_VOID(fn_3_52B10, A(0), ED_SIZE) { ed_f58e0(GM_PASS); }
GM_HLE_VOID(fn_3_52B60, A(0), ED_SIZE) { ed_noop_f5930(GM_PASS); }
GM_HLE_VOID(fn_3_52B70, A(0), ED_SIZE) { ed_f5940(GM_PASS); }
GM_HLE_VOID(fn_3_52B80, A(0), ED_SIZE) { ed_playSound_5950(GM_PASS); }
GM_HLE_VOID(fn_3_52BD0, A(0), ED_SIZE) { ed_playSound_59a0(GM_PASS); }
GM_HLE_INT (fn_3_52C20, A(0), ED_SIZE) { ed_f59f0(GM_PASS); }
GM_HLE_INT (fn_3_52C70, A(0), ED_SIZE) { ed_dtor(GM_PASS); }
GM_HLE_INT (__ct_11daEnDosun_cFv, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_INT (__ct_14daEnBigDosun_cFv, A(0), EN_SIZE) { en_build_bigdosun(GM_PASS); }
GM_HLE_INT (onCreate__11daEnDosun_cFv, A(0), EN_SIZE) { en_create(GM_PASS); }
GM_HLE_INT (onExecute__11daEnDosun_cFv, A(0), EN_SIZE) { en_execute(GM_PASS); }
GM_HLE_INT (onDraw__11daEnDosun_cFv, A(0), EN_SIZE) { en_draw(GM_PASS); }
GM_HLE_INT (onDelete__11daEnDosun_cFv, A(0), EN_SIZE) { en_doDelete(GM_PASS); }
GM_HLE_VOID(_vf108__11daEnDosun_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { en_hitCallback_Large(GM_PASS); }
GM_HLE_VOID(collisionCat3_StarPower__11daEnDosun_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { en_hitCallback_Star(GM_PASS); }
GM_HLE_INT (_vf110__11daEnDosun_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { en_hitCallback_Rolling(GM_PASS); }
GM_HLE_VOID(_vf144__11daEnDosun_cFi, A(0), EN_SIZE) { en_setDeathInfo_Quake(GM_PASS); }
GM_HLE_INT (CreateIceActors__11daEnDosun_cFv, A(0), EN_SIZE) { en_createIceActor(GM_PASS); }
GM_HLE_VOID(setupBodyModel__11daEnDosun_cFv, A(0), EN_SIZE) { en_setupBodyModel__11daEnDosun_cFv(GM_PASS); }
GM_HLE_VOID(s_809F6530__11daEnDosun_cFv, A(0), EN_SIZE) { en_s_809F6530__11daEnDosun_cFv(GM_PASS); }
GM_HLE_VOID(spawnEffects__11daEnDosun_cFv, A(0), EN_SIZE) { en_spawnEffects__11daEnDosun_cFv(GM_PASS); }
GM_HLE_VOID(killedByLevelClear__11daEnDosun_cFv, A(0), EN_SIZE) { en_allEnemyDeathEffSet(GM_PASS); }
GM_HLE_VOID(fn_3_53AA0, A(0), EN_SIZE) { en_initializeState_UpWait(GM_PASS); }
GM_HLE_VOID(fn_3_53AD0, A(0), EN_SIZE) { en_finalizeState_UpWait(GM_PASS); }
GM_HLE_VOID(fn_3_53AE0, A(0), EN_SIZE) { en_executeState_UpWait(GM_PASS); }
GM_HLE_VOID(fn_3_53B80, A(0), EN_SIZE) { en_initializeState_DownMoveWait(GM_PASS); }
GM_HLE_VOID(fn_3_53BA0, A(0), EN_SIZE) { en_finalizeState_DownMoveWait(GM_PASS); }
GM_HLE_VOID(fn_3_53BB0, A(0), EN_SIZE) { en_executeState_DownMoveWait(GM_PASS); }
GM_HLE_VOID(fn_3_53C20, A(0), EN_SIZE) { en_initializeState_PuruMove(GM_PASS); }
GM_HLE_VOID(fn_3_53C40, A(0), EN_SIZE) { en_finalizeState_PuruMove(GM_PASS); }
GM_HLE_VOID(fn_3_53C50, A(0), EN_SIZE) { en_executeState_PuruMove(GM_PASS); }
GM_HLE_VOID(fn_3_53CB4, A(0), EN_SIZE) { en_noop_f6a84(GM_PASS); }
GM_HLE_VOID(fn_3_53CC0, A(0), EN_SIZE) { en_initializeState_DownMove_Kameck(GM_PASS); }
GM_HLE_VOID(fn_3_53CE0, A(0), EN_SIZE) { en_finalizeState_DownMove_Kameck(GM_PASS); }
GM_HLE_VOID(fn_3_53CF0, A(0), EN_SIZE) { en_executeState_DownMove_Kameck(GM_PASS); }
GM_HLE_VOID(fn_3_53D60, A(0), EN_SIZE) { en_initializeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_53D70, A(0), EN_SIZE) { en_finalizeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_53D80, A(0), EN_SIZE) { en_executeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_53F00, A(0), EN_SIZE) { en_initializeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_53F10, A(0), EN_SIZE) { en_finalizeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_53F20, A(0), EN_SIZE) { en_executeState_DownWait(GM_PASS); }
GM_HLE_VOID(fn_3_53FA0, A(0), EN_SIZE) { en_initializeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_3_53FB0, A(0), EN_SIZE) { en_finalizeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_3_53FC0, A(0), EN_SIZE) { en_executeState_UpMove(GM_PASS); }
GM_HLE_VOID(DieFall_Begin__11daEnDosun_cFv, A(0), EN_SIZE) { en_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(DieFall_End__11daEnDosun_cFv, A(0), EN_SIZE) { en_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(DieFall_Execute__11daEnDosun_cFv, A(0), EN_SIZE) { en_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(Ice_Begin__11daEnDosun_cFv, A(0), EN_SIZE) { en_initializeState_Ice(GM_PASS); }
GM_HLE_VOID(Ice_End__11daEnDosun_cFv, A(0), EN_SIZE) { en_finalizeState_Ice(GM_PASS); }
GM_HLE_VOID(Ice_Execute__11daEnDosun_cFv, A(0), EN_SIZE) { en_executeState_Ice(GM_PASS); }
GM_HLE_INT (collisionCat9_RollingObject__11daEnDosun_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { en_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (collisionCat2_IceBall_15_YoshiIce__11daEnDosun_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { en_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (collisionCat1_Fireball_E_Explosion__11daEnDosun_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { en_hitCallback_Fire(GM_PASS); }
GM_HLE_VOID(kill__11daEnDosun_cFv, A(0), EN_SIZE) { en_block_hit_init(GM_PASS); }
GM_HLE_INT (collisionCat7_GroundPound__11daEnDosun_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { en_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (collisionCatD_Drill__11daEnDosun_cFP13ActivePhysicsP13ActivePhysics, A(0), EN_SIZE) { en_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (__dt_11daEnDosun_cFv, A(0), EN_SIZE) { en_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_54400, A(0), EN_SIZE) { en_sinit(GM_PASS); }
GM_HLE_INT (fn_3_54BD0, A(0), EN_SIZE) { en_f79a0(GM_PASS); }
GM_HLE_INT (fn_3_54BE0, A(0), EN_SIZE) { en_f79b0(GM_PASS); }
GM_HLE_INT (fn_3_54ED0, A(0), EE_SIZE) { ee_build(GM_PASS); }
GM_HLE_INT (fn_3_54F60, A(0), EE_SIZE) { ee_create(GM_PASS); }
GM_HLE_INT (fn_3_54FD0, A(0), EE_SIZE) { ee_execute(GM_PASS); }
GM_HLE_INT (fn_3_55000, A(0), EE_SIZE) { ee_draw(GM_PASS); }
GM_HLE_INT (fn_3_550F0, A(0), EE_SIZE) { ee_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_55100, A(0), EE_SIZE) { ee_initializeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_55110, A(0), EE_SIZE) { ee_finalizeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_55120, A(0), EE_SIZE) { ee_executeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_55130, A(0), EE_SIZE) { ee_createModel_7f00(GM_PASS); }
GM_HLE_INT (fn_3_55240, A(0), EE_SIZE) { ee_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_552D0, A(0), EE_SIZE) { ee_sinit(GM_PASS); }
GM_HLE_INT (fn_3_554C0, A(0), EE_SIZE) { ee_f8290(GM_PASS); }
GM_HLE_INT (fn_3_557B0, A(0), ENE_SIZE) { ene_build(GM_PASS); }
GM_HLE_INT (fn_3_55810, A(0), ENE_SIZE) { ene_create(GM_PASS); }
GM_HLE_INT (fn_3_55880, A(0), ENE_SIZE) { ene_execute(GM_PASS); }
GM_HLE_INT (fn_3_55890, A(0), ENE_SIZE) { ene_draw(GM_PASS); }
GM_HLE_INT (fn_3_558A0, A(0), ENE_SIZE) { ene_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_558B0, A(0), ENE_SIZE) { ene_dtor(GM_PASS); }
GM_HLE_INT (fn_3_55920, A(0), EF_SIZE) { ef_build(GM_PASS); }
GM_HLE_INT (fn_3_55A40, A(0), EF_SIZE) { ef_f8810(GM_PASS); }
GM_HLE_VOID(fn_3_55AE0, A(0), EF_SIZE) { ef_f88b0(GM_PASS); }
GM_HLE_VOID(fn_3_55B10, A(0), EF_SIZE) { ef_f88e0(GM_PASS); }
GM_HLE_VOID(fn_3_55B60, A(0), EF_SIZE) { ef_f8930(GM_PASS); }
GM_HLE_VOID(fn_3_55BC0, A(0), EF_SIZE) { ef_f8990(GM_PASS); }
GM_HLE_VOID(fn_3_55C10, A(0), EF_SIZE) { ef_noop_f89e0(GM_PASS); }
GM_HLE_VOID(fn_3_55C20, A(0), EF_SIZE) { ef_noop_f89f0(GM_PASS); }
GM_HLE_VOID(fn_3_55C30, A(0), EF_SIZE) { ef_noop_f8a00(GM_PASS); }
GM_HLE_VOID(fn_3_55C40, A(0), EF_SIZE) { ef_noop_f8a10(GM_PASS); }
GM_HLE_VOID(fn_3_55C50, A(0), EF_SIZE) { ef_f8a20(GM_PASS); }
GM_HLE_VOID(fn_3_55C70, A(0), EF_SIZE) { ef_f8a40(GM_PASS); }
GM_HLE_VOID(fn_3_55C80, A(0), EF_SIZE) { ef_f8a50(GM_PASS); }
GM_HLE_VOID(fn_3_55C90, A(0), EF_SIZE) { ef_playSound_8a60(GM_PASS); }
GM_HLE_VOID(fn_3_55CF0, A(0), EF_SIZE) { ef_f8ac0(GM_PASS); }
GM_HLE_INT (fn_3_55D30, A(0), EF_SIZE) { ef_f8b00(GM_PASS); }
GM_HLE_INT (fn_3_55D40, A(0), EF_SIZE) { ef_dtor(GM_PASS); }
GM_HLE_INT (fn_3_55E10, A(0), ENF_SIZE) { enf_build(GM_PASS); }
GM_HLE_VOID(fn_3_55F80, A(0), ENF_SIZE) { enf_create(GM_PASS); }
GM_HLE_INT (fn_3_56230, A(0), ENF_SIZE) { enf_preExecute(GM_PASS); }
GM_HLE_INT (fn_3_56260, A(0), ENF_SIZE) { enf_execute(GM_PASS); }
GM_HLE_INT (fn_3_562D0, A(0), ENF_SIZE) { enf_draw(GM_PASS); }
GM_HLE_VOID(fn_3_56300, A(0), ENF_SIZE) { enf_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_56310, A(0), ENF_SIZE) { enf_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_56380, A(0), ENF_SIZE) { enf_f9150(GM_PASS); }
GM_HLE_VOID(fn_3_563B0, A(0), ENF_SIZE) { enf_createModel_9180(GM_PASS); }
GM_HLE_VOID(fn_3_56470, A(0), ENF_SIZE) { enf_calcModel_9240(GM_PASS); }
GM_HLE_VOID(fn_3_56510, A(0), ENF_SIZE) { enf_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_56530, A(0), ENF_SIZE) { enf_f9300(GM_PASS); }
GM_HLE_VOID(fn_3_56810, A(0), ENF_SIZE) { enf_initializeState_Roll(GM_PASS); }
GM_HLE_VOID(fn_3_56820, A(0), ENF_SIZE) { enf_finalizeState_Roll(GM_PASS); }
GM_HLE_VOID(fn_3_56830, A(0), ENF_SIZE) { enf_executeState_Roll(GM_PASS); }
GM_HLE_VOID(fn_3_56A10, A(0), ENF_SIZE) { enf_noop_f97e0(GM_PASS); }
GM_HLE_VOID(fn_3_56A20, A(0), ENF_SIZE) { enf_f97f0(GM_PASS); }
GM_HLE_VOID(fn_3_56CC0, A(0), ENF_SIZE) { enf_noop_f9a90(GM_PASS); }
GM_HLE_INT (fn_3_56CD0, A(0), ENF_SIZE) { enf_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_56CE0, A(0), ENF_SIZE) { enf_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_56CF0, A(0), ENF_SIZE) { enf_hitCallback_WireNet(GM_PASS); }
GM_HLE_INT (fn_3_56D00, A(0), ENF_SIZE) { enf_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_56D10, A(0), ENF_SIZE) { enf_hitCallback_Large(GM_PASS); }
GM_HLE_INT (fn_3_56D20, A(0), ENF_SIZE) { enf_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_56D30, A(0), ENF_SIZE) { enf_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_56D40, A(0), ENF_SIZE) { enf_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_56EA0, A(0), ENF_SIZE) { enf_sinit(GM_PASS); }
GM_HLE_INT (fn_3_57130, A(0), EF2_SIZE) { ef2_build(GM_PASS); }
GM_HLE_INT (fn_3_57310, A(0), EF2_SIZE) { ef2_fa0e0(GM_PASS); }
GM_HLE_INT (fn_3_573D0, A(0), EF2_SIZE) { ef2_fa1a0(GM_PASS); }
GM_HLE_INT (fn_3_57490, A(0), EF2_SIZE) { ef2_mvt98A0_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_574D0, A(0), EF2_SIZE) { ef2_createModel_a2a0(GM_PASS); }
GM_HLE_VOID(fn_3_575B0, A(0), EF2_SIZE) { ef2_setAnim_a380(GM_PASS); }
GM_HLE_VOID(fn_3_57690, A(0), EF2_SIZE) { ef2_calcModel_a460(GM_PASS); }
GM_HLE_VOID(fn_3_57720, A(0), EF2_SIZE) { ef2_fa4f0(GM_PASS); }
GM_HLE_VOID(fn_3_577C0, A(0), EF2_SIZE) { ef2_fa590(GM_PASS); }
GM_HLE_INT (fn_3_577D0, A(0), EF2_SIZE) { ef2_create(GM_PASS); }
GM_HLE_VOID(fn_3_57A60, A(0), EF2_SIZE) { ef2_createModel_a830(GM_PASS); }
GM_HLE_VOID(fn_3_57C40, A(0), EF2_SIZE) { ef2_faa10(GM_PASS); }
GM_HLE_INT (fn_3_57C60, A(0), EF2_SIZE) { ef2_execute(GM_PASS); }
GM_HLE_INT (fn_3_57CF0, A(0), EF2_SIZE) { ef2_draw(GM_PASS); }
GM_HLE_VOID(fn_3_57E30, A(0), EF2_SIZE) { ef2_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_57E40, A(0), EF2_SIZE) { ef2_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_57E70, A(0), EF2_SIZE) { ef2_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_57EB0, A(0), EF2_SIZE) { ef2_calcModel_ac80(GM_PASS); }
GM_HLE_VOID(fn_3_57FC0, A(0), EF2_SIZE) { ef2_fad90(GM_PASS); }
GM_HLE_VOID(fn_3_580F0, A(0), EF2_SIZE) { ef2_faec0(GM_PASS); }
GM_HLE_VOID(fn_3_581A0, A(0), EF2_SIZE) { ef2_faf70(GM_PASS); }
GM_HLE_VOID(fn_3_58210, A(0), EF2_SIZE) { ef2_removeCc(GM_PASS); }
GM_HLE_VOID(fn_3_58270, A(0), EF2_SIZE) { ef2_fb040(GM_PASS); }
GM_HLE_VOID(fn_3_58320, A(0), EF2_SIZE) { ef2_fb0f0(GM_PASS); }
GM_HLE_VOID(fn_3_583F0, A(0), EF2_SIZE) { ef2_fb1c0(GM_PASS); }
GM_HLE_INT (fn_3_584E0, A(0), EF2_SIZE) { ef2_fb2b0(GM_PASS); }
GM_HLE_VOID(fn_3_58520, A(0), EF2_SIZE) { ef2_fb2f0(GM_PASS); }
GM_HLE_VOID(fn_3_58560, A(0), EF2_SIZE) { ef2_calcEatInScale(GM_PASS); }
GM_HLE_INT (fn_3_58680, A(0), EF2_SIZE) { ef2_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_58710, A(0), EF2_SIZE) { ef2_playSound_b4e0(GM_PASS); }
GM_HLE_VOID(fn_3_58780, A(0), EF2_SIZE) { ef2_effect_b550(GM_PASS); }
GM_HLE_VOID(fn_3_58870, A(0), EF2_SIZE) { ef2_fb640(GM_PASS); }
GM_HLE_INT (fn_3_588B0, A(0), EF2_SIZE) { ef2_fb680(GM_PASS); }
GM_HLE_VOID(fn_3_58940, A(0), EF2_SIZE) { ef2_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_58A80, A(0), EF2_SIZE) { ef2_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_58A90, A(0), EF2_SIZE) { ef2_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_58B40, A(0), EF2_SIZE) { ef2_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_58B80, A(0), EF2_SIZE) { ef2_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_58B90, A(0), EF2_SIZE) { ef2_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_58C20, A(0), EF2_SIZE) { ef2_initializeState_Shake(GM_PASS); }
GM_HLE_VOID(fn_3_58C70, A(0), EF2_SIZE) { ef2_finalizeState_Shake(GM_PASS); }
GM_HLE_VOID(fn_3_58C80, A(0), EF2_SIZE) { ef2_executeState_Shake(GM_PASS); }
GM_HLE_VOID(fn_3_58DC0, A(0), EF2_SIZE) { ef2_initializeState_LargeWait(GM_PASS); }
GM_HLE_VOID(fn_3_58E70, A(0), EF2_SIZE) { ef2_finalizeState_LargeWait(GM_PASS); }
GM_HLE_VOID(fn_3_58E90, A(0), EF2_SIZE) { ef2_executeState_LargeWait(GM_PASS); }
GM_HLE_VOID(fn_3_58F70, A(0), EF2_SIZE) { ef2_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_58FC0, A(0), EF2_SIZE) { ef2_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_58FD0, A(0), EF2_SIZE) { ef2_executeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_590A0, A(0), EF2_SIZE) { ef2_initializeState_Vanish_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_590E0, A(0), EF2_SIZE) { ef2_finalizeState_Vanish_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_590F0, A(0), EF2_SIZE) { ef2_executeState_Vanish_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_59104, A(0), EF2_SIZE) { ef2_noop_fbed4(GM_PASS); }
GM_HLE_VOID(fn_3_59110, A(0), EF2_SIZE) { ef2_initializeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_59130, A(0), EF2_SIZE) { ef2_finalizeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_59140, A(0), EF2_SIZE) { ef2_executeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_59210, A(0), EF2_SIZE) { ef2_initializeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_59230, A(0), EF2_SIZE) { ef2_finalizeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_59240, A(0), EF2_SIZE) { ef2_executeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_59330, A(0), EF2_SIZE) { ef2_initializeState_Move_St(GM_PASS); }
GM_HLE_VOID(fn_3_593F0, A(0), EF2_SIZE) { ef2_finalizeState_Move_St(GM_PASS); }
GM_HLE_VOID(fn_3_59400, A(0), EF2_SIZE) { ef2_executeState_Move_St(GM_PASS); }
GM_HLE_VOID(fn_3_59590, A(0), EF2_SIZE) { ef2_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_596A0, A(0), EF2_SIZE) { ef2_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_596B0, A(0), EF2_SIZE) { ef2_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_597A0, A(0), EF2_SIZE) { ef2_initializeState_Move_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_59840, A(0), EF2_SIZE) { ef2_finalizeState_Move_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_59850, A(0), EF2_SIZE) { ef2_executeState_Move_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_598F0, A(0), EF2_SIZE) { ef2_initializeState_LargeMove(GM_PASS); }
GM_HLE_VOID(fn_3_599E0, A(0), EF2_SIZE) { ef2_finalizeState_LargeMove(GM_PASS); }
GM_HLE_VOID(fn_3_599F0, A(0), EF2_SIZE) { ef2_executeState_LargeMove(GM_PASS); }
GM_HLE_VOID(fn_3_59B70, A(0), EF2_SIZE) { ef2_initializeState_SmallMove(GM_PASS); }
GM_HLE_VOID(fn_3_59C40, A(0), EF2_SIZE) { ef2_finalizeState_SmallMove(GM_PASS); }
GM_HLE_VOID(fn_3_59C50, A(0), EF2_SIZE) { ef2_executeState_SmallMove(GM_PASS); }
GM_HLE_VOID(fn_3_59DF0, A(0), EF2_SIZE) { ef2_initializeState_SmallMove_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_59E00, A(0), EF2_SIZE) { ef2_finalizeState_SmallMove_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_59E10, A(0), EF2_SIZE) { ef2_executeState_SmallMove_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_59F20, A(0), EF2_SIZE) { ef2_mvt98A0_C(GM_PASS); }
GM_HLE_VOID(fn_3_5A0A0, A(0), EF2_SIZE) { ef2_quakeAction(GM_PASS); }
GM_HLE_INT (fn_3_5A0B0, A(0), EF2_SIZE) { ef2_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_5A0C0, A(0), EF2_SIZE) { ef2_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_5A0F0, A(0), EF2_SIZE) { ef2_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_5A260, A(0), EF2_SIZE) { ef2_sinit(GM_PASS); }
GM_HLE_INT (fn_3_5AE00, A(0), EF2_SIZE) { ef2_fdbd0(GM_PASS); }
GM_HLE_INT (fn_3_5B0F0, A(0), EFI_SIZE) { efi_build(GM_PASS); }
GM_HLE_INT (fn_3_5B190, A(0), EFI_SIZE) { efi_create(GM_PASS); }
GM_HLE_INT (fn_3_5B280, A(0), EFI_SIZE) { efi_execute(GM_PASS); }
GM_HLE_INT (fn_3_5B2F0, A(0), EFI_SIZE) { efi_draw(GM_PASS); }
GM_HLE_INT (fn_3_5B320, A(0), EFI_SIZE) { efi_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_5B330, A(0), EFI_SIZE) { efi_fe100(GM_PASS); }
GM_HLE_VOID(fn_3_5B3A0, A(0), EFI_SIZE) { efi_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_5B410, A(0), EFI_SIZE) { efi_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_5B440, A(0), EFI_SIZE) { efi_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_5B480, A(0), EFI_SIZE) { efi_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_5B4B0, A(0), EFI_SIZE) { efi_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_5B530, A(0), EFI_SIZE) { efi_calcModel_e300(GM_PASS); }
GM_HLE_VOID(fn_3_5B610, A(0), EFI_SIZE) { efi_createModel_e3e0(GM_PASS); }
GM_HLE_VOID(fn_3_5B760, A(0), EFI_SIZE) { efi_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_5B770, A(0), EFI_SIZE) { efi_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_5B780, A(0), EFI_SIZE) { efi_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_3_5B790, A(0), EFI_SIZE) { efi_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_5B810, A(0), EFI_SIZE) { efi_sinit(GM_PASS); }
GM_HLE_INT (fn_3_5BAA0, A(0), EF3_SIZE) { ef3_build(GM_PASS); }
GM_HLE_VOID(fn_3_5BBD0, A(0), EF3_SIZE) { ef3_fe9a0(GM_PASS); }
GM_HLE_INT (fn_3_5BBF0, A(0), EF3_SIZE) { ef3_fe9c0(GM_PASS); }
GM_HLE_INT (fn_3_5BC50, A(0), EF3_SIZE) { ef3_stateIfA440_dtor(GM_PASS); }
GM_HLE_INT (fn_3_5BCD0, A(0), EF3_SIZE) { ef3_stateIfA400_dtor(GM_PASS); }
GM_HLE_INT (fn_3_5BD50, A(0), EF3_SIZE) { ef3_create(GM_PASS); }
GM_HLE_INT (fn_3_5BE70, A(0), EF3_SIZE) { ef3_execute(GM_PASS); }
GM_HLE_INT (fn_3_5BEC0, A(0), EF3_SIZE) { ef3_draw(GM_PASS); }
GM_HLE_INT (fn_3_5BFC0, A(0), EF3_SIZE) { ef3_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_5BFD0, A(0), EF3_SIZE) { ef3_createModel_eda0(GM_PASS); }
GM_HLE_VOID(fn_3_5C120, A(0), EF3_SIZE) { ef3_feef0(GM_PASS); }
GM_HLE_VOID(fn_3_5C1D0, A(0), EF3_SIZE) { ef3_setEatTongue(GM_PASS); }
GM_HLE_VOID(fn_3_5C230, A(0), EF3_SIZE) { ef3_setEatMouth(GM_PASS); }
GM_HLE_INT (fn_3_5C240, A(0), EF3_SIZE) { ef3_setEatGlupDown(GM_PASS); }
GM_HLE_VOID(fn_3_5C390, A(0), EF3_SIZE) { ef3_thunk_ff160(GM_PASS); }
GM_HLE_VOID(fn_3_5C3A0, A(0), EF3_SIZE) { ef3_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_5C3B0, A(0), EF3_SIZE) { ef3_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_5C3C0, A(0), EF3_SIZE) { ef3_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_3_5C480, A(0), EF3_SIZE) { ef3_YoshiDamageCheck(GM_PASS); }
GM_HLE_VOID(fn_3_5C490, A(0), EF3_SIZE) { ef3_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_5C4A0, A(0), EF3_SIZE) { ef3_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_5C4B0, A(0), EF3_SIZE) { ef3_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_5C570, A(0), EF3_SIZE) { ef3_ff340(GM_PASS); }
GM_HLE_VOID(fn_3_5C730, A(0), EF3_SIZE) { ef3_thunk_ff500(GM_PASS); }
GM_HLE_VOID(fn_3_5C740, A(0), EF3_SIZE) { ef3_playSound_f510(GM_PASS); }
GM_HLE_VOID(fn_3_5C750, A(0), EF3_SIZE) { ef3_playSound_f520(GM_PASS); }
GM_HLE_INT (fn_3_5C760, A(0), EF3_SIZE) { ef3_ff530(GM_PASS); }
GM_HLE_VOID(fn_3_5C850, A(0), EF3_SIZE) { ef3_ff620(GM_PASS); }
GM_HLE_VOID(fn_3_5C980, A(0), EF3_SIZE) { ef3_ff750(GM_PASS); }
GM_HLE_INT (fn_3_5CA80, A(0), EF3_SIZE) { ef3_ff850(GM_PASS); }
GM_HLE_VOID(fn_3_5CBD0, A(0), EF3_SIZE) { ef3_ff9a0(GM_PASS); }
GM_HLE_VOID(fn_3_5CD60, A(0), EF3_SIZE) { ef3_ffb30(GM_PASS); }
GM_HLE_INT (fn_3_5CEC0, A(0), EF3_SIZE) { ef3_ffc90(GM_PASS); }
GM_HLE_VOID(fn_3_5CFB0, A(0), EF3_SIZE) { ef3_sinit(GM_PASS); }
GM_HLE_INT (fn_3_5D240, A(0), EG_SIZE) { eg_build(GM_PASS); }
GM_HLE_INT (fn_3_5D300, A(0), EG_SIZE) { eg_create(GM_PASS); }
GM_HLE_VOID(fn_3_5D4A0, A(0), EG_SIZE) { eg_createModel_270(GM_PASS); }
GM_HLE_INT (fn_3_5D5E0, A(0), EG_SIZE) { eg_execute(GM_PASS); }
GM_HLE_INT (fn_3_5D630, A(0), EG_SIZE) { eg_draw(GM_PASS); }
GM_HLE_VOID(fn_3_5D660, A(0), EG_SIZE) { eg_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_5D670, A(0), EG_SIZE) { eg_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_5D680, A(0), EG_SIZE) { eg_450(GM_PASS); }
GM_HLE_VOID(fn_3_5D7E0, A(0), EG_SIZE) { eg_5b0(GM_PASS); }
GM_HLE_INT (fn_3_5D860, A(0), EG_SIZE) { eg_630(GM_PASS); }
GM_HLE_VOID(fn_3_5D8E0, A(0), EG_SIZE) { eg_6b0(GM_PASS); }
GM_HLE_INT (fn_3_5D930, A(0), EG_SIZE) { eg_checkDispIn(GM_PASS); }
GM_HLE_INT (fn_3_5DA00, A(0), EG_SIZE) { eg_7d0(GM_PASS); }
GM_HLE_INT (fn_3_5DAD0, A(0), EG_SIZE) { eg_8a0(GM_PASS); }
GM_HLE_VOID(fn_3_5DBB0, A(0), EG_SIZE) { eg_980(GM_PASS); }
GM_HLE_VOID(fn_3_5DC30, A(0), EG_SIZE) { eg_a00(GM_PASS); }
GM_HLE_INT (fn_3_5DCB0, A(0), EG_SIZE) { eg_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_5DE70, A(0), EG_SIZE) { eg_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_5DF70, A(0), EG_SIZE) { eg_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_5E000, A(0), EG_SIZE) { eg_hitCallback_Shell(GM_PASS); }
GM_HLE_VOID(fn_3_5E020, A(0), EG_SIZE) { eg_noop_df0(GM_PASS); }
GM_HLE_INT (fn_3_5E030, A(0), EG_SIZE) { eg_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_5E0B0, A(0), EG_SIZE) { eg_setAnim_e80(GM_PASS); }
GM_HLE_VOID(fn_3_5E140, A(0), EG_SIZE) { eg_setAnim_f10(GM_PASS); }
GM_HLE_VOID(fn_3_5E1D0, A(0), EG_SIZE) { eg_effect_fa0(GM_PASS); }
GM_HLE_VOID(fn_3_5E270, A(0), EG_SIZE) { eg_initializeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_5E2E0, A(0), EG_SIZE) { eg_finalizeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_5E2F0, A(0), EG_SIZE) { eg_executeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_5E4A0, A(0), EG_SIZE) { eg_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_5E5A0, A(0), EG_SIZE) { eg_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_5E5B0, A(0), EG_SIZE) { e6_selftest(GM_PASS); eg_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_5E7B0, A(0), EG_SIZE) { eg_initializeState_MoveEd(GM_PASS); }
GM_HLE_VOID(fn_3_5E7C0, A(0), EG_SIZE) { eg_finalizeState_MoveEd(GM_PASS); }
GM_HLE_VOID(fn_3_5E7D0, A(0), EG_SIZE) { eg_executeState_MoveEd(GM_PASS); }
GM_HLE_VOID(fn_3_5E9A0, A(0), EG_SIZE) { eg_initializeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_5EA00, A(0), EG_SIZE) { eg_finalizeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_5EA10, A(0), EG_SIZE) { eg_executeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_5EBD0, A(0), EG_SIZE) { eg_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_5EC20, A(0), EG_SIZE) { eg_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_5EC30, A(0), EG_SIZE) { eg_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_5ECD0, A(0), EG_SIZE) { eg_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_5ED20, A(0), EG_SIZE) { eg_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_5ED30, A(0), EG_SIZE) { eg_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_5ED90, A(0), EG_SIZE) { eg_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_5EDD0, A(0), EG_SIZE) { eg_returnState_Ice(GM_PASS); }
GM_HLE_INT (fn_3_5EDF0, A(0), EG_SIZE) { eg_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_5EE80, A(0), EG_SIZE) { eg_sinit(GM_PASS); }
GM_HLE_INT (fn_3_5F420, A(0), EG_SIZE) { eg_21f0(GM_PASS); }
GM_HLE_INT (fn_3_5F430, A(0), EG_SIZE) { eg_2200(GM_PASS); }
GM_HLE_INT (fn_3_5F720, A(0), EGN_SIZE) { egn_build(GM_PASS); }
GM_HLE_INT (fn_3_5F810, A(0), EGN_SIZE) { egn_create(GM_PASS); }
GM_HLE_INT (fn_3_5F840, A(0), EGN_SIZE) { egn_execute(GM_PASS); }
GM_HLE_INT (fn_3_5F890, A(0), EGN_SIZE) { egn_draw(GM_PASS); }
GM_HLE_VOID(fn_3_5F9E0, A(0), EGN_SIZE) { egn_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_5F9F0, A(0), EGN_SIZE) { egn_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_5FA70, A(0), EGN_SIZE) { egn_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_5FB40, A(0), EGN_SIZE) { egn_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_5FD00, A(0), EGN_SIZE) { egn_2ad0(GM_PASS); }
GM_HLE_INT (fn_3_5FDA0, A(0), EGN_SIZE) { egn_2b70(GM_PASS); }
GM_HLE_INT (fn_3_5FDF0, A(0), EGN_SIZE) { egn_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_5FF10, A(0), EGN_SIZE) { egn_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_5FFB0, A(0), EGN_SIZE) { egn_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_5FFC0, A(0), EGN_SIZE) { egn_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_600B0, A(0), EGN_SIZE) { egn_initializeState_FoolMove(GM_PASS); }
GM_HLE_VOID(fn_3_60150, A(0), EGN_SIZE) { egn_finalizeState_FoolMove(GM_PASS); }
GM_HLE_VOID(fn_3_60160, A(0), EGN_SIZE) { egn_executeState_FoolMove(GM_PASS); }
GM_HLE_VOID(fn_3_60240, A(0), EGN_SIZE) { egn_initializeState_Air(GM_PASS); }
GM_HLE_VOID(fn_3_60260, A(0), EGN_SIZE) { egn_finalizeState_Air(GM_PASS); }
GM_HLE_VOID(fn_3_60270, A(0), EGN_SIZE) { egn_executeState_Air(GM_PASS); }
GM_HLE_VOID(fn_3_602E0, A(0), EGN_SIZE) { egn_initializeState_Awake(GM_PASS); }
GM_HLE_VOID(fn_3_60340, A(0), EGN_SIZE) { egn_finalizeState_Awake(GM_PASS); }
GM_HLE_VOID(fn_3_60350, A(0), EGN_SIZE) { egn_executeState_Awake(GM_PASS); }
GM_HLE_VOID(fn_3_60430, A(0), EGN_SIZE) { egn_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_60490, A(0), EGN_SIZE) { egn_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_604A0, A(0), EGN_SIZE) { egn_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_60580, A(0), EGN_SIZE) { egn_initializeState_Fall2(GM_PASS); }
GM_HLE_VOID(fn_3_605E0, A(0), EGN_SIZE) { egn_finalizeState_Fall2(GM_PASS); }
GM_HLE_VOID(fn_3_605F0, A(0), EGN_SIZE) { egn_executeState_Fall2(GM_PASS); }
GM_HLE_VOID(fn_3_60710, A(0), EGN_SIZE) { egn_initializeState_Hang(GM_PASS); }
GM_HLE_VOID(fn_3_60750, A(0), EGN_SIZE) { egn_finalizeState_Hang(GM_PASS); }
GM_HLE_VOID(fn_3_60760, A(0), EGN_SIZE) { egn_executeState_Hang(GM_PASS); }
GM_HLE_VOID(fn_3_60788, A(0), EGN_SIZE) { egn_noop_3558(GM_PASS); }
GM_HLE_VOID(fn_3_60790, A(0), EGN_SIZE) { egn_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_60860, A(0), EGN_SIZE) { egn_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_60870, A(0), EGN_SIZE) { egn_executeState_DieFumi(GM_PASS); }
GM_HLE_INT (fn_3_608B0, A(0), EGN_SIZE) { egn_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_60980, A(0), EGN_SIZE) { egn_sinit(GM_PASS); }
GM_HLE_INT (fn_3_61090, A(0), EGN_SIZE) { egn_3e60(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en06)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_en-06.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define E6_SCRATCH          0x80380000u
#define E6_SCRATCH_LEN      0x2000
#define E6_S_PTR            (E6_SCRATCH + 0x1FF0)
#define E6_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E6_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E6_LOWMEM_LEN       0x20000
static const gm_test_t e6_tests[] = {
    GM_TEST(fn_3_52B60, 0, ""), GM_TEST(onDelete__11daEnDosun_cFv, 0, ""), GM_TEST(fn_3_53AA0, 0, "i"), GM_TEST(fn_3_53AD0, 0, ""),
    GM_TEST(fn_3_53BA0, 0, ""), GM_TEST(fn_3_53C40, 0, ""), GM_TEST(fn_3_53CB4, 0, ""), GM_TEST(fn_3_53CE0, 0, ""),
    GM_TEST(fn_3_53D60, 0, "i"), GM_TEST(fn_3_53D70, 0, ""), GM_TEST(fn_3_53F00, 0, ""), GM_TEST(fn_3_53F10, 0, ""),
    GM_TEST(fn_3_53FB0, 0, ""), GM_TEST(DieFall_End__11daEnDosun_cFv, 0, ""), GM_TEST(collisionCat9_RollingObject__11daEnDosun_cFP13ActivePhysicsP13ActivePhysics, 0, ""), GM_TEST(kill__11daEnDosun_cFv, 0, ""),
    GM_TEST(collisionCat7_GroundPound__11daEnDosun_cFP13ActivePhysicsP13ActivePhysics, 0, ""), GM_TEST(collisionCatD_Drill__11daEnDosun_cFP13ActivePhysicsP13ActivePhysics, 0, ""), GM_TEST(fn_3_54BD0, 0, ""), GM_TEST(fn_3_54BE0, 0, ""),
    GM_TEST(fn_3_550F0, 0, ""), GM_TEST(fn_3_55110, 0, ""), GM_TEST(fn_3_55120, 0, ""), GM_TEST(fn_3_554C0, 0, ""),
    GM_TEST(fn_3_55880, 0, ""), GM_TEST(fn_3_55890, 0, ""), GM_TEST(fn_3_558A0, 0, ""), GM_TEST(fn_3_55A40, 0, "ii"),
    GM_TEST(fn_3_55AE0, 0, "ii"), GM_TEST(fn_3_55C10, 0, ""), GM_TEST(fn_3_55C20, 0, ""), GM_TEST(fn_3_55C30, 0, ""),
    GM_TEST(fn_3_55C40, 0, ""), GM_TEST(fn_3_55C50, 0, "i"), GM_TEST(fn_3_55C70, 0, ""), GM_TEST(fn_3_55C80, 0, ""),
    GM_TEST(fn_3_55D30, 0, ""), GM_TEST(fn_3_56300, 0, ""), GM_TEST(fn_3_56810, 0, ""), GM_TEST(fn_3_56820, 0, ""),
    GM_TEST(fn_3_56A10, 0, ""), GM_TEST(fn_3_56CC0, 0, ""), GM_TEST(fn_3_56CD0, 0, ""), GM_TEST(fn_3_56CE0, 0, ""),
    GM_TEST(fn_3_56CF0, 0, ""), GM_TEST(fn_3_56D00, 0, ""), GM_TEST(fn_3_56D10, 0, ""), GM_TEST(fn_3_56D20, 0, ""),
    GM_TEST(fn_3_56D30, 0, ""), GM_TEST(fn_3_57E30, 0, ""), GM_TEST(fn_3_58520, 0, "P"), GM_TEST(fn_3_58B80, 0, ""),
    GM_TEST(fn_3_58C70, 0, ""), GM_TEST(fn_3_58F70, 0, "PP"), GM_TEST(fn_3_58FC0, 0, ""), GM_TEST(fn_3_590E0, 0, ""),
    GM_TEST(fn_3_59104, 0, ""), GM_TEST(fn_3_59130, 0, ""), GM_TEST(fn_3_59210, 0, "i"), GM_TEST(fn_3_59230, 0, ""),
    GM_TEST(fn_3_593F0, 0, ""), GM_TEST(fn_3_596A0, 0, ""), GM_TEST(fn_3_59840, 0, ""), GM_TEST(fn_3_599E0, 0, ""),
    GM_TEST(fn_3_59C40, 0, ""), GM_TEST(fn_3_59E00, 0, ""), GM_TEST(fn_3_5A0A0, 0, ""), GM_TEST(fn_3_5A0B0, 0, ""),
    GM_TEST(fn_3_5AE00, 0, ""), GM_TEST(fn_3_5B320, 0, ""), GM_TEST(fn_3_5B760, 0, ""), GM_TEST(fn_3_5B770, 0, ""),
    GM_TEST(fn_3_5B780, 0, ""), GM_TEST(fn_3_5BBD0, 0, "i"), GM_TEST(fn_3_5BFC0, 0, ""), GM_TEST(fn_3_5C230, 0, ""),
    GM_TEST(fn_3_5C3A0, 0, ""), GM_TEST(fn_3_5C3B0, 0, ""), GM_TEST(fn_3_5C480, 0, ""), GM_TEST(fn_3_5C490, 0, ""),
    GM_TEST(fn_3_5C4A0, 0, ""), GM_TEST(fn_3_5D660, 0, ""), GM_TEST(fn_3_5D670, 0, ""), GM_TEST(fn_3_5E020, 0, ""),
    GM_TEST(fn_3_5E2E0, 0, ""), GM_TEST(fn_3_5E5A0, 0, ""), GM_TEST(fn_3_5E7B0, 0, ""), GM_TEST(fn_3_5EA00, 0, ""),
    GM_TEST(fn_3_5EC20, 0, ""), GM_TEST(fn_3_5ED20, 0, ""), GM_TEST(fn_3_5F420, 0, ""), GM_TEST(fn_3_5F430, 0, ""),
    GM_TEST(fn_3_5F9E0, 0, ""), GM_TEST(fn_3_5FFB0, 0, ""), GM_TEST(fn_3_60150, 0, ""), GM_TEST(fn_3_60240, 0, "i"),
    GM_TEST(fn_3_60260, 0, ""), GM_TEST(fn_3_60340, 0, ""), GM_TEST(fn_3_60490, 0, ""), GM_TEST(fn_3_605E0, 0, ""),
    GM_TEST(fn_3_60750, 0, ""), GM_TEST(fn_3_60788, 0, ""), GM_TEST(fn_3_60860, 0, ""), GM_TEST(fn_3_61090, 0, ""),
};
static void e6_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E6_SCRATCH_LEN; a += 4)
        gm_set_u32(E6_SCRATCH + a, gm_rand() % 2 ? E6_SCRATCH + (gm_rand() % E6_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e6_arg(char k) {
    if (k == 'P') return E6_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void e6_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en06")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E6_SCRATCH, E6_SCRATCH_LEN, E6_LOWMEM, E6_LOWMEM_LEN };
    const gm_selftest_t t = { "en06", e6_tests, (int)(sizeof e6_tests / sizeof *e6_tests), 300, r, 2, e6_randomize, e6_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
