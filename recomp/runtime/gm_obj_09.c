/* gm_obj_09.c - d_basesNP's stage-object units (linked 0x8082ED70-0x8083EAFF), the profiles built
 * at 0x8082ED70-0x8083C030: daLarryFire_c (LARRY_FIRE), daLastactorStage_c (LASTACTOR_STAGE),
 * daLemmyBall_c (LEMMY_BALL), daLemmyFoothold_c (LEMMY_FOOTHOLD), daLemmyFootholdMain_c
 * (LEMMY_FOOTHOLD_MAIN), daLiftBalance_c (AC_LIFT_BALANCE), daLiftDokan_c (LIFT_DOKAN),
 * daLiftDownOn_c (LIFT_DOWN_ON), daLiftDownOnNormal_c (LIFT_DOWN_ON_NORMAL), daLiftFall_c
 * (AC_LIFT_FALL), daLiftHuriko_c (LIFT_HURIKO), daLiftHurikoCenter_c (LIFT_HURIKO_CENTER),
 * daLiftIceSpring_c (AC_LIFT_ICE_SPRING), daLiftLine_c (AC_LINE_LIFT), daLiftObjbgHMove_c
 * (AC_LIFT_OBJBG_HMOVE, AC_LIFT_OBJBG_HMOVE_BIG), daLiftObjbgVMove_c (AC_LIFT_OBJBG_VMOVE),
 * daRemoconBalance_c (AC_LIFT_REMOCON_BALANCE): the game's own code (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_obj-09.md). Functions that were in gm_bs_bases.c (the
 * module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daLastactorStage_c, daLemmyFoothold_c, daLemmyFootholdMain_c, daLiftDownOn_c,
 * daLiftDownOnNormal_c, daLiftHurikoCenter_c, daLiftIceSpring_c); the virtuals by their vtable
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

#define LF_SIZE             1752        /* daLarryFire_c */
#define LS_SIZE             132         /* daLastactorStage_c */
#define LB_SIZE             2208        /* daLemmyBall_c */
#define LE_SIZE             1704        /* daLemmyFoothold_c */
#define LFM_SIZE            1704        /* daLemmyFootholdMain_c */
#define LI_SIZE             1184        /* daLiftBalance_c */
#define LD_SIZE             1384        /* daLiftDokan_c */
#define LDO_SIZE            1264        /* daLiftDownOn_c */
#define LDON_SIZE           1576        /* daLiftDownOnNormal_c */
#define LIF_SIZE            1432        /* daLiftFall_c */
#define LH_SIZE             1360        /* daLiftHuriko_c */
#define LHC_SIZE            1016        /* daLiftHurikoCenter_c */
#define LIS_SIZE            920         /* daLiftIceSpring_c */
#define LL_SIZE             1664        /* daLiftLine_c */
#define LOH_SIZE            39736       /* daLiftObjbgHMove_c */
#define LOV_SIZE            39704       /* daLiftObjbgVMove_c */
#define LRB_SIZE            1640        /* daRemoconBalance_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_PROF_NAME        8           /* u16 fBase_c::mProfName */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define AC_POS_X            172         /* dBaseActor_c: mVec3_c dBaseActor_c::mPos (x, y + 4, z + 8) (NSMBW-Decomp's member order) */
#define AC_POS_Y            176         /* dBaseActor_c: mPos.y (NSMBW-Decomp's member order) */
#define AC_POS_Z            180         /* dBaseActor_c: mPos.z (NSMBW-Decomp's member order) */
#define AC_LAST_POS_X       184         /* dBaseActor_c: mVec3_c mLastPos (NSMBW-Decomp's member order) */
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
#define AC_SPEED_F          268         /* dBaseActor_c: float mSpeedF (NSMBW-Decomp's member order) */
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define DAPYMNG_C_MNUM      0x80429CA0u /* daPyMng_c::mNum */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define DSCSTAGE_C_M_EXEFRAME 0x8042A200u /* dScStage_c::m_exeFrame */
#define DSCSTAGE_C_M_GAMEMODE 0x8042A204u /* dScStage_c::m_gameMode */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define DWARNINGMANAGER_C_M_WARNINGFORBI 0x8042A2E0u /* dWarningManager_c::m_WarningForbid */
#define D_80166A70          0x80166A70u /* (by use) */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_8016A2F0          0x8016A2F0u /* (by use) */
#define D_8016A340          0x8016A340u /* (by use) */
#define D_802F8FF0          0x802F8FF0u /* (by use) */
#define D_803073C0          0x803073C0u /* (by use) */
#define D_80307910          0x80307910u /* (by use) */
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_8035404C          0x8035404Cu /* (by use) */
#define D_8035408C          0x8035408Cu /* (by use) */
#define D_80429CFA          0x80429CFAu /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A224          0x8042A224u /* (by use) */
#define D_8042A226          0x8042A226u /* (by use) */
#define D_8076F390          0x8076F390u /* (by use) */
#define D_8076F3D0          0x8076F3D0u /* (by use) */
#define D_8076F520          0x8076F520u /* (by use) */
#define D_808220A0          0x808220A0u /* (by use) */
#define EFFACTORMNG_P       0x80429EE8u /* dEffActorMng_c::m_instance */
#define ENEMYMNG_P          0x80429F10u /* dEnemyMng_c::m_instance */
#define FN_LB_30DA0         0x80830DA0u /* lb_30da0 (a function pointer) */
#define FN_LB_30E20         0x80830E20u /* lb_30e20 (a function pointer) */
#define FN_LDON_36C20       0x80836C20u /* ldon_36c20 (a function pointer) */
#define FN_LH_380D0         0x808380D0u /* lh_380d0 (a function pointer) */
#define FN_LH_38100         0x80838100u /* lh_38100 (a function pointer) */
#define FN_LOH_3A7B0        0x8083A7B0u /* loh_3a7b0 (a function pointer) */
#define FN_LOH_STATEIF7920_DTOR 0x8083A820u /* loh_stateIf7920_dtor (a function pointer) */
#define F_0                 0x80938678u /* 0f */
#define F_0_00390625        0x809388E0u /* 0.00390625f */
#define F_0_125             0x809388DCu /* 0.125f */
#define F_0_5               0x8093869Cu /* 0.5f */
#define F_0_5_88A0          0x809388A0u /* 0.5f */
#define F_0_6FFC            0x80966FFCu /* 0f */
#define F_0_86B8            0x809386B8u /* 0f */
#define F_0_872C            0x8093872Cu /* 0f */
#define F_0_8794            0x80938794u /* 0f */
#define F_0_89E0            0x809389E0u /* 0f */
#define F_0_8A30            0x80938A30u /* 0f */
#define F_0_8AE0            0x80938AE0u /* 0f */
#define F_1                 0x80938674u /* 1f */
#define F_10                0x809386BCu /* 10f */
#define F_128               0x80938734u /* 128f */
#define F_16                0x809386FCu /* 16f */
#define F_160               0x80938AFCu /* 160f */
#define F_16_87E4           0x809387E4u /* 16f */
#define F_16_8AF8           0x80938AF8u /* 16f */
#define F_18                0x80938B30u /* 18f */
#define F_192               0x809387E8u /* 192f */
#define F_1_2               0x809386D8u /* 1.2f */
#define F_1_2_86C0          0x809386C0u /* 1.2f */
#define F_1_5               0x809388C0u /* 1.5f */
#define F_1_86E0            0x809386E0u /* 1f */
#define F_1_8710            0x80938710u /* 1f */
#define F_1_88D8            0x809388D8u /* 1f */
#define F_1_89B8            0x809389B8u /* 1f */
#define F_1_89F4            0x809389F4u /* 1f */
#define F_1_8ADC            0x80938ADCu /* 1f */
#define F_1e06              0x80938694u /* 1e+06f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_256_8A04          0x80938A04u /* 256f */
#define F_3                 0x809386DCu /* 3f */
#define F_3_88C4            0x809388C4u /* 3f */
#define F_4                 0x809386E4u /* 4f */
#define F_4096              0x80938810u /* 4096f */
#define F_5500              0x809386D4u /* 5500f */
#define F_5500_8B18         0x80938B18u /* 5500f */
#define F_64                0x80938B2Cu /* 64f */
#define F_6500              0x80938698u /* 6500f */
#define F_8                 0x8042B7A8u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_80_8A00           0x80938A00u /* 80f */
#define F_8_88A4            0x809388A4u /* 8f */
#define F_M0_185            0x80938730u /* -0.185f */
#define F_M60               0x80938790u /* -60f */
#define F_M92               0x80938AECu /* -92f */
#define GAMEKEY_P           0x80429F50u /* dGameKey_c::m_instance */
#define LB_BSS_A364         0x8099A364u /* (daLemmyBall_c's bss, by use) */
#define LB_BSS_AB20         0x8099AB20u /* (daLemmyBall_c's bss, by use) */
#define LB_DATA_1528        0x80951528u /* (daLemmyBall_c's data, by use) */
#define LB_DATA_2F10        0x80962F10u /* (daLemmyBall_c's data, by use) */
#define LB_DATA_57C0        0x809657C0u /* (daLemmyBall_c's data, by use) */
#define LB_DATA_57F8        0x809657F8u /* (daLemmyBall_c's data, by use) */
#define LB_DATA_5868        0x80965868u /* (daLemmyBall_c's data, by use) */
#define LB_DATA_587C        0x8096587Cu /* (daLemmyBall_c's data, by use) */
#define LB_DATA_5C00        0x80965C00u /* (daLemmyBall_c's data, by use) */
#define LB_DATA_5FD8        0x80965FD8u /* (daLemmyBall_c's data, by use) */
#define LB_DATA_600C        0x8096600Cu /* (daLemmyBall_c's data, by use) */
#define LB_PROFILE          0x80965748u /* the profile LEMMY_BALL (its build first) and the unit's data after it */
#define LB_RO_86B8          0x809386B8u /* (daLemmyBall_c's rodata, by use) */
#define LB_RO_86C0          0x809386C0u /* (daLemmyBall_c's rodata, by use) */
#define LB_SID_CHASE        0x8099AB6Cu /* daLemmyBall_c StateID_Chase (sFStateID_c, its static init) */
#define LB_SID_REVIVAL      0x8099ACACu /* daLemmyBall_c StateID_Revival (sFStateID_c, its static init) */
#define LB_SID_WAIT         0x8099AB2Cu /* daLemmyBall_c StateID_Wait (sFStateID_c, its static init) */
#define LB_VTABLE           0x80965890u /* daLemmyBall_c's vtable */
#define LDON_RO_8860        0x80938860u /* (daLiftDownOnNormal_c's rodata, by use) */
#define LDON_VTABLE         0x80966EC8u /* daLiftDownOnNormal_c's vtable */
#define LDO_DATA_6D5C       0x80966D5Cu /* (daLiftDownOn_c's data, by use) */
#define LDO_DATA_6D7C       0x80966D7Cu /* (daLiftDownOn_c's data, by use) */
#define LDO_RO_8818         0x80938818u /* (daLiftDownOn_c's rodata, by use) */
#define LDO_VTABLE          0x80966D90u /* daLiftDownOn_c's vtable */
#define LD_BSS_B060         0x8099B060u /* (daLiftDokan_c's bss, by use) */
#define LD_DATA_6CD4        0x80966CD4u /* (daLiftDokan_c's data, by use) */
#define LD_PROFILE          0x809669F8u /* the profile LIFT_DOKAN (its build first) and the unit's data after it */
#define LD_RO_87E0          0x809387E0u /* (daLiftDokan_c's rodata, by use) */
#define LD_SID_MOVENORMAL   0x8099B0B0u /* daLiftDokan_c StateID_MoveNormal (sFStateID_c, its static init) */
#define LD_SID_STILL        0x8099B070u /* daLiftDokan_c StateID_Still (sFStateID_c, its static init) */
#define LD_STATE_FCT_VT     0x80966B98u /* sFStateFct_c<daLiftDokan_c>'s vtable */
#define LD_STATE_MGR_VT_6B38 0x80966B38u /* dStateMgr_c<daLiftDokan_c>'s vtable */
#define LD_STATE_MGR_VT_6B68 0x80966B68u /* dStateMgr_c<daLiftDokan_c>'s vtable */
#define LD_STATE_VT         0x80966BB0u /* sFState_c<daLiftDokan_c>'s vtable */
#define LD_VTABLE           0x80966A58u /* daLiftDokan_c's vtable */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define LE_PROFILE          0x80966040u /* the profile LEMMY_FOOTHOLD (its build first) and the unit's data after it */
#define LE_VTABLE           0x809660A0u /* daLemmyFoothold_c's vtable */
#define LFM_BSS_AE60        0x8099AE60u /* (daLemmyFootholdMain_c's bss, by use) */
#define LFM_DATA_6058       0x80966058u /* (daLemmyFootholdMain_c's data, by use) */
#define LFM_DATA_6748       0x80966748u /* (daLemmyFootholdMain_c's data, by use) */
#define LFM_DATA_677C       0x8096677Cu /* (daLemmyFootholdMain_c's data, by use) */
#define LFM_RO_8710         0x80938710u /* (daLemmyFootholdMain_c's rodata, by use) */
#define LFM_SID_DEMOWAIT_AE70 0x8099AE70u /* daLemmyFootholdMain_c StateID_DemoWait (sFStateID_c, its static init) */
#define LFM_SID_DEMOWAIT_AEEC 0x8099AEECu /* daLemmyFootholdMain_c StateID_DemoWait (sFStateID_c, its static init) */
#define LFM_VTABLE          0x80966350u /* daLemmyFootholdMain_c's vtable */
#define LF_BSS_AA20         0x8099AA20u /* (daLarryFire_c's bss, by use) */
#define LF_DATA_51C8        0x809651C8u /* (daLarryFire_c's data, by use) */
#define LF_DATA_51DC        0x809651DCu /* (daLarryFire_c's data, by use) */
#define LF_DATA_51F0        0x809651F0u /* (daLarryFire_c's data, by use) */
#define LF_DATA_5200        0x80965200u /* (daLarryFire_c's data, by use) */
#define LF_DATA_5280        0x80965280u /* (daLarryFire_c's data, by use) */
#define LF_DATA_52F8        0x809652F8u /* (daLarryFire_c's data, by use) */
#define LF_DATA_5384        0x80965384u /* (daLarryFire_c's data, by use) */
#define LF_DATA_5404        0x80965404u /* (daLarryFire_c's data, by use) */
#define LF_DATA_5688        0x80965688u /* (daLarryFire_c's data, by use) */
#define LF_PROFILE          0x80965120u /* the profile LARRY_FIRE (its build first) and the unit's data after it */
#define LF_RO_8628          0x80938628u /* (daLarryFire_c's rodata, by use) */
#define LF_SID_MOVE         0x8099AA6Cu /* daLarryFire_c StateID_Move (sFStateID_c, its static init) */
#define LF_SID_WAIT         0x8099AA2Cu /* daLarryFire_c StateID_Wait (sFStateID_c, its static init) */
#define LF_VTABLE           0x80965418u /* daLarryFire_c's vtable */
#define LHC_PROFILE         0x80967440u /* the profile LIFT_HURIKO_CENTER (its build first) and the unit's data after it */
#define LHC_RO_8960         0x80938960u /* (daLiftHurikoCenter_c's rodata, by use) */
#define LHC_VTABLE          0x80967484u /* daLiftHurikoCenter_c's vtable */
#define LH_BSS_B1A8         0x8099B1A8u /* (daLiftHuriko_c's bss, by use) */
#define LH_DATA_727C        0x8096727Cu /* (daLiftHuriko_c's data, by use) */
#define LH_DATA_7294        0x80967294u /* (daLiftHuriko_c's data, by use) */
#define LH_DATA_7408        0x80967408u /* (daLiftHuriko_c's data, by use) */
#define LH_PROFILE          0x809671F0u /* the profile LIFT_HURIKO (its build first) and the unit's data after it */
#define LH_RO_88C8          0x809388C8u /* (daLiftHuriko_c's rodata, by use) */
#define LH_RO_88E8          0x809388E8u /* (daLiftHuriko_c's rodata, by use) */
#define LH_SID_MOVE         0x8099B1F8u /* daLiftHuriko_c StateID_Move (sFStateID_c, its static init) */
#define LH_SID_SEARCH       0x8099B1B8u /* daLiftHuriko_c StateID_Search (sFStateID_c, its static init) */
#define LH_VTABLE           0x809672A0u /* daLiftHuriko_c's vtable */
#define LIF_BSS_B0E0        0x8099B0E0u /* (daLiftFall_c's bss, by use) */
#define LIF_DATA_6FFC       0x80966FFCu /* (daLiftFall_c's data, by use) */
#define LIF_DATA_71B8       0x809671B8u /* (daLiftFall_c's data, by use) */
#define LIF_PROFILE         0x80966FF0u /* the profile AC_LIFT_FALL (its build first) and the unit's data after it */
#define LIF_RO_8890         0x80938890u /* (daLiftFall_c's rodata, by use) */
#define LIF_SID_FALL        0x8099B130u /* daLiftFall_c StateID_Fall (sFStateID_c, its static init) */
#define LIF_SID_GURAGURA    0x8099B170u /* daLiftFall_c StateID_Guragura (sFStateID_c, its static init) */
#define LIF_SID_WAIT        0x8099B0F0u /* daLiftFall_c StateID_Wait (sFStateID_c, its static init) */
#define LIF_VTABLE          0x80967010u /* daLiftFall_c's vtable */
#define LIS_VTABLE          0x80967564u /* daLiftIceSpring_c's vtable */
#define LI_BSS_AFA0         0x8099AFA0u /* (daLiftBalance_c's bss, by use) */
#define LI_DATA_67F4        0x809667F4u /* (daLiftBalance_c's data, by use) */
#define LI_DATA_69C4        0x809669C4u /* (daLiftBalance_c's data, by use) */
#define LI_PROFILE          0x809667E8u /* the profile AC_LIFT_BALANCE (its build first) and the unit's data after it */
#define LI_RO_8740          0x80938740u /* (daLiftBalance_c's rodata, by use) */
#define LI_SID_END          0x8099B030u /* daLiftBalance_c StateID_End (sFStateID_c, its static init) */
#define LI_SID_MOVE         0x8099AFF0u /* daLiftBalance_c StateID_Move (sFStateID_c, its static init) */
#define LI_SID_WAIT         0x8099AFB0u /* daLiftBalance_c StateID_Wait (sFStateID_c, its static init) */
#define LI_VTABLE           0x80966818u /* daLiftBalance_c's vtable */
#define LL_BSS_B228         0x8099B228u /* (daLiftLine_c's bss, by use) */
#define LL_DATA_77EC        0x809677ECu /* (daLiftLine_c's data, by use) */
#define LL_PROFILE          0x80967638u /* the profile AC_LINE_LIFT (its build first) and the unit's data after it */
#define LL_RO_8970          0x80938970u /* (daLiftLine_c's rodata, by use) */
#define LL_SID_MOVE         0x8099B2B8u /* daLiftLine_c StateID_Move (sFStateID_c, its static init) */
#define LL_SID_NODISP       0x8099B238u /* daLiftLine_c StateID_NoDisp (sFStateID_c, its static init) */
#define LL_SID_WAIT         0x8099B278u /* daLiftLine_c StateID_Wait (sFStateID_c, its static init) */
#define LL_VTABLE           0x80967644u /* daLiftLine_c's vtable */
#define LOH_BSS_B2E8        0x8099B2E8u /* (daLiftObjbgHMove_c's bss, by use) */
#define LOH_DATA_7920       0x80967920u /* (daLiftObjbgHMove_c's data, by use) */
#define LOH_DATA_7A10       0x80967A10u /* (daLiftObjbgHMove_c's data, by use) */
#define LOH_PROFILE         0x80967820u /* the profile AC_LIFT_OBJBG_HMOVE (its build first) and the unit's data after it */
#define LOH_RO_89C8         0x809389C8u /* (daLiftObjbgHMove_c's rodata, by use) */
#define LOH_SID_MOVE        0x8099B338u /* daLiftObjbgHMove_c StateID_Move (sFStateID_c, its static init) */
#define LOH_SID_NODISP      0x8099B2F8u /* daLiftObjbgHMove_c StateID_NoDisp (sFStateID_c, its static init) */
#define LOH_VTABLE          0x80967838u /* daLiftObjbgHMove_c's vtable */
#define LOV_BSS_B368        0x8099B368u /* (daLiftObjbgVMove_c's bss, by use) */
#define LOV_DATA_7C28       0x80967C28u /* (daLiftObjbgVMove_c's data, by use) */
#define LOV_PROFILE         0x80967A48u /* the profile AC_LIFT_OBJBG_VMOVE (its build first) and the unit's data after it */
#define LOV_RO_8A08         0x80938A08u /* (daLiftObjbgVMove_c's rodata, by use) */
#define LOV_SID_MOVE        0x8099B3B8u /* daLiftObjbgVMove_c StateID_Move (sFStateID_c, its static init) */
#define LOV_SID_NODISP      0x8099B378u /* daLiftObjbgVMove_c StateID_NoDisp (sFStateID_c, its static init) */
#define LOV_VTABLE          0x80967A54u /* daLiftObjbgVMove_c's vtable */
#define LRB_BSS_B3E8        0x8099B3E8u /* (daRemoconBalance_c's bss, by use) */
#define LRB_DATA_1528       0x80951528u /* (daRemoconBalance_c's data, by use) */
#define LRB_DATA_7C84       0x80967C84u /* (daRemoconBalance_c's data, by use) */
#define LRB_DATA_7C8C       0x80967C8Cu /* (daRemoconBalance_c's data, by use) */
#define LRB_DATA_7F1C       0x80967F1Cu /* (daRemoconBalance_c's data, by use) */
#define LRB_MEMBER_VT_7DE0  0x80967DE0u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define LRB_MEMBER_VT_7DF8  0x80967DF8u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define LRB_PROFILE         0x80967C60u /* the profile AC_LIFT_REMOCON_BALANCE (its build first) and the unit's data after it */
#define LRB_RO_8A60         0x80938A60u /* (daRemoconBalance_c's rodata, by use) */
#define LRB_RO_8A98         0x80938A98u /* (daRemoconBalance_c's rodata, by use) */
#define LRB_SID_MOVE        0x8099B478u /* daRemoconBalance_c StateID_Move (sFStateID_c, its static init) */
#define LRB_SID_WAIT        0x8099B438u /* daRemoconBalance_c StateID_Wait (sFStateID_c, its static init) */
#define LRB_VTABLE          0x80967CF8u /* daRemoconBalance_c's vtable */
#define LS_VTABLE           0x809656F8u /* daLastactorStage_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */

/* 0x8082ED70: the profile's build (LARRY_FIRE): new daLarryFire_c, its constructor inlined (the vtable 0x80965418) */
static void lf_build(GM_CTX) {
    I2_FN(0x8082ED70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 1752;
    BL(0x8082ED8Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8082ED9Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = LF_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x8082EDB0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x8082EDC0u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1072, R(30));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(29) + 1088;
        gm_set_u32(R(29) + 1080, R(30));
        gm_set_u32(R(29) + 1084, R(30));
        BL(0x8082EDE0u, hle___ct__12mAllocator_cFv);
        NV_R(27, R(29) + 1160);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(27);
        gm_set_u32(R(29) + 1116, R(30));
        gm_set_u32(R(29) + 1120, R(30));
        BL(0x8082EE00u, hle___ct__Q23EGG6EffectFv);
        NV_R(28, R(29) + 1456);
        NV_R(31, LEVEL_EFFECT_VT);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x8082EE30u, hle___ct__Q23EGG6EffectFv);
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

/* 0x8082EE70: not read further (by use): no calls */
static void lf_2ee70(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8082EE80: not read further (by use): no calls */
static void lf_2ee80(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8082EE90: not read further (by use): no calls */
static void lf_2ee90(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8082EEA0: not read further (by use): no calls */
static void lf_2eea0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8082EEB0: daLarryFire_c::create (vtable 0x80965418 + 0x8) */
static void lf_create(GM_CTX) {
    I2_FN(0x8082EEB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LF_RO_8628);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 280);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082EEE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(30) + 1156, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 304);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082EEF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 76);
    R(4) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    R(3) = R(30) + 492;
    R(5) = R(31) + 48;
    R(6) = R(31) + 36;
    STFS(R(30) + AC_SCALE_Y, 0);
    R(7) = R(31) + 60;
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x8082EF20u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 0;
    BL(0x8082EF30u, hle_ActivePhysics_InitWithStruct);
    LFS(2, R(31) + 80);
    R(3) = R(30);
    LFS(1, R(31) + 84);
    LFS(0, R(31) + 88);
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 1);
    STFS(R(30) + 808, 0);
    STFS(R(30) + 812, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 272);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082EF68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    BL(0x8082EF6Cu, hle_getPlayer__9daPyMng_cFi);
    R(4) = R(3);
    R(3) = sp + 8;
    BL(0x8082EF78u, hle_Actor_GetVec3WithValuesAdded);
    LFS(0, sp + 8);
    STFS(R(30) + 1128, 0);
    R(3) = R(30) + 916;
    R(0) = gm_u32(R(30) + AC_PROPERTIES);
    R(4) = LF_SID_WAIT;
    LFS(0, sp + 12);
    STFS(R(30) + 1132, 0);
    R(0) = R(0) | 0x80u;
    LFS(0, sp + 16);
    STFS(R(30) + 1136, 0);
    gm_set_u32(R(30) + AC_PROPERTIES, R(0));
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082EFB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8082EFE0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064BE0, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1072, + 1156 (by use) */
static void lf_createModel_efe0(GM_CTX) {
    I2_FN(0x8082EFE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, LF_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8082F020u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 124;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 152;
    R(3) = R(3) + 4;
    BL(0x8082F038u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(29) + 1156);
    R(4) = R(30) + 84;
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8082F054u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x8082F078u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x8082F080u, hle_fn_80064BE0);
    R(0) = gm_u32(R(29) + 1156);
    R(4) = R(30) + 104;
    R(3) = R(29) + 1004;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8082F098u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1072, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x8082F0C0u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1072);
    R(3) = R(29) + 1076;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1008;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x8082F0E0u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(29) + 1076;
    R(4) = 0;
    R(5) = 0;
    BL(0x8082F0F0u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1008;
    LFS(1, F_1);
    R(4) = R(29) + 1076;
    BL(0x8082F104u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 976;
    BL(0x8082F10Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8082F130: daLarryFire_c::execute (vtable 0x80965418 + 0x20) */
static void lf_execute(GM_CTX) {
    I2_FN(0x8082F130u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8082F158u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 308);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082F16Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x8082F178u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8082F190: daLarryFire_c::preDraw (vtable 0x80965418 + 0x30) */
static void lf_preDraw(GM_CTX) {
    I2_FN(0x8082F190u);
    NV_R(31, R(3));
    BL(0x8082F1A8u, hle_AlwaysDrawFlag);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082F1CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LF_SID_WAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082F1E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8082F210: daLarryFire_c::draw (vtable 0x80965418 + 0x2C) */
static void lf_draw(GM_CTX) {
    I2_FN(0x8082F210u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082F22Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8082F240: daLarryFire_c::deleteReady (vtable 0x80965418 + 0x38) */
static void lf_deleteReady(GM_CTX) {
    return;
}

/* 0x8082F250: daLarryFire_c::doDelete (vtable 0x80965418 + 0x14) */
static void lf_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8082F260: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 96, + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void lf_calcModel_f260(GM_CTX) {
    I2_FN(0x8082F260u);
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
    BL(0x8082F2B4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8082F2C8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8082F2DCu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8082F2F0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8082F304u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x8082F310u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8082F31Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x8082F328u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 312);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082F33Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8082F350: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 1156 */
static void lf_2f350(GM_CTX) {
    I2_FN(0x8082F350u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x8082F36Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = LF_DATA_51C8;
    R(3) = sp + 8;
    R(0) = gm_u32(R(31) + 1156);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8082F38Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1008;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 16;
    BL(0x8082F3ACu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 16;
    R(4) = R(31) + 1140;
    BL(0x8082F3B8u, hle_fn_8016F130);
}

/* 0x8082F3D0: not read further (by use): calls fn_801611C0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 96, + 172, + 176, + 260, + 268, + 840, + 1128, + 1132 */
static void lf_2f3d0(GM_CTX) {
    I2_FN(0x8082F3D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LF_RO_8628);
    NV_R(29, R(3));
    LFS(4, R(3) + 1132);
    LFS(5, R(3) + 1128);
    LFS(1, R(3) + AC_POS_X);
    LFS(3, R(3) + 1136);
    LFS(0, R(3) + AC_POS_Y);
    FS(2, F(5) - F(1));
    STFS(sp + 12, 5);
    FS(1, F(4) - F(0));
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    BL(0x8082F428u, hle_fn_801611C0);
    R(0) = gm_u8(R(29) + 840);
    NV_R(30, (int16_t)R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_1 = 1;
    }
    int skip_2 = 0;
    if (!skip_1) {
        R(0) = R(30) - 12289;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x4FFFu) <= 0) {
            NV_R(30, 12288);
            skip_2 = 1;
        }
        if (!skip_2) {
            R(0) = R(30) & 0xFFFFu;
            if (CMPU(R(0), 0x8000u) <= 0) {
                skip_2 = 1;
            }
            if (!skip_2) {
                if (CMPU(R(0), 0xD000u) >= 0) {
                    skip_2 = 1;
                }
                if (!skip_2) {
                    NV_R(30, -12288);
                    skip_2 = 1;
                }
            }
        }
    }
    if (!skip_2) {
        R(0) = R(30) & 0xFFFFu;
        if (CMPU(R(0), 0x4FFFu) <= 0) {
            NV_R(30, 20480);
            skip_2 = 1;
        }
        if (!skip_2) {
            if (CMPU(R(0), 0xB000u) > 0) {
                NV_R(30, -20480);
            }
        }
    }
    LFS(0, R(31) + 80);
    LFS(31, R(29) + AC_SPEED_F);
    cr_fcmp(ctx, 0, F(0), F(31));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 276);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082F4B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + 96;
        LFS(31, R(3) + R(0));
    }
    R(3) = R(30) + 0x10000u;
    R(4) = sp + 10;
    R(0) = R(3) - 16384;
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    st16(base, sp + 10, R(30));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 104);
    FS(1, F(0) * F(1));
    BL(0x8082F4E0u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(0, F(31) * F(1));
    R(3) = sp + 8;
    STFS(R(29) + AC_SPEED_X, 0);
    st16(base, sp + 8, R(30));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 104);
    FS(1, F(0) * F(1));
    BL(0x8082F500u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(1, F(31) * F(1));
    LFS(0, R(31) + 80);
    STFS(R(29) + AC_SPEED_Z, 0);
    STFS(R(29) + AC_SPEED_Y, 1);
}

/* 0x8082F540: not read further (by use): calls getPlayer__9daPyMng_cFi, testFlag__10daPlBase_cFi, GetObjectParent */
static void lf_2f540(GM_CTX) {
    I2_FN(0x8082F540u);
    R(4) = 0x80940000u;
    LFS(31, F_1e06);
    NV_R(31, -1);
    NV_R(30, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(30);
        BL(0x8082F580u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 4;
            BL(0x8082F594u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(28);
                BL(0x8082F5A4u, hle_GetObjectParent);
                LFS(3, R(29) + 172);
                LFS(2, R(3) + 172);
                LFS(1, R(29) + 176);
                LFS(0, R(3) + 176);
                FS(2, F(3) - F(2));
                FS(0, F(1) - F(0));
                FS(1, F(2) * F(2));
                FS(0, F(0) * F(0));
                FS(0, F(1) + F(0));
                cr_fcmp(ctx, 0, F(31), F(0));
                if (CR_BIT(ctx, 1)) {
                    FU(31) = FU(0);
                    NV_R(31, R(30));
                }
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(31), -1) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x8082F5FCu, hle_getPlayer__9daPyMng_cFi);
    }
}

/* 0x8082F630: not read further (by use): calls lf_2f7d0; fields + 4, + 161 */
static void lf_2f630(GM_CTX) {
    I2_FN(0x8082F630u);
    R(6) = gm_u32(R(4) + 4);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(5) = gm_u8(R(6) + 908);
    R(0) = R(5) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(0) = gm_u8(R(3) + 161);
        R(4) = R(31);
        R(5) = 0;
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(3) + 161, (uint8_t)R(0));
        R(3) = R(6);
        R(12) = gm_u32(R(6) + 96);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082F684u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 336);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082F698u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 300);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082F6ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPU(R(5), 0x3u) != 0) {
        R(0) = gm_u8(R(4) + 45);
        if (CMPU(R(0), 0x2u) == 0) {
            R(0) = gm_u8(R(3) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(3) + 161, (uint8_t)R(0));
            R(3) = R(31);
            BL(0x8082F6D8u, hle_fn_2_C2020);
        }
    }
}

/* 0x8082F6F0: not read further (by use): calls GetObjectParent */
static void lf_2f6f0(GM_CTX) {
    I2_FN(0x8082F6F0u);
    BL(0x8082F700u, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u32(R(3) + 1920, R(0));
        }
    }
}

/* 0x8082F730: probably an effect created; calls checkWater__5dBc_cFffUcPf, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 911 (by use) */
static void lf_effect_f730(GM_CTX) {
    I2_FN(0x8082F730u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_0);
    R(4) = sp + 8;
    NV_R(31, R(3));
    STFS(sp + 8, 0);
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    R(3) = gm_u8(R(3) + 911);
    BL(0x8082F764u, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 3) == 0) {
        LFS(2, R(31) + AC_POS_X);
        R(4) = 0x80940000u;
        LFS(0, F_6500);
        LFS(1, sp + 8);
        R(3) = LF_DATA_51DC;
        STFS(sp + 12, 2);
        R(5) = sp + 12;
        R(4) = 0;
        R(6) = 0;
        STFS(sp + 16, 1);
        R(7) = 0;
        STFS(sp + 20, 0);
        BL(0x8082F7A4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8082F7D0: probably a sound at a position (startSound / holdSound); calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, Delete__7fBase_cFv (by use) */
static void lf_playSound_f7d0(GM_CTX) {
    I2_FN(0x8082F7D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(6) = 0;
    NV_R(30, R(3));
    R(3) = LF_DATA_51F0;
    R(5) = R(30) + AC_POS_X;
    R(7) = R(30) + AC_SCALE_X;
    BL(0x8082F804u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = R(30) + AC_POS_X;
    R(3) = LF_DATA_5200;
    R(7) = R(30) + AC_SCALE_X;
    R(4) = 0;
    R(6) = 0;
    BL(0x8082F820u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x8082F834u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1311;
    R(6) = 0;
    BL(0x8082F848u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(30);
    BL(0x8082F850u, hle_Delete__7fBase_cFv);
}

/* 0x8082F870: not read further (by use): calls checkFoot__5dBc_cFv, checkHead__5dBc_cFUl, checkWall__5dBc_cFPf; fields + 96, + 628 */
static void lf_2f870(GM_CTX) {
    I2_FN(0x8082F870u);
    NV_R(31, R(3));
    R(3) = R(3) + 492;
    BL(0x8082F88Cu, checkFoot__5dBc_cFv_8006DB30);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) & 0x200000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(4) = 0;
            R(12) = gm_u32(R(12) + 344);
            ctx->ctr = R(12);
            { ctx->lr = 0x8082F8B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x8082F8CCu, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) & 0x200000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 344);
            ctx->ctr = R(12);
            { ctx->lr = 0x8082F8F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x8082F90Cu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) & 0x200000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(4) = 2;
            R(12) = gm_u32(R(12) + 344);
            ctx->ctr = R(12);
            { ctx->lr = 0x8082F938u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8082F960: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180, + 232, + 1156 (by use) */
static void lf_effect_f960(GM_CTX) {
    I2_FN(0x8082F960u);
    gptr sp = gm_frame_sp;
    if (CMPU(R(4), 0x2u) > 0) {
        return;
    }
    LFS(0, R(3) + 180);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    LFS(1, R(3) + 176);
    R(0) = 0;
    LFS(2, R(3) + 172);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    st16(base, sp + 8, R(0));
    st16(base, sp + 10, R(0));
    st16(base, sp + 12, R(0));
    int skip_3 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_3 = 1;
    }
    int skip_4 = 0;
    if (!skip_3) {
        R(4) = 0x80940000u;
        LFS(1, R(3) + 232);
        LFS(0, F_0);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 16384;
            st16(base, sp + 12, R(0));
            skip_4 = 1;
        }
        if (!skip_4) {
            R(0) = -16384;
            st16(base, sp + 12, R(0));
            skip_4 = 1;
        }
    }
    if (!skip_4) {
        if (CMPS(R(4), 1) == 0) {
            R(0) = -32768;
            st16(base, sp + 12, R(0));
            skip_4 = 1;
        }
        if (!skip_4) {
            if (CMPS(R(4), 0) == 0) {
                st16(base, sp + 12, R(0));
            }
        }
    }
    R(0) = gm_u32(R(3) + 1156);
    R(3) = LF_DATA_5280;
    R(5) = sp + 16;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = sp + 8;
    R(3) = gm_u32(R(3) + R(0));
    R(4) = 0;
    R(7) = 0;
    BL(0x8082FA1Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8082FA30: not read further (by use): no calls; fields + 1156, + 1456 */
static void lf_2fa30(GM_CTX) {
    R(12) = gm_u32(R(3) + 1456);
    R(0) = gm_u32(R(3) + 1156);
    R(4) = LF_DATA_52F8;
    R(12) = gm_u32(R(12) + 160);
    R(6) = R(3) + 1140;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(8) = R(3) + AC_SCALE_X;
    R(4) = gm_u32(R(4) + R(0));
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1456;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082FA70: not read further (by use): no calls; fields + 1156, + 1160 */
static void lf_2fa70(GM_CTX) {
    R(12) = gm_u32(R(3) + 1160);
    R(0) = gm_u32(R(3) + 1156);
    R(4) = LF_DATA_5384;
    R(12) = gm_u32(R(12) + 160);
    R(6) = R(3) + AC_POS_X;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = 0;
    R(4) = gm_u32(R(4) + R(0));
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1160;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082FAB0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 1156 (by use) */
static void lf_effect_fab0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1156);
    R(5) = LF_DATA_5404;
    R(6) = R(3);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = 0;
    R(3) = gm_u32(R(5) + R(0));
    R(5) = R(6) + 172;
    R(6) = 0;
    R(7) = 0;
    hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ctx, base); return;
}

/* 0x8082FAE0: not read further (by use): no calls */
static void lf_2fae0(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x8082FB00: (empty; no StateID or vtable here refers to it) (by use) */
static void lf_noop_2fb00(GM_CTX) {
    return;
}

/* 0x8082FB10: not read further (by use): calls GetObjectParent, Delete__7fBase_cFv; fields + 96, + 916, + 1120 */
static void lf_2fb10(GM_CTX) {
    I2_FN(0x8082FB10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 320);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082FB34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8082FB3Cu, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 1120);
            if (CMPS(R(0), 0) != 0) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = LF_SID_MOVE;
                ctx->ctr = R(12);
                { ctx->lr = 0x8082FB84u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 308);
                ctx->ctr = R(12);
                { ctx->lr = 0x8082FB98u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                { ctx->lr = 0x8082FBACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
    }
    R(3) = R(31);
    BL(0x8082FB58u, hle_Delete__7fBase_cFv);
}

/* 0x8082FBC0: probably a sound at a position (startSound / holdSound); calls ActivePhysics_AddToList, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 96 (by use) */
static void lf_playSound_fbc0(GM_CTX) {
    I2_FN(0x8082FBC0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 328);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082FBE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 328;
    BL(0x8082FBF0u, hle_ActivePhysics_AddToList);
    R(0) = 16;
    gm_set_u32(R(30) + 1152, R(0));
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x8082FC0Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1309;
    R(6) = 0;
    BL(0x8082FC20u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x8082FC40: (empty; no StateID or vtable here refers to it) (by use) */
static void lf_noop_2fc40(GM_CTX) {
    return;
}

/* 0x8082FC50: not read further (by use): calls UpdateObjectPosBasedOnSpeedValues_real, Delete__7fBase_cFv; fields + 96, + 1076, + 1152 */
static void lf_2fc50(GM_CTX) {
    I2_FN(0x8082FC50u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1076);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1076;
    { ctx->lr = 0x8082FC78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8082FC80u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = gm_u32(R(31) + 1152);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 1152, R(0));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 320);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082FCA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 316);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082FCBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 340);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082FCD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 356);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082FCECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x8082FCF4u, hle_Delete__7fBase_cFv);
    }
}

/* 0x8082FD10: probably a sound at a position (startSound / holdSound); calls ActivePhysics_AddToList, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 96 (by use) */
static void lf_playSound_fd10(GM_CTX) {
    I2_FN(0x8082FD10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 328);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082FD34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 328;
    BL(0x8082FD3Cu, hle_ActivePhysics_AddToList);
    R(3) = 0x80940000u;
    R(0) = 16;
    LFS(0, F_0_5);
    R(5) = 0x80430000u;
    STFS(R(31) + 220, 0);
    R(4) = R(31) + 172;
    R(3) = sp + 8;
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
    gm_set_u32(R(31) + 1152, R(0));
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x8082FD6Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1309;
    R(6) = 0;
    BL(0x8082FD80u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x8082FDA0: (empty; no StateID or vtable here refers to it) (by use) */
static void lf_noop_2fda0(GM_CTX) {
    return;
}

/* 0x8082FDB0: not read further (by use): calls UpdateObjectPosBasedOnSpeedValues_real, Delete__7fBase_cFv; fields + 96, + 220, + 224, + 228, + 1076, + 1152 */
static void lf_2fdb0(GM_CTX) {
    I2_FN(0x8082FDB0u);
    NV_R(31, LF_RO_8628);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1076);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1076;
    { ctx->lr = 0x8082FDE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8082FDECu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(0, R(30) + AC_SCALE_X);
    LFS(4, R(31) + 120);
    LFS(2, R(30) + AC_SCALE_Y);
    FS(3, F(0) + F(4));
    LFS(1, R(30) + AC_SCALE_Z);
    LFS(0, R(31) + 124);
    FS(2, F(2) + F(4));
    FS(1, F(1) + F(4));
    STFS(R(30) + AC_SCALE_X, 3);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(R(30) + AC_SCALE_Y, 2);
    STFS(R(30) + AC_SCALE_Z, 1);
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + AC_SCALE_X, 0);
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
    }
    R(3) = gm_u32(R(30) + 1152);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 1152, R(0));
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 320);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082FE54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 316);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082FE68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + 128);
    R(3) = R(30);
    LFS(1, R(30) + AC_SCALE_Y);
    LFS(0, R(30) + AC_SCALE_X);
    FS(1, F(2) * F(1));
    FS(0, F(2) * F(0));
    STFS(R(30) + 368, 1);
    STFS(R(30) + 364, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 348);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082FE98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x8082FEA8u, hle_Delete__7fBase_cFv);
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 340);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082FEC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 356);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082FEDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x8082FEE4u, hle_Delete__7fBase_cFv);
    }
}

/* 0x8082FF00: not read further (by use): calls Delete__7fBase_cFv; fields + 96 */
static void lf_2ff00(GM_CTX) {
    I2_FN(0x8082FF00u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 324);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082FF24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 356);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082FF38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8082FF40u, hle_Delete__7fBase_cFv);
}

/* 0x8082FF60: (empty; no StateID or vtable here refers to it) (by use) */
static void lf_noop_2ff60(GM_CTX) {
    return;
}

/* 0x8082FF70: (empty; no StateID or vtable here refers to it) (by use) */
static void lf_noop_2ff70(GM_CTX) {
    return;
}

/* 0x8082FF80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lf_sinit(GM_CTX) {
    I2_FN(0x8082FF80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    NV_R(29, LF_PROFILE);
    R(5) = R(29) + 1120;
    R(11) = gm_u32(R(29) + 1120);
    R(4) = R(29) + 1132;
    R(3) = R(29) + 1144;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, LF_BSS_AA20);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 1264);
    R(8) = gm_u32(R(29) + 1132);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1144);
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
    BL(0x80830000u, hle_fn_2_C16C0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80830010u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(11) = gm_u32(sp + 148);
    NV_R(30, LF_DATA_5688);
    R(10) = gm_u32(sp + 128);
    NV_R(31, 0x80830000u);
    R(9) = gm_u32(sp + 132);
    R(4) = R(31) + 864;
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
    BL(0x8083007Cu, __register_global_object_8076D820);
    R(5) = R(29) + 1156;
    R(4) = R(29) + 1168;
    R(3) = R(29) + 1180;
    R(11) = gm_u32(R(29) + 1156);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1292);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1168);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1180);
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
    BL(0x808300D8u, hle_fn_2_C16D0);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x808300E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 864;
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
    BL(0x80830148u, __register_global_object_8076D820);
    R(5) = R(29) + 1192;
    R(4) = R(29) + 1204;
    R(3) = R(29) + 1216;
    R(11) = gm_u32(R(29) + 1192);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1320);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1204);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1216);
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
    BL(0x808301A4u, hle_fn_2_C16E0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x808301B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 864;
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
    BL(0x80830214u, __register_global_object_8076D820);
    R(5) = R(29) + 1228;
    R(4) = R(29) + 1240;
    R(3) = R(29) + 1252;
    R(11) = gm_u32(R(29) + 1228);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1356);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1240);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1252);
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
    BL(0x80830270u, hle_fn_2_C16F0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80830280u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 864;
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
    BL(0x808302E0u, __register_global_object_8076D820);
    R(11) = sp + 192;
}

/* 0x808306A0: the profile's build (LASTACTOR_STAGE): new daLastactorStage_c, its constructor inlined (the vtable 0x809656F8) */
static void ls_build(GM_CTX) {
    I2_FN(0x808306A0u);
    R(3) = 132;
    BL(0x808306B8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808306C8u, __ct__7dBase_cFv_8006C420);
        R(3) = LS_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808306F0: daLastactorStage_c::create (vtable 0x809656F8 + 0x8) */
static void ls_create(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 112, R(0));
    gm_set_u8(R(3) + 128, (uint8_t)R(0));
    gm_set_u32(R(3) + 116, R(0));
    gm_set_u8(R(3) + 129, (uint8_t)R(0));
    gm_set_u32(R(3) + 120, R(0));
    gm_set_u8(R(3) + 130, (uint8_t)R(0));
    gm_set_u32(R(3) + 124, R(0));
    gm_set_u8(R(3) + 131, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x80830720: daLastactorStage_c::doDelete (vtable 0x809656F8 + 0x14) */
static void ls_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80830730: daLastactorStage_c::execute (vtable 0x809656F8 + 0x20) */
static void ls_execute(GM_CTX) {
    I2_FN(0x80830730u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = -1;
    BL(0x80830758u, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23488);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80830778u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = R(3) - 1;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(0) = gm_u8(D_80429CFA);
            R(0) = R(0) & 0xFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 24456);
                BL(0x808307A4u, execute__10dFlagMgr_cFv_800E4010);
                BL(0x808307A8u, hle_fn_8008DED0);
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 25152);
                BL(0x808307B4u, hle_fn_80076BC0);
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 25280);
                BL(0x808307C0u, fn_80066F70);
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 25208);
                BL(0x808307CCu, fn_8006C1C0);
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 24368);
                BL(0x808307D8u, fn_800E7530);
            }
        }
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24856);
        BL(0x808307E4u, fn_800923D0);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25264);
        BL(0x808307F0u, fn_800691B0);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24464);
        BL(0x808307FCu, fn_800E3930);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24640);
        BL(0x80830808u, fn_800D0270);
        BL(0x8083080Cu, hle_fn_80060970);
        BL(0x80830810u, hle_fn_8008C9E0);
        BL(0x80830814u, hle_fn_80080630);
        BL(0x80830818u, hle_fn_80060A10);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25280);
        BL(0x80830824u, fn_80066EC0);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25272);
        BL(0x80830830u, hle_fn_80068620);
        NV_R(31, 0x80430000u);
        R(0) = 0;
        R(3) = gm_u32(ENEMYMNG_P);
        gm_set_u32(R(3) + 312, R(0));
        R(3) = gm_u32(ENEMYMNG_P);
        BL(0x80830848u, fn_800A7D30);
        R(4) = gm_u32(R(31) - 24816);
        R(3) = gm_u32(R(4) + 372);
        if (CMPS(R(3), 0) > 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(4) + 372, R(0));
        }
        BL(0x80830864u, hle_fn_8005F5C0);
    }
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = gm_u8(D_80429CFA);
    NV_R(31, gm_u32(GAMEKEY_P));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, 0);
        NV_R(28, 0);
        for (;;) {
            R(3) = R(28);
            BL(0x8083088Cu, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 288);
                ctx->ctr = R(12);
                { ctx->lr = 0x808308A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    NV_R(29, 1);
                }
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(29), 0) != 0) {
            R(3) = gm_u32(R(31) + 4);
            R(3) = gm_u32(R(3) + 28);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(30) + 112);
                R(0) = R(0) | R(3);
                gm_set_u32(R(30) + 112, R(0));
            }
            R(3) = gm_u32(R(31) + 4);
            R(0) = gm_u8(R(3) + 140);
            if (CMPS(R(0), 0) != 0) {
                gm_set_u8(R(30) + 128, (uint8_t)R(0));
            }
            R(3) = gm_u32(R(31) + 8);
            R(3) = gm_u32(R(3) + 28);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(30) + 116);
                R(0) = R(0) | R(3);
                gm_set_u32(R(30) + 116, R(0));
            }
            R(3) = gm_u32(R(31) + 8);
            R(0) = gm_u8(R(3) + 140);
            if (CMPS(R(0), 0) != 0) {
                gm_set_u8(R(30) + 129, (uint8_t)R(0));
            }
            R(3) = gm_u32(R(31) + 12);
            R(3) = gm_u32(R(3) + 28);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(30) + 120);
                R(0) = R(0) | R(3);
                gm_set_u32(R(30) + 120, R(0));
            }
            R(3) = gm_u32(R(31) + 12);
            R(0) = gm_u8(R(3) + 140);
            if (CMPS(R(0), 0) != 0) {
                gm_set_u8(R(30) + 130, (uint8_t)R(0));
            }
            R(3) = gm_u32(R(31) + 16);
            R(3) = gm_u32(R(3) + 28);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(30) + 124);
                R(0) = R(0) | R(3);
                gm_set_u32(R(30) + 124, R(0));
            }
            R(3) = gm_u32(R(31) + 16);
            R(0) = gm_u8(R(3) + 140);
            if (CMPS(R(0), 0) != 0) {
                gm_set_u8(R(30) + 131, (uint8_t)R(0));
            }
        }
    }
    R(3) = -1;
    BL(0x8083098Cu, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u8(D_80429CFA);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 112);
            R(4) = 0;
            if (CMPS(R(3), 0) != 0) {
                R(5) = gm_u32(R(31) + 4);
                R(0) = gm_u32(R(5) + 20);
                R(0) = R(3) & R(0);
                gm_set_u32(R(5) + 48, R(0));
                gm_set_u32(R(30) + 112, R(4));
            }
            R(3) = gm_u32(R(31) + 4);
            R(0) = gm_u8(R(30) + 128);
            gm_set_u8(R(3) + 141, (uint8_t)R(0));
            gm_set_u8(R(30) + 128, (uint8_t)R(4));
            R(3) = gm_u32(R(30) + 116);
            if (CMPS(R(3), 0) != 0) {
                R(5) = gm_u32(R(31) + 8);
                R(0) = gm_u32(R(5) + 20);
                R(0) = R(3) & R(0);
                gm_set_u32(R(5) + 48, R(0));
                gm_set_u32(R(30) + 116, R(4));
            }
            R(3) = gm_u32(R(31) + 8);
            R(0) = gm_u8(R(30) + 129);
            gm_set_u8(R(3) + 141, (uint8_t)R(0));
            gm_set_u8(R(30) + 129, (uint8_t)R(4));
            R(3) = gm_u32(R(30) + 120);
            if (CMPS(R(3), 0) != 0) {
                R(5) = gm_u32(R(31) + 12);
                R(0) = gm_u32(R(5) + 20);
                R(0) = R(3) & R(0);
                gm_set_u32(R(5) + 48, R(0));
                gm_set_u32(R(30) + 120, R(4));
            }
            R(3) = gm_u32(R(31) + 12);
            R(0) = gm_u8(R(30) + 130);
            gm_set_u8(R(3) + 141, (uint8_t)R(0));
            gm_set_u8(R(30) + 130, (uint8_t)R(4));
            R(3) = gm_u32(R(30) + 124);
            if (CMPS(R(3), 0) != 0) {
                R(5) = gm_u32(R(31) + 16);
                R(0) = gm_u32(R(5) + 20);
                R(0) = R(3) & R(0);
                gm_set_u32(R(5) + 48, R(0));
                gm_set_u32(R(30) + 124, R(4));
            }
            R(3) = gm_u32(R(31) + 16);
            R(0) = gm_u8(R(30) + 131);
            gm_set_u8(R(3) + 141, (uint8_t)R(0));
            gm_set_u8(R(30) + 131, (uint8_t)R(4));
        }
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = 0;
        R(3) = gm_u32(R(3) - 23416);
        BL(0x80830A88u, fn_80196E90);
    } else {
        R(3) = 0x80430000u;
        R(4) = 1;
        R(3) = gm_u32(R(3) - 23416);
        BL(0x80830A9Cu, fn_80196E90);
    }
    BL(0x80830AA0u, hle_fn_801021B0);
    if (CMPS(R(3), 0) == 0) {
        R(5) = 0x80430000u;
        R(3) = 0x80430000u;
        R(4) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
        R(0) = gm_u8(D_8042A224);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(D_8042A224, (uint8_t)R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(4), 2) != 0) {
                R(3) = 0x80430000u;
                R(0) = gm_u8(D_8042A226);
                if (CMPS(R(0), 0) == 0) {
                    R(4) = 0x80430000u;
                    R(0) = 0;
                    R(3) = gm_u32(DWARNINGMANAGER_C_M_WARNINGFORBI);
                    gm_set_u32(R(5) - 24060, R(0));
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(4) - 23840, R(0));
                    }
                    NV_R(28, 0);
                    NV_R(31, 0);
                    NV_R(30, 0x80430000u);
                    for (;;) {
                        R(0) = gm_u32(R(30) - 24536);
                        R(3) = R(0) + R(31);
                        R(3) = gm_u32(R(3) + 4);
                        BL(0x80830B1Cu, fn_800DC990);
                        NV_R(28, R(28) + 1);
                        NV_R(31, R(31) + 4);
                        if (CMPS(R(28), 4) >= 0) break;
                        GM_LOOP();
                    }
                    R(3) = 1;
                    BL(0x80830B34u, VIEnableDimming_801BE2F0);
                }
            }
        }
    }
    R(3) = -1;
    BL(0x80830B3Cu, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u8(D_80429CFA);
        R(0) = R(0) & 0xFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23488);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80830B6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = R(3) - 1;
            R(0) = cntlzw(R(0));
            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80430000u;
                R(3) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
                R(0) = R(3) + 1;
                gm_set_u32(DSCSTAGE_C_M_EXEFRAME, R(0));
            }
        }
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24616);
    BL(0x80830B98u, hle_fn_800D1260);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80830BC0: daLastactorStage_c::draw (vtable 0x809656F8 + 0x2C) */
static void ls_draw(GM_CTX) {
    I2_FN(0x80830BC0u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24856);
    BL(0x80830BD8u, fn_80092480);
    R(3) = 1;
}

/* 0x80830BF0: daLastactorStage_c::dtor (vtable 0x809656F8 + 0x48) */
static void ls_dtor(GM_CTX) {
    I2_FN(0x80830BF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80830C1Cu, __dt__7dBase_cFv_8006C490);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80830C2Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80830C50: the profile's build (LEMMY_BALL): new daLemmyBall_c, its constructor inlined (the vtable 0x80965890) */
static void lb_build(GM_CTX) {
    I2_FN(0x80830C50u);
    R(3) = 2208;
    BL(0x80830C70u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80830C80u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = LB_DATA_2F10;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80830C94u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80830CA4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80830CB0u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(30) + 1504;
        R(4) = LB_DATA_1528;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80830CC4u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(30) + 1740, R(31));
        R(3) = R(30) + 1756;
        gm_set_u32(R(30) + 1744, R(31));
        BL(0x80830CD4u, fn_800E8130);
        NV_R(29, R(30) + 1788);
        R(3) = LB_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x80830CECu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        R(6) = D_80310ED8;
        R(5) = LB_DATA_5C00;
        R(4) = D_803295D8;
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        R(3) = R(30) + 2124;
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(29) + 0, R(6));
        gm_set_u32(R(30) + 2100, R(5));
        gm_set_u32(R(30) + 2104, R(30));
        gm_set_u32(R(30) + 2108, R(31));
        gm_set_u32(R(30) + 2112, R(4));
        gm_set_u32(R(30) + 2116, R(31));
        gm_set_u32(R(30) + 2120, R(31));
        BL(0x80830D40u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 2112, R(3));
        gm_set_u32(R(30) + 2152, R(31));
        gm_set_u32(R(30) + 2160, R(31));
        gm_set_u32(R(30) + 2164, R(31));
        gm_set_u32(R(30) + 2168, R(31));
        gm_set_u32(R(30) + 2172, R(31));
        gm_set_u32(R(30) + 2176, R(31));
        gm_set_u32(R(30) + 2180, R(31));
        gm_set_u32(R(30) + 2184, R(31));
        gm_set_u32(R(30) + 2188, R(31));
        gm_set_u32(R(30) + 2192, R(31));
        gm_set_u32(R(30) + 2196, R(31));
    }
    R(3) = R(30);
}

/* 0x80830DA0: not read further (by use): calls fn_2_B4DB0, lb_30e20; fields + 172 */
static void lb_30da0(GM_CTX) {
    I2_FN(0x80830DA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = 1;
        BL(0x80830DD0u, hle_fn_2_B4DB0);
        LFS(2, R(30) + AC_POS_X);
        R(4) = 0x80940000u;
        LFS(1, R(31) + 172);
        R(3) = R(30);
        LFS(0, F_0_86B8);
        R(4) = R(31);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        R(0) = cntlzw(R(0));
        R(5) = rotl32(R(0), 27) & 0xFFu;
        BL(0x80830E04u, hle_fn_2_C3670);
    }
}

/* 0x80830E20: not read further (by use): calls fn_2_B4DB0, fn_80170980, fn_2_B4E20; fields + 96, + 172, + 176, + 1732, + 2200 */
static void lb_30e20(GM_CTX) {
    I2_FN(0x80830E20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = 0;
        BL(0x80830E58u, hle_fn_2_B4DB0);
        LFS(2, R(31) + 176);
        R(3) = 0x80940000u;
        LFS(0, R(30) + AC_POS_Y);
        LFS(1, R(31) + 172);
        FS(2, F(2) - F(0));
        LFS(0, R(30) + AC_POS_X);
        LFS(3, F_0_86B8);
        FS(0, F(1) - F(0));
        STFS(sp + 12, 2);
        cr_fcmp(ctx, 0, F(3), F(2));
        STFS(sp + 8, 0);
        STFS(sp + 16, 3);
        if (CR_BIT(ctx, 0)) {
            FU(3) = FU(2);
        }
        STFS(sp + 12, 3);
        R(3) = sp + 8;
        BL(0x80830E9Cu, hle_fn_80170980);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        LFS(31, R(30) + 1732);
        R(12) = gm_u32(R(12) + 672);
        ctx->ctr = R(12);
        { ctx->lr = 0x80830EB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, R(31) + 176);
        R(3) = R(30);
        LFS(0, sp + 12);
        FS(2, F(2) - F(31));
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(sp + 12, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 660);
        ctx->ctr = R(12);
        { ctx->lr = 0x80830EE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(3, sp + 8);
        R(3) = 0x80940000u;
        LFS(0, sp + 12);
        FS(4, F(3) * F(1));
        LFS(2, sp + 16);
        FS(3, F(0) * F(1));
        LFS(0, F_0_86B8);
        FS(1, F(2) * F(1));
        STFS(sp + 8, 4);
        STFS(sp + 12, 3);
        STFS(sp + 16, 1);
        LFS(2, R(30) + 2200);
        FS(1, F(4) * F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            FS(0, F(4) + F(2));
            STFS(sp + 8, 0);
        }
        R(3) = 0x80940000u;
        LFS(1, sp + 12);
        LFS(0, F_10);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(1) = FU(0);
        }
        STFS(sp + 12, 1);
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 696);
        ctx->ctr = R(12);
        { ctx->lr = 0x80830F54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x80830F5Cu, hle_fn_2_B4E20);
        R(12) = gm_u32(R(31) + 96);
        R(5) = R(3);
        R(3) = R(31);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 1020);
        R(6) = 0;
        LFS(1, sp + 12);
        LFS(2, sp + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80830F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80830FB0: not read further (by use): no calls */
static void lb_30fb0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80830FC0: not read further (by use): no calls */
static void lb_30fc0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80830FD0: not read further (by use): no calls */
static void lb_30fd0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80830FE0: not read further (by use): no calls */
static void lb_30fe0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80830FF0: not read further (by use): no calls */
static void lb_30ff0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80831000: not read further (by use): no calls */
static void lb_31000(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80831010: not read further (by use): no calls */
static void lb_31010(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80831020: daLemmyBall_c::create (vtable 0x80965890 + 0x8) */
static void lb_create(GM_CTX) {
    I2_FN(0x80831020u);
    gptr sp = gm_frame_sp;
    NV_R(31, LB_RO_86B8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 868);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831050u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80831058u, hle_fn_2_B5060);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 2100;
    BL(0x80831064u, hle_fn_8016A000);
    R(5) = gm_u8(R(30) + 911);
    R(3) = LB_DATA_57C0;
    gm_set_u32(R(30) + 2084, R(3));
    R(3) = R(30) + AC_POS_X;
    R(4) = R(30) + 1732;
    R(6) = 1;
    R(7) = -1;
    BL(0x80831088u, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc_800757B0);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = 1;
    LFS(0, R(31) + 0);
    R(4) = 16384;
    LFS(2, R(31) + 20);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    LFS(1, R(31) + 24);
    st16(base, (R(30) + AC_ANGLE_Y), R(4));
    STFS(R(30) + AC_ACCEL_Y, 2);
    STFS(R(30) + AC_SPEED_MAX_Y, 1);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    gm_set_u32(R(30) + 2156, R(3));
    STFS(R(30) + 2200, 0);
    STFS(R(30) + 2088, 0);
    STFS(R(30) + 2092, 0);
    STFS(R(30) + 2096, 0);
    gm_set_u32(R(30) + 1784, R(3));
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(30) + 1744, R(3));
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = LB_SID_WAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x808310F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = 0;
        gm_set_u32(R(30) + 1744, R(0));
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = LB_SID_REVIVAL;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80831118u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 760);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083112Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80831150: not read further (by use): no calls */
static void lb_31150(GM_CTX) {
    R(11) = LB_PROFILE;
    R(0) = R(11) + 152;
    gm_set_u32(R(3) + 2160, R(0));
    R(10) = R(11) + 160;
    R(9) = R(11) + 176;
    R(8) = R(11) + 188;
    R(7) = R(11) + 200;
    R(6) = R(11) + 216;
    R(5) = R(11) + 236;
    R(4) = R(11) + 252;
    R(0) = R(11) + 272;
    gm_set_u32(R(3) + 2164, R(10));
    gm_set_u32(R(3) + 2168, R(9));
    gm_set_u32(R(3) + 2172, R(8));
    gm_set_u32(R(3) + 2176, R(7));
    gm_set_u32(R(3) + 2180, R(6));
    gm_set_u32(R(3) + 2184, R(5));
    gm_set_u32(R(3) + 2188, R(4));
    gm_set_u32(R(3) + 2192, R(0));
}

/* 0x808311B0: probably an effect created; calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, fn_80168230, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 96 (by use) */
static void lb_effect_11b0(GM_CTX) {
    I2_FN(0x808311B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x808311E0u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = LB_DATA_57F8;
    BL(0x808311F4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    NV_R(31, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 760);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083120Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(3) = R(30) + 1348;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 24;
    BL(0x8083122Cu, hle_fn_80168230);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831240u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(30) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831258u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831270u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    LFS(0, F_5500);
    R(3) = LB_DATA_5868;
    STFS(sp + 12, 1);
    R(5) = sp + 24;
    R(7) = sp + 12;
    R(4) = 0;
    STFS(sp + 16, 31);
    R(6) = 0;
    STFS(sp + 20, 30);
    STFS(sp + 32, 0);
    BL(0x808312A4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x808312D0: not read further (by use): no calls */
static void lb_312d0(GM_CTX) {
    R(3) = 0x80940000u;
    LFS(1, F_1_2);
}

/* 0x808312E0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348, + 2108, + 2160, + 2164, + 2168, + 2172, + 2196 (by use) */
static void lb_createModel_12e0(GM_CTX) {
    I2_FN(0x808312E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80831314u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 2160);
    R(3) = gm_u32(R(3) - 24520);
    R(5) = gm_u32(R(30) + 2164);
    R(3) = R(3) + 4;
    BL(0x8083132Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = gm_u32(R(30) + 2168);
    BL(0x8083133Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 28;
    R(5) = R(30) + 1316;
    R(6) = 288;
    R(7) = 1;
    R(8) = 0;
    BL(0x80831360u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x80831368u, fn_80064C00);
    R(4) = gm_u32(R(30) + 2172);
    R(3) = R(30) + 1344;
    BL(0x80831374u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(30) + 1412;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(30) + 1316;
    R(7) = 0;
    BL(0x80831394u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(4) = gm_u32(R(30) + 2196);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(30) + 1344;
        BL(0x808313A8u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(30) + 2108, R(3));
        R(4) = sp + 16;
        R(5) = sp + 12;
        R(6) = R(30) + 1316;
        gm_set_u32(sp + 12, R(3));
        R(3) = R(30) + 2112;
        R(7) = 0;
        R(8) = 1;
        gm_set_u32(sp + 16, R(31));
        BL(0x808313D0u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
        R(0) = gm_u32(R(30) + 2108);
        R(3) = R(30) + 2112;
        gm_set_u32(sp + 8, R(0));
        R(4) = R(30) + 1348;
        R(5) = sp + 8;
        R(6) = 0;
        R(7) = 0;
        BL(0x808313F0u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = R(30) + 2112;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80831408u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30) + 1316;
    BL(0x80831410u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80831430: daLemmyBall_c::execute (vtable 0x80965890 + 0x20) */
static void lb_execute(GM_CTX) {
    I2_FN(0x80831430u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80831458u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 2088);
    R(3) = R(31) + 1504;
    BL(0x80831464u, hle_fn_8007FCE0);
    LFS(1, R(31) + 2092);
    R(3) = R(31) + 1504;
    BL(0x80831470u, hle_fn_8007FD10);
    R(3) = R(31) + 1504;
    BL(0x80831478u, hle_calc__9dBg_ctr_cFv);
    R(3) = (int16_t)ld16(base, (R(31) + 1780));
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        st16(base, (R(31) + 1780), R(0));
    }
    R(0) = gm_u32(R(31) + 1784);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 876);
        ctx->ctr = R(12);
        { ctx->lr = 0x808314ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808314C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LB_SID_CHASE;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808314D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(31) + AC_POS_Z);
            R(3) = R(31);
            LFS(1, R(31) + AC_POS_Y);
            LFS(2, R(31) + AC_POS_X);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 648);
            ctx->ctr = R(12);
            { ctx->lr = 0x8083150Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, sp + 12);
            R(3) = R(31) + 1788;
            R(6) = sp + 8;
            FS(0, F(0) - F(1));
            R(4) = LB_DATA_587C;
            R(5) = 0;
            R(7) = 0;
            STFS(sp + 12, 0);
            R(8) = 0;
            R(12) = gm_u32(R(31) + 1788);
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x80831544u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80831560: not read further (by use): no calls; fields + 1736 */
static void lb_31560(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1736);
    LFS(0, F_1_2_86C0);
    FS(1, F(1) * F(0));
}

/* 0x80831580: not read further (by use): no calls */
static void lb_31580(GM_CTX) {
    R(3) = LB_RO_86C0;
    LFS(1, R(3) + 4);
}

/* 0x80831590: not read further (by use): calls fn_8007FB80, entry__9dBg_ctr_cFv; fields + 96, + 911 */
static void lb_31590(GM_CTX) {
    I2_FN(0x80831590u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x808315B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80940000u;
    FU(3) = FU(1);
    LFS(1, F_0_86B8);
    FU(2) = FU(1);
    R(9) = gm_u8(R(31) + 911);
    R(4) = R(31);
    R(3) = R(31) + 1504;
    R(5) = D_808220A0;
    R(6) = FN_LB_30DA0;
    R(7) = FN_LB_30E20;
    R(8) = 1;
    BL(0x808315F0u, hle_fn_8007FB80);
    R(3) = R(31) + 1504;
    BL(0x808315F8u, hle_entry__9dBg_ctr_cFv);
}

/* 0x80831610: not read further (by use): calls fn_80064AF0, PSMTXTrans_801C0BD0, PSMTXScale_801C0C60, PSMTXConcat_801C0540, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs ..; fields + 96, + 172, + 176, + 180, + 220, + 224, + 228, + 256 */
static void lb_31610(GM_CTX) {
    I2_FN(0x80831610u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 764);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831634u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
    BL(0x80831674u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80831688u, PSMTXTrans_801C0BD0);
    LFS(1, R(31) + AC_SCALE_X);
    R(3) = sp + 40;
    LFS(2, R(31) + AC_SCALE_Y);
    LFS(3, R(31) + AC_SCALE_Z);
    BL(0x8083169Cu, PSMTXScale_801C0C60);
    R(3) = R(31) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x808316ACu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808316C0u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808316D4u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808316E8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x808316F4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80831700u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1348;
    R(5) = sp + 88;
    R(4) = 0;
    BL(0x80831710u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 88;
    R(4) = R(31) + 2088;
    BL(0x8083171Cu, hle_fn_8016F130);
    LFS(1, R(31) + 2088);
    LFS(0, R(31) + AC_POS_X);
    LFS(3, R(31) + 2092);
    FS(4, F(1) - F(0));
    LFS(2, R(31) + AC_POS_Y);
    LFS(1, R(31) + 2096);
    LFS(0, R(31) + AC_POS_Z);
    FS(2, F(3) - F(2));
    STFS(R(31) + 2088, 4);
    FS(0, F(1) - F(0));
    STFS(R(31) + 2092, 2);
    STFS(R(31) + 2096, 0);
}

/* 0x80831760: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96 */
static void lb_31760(GM_CTX) {
    I2_FN(0x80831760u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 864);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831784u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8083178Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80831794u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x8083179Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_86B8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x808317D0: not read further (by use): calls GetObjectParent; fields + 172, + 256, + 258, + 260, + 840 */
static void lb_317d0(GM_CTX) {
    I2_FN(0x808317D0u);
    NV_R(31, R(3));
    BL(0x808317E8u, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(3) + 172);
        LFS(0, R(31) + AC_POS_X);
        R(0) = gm_u8(R(31) + 840);
        FS(0, F(1) - F(0));
        STFS(R(31) + 2200, 0);
        LFS(0, R(3) + 172);
        STFS(R(31) + AC_POS_X, 0);
        gm_set_u32(R(31) + 2156, R(0));
        R(0) = gm_u8(R(3) + 840);
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        R(0) = (int16_t)ld16(base, (R(3) + 256));
        st16(base, (R(31) + AC_ANGLE_X), R(0));
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    }
}

/* 0x80831850: not read further (by use): calls GetObjectParent, getUpdateRate__Q23m3d6banm_cFv, setUpdateRate__Q23m3d6banm_cFf; fields + 1348 */
static void lb_31850(GM_CTX) {
    I2_FN(0x80831850u);
    NV_R(31, R(3));
    BL(0x80831868u, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(3) + 1604;
        BL(0x80831878u, hle_getUpdateRate__Q23m3d6banm_cFv);
        R(3) = R(31) + 1412;
        BL(0x80831880u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831894u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808318B0: not read further (by use): no calls */
static void lb_318b0(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 1784, R(0));
}

/* 0x808318C0: (empty; no StateID or vtable here refers to it) (by use) */
static void lb_noop_318c0(GM_CTX) {
    return;
}

/* 0x808318D0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96 */
static void lb_318d0(GM_CTX) {
    I2_FN(0x808318D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 864);
    ctx->ctr = R(12);
    { ctx->lr = 0x808318F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808318FCu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80831904u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x8083190Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_86B8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80831940: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, GetObjectParent, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 2172 (by use) */
static void lb_setAnim_1940(GM_CTX) {
    I2_FN(0x80831940u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2172);
    R(3) = R(3) + 1344;
    BL(0x80831964u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80831970u, hle_GetObjectParent);
    R(0) = gm_u8(R(3) + 840);
    R(3) = R(30) + 1412;
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(31));
    BL(0x80831990u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(30) + 1348;
    LFS(1, F_3);
    R(4) = R(30) + 1412;
    BL(0x808319A4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(30) + 1412;
    LFS(1, F_1_86E0);
    BL(0x808319B4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u32(R(30) + 1784, R(0));
}

/* 0x808319E0: (empty; no StateID or vtable here refers to it) (by use) */
static void lb_noop_319e0(GM_CTX) {
    return;
}

/* 0x808319F0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96 */
static void lb_319f0(GM_CTX) {
    I2_FN(0x808319F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 864);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831A14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80831A1Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80831A24u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80831A2Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_86B8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80831A60: daLemmyBall_c::initializeState_AttackSt (its StateID's, sinit) */
static void lb_initializeState_AttackSt(GM_CTX) {
    I2_FN(0x80831A60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2176);
    R(3) = R(3) + 1344;
    BL(0x80831A80u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80831A98u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1348;
    LFS(1, F_4);
    R(4) = R(31) + 1412;
    BL(0x80831AACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1412;
    LFS(1, F_1_86E0);
    BL(0x80831ABCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u32(R(31) + 1784, R(0));
}

/* 0x80831AE0: daLemmyBall_c::finalizeState_AttackSt (its StateID's, sinit) */
static void lb_finalizeState_AttackSt(GM_CTX) {
    return;
}

/* 0x80831AF0: daLemmyBall_c::executeState_AttackSt (its StateID's, sinit) */
static void lb_executeState_AttackSt(GM_CTX) {
    I2_FN(0x80831AF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 864);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80831B1Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80831B24u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80831B2Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_86B8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80831B60: daLemmyBall_c::initializeState_AttackSearch (its StateID's, sinit) */
static void lb_initializeState_AttackSearch(GM_CTX) {
    I2_FN(0x80831B60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2180);
    R(3) = R(3) + 1344;
    BL(0x80831B80u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80831B98u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1348;
    LFS(1, F_3);
    R(4) = R(31) + 1412;
    BL(0x80831BACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1412;
    LFS(1, F_1_86E0);
    BL(0x80831BBCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u32(R(31) + 1784, R(0));
}

/* 0x80831BE0: daLemmyBall_c::finalizeState_AttackSearch (its StateID's, sinit) */
static void lb_finalizeState_AttackSearch(GM_CTX) {
    return;
}

/* 0x80831BF0: daLemmyBall_c::executeState_AttackSearch (its StateID's, sinit) */
static void lb_executeState_AttackSearch(GM_CTX) {
    I2_FN(0x80831BF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 864);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831C14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80831C1Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80831C24u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80831C2Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_86B8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80831C60: daLemmyBall_c::initializeState_Attack (its StateID's, sinit) */
static void lb_initializeState_Attack(GM_CTX) {
    I2_FN(0x80831C60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2184);
    R(3) = R(3) + 1344;
    BL(0x80831C80u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80831C98u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1348;
    LFS(1, F_3);
    R(4) = R(31) + 1412;
    BL(0x80831CACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1412;
    LFS(1, F_1_86E0);
    BL(0x80831CBCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u32(R(31) + 1784, R(0));
}

/* 0x80831CE0: daLemmyBall_c::finalizeState_Attack (its StateID's, sinit) */
static void lb_finalizeState_Attack(GM_CTX) {
    return;
}

/* 0x80831CF0: daLemmyBall_c::executeState_Attack (its StateID's, sinit) */
static void lb_executeState_Attack(GM_CTX) {
    I2_FN(0x80831CF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 864);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831D14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80831D1Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80831D24u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80831D2Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_86B8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80831D60: daLemmyBall_c::initializeState_AttackEnd (its StateID's, sinit) */
static void lb_initializeState_AttackEnd(GM_CTX) {
    I2_FN(0x80831D60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2188);
    R(3) = R(3) + 1344;
    BL(0x80831D80u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80831D98u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1348;
    LFS(1, F_3);
    R(4) = R(31) + 1412;
    BL(0x80831DACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1412;
    LFS(1, F_1_86E0);
    BL(0x80831DBCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u32(R(31) + 1784, R(0));
}

/* 0x80831DE0: daLemmyBall_c::finalizeState_AttackEnd (its StateID's, sinit) */
static void lb_finalizeState_AttackEnd(GM_CTX) {
    return;
}

/* 0x80831DF0: daLemmyBall_c::executeState_AttackEnd (its StateID's, sinit) */
static void lb_executeState_AttackEnd(GM_CTX) {
    I2_FN(0x80831DF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 864);
    ctx->ctr = R(12);
    { ctx->lr = 0x80831E14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80831E1Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80831E24u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80831E2Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_86B8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80831E60: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, release__9dBg_ctr_cFv; fields + 2192 (by use) */
static void lb_setAnim_1e60(GM_CTX) {
    I2_FN(0x80831E60u);
    gptr sp = gm_frame_sp;
    NV_R(31, LB_RO_86B8);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2192);
    R(3) = R(3) + 1344;
    BL(0x80831E8Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80831EA4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 36);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80831EB4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 40);
    R(3) = R(30) + 1412;
    BL(0x80831EC0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = 1;
    R(0) = 0;
    gm_set_u32(R(30) + 1784, R(3));
    R(3) = R(30) + 1504;
    gm_set_u32(R(30) + 1744, R(0));
    BL(0x80831ED8u, hle_release__9dBg_ctr_cFv);
    LFS(0, R(31) + 0);
    STFS(R(30) + 1736, 0);
}

/* 0x80831F00: (empty; no StateID or vtable here refers to it) (by use) */
static void lb_noop_31f00(GM_CTX) {
    return;
}

/* 0x80831F10: not read further (by use): calls querySomething__Q23m3d6fanm_cFv, entry__9dBg_ctr_cFv, fn_8015F470, fn_2_B52D0; fields + 96, + 1348, + 1732, + 1744 */
static void lb_31f10(GM_CTX) {
    I2_FN(0x80831F10u);
    NV_R(31, LB_RO_86B8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80831F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 48);
    R(3) = R(30) + 1412;
    BL(0x80831F50u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 872);
        ctx->ctr = R(12);
        { ctx->lr = 0x80831F6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(31) + 40);
        R(3) = R(30);
        STFS(R(30) + 1736, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 648);
        ctx->ctr = R(12);
        { ctx->lr = 0x80831F88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(30) + 1732);
        R(3) = R(30);
        FS(0, F(0) + F(1));
        STFS(R(30) + AC_POS_Y, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 692);
        ctx->ctr = R(12);
        { ctx->lr = 0x80831FA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(31) + 0);
        R(0) = 1;
        STFS(R(30) + 1736, 0);
        R(3) = R(30) + 1504;
        gm_set_u32(R(30) + 1744, R(0));
        BL(0x80831FC0u, hle_entry__9dBg_ctr_cFv);
    }
    R(0) = gm_u32(R(30) + 1744);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 8;
        LFS(1, R(31) + 40);
        LFS(2, R(3) + 8);
        R(3) = R(30) + 1736;
        BL(0x80831FE0u, fn_8015F470);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 772);
        ctx->ctr = R(12);
        { ctx->lr = 0x80831FF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x80831FFCu, hle_fn_2_B52D0);
    }
}

/* 0x80832020: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void lb_playSound_2020(GM_CTX) {
    I2_FN(0x80832020u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x80832048u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1338;
    R(6) = 0;
    BL(0x8083205Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80832070: daLemmyBall_c::initializeState_Fall (its StateID's, sinit) */
static void lb_initializeState_Fall(GM_CTX) {
    I2_FN(0x80832070u);
    NV_R(31, LB_RO_86B8);
    NV_R(30, R(3));
    BL(0x80832094u, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 840);
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
    } else {
        R(3) = 2;
        BL(0x808320B0u, rndInt__8dGameComFUl_800B2EE0);
        gm_set_u8(R(30) + 840, (uint8_t)R(3));
    }
    R(0) = gm_u8(R(30) + 840);
    R(4) = R(31) + 56;
    LFS(2, R(31) + 64);
    R(3) = R(30) + 1504;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(31) + 20);
    LFS(3, R(4) + R(0));
    LFS(0, R(31) + 24);
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    BL(0x808320E8u, hle_release__9dBg_ctr_cFv);
    R(0) = 0;
    gm_set_u32(R(30) + 1784, R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80832104u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80832120: daLemmyBall_c::finalizeState_Fall (its StateID's, sinit) */
static void lb_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x80832130: daLemmyBall_c::executeState_Fall (its StateID's, sinit) */
static void lb_executeState_Fall(GM_CTX) {
    I2_FN(0x80832130u);
    NV_R(31, R(3));
    BL(0x80832148u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80832150u, hle_doSpriteMovement);
    R(4) = 0x80430000u;
    R(3) = 0x80940000u;
    R(4) = gm_u32(R(4) - 25088);
    LFS(1, F_16);
    LFS(0, R(31) + AC_POS_Y);
    LFS(2, R(4) + 60);
    LFS(3, R(4) + 68);
    FS(1, F(1) + F(0));
    FS(0, F(2) - F(3));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(31);
        BL(0x80832184u, hle_Delete__7fBase_cFv);
    }
}

/* 0x808321A0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, getCurrentFrame__Q23m3d6banm_cFv, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, setCurrentFrame__Q23m3d6fanm_cFf; fields + 2084 (by use) */
static void lb_setAnim_21a0(GM_CTX) {
    I2_FN(0x808321A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LB_RO_86B8);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2084);
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(4) + 0);
    BL(0x808321D8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x808321F0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(3) = R(30) + 1412;
    BL(0x808321F8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FU(31) = FU(1);
    LFS(1, R(31) + 72);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x8083220Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 40);
    R(3) = R(30) + 1412;
    BL(0x80832218u, hle_setUpdateRate__Q23m3d6banm_cFf);
    FU(1) = FU(31);
    R(3) = R(30) + 1412;
    BL(0x80832224u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(0, R(31) + 0);
    R(0) = 1;
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 1784, R(0));
}

/* 0x80832260: (empty; no StateID or vtable here refers to it) (by use) */
static void lb_noop_32260(GM_CTX) {
    return;
}

/* 0x80832270: a tail call to fn_2_C3FB0 (no StateID or vtable here refers to it) (by use) */
static void lb_thunk_32270(GM_CTX) {
    hle_fn_2_C3FB0(ctx, base); return;
}

/* 0x80832280: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 2084 (by use) */
static void lb_setAnim_2280(GM_CTX) {
    I2_FN(0x80832280u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2084);
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(4) + 4);
    BL(0x808322A8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x808322C0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 1348;
    LFS(1, F_0_86B8);
    R(4) = R(30) + 1412;
    BL(0x808322D4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(30) + 1412;
    LFS(1, F_1_86E0);
    BL(0x808322E4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) - 31048);
    R(0) = 1;
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 1784, R(0));
}

/* 0x80832320: (empty; no StateID or vtable here refers to it) (by use) */
static void lb_noop_32320(GM_CTX) {
    return;
}

/* 0x80832330: a tail call to fn_2_C3FB0 (no StateID or vtable here refers to it) (by use) */
static void lb_thunk_32330(GM_CTX) {
    hle_fn_2_C3FB0(ctx, base); return;
}

/* 0x80832340: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 2084 (by use) */
static void lb_setAnim_2340(GM_CTX) {
    I2_FN(0x80832340u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2084);
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(4) + 8);
    BL(0x80832368u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80832380u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 1348;
    LFS(1, F_0_86B8);
    R(4) = R(30) + 1412;
    BL(0x80832394u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(30) + 1412;
    LFS(1, F_1_86E0);
    BL(0x808323A4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) - 31048);
    R(0) = 1;
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 1784, R(0));
}

/* 0x808323E0: (empty; no StateID or vtable here refers to it) (by use) */
static void lb_noop_323e0(GM_CTX) {
    return;
}

/* 0x808323F0: a tail call to fn_2_C3FB0 (no StateID or vtable here refers to it) (by use) */
static void lb_thunk_323f0(GM_CTX) {
    hle_fn_2_C3FB0(ctx, base); return;
}

/* 0x80832400: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 2084 (by use) */
static void lb_setAnim_2400(GM_CTX) {
    I2_FN(0x80832400u);
    gptr sp = gm_frame_sp;
    NV_R(31, LB_RO_86B8);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2084);
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(4) + 12);
    BL(0x80832430u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80832448u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 72);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80832458u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 40);
    R(3) = R(30) + 1412;
    BL(0x80832464u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 0);
    R(0) = 1;
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 1784, R(0));
}

/* 0x808324A0: (empty; no StateID or vtable here refers to it) (by use) */
static void lb_noop_324a0(GM_CTX) {
    return;
}

/* 0x808324B0: a tail call to fn_2_C3FB0 (no StateID or vtable here refers to it) (by use) */
static void lb_thunk_324b0(GM_CTX) {
    hle_fn_2_C3FB0(ctx, base); return;
}

/* 0x808324C0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 2084 (by use) */
static void lb_setAnim_24c0(GM_CTX) {
    I2_FN(0x808324C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2084);
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(4) + 16);
    BL(0x808324E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80832500u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 1348;
    LFS(1, F_0_86B8);
    R(4) = R(30) + 1412;
    BL(0x80832514u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(30) + 1412;
    LFS(1, F_1_86E0);
    BL(0x80832524u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) - 31048);
    R(0) = 1;
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 1784, R(0));
}

/* 0x80832560: (empty; no StateID or vtable here refers to it) (by use) */
static void lb_noop_32560(GM_CTX) {
    return;
}

/* 0x80832570: a tail call to fn_2_C3FB0 (no StateID or vtable here refers to it) (by use) */
static void lb_thunk_32570(GM_CTX) {
    hle_fn_2_C3FB0(ctx, base); return;
}

/* 0x80832580: not read further (by use): calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_802419A0, fn_8016F130 */
static void lb_32580(GM_CTX) {
    I2_FN(0x80832580u);
    gptr sp = gm_frame_sp;
    R(3) = R(6);
    NV_R(31, R(5));
    BL(0x8083259Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = LB_DATA_57F8;
    BL(0x808325C0u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = sp + 24;
        BL(0x808325D4u, fn_802419A0);
        R(3) = sp + 24;
        R(4) = sp + 8;
        BL(0x808325E0u, hle_fn_8016F130);
    }
}

/* 0x80832600: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lb_sinit(GM_CTX) {
    I2_FN(0x80832600u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 512;
    NV_R(27, LB_PROFILE);
    R(5) = R(27) + 1280;
    R(11) = gm_u32(R(27) + 1280);
    R(4) = R(27) + 1292;
    R(3) = R(27) + 1304;
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, LB_BSS_AB20);
    R(9) = gm_u32(R(5) + 8);
    NV_R(24, R(27) + 1748);
    R(8) = gm_u32(R(27) + 1292);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1304);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 440, R(11));
    gm_set_u32(sp + 444, R(10));
    gm_set_u32(sp + 448, R(9));
    gm_set_u32(sp + 452, R(8));
    gm_set_u32(sp + 456, R(7));
    gm_set_u32(sp + 460, R(6));
    gm_set_u32(sp + 464, R(5));
    gm_set_u32(sp + 468, R(4));
    gm_set_u32(sp + 472, R(0));
    BL(0x80832680u, hle_fn_2_C5970);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(26) + 12;
    BL(0x80832690u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 12;
    NV_R(24, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(11) = gm_u32(sp + 472);
    NV_R(29, LB_DATA_5FD8);
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    NV_R(30, 0x80830000u);
    R(8) = gm_u32(sp + 460);
    NV_R(28, LB_DATA_600C);
    R(7) = gm_u32(sp + 440);
    R(4) = R(30) + 12480;
    R(6) = gm_u32(sp + 444);
    R(5) = R(26) + 0;
    R(0) = gm_u32(sp + 448);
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
    BL(0x80832704u, __register_global_object_8076D820);
    R(5) = R(27) + 1316;
    R(4) = R(27) + 1328;
    R(3) = R(27) + 1340;
    R(11) = gm_u32(R(27) + 1316);
    R(10) = gm_u32(R(5) + 4);
    NV_R(31, R(27) + 1776);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1328);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1340);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 404, R(11));
    gm_set_u32(sp + 408, R(10));
    gm_set_u32(sp + 412, R(9));
    gm_set_u32(sp + 416, R(8));
    gm_set_u32(sp + 420, R(7));
    gm_set_u32(sp + 424, R(6));
    gm_set_u32(sp + 428, R(5));
    gm_set_u32(sp + 432, R(4));
    gm_set_u32(sp + 436, R(0));
    BL(0x80832760u, hle_fn_2_C3800);
    NV_R(25, R(3));
    R(4) = R(31);
    R(3) = R(26) + 76;
    BL(0x80832770u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 76;
    NV_R(24, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(30) + 12480;
    R(11) = gm_u32(sp + 436);
    R(5) = R(26) + 64;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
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
    BL(0x808327D0u, __register_global_object_8076D820);
    R(3) = R(27) + 1352;
    R(6) = R(27) + 1364;
    R(5) = R(27) + 1376;
    NV_R(24, gm_u32(R(27) + 1352));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1808;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 144;
    R(10) = gm_u32(R(27) + 1364);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1376);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 368, R(24));
    gm_set_u32(sp + 372, R(12));
    gm_set_u32(sp + 376, R(11));
    gm_set_u32(sp + 380, R(10));
    gm_set_u32(sp + 384, R(9));
    gm_set_u32(sp + 388, R(8));
    gm_set_u32(sp + 392, R(7));
    gm_set_u32(sp + 396, R(6));
    gm_set_u32(sp + 400, R(0));
    BL(0x80832830u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 144;
    NV_R(24, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    NV_R(31, 0x80830000u);
    R(11) = gm_u32(sp + 400);
    R(4) = R(31) + 12384;
    R(10) = gm_u32(sp + 380);
    R(5) = R(26) + 128;
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(26) + 144, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80832890u, __register_global_object_8076D820);
    R(3) = R(27) + 1388;
    R(6) = R(27) + 1400;
    R(5) = R(27) + 1412;
    NV_R(24, gm_u32(R(27) + 1388));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1840;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 208;
    R(10) = gm_u32(R(27) + 1400);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1412);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 332, R(24));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x808328F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 208;
    NV_R(24, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) + 12384;
    R(11) = gm_u32(sp + 364);
    R(5) = R(26) + 192;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(26) + 208, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8083294Cu, __register_global_object_8076D820);
    R(3) = R(27) + 1424;
    R(6) = R(27) + 1436;
    R(5) = R(27) + 1448;
    NV_R(24, gm_u32(R(27) + 1424));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1876;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 272;
    R(10) = gm_u32(R(27) + 1436);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1448);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 296, R(24));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x808329ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 272;
    NV_R(24, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 12384;
    R(11) = gm_u32(sp + 328);
    R(5) = R(26) + 256;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(26) + 272, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80832A08u, __register_global_object_8076D820);
    R(3) = R(27) + 1460;
    R(6) = R(27) + 1472;
    R(5) = R(27) + 1484;
    NV_R(24, gm_u32(R(27) + 1460));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1908;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 336;
    R(10) = gm_u32(R(27) + 1472);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1484);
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
    BL(0x80832A68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 336;
    NV_R(24, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 12384;
    R(11) = gm_u32(sp + 292);
    R(5) = R(26) + 320;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(26) + 336, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80832AC4u, __register_global_object_8076D820);
    R(5) = R(27) + 1496;
    R(4) = R(27) + 1508;
    R(3) = R(27) + 1520;
    R(11) = gm_u32(R(27) + 1496);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 1944);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1508);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1520);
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
    BL(0x80832B20u, hle_fn_2_C3810);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 396;
    BL(0x80832B30u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 396;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(30) + 12480;
    R(11) = gm_u32(sp + 256);
    R(5) = R(26) + 384;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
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
    gm_set_u32(R(26) + 396, R(29));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80832B90u, __register_global_object_8076D820);
    R(3) = R(27) + 1532;
    R(6) = R(27) + 1544;
    R(5) = R(27) + 1556;
    NV_R(25, gm_u32(R(27) + 1532));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1976;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 464;
    R(10) = gm_u32(R(27) + 1544);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1556);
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
    BL(0x80832BF0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 464;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 12384;
    R(11) = gm_u32(sp + 220);
    R(5) = R(26) + 448;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(26) + 464, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80832C4Cu, __register_global_object_8076D820);
    R(5) = R(27) + 1568;
    R(4) = R(27) + 1580;
    R(3) = R(27) + 1592;
    R(11) = gm_u32(R(27) + 1568);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2008);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1580);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1592);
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
    BL(0x80832CA8u, hle_fn_2_C3820);
    NV_R(28, R(3));
    R(4) = R(25);
    R(3) = R(26) + 524;
    BL(0x80832CB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 524;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(30) + 12480;
    R(11) = gm_u32(sp + 184);
    R(5) = R(26) + 512;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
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
    gm_set_u32(R(26) + 524, R(29));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x80832D18u, __register_global_object_8076D820);
    R(5) = R(27) + 1604;
    R(4) = R(27) + 1616;
    R(3) = R(27) + 1628;
    R(11) = gm_u32(R(27) + 1604);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2040);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1616);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1628);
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
    BL(0x80832D74u, hle_fn_2_C3830);
    NV_R(28, R(3));
    R(4) = R(25);
    R(3) = R(26) + 588;
    BL(0x80832D84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 588;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) + 12480;
    R(11) = gm_u32(sp + 148);
    R(5) = R(26) + 576;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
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
    gm_set_u32(R(26) + 588, R(29));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x80832DE4u, __register_global_object_8076D820);
    R(5) = R(27) + 1640;
    R(4) = R(27) + 1652;
    R(3) = R(27) + 1664;
    R(11) = gm_u32(R(27) + 1640);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2076);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1652);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1664);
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
    BL(0x80832E40u, hle_fn_2_C3840);
    NV_R(28, R(3));
    R(4) = R(25);
    R(3) = R(26) + 652;
    BL(0x80832E50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 652;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) + 12480;
    R(11) = gm_u32(sp + 112);
    R(5) = R(26) + 640;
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
    gm_set_u32(R(26) + 652, R(29));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x80832EB0u, __register_global_object_8076D820);
    R(5) = R(27) + 1676;
    R(4) = R(27) + 1688;
    R(3) = R(27) + 1700;
    R(11) = gm_u32(R(27) + 1676);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2116);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1688);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1700);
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
    BL(0x80832F0Cu, hle_fn_2_C3850);
    NV_R(28, R(3));
    R(4) = R(25);
    R(3) = R(26) + 716;
    BL(0x80832F1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 716;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(30) + 12480;
    R(11) = gm_u32(sp + 76);
    R(5) = R(26) + 704;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 716, R(29));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x80832F7Cu, __register_global_object_8076D820);
    R(5) = R(27) + 1712;
    R(4) = R(27) + 1724;
    R(3) = R(27) + 1736;
    R(11) = gm_u32(R(27) + 1712);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2152);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1724);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1736);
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
    BL(0x80832FD8u, hle_fn_2_C3860);
    NV_R(27, R(3));
    R(4) = R(25);
    R(3) = R(26) + 780;
    BL(0x80832FE8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 780;
    NV_R(25, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(30) + 12480;
    R(11) = gm_u32(sp + 40);
    R(5) = R(26) + 768;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 780, R(29));
    gm_set_u32(R(3) + 48, R(27));
    BL(0x80833048u, __register_global_object_8076D820);
    R(11) = sp + 512;
}

/* 0x80833120: not read further (by use): no calls */
static void lb_33120(GM_CTX) {
    R(3) = LB_BSS_A364;
}

/* 0x80833410: the profile's build (LEMMY_FOOTHOLD): new daLemmyFoothold_c, its constructor inlined (the vtable 0x809660A0) */
static void le_build(GM_CTX) {
    I2_FN(0x80833410u);
    R(3) = 1704;
    BL(0x80833424u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80833430u, hle_fn_2_C61B0);
    }
}

/* 0x80833440: the profile's build (LEMMY_FOOTHOLD_MAIN): new daLemmyFootholdMain_c, its constructor inlined (the vtable 0x80966350) */
static void lfm_build(GM_CTX) {
    I2_FN(0x80833440u);
    R(3) = 1704;
    BL(0x8083345Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8083346Cu, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = LFM_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80833480u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80833490u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(30) + 1412, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1416, R(3));
        R(3) = R(30) + 1428;
        gm_set_u32(R(30) + 1420, R(31));
        gm_set_u32(R(30) + 1424, R(31));
        BL(0x808334B0u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1416, R(3));
        R(3) = R(30) + 1460;
        gm_set_u32(R(30) + 1456, R(31));
        BL(0x808334C8u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x808334F0: daLemmyFootholdMain_c::create (vtable 0x80966350 + 0x8) */
static void lfm_create(GM_CTX) {
    I2_FN(0x808334F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    { ctx->lr = 0x80833514u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x80833528u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = LFM_SID_DEMOWAIT_AE70;
    ctx->ctr = R(12);
    { ctx->lr = 0x80833544u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80833558u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80833570: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348, + 1412 (by use) */
static void lfm_createModel_3570(GM_CTX) {
    I2_FN(0x80833570u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, LE_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808335B0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 24;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 52;
    R(3) = R(3) + 4;
    BL(0x808335C8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 72;
    BL(0x808335D8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 8;
    R(5) = R(29) + 1316;
    R(6) = 36;
    R(7) = 1;
    R(8) = 0;
    BL(0x808335FCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80833604u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 72;
    BL(0x80833610u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1412, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1416;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(31));
    BL(0x80833638u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1412);
    R(3) = R(29) + 1416;
    gm_set_u32(sp + 12, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    R(7) = 0;
    BL(0x80833658u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1416;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80833670u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    R(3) = R(29) + 1416;
    LFS(1, F_1_8710);
    R(4) = 0;
    BL(0x80833684u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(29) + 1316;
    BL(0x8083368Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808336B0: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv; fields + 172, + 176, + 180, + 911, + 1668 */
static void lfm_336b0(GM_CTX) {
    I2_FN(0x808336B0u);
    gptr sp = gm_frame_sp;
    R(6) = 3;
    R(7) = LFM_RO_8710;
    LFS(4, R(7) + 0);
    R(0) = 0;
    NV_R(31, R(3));
    LFS(3, R(7) + 4);
    R(4) = R(31);
    LFS(2, R(3) + AC_POS_X);
    R(5) = sp + 20;
    LFS(1, R(3) + AC_POS_Y);
    R(8) = sp + 8;
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1688, 2);
    LFS(2, R(7) + 8);
    STFS(R(3) + 1692, 1);
    LFS(1, R(7) + 12);
    STFS(R(3) + 1696, 0);
    LFS(0, R(7) + 16);
    STFS(R(3) + AC_SCALE_X, 4);
    STFS(R(3) + AC_SCALE_Y, 4);
    STFS(R(3) + AC_SCALE_Z, 4);
    STFS(sp + 8, 4);
    STFS(sp + 12, 4);
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 40, R(0));
    gm_set_u32(sp + 44, R(0));
    R(7) = gm_u8(R(3) + 911);
    R(3) = R(3) + 1460;
    BL(0x8083374Cu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u32(R(31) + 1668);
    R(3) = R(31) + 1460;
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(31) + 1668, R(0));
    BL(0x80833760u, hle_entry__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x80833780: daLemmyFootholdMain_c::execute (vtable 0x80966350 + 0x20) */
static void lfm_execute(GM_CTX) {
    I2_FN(0x80833780u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808337A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x808337BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1460;
    BL(0x808337C4u, hle_calc__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808337E0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void lfm_calcModel_37e0(GM_CTX) {
    I2_FN(0x808337E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80833808u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8083381Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80833830u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80833844u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80833850u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8083385Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x80833870: daLemmyFootholdMain_c::draw (vtable 0x80966350 + 0x2C) */
static void lfm_draw(GM_CTX) {
    I2_FN(0x80833870u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083388Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808338A0: daLemmyFootholdMain_c::doDelete (vtable 0x80966350 + 0x14) */
static void lfm_doDelete(GM_CTX) {
    I2_FN(0x808338A0u);
    R(3) = R(3) + 1460;
    BL(0x808338B4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x808338D0: daLemmyFootholdMain_c::initializeState_DemoWait (its StateID's, sinit) */
static void lfm_initializeState_DemoWait(GM_CTX) {
    return;
}

/* 0x808338E0: daLemmyFootholdMain_c::finalizeState_DemoWait (its StateID's, sinit) */
static void lfm_finalizeState_DemoWait(GM_CTX) {
    return;
}

/* 0x808338F0: daLemmyFootholdMain_c::executeState_DemoWait (its StateID's, sinit) */
static void lfm_executeState_DemoWait(GM_CTX) {
    { uint32_t ea_ = R(3) + 1416; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80833900: daLemmyFootholdMain_c::initializeState_Wait (its StateID's, sinit) */
static void lfm_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80833910: daLemmyFootholdMain_c::finalizeState_Wait (its StateID's, sinit) */
static void lfm_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80833920: daLemmyFootholdMain_c::executeState_Wait (its StateID's, sinit) */
static void lfm_executeState_Wait(GM_CTX) {
    { uint32_t ea_ = R(3) + 1416; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80833930: not read further (by use): no calls */
static void lfm_33930(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80833940: not read further (by use): no calls */
static void lfm_33940(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80833950: not read further (by use): no calls */
static void lfm_33950(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80833960: daLemmyFoothold_c::daLemmyFoothold_c (by use: the build's constructor, the vtable 0x809660A0) */
static void le_ctor(GM_CTX) {
    I2_FN(0x80833960u);
    NV_R(30, R(3));
    BL(0x8083397Cu, hle___ct__5dEn_cFv);
    R(3) = R(30) + 1316;
    R(4) = LE_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80833990u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 1344, R(31));
    R(3) = R(30) + 1348;
    BL(0x808339A0u, hle___ct__Q23m3d5mdl_cFv);
    gm_set_u32(R(30) + 1412, R(31));
    R(3) = D_803295D8;
    gm_set_u32(R(30) + 1416, R(3));
    R(3) = R(30) + 1428;
    gm_set_u32(R(30) + 1420, R(31));
    gm_set_u32(R(30) + 1424, R(31));
    BL(0x808339C0u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(30) + 1456, R(31));
    R(3) = D_80329578;
    gm_set_u32(R(30) + 1416, R(3));
    R(3) = R(30) + 1472;
    BL(0x808339D8u, hle___ct__9dBg_ctr_cFv);
    R(3) = R(30);
}

/* 0x80833A00: not read further (by use): calls __dt__9dBg_ctr_cFv, __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv, __dt__5dEn_cFv, _Z17FreeFromGameHeap1Pv */
static void lfm_33a00(GM_CTX) {
    I2_FN(0x80833A00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1472;
        BL(0x80833A30u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1416;
        R(4) = -1;
        BL(0x80833A3Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80833A48u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80833A54u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80833A60u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80833A70u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80833A90: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x809660A0) (by use) */
static void lfm_stateIf60A0_dtor(GM_CTX) {
    I2_FN(0x80833A90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x80833AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 680);
    ctx->ctr = R(12);
    { ctx->lr = 0x80833AC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = LFM_SID_DEMOWAIT_AEEC;
    ctx->ctr = R(12);
    { ctx->lr = 0x80833AE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80833AF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80833B10: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348, + 1412 (by use) */
static void lfm_createModel_3b10(GM_CTX) {
    I2_FN(0x80833B10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80833B48u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80960000u);
    R(5) = LFM_DATA_6058;
    R(4) = R(30) + 24692;
    R(3) = R(3) + 4;
    BL(0x80833B68u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 24692;
    BL(0x80833B78u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 8;
    R(5) = R(29) + 1316;
    R(6) = 36;
    R(7) = 1;
    R(8) = 0;
    BL(0x80833B9Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80833BA4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 24692;
    BL(0x80833BB0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1412, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1416;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(31));
    BL(0x80833BD8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1412);
    R(3) = R(29) + 1416;
    gm_set_u32(sp + 12, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    R(7) = 0;
    BL(0x80833BF8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1416;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80833C10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    R(3) = R(29) + 1416;
    LFS(1, F_1_8710);
    R(4) = 0;
    BL(0x80833C24u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(29) + 1316;
    BL(0x80833C2Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80833C50: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv; fields + 172, + 176, + 180, + 911, + 1680 */
static void lfm_33c50(GM_CTX) {
    I2_FN(0x80833C50u);
    gptr sp = gm_frame_sp;
    R(6) = LFM_RO_8710;
    LFS(2, R(6) + 0);
    R(0) = 0;
    NV_R(31, R(3));
    R(4) = R(31);
    R(5) = sp + 20;
    LFS(1, R(3) + AC_POS_X);
    R(8) = sp + 8;
    LFS(0, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    STFS(R(3) + 1460, 1);
    LFS(1, R(6) + 24);
    STFS(R(3) + 1464, 0);
    LFS(0, R(6) + 8);
    R(6) = 3;
    STFS(R(3) + 1468, 3);
    STFS(R(3) + AC_SCALE_X, 2);
    STFS(R(3) + AC_SCALE_Y, 2);
    STFS(R(3) + AC_SCALE_Z, 2);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 40, R(0));
    gm_set_u32(sp + 44, R(0));
    R(7) = gm_u8(R(3) + 911);
    R(3) = R(3) + 1472;
    BL(0x80833CE4u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u32(R(31) + 1680);
    R(3) = R(31) + 1472;
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(31) + 1680, R(0));
    BL(0x80833CF8u, hle_entry__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x80833D10: not read further (by use): calls calc__9dBg_ctr_cFv; fields + 96, + 916 */
static void lfm_33d10(GM_CTX) {
    I2_FN(0x80833D10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80833D38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ctx->lr = 0x80833D4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1472;
    BL(0x80833D54u, hle_calc__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80833D70: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; fields + 172, + 176, + 180 (by use) */
static void lfm_calcModel_3d70(GM_CTX) {
    I2_FN(0x80833D70u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80833D98u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80833DA4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80833DB0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x80833DD0: not read further (by use): no calls */
static void lfm_33dd0(GM_CTX) {
    I2_FN(0x80833DD0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80833DECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80833E00: not read further (by use): calls release__9dBg_ctr_cFv */
static void lfm_33e00(GM_CTX) {
    I2_FN(0x80833E00u);
    R(3) = R(3) + 1472;
    BL(0x80833E14u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80833E30: (empty; no StateID or vtable here refers to it) (by use) */
static void lfm_noop_33e30(GM_CTX) {
    return;
}

/* 0x80833E40: (empty; no StateID or vtable here refers to it) (by use) */
static void lfm_noop_33e40(GM_CTX) {
    return;
}

/* 0x80833E50: not read further (by use): no calls */
static void lfm_33e50(GM_CTX) {
    { uint32_t ea_ = R(3) + 1416; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80833E60: not read further (by use): no calls */
static void lfm_33e60(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_0_872C);
    LFS(0, F_M0_185);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x80833E90: (empty; no StateID or vtable here refers to it) (by use) */
static void lfm_noop_33e90(GM_CTX) {
    return;
}

/* 0x80833EA0: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 176, + 1416, + 1464 */
static void lfm_33ea0(GM_CTX) {
    I2_FN(0x80833EA0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1416);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1416;
    { ctx->lr = 0x80833EC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80833ED0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80833ED8u, hle_doSpriteMovement);
    LFS(2, R(31) + 1464);
    R(3) = 0x80940000u;
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, F_128);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = LFM_SID_DEMOWAIT_AEEC;
        ctx->ctr = R(12);
        { ctx->lr = 0x80833F10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80833F30: (empty; no StateID or vtable here refers to it) (by use) */
static void lfm_noop_33f30(GM_CTX) {
    return;
}

/* 0x80833F40: (empty; no StateID or vtable here refers to it) (by use) */
static void lfm_noop_33f40(GM_CTX) {
    return;
}

/* 0x80833F50: not read further (by use): calls doSpriteMovement; fields + 96, + 176, + 1416, + 1464 */
static void lfm_33f50(GM_CTX) {
    I2_FN(0x80833F50u);
    NV_R(31, LFM_RO_8710);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1416);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1416;
    { ctx->lr = 0x80833F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(30) + 1464);
    R(3) = R(30);
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(31) + 40);
    FS(1, F(2) - F(1));
    FS(0, F(1) / F(0));
    STFS(R(30) + AC_SPEED_Y, 0);
    BL(0x80833FA4u, hle_doSpriteMovement);
    LFS(2, R(30) + 1464);
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(31) + 28);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    LFS(0, R(31) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(30) + 1464);
        STFS(R(30) + AC_POS_Y, 0);
        R(3) = R(30);
        R(4) = LFM_SID_DEMOWAIT_AEEC;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80833FF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80834010: daLemmyFootholdMain_c::dtor (vtable 0x80966350 + 0x48) */
static void lfm_dtor(GM_CTX) {
    I2_FN(0x80834010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1460;
        BL(0x80834040u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1416;
        R(4) = -1;
        BL(0x8083404Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80834058u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80834064u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80834070u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80834080u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808340A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lfm_sinit(GM_CTX) {
    I2_FN(0x808340A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, LE_PROFILE);
    R(3) = R(29) + 1436;
    NV_R(26, gm_u32(R(29) + 1436));
    R(6) = R(29) + 1448;
    R(5) = R(29) + 1460;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LFM_BSS_AE60);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1616;
    R(10) = gm_u32(R(29) + 1448);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1460);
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
    BL(0x80834124u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 176));
    NV_R(31, LFM_DATA_6748);
    R(12) = gm_u32(sp + 180);
    NV_R(30, 0x80830000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(30) + 17616;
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
    BL(0x8083418Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1472;
    R(6) = R(29) + 1484;
    R(5) = R(29) + 1496;
    NV_R(26, gm_u32(R(29) + 1472));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1656;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1484);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1496);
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
    BL(0x808341ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) + 17616;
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
    BL(0x80834248u, __register_global_object_8076D820);
    R(5) = R(29) + 1508;
    R(4) = R(29) + 1520;
    R(3) = R(29) + 1532;
    R(11) = gm_u32(R(29) + 1508);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 1692);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1520);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1532);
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
    BL(0x808342A4u, hle_fn_2_C6180);
    NV_R(27, R(3));
    R(4) = R(26);
    R(3) = R(28) + 140;
    BL(0x808342B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(11) = gm_u32(sp + 112);
    NV_R(30, LFM_DATA_677C);
    R(10) = gm_u32(sp + 92);
    NV_R(31, 0x80830000u);
    R(9) = gm_u32(sp + 96);
    R(4) = R(31) + 17808;
    R(8) = gm_u32(sp + 100);
    R(5) = R(28) + 128;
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
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(27));
    BL(0x80834320u, __register_global_object_8076D820);
    R(5) = R(29) + 1544;
    R(4) = R(29) + 1556;
    R(3) = R(29) + 1568;
    R(11) = gm_u32(R(29) + 1544);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1728);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1556);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1568);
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
    BL(0x8083437Cu, hle_fn_2_C6190);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x8083438Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 17808;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 192;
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
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x808343ECu, __register_global_object_8076D820);
    R(5) = R(29) + 1580;
    R(4) = R(29) + 1592;
    R(3) = R(29) + 1604;
    R(11) = gm_u32(R(29) + 1580);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1764);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1592);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1604);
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
    BL(0x80834448u, hle_fn_2_C61A0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x80834458u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 17808;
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
    BL(0x808344B8u, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* 0x808349F0: the profile's build (AC_LIFT_BALANCE): new daLiftBalance_c, its constructor inlined (the vtable 0x80966818) */
static void li_build(GM_CTX) {
    I2_FN(0x808349F0u);
    R(3) = 1184;
    BL(0x80834A08u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80834A18u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = LI_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80834A2Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x80834A3Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1072;
        BL(0x80834A44u, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(31);
}

/* 0x80834A60: daLiftBalance_c::create (vtable 0x80966818 + 0x8) */
static void li_create(GM_CTX) {
    I2_FN(0x80834A60u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    NV_R(29, LI_RO_8740);
    BL(0x80834A88u, hle_fn_2_C76C0);
    LFS(0, R(29) + 68);
    R(0) = 0;
    LFS(1, R(29) + 64);
    R(8) = 0x80430000u;
    STFS(R(30) + AC_SCALE_X, 1);
    R(4) = R(30);
    LFS(1, R(29) + 44);
    R(3) = R(30) + 1072;
    STFS(R(30) + AC_SCALE_Y, 0);
    R(5) = 0;
    LFS(2, R(29) + 48);
    R(6) = 1;
    STFS(R(30) + AC_SCALE_Z, 0);
    R(7) = 0;
    LFS(3, R(29) + 72);
    gm_set_u32(R(30) + 1168, R(0));
    LFS(4, R(29) + 76);
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(30) + 1146, (uint8_t)R(0));
    LFS(5, R(29) + 80);
    BL(0x80834ADCu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    NV_R(31, gm_u32(R(30) + FB_PARAM));
    R(0) = rotl32(R(31), 12) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24708);
        R(0) = gm_u32(R(3) + 2804);
        if (CMPS(R(0), 0) < 0) {
            R(3) = 2;
            return;
        }
    }
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    LFS(1, F_256);
    R(0) = 0;
    LFS(2, R(29) + 96);
    R(3) = R(30) + 1072;
    LFS(0, F_80);
    FS(1, F(2) + F(1));
    LFS(4, R(29) + 84);
    FS(0, F(2) + F(0));
    LFS(3, R(29) + 88);
    LFS(2, R(29) + 92);
    STFS(R(30) + 800, 4);
    STFS(R(30) + 804, 4);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(30) + 824, 1);
    STFS(R(30) + 828, 1);
    STFS(R(30) + 832, 0);
    STFS(R(30) + 836, 0);
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    BL(0x80834B6Cu, addToList__13BasicColliderFv_800DAE80);
    R(0) = gm_u8(R(30) + 1183);
    R(3) = R(31) & 0x3u;
    R(4) = rotl32(R(31), 28) & 0x3u;
    CR0(ctx, R(4));
    gm_set_u8(R(30) + 1176, (uint8_t)R(3));
    R(0) = R(0) & 0xFFFFFF7Fu;
    gm_set_u8(R(30) + 1183, (uint8_t)R(0));
    int skip_5 = 0;
    int skip_6 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 1) == 0) {
            skip_5 = 1;
        }
        if (!skip_5) {
            skip_6 = 1;
        }
    }
    if (!skip_6) {
        if (!skip_5) {
            R(0) = 1;
            gm_set_u8(R(30) + 1177, (uint8_t)R(0));
            skip_6 = 1;
        }
        if (!skip_6) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(DAPYMNG_C_MNUM);
            gm_set_u8(R(30) + 1177, (uint8_t)R(0));
        }
    }
    R(5) = rotl32(R(31), 20) & 0x3u;
    R(3) = rotl32(R(31), 24) & 0x1u;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
    R(0) = 0;
    gm_set_u32(R(30) + 1168, R(3));
    gm_set_u8(R(30) + 1181, (uint8_t)R(0));
    gm_set_u8(R(30) + 1178, (uint8_t)R(5));
    int skip_7 = 0;
    int skip_8 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 3) == 0) {
            skip_7 = 1;
        }
        if (!skip_7) {
            skip_8 = 1;
        }
    }
    if (!skip_8) {
        if (!skip_7) {
            R(0) = 1;
            gm_set_u8(R(30) + 1179, (uint8_t)R(0));
            skip_8 = 1;
        }
        if (!skip_8) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(DAPYMNG_C_MNUM);
            gm_set_u8(R(30) + 1179, (uint8_t)R(0));
        }
    }
    R(0) = rotl32(R(31), 16) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 5;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    R(3) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    R(0) = 0;
    st16(base, (R(30) + 1172), R(3));
    st16(base, (R(30) + 1174), R(3));
    gm_set_u8(R(30) + 1180, (uint8_t)R(0));
    gm_set_u8(R(30) + 1182, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LI_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80834C38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LI_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80834C58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80834C80: daLiftBalance_c::execute (vtable 0x80966818 + 0x20) */
static void li_execute(GM_CTX) {
    I2_FN(0x80834C80u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80834C9Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(31) + 1178);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 1174));
        if (CMPS(R(0), 0) <= 0) {
            R(3) = R(31);
            BL(0x80834CCCu, hle_Delete__7fBase_cFv);
            R(3) = gm_u32(R(31) + 844);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                gm_set_u8(R(3) + 0, (uint8_t)R(0));
            }
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80834CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 1072;
    st16(base, (R(31) + 1136), R(0));
    R(12) = gm_u32(R(31) + 1072);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80834D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80834D30: daLiftBalance_c::draw (vtable 0x80966818 + 0x2C) */
static void li_draw(GM_CTX) {
    I2_FN(0x80834D30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1178);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(3) + 1174));
        if (CMPS(R(0), 128) < 0) {
            R(0) = rotl32(R(0), 30) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
    }
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(3) = R(3) + 124;
    BL(0x80834D80u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80834D94u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80834DA0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80834DACu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x80834DB8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80834DCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80834DF0: daLiftBalance_c::doDelete (vtable 0x80966818 + 0x14) */
static void li_doDelete(GM_CTX) {
    I2_FN(0x80834DF0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1168);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 1181, (uint8_t)R(0));
        R(3) = 0;
        return;
    }
    BL(0x80834E24u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 996);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1008);
        R(3) = R(31) + 1008;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80834E44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31) + 1072;
    BL(0x80834E4Cu, fn_800DAED0);
    R(3) = 1;
}

/* 0x80834E70: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void li_createModel_4e70(GM_CTX) {
    I2_FN(0x80834E70u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80834EA4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80960000u);
    R(5) = LI_DATA_67F4;
    R(4) = R(31) + 26632;
    R(3) = R(3) + 4;
    BL(0x80834EC4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 26632;
    BL(0x80834ED4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80834EF4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x80834EFCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x80834F04u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80834F20: not read further (by use): calls testFlag__10daPlBase_cFi, checkHead__5dBc_cFUl, li_35100; fields + 1088, + 1180, + 1183 */
static void li_34f20(GM_CTX) {
    I2_FN(0x80834F20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(8) = 0x80940000u;
    NV_R(31, 0);
    gm_set_u32(R(5) + 0, R(31));
    R(7) = 0x80940000u;
    LFS(30, F_0_8794);
    NV_R(24, R(3));
    STFS(R(4) + 0, 30);
    NV_R(25, R(4));
    LFS(31, F_M60);
    NV_R(26, R(5));
    gm_set_u32(R(6) + 0, R(31));
    NV_R(27, R(6));
    NV_R(23, 1);
    NV_R(30, gm_u8(R(3) + 1180));
    NV_R(29, gm_u32(R(3) + 1088));
    for (;;) {
        if (CMPS(R(29), 0) == 0) break;
        GM_LOOP();
        NV_R(28, gm_u32(R(29) + 4));
        R(0) = gm_u8(R(28) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_9 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x2u) != 0) skip_9 = 1;
        }
        int skip_10 = 0;
        if (!skip_9) {
            LFS(1, R(29) + 36);
            NV_R(31, R(31) + 1);
            LFS(0, R(25) + 0);
            FS(1, F(1) + F(31));
            FS(0, F(0) + F(1));
            STFS(R(25) + 0, 0);
            R(0) = gm_u8(R(24) + 1183);
            R(0) = rotl32(R(0), 25) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(28) + 4308);
                R(0) = R(0) & 0x2u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(27) + 0);
                    NV_R(30, 30);
                    R(0) = R(0) | 0x1u;
                    gm_set_u32(R(27) + 0, R(0));
                }
            }
            R(0) = gm_u32(R(28) + 4308);
            R(0) = R(0) & 0x60u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(27) + 0);
                R(0) = R(0) | 0x2u;
                gm_set_u32(R(27) + 0, R(0));
            }
            if (CMPS(R(30), 0) != 0) {
                skip_10 = 1;
            }
            if (!skip_10) {
                R(3) = R(28);
                R(4) = 28;
                BL(0x80835008u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) == 0) {
                    skip_10 = 1;
                }
                if (!skip_10) {
                    gm_set_u32(R(26) + 0, R(23));
                    NV_R(30, 30);
                    skip_10 = 1;
                }
            }
        }
        if (!skip_10) {
            if (CMPU(R(0), 0x3u) == 0) {
                R(3) = R(28) + 492;
                R(4) = 0;
                BL(0x80835030u, checkHead__5dBc_cFUl_8006EF40);
                if (CMPS(R(3), 0) != 0) {
                    LFS(0, R(29) + 36);
                    R(0) = 0;
                    FS(0, F(0) + F(31));
                    cr_fcmp(ctx, 0, F(0), F(30));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = 1;
                    }
                    gm_set_u8(R(28) + 1113, (uint8_t)R(0));
                    R(3) = R(24);
                    R(4) = R(28);
                    BL(0x80835060u, hle_fn_2_C7950);
                }
            }
        }
        NV_R(29, gm_u32(R(29) + 12));
    }
    if (CMPS(R(30), 0) != 0) {
        R(0) = R(30) - 1;
        gm_set_u8(R(24) + 1180, (uint8_t)R(0));
    }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(31);
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x808350B0: not read further (by use): no calls; fields + 260 */
static void li_350b0(GM_CTX) {
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(0) = R(4) - R(5);
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(5) = R(5) - 256;
        R(0) = R(4) - R(5);
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 1)) {
            st16(base, (R(3) + 260), R(5));
            return;
        }
        R(5) = R(4);
        st16(base, (R(3) + 260), R(5));
        return;
    }
    R(5) = R(5) + 256;
    R(0) = R(4) - R(5);
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(5) = R(4);
    }
    st16(base, (R(3) + 260), R(5));
}

/* 0x80835100: not read further (by use): calls getPlayer__9daPyMng_cFi, search__7fBase_cFUi, fn_8012E510, Delete__13dStageActor_cFUc, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff */
static void li_35100(GM_CTX) {
    I2_FN(0x80835100u);
    gptr sp = gm_frame_sp;
    R(0) = 1;
    NV_R(31, 0);
    NV_R(29, R(4));
    LFS(0, R(4) + 180);
    LFS(1, R(4) + 176);
    LFS(2, R(4) + 172);
    LFS(3, R(4) + 216);
    LFS(4, R(4) + 212);
    LFS(5, R(4) + 208);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    STFS(sp + 8, 5);
    STFS(sp + 12, 4);
    STFS(sp + 16, 3);
    gm_set_u8(R(4) + 912, (uint8_t)R(0));
    for (;;) {
        R(3) = R(31);
        BL(0x80835160u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 10872);
            BL(0x80835174u, hle_search__7fBase_cFUi);
            if (CMPU(R(3), R(29)) == 0) {
                R(3) = R(30);
                R(4) = R(29);
                BL(0x80835188u, hle_fn_8012E510);
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    LFS(1, sp + 20);
    R(3) = R(29);
    LFS(0, sp + 8);
    R(4) = 1;
    LFS(3, sp + 24);
    FS(4, F(1) + F(0));
    LFS(2, sp + 12);
    LFS(1, sp + 28);
    LFS(0, sp + 16);
    FS(2, F(3) + F(2));
    STFS(sp + 20, 4);
    FS(0, F(1) + F(0));
    STFS(sp + 24, 2);
    STFS(sp + 28, 0);
    BL(0x808351D0u, hle_Delete__13dStageActor_cFUc);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(1, DSCOREMNG_C_SMC_SCORE_X);
    LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
    R(4) = R(29);
    R(3) = gm_u32(R(3) - 24496);
    R(5) = 1;
    BL(0x808351F4u, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
}

/* 0x80835210: daLiftBalance_c::initializeState_Wait (its StateID's, sinit) */
static void li_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80835220: daLiftBalance_c::finalizeState_Wait (its StateID's, sinit) */
static void li_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80835230: daLiftBalance_c::executeState_Wait (its StateID's, sinit) */
static void li_executeState_Wait(GM_CTX) {
    I2_FN(0x80835230u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    R(5) = sp + 12;
    R(6) = sp + 8;
    NV_R(31, R(3));
    BL(0x80835254u, hle_fn_2_C7770);
    R(0) = gm_u8(R(31) + 1177);
    if (CMPS(R(3), R(0)) >= 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LI_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8083527Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80835290: daLiftBalance_c::initializeState_Move (its StateID's, sinit) */
static void li_initializeState_Move(GM_CTX) {
    return;
}

/* 0x808352A0: daLiftBalance_c::finalizeState_Move (its StateID's, sinit) */
static void li_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808352B0: daLiftBalance_c::executeState_Move (its StateID's, sinit) */
static void li_executeState_Move(GM_CTX) {
    I2_FN(0x808352B0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    R(5) = sp + 12;
    R(6) = sp + 8;
    NV_R(31, LI_RO_8740);
    NV_R(30, R(3));
    BL(0x808352E0u, hle_fn_2_C7770);
    R(4) = gm_u8(R(30) + 1178);
    R(0) = R(4) - 2;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_11 = 0;
    if (CR_BIT(ctx, 1)) {
        if (CMPS(R(4), 1) != 0) {
            skip_11 = 1;
        }
        if (!skip_11) {
            R(4) = (int16_t)ld16(base, (R(30) + 1174));
            R(0) = R(4) - 1;
            st16(base, (R(30) + 1174), R(0));
            skip_11 = 1;
        }
    }
    if (!skip_11) {
        R(0) = gm_u8(R(30) + 1179);
        if (CMPS(R(3), R(0)) < 0) {
            R(4) = (int16_t)ld16(base, (R(30) + 1174));
            R(0) = R(4) - 1;
            st16(base, (R(30) + 1174), R(0));
            skip_11 = 1;
        }
        if (!skip_11) {
            R(0) = (int16_t)ld16(base, (R(30) + 1172));
            st16(base, (R(30) + 1174), R(0));
        }
    }
    R(0) = gm_u32(sp + 8);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    int skip_12 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(31) + 84);
        skip_12 = 1;
    }
    if (!skip_12) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + 100;
        LFS(2, sp + 16);
        LFS(1, R(3) + R(0));
        LFS(0, R(31) + 128);
        FS(2, F(2) * F(1));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
            skip_12 = 1;
        }
        if (!skip_12) {
            LFS(0, R(31) + 132);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 1)) {
                FU(2) = FU(0);
            }
        }
    }
    LFS(0, R(30) + AC_POS_X);
    R(0) = gm_u8(R(30) + 1176);
    FS(0, F(0) + F(2));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(30) + AC_POS_X, 0);
    int skip_13 = 0;
    int skip_14 = 0;
    int skip_15 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_13 = 1;
        }
        if (!skip_13) {
            if (CMPS(R(0), 2) == 0) {
                skip_14 = 1;
            }
            if (!skip_14) {
                skip_15 = 1;
            }
        }
    }
    if (!skip_15) {
        if (!skip_14) {
            if (!skip_13) {
                LFS(1, R(30) + AC_POS_Y);
                LFS(0, R(31) + 136);
                FS(0, F(1) + F(0));
                STFS(R(30) + AC_POS_Y, 0);
                skip_15 = 1;
            }
            if (!skip_15) {
                LFS(1, R(30) + AC_POS_Y);
                LFS(0, R(31) + 140);
                FS(0, F(1) + F(0));
                STFS(R(30) + AC_POS_Y, 0);
                skip_15 = 1;
            }
        }
        if (!skip_15) {
            R(0) = gm_u32(sp + 8);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u8(R(30) + 1183);
                R(0) = 120;
                gm_set_u8(R(30) + 1182, (uint8_t)R(0));
                R(3) = R(3) | 0x80u;
                gm_set_u8(R(30) + 1183, (uint8_t)R(3));
            } else {
                R(0) = gm_u32(sp + 12);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u8(R(30) + 1183);
                    R(0) = rotl32(R(3), 25) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(3) & 0xFFFFFF7Fu;
                        R(3) = 0;
                        gm_set_u8(R(30) + 1183, (uint8_t)R(0));
                        gm_set_u8(R(30) + 1182, (uint8_t)R(3));
                    }
                }
            }
            R(3) = gm_u8(R(30) + 1182);
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(3) - 1;
                gm_set_u8(R(30) + 1182, (uint8_t)R(0));
                R(0) = R(0) & 0xFFu;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(30) + 1183);
                    R(0) = R(0) & 0xFFFFFF7Fu;
                    gm_set_u8(R(30) + 1183, (uint8_t)R(0));
                }
            }
            R(0) = gm_u8(R(30) + 1183);
            R(3) = R(31) + 120;
            LFS(1, R(30) + AC_POS_Y);
            R(0) = rotl32(R(0), 27) & 0x4u;
            LFS(0, R(3) + R(0));
            FS(0, F(1) + F(0));
            STFS(R(30) + AC_POS_Y, 0);
        }
    }
    R(0) = gm_u32(sp + 8);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        FU(2) = FU(2) ^ 0x8000000000000000ull;
        LFS(1, R(31) + 136);
        LFS(0, R(31) + 144);
        R(3) = R(30);
        FS(1, F(2) * F(1));
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 28);
        R(4) = (int16_t)R(0);
        BL(0x80835494u, hle_fn_2_C7900);
    }
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24120);
    R(3) = gm_u32(R(3) - 24936);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(30) + 841);
    R(5) = 0;
    BL(0x808354D0u, hle_fn_8008E410);
    R(3) = ld16(base, (R(3) + 2));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 24, R(0));
    R(0) = rotl32(R(3), 12) & 0xFFFFF000u;
    { uint32_t ea_ = (R(31) + 152); FU(3) = ld64(base, ea_); }
    R(3) = (uint32_t)-(int32_t)R(0);
    LFS(1, R(31) + 144);
    R(0) = R(3) + 0xFFF80000u;
    LFS(0, R(30) + AC_POS_Y);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
    FS(2, F(2) - F(3));
    FS(1, F(2) / F(1));
    if (wm_fge(GM_PASS, 0, 1)) {
        STFS(R(30) + AC_POS_Y, 1);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(30) + 916);
        R(4) = LI_SID_END;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80835534u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80835550: daLiftBalance_c::initializeState_End (its StateID's, sinit) */
static void li_initializeState_End(GM_CTX) {
    return;
}

/* 0x80835560: daLiftBalance_c::finalizeState_End (its StateID's, sinit) */
static void li_finalizeState_End(GM_CTX) {
    return;
}

/* 0x80835570: daLiftBalance_c::executeState_End (its StateID's, sinit) */
static void li_executeState_End(GM_CTX) {
    R(4) = 0;
    hle_fn_2_C7900(ctx, base); return;
}

/* 0x80835580: daLiftBalance_c::dtor (vtable 0x80966818 + 0x48) */
static void li_dtor(GM_CTX) {
    I2_FN(0x80835580u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808355B4u, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x808355C0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x808355CCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808355D8u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808355E8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80835610: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void li_sinit(GM_CTX) {
    I2_FN(0x80835610u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, LI_PROFILE);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(R(29) + 272));
    R(6) = R(29) + 284;
    R(5) = R(29) + 296;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LI_BSS_AFA0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 380;
    R(10) = gm_u32(R(29) + 284);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 296);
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
    BL(0x80835694u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LI_DATA_69C4);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80830000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 22672;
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
    BL(0x808356FCu, __register_global_object_8076D820);
    R(3) = R(29) + 308;
    R(6) = R(29) + 320;
    R(5) = R(29) + 332;
    NV_R(27, gm_u32(R(29) + 308));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 412;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 320);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 332);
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
    BL(0x8083575Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 22672;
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
    BL(0x808357B8u, __register_global_object_8076D820);
    R(3) = R(29) + 344;
    R(6) = R(29) + 356;
    R(5) = R(29) + 368;
    NV_R(27, gm_u32(R(29) + 344));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 444;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 356);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 368);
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
    BL(0x80835818u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 22672;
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
    BL(0x80835874u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80835A10: the profile's build (LIFT_DOKAN): new daLiftDokan_c, its constructor inlined (the vtable 0x80966A58) */
static void ld_build(GM_CTX) {
    I2_FN(0x80835A10u);
    R(3) = 1384;
    BL(0x80835A30u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80835A40u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = LD_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80835A54u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        R(4) = D_8016A2F0;
        R(5) = D_8016A340;
        R(6) = 12;
        R(7) = 2;
        BL(0x80835A7Cu, __construct_array_802DC9A0);
        NV_R(29, R(30) + 1032);
        R(3) = LD_STATE_MGR_VT_6B68;
        gm_set_u32(R(30) + 1032, R(3));
        R(3) = STATE_ID_CHK_VT;
        gm_set_u32(R(30) + 1036, R(3));
        R(4) = R(29) + 4;
        R(3) = LD_STATE_FCT_VT;
        gm_set_u32(R(30) + 1040, R(3));
        R(5) = R(29) + 8;
        R(3) = LD_STATE_VT;
        gm_set_u32(R(30) + 1044, R(3));
        R(3) = R(29) + 24;
        R(6) = DSTATEBASE_C_MNOSTATE;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1052, R(31));
        BL(0x80835AD0u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(3) = R(30) + 1152;
        R(4) = LD_STATE_MGR_VT_6B38;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80835AE4u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x80835B10: sFState_c<daLiftDokan_c>'s destructor (this, flags; vtable 0x80966BB0) (by use) */
static void ld_state_dtor(GM_CTX) {
    I2_FN(0x80835B10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80835B38u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80835B50: sFStateFct_c<daLiftDokan_c>'s destructor (this, flags; vtable 0x80966B98) (by use) */
static void ld_stateFct_dtor(GM_CTX) {
    I2_FN(0x80835B50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80835B78u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80835B90: dStateMgr_c<daLiftDokan_c>'s destructor (this, flags; vtable 0x80966B68) (by use) */
static void ld_stateMgr_dtor_5b90(GM_CTX) {
    I2_FN(0x80835B90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80835BC4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80835BD4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80835BF0: dStateMgr_c<daLiftDokan_c>'s destructor (this, flags; vtable 0x80966B38) (by use) */
static void ld_stateMgr_dtor_5bf0(GM_CTX) {
    I2_FN(0x80835BF0u);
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
            BL(0x80835C28u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80835C38u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80835C60: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ld_createModel_5c60(GM_CTX) {
    I2_FN(0x80835C60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, LD_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80835CA4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 56;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 80;
    R(3) = R(3) + 4;
    BL(0x80835CBCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1004, R(3));
    NV_R(31, R(31) + 48);
    NV_R(30, R(28) + 1008);
    NV_R(29, R(28) + 1032);
    for (;;) {
        R(4) = gm_u32(R(31) + 0);
        R(3) = R(28) + 1004;
        BL(0x80835CD8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = R(28) + 976;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x80835CF8u, hle_fn_8016A3A0);
        R(3) = R(30);
        BL(0x80835D00u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(30, R(30) + 12);
        NV_R(31, R(31) + 4);
        if (CMPU(R(30), R(29)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(28) + 976;
    BL(0x80835D18u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80835D40: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, applyRotationY__4mMtxFPs; fields + 172, + 176, + 180, + 258 (by use) */
static void ld_calcModel_5d40(GM_CTX) {
    I2_FN(0x80835D40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_16_87E4);
    NV_R(31, R(3) + 1008);
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(4, R(3) + AC_POS_X);
    FS(2, F(1) - F(0));
    LFS(3, R(3) + AC_POS_Z);
    FS(1, F(4) + F(0));
    STFS(sp + 20, 3);
    R(3) = R(3) + 124;
    STFS(sp + 16, 2);
    STFS(sp + 12, 1);
    BL(0x80835D8Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31);
    R(4) = R(30) + 124;
    BL(0x80835D98u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31);
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80835DA4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80835DB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80940000u;
    LFS(2, sp + 16);
    LFS(0, F_192);
    NV_R(31, R(30) + 1020);
    LFS(1, sp + 12);
    R(3) = R(30) + 124;
    FS(2, F(2) - F(0));
    LFS(3, sp + 20);
    STFS(sp + 16, 2);
    BL(0x80835DE0u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(30) + AC_ANGLE_Y));
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80835DF4u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31);
    R(4) = R(30) + 124;
    BL(0x80835E00u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31);
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80835E0Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80835E20u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80835E40: not read further (by use): no calls; fields + 172, + 176, + 1149 */
static void ld_35e40(GM_CTX) {
    R(0) = gm_u8(R(3) + 1149);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(3) + 172);
        STFS(R(3) + 1380, 0);
        return;
    }
    LFS(0, R(3) + 176);
    STFS(R(3) + 1380, 0);
}

/* 0x80835E70: not read further (by use): no calls; fields + 1124, + 1149, + 1380 */
static void ld_35e70(GM_CTX) {
    R(0) = gm_u8(R(3) + 1149);
    LFS(1, R(3) + 1124);
    LFS(0, R(3) + 1380);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(0, F(0) + F(1));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + 172, 0);
        return;
    }
    STFS(R(3) + 176, 0);
}

/* 0x80835EA0: not read further (by use): calls fn_800D7880; fields + 916 */
static void ld_35ea0(GM_CTX) {
    I2_FN(0x80835EA0u);
    R(0) = rotl32(R(4), 20) & 0xFu;
    CR0(ctx, R(0));
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = LD_SID_STILL;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80835ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(3) + 1032;
        BL(0x80835EE0u, hle_fn_800D7880);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LD_SID_MOVENORMAL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80835EFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80835F10: daLiftDokan_c::create (vtable 0x80966A58 + 0x8) */
static void ld_create(GM_CTX) {
    I2_FN(0x80835F10u);
    gptr sp = gm_frame_sp;
    R(5) = 3;
    NV_R(31, LD_RO_87E0);
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(3) = R(3) + 1032;
    NV_R(29, rotl32(R(30), 20) & 0xFu);
    R(6) = rotl32(R(30), 16) & 0xFu;
    R(4) = R(29);
    R(7) = rotl32(R(30), 12) & 0xFu;
    R(8) = rotl32(R(30), 24) & 0x3u;
    BL(0x80835F5Cu, hle_fn_800D77D0);
    R(3) = R(28);
    BL(0x80835F64u, hle_fn_2_C8690);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(29));
    LFS(6, R(31) + 4);
    R(3) = R(28);
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(31) + 40); FU(5) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(29));
    FS(2, F(0) - F(5));
    LFS(0, R(31) + 16);
    gm_set_u32(sp + 16, R(0));
    LFS(3, R(31) + 12);
    FS(4, F(0) * F(2));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    LFS(0, R(31) + 24);
    FS(1, F(1) - F(5));
    LFS(2, R(31) + 20);
    FS(3, F(3) + F(4));
    STFS(R(28) + 800, 6);
    FS(1, F(6) * F(1));
    STFS(R(28) + 804, 3);
    FS(0, F(0) + F(1));
    STFS(R(28) + 792, 2);
    STFS(R(28) + 796, 0);
    BL(0x80835FC8u, hle_fn_2_C84B0);
    LFS(1, R(31) + 28);
    R(4) = R(28);
    LFS(3, R(31) + 32);
    R(3) = R(28) + 1152;
    FU(2) = FU(1);
    LFS(4, R(31) + 36);
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    BL(0x80835FFCu, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = 1;
    gm_set_u32(R(28) + 1360, R(0));
    R(3) = R(28) + 1152;
    BL(0x8083600Cu, hle_entry__9dBg_ctr_cFv);
    R(3) = R(28);
    R(4) = R(30);
    BL(0x80836018u, hle_fn_2_C86F0);
    R(3) = R(28);
    BL(0x80836020u, hle_fn_2_C86C0);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80836050: daLiftDokan_c::execute (vtable 0x80966A58 + 0x20) */
static void ld_execute(GM_CTX) {
    I2_FN(0x80836050u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8083606Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80836090u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1152;
        BL(0x80836098u, hle_calc__9dBg_ctr_cFv);
        R(3) = 1;
    }
}

/* 0x808360B0: daLiftDokan_c::draw (vtable 0x80966A58 + 0x2C) */
static void ld_draw(GM_CTX) {
    I2_FN(0x808360B0u);
    BL(0x808360C0u, hle_fn_2_C8590);
    R(3) = 1;
}

/* 0x808360E0: daLiftDokan_c::doDelete (vtable 0x80966A58 + 0x14) */
static void ld_doDelete(GM_CTX) {
    I2_FN(0x808360E0u);
    R(3) = R(3) + 1152;
    BL(0x808360F4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80836110: daLiftDokan_c::initializeState_Still (its StateID's, sinit) */
static void ld_initializeState_Still(GM_CTX) {
    return;
}

/* 0x80836120: daLiftDokan_c::finalizeState_Still (its StateID's, sinit) */
static void ld_finalizeState_Still(GM_CTX) {
    return;
}

/* 0x80836130: daLiftDokan_c::executeState_Still (its StateID's, sinit) */
static void ld_executeState_Still(GM_CTX) {
    return;
}

/* 0x80836140: daLiftDokan_c::initializeState_MoveNormal (its StateID's, sinit) */
static void ld_initializeState_MoveNormal(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
}

/* 0x80836150: daLiftDokan_c::finalizeState_MoveNormal (its StateID's, sinit) */
static void ld_finalizeState_MoveNormal(GM_CTX) {
    return;
}

/* 0x80836160: daLiftDokan_c::executeState_MoveNormal (its StateID's, sinit) */
static void ld_executeState_MoveNormal(GM_CTX) {
    I2_FN(0x80836160u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1032;
    BL(0x8083617Cu, hle_fn_800D7820);
    R(3) = R(31);
    BL(0x80836184u, hle_fn_2_C86C0);
    R(3) = 0x80940000u;
    LFS(1, R(31) + 1128);
    LFS(0, F_4096);
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    R(0) = R(3) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x808361C0: not read further (by use): no calls */
static void ld_361c0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808361E0: not read further (by use): no calls */
static void ld_361e0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80836200: not read further (by use): no calls */
static void ld_36200(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80836210: not read further (by use): no calls */
static void ld_36210(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80836220: not read further (by use): no calls */
static void ld_36220(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80836230: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void ld_stateFct_build(GM_CTX) {
    I2_FN(0x80836230u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80836260u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80836290: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void ld_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x808362A0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void ld_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808362C0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void ld_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808362E0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void ld_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80836300: not read further (by use): no calls */
static void ld_36300(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80836310: not read further (by use): no calls */
static void ld_36310(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80836320: daLiftDokan_c::dtor (vtable 0x80966A58 + 0x48) */
static void ld_dtor(GM_CTX) {
    I2_FN(0x80836320u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 1152;
    BL(0x80836350u, hle___dt__9dBg_ctr_cFv);
    { uint32_t a_ = R(30); R(0) = a_ + 0x408u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80836370u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
    }
    R(3) = R(30) + 1008;
    R(4) = D_8016A340;
    R(5) = 12;
    R(6) = 2;
    BL(0x80836388u, __destroy_arr_802DCA98);
    R(3) = R(30) + 976;
    R(4) = -1;
    BL(0x80836394u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(30);
    R(4) = 0;
    BL(0x808363A0u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808363B0u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808363D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ld_sinit(GM_CTX) {
    I2_FN(0x808363D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, LD_PROFILE);
    R(3) = R(29) + 592;
    NV_R(27, gm_u32(R(29) + 592));
    R(6) = R(29) + 604;
    R(5) = R(29) + 616;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LD_BSS_B060);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 664;
    R(10) = gm_u32(R(29) + 604);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 616);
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
    BL(0x80836454u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, LD_DATA_6CD4);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80830000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 26000;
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
    BL(0x808364BCu, __register_global_object_8076D820);
    R(3) = R(29) + 628;
    R(6) = R(29) + 640;
    R(5) = R(29) + 652;
    NV_R(27, gm_u32(R(29) + 628));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 696;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 640);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 652);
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
    BL(0x8083651Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 26000;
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
    BL(0x80836578u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x80836710: the profile's build (LIFT_DOWN_ON): new daLiftDownOn_c, its constructor inlined (the vtable 0x80966D90) */
static void ldo_build(GM_CTX) {
    I2_FN(0x80836710u);
    R(3) = 1264;
    BL(0x80836728u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80836738u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 988;
        R(4) = D_80307910;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8083674Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1216;
        R(4) = LDO_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80836760u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1244, R(0));
        R(3) = R(31) + 1248;
        BL(0x80836770u, hle_fn_8016A2F0);
    }
    R(3) = R(31);
}

/* 0x80836790: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ldo_createModel_6790(GM_CTX) {
    I2_FN(0x80836790u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(4));
    R(4) = -1;
    NV_R(30, R(3));
    R(3) = R(3) + 1216;
    R(5) = gm_u32(R(5) + 31816);
    BL(0x808367C8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = LDO_DATA_6D5C;
    R(4) = LDO_DATA_6D7C;
    R(3) = R(3) + 4;
    BL(0x808367E8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1244, R(3));
    R(4) = R(31);
    R(3) = R(30) + 1244;
    BL(0x808367F8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1248;
    R(4) = sp + 8;
    R(5) = R(30) + 1216;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80836818u, hle_fn_8016A3A0);
    R(3) = R(30) + 1248;
    BL(0x80836820u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1216;
    BL(0x80836828u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80836840: daLiftDownOn_c::create (vtable 0x80966D90 + 0x8) */
static void ldo_create(GM_CTX) {
    I2_FN(0x80836840u);
    gptr sp = gm_frame_sp;
    R(4) = 0x43300000u;
    NV_R(31, LDO_RO_8818);
    LFS(0, R(31) + 24);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(sp + 48, R(4));
    R(0) = R(0) & 0x3u;
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    gm_set_u32(sp + 56, R(4));
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0;
    }
    R(3) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(0) = R(31) + 0;
    NV_R(30, R(0) + R(3));
    R(4) = gm_u32(R(30) + 0);
    R(3) = R(29);
    BL(0x808368ACu, hle_fn_2_C8FE0);
    R(4) = gm_u8(R(30) + 4);
    R(0) = 9;
    gm_set_u32(sp + 52, R(4));
    R(3) = sp + 20;
    LFS(7, R(31) + 32);
    gm_set_u32(sp + 60, R(0));
    { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
    { uint32_t ea_ = (R(31) + 64); FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 52, R(4));
    FS(9, F(1) - F(4));
    LFS(8, R(31) + 28);
    FS(2, F(0) - F(4));
    gm_set_u32(sp + 60, R(0));
    { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
    FS(10, F(8) * F(2));
    LFS(2, R(31) + 48);
    FS(3, F(1) - F(4));
    LFS(6, R(31) + 36);
    FS(1, F(0) - F(4));
    LFS(5, R(31) + 40);
    FS(3, F(2) * F(3));
    LFS(0, R(31) + 52);
    LFS(4, R(31) + 44);
    FS(8, F(8) * F(9));
    FS(2, F(0) * F(1));
    LFS(1, R(31) + 56);
    STFS(R(29) + 800, 7);
    FU(0) = FU(10) ^ 0x8000000000000000ull;
    STFS(R(29) + 804, 6);
    STFS(R(29) + 792, 5);
    STFS(R(29) + 796, 4);
    STFS(R(29) + 208, 3);
    STFS(R(29) + 212, 2);
    STFS(R(29) + 216, 1);
    STFS(sp + 20, 1);
    STFS(sp + 24, 1);
    STFS(sp + 28, 8);
    STFS(sp + 32, 0);
    BL(0x80836950u, fn_800454C0);
    LFS(0, R(29) + AC_SCALE_X);
    R(4) = R(29);
    STFS(sp + 8, 0);
    R(3) = R(29) + 988;
    R(5) = sp + 20;
    R(8) = sp + 8;
    LFS(0, R(29) + AC_SCALE_Y);
    R(6) = 3;
    STFS(sp + 12, 0);
    LFS(0, R(29) + AC_SCALE_Z);
    STFS(sp + 16, 0);
    R(7) = gm_u8(R(29) + 911);
    BL(0x80836984u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(29);
    BL(0x8083698Cu, fn_800454F0);
    R(3) = R(29) + 988;
    BL(0x80836994u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(29);
    BL(0x8083699Cu, fn_80042B40);
}

/* 0x808369C0: daLiftDownOn_c::execute (vtable 0x80966D90 + 0x20) */
static void ldo_execute(GM_CTX) {
    I2_FN(0x808369C0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x808369DCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80836A00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80836A08u, fn_80045450);
    }
}

/* 0x80836A20: daLiftDownOn_c::draw (vtable 0x80966D90 + 0x2C) */
static void ldo_draw(GM_CTX) {
    I2_FN(0x80836A20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x80836A40u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    R(3) = sp + 24;
    LFS(2, sp + 12);
    LFS(3, sp + 16);
    BL(0x80836A54u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1248;
    R(4) = sp + 24;
    BL(0x80836A60u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1248;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80836A6Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1248);
    R(3) = R(31) + 1248;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80836A80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 76));
    R(3) = 1;
}

/* 0x80836AA0: daLiftDownOn_c::dtor (vtable 0x80966D90 + 0x48) */
static void ldo_dtor(GM_CTX) {
    I2_FN(0x80836AA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 1248;
    BL(0x80836AD0u, hle_fn_8016A340);
    R(3) = R(30) + 1216;
    R(4) = -1;
    BL(0x80836ADCu, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 988;
        R(4) = -1;
        BL(0x80836AF0u, hle___dt__9dBg_ctr_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80836B04u, __dt__13dActorState_cFv_800671B0);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80836B14u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80836B30: the profile's build (LIFT_DOWN_ON_NORMAL): new daLiftDownOnNormal_c, its constructor inlined (the vtable 0x80966EC8) */
static void ldon_build(GM_CTX) {
    I2_FN(0x80836B30u);
    R(3) = 1576;
    BL(0x80836B50u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80836B60u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 988;
        R(4) = LDON_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80836B74u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, R(30) + 1020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1016, R(31));
        R(3) = R(29);
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x80836BA0u, __construct_array_802DC9A0);
        R(3) = R(29) + 204;
        R(6) = 44;
        R(4) = FN_LDON_36C20;
        R(5) = D_80166A70;
        R(7) = 3;
        BL(0x80836BC0u, __construct_array_802DC9A0);
        R(3) = R(30) + 1356;
        BL(0x80836BC8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1420);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1420, R(3));
        R(3) = R(29) + 12;
        gm_set_u32(R(30) + 1424, R(31));
        gm_set_u32(R(30) + 1428, R(31));
        BL(0x80836BE8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 0, R(3));
        R(3) = R(30) + 1476;
        gm_set_u32(R(29) + 40, R(31));
        BL(0x80836C00u, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(30);
}

/* 0x80836C20: not read further (by use): calls __ct__12mAllocator_cFv */
static void ldon_36c20(GM_CTX) {
    I2_FN(0x80836C20u);
    R(4) = D_803295D8;
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + FB_PARAM, R(31));
    gm_set_u32(R(3) + FB_PROF_NAME, R(31));
    R(3) = R(3) + 12;
    BL(0x80836C58u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(30) + 40, R(31));
    R(3) = D_80329548;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(30);
}

/* 0x80836C90: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, fn_800C0010, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ldon_createModel_6c90(GM_CTX) {
    I2_FN(0x80836C90u);
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    FU(31) = FU(3);
    FU(30) = FU(2);
    FU(29) = FU(1);
    NV_R(31, R(3));
    R(3) = R(3) + 988;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80836CD8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    FU(1) = FU(29);
    R(3) = R(31) + 1016;
    FU(2) = FU(30);
    R(4) = R(31) + 988;
    FU(3) = FU(31);
    BL(0x80836CF0u, fn_800C0010);
    R(3) = R(31) + 988;
    BL(0x80836CF8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80836D20: not read further (by use): calls fn_800C0210; fields + 916 */
static void ldon_36d20(GM_CTX) {
    I2_FN(0x80836D20u);
    NV_R(31, LDON_RO_8860);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80836D54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_8035404C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80836D6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 0);
        R(3) = R(30) + 1016;
        BL(0x80836DD4u, fn_800C0210);
        return;
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80836D98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_8035408C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80836DB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 4);
        R(3) = R(30) + 1016;
        BL(0x80836DD4u, fn_800C0210);
        return;
    }
    LFS(1, R(31) + 8);
    R(3) = R(30) + 1016;
    BL(0x80836DD4u, fn_800C0210);
}

/* 0x80836DF0: not read further (by use): no calls */
static void ldon_36df0(GM_CTX) {
    if (CMPU(R(5), 0x10u) >= 0) {
        R(3) = 1;
        return;
    }
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(5) = R(4) + R(0);
    R(0) = R(5) + 3;
    R(0) = R(0) - R(4);
    R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
    ctx->ctr = R(0);
    if (CMPU(R(4), R(5)) < 0) {
        for (;;) {
            R(0) = gm_u32(R(4) + 0);
            if (CMPS(R(3), R(0)) == 0) {
                R(3) = 1;
                return;
            }
            R(4) = R(4) + 4;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(3) = 0;
}

/* 0x80836E60: not read further (by use): calls ldon_36df0, ldon_36e60, search__7fBase_cFUi; fields + 0, + 96, + 10872 */
static void ldon_36e60(GM_CTX) {
    I2_FN(0x80836E60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 32;
        R(3) = R(29);
        return;
    }
    R(0) = ld16(base, (R(3) + 8));
    NV_R(30, 0);
    if (CMPU(R(0), 0x19Bu) == 0) {
        NV_R(30, R(3) + 1120);
    } else {
        if (CMPU(R(0), 0x1A1u) == 0) {
            NV_R(30, R(3) + 1228);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        NV_R(31, gm_u32(R(3) + 0));
        R(4) = R(28);
        R(5) = R(29);
        R(3) = R(31);
        BL(0x80836EC8u, hle_fn_2_C9640);
        if (CMPS(R(3), 0) != 0) {
            R(11) = sp + 32;
            R(3) = R(29);
            return;
        }
        R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
        NV_R(29, R(29) + 1);
        gm_set_u32(R(28) + R(0), R(31));
        NV_R(30, gm_u32(R(30) + 12));
        for (;;) {
            if (CMPS(R(30), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(30) + 4);
            R(4) = R(28);
            R(5) = R(29);
            BL(0x80836EF4u, hle_fn_2_C96B0);
            NV_R(29, R(3));
            NV_R(30, gm_u32(R(30) + 108));
        }
        R(11) = sp + 32;
        R(3) = R(29);
        return;
    }
    R(0) = gm_u8(R(3) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(27) + FB_VTABLE);
        R(3) = R(27);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80836F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (int8_t)R(0);
        if (CMPU(R(0), 0x4u) >= 0) {
            R(11) = sp + 32;
            R(3) = R(29);
            return;
        }
        NV_R(31, gm_u32(R(27) + 0));
        R(4) = R(28);
        R(5) = R(29);
        R(3) = R(31);
        BL(0x80836F4Cu, hle_fn_2_C9640);
        if (CMPS(R(3), 0) != 0) {
            R(11) = sp + 32;
            R(3) = R(29);
            return;
        }
        R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
        NV_R(29, R(29) + 1);
        gm_set_u32(R(28) + R(0), R(31));
        R(3) = gm_u32(R(27) + 10872);
        BL(0x80836F68u, hle_search__7fBase_cFUi);
        R(4) = R(28);
        R(5) = R(29);
        BL(0x80836F74u, hle_fn_2_C96B0);
        NV_R(29, R(3));
        R(11) = sp + 32;
        R(3) = R(29);
        return;
    }
    if (CMPU(R(0), 0x3u) == 0) {
        NV_R(31, gm_u32(R(3) + 0));
        R(4) = R(28);
        R(5) = R(29);
        R(3) = R(31);
        BL(0x80836F98u, hle_fn_2_C9640);
        if (CMPS(R(3), 0) == 0) {
            R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
            NV_R(29, R(29) + 1);
            gm_set_u32(R(28) + R(0), R(31));
        }
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x80836FD0: not read further (by use): calls fn_8013AAA0, ldon_36e60; fields + 1492 */
static void ldon_36fd0(GM_CTX) {
    I2_FN(0x80836FD0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, gm_u32(R(3) + 1492));
    for (;;) {
        if (CMPS(R(29), 0) == 0) break;
        GM_LOOP();
        NV_R(31, gm_u32(R(29) + 4));
        R(0) = gm_u8(R(31) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_16 = 0;
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x8083700Cu, hle_fn_8013AAA0);
            if (CMPS(R(3), 0) != 0) skip_16 = 1;
        }
        if (!skip_16) {
            R(3) = R(31);
            R(5) = R(30);
            R(4) = sp + 8;
            BL(0x80837024u, hle_fn_2_C96B0);
            NV_R(30, R(3));
        }
        NV_R(29, gm_u32(R(29) + 12));
    }
    R(3) = R(30);
}

/* 0x80837060: daLiftDownOnNormal_c::create (vtable 0x80966EC8 + 0x8) */
static void ldon_create(GM_CTX) {
    I2_FN(0x80837060u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, LDON_RO_8860);
    NV_R(30, R(3));
    LFS(5, R(31) + 20);
    R(4) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(sp + 8, R(0));
    R(4) = R(4) & 0xFu;
    LFS(6, R(31) + 12);
    gm_set_u32(sp + 12, R(4));
    { uint32_t ea_ = (R(31) + 40); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(2, R(31) + 8);
    FS(3, F(0) - F(1));
    LFS(1, R(31) + 16);
    LFS(4, R(31) + 24);
    LFS(0, R(31) + 28);
    FS(31, F(6) * F(3));
    STFS(R(3) + 800, 1);
    LFS(3, R(31) + 0);
    STFS(R(3) + 1572, 31);
    FS(0, F(0) * F(31));
    STFS(R(3) + 804, 5);
    FS(1, F(0) - F(6));
    STFS(R(3) + 792, 4);
    STFS(R(3) + 796, 6);
    STFS(R(3) + 208, 0);
    STFS(R(3) + 212, 5);
    STFS(R(3) + 216, 2);
    BL(0x808370F4u, hle_fn_2_C94E0);
    LFS(1, R(31) + 8);
    R(3) = 0x80430000u;
    LFS(0, R(31) + 32);
    R(4) = R(30);
    R(0) = gm_u8(D_80429D28);
    FU(2) = FU(1);
    FU(3) = FU(1);
    gm_set_u8(R(30) + 1550, (uint8_t)R(0));
    FS(4, F(0) + F(31));
    LFS(5, R(31) + 36);
    R(3) = R(30) + 1476;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    BL(0x80837130u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = 4;
    gm_set_u32(R(30) + 1536, R(0));
    R(3) = R(30) + 1476;
    BL(0x80837140u, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(30);
    BL(0x80837148u, fn_80042B40);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80837154u, hle_fn_2_C9570);
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(31);
}

/* 0x80837180: daLiftDownOnNormal_c::execute (vtable 0x80966EC8 + 0x20) */
static void ldon_execute(GM_CTX) {
    I2_FN(0x80837180u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8083719Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(3) = R(31);
        BL(0x808371B4u, hle_fn_2_C9820);
        gm_set_u8(R(31) + 986, (uint8_t)R(3));
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808371CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x808371D4u, hle_fn_2_C9570);
        R(12) = gm_u32(R(31) + 1476);
        R(3) = R(31) + 1476;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x808371E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80837200: daLiftDownOnNormal_c::draw (vtable 0x80966EC8 + 0x2C) */
static void ldon_draw(GM_CTX) {
    I2_FN(0x80837200u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x80837220u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    R(3) = R(31) + 124;
    LFS(2, sp + 12);
    LFS(3, sp + 16);
    BL(0x80837234u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1016;
    R(4) = R(31) + 124;
    BL(0x80837240u, fn_800C01A0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80837260: daLiftDownOnNormal_c::doDelete (vtable 0x80966EC8 + 0x14) */
static void ldon_doDelete(GM_CTX) {
    I2_FN(0x80837260u);
    R(3) = R(3) + 1476;
    BL(0x80837274u, fn_800DAED0);
    R(3) = 1;
}

/* 0x80837290: daLiftDownOnNormal_c::dtor (vtable 0x80966EC8 + 0x48) */
static void ldon_dtor(GM_CTX) {
    I2_FN(0x80837290u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x5C4u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808372C8u, __dt__13BasicColliderFv_800DAE00);
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x3F8u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 404;
        R(4) = -1;
        BL(0x808372DCu, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(31) + 340;
        R(4) = -1;
        BL(0x808372E8u, hle___dt__Q23m3d5mdl_cFv);
        { uint32_t a_ = R(31); R(31) = a_ + 0x4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 204;
            R(4) = D_80166A70;
            R(5) = 44;
            R(6) = 3;
            BL(0x80837308u, __destroy_arr_802DCA98);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = D_80169D20;
                R(5) = 64;
                R(6) = 3;
                BL(0x80837328u, __destroy_arr_802DCA98);
            }
        }
    }
    R(3) = R(29) + 988;
    R(4) = -1;
    BL(0x80837334u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x80837348u, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80837358u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80837380: the profile's build (AC_LIFT_FALL): new daLiftFall_c, its constructor inlined (the vtable 0x80967010) */
static void lif_build(GM_CTX) {
    I2_FN(0x80837380u);
    R(3) = 1432;
    BL(0x808373A0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808373B0u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        NV_R(29, R(30) + 980);
        R(3) = LIF_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x808373D0u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 28, R(31));
        R(3) = R(29) + 32;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x808373F4u, __construct_array_802DC9A0);
        R(3) = R(30) + 1288;
        BL(0x808373FCu, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(30);
}

/* 0x80837420: daLiftFall_c::create (vtable 0x80967010 + 0x8) */
static void lif_create(GM_CTX) {
    I2_FN(0x80837420u);
    gptr sp = gm_frame_sp;
    NV_R(31, LIF_RO_8890);
    NV_R(30, R(3));
    R(3) = R(3) + AC_SCALE_X;
    R(4) = R(30) + AC_POS_Z;
    BL(0x80837458u, fn_800437D0);
    R(4) = gm_u32(R(30) + FB_PARAM);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 24, R(0));
    R(3) = R(4) & 0xFu;
    R(0) = rotl32(R(4), 28) & 0xFu;
    CR0(ctx, R(0));
    NV_R(29, R(3) + 1);
    { uint32_t ea_ = (R(31) + 32); FU(1) = ld64(base, ea_); }
    R(0) = rotl32(R(29), 3) & 0xFFFFFFF8u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    if (CR_BIT(ctx, 2)) {
        FU(1) = FU(31) ^ 0x8000000000000000ull;
        LFS(0, R(31) + 8);
        STFS(sp + 12, 0);
        STFS(sp + 8, 1);
        STFS(sp + 16, 0);
    } else {
        LFS(0, R(31) + 8);
        LFS(1, R(31) + 12);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
    }
    R(0) = rotl32(R(4), 12) & 0xFu;
    R(4) = 0;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_17 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = 1;
        skip_17 = 1;
    }
    if (!skip_17) {
        if (CMPU(R(0), 0x2u) == 0) {
            R(4) = 4;
            skip_17 = 1;
        }
        if (!skip_17) {
            if (CMPU(R(0), 0x3u) == 0) {
                R(4) = 5;
            }
        }
    }
    LFS(2, sp + 8);
    R(0) = 0;
    LFS(1, sp + 12);
    R(3) = R(30) + 980;
    LFS(0, sp + 16);
    gm_set_u32(R(30) + 1280, R(29));
    STFS(R(30) + 1228, 2);
    STFS(R(30) + 1232, 1);
    STFS(R(30) + 1236, 0);
    gm_set_u32(R(30) + 1284, R(4));
    st16(base, (R(30) + 1264), R(0));
    st16(base, (R(30) + 1266), R(0));
    st16(base, (R(30) + 1268), R(0));
    BL(0x80837520u, fn_800C06C0);
    R(3) = 0x43300000u;
    gm_set_u32(sp + 36, R(29));
    R(4) = rotl32(R(29), 4) & 0xFFFFFFF0u;
    { uint32_t ea_ = (R(31) + 32); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 32, R(3));
    R(0) = R(29) & 0x1u;
    CR0(ctx, R(0));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(4));
    FS(1, F(0) - F(3));
    LFS(0, R(31) + 16);
    gm_set_u32(sp + 24, R(3));
    FS(0, F(0) * F(1));
    { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
    FS(1, F(2) - F(3));
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + 1396, 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + FB_PARAM);
        R(0) = rotl32(R(0), 28) & 0xFu;
        if (CMPU(R(0), 0x1u) != 0) {
            LFS(1, R(30) + AC_POS_X);
            LFS(0, R(31) + 20);
            FS(0, F(1) + F(0));
            STFS(R(30) + AC_POS_X, 0);
        }
    }
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = 0x80430000u;
    R(3) = gm_u8(R(3) - 25304);
    R(0) = rotl32(R(0), 28) & 0xFu;
    CR0(ctx, R(0));
    gm_set_u8(R(30) + 1362, (uint8_t)R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 24);
        R(3) = 0x80430000u;
        LFS(1, R(31) + 8);
        R(4) = R(30);
        FS(4, F(0) + F(31));
        LFS(3, F_8);
        FU(2) = FU(1);
        R(3) = R(30) + 1288;
        R(5) = 0;
        R(6) = 1;
        FU(5) = FU(4) ^ 0x8000000000000000ull;
        R(7) = 0;
        BL(0x808375D0u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    } else {
        LFS(2, R(30) + 1396);
        R(3) = 0x80430000u;
        LFS(0, R(31) + 20);
        R(4) = R(30);
        LFS(3, F_8);
        R(3) = R(30) + 1288;
        FS(4, F(2) - F(0));
        LFS(1, R(31) + 8);
        LFS(0, R(31) + 24);
        R(5) = 0;
        FU(2) = FU(1);
        LFS(5, R(31) + 28);
        FS(4, F(0) + F(4));
        R(6) = 1;
        R(7) = 0;
        BL(0x80837614u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    }
    R(3) = R(30) + 1288;
    BL(0x8083761Cu, addToList__13BasicColliderFv_800DAE80);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = LIF_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80837638u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 1396);
    R(3) = R(30) + 980;
    R(4) = R(30) + AC_POS_X;
    BL(0x80837648u, fn_800C0750);
    LFS(0, R(31) + 8);
    R(0) = gm_u32(R(30) + FB_PARAM);
    STFS(R(30) + 800, 0);
    NV_R(31, rotl32(R(0), 24) & 0xFu);
    STFS(R(30) + 804, 0);
    BL(0x80837660u, hle_getEntryNum__9daPyMng_cFv);
    R(0) = R(31) + 1;
    if (CMPU(R(3), R(0)) < 0) {
        R(3) = R(30);
        BL(0x80837674u, hle_Delete__7fBase_cFv);
    }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x808376A0: daLiftFall_c::execute (vtable 0x80967010 + 0x20) */
static void lif_execute(GM_CTX) {
    I2_FN(0x808376A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808376C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1288);
    R(3) = R(31) + 1288;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808376DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x808376E8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    LFS(1, R(31) + 1396);
    R(3) = R(31) + 980;
    R(4) = R(31) + AC_POS_X;
    BL(0x808376F8u, fn_800C0750);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(0) = rotl32(R(0), 28) & 0xFu;
    if (CMPU(R(0), 0x1u) == 0) {
        R(5) = 0x80940000u;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        LFS(2, R(31) + 1396);
        R(4) = 0x80940000u;
        LFS(0, F_0_5_88A0);
        R(3) = R(31);
        LFS(1, R(31) + AC_POS_X);
        FS(3, F(0) * F(2));
        LFS(0, F_8_88A4);
        R(12) = gm_u32(R(12) + 224);
        FS(0, F(1) - F(0));
        FS(1, F(3) + F(0));
        ctx->ctr = R(12);
        { ctx->lr = 0x80837740u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80837760: daLiftFall_c::draw (vtable 0x80967010 + 0x2C) */
static void lif_draw(GM_CTX) {
    I2_FN(0x80837760u);
    R(3) = R(3) + 980;
    BL(0x80837774u, fn_800C07B0);
    R(3) = 1;
}

/* 0x80837790: daLiftFall_c::doDelete (vtable 0x80967010 + 0x14) */
static void lif_doDelete(GM_CTX) {
    I2_FN(0x80837790u);
    R(3) = R(3) + 1288;
    BL(0x808377A4u, fn_800DAED0);
    R(3) = 1;
}

/* 0x808377C0: not read further (by use): calls fn_8012DBE0, fn_8011EE80, getEntryNum__9daPyMng_cFv; fields + 4, + 1304 */
static void lif_377c0(GM_CTX) {
    I2_FN(0x808377C0u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + 1304));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 4);
        R(0) = gm_u8(R(3) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_18 = 0;
        if (CR_BIT(ctx, 2)) {
            NV_R(30, R(30) + 1);
            BL(0x80837800u, hle_fn_8012DBE0);
            if (CMPS(R(3), 0) == 0) {
                skip_18 = 1;
            }
            if (!skip_18) {
                NV_R(30, R(30) + 1);
                skip_18 = 1;
            }
        }
        if (!skip_18) {
            if (CMPU(R(0), 0x2u) == 0) {
                R(0) = gm_u32(R(3) + 5412);
                if (CMPS(R(0), 0) == 0) {
                    skip_18 = 1;
                }
                if (!skip_18) {
                    NV_R(30, R(30) + 1);
                    skip_18 = 1;
                }
            }
            if (!skip_18) {
                R(0) = ld16(base, (R(3) + 8));
                if (CMPU(R(0), 0x19Bu) == 0) {
                    R(4) = 0;
                    BL(0x80837840u, fn_8011EE80);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(30, R(30) + 1);
                    }
                }
            }
        }
        NV_R(31, gm_u32(R(31) + 12));
    }
    R(0) = gm_u32(R(29) + FB_PARAM);
    NV_R(31, rotl32(R(0), 20) & 0xFu);
    BL(0x80837864u, hle_getEntryNum__9daPyMng_cFv);
    { uint32_t a_ = R(31); R(4) = 0x3u - a_; ctx->xer_ca = 0x3u >= a_; }
    R(0) = 1;
    R(3) = R(3) - R(4);
    if (CMPS(R(3), 1) >= 0) {
        R(0) = R(3);
    }
    if (CMPS(R(30), R(0)) >= 0) {
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x808378B0: daLiftFall_c::initializeState_Wait (its StateID's, sinit) */
static void lif_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x808378C0: daLiftFall_c::finalizeState_Wait (its StateID's, sinit) */
static void lif_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808378D0: daLiftFall_c::executeState_Wait (its StateID's, sinit) */
static void lif_executeState_Wait(GM_CTX) {
    I2_FN(0x808378D0u);
    NV_R(31, R(3));
    BL(0x808378E8u, hle_fn_2_CA010);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + FB_PARAM);
        R(0) = rotl32(R(0), 28) & 0xFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LIF_SID_FALL;
            ctx->ctr = R(12);
            { ctx->lr = 0x80837918u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LIF_SID_GURAGURA;
            ctx->ctr = R(12);
            { ctx->lr = 0x80837938u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80837950: daLiftFall_c::initializeState_Guragura (its StateID's, sinit) */
static void lif_initializeState_Guragura(GM_CTX) {
    LFS(2, R(3) + AC_POS_X);
    R(0) = 0;
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1412, 2);
    STFS(R(3) + 1416, 1);
    STFS(R(3) + 1420, 0);
    gm_set_u32(R(3) + 1408, R(0));
}

/* 0x80837980: daLiftFall_c::finalizeState_Guragura (its StateID's, sinit) */
static void lif_finalizeState_Guragura(GM_CTX) {
    return;
}

/* 0x80837990: daLiftFall_c::executeState_Guragura (its StateID's, sinit) */
static void lif_executeState_Guragura(GM_CTX) {
    I2_FN(0x80837990u);
    gptr sp = gm_frame_sp;
    R(4) = 0x55550000u;
    R(0) = R(4) + 21846;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1408);
    R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(5)) >> 32);
    R(0) = rotl32(R(3), 1) & 0x1u;
    R(0) = R(3) + R(0);
    R(0) = ((int32_t)R(0) * 3);
    R(0) = R(5) - R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80960000u;
        R(3) = R(4) + 28668;
        LFS(1, F_0_6FFC);
        LFS(0, R(3) + 4);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        BL(0x808379E4u, fn_800B2F50);
        LFS(2, sp + 8);
        LFS(0, R(31) + 1412);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_X, 0);
        BL(0x808379FCu, fn_800B2F50);
        LFS(2, sp + 12);
        LFS(0, R(31) + 1416);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_Y, 0);
    }
    R(4) = gm_u32(R(31) + 1408);
    R(3) = LIF_DATA_6FFC;
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(4), R(0)) >= 0) {
        LFS(2, R(31) + 1412);
        LFS(1, R(31) + 1416);
        R(3) = R(31) + 916;
        LFS(0, R(31) + 1420);
        R(4) = LIF_SID_FALL;
        STFS(R(31) + AC_POS_X, 2);
        STFS(R(31) + AC_POS_Y, 1);
        STFS(R(31) + AC_POS_Z, 0);
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80837A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = gm_u32(R(31) + 1408);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 1408, R(0));
}

/* 0x80837A80: daLiftFall_c::initializeState_Fall (its StateID's, sinit) */
static void lif_initializeState_Fall(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = LIF_RO_8890;
    LFS(2, R(4) + 8);
    R(0) = rotl32(R(0), 28) & 0xFu;
    CR0(ctx, R(0));
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(4) + 40);
        LFS(0, R(4) + 44);
        STFS(R(3) + 244, 2);
        STFS(R(3) + 248, 1);
        STFS(R(3) + 252, 2);
        STFS(R(3) + 276, 0);
        return;
    }
    R(4) = LIF_DATA_6FFC;
    LFS(0, R(4) + 16);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 244, 2);
    STFS(R(3) + 252, 2);
    LFS(0, R(4) + 12);
    STFS(R(3) + 276, 0);
}

/* 0x80837AF0: daLiftFall_c::finalizeState_Fall (its StateID's, sinit) */
static void lif_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x80837B00: daLiftFall_c::executeState_Fall (its StateID's, sinit) */
static void lif_executeState_Fall(GM_CTX) {
    I2_FN(0x80837B00u);
    NV_R(31, R(3));
    BL(0x80837B18u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80837B20u, hle_UpdateObjectPosBasedOnSpeedValues_real);
}

/* 0x80837B40: daLiftFall_c::dtor (vtable 0x80967010 + 0x48) */
static void lif_dtor(GM_CTX) {
    I2_FN(0x80837B40u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x508u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80837B78u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x3D4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 32;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 3;
            BL(0x80837B98u, __destroy_arr_802DCA98);
            R(3) = R(31);
            R(4) = -1;
            BL(0x80837BA4u, __dt__16dHeapAllocator_cFv_80069060);
        }
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x80837BB8u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x80837BC8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80837BF0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lif_sinit(GM_CTX) {
    I2_FN(0x80837BF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    NV_R(29, LIF_PROFILE);
    R(3) = R(29) + 260;
    NV_R(27, gm_u32(R(29) + 260));
    R(6) = R(29) + 272;
    R(5) = R(29) + 284;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LIF_BSS_B0E0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 368;
    R(10) = gm_u32(R(29) + 272);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 284);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 88, R(27));
    gm_set_u32(sp + 92, R(12));
    gm_set_u32(sp + 96, R(11));
    gm_set_u32(sp + 100, R(10));
    gm_set_u32(sp + 104, R(9));
    gm_set_u32(sp + 108, R(8));
    gm_set_u32(sp + 112, R(7));
    gm_set_u32(sp + 116, R(6));
    gm_set_u32(sp + 120, R(0));
    BL(0x80837C74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 112));
    NV_R(30, LIF_DATA_71B8);
    R(12) = gm_u32(sp + 116);
    NV_R(31, 0x80830000u);
    R(11) = gm_u32(sp + 120);
    R(4) = R(31) + 32432;
    R(10) = gm_u32(sp + 100);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 104);
    R(8) = gm_u32(sp + 108);
    R(7) = gm_u32(sp + 88);
    R(6) = gm_u32(sp + 92);
    R(0) = gm_u32(sp + 96);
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
    BL(0x80837CDCu, __register_global_object_8076D820);
    R(3) = R(29) + 296;
    R(6) = R(29) + 308;
    R(5) = R(29) + 320;
    NV_R(27, gm_u32(R(29) + 296));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 396;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 308);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 320);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 52, R(27));
    gm_set_u32(sp + 56, R(12));
    gm_set_u32(sp + 60, R(11));
    gm_set_u32(sp + 64, R(10));
    gm_set_u32(sp + 68, R(9));
    gm_set_u32(sp + 72, R(8));
    gm_set_u32(sp + 76, R(7));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(0));
    BL(0x80837D3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 76));
    R(12) = gm_u32(sp + 80);
    R(4) = R(31) + 32432;
    R(11) = gm_u32(sp + 84);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 64);
    R(9) = gm_u32(sp + 68);
    R(8) = gm_u32(sp + 72);
    R(7) = gm_u32(sp + 52);
    R(6) = gm_u32(sp + 56);
    R(0) = gm_u32(sp + 60);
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
    BL(0x80837D98u, __register_global_object_8076D820);
    R(3) = R(29) + 332;
    R(6) = R(29) + 344;
    R(5) = R(29) + 356;
    NV_R(27, gm_u32(R(29) + 332));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 344);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 356);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 16, R(27));
    gm_set_u32(sp + 20, R(12));
    gm_set_u32(sp + 24, R(11));
    gm_set_u32(sp + 28, R(10));
    gm_set_u32(sp + 32, R(9));
    gm_set_u32(sp + 36, R(8));
    gm_set_u32(sp + 40, R(7));
    gm_set_u32(sp + 44, R(6));
    gm_set_u32(sp + 48, R(0));
    BL(0x80837DF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 40));
    R(12) = gm_u32(sp + 44);
    R(4) = R(31) + 32432;
    R(11) = gm_u32(sp + 48);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 28);
    R(9) = gm_u32(sp + 32);
    R(8) = gm_u32(sp + 36);
    R(7) = gm_u32(sp + 16);
    R(6) = gm_u32(sp + 20);
    R(0) = gm_u32(sp + 24);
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
    BL(0x80837E54u, __register_global_object_8076D820);
    R(0) = gm_u8(R(28) + 192);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        R(4) = 0x80940000u;
        LFS(1, F_1_5);
        R(3) = R(29) + 12;
        LFS(0, F_3_88C4);
        R(0) = 1;
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(R(29) + 12, 1);
        STFS(R(3) + 4, 0);
        gm_set_u8(R(28) + 192, (uint8_t)R(0));
    }
    R(11) = sp + 160;
}

/* 0x80838030: the profile's build (LIFT_HURIKO): new daLiftHuriko_c, its constructor inlined (the vtable 0x809672A0) */
static void lh_build(GM_CTX) {
    I2_FN(0x80838030u);
    R(3) = 1360;
    BL(0x80838048u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80838058u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 980;
        R(4) = LH_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8083806Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1008, R(0));
        R(3) = R(31) + 1012;
        BL(0x8083807Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1024;
        BL(0x80838084u, hle_fn_8016A2F0);
        R(3) = R(31) + 1040;
        BL(0x8083808Cu, __ct__18StandOnTopColliderFv_800DB130);
        R(3) = R(31) + 1156;
        R(6) = 92;
        R(4) = FN_LH_380D0;
        R(5) = FN_LH_38100;
        R(7) = 2;
        BL(0x808380ACu, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x808380D0: not read further (by use): calls __ct__Q23m3d5mdl_cFv */
static void lh_380d0(GM_CTX) {
    I2_FN(0x808380D0u);
    NV_R(31, R(3));
    BL(0x808380E8u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31);
}

/* 0x80838100: not read further (by use): calls __dt__Q23m3d5mdl_cFv, __dl__FPv */
static void lh_38100(GM_CTX) {
    I2_FN(0x80838100u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        BL(0x8083812Cu, hle___dt__Q23m3d5mdl_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8083813Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80838160: not read further (by use): calls __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl, fn_8025C420, fn_8023CC90, GXInitTexObjWrapMode_801C7100, fn_8025C470, PSMTXScale_801C0C60 ..; fields + 4, + 64 */
static void lh_38160(GM_CTX) {
    I2_FN(0x80838160u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x808381B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(3) = sp + 72;
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31);
    } else {
        R(4) = 0;
    }
    R(5) = 0;
    BL(0x808381DCu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 72;
    R(4) = 0;
    BL(0x808381E8u, hle_fn_8025C420);
    gm_set_u32(sp + 16, R(3));
    R(3) = sp + 16;
    R(4) = 0;
    BL(0x808381F8u, hle_fn_8023CC90);
    R(4) = 1;
    R(5) = 1;
    BL(0x80838204u, GXInitTexObjWrapMode_801C7100);
    R(3) = sp + 72;
    R(4) = 0;
    BL(0x80838210u, hle_fn_8025C470);
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80940000u;
    LFS(2, F_1_88D8);
    R(3) = sp + 24;
    LFS(1, R(29) + 64);
    FU(3) = FU(2);
    BL(0x8083822Cu, PSMTXScale_801C0C60);
    R(3) = sp + 12;
    R(5) = sp + 24;
    R(4) = 0;
    BL(0x8083823Cu, hle_fn_8023CFA0);
}

/* 0x80838260: not read further (by use): calls GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv */
static void lh_38260(GM_CTX) {
    I2_FN(0x80838260u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80960000u;
    NV_R(31, R(4));
    R(4) = R(6) + 29180;
    NV_R(30, R(3));
    R(3) = R(5);
    BL(0x8083828Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30);
    R(5) = R(31);
    R(4) = sp + 8;
    R(6) = 37;
    R(7) = 1;
    R(8) = 0;
    BL(0x808382ACu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30);
    BL(0x808382B4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
}

/* 0x808382D0: not read further (by use): calls sqrt__Q23EGG7Math_f_Ff, fn_80237ED0, lh_38160; fields + 88 */
static void lh_382d0(GM_CTX) {
    I2_FN(0x808382D0u);
    LFS(3, R(4) + 0);
    LFS(2, R(4) + 4);
    LFS(0, R(4) + 8);
    NV_R(31, R(5));
    NV_R(30, R(3));
    STFS(R(3) + 76, 3);
    STFS(R(3) + 80, 2);
    STFS(R(3) + 84, 0);
    LFS(1, R(5) + 0);
    LFS(0, R(5) + 4);
    FS(1, F(1) + F(3));
    FS(2, F(0) + F(2));
    STFS(R(5) + 0, 1);
    FS(1, F(1) * F(1));
    FS(0, F(2) * F(2));
    STFS(R(5) + 4, 2);
    FS(1, F(1) + F(0));
    BL(0x80838334u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    R(3) = 0x80940000u;
    LFS(0, R(31) + 0);
    LFS(4, F_0_125);
    LFS(3, R(31) + 4);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FS(31, F(1) * F(4));
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    BL(0x80838354u, hle_fn_80237ED0);
    R(4) = 0x80940000u;
    st16(base, (R(30) + 88), R(3));
    LFS(0, F_1_88D8);
    R(3) = R(30);
    STFS(R(30) + 64, 31);
    STFS(R(30) + 68, 0);
    STFS(R(30) + 72, 0);
    BL(0x80838374u, hle_fn_2_CA9B0);
}

/* 0x808383A0: probably the model's matrix (setDrawMatrix / calcWorld); calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; fields + 0, + 76, + 80, + 84, + 88 (by use) */
static void lh_calcModel_83a0(GM_CTX) {
    I2_FN(0x808383A0u);
    gptr sp = gm_frame_sp;
    R(6) = sp + 10;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    st16(base, sp + 10, R(5));
    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80940000u);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x808383ECu, hle_CosFIdx__Q24nw4r4mathFf);
    st16(base, sp + 8, R(30));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 30496);
    FS(1, F(0) * F(1));
    BL(0x80838408u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(28) + 76);
    R(3) = sp + 16;
    LFS(0, R(28) + 80);
    FS(5, F(2) * F(31));
    LFS(2, R(29) + 0);
    FS(4, F(0) * F(1));
    LFS(0, R(29) + 4);
    LFS(3, R(29) + 8);
    FS(4, F(5) - F(4));
    FS(5, F(2) + F(4));
    STFS(R(29) + 0, 5);
    LFS(4, R(28) + 76);
    LFS(2, R(28) + 80);
    FS(4, F(4) * F(1));
    FS(2, F(2) * F(31));
    FU(1) = FU(5);
    FS(2, F(4) + F(2));
    FS(2, F(0) + F(2));
    STFS(R(29) + 4, 2);
    LFS(0, R(28) + 84);
    FS(3, F(3) + F(0));
    STFS(R(29) + 8, 3);
    R(0) = (int16_t)ld16(base, (R(28) + 88));
    NV_R(30, R(30) + R(0));
    BL(0x8083846Cu, PSMTXTrans_801C0BD0);
    st16(base, sp + 12, R(30));
    R(3) = sp + 16;
    R(4) = sp + 12;
    BL(0x8083847Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(28);
    R(4) = sp + 16;
    BL(0x80838488u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(28);
    R(4) = R(28) + 64;
    BL(0x80838494u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(28) + 0);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808384A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808384D0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, lh_38260 .. (by use) */
static void lh_createModel_84d0(GM_CTX) {
    I2_FN(0x808384D0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(4));
    R(4) = -1;
    NV_R(29, R(3));
    R(3) = R(3) + 980;
    R(5) = gm_u32(R(5) + 31816);
    BL(0x8083850Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = LH_DATA_727C;
    R(4) = LH_DATA_7294;
    R(3) = R(3) + 4;
    BL(0x8083852Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1008, R(3));
    R(3) = R(29) + 1008;
    R(4) = gm_u32(R(30) + 0);
    BL(0x8083853Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1012;
    R(4) = sp + 12;
    R(5) = R(29) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8083855Cu, hle_fn_8016A3A0);
    R(3) = R(29) + 1012;
    BL(0x80838564u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(4) = gm_u32(R(30) + 4);
    R(3) = R(29) + 1008;
    BL(0x80838570u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1024;
    R(4) = sp + 8;
    R(5) = R(29) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80838590u, hle_fn_8016A3A0);
    R(3) = R(29) + 1024;
    BL(0x80838598u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    NV_R(31, R(29) + 1156);
    NV_R(30, R(29) + 1340);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29) + 980;
        R(5) = R(29) + 1008;
        BL(0x808385B0u, hle_fn_2_CAAB0);
        NV_R(31, R(31) + 92);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29) + 980;
    BL(0x808385C4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808385E0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void lh_385e0(GM_CTX) {
    I2_FN(0x808385E0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 419;
        BL(0x80838618u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 924);
        if (CMPU(R(31), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x80838640: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void lh_38640(GM_CTX) {
    I2_FN(0x80838640u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 420;
        BL(0x80838678u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 994);
        if (CMPU(R(31), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x808386A0: not read further (by use): calls lh_385e0, lh_38640 */
static void lh_386a0(GM_CTX) {
    I2_FN(0x808386A0u);
    NV_R(31, R(3));
    BL(0x808386B8u, hle_fn_2_CAE30);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x808386CCu, hle_fn_2_CAE90);
    }
}

/* 0x808386E0: not read further (by use): calls lh_382d0; fields + 172, + 176, + 180, + 1340, + 1344, + 1352, + 1356 */
static void lh_386e0(GM_CTX) {
    I2_FN(0x808386E0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(4) + 172);
    R(5) = LH_RO_88E8;
    LFS(2, R(4) + 176);
    R(6) = gm_u32(R(4) + 0);
    NV_R(30, R(3) + 1156);
    NV_R(29, R(3) + 1340);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 1356);
    LFS(1, R(3) + AC_POS_X);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(3, R(3) + AC_POS_Y);
    FS(1, F(1) - F(0));
    LFS(31, R(5) + R(0));
    LFS(0, R(3) + AC_POS_Z);
    FS(2, F(3) - F(2));
    R(4) = gm_u32(R(3) + 1352);
    FS(31, F(31) - F(0));
    gm_set_u32(R(3) + 1036, R(6));
    NV_R(31, R(4) + 8);
    STFS(R(3) + 1340, 1);
    STFS(R(3) + 1344, 2);
    for (;;) {
        LFS(1, R(31) + 4);
        R(3) = R(30);
        LFS(0, R(31) + 0);
        R(4) = sp + 16;
        STFS(sp + 16, 0);
        R(5) = sp + 8;
        STFS(sp + 20, 1);
        STFS(sp + 24, 31);
        LFS(0, R(28) + 1344);
        LFS(1, R(28) + 1340);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        BL(0x80838790u, hle_fn_2_CAB20);
        NV_R(30, R(30) + 92);
        NV_R(31, R(31) + 8);
        if (CMPU(R(30), R(29)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808387D0: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 260, + 1340, + 1344 */
static void lh_387d0(GM_CTX) {
    I2_FN(0x808387D0u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 10;
    NV_R(30, (int16_t)ld16(base, (R(4) + 260)));
    NV_R(29, R(4));
    NV_R(30, R(30) + 16384);
    NV_R(28, R(3));
    st16(base, (R(3) + AC_ANGLE_Z), R(30));
    st16(base, sp + 10, R(30));
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80940000u);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80838824u, hle_CosFIdx__Q24nw4r4mathFf);
    st16(base, sp + 8, R(30));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 30496);
    FS(1, F(0) * F(1));
    BL(0x80838840u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(28) + 1340);
    LFS(6, R(28) + 1344);
    FS(5, F(2) * F(31));
    LFS(3, R(29) + 172);
    FS(4, F(6) * F(1));
    LFS(0, R(29) + 176);
    FS(2, F(2) * F(1));
    FS(1, F(6) * F(31));
    FS(4, F(5) - F(4));
    FS(1, F(2) + F(1));
    FS(2, F(3) + F(4));
    FS(0, F(0) + F(1));
    STFS(R(28) + AC_POS_X, 2);
    STFS(R(28) + AC_POS_Y, 0);
}

/* 0x808388A0: not read further (by use): calls search__7fBase_cFUi, lh_387d0; fields + 1036 */
static void lh_388a0(GM_CTX) {
    I2_FN(0x808388A0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1036);
    BL(0x808388C0u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x808388D8u, hle_fn_2_CB020);
    }
    R(3) = R(31);
}

/* 0x80838900: not read further (by use): calls lh_386a0, lh_386e0, lh_387d0; fields + 916 */
static void lh_38900(GM_CTX) {
    I2_FN(0x80838900u);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x80838920u, hle_fn_2_CAEF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80838938u, hle_fn_2_CAF30);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80838944u, hle_fn_2_CB020);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LH_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80838960u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x80838980: not read further (by use): calls fn_8012DBE0; fields + 1056 */
static void lh_38980(GM_CTX) {
    I2_FN(0x80838980u);
    gptr sp = gm_frame_sp;
    NV_R(31, 1);
    NV_R(29, 0);
    NV_R(28, gm_u32(R(3) + 1056));
    for (;;) {
        if (CMPS(R(28), 0) == 0) break;
        GM_LOOP();
        NV_R(30, gm_u32(R(28) + 4));
        R(0) = gm_u8(R(30) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_19 = 0;
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x808389D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            if (CMPU(R(0), 0x4u) >= 0) {
                skip_19 = 1;
            }
            if (!skip_19) {
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                R(3) = R(30);
                NV_R(29, R(29) | R(0));
                BL(0x808389F0u, hle_fn_8012DBE0);
                if (CMPS(R(3), 0) == 0) {
                    skip_19 = 1;
                }
                if (!skip_19) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80838A08u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    if (CMPU(R(0), 0x4u) >= 0) {
                        skip_19 = 1;
                    }
                    if (!skip_19) {
                        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                        NV_R(29, R(29) | R(0));
                        skip_19 = 1;
                    }
                }
            }
        }
        if (!skip_19) {
            if (CMPU(R(0), 0x2u) == 0) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80838A40u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(0) = (int8_t)R(0);
                if (CMPU(R(0), 0x4u) < 0) {
                    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                    NV_R(29, R(29) | R(0));
                }
            }
        }
        NV_R(28, gm_u32(R(28) + 12));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80838A90: daLiftHuriko_c::create (vtable 0x809672A0 + 0x8) */
static void lh_create(GM_CTX) {
    I2_FN(0x80838A90u);
    gptr sp = gm_frame_sp;
    NV_R(31, LH_RO_88C8);
    LFS(4, R(31) + 16);
    LFS(3, R(31) + 128);
    NV_R(28, R(3));
    LFS(2, R(31) + 132);
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    LFS(1, R(31) + 136);
    R(0) = rotl32(R(30), 24) & 0x3u;
    LFS(0, R(31) + 140);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    STFS(R(3) + AC_SCALE_X, 4);
    STFS(R(3) + AC_SCALE_Y, 4);
    STFS(R(3) + AC_SCALE_Z, 4);
    STFS(R(3) + 800, 3);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 0);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 2;
    }
    R(4) = ((int32_t)R(0) * 28);
    R(5) = rotl32(R(30), 20) & 0x1u;
    CR0(ctx, R(5));
    R(0) = R(31) + 44;
    gm_set_u8(R(3) + 1356, (uint8_t)R(5));
    NV_R(29, R(0) + R(4));
    gm_set_u32(R(3) + 1352, R(29));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 144);
        LFS(0, R(3) + 180);
        FS(1, F(1) - F(0));
        STFS(R(3) + 1348, 1);
    } else {
        LFS(0, R(31) + 128);
        STFS(R(3) + 1348, 0);
    }
    R(3) = R(28);
    R(4) = R(29);
    BL(0x80838B40u, hle_fn_2_CAD20);
    R(0) = 0;
    gm_set_u32(R(28) + 1036, R(0));
    R(3) = R(28);
    R(4) = R(30) & 0xFFu;
    gm_set_u8(R(28) + 1357, (uint8_t)R(30));
    BL(0x80838B58u, hle_fn_2_CB150);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LH_SID_SEARCH;
        ctx->ctr = R(12);
        { ctx->lr = 0x80838B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = 128;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(28) + 1136;
    R(4) = 64;
    R(5) = 32;
    R(6) = 2;
    R(7) = 2048;
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    BL(0x80838BA8u, fn_800DF860);
    LFS(1, R(31) + 128);
    R(3) = 0x80430000u;
    LFS(4, R(29) + 24);
    R(4) = R(28);
    R(0) = gm_u8(D_80429D28);
    FU(2) = FU(1);
    FU(3) = FU(1);
    gm_set_u8(R(28) + 1114, (uint8_t)R(0));
    FU(5) = FU(4) ^ 0x8000000000000000ull;
    R(5) = (int16_t)ld16(base, (R(28) + AC_ANGLE_Z));
    R(3) = R(28) + 1040;
    R(6) = 1;
    R(7) = 0;
    BL(0x80838BE0u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = 4;
    gm_set_u32(R(28) + 1100, R(0));
    R(3) = R(28) + 1040;
    BL(0x80838BF0u, addToList__13BasicColliderFv_800DAE80);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80838C20: daLiftHuriko_c::execute (vtable 0x809672A0 + 0x20) */
static void lh_execute(GM_CTX) {
    I2_FN(0x80838C20u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80838C3Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(31) + 1036);
    R(6) = 256;
    R(5) = 12;
    R(4) = 1;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(3) = 32;
    R(0) = 16;
    st16(base, (R(31) + 1150), R(6));
    st16(base, (R(31) + 1140), R(5));
    st16(base, (R(31) + 1142), R(4));
    st16(base, (R(31) + 1146), R(3));
    st16(base, (R(31) + 1148), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80838C88u, hle_fn_2_CB0F0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            R(4) = 1;
            BL(0x80838C9Cu, hle_Delete__13dStageActor_cFUc);
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80838CB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80838CC0u, hle_fn_2_CB1D0);
    R(0) = gm_u8(R(31) + 1358);
    if (CMPU(R(3), R(0)) != 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 1150));
        st16(base, (R(31) + 1136), R(0));
    }
    gm_set_u8(R(31) + 1358, (uint8_t)R(3));
    R(3) = R(31) + 1136;
    BL(0x80838CE0u, fn_800DF890);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 1040;
    st16(base, (R(31) + 1104), R(0));
    R(12) = gm_u32(R(31) + 1040);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80838CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80838D20: daLiftHuriko_c::draw (vtable 0x809672A0 + 0x2C) */
static void lh_draw(GM_CTX) {
    I2_FN(0x80838D20u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    NV_R(31, (int16_t)ld16(base, (R(3) + 1138)));
    NV_R(30, (int16_t)ld16(base, (R(3) + AC_ANGLE_Z)));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80838D5Cu, PSMTXTrans_801C0BD0);
    st16(base, sp + 20, R(31));
    R(3) = R(28) + 124;
    R(4) = sp + 20;
    BL(0x80838D6Cu, hle_applyRotationX__4mMtxFPs);
    st16(base, sp + 16, R(30));
    R(3) = R(28) + 124;
    R(4) = sp + 16;
    BL(0x80838D7Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(28) + 1012;
    R(4) = R(28) + 124;
    BL(0x80838D88u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(28) + 1012;
    R(4) = R(28) + AC_SCALE_X;
    BL(0x80838D94u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(28) + 1012);
    R(3) = R(28) + 1012;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80838DA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(28) + AC_POS_Z);
    R(3) = R(28) + 124;
    LFS(0, R(28) + 1348);
    LFS(2, R(28) + AC_POS_Y);
    FS(3, F(1) + F(0));
    LFS(1, R(28) + AC_POS_X);
    BL(0x80838DC4u, PSMTXTrans_801C0BD0);
    st16(base, sp + 12, R(31));
    R(3) = R(28) + 124;
    R(4) = sp + 12;
    BL(0x80838DD4u, hle_applyRotationX__4mMtxFPs);
    st16(base, sp + 8, R(30));
    R(3) = R(28) + 124;
    R(4) = sp + 8;
    BL(0x80838DE4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(28) + 1024;
    R(4) = R(28) + 124;
    BL(0x80838DF0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(28) + 1024;
    R(4) = R(28) + AC_SCALE_X;
    BL(0x80838DFCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(28) + 1024);
    R(3) = R(28) + 1024;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80838E10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(28) + 1036);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, R(28) + 1156);
        NV_R(29, R(28) + 1340);
        for (;;) {
            LFS(0, R(28) + AC_POS_Z);
            R(3) = R(31);
            LFS(1, R(28) + AC_POS_Y);
            R(5) = R(30);
            LFS(2, R(28) + AC_POS_X);
            R(4) = sp + 24;
            STFS(sp + 24, 2);
            STFS(sp + 28, 1);
            STFS(sp + 32, 0);
            BL(0x80838E4Cu, hle_fn_2_CABF0);
            NV_R(31, R(31) + 92);
            if (CMPU(R(31), R(29)) >= 0) break;
            GM_LOOP();
        }
    }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x80838E80: daLiftHuriko_c::doDelete (vtable 0x809672A0 + 0x14) */
static void lh_doDelete(GM_CTX) {
    I2_FN(0x80838E80u);
    R(3) = R(3) + 1040;
    BL(0x80838E94u, fn_800DAED0);
    R(3) = 1;
}

/* 0x80838EB0: daLiftHuriko_c::initializeState_Search (its StateID's, sinit) */
static void lh_initializeState_Search(GM_CTX) {
    return;
}

/* 0x80838EC0: daLiftHuriko_c::finalizeState_Search (its StateID's, sinit) */
static void lh_finalizeState_Search(GM_CTX) {
    return;
}

/* 0x80838ED0: daLiftHuriko_c::executeState_Search (its StateID's, sinit) */
static void lh_executeState_Search(GM_CTX) {
    R(4) = gm_u8(R(3) + 1357);
    hle_fn_2_CB150(ctx, base); return;
}

/* 0x80838EE0: daLiftHuriko_c::initializeState_Move (its StateID's, sinit) */
static void lh_initializeState_Move(GM_CTX) {
    return;
}

/* 0x80838EF0: daLiftHuriko_c::finalizeState_Move (its StateID's, sinit) */
static void lh_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80838F00: daLiftHuriko_c::executeState_Move (its StateID's, sinit) */
static void lh_executeState_Move(GM_CTX) {
    return;
}

/* 0x80838F10: daLiftHuriko_c::dtor (vtable 0x809672A0 + 0x48) */
static void lh_dtor(GM_CTX) {
    I2_FN(0x80838F10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 92;
        R(4) = FN_LH_38100;
        R(6) = 2;
        R(3) = R(3) + 1156;
        BL(0x80838F4Cu, __destroy_arr_802DCA98);
        { uint32_t a_ = R(30); R(3) = a_ + 0x410u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80838F5Cu, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(30) + 1024;
        R(4) = -1;
        BL(0x80838F68u, hle_fn_8016A340);
        R(3) = R(30) + 1012;
        R(4) = -1;
        BL(0x80838F74u, hle_fn_8016A340);
        R(3) = R(30) + 980;
        R(4) = -1;
        BL(0x80838F80u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80838F8Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80838F9Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80838FC0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lh_sinit(GM_CTX) {
    I2_FN(0x80838FC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, LH_PROFILE);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(R(29) + 400));
    R(6) = R(29) + 412;
    R(5) = R(29) + 424;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LH_BSS_B1A8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 472;
    R(10) = gm_u32(R(29) + 412);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 424);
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
    BL(0x80839044u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, LH_DATA_7408);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80840000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 28288;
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
    BL(0x808390ACu, __register_global_object_8076D820);
    R(3) = R(29) + 436;
    R(6) = R(29) + 448;
    R(5) = R(29) + 460;
    NV_R(27, gm_u32(R(29) + 436));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 504;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 448);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 460);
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
    BL(0x8083910Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 28288;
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
    BL(0x80839168u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x80839300: the profile's build (LIFT_HURIKO_CENTER): new daLiftHurikoCenter_c, its constructor inlined (the vtable 0x80967484) */
static void lhc_build(GM_CTX) {
    I2_FN(0x80839300u);
    R(3) = 1016;
    BL(0x80839318u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80839328u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = LHC_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8083933Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x8083934Cu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x80839370: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void lhc_createModel_9370(GM_CTX) {
    I2_FN(0x80839370u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, LHC_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808393ACu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x808393C4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 944, R(3));
    R(3) = R(30) + 944;
    R(4) = R(31) + 48;
    BL(0x808393D4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 948;
    R(4) = sp + 8;
    R(5) = R(30) + 916;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808393F4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 948;
    BL(0x808393FCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 916;
    BL(0x80839404u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80839420: daLiftHurikoCenter_c::create (vtable 0x80967484 + 0x8) */
static void lhc_create(GM_CTX) {
    I2_FN(0x80839420u);
    gptr sp = gm_frame_sp;
    NV_R(31, LHC_RO_8960);
    NV_R(30, R(3));
    LFS(0, R(31) + 0);
    STFS(R(3) + AC_POS_Z, 0);
    BL(0x8083944Cu, hle_fn_2_CBBC0);
    LFS(3, R(31) + 4);
    R(3) = R(30) + 124;
    LFS(4, R(31) + 8);
    LFS(0, R(31) + 12);
    STFS(R(30) + AC_SCALE_X, 3);
    LFS(1, R(30) + AC_POS_X);
    STFS(R(30) + AC_SCALE_Y, 3);
    LFS(2, R(30) + AC_POS_Y);
    STFS(R(30) + AC_SCALE_Z, 3);
    LFS(3, R(30) + AC_POS_Z);
    STFS(R(30) + 800, 4);
    STFS(R(30) + 804, 4);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    BL(0x80839488u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 948;
    R(4) = R(30) + 124;
    BL(0x80839494u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 948;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x808394A0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 948;
    R(4) = 0;
    BL(0x808394ACu, hle_calcWorld__Q23m3d5mdl_cFb);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808394D0: daLiftHurikoCenter_c::execute (vtable 0x80967484 + 0x20) */
static void lhc_execute(GM_CTX) {
    I2_FN(0x808394D0u);
    R(4) = 0;
    BL(0x808394E4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80839500: daLiftHurikoCenter_c::draw (vtable 0x80967484 + 0x2C) */
static void lhc_draw(GM_CTX) {
    I2_FN(0x80839500u);
    gptr sp = gm_frame_sp;
    R(4) = 2;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + 948;
    BL(0x80839524u, hle_fn_8016A0F0);
    R(12) = gm_u32(R(31) + 948);
    R(3) = R(31) + 948;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80839538u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80839550: daLiftHurikoCenter_c::dtor (vtable 0x80967484 + 0x48) */
static void lhc_dtor(GM_CTX) {
    I2_FN(0x80839550u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 948;
        BL(0x80839580u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x8083958Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80839598u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808395A8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808395D0: the profile's build (AC_LIFT_ICE_SPRING): new daLiftIceSpring_c, its constructor inlined (the vtable 0x80967564) */
static void lis_build(GM_CTX) {
    I2_FN(0x808395D0u);
    R(3) = 920;
    BL(0x808395E8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808395F8u, hle___ct__13dStageActor_cFv);
        R(3) = LIS_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80839620: daLiftIceSpring_c::create (vtable 0x80967564 + 0x8) */
static void lis_create(GM_CTX) {
    R(3) = 2;
}

/* 0x80839630: daLiftIceSpring_c::dtor (vtable 0x80967564 + 0x48) */
static void lis_dtor(GM_CTX) {
    I2_FN(0x80839630u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8083965Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8083966Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80839690: the profile's build (AC_LINE_LIFT): new daLiftLine_c, its constructor inlined (the vtable 0x80967644) */
static void ll_build(GM_CTX) {
    I2_FN(0x80839690u);
    R(3) = 1664;
    BL(0x808396B0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808396C0u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        NV_R(29, R(30) + 980);
        R(3) = LL_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x808396E0u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 28, R(31));
        R(3) = R(29) + 32;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x80839704u, __construct_array_802DC9A0);
        R(3) = R(30) + 1288;
        BL(0x8083970Cu, __ct__18StandOnTopColliderFv_800DB130);
        R(3) = R(30) + 1384;
        BL(0x80839714u, fn_800C0D70);
    }
    R(3) = R(30);
}

/* 0x80839740: daLiftLine_c::create (vtable 0x80967644 + 0x8) */
static void ll_create(GM_CTX) {
    I2_FN(0x80839740u);
    gptr sp = gm_frame_sp;
    NV_R(31, LL_RO_8970);
    NV_R(30, LL_BSS_B228);
    NV_R(28, R(3));
    R(3) = R(3) + AC_SCALE_X;
    R(4) = R(28) + AC_POS_Z;
    BL(0x8083977Cu, fn_800437D0);
    NV_R(29, gm_u32(R(28) + FB_PARAM));
    R(3) = R(29) & 0xFu;
    CR0(ctx, R(3));
    R(0) = rotl32(R(29), 24) & 0xFu;
    gm_set_u32(R(28) + 1656, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 4;
        gm_set_u32(R(28) + 1644, R(0));
    } else {
        gm_set_u32(R(28) + 1644, R(3));
    }
    R(4) = gm_u32(R(28) + 1644);
    R(0) = rotl32(R(29), 20) & 0xFu;
    CR0(ctx, R(0));
    LFS(0, R(31) + 8);
    R(3) = 0x43300000u;
    R(0) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = (R(31) + 16); FU(4) = ld64(base, ea_); }
    R(5) = 0;
    gm_set_u32(sp + 24, R(3));
    LFS(2, R(31) + 0);
    { uint32_t ea_ = sp + 24; FU(3) = ld64(base, ea_); }
    STFS(sp + 12, 0);
    FS(3, F(3) - F(4));
    LFS(1, R(31) + 4);
    STFS(sp + 16, 0);
    FS(0, F(2) * F(3));
    STFS(R(28) + 1648, 0);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    FS(0, F(0) * F(1));
    STFS(sp + 8, 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = 1;
    }
    R(4) = gm_u32(R(28) + 1644);
    R(0) = 0;
    LFS(2, sp + 8);
    R(3) = R(28) + 980;
    LFS(1, sp + 12);
    LFS(0, sp + 16);
    gm_set_u32(R(28) + 1280, R(4));
    STFS(R(28) + 1228, 2);
    STFS(R(28) + 1232, 1);
    STFS(R(28) + 1236, 0);
    gm_set_u32(R(28) + 1284, R(5));
    st16(base, (R(28) + 1264), R(0));
    st16(base, (R(28) + 1266), R(0));
    st16(base, (R(28) + 1268), R(0));
    BL(0x80839834u, fn_800C06C0);
    R(3) = R(28) + 1620;
    BL(0x8083983Cu, fn_800BFE70);
    R(4) = gm_u32(R(28) + 1644);
    R(0) = 0x43300000u;
    LFS(1, R(31) + 8);
    R(3) = 0x80430000u;
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(4));
    LFS(3, F_8);
    R(8) = 0x80430000u;
    gm_set_u32(sp + 32, R(0));
    FU(2) = FU(1);
    { uint32_t ea_ = (R(31) + 16); FU(6) = ld64(base, ea_); }
    R(4) = R(28);
    { uint32_t ea_ = sp + 32; FU(5) = ld64(base, ea_); }
    R(3) = R(28) + 1288;
    LFS(4, R(31) + 12);
    LFS(0, R(28) + 1648);
    FS(5, F(5) - F(6));
    LFS(6, R(31) + 4);
    R(5) = 0;
    FS(4, F(4) + F(0));
    R(6) = 1;
    FS(5, F(6) * F(5));
    R(7) = 0;
    FU(0) = FU(4) ^ 0x8000000000000000ull;
    STFS(R(28) + AC_SCALE_X, 5);
    FS(4, F(4) * F(6));
    R(0) = gm_u8(R(8) - 25304);
    FS(5, F(0) * F(6));
    gm_set_u8(R(28) + 1362, (uint8_t)R(0));
    BL(0x808398B4u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = rotl32(R(29), 4) & 0x1u;
    CR0(ctx, R(3));
    LFS(2, R(28) + AC_POS_X);
    LFS(1, R(28) + AC_POS_Y);
    R(0) = 4;
    LFS(0, R(28) + AC_POS_Z);
    gm_set_u32(R(28) + 1348, R(0));
    gm_set_u32(R(28) + 1652, R(3));
    STFS(R(28) + 1632, 2);
    STFS(R(28) + 1636, 1);
    STFS(R(28) + 1640, 0);
    int skip_21 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_21 = 1;
    }
    int skip_22 = 0;
    if (!skip_21) {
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
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28) + 1288;
            BL(0x80839918u, addToList__13BasicColliderFv_800DAE80);
            R(3) = R(28) + 1620;
            BL(0x80839920u, fn_800BFFF0);
            R(0) = rotl32(R(29), 12) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                R(4) = R(30) + 80;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80839940u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_22 = 1;
            }
            if (!skip_22) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                R(4) = R(30) + 144;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8083995Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_22 = 1;
            }
        }
        if (!skip_22) {
            R(12) = gm_u32(R(28) + 916);
            R(3) = R(28) + 916;
            R(4) = R(30) + 16;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80839978u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_22 = 1;
        }
    }
    if (!skip_22) {
        R(3) = R(28) + 1288;
        BL(0x80839984u, addToList__13BasicColliderFv_800DAE80);
        R(3) = R(28) + 1620;
        BL(0x8083998Cu, fn_800BFFF0);
        R(0) = rotl32(R(29), 12) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + 916);
            R(3) = R(28) + 916;
            R(4) = R(30) + 80;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808399ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_22 = 1;
        }
        if (!skip_22) {
            R(12) = gm_u32(R(28) + 916);
            R(3) = R(28) + 916;
            R(4) = R(30) + 144;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808399C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    LFS(1, R(28) + 1648);
    R(3) = R(28) + 980;
    R(4) = R(28) + AC_POS_X;
    BL(0x808399D8u, fn_800C0750);
    LFS(0, R(31) + 8);
    R(3) = 1;
    STFS(R(28) + 800, 0);
    STFS(R(28) + 804, 0);
}

/* 0x80839A10: daLiftLine_c::execute (vtable 0x80967644 + 0x20) */
static void ll_execute(GM_CTX) {
    I2_FN(0x80839A10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80839A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1620;
    BL(0x80839A40u, fn_800BFE90);
    LFS(1, R(31) + 1648);
    R(3) = R(31) + 980;
    R(4) = R(31) + AC_POS_X;
    BL(0x80839A50u, fn_800C0750);
    R(0) = gm_u32(R(31) + 1656);
    if (CMPS(R(0), 0) != 0) {
        LFS(3, R(31) + 1636);
        LFS(2, R(31) + AC_POS_Y);
        LFS(1, R(31) + 1632);
        LFS(0, R(31) + AC_POS_X);
        FS(2, F(3) - F(2));
        FS(0, F(1) - F(0));
        STFS(R(31) + 804, 2);
        STFS(R(31) + 800, 0);
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80839A88u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80839AA0: daLiftLine_c::draw (vtable 0x80967644 + 0x2C) */
static void ll_draw(GM_CTX) {
    I2_FN(0x80839AA0u);
    R(0) = gm_u8(R(3) + 1630);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    } else {
        R(3) = R(3) + 980;
        BL(0x80839AC8u, fn_800C07B0);
        R(3) = 1;
    }
}

/* 0x80839AE0: daLiftLine_c::doDelete (vtable 0x80967644 + 0x14) */
static void ll_doDelete(GM_CTX) {
    I2_FN(0x80839AE0u);
    R(3) = R(3) + 1288;
    BL(0x80839AF4u, fn_800DAED0);
    R(3) = 1;
}

/* 0x80839B10: not read further (by use): calls fn_8012DBE0; fields + 1304 */
static void ll_39b10(GM_CTX) {
    I2_FN(0x80839B10u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, gm_u32(R(3) + 1304));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(30) + 4);
        R(0) = gm_u8(R(3) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_23 = 0;
        if (CR_BIT(ctx, 2)) {
            NV_R(31, R(31) + 1);
            BL(0x80839B48u, hle_fn_8012DBE0);
            if (CMPS(R(3), 0) == 0) {
                skip_23 = 1;
            }
            if (!skip_23) {
                NV_R(31, R(31) + 1);
                skip_23 = 1;
            }
        }
        if (!skip_23) {
            if (CMPU(R(0), 0x2u) == 0) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80839B70u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(0) = (int8_t)R(0);
                if (CMPU(R(0), 0x4u) < 0) {
                    NV_R(31, R(31) + 1);
                }
            }
        }
        NV_R(30, gm_u32(R(30) + 12));
    }
    R(3) = 0x80430000u;
    { int32_t v_ = (int32_t)R(31); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (v_ >> 31); }
    R(0) = gm_u32(R(3) - 25440);
    R(3) = rotl32(R(0), 1) & 0x1u;
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(31)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    NV_R(31, gm_u32(sp + 12));
    { uint64_t t_ = (uint64_t)(R(4)) + (R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
}

/* 0x80839BC0: not read further (by use): calls fn_800C10F0, fn_800C1560, fn_800C1580; fields + 4, + 172, + 176, + 1648 */
static void ll_39bc0(GM_CTX) {
    I2_FN(0x80839BC0u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    NV_R(31, LL_RO_8970);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + FB_PARAM);
    LFS(2, R(3) + AC_POS_Y);
    R(0) = rotl32(R(4), 16) & 0x1u;
    LFS(0, R(3) + AC_POS_X);
    R(5) = ((int32_t)R(0) * 24);
    R(4) = rotl32(R(4), 10) & 0x3Cu;
    R(0) = R(31) + 24;
    STFS(sp + 24, 0);
    R(3) = R(3) + 1384;
    R(0) = R(0) + R(5);
    LFS(1, R(4) + R(0));
    R(4) = sp + 24;
    STFS(sp + 28, 2);
    R(5) = 0;
    BL(0x80839C20u, fn_800C10F0);
    LFS(2, R(30) + 1648);
    R(3) = R(30) + 1384;
    LFS(1, R(31) + 4);
    R(4) = sp + 16;
    LFS(0, R(31) + 8);
    R(5) = 1;
    FS(2, F(2) * F(1));
    LFS(1, R(31) + 12);
    STFS(sp + 20, 0);
    FS(0, F(2) - F(1));
    STFS(sp + 16, 0);
    BL(0x80839C50u, fn_800C1560);
    LFS(1, R(30) + 1648);
    R(3) = R(30) + 1384;
    LFS(0, R(31) + 8);
    R(4) = sp + 8;
    FU(3) = FU(1) ^ 0x8000000000000000ull;
    LFS(2, R(31) + 4);
    STFS(sp + 12, 0);
    R(5) = 2;
    LFS(1, R(31) + 12);
    FS(0, F(3) * F(2));
    FS(0, F(1) + F(0));
    STFS(sp + 8, 0);
    BL(0x80839C84u, fn_800C1560);
    R(3) = R(30) + 1384;
    BL(0x80839C8Cu, fn_800C1580);
}

/* 0x80839CB0: not read further (by use): calls createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c, setWaterInWave__5dBg_cFffUc; fields + 176, + 188, + 911 */
static void ll_39cb0(GM_CTX) {
    I2_FN(0x80839CB0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = -1;
    R(7) = sp + 8;
    LFS(0, F_1_89B8);
    R(5) = 0x80430000u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 911);
    STFS(sp + 20, 0);
    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(3) = gm_u32(EFFACTORMNG_P);
    STFS(sp + 24, 0);
    R(5) = R(0) | 0x4u;
    STFS(sp + 28, 0);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80839D0Cu, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
    LFS(0, R(30) + AC_LAST_POS_Y);
    LFS(2, R(31) + 4);
    if (wm_fle(GM_PASS, 0, 2)) {
        LFS(0, R(30) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 0x80430000u;
            LFS(1, R(31) + 0);
            R(3) = gm_u32(R(3) - 25136);
            R(4) = 15;
            BL(0x80839D40u, hle_setWaterInWave__5dBg_cFffUc);
            return;
        }
    }
    R(3) = 0x80430000u;
    LFS(1, R(31) + 0);
    R(3) = gm_u32(R(3) - 25136);
    R(4) = 14;
    LFS(2, R(31) + 4);
    BL(0x80839D5Cu, hle_setWaterInWave__5dBg_cFffUc);
}

/* 0x80839D80: not read further (by use): calls queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi, ll_39cb0; fields + 172, + 176, + 188, + 911, + 1644 */
static void ll_39d80(GM_CTX) {
    I2_FN(0x80839D80u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    R(5) = sp + 24;
    R(6) = sp + 12;
    NV_R(31, LL_RO_8970);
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
    BL(0x80839DD8u, queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi_800EB930);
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
    int skip_24 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(29) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) skip_24 = 1;
    }
    if (!skip_24) {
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
    LFS(1, R(29) + AC_POS_X);
    R(3) = R(29);
    LFS(2, sp + 12);
    R(4) = sp + 32;
    LFS(0, R(31) + 76);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    STFS(sp + 40, 0);
    BL(0x80839EA0u, hle_fn_2_CC500);
    R(0) = gm_u32(R(29) + 1644);
    if (CMPS(R(0), 12) >= 0) {
        LFS(1, sp + 32);
        R(3) = R(29);
        LFS(0, R(31) + 80);
        R(4) = sp + 32;
        FS(0, F(1) - F(0));
        STFS(sp + 32, 0);
        BL(0x80839EC8u, hle_fn_2_CC500);
        LFS(1, sp + 32);
        R(3) = R(29);
        LFS(0, R(31) + 84);
        R(4) = sp + 32;
        FS(0, F(1) + F(0));
        STFS(sp + 32, 0);
        BL(0x80839EE4u, hle_fn_2_CC500);
    }
}

/* 0x80839F00: daLiftLine_c::initializeState_NoDisp (its StateID's, sinit) */
static void ll_initializeState_NoDisp(GM_CTX) {
    I2_FN(0x80839F00u);
    NV_R(31, R(3));
    R(3) = R(3) + 1620;
    BL(0x80839F1Cu, fn_800BFFC0);
    R(3) = R(31) + 1288;
    BL(0x80839F24u, fn_800DAED0);
}

/* 0x80839F40: daLiftLine_c::finalizeState_NoDisp (its StateID's, sinit) */
static void ll_finalizeState_NoDisp(GM_CTX) {
    I2_FN(0x80839F40u);
    NV_R(31, R(3));
    LFS(2, R(3) + 1632);
    LFS(1, R(3) + 1636);
    LFS(0, R(3) + 1640);
    STFS(R(3) + AC_POS_X, 2);
    STFS(R(3) + AC_POS_Y, 1);
    STFS(R(3) + AC_POS_Z, 0);
    R(3) = R(3) + 1288;
    BL(0x80839F74u, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(31) + 1620;
    BL(0x80839F7Cu, fn_800BFF90);
}

/* 0x80839F90: daLiftLine_c::executeState_NoDisp (its StateID's, sinit) */
static void ll_executeState_NoDisp(GM_CTX) {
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
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = LL_SID_WAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = LL_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80839FF4: (empty; no StateID or vtable here refers to it) (by use) */
static void ll_noop_39ff4(GM_CTX) {
    return;
}

/* 0x8083A000: daLiftLine_c::initializeState_Wait (its StateID's, sinit) */
static void ll_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x8083A010: daLiftLine_c::finalizeState_Wait (its StateID's, sinit) */
static void ll_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8083A020: daLiftLine_c::executeState_Wait (its StateID's, sinit) */
static void ll_executeState_Wait(GM_CTX) {
    I2_FN(0x8083A020u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1652);
    if (CMPS(R(0), 0) != 0) {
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
        if (CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = LL_SID_NODISP;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8083A080u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = R(31);
    BL(0x8083A08Cu, hle_fn_2_CC360);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LL_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8083A0B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1288);
    R(3) = R(31) + 1288;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083A0C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8083A0E0: daLiftLine_c::initializeState_Move (its StateID's, sinit) */
static void ll_initializeState_Move(GM_CTX) {
    hle_fn_2_CC410(ctx, base); return;
}

/* 0x8083A0F0: daLiftLine_c::finalizeState_Move (its StateID's, sinit) */
static void ll_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x8083A100: daLiftLine_c::executeState_Move (its StateID's, sinit) */
static void ll_executeState_Move(GM_CTX) {
    I2_FN(0x8083A100u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1652);
    if (CMPS(R(0), 0) != 0) {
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
        if (CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = LL_SID_NODISP;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8083A160u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = R(3) + 1384;
    BL(0x8083A16Cu, fn_800C1230);
    R(3) = sp + 8;
    R(4) = R(31) + 1384;
    BL(0x8083A178u, fn_800C12B0);
    LFS(0, sp + 8);
    R(3) = R(31) + 1288;
    STFS(R(31) + AC_POS_X, 0);
    LFS(0, sp + 12);
    STFS(R(31) + AC_POS_Y, 0);
    R(12) = gm_u32(R(31) + 1288);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083A19Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8083A1A4u, hle_fn_2_CC5D0);
}

/* 0x8083A1C0: daLiftLine_c::dtor (vtable 0x80967644 + 0x48) */
static void ll_dtor(GM_CTX) {
    I2_FN(0x8083A1C0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x568u; ctx->xer_ca = R(31) < a_; }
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
                            BL(0x8083A21Cu, hle___dt__15dStateMgrBase_cFv);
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
                            BL(0x8083A238u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(31);
        R(4) = D_8076F3D0;
        R(5) = 8;
        R(6) = 7;
        BL(0x8083A250u, __destroy_arr_802DCA98);
    }
    { uint32_t a_ = R(28); R(3) = a_ + 0x508u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8083A260u, __dt__13BasicColliderFv_800DAE00);
    }
    { uint32_t a_ = R(28); R(30) = a_ + 0x3D4u; ctx->xer_ca = R(30) < a_; }
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 32;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 3;
        BL(0x8083A280u, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = -1;
        BL(0x8083A28Cu, __dt__16dHeapAllocator_cFv_80069060);
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(28);
        R(4) = 0;
        BL(0x8083A2A0u, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x8083A2B0u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x8083A2E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ll_sinit(GM_CTX) {
    I2_FN(0x8083A2E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(28, LL_PROFILE);
    R(3) = R(28) + 240;
    NV_R(27, gm_u32(R(28) + 240));
    R(6) = R(28) + 252;
    R(5) = R(28) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, LL_BSS_B228);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 348;
    R(10) = gm_u32(R(28) + 252);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 264);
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
    BL(0x8083A364u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LL_DATA_77EC);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80840000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 23200;
    R(10) = gm_u32(sp + 92);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x8083A3CCu, __register_global_object_8076D820);
    R(3) = R(28) + 276;
    R(6) = R(28) + 288;
    R(5) = R(28) + 300;
    NV_R(27, gm_u32(R(28) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 380;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 288);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 300);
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
    BL(0x8083A42Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 23200;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x8083A488u, __register_global_object_8076D820);
    R(3) = R(28) + 312;
    R(6) = R(28) + 324;
    R(5) = R(28) + 336;
    NV_R(27, gm_u32(R(28) + 312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 408;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 324);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 336);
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
    BL(0x8083A4E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 23200;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 128;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 144, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8083A544u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x8083A6E0: the profile's build (AC_LIFT_OBJBG_HMOVE): new daLiftObjbgHMove_c, its constructor inlined (the vtable 0x80967838) */
static void loh_build(GM_CTX) {
    I2_FN(0x8083A6E0u);
    R(3) = 0x10000u;
    R(3) = R(3) - 25800;
    BL(0x8083A704u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8083A714u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        NV_R(29, R(30) + 980);
        R(3) = LOH_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x8083A734u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(29) + 28;
        R(6) = 96;
        R(4) = FN_LOH_3A7B0;
        R(5) = FN_LOH_STATEIF7920_DTOR;
        R(7) = 256;
        BL(0x8083A754u, __construct_array_802DC9A0);
        gm_set_u32(R(29) + 24604, R(31));
        R(3) = R(29) + 24608;
        R(4) = D_8076F520;
        R(5) = D_8076F390;
        R(6) = 12;
        R(7) = 1024;
        BL(0x8083A778u, __construct_array_802DC9A0);
        R(3) = R(30) + 0x10000u;
        R(3) = R(3) - 26100;
        BL(0x8083A784u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x8083A7B0: not read further (by use): calls __ct__Q23m3d9scnLeaf_cFv, __construct_array */
static void loh_3a7b0(GM_CTX) {
    I2_FN(0x8083A7B0u);
    NV_R(31, R(3));
    BL(0x8083A7C8u, hle___ct__Q23m3d9scnLeaf_cFv);
    R(3) = LOH_DATA_7920;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31) + 40;
    R(4) = D_8076F520;
    R(5) = D_8076F390;
    R(6) = 12;
    R(7) = 4;
    BL(0x8083A7F4u, __construct_array_802DC9A0);
    R(3) = -1;
    R(0) = 255;
    gm_set_u32(R(31) + 88, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + 92, R(0));
}

/* 0x8083A820: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80967920) (by use) */
static void loh_stateIf7920_dtor(GM_CTX) {
    I2_FN(0x8083A820u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 12;
    R(4) = D_8076F390;
    R(6) = 4;
    R(3) = R(3) + 40;
    BL(0x8083A85Cu, __destroy_arr_802DCA98);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x8083A874u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8083A884u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x8083A8A0: the profile's build (AC_LIFT_OBJBG_HMOVE_BIG): new daLiftObjbgHMove_c, as 0x8083A6E0's (the same code) */
static void loh_build_big(GM_CTX) {
    I2_FN(0x8083A8A0u);
    R(3) = 0x10000u;
    R(3) = R(3) - 25800;
    BL(0x8083A8C4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8083A8D4u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        NV_R(29, R(30) + 980);
        R(3) = LOH_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x8083A8F4u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(29) + 28;
        R(6) = 96;
        R(4) = FN_LOH_3A7B0;
        R(5) = FN_LOH_STATEIF7920_DTOR;
        R(7) = 256;
        BL(0x8083A914u, __construct_array_802DC9A0);
        gm_set_u32(R(29) + 24604, R(31));
        R(3) = R(29) + 24608;
        R(4) = D_8076F520;
        R(5) = D_8076F390;
        R(6) = 12;
        R(7) = 1024;
        BL(0x8083A938u, __construct_array_802DC9A0);
        R(3) = R(30) + 0x10000u;
        R(3) = R(3) - 26100;
        BL(0x8083A944u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x8083A970: daLiftObjbgHMove_c::create (vtable 0x80967838 + 0x8) */
static void loh_create(GM_CTX) {
    I2_FN(0x8083A970u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(28, gm_u32(R(3) + FB_PARAM));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 24, R(0));
    NV_R(27, R(28) & 0xFu);
    NV_R(31, R(3));
    NV_R(29, LOH_RO_89C8);
    gm_set_u32(sp + 32, R(0));
    NV_R(27, R(27) + 1);
    LFS(0, R(29) + 24);
    cr_cmp_u(ctx, 0, R(27), 0x2u);
    STFS(R(3) + AC_POS_Z, 0);
    if (CR_BIT(ctx, 0)) {
        NV_R(27, 2);
    }
    R(4) = R(3) + 0x10000u;
    LFS(1, R(29) + 24);
    R(0) = 0;
    LFS(0, R(29) + 28);
    R(5) = rotl32(R(28), 20) & 0x3u;
    NV_R(30, 1);
    { uint32_t s_ = R(5) & 63; R(26) = s_ > 31 ? 0 : R(30) << s_; }
    gm_set_u32(R(4) - 26116, R(27));
    R(3) = R(3) + 980;
    gm_set_u32(R(4) - 26112, R(26));
    STFS(R(4) - 27660, 1);
    STFS(R(4) - 27656, 0);
    gm_set_u32(R(4) - 26108, R(0));
    gm_set_u32(R(4) - 26104, R(0));
    BL(0x8083AA00u, fn_800BE340);
    gm_set_u32(sp + 28, R(27));
    R(3) = R(31) + 0x10000u;
    LFS(10, R(29) + 24);
    R(5) = 0x80840000u;
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(6) = 0x80840000u;
    { uint32_t ea_ = (R(29) + 48); FU(5) = ld64(base, ea_); }
    R(7) = 0x80840000u;
    gm_set_u32(sp + 28, R(26));
    R(4) = R(31);
    FS(2, F(0) - F(5));
    LFS(3, R(29) + 32);
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(5) = R(5) - 20864;
    gm_set_u32(sp + 36, R(27));
    R(6) = R(6) - 20848;
    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
    FS(13, F(3) * F(2));
    gm_set_u32(sp + 28, R(26));
    FS(9, F(0) - F(5));
    LFS(12, R(29) + 36);
    FS(1, F(1) - F(5));
    { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 36, R(27));
    FS(31, F(12) * F(13));
    FS(3, F(3) * F(1));
    LFS(7, R(29) + 28);
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(6, F(2) - F(5));
    gm_set_u32(sp + 28, R(26));
    FS(8, F(0) - F(5));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(11, F(3) * F(12));
    gm_set_u32(sp + 36, R(26));
    FS(9, F(12) * F(9));
    FS(0, F(0) - F(5));
    { uint32_t ea_ = sp + 32; FU(4) = ld64(base, ea_); }
    FS(6, F(7) * F(6));
    LFS(1, R(29) + 40);
    FS(8, F(12) * F(8));
    FS(2, F(7) * F(0));
    FS(3, F(13) - F(1));
    LFS(1, R(29) + 44);
    FS(4, F(4) - F(5));
    LFS(5, R(31) + AC_POS_Y);
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    FS(6, F(5) - F(6));
    FS(5, F(7) * F(4));
    STFS(R(3) - 25836, 31);
    FS(4, F(1) + F(0));
    R(7) = R(7) - 20832;
    STFS(R(3) - 25824, 11);
    R(8) = 3;
    STFS(R(3) - 25820, 10);
    R(9) = 0;
    R(10) = 0;
    gm_set_u32(R(3) - 25816, R(27));
    gm_set_u32(R(3) - 25812, R(26));
    STFS(R(31) + AC_SCALE_X, 8);
    STFS(R(31) + AC_SCALE_Y, 9);
    STFS(R(31) + AC_SCALE_Z, 12);
    STFS(R(31) + AC_POS_Y, 6);
    STFS(R(3) - 25872, 31);
    STFS(R(3) - 25868, 10);
    STFS(R(3) - 25864, 31);
    STFS(R(3) - 25860, 5);
    STFS(R(3) - 25840, 10);
    STFS(R(3) - 25844, 3);
    R(3) = R(3) - 26100;
    STFS(R(31) + 208, 31);
    STFS(R(31) + 212, 10);
    STFS(R(31) + 216, 10);
    BL(0x8083AB24u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = R(31) + 0x10000u;
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(3) - 25878, (uint8_t)R(0));
    gm_set_u32(R(3) - 25892, R(30));
    R(3) = R(3) - 26100;
    BL(0x8083AB40u, hle_entry__9dBg_ctr_cFv);
    R(4) = rotl32(R(28), 16) & 0x1u;
    CR0(ctx, R(4));
    R(3) = R(31) + 0x10000u;
    R(0) = rotl32(R(28), 24) & 0xFu;
    gm_set_u8(R(3) - 25803, (uint8_t)R(4));
    gm_set_u8(R(31) + 840, (uint8_t)R(4));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(sp + 36, R(0));
        LFS(0, R(29) + 24);
        { uint32_t ea_ = (R(29) + 48); FU(3) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 32; FU(2) = ld64(base, ea_); }
        STFS(R(3) - 25848, 0);
        FS(2, F(2) - F(3));
        LFS(1, R(29) + 32);
        FU(0) = FU(2) ^ 0x8000000000000000ull;
        FS(0, F(1) * F(0));
        STFS(R(3) - 25852, 0);
    } else {
        gm_set_u32(sp + 28, R(0));
        LFS(3, R(29) + 24);
        { uint32_t ea_ = (R(29) + 48); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        LFS(0, R(29) + 32);
        FS(1, F(1) - F(2));
        STFS(R(3) - 25852, 3);
        FS(0, F(0) * F(1));
        STFS(R(3) - 25848, 0);
    }
    R(5) = rotl32(R(28), 4) & 0x1u;
    CR0(ctx, R(5));
    R(0) = rotl32(R(28), 10) & 0x4u;
    R(4) = R(29) + 16;
    R(3) = R(31) + 0x10000u;
    LFS(1, R(4) + R(0));
    R(0) = 0;
    LFS(0, R(29) + 24);
    STFS(R(3) - 25832, 1);
    STFS(R(3) - 25828, 0);
    gm_set_u8(R(3) - 25804, (uint8_t)R(0));
    gm_set_u32(R(3) - 25808, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LOH_SID_NODISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8083ABF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LOH_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8083AC14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(0, R(31) + AC_POS_Z);
    R(5) = R(31) + 0x10000u;
    LFS(1, R(31) + AC_POS_Y);
    R(3) = R(31) + 980;
    LFS(2, R(31) + AC_POS_X);
    R(4) = sp + 8;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    LFS(0, R(5) - 25840);
    FS(0, F(2) + F(0));
    STFS(sp + 8, 0);
    BL(0x8083AC48u, fn_800BE390);
    LFS(0, R(29) + 24);
    R(3) = 1;
    STFS(R(31) + 800, 0);
    STFS(R(31) + 804, 0);
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 64;
}

/* 0x8083AC80: daLiftObjbgHMove_c::execute (vtable 0x80967838 + 0x20) */
static void loh_execute(GM_CTX) {
    I2_FN(0x8083AC80u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8083AC9Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8083ACC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 0x10000u;
        R(4) = 0x80940000u;
        LFS(1, F_1_89F4);
        R(4) = sp + 16;
        LFS(2, R(3) - 25840);
        R(5) = sp + 8;
        LFS(0, R(3) - 25844);
        R(6) = 0;
        FS(1, F(1) + F(2));
        LFS(3, R(3) - 25968);
        LFS(4, R(3) - 25960);
        FS(0, F(2) + F(0));
        STFS(sp + 36, 3);
        R(3) = R(3) - 26100;
        STFS(sp + 28, 4);
        STFS(sp + 32, 1);
        STFS(sp + 24, 0);
        STFS(sp + 16, 1);
        STFS(sp + 20, 3);
        STFS(sp + 8, 0);
        STFS(sp + 12, 4);
        BL(0x8083AD18u, hle_fn_8007FCC0);
        R(3) = R(31) + 0x10000u;
        R(3) = R(3) - 26100;
        BL(0x8083AD24u, hle_calc__9dBg_ctr_cFv);
        LFS(0, R(31) + AC_POS_Z);
        R(5) = R(31) + 0x10000u;
        LFS(1, R(31) + AC_POS_Y);
        R(3) = R(31) + 980;
        LFS(2, R(31) + AC_POS_X);
        R(4) = sp + 40;
        STFS(sp + 40, 2);
        STFS(sp + 44, 1);
        STFS(sp + 48, 0);
        LFS(0, R(5) - 25840);
        FS(0, F(2) + F(0));
        STFS(sp + 40, 0);
        BL(0x8083AD58u, fn_800BE390);
        R(3) = 1;
    }
}

/* 0x8083AD70: daLiftObjbgHMove_c::draw (vtable 0x80967838 + 0x2C) */
static void loh_draw(GM_CTX) {
    I2_FN(0x8083AD70u);
    R(4) = R(3) + 0x10000u;
    R(0) = gm_u8(R(4) - 25804);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
    } else {
        R(3) = R(3) + 980;
        BL(0x8083AD9Cu, fn_800BE550);
        R(3) = 1;
    }
}

/* 0x8083ADB0: daLiftObjbgHMove_c::doDelete (vtable 0x80967838 + 0x14) */
static void loh_doDelete(GM_CTX) {
    I2_FN(0x8083ADB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 980;
    BL(0x8083ADCCu, fn_800BE5F0);
    R(3) = R(31) + 0x10000u;
    R(3) = R(3) - 26100;
    BL(0x8083ADD8u, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8083ADF0: daLiftObjbgHMove_c::ActorDrawCullCheck (vtable 0x80967838 + 0x60) */
static void loh_ActorDrawCullCheck(GM_CTX) {
    I2_FN(0x8083ADF0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80940000u;
    R(4) = R(3) + 0x10000u;
    R(5) = 0x80940000u;
    LFS(3, F_80_8A00);
    R(7) = R(3);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(3) = sp + 24;
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    LFS(1, F_256_8A04);
    R(5) = sp + 8;
    STFS(sp + 32, 0);
    LFS(0, R(4) - 25840);
    R(4) = R(4) - 25872;
    FS(0, F(2) + F(0));
    STFS(sp + 8, 1);
    STFS(sp + 24, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 3);
    STFS(sp + 20, 3);
    R(6) = gm_u8(R(7) + 841);
    BL(0x8083AE5Cu, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8083AE80: (empty; no StateID or vtable here refers to it) (by use) */
static void loh_noop_3ae80(GM_CTX) {
    return;
}

/* 0x8083AE90: (empty; no StateID or vtable here refers to it) (by use) */
static void loh_noop_3ae90(GM_CTX) {
    return;
}

/* 0x8083AEA0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed */
static void loh_3aea0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x3u) == 0) return;
    if (CMPU(R(0), 0x1u) != 0) return;
    if (CMPS(R(5), 0) != 0) {
        R(5) = R(3) + 0x10000u;
        R(3) = 0x80940000u;
        LFS(1, R(5) - 25828);
        LFS(0, F_0_89E0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if ((!CR_BIT(ctx, 1))) return;
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 6;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(5) = R(3) + 0x10000u;
    R(3) = 0x80940000u;
    LFS(1, R(5) - 25828);
    LFS(0, F_0_89E0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 0))) return;
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 5;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x8083AF10: (empty; no StateID or vtable here refers to it) (by use) */
static void loh_noop_3af10(GM_CTX) {
    return;
}

/* 0x8083AF20: daLiftObjbgHMove_c::initializeState_NoDisp (its StateID's, sinit) */
static void loh_initializeState_NoDisp(GM_CTX) {
    R(5) = R(3) + 0x10000u;
    R(4) = 0x80940000u;
    LFS(0, F_0_89E0);
    R(4) = 1;
    R(0) = gm_u8(R(5) - 25803);
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    R(3) = R(5);
    R(3) = R(3) - 26100;
    gm_set_u8(R(5) - 25804, (uint8_t)R(4));
    STFS(R(5) - 25840, 0);
    STFS(R(5) - 25828, 0);
    hle_release__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x8083AF50: daLiftObjbgHMove_c::finalizeState_NoDisp (its StateID's, sinit) */
static void loh_finalizeState_NoDisp(GM_CTX) {
    return;
}

/* 0x8083AF60: daLiftObjbgHMove_c::executeState_NoDisp (its StateID's, sinit) */
static void loh_executeState_NoDisp(GM_CTX) {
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
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = LOH_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8083AFA0: (empty; no StateID or vtable here refers to it) (by use) */
static void loh_noop_3afa0(GM_CTX) {
    return;
}

/* 0x8083AFB0: daLiftObjbgHMove_c::initializeState_Move (its StateID's, sinit) */
static void loh_initializeState_Move(GM_CTX) {
    R(3) = R(3) + 0x10000u;
    R(0) = 0;
    gm_set_u8(R(3) - 25804, (uint8_t)R(0));
    R(3) = R(3) - 26100;
    hle_entry__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x8083AFD0: daLiftObjbgHMove_c::finalizeState_Move (its StateID's, sinit) */
static void loh_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x8083AFE0: daLiftObjbgHMove_c::executeState_Move (its StateID's, sinit) */
static void loh_executeState_Move(GM_CTX) {
    I2_FN(0x8083AFE0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3) + 0x10000u;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(3) = R(0) & 0x1u;
    gm_set_u32(sp + 8, R(3));
    R(7) = R(3) + 1;
    LFS(0, R(5) - 25832);
    R(3) = rotl32(R(0), 2) & 0x4u;
    STFS(sp + 12, 0);
    R(6) = R(5) + R(3);
    R(3) = R(5);
    R(0) = rotl32(R(7), 2) & 0x4u;
    LFS(0, R(6) - 25852);
    R(6) = R(5) + R(0);
    STFS(sp + 16, 0);
    NV_R(30, R(7) & 0x1u);
    R(5) = R(5) - 25840;
    R(3) = R(3) - 25856;
    LFS(0, R(6) - 25852);
    STFS(sp + 20, 0);
    BL(0x8083B04Cu, fn_800C0260);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u8(R(31) + 840, (uint8_t)R(30));
    }
    R(3) = R(31) + 0x10000u;
    R(0) = gm_u32(R(3) - 25808);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(R(31) + 856);
        R(5) = gm_u32(SWITCHFLAGMNG_P);
        R(3) = gm_u32(R(31) + 860);
        R(4) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(0) = R(4) & R(0);
        R(3) = R(5) & R(3);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LOH_SID_NODISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x8083B0ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8083B0D0: daLiftObjbgHMove_c::dtor (vtable 0x80967838 + 0x48) */
static void loh_dtor(GM_CTX) {
    I2_FN(0x8083B0D0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 0x10000u;
        R(4) = -1;
        R(3) = R(3) - 26100;
        BL(0x8083B108u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(29); R(31) = a_ + 0x3D4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 24608;
            R(4) = D_8076F390;
            R(5) = 12;
            R(6) = 1024;
            BL(0x8083B128u, __destroy_arr_802DCA98);
            R(3) = R(31) + 28;
            R(4) = FN_LOH_STATEIF7920_DTOR;
            R(5) = 96;
            R(6) = 256;
            BL(0x8083B140u, __destroy_arr_802DCA98);
            R(3) = R(31);
            R(4) = -1;
            BL(0x8083B14Cu, __dt__16dHeapAllocator_cFv_80069060);
        }
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x8083B160u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x8083B170u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8083B190: a tail call to fn_8000AB50 (no StateID or vtable here refers to it) (by use) */
static void loh_thunk_3b190(GM_CTX) {
    hle_fn_8000AB50(ctx, base); return;
}

/* 0x8083B1A0: a tail call to fn_8000AB50 (no StateID or vtable here refers to it) (by use) */
static void loh_thunk_3b1a0(GM_CTX) {
    hle_fn_8000AB50(ctx, base); return;
}

/* 0x8083B1B0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void loh_sinit(GM_CTX) {
    I2_FN(0x8083B1B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, LOH_PROFILE);
    R(3) = R(29) + 352;
    NV_R(27, gm_u32(R(29) + 352));
    R(6) = R(29) + 364;
    R(5) = R(29) + 376;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LOH_BSS_B2E8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 424;
    R(10) = gm_u32(R(29) + 364);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 376);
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
    BL(0x8083B234u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, LOH_DATA_7A10);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80840000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 19600;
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
    BL(0x8083B29Cu, __register_global_object_8076D820);
    R(3) = R(29) + 388;
    R(6) = R(29) + 400;
    R(5) = R(29) + 412;
    NV_R(27, gm_u32(R(29) + 388));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 460;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 400);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 412);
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
    BL(0x8083B2FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 19600;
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
    BL(0x8083B358u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x8083B4F0: the profile's build (AC_LIFT_OBJBG_VMOVE): new daLiftObjbgVMove_c, its constructor inlined (the vtable 0x80967A54) */
static void lov_build(GM_CTX) {
    I2_FN(0x8083B4F0u);
    R(3) = 0x10000u;
    R(3) = R(3) - 25832;
    BL(0x8083B514u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8083B524u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        NV_R(29, R(30) + 980);
        R(3) = LOV_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x8083B544u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(29) + 28;
        R(6) = 96;
        R(4) = FN_LOH_3A7B0;
        R(5) = FN_LOH_STATEIF7920_DTOR;
        R(7) = 256;
        BL(0x8083B564u, __construct_array_802DC9A0);
        gm_set_u32(R(29) + 24604, R(31));
        R(3) = R(29) + 24608;
        R(4) = D_8076F520;
        R(5) = D_8076F390;
        R(6) = 12;
        R(7) = 1024;
        BL(0x8083B588u, __construct_array_802DC9A0);
        R(3) = R(30) + 0x10000u;
        R(3) = R(3) - 26096;
        BL(0x8083B594u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x8083B5C0: daLiftObjbgVMove_c::create (vtable 0x80967A54 + 0x8) */
static void lov_create(GM_CTX) {
    I2_FN(0x8083B5C0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, LOV_RO_8A08);
    LFS(0, R(31) + 40);
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    gm_set_u32(sp + 8, R(0));
    R(8) = R(30) & 0x7u;
    R(8) = R(8) + 1;
    gm_set_u32(sp + 16, R(0));
    cr_cmp_u(ctx, 0, R(8), 0x2u);
    STFS(R(3) + AC_POS_Z, 0);
    if (CR_BIT(ctx, 0)) {
        R(8) = 2;
    }
    R(0) = rotl32(R(8), 4) & 0xFFFFFFF0u;
    gm_set_u32(sp + 12, R(0));
    LFS(5, R(31) + 40);
    R(11) = R(3) + 0x10000u;
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    R(5) = 0x80840000u;
    R(0) = rotl32(R(30), 20) & 0x3u;
    R(4) = 1;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = (R(31) + 72); FU(3) = ld64(base, ea_); }
    R(6) = 0x80840000u;
    gm_set_u32(sp + 20, R(0));
    R(7) = 0x80840000u;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(8, F(1) - F(3));
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    R(4) = R(29);
    FS(0, F(0) - F(3));
    LFS(1, R(31) + 48);
    FS(3, F(2) - F(3));
    LFS(7, R(31) + 44);
    R(5) = R(5) - 18016;
    FS(2, F(1) * F(0));
    FS(6, F(1) * F(3));
    LFS(4, R(3) + 176);
    FS(7, F(8) * F(7));
    LFS(3, R(31) + 56);
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    FS(6, F(4) - F(6));
    LFS(1, R(31) + 52);
    FS(3, F(8) - F(3));
    gm_set_u32(R(11) - 25844, R(8));
    R(6) = R(6) - 17952;
    FS(4, F(1) + F(0));
    gm_set_u32(R(11) - 25840, R(0));
    R(7) = R(7) - 17888;
    R(8) = 3;
    R(9) = 0;
    STFS(R(11) - 25852, 7);
    R(10) = 0;
    STFS(R(3) + 176, 6);
    STFS(R(3) + 208, 7);
    STFS(R(3) + 212, 5);
    STFS(R(3) + 216, 5);
    R(3) = R(11);
    R(3) = R(3) - 26096;
    BL(0x8083B6D0u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = R(29) + 0x10000u;
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(3) - 25874, (uint8_t)R(0));
    R(3) = R(3) - 26096;
    BL(0x8083B6E8u, hle_entry__9dBg_ctr_cFv);
    R(5) = R(29) + 0x10000u;
    R(0) = 0;
    R(6) = gm_u32(R(5) - 25840);
    R(3) = R(29) + 980;
    R(4) = gm_u32(R(5) - 25844);
    LFS(1, R(31) + 40);
    LFS(0, R(31) + 48);
    gm_set_u32(R(5) - 26116, R(4));
    gm_set_u32(R(5) - 26112, R(6));
    STFS(R(5) - 27660, 1);
    STFS(R(5) - 27656, 0);
    gm_set_u32(R(5) - 26108, R(0));
    gm_set_u32(R(5) - 26104, R(0));
    BL(0x8083B720u, fn_800BE340);
    R(4) = R(29) + 0x10000u;
    R(5) = rotl32(R(30), 16) & 0x1u;
    CR0(ctx, R(5));
    R(0) = gm_u32(R(4) - 25840);
    R(3) = rotl32(R(30), 29) & 0x1E0u;
    gm_set_u32(sp + 20, R(0));
    R(0) = R(3) + 128;
    R(3) = gm_u32(R(4) - 25844);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = rotl32(R(30), 24) & 0xFu;
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = (R(31) + 72); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(4, F(1) - F(2));
    LFS(5, R(31) + 44);
    FS(1, F(0) - F(2));
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = (R(31) + 80); FU(2) = ld64(base, ea_); }
    FS(7, F(5) * F(4));
    FS(6, F(5) * F(1));
    LFS(3, R(31) + 40);
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    LFS(4, R(29) + AC_POS_Y);
    FS(0, F(0) - F(2));
    LFS(1, R(31) + 60);
    STFS(R(29) + AC_SCALE_X, 6);
    STFS(R(29) + AC_SCALE_Y, 7);
    STFS(R(29) + AC_SCALE_Z, 5);
    STFS(R(4) - 25860, 4);
    STFS(R(29) + 800, 3);
    STFS(R(29) + 804, 3);
    STFS(R(29) + 792, 1);
    STFS(R(29) + 796, 0);
    gm_set_u8(R(4) - 25834, (uint8_t)R(5));
    gm_set_u8(R(4) - 25835, (uint8_t)R(5));
    if (!CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)-(int32_t)R(3);
        LFS(0, R(31) + 64);
        R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
        STFS(R(4) - 25864, 3);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(1) / F(0));
        STFS(R(4) - 25868, 0);
    } else {
        R(0) = rotl32(R(3), 16) & 0xFFFF0000u;
        LFS(0, R(31) + 64);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
        STFS(R(4) - 25868, 3);
        FS(1, F(1) - F(2));
        FS(0, F(1) / F(0));
        STFS(R(4) - 25864, 0);
    }
    R(4) = R(29) + 0x10000u;
    R(5) = rotl32(R(30), 4) & 0x1u;
    CR0(ctx, R(5));
    LFS(0, R(4) - 25868);
    R(0) = rotl32(R(30), 10) & 0x4u;
    LFS(3, R(29) + AC_POS_Y);
    R(3) = R(31) + 32;
    LFS(1, R(4) - 25864);
    FS(2, F(0) + F(3));
    LFS(0, R(3) + R(0));
    FS(1, F(1) + F(3));
    STFS(R(4) - 25856, 0);
    STFS(R(4) - 25868, 2);
    STFS(R(4) - 25864, 1);
    gm_set_u32(R(4) - 25848, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LOV_SID_NODISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8083B858u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LOV_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8083B878u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29) + 980;
    R(4) = R(29) + AC_POS_X;
    BL(0x8083B884u, fn_800BE390);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x8083B8B0: daLiftObjbgVMove_c::execute (vtable 0x80967A54 + 0x20) */
static void lov_execute(GM_CTX) {
    I2_FN(0x8083B8B0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8083B8CCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8083B8F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 0x10000u;
        R(3) = R(3) - 26096;
        BL(0x8083B8FCu, hle_calc__9dBg_ctr_cFv);
        R(3) = R(31) + 980;
        R(4) = R(31) + AC_POS_X;
        BL(0x8083B908u, fn_800BE390);
        R(3) = 1;
    }
}

/* 0x8083B920: daLiftObjbgVMove_c::draw (vtable 0x80967A54 + 0x2C) */
static void lov_draw(GM_CTX) {
    I2_FN(0x8083B920u);
    R(4) = R(3) + 0x10000u;
    R(0) = gm_u8(R(4) - 25836);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
    } else {
        R(3) = R(3) + 980;
        BL(0x8083B94Cu, fn_800BE550);
        R(3) = 1;
    }
}

/* 0x8083B960: daLiftObjbgVMove_c::doDelete (vtable 0x80967A54 + 0x14) */
static void lov_doDelete(GM_CTX) {
    I2_FN(0x8083B960u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 980;
    BL(0x8083B97Cu, fn_800BE5F0);
    R(3) = R(31) + 0x10000u;
    R(3) = R(3) - 26096;
    BL(0x8083B988u, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8083B9A0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed; fields + 236 */
static void lov_3b9a0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x3u) == 0) return;
    if (CMPU(R(0), 0x1u) != 0) return;
    R(5) = 0x80940000u;
    LFS(1, R(3) + AC_SPEED_Y);
    LFS(0, F_0_8A30);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 1;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x8083B9DC: (empty; no StateID or vtable here refers to it) (by use) */
static void lov_noop_3b9dc(GM_CTX) {
    return;
}

/* 0x8083B9E0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed; fields + 236 */
static void lov_3b9e0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x3u) == 0) return;
    if (CMPU(R(0), 0x1u) != 0) return;
    R(5) = 0x80940000u;
    LFS(1, R(3) + AC_SPEED_Y);
    LFS(0, F_0_8A30);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 0))) return;
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 2;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x8083BA1C: (empty; no StateID or vtable here refers to it) (by use) */
static void lov_noop_3ba1c(GM_CTX) {
    return;
}

/* 0x8083BA20: (empty; no StateID or vtable here refers to it) (by use) */
static void lov_noop_3ba20(GM_CTX) {
    return;
}

/* 0x8083BA30: daLiftObjbgVMove_c::initializeState_NoDisp (its StateID's, sinit) */
static void lov_initializeState_NoDisp(GM_CTX) {
    R(4) = R(3) + 0x10000u;
    R(5) = 1;
    LFS(0, R(4) - 25860);
    R(0) = gm_u8(R(4) - 25834);
    STFS(R(3) + AC_POS_Y, 0);
    R(3) = R(4);
    R(3) = R(3) - 26096;
    gm_set_u8(R(4) - 25836, (uint8_t)R(5));
    gm_set_u8(R(4) - 25835, (uint8_t)R(0));
    hle_release__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x8083BA60: daLiftObjbgVMove_c::finalizeState_NoDisp (its StateID's, sinit) */
static void lov_finalizeState_NoDisp(GM_CTX) {
    return;
}

/* 0x8083BA70: daLiftObjbgVMove_c::executeState_NoDisp (its StateID's, sinit) */
static void lov_executeState_NoDisp(GM_CTX) {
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
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = LOV_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8083BAB0: (empty; no StateID or vtable here refers to it) (by use) */
static void lov_noop_3bab0(GM_CTX) {
    return;
}

/* 0x8083BAC0: daLiftObjbgVMove_c::initializeState_Move (its StateID's, sinit) */
static void lov_initializeState_Move(GM_CTX) {
    I2_FN(0x8083BAC0u);
    R(4) = R(3) + 0x10000u;
    R(0) = 0;
    NV_R(31, R(3));
    R(3) = R(4);
    gm_set_u8(R(4) - 25836, (uint8_t)R(0));
    R(3) = R(3) - 26096;
    BL(0x8083BAECu, hle_entry__9dBg_ctr_cFv);
    R(3) = 0x80940000u;
    LFS(0, F_0_8A30);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
}

/* 0x8083BB20: daLiftObjbgVMove_c::finalizeState_Move (its StateID's, sinit) */
static void lov_finalizeState_Move(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_8A30);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x8083BB40: daLiftObjbgVMove_c::executeState_Move (its StateID's, sinit) */
static void lov_executeState_Move(GM_CTX) {
    I2_FN(0x8083BB40u);
    gptr sp = gm_frame_sp;
    R(8) = R(3) + 0x10000u;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(8);
    R(3) = R(3) - 26100;
    R(0) = gm_u8(R(8) - 25835);
    R(5) = R(0) & 0x1u;
    gm_set_u32(sp + 8, R(5));
    R(6) = rotl32(R(0), 2) & 0x4u;
    LFS(0, R(8) - 25856);
    R(5) = R(5) + 1;
    STFS(sp + 12, 0);
    R(7) = R(8) + R(6);
    R(0) = rotl32(R(5), 2) & 0x4u;
    NV_R(30, R(5) & 0x1u);
    LFS(0, R(7) - 25868);
    R(6) = R(8) + R(0);
    STFS(sp + 16, 0);
    R(5) = R(31) + AC_POS_Y;
    LFS(0, R(6) - 25868);
    STFS(sp + 20, 0);
    BL(0x8083BBACu, fn_800C0260);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 0x10000u;
        gm_set_u8(R(3) - 25835, (uint8_t)R(30));
    }
    R(3) = R(31) + 0x10000u;
    R(0) = gm_u32(R(3) - 25848);
    LFS(0, R(3) - 26100);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(R(31) + 856);
        R(5) = gm_u32(SWITCHFLAGMNG_P);
        R(3) = gm_u32(R(31) + 860);
        R(4) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(0) = R(4) & R(0);
        R(3) = R(5) & R(3);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LOV_SID_NODISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x8083BC18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8083BC30: daLiftObjbgVMove_c::dtor (vtable 0x80967A54 + 0x48) */
static void lov_dtor(GM_CTX) {
    I2_FN(0x8083BC30u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 0x10000u;
        R(4) = -1;
        R(3) = R(3) - 26096;
        BL(0x8083BC68u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(29); R(31) = a_ + 0x3D4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 24608;
            R(4) = D_8076F390;
            R(5) = 12;
            R(6) = 1024;
            BL(0x8083BC88u, __destroy_arr_802DCA98);
            R(3) = R(31) + 28;
            R(4) = FN_LOH_STATEIF7920_DTOR;
            R(5) = 96;
            R(6) = 256;
            BL(0x8083BCA0u, __destroy_arr_802DCA98);
            R(3) = R(31);
            R(4) = -1;
            BL(0x8083BCACu, __dt__16dHeapAllocator_cFv_80069060);
        }
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x8083BCC0u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x8083BCD0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8083BCF0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lov_sinit(GM_CTX) {
    I2_FN(0x8083BCF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, LOV_PROFILE);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(R(29) + 336));
    R(6) = R(29) + 348;
    R(5) = R(29) + 360;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LOV_BSS_B368);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 408;
    R(10) = gm_u32(R(29) + 348);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 360);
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
    BL(0x8083BD74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, LOV_DATA_7C28);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80840000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 16720;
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
    BL(0x8083BDDCu, __register_global_object_8076D820);
    R(3) = R(29) + 372;
    R(6) = R(29) + 384;
    R(5) = R(29) + 396;
    NV_R(27, gm_u32(R(29) + 372));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 444;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 384);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 396);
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
    BL(0x8083BE3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 16720;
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
    BL(0x8083BE98u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x8083C030: the profile's build (AC_LIFT_REMOCON_BALANCE): new daRemoconBalance_c, its constructor inlined (the vtable 0x80967CF8) */
static void lrb_build(GM_CTX) {
    I2_FN(0x8083C030u);
    gptr sp = gm_frame_sp;
    R(3) = 1640;
    BL(0x8083C054u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8083C064u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(28) + 976;
        R(4) = D_803073C0;
        gm_set_u32(R(28) + 96, R(4));
        BL(0x8083C078u, __ct__18StandOnTopColliderFv_800DB130);
        R(4) = LRB_VTABLE;
        gm_set_u32(R(28) + 96, R(4));
        R(3) = LRB_MEMBER_VT_7DF8;
        gm_set_u32(R(28) + 1108, R(3));
        R(4) = LRB_MEMBER_VT_7DE0;
        R(3) = R(28) + 1128;
        gm_set_u32(R(28) + 1112, R(28));
        gm_set_u32(R(28) + 1116, R(4));
        gm_set_u32(R(28) + 1120, R(28));
        BL(0x8083C0ACu, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1156, R(29));
        R(3) = R(28) + 1160;
        BL(0x8083C0BCu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1224;
        BL(0x8083C0C4u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1288;
        BL(0x8083C0CCu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(31, R(28) + 1352);
        R(3) = R(31);
        BL(0x8083C0D8u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = LRB_DATA_1528;
        gm_set_u32(R(31) + 0, R(3));
        NV_R(30, D_803295D8);
        gm_set_u32(R(28) + 1408, R(30));
        R(3) = R(28) + 1420;
        gm_set_u32(R(28) + 1412, R(29));
        gm_set_u32(R(28) + 1416, R(29));
        BL(0x8083C100u, hle___ct__12mAllocator_cFv);
        R(3) = R(28) + 1464;
        NV_R(31, D_80329548);
        gm_set_u32(R(28) + 1408, R(31));
        gm_set_u32(R(28) + 1448, R(29));
        gm_set_u32(R(28) + 1452, R(30));
        gm_set_u32(R(28) + 1456, R(29));
        gm_set_u32(R(28) + 1460, R(29));
        BL(0x8083C124u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1452, R(31));
        gm_set_u32(R(28) + 1492, R(29));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x8083C150: a member (vtable 0x80967DF8)'s destructor (this, flags; vtable 0x80967DF8) (by use) */
static void lrb_mvt7DF8_dtor(GM_CTX) {
    I2_FN(0x8083C150u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8083C178u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8083C190: a member (vtable 0x80967DE0)'s destructor (this, flags; vtable 0x80967DE0) (by use) */
static void lrb_mvt7DE0_dtor(GM_CTX) {
    I2_FN(0x8083C190u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8083C1B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8083C1D0: daRemoconBalance_c::create (vtable 0x80967CF8 + 0x8) */
static void lrb_create(GM_CTX) {
    I2_FN(0x8083C1D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(29, gm_u32(R(3) + FB_PARAM));
    NV_R(28, R(3));
    R(0) = rotl32(R(29), 4) & 0x1u;
    CR0(ctx, R(0));
    NV_R(30, LRB_BSS_B3E8);
    NV_R(31, LRB_RO_8A60);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 116);
        STFS(R(3) + 180, 0);
    } else {
        LFS(0, R(31) + 120);
        STFS(R(3) + 180, 0);
    }
    LFS(2, R(3) + 172);
    LFS(1, R(3) + 176);
    LFS(0, R(3) + 180);
    STFS(R(3) + 1520, 2);
    STFS(R(3) + 1524, 1);
    STFS(R(3) + 1528, 0);
    R(3) = R(28);
    BL(0x8083C238u, hle_fn_2_CF760);
    R(3) = R(28);
    BL(0x8083C240u, fn_80043CA0);
    R(0) = gm_u8(R(28) + 1637);
    NV_R(27, 0);
    LFS(0, R(31) + 124);
    R(5) = -1;
    R(0) = R(0) & 0xFFFFFF7Fu;
    gm_set_u8(R(28) + 1072, (uint8_t)R(5));
    R(4) = R(28);
    R(3) = R(28) + 492;
    gm_set_u32(R(28) + 1580, R(27));
    R(7) = R(31) + 104;
    R(5) = 0;
    R(6) = 0;
    gm_set_u8(R(28) + 1637, (uint8_t)R(0));
    STFS(R(28) + AC_SCALE_X, 0);
    STFS(R(28) + AC_SCALE_Y, 0);
    STFS(R(28) + AC_SCALE_Z, 0);
    BL(0x8083C284u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(1, R(31) + 128);
    R(3) = 0x80430000u;
    R(0) = gm_u8(D_80429D28);
    R(4) = R(28);
    FU(2) = FU(1);
    gm_set_u8(R(28) + 1050, (uint8_t)R(0));
    LFS(3, R(31) + 132);
    R(3) = R(28) + 976;
    LFS(4, R(31) + 136);
    R(5) = 0;
    LFS(5, R(31) + 140);
    R(6) = 1;
    R(7) = 0;
    BL(0x8083C2BCu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = R(29) & 0x1u;
    CR0(ctx, R(0));
    LFS(0, R(31) + 144);
    R(0) = 2;
    STFS(R(28) + 1080, 0);
    gm_set_u32(R(28) + 1084, R(27));
    gm_set_u32(R(28) + 1076, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24708);
        R(0) = gm_u32(R(3) + 2804);
        if (CMPS(R(0), 0) < 0) {
            R(3) = 2;
            R(11) = sp + 64;
            return;
        }
    }
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    LFS(1, F_256);
    R(0) = 0;
    LFS(2, R(31) + 156);
    R(3) = R(28) + 976;
    LFS(0, F_80);
    FS(1, F(2) + F(1));
    LFS(4, R(31) + 128);
    FS(0, F(2) + F(0));
    LFS(3, R(31) + 148);
    LFS(2, R(31) + 152);
    STFS(R(28) + 800, 4);
    STFS(R(28) + 804, 4);
    STFS(R(28) + 792, 3);
    STFS(R(28) + 796, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
    STFS(R(28) + 824, 1);
    STFS(R(28) + 828, 1);
    STFS(R(28) + 832, 0);
    STFS(R(28) + 836, 0);
    st16(base, (R(28) + AC_ANGLE_Z), R(0));
    BL(0x8083C35Cu, addToList__13BasicColliderFv_800DAE80);
    NV_R(27, rotl32(R(29), 28) & 0x3u);
    CR0(ctx, R(27));
    gm_set_u32(R(28) + 1596, R(27));
    int skip_25 = 0;
    int skip_26 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(27), 1) == 0) {
            skip_25 = 1;
        }
        if (!skip_25) {
            skip_26 = 1;
        }
    }
    if (!skip_26) {
        if (!skip_25) {
            R(0) = 1;
            gm_set_u8(R(28) + 1630, (uint8_t)R(0));
            skip_26 = 1;
        }
        if (!skip_26) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(DAPYMNG_C_MNUM);
            gm_set_u8(R(28) + 1630, (uint8_t)R(0));
        }
    }
    R(5) = 0;
    gm_set_u8(R(28) + 1634, (uint8_t)R(5));
    R(0) = rotl32(R(29), 24) & 0x1u;
    R(3) = R(28) + 1496;
    gm_set_u32(R(28) + 1580, R(0));
    R(0) = 128;
    R(4) = 64;
    R(5) = 32;
    gm_set_u32(sp + 8, R(0));
    R(6) = 2;
    R(7) = 2048;
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    BL(0x8083C3C8u, fn_800DF860);
    R(3) = R(28);
    BL(0x8083C3D0u, hle_fn_2_CFE70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        BL(0x8083C3E4u, hle_fn_2_CFE60);
        R(3) = R(28);
        BL(0x8083C3ECu, hle_fn_2_CF230);
        R(3) = R(28);
        BL(0x8083C3F4u, hle_fn_2_CF130);
        if (CMPS(R(27), 2) == 0) {
            R(12) = gm_u32(R(28) + 916);
            R(3) = R(28) + 916;
            R(4) = R(30) + 144;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8083C414u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 64;
            return;
        }
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(4) = R(30) + 80;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8083C430u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        R(11) = sp + 64;
        return;
    }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(4) = R(30) + 16;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083C44Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
    R(11) = sp + 64;
}

/* 0x8083C470: daRemoconBalance_c::execute (vtable 0x80967CF8 + 0x20) */
static void lrb_execute(GM_CTX) {
    I2_FN(0x8083C470u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 1626));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 1626), R(0));
    }
    R(4) = gm_u32(R(3) + 1612);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1612, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083C4BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8083C4C4u, hle_fn_2_CFBE0);
    R(3) = R(31);
    BL(0x8083C4CCu, hle_fn_2_CF5E0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(6) = 16;
    R(3) = 128;
    R(5) = 1;
    R(4) = 32;
    st16(base, (R(31) + 1510), R(3));
    R(3) = R(31) + 976;
    st16(base, (R(31) + 1500), R(6));
    st16(base, (R(31) + 1502), R(5));
    st16(base, (R(31) + 1506), R(4));
    st16(base, (R(31) + 1508), R(6));
    st16(base, (R(31) + 1040), R(0));
    R(12) = gm_u32(R(31) + 976);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083C50Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8083C514u, hle_fn_2_CF230);
    R(3) = R(31);
    BL(0x8083C51Cu, hle_fn_2_CF130);
    R(3) = R(31);
    BL(0x8083C524u, hle_fn_2_CEEA0);
    R(3) = R(31);
    BL(0x8083C52Cu, hle_fn_2_CEF40);
    R(3) = R(31);
    BL(0x8083C534u, hle_fn_2_CF040);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8083C550: daRemoconBalance_c::preDraw (vtable 0x80967CF8 + 0x30) */
static void lrb_preDraw(GM_CTX) {
    I2_FN(0x8083C550u);
    BL(0x8083C560u, hle_AlwaysDrawFlag);
    R(3) = 1;
}

/* 0x8083C580: daRemoconBalance_c::draw (vtable 0x80967CF8 + 0x2C) */
static void lrb_draw(GM_CTX) {
    I2_FN(0x8083C580u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1160);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1160;
    { ctx->lr = 0x8083C5A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1224);
    R(3) = R(31) + 1224;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083C5BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1288);
    R(3) = R(31) + 1288;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083C5D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8083C5F0: daRemoconBalance_c::doDelete (vtable 0x80967CF8 + 0x14) */
static void lrb_doDelete(GM_CTX) {
    I2_FN(0x8083C5F0u);
    R(0) = gm_u32(R(3) + 1580);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 1634, (uint8_t)R(0));
        R(3) = 0;
    } else {
        R(3) = R(3) + 976;
        BL(0x8083C620u, fn_800DAED0);
        R(3) = 1;
    }
}

/* 0x8083C640: daRemoconBalance_c::ActorDrawCullCheck (vtable 0x80967CF8 + 0x60) */
static void lrb_ActorDrawCullCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x8083C650: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, fn_800DF890, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 172, + 176, + 180, + 260, + 1616 (by use) */
static void lrb_calcModel_c650(GM_CTX) {
    I2_FN(0x8083C650u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = sp + 16;
    BL(0x8083C678u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1496;
    BL(0x8083C680u, fn_800DF890);
    R(0) = (int16_t)ld16(base, (R(31) + 1616));
    R(4) = sp + 12;
    R(0) = R(0) + R(3);
    st16(base, sp + 12, R(0));
    R(3) = sp + 16;
    BL(0x8083C698u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = sp + 16;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8083C6ACu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1160;
    R(4) = sp + 16;
    BL(0x8083C6B8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1160;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8083C6C4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1160;
    R(4) = 0;
    BL(0x8083C6D0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8083C6F0: probably the model's matrix (setDrawMatrix / calcWorld); calls search__7fBase_cFUi, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 180, + 1516 (by use) */
static void lrb_calcModel_c6f0(GM_CTX) {
    I2_FN(0x8083C6F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1516);
    BL(0x8083C70Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(3) + 180);
        R(0) = 0;
        LFS(1, R(3) + 176);
        R(4) = sp + 20;
        LFS(2, R(3) + 172);
        R(3) = sp + 28;
        LFS(3, R(31) + AC_POS_Z);
        R(5) = 1;
        LFS(4, R(31) + AC_POS_X);
        STFS(sp + 40, 2);
        STFS(sp + 44, 1);
        STFS(sp + 48, 0);
        STFS(sp + 28, 4);
        STFS(sp + 36, 3);
        st16(base, sp + 20, R(0));
        st16(base, sp + 22, R(0));
        st16(base, sp + 24, R(0));
        STFS(sp + 32, 1);
        BL(0x8083C760u, hle_fn_80064AF0);
        LFS(3, sp + 36);
        R(3) = sp + 56;
        LFS(2, sp + 32);
        LFS(1, sp + 28);
        BL(0x8083C774u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, sp + 22);
        R(3) = sp + 56;
        st16(base, sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x8083C788u, hle_applyRotationY__4mMtxFPs);
        R(0) = ld16(base, sp + 20);
        R(3) = sp + 56;
        st16(base, sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x8083C79Cu, hle_applyRotationX__4mMtxFPs);
        R(0) = ld16(base, sp + 24);
        R(3) = sp + 56;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x8083C7B0u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(31) + 1224;
        R(4) = sp + 56;
        BL(0x8083C7BCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1224;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x8083C7C8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1224;
        R(4) = 0;
        BL(0x8083C7D4u, hle_calcWorld__Q23m3d5mdl_cFb);
    }
}

/* 0x8083C7F0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 1532, + 1536, + 1540, + 1588 (by use) */
static void lrb_calcModel_c7f0(GM_CTX) {
    I2_FN(0x8083C7F0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(0) = 0;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(1, R(3) + 1540);
    LFS(2, R(3) + 1536);
    LFS(0, R(3) + 1532);
    STFS(sp + 40, 0);
    LFS(0, F_1_8ADC);
    R(5) = 1;
    STFS(sp + 44, 2);
    STFS(sp + 48, 1);
    st16(base, sp + 20, R(0));
    st16(base, sp + 22, R(0));
    st16(base, sp + 24, R(0));
    LFS(1, R(3) + 1588);
    R(3) = sp + 40;
    STFS(sp + 32, 1);
    STFS(sp + 28, 0);
    STFS(sp + 36, 0);
    BL(0x8083C854u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = sp + 56;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x8083C868u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = sp + 56;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8083C87Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = sp + 56;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8083C890u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = sp + 56;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8083C8A4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1288;
    R(4) = sp + 56;
    BL(0x8083C8B0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1288;
    R(4) = sp + 28;
    BL(0x8083C8BCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1288;
    R(4) = 0;
    BL(0x8083C8C8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8083C8E0: not read further (by use): calls __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl, fn_8025C420, fn_8023CC90, GXInitTexObjWrapMode_801C7100, fn_8025C470, PSMTXScale_801C0C60 ..; fields + 1292, + 1588 */
static void lrb_3c8e0(GM_CTX) {
    I2_FN(0x8083C8E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + 1292));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x8083C930u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(3) = sp + 72;
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31);
    } else {
        R(4) = 0;
    }
    R(5) = 0;
    BL(0x8083C95Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 72;
    R(4) = 0;
    BL(0x8083C968u, hle_fn_8025C420);
    gm_set_u32(sp + 16, R(3));
    R(3) = sp + 16;
    R(4) = 0;
    BL(0x8083C978u, hle_fn_8023CC90);
    R(4) = 1;
    R(5) = 1;
    BL(0x8083C984u, GXInitTexObjWrapMode_801C7100);
    R(3) = sp + 72;
    R(4) = 0;
    BL(0x8083C990u, hle_fn_8025C470);
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80940000u;
    LFS(1, F_1_8ADC);
    R(3) = sp + 24;
    LFS(2, R(29) + 1588);
    FU(3) = FU(1);
    BL(0x8083C9ACu, PSMTXScale_801C0C60);
    R(3) = sp + 12;
    R(5) = sp + 24;
    R(4) = 0;
    BL(0x8083C9BCu, hle_fn_8023CFA0);
}

/* 0x8083C9E0: not read further (by use): calls search__7fBase_cFUi; fields + 172, + 176, + 180, + 1516 */
static void lrb_3c9e0(GM_CTX) {
    I2_FN(0x8083C9E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LRB_RO_8A60);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1516);
    BL(0x8083CA08u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(3) + 176);
        LFS(0, R(30) + AC_POS_Y);
        LFS(1, R(3) + 180);
        FS(3, F(0) - F(2));
        LFS(0, R(3) + 172);
        STFS(sp + 8, 0);
        FU(0) = FU(3) & ~0x8000000000000000ull;
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        F(5) = frsp(F(0));
    } else {
        LFS(5, R(31) + 160);
    }
    LFS(1, R(31) + 164);
    LFS(0, R(31) + 168);
    FS(3, F(1) * F(5));
    LFS(2, R(30) + AC_POS_Y);
    LFS(4, R(30) + AC_POS_Z);
    FS(0, F(5) * F(0));
    LFS(1, R(31) + 152);
    FS(2, F(2) + F(3));
    FS(1, F(4) - F(1));
    LFS(3, R(30) + AC_POS_X);
    STFS(R(30) + 1532, 3);
    STFS(R(30) + 1536, 2);
    STFS(R(30) + 1540, 1);
    STFS(R(30) + 1588, 0);
}

/* 0x8083CA90: a member's virtual (its vtable 0x80967DF8 + 0xC) (by use) */
static void lrb_mvt7DF8_C(GM_CTX) {
    I2_FN(0x8083CA90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(30, R(3));
    NV_R(31, R(5));
    R(3) = R(6);
    NV_R(28, LRB_PROFILE);
    BL(0x8083CAC4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    NV_R(29, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = R(28) + 12;
    BL(0x8083CAE8u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(7) = gm_u32(R(30) + 4);
        R(0) = 0x43300000u;
        R(5) = 0x80940000u;
        gm_set_u32(sp + 32, R(0));
        R(6) = (int16_t)ld16(base, (R(7) + 260));
        R(3) = R(31);
        R(8) = (int16_t)ld16(base, (R(7) + 256));
        R(4) = sp + 16;
        R(0) = (uint32_t)-(int32_t)R(6);
        R(7) = (int16_t)ld16(base, (R(7) + 258));
        R(0) = ((int32_t)R(0) * 90);
        { uint32_t ea_ = (R(5) - 29936); FU(1) = ld64(base, ea_); }
        st16(base, sp + 8, R(8));
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        st16(base, sp + 10, R(7));
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        st16(base, sp + 12, R(6));
        FS(31, F(0) - F(1));
        BL(0x8083CB48u, hle_fn_80241710);
        LFS(0, sp + 20);
        R(3) = R(31);
        R(4) = sp + 16;
        FS(0, F(0) + F(31));
        STFS(sp + 20, 0);
        BL(0x8083CB60u, hle_fn_80241AA0);
    }
    NV_R(27, gm_u32(R(29) + 8));
    NV_R(26, 0);
    if (CMPS(R(27), 0) != 0) {
        R(3) = R(29) + R(27);
    } else {
        R(3) = 0;
    }
    R(4) = R(28) + 20;
    BL(0x8083CB84u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        NV_R(26, 1);
    } else {
        if (CMPS(R(27), 0) != 0) {
            R(3) = R(29) + R(27);
        } else {
            R(3) = 0;
        }
        R(4) = R(28) + 28;
        BL(0x8083CBB0u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            NV_R(26, 2);
        }
    }
    if (CMPS(R(26), 0) != 0) {
        R(3) = gm_u32(R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 2);
        R(0) = (int16_t)ld16(base, (R(3) + 1622));
        if (CR_BIT(ctx, 2)) {
            R(0) = (uint32_t)-(int32_t)R(0);
            R(0) = (int16_t)R(0);
        }
        R(3) = (int16_t)R(0);
        R(0) = 0x43300000u;
        R(4) = (uint32_t)-(int32_t)R(3);
        gm_set_u32(sp + 32, R(0));
        R(5) = ((int32_t)R(4) * 90);
        R(3) = 0x80940000u;
        { uint32_t ea_ = (R(3) - 29936); FU(1) = ld64(base, ea_); }
        R(4) = sp + 16;
        R(3) = R(31);
        { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x8083CC1Cu, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 16;
        FS(0, F(0) + F(31));
        STFS(sp + 16, 0);
        BL(0x8083CC34u, hle_fn_80241AA0);
    }
    R(11) = sp + 64;
}

/* 0x8083CC60: a member's virtual (its vtable 0x80967DE0 + 0xC) (by use) */
static void lrb_mvt7DE0_C(GM_CTX) {
    I2_FN(0x8083CC60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x8083CC8Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = LRB_DATA_7C84;
    BL(0x8083CCB0u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80940000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1624));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) - 29936); FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x8083CCFCu, hle_fn_80241710);
        STFS(sp + 8, 31);
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x8083CD0Cu, hle_fn_80241AA0);
    }
}

/* 0x8083CD30: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176 (by use) */
static void lrb_effect_cd30(GM_CTX) {
    I2_FN(0x8083CD30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(6) = 0;
    R(5) = sp + 8;
    LFS(0, F_5500_8B18);
    R(4) = 0;
    LFS(1, R(3) + AC_POS_Y);
    R(7) = 0;
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    R(3) = LRB_DATA_7C8C;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x8083CD74u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8083CD90: not read further (by use): calls getPlayer__9daPyMng_cFi, lrb_effect_cd30, setFrameForEntry__Q23m3d11anmTexPat_cFfi, isAnimationDone__Q23m3d6fanm_cFv; fields + 1072, + 1160, + 1548, + 1556 */
static void lrb_3cd90(GM_CTX) {
    I2_FN(0x8083CD90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(28, 0);
    R(0) = gm_u8(R(3) + 1072);
    R(3) = (int8_t)R(0);
    if (CMPS(R(3), -1) != 0) {
        BL(0x8083CDC8u, hle_getPlayer__9daPyMng_cFi);
        R(3) = gm_u32(R(3) + 5332);
        R(0) = R(3) + 1;
        NV_R(28, (int8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 1556);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), R(28)) != 0) {
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 1404, (uint8_t)R(0));
            R(3) = R(31);
            gm_set_u32(R(31) + 1548, R(0));
            BL(0x8083CE00u, hle_fn_2_CF580);
        } else {
            if (CMPS(R(28), 0) == 0) {
                R(3) = 3;
                R(0) = 2;
                gm_set_u8(R(31) + 1404, (uint8_t)R(3));
                R(3) = R(31);
                gm_set_u32(R(31) + 1548, R(0));
                BL(0x8083CE24u, hle_fn_2_CF580);
            }
        }
    }
    R(0) = gm_u32(R(31) + 1548);
    if (CMPS(R(0), 2) != 0) {
        R(0) = R(28) ^ 0x80000000u;
        NV_R(30, 0x43300000u);
        NV_R(29, 0x80940000u);
        gm_set_u32(sp + 12, R(0));
        { uint32_t ea_ = (R(29) - 29936); FU(1) = ld64(base, ea_); }
        R(3) = R(31) + 1408;
        gm_set_u32(sp + 8, R(30));
        R(4) = 0;
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(1, F(0) - F(1));
        BL(0x8083CE5Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        R(0) = R(28) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = (R(29) - 29936); FU(1) = ld64(base, ea_); }
        R(3) = R(31) + 1452;
        gm_set_u32(sp + 16, R(30));
        R(4) = 0;
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(1, F(0) - F(1));
        BL(0x8083CE80u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(0) = gm_u32(R(31) + 1548);
    gm_set_u8(R(31) + 1556, (uint8_t)R(28));
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 1160);
        R(3) = R(31) + 1160;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8083CEA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1352;
        BL(0x8083CEACu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1548);
            if (CMPS(R(0), 2) == 0) {
                NV_R(30, 0x80940000u);
                R(3) = R(31) + 1408;
                LFS(1, F_0_8AE0);
                R(4) = 0;
                BL(0x8083CED4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
                LFS(1, R(30) - 29984);
                R(3) = R(31) + 1452;
                R(4) = 0;
                BL(0x8083CEE4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
            }
            R(0) = 0;
            gm_set_u32(R(31) + 1548, R(0));
        }
    }
}

/* 0x8083CF10: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 ..; fields + 1160, + 1224 (by use) */
static void lrb_createModel_cf10(GM_CTX) {
    I2_FN(0x8083CF10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(27, R(3));
    NV_R(28, LRB_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1128;
    BL(0x8083CF4Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(28) + 60;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(28) + 84;
    R(3) = R(3) + 4;
    BL(0x8083CF64u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1156, R(3));
    R(3) = R(27) + 1156;
    R(4) = R(28) + 84;
    BL(0x8083CF74u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1160;
    R(4) = sp + 40;
    R(5) = R(27) + 1128;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x8083CF98u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1160;
    BL(0x8083CFA0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(27) + 1160;
    R(4) = R(27) + 1108;
    BL(0x8083CFACu, hle_fn_8016A000);
    R(3) = R(27) + 1156;
    R(4) = R(28) + 100;
    BL(0x8083CFB8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(29, R(3));
    R(3) = R(27) + 1352;
    R(4) = sp + 36;
    gm_set_u32(sp + 36, R(30));
    R(5) = sp + 32;
    R(6) = R(27) + 1128;
    R(7) = 0;
    BL(0x8083CFDCu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 52, R(29));
    R(3) = R(27) + 1352;
    R(4) = R(27) + 1160;
    R(5) = sp + 52;
    R(6) = 1;
    BL(0x8083CFF4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(27) + 1160;
    LFS(1, F_1_8ADC);
    R(4) = R(27) + 1352;
    BL(0x8083D008u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(27) + 1156;
    R(4) = R(28) + 84;
    BL(0x8083D014u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(29, R(3));
    R(3) = R(27) + 1408;
    R(4) = sp + 28;
    gm_set_u32(sp + 28, R(30));
    R(5) = sp + 24;
    R(6) = R(27) + 1128;
    R(7) = 0;
    R(8) = 1;
    BL(0x8083D03Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 48, R(29));
    R(3) = R(27) + 1408;
    R(4) = R(27) + 1160;
    R(5) = sp + 48;
    R(6) = 0;
    R(7) = 1;
    BL(0x8083D058u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(27) + 1160);
    R(3) = R(27) + 1160;
    R(4) = R(27) + 1408;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083D070u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(29, 0x80940000u);
    R(3) = R(27) + 1408;
    LFS(1, F_0_8AE0);
    R(4) = 0;
    BL(0x8083D084u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(29) - 29984);
    R(3) = R(27) + 1408;
    R(4) = 0;
    BL(0x8083D094u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(27) + 1156;
    R(4) = R(28) + 112;
    BL(0x8083D0A0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1224;
    R(4) = sp + 20;
    R(5) = R(27) + 1128;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8083D0C4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1224;
    BL(0x8083D0CCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(27) + 1224;
    R(4) = R(27) + 1116;
    BL(0x8083D0D8u, hle_fn_8016A000);
    R(3) = R(27) + 1156;
    R(4) = R(28) + 112;
    BL(0x8083D0E4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1452;
    R(4) = sp + 16;
    gm_set_u32(sp + 16, R(30));
    R(5) = sp + 12;
    R(6) = R(27) + 1128;
    R(7) = 0;
    R(8) = 1;
    BL(0x8083D10Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 44, R(31));
    R(3) = R(27) + 1452;
    R(4) = R(27) + 1224;
    R(5) = sp + 44;
    R(6) = 0;
    R(7) = 1;
    BL(0x8083D128u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(27) + 1224);
    R(3) = R(27) + 1224;
    R(4) = R(27) + 1452;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083D140u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(29) - 29984);
    R(3) = R(27) + 1452;
    R(4) = 0;
    BL(0x8083D150u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(29) - 29984);
    R(3) = R(27) + 1452;
    R(4) = 0;
    BL(0x8083D160u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(27) + 1156;
    R(4) = R(28) + 132;
    BL(0x8083D16Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1288;
    R(4) = sp + 8;
    R(5) = R(27) + 1128;
    R(6) = 37;
    R(7) = 1;
    R(8) = 0;
    BL(0x8083D18Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1288;
    BL(0x8083D194u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(27) + 1128;
    BL(0x8083D19Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 80;
}

/* 0x8083D1C0: not read further (by use): calls checkHead__5dBc_cFUl, fn_800656C0; fields + 992, + 1072, + 1637 */
static void lrb_3d1c0(GM_CTX) {
    I2_FN(0x8083D1C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(30, 0);
    gm_set_u32(R(4) + 0, R(30));
    R(6) = 0x80940000u;
    R(5) = 0x80940000u;
    NV_R(29, gm_u32(R(3) + 992));
    NV_R(27, R(3));
    LFS(30, F_M92);
    NV_R(28, R(4));
    LFS(31, F_0_8AE0);
    for (;;) {
        if (CMPS(R(29), 0) == 0) break;
        GM_LOOP();
        NV_R(31, gm_u32(R(29) + 4));
        R(0) = gm_u8(R(31) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_27 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x2u) != 0) skip_27 = 1;
        }
        int skip_30 = 0;
        if (!skip_27) {
            R(0) = gm_u8(R(27) + 1637);
            NV_R(30, R(30) + 1);
            R(0) = rotl32(R(0), 25) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 4308);
                R(0) = R(0) & 0x2u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(28) + 0);
                    R(0) = R(0) | 0x1u;
                    gm_set_u32(R(28) + 0, R(0));
                }
            }
            R(0) = gm_u32(R(31) + 4308);
            R(0) = R(0) & 0x20u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(28) + 0);
                R(0) = R(0) | 0x2u;
                gm_set_u32(R(28) + 0, R(0));
            }
            R(0) = gm_u32(R(31) + 4308);
            R(0) = R(0) & 0x40u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                skip_30 = 1;
            }
            if (!skip_30) {
                R(0) = gm_u32(R(28) + 0);
                R(0) = R(0) | 0x4u;
                gm_set_u32(R(28) + 0, R(0));
                skip_30 = 1;
            }
        }
        if (!skip_30) {
            if (CMPU(R(0), 0x3u) == 0) {
                R(3) = R(31) + 492;
                R(4) = 0;
                BL(0x8083D294u, checkHead__5dBc_cFUl_8006EF40);
                if (CMPS(R(3), 0) == 0) {
                    skip_30 = 1;
                }
                if (!skip_30) {
                    LFS(0, R(29) + 36);
                    R(0) = 0;
                    FS(0, F(0) + F(30));
                    cr_fcmp(ctx, 0, F(0), F(31));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = 1;
                    }
                    gm_set_u8(R(31) + 1113, (uint8_t)R(0));
                    R(0) = ld16(base, (R(31) + 8));
                    if (CMPU(R(0), 0x85u) == 0) {
                        R(0) = gm_u8(R(31) + 842);
                        R(0) = R(0) | 0x4u;
                        gm_set_u8(R(31) + 842, (uint8_t)R(0));
                        skip_30 = 1;
                    }
                    if (!skip_30) {
                        cr_cmp_u(ctx, 0, R(0), 0x193u);
                        int skip_28 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            if (CMPU(R(0), 0x191u) != 0) {
                                if (CMPU(R(0), 0x3Cu) != 0) skip_28 = 1;
                            }
                        }
                        if (!skip_28) {
                            R(0) = gm_u8(R(27) + 1072);
                            R(3) = R(31);
                            R(5) = 1;
                            R(4) = (int8_t)R(0);
                            BL(0x8083D300u, fn_800656C0);
                            skip_30 = 1;
                        }
                        if (!skip_30) {
                            R(0) = gm_u8(R(27) + 1072);
                            R(3) = R(31);
                            R(5) = 0;
                            R(4) = (int8_t)R(0);
                            BL(0x8083D318u, fn_800656C0);
                            skip_30 = 1;
                        }
                    }
                }
            }
            if (!skip_30) {
                if (CMPS(R(0), 0) == 0) {
                    R(0) = ld16(base, (R(31) + 8));
                    if (CMPU(R(0), 0x19Bu) == 0) {
                        R(3) = R(31) + 492;
                        R(4) = 0;
                        BL(0x8083D33Cu, checkHead__5dBc_cFUl_8006EF40);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u8(R(31) + 842);
                            R(0) = R(0) | 0x4u;
                            gm_set_u8(R(31) + 842, (uint8_t)R(0));
                        }
                    }
                }
            }
        }
        NV_R(29, gm_u32(R(29) + 12));
    }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(30);
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 32;
}

/* 0x8083D390: not read further (by use): no calls; fields + 992, + 1496, + 1510 */
static void lrb_3d390(GM_CTX) {
    I2_FN(0x8083D390u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, R(3));
    NV_R(30, sp + 8);
    NV_R(29, 1);
    gm_set_u32(sp + 8, R(0));
    NV_R(28, gm_u32(R(3) + 992));
    gm_set_u32(sp + 12, R(0));
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 20, R(0));
    for (;;) {
        if (CMPS(R(28), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(28) + 4);
        R(0) = gm_u8(R(3) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_31 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x2u) != 0) skip_31 = 1;
        }
        if (!skip_31) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8083D3FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            if (CMPS(R(0), -1) != 0) {
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                gm_set_u32(R(30) + R(0), R(29));
            }
        }
        NV_R(28, gm_u32(R(28) + 12));
    }
    R(0) = 2;
    R(3) = R(31);
    R(4) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(5) = gm_u32(R(3) + 1560);
        if (CMPS(R(5), 0) == 0) {
            R(0) = gm_u32(R(4) + 0);
            if (CMPS(R(0), 1) == 0) {
                R(6) = 1;
            }
        }
        if (CMPS(R(5), 1) == 0) {
            R(0) = gm_u32(R(4) + 0);
            if (CMPS(R(0), 0) == 0) {
                R(6) = 1;
            }
        }
        R(0) = gm_u32(R(4) + 0);
        gm_set_u32(R(3) + 1560, R(0));
        R(5) = gm_u32(R(3) + 1564);
        if (CMPS(R(5), 0) == 0) {
            R(0) = gm_u32(R(4) + 4);
            if (CMPS(R(0), 1) == 0) {
                R(6) = 1;
            }
        }
        if (CMPS(R(5), 1) == 0) {
            R(0) = gm_u32(R(4) + 4);
            if (CMPS(R(0), 0) == 0) {
                R(6) = 1;
            }
        }
        R(0) = gm_u32(R(4) + 4);
        R(7) = R(7) + 1;
        gm_set_u32(R(3) + 1564, R(0));
        R(3) = R(3) + 8;
        R(4) = R(4) + 8;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    if (CMPS(R(6), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 1510));
        st16(base, (R(31) + 1496), R(0));
    }
}

/* 0x8083D4F0: not read further (by use): calls fn_800B3980; fields + 1072 */
static void lrb_3d4f0(GM_CTX) {
    I2_FN(0x8083D4F0u);
    R(3) = gm_u8(R(3) + 1072);
    R(0) = (int8_t)R(3);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
    }
    R(3) = (int8_t)R(3);
    R(4) = LRB_RO_8A98;
    LFS(1, R(4) + 4);
    LFS(2, R(4) + 8);
    BL(0x8083D524u, fn_800B3980);
    R(0) = (int16_t)R(3);
    if (CMPS(R(0), -1280) < 0) {
        R(3) = -1280;
        return;
    }
    if (CMPS(R(0), 1280) > 0) {
        R(3) = 1280;
    }
}

/* 0x8083D560: not read further (by use): no calls; fields + 1635, + 1637 */
static void lrb_3d560(GM_CTX) {
    R(0) = R(4) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(3) + 1637);
        R(0) = 120;
        gm_set_u8(R(3) + 1635, (uint8_t)R(0));
        R(4) = R(4) | 0x80u;
        gm_set_u8(R(3) + 1637, (uint8_t)R(4));
    }
    R(4) = gm_u8(R(3) + 1635);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u8(R(3) + 1635, (uint8_t)R(0));
        R(0) = R(0) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 1637);
            R(0) = R(0) & 0xFFFFFF7Fu;
            gm_set_u8(R(3) + 1637, (uint8_t)R(0));
        }
    }
    R(0) = gm_u8(R(3) + 1637);
    R(3) = rotl32(R(0), 25) & 0x1u;
}

/* 0x8083D5B0: not read further (by use): calls fn_8015F2E0; fields + 260, + 1635 */
static void lrb_3d5b0(GM_CTX) {
    I2_FN(0x8083D5B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    st16(base, sp + 8, R(0));
    R(0) = gm_u8(R(3) + 1635);
    if (CMPU(R(0), 0x3Cu) < 0) {
        R(3) = sp + 8;
        R(5) = 1;
        R(6) = 128;
        BL(0x8083D5E8u, hle_fn_8015F2E0);
    }
    R(0) = (int16_t)ld16(base, sp + 8);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    NV_R(31, gm_u32(sp + 28));
    R(3) = (int16_t)ld16(base, sp + 8);
}

/* 0x8083D610: not read further (by use): no calls */
static void lrb_3d610(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 1516, R(0));
}

/* 0x8083D620: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void lrb_3d620(GM_CTX) {
    I2_FN(0x8083D620u);
    R(3) = 463;
    R(4) = 0;
    BL(0x8083D638u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    }
}

/* 0x8083D660: not read further (by use): calls lrb_3d560, lrb_3dba0, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80199390; fields + 0, + 176, + 188, + 1496, + 1510, + 1622 */
static void lrb_3d660(GM_CTX) {
    I2_FN(0x8083D660u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    FU(31) = FU(1);
    NV_R(27, R(3));
    NV_R(30, LRB_RO_8A60);
    BL(0x8083D690u, hle_fn_2_CFDB0);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(4) = R(30) + 192;
    LFS(3, R(4) + R(0));
    NV_R(31, R(3));
    LFS(1, R(27) + AC_POS_Y);
    LFS(0, R(30) + 204);
    FS(2, F(1) + F(3));
    STFS(R(27) + AC_SPEED_Y, 3);
    FS(1, F(31) - F(0));
    STFS(R(27) + AC_POS_Y, 2);
    if (wm_fge(GM_PASS, 2, 1)) {
        LFS(0, R(27) + AC_LAST_POS_Y);
        STFS(R(27) + AC_POS_Y, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = (int16_t)ld16(base, (R(27) + 1510));
            st16(base, (R(27) + 1496), R(0));
        }
        R(3) = R(27);
        R(4) = 4;
        R(5) = 192;
        BL(0x8083D6ECu, hle_fn_2_D03F0);
    } else {
        R(3) = 0x80430000u;
        NV_R(29, gm_u32(R(27) + 0));
        NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = R(27) + AC_POS_X;
        BL(0x8083D708u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(28);
        R(5) = R(29);
        R(6) = sp + 8;
        R(4) = 687;
        R(7) = 0;
        BL(0x8083D720u, fn_80199390);
        R(0) = rotl32(R(31), 1) & 0x1FEu;
        R(4) = R(30) + 200;
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        R(3) = R(27);
        R(6) = (int16_t)ld16(base, (R(27) + 1622));
        R(4) = 64;
        R(5) = 384;
        R(0) = R(6) + R(0);
        st16(base, (R(27) + 1622), R(0));
        BL(0x8083D748u, hle_fn_2_D03F0);
    }
    R(11) = sp + 48;
}

/* 0x8083D770: not read further (by use): no calls */
static void lrb_3d770(GM_CTX) {
    R(3) = 0x80430000u;
    FS(0, F(1) - F(2));
    R(3) = gm_u32(R(3) - 25088);
    LFS(3, R(3) + 60);
    LFS(4, R(3) + 68);
    cr_fcmp(ctx, 0, F(3), F(0));
    FS(3, F(3) - F(4));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        FS(0, F(1) + F(2));
        if (wm_fle(GM_PASS, 3, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8083D7C0: not read further (by use): calls getPlayer__9daPyMng_cFi, isFoot__5dBc_cFv, lrb_3d770 */
static void lrb_3d7c0(GM_CTX) {
    I2_FN(0x8083D7C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(29, 0x80940000u);
    NV_R(26, R(3));
    LFS(30, F_0_8AE0);
    NV_R(28, 1);
    NV_R(27, 0);
    NV_R(30, 0x80430000u);
    FU(31) = FU(30);
    for (;;) {
        R(0) = gm_u8(R(30) - 25432);
        R(0) = R(28) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27);
            BL(0x8083D814u, hle_getPlayer__9daPyMng_cFi);
            NV_R(31, R(3));
            R(3) = R(3) + 492;
            BL(0x8083D820u, isFoot__5dBc_cFv_80070CB0);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 176);
                R(3) = R(26);
                LFS(2, R(31) + 172);
                LFS(0, R(31) + 180);
                STFS(sp + 8, 2);
                LFS(2, R(29) - 29984);
                STFS(sp + 12, 1);
                STFS(sp + 16, 0);
                BL(0x8083D84Cu, hle_fn_2_CFFC0);
                if (CMPS(R(3), 0) != 0) {
                    cr_fcmp(ctx, 0, F(30), F(31));
                    if (CR_BIT(ctx, 2)) {
                        LFS(30, sp + 12);
                    } else {
                        LFS(0, sp + 12);
                        if (wm_fge(GM_PASS, 30, 0)) {
                            FU(30) = FU(0);
                        }
                    }
                }
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(28, rotl32(R(28), 1) & 0xFEu);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    FU(1) = FU(30);
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x8083D8C0: not read further (by use): calls search__7fBase_cFUi; fields + 1516 */
static void lrb_3d8c0(GM_CTX) {
    I2_FN(0x8083D8C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(3) = gm_u32(R(3) + 1516);
    BL(0x8083D8DCu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80940000u;
        LFS(2, R(3) + 176);
        LFS(0, F_64);
        LFS(1, R(3) + 180);
        LFS(3, R(3) + 172);
        FS(0, F(2) - F(0));
        STFS(sp + 8, 3);
        R(3) = 1;
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        STFS(R(31) + 0, 0);
    } else {
        R(3) = 0;
    }
}

/* 0x8083D930: not read further (by use): calls lrb_3d8c0; fields + 176 */
static void lrb_3d930(GM_CTX) {
    I2_FN(0x8083D930u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    FU(30) = FU(1);
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) - 25088);
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(4) + 60);
    FS(0, F(0) - F(1));
    LFS(3, R(4) + 68);
    FS(31, F(2) - F(3));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        FS(0, F(2) + F(1));
        STFS(R(3) + 176, 0);
    }
    R(3) = R(31);
    R(4) = sp + 8;
    BL(0x8083D990u, hle_fn_2_D0110);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + AC_POS_Y);
        FS(0, F(0) + F(30));
        cr_fcmp(ctx, 0, F(31), F(0));
        if (CR_BIT(ctx, 1)) {
            FS(1, F(31) - F(30));
            LFS(0, sp + 8);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                STFS(R(31) + AC_POS_Y, 1);
            }
        }
    }
}

/* 0x8083D9E0: not read further (by use): calls lrb_3d7c0, lrb_3d8c0; fields + 1524, + 1584 */
static void lrb_3d9e0(GM_CTX) {
    I2_FN(0x8083D9E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x8083D9FCu, hle_fn_2_D0010);
    R(3) = 0x80940000u;
    F(2) = frsp(F(1));
    LFS(0, F_0_8AE0);
    STFS(R(30) + 1584, 1);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(0, R(30) + 1524);
        LFS(1, F_16_8AF8);
        NV_R(31, 0);
        FS(1, F(2) - F(1));
        STFS(R(30) + 1584, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + 1584, 0);
            NV_R(31, 1);
        }
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x8083DA48u, hle_fn_2_D0110);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(30) + 1584);
            LFS(0, sp + 8);
            if (wm_fge(GM_PASS, 1, 0)) {
                STFS(R(30) + 1584, 0);
            }
            if (CMPS(R(31), 0) != 0) {
                R(3) = 2;
                return;
            }
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8083DAA0: not read further (by use): calls lrb_3d770, lrb_3d930, lrb_3d7c0, lrb_3d9e0; fields + 176, + 1600 */
static void lrb_3daa0(GM_CTX) {
    I2_FN(0x8083DAA0u);
    NV_R(31, 0x80940000u);
    LFS(2, F_18);
    NV_R(30, R(4));
    NV_R(29, R(3));
    LFS(1, R(3) + AC_POS_Y);
    BL(0x8083DAD0u, hle_fn_2_CFFC0);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(31) - 29904);
        R(3) = R(29);
        BL(0x8083DAE4u, hle_fn_2_D0180);
        if (CMPS(R(30), 1) != 0) {
            return;
        }
        R(0) = 1;
        gm_set_u32(R(29) + 1600, R(0));
        return;
    }
    if (CMPS(R(30), 1) == 0) {
        R(0) = gm_u32(R(29) + 1600);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(29);
            BL(0x8083DB14u, hle_fn_2_D0010);
            LFS(2, R(29) + AC_POS_Y);
            R(3) = 0x80940000u;
            LFS(0, F_160);
            FS(1, F(1) - F(2));
            FU(1) = FU(1) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                return;
            }
        }
    }
    R(3) = R(29);
    BL(0x8083DB3Cu, hle_fn_2_D0230);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    R(0) = 0;
    gm_set_u32(R(29) + 1600, R(0));
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 1) == 0) {
            R(0) = 2;
            gm_set_u8(R(29) + 1628, (uint8_t)R(0));
            return;
        }
        if (CMPS(R(3), 2) != 0) {
            return;
        }
        R(0) = 2;
        gm_set_u8(R(29) + 1628, (uint8_t)R(0));
        return;
    }
    R(0) = 2;
    gm_set_u8(R(29) + 1628, (uint8_t)R(0));
}

/* 0x8083DBA0: not read further (by use): no calls; fields + 1512, + 1616, + 1636 */
static void lrb_3dba0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1512);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 1636);
        if (CMPS(R(0), 0) == 0) {
            R(0) = (int16_t)ld16(base, (R(3) + 1616));
            R(0) = R(0) + R(4);
            st16(base, (R(3) + 1616), R(0));
            R(0) = (int16_t)R(0);
            if (CMPS(R(0), R(5)) < 0) return;
            R(0) = 1;
            st16(base, (R(3) + 1616), R(5));
            gm_set_u8(R(3) + 1636, (uint8_t)R(0));
            return;
        }
        R(0) = (int16_t)ld16(base, (R(3) + 1616));
        R(0) = R(0) - R(4);
        st16(base, (R(3) + 1616), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if ((CR_BIT(ctx, 1))) return;
        R(0) = 0;
        st16(base, (R(3) + 1616), R(0));
        gm_set_u8(R(3) + 1636, (uint8_t)R(0));
        return;
    }
    R(0) = 0;
    st16(base, (R(3) + 1616), R(0));
    gm_set_u8(R(3) + 1636, (uint8_t)R(0));
}

/* 0x8083DC20: not read further (by use): calls fn_800D8B00; fields + 1072 */
static void lrb_3dc20(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u8(R(3) + 1072);
    R(3) = gm_u32(QUAKE_P);
    R(5) = 5;
    R(6) = 2;
    R(4) = (int8_t)R(0);
    R(7) = 0;
    R(8) = 0;
    hle_fn_800D8B00(ctx, base); return;
}

/* 0x8083DC50: not read further (by use): calls fn_80043A30, hideFukidashiTemporarily__8dGameComFiii, getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 1544 */
static void lrb_3dc50(GM_CTX) {
    I2_FN(0x8083DC50u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = ld16(base, (R(3) + 1544));
    if (CMPS(R(0), 0) != 0) {
        R(4) = (int8_t)R(4);
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 0)) {
            BL(0x8083DC88u, fn_80043A30);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                st16(base, (R(29) + 1544), R(0));
            }
        }
    }
    R(0) = ld16(base, (R(29) + 1544));
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int8_t)R(30);
        if (CMPS(R(3), -1) != 0) {
            NV_R(31, 0);
            gm_set_u32(R(29) + 1552, R(31));
            R(4) = 12;
            R(5) = 20;
            BL(0x8083DCC4u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
            gm_set_u32(R(29) + 1608, R(31));
            R(3) = (int8_t)R(30);
            BL(0x8083DCD0u, getRemotePlayer__6dAudioFi_80069530);
            R(4) = 0x80430000u;
            NV_R(31, R(3));
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 8;
            R(4) = R(29) + AC_POS_X;
            BL(0x8083DCE8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(6) = R(31);
            R(5) = sp + 8;
            R(4) = 679;
            BL(0x8083DCFCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8083DD30: probably a sound at a position (startSound / holdSound); calls getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, lrb_3dc20; fields + 1072 (by use) */
static void lrb_playSound_dd30(GM_CTX) {
    I2_FN(0x8083DD30u);
    gptr sp = gm_frame_sp;
    R(0) = 1;
    NV_R(29, R(3));
    gm_set_u32(R(3) + 1608, R(0));
    R(3) = gm_u8(R(3) + 1072);
    R(3) = (int8_t)R(3);
    BL(0x8083DD60u, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x8083DD78u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = sp + 8;
    R(4) = 678;
    BL(0x8083DD8Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(29);
    BL(0x8083DD94u, hle_fn_2_D0470);
}

/* 0x8083DDB0: not read further (by use): calls hideFukidashiForLevel__8dGameComFiii; fields + 1072, + 1552 */
static void lrb_3ddb0(GM_CTX) {
    I2_FN(0x8083DDB0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1552);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1552, R(0));
    if (CMPS(R(0), 2) >= 0) {
        R(3) = gm_u8(R(3) + 1072);
        R(4) = 12;
        R(5) = 0;
        R(3) = (int8_t)R(3);
        BL(0x8083DDECu, hideFukidashiForLevel__8dGameComFiii_800B3720);
        R(3) = 0;
        R(0) = 2;
        gm_set_u32(R(31) + 1608, R(3));
        gm_set_u32(R(31) + 1552, R(0));
    }
}

/* 0x8083DE10: not read further (by use): calls showFukidashi__8dGameComFii; fields + 1072, + 1608 */
static void lrb_3de10(GM_CTX) {
    R(0) = gm_u8(R(3) + 1072);
    R(6) = 0;
    R(5) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
    int skip_32 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_32 = 1;
    }
    int skip_33 = 0;
    if (!skip_32) {
        R(0) = gm_u32(R(3) + 1608);
        if (CMPS(R(0), 0) == 0) {
            skip_33 = 1;
        }
        if (!skip_33) {
            R(4) = 0x80430000u;
            R(0) = ((int32_t)R(5) * 572);
            R(4) = gm_u32(R(4) - 23776);
            R(4) = R(4) + R(0);
            R(0) = gm_u8(R(4) + 897);
            if (CMPS(R(0), 0) == 0) {
                R(6) = 1;
                skip_33 = 1;
            }
            if (!skip_33) {
                R(0) = gm_u32(R(4) + 872);
                if (CMPS(R(0), 12) != 0) {
                    skip_33 = 1;
                }
                if (!skip_33) {
                    R(6) = 1;
                    skip_33 = 1;
                }
            }
        }
    }
    if (!skip_33) {
        R(0) = 0;
        gm_set_u32(R(3) + 1608, R(0));
    }
    if (CMPS(R(6), 0) == 0) return;
    R(3) = gm_u8(R(3) + 1072);
    R(4) = 12;
    R(3) = (int8_t)R(3);
    showFukidashi__8dGameComFii_800B3600(ctx, base); return;
}

/* 0x8083DE88: (empty; no StateID or vtable here refers to it) (by use) */
static void lrb_noop_3de88(GM_CTX) {
    return;
}

/* 0x8083DE90: daRemoconBalance_c::initializeState_SearchID (its StateID's, sinit) */
static void lrb_initializeState_SearchID(GM_CTX) {
    return;
}

/* 0x8083DEA0: daRemoconBalance_c::finalizeState_SearchID (its StateID's, sinit) */
static void lrb_finalizeState_SearchID(GM_CTX) {
    return;
}

/* 0x8083DEB0: daRemoconBalance_c::executeState_SearchID (its StateID's, sinit) */
static void lrb_executeState_SearchID(GM_CTX) {
    I2_FN(0x8083DEB0u);
    NV_R(31, R(3));
    BL(0x8083DEC8u, hle_fn_2_CFE70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8083DEDCu, hle_fn_2_CFE60);
        R(0) = gm_u32(R(31) + 1596);
        if (CMPS(R(0), 2) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LRB_SID_MOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x8083DF04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LRB_SID_WAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8083DF24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8083DF40: daRemoconBalance_c::initializeState_Wait (its StateID's, sinit) */
static void lrb_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x8083DF50: daRemoconBalance_c::finalizeState_Wait (its StateID's, sinit) */
static void lrb_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8083DF60: daRemoconBalance_c::executeState_Wait (its StateID's, sinit) */
static void lrb_executeState_Wait(GM_CTX) {
    I2_FN(0x8083DF60u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x8083DF7Cu, fn_800441E0);
    R(3) = R(31);
    R(4) = sp + 12;
    BL(0x8083DF88u, hle_fn_2_CFA10);
    R(4) = gm_u8(sp + 8);
    R(0) = (int8_t)R(4);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = -1;
        gm_set_u8(R(31) + 1072, (uint8_t)R(0));
    } else {
        R(0) = gm_u8(R(31) + 1072);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            gm_set_u8(R(31) + 1072, (uint8_t)R(4));
        }
    }
    R(0) = gm_u8(R(31) + 1630);
    if (CMPS(R(3), R(0)) >= 0) {
        R(0) = gm_u8(R(31) + 1072);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(31);
            BL(0x8083DFD0u, hle_fn_2_D0580);
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LRB_SID_MOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x8083DFECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(31);
    BL(0x8083DFF4u, hle_fn_2_D0660);
    R(3) = R(31);
    R(4) = 4;
    R(5) = 192;
    BL(0x8083E004u, hle_fn_2_D03F0);
}

/* 0x8083E020: daRemoconBalance_c::initializeState_Move (its StateID's, sinit) */
static void lrb_initializeState_Move(GM_CTX) {
    return;
}

/* 0x8083E030: daRemoconBalance_c::finalizeState_Move (its StateID's, sinit) */
static void lrb_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x8083E040: daRemoconBalance_c::executeState_Move (its StateID's, sinit) */
static void lrb_executeState_Move(GM_CTX) {
    I2_FN(0x8083E040u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 64, R(0));
    NV_R(29, R(3));
    NV_R(30, LRB_RO_8A60);
    R(4) = sp + 8;
    gm_set_u32(sp + 72, R(0));
    BL(0x8083E084u, fn_800441E0);
    NV_R(31, R(3));
    R(3) = R(29);
    R(4) = sp + 12;
    BL(0x8083E094u, hle_fn_2_CFA10);
    R(5) = R(31) & 0xFFu;
    CR0(ctx, R(5));
    int skip_35 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 1072);
        R(3) = R(29);
        R(4) = (int8_t)R(0);
        BL(0x8083E0ACu, hle_fn_2_D04A0);
        if (CMPS(R(3), 0) == 0) {
            skip_35 = 1;
        }
        if (!skip_35) {
            R(0) = -1;
            gm_set_u8(R(29) + 1072, (uint8_t)R(0));
            skip_35 = 1;
        }
    }
    if (!skip_35) {
        R(0) = gm_u8(R(29) + 1072);
        R(3) = R(30) + 216;
        R(4) = (int8_t)R(0);
        R(0) = gm_u8(R(3) + R(4));
        R(0) = R(0) & R(5);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(4), -1) != 0) {
                R(3) = R(29);
                BL(0x8083E0E8u, hle_fn_2_D04A0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = -1;
                    gm_set_u8(R(29) + 1072, (uint8_t)R(0));
                }
            }
        }
        R(0) = gm_u8(R(29) + 1072);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u8(sp + 8);
            gm_set_u8(R(29) + 1072, (uint8_t)R(0));
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(29);
                BL(0x8083E11Cu, hle_fn_2_D0580);
            }
        }
        R(3) = gm_u8(R(29) + 1072);
        R(0) = gm_u8(sp + 8);
        R(3) = (int8_t)R(3);
        R(0) = (int8_t)R(0);
        if (CMPS(R(3), R(0)) == 0) {
            R(0) = 1;
            st16(base, (R(29) + 1544), R(0));
        }
    }
    R(0) = gm_u8(R(29) + 1072);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 0)) {
        R(3) = 10;
        R(5) = 1;
        R(4) = 0;
        R(0) = 30;
        gm_set_u32(R(29) + 1576, R(3));
        R(3) = R(29);
        gm_set_u8(R(29) + 1629, (uint8_t)R(5));
        gm_set_u8(R(29) + 1628, (uint8_t)R(4));
        st16(base, (R(29) + 1626), R(0));
        BL(0x8083E170u, hle_fn_2_CFD40);
        R(0) = R(3);
        R(3) = R(29);
        R(0) = (uint32_t)-(int32_t)R(0);
        R(4) = (int16_t)R(0);
        BL(0x8083E184u, hle_fn_2_CFE00);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(4) = R(30) + 56;
        R(3) = (int16_t)R(0);
        LFS(0, R(29) + AC_SPEED_X);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 68, R(3));
        R(0) = 1280;
        { uint32_t ea_ = (R(30) + 176); FU(5) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 64; FU(2) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 76, R(0));
        FS(2, F(2) - F(5));
        LFS(4, R(4) + 16);
        { uint32_t ea_ = sp + 72; FU(1) = ld64(base, ea_); }
        gm_set_u32(sp + 68, R(3));
        FS(3, F(1) - F(5));
        LFS(6, R(4) + 20);
        FS(4, F(2) * F(4));
        { uint32_t ea_ = sp + 64; FU(1) = ld64(base, ea_); }
        gm_set_u32(sp + 76, R(0));
        FS(2, F(1) - F(5));
        STFS(R(29) + 1592, 0);
        FS(31, F(4) / F(3));
        { uint32_t ea_ = sp + 72; FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(sp + 12);
        R(0) = R(3) & 0x2u;
        CR0(ctx, R(0));
        FS(2, F(2) * F(6));
        FS(0, F(1) - F(5));
        FS(30, F(2) / F(0));
        int skip_36 = 0;
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(30) + 128);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 0)) {
                skip_36 = 1;
            }
            if (!skip_36) {
                STFS(R(29) + AC_SPEED_X, 0);
                skip_36 = 1;
            }
        }
        if (!skip_36) {
            R(0) = R(3) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 128);
                cr_fcmp(ctx, 0, F(31), F(0));
                if (!CR_BIT(ctx, 1)) {
                    skip_36 = 1;
                }
                if (!skip_36) {
                    STFS(R(29) + AC_SPEED_X, 0);
                    skip_36 = 1;
                }
            }
            if (!skip_36) {
                FU(0) = FU(31) & ~0x8000000000000000ull;
                R(3) = R(29) + AC_SPEED_X;
                FU(1) = FU(30);
                F(2) = frsp(F(0));
                BL(0x8083E240u, fn_8015F470);
                if (CMPS(R(3), 0) == 0) {
                    LFS(0, R(30) + 128);
                    cr_fcmp(ctx, 0, F(31), F(0));
                    if (CR_BIT(ctx, 2)) {
                        FU(1) = FU(30);
                        LFS(2, R(30) + 236);
                        R(3) = R(29) + AC_SPEED_X;
                        BL(0x8083E264u, fn_8015F470);
                    }
                }
                R(3) = R(30) + 56;
                LFS(1, R(29) + AC_SPEED_X);
                LFS(0, R(3) + 24);
                STFS(R(29) + AC_SPEED_MAX_X, 0);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    STFS(R(29) + AC_SPEED_X, 0);
                    skip_36 = 1;
                }
                if (!skip_36) {
                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        STFS(R(29) + AC_SPEED_X, 0);
                    }
                }
            }
        }
        LFS(1, R(29) + AC_POS_X);
        LFS(2, R(29) + AC_SPEED_X);
        LFS(0, R(30) + 128);
        FS(1, F(1) + F(2));
        cr_fcmp(ctx, 0, F(2), F(0));
        STFS(R(29) + AC_POS_X, 1);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(29) + AC_LAST_POS_X);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 240);
                R(4) = 0x80430000u;
                NV_R(26, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(3) = sp + 32;
                FS(0, F(0) * F(2));
                NV_R(28, gm_u32(R(29) + 0));
                R(4) = R(29) + AC_POS_X;
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 80; st64(base, ea_, FU(0)); }
                NV_R(27, gm_u32(sp + 84));
                BL(0x8083E2E8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(26);
                R(5) = R(28);
                R(6) = sp + 32;
                R(7) = (int16_t)R(27);
                R(4) = 689;
                R(8) = 0;
                BL(0x8083E304u, fn_801995A0);
            }
        }
        LFS(0, R(29) + AC_SPEED_X);
        LFS(1, R(30) + 128);
        cr_fcmp(ctx, 0, F(0), F(1));
        int skip_34 = 0;
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(29) + 1592);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 1)) skip_34 = 1;
        }
        int skip_37 = 0;
        if (!skip_34) {
            LFS(0, R(29) + AC_SPEED_X);
            LFS(1, R(30) + 128);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 1)) {
                skip_37 = 1;
            }
            if (!skip_37) {
                LFS(0, R(29) + 1592);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 0)) {
                    skip_37 = 1;
                }
            }
        }
        if (!skip_37) {
            R(3) = R(29);
            BL(0x8083E344u, hle_fn_2_D0600);
        }
        LFS(30, R(29) + AC_POS_Y);
        R(3) = gm_u32(R(29) + 1516);
        BL(0x8083E350u, hle_search__7fBase_cFUi);
        LFS(0, R(3) + 180);
        R(4) = 0;
        LFS(2, R(3) + 172);
        LFS(1, R(3) + 176);
        R(3) = R(29) + 492;
        STFS(sp + 52, 2);
        STFS(sp + 56, 1);
        STFS(sp + 60, 0);
        STFS(R(29) + AC_POS_Y, 1);
        BL(0x8083E378u, checkWall__5dBc_cFPf_8006FA40);
        STFS(R(29) + AC_POS_Y, 30);
        NV_R(28, R(3));
        LFS(1, sp + 56);
        R(3) = R(29);
        R(4) = gm_u32(sp + 12);
        BL(0x8083E390u, hle_fn_2_CFEB0);
        if (CMPS(R(28), 0) != 0) {
            R(0) = gm_u32(R(29) + 1604);
            LFS(0, R(30) + 128);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(R(29) + AC_SPEED_X, 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + 1612);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = 60;
                    gm_set_u32(R(29) + 1612, R(0));
                    R(3) = R(29);
                    R(4) = R(31) & 0xFFu;
                    BL(0x8083E3CCu, fn_800439B0);
                    R(0) = (int16_t)ld16(base, (R(29) + 1510));
                    st16(base, (R(29) + 1496), R(0));
                }
            }
        }
        LFS(1, R(30) + 244);
        LFS(0, R(29) + AC_SPEED_X);
        R(0) = (int16_t)ld16(base, (R(29) + 1624));
        FS(0, F(1) * F(0));
        gm_set_u32(R(29) + 1604, R(28));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 80; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 84);
        R(0) = R(0) + R(3);
        st16(base, (R(29) + 1624), R(0));
        R(3) = R(29);
        BL(0x8083E5FCu, hle_fn_2_D0660);
        R(11) = sp + 112;
        return;
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x8083E40Cu, hle_fn_2_CFE00);
    R(0) = gm_u8(R(29) + 1629);
    R(4) = 0;
    R(3) = gm_u8(R(29) + 1637);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u8(R(29) + 1635, (uint8_t)R(4));
    R(3) = R(3) & 0xFFFFFF7Fu;
    gm_set_u8(R(29) + 1637, (uint8_t)R(3));
    gm_set_u32(R(29) + 1604, R(4));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x8083E5FCu, hle_fn_2_D0660);
        R(11) = sp + 112;
        return;
    }
    R(0) = gm_u8(R(29) + 1628);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(29) + 1516);
        BL(0x8083E444u, hle_search__7fBase_cFUi);
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 180);
        LFS(2, R(3) + 172);
        R(3) = R(29);
        STFS(sp + 40, 2);
        R(4) = gm_u32(sp + 12);
        STFS(sp + 44, 1);
        STFS(sp + 48, 0);
        BL(0x8083E468u, hle_fn_2_CFEB0);
        R(0) = ld16(base, (R(29) + 1626));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(29);
            BL(0x8083E5FCu, hle_fn_2_D0660);
            R(11) = sp + 112;
            return;
        }
        R(0) = 1;
        gm_set_u8(R(29) + 1628, (uint8_t)R(0));
        R(3) = R(29);
        BL(0x8083E5FCu, hle_fn_2_D0660);
        R(11) = sp + 112;
        return;
    }
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x8083E494u, hle_fn_2_D02F0);
        R(3) = 0x80430000u;
        NV_R(26, gm_u32(R(29) + 0));
        NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 24;
        R(4) = R(29) + AC_POS_X;
        BL(0x8083E4ACu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(27);
        R(5) = R(26);
        R(6) = sp + 24;
        R(4) = 688;
        R(7) = 0;
        BL(0x8083E4C4u, fn_80199390);
        R(3) = R(29);
        R(4) = 64;
        R(5) = 384;
        BL(0x8083E4D4u, hle_fn_2_D03F0);
        R(3) = R(29);
        BL(0x8083E5FCu, hle_fn_2_D0660);
        R(11) = sp + 112;
        return;
    }
    if (CMPU(R(0), 0x2u) != 0) {
        if (CMPU(R(0), 0x4u) == 0) {
            R(3) = R(29);
            R(4) = 1;
            BL(0x8083E5E4u, hle_fn_2_D02F0);
            R(3) = R(29);
            R(4) = 4;
            R(5) = 192;
            BL(0x8083E5F4u, hle_fn_2_D03F0);
        }
        R(3) = R(29);
        BL(0x8083E5FCu, hle_fn_2_D0660);
        R(11) = sp + 112;
        return;
    }
    LFS(1, R(29) + AC_POS_Y);
    NV_R(28, 0);
    LFS(0, R(29) + 1584);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        NV_R(28, 1);
    }
    R(0) = rotl32(R(28), 2) & 0x3FCu;
    R(3) = R(30) + 224;
    LFS(1, R(3) + R(0));
    R(0) = rotl32(R(28), 1) & 0x1FEu;
    LFS(0, R(29) + AC_POS_Y);
    R(4) = R(30) + 232;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(3) = R(29);
    R(5) = (int16_t)ld16(base, (R(29) + 1622));
    FS(0, F(0) + F(1));
    STFS(R(29) + AC_SPEED_Y, 1);
    R(4) = 64;
    R(0) = R(5) + R(0);
    R(5) = 384;
    STFS(R(29) + AC_POS_Y, 0);
    st16(base, (R(29) + 1622), R(0));
    BL(0x8083E53Cu, hle_fn_2_D03F0);
    R(3) = 0x80430000u;
    NV_R(26, gm_u32(R(29) + 0));
    NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 16;
    R(4) = R(29) + AC_POS_X;
    BL(0x8083E554u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(27);
    R(5) = R(26);
    R(6) = sp + 16;
    R(4) = 688;
    R(7) = 0;
    BL(0x8083E56Cu, fn_80199390);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    R(0) = 0;
    int skip_38 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(29) + AC_POS_Y);
        LFS(0, R(29) + 1584);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            skip_38 = 1;
        }
        if (!skip_38) {
            R(0) = 1;
            skip_38 = 1;
        }
    }
    if (!skip_38) {
        LFS(1, R(29) + AC_POS_Y);
        LFS(0, R(29) + 1584);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
        }
    }
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(29);
        BL(0x8083E5FCu, hle_fn_2_D0660);
        R(11) = sp + 112;
        return;
    }
    LFS(0, R(29) + 1584);
    R(4) = 4;
    R(0) = (int16_t)ld16(base, (R(29) + 1510));
    R(3) = 0;
    STFS(R(29) + AC_POS_Y, 0);
    gm_set_u8(R(29) + 1628, (uint8_t)R(4));
    gm_set_u32(R(29) + 1600, R(3));
    st16(base, (R(29) + 1496), R(0));
    R(3) = R(29);
    BL(0x8083E5FCu, hle_fn_2_D0660);
    R(11) = sp + 112;
}

/* 0x8083E630: daRemoconBalance_c::dtor (vtable 0x80967CF8 + 0x48) */
static void lrb_dtor(GM_CTX) {
    I2_FN(0x8083E630u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1452;
        BL(0x8083E660u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1408;
        R(4) = -1;
        BL(0x8083E66Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x548u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8083E67Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1288;
        R(4) = -1;
        BL(0x8083E688u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1224;
        R(4) = -1;
        BL(0x8083E694u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1160;
        R(4) = -1;
        BL(0x8083E6A0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1128;
        R(4) = -1;
        BL(0x8083E6ACu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            { uint32_t a_ = R(30); R(3) = a_ + 0x3D0u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8083E6C4u, __dt__13BasicColliderFv_800DAE00);
            }
            R(3) = R(30);
            R(4) = 0;
            BL(0x8083E6D0u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8083E6E0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8083E700: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lrb_sinit(GM_CTX) {
    I2_FN(0x8083E700u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(28, LRB_PROFILE);
    R(3) = R(28) + 480;
    NV_R(27, gm_u32(R(28) + 480));
    R(6) = R(28) + 492;
    R(5) = R(28) + 504;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, LRB_BSS_B3E8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 588;
    R(10) = gm_u32(R(28) + 492);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 504);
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
    BL(0x8083E784u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LRB_DATA_7F1C);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80840000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 5760;
    R(10) = gm_u32(sp + 92);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x8083E7ECu, __register_global_object_8076D820);
    R(3) = R(28) + 516;
    R(6) = R(28) + 528;
    R(5) = R(28) + 540;
    NV_R(27, gm_u32(R(28) + 516));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 628;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 528);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 540);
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
    BL(0x8083E84Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 5760;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x8083E8A8u, __register_global_object_8076D820);
    R(3) = R(28) + 552;
    R(6) = R(28) + 564;
    R(5) = R(28) + 576;
    NV_R(27, gm_u32(R(28) + 552));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 664;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 564);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 576);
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
    BL(0x8083E908u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 5760;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 128;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 144, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8083E964u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o9_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj09) */
GM_HLE_INT (fn_2_C15C0, A(0), LF_SIZE) { lf_build(GM_PASS); }
GM_HLE_INT (fn_2_C16C0, A(0), LF_SIZE) { lf_2ee70(GM_PASS); }
GM_HLE_INT (fn_2_C16D0, A(0), LF_SIZE) { lf_2ee80(GM_PASS); }
GM_HLE_INT (fn_2_C16E0, A(0), LF_SIZE) { lf_2ee90(GM_PASS); }
GM_HLE_INT (fn_2_C16F0, A(0), LF_SIZE) { lf_2eea0(GM_PASS); }
GM_HLE_INT (fn_2_C1700, A(0), LF_SIZE) { lf_create(GM_PASS); }
GM_HLE_VOID(fn_2_C1830, A(0), LF_SIZE) { lf_createModel_efe0(GM_PASS); }
GM_HLE_INT (fn_2_C1980, A(0), LF_SIZE) { lf_execute(GM_PASS); }
GM_HLE_INT (fn_2_C19E0, A(0), LF_SIZE) { lf_preDraw(GM_PASS); }
GM_HLE_INT (fn_2_C1A60, A(0), LF_SIZE) { lf_draw(GM_PASS); }
GM_HLE_VOID(fn_2_C1A90, A(0), LF_SIZE) { lf_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_C1AA0, A(0), LF_SIZE) { lf_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_C1AB0, A(0), LF_SIZE) { lf_calcModel_f260(GM_PASS); }
GM_HLE_VOID(fn_2_C1BA0, A(0), LF_SIZE) { lf_2f350(GM_PASS); }
GM_HLE_VOID(fn_2_C1C20, A(0), LF_SIZE) { lf_2f3d0(GM_PASS); }
GM_HLE_VOID(fn_2_C1D90, A(0), LF_SIZE) { lf_2f540(GM_PASS); }
GM_HLE_VOID(fn_2_C1E80, A(0), LF_SIZE) { lf_2f630(GM_PASS); }
GM_HLE_VOID(fn_2_C1F40, A(0), LF_SIZE) { lf_2f6f0(GM_PASS); }
GM_HLE_INT (fn_2_C1F80, A(0), LF_SIZE) { lf_effect_f730(GM_PASS); }
GM_HLE_VOID(fn_2_C2020, A(0), LF_SIZE) { lf_playSound_f7d0(GM_PASS); }
GM_HLE_INT (fn_2_C20C0, A(0), LF_SIZE) { lf_2f870(GM_PASS); }
GM_HLE_VOID(fn_2_C21B0, A(0), LF_SIZE) { lf_effect_f960(GM_PASS); }
GM_HLE_VOID(fn_2_C2280, A(0), LF_SIZE) { lf_2fa30(GM_PASS); }
GM_HLE_VOID(fn_2_C22C0, A(0), LF_SIZE) { lf_2fa70(GM_PASS); }
GM_HLE_VOID(fn_2_C2300, A(0), LF_SIZE) { lf_effect_fab0(GM_PASS); }
GM_HLE_VOID(fn_2_C2330, A(0), LF_SIZE) { lf_2fae0(GM_PASS); }
GM_HLE_VOID(fn_2_C2350, A(0), LF_SIZE) { lf_noop_2fb00(GM_PASS); }
GM_HLE_VOID(fn_2_C2360, A(0), LF_SIZE) { lf_2fb10(GM_PASS); }
GM_HLE_VOID(fn_2_C2410, A(0), LF_SIZE) { lf_playSound_fbc0(GM_PASS); }
GM_HLE_VOID(fn_2_C2490, A(0), LF_SIZE) { lf_noop_2fc40(GM_PASS); }
GM_HLE_VOID(fn_2_C24A0, A(0), LF_SIZE) { lf_2fc50(GM_PASS); }
GM_HLE_VOID(fn_2_C2560, A(0), LF_SIZE) { lf_playSound_fd10(GM_PASS); }
GM_HLE_VOID(fn_2_C25F0, A(0), LF_SIZE) { lf_noop_2fda0(GM_PASS); }
GM_HLE_VOID(fn_2_C2600, A(0), LF_SIZE) { lf_2fdb0(GM_PASS); }
GM_HLE_VOID(fn_2_C2750, A(0), LF_SIZE) { lf_2ff00(GM_PASS); }
GM_HLE_VOID(fn_2_C27B0, A(0), LF_SIZE) { lf_noop_2ff60(GM_PASS); }
GM_HLE_VOID(fn_2_C27C0, A(0), LF_SIZE) { lf_noop_2ff70(GM_PASS); }
GM_HLE_VOID(fn_2_C27D0, A(0), LF_SIZE) { lf_sinit(GM_PASS); }
GM_HLE_INT (fn_2_C2EF0, A(0), LS_SIZE) { ls_build(GM_PASS); }
GM_HLE_INT (fn_2_C2F40, A(0), LS_SIZE) { ls_create(GM_PASS); }
GM_HLE_INT (fn_2_C2F70, A(0), LS_SIZE) { ls_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_C2F80, A(0), LS_SIZE) { o9_selftest(GM_PASS); ls_execute(GM_PASS); }
GM_HLE_INT (fn_2_C3410, A(0), LS_SIZE) { ls_draw(GM_PASS); }
GM_HLE_INT (fn_2_C3440, A(0), LS_SIZE) { ls_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C34A0, A(0), LB_SIZE) { lb_build(GM_PASS); }
GM_HLE_VOID(fn_2_C35F0, A(0), LB_SIZE) { lb_30da0(GM_PASS); }
GM_HLE_VOID(fn_2_C3670, A(0), LB_SIZE) { lb_30e20(GM_PASS); }
GM_HLE_INT (fn_2_C3800, A(0), LB_SIZE) { lb_30fb0(GM_PASS); }
GM_HLE_INT (fn_2_C3810, A(0), LB_SIZE) { lb_30fc0(GM_PASS); }
GM_HLE_INT (fn_2_C3820, A(0), LB_SIZE) { lb_30fd0(GM_PASS); }
GM_HLE_INT (fn_2_C3830, A(0), LB_SIZE) { lb_30fe0(GM_PASS); }
GM_HLE_INT (fn_2_C3840, A(0), LB_SIZE) { lb_30ff0(GM_PASS); }
GM_HLE_INT (fn_2_C3850, A(0), LB_SIZE) { lb_31000(GM_PASS); }
GM_HLE_INT (fn_2_C3860, A(0), LB_SIZE) { lb_31010(GM_PASS); }
GM_HLE_INT (fn_2_C3870, A(0), LB_SIZE) { lb_create(GM_PASS); }
GM_HLE_VOID(fn_2_C39A0, A(0), LB_SIZE) { lb_31150(GM_PASS); }
GM_HLE_VOID(fn_2_C3A00, A(0), LB_SIZE) { lb_effect_11b0(GM_PASS); }
GM_HLE_VOID(fn_2_C3B20, A(0), LB_SIZE) { lb_312d0(GM_PASS); }
GM_HLE_VOID(fn_2_C3B30, A(0), LB_SIZE) { lb_createModel_12e0(GM_PASS); }
GM_HLE_INT (fn_2_C3C80, A(0), LB_SIZE) { lb_execute(GM_PASS); }
GM_HLE_VOID(fn_2_C3DB0, A(0), LB_SIZE) { lb_31560(GM_PASS); }
GM_HLE_VOID(fn_2_C3DD0, A(0), LB_SIZE) { lb_31580(GM_PASS); }
GM_HLE_VOID(fn_2_C3DE0, A(0), LB_SIZE) { lb_31590(GM_PASS); }
GM_HLE_VOID(fn_2_C3E60, A(0), LB_SIZE) { lb_31610(GM_PASS); }
GM_HLE_VOID(fn_2_C3FB0, A(0), LB_SIZE) { lb_31760(GM_PASS); }
GM_HLE_VOID(fn_2_C4020, A(0), LB_SIZE) { lb_317d0(GM_PASS); }
GM_HLE_VOID(fn_2_C40A0, A(0), LB_SIZE) { lb_31850(GM_PASS); }
GM_HLE_VOID(fn_2_C4100, A(0), LB_SIZE) { lb_318b0(GM_PASS); }
GM_HLE_VOID(fn_2_C4110, A(0), LB_SIZE) { lb_noop_318c0(GM_PASS); }
GM_HLE_VOID(fn_2_C4120, A(0), LB_SIZE) { lb_318d0(GM_PASS); }
GM_HLE_VOID(fn_2_C4190, A(0), LB_SIZE) { lb_setAnim_1940(GM_PASS); }
GM_HLE_VOID(fn_2_C4230, A(0), LB_SIZE) { lb_noop_319e0(GM_PASS); }
GM_HLE_VOID(fn_2_C4240, A(0), LB_SIZE) { lb_319f0(GM_PASS); }
GM_HLE_VOID(fn_2_C42B0, A(0), LB_SIZE) { lb_initializeState_AttackSt(GM_PASS); }
GM_HLE_VOID(fn_2_C4330, A(0), LB_SIZE) { lb_finalizeState_AttackSt(GM_PASS); }
GM_HLE_VOID(fn_2_C4340, A(0), LB_SIZE) { lb_executeState_AttackSt(GM_PASS); }
GM_HLE_VOID(fn_2_C43B0, A(0), LB_SIZE) { lb_initializeState_AttackSearch(GM_PASS); }
GM_HLE_VOID(fn_2_C4430, A(0), LB_SIZE) { lb_finalizeState_AttackSearch(GM_PASS); }
GM_HLE_VOID(fn_2_C4440, A(0), LB_SIZE) { lb_executeState_AttackSearch(GM_PASS); }
GM_HLE_VOID(fn_2_C44B0, A(0), LB_SIZE) { lb_initializeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_2_C4530, A(0), LB_SIZE) { lb_finalizeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_2_C4540, A(0), LB_SIZE) { lb_executeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_2_C45B0, A(0), LB_SIZE) { lb_initializeState_AttackEnd(GM_PASS); }
GM_HLE_VOID(fn_2_C4630, A(0), LB_SIZE) { lb_finalizeState_AttackEnd(GM_PASS); }
GM_HLE_VOID(fn_2_C4640, A(0), LB_SIZE) { lb_executeState_AttackEnd(GM_PASS); }
GM_HLE_VOID(fn_2_C46B0, A(0), LB_SIZE) { lb_setAnim_1e60(GM_PASS); }
GM_HLE_VOID(fn_2_C4750, A(0), LB_SIZE) { lb_noop_31f00(GM_PASS); }
GM_HLE_VOID(fn_2_C4760, A(0), LB_SIZE) { lb_31f10(GM_PASS); }
GM_HLE_VOID(fn_2_C4870, A(0), LB_SIZE) { lb_playSound_2020(GM_PASS); }
GM_HLE_VOID(fn_2_C48C0, A(0), LB_SIZE) { lb_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_C4970, A(0), LB_SIZE) { lb_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_C4980, A(0), LB_SIZE) { lb_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_C49F0, A(0), LB_SIZE) { lb_setAnim_21a0(GM_PASS); }
GM_HLE_VOID(fn_2_C4AB0, A(0), LB_SIZE) { lb_noop_32260(GM_PASS); }
GM_HLE_VOID(fn_2_C4AC0, A(0), LB_SIZE) { lb_thunk_32270(GM_PASS); }
GM_HLE_VOID(fn_2_C4AD0, A(0), LB_SIZE) { lb_setAnim_2280(GM_PASS); }
GM_HLE_VOID(fn_2_C4B70, A(0), LB_SIZE) { lb_noop_32320(GM_PASS); }
GM_HLE_VOID(fn_2_C4B80, A(0), LB_SIZE) { lb_thunk_32330(GM_PASS); }
GM_HLE_VOID(fn_2_C4B90, A(0), LB_SIZE) { lb_setAnim_2340(GM_PASS); }
GM_HLE_VOID(fn_2_C4C30, A(0), LB_SIZE) { lb_noop_323e0(GM_PASS); }
GM_HLE_VOID(fn_2_C4C40, A(0), LB_SIZE) { lb_thunk_323f0(GM_PASS); }
GM_HLE_VOID(fn_2_C4C50, A(0), LB_SIZE) { lb_setAnim_2400(GM_PASS); }
GM_HLE_VOID(fn_2_C4CF0, A(0), LB_SIZE) { lb_noop_324a0(GM_PASS); }
GM_HLE_VOID(fn_2_C4D00, A(0), LB_SIZE) { lb_thunk_324b0(GM_PASS); }
GM_HLE_VOID(fn_2_C4D10, A(0), LB_SIZE) { lb_setAnim_24c0(GM_PASS); }
GM_HLE_VOID(fn_2_C4DB0, A(0), LB_SIZE) { lb_noop_32560(GM_PASS); }
GM_HLE_VOID(fn_2_C4DC0, A(0), LB_SIZE) { lb_thunk_32570(GM_PASS); }
GM_HLE_VOID(fn_2_C4DD0, A(0), LB_SIZE) { lb_32580(GM_PASS); }
GM_HLE_VOID(fn_2_C4E50, A(0), LB_SIZE) { lb_sinit(GM_PASS); }
GM_HLE_INT (fn_2_C5970, A(0), LB_SIZE) { lb_33120(GM_PASS); }
GM_HLE_VOID(fn_2_C5C60, A(0), LE_SIZE) { le_build(GM_PASS); }
GM_HLE_INT (fn_2_C5C90, A(0), LFM_SIZE) { lfm_build(GM_PASS); }
GM_HLE_INT (fn_2_C5D40, A(0), LFM_SIZE) { lfm_create(GM_PASS); }
GM_HLE_VOID(fn_2_C5DC0, A(0), LFM_SIZE) { lfm_createModel_3570(GM_PASS); }
GM_HLE_INT (fn_2_C5F00, A(0), LFM_SIZE) { lfm_336b0(GM_PASS); }
GM_HLE_INT (fn_2_C5FD0, A(0), LFM_SIZE) { lfm_execute(GM_PASS); }
GM_HLE_VOID(fn_2_C6030, A(0), LFM_SIZE) { lfm_calcModel_37e0(GM_PASS); }
GM_HLE_INT (fn_2_C60C0, A(0), LFM_SIZE) { lfm_draw(GM_PASS); }
GM_HLE_INT (fn_2_C60F0, A(0), LFM_SIZE) { lfm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_C6120, A(0), LFM_SIZE) { lfm_initializeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_C6130, A(0), LFM_SIZE) { lfm_finalizeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_C6140, A(0), LFM_SIZE) { lfm_executeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_C6150, A(0), LFM_SIZE) { lfm_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_C6160, A(0), LFM_SIZE) { lfm_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_C6170, A(0), LFM_SIZE) { lfm_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_C6180, A(0), LFM_SIZE) { lfm_33930(GM_PASS); }
GM_HLE_INT (fn_2_C6190, A(0), LFM_SIZE) { lfm_33940(GM_PASS); }
GM_HLE_INT (fn_2_C61A0, A(0), LFM_SIZE) { lfm_33950(GM_PASS); }
GM_HLE_INT (fn_2_C61B0, A(0), LFM_SIZE) { le_ctor(GM_PASS); }
GM_HLE_INT (fn_2_C6250, A(0), LFM_SIZE) { lfm_33a00(GM_PASS); }
GM_HLE_INT (fn_2_C62E0, A(0), LFM_SIZE) { lfm_stateIf60A0_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_C6360, A(0), LFM_SIZE) { lfm_createModel_3b10(GM_PASS); }
GM_HLE_INT (fn_2_C64A0, A(0), LFM_SIZE) { lfm_33c50(GM_PASS); }
GM_HLE_INT (fn_2_C6560, A(0), LFM_SIZE) { lfm_33d10(GM_PASS); }
GM_HLE_VOID(fn_2_C65C0, A(0), LFM_SIZE) { lfm_calcModel_3d70(GM_PASS); }
GM_HLE_INT (fn_2_C6620, A(0), LFM_SIZE) { lfm_33dd0(GM_PASS); }
GM_HLE_INT (fn_2_C6650, A(0), LFM_SIZE) { lfm_33e00(GM_PASS); }
GM_HLE_VOID(fn_2_C6680, A(0), LFM_SIZE) { lfm_noop_33e30(GM_PASS); }
GM_HLE_VOID(fn_2_C6690, A(0), LFM_SIZE) { lfm_noop_33e40(GM_PASS); }
GM_HLE_VOID(fn_2_C66A0, A(0), LFM_SIZE) { lfm_33e50(GM_PASS); }
GM_HLE_VOID(fn_2_C66B0, A(0), LFM_SIZE) { lfm_33e60(GM_PASS); }
GM_HLE_VOID(fn_2_C66E0, A(0), LFM_SIZE) { lfm_noop_33e90(GM_PASS); }
GM_HLE_VOID(fn_2_C66F0, A(0), LFM_SIZE) { lfm_33ea0(GM_PASS); }
GM_HLE_VOID(fn_2_C6780, A(0), LFM_SIZE) { lfm_noop_33f30(GM_PASS); }
GM_HLE_VOID(fn_2_C6790, A(0), LFM_SIZE) { lfm_noop_33f40(GM_PASS); }
GM_HLE_VOID(fn_2_C67A0, A(0), LFM_SIZE) { lfm_33f50(GM_PASS); }
GM_HLE_INT (fn_2_C6860, A(0), LFM_SIZE) { lfm_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_C68F0, A(0), LFM_SIZE) { lfm_sinit(GM_PASS); }
GM_HLE_INT (fn_2_C7240, A(0), LI_SIZE) { li_build(GM_PASS); }
GM_HLE_INT (fn_2_C72B0, A(0), LI_SIZE) { li_create(GM_PASS); }
GM_HLE_INT (fn_2_C74D0, A(0), LI_SIZE) { li_execute(GM_PASS); }
GM_HLE_INT (fn_2_C7580, A(0), LI_SIZE) { li_draw(GM_PASS); }
GM_HLE_INT (fn_2_C7640, A(0), LI_SIZE) { li_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_C76C0, A(0), LI_SIZE) { li_createModel_4e70(GM_PASS); }
GM_HLE_VOID(fn_2_C7770, A(0), LI_SIZE) { li_34f20(GM_PASS); }
GM_HLE_VOID(fn_2_C7900, A(0), LI_SIZE) { li_350b0(GM_PASS); }
GM_HLE_VOID(fn_2_C7950, A(0), LI_SIZE) { li_35100(GM_PASS); }
GM_HLE_VOID(fn_2_C7A60, A(0), LI_SIZE) { li_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_C7A70, A(0), LI_SIZE) { li_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_C7A80, A(0), LI_SIZE) { li_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_C7AE0, A(0), LI_SIZE) { li_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_C7AF0, A(0), LI_SIZE) { li_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_C7B00, A(0), LI_SIZE) { li_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_C7DA0, A(0), LI_SIZE) { li_initializeState_End(GM_PASS); }
GM_HLE_VOID(fn_2_C7DB0, A(0), LI_SIZE) { li_finalizeState_End(GM_PASS); }
GM_HLE_VOID(fn_2_C7DC0, A(0), LI_SIZE) { li_executeState_End(GM_PASS); }
GM_HLE_INT (fn_2_C7DD0, A(0), LI_SIZE) { li_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_C7E60, A(0), LI_SIZE) { li_sinit(GM_PASS); }
GM_HLE_INT (fn_2_C8260, A(0), LD_SIZE) { ld_build(GM_PASS); }
GM_HLE_INT (fn_2_C8360, A(0), LD_SIZE) { ld_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C83A0, A(0), LD_SIZE) { ld_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C83E0, A(0), LD_SIZE) { ld_stateMgr_dtor_5b90(GM_PASS); }
GM_HLE_INT (fn_2_C8440, A(0), LD_SIZE) { ld_stateMgr_dtor_5bf0(GM_PASS); }
GM_HLE_VOID(fn_2_C84B0, A(0), LD_SIZE) { ld_createModel_5c60(GM_PASS); }
GM_HLE_VOID(fn_2_C8590, A(0), LD_SIZE) { ld_calcModel_5d40(GM_PASS); }
GM_HLE_VOID(fn_2_C8690, A(0), LD_SIZE) { ld_35e40(GM_PASS); }
GM_HLE_VOID(fn_2_C86C0, A(0), LD_SIZE) { ld_35e70(GM_PASS); }
GM_HLE_VOID(fn_2_C86F0, A(0), LD_SIZE) { ld_35ea0(GM_PASS); }
GM_HLE_INT (fn_2_C8760, A(0), LD_SIZE) { ld_create(GM_PASS); }
GM_HLE_INT (fn_2_C88A0, A(0), LD_SIZE) { ld_execute(GM_PASS); }
GM_HLE_INT (fn_2_C8900, A(0), LD_SIZE) { ld_draw(GM_PASS); }
GM_HLE_INT (fn_2_C8930, A(0), LD_SIZE) { ld_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_C8960, A(0), LD_SIZE) { ld_initializeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_C8970, A(0), LD_SIZE) { ld_finalizeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_C8980, A(0), LD_SIZE) { ld_executeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_C8990, A(0), LD_SIZE) { ld_initializeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_2_C89A0, A(0), LD_SIZE) { ld_finalizeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_2_C89B0, A(0), LD_SIZE) { ld_executeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_2_C8A10, A(0), LD_SIZE) { ld_361c0(GM_PASS); }
GM_HLE_VOID(fn_2_C8A30, A(0), LD_SIZE) { ld_361e0(GM_PASS); }
GM_HLE_VOID(fn_2_C8A50, A(0), LD_SIZE) { ld_36200(GM_PASS); }
GM_HLE_VOID(fn_2_C8A60, A(0), LD_SIZE) { ld_36210(GM_PASS); }
GM_HLE_VOID(fn_2_C8A70, A(0), LD_SIZE) { ld_36220(GM_PASS); }
GM_HLE_INT (fn_2_C8A80, A(0), LD_SIZE) { ld_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_C8AE0, A(0), LD_SIZE) { ld_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_C8AF0, A(0), LD_SIZE) { ld_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_C8B10, A(0), LD_SIZE) { ld_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_C8B30, A(0), LD_SIZE) { ld_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_C8B50, A(0), LD_SIZE) { ld_36300(GM_PASS); }
GM_HLE_VOID(fn_2_C8B60, A(0), LD_SIZE) { ld_36310(GM_PASS); }
GM_HLE_INT (fn_2_C8B70, A(0), LD_SIZE) { ld_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_C8C20, A(0), LD_SIZE) { ld_sinit(GM_PASS); }
GM_HLE_INT (fn_2_C8F60, A(0), LDO_SIZE) { ldo_build(GM_PASS); }
GM_HLE_VOID(fn_2_C8FE0, A(0), LDO_SIZE) { ldo_createModel_6790(GM_PASS); }
GM_HLE_VOID(fn_2_C9090, A(0), LDO_SIZE) { ldo_create(GM_PASS); }
GM_HLE_VOID(fn_2_C9210, A(0), LDO_SIZE) { ldo_execute(GM_PASS); }
GM_HLE_INT (fn_2_C9270, A(0), LDO_SIZE) { ldo_draw(GM_PASS); }
GM_HLE_INT (fn_2_C92F0, A(0), LDO_SIZE) { ldo_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C9380, A(0), LDON_SIZE) { ldon_build(GM_PASS); }
GM_HLE_INT (fn_2_C9470, A(0), LDON_SIZE) { ldon_36c20(GM_PASS); }
GM_HLE_VOID(fn_2_C94E0, A(0), LDON_SIZE) { ldon_createModel_6c90(GM_PASS); }
GM_HLE_VOID(fn_2_C9570, A(0), LDON_SIZE) { ldon_36d20(GM_PASS); }
GM_HLE_INT (fn_2_C9640, A(0), LDON_SIZE) { ldon_36df0(GM_PASS); }
GM_HLE_INT (fn_2_C96B0, A(0), LDON_SIZE) { ldon_36e60(GM_PASS); }
GM_HLE_INT (fn_2_C9820, A(0), LDON_SIZE) { ldon_36fd0(GM_PASS); }
GM_HLE_INT (fn_2_C98B0, A(0), LDON_SIZE) { ldon_create(GM_PASS); }
GM_HLE_INT (fn_2_C99D0, A(0), LDON_SIZE) { ldon_execute(GM_PASS); }
GM_HLE_INT (fn_2_C9A50, A(0), LDON_SIZE) { ldon_draw(GM_PASS); }
GM_HLE_INT (fn_2_C9AB0, A(0), LDON_SIZE) { ldon_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_C9AE0, A(0), LDON_SIZE) { ldon_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C9BD0, A(0), LIF_SIZE) { lif_build(GM_PASS); }
GM_HLE_INT (fn_2_C9C70, A(0), LIF_SIZE) { lif_create(GM_PASS); }
GM_HLE_INT (fn_2_C9EF0, A(0), LIF_SIZE) { lif_execute(GM_PASS); }
GM_HLE_INT (fn_2_C9FB0, A(0), LIF_SIZE) { lif_draw(GM_PASS); }
GM_HLE_INT (fn_2_C9FE0, A(0), LIF_SIZE) { lif_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_CA010, A(0), LIF_SIZE) { lif_377c0(GM_PASS); }
GM_HLE_VOID(fn_2_CA100, A(0), LIF_SIZE) { lif_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_CA110, A(0), LIF_SIZE) { lif_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_CA120, A(0), LIF_SIZE) { lif_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_CA1A0, A(0), LIF_SIZE) { lif_initializeState_Guragura(GM_PASS); }
GM_HLE_VOID(fn_2_CA1D0, A(0), LIF_SIZE) { lif_finalizeState_Guragura(GM_PASS); }
GM_HLE_VOID(fn_2_CA1E0, A(0), LIF_SIZE) { lif_executeState_Guragura(GM_PASS); }
GM_HLE_VOID(fn_2_CA2D0, A(0), LIF_SIZE) { lif_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_CA340, A(0), LIF_SIZE) { lif_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_CA350, A(0), LIF_SIZE) { lif_executeState_Fall(GM_PASS); }
GM_HLE_INT (fn_2_CA390, A(0), LIF_SIZE) { lif_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_CA440, A(0), LIF_SIZE) { lif_sinit(GM_PASS); }
GM_HLE_INT (fn_2_CA880, A(0), LH_SIZE) { lh_build(GM_PASS); }
GM_HLE_INT (fn_2_CA920, A(0), LH_SIZE) { lh_380d0(GM_PASS); }
GM_HLE_INT (fn_2_CA950, A(0), LH_SIZE) { lh_38100(GM_PASS); }
GM_HLE_VOID(fn_2_CA9B0, A(0), LH_SIZE) { lh_38160(GM_PASS); }
GM_HLE_VOID(fn_2_CAAB0, A(0), LH_SIZE) { lh_38260(GM_PASS); }
GM_HLE_VOID(fn_2_CAB20, A(0), LH_SIZE) { lh_382d0(GM_PASS); }
GM_HLE_VOID(fn_2_CABF0, A(0), LH_SIZE) { lh_calcModel_83a0(GM_PASS); }
GM_HLE_VOID(fn_2_CAD20, A(0), LH_SIZE) { lh_createModel_84d0(GM_PASS); }
GM_HLE_INT (fn_2_CAE30, A(0), LH_SIZE) { lh_385e0(GM_PASS); }
GM_HLE_INT (fn_2_CAE90, A(0), LH_SIZE) { lh_38640(GM_PASS); }
GM_HLE_VOID(fn_2_CAEF0, A(0), LH_SIZE) { lh_386a0(GM_PASS); }
GM_HLE_VOID(fn_2_CAF30, A(0), LH_SIZE) { lh_386e0(GM_PASS); }
GM_HLE_VOID(fn_2_CB020, A(0), LH_SIZE) { lh_387d0(GM_PASS); }
GM_HLE_INT (fn_2_CB0F0, A(0), LH_SIZE) { lh_388a0(GM_PASS); }
GM_HLE_INT (fn_2_CB150, A(0), LH_SIZE) { lh_38900(GM_PASS); }
GM_HLE_INT (fn_2_CB1D0, A(0), LH_SIZE) { lh_38980(GM_PASS); }
GM_HLE_INT (fn_2_CB2E0, A(0), LH_SIZE) { lh_create(GM_PASS); }
GM_HLE_INT (fn_2_CB470, A(0), LH_SIZE) { lh_execute(GM_PASS); }
GM_HLE_INT (fn_2_CB570, A(0), LH_SIZE) { lh_draw(GM_PASS); }
GM_HLE_INT (fn_2_CB6D0, A(0), LH_SIZE) { lh_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_CB700, A(0), LH_SIZE) { lh_initializeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_CB710, A(0), LH_SIZE) { lh_finalizeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_CB720, A(0), LH_SIZE) { lh_executeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_CB730, A(0), LH_SIZE) { lh_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_CB740, A(0), LH_SIZE) { lh_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_CB750, A(0), LH_SIZE) { lh_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_CB760, A(0), LH_SIZE) { lh_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_CB810, A(0), LH_SIZE) { lh_sinit(GM_PASS); }
GM_HLE_INT (fn_2_CBB50, A(0), LHC_SIZE) { lhc_build(GM_PASS); }
GM_HLE_VOID(fn_2_CBBC0, A(0), LHC_SIZE) { lhc_createModel_9370(GM_PASS); }
GM_HLE_INT (fn_2_CBC70, A(0), LHC_SIZE) { lhc_create(GM_PASS); }
GM_HLE_INT (fn_2_CBD20, A(0), LHC_SIZE) { lhc_execute(GM_PASS); }
GM_HLE_INT (fn_2_CBD50, A(0), LHC_SIZE) { lhc_draw(GM_PASS); }
GM_HLE_INT (fn_2_CBDA0, A(0), LHC_SIZE) { lhc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_CBE20, A(0), LIS_SIZE) { lis_build(GM_PASS); }
GM_HLE_INT (fn_2_CBE70, A(0), LIS_SIZE) { lis_create(GM_PASS); }
GM_HLE_INT (fn_2_CBE80, A(0), LIS_SIZE) { lis_dtor(GM_PASS); }
GM_HLE_INT (fn_2_CBEE0, A(0), LL_SIZE) { ll_build(GM_PASS); }
GM_HLE_VOID(fn_2_CBF90, A(0), LL_SIZE) { ll_create(GM_PASS); }
GM_HLE_INT (fn_2_CC260, A(0), LL_SIZE) { ll_execute(GM_PASS); }
GM_HLE_INT (fn_2_CC2F0, A(0), LL_SIZE) { ll_draw(GM_PASS); }
GM_HLE_INT (fn_2_CC330, A(0), LL_SIZE) { ll_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_CC360, A(0), LL_SIZE) { ll_39b10(GM_PASS); }
GM_HLE_VOID(fn_2_CC410, A(0), LL_SIZE) { ll_39bc0(GM_PASS); }
GM_HLE_VOID(fn_2_CC500, A(0), LL_SIZE) { ll_39cb0(GM_PASS); }
GM_HLE_VOID(fn_2_CC5D0, A(0), LL_SIZE) { ll_39d80(GM_PASS); }
GM_HLE_VOID(fn_2_CC750, A(0), LL_SIZE) { ll_initializeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_CC790, A(0), LL_SIZE) { ll_finalizeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_CC7E0, A(0), LL_SIZE) { ll_executeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_CC844, A(0), LL_SIZE) { ll_noop_39ff4(GM_PASS); }
GM_HLE_VOID(fn_2_CC850, A(0), LL_SIZE) { ll_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_CC860, A(0), LL_SIZE) { ll_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_CC870, A(0), LL_SIZE) { ll_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_CC930, A(0), LL_SIZE) { ll_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_CC940, A(0), LL_SIZE) { ll_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_CC950, A(0), LL_SIZE) { ll_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_CCA10, A(0), LL_SIZE) { ll_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_CCB30, A(0), LL_SIZE) { ll_sinit(GM_PASS); }
GM_HLE_INT (fn_2_CCF30, A(0), LOH_SIZE) { loh_build(GM_PASS); }
GM_HLE_VOID(fn_2_CD000, A(0), LOH_SIZE) { loh_3a7b0(GM_PASS); }
GM_HLE_INT (fn_2_CD070, A(0), LOH_SIZE) { loh_stateIf7920_dtor(GM_PASS); }
GM_HLE_INT (fn_2_CD0F0, A(0), LOH_SIZE) { loh_build_big(GM_PASS); }
GM_HLE_VOID(fn_2_CD1C0, A(0), LOH_SIZE) { loh_create(GM_PASS); }
GM_HLE_INT (fn_2_CD4D0, A(0), LOH_SIZE) { loh_execute(GM_PASS); }
GM_HLE_INT (fn_2_CD5C0, A(0), LOH_SIZE) { loh_draw(GM_PASS); }
GM_HLE_INT (fn_2_CD600, A(0), LOH_SIZE) { loh_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_CD640, A(0), LOH_SIZE) { loh_ActorDrawCullCheck(GM_PASS); }
GM_HLE_VOID(fn_2_CD6D0, A(0), LOH_SIZE) { loh_noop_3ae80(GM_PASS); }
GM_HLE_VOID(fn_2_CD6E0, A(0), LOH_SIZE) { loh_noop_3ae90(GM_PASS); }
GM_HLE_VOID(fn_2_CD6F0, A(0), LOH_SIZE) { loh_3aea0(GM_PASS); }
GM_HLE_VOID(fn_2_CD760, A(0), LOH_SIZE) { loh_noop_3af10(GM_PASS); }
GM_HLE_VOID(fn_2_CD770, A(0), LOH_SIZE) { loh_initializeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_CD7A0, A(0), LOH_SIZE) { loh_finalizeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_CD7B0, A(0), LOH_SIZE) { loh_executeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_CD7F0, A(0), LOH_SIZE) { loh_noop_3afa0(GM_PASS); }
GM_HLE_VOID(fn_2_CD800, A(0), LOH_SIZE) { loh_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_CD820, A(0), LOH_SIZE) { loh_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_CD830, A(0), LOH_SIZE) { loh_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_CD920, A(0), LOH_SIZE) { loh_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_CD9E0, A(0), LOH_SIZE) { loh_thunk_3b190(GM_PASS); }
GM_HLE_VOID(fn_2_CD9F0, A(0), LOH_SIZE) { loh_thunk_3b1a0(GM_PASS); }
GM_HLE_VOID(fn_2_CDA00, A(0), LOH_SIZE) { loh_sinit(GM_PASS); }
GM_HLE_INT (fn_2_CDD40, A(0), LOV_SIZE) { lov_build(GM_PASS); }
GM_HLE_INT (fn_2_CDE10, A(0), LOV_SIZE) { lov_create(GM_PASS); }
GM_HLE_INT (fn_2_CE100, A(0), LOV_SIZE) { lov_execute(GM_PASS); }
GM_HLE_INT (fn_2_CE170, A(0), LOV_SIZE) { lov_draw(GM_PASS); }
GM_HLE_INT (fn_2_CE1B0, A(0), LOV_SIZE) { lov_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_CE1F0, A(0), LOV_SIZE) { lov_3b9a0(GM_PASS); }
GM_HLE_VOID(fn_2_CE22C, A(0), LOV_SIZE) { lov_noop_3b9dc(GM_PASS); }
GM_HLE_VOID(fn_2_CE230, A(0), LOV_SIZE) { lov_3b9e0(GM_PASS); }
GM_HLE_VOID(fn_2_CE26C, A(0), LOV_SIZE) { lov_noop_3ba1c(GM_PASS); }
GM_HLE_VOID(fn_2_CE270, A(0), LOV_SIZE) { lov_noop_3ba20(GM_PASS); }
GM_HLE_VOID(fn_2_CE280, A(0), LOV_SIZE) { lov_initializeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_CE2B0, A(0), LOV_SIZE) { lov_finalizeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_CE2C0, A(0), LOV_SIZE) { lov_executeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_CE300, A(0), LOV_SIZE) { lov_noop_3bab0(GM_PASS); }
GM_HLE_VOID(fn_2_CE310, A(0), LOV_SIZE) { lov_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_CE370, A(0), LOV_SIZE) { lov_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_CE390, A(0), LOV_SIZE) { lov_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_CE480, A(0), LOV_SIZE) { lov_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_CE540, A(0), LOV_SIZE) { lov_sinit(GM_PASS); }
GM_HLE_INT (fn_2_CE880, A(0), LRB_SIZE) { lrb_build(GM_PASS); }
GM_HLE_INT (fn_2_CE9A0, A(0), LRB_SIZE) { lrb_mvt7DF8_dtor(GM_PASS); }
GM_HLE_INT (fn_2_CE9E0, A(0), LRB_SIZE) { lrb_mvt7DE0_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_CEA20, A(0), LRB_SIZE) { lrb_create(GM_PASS); }
GM_HLE_INT (fn_2_CECC0, A(0), LRB_SIZE) { lrb_execute(GM_PASS); }
GM_HLE_INT (fn_2_CEDA0, A(0), LRB_SIZE) { lrb_preDraw(GM_PASS); }
GM_HLE_INT (fn_2_CEDD0, A(0), LRB_SIZE) { lrb_draw(GM_PASS); }
GM_HLE_INT (fn_2_CEE40, A(0), LRB_SIZE) { lrb_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_CEE90, A(0), LRB_SIZE) { lrb_ActorDrawCullCheck(GM_PASS); }
GM_HLE_VOID(fn_2_CEEA0, A(0), LRB_SIZE) { lrb_calcModel_c650(GM_PASS); }
GM_HLE_VOID(fn_2_CEF40, A(0), LRB_SIZE) { lrb_calcModel_c6f0(GM_PASS); }
GM_HLE_VOID(fn_2_CF040, A(0), LRB_SIZE) { lrb_calcModel_c7f0(GM_PASS); }
GM_HLE_VOID(fn_2_CF130, A(0), LRB_SIZE) { lrb_3c8e0(GM_PASS); }
GM_HLE_VOID(fn_2_CF230, A(0), LRB_SIZE) { lrb_3c9e0(GM_PASS); }
GM_HLE_VOID(fn_2_CF2E0, A(0), LRB_SIZE) { lrb_mvt7DF8_C(GM_PASS); }
GM_HLE_VOID(fn_2_CF4B0, A(0), LRB_SIZE) { lrb_mvt7DE0_C(GM_PASS); }
GM_HLE_VOID(fn_2_CF580, A(0), LRB_SIZE) { lrb_effect_cd30(GM_PASS); }
GM_HLE_VOID(fn_2_CF5E0, A(0), LRB_SIZE) { lrb_3cd90(GM_PASS); }
GM_HLE_VOID(fn_2_CF760, A(0), LRB_SIZE) { lrb_createModel_cf10(GM_PASS); }
GM_HLE_VOID(fn_2_CFA10, A(0), LRB_SIZE) { lrb_3d1c0(GM_PASS); }
GM_HLE_VOID(fn_2_CFBE0, A(0), LRB_SIZE) { lrb_3d390(GM_PASS); }
GM_HLE_INT (fn_2_CFD40, A(0), LRB_SIZE) { lrb_3d4f0(GM_PASS); }
GM_HLE_INT (fn_2_CFDB0, A(0), LRB_SIZE) { lrb_3d560(GM_PASS); }
GM_HLE_INT (fn_2_CFE00, A(0), LRB_SIZE) { lrb_3d5b0(GM_PASS); }
GM_HLE_VOID(fn_2_CFE60, A(0), LRB_SIZE) { lrb_3d610(GM_PASS); }
GM_HLE_INT (fn_2_CFE70, A(0), LRB_SIZE) { lrb_3d620(GM_PASS); }
GM_HLE_VOID(fn_2_CFEB0, A(0), LRB_SIZE) { lrb_3d660(GM_PASS); }
GM_HLE_INT (fn_2_CFFC0, A(0), LRB_SIZE) { lrb_3d770(GM_PASS); }
GM_HLE_VOID(fn_2_D0010, A(0), LRB_SIZE) { lrb_3d7c0(GM_PASS); }
GM_HLE_INT (fn_2_D0110, A(0), LRB_SIZE) { lrb_3d8c0(GM_PASS); }
GM_HLE_VOID(fn_2_D0180, A(0), LRB_SIZE) { lrb_3d930(GM_PASS); }
GM_HLE_INT (fn_2_D0230, A(0), LRB_SIZE) { lrb_3d9e0(GM_PASS); }
GM_HLE_VOID(fn_2_D02F0, A(0), LRB_SIZE) { lrb_3daa0(GM_PASS); }
GM_HLE_VOID(fn_2_D03F0, A(0), LRB_SIZE) { lrb_3dba0(GM_PASS); }
GM_HLE_VOID(fn_2_D0470, A(0), LRB_SIZE) { lrb_3dc20(GM_PASS); }
GM_HLE_INT (fn_2_D04A0, A(0), LRB_SIZE) { lrb_3dc50(GM_PASS); }
GM_HLE_VOID(fn_2_D0580, A(0), LRB_SIZE) { lrb_playSound_dd30(GM_PASS); }
GM_HLE_VOID(fn_2_D0600, A(0), LRB_SIZE) { lrb_3ddb0(GM_PASS); }
GM_HLE_VOID(fn_2_D0660, A(0), LRB_SIZE) { lrb_3de10(GM_PASS); }
GM_HLE_VOID(fn_2_D06D8, A(0), LRB_SIZE) { lrb_noop_3de88(GM_PASS); }
GM_HLE_VOID(fn_2_D06E0, A(0), LRB_SIZE) { lrb_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_D06F0, A(0), LRB_SIZE) { lrb_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_D0700, A(0), LRB_SIZE) { lrb_executeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_D0790, A(0), LRB_SIZE) { lrb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D07A0, A(0), LRB_SIZE) { lrb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D07B0, A(0), LRB_SIZE) { lrb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D0870, A(0), LRB_SIZE) { lrb_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D0880, A(0), LRB_SIZE) { lrb_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D0890, A(0), LRB_SIZE) { lrb_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_D0E80, A(0), LRB_SIZE) { lrb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_D0F50, A(0), LRB_SIZE) { lrb_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj09)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-09.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O9_SCRATCH          0x80380000u
#define O9_SCRATCH_LEN      0x2000
#define O9_S_PTR            (O9_SCRATCH + 0x1FF0)
#define O9_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O9_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O9_LOWMEM_LEN       0x20000
static const gm_test_t o9_tests[] = {
    GM_TEST(fn_2_C16C0, 0, ""), GM_TEST(fn_2_C16D0, 0, ""), GM_TEST(fn_2_C16E0, 0, ""), GM_TEST(fn_2_C16F0, 0, ""),
    GM_TEST(fn_2_C1A90, 0, ""), GM_TEST(fn_2_C1AA0, 0, ""), GM_TEST(fn_2_C2330, 0, "i"), GM_TEST(fn_2_C2350, 0, ""),
    GM_TEST(fn_2_C2490, 0, ""), GM_TEST(fn_2_C25F0, 0, ""), GM_TEST(fn_2_C27B0, 0, ""), GM_TEST(fn_2_C27C0, 0, ""),
    GM_TEST(fn_2_C2F40, 0, ""), GM_TEST(fn_2_C2F70, 0, ""), GM_TEST(fn_2_C3800, 0, ""), GM_TEST(fn_2_C3810, 0, ""),
    GM_TEST(fn_2_C3820, 0, ""), GM_TEST(fn_2_C3830, 0, ""), GM_TEST(fn_2_C3840, 0, ""), GM_TEST(fn_2_C3850, 0, ""),
    GM_TEST(fn_2_C3860, 0, ""), GM_TEST(fn_2_C39A0, 0, "ii"), GM_TEST(fn_2_C3B20, 0, ""), GM_TEST(fn_2_C3DB0, 0, "i"),
    GM_TEST(fn_2_C3DD0, 0, ""), GM_TEST(fn_2_C4100, 0, ""), GM_TEST(fn_2_C4110, 0, ""), GM_TEST(fn_2_C4230, 0, ""),
    GM_TEST(fn_2_C4330, 0, ""), GM_TEST(fn_2_C4430, 0, ""), GM_TEST(fn_2_C4530, 0, ""), GM_TEST(fn_2_C4630, 0, ""),
    GM_TEST(fn_2_C4750, 0, ""), GM_TEST(fn_2_C4970, 0, ""), GM_TEST(fn_2_C4AB0, 0, ""), GM_TEST(fn_2_C4B70, 0, ""),
    GM_TEST(fn_2_C4C30, 0, ""), GM_TEST(fn_2_C4CF0, 0, ""), GM_TEST(fn_2_C4DB0, 0, ""), GM_TEST(fn_2_C5970, 0, ""),
    GM_TEST(fn_2_C6120, 0, ""), GM_TEST(fn_2_C6130, 0, ""), GM_TEST(fn_2_C6150, 0, ""), GM_TEST(fn_2_C6160, 0, ""),
    GM_TEST(fn_2_C6180, 0, ""), GM_TEST(fn_2_C6190, 0, ""), GM_TEST(fn_2_C61A0, 0, ""), GM_TEST(fn_2_C6680, 0, ""),
    GM_TEST(fn_2_C6690, 0, ""), GM_TEST(fn_2_C66B0, 0, "ii"), GM_TEST(fn_2_C66E0, 0, ""), GM_TEST(fn_2_C6780, 0, ""),
    GM_TEST(fn_2_C6790, 0, ""), GM_TEST(fn_2_C7A60, 0, ""), GM_TEST(fn_2_C7A70, 0, ""), GM_TEST(fn_2_C7AE0, 0, ""),
    GM_TEST(fn_2_C7AF0, 0, ""), GM_TEST(fn_2_C7DA0, 0, ""), GM_TEST(fn_2_C7DB0, 0, ""), GM_TEST(fn_2_C8690, 0, ""),
    GM_TEST(fn_2_C86C0, 0, ""), GM_TEST(fn_2_C8960, 0, ""), GM_TEST(fn_2_C8970, 0, ""), GM_TEST(fn_2_C8980, 0, ""),
    GM_TEST(fn_2_C89A0, 0, ""), GM_TEST(fn_2_C8AE0, 0, "i"), GM_TEST(fn_2_CA100, 0, ""), GM_TEST(fn_2_CA110, 0, ""),
    GM_TEST(fn_2_CA1A0, 0, ""), GM_TEST(fn_2_CA1D0, 0, ""), GM_TEST(fn_2_CA2D0, 0, "P"), GM_TEST(fn_2_CA340, 0, ""),
    GM_TEST(fn_2_CB700, 0, ""), GM_TEST(fn_2_CB710, 0, ""), GM_TEST(fn_2_CB730, 0, ""), GM_TEST(fn_2_CB740, 0, ""),
    GM_TEST(fn_2_CB750, 0, ""), GM_TEST(fn_2_CBE70, 0, ""), GM_TEST(fn_2_CC844, 0, ""), GM_TEST(fn_2_CC850, 0, ""),
    GM_TEST(fn_2_CC860, 0, ""), GM_TEST(fn_2_CC940, 0, ""), GM_TEST(fn_2_CD6D0, 0, ""), GM_TEST(fn_2_CD6E0, 0, ""),
    GM_TEST(fn_2_CD760, 0, ""), GM_TEST(fn_2_CD7A0, 0, ""), GM_TEST(fn_2_CD7F0, 0, ""), GM_TEST(fn_2_CD820, 0, ""),
    GM_TEST(fn_2_CE22C, 0, ""), GM_TEST(fn_2_CE26C, 0, ""), GM_TEST(fn_2_CE270, 0, ""), GM_TEST(fn_2_CE2B0, 0, ""),
    GM_TEST(fn_2_CE300, 0, ""), GM_TEST(fn_2_CE370, 0, "i"), GM_TEST(fn_2_CEE90, 0, ""), GM_TEST(fn_2_CFDB0, 0, "i"),
    GM_TEST(fn_2_CFE60, 0, "P"), GM_TEST(fn_2_CFFC0, 0, ""), GM_TEST(fn_2_D06D8, 0, ""), GM_TEST(fn_2_D06E0, 0, ""),
    GM_TEST(fn_2_D06F0, 0, ""), GM_TEST(fn_2_D0790, 0, ""), GM_TEST(fn_2_D07A0, 0, ""), GM_TEST(fn_2_D0870, 0, ""),
    GM_TEST(fn_2_D0880, 0, ""),
};
static void o9_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O9_SCRATCH_LEN; a += 4)
        gm_set_u32(O9_SCRATCH + a, gm_rand() % 2 ? O9_SCRATCH + (gm_rand() % O9_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o9_arg(char k) {
    if (k == 'P') return O9_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o9_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj09")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O9_SCRATCH, O9_SCRATCH_LEN, O9_LOWMEM, O9_LOWMEM_LEN };
    const gm_selftest_t t = { "obj09", o9_tests, (int)(sizeof o9_tests / sizeof *o9_tests), 300, r, 2, o9_randomize, o9_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
