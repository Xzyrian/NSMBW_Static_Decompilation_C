/* gm_obj_10.c - d_basesNP's stage-object units (linked 0x8083EB00-0x8084E8CF), the profiles built
 * at 0x8083EB00-0x8084DF30: daLiftRemoconBalanceClinch_c (AC_LIFT_REMOCON_BALANCE_CLINCH),
 * daLiftRemoconSeesaw_c (AC_LIFT_REMOCON_SEESAW, AC_LIFT_BOSS_REMOCON_SEESAW),
 * daLiftRemoconXline_c (AC_LIFT_REMOCON_XLINE), daLiftRideHMove_c (AC_LIFT_RIDE_HMOVE),
 * daLiftRideOff_c (LIFT_RIDE_OFF), daLiftRideVMove_c (AC_LIFT_RIDE_VMOVE), daLiftRideMove_c
 * (AC_LIFT_RIDEMOVE), daLiftScales_c (AC_LIFT_SCALES), daLiftScalesStep_c (AC_LIFT_SCALES_STEP),
 * daLiftSeesaw_c (AC_LIFT_SEESAW), daLiftSlideKinoko_c (AC_LIFT_SLIDE_KINOKO),
 * daLiftSpinRotation_c (AC_LIFT_SPINROTATION), daLiftSpinRotationSync_c
 * (AC_LIFT_SPINROTATION_SYNC): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage
 * 6; HANDOFF_obj-10.md). Functions that were in gm_bs_bases.c (the module's transliteration) or
 * recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daLiftRemoconBalanceClinch_c); the virtuals by their vtable slots (fBase_c ..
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

#define LRBC_SIZE           976         /* daLiftRemoconBalanceClinch_c */
#define LRS_SIZE            1376        /* daLiftRemoconSeesaw_c */
#define LRX_SIZE            1912        /* daLiftRemoconXline_c */
#define LRH_SIZE            1480        /* daLiftRideHMove_c */
#define LRO_SIZE            3856        /* daLiftRideOff_c */
#define LRV_SIZE            1440        /* daLiftRideVMove_c */
#define LR_SIZE             1424        /* daLiftRideMove_c */
#define LS_SIZE             1472        /* daLiftScales_c */
#define LSS_SIZE            1544        /* daLiftScalesStep_c */
#define LI_SIZE             1192        /* daLiftSeesaw_c */
#define LSK_SIZE            1832        /* daLiftSlideKinoko_c */
#define LIS_SIZE            1792        /* daLiftSpinRotation_c */
#define LISS_SIZE           1800        /* daLiftSpinRotationSync_c */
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
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define LSS_STATE           1480        /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define LSS_STATE_MGR       1504        /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define DAPYMNG_C_MNUM      0x80429CA0u /* daPyMng_c::mNum */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DSCSTAGE_C_M_EXEFRAME 0x8042A200u /* dScStage_c::m_exeFrame */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_802F8FF0          0x802F8FF0u /* (by use) */
#define D_803073C0          0x803073C0u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80353A64          0x80353A64u /* (by use) */
#define D_80358E50          0x80358E50u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8076F3D0          0x8076F3D0u /* (by use) */
#define D_807D6860          0x807D6860u /* (by use) */
#define D_80801F80          0x80801F80u /* (by use) */
#define D_8083FD50          0x8083FD50u /* (by use) */
#define D_8084E750          0x8084E750u /* (by use) */
#define F_0                 0x80938BACu /* 0f */
#define F_0_00390625        0x80938D94u /* 0.00390625f */
#define F_0_00390625_9070   0x80939070u /* 0.00390625f */
#define F_0_08              0x8093913Cu /* 0.08f */
#define F_0_666667          0x80938C90u /* 0.666667f */
#define F_0_8C58            0x80938C58u /* 0f */
#define F_0_8CD4            0x80938CD4u /* 0f */
#define F_0_8D18            0x80938D18u /* 0f */
#define F_0_8D44            0x80938D44u /* 0f */
#define F_0_8DF8            0x80938DF8u /* 0f */
#define F_0_8E3C            0x80938E3Cu /* 0f */
#define F_0_8F18            0x80938F18u /* 0f */
#define F_0_8F78            0x80938F78u /* 0f */
#define F_0_90E4            0x809390E4u /* 0f */
#define F_1                 0x80938BA0u /* 1f */
#define F_10                0x80938F44u /* 10f */
#define F_15                0x80938C8Cu /* 15f */
#define F_16                0x80938FE0u /* 16f */
#define F_16384             0x80938D90u /* 16384f */
#define F_1_3               0x80938C84u /* 1.3f */
#define F_1_8C50            0x80938C50u /* 1f */
#define F_1_8D40            0x80938D40u /* 1f */
#define F_1_8F0C            0x80938F0Cu /* 1f */
#define F_1_9040            0x80939040u /* 1f */
#define F_1_BB90            0x8042BB90u /* 1f */
#define F_2                 0x80938D48u /* 2f */
#define F_24                0x8093906Cu /* 24f */
#define F_24_9100           0x80939100u /* 24f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_2607_6            0x80938F40u /* 2607.6f */
#define F_48                0x80938D88u /* 48f */
#define F_5500              0x80938BC8u /* 5500f */
#define F_5500_8C88         0x80938C88u /* 5500f */
#define F_6500              0x80938C80u /* 6500f */
#define F_73                0x80939010u /* 73f */
#define F_8                 0x8042B7A8u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_8_90D0            0x809390D0u /* 8f */
#define F_M0_5              0x80938D14u /* -0.5f */
#define F_M16384            0x80938D8Cu /* -16384f */
#define F_M8                0x80938F14u /* -8f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define LISS_BSS_BF00       0x8099BF00u /* (daLiftSpinRotationSync_c's bss, by use) */
#define LISS_DATA_9E50      0x80969E50u /* (daLiftSpinRotationSync_c's data, by use) */
#define LISS_PROFILE        0x80969D08u /* the profile AC_LIFT_SPINROTATION_SYNC (its build first) and the unit's data after it */
#define LISS_RO_90B4        0x809390B4u /* (daLiftSpinRotationSync_c's rodata, by use) */
#define LISS_RO_9150        0x80939150u /* (daLiftSpinRotationSync_c's rodata, by use) */
#define LISS_SID_SEARCHID   0x8099BF10u /* daLiftSpinRotationSync_c StateID_SearchID (sFStateID_c, its static init) */
#define LISS_VTABLE         0x80969D18u /* daLiftSpinRotationSync_c's vtable */
#define LIS_BSS_BE00        0x8099BE00u /* (daLiftSpinRotation_c's bss, by use) */
#define LIS_DATA_9A44       0x80969A44u /* (daLiftSpinRotation_c's data, by use) */
#define LIS_DATA_9CD4       0x80969CD4u /* (daLiftSpinRotation_c's data, by use) */
#define LIS_PROFILE         0x80969A38u /* the profile AC_LIFT_SPINROTATION (its build first) and the unit's data after it */
#define LIS_RO_9098         0x80939098u /* (daLiftSpinRotation_c's rodata, by use) */
#define LIS_RO_9118         0x80939118u /* (daLiftSpinRotation_c's rodata, by use) */
#define LIS_RO_9120         0x80939120u /* (daLiftSpinRotation_c's rodata, by use) */
#define LIS_SID_ORDERMOVE   0x8099BE50u /* daLiftSpinRotation_c StateID_OrderMove (sFStateID_c, its static init) */
#define LIS_SID_ORDERWAIT   0x8099BE90u /* daLiftSpinRotation_c StateID_OrderWait (sFStateID_c, its static init) */
#define LIS_SID_REVERSEMOVE 0x8099BED0u /* daLiftSpinRotation_c StateID_ReverseMove (sFStateID_c, its static init) */
#define LIS_SID_WAIT        0x8099BE10u /* daLiftSpinRotation_c StateID_Wait (sFStateID_c, its static init) */
#define LIS_VTABLE          0x80969AB8u /* daLiftSpinRotation_c's vtable */
#define LI_BSS_BB80         0x8099BB80u /* (daLiftSeesaw_c's bss, by use) */
#define LI_DATA_9454        0x80969454u /* (daLiftSeesaw_c's data, by use) */
#define LI_DATA_95F8        0x809695F8u /* (daLiftSeesaw_c's data, by use) */
#define LI_PROFILE          0x80969448u /* the profile AC_LIFT_SEESAW (its build first) and the unit's data after it */
#define LI_RO_8FA8          0x80938FA8u /* (daLiftSeesaw_c's rodata, by use) */
#define LI_SID_MOVE         0x8099BBD0u /* daLiftSeesaw_c StateID_Move (sFStateID_c, its static init) */
#define LI_SID_NODISP       0x8099BB90u /* daLiftSeesaw_c StateID_NoDisp (sFStateID_c, its static init) */
#define LI_VTABLE           0x80969490u /* daLiftSeesaw_c's vtable */
#define LRBC_VTABLE         0x80967F60u /* daLiftRemoconBalanceClinch_c's vtable */
#define LRH_BSS_B5A8        0x8099B5A8u /* (daLiftRideHMove_c's bss, by use) */
#define LRH_DATA_86D8       0x809686D8u /* (daLiftRideHMove_c's data, by use) */
#define LRH_PROFILE         0x80968508u /* the profile AC_LIFT_RIDE_HMOVE (its build first) and the unit's data after it */
#define LRH_RO_8CB8         0x80938CB8u /* (daLiftRideHMove_c's rodata, by use) */
#define LRH_SID_MOVE        0x8099B5F8u /* daLiftRideHMove_c StateID_Move (sFStateID_c, its static init) */
#define LRH_SID_NODISP      0x8099B5B8u /* daLiftRideHMove_c StateID_NoDisp (sFStateID_c, its static init) */
#define LRH_VTABLE          0x80968524u /* daLiftRideHMove_c's vtable */
#define LRO_BSS_B668        0x8099B668u /* (daLiftRideOff_c's bss, by use) */
#define LRO_BSS_B768        0x8099B768u /* (daLiftRideOff_c's bss, by use) */
#define LRO_BSS_B77C        0x8099B77Cu /* (daLiftRideOff_c's bss, by use) */
#define LRO_DATA_1528       0x80951528u /* (daLiftRideOff_c's data, by use) */
#define LRO_DATA_8770       0x80968770u /* (daLiftRideOff_c's data, by use) */
#define LRO_DATA_8858       0x80968858u /* (daLiftRideOff_c's data, by use) */
#define LRO_DATA_896C       0x8096896Cu /* (daLiftRideOff_c's data, by use) */
#define LRO_PROFILE         0x80968710u /* the profile LIFT_RIDE_OFF (its build first) and the unit's data after it */
#define LRO_RO_8D10         0x80938D10u /* (daLiftRideOff_c's rodata, by use) */
#define LRO_RO_8D30         0x80938D30u /* (daLiftRideOff_c's rodata, by use) */
#define LRO_RO_8D38         0x80938D38u /* (daLiftRideOff_c's rodata, by use) */
#define LRO_RO_8D48         0x80938D48u /* (daLiftRideOff_c's rodata, by use) */
#define LRO_SID_MOVE        0x8099B6F8u /* daLiftRideOff_c StateID_Move (sFStateID_c, its static init) */
#define LRO_SID_STOP        0x8099B738u /* daLiftRideOff_c StateID_Stop (sFStateID_c, its static init) */
#define LRO_VTABLE          0x80968778u /* daLiftRideOff_c's vtable */
#define LRS_BSS_B4A8        0x8099B4A8u /* (daLiftRemoconSeesaw_c's bss, by use) */
#define LRS_DATA_1528       0x80951528u /* (daLiftRemoconSeesaw_c's data, by use) */
#define LRS_DATA_8058       0x80968058u /* (daLiftRemoconSeesaw_c's data, by use) */
#define LRS_DATA_8060       0x80968060u /* (daLiftRemoconSeesaw_c's data, by use) */
#define LRS_DATA_8094       0x80968094u /* (daLiftRemoconSeesaw_c's data, by use) */
#define LRS_DATA_8218       0x80968218u /* (daLiftRemoconSeesaw_c's data, by use) */
#define LRS_MEMBER_VT_8188  0x80968188u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define LRS_PROFILE         0x80968040u /* the profile AC_LIFT_REMOCON_SEESAW (its build first) and the unit's data after it */
#define LRS_RO_8B70         0x80938B70u /* (daLiftRemoconSeesaw_c's rodata, by use) */
#define LRS_RO_8B7C         0x80938B7Cu /* (daLiftRemoconSeesaw_c's rodata, by use) */
#define LRS_RO_8BD0         0x80938BD0u /* (daLiftRemoconSeesaw_c's rodata, by use) */
#define LRS_SID_MOVE        0x8099B4B8u /* daLiftRemoconSeesaw_c StateID_Move (sFStateID_c, its static init) */
#define LRS_VTABLE          0x809680A4u /* daLiftRemoconSeesaw_c's vtable */
#define LRV_BSS_B780        0x8099B780u /* (daLiftRideVMove_c's bss, by use) */
#define LRV_DATA_8B70       0x80968B70u /* (daLiftRideVMove_c's data, by use) */
#define LRV_PROFILE         0x809689A0u /* the profile AC_LIFT_RIDE_VMOVE (its build first) and the unit's data after it */
#define LRV_RO_8DD8         0x80938DD8u /* (daLiftRideVMove_c's rodata, by use) */
#define LRV_SID_MOVE        0x8099B7D0u /* daLiftRideVMove_c StateID_Move (sFStateID_c, its static init) */
#define LRV_SID_NODISP      0x8099B790u /* daLiftRideVMove_c StateID_NoDisp (sFStateID_c, its static init) */
#define LRV_VTABLE          0x809689BCu /* daLiftRideVMove_c's vtable */
#define LRX_BSS_B4E8        0x8099B4E8u /* (daLiftRemoconXline_c's bss, by use) */
#define LRX_DATA_1528       0x80951528u /* (daLiftRemoconXline_c's data, by use) */
#define LRX_DATA_825C       0x8096825Cu /* (daLiftRemoconXline_c's data, by use) */
#define LRX_DATA_8264       0x80968264u /* (daLiftRemoconXline_c's data, by use) */
#define LRX_DATA_82A4       0x809682A4u /* (daLiftRemoconXline_c's data, by use) */
#define LRX_DATA_82B4       0x809682B4u /* (daLiftRemoconXline_c's data, by use) */
#define LRX_DATA_84D0       0x809684D0u /* (daLiftRemoconXline_c's data, by use) */
#define LRX_MEMBER_VT_83B0  0x809683B0u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define LRX_PROFILE         0x80968250u /* the profile AC_LIFT_REMOCON_XLINE (its build first) and the unit's data after it */
#define LRX_RO_8BF0         0x80938BF0u /* (daLiftRemoconXline_c's rodata, by use) */
#define LRX_SID_MOVE        0x8099B538u /* daLiftRemoconXline_c StateID_Move (sFStateID_c, its static init) */
#define LRX_SID_WAIT        0x8099B4F8u /* daLiftRemoconXline_c StateID_Wait (sFStateID_c, its static init) */
#define LRX_VTABLE          0x809682C8u /* daLiftRemoconXline_c's vtable */
#define LR_BSS_B840         0x8099B840u /* (daLiftRideMove_c's bss, by use) */
#define LR_DATA_8D80        0x80968D80u /* (daLiftRideMove_c's data, by use) */
#define LR_PROFILE          0x80968BA8u /* the profile AC_LIFT_RIDEMOVE (its build first) and the unit's data after it */
#define LR_RO_8E38          0x80938E38u /* (daLiftRideMove_c's rodata, by use) */
#define LR_RO_8E68          0x80938E68u /* (daLiftRideMove_c's rodata, by use) */
#define LR_SID_MOVE         0x8099B8D0u /* daLiftRideMove_c StateID_Move (sFStateID_c, its static init) */
#define LR_SID_NODISP       0x8099B850u /* daLiftRideMove_c StateID_NoDisp (sFStateID_c, its static init) */
#define LR_SID_WAIT         0x8099B890u /* daLiftRideMove_c StateID_Wait (sFStateID_c, its static init) */
#define LR_VTABLE           0x80968BCCu /* daLiftRideMove_c's vtable */
#define LSK_BSS_BC00        0x8099BC00u /* (daLiftSlideKinoko_c's bss, by use) */
#define LSK_DATA_9A04       0x80969A04u /* (daLiftSlideKinoko_c's data, by use) */
#define LSK_PROFILE         0x80969630u /* the profile AC_LIFT_SLIDE_KINOKO (its build first) and the unit's data after it */
#define LSK_RO_9018         0x80939018u /* (daLiftSlideKinoko_c's rodata, by use) */
#define LSK_RO_9080         0x80939080u /* (daLiftSlideKinoko_c's rodata, by use) */
#define LSK_SID_SHRINKMOVE  0x8099BD10u /* daLiftSlideKinoko_c StateID_ShrinkMove (sFStateID_c, its static init) */
#define LSK_SID_SHRINKREADY 0x8099BC90u /* daLiftSlideKinoko_c StateID_ShrinkReady (sFStateID_c, its static init) */
#define LSK_SID_SHRINKREADYWAIT 0x8099BCD0u /* daLiftSlideKinoko_c StateID_ShrinkReadyWait (sFStateID_c, its static init) */
#define LSK_SID_SHRINKWAIT  0x8099BD50u /* daLiftSlideKinoko_c StateID_ShrinkWait (sFStateID_c, its static init) */
#define LSK_SID_STRETCHMOVE 0x8099BC10u /* daLiftSlideKinoko_c StateID_StretchMove (sFStateID_c, its static init) */
#define LSK_SID_STRETCHREADY 0x8099BD90u /* daLiftSlideKinoko_c StateID_StretchReady (sFStateID_c, its static init) */
#define LSK_SID_STRETCHREADYWAIT 0x8099BDD0u /* daLiftSlideKinoko_c StateID_StretchReadyWait (sFStateID_c, its static init) */
#define LSK_SID_STRETCHWAIT 0x8099BC50u /* daLiftSlideKinoko_c StateID_StretchWait (sFStateID_c, its static init) */
#define LSK_VTABLE          0x809696A0u /* daLiftSlideKinoko_c's vtable */
#define LSS_BSS_BA80        0x8099BA80u /* (daLiftScalesStep_c's bss, by use) */
#define LSS_DATA_9410       0x80969410u /* (daLiftScalesStep_c's data, by use) */
#define LSS_PROFILE         0x80969100u /* the profile AC_LIFT_SCALES_STEP (its build first) and the unit's data after it */
#define LSS_RO_8F60         0x80938F60u /* (daLiftScalesStep_c's rodata, by use) */
#define LSS_SID_DISP        0x8099BB50u /* daLiftScalesStep_c StateID_Disp (sFStateID_c, its static init) */
#define LSS_SID_HOLD        0x8099BA90u /* daLiftScalesStep_c StateID_Hold (sFStateID_c, its static init) */
#define LSS_STATE_FCT_VT    0x80969240u /* sFStateFct_c<daLiftScalesStep_c>'s vtable */
#define LSS_STATE_MGR_VT_91E0 0x809691E0u /* dStateMgr_c<daLiftScalesStep_c>'s vtable */
#define LSS_STATE_MGR_VT_9210 0x80969210u /* dStateMgr_c<daLiftScalesStep_c>'s vtable */
#define LSS_STATE_VT        0x80969258u /* sFState_c<daLiftScalesStep_c>'s vtable */
#define LSS_VTABLE          0x8096910Cu /* daLiftScalesStep_c's vtable */
#define LS_BSS_B900         0x8099B900u /* (daLiftScales_c's bss, by use) */
#define LS_DATA_90C8        0x809690C8u /* (daLiftScales_c's data, by use) */
#define LS_PROFILE          0x80968DB8u /* the profile AC_LIFT_SCALES (its build first) and the unit's data after it */
#define LS_RO_8EE0          0x80938EE0u /* (daLiftScales_c's rodata, by use) */
#define LS_SID_HOLDSTOP     0x8099B950u /* daLiftScales_c StateID_HoldStop (sFStateID_c, its static init) */
#define LS_SID_HOLDSTOPMOVE 0x8099B990u /* daLiftScales_c StateID_HoldStopMove (sFStateID_c, its static init) */
#define LS_SID_NODISP       0x8099B910u /* daLiftScales_c StateID_NoDisp (sFStateID_c, its static init) */
#define LS_SID_RELEASE      0x8099BA50u /* daLiftScales_c StateID_Release (sFStateID_c, its static init) */
#define LS_VTABLE           0x80968E40u /* daLiftScales_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define RIDEABLEACTORCOLLIDER___CT 0x800DB450u /* RideableActorCollider::__ct */
#define STANDONTOPCOLLIDER___CT 0x800DB130u /* StandOnTopCollider::__ct */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */

/* 0x8083EB00: the profile's build (AC_LIFT_REMOCON_BALANCE_CLINCH): new daLiftRemoconBalanceClinch_c, its constructor inlined (the vtable 0x80967F60) */
static void lrbc_build(GM_CTX) {
    I2_FN(0x8083EB00u);
    R(3) = 976;
    BL(0x8083EB18u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8083EB28u, __ct__13dActorState_cFv_80066FC0);
        R(3) = LRBC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x8083EB50: daLiftRemoconBalanceClinch_c::create (vtable 0x80967F60 + 0x8) */
static void lrbc_create(GM_CTX) {
    R(3) = 1;
}

/* 0x8083EB60: daLiftRemoconBalanceClinch_c::execute (vtable 0x80967F60 + 0x20) */
static void lrbc_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x8083EB70: daLiftRemoconBalanceClinch_c::dtor (vtable 0x80967F60 + 0x48) */
static void lrbc_dtor(GM_CTX) {
    I2_FN(0x8083EB70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8083EB9Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8083EBACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8083EBD0: the profile's build (AC_LIFT_REMOCON_SEESAW): new daLiftRemoconSeesaw_c, its constructor inlined (the vtable 0x809680A4) */
static void lrs_build(GM_CTX) {
    I2_FN(0x8083EBD0u);
    R(3) = 1376;
    BL(0x8083EBE4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8083EBF0u, hle_fn_2_D1480);
    }
}

/* 0x8083EC00: the profile's build (AC_LIFT_BOSS_REMOCON_SEESAW): new daLiftRemoconSeesaw_c, as 0x8083EBD0's (the same code) */
static void lrs_build_seesaw(GM_CTX) {
    I2_FN(0x8083EC00u);
    R(3) = 1376;
    BL(0x8083EC14u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8083EC20u, hle_fn_2_D1480);
    }
}

/* 0x8083EC30: daLiftRemoconSeesaw_c::daLiftRemoconSeesaw_c (by use: the build's constructor, the vtable 0x809680A4) */
static void lrs_ctor(GM_CTX) {
    I2_FN(0x8083EC30u);
    NV_R(29, R(3));
    BL(0x8083EC50u, __ct__13dActorState_cFv_80066FC0);
    R(3) = R(29) + 976;
    R(4) = D_803073C0;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x8083EC64u, __ct__18StandOnTopColliderFv_800DB130);
    R(3) = LRS_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(3));
    R(4) = LRS_MEMBER_VT_8188;
    gm_set_u32(R(29) + 1108, R(4));
    R(3) = R(29) + 1120;
    gm_set_u32(R(29) + 1112, R(29));
    BL(0x8083EC88u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(29) + 1148, R(31));
    R(3) = R(29) + 1152;
    BL(0x8083EC98u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(30, R(29) + 1216);
    R(3) = R(30);
    BL(0x8083ECA4u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = LRS_DATA_1528;
    gm_set_u32(R(30) + 0, R(3));
    R(4) = D_803295D8;
    gm_set_u32(R(29) + 1272, R(31));
    R(3) = R(29) + 1288;
    gm_set_u32(R(29) + 1276, R(4));
    gm_set_u32(R(29) + 1280, R(31));
    gm_set_u32(R(29) + 1284, R(31));
    BL(0x8083ECD0u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(29) + 1316, R(31));
    R(3) = D_80329548;
    gm_set_u32(R(29) + 1276, R(3));
    R(3) = R(29);
}

/* 0x8083ED00: a member (vtable 0x80968188)'s destructor (this, flags; vtable 0x80968188) (by use) */
static void lrs_mvt8188_dtor(GM_CTX) {
    I2_FN(0x8083ED00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8083ED28u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8083ED40: daLiftRemoconSeesaw_c::create (vtable 0x809680A4 + 0x8) */
static void lrs_create(GM_CTX) {
    I2_FN(0x8083ED40u);
    NV_R(31, LRS_RO_8B70);
    NV_R(30, 0);
    NV_R(29, R(3));
    R(0) = ld16(base, (R(3) + FB_PROF_NAME));
    if (CMPU(R(0), 0x1FDu) == 0) {
        NV_R(30, 1);
    }
    R(3) = R(29);
    BL(0x8083ED88u, hle_fn_2_D19F0);
    R(3) = R(29);
    BL(0x8083ED90u, fn_80043CA0);
    LFS(0, R(31) + 48);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    R(3) = 0;
    R(0) = -1;
    STFS(R(29) + AC_SCALE_X, 0);
    STFS(R(29) + AC_SCALE_Y, 0);
    STFS(R(29) + AC_SCALE_Z, 0);
    st16(base, (R(29) + AC_ANGLE_Z), R(3));
    gm_set_u8(R(29) + 1072, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(31, R(31) + 52);
    } else {
        LFS(31, R(31) + 56);
    }
    LFS(1, R(31) + 60);
    R(3) = 0x80430000u;
    R(0) = gm_u8(D_80429D28);
    FU(4) = FU(31);
    FU(2) = FU(1);
    gm_set_u8(R(29) + 1050, (uint8_t)R(0));
    FU(5) = FU(31) ^ 0x8000000000000000ull;
    LFS(3, R(31) + 64);
    R(4) = R(29);
    R(3) = R(29) + 976;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    BL(0x8083EDFCu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    LFS(0, R(31) + 68);
    R(5) = 0;
    R(0) = 3;
    FS(0, F(0) + F(31));
    gm_set_u8(R(29) + 1042, (uint8_t)R(5));
    R(3) = R(29) + 916;
    R(4) = LRS_SID_MOVE;
    STFS(R(29) + 1080, 0);
    gm_set_u32(R(29) + 1076, R(0));
    gm_set_u32(R(29) + 1084, R(5));
    R(12) = gm_u32(R(29) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083EE38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80430000u;
    LFS(3, R(31) + 60);
    LFS(1, R(31) + 72);
    R(3) = 1;
    LFS(2, F_80);
    LFS(0, R(31) + 76);
    FS(1, F(1) + F(2));
    STFS(R(29) + 800, 3);
    FS(0, F(0) + F(2));
    STFS(R(29) + 804, 3);
    STFS(R(29) + 832, 1);
    STFS(R(29) + 836, 0);
}

/* 0x8083EE90: daLiftRemoconSeesaw_c::execute (vtable 0x809680A4 + 0x20) */
static void lrs_execute(GM_CTX) {
    I2_FN(0x8083EE90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8083EEB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8083EEC0u, hle_fn_2_D1C10);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = LRS_RO_8B7C;
    st16(base, (R(31) + 1040), R(0));
    LFS(0, R(3) + 32);
    R(3) = R(31) + 976;
    STFS(R(31) + 1348, 0);
    R(12) = gm_u32(R(31) + 976);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083EEECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8083EEF4u, hle_fn_2_D1970);
    R(3) = R(31);
    R(4) = 0;
    BL(0x8083EF00u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8083EF20: daLiftRemoconSeesaw_c::draw (vtable 0x809680A4 + 0x2C) */
static void lrs_draw(GM_CTX) {
    I2_FN(0x8083EF20u);
    { uint32_t ea_ = R(3) + 1152; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083EF3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8083EF50: daLiftRemoconSeesaw_c::doDelete (vtable 0x809680A4 + 0x14) */
static void lrs_doDelete(GM_CTX) {
    I2_FN(0x8083EF50u);
    R(3) = R(3) + 976;
    BL(0x8083EF64u, fn_800DAED0);
    R(3) = 1;
}

/* 0x8083EF80: a member's virtual (its vtable 0x80968188 + 0xC) (by use) */
static void lrs_mvt8188_C(GM_CTX) {
    I2_FN(0x8083EF80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x8083EFB0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    NV_R(29, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = LRS_DATA_8058;
    BL(0x8083EFD8u, hle_strcmp);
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
        { uint32_t ea_ = (R(5) - 29760); FU(1) = ld64(base, ea_); }
        st16(base, sp + 8, R(8));
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        st16(base, sp + 10, R(7));
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        st16(base, sp + 12, R(6));
        FS(31, F(0) - F(1));
        BL(0x8083F038u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 16;
        FS(0, F(0) - F(31));
        STFS(sp + 16, 0);
        BL(0x8083F050u, hle_fn_80241AA0);
    }
    R(0) = gm_u32(R(29) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(29) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = LRS_DATA_8060;
    BL(0x8083F074u, hle_strcmp);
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
        { uint32_t ea_ = (R(5) - 29760); FU(1) = ld64(base, ea_); }
        st16(base, sp + 8, R(8));
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        st16(base, sp + 10, R(7));
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        st16(base, sp + 12, R(6));
        FS(31, F(0) - F(1));
        BL(0x8083F0D4u, hle_fn_80241710);
        R(5) = gm_u32(R(30) + 4);
        R(3) = R(31);
        LFS(0, sp + 16);
        R(4) = sp + 16;
        LFS(1, R(5) + 1348);
        FS(1, F(31) * F(1));
        FS(0, F(0) + F(1));
        STFS(sp + 16, 0);
        BL(0x8083F0F8u, hle_fn_80241AA0);
    }
}

/* 0x8083F120: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180, + 260 (by use) */
static void lrs_calcModel_f120(GM_CTX) {
    I2_FN(0x8083F120u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(3) + 124;
    BL(0x8083F148u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8083F15Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1152;
    R(4) = R(31) + 124;
    BL(0x8083F168u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1152;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8083F174u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1152;
    R(4) = 0;
    BL(0x8083F180u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8083F1A0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 ..; fields + 1152, + 1272 (by use) */
static void lrs_createModel_f1a0(GM_CTX) {
    I2_FN(0x8083F1A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, LRS_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1120;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8083F1E4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 40;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 60;
    R(3) = R(3) + 4;
    BL(0x8083F1FCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1148, R(3));
    R(3) = R(28) + 1148;
    R(4) = R(29) + 60;
    BL(0x8083F20Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1152;
    R(4) = sp + 24;
    R(5) = R(28) + 1120;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x8083F230u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1152;
    BL(0x8083F238u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1152;
    R(4) = R(28) + 1108;
    BL(0x8083F244u, hle_fn_8016A000);
    R(3) = R(28) + 1148;
    R(4) = R(29) + 72;
    BL(0x8083F250u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1216;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1120;
    R(7) = 0;
    BL(0x8083F274u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28) + 1216;
    R(4) = R(28) + 1152;
    R(5) = sp + 32;
    R(6) = 1;
    BL(0x8083F28Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(28) + 1152;
    LFS(1, F_1);
    R(4) = R(28) + 1216;
    BL(0x8083F2A0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1148;
    R(4) = R(29) + 60;
    BL(0x8083F2ACu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1272, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 1120;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1276;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x8083F2D4u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1272);
    R(3) = R(28) + 1276;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(28) + 1152;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x8083F2F4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1152);
    R(3) = R(28) + 1152;
    R(4) = R(28) + 1276;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8083F30Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80940000u);
    R(3) = R(28) + 1276;
    LFS(1, F_0);
    R(4) = 0;
    BL(0x8083F320u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) - 29780);
    R(3) = R(28) + 1276;
    R(4) = 0;
    BL(0x8083F330u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1120;
    BL(0x8083F338u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8083F360: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176 (by use) */
static void lrs_effect_f360(GM_CTX) {
    I2_FN(0x8083F360u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(6) = 0;
    R(5) = sp + 8;
    LFS(0, F_5500);
    R(4) = 0;
    LFS(1, R(3) + AC_POS_Y);
    R(7) = 0;
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    R(3) = LRS_DATA_8094;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x8083F3A4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8083F3C0: not read further (by use): calls getPlayer__9daPyMng_cFi, lrs_effect_f360, setFrameForEntry__Q23m3d11anmTexPat_cFfi, isAnimationDone__Q23m3d6fanm_cFv; fields + 1072, + 1152, + 1336, + 1364 */
static void lrs_3f3c0(GM_CTX) {
    I2_FN(0x8083F3C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, 0);
    R(0) = gm_u8(R(3) + 1072);
    R(3) = (int8_t)R(0);
    if (CMPS(R(3), -1) != 0) {
        BL(0x8083F3F0u, hle_getPlayer__9daPyMng_cFi);
        R(3) = gm_u32(R(3) + 5332);
        R(0) = R(3) + 1;
        NV_R(30, (int8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 1364);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), R(30)) != 0) {
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 1268, (uint8_t)R(0));
            R(3) = R(31);
            gm_set_u32(R(31) + 1336, R(0));
            BL(0x8083F428u, hle_fn_2_D1BB0);
        } else {
            if (CMPS(R(30), 0) == 0) {
                R(3) = 3;
                R(0) = 2;
                gm_set_u8(R(31) + 1268, (uint8_t)R(3));
                R(3) = R(31);
                gm_set_u32(R(31) + 1336, R(0));
                BL(0x8083F44Cu, hle_fn_2_D1BB0);
            }
        }
    }
    R(0) = gm_u32(R(31) + 1336);
    if (CMPS(R(0), 2) != 0) {
        R(3) = R(30) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        R(4) = 0x80940000u;
        { uint32_t ea_ = (R(4) - 29760); FU(1) = ld64(base, ea_); }
        R(3) = R(31) + 1276;
        gm_set_u32(sp + 8, R(0));
        R(4) = 0;
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(1, F(0) - F(1));
        BL(0x8083F484u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(0) = gm_u32(R(31) + 1336);
    gm_set_u8(R(31) + 1364, (uint8_t)R(30));
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 1152);
        R(3) = R(31) + 1152;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8083F4A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1216;
        BL(0x8083F4B0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1336);
            if (CMPS(R(0), 2) == 0) {
                R(4) = 0x80940000u;
                R(3) = R(31) + 1276;
                LFS(1, F_0);
                R(4) = 0;
                BL(0x8083F4D8u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
            }
            R(0) = 0;
            gm_set_u32(R(31) + 1336, R(0));
        }
    }
}

/* 0x8083F500: not read further (by use): calls fn_800B3980; fields + 1072 */
static void lrs_3f500(GM_CTX) {
    I2_FN(0x8083F500u);
    R(4) = LRS_RO_8B7C;
    LFS(1, R(4) + 4);
    R(3) = gm_u8(R(3) + 1072);
    LFS(2, R(4) + 8);
    R(3) = (int8_t)R(3);
    BL(0x8083F528u, fn_800B3980);
    R(0) = (int16_t)R(3);
    if (CMPS(R(0), 6700) >= 0) {
        R(3) = 6700;
        return;
    }
    if (CMPS(R(0), -6700) <= 0) {
        R(3) = -6700;
    }
}

/* 0x8083F560: not read further (by use): calls fn_800B3980; fields + 1072 */
static void lrs_3f560(GM_CTX) {
    R(3) = gm_u8(R(3) + 1072);
    R(4) = LRS_RO_8B7C;
    LFS(1, R(4) + 4);
    R(3) = (int8_t)R(3);
    LFS(2, R(4) + 8);
    fn_800B3980(ctx, base); return;
}

/* 0x8083F580: not read further (by use): calls lrs_3f560, lrs_3f500, hideFukidashiForLevel__8dGameComFiii, SmoothRotation__FPsss, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul ..; fields + 260, + 1072, + 1328, + 1332, + 1354, + 1356, + 1358, + 1360 */
static void lrs_3f580(GM_CTX) {
    I2_FN(0x8083F580u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = ld16(base, (R(3) + 1362));
    NV_R(28, R(3));
    NV_R(29, R(4));
    if (CMPS(R(5), 0) != 0) {
        R(0) = R(5) - 1;
        st16(base, (R(3) + 1362), R(0));
    }
    R(0) = ld16(base, (R(3) + 1362));
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 48;
        return;
    }
    R(0) = gm_u8(R(3) + 1072);
    R(4) = 0;
    NV_R(31, 0);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(3) + 1366);
        NV_R(30, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_1 = 0;
        if (!CR_BIT(ctx, 2)) {
            skip_1 = 1;
        }
        int skip_2 = 0;
        if (!skip_1) {
            R(5) = (int16_t)ld16(base, (R(3) + 1356));
            R(3) = R(28);
            R(4) = R(5) + 910;
            R(0) = R(5) - 910;
            NV_R(27, (int16_t)R(4));
            NV_R(26, (int16_t)R(0));
            BL(0x8083F5FCu, hle_fn_2_D1DB0);
            R(4) = 0x2AAB0000u;
            R(0) = (int16_t)ld16(base, (R(28) + 1356));
            R(4) = R(4) - 21845;
            R(0) = (((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFu) != 0; R(0) = (v_ >> 8); }
            R(4) = rotl32(R(0), 1) & 0x1u;
            R(0) = R(0) + R(4);
            R(0) = (int16_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(28) + 1366, (uint8_t)R(0));
                NV_R(30, 1);
            }
            R(0) = (int16_t)R(3);
            if (CMPS(R(27), R(0)) > 0) {
                if (CMPS(R(26), R(0)) < 0) {
                    skip_2 = 1;
                }
            }
            if (!skip_2) {
                R(0) = 1;
                gm_set_u8(R(28) + 1366, (uint8_t)R(0));
                NV_R(30, 1);
                skip_2 = 1;
            }
        }
        if (!skip_2) {
            NV_R(30, 1);
        }
        if (CMPS(R(30), 0) == 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = R(28);
        BL(0x8083F664u, hle_fn_2_D1D50);
        R(4) = 0x2AAB0000u;
        R(0) = (int16_t)R(3);
        R(3) = R(4) - 21845;
        R(0) = (((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFu) != 0; R(0) = (v_ >> 8); }
        R(3) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) + R(3);
        R(4) = (int16_t)R(0);
    }
    R(0) = gm_u32(R(28) + 1328);
    NV_R(30, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_3 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_3 = 1;
    }
    int skip_4 = 0;
    if (!skip_3) {
        R(3) = 0x2AAB0000u;
        R(0) = (int16_t)ld16(base, (R(28) + 1354));
        R(3) = R(3) - 21845;
        R(0) = (((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFu) != 0; R(0) = (v_ >> 8); }
        R(3) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) + R(3);
        NV_R(31, (int16_t)R(0));
        if (CMPS(R(4), R(31)) != 0) {
            if (CR_BIT(ctx, 0)) {
                NV_R(31, R(31) - 1);
            } else {
                if (CR_BIT(ctx, 1)) {
                    R(0) = R(31) + 1;
                    NV_R(31, (int16_t)R(0));
                }
            }
            R(3) = ((int32_t)R(31) * 1536);
            R(0) = 1;
            gm_set_u32(R(28) + 1328, R(0));
            NV_R(30, 1);
            st16(base, (R(28) + 1358), R(3));
            skip_4 = 1;
        }
        if (!skip_4) {
            R(0) = (int16_t)ld16(base, (R(28) + 1360));
            if (CMPS(R(4), R(0)) == 0) {
                skip_4 = 1;
            }
            if (!skip_4) {
                R(3) = gm_u32(R(28) + 1332);
                R(0) = R(3) + 1;
                gm_set_u32(R(28) + 1332, R(0));
                if (CMPS(R(0), 8) < 0) {
                    skip_4 = 1;
                }
                if (!skip_4) {
                    R(3) = gm_u8(R(28) + 1072);
                    R(0) = 8;
                    gm_set_u32(R(28) + 1332, R(0));
                    R(4) = 0;
                    R(3) = (int8_t)R(3);
                    R(5) = 0;
                    BL(0x8083F728u, hideFukidashiForLevel__8dGameComFiii_800B3720);
                    R(0) = 0;
                    gm_set_u32(R(28) + 1340, R(0));
                    skip_4 = 1;
                }
            }
        }
    }
    if (!skip_4) {
        NV_R(30, 1);
    }
    R(3) = gm_u8(R(28) + 1368);
    st16(base, (R(28) + 1360), R(31));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u8(R(28) + 1368, (uint8_t)R(0));
    }
    if (CMPS(R(30), 0) != 0) {
        R(4) = (int16_t)ld16(base, (R(28) + 1358));
        R(3) = R(28) + 1354;
        R(5) = 560;
        BL(0x8083F768u, hle_SmoothRotation__FPsss);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 3;
            R(0) = 0;
            st16(base, (R(28) + 1362), R(3));
            R(5) = 0x80430000u;
            R(3) = sp + 8;
            R(4) = R(28) + AC_POS_X;
            gm_set_u32(R(28) + 1328, R(0));
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            BL(0x8083F794u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 8;
            R(4) = 683;
            R(6) = 0;
            BL(0x8083F7A8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(0) = gm_u8(R(28) + 1072);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u8(R(28) + 1368);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = 4;
                    gm_set_u8(R(28) + 1368, (uint8_t)R(0));
                    NV_R(26, 1);
                    NV_R(27, 0);
                    NV_R(30, 0x80430000u);
                    for (;;) {
                        R(0) = R(29) & R(26);
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(30) - 24568);
                            R(4) = (int8_t)R(27);
                            R(5) = 9;
                            R(6) = 2;
                            R(7) = 0;
                            R(8) = 0;
                            BL(0x8083F7F8u, hle_fn_800D8B00);
                        }
                        NV_R(27, R(27) + 1);
                        NV_R(26, rotl32(R(26), 1) & 0xFEu);
                        if (CMPS(R(27), 4) >= 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
    }
    R(0) = (int16_t)ld16(base, (R(28) + 1354));
    R(0) = (uint32_t)-(int32_t)R(0);
    st16(base, (R(28) + AC_ANGLE_Z), R(0));
    R(11) = sp + 48;
}

/* 0x8083F830: not read further (by use): calls fn_800D8B00; fields + 1072 */
static void lrs_3f830(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u8(R(3) + 1072);
    R(3) = gm_u32(QUAKE_P);
    R(5) = 7;
    R(6) = 2;
    R(4) = (int8_t)R(0);
    R(7) = 0;
    R(8) = 0;
    hle_fn_800D8B00(ctx, base); return;
}

/* 0x8083F860: not read further (by use): calls fn_80043A30, hideFukidashiTemporarily__8dGameComFiii, getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 1324 */
static void lrs_3f860(GM_CTX) {
    I2_FN(0x8083F860u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = ld16(base, (R(3) + 1324));
    if (CMPS(R(0), 0) != 0) {
        R(4) = (int8_t)R(4);
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 0)) {
            BL(0x8083F898u, fn_80043A30);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                st16(base, (R(29) + 1324), R(0));
            }
        }
    }
    R(0) = ld16(base, (R(29) + 1324));
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int8_t)R(30);
        if (CMPS(R(3), -1) != 0) {
            NV_R(31, 0);
            gm_set_u32(R(29) + 1332, R(31));
            R(4) = 0;
            R(5) = 20;
            BL(0x8083F8D4u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
            gm_set_u32(R(29) + 1340, R(31));
            R(3) = (int8_t)R(30);
            BL(0x8083F8E0u, getRemotePlayer__6dAudioFi_80069530);
            R(4) = 0x80430000u;
            NV_R(31, R(3));
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 8;
            R(4) = R(29) + AC_POS_X;
            BL(0x8083F8F8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(6) = R(31);
            R(5) = sp + 8;
            R(4) = 679;
            BL(0x8083F90Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8083F940: not read further (by use): calls showFukidashi__8dGameComFii; fields + 1072, + 1340 */
static void lrs_3f940(GM_CTX) {
    R(0) = gm_u8(R(3) + 1072);
    R(6) = 0;
    R(5) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
    int skip_5 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_5 = 1;
    }
    int skip_6 = 0;
    if (!skip_5) {
        R(0) = gm_u32(R(3) + 1340);
        if (CMPS(R(0), 0) == 0) {
            skip_6 = 1;
        }
        if (!skip_6) {
            R(4) = 0x80430000u;
            R(0) = ((int32_t)R(5) * 572);
            R(4) = gm_u32(R(4) - 23776);
            R(4) = R(4) + R(0);
            R(0) = gm_u8(R(4) + 897);
            if (CMPS(R(0), 0) == 0) {
                R(6) = 1;
                skip_6 = 1;
            }
            if (!skip_6) {
                R(0) = gm_u32(R(4) + 872);
                if (CMPS(R(0), 0) != 0) {
                    skip_6 = 1;
                }
                if (!skip_6) {
                    R(6) = 1;
                    skip_6 = 1;
                }
            }
        }
    }
    if (!skip_6) {
        R(0) = 0;
        gm_set_u32(R(3) + 1340, R(0));
    }
    if (CMPS(R(6), 0) == 0) return;
    R(3) = gm_u8(R(3) + 1072);
    R(4) = 0;
    R(3) = (int8_t)R(3);
    showFukidashi__8dGameComFii_800B3600(ctx, base); return;
}

/* 0x8083F9B8: (empty; no StateID or vtable here refers to it) (by use) */
static void lrs_noop_3f9b8(GM_CTX) {
    return;
}

/* 0x8083F9C0: daLiftRemoconSeesaw_c::initializeState_Move (its StateID's, sinit) */
static void lrs_initializeState_Move(GM_CTX) {
    I2_FN(0x8083F9C0u);
    NV_R(31, R(3));
    R(3) = R(3) + 976;
    BL(0x8083F9DCu, addToList__13BasicColliderFv_800DAE80);
    R(0) = 0;
    gm_set_u8(R(31) + 1366, (uint8_t)R(0));
    gm_set_u32(R(31) + 1328, R(0));
    st16(base, (R(31) + 1354), R(0));
    gm_set_u8(R(31) + 1365, (uint8_t)R(0));
}

/* 0x8083FA10: daLiftRemoconSeesaw_c::finalizeState_Move (its StateID's, sinit) */
static void lrs_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x8083FA20: daLiftRemoconSeesaw_c::executeState_Move (its StateID's, sinit) */
static void lrs_executeState_Move(GM_CTX) {
    I2_FN(0x8083FA20u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(30, R(3));
    BL(0x8083FA48u, fn_800441E0);
    R(5) = R(3) & 0xFFu;
    CR0(ctx, R(5));
    NV_R(31, R(3));
    int skip_7 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 1072);
        R(3) = R(30);
        R(4) = (int8_t)R(0);
        BL(0x8083FA64u, hle_fn_2_D20B0);
        if (CMPS(R(3), 0) == 0) {
            skip_7 = 1;
        }
        if (!skip_7) {
            R(0) = -1;
            gm_set_u8(R(30) + 1072, (uint8_t)R(0));
            skip_7 = 1;
        }
    }
    if (!skip_7) {
        R(0) = gm_u8(R(30) + 1072);
        R(3) = LRS_RO_8BD0;
        R(4) = (int8_t)R(0);
        R(0) = gm_u8(R(3) + R(4));
        R(0) = R(0) & R(5);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(4), -1) != 0) {
                R(3) = R(30);
                BL(0x8083FAA4u, hle_fn_2_D20B0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = -1;
                    gm_set_u8(R(30) + 1072, (uint8_t)R(0));
                }
            }
        }
        R(0) = gm_u8(R(30) + 1072);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u8(R(30) + 1366, (uint8_t)R(0));
            R(3) = R(30);
            R(0) = gm_u8(sp + 8);
            gm_set_u8(R(30) + 1072, (uint8_t)R(0));
            BL(0x8083FAD8u, hle_fn_2_D1DB0);
            st16(base, (R(30) + 1356), R(3));
            R(0) = 1;
            R(3) = gm_u8(R(30) + 1072);
            gm_set_u32(R(30) + 1340, R(0));
            R(3) = (int8_t)R(3);
            BL(0x8083FAF0u, getRemotePlayer__6dAudioFi_80069530);
            R(4) = 0x80430000u;
            NV_R(29, R(3));
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 16;
            R(4) = R(30) + AC_POS_X;
            BL(0x8083FB08u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(6) = R(29);
            R(5) = sp + 16;
            R(4) = 678;
            BL(0x8083FB1Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(3) = R(30);
            BL(0x8083FB24u, hle_fn_2_D2080);
        }
        R(3) = gm_u8(R(30) + 1072);
        R(0) = gm_u8(sp + 8);
        R(3) = (int8_t)R(3);
        R(0) = (int8_t)R(0);
        if (CMPS(R(3), R(0)) == 0) {
            R(0) = 1;
            st16(base, (R(30) + 1324), R(0));
        }
    }
    R(3) = R(30);
    BL(0x8083FB4Cu, hle_fn_2_D2190);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25272);
    R(0) = gm_u8(R(3) + 3019);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        R(4) = R(31) & 0xFFu;
        BL(0x8083FB6Cu, hle_fn_2_D1DD0);
    }
}

/* 0x8083FB90: daLiftRemoconSeesaw_c::dtor (vtable 0x809680A4 + 0x48) */
static void lrs_dtor(GM_CTX) {
    I2_FN(0x8083FB90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1276;
        BL(0x8083FBC0u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x4C0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8083FBD0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1152;
        R(4) = -1;
        BL(0x8083FBDCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1120;
        R(4) = -1;
        BL(0x8083FBE8u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            { uint32_t a_ = R(30); R(3) = a_ + 0x3D0u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8083FC00u, __dt__13BasicColliderFv_800DAE00);
            }
            R(3) = R(30);
            R(4) = 0;
            BL(0x8083FC0Cu, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8083FC1Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8083FC40: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lrs_sinit(GM_CTX) {
    I2_FN(0x8083FC40u);
    gptr sp = gm_frame_sp;
    R(7) = LRS_PROFILE;
    R(3) = R(7) + 400;
    R(6) = R(7) + 412;
    R(5) = R(7) + 424;
    R(4) = R(7) + 436;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 400));
    R(10) = gm_u32(R(7) + 412);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 19272;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 424);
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
    BL(0x8083FCC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 19272;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, LRS_DATA_8218);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_8083FD50;
    R(9) = gm_u32(sp + 24);
    R(5) = LRS_BSS_B4A8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 19272, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8083FD30u, __register_global_object_8076D820);
}

/* 0x8083FED0: the profile's build (AC_LIFT_REMOCON_XLINE): new daLiftRemoconXline_c, its constructor inlined (the vtable 0x809682C8) */
static void lrx_build(GM_CTX) {
    I2_FN(0x8083FED0u);
    R(3) = 1912;
    BL(0x8083FEE4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8083FEF0u, hle_fn_2_D2750);
    }
}

/* 0x8083FF00: daLiftRemoconXline_c::daLiftRemoconXline_c (by use: the build's constructor, the vtable 0x809682C8) */
static void lrx_ctor(GM_CTX) {
    I2_FN(0x8083FF00u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x8083FF20u, __ct__13dActorState_cFv_80066FC0);
    R(3) = R(29) + 976;
    R(4) = D_803073C0;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x8083FF34u, __ct__18StandOnTopColliderFv_800DB130);
    R(3) = LRX_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(3));
    R(4) = LRX_MEMBER_VT_83B0;
    gm_set_u32(R(29) + 1108, R(4));
    R(3) = R(29) + 1120;
    gm_set_u32(R(29) + 1112, R(29));
    BL(0x8083FF58u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(29) + 1148, R(31));
    R(3) = R(29) + 1152;
    BL(0x8083FF68u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(30, R(29) + 1216);
    R(3) = R(30);
    BL(0x8083FF74u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = LRX_DATA_1528;
    gm_set_u32(R(30) + 0, R(3));
    R(4) = D_803295D8;
    gm_set_u32(R(29) + 1272, R(31));
    R(3) = R(29) + 1288;
    gm_set_u32(R(29) + 1276, R(4));
    gm_set_u32(R(29) + 1280, R(31));
    gm_set_u32(R(29) + 1284, R(31));
    BL(0x8083FFA0u, hle___ct__12mAllocator_cFv);
    NV_R(30, R(29) + 1320);
    R(3) = D_80329548;
    gm_set_u32(R(29) + 1276, R(3));
    R(3) = R(30);
    gm_set_u32(R(29) + 1316, R(31));
    BL(0x8083FFBCu, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(30) + 276, R(31));
    R(3) = LEVEL_EFFECT_VT;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(29) + 1628;
    gm_set_u32(R(30) + 280, R(31));
    gm_set_u8(R(30) + 284, (uint8_t)R(31));
    gm_set_u8(R(30) + 285, (uint8_t)R(31));
    gm_set_u32(R(30) + 288, R(31));
    gm_set_u32(R(30) + 292, R(31));
    BL(0x8083FFE8u, fn_800C0D70);
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80840010: a member (vtable 0x809683B0)'s destructor (this, flags; vtable 0x809683B0) (by use) */
static void lrx_mvt83B0_dtor(GM_CTX) {
    I2_FN(0x80840010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80840038u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80840050: daLiftRemoconXline_c::create (vtable 0x809682C8 + 0x8) */
static void lrx_create(GM_CTX) {
    I2_FN(0x80840050u);
    gptr sp = gm_frame_sp;
    NV_R(31, LRX_RO_8BF0);
    NV_R(29, R(3));
    BL(0x80840084u, hle_fn_2_D3090);
    R(3) = R(29);
    BL(0x8084008Cu, fn_80043CA0);
    NV_R(30, gm_u32(R(29) + FB_PARAM));
    R(3) = 0x43300000u;
    LFS(0, R(31) + 96);
    R(0) = 0;
    R(4) = R(30) & 0xFu;
    gm_set_u32(sp + 28, R(4));
    { uint32_t ea_ = (R(31) + 120); FU(4) = ld64(base, ea_); }
    R(8) = 0x80430000u;
    gm_set_u32(sp + 24, R(3));
    R(4) = R(29);
    LFS(1, R(31) + 72);
    R(3) = R(29) + 976;
    { uint32_t ea_ = sp + 24; FU(3) = ld64(base, ea_); }
    R(5) = 0;
    LFS(2, R(31) + 76);
    R(6) = 1;
    FS(3, F(3) - F(4));
    STFS(R(29) + AC_SCALE_X, 0);
    { uint32_t ea_ = (R(31) + 80); FU(5) = ld64(base, ea_); }
    R(7) = 0;
    STFS(R(29) + AC_SCALE_Y, 0);
    FS(3, F(1) + F(3));
    STFS(R(29) + AC_SCALE_Z, 0);
    { uint32_t ea_ = (R(31) + 88); FU(4) = ld64(base, ea_); }
    FS(31, F(2) * F(3));
    gm_set_u32(R(29) + 1864, R(0));
    LFS(1, R(31) + 20);
    LFS(2, R(31) + 24);
    FU(0) = FU(31) ^ 0x8000000000000000ull;
    LFS(3, R(31) + 100);
    F(0) = F(5) * F(0);
    F(0) = F(0) - F(4);
    F(5) = frsp(F(0));
    STFS(R(29) + 1908, 5);
    FU(4) = FU(5) ^ 0x8000000000000000ull;
    R(0) = gm_u8(R(8) - 25304);
    gm_set_u8(R(29) + 1050, (uint8_t)R(0));
    BL(0x80840124u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = rotl32(R(30), 12) & 0x1u;
    CR0(ctx, R(0));
    LFS(0, R(29) + 1908);
    R(0) = 1;
    STFS(R(29) + 1080, 0);
    gm_set_u32(R(29) + 1076, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24708);
        R(0) = gm_u32(R(3) + 2804);
        if (CMPS(R(0), 0) < 0) {
            R(3) = 2;
            return;
        }
    }
    LFS(2, R(31) + 104);
    R(0) = 0;
    LFS(1, R(31) + 108);
    R(4) = -1;
    LFS(0, R(31) + 76);
    R(3) = R(29) + 976;
    gm_set_u8(R(29) + 1072, (uint8_t)R(4));
    gm_set_u32(R(29) + 1084, R(0));
    STFS(R(29) + 800, 2);
    STFS(R(29) + 804, 2);
    STFS(R(29) + 792, 1);
    STFS(R(29) + 796, 0);
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    BL(0x80840190u, addToList__13BasicColliderFv_800DAE80);
    R(0) = gm_u8(R(29) + 1904);
    NV_R(28, rotl32(R(30), 28) & 0x3u);
    CR0(ctx, R(28));
    R(0) = R(0) & 0xFFFFFF7Fu;
    gm_set_u8(R(29) + 1904, (uint8_t)R(0));
    int skip_8 = 0;
    int skip_9 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(28), 1) == 0) {
            skip_8 = 1;
        }
        if (!skip_8) {
            skip_9 = 1;
        }
    }
    if (!skip_9) {
        if (!skip_8) {
            R(0) = 1;
            gm_set_u8(R(29) + 1898, (uint8_t)R(0));
            skip_9 = 1;
        }
        if (!skip_9) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(DAPYMNG_C_MNUM);
            gm_set_u8(R(29) + 1898, (uint8_t)R(0));
        }
    }
    R(4) = rotl32(R(30), 20) & 0x3u;
    R(3) = rotl32(R(30), 24) & 0x1u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    R(0) = 0;
    gm_set_u32(R(29) + 1864, R(3));
    gm_set_u8(R(29) + 1902, (uint8_t)R(0));
    gm_set_u8(R(29) + 1899, (uint8_t)R(4));
    int skip_10 = 0;
    int skip_11 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 3) == 0) {
            skip_10 = 1;
        }
        if (!skip_10) {
            skip_11 = 1;
        }
    }
    if (!skip_11) {
        if (!skip_10) {
            R(0) = 1;
            gm_set_u8(R(29) + 1900, (uint8_t)R(0));
            skip_11 = 1;
        }
        if (!skip_11) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(DAPYMNG_C_MNUM);
            gm_set_u8(R(29) + 1900, (uint8_t)R(0));
        }
    }
    R(0) = rotl32(R(30), 16) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 5;
    }
    R(5) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    R(0) = 0;
    st16(base, (R(29) + 1894), R(5));
    R(3) = R(29) + 1628;
    LFS(2, R(29) + AC_POS_Y);
    R(4) = sp + 16;
    st16(base, (R(29) + 1896), R(5));
    R(5) = 1;
    LFS(0, R(29) + AC_POS_X);
    R(6) = 0;
    gm_set_u8(R(29) + 1901, (uint8_t)R(0));
    LFS(1, R(31) + 104);
    gm_set_u8(R(29) + 1903, (uint8_t)R(0));
    STFS(sp + 16, 0);
    STFS(sp + 20, 2);
    BL(0x80840258u, fn_800C10F0);
    LFS(1, R(31) + 112);
    R(3) = R(29) + 1628;
    LFS(0, R(31) + 104);
    R(4) = sp + 8;
    FS(2, F(31) * F(1));
    LFS(1, R(31) + 116);
    STFS(sp + 12, 0);
    R(5) = 1;
    FS(0, F(2) - F(1));
    STFS(sp + 8, 0);
    BL(0x80840284u, fn_800C1560);
    FU(2) = FU(31) ^ 0x8000000000000000ull;
    LFS(1, R(31) + 112);
    LFS(0, R(31) + 116);
    R(3) = R(29) + 1628;
    R(4) = sp + 8;
    R(5) = 2;
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(sp + 8, 0);
    BL(0x808402ACu, fn_800C1560);
    R(3) = R(29) + 1628;
    BL(0x808402B4u, fn_800C1580);
    if (CMPS(R(28), 2) == 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LRX_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x808402D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LRX_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808402F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80840330: daLiftRemoconXline_c::execute (vtable 0x809682C8 + 0x20) */
static void lrx_execute(GM_CTX) {
    I2_FN(0x80840330u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, LRX_RO_8BF0);
    NV_R(28, R(3));
    BL(0x80840360u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(3) = R(28);
    BL(0x80840378u, hle_fn_2_D3420);
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084038Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(28) + AC_SPEED_X);
    R(3) = R(28) + 1628;
    BL(0x80840398u, fn_800C1510);
    R(3) = R(28) + 1628;
    BL(0x808403A0u, fn_800C1230);
    R(3) = sp + 16;
    R(4) = R(28) + 1628;
    BL(0x808403ACu, fn_800C12B0);
    LFS(1, R(31) + 116);
    R(3) = R(28);
    LFS(0, sp + 20);
    FS(0, F(1) + F(0));
    STFS(R(28) + AC_POS_Y, 0);
    LFS(1, sp + 16);
    BL(0x808403C8u, hle_fn_2_D3770);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(28) + 1906, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(28) + 1906);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        LFS(0, sp + 16);
        R(3) = gm_u32(R(3) - 25088);
        NV_R(29, 0);
        LFS(1, R(3) + 56);
        LFS(2, R(3) + 64);
        cr_fcmp(ctx, 0, F(1), F(0));
        FS(2, F(1) + F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        int skip_12 = 0;
        if (CR_BIT(ctx, 2)) {
            STFS(R(28) + AC_POS_X, 1);
            R(3) = R(28) + 1628;
            LFS(2, R(31) + 96);
            BL(0x8084041Cu, fn_800C12F0);
            LFS(0, R(31) + 116);
            NV_R(29, 1);
            FS(0, F(0) + F(1));
            STFS(R(28) + AC_POS_Y, 0);
            skip_12 = 1;
        }
        if (!skip_12) {
            if (wm_fle(GM_PASS, 2, 0)) {
                STFS(R(28) + AC_POS_X, 2);
                R(3) = R(28) + 1628;
                R(4) = sp + 16;
                STFS(sp + 16, 2);
                BL(0x80840450u, fn_800C12D0);
                NV_R(29, 1);
                skip_12 = 1;
            }
            if (!skip_12) {
                STFS(R(28) + AC_POS_X, 0);
            }
        }
        R(12) = gm_u32(R(28) + 1736);
        R(3) = R(28) + 1736;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80840470u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358E50;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80840488u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            LFS(1, R(31) + 128);
            LFS(0, R(28) + AC_SPEED_X);
            FS(0, F(1) * F(0));
            FU(2) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(2)); }
            R(0) = gm_u32(sp + 28);
            R(0) = (int16_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(29), 0) == 0) {
                    LFS(1, R(28) + AC_POS_X);
                    LFS(0, R(28) + AC_LAST_POS_X);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(2)); }
                        R(5) = 0x80430000u;
                        NV_R(31, gm_u32(R(28) + 0));
                        R(3) = sp + 8;
                        NV_R(30, gm_u32(sp + 28));
                        R(4) = R(28) + AC_POS_X;
                        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                        BL(0x808404E8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(29);
                        R(5) = R(31);
                        R(6) = sp + 8;
                        R(7) = (int16_t)R(30);
                        R(4) = 686;
                        R(8) = 0;
                        BL(0x80840504u, fn_801995A0);
                        R(3) = R(28);
                        BL(0x8084050Cu, hle_fn_2_D33F0);
                    }
                }
            }
        }
    }
    R(0) = (int16_t)ld16(base, (R(28) + AC_ANGLE_Z));
    R(3) = R(28) + 976;
    st16(base, (R(28) + 1040), R(0));
    R(12) = gm_u32(R(28) + 976);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80840528u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    BL(0x80840530u, hle_fn_2_D3250);
    R(3) = R(28);
    BL(0x80840538u, hle_fn_2_D2E60);
    R(3) = 1;
}

/* 0x80840560: daLiftRemoconXline_c::draw (vtable 0x809682C8 + 0x2C) */
static void lrx_draw(GM_CTX) {
    I2_FN(0x80840560u);
    R(0) = gm_u8(R(3) + 1899);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(3) + 1896));
        if (CMPS(R(0), 128) < 0) {
            R(0) = rotl32(R(0), 30) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
    }
    { uint32_t ea_ = R(3) + 1152; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808405A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808405C0: daLiftRemoconXline_c::doDelete (vtable 0x809682C8 + 0x14) */
static void lrx_doDelete(GM_CTX) {
    I2_FN(0x808405C0u);
    R(0) = gm_u32(R(3) + 1864);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 1902, (uint8_t)R(0));
        R(3) = 0;
    } else {
        R(3) = R(3) + 976;
        BL(0x808405F0u, fn_800DAED0);
        R(3) = 1;
    }
}

/* 0x80840610: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f; fields + 172, + 176, + 180, + 260 (by use) */
static void lrx_calcModel_610(GM_CTX) {
    I2_FN(0x80840610u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(3) + 124;
    BL(0x80840638u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8084064Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1152;
    R(4) = R(31) + 124;
    BL(0x80840658u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1152;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80840664u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1152;
    R(4) = 0;
    BL(0x80840670u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1152;
    R(5) = sp + 16;
    R(4) = 0;
    BL(0x80840680u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 60);
    LFS(1, sp + 44);
    LFS(0, sp + 28);
    STFS(R(31) + 1616, 0);
    STFS(R(31) + 1620, 1);
    STFS(R(31) + 1624, 2);
}

/* 0x808406B0: a member's virtual (its vtable 0x809683B0 + 0xC) (by use) */
static void lrx_mvt83B0_C(GM_CTX) {
    I2_FN(0x808406B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x808406E0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    NV_R(29, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = LRX_DATA_825C;
    BL(0x80840708u, hle_strcmp);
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
        { uint32_t ea_ = (R(5) - 29576); FU(1) = ld64(base, ea_); }
        st16(base, sp + 8, R(8));
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        st16(base, sp + 10, R(7));
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        st16(base, sp + 12, R(6));
        FS(31, F(0) - F(1));
        BL(0x80840768u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 16;
        FS(0, F(0) - F(31));
        STFS(sp + 16, 0);
        BL(0x80840780u, hle_fn_80241AA0);
    }
    R(0) = gm_u32(R(29) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(29) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = LRX_DATA_8264;
    BL(0x808407A4u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(7) = gm_u32(R(30) + 4);
        R(3) = R(31);
        R(4) = sp + 16;
        R(6) = (int16_t)ld16(base, (R(7) + 256));
        R(5) = (int16_t)ld16(base, (R(7) + 258));
        R(0) = (int16_t)ld16(base, (R(7) + 260));
        st16(base, sp + 8, R(6));
        st16(base, sp + 10, R(5));
        st16(base, sp + 12, R(0));
        BL(0x808407D4u, hle_fn_80241710);
        R(3) = gm_u32(R(30) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 32, R(0));
        R(4) = 0x80940000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1890));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) - 29576); FU(1) = ld64(base, ea_); }
        R(4) = sp + 16;
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        STFS(sp + 16, 0);
        BL(0x80840818u, hle_fn_80241AA0);
    }
}

/* 0x80840840: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 ..; fields + 1152, + 1272 (by use) */
static void lrx_createModel_840(GM_CTX) {
    I2_FN(0x80840840u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, LRX_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1120;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80840884u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 28;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 56;
    R(3) = R(3) + 4;
    BL(0x8084089Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1148, R(3));
    R(3) = R(28) + 1148;
    R(4) = R(29) + 56;
    BL(0x808408ACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1152;
    R(4) = sp + 24;
    R(5) = R(28) + 1120;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x808408D0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1152;
    BL(0x808408D8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1152;
    R(4) = R(28) + 1108;
    BL(0x808408E4u, hle_fn_8016A000);
    R(3) = R(28) + 1148;
    R(4) = R(29) + 72;
    BL(0x808408F0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1216;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1120;
    R(7) = 0;
    BL(0x80840914u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28) + 1216;
    R(4) = R(28) + 1152;
    R(5) = sp + 32;
    R(6) = 1;
    BL(0x8084092Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(28) + 1152;
    LFS(1, F_1_8C50);
    R(4) = R(28) + 1216;
    BL(0x80840940u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1148;
    R(4) = R(29) + 56;
    BL(0x8084094Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1272, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 1120;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1276;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x80840974u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1272);
    R(3) = R(28) + 1276;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(28) + 1152;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x80840994u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1152);
    R(3) = R(28) + 1152;
    R(4) = R(28) + 1276;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808409ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80940000u);
    R(3) = R(28) + 1276;
    LFS(1, F_0_8C58);
    R(4) = 0;
    BL(0x808409C0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) - 29608);
    R(3) = R(28) + 1276;
    R(4) = 0;
    BL(0x808409D0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1120;
    BL(0x808409D8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80840A00: not read further (by use): calls queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi, _vfCC__13dStageActor_cFP7Point2df; fields + 172, + 176, + 188, + 911 */
static void lrx_40a00(GM_CTX) {
    I2_FN(0x80840A00u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    R(5) = sp + 24;
    R(6) = sp + 12;
    R(7) = sp + 8;
    NV_R(31, 0);
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    R(3) = 0x80430000u;
    STFS(sp + 16, 0);
    R(3) = gm_u32(R(3) - 24320);
    STFS(sp + 20, 1);
    R(8) = gm_u8(R(30) + 911);
    BL(0x80840A4Cu, queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi_800EB930);
    R(0) = (int8_t)R(3);
    if (CMPS(R(0), 1) == 0) {
        NV_R(31, R(31) | 0x1u);
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25136);
    R(3) = R(3) + 0x90000u;
    R(0) = gm_u8(R(3) + 44);
    if (CMPU(R(0), 0x3u) == 0) {
        LFS(1, R(3) - 316);
        NV_R(31, R(31) | 0x2u);
    }
    if (CMPS(R(31), 2) == 0) {
        STFS(sp + 12, 1);
    } else {
        if (CMPS(R(31), 3) == 0) {
            LFS(0, sp + 12);
            if (wm_fle(GM_PASS, 0, 1)) {
                STFS(sp + 12, 1);
            }
        }
    }
    if (CMPS(R(31), 0) == 0) {
        return;
    }
    LFS(0, R(30) + AC_LAST_POS_Y);
    LFS(1, sp + 12);
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    int skip_13 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) skip_13 = 1;
    }
    if (!skip_13) {
        LFS(0, R(30) + AC_POS_Y);
        LFS(1, sp + 12);
        if (!wm_fle(GM_PASS, 0, 1)) {
            return;
        }
        LFS(0, R(30) + AC_LAST_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
    }
    LFS(1, R(30) + AC_POS_X);
    R(3) = 0x80940000u;
    LFS(0, F_6500);
    R(5) = 0x80940000u;
    LFS(2, sp + 12);
    R(3) = R(30);
    STFS(sp + 32, 1);
    R(4) = sp + 32;
    LFS(1, F_1_3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 0);
    BL(0x80840B20u, _vfCC__13dStageActor_cFP7Point2df_80065DC0);
}

/* 0x80840B40: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176 (by use) */
static void lrx_effect_b40(GM_CTX) {
    I2_FN(0x80840B40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(6) = 0;
    R(5) = sp + 8;
    LFS(0, F_5500_8C88);
    R(4) = 0;
    LFS(1, R(3) + AC_POS_Y);
    R(7) = 0;
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    R(3) = LRX_DATA_82A4;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80840B84u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80840BA0: not read further (by use): no calls; fields + 1320 */
static void lrx_40ba0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1320);
    R(4) = LRX_DATA_82B4;
    R(6) = R(3) + 1616;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1320;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80840BD0: not read further (by use): calls getPlayer__9daPyMng_cFi, lrx_effect_b40, setFrameForEntry__Q23m3d11anmTexPat_cFfi, isAnimationDone__Q23m3d6fanm_cFv; fields + 1072, + 1152, + 1876, + 1888 */
static void lrx_40bd0(GM_CTX) {
    I2_FN(0x80840BD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, 0);
    R(0) = gm_u8(R(3) + 1072);
    R(3) = (int8_t)R(0);
    if (CMPS(R(3), -1) != 0) {
        BL(0x80840C00u, hle_getPlayer__9daPyMng_cFi);
        R(3) = gm_u32(R(3) + 5332);
        R(0) = R(3) + 1;
        NV_R(30, (int8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 1888);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), R(30)) != 0) {
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 1268, (uint8_t)R(0));
            R(3) = R(31);
            gm_set_u32(R(31) + 1876, R(0));
            BL(0x80840C38u, hle_fn_2_D3390);
        } else {
            if (CMPS(R(30), 0) == 0) {
                R(3) = 3;
                R(0) = 2;
                gm_set_u8(R(31) + 1268, (uint8_t)R(3));
                R(3) = R(31);
                gm_set_u32(R(31) + 1876, R(0));
                BL(0x80840C5Cu, hle_fn_2_D3390);
            }
        }
    }
    R(0) = gm_u32(R(31) + 1876);
    if (CMPS(R(0), 2) != 0) {
        R(3) = R(30) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        R(4) = 0x80940000u;
        { uint32_t ea_ = (R(4) - 29576); FU(1) = ld64(base, ea_); }
        R(3) = R(31) + 1276;
        gm_set_u32(sp + 8, R(0));
        R(4) = 0;
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(1, F(0) - F(1));
        BL(0x80840C94u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(0) = gm_u32(R(31) + 1876);
    gm_set_u8(R(31) + 1888, (uint8_t)R(30));
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 1152);
        R(3) = R(31) + 1152;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80840CB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1216;
        BL(0x80840CC0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1876);
            if (CMPS(R(0), 2) == 0) {
                R(4) = 0x80940000u;
                R(3) = R(31) + 1276;
                LFS(1, F_0_8C58);
                R(4) = 0;
                BL(0x80840CE8u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
            }
            R(0) = 0;
            gm_set_u32(R(31) + 1876, R(0));
        }
    }
}

/* 0x80840D10: not read further (by use): calls setFlag__10daPlBase_cFi, checkHead__5dBc_cFUl, fn_800656C0; fields + 992, + 1072, + 1908 */
static void lrx_40d10(GM_CTX) {
    I2_FN(0x80840D10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(31, F_0_8C58);
    NV_R(31, 0);
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(3) + 992));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        NV_R(29, gm_u32(R(30) + 4));
        R(0) = gm_u8(R(29) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_15 = 0;
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 224);
            ctx->ctr = R(12);
            { ctx->lr = 0x80840D70u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                skip_15 = 1;
            }
            if (!skip_15) {
                R(3) = R(29);
                R(4) = 23;
                NV_R(31, R(31) + 1);
                BL(0x80840D88u, hle_setFlag__10daPlBase_cFi);
                skip_15 = 1;
            }
        }
        if (!skip_15) {
            if (CMPU(R(0), 0x2u) == 0) {
                NV_R(31, R(31) + 1);
                skip_15 = 1;
            }
            if (!skip_15) {
                if (CMPU(R(0), 0x3u) == 0) {
                    R(3) = R(29) + 492;
                    R(4) = 0;
                    BL(0x80840DB0u, checkHead__5dBc_cFUl_8006EF40);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(1, R(30) + 36);
                        R(0) = 0;
                        LFS(0, R(28) + 1908);
                        FS(0, F(1) + F(0));
                        cr_fcmp(ctx, 0, F(0), F(31));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = 1;
                        }
                        gm_set_u8(R(29) + 1113, (uint8_t)R(0));
                        R(0) = ld16(base, (R(29) + 8));
                        cr_cmp_u(ctx, 0, R(0), 0x193u);
                        int skip_14 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            if (CMPU(R(0), 0x191u) != 0) {
                                if (CMPU(R(0), 0x3Cu) != 0) skip_14 = 1;
                            }
                        }
                        if (!skip_14) {
                            R(0) = gm_u8(R(28) + 1072);
                            R(3) = R(29);
                            R(5) = 1;
                            R(4) = (int8_t)R(0);
                            BL(0x80840E08u, fn_800656C0);
                        } else {
                            R(0) = gm_u8(R(28) + 1072);
                            R(3) = R(29);
                            R(5) = 0;
                            R(4) = (int8_t)R(0);
                            BL(0x80840E20u, fn_800656C0);
                        }
                    }
                }
            }
        }
        NV_R(30, gm_u32(R(30) + 12));
    }
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(31);
}

/* 0x80840E60: not read further (by use): calls fn_800B3980; fields + 1072 */
static void lrx_40e60(GM_CTX) {
    I2_FN(0x80840E60u);
    R(5) = gm_u8(R(3) + 1072);
    R(0) = (int8_t)R(5);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(5) = 0;
    }
    R(3) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_15);
    R(3) = (int8_t)R(5);
    LFS(2, F_0_666667);
    BL(0x80840E94u, fn_800B3980);
    R(0) = (int16_t)R(3);
    if (CMPS(R(0), -3000) < 0) {
        R(3) = -3000;
        return;
    }
    if (CMPS(R(0), 3000) > 0) {
        R(3) = 3000;
    }
}

/* 0x80840ED0: not read further (by use): calls fn_8015F2E0; fields + 260 */
static void lrx_40ed0(GM_CTX) {
    I2_FN(0x80840ED0u);
    gptr sp = gm_frame_sp;
    R(4) = (int16_t)R(4);
    R(5) = 4;
    R(6) = 428;
    NV_R(31, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 8;
    st16(base, sp + 8, R(0));
    BL(0x80840F00u, hle_fn_8015F2E0);
    R(0) = (int16_t)ld16(base, sp + 8);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    NV_R(31, gm_u32(sp + 28));
    R(3) = (int16_t)ld16(base, sp + 8);
}

/* 0x80840F20: not read further (by use): no calls */
static void lrx_40f20(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25088);
    LFS(0, R(3) + 56);
    LFS(2, R(3) + 64);
    cr_fcmp(ctx, 0, F(0), F(1));
    FS(0, F(0) + F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        if (wm_fge(GM_PASS, 0, 1)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80840F60: not read further (by use): calls fn_800D8B00; fields + 1072 */
static void lrx_40f60(GM_CTX) {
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

/* 0x80840F90: not read further (by use): calls fn_80043A30, hideFukidashiTemporarily__8dGameComFiii, getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 1872 */
static void lrx_40f90(GM_CTX) {
    I2_FN(0x80840F90u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = ld16(base, (R(3) + 1872));
    if (CMPS(R(0), 0) != 0) {
        R(4) = (int8_t)R(4);
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 0)) {
            BL(0x80840FC8u, fn_80043A30);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                st16(base, (R(29) + 1872), R(0));
            }
        }
    }
    R(0) = ld16(base, (R(29) + 1872));
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int8_t)R(30);
        if (CMPS(R(3), -1) != 0) {
            NV_R(31, 0);
            gm_set_u32(R(29) + 1880, R(31));
            R(4) = 13;
            R(5) = 20;
            BL(0x80841004u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
            gm_set_u32(R(29) + 1884, R(31));
            R(3) = (int8_t)R(30);
            BL(0x80841010u, getRemotePlayer__6dAudioFi_80069530);
            R(4) = 0x80430000u;
            NV_R(31, R(3));
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 8;
            R(4) = R(29) + AC_POS_X;
            BL(0x80841028u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(6) = R(31);
            R(5) = sp + 8;
            R(4) = 679;
            BL(0x8084103Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80841070: probably a sound at a position (startSound / holdSound); calls getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, lrx_40f60; fields + 1072 (by use) */
static void lrx_playSound_1070(GM_CTX) {
    I2_FN(0x80841070u);
    gptr sp = gm_frame_sp;
    R(0) = 1;
    NV_R(29, R(3));
    gm_set_u32(R(3) + 1884, R(0));
    R(3) = gm_u8(R(3) + 1072);
    R(3) = (int8_t)R(3);
    BL(0x808410A0u, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x808410B8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = sp + 8;
    R(4) = 678;
    BL(0x808410CCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(29);
    BL(0x808410D4u, hle_fn_2_D37B0);
}

/* 0x808410F0: not read further (by use): calls hideFukidashiForLevel__8dGameComFiii; fields + 1072, + 1880 */
static void lrx_410f0(GM_CTX) {
    I2_FN(0x808410F0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1880);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1880, R(0));
    if (CMPS(R(0), 2) >= 0) {
        R(3) = gm_u8(R(3) + 1072);
        R(4) = 13;
        R(5) = 0;
        R(3) = (int8_t)R(3);
        BL(0x8084112Cu, hideFukidashiForLevel__8dGameComFiii_800B3720);
        R(3) = 0;
        R(0) = 2;
        gm_set_u32(R(31) + 1884, R(3));
        gm_set_u32(R(31) + 1880, R(0));
    }
}

/* 0x80841150: not read further (by use): calls showFukidashi__8dGameComFii; fields + 1072, + 1884 */
static void lrx_41150(GM_CTX) {
    R(0) = gm_u8(R(3) + 1072);
    R(6) = 0;
    R(5) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
    int skip_16 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_16 = 1;
    }
    int skip_17 = 0;
    if (!skip_16) {
        R(0) = gm_u32(R(3) + 1884);
        if (CMPS(R(0), 0) == 0) {
            skip_17 = 1;
        }
        if (!skip_17) {
            R(4) = 0x80430000u;
            R(0) = ((int32_t)R(5) * 572);
            R(4) = gm_u32(R(4) - 23776);
            R(4) = R(4) + R(0);
            R(0) = gm_u8(R(4) + 897);
            if (CMPS(R(0), 0) == 0) {
                R(6) = 1;
                skip_17 = 1;
            }
            if (!skip_17) {
                R(0) = gm_u32(R(4) + 872);
                if (CMPS(R(0), 13) != 0) {
                    skip_17 = 1;
                }
                if (!skip_17) {
                    R(6) = 1;
                    skip_17 = 1;
                }
            }
        }
    }
    if (!skip_17) {
        R(0) = 0;
        gm_set_u32(R(3) + 1884, R(0));
    }
    if (CMPS(R(6), 0) == 0) return;
    R(3) = gm_u8(R(3) + 1072);
    R(4) = 13;
    R(3) = (int8_t)R(3);
    showFukidashi__8dGameComFii_800B3600(ctx, base); return;
}

/* 0x808411C8: (empty; no StateID or vtable here refers to it) (by use) */
static void lrx_noop_411c8(GM_CTX) {
    return;
}

/* 0x808411D0: daLiftRemoconXline_c::initializeState_Wait (its StateID's, sinit) */
static void lrx_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x808411E0: daLiftRemoconXline_c::finalizeState_Wait (its StateID's, sinit) */
static void lrx_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808411F0: daLiftRemoconXline_c::executeState_Wait (its StateID's, sinit) */
static void lrx_executeState_Wait(GM_CTX) {
    I2_FN(0x808411F0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x8084120Cu, fn_800441E0);
    R(3) = R(31);
    BL(0x80841214u, hle_fn_2_D3560);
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
    R(0) = gm_u8(R(31) + 1898);
    if (CMPS(R(3), R(0)) >= 0) {
        R(3) = R(31);
        BL(0x80841250u, hle_fn_2_D38C0);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LRX_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8084126Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80841274u, hle_fn_2_D39A0);
}

/* 0x80841290: daLiftRemoconXline_c::initializeState_Move (its StateID's, sinit) */
static void lrx_initializeState_Move(GM_CTX) {
    return;
}

/* 0x808412A0: daLiftRemoconXline_c::finalizeState_Move (its StateID's, sinit) */
static void lrx_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808412B0: daLiftRemoconXline_c::executeState_Move (its StateID's, sinit) */
static void lrx_executeState_Move(GM_CTX) {
    I2_FN(0x808412B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    NV_R(29, R(3));
    NV_R(30, LRX_RO_8BF0);
    R(4) = sp + 8;
    gm_set_u32(sp + 24, R(0));
    BL(0x808412FCu, fn_800441E0);
    NV_R(31, R(3));
    R(3) = R(29);
    BL(0x80841308u, hle_fn_2_D3560);
    R(5) = R(31) & 0xFFu;
    CR0(ctx, R(5));
    int skip_20 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 1072);
        R(3) = R(29);
        R(4) = (int8_t)R(0);
        BL(0x80841320u, hle_fn_2_D37E0);
        if (CMPS(R(3), 0) == 0) {
            skip_20 = 1;
        }
        if (!skip_20) {
            R(0) = -1;
            gm_set_u8(R(29) + 1072, (uint8_t)R(0));
            skip_20 = 1;
        }
    }
    if (!skip_20) {
        R(0) = gm_u8(R(29) + 1072);
        R(3) = R(30) + 168;
        R(4) = (int8_t)R(0);
        R(0) = gm_u8(R(3) + R(4));
        R(0) = R(0) & R(5);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(4), -1) != 0) {
                R(3) = R(29);
                BL(0x8084135Cu, hle_fn_2_D37E0);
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
            R(3) = R(29);
            gm_set_u8(R(29) + 1072, (uint8_t)R(0));
            BL(0x80841388u, hle_fn_2_D38C0);
        }
        R(3) = gm_u8(R(29) + 1072);
        R(0) = gm_u8(sp + 8);
        R(3) = (int8_t)R(3);
        R(0) = (int8_t)R(0);
        if (CMPS(R(3), R(0)) == 0) {
            R(0) = 1;
            st16(base, (R(29) + 1872), R(0));
        }
    }
    R(0) = gm_u8(R(29) + 1072);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    int skip_23 = 0;
    if (CR_BIT(ctx, 0)) {
        skip_23 = 1;
    }
    int skip_24 = 0;
    if (!skip_23) {
        R(0) = gm_u8(R(29) + 1906);
        if (CMPS(R(0), 0) == 0) {
            skip_23 = 1;
        }
        if (!skip_23) {
            R(3) = R(29);
            BL(0x808413C8u, hle_fn_2_D36B0);
            R(0) = (uint32_t)-(int32_t)R(3);
            NV_R(27, (int16_t)ld16(base, (R(29) + AC_ANGLE_Z)));
            R(3) = R(29);
            R(4) = (int16_t)R(0);
            BL(0x808413DCu, hle_fn_2_D3720);
            R(0) = (int16_t)R(3);
            NV_R(28, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2976);
            int skip_18 = 0;
            if (!CR_BIT(ctx, 0)) {
                if (CMPS(R(27), 2976) <= 0) skip_18 = 1;
            }
            int skip_21 = 0;
            if (!skip_18) {
                R(0) = (int16_t)R(3);
                if (CMPS(R(0), -2976) > 0) {
                    skip_21 = 1;
                }
                if (!skip_21) {
                    if (CMPS(R(27), -2976) < 0) {
                        skip_21 = 1;
                    }
                }
            }
            if (!skip_21) {
                R(3) = R(29);
                R(4) = R(31) & 0xFFu;
                BL(0x80841414u, fn_800439B0);
                R(3) = R(29);
                BL(0x8084141Cu, hle_fn_2_D3940);
            }
            R(0) = (uint32_t)-(int32_t)R(28);
            R(4) = R(30) + 56;
            R(3) = (int16_t)R(0);
            { uint32_t ea_ = (R(30) + 136); FU(4) = ld64(base, ea_); }
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(3));
            R(0) = 3000;
            LFS(2, R(4) + 4);
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            FS(1, F(0) - F(4));
            LFS(6, R(4) + 12);
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            gm_set_u32(sp + 20, R(3));
            FS(3, F(1) * F(2));
            FS(1, F(0) - F(4));
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            gm_set_u32(sp + 28, R(0));
            FS(2, F(0) - F(4));
            LFS(0, R(30) + 176);
            FS(5, F(3) / F(1));
            { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
            FU(3) = FU(5) & ~0x8000000000000000ull;
            FS(2, F(2) * F(6));
            FS(1, F(1) - F(4));
            F(30) = frsp(F(3));
            FS(31, F(2) / F(1));
            cr_fcmp(ctx, 0, F(30), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(30, R(30) + 104);
            }
            LFS(0, R(30) + 104);
            R(3) = R(30) + 56;
            LFS(29, R(3) + 8);
            cr_fcmp(ctx, 0, F(5), F(0));
            int skip_19 = 0;
            if (CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(31), F(0));
                if (CR_BIT(ctx, 1)) skip_19 = 1;
            }
            int skip_22 = 0;
            if (!skip_19) {
                LFS(0, R(30) + 104);
                cr_fcmp(ctx, 0, F(5), F(0));
                if (!CR_BIT(ctx, 1)) {
                    skip_22 = 1;
                }
                if (!skip_22) {
                    cr_fcmp(ctx, 0, F(31), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        skip_22 = 1;
                    }
                }
            }
            if (!skip_22) {
                cr_fcmp(ctx, 0, F(30), F(29));
                if (CR_BIT(ctx, 0)) {
                    FU(30) = FU(29);
                }
            }
            FU(0) = FU(30) & ~0x8000000000000000ull;
            R(3) = R(29) + AC_SPEED_X;
            FU(1) = FU(31);
            F(2) = frsp(F(0));
            BL(0x808414E8u, fn_8015F470);
            if (CMPS(R(3), 0) == 0) {
                LFS(0, R(30) + 104);
                cr_fcmp(ctx, 0, F(30), F(0));
                if (CR_BIT(ctx, 2)) {
                    FU(1) = FU(31);
                    R(3) = R(29) + AC_SPEED_X;
                    FU(2) = FU(29);
                    BL(0x8084150Cu, fn_8015F470);
                }
            }
            R(3) = R(30) + 56;
            LFS(2, R(30) + 180);
            LFS(0, R(3) + 12);
            LFS(1, R(29) + AC_SPEED_X);
            FS(0, F(2) + F(0));
            STFS(R(29) + AC_SPEED_MAX_X, 0);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                STFS(R(29) + AC_SPEED_X, 0);
                skip_24 = 1;
            }
            if (!skip_24) {
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    skip_24 = 1;
                }
                if (!skip_24) {
                    STFS(R(29) + AC_SPEED_X, 0);
                    skip_24 = 1;
                }
            }
        }
    }
    if (!skip_24) {
        LFS(0, R(30) + 104);
        R(3) = R(29);
        STFS(R(29) + AC_SPEED_X, 0);
        R(4) = 0;
        BL(0x8084155Cu, hle_fn_2_D3720);
    }
    LFS(1, R(30) + 184);
    R(3) = R(29);
    LFS(0, R(29) + AC_SPEED_X);
    R(4) = (int16_t)ld16(base, (R(29) + 1890));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    st16(base, (R(29) + 1892), R(0));
    R(0) = (int16_t)R(0);
    R(0) = R(4) + R(0);
    st16(base, (R(29) + 1890), R(0));
    BL(0x80841590u, hle_fn_2_D39A0);
    R(11) = sp + 64;
}

/* 0x808415C0: daLiftRemoconXline_c::initializeState_End (its StateID's, sinit) */
static void lrx_initializeState_End(GM_CTX) {
    return;
}

/* 0x808415D0: daLiftRemoconXline_c::finalizeState_End (its StateID's, sinit) */
static void lrx_finalizeState_End(GM_CTX) {
    return;
}

/* 0x808415E0: daLiftRemoconXline_c::executeState_End (its StateID's, sinit) */
static void lrx_executeState_End(GM_CTX) {
    R(4) = 0;
    hle_fn_2_D3720(ctx, base); return;
}

/* 0x808415F0: daLiftRemoconXline_c::dtor (vtable 0x809682C8 + 0x48) */
static void lrx_dtor(GM_CTX) {
    I2_FN(0x808415F0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x65Cu; ctx->xer_ca = R(31) < a_; }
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
                            BL(0x8084164Cu, hle___dt__15dStateMgrBase_cFv);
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
                            BL(0x80841668u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(31);
        R(4) = D_8076F3D0;
        R(5) = 8;
        R(6) = 7;
        BL(0x80841680u, __destroy_arr_802DCA98);
    }
    { uint32_t a_ = R(28); R(30) = a_ + 0x528u; ctx->xer_ca = R(30) < a_; }
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x8084169Cu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x808416B0u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(28) + 1276;
    R(4) = -1;
    BL(0x808416BCu, hle___dt__Q23m3d11anmTexPat_cFv);
    { uint32_t a_ = R(28); R(3) = a_ + 0x4C0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808416CCu, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(28) + 1152;
    R(4) = -1;
    BL(0x808416D8u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1120;
    R(4) = -1;
    BL(0x808416E4u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(28), 0) != 0) {
        { uint32_t a_ = R(28); R(3) = a_ + 0x3D0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808416FCu, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(28);
        R(4) = 0;
        BL(0x80841708u, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x80841718u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80841740: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lrx_sinit(GM_CTX) {
    I2_FN(0x80841740u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, LRX_PROFILE);
    R(3) = R(29) + 424;
    NV_R(27, gm_u32(R(29) + 424));
    R(6) = R(29) + 436;
    R(5) = R(29) + 448;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LRX_BSS_B4E8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 532;
    R(10) = gm_u32(R(29) + 436);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 448);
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
    BL(0x808417C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LRX_DATA_84D0);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80840000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 6592;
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
    BL(0x8084182Cu, __register_global_object_8076D820);
    R(3) = R(29) + 460;
    R(6) = R(29) + 472;
    R(5) = R(29) + 484;
    NV_R(27, gm_u32(R(29) + 460));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 568;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 472);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 484);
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
    BL(0x8084188Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 6592;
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
    BL(0x808418E8u, __register_global_object_8076D820);
    R(3) = R(29) + 496;
    R(6) = R(29) + 508;
    R(5) = R(29) + 520;
    NV_R(27, gm_u32(R(29) + 496));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 604;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 508);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 520);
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
    BL(0x80841948u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 6592;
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
    BL(0x808419A4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80841B40: the profile's build (AC_LIFT_RIDE_HMOVE): new daLiftRideHMove_c, its constructor inlined (the vtable 0x80968524) */
static void lrh_build(GM_CTX) {
    I2_FN(0x80841B40u);
    R(3) = 1480;
    BL(0x80841B60u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80841B70u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        NV_R(29, R(30) + 980);
        R(3) = LRH_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x80841B90u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 28, R(31));
        R(3) = R(29) + 32;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x80841BB4u, __construct_array_802DC9A0);
        R(3) = R(30) + 1288;
        BL(0x80841BBCu, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(30);
}

/* 0x80841BE0: daLiftRideHMove_c::create (vtable 0x80968524 + 0x8) */
static void lrh_create(GM_CTX) {
    I2_FN(0x80841BE0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, LRH_RO_8CB8);
    NV_R(30, R(3));
    R(4) = R(30) + AC_POS_Z;
    R(3) = R(3) + AC_SCALE_X;
    gm_set_u32(sp + 24, R(0));
    gm_set_u32(sp + 32, R(0));
    BL(0x80841C18u, fn_800437D0);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = R(0) & 0xFu;
    R(4) = R(3) + 1;
    if (CMPS(R(4), 2) < 0) {
        R(4) = 2;
    }
    R(0) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    LFS(0, R(31) + 28);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    R(3) = R(4) ^ 0x80000000u;
    R(0) = gm_u32(R(30) + FB_PARAM);
    gm_set_u32(sp + 36, R(3));
    R(5) = 0;
    { uint32_t ea_ = (R(31) + 48); FU(5) = ld64(base, ea_); }
    R(0) = rotl32(R(0), 12) & 0xFu;
    { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
    FS(4, F(2) - F(5));
    LFS(3, R(31) + 24);
    FS(1, F(1) - F(5));
    STFS(sp + 8, 0);
    FS(2, F(3) * F(4));
    STFS(R(30) + 1452, 4);
    FS(1, F(3) * F(1));
    STFS(R(30) + 1456, 2);
    STFS(R(30) + AC_SCALE_X, 1);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 1;
    } else {
        if (CMPU(R(0), 0x2u) == 0) {
            R(5) = 4;
        }
    }
    LFS(2, sp + 8);
    R(0) = 0;
    LFS(1, sp + 12);
    R(3) = R(30) + 980;
    LFS(0, sp + 16);
    gm_set_u32(R(30) + 1280, R(4));
    STFS(R(30) + 1228, 2);
    STFS(R(30) + 1232, 1);
    STFS(R(30) + 1236, 0);
    gm_set_u32(R(30) + 1284, R(5));
    st16(base, (R(30) + 1264), R(0));
    st16(base, (R(30) + 1266), R(0));
    st16(base, (R(30) + 1268), R(0));
    BL(0x80841CE0u, fn_800C06C0);
    R(3) = R(30) + 1404;
    BL(0x80841CE8u, fn_800BFE70);
    LFS(2, R(31) + 28);
    R(8) = 0x80430000u;
    LFS(3, R(30) + 1456);
    R(3) = 0x80430000u;
    LFS(0, R(31) + 32);
    R(4) = R(30);
    FS(1, F(3) + F(2));
    LFS(6, R(30) + AC_POS_X);
    FS(4, F(0) + F(3));
    LFS(5, R(30) + AC_POS_Y);
    LFS(0, R(30) + AC_POS_Z);
    R(5) = 0;
    STFS(R(30) + 1420, 5);
    FU(5) = FU(4) ^ 0x8000000000000000ull;
    LFS(3, F_8);
    R(3) = R(30) + 1288;
    STFS(R(30) + 1416, 6);
    R(6) = 1;
    R(7) = 0;
    STFS(R(30) + 1424, 0);
    STFS(R(30) + 1440, 2);
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 2);
    STFS(R(30) + 216, 2);
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(30) + 1362, (uint8_t)R(0));
    BL(0x80841D54u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = R(30) + 1288;
    BL(0x80841D5Cu, addToList__13BasicColliderFv_800DAE80);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(4) = rotl32(R(0), 16) & 0x1u;
    gm_set_u8(R(30) + 1472, (uint8_t)R(4));
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    R(3) = rotl32(R(0), 24) & 0xFu;
    gm_set_u8(R(30) + 840, (uint8_t)R(4));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
        LFS(0, R(31) + 28);
        R(0) = (uint32_t)-(int32_t)R(0);
        { uint32_t ea_ = (R(31) + 48); FU(2) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        STFS(R(30) + 1448, 0);
        FS(0, F(1) - F(2));
        STFS(R(30) + 1444, 0);
    } else {
        R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
        LFS(2, R(31) + 28);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = (R(31) + 48); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        STFS(R(30) + 1444, 2);
        FS(0, F(0) - F(1));
        STFS(R(30) + 1448, 0);
    }
    R(0) = rotl32(R(3), 5) & 0xFFFFFFE0u;
    LFS(4, R(31) + 28);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    LFS(0, R(31) + 44);
    R(3) = R(31) + 16;
    { uint32_t ea_ = (R(31) + 48); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    R(0) = gm_u32(R(30) + FB_PARAM);
    FS(3, F(1) - F(2));
    LFS(2, R(31) + 40);
    R(4) = rotl32(R(0), 4) & 0x1u;
    CR0(ctx, R(4));
    R(0) = rotl32(R(0), 10) & 0x4u;
    LFS(5, R(3) + R(0));
    FS(2, F(2) * F(3));
    LFS(1, R(31) + 36);
    STFS(R(30) + 1464, 5);
    FS(1, F(1) + F(2));
    STFS(R(30) + 1468, 4);
    STFS(R(30) + 1384, 4);
    STFS(R(30) + 1388, 4);
    STFS(R(30) + 1392, 1);
    STFS(R(30) + 1396, 0);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    gm_set_u32(R(30) + 1460, R(4));
    int skip_25 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_25 = 1;
    }
    int skip_26 = 0;
    if (!skip_25) {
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
            R(3) = R(30) + 1404;
            BL(0x80841E6Cu, fn_800BFFF0);
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LRH_SID_MOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80841E88u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_26 = 1;
        }
        if (!skip_26) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LRH_SID_NODISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80841EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_26 = 1;
        }
    }
    if (!skip_26) {
        R(3) = R(30) + 1404;
        BL(0x80841EB4u, fn_800BFFF0);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LRH_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80841ED0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(30) + 1452);
    R(3) = R(30) + 980;
    R(4) = R(30) + AC_POS_X;
    BL(0x80841EE0u, fn_800C0750);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80841F00: daLiftRideHMove_c::execute (vtable 0x80968524 + 0x20) */
static void lrh_execute(GM_CTX) {
    I2_FN(0x80841F00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80841F28u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80841F4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1404;
    BL(0x80841F54u, fn_800BFE90);
    LFS(2, R(31) + 1456);
    R(4) = 0x80940000u;
    LFS(1, R(31) + 1440);
    R(3) = R(31) + 1288;
    LFS(0, F_0_8CD4);
    FS(4, F(2) + F(1));
    LFS(3, R(31) + 1416);
    LFS(2, R(31) + 1420);
    LFS(1, R(31) + 1424);
    STFS(R(31) + AC_POS_X, 3);
    STFS(R(31) + AC_POS_Y, 2);
    STFS(R(31) + AC_POS_Z, 1);
    STFS(R(31) + 1364, 4);
    STFS(R(31) + 1368, 0);
    STFS(R(31) + 208, 4);
    STFS(R(31) + 212, 0);
    STFS(R(31) + 216, 0);
    R(12) = gm_u32(R(31) + 1288);
    STFS(sp + 8, 4);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 12, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x80841FB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + AC_POS_X);
    R(3) = R(31) + 980;
    LFS(0, R(31) + 1440);
    R(4) = R(31) + AC_POS_X;
    LFS(1, R(31) + 1452);
    FS(0, F(2) + F(0));
    STFS(R(31) + AC_POS_X, 0);
    BL(0x80841FD0u, fn_800C0750);
    R(3) = 1;
}

/* 0x80841FF0: daLiftRideHMove_c::draw (vtable 0x80968524 + 0x2C) */
static void lrh_draw(GM_CTX) {
    I2_FN(0x80841FF0u);
    R(0) = gm_u8(R(3) + 1414);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    } else {
        R(3) = R(3) + 980;
        BL(0x80842018u, fn_800C07B0);
        R(3) = 1;
    }
}

/* 0x80842030: daLiftRideHMove_c::postDraw (vtable 0x80968524 + 0x34) */
static void lrh_postDraw(GM_CTX) {
    afterDraw__13dStageActor_cFi_800645E0(ctx, base); return;
}

/* 0x80842040: daLiftRideHMove_c::doDelete (vtable 0x80968524 + 0x14) */
static void lrh_doDelete(GM_CTX) {
    I2_FN(0x80842040u);
    R(3) = R(3) + 1288;
    BL(0x80842054u, fn_800DAED0);
    R(3) = 1;
}

/* 0x80842070: daLiftRideHMove_c::ActorDrawCullCheck (vtable 0x80968524 + 0x60) */
static void lrh_ActorDrawCullCheck(GM_CTX) {
    I2_FN(0x80842070u);
    R(4) = R(3);
    R(3) = R(3) + AC_POS_X;
    R(4) = R(4) + 1384;
    BL(0x8084208Cu, someCheck__8dGameComFP7mVec3_cP11sRangeDataF_800B55F0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x808420B0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180, + 1452 (by use) */
static void lrh_effect_20b0(GM_CTX) {
    I2_FN(0x808420B0u);
    gptr sp = gm_frame_sp;
    R(4) = LRH_RO_8CB8;
    LFS(1, R(4) + 56);
    LFS(0, R(4) + 64);
    LFS(31, R(4) + 68);
    NV_R(31, 0x80970000u);
    NV_R(29, 0);
    LFS(2, R(3) + 1452);
    LFS(3, R(3) + AC_POS_Z);
    FS(2, F(2) * F(1));
    LFS(4, R(3) + AC_POS_X);
    LFS(1, R(4) + 60);
    FS(0, F(3) + F(0));
    LFS(3, R(3) + AC_POS_Y);
    FU(2) = fctiw_bits(F(2), 1);
    FS(1, F(4) + F(1));
    STFS(sp + 12, 3);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(2)); }
    STFS(sp + 8, 1);
    NV_R(30, gm_u32(sp + 28));
    STFS(sp + 16, 0);
    for (;;) {
        if (CMPS(R(29), R(30)) >= 0) break;
        GM_LOOP();
        R(3) = R(31) - 31468;
        R(5) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80842140u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        LFS(0, sp + 8);
        NV_R(29, R(29) + 1);
        FS(0, F(0) + F(31));
        STFS(sp + 8, 0);
    }
}

/* 0x80842180: daLiftRideHMove_c::initializeState_NoDisp (its StateID's, sinit) */
static void lrh_initializeState_NoDisp(GM_CTX) {
    I2_FN(0x80842180u);
    NV_R(31, R(3));
    R(3) = R(3) + 1404;
    BL(0x8084219Cu, fn_800BFFC0);
    R(3) = R(31) + 1288;
    BL(0x808421A4u, fn_800DAED0);
}

/* 0x808421C0: daLiftRideHMove_c::finalizeState_NoDisp (its StateID's, sinit) */
static void lrh_finalizeState_NoDisp(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = gm_u8(R(3) + 1472);
    LFS(0, F_0_8CD4);
    STFS(R(3) + 1440, 0);
    STFS(R(3) + 1468, 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x808421E0: daLiftRideHMove_c::executeState_NoDisp (its StateID's, sinit) */
static void lrh_executeState_NoDisp(GM_CTX) {
    I2_FN(0x808421E0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(6) = gm_u32(SWITCHFLAGMNG_P);
    R(0) = gm_u32(R(3) + 856);
    R(5) = gm_u32(R(6) + 0);
    R(4) = gm_u32(R(3) + 860);
    R(6) = gm_u32(R(6) + 4);
    R(0) = R(5) & R(0);
    R(4) = R(6) & R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1404;
        BL(0x80842224u, fn_800BFF90);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LRH_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80842240u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, R(31) + 1416);
        R(3) = R(31);
        LFS(1, R(31) + 1420);
        LFS(0, R(31) + 1424);
        STFS(R(31) + AC_POS_X, 2);
        STFS(R(31) + AC_POS_Y, 1);
        STFS(R(31) + AC_POS_Z, 0);
        BL(0x80842260u, hle_fn_2_D4900);
    }
}

/* 0x80842280: daLiftRideHMove_c::initializeState_Move (its StateID's, sinit) */
static void lrh_initializeState_Move(GM_CTX) {
    R(3) = R(3) + 1288;
    addToList__13BasicColliderFv_800DAE80(ctx, base); return;
}

/* 0x80842290: daLiftRideHMove_c::finalizeState_Move (its StateID's, sinit) */
static void lrh_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808422A0: daLiftRideHMove_c::executeState_Move (its StateID's, sinit) */
static void lrh_executeState_Move(GM_CTX) {
    I2_FN(0x808422A0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(5) = R(0) & 0x1u;
    gm_set_u32(sp + 8, R(5));
    R(6) = rotl32(R(0), 2) & 0x4u;
    LFS(0, R(3) + 1464);
    R(5) = R(5) + 1;
    STFS(sp + 12, 0);
    R(7) = R(3) + R(6);
    R(0) = rotl32(R(5), 2) & 0x4u;
    NV_R(30, R(5) & 0x1u);
    LFS(0, R(7) + 1444);
    R(6) = R(3) + R(0);
    STFS(sp + 16, 0);
    R(5) = R(31) + 1440;
    R(3) = R(3) + 1400;
    LFS(0, R(6) + 1444);
    STFS(sp + 20, 0);
    BL(0x80842304u, fn_800C0260);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u8(R(31) + 840, (uint8_t)R(30));
    }
    R(0) = gm_u32(R(31) + 1460);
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
            R(4) = LRH_SID_NODISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80842360u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x80842368u, hle_fn_2_D4900);
        }
    }
}

/* 0x80842380: daLiftRideHMove_c::initializeState_Fall (its StateID's, sinit) */
static void lrh_initializeState_Fall(GM_CTX) {
    R(4) = LRH_RO_8CB8;
    LFS(2, R(4) + 28);
    LFS(1, R(4) + 72);
    LFS(0, R(4) + 76);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x808423B0: daLiftRideHMove_c::finalizeState_Fall (its StateID's, sinit) */
static void lrh_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x808423C0: daLiftRideHMove_c::executeState_Fall (its StateID's, sinit) */
static void lrh_executeState_Fall(GM_CTX) {
    I2_FN(0x808423C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808423D8u, hle_HandleYSpeed);
    R(4) = gm_u32(R(31) + FB_PARAM);
    R(0) = 0x43300000u;
    R(3) = 0x80940000u;
    R(5) = 0x80940000u;
    R(6) = R(4) & 0xFu;
    { uint32_t ea_ = (R(3) - 29432); FU(1) = ld64(base, ea_); }
    R(6) = R(6) + 1;
    gm_set_u32(sp + 12, R(6));
    LFS(5, R(31) + 1420);
    R(4) = 0x80940000u;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(31);
    LFS(4, R(31) + AC_SPEED_Y);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(2, R(5) - 29444);
    FS(4, F(5) + F(4));
    FS(3, F(0) - F(1));
    LFS(1, R(4) - 29488);
    STFS(R(31) + 1420, 4);
    LFS(0, R(31) + AC_POS_X);
    FS(2, F(2) * F(3));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 224);
    FS(1, F(1) * F(2));
    FS(1, F(0) + F(1));
    ctx->ctr = R(12);
    { ctx->lr = 0x80842444u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80842450u, hle_checkZoneBoundaries__13dStageActor_cFUi);
}

/* 0x80842470: daLiftRideHMove_c::dtor (vtable 0x80968524 + 0x48) */
static void lrh_dtor(GM_CTX) {
    I2_FN(0x80842470u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x508u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808424A8u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x3D4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 32;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 3;
            BL(0x808424C8u, __destroy_arr_802DCA98);
            R(3) = R(31);
            R(4) = -1;
            BL(0x808424D4u, __dt__16dHeapAllocator_cFv_80069060);
        }
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x808424E8u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x808424F8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80842520: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lrh_sinit(GM_CTX) {
    I2_FN(0x80842520u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, LRH_PROFILE);
    R(3) = R(29) + 256;
    NV_R(27, gm_u32(R(29) + 256));
    R(6) = R(29) + 268;
    R(5) = R(29) + 280;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LRH_BSS_B5A8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 364;
    R(10) = gm_u32(R(29) + 268);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 280);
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
    BL(0x808425A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LRH_DATA_86D8);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80840000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 10144;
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
    BL(0x8084260Cu, __register_global_object_8076D820);
    R(3) = R(29) + 292;
    R(6) = R(29) + 304;
    R(5) = R(29) + 316;
    NV_R(27, gm_u32(R(29) + 292));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 400;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 304);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 316);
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
    BL(0x8084266Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 10144;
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
    BL(0x808426C8u, __register_global_object_8076D820);
    R(3) = R(29) + 328;
    R(6) = R(29) + 340;
    R(5) = R(29) + 352;
    NV_R(27, gm_u32(R(29) + 328));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 432;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 340);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 352);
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
    BL(0x80842728u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 10144;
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
    BL(0x80842784u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80842920: the profile's build (LIFT_RIDE_OFF): new daLiftRideOff_c, its constructor inlined (the vtable 0x80968778) */
static void lro_build(GM_CTX) {
    I2_FN(0x80842920u);
    gptr sp = gm_frame_sp;
    R(3) = 3856;
    BL(0x80842944u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80842954u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 980;
        R(4) = LRO_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80842968u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1008, R(30));
        R(3) = R(29) + 1012;
        BL(0x80842978u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1076);
        R(3) = R(28);
        BL(0x80842984u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = LRO_DATA_1528;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1132, R(31));
        R(3) = R(29) + 1144;
        gm_set_u32(R(29) + 1136, R(30));
        gm_set_u32(R(29) + 1140, R(30));
        BL(0x808429ACu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1132, R(3));
        R(3) = R(29) + 1188;
        gm_set_u32(R(29) + 1172, R(30));
        gm_set_u32(R(29) + 1176, R(31));
        gm_set_u32(R(29) + 1180, R(30));
        gm_set_u32(R(29) + 1184, R(30));
        BL(0x808429D0u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1176, R(3));
        R(4) = RIDEABLEACTORCOLLIDER___CT;
        gm_set_u32(R(29) + 1216, R(30));
        R(3) = R(29) + 2996;
        R(5) = D_80801F80;
        R(6) = 92;
        R(7) = 9;
        BL(0x80842A00u, __construct_array_802DC9A0);
        R(3) = LRO_DATA_8858;
        gm_set_u32(R(29) + 3824, R(3));
        gm_set_u32(R(29) + 3828, R(29));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80842A40: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80968858) (by use) */
static void lro_stateIf8858_dtor(GM_CTX) {
    I2_FN(0x80842A40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80842A68u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80842A80: not read further (by use): no calls */
static void lro_42a80(GM_CTX) {
    R(0) = 255;
    gm_set_u8(R(3) + 0, (uint8_t)R(0));
    gm_set_u8(R(3) + 1, (uint8_t)R(0));
}

/* 0x80842A90: not read further (by use): no calls */
static void lro_42a90(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 0, (uint8_t)R(4));
    gm_set_u8(R(3) + 1, (uint8_t)R(4));
    gm_set_u8(R(3) + 2, (uint8_t)R(0));
}

/* 0x80842AB0: not read further (by use): no calls; fields + 0 */
static void lro_42ab0(GM_CTX) {
    R(0) = gm_u8(R(3) + 0);
    if (CMPU(R(0), 0x8u) < 0) {
        R(3) = 1;
        return;
    }
    R(3) = gm_u8(R(3) + 1);
    R(0) = R(3) - 8;
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80842AE0: not read further (by use): calls lro_42ab0, fn_800D81D0; fields + 0, + 1, + 2 */
static void lro_42ae0(GM_CTX) {
    I2_FN(0x80842AE0u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x80842B00u, hle_fn_2_D5300);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = gm_u8(R(31) + 2);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u8(R(31) + 2);
        R(0) = R(3) - 1;
        gm_set_u8(R(31) + 2, (uint8_t)R(0));
        return;
    }
    R(3) = gm_u8(R(31) + 0);
    R(0) = gm_u8(R(31) + 1);
    if (CMPU(R(3), R(0)) == 0) {
        R(0) = ((int32_t)R(3) * 88);
        R(3) = 0x80940000u;
        LFS(1, F_M0_5);
        R(3) = R(30) + R(0);
        BL(0x80842B38u, hle_fn_800D81D0);
    } else {
        if (CMPU(R(3), 0x8u) < 0) {
            R(0) = ((int32_t)R(3) * 88);
            R(3) = 0x80940000u;
            LFS(1, F_M0_5);
            R(3) = R(30) + R(0);
            BL(0x80842B58u, hle_fn_800D81D0);
        }
        R(0) = gm_u8(R(31) + 1);
        if (CMPU(R(0), 0x8u) < 0) {
            R(0) = ((int32_t)R(0) * 88);
            R(3) = 0x80940000u;
            LFS(1, F_M0_5);
            R(3) = R(30) + R(0);
            BL(0x80842B78u, hle_fn_800D81D0);
        }
    }
    R(3) = gm_u8(R(31) + 0);
    if (CMPU(R(3), 0x8u) < 0) {
        R(0) = R(3) + 1;
        gm_set_u8(R(31) + 0, (uint8_t)R(0));
    }
    R(3) = gm_u8(R(31) + 1);
    if (CMPU(R(3), 0x8u) < 0) {
        R(0) = R(3) - 1;
        gm_set_u8(R(31) + 1, (uint8_t)R(0));
    }
    R(0) = 4;
    gm_set_u8(R(31) + 2, (uint8_t)R(0));
    R(3) = gm_u8(R(31) + 2);
    R(0) = R(3) - 1;
    gm_set_u8(R(31) + 2, (uint8_t)R(0));
}

/* 0x80842BD0: not read further (by use): no calls */
static void lro_42bd0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(0));
    gm_set_u8(R(3) + FB_PARAM, (uint8_t)R(0));
}

/* 0x80842BE0: not read further (by use): no calls; fields + 4 */
static void lro_42be0(GM_CTX) {
    R(4) = gm_u8(R(3) + FB_PARAM);
    if (CMPS(R(4), 0) == 0) return;
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + FB_PARAM, (uint8_t)R(0));
}

/* 0x80842C00: not read further (by use): no calls */
static void lro_42c00(GM_CTX) {
    R(0) = 30;
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u8(R(3) + FB_PARAM, (uint8_t)R(0));
}

/* 0x80842C10: not read further (by use): no calls; fields + 4 */
static void lro_42c10(GM_CTX) {
    R(3) = gm_u8(R(3) + FB_PARAM);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80842C30: not read further (by use): calls PSMTXCopy_801C0500, PSMTXTrans_801C0BD0, PSMTXConcat_801C0540, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs; fields + 4 */
static void lro_42c30(GM_CTX) {
    I2_FN(0x80842C30u);
    gptr sp = gm_frame_sp;
    R(6) = LRO_RO_8D30;
    NV_R(30, R(5));
    R(3) = gm_u32(R(3) + FB_PARAM);
    NV_R(31, R(3) + 1220);
    R(3) = R(6) + 8;
    for (;;) {
        R(0) = gm_u8(R(6) + 0);
        if (CMPU(R(4), R(0)) == 0) {
            { uint32_t a_ = sp; R(4) = a_ + 0x40u; ctx->xer_ca = R(4) < a_; }
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(5) + 0);
                BL(0x80842C7Cu, PSMTXCopy_801C0500);
            }
            R(3) = 0x80940000u;
            LFS(2, R(31) + 44);
            LFS(1, F_0_8D18);
            R(3) = sp + 16;
            FU(3) = FU(1);
            BL(0x80842C94u, PSMTXTrans_801C0BD0);
            R(3) = sp + 64;
            R(4) = sp + 16;
            R(5) = R(3);
            BL(0x80842CA4u, PSMTXConcat_801C0540);
            R(0) = (int16_t)ld16(base, (R(31) + 26));
            R(3) = sp + 64;
            st16(base, sp + 12, R(0));
            R(4) = sp + 12;
            BL(0x80842CB8u, hle_applyRotationX__4mMtxFPs);
            R(0) = (int16_t)ld16(base, (R(31) + 52));
            R(3) = sp + 64;
            st16(base, sp + 8, R(0));
            R(4) = sp + 8;
            BL(0x80842CCCu, hle_applyRotationZ__4mMtxFPs);
            R(4) = gm_u32(R(30) + 0);
            R(3) = sp + 64;
            BL(0x80842CD8u, PSMTXCopy_801C0500);
        } else {
            R(6) = R(6) + 1;
            NV_R(31, R(31) + 88);
            if (CMPU(R(6), R(3)) < 0) { GM_LOOP(); continue; }
        }
        return;
    }
}

/* 0x80842D10: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1012 (by use) */
static void lro_createModel_2d10(GM_CTX) {
    I2_FN(0x80842D10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, LRO_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 980;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80842D54u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 32;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 60;
    R(3) = R(3) + 4;
    BL(0x80842D6Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1008, R(3));
    R(3) = R(28) + 1008;
    R(4) = R(29) + 60;
    BL(0x80842D7Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1012;
    R(4) = sp + 32;
    R(5) = R(28) + 980;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80842DA0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1012;
    BL(0x80842DA8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(4) = 0x80940000u;
    R(3) = R(28) + 1008;
    R(4) = gm_u32(R(4) - 29384);
    BL(0x80842DB8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(28) + 1076;
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 28, R(30));
    R(6) = R(28) + 980;
    R(7) = 0;
    BL(0x80842DD8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(28) + 1008;
    R(4) = R(29) + 80;
    BL(0x80842DE4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1132;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 980;
    R(7) = 0;
    R(8) = 1;
    BL(0x80842E0Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 36, R(31));
    R(3) = R(28) + 1132;
    R(4) = R(28) + 1012;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 1;
    BL(0x80842E28u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1012);
    R(3) = R(28) + 1012;
    R(4) = R(28) + 1132;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80842E40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1008;
    R(4) = R(29) + 96;
    BL(0x80842E4Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1176;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(30));
    R(6) = R(28) + 980;
    R(7) = 0;
    R(8) = 1;
    BL(0x80842E70u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(3) = R(28) + 980;
    BL(0x80842E78u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80842EA0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void lro_setAnim_2ea0(GM_CTX) {
    I2_FN(0x80842EA0u);
    gptr sp = gm_frame_sp;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = LRO_RO_8D38;
    FU(31) = FU(2);
    R(4) = gm_u32(R(6) + R(0));
    FU(30) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1008;
    BL(0x80842EE4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1076;
    R(4) = R(30) + 1012;
    R(5) = sp + 8;
    BL(0x80842EFCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(30);
    R(3) = R(30) + 1012;
    R(4) = R(30) + 1076;
    BL(0x80842F0Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(31);
    R(3) = R(30) + 1076;
    BL(0x80842F18u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80842F40: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void lro_calcModel_2f40(GM_CTX) {
    I2_FN(0x80842F40u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 12;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 12, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 14, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 20;
    st16(base, sp + 16, R(0));
    BL(0x80842F94u, hle_fn_80064AF0);
    LFS(1, sp + 20);
    R(3) = R(31) + 124;
    LFS(2, sp + 24);
    LFS(3, sp + 28);
    BL(0x80842FA8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 16);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80842FBCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1012;
    R(4) = R(31) + 124;
    BL(0x80842FC8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1012;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80842FD4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1012;
    R(4) = 0;
    BL(0x80842FE0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80843000: not read further (by use): calls fn_80088DD0 */
static void lro_43000(GM_CTX) {
    I2_FN(0x80843000u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3) + 1220);
    R(4) = LRO_RO_8D48;
    NV_R(24, R(3) + 1924);
    LFS(31, R(4) + 8);
    NV_R(26, 128);
    LFS(30, R(4) + 12);
    NV_R(27, 768);
    LFS(29, R(4) + 16);
    NV_R(28, 64);
    LFS(28, R(4) + 20);
    NV_R(29, 32);
    LFS(27, R(4) + 24);
    NV_R(30, 2);
    LFS(26, R(4) + 28);
    NV_R(31, 8);
    for (;;) {
        STFS(R(25) + 60, 31);
        R(3) = R(25);
        STFS(R(25) + 64, 30);
        STFS(R(25) + 68, 29);
        STFS(R(25) + 72, 28);
        STFS(R(25) + 76, 27);
        STFS(R(25) + 80, 26);
        st16(base, (R(25) + 84), R(26));
        st16(base, (R(25) + 86), R(27));
        st16(base, (R(25) + 38), R(28));
        st16(base, (R(25) + 28), R(29));
        st16(base, (R(25) + 30), R(30));
        st16(base, (R(25) + 34), R(31));
        st16(base, (R(25) + 36), R(26));
        BL(0x808430C0u, fn_80088DD0);
        NV_R(25, R(25) + 88);
        if (CMPU(R(25), R(24)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80843120: not read further (by use): calls fn_80088E80 */
static void lro_43120(GM_CTX) {
    I2_FN(0x80843120u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3) + 1220);
    R(4) = LRO_RO_8D48;
    NV_R(24, R(3) + 1924);
    LFS(31, R(4) + 8);
    NV_R(26, 128);
    LFS(30, R(4) + 12);
    NV_R(27, 768);
    LFS(29, R(4) + 16);
    NV_R(28, 64);
    LFS(28, R(4) + 20);
    NV_R(29, 32);
    LFS(27, R(4) + 24);
    NV_R(30, 2);
    LFS(26, R(4) + 28);
    NV_R(31, 8);
    for (;;) {
        STFS(R(25) + 60, 31);
        R(3) = R(25);
        STFS(R(25) + 64, 30);
        STFS(R(25) + 68, 29);
        STFS(R(25) + 72, 28);
        STFS(R(25) + 76, 27);
        STFS(R(25) + 80, 26);
        st16(base, (R(25) + 84), R(26));
        st16(base, (R(25) + 86), R(27));
        st16(base, (R(25) + 38), R(28));
        st16(base, (R(25) + 28), R(29));
        st16(base, (R(25) + 30), R(30));
        st16(base, (R(25) + 34), R(31));
        st16(base, (R(25) + 36), R(26));
        BL(0x808431E0u, fn_80088E80);
        NV_R(25, R(25) + 88);
        if (CMPU(R(25), R(24)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80843240: not read further (by use): calls lro_42a80 */
static void lro_43240(GM_CTX) {
    I2_FN(0x80843240u);
    NV_R(31, R(3) + 1924);
    NV_R(30, R(3) + 1972);
    for (;;) {
        R(3) = R(31);
        BL(0x80843264u, hle_fn_2_D52D0);
        NV_R(31, R(31) + 3);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80843290: not read further (by use): calls lro_42ae0 */
static void lro_43290(GM_CTX) {
    I2_FN(0x80843290u);
    NV_R(31, R(3) + 1924);
    NV_R(30, R(3) + 1972);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(31);
        R(4) = R(29) + 1220;
        BL(0x808432C0u, hle_fn_2_D5330);
        NV_R(31, R(31) + 3);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808432F0: probably a sound at a position (startSound / holdSound); calls lro_42ab0, lro_42a90, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void lro_playSound_32f0(GM_CTX) {
    I2_FN(0x808432F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1924);
    NV_R(30, R(3) + 1972);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x80843324u, hle_fn_2_D5300);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            R(4) = R(29);
            BL(0x80843338u, hle_fn_2_D52E0);
        } else {
            NV_R(31, R(31) + 3);
            if (CMPU(R(31), R(30)) < 0) { GM_LOOP(); continue; }
        }
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(28) + AC_POS_X;
        BL(0x8084335Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 682;
        R(6) = 0;
        BL(0x80843370u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        return;
    }
}

/* 0x80843390: not read further (by use): calls lro_42bd0 */
static void lro_43390(GM_CTX) {
    I2_FN(0x80843390u);
    NV_R(31, R(3) + 1972);
    NV_R(30, R(3) + 2996);
    for (;;) {
        R(3) = R(31);
        BL(0x808433B4u, hle_fn_2_D5420);
        NV_R(31, R(31) + 8);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808433E0: not read further (by use): calls lro_42be0 */
static void lro_433e0(GM_CTX) {
    I2_FN(0x808433E0u);
    NV_R(31, R(3) + 1972);
    NV_R(30, R(3) + 2996);
    for (;;) {
        R(3) = R(31);
        BL(0x80843404u, hle_fn_2_D5430);
        NV_R(31, R(31) + 8);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80843430: not read further (by use): calls lro_42c10 */
static void lro_43430(GM_CTX) {
    I2_FN(0x80843430u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(29, R(4));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(3) + 1972);
        NV_R(30, R(3) + 2996);
        for (;;) {
            R(3) = R(31);
            BL(0x80843464u, hle_fn_2_D5460);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(31) + 0);
                if (CMPS(R(29), R(0)) == 0) {
                    R(0) = 30;
                    gm_set_u8(R(31) + 4, (uint8_t)R(0));
                    R(3) = 1;
                    return;
                }
            }
            NV_R(31, R(31) + 8);
            if (CMPU(R(31), R(30)) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = 0;
}

/* 0x808434C0: not read further (by use): calls lro_42c10, lro_42c00 */
static void lro_434c0(GM_CTX) {
    I2_FN(0x808434C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(29, R(4));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(3) + 1972);
        NV_R(30, R(3) + 2996);
        for (;;) {
            R(3) = R(31);
            BL(0x808434F4u, hle_fn_2_D5460);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                R(4) = R(29);
                BL(0x80843508u, hle_fn_2_D5450);
                R(3) = 1;
                return;
            }
            NV_R(31, R(31) + 8);
            if (CMPU(R(31), R(30)) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = 0;
}

/* 0x80843540: not read further (by use): calls lro_42c10 */
static void lro_43540(GM_CTX) {
    I2_FN(0x80843540u);
    NV_R(31, 0);
    NV_R(30, R(3) + 1972);
    NV_R(29, R(3) + 2996);
    for (;;) {
        R(3) = R(30);
        BL(0x8084356Cu, hle_fn_2_D5460);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, R(31) + 1);
        }
        NV_R(30, R(30) + 8);
        if (CMPU(R(30), R(29)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
}

/* 0x808435B0: not read further (by use): calls init__21RideableActorColliderFP13dStageActor_cffff */
static void lro_435b0(GM_CTX) {
    I2_FN(0x808435B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(24, R(3));
    NV_R(26, R(3) + 2996);
    NV_R(25, R(3) + 3824);
    NV_R(30, 10);
    NV_R(31, 4);
    NV_R(27, 0x80430000u);
    NV_R(28, 3);
    NV_R(29, 0x80940000u);
    for (;;) {
        LFS(1, R(29) - 29416);
        R(3) = R(26);
        R(0) = gm_u8(R(27) - 25304);
        R(4) = R(24);
        gm_set_u8(R(26) + 74, (uint8_t)R(0));
        FU(2) = FU(1);
        FU(3) = FU(1);
        FU(4) = FU(1);
        gm_set_u8(R(26) + 69, (uint8_t)R(28));
        BL(0x8084360Cu, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
        gm_set_u8(R(26) + 71, (uint8_t)R(30));
        gm_set_u32(R(26) + 60, R(31));
        NV_R(26, R(26) + 92);
        if (CMPU(R(26), R(25)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80843640: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, setPosition__21RideableActorColliderFP7Point2dP7Point2d; fields + 172, + 176, + 180 */
static void lro_43640(GM_CTX) {
    I2_FN(0x80843640u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 240;
    LFS(0, R(3) + AC_POS_Y);
    NV_R(31, LRO_RO_8D10);
    LFS(3, R(3) + AC_POS_Z);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    LFS(1, R(31) + 108);
    LFS(0, R(3) + AC_POS_X);
    FU(3) = FU(3) ^ 0x8000000000000000ull;
    NV_R(27, R(3));
    NV_R(30, R(31) + 32);
    FS(1, F(1) + F(2));
    STFS(sp + 80, 3);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(5) = sp + 160;
    STFS(sp + 76, 1);
    R(4) = 1;
    STFS(sp + 72, 0);
    R(3) = R(3) + 1012;
    BL(0x808436B8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 160;
    R(4) = sp + 96;
    BL(0x808436C4u, hle_fn_8016F130);
    LFS(1, sp + 96);
    R(3) = R(27) + 2996;
    LFS(0, sp + 72);
    R(4) = sp + 48;
    LFS(2, sp + 100);
    R(5) = sp + 40;
    FS(4, F(1) + F(0));
    LFS(1, sp + 76);
    LFS(0, R(31) + 112);
    FS(3, F(2) + F(1));
    LFS(2, sp + 104);
    FS(0, F(4) - F(0));
    LFS(1, sp + 80);
    STFS(sp + 96, 4);
    FS(1, F(2) + F(1));
    STFS(sp + 100, 3);
    STFS(sp + 104, 1);
    STFS(sp + 56, 4);
    STFS(sp + 60, 3);
    STFS(sp + 68, 3);
    STFS(sp + 64, 0);
    STFS(sp + 48, 0);
    STFS(sp + 52, 3);
    STFS(sp + 40, 4);
    STFS(sp + 44, 3);
    BL(0x8084372Cu, setPosition__21RideableActorColliderFP7Point2dP7Point2d_800DB590);
    LFS(1, sp + 56);
    NV_R(28, R(30) + 8);
    LFS(0, sp + 60);
    NV_R(29, R(27) + 3088);
    STFS(sp + 64, 1);
    NV_R(30, R(30) + 1);
    LFS(29, sp + 72);
    STFS(sp + 68, 0);
    LFS(30, sp + 76);
    LFS(31, sp + 80);
    for (;;) {
        R(4) = gm_u8(R(30) + 0);
        R(3) = R(27) + 1012;
        R(5) = sp + 112;
        BL(0x80843764u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = sp + 112;
        R(4) = sp + 84;
        BL(0x80843770u, hle_fn_8016F130);
        LFS(0, sp + 84);
        R(3) = R(29);
        LFS(1, sp + 88);
        R(4) = sp + 32;
        FS(2, F(0) + F(29));
        LFS(0, sp + 92);
        FS(1, F(1) + F(30));
        LFS(3, sp + 68);
        FS(0, F(0) + F(31));
        LFS(4, sp + 64);
        STFS(sp + 84, 2);
        R(5) = sp + 24;
        STFS(sp + 88, 1);
        STFS(sp + 92, 0);
        STFS(sp + 56, 2);
        STFS(sp + 60, 1);
        STFS(sp + 32, 4);
        STFS(sp + 36, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        BL(0x808437C4u, setPosition__21RideableActorColliderFP7Point2dP7Point2d_800DB590);
        NV_R(30, R(30) + 1);
        LFS(3, sp + 56);
        LFS(2, sp + 60);
        cr_cmp_u(ctx, 0, R(30), R(28));
        STFS(sp + 64, 3);
        NV_R(29, R(29) + 92);
        STFS(sp + 68, 2);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, sp + 56);
    R(3) = R(29);
    LFS(0, R(31) + 112);
    R(4) = sp + 16;
    STFS(sp + 16, 3);
    R(5) = sp + 8;
    FS(0, F(1) + F(0));
    STFS(sp + 20, 2);
    STFS(sp + 56, 0);
    STFS(sp + 8, 0);
    STFS(sp + 12, 2);
    BL(0x80843814u, setPosition__21RideableActorColliderFP7Point2dP7Point2d_800DB590);
    R(11) = sp + 240;
}

/* 0x80843850: not read further (by use): calls addToList__13BasicColliderFv */
static void lro_43850(GM_CTX) {
    I2_FN(0x80843850u);
    NV_R(31, R(3) + 2996);
    NV_R(30, R(3) + 3824);
    for (;;) {
        R(3) = R(31);
        BL(0x80843874u, addToList__13BasicColliderFv_800DAE80);
        NV_R(31, R(31) + 92);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808438A0: not read further (by use): no calls */
static void lro_438a0(GM_CTX) {
    I2_FN(0x808438A0u);
    NV_R(31, R(3) + 2996);
    NV_R(30, R(3) + 3824);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x808438D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 92);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80843900: not read further (by use): calls fn_800DAED0 */
static void lro_43900(GM_CTX) {
    I2_FN(0x80843900u);
    NV_R(31, R(3) + 2996);
    NV_R(30, R(3) + 3824);
    for (;;) {
        R(3) = R(31);
        BL(0x80843924u, fn_800DAED0);
        NV_R(31, R(31) + 92);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80843950: not read further (by use): calls fn_80160AD0, testFlag__10daPlBase_cFi, lro_playSound_32f0; fields + 172 */
static void lro_43950(GM_CTX) {
    I2_FN(0x80843950u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(27, R(3));
    R(4) = R(3) + 3846;
    R(5) = R(3) + 3850;
    for (;;) {
        R(3) = gm_u8(R(4) + 0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u8(R(4) + 0, (uint8_t)R(0));
        }
        R(4) = R(4) + 1;
        if (CMPU(R(4), R(5)) >= 0) break;
        GM_LOOP();
    }
    R(3) = sp + 8;
    R(4) = 0;
    R(5) = 8;
    BL(0x808439A8u, fn_80160AD0);
    R(3) = 0x80940000u;
    NV_R(31, R(27) + 2996);
    LFS(31, F_48);
    NV_R(30, R(27) + 3824);
    NV_R(24, sp + 8);
    NV_R(23, 0x80940000u);
    NV_R(26, 4);
    for (;;) {
        NV_R(29, gm_u32(R(31) + 16));
        for (;;) {
            if (CMPS(R(29), 0) == 0) break;
            GM_LOOP();
            NV_R(25, gm_u32(R(29) + 4));
            NV_R(28, 0);
            R(0) = gm_u8(R(25) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            int skip_27 = 0;
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(25) + 96);
                R(3) = R(25);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x808439F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(0) = (int8_t)R(0);
                if (CMPU(R(0), 0x4u) >= 0) {
                    skip_27 = 1;
                }
                if (!skip_27) {
                    NV_R(28, R(25));
                    skip_27 = 1;
                }
            }
            if (!skip_27) {
                if (CMPU(R(0), 0x2u) == 0) {
                    R(12) = gm_u32(R(25) + 96);
                    R(3) = R(25);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80843A28u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    if (CMPU(R(0), 0x4u) < 0) {
                        NV_R(28, R(25));
                    }
                }
            }
            if (CMPS(R(28), 0) != 0) {
                LFS(1, R(28) + 172);
                NV_R(22, 0);
                LFS(0, R(27) + AC_POS_X);
                LFS(2, R(23) - 29308);
                FS(0, F(1) - F(0));
                for (;;) {
                    FS(2, F(2) + F(31));
                    cr_fcmp(ctx, 0, F(0), F(2));
                    R(0) = ctx->cr;
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u8(R(24) + R(22));
                        R(0) = R(3) + 1;
                        gm_set_u8(R(24) + R(22), (uint8_t)R(0));
                    } else {
                        NV_R(22, R(22) + 1);
                        if (CMPU(R(22), 0x7u) < 0) { GM_LOOP(); continue; }
                    }
                    break;
                }
                if (CMPU(R(22), 0x7u) == 0) {
                    R(3) = gm_u8(R(24) + R(22));
                    R(0) = R(3) + 1;
                    gm_set_u8(R(24) + R(22), (uint8_t)R(0));
                }
                R(0) = gm_u8(R(28) + 908);
                if (CMPU(R(0), 0x1u) == 0) {
                    R(12) = gm_u32(R(28) + 96);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80843ABCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    if (CMPU(R(0), 0x4u) < 0) {
                        NV_R(25, R(27) + R(0));
                        R(0) = gm_u8(R(25) + 3846);
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = R(28);
                            R(4) = 28;
                            BL(0x80843AE8u, hle_testFlag__10daPlBase_cFi);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = R(27);
                                R(4) = R(22);
                                BL(0x80843AFCu, hle_fn_2_D5B40);
                                gm_set_u8(R(25) + 3846, (uint8_t)R(26));
                            }
                        }
                    }
                }
            }
            NV_R(29, gm_u32(R(29) + 12));
        }
        NV_R(31, R(31) + 92);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(27) + 1220;
    R(4) = sp + 8;
    R(5) = sp + 16;
    for (;;) {
        R(0) = gm_u8(R(4) + 0);
        R(4) = R(4) + 1;
        cr_cmp_u(ctx, 0, R(4), R(5));
        gm_set_u8(R(3) + 58, (uint8_t)R(0));
        R(3) = R(3) + 88;
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x80843B60: not read further (by use): no calls; fields + 172 */
static void lro_43b60(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, R(3) + AC_POS_X);
    LFS(2, F_M16384);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 0)) {
        R(3) = 1;
        return;
    }
    R(4) = 0x80940000u;
    LFS(1, F_16384);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 1)) {
        R(3) = 1;
        return;
    }
    LFS(0, R(3) + 176);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 0)) {
        R(3) = 1;
        return;
    }
    cr_fcmp(ctx, 0, F(0), F(1));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x80843BC0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 3832, + 3840 */
static void lro_43bc0(GM_CTX) {
    I2_FN(0x80843BC0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(5) = (int16_t)ld16(base, (R(3) + 3840));
    R(5) = R(5) - 256;
    st16(base, (R(3) + 3840), R(5));
    st16(base, sp + 8, R(5));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80843BFCu, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = 0x80940000u;
    LFS(0, R(31) + 3832);
    LFS(2, F_2);
    FS(1, F(1) * F(2));
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80843C30: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 260, + 3842 */
static void lro_43c30(GM_CTX) {
    I2_FN(0x80843C30u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(5) = (int16_t)ld16(base, (R(3) + 3842));
    R(5) = R(5) + 512;
    st16(base, (R(3) + 3842), R(5));
    st16(base, sp + 8, R(5));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80843C6Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = LRO_RO_8D48;
    LFS(0, R(3) + 4);
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x80843CA0: not read further (by use): no calls; fields + 1176, + 3844, + 3845 */
static void lro_43ca0(GM_CTX) {
    I2_FN(0x80843CA0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 3844);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 1012; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80843CD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(31) + 3845);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 1176);
        R(3) = R(31) + 1176;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80843CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80843D10: probably an animation bound (bind / bindAnim); calls lro_setAnim_2ea0, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, fn_80199390, setFrameForEntry__Q23m3d11anmTexPat_cFfi, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 0, + 1012, + 3851 (by use) */
static void lro_setAnim_3d10(GM_CTX) {
    I2_FN(0x80843D10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(12) = 0x809A0000u;
    NV_R(30, R(3));
    R(0) = gm_u8(LRO_BSS_B77C);
    NV_R(31, R(4));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(10) = 0x809A0000u;
        R(11) = 694;
        R(8) = R(10) - 18584;
        R(9) = 695;
        R(7) = 696;
        R(6) = 697;
        R(5) = 698;
        R(0) = 1;
        gm_set_u32(LRO_BSS_B768, R(11));
        gm_set_u32(R(8) + 4, R(9));
        gm_set_u32(R(8) + 8, R(7));
        gm_set_u32(R(8) + 12, R(6));
        gm_set_u32(R(8) + 16, R(5));
        gm_set_u8(R(12) - 18564, (uint8_t)R(0));
    }
    NV_R(27, gm_u8(R(3) + 3851));
    if (CMPU(R(4), R(27)) != 0) {
        if (CMPU(R(4), 0x5u) >= 0) {
            R(3) = 0x80940000u;
            R(4) = 0x80940000u;
            LFS(1, F_0_8D44);
            R(3) = R(30);
            LFS(2, F_1_8D40);
            R(4) = 1;
            R(5) = 1;
            BL(0x80843DA8u, hle_fn_2_D56F0);
        } else {
            R(3) = 0x80940000u;
            R(4) = 0x80940000u;
            LFS(1, F_0_8D44);
            R(3) = R(30);
            LFS(2, F_1_8D40);
            R(4) = 0;
            R(5) = 1;
            BL(0x80843DCCu, hle_fn_2_D56F0);
        }
        cr_cmp_u(ctx, 0, R(31), 0x5u);
        R(0) = 1;
        gm_set_u8(R(30) + 3844, (uint8_t)R(0));
        if (CR_BIT(ctx, 0)) {
            R(4) = 0x80430000u;
            R(3) = sp + 24;
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(30) + AC_POS_X;
            BL(0x80843DF0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
            R(4) = LRO_BSS_B768;
            R(3) = R(29);
            R(4) = gm_u32(R(4) + R(0));
            R(5) = sp + 24;
            R(6) = 0;
            BL(0x80843E10u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
    }
    if (CMPU(R(31), 0x5u) >= 0) {
        R(3) = 0x80430000u;
        NV_R(29, gm_u32(R(30) + 0));
        NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 16;
        R(4) = R(30) + AC_POS_X;
        BL(0x80843E30u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(28);
        R(5) = R(29);
        R(6) = sp + 16;
        R(4) = 699;
        R(7) = 0;
        BL(0x80843E48u, fn_80199390);
    }
    cr_cmp_u(ctx, 0, R(31), 0x5u);
    R(3) = R(31);
    if (CR_BIT(ctx, 1)) {
        R(3) = 5;
    }
    R(0) = 0x43300000u;
    gm_set_u32(sp + 36, R(3));
    R(5) = 0x80940000u;
    R(3) = R(30) + 1132;
    gm_set_u32(sp + 32, R(0));
    R(4) = 0;
    { uint32_t ea_ = (R(5) - 29288); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80843E80u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    if (CMPU(R(31), 0x5u) >= 0) {
        if (CMPU(R(27), 0x5u) >= 0) {
            R(11) = sp + 64;
            return;
        }
        R(3) = R(30) + 1008;
        R(4) = LRO_DATA_8770;
        BL(0x80843EA0u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1176;
        R(4) = R(30) + 1012;
        R(5) = sp + 8;
        R(6) = 0;
        R(7) = 0;
        BL(0x80843EBCu, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
        R(12) = gm_u32(R(30) + 1012);
        R(3) = R(30) + 1012;
        R(4) = R(30) + 1176;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80843ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 1;
        gm_set_u8(R(30) + 3845, (uint8_t)R(0));
        R(11) = sp + 64;
        return;
    }
    if (CMPU(R(27), 0x5u) >= 0) {
        R(3) = R(30) + 1176;
        R(4) = 0;
        BL(0x80843EF4u, fn_80166110);
        R(0) = 0;
        gm_set_u8(R(30) + 3845, (uint8_t)R(0));
    }
    R(11) = sp + 64;
}

/* 0x80843F20: not read further (by use): no calls */
static void lro_43f20(GM_CTX) {
    R(4) = R(3) + 2996;
    R(3) = R(3) + 3824;
    for (;;) {
        R(5) = gm_u32(R(4) + 16);
        for (;;) {
            if (CMPS(R(5), 0) == 0) break;
            GM_LOOP();
            R(0) = gm_u32(R(5) + 4);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 1;
                return;
            }
            R(5) = gm_u32(R(5) + 12);
        }
        R(4) = R(4) + 92;
        if (CMPU(R(4), R(3)) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80843F70: not read further (by use): no calls */
static void lro_43f70(GM_CTX) {
    if (CMPU(R(5), 0x80u) >= 0) {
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

/* 0x80843FE0: not read further (by use): calls lro_43f70, fn_8011F3F0, lro_43430, lro_434c0, lro_43fe0, fn_80057CC0 .. */
static void lro_43fe0(GM_CTX) {
    I2_FN(0x80843FE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 48;
        R(3) = R(31);
        return;
    }
    R(0) = ld16(base, (R(4) + 8));
    NV_R(25, 0);
    cr_cmp_u(ctx, 0, R(0), 0x19Bu);
    int skip_28 = 0;
    if (CR_BIT(ctx, 2)) {
        NV_R(26, gm_u32(R(4) + 0));
        R(4) = R(30);
        R(5) = R(31);
        R(3) = R(26);
        BL(0x80844034u, hle_fn_2_D67C0);
        if (CMPS(R(3), 0) != 0) {
            skip_28 = 1;
        }
        if (!skip_28) {
            R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
            R(3) = R(28);
            gm_set_u32(R(30) + R(0), R(26));
            NV_R(25, R(28) + 1120);
            NV_R(31, R(31) + 1);
            BL(0x80844054u, fn_8011F3F0);
            NV_R(26, R(3));
            R(3) = R(27);
            R(4) = R(26);
            BL(0x80844064u, hle_fn_2_D5C80);
            if (CMPS(R(3), 0) != 0) {
                skip_28 = 1;
            }
            if (!skip_28) {
                R(3) = R(27);
                R(4) = R(26);
                BL(0x80844078u, hle_fn_2_D5D10);
                skip_28 = 1;
            }
        }
    }
    if (!skip_28) {
        if (CMPU(R(0), 0x1A1u) == 0) {
            NV_R(26, gm_u32(R(4) + 0));
            R(4) = R(30);
            R(5) = R(31);
            R(3) = R(26);
            BL(0x80844098u, hle_fn_2_D67C0);
            if (CMPS(R(3), 0) == 0) {
                R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
                R(3) = R(27);
                gm_set_u32(R(30) + R(0), R(26));
                R(4) = R(26);
                NV_R(25, R(28) + 1228);
                NV_R(31, R(31) + 1);
                BL(0x808440BCu, hle_fn_2_D5C80);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(27);
                    R(4) = R(26);
                    BL(0x808440D0u, hle_fn_2_D5D10);
                }
            }
        }
    }
    if (CMPS(R(25), 0) != 0) {
        NV_R(25, gm_u32(R(25) + 12));
        for (;;) {
            if (CMPS(R(25), 0) == 0) break;
            GM_LOOP();
            R(4) = gm_u32(R(25) + 4);
            R(3) = R(27);
            R(5) = R(29);
            R(6) = R(30);
            R(7) = R(31);
            BL(0x808440F8u, hle_fn_2_D6830);
            NV_R(31, R(3));
            NV_R(25, gm_u32(R(25) + 108));
        }
        R(11) = sp + 48;
        R(3) = R(31);
        return;
    }
    R(0) = gm_u8(R(28) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084412Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (int8_t)R(0);
        if (CMPU(R(0), 0x4u) >= 0) {
            R(11) = sp + 48;
            R(3) = R(31);
            return;
        }
        NV_R(26, gm_u32(R(28) + 0));
        R(4) = R(30);
        R(5) = R(31);
        R(3) = R(26);
        BL(0x80844150u, hle_fn_2_D67C0);
        if (CMPS(R(3), 0) != 0) {
            R(11) = sp + 48;
            R(3) = R(31);
            return;
        }
        R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        R(3) = R(28);
        gm_set_u32(R(30) + R(0), R(26));
        NV_R(31, R(31) + 1);
        BL(0x8084416Cu, hle_fn_80057CC0);
        R(0) = gm_u32(R(29) + 0);
        R(0) = R(0) + R(3);
        gm_set_u32(R(29) + 0, R(0));
        if (CMPU(R(0), 0x80u) > 0) {
            R(0) = 128;
            gm_set_u32(R(29) + 0, R(0));
        }
        R(3) = gm_u32(R(28) + 10872);
        BL(0x80844190u, hle_search__7fBase_cFUi);
        R(4) = R(3);
        R(3) = R(27);
        R(5) = R(29);
        R(6) = R(30);
        R(7) = R(31);
        BL(0x808441A8u, hle_fn_2_D6830);
        NV_R(31, R(3));
        R(11) = sp + 48;
        R(3) = R(31);
        return;
    }
    if (CMPU(R(0), 0x3u) == 0) {
        NV_R(26, gm_u32(R(28) + 0));
        R(3) = R(27);
        R(4) = R(26);
        BL(0x808441C8u, hle_fn_2_D5C80);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(27);
            R(4) = R(26);
            BL(0x808441DCu, hle_fn_2_D5D10);
        }
    }
    R(11) = sp + 48;
    R(3) = R(31);
}

/* 0x80844200: not read further (by use): calls lro_43fe0, lro_43540 */
static void lro_44200(GM_CTX) {
    I2_FN(0x80844200u);
    gptr sp = gm_frame_sp;
    R(7) = 0;
    R(0) = 0;
    NV_R(31, R(3) + 2996);
    NV_R(30, R(3) + 3824);
    NV_R(28, R(3));
    gm_set_u32(sp + 8, R(0));
    for (;;) {
        NV_R(29, gm_u32(R(31) + 16));
        for (;;) {
            if (CMPS(R(29), 0) == 0) break;
            GM_LOOP();
            R(4) = gm_u32(R(29) + 4);
            R(3) = R(28);
            R(5) = sp + 8;
            R(6) = sp + 16;
            BL(0x80844250u, hle_fn_2_D6830);
            R(7) = R(3);
            NV_R(29, gm_u32(R(29) + 12));
        }
        NV_R(31, R(31) + 92);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(28);
    BL(0x80844274u, hle_fn_2_D5D90);
    R(0) = gm_u32(sp + 8);
    NV_R(31, gm_u32(sp + 540));
    NV_R(30, gm_u32(sp + 536));
    R(3) = R(0) + R(3);
}

/* 0x808442A0: daLiftRideOff_c::create (vtable 0x80968778 + 0x8) */
static void lro_create(GM_CTX) {
    I2_FN(0x808442A0u);
    gptr sp = gm_frame_sp;
    R(7) = LRO_RO_8D10;
    LFS(3, R(7) + 8);
    NV_R(31, LRO_BSS_B668);
    LFS(2, R(7) + 144);
    R(0) = R(31) + 0;
    LFS(1, R(7) + 148);
    NV_R(29, R(3));
    LFS(0, R(7) + 152);
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    STFS(R(3) + AC_SPEED_X, 3);
    R(5) = rotl32(R(30), 24) & 0x30u;
    R(6) = rotl32(R(30), 28) & 0xFu;
    R(4) = rotl32(R(30), 19) & 0x8u;
    STFS(R(3) + AC_SPEED_Y, 3);
    R(0) = R(0) + R(5);
    R(0) = R(4) + R(0);
    STFS(R(3) + AC_SPEED_Z, 3);
    gm_set_u8(R(3) + 3850, (uint8_t)R(6));
    gm_set_u32(R(3) + 3836, R(0));
    STFS(R(3) + 800, 3);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 0);
    BL(0x80844320u, hle_fn_2_D5560);
    LFS(0, R(29) + AC_POS_Y);
    R(3) = 0x10000u;
    STFS(R(29) + 3832, 0);
    BL(0x80844330u, rndInt__8dGameComFUl_800B2EE0);
    st16(base, (R(29) + 3840), R(3));
    R(3) = 0x10000u;
    BL(0x8084433Cu, rndInt__8dGameComFUl_800B2EE0);
    st16(base, (R(29) + 3842), R(3));
    R(3) = R(29);
    BL(0x80844348u, hle_fn_2_D5850);
    R(3) = R(29);
    BL(0x80844350u, hle_fn_2_D5A90);
    R(3) = R(29);
    BL(0x80844358u, hle_fn_2_D5BE0);
    R(3) = R(29) + 1012;
    R(4) = R(29) + 3824;
    BL(0x80844364u, hle_fn_8016A000);
    R(0) = R(30) & 0x100u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(4) = R(31) + 80;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80844384u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(4) = R(31) + 144;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808443A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    BL(0x808443A8u, hle_fn_2_D5790);
    R(3) = R(29);
    BL(0x808443B0u, hle_fn_2_D5E00);
    R(3) = R(29);
    BL(0x808443B8u, hle_fn_2_D5E90);
    R(3) = R(29);
    BL(0x808443C0u, hle_fn_2_D60A0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808443E0: daLiftRideOff_c::execute (vtable 0x80968778 + 0x20) */
static void lro_execute(GM_CTX) {
    I2_FN(0x808443E0u);
    NV_R(31, R(3));
    BL(0x808443F8u, hle_fn_2_D64F0);
    R(3) = R(31);
    BL(0x80844400u, hle_fn_2_D61A0);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80844414u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8084441Cu, hle_fn_2_D63B0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x80844430u, hle_Delete__13dStageActor_cFUc);
        R(3) = 1;
    } else {
        R(3) = R(31);
        BL(0x80844440u, hle_fn_2_D6410);
        R(3) = R(31);
        BL(0x80844448u, hle_fn_2_D6480);
        R(3) = R(31);
        BL(0x80844450u, hle_fn_2_D5AE0);
        R(3) = R(31);
        BL(0x80844458u, hle_fn_2_D5970);
        R(3) = R(31);
        BL(0x80844460u, hle_fn_2_D5790);
        R(3) = R(31);
        BL(0x80844468u, hle_fn_2_D5E90);
        R(3) = R(31);
        BL(0x80844470u, hle_fn_2_D60F0);
        R(3) = R(31);
        BL(0x80844478u, hle_fn_2_D5C30);
        R(3) = 1;
    }
}

/* 0x80844490: daLiftRideOff_c::draw (vtable 0x80968778 + 0x2C) */
static void lro_draw(GM_CTX) {
    I2_FN(0x80844490u);
    { uint32_t ea_ = R(3) + 1012; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808444ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808444C0: daLiftRideOff_c::doDelete (vtable 0x80968778 + 0x14) */
static void lro_doDelete(GM_CTX) {
    I2_FN(0x808444C0u);
    BL(0x808444D0u, hle_fn_2_D6150);
    R(3) = 1;
}

/* 0x808444F0: daLiftRideOff_c::initializeState_Wait (its StateID's, sinit) */
static void lro_initializeState_Wait(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_8D18);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80844510: daLiftRideOff_c::finalizeState_Wait (its StateID's, sinit) */
static void lro_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80844520: daLiftRideOff_c::executeState_Wait (its StateID's, sinit) */
static void lro_executeState_Wait(GM_CTX) {
    I2_FN(0x80844520u);
    NV_R(31, R(3));
    BL(0x80844538u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80844540u, hle_fn_2_D6770);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LRO_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80844564u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80844580: daLiftRideOff_c::initializeState_Move (its StateID's, sinit) */
static void lro_initializeState_Move(GM_CTX) {
    R(4) = gm_u32(R(3) + 3836);
    LFS(0, R(4) + 0);
    STFS(R(3) + AC_SPEED_X, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x808445A0: daLiftRideOff_c::finalizeState_Move (its StateID's, sinit) */
static void lro_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808445B0: daLiftRideOff_c::executeState_Move (its StateID's, sinit) */
static void lro_executeState_Move(GM_CTX) {
    I2_FN(0x808445B0u);
    NV_R(29, R(3));
    BL(0x808445D0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(29);
    BL(0x808445D8u, hle_fn_2_D6A50);
    NV_R(31, R(3));
    NV_R(30, gm_u8(R(29) + 3850));
    R(3) = R(29);
    R(4) = R(31);
    BL(0x808445ECu, hle_fn_2_D6560);
    if (CMPU(R(31), R(30)) > 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LRO_SID_STOP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80844610u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    gm_set_u8(R(29) + 3851, (uint8_t)R(31));
}

/* 0x80844630: daLiftRideOff_c::initializeState_Stop (its StateID's, sinit) */
static void lro_initializeState_Stop(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_8D18);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80844650: daLiftRideOff_c::finalizeState_Stop (its StateID's, sinit) */
static void lro_finalizeState_Stop(GM_CTX) {
    return;
}

/* 0x80844660: daLiftRideOff_c::executeState_Stop (its StateID's, sinit) */
static void lro_executeState_Stop(GM_CTX) {
    I2_FN(0x80844660u);
    NV_R(29, R(3));
    BL(0x80844680u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(29);
    BL(0x80844688u, hle_fn_2_D6A50);
    NV_R(31, R(3));
    NV_R(30, gm_u8(R(29) + 3850));
    R(3) = R(29);
    R(4) = R(31);
    BL(0x8084469Cu, hle_fn_2_D6560);
    if (CMPU(R(31), R(30)) <= 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LRO_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x808446C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    gm_set_u8(R(29) + 3851, (uint8_t)R(31));
}

/* 0x808446E0: daLiftRideOff_c::dtor (vtable 0x80968778 + 0x48) */
static void lro_dtor(GM_CTX) {
    I2_FN(0x808446E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 92;
        R(4) = D_80801F80;
        R(6) = 9;
        R(3) = R(3) + 2996;
        BL(0x8084471Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1176;
        R(4) = -1;
        BL(0x80844728u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(30) + 1132;
        R(4) = -1;
        BL(0x80844734u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x434u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80844744u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1012;
        R(4) = -1;
        BL(0x80844750u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 980;
        R(4) = -1;
        BL(0x8084475Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80844768u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80844778u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808447A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lro_sinit(GM_CTX) {
    I2_FN(0x808447A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, LRO_PROFILE);
    R(8) = LRO_RO_8D10;
    NV_R(28, LRO_BSS_B668);
    R(7) = R(29) + 400;
    R(6) = R(29) + 412;
    R(5) = R(29) + 424;
    LFS(4, R(8) + 156);
    NV_R(30, R(28) + 0);
    LFS(3, R(8) + 8);
    LFS(2, R(8) + 160);
    R(4) = R(29) + 508;
    LFS(1, R(8) + 4);
    R(3) = R(28) + 80;
    LFS(0, R(8) + 164);
    NV_R(27, gm_u32(R(29) + 400));
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 412);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 424);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(28) + 0, 4);
    STFS(R(30) + 4, 3);
    STFS(R(30) + 8, 2);
    STFS(R(30) + 12, 3);
    STFS(R(30) + 16, 1);
    STFS(R(30) + 20, 3);
    STFS(R(30) + 24, 0);
    STFS(R(30) + 28, 3);
    STFS(R(30) + 32, 3);
    STFS(R(30) + 36, 4);
    STFS(R(30) + 40, 3);
    STFS(R(30) + 44, 2);
    STFS(R(30) + 48, 3);
    STFS(R(30) + 52, 1);
    STFS(R(30) + 56, 3);
    STFS(R(30) + 60, 0);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80844884u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LRO_DATA_896C);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80840000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 19072;
    R(10) = gm_u32(sp + 92);
    R(5) = R(28) + 64;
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
    BL(0x808448ECu, __register_global_object_8076D820);
    R(3) = R(29) + 436;
    R(6) = R(29) + 448;
    R(5) = R(29) + 460;
    NV_R(27, gm_u32(R(29) + 436));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 540;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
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
    BL(0x8084494Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 19072;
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
    BL(0x808449A8u, __register_global_object_8076D820);
    R(3) = R(29) + 472;
    R(6) = R(29) + 484;
    R(5) = R(29) + 496;
    NV_R(27, gm_u32(R(29) + 472));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 572;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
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
    BL(0x80844A08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 19072;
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
    BL(0x80844A64u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80844C00: the profile's build (AC_LIFT_RIDE_VMOVE): new daLiftRideVMove_c, its constructor inlined (the vtable 0x809689BC) */
static void lrv_build(GM_CTX) {
    I2_FN(0x80844C00u);
    R(3) = 1440;
    BL(0x80844C20u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80844C30u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        NV_R(29, R(30) + 980);
        R(3) = LRV_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x80844C50u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 28, R(31));
        R(3) = R(29) + 32;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x80844C74u, __construct_array_802DC9A0);
        R(3) = R(30) + 1288;
        BL(0x80844C7Cu, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(30);
}

/* 0x80844CA0: daLiftRideVMove_c::create (vtable 0x809689BC + 0x8) */
static void lrv_create(GM_CTX) {
    I2_FN(0x80844CA0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, LRV_RO_8DD8);
    NV_R(30, R(3));
    R(4) = R(30) + AC_POS_Z;
    R(3) = R(3) + AC_SCALE_X;
    gm_set_u32(sp + 24, R(0));
    gm_set_u32(sp + 32, R(0));
    BL(0x80844CE4u, fn_800437D0);
    R(3) = gm_u32(R(30) + FB_PARAM);
    R(0) = 0;
    st16(base, (R(30) + AC_ANGLE_X), R(0));
    NV_R(29, R(3) & 0xFu);
    NV_R(29, R(29) + 1);
    if (CMPS(R(29), 2) < 0) {
        NV_R(29, 2);
    }
    R(0) = rotl32(R(29), 4) & 0xFFFFFFF0u;
    LFS(0, R(31) + 32);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    R(0) = rotl32(R(3), 12) & 0xFu;
    { uint32_t ea_ = (R(31) + 56); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(sp + 8, 0);
    R(4) = 0;
    FS(1, F(1) - F(2));
    STFS(sp + 12, 0);
    STFS(R(30) + 1420, 1);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 1;
    } else {
        if (CMPU(R(0), 0x2u) == 0) {
            R(4) = 4;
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
    BL(0x80844D8Cu, fn_800C06C0);
    R(3) = R(30) + 1388;
    BL(0x80844D94u, fn_800BFE70);
    R(0) = rotl32(R(29), 3) & 0xFFFFFFF8u;
    LFS(2, R(31) + 32);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(0));
    R(0) = R(29) ^ 0x80000000u;
    { uint32_t ea_ = (R(31) + 56); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(0));
    R(5) = 0x80430000u;
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    R(4) = R(30);
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    R(3) = R(30) + 1288;
    FS(31, F(0) - F(3));
    LFS(0, R(31) + 40);
    FS(5, F(1) - F(3));
    LFS(3, R(5) - 18520);
    LFS(1, R(31) + 36);
    R(5) = 0;
    FS(4, F(0) + F(31));
    STFS(R(30) + 208, 31);
    FS(0, F(1) * F(5));
    R(6) = 1;
    FU(1) = FU(31);
    STFS(R(30) + 212, 2);
    FU(5) = FU(4) ^ 0x8000000000000000ull;
    STFS(R(30) + AC_SCALE_X, 0);
    R(7) = 0;
    STFS(R(30) + 216, 2);
    BL(0x80844E08u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(4) = 0x80430000u;
    R(3) = R(30) + 1288;
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(30) + 1362, (uint8_t)R(0));
    BL(0x80844E1Cu, addToList__13BasicColliderFv_800DAE80);
    R(3) = gm_u32(R(30) + FB_PARAM);
    LFS(5, R(30) + AC_POS_X);
    R(0) = rotl32(R(3), 16) & 0x1u;
    CR0(ctx, R(0));
    LFS(4, R(30) + AC_POS_Y);
    LFS(3, R(30) + AC_POS_Z);
    R(4) = rotl32(R(3), 24) & 0xFu;
    LFS(2, R(31) + 32);
    LFS(1, R(31) + 44);
    LFS(0, R(31) + 48);
    STFS(R(30) + 1400, 5);
    STFS(R(30) + 1404, 4);
    STFS(R(30) + 1408, 3);
    STFS(R(30) + 800, 31);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    gm_set_u8(R(30) + 1433, (uint8_t)R(0));
    gm_set_u8(R(30) + 1432, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(4), 4) & 0xFFFFFFF0u;
        { uint32_t ea_ = (R(31) + 56); FU(1) = ld64(base, ea_); }
        R(0) = (uint32_t)-(int32_t)R(0);
        STFS(R(30) + 1416, 2);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        STFS(R(30) + 1412, 0);
    } else {
        R(0) = rotl32(R(4), 4) & 0xFFFFFFF0u;
        { uint32_t ea_ = (R(31) + 56); FU(1) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        STFS(R(30) + 1412, 2);
        FS(0, F(0) - F(1));
        STFS(R(30) + 1416, 0);
    }
    LFS(0, R(30) + 1412);
    R(4) = rotl32(R(3), 4) & 0x1u;
    CR0(ctx, R(4));
    LFS(3, R(30) + AC_POS_Y);
    R(0) = rotl32(R(3), 10) & 0x4u;
    LFS(1, R(30) + 1416);
    R(3) = R(31) + 24;
    FS(2, F(0) + F(3));
    LFS(0, R(3) + R(0));
    FS(1, F(1) + F(3));
    STFS(R(30) + 1424, 0);
    STFS(R(30) + 1412, 2);
    STFS(R(30) + 1416, 1);
    gm_set_u32(R(30) + 1428, R(4));
    int skip_29 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_29 = 1;
    }
    int skip_30 = 0;
    if (!skip_29) {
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
            R(3) = R(30) + 1388;
            BL(0x80844F20u, fn_800BFFF0);
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LRV_SID_MOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80844F3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_30 = 1;
        }
        if (!skip_30) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LRV_SID_NODISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80844F5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_30 = 1;
        }
    }
    if (!skip_30) {
        R(3) = R(30) + 1388;
        BL(0x80844F68u, fn_800BFFF0);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LRV_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80844F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(30) + 1420);
    R(3) = R(30) + 980;
    R(4) = R(30) + AC_POS_X;
    BL(0x80844F94u, fn_800C0750);
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x80844FC0: daLiftRideVMove_c::execute (vtable 0x809689BC + 0x20) */
static void lrv_execute(GM_CTX) {
    I2_FN(0x80844FC0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80844FDCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80845000u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1388;
        BL(0x80845008u, fn_800BFE90);
        R(12) = gm_u32(R(31) + 1288);
        R(3) = R(31) + 1288;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084501Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) + 1420);
        R(3) = R(31) + 980;
        R(4) = R(31) + AC_POS_X;
        BL(0x8084502Cu, fn_800C0750);
        R(3) = 1;
    }
}

/* 0x80845050: daLiftRideVMove_c::draw (vtable 0x809689BC + 0x2C) */
static void lrv_draw(GM_CTX) {
    I2_FN(0x80845050u);
    R(0) = gm_u8(R(3) + 1398);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    } else {
        R(3) = R(3) + 980;
        BL(0x80845078u, fn_800C07B0);
        R(3) = 1;
    }
}

/* 0x80845090: daLiftRideVMove_c::doDelete (vtable 0x809689BC + 0x14) */
static void lrv_doDelete(GM_CTX) {
    I2_FN(0x80845090u);
    R(3) = R(3) + 1288;
    BL(0x808450A4u, fn_800DAED0);
    R(3) = 1;
}

/* 0x808450C0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180, + 1420 (by use) */
static void lrv_effect_50c0(GM_CTX) {
    I2_FN(0x808450C0u);
    gptr sp = gm_frame_sp;
    R(4) = LRV_RO_8DD8;
    LFS(1, R(4) + 64);
    LFS(0, R(4) + 72);
    LFS(31, R(4) + 76);
    NV_R(31, 0x80970000u);
    NV_R(29, 0);
    LFS(2, R(3) + 1420);
    LFS(3, R(3) + AC_POS_Z);
    FS(2, F(2) * F(1));
    LFS(4, R(3) + AC_POS_X);
    LFS(1, R(4) + 68);
    FS(0, F(3) + F(0));
    LFS(3, R(3) + AC_POS_Y);
    FU(2) = fctiw_bits(F(2), 1);
    FS(1, F(4) + F(1));
    STFS(sp + 12, 3);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(2)); }
    STFS(sp + 8, 1);
    NV_R(30, gm_u32(sp + 28));
    STFS(sp + 16, 0);
    for (;;) {
        if (CMPS(R(29), R(30)) >= 0) break;
        GM_LOOP();
        R(3) = R(31) - 30292;
        R(5) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80845150u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        LFS(0, sp + 8);
        NV_R(29, R(29) + 1);
        FS(0, F(0) + F(31));
        STFS(sp + 8, 0);
    }
}

/* 0x80845190: daLiftRideVMove_c::initializeState_NoDisp (its StateID's, sinit) */
static void lrv_initializeState_NoDisp(GM_CTX) {
    I2_FN(0x80845190u);
    NV_R(31, R(3));
    R(3) = R(3) + 1388;
    BL(0x808451ACu, fn_800BFFC0);
    R(3) = R(31) + 1288;
    BL(0x808451B4u, fn_800DAED0);
}

/* 0x808451D0: daLiftRideVMove_c::finalizeState_NoDisp (its StateID's, sinit) */
static void lrv_finalizeState_NoDisp(GM_CTX) {
    LFS(2, R(3) + 1400);
    LFS(1, R(3) + 1404);
    LFS(0, R(3) + 1408);
    R(0) = gm_u8(R(3) + 1433);
    STFS(R(3) + AC_POS_X, 2);
    STFS(R(3) + AC_POS_Y, 1);
    STFS(R(3) + AC_POS_Z, 0);
    gm_set_u8(R(3) + 1432, (uint8_t)R(0));
    R(3) = R(3) + 1388;
    fn_800BFF90(ctx, base); return;
}

/* 0x80845200: daLiftRideVMove_c::executeState_NoDisp (its StateID's, sinit) */
static void lrv_executeState_NoDisp(GM_CTX) {
    I2_FN(0x80845200u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(6) = gm_u32(SWITCHFLAGMNG_P);
    R(0) = gm_u32(R(3) + 856);
    R(5) = gm_u32(R(6) + 0);
    R(4) = gm_u32(R(3) + 860);
    R(6) = gm_u32(R(6) + 4);
    R(0) = R(5) & R(0);
    R(4) = R(6) & R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = LRV_SID_MOVE;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80845254u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x8084525Cu, hle_fn_2_D7910);
    }
}

/* 0x80845270: daLiftRideVMove_c::initializeState_Move (its StateID's, sinit) */
static void lrv_initializeState_Move(GM_CTX) {
    I2_FN(0x80845270u);
    NV_R(31, R(3));
    R(3) = R(3) + 1288;
    BL(0x8084528Cu, addToList__13BasicColliderFv_800DAE80);
    R(3) = 0x80940000u;
    LFS(0, F_0_8DF8);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
}

/* 0x808452C0: daLiftRideVMove_c::finalizeState_Move (its StateID's, sinit) */
static void lrv_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808452D0: daLiftRideVMove_c::executeState_Move (its StateID's, sinit) */
static void lrv_executeState_Move(GM_CTX) {
    I2_FN(0x808452D0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1432);
    R(5) = R(0) & 0x1u;
    gm_set_u32(sp + 8, R(5));
    R(6) = rotl32(R(0), 2) & 0x4u;
    LFS(0, R(3) + 1424);
    R(5) = R(5) + 1;
    STFS(sp + 12, 0);
    R(7) = R(3) + R(6);
    R(0) = rotl32(R(5), 2) & 0x4u;
    NV_R(30, R(5) & 0x1u);
    LFS(0, R(7) + 1412);
    R(6) = R(3) + R(0);
    STFS(sp + 16, 0);
    R(5) = R(31) + AC_POS_Y;
    R(3) = R(3) + 1384;
    LFS(0, R(6) + 1412);
    STFS(sp + 20, 0);
    BL(0x80845334u, fn_800C0260);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u8(R(31) + 1432, (uint8_t)R(30));
    }
    R(0) = gm_u32(R(31) + 1428);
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
            R(4) = LRV_SID_NODISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80845390u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x80845398u, hle_fn_2_D7910);
        }
    }
}

/* 0x808453B0: daLiftRideVMove_c::initializeState_Fall (its StateID's, sinit) */
static void lrv_initializeState_Fall(GM_CTX) {
    R(4) = LRV_RO_8DD8;
    LFS(2, R(4) + 32);
    LFS(1, R(4) + 80);
    LFS(0, R(4) + 84);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x808453E0: daLiftRideVMove_c::finalizeState_Fall (its StateID's, sinit) */
static void lrv_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x808453F0: daLiftRideVMove_c::executeState_Fall (its StateID's, sinit) */
static void lrv_executeState_Fall(GM_CTX) {
    I2_FN(0x808453F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80845408u, hle_HandleYSpeed);
    R(4) = gm_u32(R(31) + FB_PARAM);
    R(0) = 0x43300000u;
    R(3) = 0x80940000u;
    R(5) = 0x80940000u;
    R(6) = R(4) & 0xFu;
    { uint32_t ea_ = (R(3) - 29136); FU(1) = ld64(base, ea_); }
    R(6) = R(6) + 1;
    gm_set_u32(sp + 12, R(6));
    LFS(5, R(31) + AC_POS_Y);
    R(4) = 0x80940000u;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(31);
    LFS(4, R(31) + AC_SPEED_Y);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(2, R(5) - 29148);
    FS(4, F(5) + F(4));
    FS(3, F(0) - F(1));
    LFS(1, R(4) - 29188);
    STFS(R(31) + AC_POS_Y, 4);
    LFS(0, R(31) + AC_POS_X);
    FS(2, F(2) * F(3));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 224);
    FS(1, F(1) * F(2));
    FS(1, F(0) + F(1));
    ctx->ctr = R(12);
    { ctx->lr = 0x80845474u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80845480u, hle_checkZoneBoundaries__13dStageActor_cFUi);
}

/* 0x808454A0: daLiftRideVMove_c::dtor (vtable 0x809689BC + 0x48) */
static void lrv_dtor(GM_CTX) {
    I2_FN(0x808454A0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x508u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808454D8u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x3D4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 32;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 3;
            BL(0x808454F8u, __destroy_arr_802DCA98);
            R(3) = R(31);
            R(4) = -1;
            BL(0x80845504u, __dt__16dHeapAllocator_cFv_80069060);
        }
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x80845518u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x80845528u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80845550: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lrv_sinit(GM_CTX) {
    I2_FN(0x80845550u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, LRV_PROFILE);
    R(3) = R(29) + 256;
    NV_R(27, gm_u32(R(29) + 256));
    R(6) = R(29) + 268;
    R(5) = R(29) + 280;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LRV_BSS_B780);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 364;
    R(10) = gm_u32(R(29) + 268);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 280);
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
    BL(0x808455D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LRV_DATA_8B70);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80840000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 22480;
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
    BL(0x8084563Cu, __register_global_object_8076D820);
    R(3) = R(29) + 292;
    R(6) = R(29) + 304;
    R(5) = R(29) + 316;
    NV_R(27, gm_u32(R(29) + 292));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 400;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 304);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 316);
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
    BL(0x8084569Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 22480;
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
    BL(0x808456F8u, __register_global_object_8076D820);
    R(3) = R(29) + 328;
    R(6) = R(29) + 340;
    R(5) = R(29) + 352;
    NV_R(27, gm_u32(R(29) + 328));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 432;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 340);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 352);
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
    BL(0x80845758u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 22480;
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
    BL(0x808457B4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80845950: the profile's build (AC_LIFT_RIDEMOVE): new daLiftRideMove_c, its constructor inlined (the vtable 0x80968BCC) */
static void lr_build(GM_CTX) {
    I2_FN(0x80845950u);
    R(3) = 1424;
    BL(0x80845970u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80845980u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        NV_R(29, R(30) + 980);
        R(3) = LR_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x808459A0u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 28, R(31));
        R(3) = R(29) + 32;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x808459C4u, __construct_array_802DC9A0);
        R(3) = R(30) + 1288;
        BL(0x808459CCu, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(30);
}

/* 0x808459F0: daLiftRideMove_c::create (vtable 0x80968BCC + 0x8) */
static void lr_create(GM_CTX) {
    I2_FN(0x808459F0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    R(4) = R(31) + AC_POS_Z;
    NV_R(30, LR_RO_8E38);
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    gm_set_u32(sp + 40, R(0));
    NV_R(29, gm_u32(R(3) + FB_PARAM));
    gm_set_u32(sp + 48, R(0));
    STFS(R(3) + 1396, 2);
    STFS(R(3) + 1400, 1);
    STFS(R(3) + 1404, 0);
    R(3) = R(3) + AC_SCALE_X;
    BL(0x80845A54u, fn_800437D0);
    R(0) = rotl32(R(29), 28) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 0);
        STFS(R(31) + AC_POS_Z, 0);
    }
    R(3) = R(29) & 0xFu;
    LFS(0, R(30) + 4);
    NV_R(28, R(3) + 1);
    STFS(R(31) + AC_ACCEL_Y, 0);
    if (CMPU(R(28), 0x2u) < 0) {
        NV_R(28, 2);
    }
    NV_R(28, rotl32(R(28), 1) & 0xFFFFFFFEu);
    LFS(0, R(30) + 4);
    gm_set_u32(sp + 44, R(28));
    R(0) = rotl32(R(28), 3) & 0xFFFFFFF8u;
    { uint32_t ea_ = (R(30) + 32); FU(4) = ld64(base, ea_); }
    R(3) = rotl32(R(29), 20) & 0xFu;
    CR0(ctx, R(3));
    gm_set_u32(sp + 52, R(0));
    { uint32_t ea_ = sp + 40; FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
    FS(3, F(2) - F(4));
    LFS(2, R(30) + 8);
    FS(31, F(1) - F(4));
    STFS(sp + 28, 0);
    FS(1, F(2) * F(3));
    STFS(sp + 32, 0);
    FU(0) = FU(31) ^ 0x8000000000000000ull;
    STFS(R(31) + 1408, 1);
    STFS(sp + 24, 0);
    int skip_31 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
        skip_31 = 1;
    }
    if (!skip_31) {
        if (CMPU(R(3), 0x1u) == 0) {
            R(4) = 1;
            skip_31 = 1;
        }
        if (!skip_31) {
            cr_cmp_u(ctx, 0, R(3), 0x2u);
            R(4) = 0;
            if (CR_BIT(ctx, 2)) {
                R(4) = 4;
            }
        }
    }
    LFS(2, sp + 24);
    R(0) = 0;
    LFS(1, sp + 28);
    R(3) = R(31) + 980;
    LFS(0, sp + 32);
    gm_set_u32(R(31) + 1280, R(28));
    STFS(R(31) + 1228, 2);
    STFS(R(31) + 1232, 1);
    STFS(R(31) + 1236, 0);
    gm_set_u32(R(31) + 1284, R(4));
    st16(base, (R(31) + 1264), R(0));
    st16(base, (R(31) + 1266), R(0));
    st16(base, (R(31) + 1268), R(0));
    BL(0x80845B2Cu, fn_800C06C0);
    LFS(0, R(30) + 12);
    R(3) = 0x80430000u;
    LFS(1, R(30) + 4);
    R(4) = R(31);
    FS(4, F(0) + F(31));
    LFS(3, F_8);
    R(3) = 0x80430000u;
    FU(2) = FU(1);
    R(0) = gm_u8(D_80429D28);
    R(3) = R(31) + 1288;
    FU(5) = FU(4) ^ 0x8000000000000000ull;
    gm_set_u8(R(31) + 1362, (uint8_t)R(0));
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    BL(0x80845B6Cu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    gm_set_u32(sp + 44, R(28));
    R(3) = rotl32(R(29), 12) & 0xFu;
    R(0) = 0x100000u;
    { uint32_t ea_ = (R(30) + 32); FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    LFS(0, R(30) + 16);
    FS(1, F(1) - F(3));
    gm_set_u32(R(31) + 1348, R(0));
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_SCALE_X, 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(sp + 52, R(3));
        LFS(1, R(30) + 20);
        { uint32_t ea_ = sp + 48; FU(2) = ld64(base, ea_); }
        LFS(0, R(30) + 8);
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(2));
        FS(0, F(0) * F(1));
        STFS(R(31) + 1412, 0);
    } else {
        gm_set_u32(sp + 44, R(3));
        LFS(1, R(30) + 8);
        { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(3));
        FS(0, F(1) * F(0));
        FS(0, F(1) * F(0));
        STFS(R(31) + 1412, 0);
    }
    R(0) = rotl32(R(29), 24) & 0x1u;
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1416, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LR_SID_NODISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80845C04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LR_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80845C24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + 1408);
    R(3) = R(31) + 980;
    R(4) = R(31) + AC_POS_X;
    BL(0x80845C34u, fn_800C0750);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    LFS(2, R(30) + 24);
    R(3) = 1;
    LFS(1, F_256);
    LFS(0, F_80);
    FS(1, F(2) + F(1));
    FS(0, F(2) + F(0));
    STFS(R(31) + 824, 1);
    STFS(R(31) + 828, 1);
    STFS(R(31) + 832, 0);
    STFS(R(31) + 836, 0);
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[31].u = ld64(base, ea_); }
    NV_R(31, gm_u32(sp + 76));
    NV_R(30, gm_u32(sp + 72));
    NV_R(29, gm_u32(sp + 68));
    NV_R(28, gm_u32(sp + 64));
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
}

/* 0x80845CA0: daLiftRideMove_c::execute (vtable 0x80968BCC + 0x20) */
static void lr_execute(GM_CTX) {
    I2_FN(0x80845CA0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80845CBCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80845CE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) + 1408);
        R(3) = R(31) + 980;
        R(4) = R(31) + AC_POS_X;
        BL(0x80845CF0u, fn_800C0750);
        R(3) = 1;
    }
}

/* 0x80845D10: daLiftRideMove_c::draw (vtable 0x80968BCC + 0x2C) */
static void lr_draw(GM_CTX) {
    I2_FN(0x80845D10u);
    R(12) = R(3) + 1384;
    BL(0x80845D24u, __ptmf_scall_802DCBFC);
    R(3) = 1;
}

/* 0x80845D40: daLiftRideMove_c::doDelete (vtable 0x80968BCC + 0x14) */
static void lr_doDelete(GM_CTX) {
    I2_FN(0x80845D40u);
    R(3) = R(3) + 1288;
    BL(0x80845D54u, fn_800DAED0);
    R(3) = 1;
}

/* 0x80845D70: not read further (by use): calls fn_8012DBE0; fields + 4, + 1304 */
static void lr_45d70(GM_CTX) {
    I2_FN(0x80845D70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80940000u;
    NV_R(27, gm_u32(R(3) + 1304));
    NV_R(31, R(3));
    NV_R(28, 0);
    NV_R(30, R(4) - 29088);
    for (;;) {
        if (CMPS(R(27), 0) == 0) break;
        GM_LOOP();
        NV_R(29, gm_u32(R(27) + 4));
        cr_cmp_s(ctx, 1, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 6)) {
            R(0) = gm_u8(R(29) + 908);
            if (CMPU(R(0), 0x1u) == 0) {
                R(12) = gm_u32(R(29) + 96);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80845DC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(3) = R(29);
                R(0) = (int8_t)R(0);
                R(0) = gm_u8(R(30) + R(0));
                NV_R(28, R(28) | R(0));
                BL(0x80845DE0u, hle_fn_8012DBE0);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80845DF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    R(0) = gm_u8(R(30) + R(0));
                    NV_R(28, R(28) | R(0));
                }
            } else {
                if (CMPU(R(0), 0x2u) == 0) {
                    if (!CR_BIT(ctx, 6)) {
                        R(0) = gm_u32(R(29) + 5412);
                        if (CMPS(R(0), 0) != 0) {
                            R(12) = gm_u32(R(29) + 96);
                            R(3) = R(29);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80845E38u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = gm_u8(R(3) + 0);
                            R(0) = (int8_t)R(0);
                            if (CMPS(R(0), -1) != 0) {
                                R(0) = gm_u8(R(30) + R(0));
                                R(0) = R(28) | R(0);
                                NV_R(28, R(0) & 0xFFu);
                            }
                        }
                    }
                }
            }
        }
        NV_R(27, gm_u32(R(27) + 12));
    }
    R(0) = R(28) & 0x1u;
    CR0(ctx, R(0));
    R(3) = R(28) & 0xFFu;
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
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25440);
    if (CMPS(R(4), R(3)) >= 0) {
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
        R(11) = sp + 32;
        return;
    }
    if (CMPS(R(4), 1) >= 0) {
        R(0) = gm_u32(R(31) + FB_PARAM);
        R(0) = rotl32(R(0), 4) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            R(11) = sp + 32;
            return;
        }
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x80845EF0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed; fields + 1304, + 1420 */
static void lr_45ef0(GM_CTX) {
    I2_FN(0x80845EF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(3) + 1304));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 4);
        R(0) = gm_u8(R(3) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_32 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x2u) != 0) skip_32 = 1;
        }
        int skip_33 = 0;
        if (!skip_32) {
            R(0) = gm_u32(R(30) + 1420);
            if (CMPS(R(0), 0) != 0) {
                skip_33 = 1;
            }
            if (!skip_33) {
                R(4) = R(30);
                R(5) = 1;
                BL(0x80845F44u, hle_HurtMarioBecauseOfBeingSquashed);
                R(4) = 1;
                skip_33 = 1;
            }
        }
        if (!skip_33) {
            R(0) = gm_u8(R(3) + 842);
            R(0) = R(0) | 0x4u;
            gm_set_u8(R(3) + 842, (uint8_t)R(0));
        }
        NV_R(31, gm_u32(R(31) + 12));
    }
    R(0) = (uint32_t)-(int32_t)R(4);
    NV_R(31, gm_u32(sp + 12));
    R(0) = R(0) | R(4);
    NV_R(30, gm_u32(sp + 8));
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80845F90: (empty; no StateID or vtable here refers to it) (by use) */
static void lr_noop_45f90(GM_CTX) {
    return;
}

/* 0x80845FA0: not read further (by use): calls fn_800C07B0 */
static void lr_45fa0(GM_CTX) {
    R(3) = R(3) + 980;
    fn_800C07B0(ctx, base); return;
}

/* 0x80845FB0: daLiftRideMove_c::initializeState_NoDisp (its StateID's, sinit) */
static void lr_initializeState_NoDisp(GM_CTX) {
    R(6) = 0x80970000u;
    { uint32_t ea_ = R(6) - 29772; R(5) = ld32(base, ea_); R(6) = ea_; }
    R(4) = 0x80940000u;
    LFS(3, R(3) + 1396);
    R(0) = gm_u32(R(6) + 4);
    gm_set_u32(R(3) + 1388, R(0));
    LFS(2, R(3) + 1400);
    gm_set_u32(R(3) + 1384, R(5));
    LFS(1, R(3) + 1404);
    R(0) = gm_u32(R(6) + 8);
    LFS(0, F_0_8E3C);
    gm_set_u32(R(3) + 1392, R(0));
    STFS(R(3) + 172, 3);
    STFS(R(3) + 176, 2);
    STFS(R(3) + 180, 1);
    STFS(R(3) + 232, 0);
    STFS(R(3) + 236, 0);
    STFS(R(3) + 240, 0);
}

/* 0x80846000: daLiftRideMove_c::finalizeState_NoDisp (its StateID's, sinit) */
static void lr_finalizeState_NoDisp(GM_CTX) {
    return;
}

/* 0x80846010: daLiftRideMove_c::executeState_NoDisp (its StateID's, sinit) */
static void lr_executeState_NoDisp(GM_CTX) {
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
    R(4) = LR_SID_WAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80846050: (empty; no StateID or vtable here refers to it) (by use) */
static void lr_noop_46050(GM_CTX) {
    return;
}

/* 0x80846060: daLiftRideMove_c::initializeState_Wait (its StateID's, sinit) */
static void lr_initializeState_Wait(GM_CTX) {
    I2_FN(0x80846060u);
    NV_R(31, R(3));
    R(3) = R(3) + 1288;
    BL(0x8084607Cu, addToList__13BasicColliderFv_800DAE80);
    R(3) = 0x80940000u;
    R(4) = 0x80970000u;
    LFS(0, F_0_8E3C);
    { uint32_t ea_ = R(4) - 29760; R(3) = ld32(base, ea_); R(4) = ea_; }
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(R(31) + 1388, R(0));
    gm_set_u32(R(31) + 1384, R(3));
    R(0) = gm_u32(R(4) + 8);
    gm_set_u32(R(31) + 1392, R(0));
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
}

/* 0x808460C0: daLiftRideMove_c::finalizeState_Wait (its StateID's, sinit) */
static void lr_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808460D0: daLiftRideMove_c::executeState_Wait (its StateID's, sinit) */
static void lr_executeState_Wait(GM_CTX) {
    I2_FN(0x808460D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1416);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_34 = 0;
    if (!CR_BIT(ctx, 2)) {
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
            R(3) = R(3) + 1288;
            BL(0x80846120u, fn_800DAED0);
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LR_SID_NODISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x8084613Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_34 = 1;
        }
    }
    if (!skip_34) {
        R(3) = R(31);
        BL(0x80846148u, hle_fn_2_D85C0);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LR_SID_MOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x8084616Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(31) + 1288);
    R(3) = R(31) + 1288;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80846180u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808461A0: daLiftRideMove_c::initializeState_Move (its StateID's, sinit) */
static void lr_initializeState_Move(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(6) = rotl32(R(0), 8) & 0x3u;
    if (CMPU(R(6), 0x3u) >= 0) {
        R(6) = 2;
    }
    R(4) = rotl32(R(0), 16) & 0x7u;
    cr_cmp_u(ctx, 0, R(4), 0x4u);
    R(0) = 4;
    R(6) = ((int32_t)R(6) * 40);
    R(5) = LR_RO_8E68;
    if (!CR_BIT(ctx, 1)) {
        R(0) = R(4);
    }
    R(4) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(0) = R(5) + R(6);
    R(5) = R(4) + R(0);
    LFS(2, R(5) + 4);
    R(4) = 0x80940000u;
    LFS(1, R(5) + 0);
    LFS(0, F_0_8E3C);
    STFS(R(3) + 232, 1);
    STFS(R(3) + 236, 2);
    STFS(R(3) + 240, 0);
    STFS(R(3) + 244, 1);
    STFS(R(3) + 248, 2);
    STFS(R(3) + 252, 0);
}

/* 0x80846210: daLiftRideMove_c::finalizeState_Move (its StateID's, sinit) */
static void lr_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80846220: daLiftRideMove_c::executeState_Move (its StateID's, sinit) */
static void lr_executeState_Move(GM_CTX) {
    I2_FN(0x80846220u);
    NV_R(31, R(3));
    BL(0x80846238u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = gm_u32(R(31) + FB_PARAM);
    R(0) = rotl32(R(3), 12) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = rotl32(R(3), 16) & 0x7u;
        R(0) = 4;
        if (CMPU(R(3), 0x4u) <= 0) {
            R(0) = R(3);
        }
        R(0) = R(0) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(31) + 1400);
            LFS(0, R(31) + 1412);
            LFS(2, R(31) + AC_POS_Y);
            FS(0, F(1) + F(0));
            if (wm_fge(GM_PASS, 2, 0)) {
                R(0) = 1;
                STFS(R(31) + AC_POS_Y, 0);
                gm_set_u32(R(31) + 1420, R(0));
            }
        } else {
            if (CMPU(R(0), 0x1u) == 0) {
                LFS(1, R(31) + 1400);
                LFS(0, R(31) + 1412);
                LFS(2, R(31) + AC_POS_Y);
                FS(0, F(1) - F(0));
                if (wm_fle(GM_PASS, 2, 0)) {
                    R(0) = 1;
                    STFS(R(31) + AC_POS_Y, 0);
                    gm_set_u32(R(31) + 1420, R(0));
                }
            } else {
                if (CMPU(R(0), 0x2u) == 0) {
                    LFS(1, R(31) + 1396);
                    LFS(0, R(31) + 1412);
                    LFS(2, R(31) + AC_POS_X);
                    FS(0, F(1) + F(0));
                    if (wm_fge(GM_PASS, 2, 0)) {
                        R(0) = 1;
                        STFS(R(31) + AC_POS_X, 0);
                        gm_set_u32(R(31) + 1420, R(0));
                    }
                } else {
                    if (CMPU(R(0), 0x3u) == 0) {
                        LFS(1, R(31) + 1396);
                        LFS(0, R(31) + 1412);
                        LFS(2, R(31) + AC_POS_X);
                        FS(0, F(1) - F(0));
                        if (wm_fle(GM_PASS, 2, 0)) {
                            R(0) = 1;
                            STFS(R(31) + AC_POS_X, 0);
                            gm_set_u32(R(31) + 1420, R(0));
                        }
                    } else {
                        if (CMPU(R(0), 0x4u) == 0) {
                            LFS(1, R(31) + 1396);
                            R(3) = 0;
                            LFS(0, R(31) + 1412);
                            LFS(2, R(31) + AC_POS_X);
                            FS(0, F(1) + F(0));
                            if (wm_fge(GM_PASS, 2, 0)) {
                                STFS(R(31) + AC_POS_X, 0);
                                R(3) = 1;
                            }
                            LFS(1, R(31) + 1400);
                            LFS(0, R(31) + 1412);
                            LFS(2, R(31) + AC_POS_Y);
                            FS(0, F(1) - F(0));
                            if (wm_fle(GM_PASS, 2, 0)) {
                                STFS(R(31) + AC_POS_Y, 0);
                                R(3) = R(3) + 1;
                            }
                            if (CMPS(R(3), 2) == 0) {
                                R(0) = 1;
                                gm_set_u32(R(31) + 1420, R(0));
                            }
                        }
                    }
                }
            }
        }
    }
    R(3) = R(31);
    BL(0x80846394u, hle_fn_2_D8740);
    R(0) = gm_u32(R(31) + 1416);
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
            R(3) = R(31) + 1288;
            BL(0x808463D0u, fn_800DAED0);
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LR_SID_NODISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x808463ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(31) + 1288);
    R(3) = R(31) + 1288;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80846400u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(0) = rotl32(R(0), 20) & 0xFu;
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        LFS(1, R(31) + AC_POS_X);
        R(12) = gm_u32(R(12) + 224);
        LFS(2, R(31) + 1408);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084642Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80846440: daLiftRideMove_c::dtor (vtable 0x80968BCC + 0x48) */
static void lr_dtor(GM_CTX) {
    I2_FN(0x80846440u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x508u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80846478u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x3D4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 32;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 3;
            BL(0x80846498u, __destroy_arr_802DCA98);
            R(3) = R(31);
            R(4) = -1;
            BL(0x808464A4u, __dt__16dHeapAllocator_cFv_80069060);
        }
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x808464B8u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x808464C8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808464F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lr_sinit(GM_CTX) {
    I2_FN(0x808464F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, LR_PROFILE);
    R(3) = R(29) + 264;
    NV_R(27, gm_u32(R(29) + 264));
    R(6) = R(29) + 276;
    R(5) = R(29) + 288;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LR_BSS_B840);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 372;
    R(10) = gm_u32(R(29) + 276);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 288);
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
    BL(0x80846574u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LR_DATA_8D80);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80840000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 26480;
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
    BL(0x808465DCu, __register_global_object_8076D820);
    R(3) = R(29) + 300;
    R(6) = R(29) + 312;
    R(5) = R(29) + 324;
    NV_R(27, gm_u32(R(29) + 300));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 408;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 312);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 324);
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
    BL(0x8084663Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 26480;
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
    BL(0x80846698u, __register_global_object_8076D820);
    R(3) = R(29) + 336;
    R(6) = R(29) + 348;
    R(5) = R(29) + 360;
    NV_R(27, gm_u32(R(29) + 336));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 440;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 348);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 360);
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
    BL(0x808466F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 26480;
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
    BL(0x80846754u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x808468F0: the profile's build (AC_LIFT_SCALES): new daLiftScales_c, its constructor inlined (the vtable 0x80968E40) */
static void ls_build(GM_CTX) {
    I2_FN(0x808468F0u);
    gptr sp = gm_frame_sp;
    R(3) = 1472;
    BL(0x80846910u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80846920u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = LS_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80846934u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        NV_R(31, 0x80170000u);
        NV_R(30, 0x80170000u);
        gm_set_u32(R(29) + 1004, R(0));
        R(3) = R(29) + 1008;
        R(4) = R(31) - 25392;
        R(5) = R(30) - 25312;
        R(6) = 64;
        R(7) = 2;
        BL(0x8084695Cu, __construct_array_802DC9A0);
        R(3) = R(29) + 1136;
        R(4) = R(31) - 25392;
        R(5) = R(30) - 25312;
        R(6) = 64;
        R(7) = 3;
        BL(0x80846974u, __construct_array_802DC9A0);
        NV_R(30, 0x80770000u);
        NV_R(31, 0x80770000u);
        R(3) = R(29) + 1340;
        R(6) = 12;
        R(4) = R(30) - 2784;
        R(5) = R(31) - 3184;
        R(7) = 3;
        BL(0x80846994u, __construct_array_802DC9A0);
        R(3) = R(29) + 1376;
        R(4) = R(30) - 2784;
        R(5) = R(31) - 3184;
        R(6) = 12;
        R(7) = 3;
        BL(0x808469ACu, __construct_array_802DC9A0);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808469D0: daLiftScales_c::create (vtable 0x80968E40 + 0x8) */
static void ls_create(GM_CTX) {
    I2_FN(0x808469D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LS_RO_8EE0);
    NV_R(30, R(3));
    BL(0x808469FCu, hle_fn_2_D9580);
    R(4) = gm_u32(R(30) + FB_PARAM);
    R(0) = 0x43300000u;
    LFS(4, R(31) + 44);
    R(3) = rotl32(R(4), 24) & 0xFu;
    gm_set_u32(sp + 12, R(3));
    { uint32_t ea_ = (R(31) + 88); FU(3) = ld64(base, ea_); }
    R(3) = rotl32(R(4), 20) & 0xFu;
    gm_set_u32(sp + 8, R(0));
    R(0) = R(3) + 3;
    LFS(2, R(31) + 48);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(1, R(31) + 52);
    FS(3, F(0) - F(3));
    LFS(0, R(31) + 56);
    STFS(R(30) + AC_SCALE_X, 4);
    FS(5, F(2) * F(3));
    STFS(R(30) + AC_SCALE_Y, 4);
    STFS(R(30) + AC_SCALE_Z, 4);
    FS(5, F(5) + F(1));
    st16(base, (R(30) + 1464), R(0));
    cr_fcmp(ctx, 0, F(5), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(5) = FU(0);
    }
    R(3) = rotl32(R(4), 28) & 0xFu;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 20, R(3));
    { uint32_t ea_ = (R(31) + 88); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    LFS(2, R(31) + 48);
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    LFS(1, R(31) + 52);
    FS(3, F(0) - F(3));
    LFS(0, R(31) + 56);
    FS(2, F(2) * F(3));
    FS(2, F(2) + F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(2) = FU(0);
    }
    R(3) = rotl32(R(4), 4) & 0xF0u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 28, R(3));
    R(3) = rotl32(R(4), 4) & 0x1u;
    CR0(ctx, R(3));
    { uint32_t ea_ = (R(31) + 88); FU(1) = ld64(base, ea_); }
    FS(2, F(5) + F(2));
    gm_set_u32(sp + 24, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    STFS(R(30) + 1440, 5);
    FS(0, F(0) - F(1));
    STFS(R(30) + 1448, 2);
    STFS(R(30) + 1444, 0);
    gm_set_u32(R(30) + 1460, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LS_SID_NODISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80846AE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        F(0) = frsp(F(5));
        R(3) = R(30);
        STFS(R(30) + 1452, 0);
        BL(0x80846AFCu, hle_fn_2_D9D60);
        R(3) = R(30);
        BL(0x80846B04u, hle_fn_2_D9EA0);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LS_SID_HOLDSTOP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80846B20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(12, R(30) + 1444);
    R(3) = R(30);
    LFS(5, R(31) + 64);
    LFS(1, R(30) + 1452);
    LFS(0, R(30) + 1448);
    FS(4, F(12) - F(5));
    LFS(2, R(31) + 68);
    LFS(10, R(31) + 60);
    FS(0, F(0) + F(1));
    LFS(6, R(30) + AC_POS_Y);
    FS(11, F(4) * F(2));
    FS(7, F(10) * F(1));
    LFS(3, R(30) + AC_POS_X);
    LFS(4, R(31) + 76);
    FS(5, F(5) + F(6));
    LFS(8, R(31) + 72);
    FS(2, F(4) + F(3));
    LFS(13, R(31) + 44);
    FS(1, F(10) * F(0));
    FS(0, F(10) * F(12));
    FS(2, F(2) - F(4));
    LFS(9, R(30) + AC_POS_Z);
    FS(4, F(5) + F(1));
    STFS(R(30) + 1376, 13);
    FS(31, F(9) - F(8));
    FS(7, F(7) + F(5));
    FS(9, F(10) * F(11));
    STFS(R(30) + 1380, 13);
    FS(1, F(3) + F(12));
    FS(5, F(8) + F(6));
    STFS(R(30) + 1384, 13);
    FS(0, F(3) + F(0));
    STFS(R(30) + 1388, 13);
    STFS(R(30) + 1392, 13);
    STFS(R(30) + 1396, 13);
    STFS(R(30) + 1404, 13);
    STFS(R(30) + 1408, 13);
    STFS(R(30) + 1400, 9);
    STFS(R(30) + 1340, 2);
    STFS(R(30) + 1344, 7);
    STFS(R(30) + 1348, 31);
    STFS(R(30) + 1352, 1);
    STFS(R(30) + 1356, 4);
    STFS(R(30) + 1360, 31);
    STFS(R(30) + 1364, 0);
    STFS(R(30) + 1368, 5);
    STFS(R(30) + 1372, 31);
    BL(0x80846BE0u, hle_fn_2_D96F0);
    R(3) = R(30);
    BL(0x80846BE8u, hle_fn_2_D9870);
    R(4) = 0x80430000u;
    LFS(2, R(31) + 56);
    LFS(1, R(31) + 80);
    R(3) = 1;
    LFS(0, F_256);
    STFS(R(30) + 800, 2);
    FS(0, F(1) + F(0));
    STFS(R(30) + 804, 2);
    STFS(R(30) + 824, 0);
}

/* 0x80846C30: daLiftScales_c::execute (vtable 0x80968E40 + 0x20) */
static void ls_execute(GM_CTX) {
    I2_FN(0x80846C30u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80846C4Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80846C70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0x80940000u;
        LFS(0, R(31) + 1456);
        LFS(1, F_2607_6);
        R(3) = R(31);
        R(4) = (int16_t)ld16(base, (R(31) + 1466));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 12);
        R(0) = (int16_t)R(0);
        R(0) = R(4) + R(0);
        st16(base, (R(31) + 1466), R(0));
        BL(0x80846CA4u, hle_fn_2_D96F0);
        R(3) = R(31);
        BL(0x80846CACu, hle_fn_2_D9870);
        R(3) = 1;
    }
}

/* 0x80846CD0: daLiftScales_c::draw (vtable 0x80968E40 + 0x2C) */
static void ls_draw(GM_CTX) {
    I2_FN(0x80846CD0u);
    R(12) = R(3) + 1412;
    BL(0x80846CE4u, __ptmf_scall_802DCBFC);
    R(3) = 1;
}

/* 0x80846D00: daLiftScales_c::doDelete (vtable 0x80968E40 + 0x14) */
static void ls_doDelete(GM_CTX) {
    I2_FN(0x80846D00u);
    BL(0x80846D10u, hle_fn_2_D9E50);
    R(3) = 1;
}

/* 0x80846D30: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ls_createModel_6d30(GM_CTX) {
    I2_FN(0x80846D30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, LS_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80846D6Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x80846D84u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 48;
    BL(0x80846D94u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 24;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80846DB4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x80846DBCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1004;
    R(4) = R(31) + 48;
    BL(0x80846DC8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(30) + 1072;
    R(4) = sp + 20;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80846DE8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1072;
    BL(0x80846DF0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1004;
    R(4) = R(31) + 68;
    BL(0x80846DFCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(30) + 1136;
    R(4) = sp + 16;
    R(5) = R(30) + 976;
    R(6) = 37;
    R(7) = 1;
    R(8) = 0;
    BL(0x80846E1Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1004;
    R(4) = R(31) + 68;
    BL(0x80846E28u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1200;
    R(4) = sp + 12;
    R(5) = R(30) + 976;
    R(6) = 37;
    R(7) = 1;
    R(8) = 0;
    BL(0x80846E48u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1004;
    R(4) = R(31) + 88;
    BL(0x80846E54u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1264;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 37;
    R(7) = 1;
    R(8) = 0;
    BL(0x80846E74u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 976;
    BL(0x80846E7Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80846EA0: not read further (by use): no calls; fields + 176, + 1448, + 1452 */
static void ls_46ea0(GM_CTX) {
    LFS(4, R(3) + 1452);
    LFS(1, R(3) + 1448);
    R(4) = LS_RO_8EE0;
    LFS(0, R(4) + 64);
    FS(3, F(1) - F(4));
    LFS(6, R(4) + 60);
    FS(1, F(0) + F(4));
    LFS(2, R(4) + 68);
    FS(4, F(6) * F(4));
    LFS(5, R(3) + AC_POS_Y);
    FS(0, F(0) + F(3));
    FS(1, F(1) * F(2));
    FS(3, F(6) * F(3));
    FS(0, F(0) * F(2));
    FS(4, F(5) - F(4));
    FS(2, F(5) - F(3));
    FS(1, F(6) * F(1));
    STFS(R(3) + 1344, 4);
    FS(0, F(6) * F(0));
    STFS(R(3) + 1356, 2);
    STFS(R(3) + 1380, 1);
    STFS(R(3) + 1392, 0);
}

/* 0x80846F00: not read further (by use): calls __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl, fn_8025C420, fn_8023CC90, GXInitTexObjWrapMode_801C7100, fn_8025C470, PSMTXScale_801C0C60 .. */
static void ls_46f00(GM_CTX) {
    I2_FN(0x80846F00u);
    gptr sp = gm_frame_sp;
    R(0) = rotl32(R(4), 6) & 0x3FC0u;
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(3) + R(0);
    NV_R(31, gm_u32(R(3) + 1140));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80846F60u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
    BL(0x80846F8Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 72;
    R(4) = 0;
    BL(0x80846F98u, hle_fn_8025C420);
    gm_set_u32(sp + 16, R(3));
    R(3) = sp + 16;
    R(4) = 0;
    BL(0x80846FA8u, hle_fn_8023CC90);
    R(4) = 1;
    R(5) = 1;
    BL(0x80846FB4u, GXInitTexObjWrapMode_801C7100);
    R(3) = sp + 72;
    R(4) = 0;
    BL(0x80846FC0u, hle_fn_8025C470);
    R(0) = ((int32_t)R(29) * 12);
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80940000u;
    LFS(3, F_1_8F0C);
    R(4) = R(28) + R(0);
    R(3) = sp + 24;
    LFS(2, R(4) + 1380);
    LFS(1, R(4) + 1376);
    BL(0x80846FE4u, PSMTXScale_801C0C60);
    R(3) = sp + 12;
    R(5) = sp + 24;
    R(4) = 0;
    BL(0x80846FF4u, hle_fn_8023CFA0);
}

/* 0x80847020: not read further (by use): calls ls_46f00 */
static void ls_47020(GM_CTX) {
    I2_FN(0x80847020u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8084703Cu, hle_fn_2_D9750);
    R(3) = R(31);
    R(4) = 1;
    BL(0x80847048u, hle_fn_2_D9750);
}

/* 0x80847060: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1008, + 1072 (by use) */
static void ls_calcModel_7060(GM_CTX) {
    I2_FN(0x80847060u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 16;
    NV_R(31, 0x80430000u);
    LFS(5, F_1_BB90);
    NV_R(30, LS_RO_8EE0);
    NV_R(29, R(3));
    LFS(3, R(30) + 64);
    LFS(2, R(3) + AC_POS_Z);
    LFS(4, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 24, 0);
    LFS(0, R(30) + 100);
    STFS(sp + 28, 4);
    FS(1, F(2) + F(0));
    LFS(0, R(30) + 104);
    STFS(sp + 32, 2);
    FS(2, F(4) + F(3));
    FS(0, F(5) * F(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 16, R(0));
    FS(0, F(1) - F(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 18, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    st16(base, sp + 20, R(0));
    LFS(1, R(3) + AC_POS_X);
    FS(1, F(3) + F(1));
    STFS(sp + 28, 2);
    STFS(sp + 24, 1);
    STFS(sp + 32, 0);
    R(0) = (int16_t)ld16(base, (R(3) + 1466));
    R(3) = sp + 24;
    st16(base, sp + 20, R(0));
    BL(0x80847104u, hle_fn_80064AF0);
    LFS(3, sp + 32);
    R(3) = R(29) + 124;
    LFS(2, sp + 28);
    LFS(1, sp + 24);
    BL(0x80847118u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 20);
    R(3) = R(29) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8084712Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(29) + 1008;
    R(4) = R(29) + 124;
    BL(0x80847138u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1008;
    R(4) = R(29) + AC_SCALE_X;
    BL(0x80847144u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1008;
    R(4) = 0;
    BL(0x80847150u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(29) + 1008);
    R(3) = R(29) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80847164u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(29) + AC_POS_X);
    R(3) = sp + 24;
    STFS(sp + 24, 0);
    R(4) = sp + 16;
    LFS(0, R(30) + 100);
    R(5) = 1;
    LFS(2, R(29) + AC_POS_Y);
    STFS(sp + 28, 2);
    LFS(3, R(30) + 64);
    LFS(1, R(29) + AC_POS_Z);
    STFS(sp + 32, 1);
    FS(2, F(2) + F(3));
    FS(1, F(1) + F(0));
    LFS(4, R(31) - 17520);
    R(0) = (int16_t)ld16(base, (R(29) + AC_ANGLE_X));
    st16(base, sp + 16, R(0));
    LFS(0, R(30) + 104);
    R(0) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    st16(base, sp + 18, R(0));
    FS(0, F(4) * F(0));
    R(0) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Z));
    st16(base, sp + 20, R(0));
    FS(0, F(1) - F(0));
    LFS(4, R(29) + AC_POS_X);
    LFS(1, R(29) + 1444);
    FS(1, F(4) + F(1));
    STFS(sp + 32, 0);
    STFS(sp + 28, 2);
    FS(0, F(1) - F(3));
    STFS(sp + 24, 0);
    R(0) = (int16_t)ld16(base, (R(29) + 1466));
    st16(base, sp + 20, R(0));
    BL(0x808471E8u, hle_fn_80064AF0);
    LFS(3, sp + 32);
    R(3) = R(29) + 124;
    LFS(2, sp + 28);
    LFS(1, sp + 24);
    BL(0x808471FCu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 20);
    R(3) = R(29) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80847210u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(29) + 1072;
    R(4) = R(29) + 124;
    BL(0x8084721Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1072;
    R(4) = R(29) + AC_SCALE_X;
    BL(0x80847228u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1072;
    R(4) = 0;
    BL(0x80847234u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(29) + 1072);
    R(3) = R(29) + 1072;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80847248u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80847270: (empty; no StateID or vtable here refers to it) (by use) */
static void ls_noop_47270(GM_CTX) {
    return;
}

/* 0x80847280: probably the model's matrix (setDrawMatrix / calcWorld); calls ls_calcModel_7060, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 1136, + 1200, + 1264, + 1340, + 1344, + 1348, + 1352, + 1356 (by use) */
static void ls_calcModel_7280(GM_CTX) {
    I2_FN(0x80847280u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x808472A0u, hle_fn_2_D98B0);
    NV_R(30, 0x80940000u);
    LFS(1, R(29) + 1348);
    LFS(0, F_10);
    NV_R(31, 0);
    LFS(2, R(29) + 1344);
    R(3) = sp + 52;
    LFS(3, R(29) + 1340);
    FS(0, F(1) + F(0));
    STFS(sp + 52, 3);
    R(4) = sp + 44;
    R(5) = 1;
    STFS(sp + 56, 2);
    STFS(sp + 60, 0);
    st16(base, sp + 44, R(31));
    st16(base, sp + 46, R(31));
    st16(base, sp + 48, R(31));
    BL(0x808472E4u, hle_fn_80064AF0);
    LFS(3, sp + 60);
    R(3) = R(29) + 124;
    LFS(2, sp + 56);
    LFS(1, sp + 52);
    BL(0x808472F8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 46);
    R(3) = R(29) + 124;
    st16(base, sp + 40, R(0));
    R(4) = sp + 40;
    BL(0x8084730Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 44);
    R(3) = R(29) + 124;
    st16(base, sp + 36, R(0));
    R(4) = sp + 36;
    BL(0x80847320u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 48);
    R(3) = R(29) + 124;
    st16(base, sp + 32, R(0));
    R(4) = sp + 32;
    BL(0x80847334u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(29) + 1136;
    R(4) = R(29) + 124;
    BL(0x80847340u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1136;
    R(4) = R(29) + 1376;
    BL(0x8084734Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1136;
    R(4) = 0;
    BL(0x80847358u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(29) + 1136);
    R(3) = R(29) + 1136;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084736Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(29) + 1352);
    R(3) = sp + 52;
    STFS(sp + 52, 0);
    R(4) = sp + 44;
    LFS(0, R(30) - 28860);
    R(5) = 1;
    LFS(1, R(29) + 1356);
    STFS(sp + 56, 1);
    LFS(1, R(29) + 1360);
    FS(0, F(1) + F(0));
    st16(base, sp + 44, R(31));
    STFS(sp + 60, 0);
    st16(base, sp + 46, R(31));
    st16(base, sp + 48, R(31));
    BL(0x808473A8u, hle_fn_80064AF0);
    LFS(3, sp + 60);
    R(3) = R(29) + 124;
    LFS(2, sp + 56);
    LFS(1, sp + 52);
    BL(0x808473BCu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 46);
    R(3) = R(29) + 124;
    st16(base, sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x808473D0u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 44);
    R(3) = R(29) + 124;
    st16(base, sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x808473E4u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 48);
    R(3) = R(29) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x808473F8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(29) + 1200;
    R(4) = R(29) + 124;
    BL(0x80847404u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1200;
    R(4) = R(29) + 1388;
    BL(0x80847410u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1200;
    R(4) = 0;
    BL(0x8084741Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(29) + 1200);
    R(3) = R(29) + 1200;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80847430u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(29) + 1364);
    R(3) = sp + 52;
    STFS(sp + 52, 0);
    R(4) = sp + 44;
    R(5) = 1;
    LFS(0, R(29) + 1368);
    STFS(sp + 56, 0);
    LFS(0, R(29) + 1372);
    STFS(sp + 60, 0);
    st16(base, sp + 44, R(31));
    st16(base, sp + 46, R(31));
    st16(base, sp + 48, R(31));
    BL(0x80847464u, hle_fn_80064AF0);
    LFS(3, sp + 60);
    R(3) = R(29) + 124;
    LFS(2, sp + 56);
    LFS(1, sp + 52);
    BL(0x80847478u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 46);
    R(3) = R(29) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8084748Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 44);
    R(3) = R(29) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808474A0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 48);
    R(3) = R(29) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808474B4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(29) + 1264;
    R(4) = R(29) + 124;
    BL(0x808474C0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1264;
    R(4) = R(29) + 1400;
    BL(0x808474CCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1264;
    R(4) = 0;
    BL(0x808474D8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(29) + 1264);
    R(3) = R(29) + 1264;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808474ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80847510: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 1444, + 1448, + 1452, + 1464 */
static void ls_47510(GM_CTX) {
    I2_FN(0x80847510u);
    gptr sp = gm_frame_sp;
    R(7) = 0;
    R(8) = 0;
    R(6) = sp + 8;
    NV_R(31, LS_RO_8EE0);
    NV_R(30, R(3));
    LFS(1, R(31) + 76);
    R(4) = R(30);
    LFS(2, R(3) + AC_POS_X);
    LFS(3, R(3) + AC_POS_Z);
    LFS(0, R(3) + AC_POS_Y);
    FS(1, F(2) - F(1));
    STFS(sp + 12, 0);
    LFS(0, R(31) + 64);
    STFS(sp + 8, 2);
    FS(0, F(3) - F(0));
    LFS(2, R(31) + 52);
    STFS(sp + 16, 3);
    LFS(4, R(3) + AC_POS_Y);
    STFS(sp + 12, 4);
    LFS(3, R(3) + 1452);
    R(3) = 507;
    FS(3, F(4) - F(3));
    STFS(sp + 16, 0);
    STFS(sp + 8, 1);
    FS(0, F(3) + F(2));
    STFS(sp + 12, 0);
    R(0) = ld16(base, (R(30) + 1464));
    R(5) = R(0) | 0x10u;
    BL(0x8084759Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    LFS(2, R(30) + AC_POS_X);
    R(4) = R(30);
    LFS(1, R(30) + 1444);
    R(6) = sp + 8;
    LFS(0, R(31) + 52);
    R(3) = 507;
    FS(1, F(2) + F(1));
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 8, 1);
    LFS(3, R(30) + AC_POS_Y);
    LFS(2, R(30) + 1448);
    LFS(1, R(30) + 1452);
    FS(2, F(3) - F(2));
    FS(1, F(1) + F(2));
    FS(0, F(1) + F(0));
    STFS(sp + 12, 0);
    R(5) = ld16(base, (R(30) + 1464));
    BL(0x808475E8u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
}

/* 0x80847600: not read further (by use): calls fn_801625B0, Delete__7fBase_cFv, fn_801625D0 */
static void ls_47600(GM_CTX) {
    I2_FN(0x80847600u);
    BL(0x80847614u, hle_fn_801625B0);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80847624u, hle_Delete__7fBase_cFv);
        R(3) = R(31);
        BL(0x8084762Cu, hle_fn_801625D0);
        NV_R(31, R(3));
    }
}

/* 0x80847650: not read further (by use): calls fn_801625B0, fn_801625D0; fields + 176, + 1448, + 1452 */
static void ls_47650(GM_CTX) {
    I2_FN(0x80847650u);
    LFS(2, R(3) + AC_POS_Y);
    R(4) = 0x80940000u;
    LFS(0, R(3) + 1448);
    LFS(3, R(3) + 1452);
    FS(0, F(2) - F(0));
    LFS(1, F_M8);
    FS(2, F(2) - F(3));
    FS(0, F(3) + F(0));
    FS(31, F(1) + F(2));
    FS(30, F(1) + F(0));
    BL(0x80847698u, hle_fn_801625B0);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 1417);
        if (CMPU(R(0), 0x1u) == 0) {
            STFS(R(3) + 176, 31);
        } else {
            STFS(R(3) + 176, 30);
        }
        BL(0x808476B8u, hle_fn_801625D0);
    }
}

/* 0x808476E0: not read further (by use): calls fn_801625B0, lss_49080, fn_801625D0 */
static void ls_476e0(GM_CTX) {
    I2_FN(0x808476E0u);
    BL(0x808476F4u, hle_fn_801625B0);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80847704u, hle_fn_2_DB8D0);
        R(3) = R(31);
        BL(0x8084770Cu, hle_fn_801625D0);
        NV_R(31, R(3));
    }
}

/* 0x80847730: not read further (by use): calls fn_801625B0, fn_801625D0 */
static void ls_47730(GM_CTX) {
    I2_FN(0x80847730u);
    BL(0x80847748u, hle_fn_801625B0);
    NV_R(30, R(3));
    NV_R(31, 0x809A0000u);
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(30) + 1420);
        R(3) = R(30) + 1420;
        R(4) = R(31) - 17712;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084776Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x80847774u, hle_fn_801625D0);
        NV_R(30, R(3));
    }
}

/* 0x808477A0: not read further (by use): no calls */
static void ls_477a0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808477B0: not read further (by use): calls fn_801625B0, lss_490c0, fn_801625D0; fields + 1424, + 1428 */
static void ls_477b0(GM_CTX) {
    I2_FN(0x808477B0u);
    R(0) = 0;
    NV_R(30, 0);
    NV_R(28, R(3));
    gm_set_u32(R(3) + 1424, R(0));
    gm_set_u32(R(3) + 1428, R(0));
    BL(0x808477E4u, hle_fn_801625B0);
    NV_R(29, R(3));
    NV_R(31, R(28));
    for (;;) {
        if (CMPS(R(29), 0) == 0) break;
        GM_LOOP();
        R(3) = R(29);
        NV_R(30, rotl32(R(30), 1) & 0xFFFFFFFEu);
        BL(0x808477FCu, hle_fn_2_DB910);
        R(0) = gm_u32(R(29) + 1388);
        NV_R(30, R(30) | R(3));
        gm_set_u32(R(31) + 1424, R(0));
        R(3) = R(29);
        NV_R(31, R(31) + 4);
        BL(0x80847814u, hle_fn_801625D0);
        NV_R(29, R(3));
    }
    if (CMPS(R(30), 0) != 0) {
        R(0) = gm_u32(R(28) + 1428);
        R(4) = gm_u32(R(28) + 1424);
        if (CMPS(R(4), R(0)) == 0) {
            NV_R(30, 3);
        } else {
            R(0) = R(4) ^R(0);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
            R(0) = R(0) & R(4);
            R(0) = R(3) - R(0);
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(30, R(3) + 1);
        }
    }
    R(3) = R(30);
}

/* 0x80847880: daLiftScales_c::initializeState_NoDisp (its StateID's, sinit) */
static void ls_initializeState_NoDisp(GM_CTX) {
    R(5) = 0x80970000u;
    { uint32_t ea_ = R(5) - 29148; R(4) = ld32(base, ea_); R(5) = ea_; }
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(3) + 1416, R(0));
    gm_set_u32(R(3) + 1412, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(3) + 1420, R(0));
}

/* 0x808478A0: daLiftScales_c::finalizeState_NoDisp (its StateID's, sinit) */
static void ls_finalizeState_NoDisp(GM_CTX) {
    return;
}

/* 0x808478B0: daLiftScales_c::executeState_NoDisp (its StateID's, sinit) */
static void ls_executeState_NoDisp(GM_CTX) {
    I2_FN(0x808478B0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(6) = gm_u32(SWITCHFLAGMNG_P);
    R(0) = gm_u32(R(3) + 856);
    R(5) = gm_u32(R(6) + 0);
    R(4) = gm_u32(R(3) + 860);
    R(6) = gm_u32(R(6) + 4);
    R(0) = R(5) & R(0);
    R(4) = R(6) & R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 1440);
        STFS(R(3) + 1452, 0);
        BL(0x808478F8u, hle_fn_2_D9D60);
        R(3) = R(31);
        BL(0x80847900u, hle_fn_2_D9EA0);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LS_SID_HOLDSTOP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8084791Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80847930: daLiftScales_c::initializeState_HoldStop (its StateID's, sinit) */
static void ls_initializeState_HoldStop(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = 0x80970000u;
    LFS(0, F_0_8F18);
    STFS(R(3) + 1456, 0);
    { uint32_t ea_ = R(5) - 29136; R(4) = ld32(base, ea_); R(5) = ea_; }
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(3) + 1416, R(0));
    gm_set_u32(R(3) + 1412, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(3) + 1420, R(0));
}

/* 0x80847960: daLiftScales_c::finalizeState_HoldStop (its StateID's, sinit) */
static void ls_finalizeState_HoldStop(GM_CTX) {
    return;
}

/* 0x80847970: daLiftScales_c::executeState_HoldStop (its StateID's, sinit) */
static void ls_executeState_HoldStop(GM_CTX) {
    I2_FN(0x80847970u);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1460);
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
            BL(0x808479C8u, hle_fn_2_D9E50);
            R(12) = gm_u32(R(28) + 916);
            R(3) = R(28) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LS_SID_NODISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x808479E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = R(28);
    BL(0x808479F0u, hle_fn_2_D9EA0);
    R(3) = R(28);
    BL(0x808479F8u, hle_fn_2_DA000);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        NV_R(30, 2);
        BL(0x80847A10u, hle_fn_801625B0);
        NV_R(29, R(3));
        for (;;) {
            if (CMPS(R(29), 0) == 0) break;
            GM_LOOP();
            R(0) = R(31) & R(30);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29);
                BL(0x80847A28u, hle_fn_2_DB8D0);
            }
            R(3) = R(29);
            NV_R(30, rotl32(R(30), 31) & 0x7FFFFFFFu);
            BL(0x80847A34u, hle_fn_801625D0);
            NV_R(29, R(3));
        }
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LS_SID_HOLDSTOPMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80847A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80847A80: daLiftScales_c::initializeState_HoldStopMove (its StateID's, sinit) */
static void ls_initializeState_HoldStopMove(GM_CTX) {
    R(0) = 4;
    gm_set_u8(R(3) + 1468, (uint8_t)R(0));
}

/* 0x80847A90: daLiftScales_c::finalizeState_HoldStopMove (its StateID's, sinit) */
static void ls_finalizeState_HoldStopMove(GM_CTX) {
    return;
}

/* 0x80847AA0: daLiftScales_c::executeState_HoldStopMove (its StateID's, sinit) */
static void ls_executeState_HoldStopMove(GM_CTX) {
    I2_FN(0x80847AA0u);
    NV_R(31, LS_BSS_B900);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1460);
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
            BL(0x80847AF8u, hle_fn_2_D9E50);
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 16;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80847B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = R(30);
    BL(0x80847B1Cu, hle_fn_2_D9EA0);
    R(3) = R(30);
    BL(0x80847B24u, hle_fn_2_DA000);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u8(R(30) + 1468);
        R(0) = R(3) - 1;
        gm_set_u8(R(30) + 1468, (uint8_t)R(0));
        R(0) = R(0) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 208;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80847B58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(4) = R(31) + 80;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80847B74u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80847B90: daLiftScales_c::initializeState_HoldMove (its StateID's, sinit) */
static void ls_initializeState_HoldMove(GM_CTX) {
    return;
}

/* 0x80847BA0: daLiftScales_c::finalizeState_HoldMove (its StateID's, sinit) */
static void ls_finalizeState_HoldMove(GM_CTX) {
    return;
}

/* 0x80847BB0: daLiftScales_c::executeState_HoldMove (its StateID's, sinit) */
static void ls_executeState_HoldMove(GM_CTX) {
    I2_FN(0x80847BB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u32(R(3) + 1460);
    NV_R(30, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, LS_BSS_B900);
    NV_R(28, LS_RO_8EE0);
    if (!CR_BIT(ctx, 2)) {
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
            BL(0x80847C18u, hle_fn_2_D9E50);
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 16;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80847C30u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 64;
            return;
        }
    }
    R(3) = R(30);
    BL(0x80847C3Cu, hle_fn_2_DA000);
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    LFS(31, R(30) + 1456);
    LFS(1, R(28) + 108);
    NV_R(29, R(3));
    NV_R(25, 0);
    int skip_36 = 0;
    int skip_37 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(3), 0x2u) == 0) {
            skip_36 = 1;
        }
        if (!skip_36) skip_37 = 1;
    }
    int skip_38 = 0;
    if (!skip_37) {
        if (!skip_36) {
            LFS(0, R(28) + 112);
            FS(31, F(31) - F(0));
            skip_38 = 1;
        }
        if (!skip_38) {
            LFS(0, R(28) + 112);
            FS(31, F(31) + F(0));
            skip_38 = 1;
        }
    }
    if (!skip_38) {
        LFS(0, R(28) + 56);
        cr_fcmp(ctx, 0, F(31), F(0));
        if (CR_BIT(ctx, 0)) {
            FS(31, F(31) + F(1));
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 1)) {
                skip_38 = 1;
            }
            if (!skip_38) {
                FU(31) = FU(0);
                skip_38 = 1;
            }
        }
        if (!skip_38) {
            FS(31, F(31) - F(1));
            cr_fcmp(ctx, 0, F(31), F(0));
            if (CR_BIT(ctx, 0)) {
                FU(31) = FU(0);
            }
        }
    }
    LFS(0, R(28) + 116);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(31) = FU(0);
    } else {
        LFS(0, R(28) + 120);
        cr_fcmp(ctx, 0, F(31), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(31) = FU(0);
        }
    }
    LFS(1, R(28) + 56);
    cr_fcmp(ctx, 0, F(31), F(1));
    int skip_35 = 0;
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(30) + 1456);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) skip_35 = 1;
    }
    int skip_39 = 0;
    if (!skip_35) {
        LFS(1, R(28) + 56);
        cr_fcmp(ctx, 0, F(31), F(1));
        if (!CR_BIT(ctx, 0)) {
            skip_39 = 1;
        }
        if (!skip_39) {
            LFS(0, R(30) + 1456);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 1)) {
                skip_39 = 1;
            }
        }
    }
    if (!skip_39) {
        LFS(31, R(28) + 56);
    }
    LFS(1, R(30) + 1452);
    LFS(0, R(30) + 1448);
    FS(1, F(1) + F(31));
    STFS(R(30) + 1452, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + 1452, 0);
        NV_R(25, R(3) & 0x2u);
        LFS(31, R(28) + 56);
    } else {
        LFS(0, R(28) + 56);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(31) = FU(0);
            STFS(R(30) + 1452, 0);
            NV_R(25, R(3) & 0x1u);
        }
    }
    LFS(0, R(28) + 56);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_POS_Z);
        R(5) = 0x80430000u;
        LFS(2, R(30) + AC_POS_Y);
        R(3) = sp + 8;
        LFS(3, R(30) + AC_POS_X);
        R(4) = sp + 16;
        STFS(sp + 16, 3);
        LFS(1, R(28) + 60);
        STFS(sp + 20, 2);
        NV_R(26, gm_u32(DAUDIO_G_PSNDOBJMAP));
        STFS(sp + 24, 0);
        LFS(0, R(30) + 1444);
        FS(0, F(1) * F(0));
        FS(0, F(3) + F(0));
        STFS(sp + 16, 0);
        NV_R(27, gm_u32(R(30) + 0));
        BL(0x80847D90u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(26);
        R(5) = R(27);
        R(6) = sp + 8;
        R(4) = 693;
        R(7) = 0;
        BL(0x80847DA8u, fn_80199390);
    }
    STFS(R(30) + 1456, 31);
    R(3) = R(30);
    BL(0x80847DB4u, hle_fn_2_D9EA0);
    if (CMPS(R(25), 0) != 0) {
        LFS(0, R(28) + 56);
        R(0) = -1;
        STFS(R(30) + 1328, 0);
        R(3) = R(30);
        STFS(R(30) + 1332, 0);
        STFS(R(30) + 1336, 0);
        gm_set_u8(R(30) + 1469, (uint8_t)R(0));
        BL(0x80847DDCu, hle_fn_801625B0);
        NV_R(29, 4);
        for (;;) {
            if (CMPS(R(3), 0) == 0) break;
            GM_LOOP();
            R(5) = 0;
            ctx->ctr = R(29);
            for (;;) {
                R(4) = R(3) + R(5);
                R(0) = gm_u8(R(4) + 1412);
                if (CMPS(R(0), 0) != 0) {
                    { uint32_t a_ = R(3); R(4) = a_ + 0xACu; ctx->xer_ca = R(4) < a_; }
                    CR0(ctx, R(4));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(1, R(4) + 0);
                        STFS(R(30) + 1328, 1);
                        LFS(0, R(30) + AC_POS_X);
                        LFS(4, R(4) + 4);
                        STFS(R(30) + 1332, 4);
                        FS(2, F(1) - F(0));
                        LFS(1, R(30) + AC_POS_Y);
                        LFS(3, R(4) + 8);
                        LFS(0, R(30) + AC_POS_Z);
                        FS(1, F(4) - F(1));
                        STFS(R(30) + 1328, 2);
                        FS(0, F(3) - F(0));
                        STFS(R(30) + 1332, 1);
                        STFS(R(30) + 1336, 0);
                    }
                    gm_set_u8(R(30) + 1469, (uint8_t)R(5));
                } else {
                    R(5) = R(5) + 1;
                    ctx->ctr--;
                    if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
                }
                break;
            }
            R(0) = gm_u8(R(30) + 1469);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 0)) break;
            BL(0x80847E60u, hle_fn_801625D0);
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80847E80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 64;
        return;
    }
    LFS(1, R(30) + 1456);
    LFS(0, R(28) + 56);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(29), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 80;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80847EB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(11) = sp + 64;
}

/* 0x80847EE0: daLiftScales_c::initializeState_Still (its StateID's, sinit) */
static void ls_initializeState_Still(GM_CTX) {
    R(0) = 16;
    gm_set_u8(R(3) + 1468, (uint8_t)R(0));
    hle_fn_2_D9F30(ctx, base); return;
}

/* 0x80847EF0: daLiftScales_c::finalizeState_Still (its StateID's, sinit) */
static void ls_finalizeState_Still(GM_CTX) {
    R(6) = gm_u8(R(3) + 1469);
    R(4) = R(3);
    R(6) = (int8_t)R(6);
    CR0(ctx, R(6));
    if ((CR_BIT(ctx, 0))) return;
    R(3) = 0x80430000u;
    LFS(1, R(4) + 1328);
    R(3) = gm_u32(R(3) - 24496);
    R(5) = 4;
    LFS(2, R(4) + 1332);
    ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0(ctx, base); return;
}

/* 0x80847F18: (empty; no StateID or vtable here refers to it) (by use) */
static void ls_noop_47f18(GM_CTX) {
    return;
}

/* 0x80847F20: daLiftScales_c::executeState_Still (its StateID's, sinit) */
static void ls_executeState_Still(GM_CTX) {
    I2_FN(0x80847F20u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1460);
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
            BL(0x80847F6Cu, hle_fn_2_D9E50);
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LS_SID_NODISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80847F88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = gm_u8(R(31) + 1468);
    R(0) = R(3) - 1;
    gm_set_u8(R(31) + 1468, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LS_SID_RELEASE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80847FB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80847FD0: daLiftScales_c::initializeState_Release (its StateID's, sinit) */
static void ls_initializeState_Release(GM_CTX) {
    hle_fn_2_D9F80(ctx, base); return;
}

/* 0x80847FE0: daLiftScales_c::finalizeState_Release (its StateID's, sinit) */
static void ls_finalizeState_Release(GM_CTX) {
    return;
}

/* 0x80847FF0: daLiftScales_c::executeState_Release (its StateID's, sinit) */
static void ls_executeState_Release(GM_CTX) {
    R(0) = gm_u32(R(3) + 1460);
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
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = LS_SID_NODISP;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8084803C: (empty; no StateID or vtable here refers to it) (by use) */
static void ls_noop_4803c(GM_CTX) {
    return;
}

/* 0x80848040: daLiftScales_c::dtor (vtable 0x80968E40 + 0x48) */
static void ls_dtor(GM_CTX) {
    I2_FN(0x80848040u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x80770000u);
        R(5) = 12;
        R(4) = R(31) - 3184;
        R(6) = 3;
        R(3) = R(3) + 1376;
        BL(0x80848080u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1340;
        R(4) = R(31) - 3184;
        R(5) = 12;
        R(6) = 3;
        BL(0x80848094u, __destroy_arr_802DCA98);
        NV_R(31, 0x80170000u);
        R(3) = R(29) + 1136;
        R(4) = R(31) - 25312;
        R(5) = 64;
        R(6) = 3;
        BL(0x808480ACu, __destroy_arr_802DCA98);
        R(3) = R(29) + 1008;
        R(4) = R(31) - 25312;
        R(5) = 64;
        R(6) = 2;
        BL(0x808480C0u, __destroy_arr_802DCA98);
        R(3) = R(29) + 976;
        R(4) = -1;
        BL(0x808480CCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x808480D8u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x808480E8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80848110: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ls_sinit(GM_CTX) {
    I2_FN(0x80848110u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(29, LS_PROFILE);
    R(3) = R(29) + 360;
    NV_R(27, gm_u32(R(29) + 360));
    R(6) = R(29) + 372;
    R(5) = R(29) + 384;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LS_BSS_B900);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 576;
    R(10) = gm_u32(R(29) + 372);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 384);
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
    BL(0x80848194u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, LS_DATA_90C8);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80850000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) - 31296;
    R(10) = gm_u32(sp + 200);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x808481FCu, __register_global_object_8076D820);
    R(3) = R(29) + 396;
    R(6) = R(29) + 408;
    R(5) = R(29) + 420;
    NV_R(27, gm_u32(R(29) + 396));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 608;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 408);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 420);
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
    BL(0x8084825Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 31296;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x808482B8u, __register_global_object_8076D820);
    R(3) = R(29) + 432;
    R(6) = R(29) + 444;
    R(5) = R(29) + 456;
    NV_R(27, gm_u32(R(29) + 432));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 644;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 444);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 456);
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
    BL(0x80848318u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 31296;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80848374u, __register_global_object_8076D820);
    R(3) = R(29) + 468;
    R(6) = R(29) + 480;
    R(5) = R(29) + 492;
    NV_R(27, gm_u32(R(29) + 468));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 684;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 480);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 492);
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
    BL(0x808483D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 31296;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80848430u, __register_global_object_8076D820);
    R(3) = R(29) + 504;
    R(6) = R(29) + 516;
    R(5) = R(29) + 528;
    NV_R(27, gm_u32(R(29) + 504));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 720;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 516);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 528);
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
    BL(0x80848490u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 31296;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x808484ECu, __register_global_object_8076D820);
    R(3) = R(29) + 540;
    R(6) = R(29) + 552;
    R(5) = R(29) + 564;
    NV_R(27, gm_u32(R(29) + 540));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 752;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 552);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 564);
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
    BL(0x8084854Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 31296;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 320;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 336, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808485A8u, __register_global_object_8076D820);
    R(11) = sp + 256;
}

/* 0x80848740: the profile's build (AC_LIFT_SCALES_STEP): new daLiftScalesStep_c, its constructor inlined (the vtable 0x8096910C) */
static void lss_build(GM_CTX) {
    I2_FN(0x80848740u);
    R(3) = 1544;
    BL(0x80848754u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80848760u, hle_fn_2_DAFC0);
    }
}

/* 0x80848770: daLiftScalesStep_c::daLiftScalesStep_c (by use: the build's constructor, the vtable 0x8096910C) */
static void lss_ctor(GM_CTX) {
    I2_FN(0x80848770u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(24, R(3));
    BL(0x8084878Cu, hle___ct__13dStageActor_cFv);
    NV_R(26, R(24) + 916);
    R(3) = LSS_VTABLE;
    gm_set_u32(R(24) + FB_VTABLE, R(3));
    R(3) = R(26);
    BL(0x808487A4u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(25, 0);
    gm_set_u32(R(26) + 28, R(25));
    R(3) = R(26) + 32;
    R(4) = D_80169CD0;
    R(5) = D_80169D20;
    R(6) = 64;
    R(7) = 3;
    BL(0x808487CCu, __construct_array_802DC9A0);
    R(3) = R(24) + 1264;
    BL(0x808487D4u, __ct__18StandOnTopColliderFv_800DB130);
    NV_R(26, LSS_STATE_MGR_VT_9210);
    NV_R(27, STATE_ID_CHK_VT);
    NV_R(28, LSS_STATE_FCT_VT);
    NV_R(29, LSS_STATE_VT);
    NV_R(30, 0x80370000u);
    gm_set_u32(R(24) + 1420, R(26));
    R(5) = R(24) + 1428;
    R(4) = R(24) + 1424;
    gm_set_u32(R(24) + 1424, R(27));
    R(3) = R(24) + 1444;
    R(6) = R(30) + 31236;
    gm_set_u32(R(24) + 1428, R(28));
    gm_set_u32(R(24) + 1432, R(29));
    gm_set_u32(R(24) + 1436, R(24));
    gm_set_u32(R(24) + 1440, R(25));
    BL(0x80848824u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u32(R(24) + LSS_STATE, R(26));
    NV_R(31, LSS_STATE_MGR_VT_91E0);
    R(5) = R(24) + 1488;
    gm_set_u32(R(24) + 1420, R(31));
    R(4) = R(24) + 1484;
    R(3) = R(24) + LSS_STATE_MGR;
    R(6) = R(30) + 31236;
    gm_set_u32(R(24) + 1484, R(27));
    gm_set_u32(R(24) + 1488, R(28));
    gm_set_u32(R(24) + 1492, R(29));
    gm_set_u32(R(24) + 1496, R(24));
    gm_set_u32(R(24) + 1500, R(25));
    BL(0x8084885Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u32(R(24) + LSS_STATE, R(31));
    R(11) = sp + 48;
    R(3) = R(24);
}

/* 0x80848880: dStateMgr_c<daLiftScalesStep_c>'s destructor (this, flags; vtable 0x809691E0) (by use) */
static void lss_stateMgr_dtor_8880(GM_CTX) {
    I2_FN(0x80848880u);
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
            BL(0x808488B8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808488C8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x808488F0: dStateMgr_c<daLiftScalesStep_c>'s destructor (this, flags; vtable 0x80969210) (by use) */
static void lss_stateMgr_dtor_88f0(GM_CTX) {
    I2_FN(0x808488F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80848924u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80848934u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80848950: sFStateFct_c<daLiftScalesStep_c>'s destructor (this, flags; vtable 0x80969240) (by use) */
static void lss_stateFct_dtor(GM_CTX) {
    I2_FN(0x80848950u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80848978u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80848990: sFState_c<daLiftScalesStep_c>'s destructor (this, flags; vtable 0x80969258) (by use) */
static void lss_state_dtor(GM_CTX) {
    I2_FN(0x80848990u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808489B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808489D0: daLiftScalesStep_c::create (vtable 0x8096910C + 0x8) */
static void lss_create(GM_CTX) {
    I2_FN(0x808489D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(30, 0);
    NV_R(29, LSS_RO_8F60);
    R(0) = 1;
    LFS(0, R(29) + 24);
    NV_R(27, R(3));
    st16(base, (R(3) + AC_ANGLE_Z), R(30));
    STFS(R(3) + 1404, 0);
    gm_set_u8(R(3) + 1418, (uint8_t)R(0));
    st16(base, (R(3) + 1408), R(30));
    st16(base, (R(3) + 1410), R(30));
    BL(0x80848A1Cu, hle_fn_2_DB8B0);
    R(0) = gm_u32(R(27) + FB_PARAM);
    NV_R(31, 0x43300000u);
    LFS(0, R(29) + 24);
    R(3) = R(27) + 916;
    NV_R(28, R(0) & 0xFu);
    gm_set_u32(sp + 44, R(28));
    R(0) = rotl32(R(0), 28) & 0x1u;
    { uint32_t ea_ = (R(29) + 56); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 40, R(31));
    LFS(1, R(29) + 28);
    { uint32_t ea_ = sp + 40; FU(2) = ld64(base, ea_); }
    gm_set_u8(R(27) + 1417, (uint8_t)R(0));
    FS(2, F(2) - F(3));
    STFS(sp + 28, 0);
    FS(1, F(1) * F(2));
    STFS(sp + 32, 0);
    STFS(R(27) + 1396, 1);
    STFS(sp + 36, 0);
    gm_set_u32(R(27) + 1216, R(28));
    STFS(R(27) + 1164, 0);
    STFS(R(27) + 1168, 0);
    STFS(R(27) + 1172, 0);
    gm_set_u32(R(27) + 1220, R(30));
    st16(base, (R(27) + 1200), R(30));
    st16(base, (R(27) + 1202), R(30));
    st16(base, (R(27) + 1204), R(30));
    BL(0x80848A88u, fn_800C06C0);
    gm_set_u32(sp + 52, R(28));
    R(8) = 0x80430000u;
    LFS(5, R(29) + 32);
    R(4) = R(27);
    gm_set_u32(sp + 48, R(31));
    R(3) = R(27) + 1264;
    { uint32_t ea_ = (R(29) + 56); FU(1) = ld64(base, ea_); }
    R(6) = 1;
    { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
    R(7) = 0;
    LFS(3, R(29) + 36);
    FS(2, F(0) - F(1));
    LFS(0, R(29) + 40);
    STFS(R(27) + AC_SCALE_X, 5);
    LFS(1, R(29) + 44);
    FS(31, F(3) * F(2));
    STFS(R(27) + AC_SCALE_Y, 5);
    LFS(2, R(29) + 24);
    STFS(R(27) + AC_SCALE_Z, 5);
    FS(4, F(31) + F(0));
    R(5) = (int16_t)ld16(base, (R(27) + AC_ANGLE_Z));
    STFS(R(27) + 1400, 4);
    FU(5) = FU(4) ^ 0x8000000000000000ull;
    R(0) = gm_u8(R(8) - 25304);
    gm_set_u8(R(27) + 1338, (uint8_t)R(0));
    BL(0x80848AF0u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    LFS(1, R(29) + 44);
    LFS(0, R(29) + 24);
    R(3) = R(27) + LSS_STATE;
    FS(2, F(1) * F(31));
    LFS(1, R(29) + 28);
    STFS(R(27) + 800, 0);
    R(4) = LSS_SID_DISP;
    FS(2, F(2) + F(1));
    STFS(R(27) + 804, 0);
    STFS(R(27) + 792, 2);
    STFS(R(27) + 796, 2);
    R(12) = gm_u32(R(27) + LSS_STATE);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80848B30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(27) + 1420);
    R(3) = R(27) + 1420;
    R(12) = gm_u32(R(12) + 24);
    R(4) = LSS_SID_HOLD;
    ctx->ctr = R(12);
    { ctx->lr = 0x80848B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 128);
    gm_set_u32(sp + 8, R(31));
    R(3) = R(27) + 1224;
    R(4) = 128;
    R(5) = 16;
    R(6) = 2;
    R(7) = 2048;
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    BL(0x80848B78u, fn_800DF860);
    gm_set_u32(sp + 8, R(31));
    R(3) = R(27) + 1244;
    R(4) = 64;
    R(5) = 16;
    R(6) = 2;
    R(7) = 2048;
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    BL(0x80848BA0u, fn_800DF860);
    LFS(1, R(27) + 1396);
    R(3) = R(27) + 916;
    LFS(2, R(29) + 48);
    R(4) = sp + 16;
    LFS(0, R(29) + 44);
    FS(2, F(2) * F(1));
    LFS(5, R(27) + AC_POS_X);
    LFS(3, R(27) + AC_POS_Z);
    LFS(4, R(27) + AC_POS_Y);
    FU(2) = FU(2) ^ 0x8000000000000000ull;
    F(2) = frsp(F(2));
    FS(0, F(2) + F(0));
    STFS(R(27) + 1392, 0);
    FS(0, F(5) + F(0));
    STFS(sp + 20, 4);
    STFS(sp + 24, 3);
    STFS(sp + 16, 0);
    BL(0x80848BE8u, fn_800C0750);
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 80;
}

/* 0x80848C10: daLiftScalesStep_c::execute (vtable 0x8096910C + 0x20) */
static void lss_execute(GM_CTX) {
    I2_FN(0x80848C10u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1420);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 1420;
    { ctx->lr = 0x80848C3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + LSS_STATE);
    R(3) = R(30) + LSS_STATE;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80848C50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1224;
    BL(0x80848C58u, fn_800DF890);
    NV_R(31, R(3));
    R(3) = R(30) + 1244;
    BL(0x80848C64u, fn_800DF890);
    R(0) = 0;
    st16(base, (R(30) + AC_ANGLE_Z), R(3));
    LFS(0, R(30) + AC_POS_Z);
    R(4) = sp + 16;
    st16(base, (R(30) + 1200), R(31));
    LFS(1, R(30) + AC_POS_Y);
    st16(base, (R(30) + 1202), R(0));
    LFS(2, R(30) + AC_POS_X);
    st16(base, (R(30) + 1204), R(3));
    STFS(sp + 16, 2);
    st16(base, sp + 12, R(3));
    R(3) = R(30) + 916;
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    LFS(0, R(30) + 1392);
    st16(base, sp + 8, R(31));
    FS(0, F(2) + F(0));
    st16(base, sp + 10, R(0));
    STFS(sp + 16, 0);
    LFS(1, R(30) + 1396);
    BL(0x80848CB8u, fn_800C0750);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80848CE0: not read further (by use): no calls */
static void lss_48ce0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80848CF0: daLiftScalesStep_c::draw (vtable 0x8096910C + 0x2C) */
static void lss_draw(GM_CTX) {
    I2_FN(0x80848CF0u);
    R(3) = R(3) + 916;
    BL(0x80848D04u, fn_800C07B0);
    R(3) = 1;
}

/* 0x80848D20: daLiftScalesStep_c::doDelete (vtable 0x8096910C + 0x14) */
static void lss_doDelete(GM_CTX) {
    I2_FN(0x80848D20u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1418);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 1264;
        BL(0x80848D48u, fn_800DAED0);
        R(0) = 0;
        gm_set_u8(R(31) + 1418, (uint8_t)R(0));
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x80848D70: not read further (by use): calls lss_49060, search__7fBase_cFUi, testFlag__10daPlBase_cFi; fields + 1224, + 1228, + 1232, + 1244, + 1248, + 1252, + 1280, + 1388 */
static void lss_48d70(GM_CTX) {
    I2_FN(0x80848D70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_0_8F78);
    NV_R(30, R(3));
    gm_set_u32(sp + 8, R(0));
    gm_set_u32(sp + 12, R(0));
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 20, R(0));
    gm_set_u8(R(3) + 1416, (uint8_t)R(0));
    gm_set_u32(R(3) + 1388, R(0));
    STFS(R(3) + 1404, 0);
    BL(0x80848DB4u, hle_fn_2_DB8B0);
    NV_R(31, gm_u32(R(30) + 1280));
    NV_R(29, sp + 8);
    NV_R(28, 1);
    NV_R(27, 2);
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        NV_R(25, gm_u32(R(31) + 4));
        R(0) = gm_u8(R(25) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_42 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x2u) != 0) skip_42 = 1;
        }
        if (!skip_42) {
            R(12) = gm_u32(R(25) + 96);
            R(3) = R(25);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80848DF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(26, gm_u8(R(3) + 0));
            NV_R(26, (int8_t)R(26));
            R(0) = R(26) + 0x10000u;
            if (CMPU(R(0), 0xFFFFu) == 0) {
                R(3) = gm_u32(R(30) + 1388);
                R(0) = R(3) + 1;
                gm_set_u32(R(30) + 1388, R(0));
            } else {
                R(3) = gm_u32(R(30) + 1388);
                R(3) = R(3) + 1;
                gm_set_u32(R(30) + 1388, R(3));
                R(0) = gm_u8(R(25) + 908);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                int skip_41 = 0;
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 1388, R(0));
                    R(3) = gm_u32(R(25) + 5408);
                    BL(0x80848E40u, hle_search__7fBase_cFUi);
                    if (CMPS(R(3), 0) == 0) {
                        skip_41 = 1;
                    }
                    if (!skip_41) {
                        R(3) = gm_u32(R(30) + 1388);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(30) + 1388, R(0));
                        skip_41 = 1;
                    }
                }
                if (!skip_41) {
                    R(12) = gm_u32(R(25) + 96);
                    R(3) = R(25);
                    R(12) = gm_u32(R(12) + 968);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80848E6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = gm_u32(R(30) + 1388);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(30) + 1388, R(0));
                    }
                }
                R(3) = R(25);
                R(4) = 28;
                BL(0x80848E8Cu, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int skip_40 = 0;
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(25);
                    R(4) = 31;
                    BL(0x80848EA0u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) == 0) skip_40 = 1;
                }
                if (!skip_40) {
                    R(0) = rotl32(R(26), 2) & 0xFFFFFFFCu;
                    gm_set_u32(R(29) + R(0), R(27));
                } else {
                    R(0) = rotl32(R(26), 2) & 0xFFFFFFFCu;
                    gm_set_u32(R(29) + R(0), R(28));
                }
                if (CMPU(R(26), 0x4u) < 0) {
                    R(3) = R(30) + R(26);
                    gm_set_u8(R(3) + 1412, (uint8_t)R(28));
                }
            }
            R(4) = 1;
        } else {
            R(3) = gm_u32(R(30) + 1388);
            R(4) = 1;
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 1388, R(0));
        }
        if (CMPS(R(4), 0) != 0) {
            LFS(2, R(31) + 36);
            LFS(1, R(30) + 1400);
            LFS(0, R(30) + 1404);
            FS(1, F(2) - F(1));
            gm_set_u8(R(30) + 1416, (uint8_t)R(28));
            FS(0, F(0) + F(1));
            STFS(R(30) + 1404, 0);
        }
        NV_R(31, gm_u32(R(31) + 12));
    }
    R(0) = 2;
    R(4) = R(30);
    R(5) = sp + 8;
    R(3) = 0;
    R(8) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(7) = gm_u32(R(4) + 1372);
        if (CMPS(R(7), 0) == 0) {
            R(6) = gm_u32(R(5) + 0);
            if (CMPS(R(6), 0) != 0) {
                R(3) = R(6) - 1;
                { uint32_t a_ = R(6); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                R(0) = ~(R(3) | R(0));
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (v_ >> 31); }
                R(3) = R(3) + 2;
            }
        }
        if (CMPS(R(7), 0) != 0) {
            R(0) = gm_u32(R(5) + 0);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 1;
            }
        }
        R(0) = gm_u32(R(5) + 0);
        gm_set_u32(R(4) + 1372, R(0));
        R(7) = gm_u32(R(4) + 1376);
        if (CMPS(R(7), 0) == 0) {
            R(6) = gm_u32(R(5) + 4);
            if (CMPS(R(6), 0) != 0) {
                R(3) = R(6) - 1;
                { uint32_t a_ = R(6); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                R(0) = ~(R(3) | R(0));
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (v_ >> 31); }
                R(3) = R(3) + 2;
            }
        }
        if (CMPS(R(7), 0) != 0) {
            R(0) = gm_u32(R(5) + 4);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 1;
            }
        }
        R(0) = gm_u32(R(5) + 4);
        R(8) = R(8) + 1;
        gm_set_u32(R(4) + 1376, R(0));
        R(4) = R(4) + 8;
        R(5) = R(5) + 8;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 2) == 0) {
            R(5) = (int16_t)ld16(base, (R(30) + 1224));
            R(3) = 32;
            R(4) = (int16_t)ld16(base, (R(30) + 1244));
            R(0) = 4;
            R(5) = R(5) + 256;
            st16(base, (R(30) + 1224), R(5));
            R(4) = R(4) + 128;
            st16(base, (R(30) + 1244), R(4));
            st16(base, (R(30) + 1228), R(3));
            st16(base, (R(30) + 1248), R(0));
        } else {
            R(4) = (int16_t)ld16(base, (R(30) + 1224));
            R(0) = 16;
            R(3) = (int16_t)ld16(base, (R(30) + 1244));
            R(4) = R(4) + 128;
            st16(base, (R(30) + 1224), R(4));
            R(3) = R(3) + 64;
            st16(base, (R(30) + 1244), R(3));
            st16(base, (R(30) + 1228), R(0));
            st16(base, (R(30) + 1248), R(0));
        }
        R(3) = 256;
        R(0) = 128;
        st16(base, (R(30) + 1232), R(3));
        st16(base, (R(30) + 1252), R(0));
    }
    R(11) = sp + 64;
}

/* 0x80849060: not read further (by use): no calls */
static void lss_49060(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1412, (uint8_t)R(0));
    gm_set_u8(R(3) + 1413, (uint8_t)R(0));
    gm_set_u8(R(3) + 1414, (uint8_t)R(0));
    gm_set_u8(R(3) + 1415, (uint8_t)R(0));
}

/* 0x80849080: not read further (by use): no calls; fields + 1224, + 1228, + 1232, + 1244, + 1248, + 1252 */
static void lss_49080(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + 1224));
    R(6) = 32;
    R(7) = (int16_t)ld16(base, (R(3) + 1244));
    R(5) = 4;
    R(8) = R(4) + 256;
    R(4) = 256;
    R(7) = R(7) + 128;
    R(0) = 128;
    st16(base, (R(3) + 1224), R(8));
    st16(base, (R(3) + 1244), R(7));
    st16(base, (R(3) + 1228), R(6));
    st16(base, (R(3) + 1248), R(5));
    st16(base, (R(3) + 1232), R(4));
    st16(base, (R(3) + 1252), R(0));
}

/* 0x808490C0: not read further (by use): no calls; fields + 1416 */
static void lss_490c0(GM_CTX) {
    R(5) = R(3) + 1412;
    R(6) = R(3) + 1416;
    R(4) = 0;
    for (;;) {
        R(0) = gm_u8(R(5) + 0);
        R(5) = R(5) + 1;
        cr_cmp_u(ctx, 0, R(5), R(6));
        R(4) = R(4) | R(0);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u8(R(3) + 1416);
    R(3) = R(4) | R(0);
}

/* 0x808490F0: daLiftScalesStep_c::initializeState_Hold (its StateID's, sinit) */
static void lss_initializeState_Hold(GM_CTX) {
    return;
}

/* 0x80849100: daLiftScalesStep_c::finalizeState_Hold (its StateID's, sinit) */
static void lss_finalizeState_Hold(GM_CTX) {
    return;
}

/* 0x80849110: daLiftScalesStep_c::executeState_Hold (its StateID's, sinit) */
static void lss_executeState_Hold(GM_CTX) {
    return;
}

/* 0x80849120: daLiftScalesStep_c::initializeState_Release (its StateID's, sinit) */
static void lss_initializeState_Release(GM_CTX) {
    R(4) = LSS_RO_8F60;
    LFS(2, R(4) + 24);
    LFS(1, R(4) + 64);
    LFS(0, R(4) + 68);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + 252, 2);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x80849160: daLiftScalesStep_c::finalizeState_Release (its StateID's, sinit) */
static void lss_finalizeState_Release(GM_CTX) {
    return;
}

/* 0x80849170: daLiftScalesStep_c::executeState_Release (its StateID's, sinit) */
static void lss_executeState_Release(GM_CTX) {
    I2_FN(0x80849170u);
    NV_R(31, R(3));
    BL(0x80849188u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80849190u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    R(4) = 0;
    BL(0x8084919Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
}

/* 0x808491B0: daLiftScalesStep_c::initializeState_NoDisp (its StateID's, sinit) */
static void lss_initializeState_NoDisp(GM_CTX) {
    I2_FN(0x808491B0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1264;
    BL(0x808491CCu, fn_800DAED0);
    R(3) = R(31);
    BL(0x808491D4u, hle_fn_2_DB8B0);
}

/* 0x808491F0: daLiftScalesStep_c::finalizeState_NoDisp (its StateID's, sinit) */
static void lss_finalizeState_NoDisp(GM_CTX) {
    return;
}

/* 0x80849200: daLiftScalesStep_c::executeState_NoDisp (its StateID's, sinit) */
static void lss_executeState_NoDisp(GM_CTX) {
    return;
}

/* 0x80849210: daLiftScalesStep_c::initializeState_Disp (its StateID's, sinit) */
static void lss_initializeState_Disp(GM_CTX) {
    I2_FN(0x80849210u);
    NV_R(31, R(3));
    R(3) = R(3) + 1264;
    BL(0x8084922Cu, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(31);
    BL(0x80849234u, hle_fn_2_DB8B0);
}

/* 0x80849250: daLiftScalesStep_c::finalizeState_Disp (its StateID's, sinit) */
static void lss_finalizeState_Disp(GM_CTX) {
    return;
}

/* 0x80849260: daLiftScalesStep_c::executeState_Disp (its StateID's, sinit) */
static void lss_executeState_Disp(GM_CTX) {
    I2_FN(0x80849260u);
    NV_R(31, R(3));
    BL(0x80849278u, hle_fn_2_DB5C0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 1264;
    st16(base, (R(31) + 1328), R(0));
    R(12) = gm_u32(R(31) + 1264);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80849294u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808492B0: daLiftScalesStep_c::dtor (vtable 0x8096910C + 0x48) */
static void lss_dtor(GM_CTX) {
    I2_FN(0x808492B0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x5C8u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x808492F4u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(0) = a_ + 0x58Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80849310u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x4F0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80849320u, __dt__13BasicColliderFv_800DAE00);
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x394u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 32;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 3;
        BL(0x80849340u, __destroy_arr_802DCA98);
        R(3) = R(31);
        R(4) = -1;
        BL(0x8084934Cu, __dt__16dHeapAllocator_cFv_80069060);
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x80849358u, hle___dt__13dStageActor_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80849368u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80849390: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void lss_stateFct_build(GM_CTX) {
    I2_FN(0x80849390u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808493C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x808493F0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void lss_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80849400: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void lss_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80849420: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void lss_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80849440: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void lss_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80849460: not read further (by use): no calls */
static void lss_49460(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80849470: not read further (by use): no calls */
static void lss_49470(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80849480: not read further (by use): no calls */
static void lss_49480(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80849490: not read further (by use): no calls */
static void lss_49490(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808494A0: not read further (by use): no calls */
static void lss_494a0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808494B0: not read further (by use): no calls */
static void lss_494b0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808494C0: not read further (by use): no calls */
static void lss_494c0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80849560: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lss_sinit(GM_CTX) {
    I2_FN(0x80849560u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, LSS_PROFILE);
    R(3) = R(29) + 496;
    NV_R(27, gm_u32(R(29) + 496));
    R(6) = R(29) + 508;
    R(5) = R(29) + 520;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LSS_BSS_BA80);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 640;
    R(10) = gm_u32(R(29) + 508);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 520);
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
    BL(0x808495E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, LSS_DATA_9410);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80850000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 26464;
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
    BL(0x8084964Cu, __register_global_object_8076D820);
    R(3) = R(29) + 532;
    R(6) = R(29) + 544;
    R(5) = R(29) + 556;
    NV_R(27, gm_u32(R(29) + 532));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 676;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 544);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 556);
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
    BL(0x808496ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 26464;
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
    BL(0x80849708u, __register_global_object_8076D820);
    R(3) = R(29) + 568;
    R(6) = R(29) + 580;
    R(5) = R(29) + 592;
    NV_R(27, gm_u32(R(29) + 568));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 712;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 580);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 592);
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
    BL(0x80849768u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 26464;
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
    BL(0x808497C4u, __register_global_object_8076D820);
    R(3) = R(29) + 604;
    R(6) = R(29) + 616;
    R(5) = R(29) + 628;
    NV_R(27, gm_u32(R(29) + 604));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 748;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 616);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 628);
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
    BL(0x80849824u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 26464;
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
    BL(0x80849880u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x80849990: the profile's build (AC_LIFT_SEESAW): new daLiftSeesaw_c, its constructor inlined (the vtable 0x80969490) */
static void li_build(GM_CTX) {
    I2_FN(0x80849990u);
    R(3) = 1192;
    BL(0x808499A8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808499B8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = LI_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808499CCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x808499DCu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1072;
        BL(0x808499E4u, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(31);
}

/* 0x80849A00: daLiftSeesaw_c::create (vtable 0x80969490 + 0x8) */
static void li_create(GM_CTX) {
    I2_FN(0x80849A00u);
    gptr sp = gm_frame_sp;
    NV_R(31, LI_RO_8FA8);
    NV_R(29, R(3));
    BL(0x80849A28u, hle_fn_2_DC490);
    NV_R(30, gm_u32(R(29) + FB_PARAM));
    R(3) = R(31) + 32;
    LFS(1, R(31) + 56);
    R(0) = rotl32(R(30), 30) & 0x3Cu;
    R(4) = R(30) & 0xFu;
    CR0(ctx, R(4));
    R(0) = gm_u32(R(3) + R(0));
    gm_set_u32(R(29) + 1184, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        { uint32_t ea_ = (R(31) + 96); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(31) + 60);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(1, F(0) * F(1));
    }
    LFS(0, R(31) + 56);
    R(0) = 0;
    LFS(6, R(31) + 64);
    R(8) = 0x80430000u;
    FS(3, F(0) * F(1));
    LFS(5, R(31) + 68);
    FS(2, F(6) * F(1));
    LFS(0, R(31) + 72);
    LFS(1, R(31) + 76);
    R(4) = R(29);
    FS(4, F(6) * F(3));
    STFS(R(29) + AC_SCALE_X, 2);
    FU(2) = FU(1);
    LFS(3, R(31) + 80);
    STFS(R(29) + AC_SCALE_Y, 6);
    R(3) = R(29) + 1072;
    FS(4, F(0) + F(4));
    STFS(R(29) + AC_SCALE_Z, 5);
    R(5) = 0;
    R(6) = 1;
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    R(7) = 0;
    R(0) = gm_u8(D_80429D28);
    FU(5) = FU(4) ^ 0x8000000000000000ull;
    gm_set_u8(R(29) + 1146, (uint8_t)R(0));
    BL(0x80849AD0u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = rotl32(R(30), 4) & 0x1u;
    CR0(ctx, R(3));
    R(0) = 1;
    gm_set_u8(R(29) + 1138, (uint8_t)R(0));
    gm_set_u32(R(29) + 1180, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LI_SID_NODISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80849B00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LI_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80849B20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = 0x80430000u;
    LFS(3, R(31) + 76);
    LFS(1, R(31) + 84);
    R(3) = 1;
    LFS(2, F_80);
    LFS(0, R(31) + 88);
    FS(1, F(1) + F(2));
    STFS(R(29) + 800, 3);
    FS(0, F(0) + F(2));
    STFS(R(29) + 804, 3);
    STFS(R(29) + 832, 1);
    STFS(R(29) + 836, 0);
}

/* 0x80849B70: daLiftSeesaw_c::execute (vtable 0x80969490 + 0x20) */
static void li_execute(GM_CTX) {
    I2_FN(0x80849B70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80849B98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 1072;
    st16(base, (R(31) + 1136), R(0));
    R(12) = gm_u32(R(31) + 1072);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80849BB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80849BC0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80849BE0: daLiftSeesaw_c::draw (vtable 0x80969490 + 0x2C) */
static void li_draw(GM_CTX) {
    I2_FN(0x80849BE0u);
    R(12) = R(3) + 1168;
    BL(0x80849BF4u, __ptmf_scall_802DCBFC);
    R(3) = 1;
}

/* 0x80849C10: daLiftSeesaw_c::doDelete (vtable 0x80969490 + 0x14) */
static void li_doDelete(GM_CTX) {
    I2_FN(0x80849C10u);
    R(3) = R(3) + 1072;
    BL(0x80849C24u, fn_800DAED0);
    R(3) = 1;
}

/* 0x80849C40: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void li_createModel_9c40(GM_CTX) {
    I2_FN(0x80849C40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80849C74u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = LI_DATA_9454;
    R(4) = R(31) - 27544;
    R(3) = R(3) + 4;
    BL(0x80849C94u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) - 27544;
    BL(0x80849CA4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80849CC4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 976;
    BL(0x80849CCCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80849CF0: not read further (by use): no calls; fields + 172, + 1088 */
static void li_49cf0(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = 0x80940000u;
    LFS(3, F_16);
    R(6) = 0;
    R(7) = gm_u32(R(3) + 1088);
    R(5) = 0;
    LFS(2, F_73);
    for (;;) {
        if (CMPS(R(7), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(7) + 4);
        R(0) = gm_u8(R(4) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_44 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x2u) != 0) skip_44 = 1;
        }
        if (!skip_44) {
            LFS(1, R(3) + 172);
            R(0) = 0;
            LFS(0, R(4) + 172);
            FS(0, F(1) - F(0));
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            cr_fcmp(ctx, 0, F(0), F(3));
            int skip_43 = 0;
            if (CR_BIT(ctx, 1)) {
                if (wm_fle(GM_PASS, 0, 2)) {
                    R(0) = 1;
                    skip_43 = 1;
                }
            }
            if (!skip_43) {
                cr_fcmp(ctx, 0, F(0), F(2));
                if (CR_BIT(ctx, 1)) {
                    R(0) = 2;
                }
            }
            LFS(1, R(4) + 172);
            LFS(0, R(3) + 172);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = (uint32_t)-(int32_t)R(0);
            }
            R(5) = R(5) + R(0);
            R(6) = 1;
        }
        R(7) = gm_u32(R(7) + 12);
    }
    if (CMPS(R(6), 0) != 0) {
        if (CMPS(R(5), -2) < 0) {
            R(5) = -2;
        }
        if (CMPS(R(5), 2) > 0) {
            R(5) = 2;
        }
        if (CMPS(R(5), 0) == 0) {
            R(6) = 0;
        }
        R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
        R(0) = (int8_t)R(0);
        R(0) = (uint32_t)-(int32_t)R(0);
        gm_set_u8(R(3) + 1188, (uint8_t)R(0));
    }
    R(3) = R(6);
}

/* 0x80849DE0: daLiftSeesaw_c::initializeState_NoDisp (its StateID's, sinit) */
static void li_initializeState_NoDisp(GM_CTX) {
    R(5) = 0x80970000u;
    { uint32_t ea_ = R(5) - 27532; R(4) = ld32(base, ea_); R(5) = ea_; }
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(3) + 1172, R(0));
    gm_set_u32(R(3) + 1168, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(3) + 1176, R(0));
    R(3) = R(3) + 1072;
    fn_800DAED0(ctx, base); return;
}

/* 0x80849E10: daLiftSeesaw_c::finalizeState_NoDisp (its StateID's, sinit) */
static void li_finalizeState_NoDisp(GM_CTX) {
    return;
}

/* 0x80849E20: daLiftSeesaw_c::executeState_NoDisp (its StateID's, sinit) */
static void li_executeState_NoDisp(GM_CTX) {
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
    R(4) = LI_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80849E60: (empty; no StateID or vtable here refers to it) (by use) */
static void li_noop_49e60(GM_CTX) {
    return;
}

/* 0x80849E70: daLiftSeesaw_c::initializeState_Move (its StateID's, sinit) */
static void li_initializeState_Move(GM_CTX) {
    I2_FN(0x80849E70u);
    R(5) = 0x80970000u;
    NV_R(31, R(3));
    { uint32_t ea_ = R(5) - 27520; R(4) = ld32(base, ea_); R(5) = ea_; }
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(3) + 1172, R(0));
    gm_set_u32(R(3) + 1168, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(3) + 1176, R(0));
    R(3) = R(3) + 1072;
    BL(0x80849EA8u, addToList__13BasicColliderFv_800DAE80);
    R(0) = 0;
    gm_set_u8(R(31) + 1189, (uint8_t)R(0));
    gm_set_u8(R(31) + 1188, (uint8_t)R(0));
}

/* 0x80849ED0: daLiftSeesaw_c::finalizeState_Move (its StateID's, sinit) */
static void li_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80849EE0: daLiftSeesaw_c::executeState_Move (its StateID's, sinit) */
static void li_executeState_Move(GM_CTX) {
    I2_FN(0x80849EE0u);
    NV_R(31, R(3));
    NV_R(30, gm_u8(R(3) + 1189));
    R(0) = gm_u8(R(3) + 1188);
    NV_R(30, (int8_t)R(30));
    R(0) = (int8_t)R(0);
    NV_R(30, R(30) + R(0));
    if (CMPS(R(30), -127) < 0) {
        NV_R(30, -127);
    } else {
        if (CMPS(R(30), 127) > 0) {
            NV_R(30, 127);
        }
    }
    NV_R(29, (int16_t)ld16(base, (R(3) + 260)));
    R(3) = gm_u32(R(3) + 1184);
    NV_R(29, R(29) + R(30));
    if (CMPS(R(29), R(3)) > 0) {
        { int32_t v_ = (int32_t)R(30); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        NV_R(29, R(3));
        NV_R(30, (uint32_t)-(int32_t)R(0));
    } else {
        R(3) = (uint32_t)-(int32_t)R(3);
        if (CMPS(R(29), R(3)) < 0) {
            { int32_t v_ = (int32_t)R(30); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
            NV_R(29, R(3));
            NV_R(30, (uint32_t)-(int32_t)R(0));
        }
    }
    R(3) = R(31);
    BL(0x80849F70u, hle_fn_2_DC540);
    if (CMPS(R(3), 0) == 0) {
        R(0) = R(29) + 1023;
        cr_cmp_u(ctx, 0, R(0), 0x7FEu);
        int skip_45 = 0;
        if (CR_BIT(ctx, 1)) {
            skip_45 = 1;
        }
        int skip_47 = 0;
        if (!skip_45) {
            R(0) = R(30) + 15;
            R(3) = 0;
            if (CMPU(R(0), 0xEu) <= 0) {
                NV_R(30, -16);
                skip_47 = 1;
            }
            if (!skip_47) {
                if (CMPU(R(30), 0xFu) > 0) {
                    skip_47 = 1;
                }
                if (!skip_47) {
                    NV_R(30, 16);
                    skip_47 = 1;
                }
            }
        }
        if (!skip_47) {
            if (CMPS(R(29), 0) < 0) {
                if (CMPS(R(30), 0) < 0) {
                    R(3) = 2;
                    skip_47 = 1;
                }
                if (!skip_47) {
                    R(3) = 1;
                    skip_47 = 1;
                }
            }
            if (!skip_47) {
                R(0) = (uint32_t)-(int32_t)R(30);
                R(0) = R(0) & ~R(30);
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (v_ >> 31); }
                R(3) = R(3) - 1;
            }
        }
        gm_set_u8(R(31) + 1188, (uint8_t)R(3));
    }
    R(0) = gm_u32(R(31) + 1180);
    gm_set_u8(R(31) + 1189, (uint8_t)R(30));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    st16(base, (R(31) + AC_ANGLE_Z), R(29));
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
            R(4) = LI_SID_NODISP;
            ctx->ctr = R(12);
            { ctx->lr = 0x8084A038u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8084A060: (empty; no StateID or vtable here refers to it) (by use) */
static void li_noop_4a060(GM_CTX) {
    return;
}

/* 0x8084A070: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180, + 260, + 1008 (by use) */
static void li_calcModel_a070(GM_CTX) {
    I2_FN(0x8084A070u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(3) + 124;
    BL(0x8084A098u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8084A0ACu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x8084A0B8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8084A0C4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x8084A0D0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084A0E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8084A100: daLiftSeesaw_c::dtor (vtable 0x80969490 + 0x48) */
static void li_dtor(GM_CTX) {
    I2_FN(0x8084A100u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8084A134u, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x8084A140u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x8084A14Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8084A158u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8084A168u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8084A190: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void li_sinit(GM_CTX) {
    I2_FN(0x8084A190u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, LI_PROFILE);
    R(3) = R(29) + 296;
    NV_R(27, gm_u32(R(29) + 296));
    R(6) = R(29) + 308;
    R(5) = R(29) + 320;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LI_BSS_BB80);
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
    BL(0x8084A214u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, LI_DATA_95F8);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80850000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 23728;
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
    BL(0x8084A27Cu, __register_global_object_8076D820);
    R(3) = R(29) + 332;
    R(6) = R(29) + 344;
    R(5) = R(29) + 356;
    NV_R(27, gm_u32(R(29) + 332));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 400;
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
    BL(0x8084A2DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 23728;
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
    BL(0x8084A338u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x8084A4D0: the profile's build (AC_LIFT_SLIDE_KINOKO): new daLiftSlideKinoko_c, its constructor inlined (the vtable 0x809696A0) */
static void lsk_build(GM_CTX) {
    I2_FN(0x8084A4D0u);
    R(3) = 1832;
    BL(0x8084A4F0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8084A500u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 980;
        R(4) = LSK_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8084A514u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1008, R(31));
        R(3) = R(30) + 1012;
        BL(0x8084A524u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1076;
        BL(0x8084A52Cu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1140);
        R(3) = R(29);
        BL(0x8084A538u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 28, R(31));
        R(3) = R(29) + 32;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x8084A55Cu, __construct_array_802DC9A0);
        R(3) = R(30) + 1468;
        R(6) = 96;
        R(4) = STANDONTOPCOLLIDER___CT;
        R(5) = D_807D6860;
        R(7) = 3;
        BL(0x8084A57Cu, __construct_array_802DC9A0);
    }
    R(3) = R(30);
}

/* 0x8084A5A0: daLiftSlideKinoko_c::create (vtable 0x809696A0 + 0x8) */
static void lsk_create(GM_CTX) {
    I2_FN(0x8084A5A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(5) = gm_u32(R(3) + FB_PARAM);
    NV_R(29, LSK_RO_9018);
    R(0) = 0x43300000u;
    R(4) = R(5) & 0xFu;
    LFS(8, R(29) + 40);
    R(4) = R(4) + 4;
    gm_set_u32(sp + 36, R(4));
    LFS(1, R(29) + 48);
    R(4) = R(29) + 32;
    gm_set_u32(sp + 32, R(0));
    R(0) = rotl32(R(5), 26) & 0x4u;
    { uint32_t ea_ = (R(29) + 72); FU(5) = ld64(base, ea_); }
    FU(2) = FU(1);
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FU(4) = FU(1);
    LFS(3, R(29) + 44);
    NV_R(27, R(3));
    FS(31, F(0) - F(5));
    LFS(0, R(4) + R(0));
    FU(5) = FU(1);
    LFS(7, R(3) + 176);
    NV_R(28, R(3) + 1468);
    FS(31, F(31) * F(3));
    STFS(R(3) + 220, 8);
    R(4) = R(27);
    R(5) = 0;
    R(6) = 1;
    FS(6, F(7) - F(31));
    FU(3) = FU(31);
    STFS(R(3) + 224, 8);
    R(7) = 0;
    STFS(R(3) + 228, 8);
    STFS(R(3) + 1800, 7);
    STFS(R(3) + 176, 6);
    STFS(R(3) + 1804, 0);
    STFS(R(3) + 1820, 31);
    R(3) = R(28);
    BL(0x8084A658u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = 384;
    NV_R(30, 10);
    R(0) = R(0) | 0xC00u;
    gm_set_u8(R(28) + 71, (uint8_t)R(30));
    R(3) = R(28);
    gm_set_u32(R(28) + 60, R(0));
    BL(0x8084A674u, addToList__13BasicColliderFv_800DAE80);
    LFS(1, R(29) + 48);
    R(4) = R(27);
    LFS(4, R(29) + 52);
    R(3) = R(28) + 96;
    FU(2) = FU(1);
    R(5) = -8192;
    FU(3) = FU(1);
    R(6) = 1;
    FU(5) = FU(1);
    R(7) = 0;
    BL(0x8084A6A0u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = 256;
    gm_set_u8(R(28) + 167, (uint8_t)R(30));
    R(0) = R(0) | 0x800u;
    R(3) = R(28) + 96;
    gm_set_u32(R(28) + 156, R(0));
    BL(0x8084A6B8u, addToList__13BasicColliderFv_800DAE80);
    LFS(1, R(29) + 48);
    R(4) = R(27);
    LFS(5, R(29) + 56);
    R(3) = R(28) + 192;
    FU(2) = FU(1);
    R(5) = 8192;
    FU(3) = FU(1);
    R(6) = 1;
    FU(4) = FU(1);
    R(7) = 0;
    BL(0x8084A6E4u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    NV_R(31, 128);
    gm_set_u8(R(28) + 263, (uint8_t)R(30));
    R(0) = R(31) | 0x400u;
    R(3) = R(28) + 192;
    gm_set_u32(R(28) + 252, R(0));
    BL(0x8084A6FCu, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(27);
    BL(0x8084A704u, hle_fn_2_DD610);
    R(3) = R(27);
    BL(0x8084A70Cu, hle_fn_2_DD9D0);
    gm_set_u32(sp + 8, R(31));
    R(3) = R(27) + 1448;
    R(4) = 64;
    R(5) = 32;
    R(6) = 2;
    R(7) = 2048;
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    BL(0x8084A734u, fn_800DF860);
    LFS(1, R(29) + 64);
    R(0) = 0;
    LFS(0, R(27) + 1808);
    R(4) = 2;
    LFS(3, R(29) + 48);
    R(3) = R(27) + 1140;
    FS(1, F(1) + F(0));
    LFS(0, R(29) + 68);
    LFS(2, R(29) + 60);
    STFS(sp + 16, 3);
    FS(0, F(1) * F(0));
    FS(1, F(31) - F(2));
    STFS(sp + 24, 3);
    FU(0) = fctiw_bits(F(0), 1);
    STFS(sp + 20, 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    R(5) = gm_u32(sp + 44);
    gm_set_u32(R(27) + 1440, R(5));
    STFS(R(27) + 1388, 3);
    STFS(R(27) + 1392, 1);
    STFS(R(27) + 1396, 3);
    gm_set_u32(R(27) + 1444, R(4));
    st16(base, (R(27) + 1424), R(0));
    st16(base, (R(27) + 1426), R(0));
    st16(base, (R(27) + 1428), R(0));
    BL(0x8084A79Cu, fn_800C06C0);
    LFS(0, R(29) + 64);
    R(3) = R(27);
    LFS(3, R(29) + 40);
    FS(4, F(31) - F(0));
    LFS(2, R(27) + 172);
    LFS(1, R(27) + 176);
    LFS(0, R(27) + 180);
    STFS(R(27) + 1768, 3);
    STFS(R(27) + 1772, 3);
    STFS(R(27) + 1776, 3);
    STFS(R(27) + 1756, 2);
    STFS(R(27) + 1760, 1);
    STFS(R(27) + 1764, 0);
    STFS(R(27) + 1796, 4);
    BL(0x8084A7D8u, hle_fn_2_DD530);
    R(3) = R(27);
    BL(0x8084A7E0u, hle_fn_2_DD3F0);
    R(3) = R(27);
    BL(0x8084A7E8u, hle_fn_2_DD430);
    LFS(2, R(27) + 1808);
    R(3) = R(27) + 1140;
    LFS(1, R(29) + 68);
    R(4) = R(27) + 172;
    LFS(0, R(29) + 64);
    FS(3, F(2) * F(1));
    FS(1, F(0) + F(2));
    STFS(R(27) + 1432, 3);
    BL(0x8084A80Cu, fn_800C0750);
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 80;
}

/* 0x8084A830: daLiftSlideKinoko_c::execute (vtable 0x809696A0 + 0x20) */
static void lsk_execute(GM_CTX) {
    I2_FN(0x8084A830u);
    gptr sp = gm_frame_sp;
    NV_R(31, LSK_RO_9018);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8084A868u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x8084A870u, hle_fn_2_DDC20);
    R(3) = R(29);
    BL(0x8084A878u, hle_fn_2_DD3F0);
    R(3) = R(29);
    BL(0x8084A880u, hle_fn_2_DD430);
    NV_R(30, R(29) + 1468);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084A898u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30) + 96;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084A8ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 192);
    R(3) = R(30) + 192;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084A8C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = 16;
    R(3) = 128;
    R(4) = 1;
    R(0) = 32;
    st16(base, (R(29) + 1462), R(3));
    R(3) = R(29) + 1448;
    st16(base, (R(29) + 1452), R(5));
    st16(base, (R(29) + 1454), R(4));
    st16(base, (R(29) + 1458), R(0));
    st16(base, (R(29) + 1460), R(5));
    BL(0x8084A8ECu, fn_800DF890);
    LFS(3, R(29) + 1808);
    R(0) = 0;
    LFS(0, R(31) + 64);
    R(4) = sp + 16;
    LFS(2, R(31) + 68);
    FS(1, F(0) + F(3));
    LFS(0, R(31) + 80);
    FS(2, F(3) * F(2));
    LFS(4, R(29) + AC_POS_X);
    st16(base, (R(29) + 1424), R(3));
    FS(0, F(0) * F(1));
    st16(base, sp + 8, R(3));
    R(3) = R(29) + 1140;
    LFS(3, R(29) + AC_POS_Z);
    FS(0, F(4) - F(0));
    st16(base, (R(29) + 1426), R(0));
    LFS(4, R(29) + AC_POS_Y);
    st16(base, (R(29) + 1428), R(0));
    STFS(R(29) + 1432, 2);
    st16(base, sp + 10, R(0));
    st16(base, sp + 12, R(0));
    STFS(sp + 20, 4);
    STFS(sp + 24, 3);
    STFS(sp + 16, 0);
    BL(0x8084A950u, fn_800C0750);
    R(3) = R(29);
    R(4) = 0;
    BL(0x8084A95Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x8084A980: daLiftSlideKinoko_c::draw (vtable 0x809696A0 + 0x2C) */
static void lsk_draw(GM_CTX) {
    I2_FN(0x8084A980u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = R(3) + 1140;
    BL(0x8084A9A0u, fn_800C07B0);
    LFS(0, R(30) + 1764);
    NV_R(31, 0);
    LFS(1, R(30) + 1760);
    R(3) = sp + 40;
    LFS(2, R(30) + 1756);
    R(4) = sp + 32;
    STFS(sp + 40, 2);
    R(5) = 1;
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    st16(base, sp + 32, R(31));
    st16(base, sp + 34, R(31));
    st16(base, sp + 36, R(31));
    BL(0x8084A9D8u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(30) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x8084A9ECu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 34);
    R(3) = R(30) + 124;
    st16(base, sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x8084AA00u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 32);
    R(3) = R(30) + 124;
    st16(base, sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x8084AA14u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 36);
    R(3) = R(30) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x8084AA28u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1012;
    R(4) = R(30) + 124;
    BL(0x8084AA34u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1012;
    R(4) = R(30) + 1768;
    BL(0x8084AA40u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1012;
    R(4) = 0;
    BL(0x8084AA4Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1012);
    R(3) = R(30) + 1012;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084AA60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + AC_POS_X);
    R(3) = 0x80940000u;
    STFS(sp + 40, 0);
    R(4) = sp + 32;
    LFS(0, F_24);
    R(3) = sp + 40;
    LFS(1, R(30) + AC_POS_Y);
    R(5) = 1;
    STFS(sp + 44, 1);
    LFS(1, R(30) + AC_POS_Z);
    STFS(sp + 48, 1);
    LFS(1, R(30) + 1800);
    FS(0, F(1) - F(0));
    st16(base, sp + 32, R(31));
    STFS(sp + 44, 0);
    st16(base, sp + 34, R(31));
    st16(base, sp + 36, R(31));
    BL(0x8084AAA8u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(30) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x8084AABCu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 34);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8084AAD0u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 32);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8084AAE4u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 36);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8084AAF8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1076;
    R(4) = R(30) + 124;
    BL(0x8084AB04u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1076;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x8084AB10u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1076;
    R(4) = 0;
    BL(0x8084AB1Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1076);
    R(3) = R(30) + 1076;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084AB30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x8084AB50: daLiftSlideKinoko_c::doDelete (vtable 0x809696A0 + 0x14) */
static void lsk_doDelete(GM_CTX) {
    I2_FN(0x8084AB50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1468);
    R(3) = R(31);
    BL(0x8084AB6Cu, fn_800DAED0);
    R(3) = R(31) + 96;
    BL(0x8084AB74u, fn_800DAED0);
    R(3) = R(31) + 192;
    BL(0x8084AB7Cu, fn_800DAED0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8084ABA0: not read further (by use): no calls; fields + 176, + 1796 */
static void lsk_4aba0(GM_CTX) {
    LFS(4, R(3) + 1796);
    R(4) = LSK_RO_9018;
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(4) + 60);
    LFS(1, R(4) + 68);
    LFS(0, R(4) + 80);
    FS(3, F(3) + F(2));
    FS(1, F(4) * F(1));
    FS(2, F(0) * F(4));
    LFS(0, R(4) + 40);
    FS(0, F(1) - F(0));
    FS(2, F(3) + F(2));
    STFS(R(3) + 1772, 0);
    STFS(R(3) + 1760, 2);
}

/* 0x8084ABE0: not read further (by use): calls __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl, fn_8025C420, fn_8023CC90, GXInitTexObjWrapMode_801C7100, fn_8025C470, PSMTXScale_801C0C60 ..; fields + 1016, + 1772 */
static void lsk_4abe0(GM_CTX) {
    I2_FN(0x8084ABE0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + 1016));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084AC30u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
    BL(0x8084AC5Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 72;
    R(4) = 0;
    BL(0x8084AC68u, hle_fn_8025C420);
    gm_set_u32(sp + 16, R(3));
    R(3) = sp + 16;
    R(4) = 0;
    BL(0x8084AC78u, hle_fn_8023CC90);
    R(4) = 1;
    R(5) = 1;
    BL(0x8084AC84u, GXInitTexObjWrapMode_801C7100);
    R(3) = sp + 72;
    R(4) = 0;
    BL(0x8084AC90u, hle_fn_8025C470);
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80940000u;
    LFS(1, F_1_9040);
    R(3) = sp + 24;
    LFS(2, R(29) + 1772);
    FU(3) = FU(1);
    BL(0x8084ACACu, PSMTXScale_801C0C60);
    R(3) = sp + 12;
    R(5) = sp + 24;
    R(4) = 0;
    BL(0x8084ACBCu, hle_fn_8023CFA0);
}

/* 0x8084ACE0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void lsk_createModel_ace0(GM_CTX) {
    I2_FN(0x8084ACE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, LSK_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 980;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8084AD1Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 40;
    R(3) = R(3) + 4;
    BL(0x8084AD34u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1008, R(3));
    R(3) = R(30) + 1008;
    R(4) = R(31) + 64;
    BL(0x8084AD44u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1012;
    R(4) = sp + 12;
    R(5) = R(30) + 980;
    R(6) = 37;
    R(7) = 1;
    R(8) = 0;
    BL(0x8084AD64u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1012;
    BL(0x8084AD6Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1008;
    R(4) = R(31) + 88;
    BL(0x8084AD78u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1076;
    R(4) = sp + 8;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8084AD98u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1076;
    BL(0x8084ADA0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 980;
    BL(0x8084ADA8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8084ADC0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf, lsk_4b0a0; fields + 4, + 916, + 1824, + 1826 */
static void lsk_4adc0(GM_CTX) {
    I2_FN(0x8084ADC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, LSK_BSS_BC00);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(5) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(5) + 174;
    }
    R(4) = 0x2F150000u;
    R(0) = R(4) - 26365;
    R(0) = (((uint64_t)R(0) * R(5)) >> 32);
    R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
    R(0) = ((int32_t)R(0) * 348);
    NV_R(29, R(5) - R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 174);
    int skip_48 = 0;
    if (!CR_BIT(ctx, 0)) {
        if (CMPS(R(29), 286) < 0) {
            if (CMPS(R(29), 254) >= 0) {
                R(0) = R(29) - 254;
                R(4) = -32768;
                st16(base, (R(3) + 1824), R(4));
                R(0) = rotl32(R(0), 11) & 0xF800u;
                R(4) = sp + 8;
                st16(base, (R(3) + 1826), R(0));
                st16(base, sp + 8, R(0));
                { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                R(3) = 0x80940000u;
                LFS(0, F_0_00390625_9070);
                FS(1, F(0) * F(1));
                BL(0x8084AFDCu, hle_SinFIdx__Q24nw4r4mathFf);
                { uint32_t a_ = R(29); R(0) = 0x11Eu - a_; ctx->xer_ca = 0x11Eu >= a_; }
                gm_set_u8(R(30) + 1828, (uint8_t)R(0));
                R(3) = R(30) + 916;
                R(4) = R(31) + 144;
                R(12) = gm_u32(R(30) + 916);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8084AFFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = ld16(base, (R(30) + 1824));
                R(3) = R(30);
                BL(0x8084B008u, hle_fn_2_DD8F0);
                STFS(R(30) + 1808, 1);
                return;
            }
            { uint32_t a_ = R(29); R(0) = 0xFEu - a_; ctx->xer_ca = 0xFEu >= a_; }
            R(4) = -32768;
            st16(base, (R(3) + 1824), R(4));
            R(4) = R(31) + 80;
            gm_set_u8(R(3) + 1828, (uint8_t)R(0));
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8084AF98u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = ld16(base, (R(30) + 1824));
            R(3) = R(30);
            BL(0x8084AFA4u, hle_fn_2_DD8F0);
            STFS(R(30) + 1808, 1);
            return;
        }
        if (CMPS(R(29), 302) >= 0) {
            skip_48 = 1;
        }
        if (!skip_48) {
            { uint32_t a_ = R(29); R(0) = 0x12Eu - a_; ctx->xer_ca = 0x12Eu >= a_; }
            R(4) = -32768;
            st16(base, (R(3) + 1824), R(4));
            R(4) = R(31) + 208;
            gm_set_u8(R(3) + 1828, (uint8_t)R(0));
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8084B034u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = ld16(base, (R(30) + 1824));
            R(3) = R(30);
            BL(0x8084B040u, hle_fn_2_DD8F0);
            STFS(R(30) + 1808, 1);
            return;
        }
    }
    if (!skip_48) {
        if (CMPS(R(29), 112) < 0) {
            if (CMPS(R(29), 80) >= 0) {
                R(0) = R(29) - 80;
                R(4) = 0;
                st16(base, (R(3) + 1824), R(4));
                R(0) = rotl32(R(0), 11) & 0xF800u;
                R(4) = sp + 10;
                st16(base, (R(3) + 1826), R(0));
                st16(base, sp + 10, R(0));
                { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                R(3) = 0x80940000u;
                LFS(0, F_0_00390625_9070);
                FS(1, F(0) * F(1));
                BL(0x8084AECCu, hle_SinFIdx__Q24nw4r4mathFf);
                { uint32_t a_ = R(29); R(0) = 0x70u - a_; ctx->xer_ca = 0x70u >= a_; }
                gm_set_u8(R(30) + 1828, (uint8_t)R(0));
                R(3) = R(30) + 916;
                R(4) = R(31) + 400;
                R(12) = gm_u32(R(30) + 916);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8084AEECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = ld16(base, (R(30) + 1824));
                R(3) = R(30);
                BL(0x8084AEF8u, hle_fn_2_DD8F0);
                STFS(R(30) + 1808, 1);
                return;
            }
            if (CMPS(R(29), 0) >= 0) {
                { uint32_t a_ = R(29); R(0) = 0x50u - a_; ctx->xer_ca = 0x50u >= a_; }
                R(4) = 0;
                st16(base, (R(3) + 1824), R(4));
                R(4) = R(31) + 336;
                gm_set_u8(R(3) + 1828, (uint8_t)R(0));
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8084AE88u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = ld16(base, (R(30) + 1824));
                R(3) = R(30);
                BL(0x8084AE94u, hle_fn_2_DD8F0);
                STFS(R(30) + 1808, 1);
                return;
            }
            skip_48 = 1;
        }
        if (!skip_48) {
            if (CMPS(R(29), 128) >= 0) {
                R(4) = R(29) - 128;
                { uint32_t a_ = R(29); R(0) = 0xAEu - a_; ctx->xer_ca = 0xAEu >= a_; }
                R(5) = ((int32_t)R(4) * 712);
                gm_set_u8(R(3) + 1828, (uint8_t)R(0));
                R(4) = R(31) + 16;
                st16(base, (R(3) + 1824), R(5));
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8084AF60u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = ld16(base, (R(30) + 1824));
                R(3) = R(30);
                BL(0x8084AF6Cu, hle_fn_2_DD8F0);
                STFS(R(30) + 1808, 1);
                return;
            }
            { uint32_t a_ = R(29); R(0) = 0x80u - a_; ctx->xer_ca = 0x80u >= a_; }
            R(4) = 0;
            st16(base, (R(3) + 1824), R(4));
            R(4) = R(31) + 464;
            gm_set_u8(R(3) + 1828, (uint8_t)R(0));
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8084AF24u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = ld16(base, (R(30) + 1824));
            R(3) = R(30);
            BL(0x8084AF30u, hle_fn_2_DD8F0);
            STFS(R(30) + 1808, 1);
            return;
        }
    }
    R(4) = R(29) - 302;
    { uint32_t a_ = R(29); R(0) = 0x15Cu - a_; ctx->xer_ca = 0x15Cu >= a_; }
    R(5) = ((int32_t)R(4) * 712);
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
    R(4) = R(31) + 272;
    R(0) = R(5) - 32768;
    st16(base, (R(3) + 1824), R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084B074u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = ld16(base, (R(30) + 1824));
    R(3) = R(30);
    BL(0x8084B080u, hle_fn_2_DD8F0);
    STFS(R(30) + 1808, 1);
}

/* 0x8084B0A0: not read further (by use): calls CosFIdx__Q24nw4r4mathFf; fields + 1804 */
static void lsk_4b0a0(GM_CTX) {
    I2_FN(0x8084B0A0u);
    gptr sp = gm_frame_sp;
    LFS(31, R(3) + 1804);
    R(3) = sp + 8;
    st16(base, sp + 8, R(4));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625_9070);
    FS(1, F(0) * F(1));
    BL(0x8084B0D4u, hle_CosFIdx__Q24nw4r4mathFf);
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    FS(1, F(31) * F(0));
    FS(1, F(1) + F(31));
}

/* 0x8084B100: not read further (by use): no calls */
static void lsk_4b100(GM_CTX) {
    I2_FN(0x8084B100u);
    R(3) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(3) + 908);
    if (CMPU(R(0), 0x3u) == 0) {
        R(0) = gm_u32(R(3) + 1276);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8084B138u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80353A64;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8084B150u; ppc_call_indirect(ctx, base, ctx->ctr); }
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

/* 0x8084B180: not read further (by use): calls lsk_4b230, fn_800DB2D0; fields + 1808, + 1820 */
static void lsk_4b180(GM_CTX) {
    I2_FN(0x8084B180u);
    gptr sp = gm_frame_sp;
    NV_R(31, LSK_RO_9018);
    NV_R(29, R(3));
    BL(0x8084B1B0u, hle_fn_2_DDA80);
    LFS(1, R(31) + 80);
    NV_R(30, R(29) + 1468);
    LFS(0, R(29) + 1808);
    R(3) = R(30);
    LFS(3, R(31) + 4);
    FS(31, F(1) * F(0));
    LFS(1, R(31) + 96);
    LFS(2, R(31) + 100);
    FS(0, F(31) + F(3));
    FS(3, F(0) / F(3));
    BL(0x8084B1DCu, fn_800DB2D0);
    LFS(0, R(31) + 100);
    LFS(2, R(29) + 1820);
    FS(0, F(0) + F(31));
    STFS(R(30) + 176, 2);
    STFS(R(30) + 172, 0);
    FU(1) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(30) + 272, 2);
    F(0) = frsp(F(1));
    STFS(sp + 12, 2);
    STFS(R(30) + 268, 0);
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[31].u = ld64(base, ea_); }
    NV_R(31, gm_u32(sp + 28));
    NV_R(30, gm_u32(sp + 24));
    NV_R(29, gm_u32(sp + 20));
    STFS(sp + 8, 1);
}

/* 0x8084B230: not read further (by use): calls lsk_4b100; fields + 1484, + 1808, + 1812 */
static void lsk_4b230(GM_CTX) {
    I2_FN(0x8084B230u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3));
    NV_R(30, LSK_RO_9018);
    NV_R(28, 0);
    NV_R(29, R(30) + 104);
    for (;;) {
        R(0) = gm_u32(R(29) + 0);
        R(0) = ((int32_t)R(0) * 96);
        R(3) = R(31) + R(0);
        NV_R(27, gm_u32(R(3) + 1484));
        for (;;) {
            if (CMPS(R(27), 0) == 0) break;
            GM_LOOP();
            R(3) = R(31);
            R(4) = R(27);
            BL(0x8084B280u, hle_fn_2_DD950);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(27) + 48);
                R(0) = R(0) | 0x8u;
                gm_set_u8(R(27) + 48, (uint8_t)R(0));
            }
            R(3) = gm_u32(R(27) + 4);
            R(0) = gm_u8(R(3) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            int skip_49 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(0), 0) != 0) {
                    skip_49 = 1;
                }
            }
            if (!skip_49) {
                R(0) = gm_u32(R(3) + 628);
                R(0) = R(0) & 0x3Fu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(27) + 48);
                    R(0) = R(0) | 0x8u;
                    gm_set_u8(R(27) + 48, (uint8_t)R(0));
                    skip_49 = 1;
                }
                if (!skip_49) {
                    R(0) = gm_u8(R(27) + 48);
                    R(0) = R(0) & 0xF7u;
                    CR0(ctx, R(0));
                    gm_set_u8(R(27) + 48, (uint8_t)R(0));
                }
            }
            NV_R(27, gm_u32(R(27) + 12));
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(28), 2) >= 0) break;
        GM_LOOP();
    }
    LFS(1, R(30) + 80);
    LFS(0, R(31) + 1808);
    LFS(2, R(30) + 4);
    FS(1, F(1) * F(0));
    LFS(0, R(30) + 112);
    NV_R(27, gm_u32(R(31) + 1484));
    FS(1, F(1) + F(2));
    FS(1, F(1) / F(2));
    FS(31, F(0) * F(1));
    for (;;) {
        if (CMPS(R(27), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        R(4) = R(27);
        BL(0x8084B324u, hle_fn_2_DD950);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(27) + 48);
            R(0) = R(0) | 0x8u;
            gm_set_u8(R(27) + 48, (uint8_t)R(0));
        } else {
            R(3) = gm_u32(R(27) + 4);
            R(4) = 1;
            R(0) = gm_u8(R(3) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            int skip_50 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(0), 0) != 0) {
                    skip_50 = 1;
                }
            }
            if (!skip_50) {
                R(0) = gm_u32(R(3) + 628);
                R(0) = R(0) & 0x3Fu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(27) + 48);
                    R(4) = 0;
                    R(0) = R(0) | 0x8u;
                    gm_set_u8(R(27) + 48, (uint8_t)R(0));
                    skip_50 = 1;
                }
                if (!skip_50) {
                    R(0) = gm_u8(R(27) + 48);
                    R(0) = R(0) & 0xF7u;
                    CR0(ctx, R(0));
                    gm_set_u8(R(27) + 48, (uint8_t)R(0));
                }
            }
            if (CMPS(R(4), 0) != 0) {
                LFS(0, R(31) + 1812);
                LFS(1, R(27) + 36);
                FS(0, F(31) / F(0));
                FS(0, F(0) * F(1));
                STFS(R(27) + 36, 0);
            }
        }
        NV_R(27, gm_u32(R(27) + 12));
    }
    STFS(R(31) + 1812, 31);
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 32;
}

/* 0x8084B3D0: not read further (by use): no calls; fields + 1448, + 1462, + 1484 */
static void lsk_4b3d0(GM_CTX) {
    I2_FN(0x8084B3D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = 0;
    gm_set_u32(sp + 8, R(0));
    NV_R(31, R(3));
    NV_R(28, LSK_RO_9080);
    NV_R(29, sp + 8);
    gm_set_u32(sp + 12, R(0));
    NV_R(27, 0);
    NV_R(30, 1);
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 20, R(0));
    for (;;) {
        R(0) = gm_u32(R(28) + 0);
        R(0) = ((int32_t)R(0) * 96);
        R(3) = R(31) + R(0);
        NV_R(26, gm_u32(R(3) + 1484));
        for (;;) {
            if (CMPS(R(26), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(26) + 4);
            R(0) = gm_u8(R(3) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            int skip_51 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPU(R(0), 0x2u) != 0) skip_51 = 1;
            }
            if (!skip_51) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x8084B44Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(0) = (int8_t)R(0);
                if (CMPS(R(0), -1) != 0) {
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    gm_set_u32(R(29) + R(0), R(30));
                }
            }
            NV_R(26, gm_u32(R(26) + 12));
        }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(27), 2) >= 0) break;
        GM_LOOP();
    }
    NV_R(26, gm_u32(R(31) + 1484));
    NV_R(30, sp + 8);
    NV_R(29, 1);
    for (;;) {
        if (CMPS(R(26), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(26) + 4);
        R(0) = gm_u8(R(3) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_52 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x2u) != 0) skip_52 = 1;
        }
        if (!skip_52) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8084B4B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            if (CMPS(R(0), -1) != 0) {
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                gm_set_u32(R(30) + R(0), R(29));
            }
        }
        NV_R(26, gm_u32(R(26) + 12));
    }
    R(0) = 2;
    R(3) = R(31);
    R(4) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(5) = gm_u32(R(3) + 1780);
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
        gm_set_u32(R(3) + 1780, R(0));
        R(5) = gm_u32(R(3) + 1784);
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
        gm_set_u32(R(3) + 1784, R(0));
        R(3) = R(3) + 8;
        R(4) = R(4) + 8;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    if (CMPS(R(6), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 1462));
        st16(base, (R(31) + 1448), R(0));
    }
    R(11) = sp + 48;
}

/* 0x8084B5B0: daLiftSlideKinoko_c::initializeState_StretchMove (its StateID's, sinit) */
static void lsk_initializeState_StretchMove(GM_CTX) {
    return;
}

/* 0x8084B5C0: daLiftSlideKinoko_c::finalizeState_StretchMove (its StateID's, sinit) */
static void lsk_finalizeState_StretchMove(GM_CTX) {
    R(4) = -32768;
    R(0) = 80;
    st16(base, (R(3) + 1824), R(4));
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
}

/* 0x8084B5E0: daLiftSlideKinoko_c::executeState_StretchMove (its StateID's, sinit) */
static void lsk_executeState_StretchMove(GM_CTX) {
    I2_FN(0x8084B5E0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(4) = gm_u8(R(3) + 1828);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = LSK_SID_STRETCHWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084B628u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(4) = (int16_t)ld16(base, (R(3) + 1824));
        R(0) = R(4) + 712;
        st16(base, (R(3) + 1824), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = -32768;
            st16(base, (R(3) + 1824), R(0));
        }
        R(4) = 0x80430000u;
        NV_R(31, gm_u32(R(3) + 0));
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = R(29) + AC_POS_X;
        BL(0x8084B660u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 8;
        R(4) = 707;
        R(7) = 0;
        BL(0x8084B678u, fn_80199390);
    }
    R(4) = ld16(base, (R(29) + 1824));
    R(3) = R(29);
    BL(0x8084B684u, hle_fn_2_DD8F0);
    STFS(R(29) + 1808, 1);
    R(3) = R(29);
    BL(0x8084B690u, hle_fn_2_DD9D0);
}

/* 0x8084B6B0: daLiftSlideKinoko_c::initializeState_StretchWait (its StateID's, sinit) */
static void lsk_initializeState_StretchWait(GM_CTX) {
    return;
}

/* 0x8084B6C0: daLiftSlideKinoko_c::finalizeState_StretchWait (its StateID's, sinit) */
static void lsk_finalizeState_StretchWait(GM_CTX) {
    R(4) = 0;
    R(0) = 32;
    st16(base, (R(3) + 1826), R(4));
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
}

/* 0x8084B6E0: daLiftSlideKinoko_c::executeState_StretchWait (its StateID's, sinit) */
static void lsk_executeState_StretchWait(GM_CTX) {
    R(4) = gm_u8(R(3) + 1828);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = LSK_SID_SHRINKREADY;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8084B70C: (empty; no StateID or vtable here refers to it) (by use) */
static void lsk_noop_4b70c(GM_CTX) {
    return;
}

/* 0x8084B710: daLiftSlideKinoko_c::initializeState_ShrinkReady (its StateID's, sinit) */
static void lsk_initializeState_ShrinkReady(GM_CTX) {
    return;
}

/* 0x8084B720: daLiftSlideKinoko_c::finalizeState_ShrinkReady (its StateID's, sinit) */
static void lsk_finalizeState_ShrinkReady(GM_CTX) {
    R(4) = -32768;
    R(0) = 16;
    st16(base, (R(3) + 1824), R(4));
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
}

/* 0x8084B740: daLiftSlideKinoko_c::executeState_ShrinkReady (its StateID's, sinit) */
static void lsk_executeState_ShrinkReady(GM_CTX) {
    I2_FN(0x8084B740u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 1828);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = LSK_SID_SHRINKREADYWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084B780u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = (int16_t)ld16(base, (R(3) + 1826));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        R(3) = 0x80940000u;
        LFS(0, F_0_00390625_9070);
        FS(1, F(0) * F(1));
        BL(0x8084B7A4u, hle_SinFIdx__Q24nw4r4mathFf);
        R(3) = ld16(base, (R(31) + 1826));
        R(0) = R(3) + 2048;
        st16(base, (R(31) + 1826), R(0));
    }
}

/* 0x8084B7D0: daLiftSlideKinoko_c::initializeState_ShrinkReadyWait (its StateID's, sinit) */
static void lsk_initializeState_ShrinkReadyWait(GM_CTX) {
    return;
}

/* 0x8084B7E0: daLiftSlideKinoko_c::finalizeState_ShrinkReadyWait (its StateID's, sinit) */
static void lsk_finalizeState_ShrinkReadyWait(GM_CTX) {
    R(0) = 46;
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
}

/* 0x8084B7F0: daLiftSlideKinoko_c::executeState_ShrinkReadyWait (its StateID's, sinit) */
static void lsk_executeState_ShrinkReadyWait(GM_CTX) {
    R(4) = gm_u8(R(3) + 1828);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = LSK_SID_SHRINKMOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8084B81C: (empty; no StateID or vtable here refers to it) (by use) */
static void lsk_noop_4b81c(GM_CTX) {
    return;
}

/* 0x8084B820: daLiftSlideKinoko_c::initializeState_ShrinkMove (its StateID's, sinit) */
static void lsk_initializeState_ShrinkMove(GM_CTX) {
    return;
}

/* 0x8084B830: daLiftSlideKinoko_c::finalizeState_ShrinkMove (its StateID's, sinit) */
static void lsk_finalizeState_ShrinkMove(GM_CTX) {
    R(4) = 0;
    R(0) = 80;
    st16(base, (R(3) + 1824), R(4));
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
}

/* 0x8084B850: daLiftSlideKinoko_c::executeState_ShrinkMove (its StateID's, sinit) */
static void lsk_executeState_ShrinkMove(GM_CTX) {
    I2_FN(0x8084B850u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(4) = gm_u8(R(3) + 1828);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = LSK_SID_SHRINKWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084B898u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(4) = (int16_t)ld16(base, (R(3) + 1824));
        R(0) = R(4) + 712;
        st16(base, (R(3) + 1824), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(0) = 0;
            st16(base, (R(3) + 1824), R(0));
        }
        R(4) = 0x80430000u;
        NV_R(31, gm_u32(R(3) + 0));
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = R(29) + AC_POS_X;
        BL(0x8084B8D0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 8;
        R(4) = 708;
        R(7) = 0;
        BL(0x8084B8E8u, fn_80199390);
    }
    R(4) = ld16(base, (R(29) + 1824));
    R(3) = R(29);
    BL(0x8084B8F4u, hle_fn_2_DD8F0);
    STFS(R(29) + 1808, 1);
    R(3) = R(29);
    BL(0x8084B900u, hle_fn_2_DD9D0);
}

/* 0x8084B920: daLiftSlideKinoko_c::initializeState_ShrinkWait (its StateID's, sinit) */
static void lsk_initializeState_ShrinkWait(GM_CTX) {
    return;
}

/* 0x8084B930: daLiftSlideKinoko_c::finalizeState_ShrinkWait (its StateID's, sinit) */
static void lsk_finalizeState_ShrinkWait(GM_CTX) {
    R(4) = 0;
    R(0) = 32;
    st16(base, (R(3) + 1826), R(4));
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
}

/* 0x8084B950: daLiftSlideKinoko_c::executeState_ShrinkWait (its StateID's, sinit) */
static void lsk_executeState_ShrinkWait(GM_CTX) {
    R(4) = gm_u8(R(3) + 1828);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = LSK_SID_STRETCHREADY;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8084B97C: (empty; no StateID or vtable here refers to it) (by use) */
static void lsk_noop_4b97c(GM_CTX) {
    return;
}

/* 0x8084B980: daLiftSlideKinoko_c::initializeState_StretchReady (its StateID's, sinit) */
static void lsk_initializeState_StretchReady(GM_CTX) {
    return;
}

/* 0x8084B990: daLiftSlideKinoko_c::finalizeState_StretchReady (its StateID's, sinit) */
static void lsk_finalizeState_StretchReady(GM_CTX) {
    R(4) = 0;
    R(0) = 16;
    st16(base, (R(3) + 1824), R(4));
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
}

/* 0x8084B9B0: daLiftSlideKinoko_c::executeState_StretchReady (its StateID's, sinit) */
static void lsk_executeState_StretchReady(GM_CTX) {
    I2_FN(0x8084B9B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 1828);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = LSK_SID_STRETCHREADYWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084B9F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = (int16_t)ld16(base, (R(3) + 1826));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        R(3) = 0x80940000u;
        LFS(0, F_0_00390625_9070);
        FS(1, F(0) * F(1));
        BL(0x8084BA14u, hle_SinFIdx__Q24nw4r4mathFf);
        R(3) = ld16(base, (R(31) + 1826));
        R(0) = R(3) + 2048;
        st16(base, (R(31) + 1826), R(0));
    }
}

/* 0x8084BA40: daLiftSlideKinoko_c::initializeState_StretchReadyWait (its StateID's, sinit) */
static void lsk_initializeState_StretchReadyWait(GM_CTX) {
    return;
}

/* 0x8084BA50: daLiftSlideKinoko_c::finalizeState_StretchReadyWait (its StateID's, sinit) */
static void lsk_finalizeState_StretchReadyWait(GM_CTX) {
    R(0) = 46;
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
}

/* 0x8084BA60: daLiftSlideKinoko_c::executeState_StretchReadyWait (its StateID's, sinit) */
static void lsk_executeState_StretchReadyWait(GM_CTX) {
    R(4) = gm_u8(R(3) + 1828);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1828, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = LSK_SID_STRETCHMOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8084BA8C: (empty; no StateID or vtable here refers to it) (by use) */
static void lsk_noop_4ba8c(GM_CTX) {
    return;
}

/* 0x8084BA90: daLiftSlideKinoko_c::dtor (vtable 0x809696A0 + 0x48) */
static void lsk_dtor(GM_CTX) {
    I2_FN(0x8084BA90u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 96;
        R(4) = D_807D6860;
        R(6) = 3;
        R(3) = R(3) + 1468;
        BL(0x8084BAD0u, __destroy_arr_802DCA98);
        { uint32_t a_ = R(29); R(31) = a_ + 0x474u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 32;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 3;
            BL(0x8084BAF0u, __destroy_arr_802DCA98);
            R(3) = R(31);
            R(4) = -1;
            BL(0x8084BAFCu, __dt__16dHeapAllocator_cFv_80069060);
        }
        R(3) = R(29) + 1076;
        R(4) = -1;
        BL(0x8084BB08u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1012;
        R(4) = -1;
        BL(0x8084BB14u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 980;
        R(4) = -1;
        BL(0x8084BB20u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x8084BB2Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x8084BB3Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8084BB60: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lsk_sinit(GM_CTX) {
    I2_FN(0x8084BB60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(29, LSK_PROFILE);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(R(29) + 336));
    R(6) = R(29) + 348;
    R(5) = R(29) + 360;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LSK_BSS_BC00);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 624;
    R(10) = gm_u32(R(29) + 348);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 360);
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
    BL(0x8084BBE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, LSK_DATA_9A04);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x80850000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) - 15984;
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
    BL(0x8084BC4Cu, __register_global_object_8076D820);
    R(3) = R(29) + 372;
    R(6) = R(29) + 384;
    R(5) = R(29) + 396;
    NV_R(27, gm_u32(R(29) + 372));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 668;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 384);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 396);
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
    BL(0x8084BCACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 15984;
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
    BL(0x8084BD08u, __register_global_object_8076D820);
    R(3) = R(29) + 408;
    R(6) = R(29) + 420;
    R(5) = R(29) + 432;
    NV_R(27, gm_u32(R(29) + 408));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 712;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 420);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 432);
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
    BL(0x8084BD68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 15984;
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
    BL(0x8084BDC4u, __register_global_object_8076D820);
    R(3) = R(29) + 444;
    R(6) = R(29) + 456;
    R(5) = R(29) + 468;
    NV_R(27, gm_u32(R(29) + 444));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 756;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 456);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 468);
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
    BL(0x8084BE24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 15984;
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
    BL(0x8084BE80u, __register_global_object_8076D820);
    R(3) = R(29) + 480;
    R(6) = R(29) + 492;
    R(5) = R(29) + 504;
    NV_R(27, gm_u32(R(29) + 480));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 808;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 492);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 504);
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
    BL(0x8084BEE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 15984;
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
    BL(0x8084BF3Cu, __register_global_object_8076D820);
    R(3) = R(29) + 516;
    R(6) = R(29) + 528;
    R(5) = R(29) + 540;
    NV_R(27, gm_u32(R(29) + 516));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 848;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 528);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 540);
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
    BL(0x8084BF9Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 15984;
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
    BL(0x8084BFF8u, __register_global_object_8076D820);
    R(3) = R(29) + 552;
    R(6) = R(29) + 564;
    R(5) = R(29) + 576;
    NV_R(27, gm_u32(R(29) + 552));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 888;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 564);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 576);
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
    BL(0x8084C058u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 15984;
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
    BL(0x8084C0B4u, __register_global_object_8076D820);
    R(3) = R(29) + 588;
    R(6) = R(29) + 600;
    R(5) = R(29) + 612;
    NV_R(27, gm_u32(R(29) + 588));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 932;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 600);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 612);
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
    BL(0x8084C114u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 15984;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 448;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 464, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8084C170u, __register_global_object_8076D820);
    R(11) = sp + 320;
}

/* 0x8084C310: the profile's build (AC_LIFT_SPINROTATION): new daLiftSpinRotation_c, its constructor inlined (the vtable 0x80969AB8) */
static void lis_build(GM_CTX) {
    I2_FN(0x8084C310u);
    R(3) = 1792;
    BL(0x8084C32Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8084C33Cu, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        R(3) = R(30) + 980;
        R(4) = LIS_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8084C358u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(30) + 1008, R(31));
        R(3) = R(30) + 1012;
        BL(0x8084C364u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1076;
        BL(0x8084C36Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1140;
        R(6) = 96;
        R(4) = STANDONTOPCOLLIDER___CT;
        R(5) = D_807D6860;
        R(7) = 4;
        BL(0x8084C38Cu, __construct_array_802DC9A0);
        R(3) = R(30) + 1708;
        BL(0x8084C394u, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(30);
}

/* 0x8084C3B0: daLiftSpinRotation_c::create (vtable 0x80969AB8 + 0x8) */
static void lis_create(GM_CTX) {
    I2_FN(0x8084C3B0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, LIS_RO_9098);
    NV_R(30, R(3));
    NV_R(29, 0);
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 24, R(0));
    gm_set_u32(R(3) + 1620, R(29));
    BL(0x8084C3F8u, hle_fn_2_DF390);
    R(0) = 56;
    NV_R(28, gm_u32(R(30) + FB_PARAM));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    R(0) = 112;
    R(5) = rotl32(R(28), 4) & 0xFu;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = (R(31) + 88); FU(2) = ld64(base, ea_); }
    R(4) = rotl32(R(28), 8) & 0xFu;
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    R(0) = rotl32(R(28), 28) & 0xFu;
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(3) = R(30);
    FS(31, F(1) - F(2));
    gm_set_u32(R(30) + 1784, R(5));
    FS(0, F(0) - F(2));
    gm_set_u32(R(30) + 1624, R(4));
    FU(1) = FU(31);
    gm_set_u32(R(30) + 1616, R(0));
    STFS(R(30) + 1604, 0);
    BL(0x8084C450u, hle_fn_2_DF510);
    LFS(3, R(31) + 56);
    R(8) = 0x80430000u;
    LFS(0, R(31) + 60);
    FU(1) = FU(31);
    LFS(2, R(31) + 64);
    R(4) = R(30);
    STFS(R(30) + 1772, 31);
    R(3) = R(30) + 1140;
    FU(4) = FU(2);
    STFS(R(30) + 1776, 3);
    R(5) = 0;
    LFS(5, R(31) + 68);
    R(6) = 1;
    STFS(R(30) + 1780, 0);
    R(7) = 0;
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(30) + 1214, (uint8_t)R(0));
    BL(0x8084C498u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = R(30) + 1140;
    BL(0x8084C4A0u, addToList__13BasicColliderFv_800DAE80);
    LFS(4, R(30) + AC_POS_X);
    R(3) = rotl32(R(28), 16) & 0xFFu;
    CR0(ctx, R(3));
    LFS(0, R(31) + 72);
    R(4) = rotl32(R(28), 24) & 0xFFu;
    FS(1, F(4) + F(31));
    LFS(3, R(30) + AC_POS_Y);
    LFS(2, R(30) + AC_POS_Z);
    STFS(R(30) + 1568, 4);
    STFS(R(30) + 1572, 3);
    STFS(R(30) + 1576, 2);
    STFS(R(30) + 1548, 3);
    STFS(R(30) + 1552, 2);
    STFS(R(30) + 1544, 1);
    STFS(R(30) + 1556, 0);
    STFS(R(30) + 1560, 0);
    STFS(R(30) + 1564, 0);
    st16(base, (R(30) + 1592), R(29));
    st16(base, (R(30) + 1594), R(29));
    st16(base, (R(30) + 1596), R(29));
    if (CR_BIT(ctx, 2)) {
        R(3) = 8;
    }
    if (CMPS(R(4), 0) == 0) {
        R(4) = 8;
    }
    gm_set_u32(sp + 20, R(4));
    R(0) = gm_u32(R(30) + 1784);
    { uint32_t ea_ = (R(31) + 96); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(31) + 64);
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(R(30) + 1608, 0);
    if (CR_BIT(ctx, 2)) {
        if (CMPU(R(3), R(4)) > 0) {
            R(3) = R(4);
        }
        gm_set_u32(sp + 28, R(3));
        { uint32_t ea_ = (R(31) + 96); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        LFS(1, R(31) + 64);
        FS(2, F(0) - F(2));
        LFS(0, R(30) + AC_POS_Y);
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(R(30) + AC_POS_Y, 0);
    }
    R(5) = R(31) + 40;
    LFS(2, R(31) + 76);
    LFS(5, R(5) + 4);
    R(0) = 128;
    LFS(6, R(31) + 40);
    R(3) = R(30) + 1524;
    LFS(3, R(5) + 12);
    R(4) = 64;
    LFS(4, R(5) + 8);
    R(5) = 32;
    LFS(1, R(31) + 80);
    R(6) = 2;
    LFS(0, R(31) + 84);
    R(7) = 2048;
    STFS(R(30) + AC_SPEED_X, 2);
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + 800, 6);
    STFS(R(30) + 804, 5);
    STFS(R(30) + 792, 4);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 808, 1);
    STFS(R(30) + 812, 0);
    gm_set_u32(sp + 8, R(0));
    BL(0x8084C5C8u, fn_800DF860);
    R(0) = gm_u32(R(30) + 1784);
    R(3) = 0;
    LFS(0, R(31) + 72);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    gm_set_u8(R(30) + 1704, (uint8_t)R(3));
    gm_set_u32(R(30) + 1632, R(3));
    gm_set_u8(R(30) + 1705, (uint8_t)R(3));
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(30) + 1624, R(3));
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(30) + 916);
        R(4) = LIS_SID_REVERSEMOVE;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084C614u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LIS_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8084C634u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x8084C660: daLiftSpinRotation_c::execute (vtable 0x80969AB8 + 0x20) */
static void lis_execute(GM_CTX) {
    I2_FN(0x8084C660u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8084C688u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8084C690u, hle_fn_2_DF940);
    R(12) = gm_u32(R(31) + 1140);
    R(3) = R(31) + 1140;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084C6A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1236);
    R(3) = R(31) + 1236;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084C6B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1332);
    R(3) = R(31) + 1332;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084C6CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1428);
    R(3) = R(31) + 1428;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084C6E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = 16;
    R(3) = 128;
    R(4) = 1;
    R(0) = 32;
    st16(base, (R(31) + 1538), R(3));
    R(3) = R(31) + 1524;
    st16(base, (R(31) + 1528), R(5));
    st16(base, (R(31) + 1530), R(4));
    st16(base, (R(31) + 1534), R(0));
    st16(base, (R(31) + 1536), R(5));
    BL(0x8084C70Cu, fn_800DF890);
    LFS(1, R(31) + 1576);
    R(3) = R(31);
    LFS(0, R(31) + AC_POS_Z);
    R(4) = 0;
    LFS(2, R(31) + 1572);
    FS(3, F(1) - F(0));
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, R(31) + 1568);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + AC_POS_X);
    STFS(sp + 16, 3);
    FS(0, F(1) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(R(31) + 1580, 0);
    STFS(R(31) + 1584, 2);
    STFS(R(31) + 1588, 3);
    BL(0x8084C754u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = R(31);
    BL(0x8084C75Cu, hle_fn_2_DF0A0);
    R(3) = R(31);
    BL(0x8084C764u, hle_fn_2_DF1A0);
    R(3) = R(31);
    BL(0x8084C76Cu, hle_fn_2_DF290);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8084C790: daLiftSpinRotation_c::draw (vtable 0x80969AB8 + 0x2C) */
static void lis_draw(GM_CTX) {
    I2_FN(0x8084C790u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1012);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1012;
    { ctx->lr = 0x8084C7B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084C7CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1076);
    R(3) = R(31) + 1076;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084C7E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8084C800: daLiftSpinRotation_c::doDelete (vtable 0x80969AB8 + 0x14) */
static void lis_doDelete(GM_CTX) {
    I2_FN(0x8084C800u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1140;
    BL(0x8084C81Cu, fn_800DAED0);
    R(3) = R(31) + 1236;
    BL(0x8084C824u, fn_800DAED0);
    R(3) = R(31) + 1332;
    BL(0x8084C82Cu, fn_800DAED0);
    R(3) = R(31) + 1428;
    BL(0x8084C834u, fn_800DAED0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8084C850: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1772, + 1776 (by use) */
static void lis_calcModel_c850(GM_CTX) {
    I2_FN(0x8084C850u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Z);
    LFS(0, R(3) + 1780);
    LFS(3, R(3) + AC_POS_Y);
    FS(4, F(1) + F(0));
    LFS(2, R(3) + 1776);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 1772);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(sp + 32, 2);
    STFS(sp + 28, 0);
    STFS(sp + 36, 4);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x8084C8BCu, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8084C8D0u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8084C8E4u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8084C8F8u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8084C90Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1708;
    R(4) = R(31) + 124;
    BL(0x8084C918u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1708;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8084C924u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1708;
    R(4) = 0;
    BL(0x8084C930u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8084C950: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 1526, + 1544 (by use) */
static void lis_calcModel_c950(GM_CTX) {
    I2_FN(0x8084C950u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(0) = 0;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 28, 0);
    LFS(0, F_8_90D0);
    R(5) = 1;
    STFS(sp + 32, 2);
    FS(0, F(2) - F(0));
    STFS(sp + 36, 1);
    R(6) = (int16_t)ld16(base, (R(3) + 1526));
    st16(base, sp + 20, R(6));
    st16(base, sp + 22, R(0));
    st16(base, sp + 24, R(0));
    LFS(1, R(3) + 1544);
    R(3) = sp + 28;
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x8084C9B8u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8084C9CCu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8084C9E0u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8084C9F4u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8084CA08u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1012;
    R(4) = R(31) + 124;
    BL(0x8084CA14u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1012;
    R(4) = R(31) + 1556;
    BL(0x8084CA20u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1012;
    R(4) = 0;
    BL(0x8084CA2Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8084CA40: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 1544, + 1592, + 1594, + 1596 (by use) */
static void lis_calcModel_ca40(GM_CTX) {
    I2_FN(0x8084CA40u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80940000u;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 28, 0);
    LFS(0, F_24_9100);
    STFS(sp + 32, 2);
    FS(0, F(2) - F(0));
    STFS(sp + 36, 1);
    R(0) = (int16_t)ld16(base, (R(3) + 1592));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 1594));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 1596));
    st16(base, sp + 24, R(0));
    LFS(1, R(3) + 1544);
    R(3) = sp + 28;
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x8084CAACu, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8084CAC0u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8084CAD4u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8084CAE8u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8084CAFCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1076;
    R(4) = R(31) + 124;
    BL(0x8084CB08u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1076;
    R(4) = R(31) + 1556;
    BL(0x8084CB14u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1076;
    R(4) = 0;
    BL(0x8084CB20u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8084CB40: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, lis_4cc00 .. (by use) */
static void lis_createModel_cb40(GM_CTX) {
    I2_FN(0x8084CB40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 980;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8084CB74u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = LIS_DATA_9A44;
    R(4) = R(31) - 26028;
    R(3) = R(3) + 4;
    BL(0x8084CB94u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1008, R(3));
    R(3) = R(30) + 1008;
    R(4) = R(31) - 26028;
    BL(0x8084CBA4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1708;
    R(4) = sp + 8;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8084CBC4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1708;
    BL(0x8084CBCCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30);
    BL(0x8084CBD4u, hle_fn_2_DF450);
    R(3) = R(30) + 980;
    BL(0x8084CBDCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8084CC00: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv (by use) */
static void lis_createModel_cc00(GM_CTX) {
    I2_FN(0x8084CC00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, LIS_PROFILE);
    NV_R(30, R(3));
    R(5) = R(31) + 36;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(31) + 64;
    R(3) = R(6) + 4;
    BL(0x8084CC38u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1008, R(3));
    R(3) = R(30) + 1008;
    R(4) = R(31) + 84;
    BL(0x8084CC48u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1012;
    R(4) = sp + 12;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8084CC68u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1012;
    BL(0x8084CC70u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1008;
    R(4) = R(31) + 104;
    BL(0x8084CC7Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1076;
    R(4) = sp + 8;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8084CC9Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1076;
    BL(0x8084CCA4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
}

/* 0x8084CCC0: not read further (by use): calls init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d, addToList__13BasicColliderFv */
static void lis_4ccc0(GM_CTX) {
    I2_FN(0x8084CCC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(29, 0x80430000u);
    NV_R(28, LIS_RO_9098);
    R(0) = gm_u8(D_80429D28);
    LFS(3, R(28) + 56);
    NV_R(27, R(3));
    gm_set_u8(R(3) + 1310, (uint8_t)R(0));
    FU(30) = FU(1);
    FS(31, F(1) - F(3));
    LFS(2, R(28) + 76);
    R(4) = R(27);
    R(5) = 0;
    R(6) = 1;
    FU(4) = FU(31);
    FU(5) = FU(31) ^ 0x8000000000000000ull;
    R(7) = 0;
    R(3) = R(3) + 1236;
    BL(0x8084CD2Cu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = R(27) + 1236;
    BL(0x8084CD34u, addToList__13BasicColliderFv_800DAE80);
    R(0) = gm_u8(R(29) - 25304);
    FS(1, F(30) + F(31));
    gm_set_u8(R(27) + 1406, (uint8_t)R(0));
    R(4) = R(27);
    LFS(2, R(28) + 76);
    R(3) = R(27) + 1332;
    LFS(3, R(28) + 108);
    LFS(4, R(28) + 112);
    R(5) = -10240;
    LFS(5, R(28) + 116);
    R(6) = 1;
    R(7) = 0;
    BL(0x8084CD68u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    NV_R(31, 256);
    NV_R(30, 10);
    R(0) = R(31) | 0x800u;
    gm_set_u8(R(27) + 1403, (uint8_t)R(30));
    R(3) = R(27) + 1332;
    gm_set_u32(R(27) + 1392, R(0));
    BL(0x8084CD84u, addToList__13BasicColliderFv_800DAE80);
    R(0) = gm_u8(R(29) - 25304);
    FS(1, F(30) - F(31));
    gm_set_u8(R(27) + 1502, (uint8_t)R(0));
    R(4) = R(27);
    LFS(2, R(28) + 76);
    R(3) = R(27) + 1428;
    LFS(3, R(28) + 108);
    LFS(4, R(28) + 120);
    R(5) = 10240;
    LFS(5, R(28) + 124);
    R(6) = 1;
    R(7) = 0;
    BL(0x8084CDB8u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = R(31) | 0x800u;
    gm_set_u8(R(27) + 1499, (uint8_t)R(30));
    R(3) = R(27) + 1428;
    gm_set_u32(R(27) + 1488, R(0));
    BL(0x8084CDCCu, addToList__13BasicColliderFv_800DAE80);
    R(11) = sp + 32;
}

/* 0x8084CE00: not read further (by use): calls showFukidashi__8dGameComFii; fields + 1688 */
static void lis_4ce00(GM_CTX) {
    I2_FN(0x8084CE00u);
    NV_R(31, 0x80430000u);
    NV_R(30, R(3));
    NV_R(29, 0);
    NV_R(28, 0);
    for (;;) {
        R(0) = gm_u32(R(30) + 1688);
        R(4) = 0;
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(31) - 23776);
            R(3) = R(0) + R(29);
            R(0) = gm_u8(R(3) + 897);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 1;
            } else {
                R(0) = gm_u32(R(3) + 872);
                if (CMPS(R(0), 9) == 0) {
                    R(4) = 1;
                }
            }
        }
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(28);
            R(4) = 9;
            BL(0x8084CE7Cu, showFukidashi__8dGameComFii_800B3600);
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 572);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x8084CEB0: not read further (by use): calls fn_8013AAA0, testFlag__10daPlBase_cFi, fn_80128E60, abs_802DE514, hideFukidashiForLevel__8dGameComFiii, hideFukidashiTemporarily__8dGameComFiii ..; fields + 172, + 1156, + 1706, + 1772 */
static void lis_4ceb0(GM_CTX) {
    I2_FN(0x8084CEB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = 0;
    gm_set_u32(sp + 8, R(0));
    NV_R(30, gm_u32(R(3) + 1156));
    NV_R(26, R(3));
    gm_set_u32(sp + 12, R(0));
    NV_R(27, sp + 8);
    NV_R(29, 0);
    NV_R(28, 0);
    gm_set_u32(sp + 16, R(0));
    NV_R(24, 1);
    gm_set_u32(sp + 20, R(0));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        NV_R(23, gm_u32(R(30) + 4));
        R(0) = gm_u8(R(23) + 908);
        if (CMPU(R(0), 0x1u) == 0) {
            if (CMPS(R(23), 0) != 0) {
                R(3) = R(23);
                BL(0x8084CF14u, hle_fn_8013AAA0);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(23);
                    R(4) = 50;
                    BL(0x8084CF28u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) == 0) {
                        R(12) = gm_u32(R(23) + 96);
                        R(3) = R(23);
                        R(12) = gm_u32(R(12) + 224);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8084CF44u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        if (CMPS(R(3), 0) == 0) {
                            R(12) = gm_u32(R(23) + 96);
                            R(3) = R(23);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8084CF60u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = gm_u8(R(3) + 0);
                            R(3) = R(23);
                            LFS(1, R(26) + AC_POS_X);
                            LFS(0, R(26) + 1772);
                            R(0) = (int8_t)R(0);
                            NV_R(25, rotl32(R(0), 2) & 0xFFFFFFFCu);
                            FS(1, F(1) + F(0));
                            gm_set_u32(R(27) + R(25), R(24));
                            BL(0x8084CF84u, hle_fn_80128E60);
                            R(3) = R(23);
                            R(4) = 43;
                            BL(0x8084CF90u, hle_testFlag__10daPlBase_cFi);
                            if (CMPS(R(3), 0) != 0) {
                                NV_R(29, (int16_t)ld16(base, (R(23) + 9504)));
                                R(3) = (int16_t)R(28);
                                BL(0x8084CFA4u, abs_802DE514);
                                NV_R(23, R(3));
                                R(3) = R(29);
                                BL(0x8084CFB0u, abs_802DE514);
                                if (CMPS(R(3), R(23)) >= 0) {
                                    NV_R(28, R(29));
                                }
                                NV_R(29, 2);
                                gm_set_u32(R(27) + R(25), R(29));
                            }
                            if (CMPS(R(29), 0) == 0) {
                                NV_R(29, 1);
                            }
                        }
                    }
                }
            }
        }
        NV_R(30, gm_u32(R(30) + 12));
    }
    NV_R(31, R(26));
    NV_R(30, sp + 8);
    NV_R(27, 0);
    NV_R(23, 2);
    NV_R(24, 0);
    NV_R(25, 1);
    for (;;) {
        R(0) = gm_u32(R(31) + 1656);
        if (CMPS(R(0), 2) != 0) {
            R(0) = gm_u32(R(30) + 0);
            if (CMPS(R(0), 2) == 0) {
                R(3) = gm_u32(R(31) + 1672);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 1672, R(0));
                if (CMPS(R(0), 2) >= 0) {
                    gm_set_u32(R(31) + 1672, R(23));
                    R(3) = R(27);
                    R(4) = 9;
                    R(5) = 0;
                    gm_set_u32(R(31) + 1688, R(24));
                    BL(0x8084D038u, hideFukidashiForLevel__8dGameComFiii_800B3720);
                }
            }
        }
        R(0) = gm_u32(R(31) + 1656);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(30) + 0);
            R(0) = R(3) - 1;
            if (CMPU(R(0), 0x1u) <= 0) {
                gm_set_u32(R(31) + 1688, R(25));
            }
        }
        R(3) = gm_u32(R(31) + 1656);
        R(0) = R(3) - 1;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(0) = gm_u32(R(30) + 0);
            if (CMPS(R(0), 0) == 0) {
                gm_set_u32(R(31) + 1672, R(24));
                R(3) = R(27);
                R(4) = 9;
                R(5) = 60;
                gm_set_u32(R(31) + 1688, R(24));
                BL(0x8084D08Cu, hideFukidashiTemporarily__8dGameComFiii_800B3750);
            }
        }
        R(0) = gm_u32(R(30) + 0);
        if (CMPS(R(0), 0) == 0) {
            gm_set_u32(R(31) + 1688, R(24));
        }
        NV_R(27, R(27) + 1);
        R(0) = gm_u32(R(30) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        gm_set_u32(R(31) + 1656, R(0));
        NV_R(31, R(31) + 4);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(26);
    BL(0x8084D0C0u, hle_fn_2_DF650);
    st16(base, (R(26) + 1706), R(28));
    R(11) = sp + 64;
    R(3) = R(29);
    gm_set_u32(R(26) + 1628, R(29));
}

/* 0x8084D0F0: not read further (by use): no calls; fields + 1252, + 1524, + 1538 */
static void lis_4d0f0(GM_CTX) {
    I2_FN(0x8084D0F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = 0;
    gm_set_u32(sp + 8, R(0));
    NV_R(31, R(3));
    NV_R(28, LIS_RO_9118);
    NV_R(29, sp + 8);
    gm_set_u32(sp + 12, R(0));
    NV_R(27, 0);
    NV_R(30, 1);
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 20, R(0));
    for (;;) {
        R(0) = gm_u32(R(28) + 0);
        R(0) = ((int32_t)R(0) * 96);
        R(3) = R(31) + R(0);
        NV_R(26, gm_u32(R(3) + 1156));
        for (;;) {
            if (CMPS(R(26), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(26) + 4);
            R(0) = gm_u8(R(3) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            int skip_53 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPU(R(0), 0x2u) != 0) skip_53 = 1;
            }
            if (!skip_53) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x8084D16Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(0) = (int8_t)R(0);
                if (CMPS(R(0), -1) != 0) {
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    gm_set_u32(R(29) + R(0), R(30));
                }
            }
            NV_R(26, gm_u32(R(26) + 12));
        }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(27), 2) >= 0) break;
        GM_LOOP();
    }
    NV_R(26, gm_u32(R(31) + 1252));
    NV_R(30, sp + 8);
    NV_R(29, 1);
    for (;;) {
        if (CMPS(R(26), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(26) + 4);
        R(0) = gm_u8(R(3) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_54 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x2u) != 0) skip_54 = 1;
        }
        if (!skip_54) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8084D1D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            if (CMPS(R(0), -1) != 0) {
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                gm_set_u32(R(30) + R(0), R(29));
            }
        }
        NV_R(26, gm_u32(R(26) + 12));
    }
    R(0) = 2;
    R(3) = R(31);
    R(4) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(5) = gm_u32(R(3) + 1640);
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
        gm_set_u32(R(3) + 1640, R(0));
        R(5) = gm_u32(R(3) + 1644);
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
        gm_set_u32(R(3) + 1644, R(0));
        R(3) = R(3) + 8;
        R(4) = R(4) + 8;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    if (CMPS(R(6), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 1538));
        st16(base, (R(31) + 1524), R(0));
    }
    R(11) = sp + 48;
}

/* 0x8084D2D0: not read further (by use): no calls; fields + 258, + 840, + 1594, + 1620 */
static void lis_4d2d0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1620);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 840);
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = (int16_t)ld16(base, (R(3) + 258));
            R(0) = R(0) + R(4);
            st16(base, (R(3) + 258), R(0));
        } else {
            R(0) = (int16_t)ld16(base, (R(3) + 258));
            R(0) = R(0) - R(4);
            st16(base, (R(3) + 258), R(0));
        }
    }
    R(0) = gm_u8(R(3) + 840);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = (int16_t)ld16(base, (R(3) + 1594));
        R(0) = R(0) + R(4);
        st16(base, (R(3) + 1594), R(0));
        return;
    }
    R(0) = (int16_t)ld16(base, (R(3) + 1594));
    R(0) = R(0) - R(4);
    st16(base, (R(3) + 1594), R(0));
}

/* 0x8084D330: daLiftSpinRotation_c::initializeState_Wait (its StateID's, sinit) */
static void lis_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x8084D340: daLiftSpinRotation_c::finalizeState_Wait (its StateID's, sinit) */
static void lis_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8084D350: daLiftSpinRotation_c::executeState_Wait (its StateID's, sinit) */
static void lis_executeState_Wait(GM_CTX) {
    I2_FN(0x8084D350u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 228);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084D374u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 2) == 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 1706));
        R(3) = R(31);
        R(0) = (uint32_t)-(int32_t)R(0);
        R(4) = (int16_t)R(0);
        BL(0x8084D390u, hle_fn_2_DFB20);
        R(0) = (int16_t)ld16(base, (R(31) + 1538));
        st16(base, (R(31) + 1524), R(0));
        R(3) = R(31) + 916;
        R(4) = LIS_SID_ORDERMOVE;
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084D3B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8084D3D0: daLiftSpinRotation_c::initializeState_OrderMove (its StateID's, sinit) */
static void lis_initializeState_OrderMove(GM_CTX) {
    R(0) = gm_u32(R(3) + 1624);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(R(3) + 1616);
        R(0) = 0;
        gm_set_u8(R(3) + 840, (uint8_t)R(0));
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(4) = LIS_RO_9120;
        LFS(0, R(4) + R(0));
        STFS(R(3) + 236, 0);
        return;
    }
    R(5) = gm_u32(R(3) + 1616);
    R(0) = 1;
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = LIS_RO_9120;
    LFS(0, R(4) + R(0));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + 236, 0);
}

/* 0x8084D430: daLiftSpinRotation_c::finalizeState_OrderMove (its StateID's, sinit) */
static void lis_finalizeState_OrderMove(GM_CTX) {
    return;
}

/* 0x8084D440: daLiftSpinRotation_c::executeState_OrderMove (its StateID's, sinit) */
static void lis_executeState_OrderMove(GM_CTX) {
    I2_FN(0x8084D440u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    BL(0x8084D464u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 228);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084D478u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(28) + 1624);
    NV_R(31, R(3));
    R(0) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int skip_55 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(28) + 1572);
        LFS(1, R(28) + 1608);
        LFS(0, R(28) + AC_POS_Y);
        FS(1, F(2) + F(1));
        if (!wm_fle(GM_PASS, 1, 0)) {
            skip_55 = 1;
        }
        if (!skip_55) {
            R(0) = 1;
            skip_55 = 1;
        }
    }
    if (!skip_55) {
        LFS(2, R(28) + 1572);
        LFS(1, R(28) + 1608);
        LFS(0, R(28) + AC_POS_Y);
        FS(1, F(2) - F(1));
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 1;
        }
    }
    if (CMPS(R(0), 0) != 0) {
        R(0) = 2;
        STFS(R(28) + AC_POS_Y, 1);
        R(3) = R(28) + 916;
        gm_set_u8(R(28) + 1705, (uint8_t)R(0));
        R(4) = LIS_SID_ORDERWAIT;
        R(12) = gm_u32(R(28) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084D500u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u32(R(28) + 1620);
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(4), 0) == 0) {
            R(3) = 0x80430000u;
            NV_R(30, gm_u32(R(28) + 0));
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 16;
            R(4) = R(28) + AC_POS_X;
            BL(0x8084D530u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = R(30);
            R(6) = sp + 16;
            R(4) = 704;
            R(7) = 0;
            BL(0x8084D548u, fn_80199390);
        } else {
            R(3) = 0x80430000u;
            NV_R(29, gm_u32(R(28) + 0));
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 8;
            R(4) = R(28) + AC_POS_X;
            BL(0x8084D564u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = R(29);
            R(6) = sp + 8;
            R(4) = 705;
            R(7) = 0;
            BL(0x8084D57Cu, fn_80199390);
        }
    }
    if (CMPS(R(31), 2) == 0) {
        R(0) = (int16_t)ld16(base, (R(28) + 1706));
        R(3) = R(28);
        R(0) = (uint32_t)-(int32_t)R(0);
        R(4) = (int16_t)R(0);
        BL(0x8084D598u, hle_fn_2_DFB20);
        return;
    }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = LIS_SID_ORDERWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8084D5B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8084D5E0: daLiftSpinRotation_c::initializeState_OrderWait (its StateID's, sinit) */
static void lis_initializeState_OrderWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1636, R(0));
}

/* 0x8084D5F0: daLiftSpinRotation_c::finalizeState_OrderWait (its StateID's, sinit) */
static void lis_finalizeState_OrderWait(GM_CTX) {
    return;
}

/* 0x8084D600: daLiftSpinRotation_c::executeState_OrderWait (its StateID's, sinit) */
static void lis_executeState_OrderWait(GM_CTX) {
    I2_FN(0x8084D600u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1636);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1636, R(0));
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 228);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084D63Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1636);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 1704, (uint8_t)R(0));
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(31) + 916);
        R(4) = LIS_SID_REVERSEMOVE;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084D66Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(3), 2) == 0) {
        LFS(1, R(31) + 1572);
        LFS(0, R(31) + 1608);
        LFS(2, R(31) + AC_POS_Y);
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = (int16_t)ld16(base, (R(31) + 1706));
            R(3) = R(31);
            R(0) = (uint32_t)-(int32_t)R(0);
            R(4) = (int16_t)R(0);
            BL(0x8084D6A4u, hle_fn_2_DFB20);
            R(0) = (int16_t)ld16(base, (R(31) + 1538));
            st16(base, (R(31) + 1524), R(0));
            R(3) = R(31) + 916;
            R(4) = LIS_SID_ORDERMOVE;
            R(12) = gm_u32(R(31) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8084D6C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8084D6E0: daLiftSpinRotation_c::initializeState_ReverseMove (its StateID's, sinit) */
static void lis_initializeState_ReverseMove(GM_CTX) {
    R(0) = gm_u8(R(3) + 1704);
    R(5) = LIS_RO_9098;
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 1624);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(5) + 148);
            R(0) = 1;
            STFS(R(3) + 236, 0);
            gm_set_u8(R(3) + 840, (uint8_t)R(0));
        } else {
            LFS(0, R(5) + 152);
            R(0) = 0;
            STFS(R(3) + 236, 0);
            gm_set_u8(R(3) + 840, (uint8_t)R(0));
        }
        LFS(0, R(3) + 236);
        STFS(R(3) + 1612, 0);
        R(0) = (int16_t)ld16(base, (R(3) + 1538));
        st16(base, (R(3) + 1524), R(0));
        return;
    }
    R(0) = gm_u32(R(3) + 1624);
    R(4) = 10;
    gm_set_u32(R(3) + 1632, R(4));
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(5) + 156);
        R(0) = 1;
        LFS(0, R(5) + 148);
        STFS(R(3) + 236, 1);
        STFS(R(3) + 1612, 0);
        gm_set_u8(R(3) + 840, (uint8_t)R(0));
        R(0) = (int16_t)ld16(base, (R(3) + 1538));
        st16(base, (R(3) + 1524), R(0));
        return;
    }
    LFS(1, R(5) + 160);
    R(0) = 0;
    LFS(0, R(5) + 152);
    STFS(R(3) + 236, 1);
    STFS(R(3) + 1612, 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 1538));
    st16(base, (R(3) + 1524), R(0));
}

/* 0x8084D790: daLiftSpinRotation_c::finalizeState_ReverseMove (its StateID's, sinit) */
static void lis_finalizeState_ReverseMove(GM_CTX) {
    return;
}

/* 0x8084D7A0: daLiftSpinRotation_c::executeState_ReverseMove (its StateID's, sinit) */
static void lis_executeState_ReverseMove(GM_CTX) {
    I2_FN(0x8084D7A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1632);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1632, R(0));
    }
    R(0) = gm_u32(R(3) + 1632);
    if (CMPS(R(0), 0) == 0) {
        LFS(2, R(3) + 236);
        LFS(1, R(3) + 1612);
        cr_fcmp(ctx, 0, F(2), F(1));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 1624);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 0x80940000u;
                LFS(0, F_0_08);
                FS(0, F(2) + F(0));
                STFS(R(3) + 236, 0);
                if (wm_fge(GM_PASS, 0, 1)) {
                    STFS(R(3) + 236, 1);
                }
            } else {
                R(4) = 0x80940000u;
                LFS(0, F_0_08);
                FS(0, F(2) - F(0));
                STFS(R(3) + 236, 0);
                if (wm_fle(GM_PASS, 0, 1)) {
                    STFS(R(3) + 236, 1);
                }
            }
        }
    }
    R(3) = R(31);
    BL(0x8084D844u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 228);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084D858u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1624);
    R(4) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_56 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 1572);
        LFS(0, R(31) + AC_POS_Y);
        if (!wm_fge(GM_PASS, 1, 0)) {
            skip_56 = 1;
        }
        if (!skip_56) {
            R(4) = 1;
            skip_56 = 1;
        }
    }
    if (!skip_56) {
        LFS(1, R(31) + 1572);
        LFS(0, R(31) + AC_POS_Y);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(1, R(31) + 1572);
        LFS(0, F_0_90E4);
        R(0) = 0;
        STFS(R(31) + AC_POS_Y, 1);
        R(3) = R(31) + 916;
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = LIS_SID_WAIT;
        gm_set_u8(R(31) + 1705, (uint8_t)R(0));
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084D8DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(3), 2) == 0) {
        R(0) = gm_u8(R(31) + 1705);
        if (CMPS(R(0), 0) == 0) {
            R(0) = (int16_t)ld16(base, (R(31) + 1706));
            R(3) = R(31);
            R(0) = (uint32_t)-(int32_t)R(0);
            R(4) = (int16_t)R(0);
            BL(0x8084D908u, hle_fn_2_DFB20);
            R(0) = (int16_t)ld16(base, (R(31) + 1538));
            st16(base, (R(31) + 1524), R(0));
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LIS_SID_ORDERMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8084D92Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u8(R(31) + 1705);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u8(R(31) + 1705, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 1705);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(31) + 1620);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80430000u;
            NV_R(30, gm_u32(R(31) + 0));
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 8;
            R(4) = R(31) + AC_POS_X;
            BL(0x8084D974u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = R(30);
            R(6) = sp + 8;
            R(4) = 706;
            R(7) = 0;
            BL(0x8084D98Cu, fn_80199390);
        }
        R(3) = R(31);
        R(4) = -819;
        BL(0x8084D998u, hle_fn_2_DFB20);
    }
}

/* 0x8084D9C0: daLiftSpinRotation_c::dtor (vtable 0x80969AB8 + 0x48) */
static void lis_dtor(GM_CTX) {
    I2_FN(0x8084D9C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1708;
        BL(0x8084D9F0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1140;
        R(4) = D_807D6860;
        R(5) = 96;
        R(6) = 4;
        BL(0x8084DA08u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1076;
        R(4) = -1;
        BL(0x8084DA14u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1012;
        R(4) = -1;
        BL(0x8084DA20u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 980;
        R(4) = -1;
        BL(0x8084DA2Cu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x8084DA40u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8084DA50u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8084DA70: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lis_sinit(GM_CTX) {
    I2_FN(0x8084DA70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, LIS_PROFILE);
    R(3) = R(29) + 360;
    NV_R(27, gm_u32(R(29) + 360));
    R(6) = R(29) + 372;
    R(5) = R(29) + 384;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LIS_BSS_BE00);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 504;
    R(10) = gm_u32(R(29) + 372);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 384);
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
    BL(0x8084DAF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, LIS_DATA_9CD4);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80850000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 8784;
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
    BL(0x8084DB5Cu, __register_global_object_8076D820);
    R(3) = R(29) + 396;
    R(6) = R(29) + 408;
    R(5) = R(29) + 420;
    NV_R(27, gm_u32(R(29) + 396));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 544;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 408);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 420);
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
    BL(0x8084DBBCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 8784;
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
    BL(0x8084DC18u, __register_global_object_8076D820);
    R(3) = R(29) + 432;
    R(6) = R(29) + 444;
    R(5) = R(29) + 456;
    NV_R(27, gm_u32(R(29) + 432));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 584;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 444);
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
    BL(0x8084DC78u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 8784;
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
    BL(0x8084DCD4u, __register_global_object_8076D820);
    R(3) = R(29) + 468;
    R(6) = R(29) + 480;
    R(5) = R(29) + 492;
    NV_R(27, gm_u32(R(29) + 468));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 624;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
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
    BL(0x8084DD34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 8784;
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
    BL(0x8084DD90u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x8084DF30: the profile's build (AC_LIFT_SPINROTATION_SYNC): new daLiftSpinRotationSync_c, its constructor inlined (the vtable 0x80969D18) */
static void liss_build(GM_CTX) {
    I2_FN(0x8084DF30u);
    R(3) = 1800;
    BL(0x8084DF4Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8084DF5Cu, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        R(3) = R(30) + 980;
        R(4) = LIS_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8084DF78u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(30) + 1008, R(31));
        R(3) = R(30) + 1012;
        BL(0x8084DF84u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1076;
        BL(0x8084DF8Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1140;
        R(6) = 96;
        R(4) = STANDONTOPCOLLIDER___CT;
        R(5) = D_807D6860;
        R(7) = 4;
        BL(0x8084DFACu, __construct_array_802DC9A0);
        R(3) = R(30) + 1708;
        BL(0x8084DFB4u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = LISS_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
    }
    R(3) = R(30);
}

/* 0x8084DFE0: daLiftSpinRotationSync_c::create (vtable 0x80969D18 + 0x8) */
static void liss_create(GM_CTX) {
    I2_FN(0x8084DFE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x43300000u;
    R(0) = 1;
    NV_R(31, R(3));
    NV_R(30, LISS_RO_9150);
    gm_set_u32(sp + 16, R(4));
    gm_set_u32(sp + 24, R(4));
    gm_set_u32(R(3) + 1620, R(0));
    BL(0x8084E024u, hle_fn_2_E0C40);
    R(0) = 56;
    NV_R(29, gm_u32(R(31) + FB_PARAM));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    R(0) = 112;
    R(5) = rotl32(R(29), 4) & 0xFu;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = (R(30) + 40); FU(2) = ld64(base, ea_); }
    R(4) = rotl32(R(29), 8) & 0xFu;
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    R(0) = rotl32(R(29), 28) & 0xFu;
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(3) = R(31);
    FS(31, F(1) - F(2));
    gm_set_u32(R(31) + 1788, R(5));
    FS(0, F(0) - F(2));
    gm_set_u32(R(31) + 1624, R(4));
    FU(1) = FU(31);
    gm_set_u32(R(31) + 1616, R(0));
    STFS(R(31) + 1604, 0);
    BL(0x8084E07Cu, hle_fn_2_DF510);
    LFS(4, R(31) + AC_POS_X);
    R(0) = 0;
    LFS(0, R(30) + 24);
    R(3) = rotl32(R(29), 16) & 0xFFu;
    CR0(ctx, R(3));
    FS(1, F(4) + F(31));
    LFS(3, R(31) + AC_POS_Y);
    LFS(2, R(31) + AC_POS_Z);
    R(4) = rotl32(R(29), 24) & 0xFFu;
    STFS(R(31) + 1568, 4);
    STFS(R(31) + 1572, 3);
    STFS(R(31) + 1576, 2);
    STFS(R(31) + 1548, 3);
    STFS(R(31) + 1552, 2);
    STFS(R(31) + 1544, 1);
    STFS(R(31) + 1556, 0);
    STFS(R(31) + 1560, 0);
    STFS(R(31) + 1564, 0);
    st16(base, (R(31) + 1592), R(0));
    st16(base, (R(31) + 1594), R(0));
    st16(base, (R(31) + 1596), R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 8;
    }
    if (CMPS(R(4), 0) == 0) {
        R(4) = 8;
    }
    gm_set_u32(sp + 20, R(4));
    R(0) = gm_u32(R(31) + 1788);
    { uint32_t ea_ = (R(30) + 48); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(30) + 28);
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(R(31) + 1608, 0);
    if (CR_BIT(ctx, 2)) {
        if (CMPU(R(3), R(4)) > 0) {
            R(3) = R(4);
        }
        gm_set_u32(sp + 28, R(3));
        { uint32_t ea_ = (R(30) + 48); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        LFS(1, R(30) + 28);
        FS(2, F(0) - F(2));
        LFS(0, R(31) + AC_POS_Y);
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_Y, 0);
    }
    R(4) = R(30) + 8;
    LFS(5, R(30) + 8);
    LFS(4, R(4) + 4);
    R(0) = 128;
    LFS(2, R(4) + 12);
    R(3) = R(31) + 1524;
    LFS(3, R(4) + 8);
    R(4) = 64;
    LFS(1, R(30) + 32);
    R(5) = 32;
    LFS(0, R(30) + 36);
    R(6) = 2;
    STFS(R(31) + 800, 5);
    R(7) = 2048;
    R(8) = 0;
    R(9) = 0;
    STFS(R(31) + 804, 4);
    R(10) = 8;
    STFS(R(31) + 792, 3);
    STFS(R(31) + 796, 2);
    STFS(R(31) + 808, 1);
    STFS(R(31) + 812, 0);
    gm_set_u32(sp + 8, R(0));
    BL(0x8084E198u, fn_800DF860);
    R(3) = R(31);
    BL(0x8084E1A0u, hle_fn_2_E0CA0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LISS_SID_SEARCHID;
        ctx->ctr = R(12);
        { ctx->lr = 0x8084E1C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31);
        BL(0x8084E1D4u, hle_fn_2_E0D00);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LIS_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8084E1F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x8084E220: daLiftSpinRotationSync_c::execute (vtable 0x80969D18 + 0x20) */
static void liss_execute(GM_CTX) {
    I2_FN(0x8084E220u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8084E248u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8084E250u, hle_fn_2_DF940);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1524;
    R(7) = R(4) - 28492;
    R(8) = (int16_t)ld16(base, (LISS_RO_90B4));
    R(6) = (int16_t)ld16(base, (R(7) + 2));
    R(5) = (int16_t)ld16(base, (R(7) + 4));
    R(4) = (int16_t)ld16(base, (R(7) + 6));
    R(0) = (int16_t)ld16(base, (R(7) + 8));
    st16(base, (R(31) + 1538), R(8));
    st16(base, (R(31) + 1528), R(6));
    st16(base, (R(31) + 1530), R(5));
    st16(base, (R(31) + 1534), R(4));
    st16(base, (R(31) + 1536), R(0));
    BL(0x8084E288u, fn_800DF890);
    R(12) = gm_u32(R(31) + 1236);
    R(3) = R(31) + 1236;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084E29Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1332);
    R(3) = R(31) + 1332;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084E2B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1428);
    R(3) = R(31) + 1428;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084E2C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 1576);
    R(3) = R(31);
    LFS(0, R(31) + AC_POS_Z);
    R(4) = 0;
    LFS(2, R(31) + 1572);
    FS(3, F(1) - F(0));
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, R(31) + 1568);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + AC_POS_X);
    STFS(sp + 16, 3);
    FS(0, F(1) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(R(31) + 1580, 0);
    STFS(R(31) + 1584, 2);
    STFS(R(31) + 1588, 3);
    BL(0x8084E30Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = R(31);
    BL(0x8084E314u, hle_fn_2_DF1A0);
    R(3) = R(31);
    BL(0x8084E31Cu, hle_fn_2_DF290);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8084E340: daLiftSpinRotationSync_c::draw (vtable 0x80969D18 + 0x2C) */
static void liss_draw(GM_CTX) {
    I2_FN(0x8084E340u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1012);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1012;
    { ctx->lr = 0x8084E368u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1076);
    R(3) = R(31) + 1076;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084E37Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8084E3A0: daLiftSpinRotationSync_c::doDelete (vtable 0x80969D18 + 0x14) */
static void liss_doDelete(GM_CTX) {
    I2_FN(0x8084E3A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1236;
    BL(0x8084E3BCu, fn_800DAED0);
    R(3) = R(31) + 1332;
    BL(0x8084E3C4u, fn_800DAED0);
    R(3) = R(31) + 1428;
    BL(0x8084E3CCu, fn_800DAED0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8084E3F0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, lis_createModel_cc00, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void liss_createModel_e3f0(GM_CTX) {
    I2_FN(0x8084E3F0u);
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 980;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8084E420u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = R(31);
    BL(0x8084E428u, hle_fn_2_DF450);
    R(3) = R(31) + 980;
    BL(0x8084E430u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8084E450: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 1788 */
static void liss_4e450(GM_CTX) {
    I2_FN(0x8084E450u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 503;
        BL(0x8084E48Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(31) + 1788);
        R(0) = gm_u32(R(3) + 1784);
        if (CMPS(R(4), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x8084E4B0: not read further (by use): no calls */
static void liss_4e4b0(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 1792, R(0));
}

/* 0x8084E4C0: not read further (by use): calls search__7fBase_cFUi; fields + 1706, + 1792 */
static void liss_4e4c0(GM_CTX) {
    I2_FN(0x8084E4C0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1792);
    BL(0x8084E4DCu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = (int16_t)ld16(base, (R(3) + 1706));
        st16(base, (R(31) + 1706), R(0));
        R(3) = gm_u32(R(3) + 1628);
    }
}

/* 0x8084E510: daLiftSpinRotationSync_c::initializeState_SearchID (its StateID's, sinit) */
static void liss_initializeState_SearchID(GM_CTX) {
    return;
}

/* 0x8084E520: daLiftSpinRotationSync_c::finalizeState_SearchID (its StateID's, sinit) */
static void liss_finalizeState_SearchID(GM_CTX) {
    return;
}

/* 0x8084E530: daLiftSpinRotationSync_c::executeState_SearchID (its StateID's, sinit) */
static void liss_executeState_SearchID(GM_CTX) {
    I2_FN(0x8084E530u);
    NV_R(31, R(3));
    BL(0x8084E548u, hle_fn_2_E0CA0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8084E55Cu, hle_fn_2_E0D00);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LIS_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8084E578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8084E590: daLiftSpinRotationSync_c::dtor (vtable 0x80969D18 + 0x48) */
static void liss_dtor(GM_CTX) {
    I2_FN(0x8084E590u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1708;
        BL(0x8084E5C4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1140;
        R(4) = D_807D6860;
        R(5) = 96;
        R(6) = 4;
        BL(0x8084E5DCu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1076;
        R(4) = -1;
        BL(0x8084E5E8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1012;
        R(4) = -1;
        BL(0x8084E5F4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 980;
        R(4) = -1;
        BL(0x8084E600u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x8084E614u, __dt__13dActorState_cFv_800671B0);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8084E624u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8084E640: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void liss_sinit(GM_CTX) {
    I2_FN(0x8084E640u);
    gptr sp = gm_frame_sp;
    R(7) = LISS_PROFILE;
    R(3) = R(7) + 248;
    R(6) = R(7) + 260;
    R(5) = R(7) + 272;
    R(4) = R(7) + 284;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 248));
    R(10) = gm_u32(R(7) + 260);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 16624;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 272);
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
    BL(0x8084E6C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 16624;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, LISS_DATA_9E50);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_8084E750;
    R(9) = gm_u32(sp + 24);
    R(5) = LISS_BSS_BF00;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 16624, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8084E730u, __register_global_object_8076D820);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o10_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj10) */
GM_HLE_INT (fn_2_D1350, A(0), LRBC_SIZE) { lrbc_build(GM_PASS); }
GM_HLE_INT (fn_2_D13A0, A(0), LRBC_SIZE) { lrbc_create(GM_PASS); }
GM_HLE_INT (fn_2_D13B0, A(0), LRBC_SIZE) { lrbc_execute(GM_PASS); }
GM_HLE_INT (fn_2_D13C0, A(0), LRBC_SIZE) { lrbc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_D1420, A(0), LRS_SIZE) { lrs_build(GM_PASS); }
GM_HLE_VOID(fn_2_D1450, A(0), LRS_SIZE) { lrs_build_seesaw(GM_PASS); }
GM_HLE_INT (fn_2_D1480, A(0), LRS_SIZE) { lrs_ctor(GM_PASS); }
GM_HLE_INT (fn_2_D1550, A(0), LRS_SIZE) { lrs_mvt8188_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_D1590, A(0), LRS_SIZE) { lrs_create(GM_PASS); }
GM_HLE_INT (fn_2_D16E0, A(0), LRS_SIZE) { lrs_execute(GM_PASS); }
GM_HLE_INT (fn_2_D1770, A(0), LRS_SIZE) { lrs_draw(GM_PASS); }
GM_HLE_INT (fn_2_D17A0, A(0), LRS_SIZE) { lrs_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_D17D0, A(0), LRS_SIZE) { lrs_mvt8188_C(GM_PASS); }
GM_HLE_VOID(fn_2_D1970, A(0), LRS_SIZE) { lrs_calcModel_f120(GM_PASS); }
GM_HLE_VOID(fn_2_D19F0, A(0), LRS_SIZE) { lrs_createModel_f1a0(GM_PASS); }
GM_HLE_VOID(fn_2_D1BB0, A(0), LRS_SIZE) { lrs_effect_f360(GM_PASS); }
GM_HLE_VOID(fn_2_D1C10, A(0), LRS_SIZE) { lrs_3f3c0(GM_PASS); }
GM_HLE_INT (fn_2_D1D50, A(0), LRS_SIZE) { lrs_3f500(GM_PASS); }
GM_HLE_VOID(fn_2_D1DB0, A(0), LRS_SIZE) { lrs_3f560(GM_PASS); }
GM_HLE_VOID(fn_2_D1DD0, A(0), LRS_SIZE) { lrs_3f580(GM_PASS); }
GM_HLE_VOID(fn_2_D2080, A(0), LRS_SIZE) { lrs_3f830(GM_PASS); }
GM_HLE_INT (fn_2_D20B0, A(0), LRS_SIZE) { lrs_3f860(GM_PASS); }
GM_HLE_VOID(fn_2_D2190, A(0), LRS_SIZE) { lrs_3f940(GM_PASS); }
GM_HLE_VOID(fn_2_D2208, A(0), LRS_SIZE) { lrs_noop_3f9b8(GM_PASS); }
GM_HLE_VOID(fn_2_D2210, A(0), LRS_SIZE) { lrs_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D2260, A(0), LRS_SIZE) { lrs_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D2270, A(0), LRS_SIZE) { lrs_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_D23E0, A(0), LRS_SIZE) { lrs_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_D2490, A(0), LRS_SIZE) { lrs_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_D2720, A(0), LRX_SIZE) { lrx_build(GM_PASS); }
GM_HLE_INT (fn_2_D2750, A(0), LRX_SIZE) { lrx_ctor(GM_PASS); }
GM_HLE_INT (fn_2_D2860, A(0), LRX_SIZE) { lrx_mvt83B0_dtor(GM_PASS); }
GM_HLE_INT (fn_2_D28A0, A(0), LRX_SIZE) { lrx_create(GM_PASS); }
GM_HLE_INT (fn_2_D2B80, A(0), LRX_SIZE) { lrx_execute(GM_PASS); }
GM_HLE_INT (fn_2_D2DB0, A(0), LRX_SIZE) { lrx_draw(GM_PASS); }
GM_HLE_INT (fn_2_D2E10, A(0), LRX_SIZE) { lrx_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_D2E60, A(0), LRX_SIZE) { lrx_calcModel_610(GM_PASS); }
GM_HLE_VOID(fn_2_D2F00, A(0), LRX_SIZE) { lrx_mvt83B0_C(GM_PASS); }
GM_HLE_VOID(fn_2_D3090, A(0), LRX_SIZE) { lrx_createModel_840(GM_PASS); }
GM_HLE_VOID(fn_2_D3250, A(0), LRX_SIZE) { lrx_40a00(GM_PASS); }
GM_HLE_VOID(fn_2_D3390, A(0), LRX_SIZE) { lrx_effect_b40(GM_PASS); }
GM_HLE_VOID(fn_2_D33F0, A(0), LRX_SIZE) { lrx_40ba0(GM_PASS); }
GM_HLE_VOID(fn_2_D3420, A(0), LRX_SIZE) { lrx_40bd0(GM_PASS); }
GM_HLE_INT (fn_2_D3560, A(0), LRX_SIZE) { lrx_40d10(GM_PASS); }
GM_HLE_INT (fn_2_D36B0, A(0), LRX_SIZE) { lrx_40e60(GM_PASS); }
GM_HLE_INT (fn_2_D3720, A(0), LRX_SIZE) { lrx_40ed0(GM_PASS); }
GM_HLE_INT (fn_2_D3770, A(0), LRX_SIZE) { lrx_40f20(GM_PASS); }
GM_HLE_VOID(fn_2_D37B0, A(0), LRX_SIZE) { lrx_40f60(GM_PASS); }
GM_HLE_INT (fn_2_D37E0, A(0), LRX_SIZE) { lrx_40f90(GM_PASS); }
GM_HLE_VOID(fn_2_D38C0, A(0), LRX_SIZE) { lrx_playSound_1070(GM_PASS); }
GM_HLE_VOID(fn_2_D3940, A(0), LRX_SIZE) { lrx_410f0(GM_PASS); }
GM_HLE_VOID(fn_2_D39A0, A(0), LRX_SIZE) { lrx_41150(GM_PASS); }
GM_HLE_VOID(fn_2_D3A18, A(0), LRX_SIZE) { lrx_noop_411c8(GM_PASS); }
GM_HLE_VOID(fn_2_D3A20, A(0), LRX_SIZE) { lrx_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D3A30, A(0), LRX_SIZE) { lrx_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D3A40, A(0), LRX_SIZE) { lrx_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D3AE0, A(0), LRX_SIZE) { lrx_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D3AF0, A(0), LRX_SIZE) { lrx_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D3B00, A(0), LRX_SIZE) { lrx_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D3E10, A(0), LRX_SIZE) { lrx_initializeState_End(GM_PASS); }
GM_HLE_VOID(fn_2_D3E20, A(0), LRX_SIZE) { lrx_finalizeState_End(GM_PASS); }
GM_HLE_VOID(fn_2_D3E30, A(0), LRX_SIZE) { lrx_executeState_End(GM_PASS); }
GM_HLE_INT (fn_2_D3E40, A(0), LRX_SIZE) { lrx_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_D3F90, A(0), LRX_SIZE) { lrx_sinit(GM_PASS); }
GM_HLE_INT (fn_2_D4390, A(0), LRH_SIZE) { lrh_build(GM_PASS); }
GM_HLE_INT (fn_2_D4430, A(0), LRH_SIZE) { lrh_create(GM_PASS); }
GM_HLE_INT (fn_2_D4750, A(0), LRH_SIZE) { lrh_execute(GM_PASS); }
GM_HLE_INT (fn_2_D4840, A(0), LRH_SIZE) { lrh_draw(GM_PASS); }
GM_HLE_VOID(fn_2_D4880, A(0), LRH_SIZE) { lrh_postDraw(GM_PASS); }
GM_HLE_INT (fn_2_D4890, A(0), LRH_SIZE) { lrh_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_D48C0, A(0), LRH_SIZE) { lrh_ActorDrawCullCheck(GM_PASS); }
GM_HLE_VOID(fn_2_D4900, A(0), LRH_SIZE) { lrh_effect_20b0(GM_PASS); }
GM_HLE_VOID(fn_2_D49D0, A(0), LRH_SIZE) { lrh_initializeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_D4A10, A(0), LRH_SIZE) { lrh_finalizeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_D4A30, A(0), LRH_SIZE) { lrh_executeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_D4AD0, A(0), LRH_SIZE) { lrh_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D4AE0, A(0), LRH_SIZE) { lrh_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D4AF0, A(0), LRH_SIZE) { lrh_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D4BD0, A(0), LRH_SIZE) { lrh_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_D4C00, A(0), LRH_SIZE) { lrh_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_D4C10, A(0), LRH_SIZE) { lrh_executeState_Fall(GM_PASS); }
GM_HLE_INT (fn_2_D4CC0, A(0), LRH_SIZE) { lrh_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_D4D70, A(0), LRH_SIZE) { lrh_sinit(GM_PASS); }
GM_HLE_INT (fn_2_D5170, A(0), LRO_SIZE) { lro_build(GM_PASS); }
GM_HLE_INT (fn_2_D5290, A(0), LRO_SIZE) { lro_stateIf8858_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_D52D0, A(0), LRO_SIZE) { lro_42a80(GM_PASS); }
GM_HLE_VOID(fn_2_D52E0, A(0), LRO_SIZE) { lro_42a90(GM_PASS); }
GM_HLE_INT (fn_2_D5300, A(0), LRO_SIZE) { lro_42ab0(GM_PASS); }
GM_HLE_VOID(fn_2_D5330, A(0), LRO_SIZE) { lro_42ae0(GM_PASS); }
GM_HLE_VOID(fn_2_D5420, A(0), LRO_SIZE) { lro_42bd0(GM_PASS); }
GM_HLE_VOID(fn_2_D5430, A(0), LRO_SIZE) { lro_42be0(GM_PASS); }
GM_HLE_VOID(fn_2_D5450, A(0), LRO_SIZE) { lro_42c00(GM_PASS); }
GM_HLE_INT (fn_2_D5460, A(0), LRO_SIZE) { lro_42c10(GM_PASS); }
GM_HLE_VOID(fn_2_D5480, A(0), LRO_SIZE) { lro_42c30(GM_PASS); }
GM_HLE_VOID(fn_2_D5560, A(0), LRO_SIZE) { lro_createModel_2d10(GM_PASS); }
GM_HLE_VOID(fn_2_D56F0, A(0), LRO_SIZE) { lro_setAnim_2ea0(GM_PASS); }
GM_HLE_VOID(fn_2_D5790, A(0), LRO_SIZE) { lro_calcModel_2f40(GM_PASS); }
GM_HLE_VOID(fn_2_D5850, A(0), LRO_SIZE) { lro_43000(GM_PASS); }
GM_HLE_VOID(fn_2_D5970, A(0), LRO_SIZE) { lro_43120(GM_PASS); }
GM_HLE_VOID(fn_2_D5A90, A(0), LRO_SIZE) { lro_43240(GM_PASS); }
GM_HLE_VOID(fn_2_D5AE0, A(0), LRO_SIZE) { lro_43290(GM_PASS); }
GM_HLE_VOID(fn_2_D5B40, A(0), LRO_SIZE) { lro_playSound_32f0(GM_PASS); }
GM_HLE_VOID(fn_2_D5BE0, A(0), LRO_SIZE) { lro_43390(GM_PASS); }
GM_HLE_VOID(fn_2_D5C30, A(0), LRO_SIZE) { lro_433e0(GM_PASS); }
GM_HLE_INT (fn_2_D5C80, A(0), LRO_SIZE) { lro_43430(GM_PASS); }
GM_HLE_INT (fn_2_D5D10, A(0), LRO_SIZE) { lro_434c0(GM_PASS); }
GM_HLE_INT (fn_2_D5D90, A(0), LRO_SIZE) { lro_43540(GM_PASS); }
GM_HLE_VOID(fn_2_D5E00, A(0), LRO_SIZE) { lro_435b0(GM_PASS); }
GM_HLE_VOID(fn_2_D5E90, A(0), LRO_SIZE) { lro_43640(GM_PASS); }
GM_HLE_VOID(fn_2_D60A0, A(0), LRO_SIZE) { lro_43850(GM_PASS); }
GM_HLE_VOID(fn_2_D60F0, A(0), LRO_SIZE) { lro_438a0(GM_PASS); }
GM_HLE_VOID(fn_2_D6150, A(0), LRO_SIZE) { lro_43900(GM_PASS); }
GM_HLE_VOID(fn_2_D61A0, A(0), LRO_SIZE) { lro_43950(GM_PASS); }
GM_HLE_INT (fn_2_D63B0, A(0), LRO_SIZE) { lro_43b60(GM_PASS); }
GM_HLE_VOID(fn_2_D6410, A(0), LRO_SIZE) { lro_43bc0(GM_PASS); }
GM_HLE_VOID(fn_2_D6480, A(0), LRO_SIZE) { lro_43c30(GM_PASS); }
GM_HLE_VOID(fn_2_D64F0, A(0), LRO_SIZE) { lro_43ca0(GM_PASS); }
GM_HLE_VOID(fn_2_D6560, A(0), LRO_SIZE) { lro_setAnim_3d10(GM_PASS); }
GM_HLE_INT (fn_2_D6770, A(0), LRO_SIZE) { lro_43f20(GM_PASS); }
GM_HLE_INT (fn_2_D67C0, A(0), LRO_SIZE) { lro_43f70(GM_PASS); }
GM_HLE_INT (fn_2_D6830, A(0), LRO_SIZE) { lro_43fe0(GM_PASS); }
GM_HLE_INT (fn_2_D6A50, A(0), LRO_SIZE) { lro_44200(GM_PASS); }
GM_HLE_INT (fn_2_D6AF0, A(0), LRO_SIZE) { lro_create(GM_PASS); }
GM_HLE_INT (fn_2_D6C30, A(0), LRO_SIZE) { o10_selftest(GM_PASS); lro_execute(GM_PASS); }
GM_HLE_INT (fn_2_D6CE0, A(0), LRO_SIZE) { lro_draw(GM_PASS); }
GM_HLE_INT (fn_2_D6D10, A(0), LRO_SIZE) { lro_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_D6D40, A(0), LRO_SIZE) { lro_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D6D60, A(0), LRO_SIZE) { lro_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D6D70, A(0), LRO_SIZE) { lro_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D6DD0, A(0), LRO_SIZE) { lro_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D6DF0, A(0), LRO_SIZE) { lro_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D6E00, A(0), LRO_SIZE) { lro_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D6E80, A(0), LRO_SIZE) { lro_initializeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_2_D6EA0, A(0), LRO_SIZE) { lro_finalizeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_2_D6EB0, A(0), LRO_SIZE) { lro_executeState_Stop(GM_PASS); }
GM_HLE_INT (fn_2_D6F30, A(0), LRO_SIZE) { lro_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_D6FF0, A(0), LRO_SIZE) { lro_sinit(GM_PASS); }
GM_HLE_INT (fn_2_D7450, A(0), LRV_SIZE) { lrv_build(GM_PASS); }
GM_HLE_INT (fn_2_D74F0, A(0), LRV_SIZE) { lrv_create(GM_PASS); }
GM_HLE_INT (fn_2_D7810, A(0), LRV_SIZE) { lrv_execute(GM_PASS); }
GM_HLE_INT (fn_2_D78A0, A(0), LRV_SIZE) { lrv_draw(GM_PASS); }
GM_HLE_INT (fn_2_D78E0, A(0), LRV_SIZE) { lrv_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_D7910, A(0), LRV_SIZE) { lrv_effect_50c0(GM_PASS); }
GM_HLE_VOID(fn_2_D79E0, A(0), LRV_SIZE) { lrv_initializeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_D7A20, A(0), LRV_SIZE) { lrv_finalizeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_D7A50, A(0), LRV_SIZE) { lrv_executeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_D7AC0, A(0), LRV_SIZE) { lrv_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D7B10, A(0), LRV_SIZE) { lrv_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D7B20, A(0), LRV_SIZE) { lrv_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D7C00, A(0), LRV_SIZE) { lrv_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_D7C30, A(0), LRV_SIZE) { lrv_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_D7C40, A(0), LRV_SIZE) { lrv_executeState_Fall(GM_PASS); }
GM_HLE_INT (fn_2_D7CF0, A(0), LRV_SIZE) { lrv_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_D7DA0, A(0), LRV_SIZE) { lrv_sinit(GM_PASS); }
GM_HLE_INT (fn_2_D81A0, A(0), LR_SIZE) { lr_build(GM_PASS); }
GM_HLE_VOID(fn_2_D8240, A(0), LR_SIZE) { lr_create(GM_PASS); }
GM_HLE_INT (fn_2_D84F0, A(0), LR_SIZE) { lr_execute(GM_PASS); }
GM_HLE_INT (fn_2_D8560, A(0), LR_SIZE) { lr_draw(GM_PASS); }
GM_HLE_INT (fn_2_D8590, A(0), LR_SIZE) { lr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_D85C0, A(0), LR_SIZE) { lr_45d70(GM_PASS); }
GM_HLE_INT (fn_2_D8740, A(0), LR_SIZE) { lr_45ef0(GM_PASS); }
GM_HLE_VOID(fn_2_D87E0, A(0), LR_SIZE) { lr_noop_45f90(GM_PASS); }
GM_HLE_VOID(fn_2_D87F0, A(0), LR_SIZE) { lr_45fa0(GM_PASS); }
GM_HLE_VOID(fn_2_D8800, A(0), LR_SIZE) { lr_initializeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_D8850, A(0), LR_SIZE) { lr_finalizeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_D8860, A(0), LR_SIZE) { lr_executeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_D88A0, A(0), LR_SIZE) { lr_noop_46050(GM_PASS); }
GM_HLE_VOID(fn_2_D88B0, A(0), LR_SIZE) { lr_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D8910, A(0), LR_SIZE) { lr_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D8920, A(0), LR_SIZE) { lr_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_D89F0, A(0), LR_SIZE) { lr_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D8A60, A(0), LR_SIZE) { lr_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_D8A70, A(0), LR_SIZE) { lr_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_D8C90, A(0), LR_SIZE) { lr_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_D8D40, A(0), LR_SIZE) { lr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_D9140, A(0), LS_SIZE) { ls_build(GM_PASS); }
GM_HLE_VOID(fn_2_D9220, A(0), LS_SIZE) { ls_create(GM_PASS); }
GM_HLE_INT (fn_2_D9480, A(0), LS_SIZE) { ls_execute(GM_PASS); }
GM_HLE_INT (fn_2_D9520, A(0), LS_SIZE) { ls_draw(GM_PASS); }
GM_HLE_INT (fn_2_D9550, A(0), LS_SIZE) { ls_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_D9580, A(0), LS_SIZE) { ls_createModel_6d30(GM_PASS); }
GM_HLE_VOID(fn_2_D96F0, A(0), LS_SIZE) { ls_46ea0(GM_PASS); }
GM_HLE_VOID(fn_2_D9750, A(0), LS_SIZE) { ls_46f00(GM_PASS); }
GM_HLE_VOID(fn_2_D9870, A(0), LS_SIZE) { ls_47020(GM_PASS); }
GM_HLE_VOID(fn_2_D98B0, A(0), LS_SIZE) { ls_calcModel_7060(GM_PASS); }
GM_HLE_VOID(fn_2_D9AC0, A(0), LS_SIZE) { ls_noop_47270(GM_PASS); }
GM_HLE_VOID(fn_2_D9AD0, A(0), LS_SIZE) { ls_calcModel_7280(GM_PASS); }
GM_HLE_VOID(fn_2_D9D60, A(0), LS_SIZE) { ls_47510(GM_PASS); }
GM_HLE_VOID(fn_2_D9E50, A(0), LS_SIZE) { ls_47600(GM_PASS); }
GM_HLE_VOID(fn_2_D9EA0, A(0), LS_SIZE) { ls_47650(GM_PASS); }
GM_HLE_VOID(fn_2_D9F30, A(0), LS_SIZE) { ls_476e0(GM_PASS); }
GM_HLE_VOID(fn_2_D9F80, A(0), LS_SIZE) { ls_47730(GM_PASS); }
GM_HLE_VOID(fn_2_D9FF0, A(0), LS_SIZE) { ls_477a0(GM_PASS); }
GM_HLE_INT (fn_2_DA000, A(0), LS_SIZE) { ls_477b0(GM_PASS); }
GM_HLE_VOID(fn_2_DA0D0, A(0), LS_SIZE) { ls_initializeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_DA0F0, A(0), LS_SIZE) { ls_finalizeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_DA100, A(0), LS_SIZE) { ls_executeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_DA180, A(0), LS_SIZE) { ls_initializeState_HoldStop(GM_PASS); }
GM_HLE_VOID(fn_2_DA1B0, A(0), LS_SIZE) { ls_finalizeState_HoldStop(GM_PASS); }
GM_HLE_VOID(fn_2_DA1C0, A(0), LS_SIZE) { ls_executeState_HoldStop(GM_PASS); }
GM_HLE_VOID(fn_2_DA2D0, A(0), LS_SIZE) { ls_initializeState_HoldStopMove(GM_PASS); }
GM_HLE_VOID(fn_2_DA2E0, A(0), LS_SIZE) { ls_finalizeState_HoldStopMove(GM_PASS); }
GM_HLE_VOID(fn_2_DA2F0, A(0), LS_SIZE) { ls_executeState_HoldStopMove(GM_PASS); }
GM_HLE_VOID(fn_2_DA3E0, A(0), LS_SIZE) { ls_initializeState_HoldMove(GM_PASS); }
GM_HLE_VOID(fn_2_DA3F0, A(0), LS_SIZE) { ls_finalizeState_HoldMove(GM_PASS); }
GM_HLE_VOID(fn_2_DA400, A(0), LS_SIZE) { ls_executeState_HoldMove(GM_PASS); }
GM_HLE_VOID(fn_2_DA730, A(0), LS_SIZE) { ls_initializeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_DA740, A(0), LS_SIZE) { ls_finalizeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_DA768, A(0), LS_SIZE) { ls_noop_47f18(GM_PASS); }
GM_HLE_VOID(fn_2_DA770, A(0), LS_SIZE) { ls_executeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_DA820, A(0), LS_SIZE) { ls_initializeState_Release(GM_PASS); }
GM_HLE_VOID(fn_2_DA830, A(0), LS_SIZE) { ls_finalizeState_Release(GM_PASS); }
GM_HLE_VOID(fn_2_DA840, A(0), LS_SIZE) { ls_executeState_Release(GM_PASS); }
GM_HLE_VOID(fn_2_DA88C, A(0), LS_SIZE) { ls_noop_4803c(GM_PASS); }
GM_HLE_INT (fn_2_DA890, A(0), LS_SIZE) { ls_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_DA960, A(0), LS_SIZE) { ls_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_DAF90, A(0), LSS_SIZE) { lss_build(GM_PASS); }
GM_HLE_INT (fn_2_DAFC0, A(0), LSS_SIZE) { lss_ctor(GM_PASS); }
GM_HLE_INT (fn_2_DB0D0, A(0), LSS_SIZE) { lss_stateMgr_dtor_8880(GM_PASS); }
GM_HLE_INT (fn_2_DB140, A(0), LSS_SIZE) { lss_stateMgr_dtor_88f0(GM_PASS); }
GM_HLE_INT (fn_2_DB1A0, A(0), LSS_SIZE) { lss_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_DB1E0, A(0), LSS_SIZE) { lss_state_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_DB220, A(0), LSS_SIZE) { lss_create(GM_PASS); }
GM_HLE_INT (fn_2_DB460, A(0), LSS_SIZE) { lss_execute(GM_PASS); }
GM_HLE_VOID(fn_2_DB530, A(0), LSS_SIZE) { lss_48ce0(GM_PASS); }
GM_HLE_INT (fn_2_DB540, A(0), LSS_SIZE) { lss_draw(GM_PASS); }
GM_HLE_INT (fn_2_DB570, A(0), LSS_SIZE) { lss_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_DB5C0, A(0), LSS_SIZE) { lss_48d70(GM_PASS); }
GM_HLE_VOID(fn_2_DB8B0, A(0), LSS_SIZE) { lss_49060(GM_PASS); }
GM_HLE_VOID(fn_2_DB8D0, A(0), LSS_SIZE) { lss_49080(GM_PASS); }
GM_HLE_INT (fn_2_DB910, A(0), LSS_SIZE) { lss_490c0(GM_PASS); }
GM_HLE_VOID(fn_2_DB940, A(0), LSS_SIZE) { lss_initializeState_Hold(GM_PASS); }
GM_HLE_VOID(fn_2_DB950, A(0), LSS_SIZE) { lss_finalizeState_Hold(GM_PASS); }
GM_HLE_VOID(fn_2_DB960, A(0), LSS_SIZE) { lss_executeState_Hold(GM_PASS); }
GM_HLE_VOID(fn_2_DB970, A(0), LSS_SIZE) { lss_initializeState_Release(GM_PASS); }
GM_HLE_VOID(fn_2_DB9B0, A(0), LSS_SIZE) { lss_finalizeState_Release(GM_PASS); }
GM_HLE_VOID(fn_2_DB9C0, A(0), LSS_SIZE) { lss_executeState_Release(GM_PASS); }
GM_HLE_VOID(fn_2_DBA00, A(0), LSS_SIZE) { lss_initializeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_DBA40, A(0), LSS_SIZE) { lss_finalizeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_DBA50, A(0), LSS_SIZE) { lss_executeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_DBA60, A(0), LSS_SIZE) { lss_initializeState_Disp(GM_PASS); }
GM_HLE_VOID(fn_2_DBAA0, A(0), LSS_SIZE) { lss_finalizeState_Disp(GM_PASS); }
GM_HLE_VOID(fn_2_DBAB0, A(0), LSS_SIZE) { lss_executeState_Disp(GM_PASS); }
GM_HLE_INT (fn_2_DBB00, A(0), LSS_SIZE) { lss_dtor(GM_PASS); }
GM_HLE_INT (fn_2_DBBE0, A(0), LSS_SIZE) { lss_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_DBC40, A(0), LSS_SIZE) { lss_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_DBC50, A(0), LSS_SIZE) { lss_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_DBC70, A(0), LSS_SIZE) { lss_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_DBC90, A(0), LSS_SIZE) { lss_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_DBCB0, A(0), LSS_SIZE) { lss_49460(GM_PASS); }
GM_HLE_VOID(fn_2_DBCC0, A(0), LSS_SIZE) { lss_49470(GM_PASS); }
GM_HLE_VOID(fn_2_DBCD0, A(0), LSS_SIZE) { lss_49480(GM_PASS); }
GM_HLE_VOID(fn_2_DBCE0, A(0), LSS_SIZE) { lss_49490(GM_PASS); }
GM_HLE_VOID(fn_2_DBCF0, A(0), LSS_SIZE) { lss_494a0(GM_PASS); }
GM_HLE_VOID(fn_2_DBD00, A(0), LSS_SIZE) { lss_494b0(GM_PASS); }
GM_HLE_VOID(fn_2_DBD10, A(0), LSS_SIZE) { lss_494c0(GM_PASS); }
GM_HLE_VOID(fn_2_DBDB0, A(0), LSS_SIZE) { lss_sinit(GM_PASS); }
GM_HLE_INT (fn_2_DC1E0, A(0), LI_SIZE) { li_build(GM_PASS); }
GM_HLE_VOID(fn_2_DC250, A(0), LI_SIZE) { li_create(GM_PASS); }
GM_HLE_INT (fn_2_DC3C0, A(0), LI_SIZE) { li_execute(GM_PASS); }
GM_HLE_INT (fn_2_DC430, A(0), LI_SIZE) { li_draw(GM_PASS); }
GM_HLE_INT (fn_2_DC460, A(0), LI_SIZE) { li_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_DC490, A(0), LI_SIZE) { li_createModel_9c40(GM_PASS); }
GM_HLE_INT (fn_2_DC540, A(0), LI_SIZE) { li_49cf0(GM_PASS); }
GM_HLE_VOID(fn_2_DC630, A(0), LI_SIZE) { li_initializeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_DC660, A(0), LI_SIZE) { li_finalizeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_DC670, A(0), LI_SIZE) { li_executeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_DC6B0, A(0), LI_SIZE) { li_noop_49e60(GM_PASS); }
GM_HLE_VOID(fn_2_DC6C0, A(0), LI_SIZE) { li_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_DC720, A(0), LI_SIZE) { li_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_DC730, A(0), LI_SIZE) { li_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_DC8B0, A(0), LI_SIZE) { li_noop_4a060(GM_PASS); }
GM_HLE_VOID(fn_2_DC8C0, A(0), LI_SIZE) { li_calcModel_a070(GM_PASS); }
GM_HLE_INT (fn_2_DC950, A(0), LI_SIZE) { li_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_DC9E0, A(0), LI_SIZE) { li_sinit(GM_PASS); }
GM_HLE_INT (fn_2_DCD20, A(0), LSK_SIZE) { lsk_build(GM_PASS); }
GM_HLE_VOID(fn_2_DCDF0, A(0), LSK_SIZE) { lsk_create(GM_PASS); }
GM_HLE_INT (fn_2_DD080, A(0), LSK_SIZE) { lsk_execute(GM_PASS); }
GM_HLE_INT (fn_2_DD1D0, A(0), LSK_SIZE) { lsk_draw(GM_PASS); }
GM_HLE_INT (fn_2_DD3A0, A(0), LSK_SIZE) { lsk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_DD3F0, A(0), LSK_SIZE) { lsk_4aba0(GM_PASS); }
GM_HLE_VOID(fn_2_DD430, A(0), LSK_SIZE) { lsk_4abe0(GM_PASS); }
GM_HLE_VOID(fn_2_DD530, A(0), LSK_SIZE) { lsk_createModel_ace0(GM_PASS); }
GM_HLE_VOID(fn_2_DD610, A(0), LSK_SIZE) { lsk_4adc0(GM_PASS); }
GM_HLE_VOID(fn_2_DD8F0, A(0), LSK_SIZE) { lsk_4b0a0(GM_PASS); }
GM_HLE_INT (fn_2_DD950, A(0), LSK_SIZE) { lsk_4b100(GM_PASS); }
GM_HLE_VOID(fn_2_DD9D0, A(0), LSK_SIZE) { lsk_4b180(GM_PASS); }
GM_HLE_VOID(fn_2_DDA80, A(0), LSK_SIZE) { lsk_4b230(GM_PASS); }
GM_HLE_VOID(fn_2_DDC20, A(0), LSK_SIZE) { lsk_4b3d0(GM_PASS); }
GM_HLE_VOID(fn_2_DDE00, A(0), LSK_SIZE) { lsk_initializeState_StretchMove(GM_PASS); }
GM_HLE_VOID(fn_2_DDE10, A(0), LSK_SIZE) { lsk_finalizeState_StretchMove(GM_PASS); }
GM_HLE_VOID(fn_2_DDE30, A(0), LSK_SIZE) { lsk_executeState_StretchMove(GM_PASS); }
GM_HLE_VOID(fn_2_DDF00, A(0), LSK_SIZE) { lsk_initializeState_StretchWait(GM_PASS); }
GM_HLE_VOID(fn_2_DDF10, A(0), LSK_SIZE) { lsk_finalizeState_StretchWait(GM_PASS); }
GM_HLE_VOID(fn_2_DDF30, A(0), LSK_SIZE) { lsk_executeState_StretchWait(GM_PASS); }
GM_HLE_VOID(fn_2_DDF5C, A(0), LSK_SIZE) { lsk_noop_4b70c(GM_PASS); }
GM_HLE_VOID(fn_2_DDF60, A(0), LSK_SIZE) { lsk_initializeState_ShrinkReady(GM_PASS); }
GM_HLE_VOID(fn_2_DDF70, A(0), LSK_SIZE) { lsk_finalizeState_ShrinkReady(GM_PASS); }
GM_HLE_VOID(fn_2_DDF90, A(0), LSK_SIZE) { lsk_executeState_ShrinkReady(GM_PASS); }
GM_HLE_VOID(fn_2_DE020, A(0), LSK_SIZE) { lsk_initializeState_ShrinkReadyWait(GM_PASS); }
GM_HLE_VOID(fn_2_DE030, A(0), LSK_SIZE) { lsk_finalizeState_ShrinkReadyWait(GM_PASS); }
GM_HLE_VOID(fn_2_DE040, A(0), LSK_SIZE) { lsk_executeState_ShrinkReadyWait(GM_PASS); }
GM_HLE_VOID(fn_2_DE06C, A(0), LSK_SIZE) { lsk_noop_4b81c(GM_PASS); }
GM_HLE_VOID(fn_2_DE070, A(0), LSK_SIZE) { lsk_initializeState_ShrinkMove(GM_PASS); }
GM_HLE_VOID(fn_2_DE080, A(0), LSK_SIZE) { lsk_finalizeState_ShrinkMove(GM_PASS); }
GM_HLE_VOID(fn_2_DE0A0, A(0), LSK_SIZE) { lsk_executeState_ShrinkMove(GM_PASS); }
GM_HLE_VOID(fn_2_DE170, A(0), LSK_SIZE) { lsk_initializeState_ShrinkWait(GM_PASS); }
GM_HLE_VOID(fn_2_DE180, A(0), LSK_SIZE) { lsk_finalizeState_ShrinkWait(GM_PASS); }
GM_HLE_VOID(fn_2_DE1A0, A(0), LSK_SIZE) { lsk_executeState_ShrinkWait(GM_PASS); }
GM_HLE_VOID(fn_2_DE1CC, A(0), LSK_SIZE) { lsk_noop_4b97c(GM_PASS); }
GM_HLE_VOID(fn_2_DE1D0, A(0), LSK_SIZE) { lsk_initializeState_StretchReady(GM_PASS); }
GM_HLE_VOID(fn_2_DE1E0, A(0), LSK_SIZE) { lsk_finalizeState_StretchReady(GM_PASS); }
GM_HLE_VOID(fn_2_DE200, A(0), LSK_SIZE) { lsk_executeState_StretchReady(GM_PASS); }
GM_HLE_VOID(fn_2_DE290, A(0), LSK_SIZE) { lsk_initializeState_StretchReadyWait(GM_PASS); }
GM_HLE_VOID(fn_2_DE2A0, A(0), LSK_SIZE) { lsk_finalizeState_StretchReadyWait(GM_PASS); }
GM_HLE_VOID(fn_2_DE2B0, A(0), LSK_SIZE) { lsk_executeState_StretchReadyWait(GM_PASS); }
GM_HLE_VOID(fn_2_DE2DC, A(0), LSK_SIZE) { lsk_noop_4ba8c(GM_PASS); }
GM_HLE_INT (fn_2_DE2E0, A(0), LSK_SIZE) { lsk_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_DE3B0, A(0), LSK_SIZE) { lsk_sinit(GM_PASS); }
GM_HLE_INT (fn_2_DEB60, A(0), LIS_SIZE) { lis_build(GM_PASS); }
GM_HLE_INT (fn_2_DEC00, A(0), LIS_SIZE) { lis_create(GM_PASS); }
GM_HLE_INT (fn_2_DEEB0, A(0), LIS_SIZE) { lis_execute(GM_PASS); }
GM_HLE_INT (fn_2_DEFE0, A(0), LIS_SIZE) { lis_draw(GM_PASS); }
GM_HLE_INT (fn_2_DF050, A(0), LIS_SIZE) { lis_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_DF0A0, A(0), LIS_SIZE) { lis_calcModel_c850(GM_PASS); }
GM_HLE_VOID(fn_2_DF1A0, A(0), LIS_SIZE) { lis_calcModel_c950(GM_PASS); }
GM_HLE_VOID(fn_2_DF290, A(0), LIS_SIZE) { lis_calcModel_ca40(GM_PASS); }
GM_HLE_VOID(fn_2_DF390, A(0), LIS_SIZE) { lis_createModel_cb40(GM_PASS); }
GM_HLE_VOID(fn_2_DF450, A(0), LIS_SIZE) { lis_createModel_cc00(GM_PASS); }
GM_HLE_VOID(fn_2_DF510, A(0), LIS_SIZE) { lis_4ccc0(GM_PASS); }
GM_HLE_VOID(fn_2_DF650, A(0), LIS_SIZE) { lis_4ce00(GM_PASS); }
GM_HLE_VOID(fn_2_DF700, A(0), LIS_SIZE) { lis_4ceb0(GM_PASS); }
GM_HLE_VOID(fn_2_DF940, A(0), LIS_SIZE) { lis_4d0f0(GM_PASS); }
GM_HLE_VOID(fn_2_DFB20, A(0), LIS_SIZE) { lis_4d2d0(GM_PASS); }
GM_HLE_VOID(fn_2_DFB80, A(0), LIS_SIZE) { lis_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_DFB90, A(0), LIS_SIZE) { lis_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_DFBA0, A(0), LIS_SIZE) { lis_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_DFC20, A(0), LIS_SIZE) { lis_initializeState_OrderMove(GM_PASS); }
GM_HLE_VOID(fn_2_DFC80, A(0), LIS_SIZE) { lis_finalizeState_OrderMove(GM_PASS); }
GM_HLE_VOID(fn_2_DFC90, A(0), LIS_SIZE) { lis_executeState_OrderMove(GM_PASS); }
GM_HLE_VOID(fn_2_DFE30, A(0), LIS_SIZE) { lis_initializeState_OrderWait(GM_PASS); }
GM_HLE_VOID(fn_2_DFE40, A(0), LIS_SIZE) { lis_finalizeState_OrderWait(GM_PASS); }
GM_HLE_VOID(fn_2_DFE50, A(0), LIS_SIZE) { lis_executeState_OrderWait(GM_PASS); }
GM_HLE_VOID(fn_2_DFF30, A(0), LIS_SIZE) { lis_initializeState_ReverseMove(GM_PASS); }
GM_HLE_VOID(fn_2_DFFE0, A(0), LIS_SIZE) { lis_finalizeState_ReverseMove(GM_PASS); }
GM_HLE_VOID(fn_2_DFFF0, A(0), LIS_SIZE) { lis_executeState_ReverseMove(GM_PASS); }
GM_HLE_INT (fn_2_E0210, A(0), LIS_SIZE) { lis_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E02C0, A(0), LIS_SIZE) { lis_sinit(GM_PASS); }
GM_HLE_INT (fn_2_E0780, A(0), LISS_SIZE) { liss_build(GM_PASS); }
GM_HLE_INT (fn_2_E0830, A(0), LISS_SIZE) { liss_create(GM_PASS); }
GM_HLE_INT (fn_2_E0A70, A(0), LISS_SIZE) { liss_execute(GM_PASS); }
GM_HLE_INT (fn_2_E0B90, A(0), LISS_SIZE) { liss_draw(GM_PASS); }
GM_HLE_INT (fn_2_E0BF0, A(0), LISS_SIZE) { liss_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_E0C40, A(0), LISS_SIZE) { liss_createModel_e3f0(GM_PASS); }
GM_HLE_INT (fn_2_E0CA0, A(0), LISS_SIZE) { liss_4e450(GM_PASS); }
GM_HLE_VOID(fn_2_E0D00, A(0), LISS_SIZE) { liss_4e4b0(GM_PASS); }
GM_HLE_INT (fn_2_E0D10, A(0), LISS_SIZE) { liss_4e4c0(GM_PASS); }
GM_HLE_VOID(fn_2_E0D60, A(0), LISS_SIZE) { liss_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_E0D70, A(0), LISS_SIZE) { liss_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_E0D80, A(0), LISS_SIZE) { liss_executeState_SearchID(GM_PASS); }
GM_HLE_INT (fn_2_E0DE0, A(0), LISS_SIZE) { liss_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E0E90, A(0), LISS_SIZE) { liss_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj10)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-10.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O10_SCRATCH          0x80380000u
#define O10_SCRATCH_LEN      0x2000
#define O10_S_PTR            (O10_SCRATCH + 0x1FF0)
#define O10_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O10_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O10_LOWMEM_LEN       0x20000
static const gm_test_t o10_tests[] = {
    GM_TEST(fn_2_D13A0, 0, ""), GM_TEST(fn_2_D13B0, 0, ""), GM_TEST(fn_2_D2208, 0, ""), GM_TEST(fn_2_D2260, 0, ""),
    GM_TEST(fn_2_D3770, 0, ""), GM_TEST(fn_2_D3A18, 0, ""), GM_TEST(fn_2_D3A20, 0, ""), GM_TEST(fn_2_D3A30, 0, ""),
    GM_TEST(fn_2_D3AE0, 0, ""), GM_TEST(fn_2_D3AF0, 0, ""), GM_TEST(fn_2_D3E10, 0, ""), GM_TEST(fn_2_D3E20, 0, ""),
    GM_TEST(fn_2_D4A10, 0, "i"), GM_TEST(fn_2_D4AE0, 0, ""), GM_TEST(fn_2_D4BD0, 0, "P"), GM_TEST(fn_2_D4C00, 0, ""),
    GM_TEST(fn_2_D52D0, 0, ""), GM_TEST(fn_2_D52E0, 0, "i"), GM_TEST(fn_2_D5300, 0, ""), GM_TEST(fn_2_D5420, 0, ""),
    GM_TEST(fn_2_D5430, 0, "i"), GM_TEST(fn_2_D5450, 0, "i"), GM_TEST(fn_2_D5460, 0, ""), GM_TEST(fn_2_D63B0, 0, "i"),
    GM_TEST(fn_2_D6D40, 0, "i"), GM_TEST(fn_2_D6D60, 0, ""), GM_TEST(fn_2_D6DD0, 0, "P"), GM_TEST(fn_2_D6DF0, 0, ""),
    GM_TEST(fn_2_D6E80, 0, "i"), GM_TEST(fn_2_D6EA0, 0, ""), GM_TEST(fn_2_D7B10, 0, ""), GM_TEST(fn_2_D7C00, 0, "P"),
    GM_TEST(fn_2_D7C30, 0, ""), GM_TEST(fn_2_D87E0, 0, ""), GM_TEST(fn_2_D8800, 0, "ii"), GM_TEST(fn_2_D8850, 0, ""),
    GM_TEST(fn_2_D88A0, 0, ""), GM_TEST(fn_2_D8910, 0, ""), GM_TEST(fn_2_D89F0, 0, "iP"), GM_TEST(fn_2_D8A60, 0, ""),
    GM_TEST(fn_2_D96F0, 0, "P"), GM_TEST(fn_2_D9AC0, 0, ""), GM_TEST(fn_2_DA0D0, 0, "iP"), GM_TEST(fn_2_DA0F0, 0, ""),
    GM_TEST(fn_2_DA180, 0, "iP"), GM_TEST(fn_2_DA1B0, 0, ""), GM_TEST(fn_2_DA2D0, 0, ""), GM_TEST(fn_2_DA2E0, 0, ""),
    GM_TEST(fn_2_DA3E0, 0, ""), GM_TEST(fn_2_DA3F0, 0, ""), GM_TEST(fn_2_DA768, 0, ""), GM_TEST(fn_2_DA830, 0, ""),
    GM_TEST(fn_2_DA88C, 0, ""), GM_TEST(fn_2_DB8B0, 0, ""), GM_TEST(fn_2_DB940, 0, ""), GM_TEST(fn_2_DB950, 0, ""),
    GM_TEST(fn_2_DB960, 0, ""), GM_TEST(fn_2_DB970, 0, "P"), GM_TEST(fn_2_DB9B0, 0, ""), GM_TEST(fn_2_DBA40, 0, ""),
    GM_TEST(fn_2_DBA50, 0, ""), GM_TEST(fn_2_DBAA0, 0, ""), GM_TEST(fn_2_DBC40, 0, "i"), GM_TEST(fn_2_DC660, 0, ""),
    GM_TEST(fn_2_DC6B0, 0, ""), GM_TEST(fn_2_DC720, 0, ""), GM_TEST(fn_2_DC8B0, 0, ""), GM_TEST(fn_2_DD3F0, 0, "P"),
    GM_TEST(fn_2_DDE00, 0, ""), GM_TEST(fn_2_DDF00, 0, ""), GM_TEST(fn_2_DDF5C, 0, ""), GM_TEST(fn_2_DDF60, 0, ""),
    GM_TEST(fn_2_DE020, 0, ""), GM_TEST(fn_2_DE030, 0, ""), GM_TEST(fn_2_DE06C, 0, ""), GM_TEST(fn_2_DE070, 0, ""),
    GM_TEST(fn_2_DE170, 0, ""), GM_TEST(fn_2_DE1CC, 0, ""), GM_TEST(fn_2_DE1D0, 0, ""), GM_TEST(fn_2_DE290, 0, ""),
    GM_TEST(fn_2_DE2A0, 0, ""), GM_TEST(fn_2_DE2DC, 0, ""), GM_TEST(fn_2_DFB80, 0, ""), GM_TEST(fn_2_DFB90, 0, ""),
    GM_TEST(fn_2_DFC20, 0, "ii"), GM_TEST(fn_2_DFC80, 0, ""), GM_TEST(fn_2_DFE30, 0, ""), GM_TEST(fn_2_DFE40, 0, ""),
    GM_TEST(fn_2_DFFE0, 0, ""), GM_TEST(fn_2_E0D00, 0, "P"), GM_TEST(fn_2_E0D60, 0, ""), GM_TEST(fn_2_E0D70, 0, ""),
};
static void o10_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O10_SCRATCH_LEN; a += 4)
        gm_set_u32(O10_SCRATCH + a, gm_rand() % 2 ? O10_SCRATCH + (gm_rand() % O10_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o10_arg(char k) {
    if (k == 'P') return O10_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o10_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj10")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O10_SCRATCH, O10_SCRATCH_LEN, O10_LOWMEM, O10_LOWMEM_LEN };
    const gm_selftest_t t = { "obj10", o10_tests, (int)(sizeof o10_tests / sizeof *o10_tests), 300, r, 2, o10_randomize, o10_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
