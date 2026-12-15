/* gm_obj_05.c - d_basesNP's stage-object units (linked 0x807F0DB0-0x807FD83F), the profiles built
 * at 0x807F0DB0-0x807FCBB0: daFloorJrA_c (FLOOR_JR_A), daFloorJrB_c (FLOOR_JR_B), daFloorJrC_c
 * (FLOOR_JR_C), daFloorJrCMgr_c (FLOOR_JR_C_MGR), daFlydokanDown_c (FLYDOKAN_DOWN),
 * daFlydokanLeft_c (FLYDOKAN_LEFT), daFlydokanRight_c (FLYDOKAN_RIGHT), daFlydokanUp_c
 * (FLYDOKAN_UP), daFooBall_c (FOO_BALL), daFreefall_c (FREEFALL), daFreezer_c (AC_FREEZER),
 * daGabonRock_c (GABON_ROCK), daGearGyration_c (AC_GEAR_GYRATION), daGroupid_c (AC_GROUPID),
 * daHammer_c (HAMMER): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_obj-05.md). Functions that were in gm_bs_bases.c (the module's transliteration) or
 * recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daFloorJrB_c, daFlydokanDown_c, daFlydokanLeft_c, daFlydokanRight_c, daFlydokanUp_c,
 * daGroupid_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers;
 * dEn_c's from its d_enemy.hpp); the rest by use (a name whose comment starts "probably" is a
 * reading of its calls and fields, not of every branch; "not read further" lists what a function
 * calls and reads). Not here: the StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define FJA_SIZE            2216        /* daFloorJrA_c */
#define FJB_SIZE            2216        /* daFloorJrB_c */
#define FJC_SIZE            1704        /* daFloorJrC_c */
#define FJCM_SIZE           1280        /* daFloorJrCMgr_c */
#define FD_SIZE             1376        /* daFlydokanDown_c */
#define FL_SIZE             1376        /* daFlydokanLeft_c */
#define FR_SIZE             1376        /* daFlydokanRight_c */
#define FU_SIZE             1376        /* daFlydokanUp_c */
#define FOB_SIZE            2000        /* daFooBall_c */
#define FRE_SIZE            1136        /* daFreefall_c */
#define F2_SIZE             3496        /* daFreezer_c */
#define GR_SIZE             1824        /* daGabonRock_c */
#define GG_SIZE             3200        /* daGearGyration_c */
#define GRO_SIZE            920         /* daGroupid_c */
#define HA_SIZE             1112        /* daHammer_c */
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
#define AC_MAX_FALL_SPEED   280         /* dBaseActor_c: float mMaxFallSpeed (NSMBW-Decomp's member order) */
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
#define FJCM_STATE          980         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
/* the constants (r2), addresses and fields the bodies use */
#define ACTORGROUPIDMNG_P   0x80429D30u /* dActorGroupIdMng_c::m_instance */
#define DACTORDATA_C_L_ACTOR_DATA_TBL 0x8030A040u /* dActorData_c::l_actor_data_tbl */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBG_CTR_C___CT      0x8007F7A0u /* dBg_ctr_c::__ct */
#define DBG_CTR_C___DT      0x8007F810u /* dBg_ctr_c::__dt */
#define DEN_C_STATEID_DIEFALL 0x80357BF4u /* dEn_c::StateID_DieFall */
#define DPLAYER_STATEID_JUMP 0x8035429Cu /* dPlayer::StateID_Jump */
#define DPLAYER_STATEID_WALK 0x8035425Cu /* dPlayer::StateID_Walk */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define D_8016A2F0          0x8016A2F0u /* (by use) */
#define D_8016A340          0x8016A340u /* (by use) */
#define D_803017D0          0x803017D0u /* (by use) */
#define D_80306D60          0x80306D60u /* (by use) */
#define D_8030EBB8          0x8030EBB8u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_8032989C          0x8032989Cu /* (by use) */
#define D_80350068          0x80350068u /* (by use) */
#define D_8035431C          0x8035431Cu /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042AE10          0x8042AE10u /* (by use) */
#define D_8042B750          0x8042B750u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_807AF4A0          0x807AF4A0u /* (by use) */
#define D_807AF4E0          0x807AF4E0u /* (by use) */
#define D_807F4D60          0x807F4D60u /* (by use) */
#define EFFACTORMNG_P       0x80429EE8u /* dEffActorMng_c::m_instance */
#define F2_BSS_8AC8         0x80998AC8u /* (daFreezer_c's bss, by use) */
#define F2_DATA_C2E4        0x8095C2E4u /* (daFreezer_c's data, by use) */
#define F2_DATA_C468        0x8095C468u /* (daFreezer_c's data, by use) */
#define F2_DATA_C5B0        0x8095C5B0u /* (daFreezer_c's data, by use) */
#define F2_DATA_C5E4        0x8095C5E4u /* (daFreezer_c's data, by use) */
#define F2_DATA_FDD0        0x8094FDD0u /* (daFreezer_c's data, by use) */
#define F2_MEMBER_VT_C3E8   0x8095C3E8u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define F2_MEMBER_VT_C3F8   0x8095C3F8u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define F2_MEMBER_VT_C408   0x8095C408u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define F2_MEMBER_VT_C418   0x8095C418u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define F2_MEMBER_VT_C428   0x8095C428u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define F2_MEMBER_VT_C438   0x8095C438u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define F2_MEMBER_VT_C448   0x8095C448u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define F2_MEMBER_VT_C458   0x8095C458u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define F2_PROFILE          0x8095C2D8u /* the profile AC_FREEZER (its build first) and the unit's data after it */
#define F2_RO_70C8          0x809370C8u /* (daFreezer_c's rodata, by use) */
#define F2_SID_MELT         0x80998B18u /* daFreezer_c StateID_Melt (sFStateID_c, its static init) */
#define F2_SID_WAIT         0x80998AD8u /* daFreezer_c StateID_Wait (sFStateID_c, its static init) */
#define F2_VTABLE           0x8095C308u /* daFreezer_c's vtable */
#define FD_RO_6F78          0x80936F78u /* (daFlydokanDown_c's rodata, by use) */
#define FD_VTABLE           0x8095B878u /* daFlydokanDown_c's vtable */
#define FJA_BSS_8700        0x80998700u /* (daFloorJrA_c's bss, by use) */
#define FJA_DATA_AA1C       0x8095AA1Cu /* (daFloorJrA_c's data, by use) */
#define FJA_DATA_AA58       0x8095AA58u /* (daFloorJrA_c's data, by use) */
#define FJA_DATA_AA68       0x8095AA68u /* (daFloorJrA_c's data, by use) */
#define FJA_DATA_AE88       0x8095AE88u /* (daFloorJrA_c's data, by use) */
#define FJA_PROFILE         0x8095AA10u /* the profile FLOOR_JR_A (its build first) and the unit's data after it */
#define FJA_RO_6E38         0x80936E38u /* (daFloorJrA_c's rodata, by use) */
#define FJA_SID_DIEFALL     0x80998790u /* daFloorJrA_c StateID_DieFall (sFStateID_c, its static init) */
#define FJA_SID_WAIT        0x80998750u /* daFloorJrA_c StateID_Wait (sFStateID_c, its static init) */
#define FJA_VTABLE          0x8095AA78u /* daFloorJrA_c's vtable */
#define FJB_VTABLE          0x8095AECCu /* daFloorJrB_c's vtable */
#define FJCM_BSS_8848       0x80998848u /* (daFloorJrCMgr_c's bss, by use) */
#define FJCM_DATA_B61C      0x8095B61Cu /* (daFloorJrCMgr_c's data, by use) */
#define FJCM_DATA_B628      0x8095B628u /* (daFloorJrCMgr_c's data, by use) */
#define FJCM_DATA_B834      0x8095B834u /* (daFloorJrCMgr_c's data, by use) */
#define FJCM_MEMBER_VT_B5D8 0x8095B5D8u /* a member's vtable (its destructor, then 7 of this unit's functions) (by use) */
#define FJCM_MEMBER_VT_B600 0x8095B600u /* a member's vtable (its destructor, then 4 of this unit's functions) (by use) */
#define FJCM_MEMBER_VT_B638 0x8095B638u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define FJCM_MEMBER_VT_B678 0x8095B678u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define FJCM_MEMBER_VT_B7D4 0x8095B7D4u /* a member's vtable (its destructor, then 4 of this unit's functions) (by use) */
#define FJCM_PROFILE        0x8095B4E8u /* the profile FLOOR_JR_C_MGR (its build first) and the unit's data after it */
#define FJCM_RO_6F20        0x80936F20u /* (daFloorJrCMgr_c's rodata, by use) */
#define FJCM_SID_IDLE       0x80998858u /* daFloorJrCMgr_c StateID_Idle (sFStateID_c, its static init) */
#define FJCM_STATE_FCT_VT   0x8095B718u /* sFStateFct_c<daFloorJrCMgr_c>'s vtable */
#define FJCM_STATE_MGR_VT_B6B8 0x8095B6B8u /* dStateMgr_c<daFloorJrCMgr_c>'s vtable */
#define FJCM_STATE_MGR_VT_B6E8 0x8095B6E8u /* dStateMgr_c<daFloorJrCMgr_c>'s vtable */
#define FJCM_STATE_VT       0x8095B730u /* sFState_c<daFloorJrCMgr_c>'s vtable */
#define FJCM_VTABLE         0x8095B4F4u /* daFloorJrCMgr_c's vtable */
#define FJC_BSS_6988        0x80996988u /* (daFloorJrC_c's bss, by use) */
#define FJC_BSS_87C0        0x809987C0u /* (daFloorJrC_c's bss, by use) */
#define FJC_DATA_B164       0x8095B164u /* (daFloorJrC_c's data, by use) */
#define FJC_DATA_B4B0       0x8095B4B0u /* (daFloorJrC_c's data, by use) */
#define FJC_PROFILE         0x8095B158u /* the profile FLOOR_JR_C (its build first) and the unit's data after it */
#define FJC_RO_6E80         0x80936E80u /* (daFloorJrC_c's rodata, by use) */
#define FJC_RO_7B28         0x80937B28u /* (daFloorJrC_c's rodata, by use) */
#define FJC_SID_WAIT        0x80998810u /* daFloorJrC_c StateID_Wait (sFStateID_c, its static init) */
#define FJC_VTABLE          0x8095B1A0u /* daFloorJrC_c's vtable */
#define FL_RO_6F90          0x80936F90u /* (daFlydokanLeft_c's rodata, by use) */
#define FL_VTABLE           0x8095B968u /* daFlydokanLeft_c's vtable */
#define FN_F2_F80F0         0x807F80F0u /* f2_f80f0 (a function pointer) */
#define FN_F2_THUNK_F8150   0x807F8150u /* f2_thunk_f8150 (a function pointer) */
#define FN_FJCM_F31E0       0x807F31E0u /* fjcm_f31e0 (a function pointer) */
#define FN_FJCM_F4B50       0x807F4B50u /* fjcm_f4b50 (a function pointer) */
#define FN_FJCM_STATEIFB61C_DTOR 0x807F3230u /* fjcm_stateIfB61C_dtor (a function pointer) */
#define FN_FJC_F1D10        0x807F1D10u /* fjc_f1d10 (a function pointer) */
#define FN_FOB_F5EB0        0x807F5EB0u /* fob_f5eb0 (a function pointer) */
#define FN_GG_FBD30         0x807FBD30u /* gg_fbd30 (a function pointer) */
#define FOB_BSS_8888        0x80998888u /* (daFooBall_c's bss, by use) */
#define FOB_DATA_BC70       0x8095BC70u /* (daFooBall_c's data, by use) */
#define FOB_DATA_C0D0       0x8095C0D0u /* (daFooBall_c's data, by use) */
#define FOB_PROFILE         0x8095BC28u /* the profile FOO_BALL (its build first) and the unit's data after it */
#define FOB_RO_6FF8         0x80936FF8u /* (daFooBall_c's rodata, by use) */
#define FOB_SID_BREAK       0x80998A18u /* daFooBall_c StateID_Break (sFStateID_c, its static init) */
#define FOB_SID_DROP        0x809989D8u /* daFooBall_c StateID_Drop (sFStateID_c, its static init) */
#define FOB_SID_FALL        0x80998958u /* daFooBall_c StateID_Fall (sFStateID_c, its static init) */
#define FOB_SID_FALL_WAIT   0x80998998u /* daFooBall_c StateID_Fall_Wait (sFStateID_c, its static init) */
#define FOB_SID_READY       0x80998898u /* daFooBall_c StateID_Ready (sFStateID_c, its static init) */
#define FOB_SID_RISE        0x809988D8u /* daFooBall_c StateID_Rise (sFStateID_c, its static init) */
#define FOB_SID_RISE_WAIT   0x80998918u /* daFooBall_c StateID_Rise_Wait (sFStateID_c, its static init) */
#define FOB_VTABLE          0x8095BC88u /* daFooBall_c's vtable */
#define FRE_BSS_8A48        0x80998A48u /* (daFreefall_c's bss, by use) */
#define FRE_DATA_C118       0x8095C118u /* (daFreefall_c's data, by use) */
#define FRE_DATA_C2A4       0x8095C2A4u /* (daFreefall_c's data, by use) */
#define FRE_PROFILE         0x8095C108u /* the profile FREEFALL (its build first) and the unit's data after it */
#define FRE_RO_70A0         0x809370A0u /* (daFreefall_c's rodata, by use) */
#define FRE_SID_MOVE        0x80998A98u /* daFreefall_c StateID_Move (sFStateID_c, its static init) */
#define FRE_SID_SEARCH      0x80998A58u /* daFreefall_c StateID_Search (sFStateID_c, its static init) */
#define FRE_VTABLE          0x8095C140u /* daFreefall_c's vtable */
#define FR_RO_6FB8          0x80936FB8u /* (daFlydokanRight_c's rodata, by use) */
#define FR_VTABLE           0x8095BA58u /* daFlydokanRight_c's vtable */
#define FU_RO_6FE0          0x80936FE0u /* (daFlydokanUp_c's rodata, by use) */
#define FU_VTABLE           0x8095BB48u /* daFlydokanUp_c's vtable */
#define F_0                 0x80936E68u /* 0f */
#define F_0_0125            0x80937258u /* 0.0125f */
#define F_0_5               0x80936EECu /* 0.5f */
#define F_0_6EF0            0x80936EF0u /* 0f */
#define F_0_7028            0x80937028u /* 0f */
#define F_0_7100            0x80937100u /* 0f */
#define F_0_72C0            0x809372C0u /* 0f */
#define F_0_731C            0x8093731Cu /* 0f */
#define F_1                 0x809370D4u /* 1f */
#define F_10                0x809371D0u /* 10f */
#define F_14                0x8093720Cu /* 14f */
#define F_1900              0x80937244u /* 1900f */
#define F_1_2               0x80937248u /* 1.2f */
#define F_1_718C            0x8093718Cu /* 1f */
#define F_1_72AC            0x809372ACu /* 1f */
#define F_1_736C            0x8093736Cu /* 1f */
#define F_2                 0x80937058u /* 2f */
#define F_2_72E4            0x809372E4u /* 2f */
#define F_32                0x80937330u /* 32f */
#define F_40                0x809371B0u /* 40f */
#define F_512               0x809372E0u /* 512f */
#define F_5500              0x809371A4u /* 5500f */
#define F_5628              0x809371A0u /* 5628f */
#define F_8                 0x809370DCu /* 8f */
#define F_80                0x80937064u /* 80f */
#define F_896               0x80937238u /* 896f */
#define F_M0_15             0x80936E78u /* -0.15f */
#define F_M4                0x809370A0u /* -4f */
#define GG_BSS_8D48         0x80998D48u /* (daGearGyration_c's bss, by use) */
#define GG_DATA_CA9C        0x8095CA9Cu /* (daGearGyration_c's data, by use) */
#define GG_DATA_CCB4        0x8095CCB4u /* (daGearGyration_c's data, by use) */
#define GG_PROFILE          0x8095CA90u /* the profile AC_GEAR_GYRATION (its build first) and the unit's data after it */
#define GG_RO_7278          0x80937278u /* (daGearGyration_c's rodata, by use) */
#define GG_RO_7284          0x80937284u /* (daGearGyration_c's rodata, by use) */
#define GG_SID_MOVE         0x80998D98u /* daGearGyration_c StateID_Move (sFStateID_c, its static init) */
#define GG_SID_SEARCHID     0x80998D58u /* daGearGyration_c StateID_SearchID (sFStateID_c, its static init) */
#define GG_VTABLE           0x8095CB48u /* daGearGyration_c's vtable */
#define GRO_VTABLE          0x8095CCF4u /* daGroupid_c's vtable */
#define GR_BSS_8B48         0x80998B48u /* (daGabonRock_c's bss, by use) */
#define GR_DATA_1528        0x80951528u /* (daGabonRock_c's data, by use) */
#define GR_DATA_C698        0x8095C698u /* (daGabonRock_c's data, by use) */
#define GR_DATA_C714        0x8095C714u /* (daGabonRock_c's data, by use) */
#define GR_DATA_C720        0x8095C720u /* (daGabonRock_c's data, by use) */
#define GR_DATA_C734        0x8095C734u /* (daGabonRock_c's data, by use) */
#define GR_DATA_CA58        0x8095CA58u /* (daGabonRock_c's data, by use) */
#define GR_PROFILE          0x8095C670u /* the profile GABON_ROCK (its build first) and the unit's data after it */
#define GR_RO_7100          0x80937100u /* (daGabonRock_c's rodata, by use) */
#define GR_RO_7140          0x80937140u /* (daGabonRock_c's rodata, by use) */
#define GR_SID_BIND         0x80998B58u /* daGabonRock_c StateID_Bind (sFStateID_c, its static init) */
#define GR_SID_CRUSH        0x80998CD8u /* daGabonRock_c StateID_Crush (sFStateID_c, its static init) */
#define GR_SID_DROP         0x80998C98u /* daGabonRock_c StateID_Drop (sFStateID_c, its static init) */
#define GR_SID_DROPOUT      0x80998D18u /* daGabonRock_c StateID_DropOut (sFStateID_c, its static init) */
#define GR_SID_FALLWATER    0x80998C18u /* daGabonRock_c StateID_FallWater (sFStateID_c, its static init) */
#define GR_SID_FALLWATER2   0x80998C58u /* daGabonRock_c StateID_FallWater2 (sFStateID_c, its static init) */
#define GR_VTABLE           0x8095C748u /* daGabonRock_c's vtable */
#define HA_BSS_8DC8         0x80998DC8u /* (daHammer_c's bss, by use) */
#define HA_DATA_CFF0        0x8095CFF0u /* (daHammer_c's data, by use) */
#define HA_PROFILE          0x8095CDC8u /* the profile HAMMER (its build first) and the unit's data after it */
#define HA_RO_72F0          0x809372F0u /* (daHammer_c's rodata, by use) */
#define HA_SID_MOVE         0x80998E18u /* daHammer_c StateID_Move (sFStateID_c, its static init) */
#define HA_SID_WAIT         0x80998DD8u /* daHammer_c StateID_Wait (sFStateID_c, its static init) */
#define HA_VTABLE           0x8095CDF8u /* daHammer_c's vtable */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */

/* 0x807F0DB0: the profile's build (FLOOR_JR_A): new daFloorJrA_c, its constructor inlined (the vtable 0x8095AA78) */
static void fja_build(GM_CTX) {
    I2_FN(0x807F0DB0u);
    R(3) = 2216;
    BL(0x807F0DC4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807F0DD0u, hle_fn_2_83630);
    }
}

/* 0x807F0DE0: daFloorJrA_c::daFloorJrA_c (by use: the build's constructor, the vtable 0x8095AA78) */
static void fja_ctor(GM_CTX) {
    I2_FN(0x807F0DE0u);
    NV_R(31, R(3));
    BL(0x807F0DF8u, hle___ct__5dEn_cFv);
    R(3) = R(31) + 1316;
    R(4) = FJA_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x807F0E0Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 1344, R(0));
    R(3) = R(31) + 1348;
    BL(0x807F0E1Cu, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31) + 1412;
    BL(0x807F0E24u, hle___ct__9dBg_ctr_cFv);
    R(3) = R(31) + 1656;
    R(6) = 276;
    R(4) = D_807AF4A0;
    R(5) = D_807AF4E0;
    R(7) = 2;
    BL(0x807F0E44u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x807F0E60: daFloorJrA_c::dtor (vtable 0x8095AA78 + 0x48) */
static void fja_dtor(GM_CTX) {
    I2_FN(0x807F0E60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 276;
        R(4) = D_807AF4E0;
        R(6) = 2;
        R(3) = R(3) + 1656;
        BL(0x807F0E9Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1412;
        R(4) = -1;
        BL(0x807F0EA8u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x807F0EB4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x807F0EC0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807F0ECCu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F0EDCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807F0F00: not read further (by use): no calls */
static void fja_f0f00(GM_CTX) {
    gm_set_u32(R(3) + 1652, R(4));
    gm_set_u8(R(3) + 840, (uint8_t)R(5));
}

/* 0x807F0F10: daFloorJrA_c::create (vtable 0x8095AA78 + 0x8) */
static void fja_create(GM_CTX) {
    I2_FN(0x807F0F10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F0F34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F0F48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = FJA_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807F0F64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F0F78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F0F90: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void fja_createModel_f90(GM_CTX) {
    I2_FN(0x807F0F90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807F0FC4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80960000u);
    R(5) = FJA_DATA_AA1C;
    R(4) = R(31) - 21952;
    R(3) = R(3) + 4;
    BL(0x807F0FE4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) - 21952;
    BL(0x807F0FF4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807F1014u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x807F101Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x807F1024u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807F1040: not read further (by use): calls fja_f10f0; fields + 172, + 176, + 180 */
static void fja_f1040(GM_CTX) {
    I2_FN(0x807F1040u);
    R(0) = -1;
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1640, 2);
    STFS(R(3) + 1644, 1);
    STFS(R(3) + 1648, 0);
    gm_set_u32(R(3) + 1652, R(0));
    BL(0x807F1070u, hle_fn_2_83940);
    R(3) = 1;
}

/* 0x807F1090: daFloorJrA_c::execute (vtable 0x8095AA78 + 0x20) */
static void fja_execute(GM_CTX) {
    I2_FN(0x807F1090u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807F10B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F10CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1412;
    BL(0x807F10D4u, hle_calc__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F10F0: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv; fields + 911 */
static void fja_f10f0(GM_CTX) {
    I2_FN(0x807F10F0u);
    gptr sp = gm_frame_sp;
    R(6) = 3;
    R(7) = FJA_RO_6E38;
    LFS(4, R(7) + 28);
    R(0) = 0;
    NV_R(31, R(3));
    LFS(3, R(7) + 32);
    R(4) = R(31);
    STFS(R(3) + AC_SCALE_X, 4);
    R(5) = sp + 20;
    LFS(2, R(7) + 36);
    R(8) = sp + 8;
    STFS(R(3) + AC_SCALE_Y, 4);
    LFS(1, R(7) + 40);
    STFS(R(3) + AC_SCALE_Z, 4);
    LFS(0, R(7) + 44);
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
    R(3) = R(3) + 1412;
    BL(0x807F1174u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(31) + 1412;
    BL(0x807F117Cu, hle_entry__9dBg_ctr_cFv);
}

/* 0x807F1190: not read further (by use): no calls; fields + 1656, + 1932 */
static void fja_f1190(GM_CTX) {
    I2_FN(0x807F1190u);
    R(6) = R(3) + AC_POS_X;
    R(4) = FJA_DATA_AA58;
    R(5) = 0;
    R(7) = 0;
    NV_R(31, R(3));
    R(8) = 0;
    R(12) = gm_u32(R(3) + 1656);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    R(3) = R(3) + 1656;
    { ctx->lr = 0x807F11D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1932);
    R(3) = R(31) + 1932;
    R(6) = R(31) + AC_POS_X;
    R(12) = gm_u32(R(12) + 160);
    R(4) = FJA_DATA_AA68;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x807F11FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807F1210: not read further (by use): no calls; fields + 1656, + 1932 */
static void fja_f1210(GM_CTX) {
    I2_FN(0x807F1210u);
    R(4) = R(3) + AC_POS_X;
    R(5) = 0;
    R(6) = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1656);
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 1656;
    { ctx->lr = 0x807F1244u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1932);
    R(3) = R(31) + 1932;
    R(4) = R(31) + AC_POS_X;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x807F1264u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807F1280: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, PSMTXConcat_801C0540, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 840 (by use) */
static void fja_calcModel_1280(GM_CTX) {
    I2_FN(0x807F1280u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    LFS(1, R(3) + AC_POS_X);
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x807F12ACu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807F12C0u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u8(R(31) + 840);
    NV_R(26, D_8042C1A0);
    NV_R(28, 0x43300000u);
    R(0) = gm_u8(R(26) + R(0));
    NV_R(27, 0x80930000u);
    NV_R(30, 0x80930000u);
    R(0) = (int8_t)R(0);
    LFS(2, F_0);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 124, R(0));
    NV_R(29, FJA_RO_6E38);
    { uint32_t ea_ = (R(27) + 28272); FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 120, R(28));
    FU(3) = FU(2);
    LFS(0, R(29) + 20);
    R(3) = sp + 72;
    { uint32_t ea_ = sp + 120; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(4));
    FS(1, F(1) * F(0));
    BL(0x807F1318u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 72;
    R(5) = R(3);
    BL(0x807F1328u, PSMTXConcat_801C0540);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807F133Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u8(R(31) + 840);
    R(3) = sp + 24;
    LFS(2, R(30) + 28264);
    R(0) = gm_u8(R(26) + R(0));
    gm_set_u32(sp + 128, R(28));
    FU(3) = FU(2);
    R(0) = (int8_t)R(0);
    { uint32_t ea_ = (R(27) + 28272); FU(4) = ld64(base, ea_); }
    R(0) = (uint32_t)-(int32_t)R(0);
    LFS(0, R(29) + 20);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 132, R(0));
    { uint32_t ea_ = sp + 128; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(4));
    FS(1, F(1) * F(0));
    BL(0x807F137Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 24;
    R(5) = R(3);
    BL(0x807F138Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807F13A0u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x807F13ACu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807F13B8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(11) = sp + 160;
}

/* 0x807F13D0: daFloorJrA_c::draw (vtable 0x8095AA78 + 0x2C) */
static void fja_draw(GM_CTX) {
    I2_FN(0x807F13D0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F13ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807F1400: daFloorJrA_c::doDelete (vtable 0x8095AA78 + 0x14) */
static void fja_doDelete(GM_CTX) {
    I2_FN(0x807F1400u);
    R(3) = R(3) + 1412;
    BL(0x807F1414u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x807F1430: daFloorJrA_c::initializeState_DemoWait (its StateID's, sinit) */
static void fja_initializeState_DemoWait(GM_CTX) {
    return;
}

/* 0x807F1440: daFloorJrA_c::finalizeState_DemoWait (its StateID's, sinit) */
static void fja_finalizeState_DemoWait(GM_CTX) {
    return;
}

/* 0x807F1450: daFloorJrA_c::executeState_DemoWait (its StateID's, sinit) */
static void fja_executeState_DemoWait(GM_CTX) {
    return;
}

/* 0x807F1460: daFloorJrA_c::initializeState_Wait (its StateID's, sinit) */
static void fja_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x807F1470: daFloorJrA_c::finalizeState_Wait (its StateID's, sinit) */
static void fja_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807F1480: daFloorJrA_c::executeState_Wait (its StateID's, sinit) */
static void fja_executeState_Wait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1652);
    if (CMPS(R(4), 0) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = FJA_SID_DIEFALL;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    if ((!CR_BIT(ctx, 1))) return;
    R(0) = R(4) - 1;
    gm_set_u32(R(3) + 1652, R(0));
}

/* 0x807F14C0: not read further (by use): calls fja_f1190 */
static void fja_f14c0(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(1, F_0);
    LFS(0, F_M0_15);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
    hle_fn_2_839E0(ctx, base); return;
}

/* 0x807F14E0: (empty; no StateID or vtable here refers to it) (by use) */
static void fja_noop_f14e0(GM_CTX) {
    return;
}

/* 0x807F14F0: not read further (by use): calls HandleYSpeed, doSpriteMovement, fja_f1210; fields + 260, + 840 */
static void fja_f14f0(GM_CTX) {
    I2_FN(0x807F14F0u);
    NV_R(31, R(3));
    BL(0x807F1508u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807F1510u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x807F1518u, hle_fn_2_83A60);
    R(0) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(0) = gm_u8(R(3) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * 96);
    R(0) = (int16_t)R(0);
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x807F1560: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void fja_sinit(GM_CTX) {
    I2_FN(0x807F1560u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, FJA_PROFILE);
    R(3) = R(29) + 944;
    NV_R(27, gm_u32(R(29) + 944));
    R(6) = R(29) + 956;
    R(5) = R(29) + 968;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, FJA_BSS_8700);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1052;
    R(10) = gm_u32(R(29) + 956);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 968);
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
    BL(0x807F15E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, FJA_DATA_AE88);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x807F0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 6112;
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
    BL(0x807F164Cu, __register_global_object_8076D820);
    R(3) = R(29) + 980;
    R(6) = R(29) + 992;
    R(5) = R(29) + 1004;
    NV_R(27, gm_u32(R(29) + 980));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1084;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 992);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1004);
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
    BL(0x807F16ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 6112;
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
    BL(0x807F1708u, __register_global_object_8076D820);
    R(3) = R(29) + 1016;
    R(6) = R(29) + 1028;
    R(5) = R(29) + 1040;
    NV_R(27, gm_u32(R(29) + 1016));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1112;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1028);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1040);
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
    BL(0x807F1768u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 6112;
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
    BL(0x807F17C4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x807F1960: the profile's build (FLOOR_JR_B): new daFloorJrB_c, its constructor inlined (the vtable 0x8095AECC) */
static void fjb_build(GM_CTX) {
    I2_FN(0x807F1960u);
    R(3) = 2216;
    BL(0x807F1978u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807F1988u, hle_fn_2_83630);
        R(3) = FJB_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807F19B0: daFloorJrB_c::dtor (vtable 0x8095AECC + 0x48) */
static void fjb_dtor(GM_CTX) {
    I2_FN(0x807F19B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807F19DCu, hle_fn_2_836B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F19ECu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807F1A10: the profile's build (FLOOR_JR_C): new daFloorJrC_c, its constructor inlined (the vtable 0x8095B1A0) */
static void fjc_build(GM_CTX) {
    I2_FN(0x807F1A10u);
    R(3) = 1704;
    BL(0x807F1A24u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807F1A30u, hle_fn_2_84910);
    }
}

/* 0x807F1A40: not read further (by use): calls fn_80072DB0; fields + 172, + 840 */
static void fjc_f1a40(GM_CTX) {
    I2_FN(0x807F1A40u);
    gptr sp = gm_frame_sp;
    R(8) = 0x80930000u;
    R(0) = 0x43300000u;
    R(7) = 0x80930000u;
    R(6) = D_8042C1A0;
    { uint32_t ea_ = (R(8) + 28408); FU(4) = ld64(base, ea_); }
    LFS(2, R(7) + 28420);
    NV_R(31, gm_u8(R(6) + R(5)));
    R(6) = 0x80930000u;
    NV_R(30, R(5));
    LFS(1, F_0_5);
    NV_R(29, R(3));
    FS(1, F(2) * F(1));
    LFS(0, R(4) + 172);
    R(4) = (int8_t)R(31);
    gm_set_u32(sp + 24, R(0));
    R(0) = R(4) ^ 0x80000000u;
    LFS(30, R(3) + 172);
    gm_set_u32(sp + 28, R(0));
    R(4) = sp + 8;
    R(3) = R(3) + 492;
    { uint32_t ea_ = sp + 24; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(4));
    FS(1, F(3) * F(1));
    FS(31, F(1) + F(0));
    BL(0x807F1AD0u, fn_80072DB0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_1 = 1;
    }
    int skip_2 = 0;
    if (!skip_1) {
        R(0) = gm_u8(R(29) + 840);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, sp + 12);
            FS(30, F(30) + F(0));
            skip_2 = 1;
        }
        if (!skip_2) {
            LFS(0, sp + 8);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            FS(30, F(30) + F(0));
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        R(0) = gm_u8(R(29) + 840);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, sp + 12);
            FS(30, F(30) - F(0));
            skip_2 = 1;
        }
        if (!skip_2) {
            LFS(0, sp + 8);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            FS(30, F(30) - F(0));
        }
    }
    R(3) = (int8_t)R(31);
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(3));
    R(4) = 0x80930000u;
    FS(1, F(30) - F(31));
    gm_set_u32(sp + 24, R(0));
    R(3) = 0x80930000u;
    { uint32_t ea_ = (R(4) + 28408); FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
    LFS(0, R(3) + 28400);
    FS(2, F(2) - F(3));
    FS(1, F(2) * F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x807F1B90: not read further (by use): calls fn_2_57290, fjc_f1a40, fjc_f2630, fjc_f26e0; fields + 4 */
static void fjc_f1b90(GM_CTX) {
    I2_FN(0x807F1B90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(27, gm_u32(R(4) + 4));
    NV_R(28, gm_u32(R(3) + FB_PARAM));
    R(0) = ld16(base, (R(27) + 8));
    if (CMPU(R(0), 0x130u) == 0) {
        R(3) = R(27);
        BL(0x807F1BD0u, hle_fn_2_57290);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80930000u;
            R(3) = FJC_RO_6E80;
            R(0) = 1;
            gm_set_u8(R(27) + 1528, (uint8_t)R(0));
            NV_R(31, R(28));
            LFS(30, R(3) + 48);
            NV_R(29, sp + 8);
            LFS(31, F_0_6EF0);
            NV_R(26, 0);
            NV_R(25, 0);
            NV_R(30, 0);
            for (;;) {
                gm_set_u32(R(29) + 0, R(30));
                R(3) = R(27);
                R(4) = R(28);
                R(5) = R(25);
                BL(0x807F1C1Cu, hle_fn_2_84290);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(31) + 1692);
                    LFS(1, R(28) + 176);
                    LFS(0, R(3) + 176);
                    FS(0, F(1) - F(0));
                    if (wm_fle(GM_PASS, 31, 0)) {
                        if (wm_fle(GM_PASS, 0, 30)) {
                            gm_set_u32(R(29) + 0, R(3));
                            NV_R(26, R(26) + 1);
                        }
                    }
                }
                NV_R(25, R(25) + 1);
                NV_R(31, R(31) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(25), 2);
                NV_R(29, R(29) + 4);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            R(3) = R(28);
            R(4) = 255;
            BL(0x807F1C74u, hle_fn_2_84E80);
            R(3) = 0x80930000u;
            R(4) = FJC_RO_6E80;
            { uint32_t ea_ = (R(3) + 28408); FU(31) = ld64(base, ea_); }
            LFS(30, R(4) + 12);
            NV_R(29, sp + 8);
            NV_R(30, R(26) ^ 0x80000000u);
            NV_R(25, 0);
            NV_R(31, 0x43300000u);
            for (;;) {
                R(3) = gm_u32(R(29) + 0);
                if (CMPS(R(3), 0) != 0) {
                    R(4) = 255;
                    BL(0x807F1CACu, hle_fn_2_84E80);
                    gm_set_u32(sp + 20, R(30));
                    R(3) = gm_u32(R(29) + 0);
                    gm_set_u32(sp + 16, R(31));
                    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                    FS(0, F(0) - F(31));
                    FS(30, F(30) / F(0));
                    FU(1) = FU(30);
                    BL(0x807F1CCCu, hle_fn_2_84F30);
                }
                NV_R(25, R(25) + 1);
                NV_R(29, R(29) + 4);
                if (CMPS(R(25), 2) >= 0) break;
                GM_LOOP();
            }
            FU(1) = FU(30);
            R(3) = R(28);
            BL(0x807F1CE8u, hle_fn_2_84F30);
        }
    }
    R(11) = sp + 64;
}

/* 0x807F1D10: not read further (by use): calls fjc_f2980, fjc_f26e0, fjc_f2950, testFlag__10daPlBase_cFi, fjc_f1a40, fjc_f2630; fields + 96, + 176, + 1640 */
static void fjc_f1d10(GM_CTX) {
    I2_FN(0x807F1D10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u8(R(4) + 908);
    NV_R(31, R(3));
    NV_R(30, R(4));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    NV_R(28, FJC_RO_6E80);
    if (!CR_BIT(ctx, 2)) {
        R(0) = ld16(base, (R(4) + 8));
        if (CMPU(R(0), 0x130u) == 0) {
            NV_R(25, gm_u32(R(3) + 1640));
            NV_R(29, 1);
            R(4) = R(4) + R(25);
            gm_set_u8(R(4) + 1530, (uint8_t)R(29));
            BL(0x807F1FB0u, hle_fn_2_851D0);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = FJC_BSS_6988;
                ctx->ctr = R(12);
                { ctx->lr = 0x807F1FD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F1FE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                gm_set_u8(R(30) + 909, (uint8_t)R(0));
                R(11) = sp + 48;
                return;
            }
            R(3) = R(30) + R(25);
            R(4) = 0;
            R(0) = gm_u8(R(3) + 1530);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(3) + 1544);
                if (CMPS(R(0), 0) == 0) {
                    R(4) = R(29);
                }
            }
            if (CMPS(R(4), 0) == 0) {
                R(11) = sp + 48;
                return;
            }
            LFS(1, R(30) + 236);
            LFS(0, R(28) + 112);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(11) = sp + 48;
                return;
            }
            R(4) = R(28) + 0;
            R(3) = R(31);
            LFS(0, R(4) + 20);
            FS(1, F(1) * F(0));
            BL(0x807F2044u, hle_fn_2_84F30);
            R(11) = sp + 48;
            return;
        }
        if (CMPU(R(0), 0x135u) == 0) {
            BL(0x807F2054u, hle_fn_2_851D0);
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 48;
                return;
            }
            R(3) = 0x80930000u;
            R(0) = gm_u8(FJC_RO_7B28);
            if (CMPS(R(0), 0) == 0) {
                R(11) = sp + 48;
                return;
            }
            R(3) = R(3) + 31528;
            LFS(0, R(3) + 16);
            STFS(R(30) + 236, 0);
            R(11) = sp + 48;
            return;
        }
        BL(0x807F2080u, hle_fn_2_851D0);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(28) + 128);
            STFS(R(30) + 236, 0);
        }
        R(11) = sp + 48;
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F1D64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(27, gm_u8(R(3) + 0));
    R(0) = 1;
    R(3) = R(31);
    NV_R(27, (int8_t)R(27));
    R(4) = R(31) + R(27);
    gm_set_u8(R(4) + 1670, (uint8_t)R(0));
    R(4) = R(27);
    BL(0x807F1D84u, hle_fn_2_851A0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x807F1F58u, hle_fn_2_851D0);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 48;
            return;
        }
        R(12) = gm_u32(R(30) + 96);
        R(5) = R(28) + 0;
        LFS(1, R(5) + 44);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1020);
        R(4) = 1;
        R(5) = 2;
        R(6) = 0;
        LFS(2, R(30) + 232);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F1F8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 48;
        return;
    }
    R(3) = R(30);
    R(4) = 28;
    BL(0x807F1D98u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_3 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 31;
        BL(0x807F1DACu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) skip_3 = 1;
    }
    if (!skip_3) {
        R(3) = R(28) + 0;
        LFS(31, R(28) + 112);
        LFS(30, R(3) + 48);
        NV_R(29, R(31));
        NV_R(26, 0);
        NV_R(25, 0);
        for (;;) {
            R(3) = R(30);
            R(4) = R(31);
            R(5) = R(25);
            BL(0x807F1DDCu, hle_fn_2_84290);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(29) + 1692);
                LFS(1, R(31) + AC_POS_Y);
                LFS(0, R(3) + 176);
                FS(0, F(1) - F(0));
                if (wm_fle(GM_PASS, 31, 0)) {
                    if (wm_fle(GM_PASS, 0, 30)) {
                        R(0) = rotl32(R(25), 2) & 0xFFFFFFFCu;
                        R(3) = R(31) + R(0);
                        NV_R(26, gm_u32(R(3) + 1692));
                        break;
                    }
                }
            }
            NV_R(25, R(25) + 1);
            NV_R(29, R(29) + 4);
            if (CMPS(R(25), 2) >= 0) break;
            GM_LOOP();
        }
        R(3) = R(31);
        R(4) = R(27) & 0xFFu;
        BL(0x807F1E38u, hle_fn_2_84E80);
        R(3) = R(28) + 0;
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        LFS(30, R(3) + 12);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(26);
            R(4) = R(27) & 0xFFu;
            BL(0x807F1E54u, hle_fn_2_84E80);
            LFS(0, R(28) + 108);
            R(3) = R(26);
            FS(30, F(30) * F(0));
            FU(1) = FU(30);
            BL(0x807F1E68u, hle_fn_2_84F30);
        }
        FU(1) = FU(30);
        R(3) = R(31);
        BL(0x807F1E74u, hle_fn_2_84F30);
        R(11) = sp + 48;
        return;
    }
    R(12) = gm_u32(R(30) + 5220);
    R(3) = R(30) + 5220;
    LFS(30, R(30) + 236);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F1E90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = DPLAYER_STATEID_WALK;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F1EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(28) + 0;
        LFS(0, R(3) + 16);
        FS(30, F(30) * F(0));
        FU(1) = FU(30);
        R(3) = R(31);
        BL(0x807F1F4Cu, hle_fn_2_84F30);
        R(11) = sp + 48;
        return;
    }
    R(12) = gm_u32(R(30) + 5220);
    R(3) = R(30) + 5220;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F1ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = DPLAYER_STATEID_JUMP;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F1EECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_4 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 5220);
        R(3) = R(30) + 5220;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F1F08u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_8035431C;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F1F20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) skip_4 = 1;
    }
    if (!skip_4) {
        R(3) = R(28) + 0;
        LFS(0, R(3) + 24);
        FS(30, F(30) * F(0));
        FU(1) = FU(30);
        R(3) = R(31);
        BL(0x807F1F4Cu, hle_fn_2_84F30);
        R(11) = sp + 48;
        return;
    }
    LFS(0, R(28) + 112);
    FS(30, F(30) * F(0));
    FU(1) = FU(30);
    R(3) = R(31);
    BL(0x807F1F4Cu, hle_fn_2_84F30);
    R(11) = sp + 48;
}

/* 0x807F20C0: daFloorJrC_c::daFloorJrC_c (by use: the build's constructor, the vtable 0x8095B1A0) */
static void fjc_ctor(GM_CTX) {
    I2_FN(0x807F20C0u);
    NV_R(31, R(3));
    BL(0x807F20D8u, hle___ct__5dEn_cFv);
    R(3) = R(31) + 1316;
    R(4) = FJC_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x807F20ECu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 1344, R(0));
    R(3) = R(31) + 1348;
    BL(0x807F20FCu, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31) + 1412;
    BL(0x807F2104u, hle___ct__9dBg_ctr_cFv);
    R(3) = R(31);
}

/* 0x807F2120: daFloorJrC_c::dtor (vtable 0x8095B1A0 + 0x48) */
static void fjc_dtor(GM_CTX) {
    I2_FN(0x807F2120u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1412;
        BL(0x807F2150u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x807F215Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x807F2168u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807F2174u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F2184u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807F21A0: daFloorJrC_c::create (vtable 0x8095B1A0 + 0x8) */
static void fjc_create(GM_CTX) {
    I2_FN(0x807F21A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F21C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F21D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = FJC_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807F21F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F2208u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F2220: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void fjc_createModel_2220(GM_CTX) {
    I2_FN(0x807F2220u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807F2254u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80960000u);
    R(5) = FJC_DATA_B164;
    R(4) = R(31) - 20088;
    R(3) = R(3) + 4;
    BL(0x807F2274u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) - 20088;
    BL(0x807F2284u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 288;
    R(7) = 1;
    R(8) = 0;
    BL(0x807F22A4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x807F22ACu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x807F22B4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807F22D0: not read further (by use): calls fjc_f2420, ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 4, + 172, + 176, + 180 */
static void fjc_f22d0(GM_CTX) {
    I2_FN(0x807F22D0u);
    R(0) = 255;
    NV_R(31, 0);
    NV_R(30, FJC_RO_6E80);
    R(4) = R(30) + 0;
    LFS(1, R(30) + 112);
    NV_R(29, R(3));
    LFS(2, R(3) + AC_POS_Y);
    LFS(5, R(3) + AC_POS_X);
    LFS(4, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(5) = gm_u32(R(3) + FB_PARAM);
    LFS(0, R(4) + 28);
    STFS(R(3) + 1680, 5);
    STFS(R(3) + 1684, 4);
    STFS(R(3) + 1688, 3);
    gm_set_u32(R(3) + 1640, R(5));
    STFS(R(3) + 1652, 2);
    STFS(R(3) + 1648, 2);
    STFS(R(3) + 1644, 2);
    STFS(R(3) + 1656, 1);
    gm_set_u8(R(3) + 1668, (uint8_t)R(31));
    gm_set_u8(R(3) + 1669, (uint8_t)R(31));
    gm_set_u8(R(3) + 1679, (uint8_t)R(0));
    STFS(R(3) + 1660, 0);
    gm_set_u8(R(3) + 1670, (uint8_t)R(31));
    gm_set_u8(R(3) + 1674, (uint8_t)R(31));
    gm_set_u8(R(3) + 1671, (uint8_t)R(31));
    gm_set_u8(R(3) + 1675, (uint8_t)R(31));
    gm_set_u8(R(3) + 1672, (uint8_t)R(31));
    gm_set_u8(R(3) + 1676, (uint8_t)R(31));
    gm_set_u8(R(3) + 1673, (uint8_t)R(31));
    gm_set_u8(R(3) + 1677, (uint8_t)R(31));
    gm_set_u8(R(3) + 1678, (uint8_t)R(31));
    gm_set_u32(R(3) + 1692, R(31));
    gm_set_u32(R(3) + 1696, R(31));
    BL(0x807F237Cu, hle_fn_2_84C70);
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = R(30) + 72;
    BL(0x807F238Cu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x807F2394u, hle_ActivePhysics_AddToList);
    gm_set_u32(R(29) + 1664, R(31));
    R(3) = 1;
}

/* 0x807F23C0: daFloorJrC_c::execute (vtable 0x8095B1A0 + 0x20) */
static void fjc_execute(GM_CTX) {
    I2_FN(0x807F23C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807F23E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F23FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1412;
    BL(0x807F2404u, hle_calc__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F2420: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv; fields + 911 */
static void fjc_f2420(GM_CTX) {
    I2_FN(0x807F2420u);
    gptr sp = gm_frame_sp;
    R(9) = FJC_RO_6E80;
    LFS(4, R(9) + 136);
    R(7) = FN_FJC_F1D10;
    NV_R(31, R(3));
    LFS(3, R(9) + 140);
    R(0) = 0;
    STFS(R(3) + AC_SCALE_X, 4);
    R(4) = R(31);
    LFS(2, R(9) + 144);
    R(5) = sp + 20;
    STFS(R(3) + AC_SCALE_Y, 4);
    R(8) = sp + 8;
    LFS(1, R(9) + 148);
    R(6) = 3;
    STFS(R(3) + AC_SCALE_Z, 4);
    LFS(0, R(9) + 152);
    STFS(sp + 8, 4);
    STFS(sp + 12, 4);
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    gm_set_u32(sp + 36, R(7));
    gm_set_u32(sp + 40, R(0));
    gm_set_u32(sp + 44, R(0));
    R(7) = gm_u8(R(3) + 911);
    R(3) = R(3) + 1412;
    BL(0x807F24ACu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 1;
    gm_set_u32(R(31) + 1620, R(0));
    R(3) = R(31) + 1412;
    BL(0x807F24BCu, hle_entry__9dBg_ctr_cFv);
}

/* 0x807F24D0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, PSMTXConcat_801C0540, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void fjc_calcModel_24d0(GM_CTX) {
    I2_FN(0x807F24D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, FJC_RO_6E80);
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x807F2504u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(30) + AC_ANGLE_Y));
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807F2518u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 112);
    R(3) = sp + 72;
    LFS(2, R(31) + 148);
    FU(3) = FU(1);
    BL(0x807F252Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 72;
    R(5) = R(3);
    BL(0x807F253Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, (R(30) + AC_ANGLE_X));
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807F2550u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 112);
    R(3) = sp + 24;
    LFS(2, R(31) + 140);
    FU(3) = FU(1);
    BL(0x807F2564u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 24;
    R(5) = R(3);
    BL(0x807F2574u, PSMTXConcat_801C0540);
    R(0) = ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807F2588u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x807F2594u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x807F25A0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x807F25C0: daFloorJrC_c::draw (vtable 0x8095B1A0 + 0x2C) */
static void fjc_draw(GM_CTX) {
    I2_FN(0x807F25C0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F25DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807F25F0: daFloorJrC_c::doDelete (vtable 0x8095B1A0 + 0x14) */
static void fjc_doDelete(GM_CTX) {
    I2_FN(0x807F25F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x807F260Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1412;
    BL(0x807F2614u, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F2630: not read further (by use): no calls; fields + 1664 */
static void fjc_f2630(GM_CTX) {
    GM_FN(0x807F2630u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 1664);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        R(5) = FJC_RO_6E80;
        gm_set_u8(R(3) + 1668, (uint8_t)R(0));
        LFS(0, R(5) + 52);
        gm_set_u8(R(3) + 1679, (uint8_t)R(4));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 12);
        gm_set_u32(R(3) + 1664, R(0));
    }
}

/* 0x807F2670: not read further (by use): no calls; fields + 1644 */
static void fjc_f2670(GM_CTX) {
    R(4) = FJC_RO_6E80;
    LFS(0, R(4) + 64);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        FU(1) = FU(0);
    }
    LFS(0, R(3) + 1644);
    FS(0, F(0) + F(1));
    STFS(R(3) + 176, 0);
}

/* 0x807F26A0: not read further (by use): calls fn_80168880 */
static void fjc_f26a0(GM_CTX) {
    I2_FN(0x807F26A0u);
    gptr sp = gm_frame_sp;
    R(5) = 3;
    R(7) = 0;
    R(6) = sp + 8;
    R(3) = R(3) + 1348;
    R(0) = gm_u32(R(4) + 0);
    R(4) = 0;
    gm_set_u32(sp + 8, R(0));
    BL(0x807F26CCu, hle_fn_80168880);
}

/* 0x807F26E0: not read further (by use): no calls; fields + 1656 */
static void fjc_f26e0(GM_CTX) {
    LFS(0, R(3) + 1656);
    R(4) = FJC_RO_6E80;
    LFS(2, R(4) + 68);
    FS(1, F(0) + F(1));
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    STFS(R(3) + 1656, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
        STFS(R(3) + 1656, 1);
        return;
    }
    cr_fcmp(ctx, 0, F(1), F(2));
    if (CR_BIT(ctx, 1)) {
        FU(1) = FU(2);
    }
    STFS(R(3) + 1656, 1);
}

/* 0x807F2720: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, fjcm_f39e0; fields + 1668, + 1679 */
static void fjc_f2720(GM_CTX) {
    I2_FN(0x807F2720u);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 1668);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 303;
        R(4) = 0;
        BL(0x807F2758u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, R(28));
            NV_R(29, 0);
            for (;;) {
                R(3) = gm_u32(R(31) + 1692);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(3) + 1668);
                    if (CMPS(R(0), 0) == 0) {
                        LFS(1, R(3) + 172);
                        R(3) = R(30);
                        R(6) = gm_u8(R(28) + 1679);
                        R(4) = R(28);
                        R(5) = R(29);
                        BL(0x807F279Cu, hle_fn_2_86230);
                    }
                }
                NV_R(29, R(29) + 1);
                NV_R(31, R(31) + 4);
                if (CMPS(R(29), 2) >= 0) break;
                GM_LOOP();
            }
        }
    }
}

/* 0x807F27D0: not read further (by use): no calls */
static void fjc_f27d0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1678, (uint8_t)R(0));
}

/* 0x807F27E0: not read further (by use): calls fn_8015F470, fn_8015F470; fields + 236, + 1644, + 1648, + 1656, + 1660, + 1664, + 1684, + 1692 */
static void fjc_f27e0(GM_CTX) {
    R(4) = gm_u32(R(3) + 1664);
    R(5) = FJC_RO_6E80;
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1664, R(0));
    }
    R(4) = gm_u32(R(3) + 1692);
    LFS(4, R(5) + 112);
    if (CMPS(R(4), 0) != 0) {
        LFS(1, R(4) + 1648);
        LFS(0, R(3) + 1648);
        FS(0, F(1) - F(0));
    } else {
        LFS(1, R(3) + 1684);
        LFS(0, R(3) + 1648);
        FS(0, F(1) - F(0));
    }
    R(4) = gm_u32(R(3) + 1696);
    FS(4, F(4) + F(0));
    if (CMPS(R(4), 0) != 0) {
        LFS(1, R(4) + 1648);
        LFS(0, R(3) + 1648);
        FS(0, F(1) - F(0));
    } else {
        LFS(1, R(3) + 1684);
        LFS(0, R(3) + 1648);
        FS(0, F(1) - F(0));
    }
    LFS(5, R(3) + 1684);
    R(4) = R(5) + 0;
    LFS(1, R(3) + 1644);
    FS(4, F(4) + F(0));
    LFS(0, R(4) + 36);
    FS(3, F(5) - F(1));
    LFS(2, R(4) + 32);
    FS(4, F(4) * F(0));
    LFS(1, R(4) + 56);
    LFS(0, R(4) + 60);
    FS(6, F(3) * F(2));
    FS(7, F(5) + F(1));
    LFS(3, R(3) + 1656);
    FS(5, F(5) + F(0));
    LFS(2, R(3) + 236);
    FS(4, F(6) + F(4));
    LFS(1, R(4) + 40);
    LFS(0, R(3) + 1648);
    FS(3, F(3) + F(4));
    FS(2, F(2) + F(3));
    FS(1, F(2) * F(1));
    STFS(R(3) + 236, 1);
    FS(0, F(0) + F(1));
    STFS(R(3) + 1644, 0);
    cr_fcmp(ctx, 0, F(0), F(7));
    if (CR_BIT(ctx, 0)) {
        FU(0) = FU(7);
        STFS(R(3) + 1644, 0);
        LFS(2, R(3) + 1660);
        R(3) = R(3) + 1656;
        LFS(1, R(5) + 112);
        fn_8015F470(ctx, base);
        return;
    }
    cr_fcmp(ctx, 0, F(0), F(5));
    if (CR_BIT(ctx, 1)) {
        FU(0) = FU(5);
    }
    STFS(R(3) + 1644, 0);
    LFS(2, R(3) + 1660);
    R(3) = R(3) + 1656;
    LFS(1, R(5) + 112);
    fn_8015F470(ctx, base); return;
}

/* 0x807F28F0: not read further (by use): no calls; fields + 1644, + 1648, + 1668, + 1670, + 1671, + 1672, + 1673 */
static void fjc_f28f0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1668);
    R(7) = 0;
    R(8) = gm_u8(R(3) + 1670);
    R(6) = gm_u8(R(3) + 1671);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(5) = gm_u8(R(3) + 1672);
    R(4) = gm_u8(R(3) + 1673);
    LFS(1, R(3) + 1648);
    LFS(0, R(3) + 1644);
    STFS(R(3) + 1652, 1);
    STFS(R(3) + 1648, 0);
    gm_set_u8(R(3) + 1674, (uint8_t)R(8));
    gm_set_u8(R(3) + 1670, (uint8_t)R(7));
    gm_set_u8(R(3) + 1675, (uint8_t)R(6));
    gm_set_u8(R(3) + 1671, (uint8_t)R(7));
    gm_set_u8(R(3) + 1676, (uint8_t)R(5));
    gm_set_u8(R(3) + 1672, (uint8_t)R(7));
    gm_set_u8(R(3) + 1677, (uint8_t)R(4));
    gm_set_u8(R(3) + 1673, (uint8_t)R(7));
    gm_set_u8(R(3) + 1669, (uint8_t)R(0));
    if ((CR_BIT(ctx, 2))) return;
    gm_set_u8(R(3) + 1668, (uint8_t)R(7));
}

/* 0x807F2950: not read further (by use): no calls */
static void fjc_f2950(GM_CTX) {
    R(4) = R(3) + R(4);
    R(3) = 0;
    R(0) = gm_u8(R(4) + 1670);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u8(R(4) + 1674);
    if (CMPS(R(0), 0) != 0) return;
    R(3) = 1;
}

/* 0x807F2980: not read further (by use): no calls; fields + 1678 */
static void fjc_f2980(GM_CTX) {
    R(3) = gm_u8(R(3) + 1678);
}

/* 0x807F2990: daFloorJrC_c::initializeState_DemoWait (its StateID's, sinit) */
static void fjc_initializeState_DemoWait(GM_CTX) {
    return;
}

/* 0x807F29A0: daFloorJrC_c::finalizeState_DemoWait (its StateID's, sinit) */
static void fjc_finalizeState_DemoWait(GM_CTX) {
    return;
}

/* 0x807F29B0: daFloorJrC_c::executeState_DemoWait (its StateID's, sinit) */
static void fjc_executeState_DemoWait(GM_CTX) {
    return;
}

/* 0x807F29C0: daFloorJrC_c::initializeState_Wait (its StateID's, sinit) */
static void fjc_initializeState_Wait(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(0, F_0_6EF0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x807F29E0: daFloorJrC_c::finalizeState_Wait (its StateID's, sinit) */
static void fjc_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807F29F0: daFloorJrC_c::executeState_Wait (its StateID's, sinit) */
static void fjc_executeState_Wait(GM_CTX) {
    return;
}

/* 0x807F2A00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void fjc_sinit(GM_CTX) {
    I2_FN(0x807F2A00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, FJC_PROFILE);
    R(3) = R(29) + 724;
    NV_R(27, gm_u32(R(29) + 724));
    R(6) = R(29) + 736;
    R(5) = R(29) + 748;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, FJC_BSS_87C0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 796;
    R(10) = gm_u32(R(29) + 736);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 748);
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
    BL(0x807F2A84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, FJC_DATA_B4B0);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x807F0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 11200;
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
    BL(0x807F2AECu, __register_global_object_8076D820);
    R(3) = R(29) + 760;
    R(6) = R(29) + 772;
    R(5) = R(29) + 784;
    NV_R(27, gm_u32(R(29) + 760));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 828;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 772);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 784);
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
    BL(0x807F2B4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 11200;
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
    BL(0x807F2BA8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x807F2D40: the profile's build (FLOOR_JR_C_MGR): new daFloorJrCMgr_c, its constructor inlined (the vtable 0x8095B4F4) */
static void fjcm_build(GM_CTX) {
    I2_FN(0x807F2D40u);
    R(3) = 1280;
    BL(0x807F2D54u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807F2D60u, hle_fn_2_855C0);
    }
}

/* 0x807F2D70: daFloorJrCMgr_c::daFloorJrCMgr_c (by use: the build's constructor, the vtable 0x8095B4F4) */
static void fjcm_ctor(GM_CTX) {
    I2_FN(0x807F2D70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, R(3));
    BL(0x807F2D8Cu, hle___ct__13dStageActor_cFv);
    NV_R(22, R(31) + 920);
    R(6) = D_8030EBB8;
    R(3) = FJCM_MEMBER_VT_B678;
    NV_R(24, FJCM_STATE_MGR_VT_B6E8);
    NV_R(25, STATE_ID_CHK_VT);
    NV_R(26, FJCM_STATE_FCT_VT);
    NV_R(27, FJCM_STATE_VT);
    NV_R(28, 0);
    gm_set_u32(R(31) + 916, R(3));
    NV_R(29, 0x80370000u);
    R(5) = R(22) + 8;
    R(4) = R(22) + 4;
    gm_set_u32(R(31) + FB_VTABLE, R(6));
    R(3) = R(22) + 24;
    R(6) = R(29) + 31236;
    gm_set_u32(R(31) + 920, R(24));
    gm_set_u32(R(31) + 924, R(25));
    gm_set_u32(R(31) + 928, R(26));
    gm_set_u32(R(31) + 932, R(27));
    gm_set_u32(R(31) + 936, R(31));
    gm_set_u32(R(31) + 940, R(28));
    BL(0x807F2DFCu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    NV_R(23, R(31) + 980);
    NV_R(30, FJCM_STATE_MGR_VT_B6B8);
    gm_set_u32(R(31) + FJCM_STATE, R(24));
    R(5) = R(23) + 8;
    R(4) = R(23) + 4;
    gm_set_u32(R(22) + 0, R(30));
    R(3) = R(23) + 24;
    R(6) = R(29) + 31236;
    gm_set_u32(R(31) + 984, R(25));
    gm_set_u32(R(31) + 988, R(26));
    gm_set_u32(R(31) + 992, R(27));
    gm_set_u32(R(31) + 996, R(31));
    gm_set_u32(R(31) + 1000, R(28));
    BL(0x807F2E38u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(11) = R(31) + 1112;
    R(6) = R(22);
    R(7) = FJCM_MEMBER_VT_B638;
    R(10) = FJCM_VTABLE;
    R(9) = D_80350068;
    R(0) = R(11) + 12;
    R(8) = FJCM_DATA_B628;
    gm_set_u32(R(31) + 1040, R(6));
    R(3) = R(31) + 1140;
    R(4) = FN_FJCM_F31E0;
    gm_set_u32(R(31) + 916, R(7));
    R(5) = FN_FJCM_STATEIFB61C_DTOR;
    R(6) = 24;
    R(7) = 4;
    gm_set_u32(R(23) + 0, R(30));
    gm_set_u32(R(31) + FB_VTABLE, R(10));
    gm_set_u32(R(31) + 1124, R(9));
    gm_set_u32(R(31) + 1120, R(0));
    gm_set_u32(R(31) + 1116, R(28));
    gm_set_u32(R(11) + 16, R(11));
    gm_set_u32(R(31) + 1132, R(28));
    gm_set_u32(R(31) + 1136, R(28));
    gm_set_u32(R(31) + 1112, R(8));
    BL(0x807F2EB0u, __construct_array_802DC9A0);
    R(5) = FJCM_MEMBER_VT_B5D8;
    gm_set_u32(R(31) + 1240, R(28));
    R(4) = FJCM_MEMBER_VT_B7D4;
    R(11) = sp + 48;
    gm_set_u32(R(31) + 1244, R(28));
    R(3) = R(31);
    gm_set_u32(R(31) + 1236, R(5));
    gm_set_u32(R(31) + 1248, R(4));
    gm_set_u32(R(31) + 1252, R(28));
    gm_set_u32(R(31) + 1256, R(28));
    gm_set_u32(R(31) + 1260, R(28));
}

/* 0x807F2F00: sFState_c<daFloorJrCMgr_c>'s destructor (this, flags; vtable 0x8095B730) (by use) */
static void fjcm_state_dtor(GM_CTX) {
    I2_FN(0x807F2F00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807F2F28u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807F2F40: sFStateFct_c<daFloorJrCMgr_c>'s destructor (this, flags; vtable 0x8095B718) (by use) */
static void fjcm_stateFct_dtor(GM_CTX) {
    I2_FN(0x807F2F40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807F2F68u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807F2F80: dStateMgr_c<daFloorJrCMgr_c>'s destructor (this, flags; vtable 0x8095B6E8) (by use) */
static void fjcm_stateMgr_dtor_2f80(GM_CTX) {
    I2_FN(0x807F2F80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807F2FB4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F2FC4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807F2FE0: dStateMgr_c<daFloorJrCMgr_c>'s destructor (this, flags; vtable 0x8095B6B8) (by use) */
static void fjcm_stateMgr_dtor_2fe0(GM_CTX) {
    I2_FN(0x807F2FE0u);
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
            BL(0x807F3018u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807F3028u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807F3050: a member (vtable 0x8095B678)'s destructor (this, flags; vtable 0x8095B678) (by use) */
static void fjcm_mvtB678_dtor(GM_CTX) {
    I2_FN(0x807F3050u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807F3090u, hle___dt__15dStateMgrBase_cFv);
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
                BL(0x807F30ACu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807F30BCu, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807F30E0: a member (vtable 0x8095B638)'s destructor (this, flags; vtable 0x8095B638) (by use) */
static void fjcm_mvtB638_dtor(GM_CTX) {
    I2_FN(0x807F30E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x807F3124u, hle___dt__15dStateMgrBase_cFv);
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
                    BL(0x807F3140u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807F3150u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807F3170: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8095B628) (by use) */
static void fjcm_stateIfB628_dtor(GM_CTX) {
    I2_FN(0x807F3170u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 12;
            BL(0x807F31A4u, fn_802BE7C0);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807F31B0u, fn_802BE7C0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F31C0u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807F31E0: not read further (by use): calls fn_800E8300 */
static void fjcm_f31e0(GM_CTX) {
    I2_FN(0x807F31E0u);
    R(0) = 0;
    R(4) = FJCM_DATA_B61C;
    NV_R(31, R(3));
    gm_set_u32(R(3) + FB_PARAM, R(0));
    gm_set_u32(R(3) + FB_PROF_NAME, R(0));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 12;
    BL(0x807F3214u, fn_800E8300);
    R(3) = R(31);
}

/* 0x807F3230: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8095B61C) (by use) */
static void fjcm_stateIfB61C_dtor(GM_CTX) {
    I2_FN(0x807F3230u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807F325Cu, fn_802BE7C0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F326Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807F3290: a member (vtable 0x8095B600)'s destructor (this, flags; vtable 0x8095B600) (by use) */
static void fjcm_mvtB600_dtor(GM_CTX) {
    I2_FN(0x807F3290u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 8);
        R(4) = FJCM_MEMBER_VT_B600;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(0);
            BL(0x807F32D4u, hle___dla__FPv);
            R(0) = 0;
            gm_set_u32(R(30) + FB_PROF_NAME, R(0));
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F32ECu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807F3310: a member (vtable 0x8095B7D4)'s destructor (this, flags; vtable 0x8095B7D4) (by use) */
static void fjcm_mvtB7D4_dtor(GM_CTX) {
    I2_FN(0x807F3310u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(3) + 8);
        R(4) = FJCM_MEMBER_VT_B7D4;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(5), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(5) - 16;
                BL(0x807F3358u, hle___dla__FPv);
            }
            R(0) = 0;
            gm_set_u32(R(30) + FB_PROF_NAME, R(0));
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F3370u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807F3390: a member (vtable 0x8095B5D8)'s destructor (this, flags; vtable 0x8095B5D8) (by use) */
static void fjcm_mvtB5D8_dtor(GM_CTX) {
    I2_FN(0x807F3390u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0xCu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(3) + 20);
        R(4) = FJCM_MEMBER_VT_B7D4;
        gm_set_u32(R(3) + 12, R(4));
        if (CMPS(R(5), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(5) - 16;
                BL(0x807F33E0u, hle___dla__FPv);
            }
            R(0) = 0;
            gm_set_u32(R(30) + 20, R(0));
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = gm_u32(R(30) + FB_PROF_NAME);
        R(4) = FJCM_MEMBER_VT_B600;
        gm_set_u32(R(30) + 0, R(4));
        if (CMPS(R(3), 0) != 0) {
            BL(0x807F340Cu, hle___dla__FPv);
            R(0) = 0;
            gm_set_u32(R(30) + FB_PROF_NAME, R(0));
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807F3424u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807F3440: daFloorJrCMgr_c::dtor (vtable 0x8095B4F4 + 0x48) */
static void fjcm_dtor(GM_CTX) {
    I2_FN(0x807F3440u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x4D4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(31); R(0) = a_ + 0xCu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(31) + 20);
            R(3) = FJCM_MEMBER_VT_B7D4;
            gm_set_u32(R(31) + 12, R(3));
            if (CMPS(R(4), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(4) - 16;
                    BL(0x807F349Cu, hle___dla__FPv);
                }
                R(0) = 0;
                gm_set_u32(R(31) + 20, R(0));
            }
        }
        if (CMPS(R(31), 0) != 0) {
            R(3) = gm_u32(R(31) + 8);
            R(4) = FJCM_MEMBER_VT_B600;
            gm_set_u32(R(31) + 0, R(4));
            if (CMPS(R(3), 0) != 0) {
                BL(0x807F34C8u, hle___dla__FPv);
                R(0) = 0;
                gm_set_u32(R(31) + 8, R(0));
            }
        }
    }
    R(3) = R(29) + 1140;
    R(4) = FN_FJCM_STATEIFB61C_DTOR;
    R(5) = 24;
    R(6) = 4;
    BL(0x807F34E8u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x458u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x807F3500u, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x807F350Cu, fn_802BE7C0);
        }
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x807F3518u, fn_80067270);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807F3528u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807F3550: daFloorJrCMgr_c::create (vtable 0x8095B4F4 + 0x8) */
static void fjcm_create(GM_CTX) {
    I2_FN(0x807F3550u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    LFS(5, R(3) + AC_POS_X);
    R(5) = FJCM_RO_6F20;
    LFS(4, R(3) + AC_POS_Y);
    LFS(1, R(5) + 40);
    NV_R(27, R(3));
    LFS(3, R(3) + AC_POS_Z);
    R(0) = 0;
    FS(0, F(5) - F(1));
    STFS(R(3) + 1052, 3);
    FS(2, F(1) + F(5));
    R(4) = R(5) + 0;
    STFS(R(3) + 1268, 0);
    F(3) = frsp(F(5));
    STFS(R(3) + 1044, 5);
    NV_R(30, R(27));
    LFS(1, R(5) + 44);
    NV_R(29, 0);
    STFS(R(3) + 1048, 4);
    NV_R(28, 0);
    LFS(0, R(4) + 8);
    NV_R(31, 0x43300000u);
    STFS(R(3) + 1264, 2);
    FS(2, F(1) * F(0));
    LFS(31, R(5) + 52);
    gm_set_u32(R(3) + 1056, R(0));
    F(1) = frsp(F(4));
    LFS(0, R(5) + 56);
    gm_set_u32(R(3) + 1060, R(0));
    FS(28, F(31) * F(0));
    LFS(0, R(5) + 48);
    gm_set_u32(R(3) + 1064, R(0));
    FS(1, F(1) + F(2));
    LFS(29, R(5) + 60);
    gm_set_u32(R(3) + 1068, R(0));
    { uint32_t ea_ = (R(5) + 64); FU(30) = ld64(base, ea_); }
    gm_set_u32(R(3) + 1072, R(0));
    gm_set_u32(R(3) + 1076, R(0));
    gm_set_u32(R(3) + 1080, R(0));
    gm_set_u32(R(3) + 1084, R(0));
    gm_set_u32(R(3) + 1088, R(0));
    gm_set_u32(R(3) + 1092, R(0));
    gm_set_u32(R(3) + 1096, R(0));
    gm_set_u32(R(3) + 1100, R(0));
    gm_set_u32(R(3) + 1104, R(0));
    gm_set_u32(R(3) + 1108, R(0));
    STFS(sp + 8, 3);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    for (;;) {
        R(0) = R(28) ^ 0x80000000u;
        LFS(0, R(27) + 1044);
        gm_set_u32(sp + 28, R(0));
        R(4) = R(28);
        FS(1, F(0) - F(29));
        R(5) = sp + 8;
        gm_set_u32(sp + 24, R(31));
        R(3) = 302;
        R(6) = 0;
        R(7) = 0;
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(30));
        FS(0, F(31) * F(0));
        FS(0, F(1) + F(0));
        FS(0, F(28) + F(0));
        STFS(sp + 8, 0);
        BL(0x807F368Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        gm_set_u32(R(3) + 1696, R(29));
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(29) + 1692, R(3));
        }
        NV_R(28, R(28) + 1);
        gm_set_u32(R(30) + 1056, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(28), 14);
        NV_R(29, R(3));
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u32(R(3) + 1692, R(0));
    R(3) = R(27);
    BL(0x807F36C4u, hle_fn_2_85FC0);
    R(12) = gm_u32(R(27) + 1236);
    R(3) = R(27) + 1236;
    R(4) = 32;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F36E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 212);
    R(4) = FJCM_SID_IDLE;
    ctx->ctr = R(12);
    { ctx->lr = 0x807F36FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 120; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 112; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[28].u = ld64(base, ea_); }
    R(11) = sp + 64;
}

/* 0x807F3740: not read further (by use): no calls */
static void fjcm_f3740(GM_CTX) {
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F3750: not read further (by use): no calls; fields + 124 */
static void fjcm_f3750(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F3770: not read further (by use): calls fn_802BE800; fields + 1136 */
static void fjcm_f3770(GM_CTX) {
    I2_FN(0x807F3770u);
    R(5) = FJCM_RO_6F20;
    R(4) = R(5) + 0;
    LFS(4, R(5) + 48);
    NV_R(31, R(3) + 1124);
    LFS(3, R(5) + 72);
    NV_R(30, R(3) + 1140);
    LFS(2, R(4) + 12);
    NV_R(29, 0);
    LFS(1, R(5) + 52);
    NV_R(28, R(3));
    LFS(0, R(5) + 76);
    STFS(R(3) + 1160, 4);
    STFS(R(3) + 1152, 4);
    STFS(R(3) + 1184, 3);
    STFS(R(3) + 1176, 4);
    STFS(R(3) + 1208, 2);
    STFS(R(3) + 1200, 1);
    STFS(R(3) + 1232, 0);
    STFS(R(3) + 1224, 4);
    for (;;) {
        R(3) = R(31);
        R(4) = R(30);
        BL(0x807F37E8u, fn_802BE800);
        R(3) = gm_u32(R(28) + 1136);
        NV_R(29, R(29) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        NV_R(30, R(30) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(28) + 1136, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x807F3830: daFloorJrCMgr_c::execute (vtable 0x8095B4F4 + 0x20) */
static void fjcm_execute(GM_CTX) {
    I2_FN(0x807F3830u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F384Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807F3860: daFloorJrCMgr_c::doDelete (vtable 0x8095B4F4 + 0x14) */
static void fjcm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807F3870: not read further (by use): no calls; fields + 840 */
static void fjcm_f3870(GM_CTX) {
    GM_FN(0x807F3870u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    LFS(0, R(4) + 0);
    R(3) = gm_u8(R(3) + 840);
    R(5) = D_8042C1A0;
    gm_set_u32(sp + 8, R(0));
    R(6) = gm_u8(R(5) + R(3));
    R(5) = 0x80930000u;
    R(3) = 0x80930000u;
    { uint32_t ea_ = (R(5) + 28512); FU(3) = ld64(base, ea_); }
    R(0) = (int8_t)R(6);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    R(3) = R(3) + 28448;
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    LFS(1, R(3) + 12);
    FS(2, F(2) - F(3));
    FS(1, F(2) * F(1));
    FS(1, F(0) - F(1));
}

/* 0x807F38D0: not read further (by use): calls fjcm_f3870 */
static void fjcm_f38d0(GM_CTX) {
    I2_FN(0x807F38D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(5) + 16);
    NV_R(30, R(4));
    NV_R(31, R(5));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(5) + 8);
        R(6) = D_8042C1A0;
        NV_R(28, 0x43300000u);
        NV_R(26, gm_u8(R(6) + R(0)));
        NV_R(27, 0x80930000u);
        gm_set_u32(sp + 8, R(28));
        NV_R(29, 0x80930000u);
        R(0) = (int8_t)R(26);
        LFS(31, R(4) + 172);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        LFS(0, R(5) + 4);
        { uint32_t ea_ = (R(27) + 28512); FU(3) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
        FS(1, F(31) - F(0));
        LFS(0, R(29) + 28496);
        FS(2, F(2) - F(3));
        FS(1, F(2) * F(1));
        if (wm_fge(GM_PASS, 1, 0)) {
            R(4) = R(31);
            BL(0x807F3960u, hle_fn_2_860C0);
            R(4) = (int8_t)R(26);
            gm_set_u32(sp + 8, R(28));
            R(0) = R(4) ^ 0x80000000u;
            { uint32_t ea_ = (R(27) + 28512); FU(2) = ld64(base, ea_); }
            gm_set_u32(sp + 12, R(0));
            FS(3, F(1) - F(31));
            LFS(0, R(29) + 28496);
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(1, F(1) * F(3));
            if (wm_fge(GM_PASS, 1, 0)) {
                R(3) = gm_u32(R(31) + 16);
                R(0) = gm_u32(R(30) + 1640);
                R(3) = gm_u32(R(3) + 1640);
                R(0) = R(0) - R(3);
                R(0) = ((int32_t)R(4) * (int32_t)R(0));
                if (CMPS(R(0), 1) == 0) {
                    gm_set_u32(R(31) + 16, R(30));
                    R(3) = 1;
                    R(11) = sp + 48;
                    return;
                }
            }
        }
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x807F39E0: not read further (by use): no calls */
static void fjcm_f39e0(GM_CTX) {
    I2_FN(0x807F39E0u);
    FU(31) = FU(1);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    { uint32_t ea_ = R(3) + 1236; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F3A1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        STFS(R(3) + 0, 31);
        STFS(R(3) + 4, 31);
        gm_set_u32(R(3) + 8, R(30));
        gm_set_u32(R(3) + 16, R(29));
        gm_set_u8(R(3) + 12, (uint8_t)R(31));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x807F3A70: a member's virtual (its vtable 0x8095B5D8 + 0x1C) (by use) */
static void fjcm_mvtB5D8_1C(GM_CTX) {
    I2_FN(0x807F3A70u);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + FB_PARAM);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        R(3) = 0;
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(31) + 16);
            if (CMPS(R(30), R(0)) < 0) {
                R(3) = 1;
            }
        }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 12);
            R(3) = R(31) + 12;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807F3AC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(31) + 20);
        R(0) = gm_u8(R(3) + R(30));
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            R(3) = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(31) + 16);
                if (CMPS(R(30), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(31) + 12);
                R(3) = R(31) + 12;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F3B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(4) = gm_u32(R(31) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            R(3) = 0;
            R(0) = gm_u8(R(4) + R(30));
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(4) + R(30), (uint8_t)R(0));
            R(4) = gm_u32(R(31) + 24);
            R(0) = R(4) + 1;
            gm_set_u32(R(31) + 24, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(31) + FB_PARAM);
                if (CMPS(R(30), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(31) + 0);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F3B64u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(0) = ((int32_t)R(30) * 20);
            R(3) = gm_u32(R(31) + FB_PROF_NAME);
            R(3) = R(3) + R(0);
            return;
        }
        NV_R(30, R(30) + 1);
    }
    R(3) = 0;
}

/* 0x807F3BA0: a member's virtual (its vtable 0x8095B7D4 + 0x18) (by use) */
static void fjcm_mvtB7D4_18(GM_CTX) {
    return;
}

/* 0x807F3BB0: a member's virtual (its vtable 0x8095B5D8 + 0x18) (by use) */
static void fjcm_mvtB5D8_18(GM_CTX) {
    return;
}

/* 0x807F3BC0: daFloorJrCMgr_c::initializeState_Idle (its StateID's, sinit) */
static void fjcm_initializeState_Idle(GM_CTX) {
    return;
}

/* 0x807F3BD0: daFloorJrCMgr_c::finalizeState_Idle (its StateID's, sinit) */
static void fjcm_finalizeState_Idle(GM_CTX) {
    return;
}

/* 0x807F3BE0: daFloorJrCMgr_c::executeState_Idle (its StateID's, sinit) */
static void fjcm_executeState_Idle(GM_CTX) {
    I2_FN(0x807F3BE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    R(0) = 0x43300000u;
    NV_R(21, R(3));
    gm_set_u32(sp + 88, R(0));
    NV_R(19, R(21));
    NV_R(20, 0);
    gm_set_u32(sp + 96, R(0));
    NV_R(26, FJCM_RO_6F20);
    for (;;) {
        R(3) = gm_u32(R(19) + 1056);
        if (CMPS(R(3), 0) != 0) {
            BL(0x807F3C64u, hle_fn_2_85020);
        }
        NV_R(20, R(20) + 1);
        NV_R(19, R(19) + 4);
        if (CMPS(R(20), 14) >= 0) break;
        GM_LOOP();
    }
    R(0) = R(21) + 1236;
    R(3) = 0;
    gm_set_u32(sp + 48, R(3));
    gm_set_u32(sp + 52, R(0));
    for (;;) {
        NV_R(19, gm_u32(sp + 52));
        R(4) = gm_u32(sp + 48);
        R(0) = gm_u32(R(19) + 4);
        if (CMPS(R(4), R(0)) >= 0) break;
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(3) = 0;
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(19) + 16);
            if (CMPS(R(4), R(0)) < 0) {
                R(3) = 1;
            }
        }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(19) + 12);
            R(3) = R(19) + 12;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807F3CE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(19) + 20);
        R(0) = gm_u32(sp + 48);
        R(0) = gm_u8(R(3) + R(0));
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(3) = gm_u32(sp + 48);
        R(0) = R(3) + 1;
        gm_set_u32(sp + 48, R(0));
    }
    NV_R(25, gm_u32(sp + 48));
    R(3) = R(26) + 0;
    NV_R(29, gm_u32(sp + 52));
    gm_set_u32(sp + 80, R(25));
    NV_R(28, D_8042C1A0);
    { uint32_t ea_ = (R(26) + 64); FU(27) = ld64(base, ea_); }
    NV_R(27, R(21) + 1236);
    gm_set_u32(sp + 84, R(29));
    LFS(26, R(3) + 4);
    int at_test = 1;                    /* (the loop is entered at its test) */
    for (;;) {
      if (!at_test) {
        cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
        R(3) = 0;
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 4);
            if (CMPS(R(25), R(0)) < 0) {
                R(3) = 1;
            }
        }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807F3D58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = ((int32_t)R(25) * 20);
        R(3) = gm_u32(R(29) + 8);
        NV_R(25, R(25) + 1);
        NV_R(22, R(3) + R(0));
        R(0) = gm_u32(R(22) + 8);
        LFS(0, R(22) + 0);
        R(0) = gm_u8(R(28) + R(0));
        R(0) = (int8_t)R(0);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 92, R(0));
        { uint32_t ea_ = sp + 88; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(27));
        FS(1, F(1) * F(26));
        FS(0, F(0) + F(1));
        STFS(R(22) + 0, 0);
        for (;;) {
            R(0) = gm_u32(R(29) + 4);
            if (CMPS(R(25), R(0)) >= 0) break;
            cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
            R(3) = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(29) + 16);
                if (CMPS(R(25), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(29) + 12);
                R(3) = R(29) + 12;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F3DE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(29) + 20);
            R(0) = gm_u8(R(3) + R(25));
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) break;
            GM_LOOP();
            NV_R(25, R(25) + 1);
        }
        LFS(1, R(22) + 0);
        LFS(0, R(21) + 1268);
        cr_fcmp(ctx, 0, F(1), F(0));
        int inside = 0;
        if (!CR_BIT(ctx, 0)) {
            LFS(0, R(21) + 1264);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 0)) inside = 1;
        }
        if (!inside) {
            R(12) = gm_u32(R(21) + 1236);
            R(3) = R(21) + 1236;
            R(4) = R(22);
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x807F3E24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
      }
        at_test = 0;
        R(0) = gm_u32(R(21) + 1240);
        gm_set_u32(sp + 40, R(0));
        gm_set_u32(sp + 44, R(27));
        for (;;) {
            NV_R(19, gm_u32(sp + 44));
            R(4) = gm_u32(sp + 40);
            R(0) = gm_u32(R(19) + 4);
            if (CMPS(R(4), R(0)) >= 0) break;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            R(3) = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(19) + 16);
                if (CMPS(R(4), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(19) + 12);
                R(3) = R(19) + 12;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F3E8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(19) + 20);
            R(0) = gm_u32(sp + 40);
            R(0) = gm_u8(R(3) + R(0));
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(3) = gm_u32(sp + 40);
            R(0) = R(3) + 1;
            gm_set_u32(sp + 40, R(0));
        }
        R(3) = gm_u32(sp + 44);
        R(0) = 0;
        R(4) = gm_u32(sp + 40);
        cr_cmp_u(ctx, 0, R(29), R(3));
        gm_set_u32(sp + 72, R(4));
        gm_set_u32(sp + 76, R(3));
        int skip_5 = 0;
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(25), R(4)) == 0) skip_5 = 1;
        }
        if (!skip_5) {
            R(0) = 1;
        }
        if (CMPS(R(0), 0) == 0) break;
        GM_LOOP();
    }
    R(3) = R(26) + 0;
    LFS(28, R(3) + 12);
    NV_R(25, R(21));
    LFS(29, R(3) + 16);
    NV_R(28, D_8042C1A0);
    { uint32_t ea_ = (R(26) + 64); FU(26) = ld64(base, ea_); }
    NV_R(31, R(21) + 1236);
    LFS(27, R(26) + 48);
    NV_R(22, 0);
    LFS(30, R(3) + 28);
    NV_R(29, 1);
    LFS(31, R(26) + 80);
    NV_R(30, 0x80430000u);
    NV_R(27, 0);
    for (;;) {
        gm_set_u32(sp + 32, R(27));
        LFS(25, R(26) + 48);
        gm_set_u32(sp + 36, R(31));
        for (;;) {
            NV_R(19, gm_u32(sp + 36));
            R(4) = gm_u32(sp + 32);
            R(0) = gm_u32(R(19) + 4);
            if (CMPS(R(4), R(0)) >= 0) break;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            R(3) = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(19) + 16);
                if (CMPS(R(4), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(19) + 12);
                R(3) = R(19) + 12;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F3F74u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(19) + 20);
            R(0) = gm_u32(sp + 32);
            R(0) = gm_u8(R(3) + R(0));
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(3) = gm_u32(sp + 32);
            R(0) = R(3) + 1;
            gm_set_u32(sp + 32, R(0));
        }
        NV_R(24, gm_u32(sp + 32));
        NV_R(23, gm_u32(sp + 36));
        gm_set_u32(sp + 64, R(24));
        gm_set_u32(sp + 68, R(23));
        for (;;) {
            R(0) = gm_u32(R(21) + 1240);
            gm_set_u32(sp + 16, R(0));
            gm_set_u32(sp + 20, R(31));
            for (;;) {
                NV_R(19, gm_u32(sp + 20));
                R(4) = gm_u32(sp + 16);
                R(0) = gm_u32(R(19) + 4);
                if (CMPS(R(4), R(0)) >= 0) break;
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                R(3) = 0;
                if (!CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(19) + 16);
                    if (CMPS(R(4), R(0)) < 0) {
                        R(3) = 1;
                    }
                }
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(19) + 12);
                    R(3) = R(19) + 12;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807F417Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                R(3) = gm_u32(R(19) + 20);
                R(0) = gm_u32(sp + 16);
                R(0) = gm_u8(R(3) + R(0));
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(3) = gm_u32(sp + 16);
                R(0) = R(3) + 1;
                gm_set_u32(sp + 16, R(0));
            }
            R(3) = gm_u32(sp + 20);
            R(0) = 0;
            R(4) = gm_u32(sp + 16);
            cr_cmp_u(ctx, 0, R(23), R(3));
            gm_set_u32(sp + 56, R(4));
            gm_set_u32(sp + 60, R(3));
            int skip_6 = 0;
            if (CR_BIT(ctx, 2)) {
                if (CMPS(R(24), R(4)) == 0) skip_6 = 1;
            }
            if (!skip_6) {
                R(0) = 1;
            }
            if (CMPS(R(0), 0) == 0) break;
            GM_LOOP();
            cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
            R(3) = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(23) + 4);
                if (CMPS(R(24), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(23) + 0);
                R(3) = R(23);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F3FD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(0) = ((int32_t)R(24) * 20);
            R(4) = gm_u32(R(23) + 8);
            R(3) = gm_u32(R(25) + 1056);
            NV_R(20, R(4) + R(0));
            LFS(2, R(3) + 172);
            R(0) = gm_u32(R(20) + 8);
            LFS(0, R(20) + 4);
            R(0) = gm_u8(R(28) + R(0));
            FS(0, F(2) - F(0));
            R(0) = (int8_t)R(0);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 100, R(0));
            { uint32_t ea_ = sp + 96; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(26));
            FS(0, F(1) * F(0));
            if (wm_fge(GM_PASS, 0, 27)) {
                gm_set_u32(sp + 92, R(0));
                R(3) = R(21) + 1112;
                LFS(0, R(20) + 0);
                { uint32_t ea_ = sp + 88; FU(1) = ld64(base, ea_); }
                FS(0, F(0) - F(2));
                FS(1, F(1) - F(26));
                FS(24, F(1) * F(0));
                FU(1) = FU(24);
                BL(0x807F4040u, fn_800E85A0);
                FS(0, F(28) - F(29));
                FS(25, F(25) + F(1));
                cr_fcmp(ctx, 0, F(0), F(24));
                if (CR_BIT(ctx, 0)) {
                    FS(0, F(28) + F(29));
                    cr_fcmp(ctx, 0, F(24), F(0));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = gm_u8(R(20) + 12);
                        R(3) = gm_u32(R(25) + 1056);
                        gm_set_u8(R(3) + 1678, (uint8_t)R(29));
                        gm_set_u8(R(3) + 909, (uint8_t)R(0));
                    }
                }
                R(4) = gm_u32(R(25) + 1056);
                R(3) = R(21);
                R(5) = R(20);
                BL(0x807F407Cu, hle_fn_2_86120);
                if (CMPS(R(3), 0) != 0) {
                    R(4) = gm_u32(R(25) + 1056);
                    R(3) = sp + 24;
                    NV_R(20, gm_u32(R(30) - 25248));
                    NV_R(19, gm_u32(R(4) + 1640));
                    R(4) = R(4) + 172;
                    BL(0x807F409Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(20);
                    R(5) = sp + 24;
                    R(6) = (int16_t)R(19);
                    R(4) = 1442;
                    R(7) = 0;
                    BL(0x807F40B4u, YetAnotherSoundPlayer_80198FC0);
                }
            }
            NV_R(24, R(24) + 1);
            for (;;) {
                R(0) = gm_u32(R(23) + 4);
                if (CMPS(R(24), R(0)) >= 0) break;
                cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
                R(3) = 0;
                if (!CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(23) + 16);
                    if (CMPS(R(24), R(0)) < 0) {
                        R(3) = 1;
                    }
                }
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(23) + 12);
                    R(3) = R(23) + 12;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807F4104u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                R(3) = gm_u32(R(23) + 20);
                R(0) = gm_u8(R(3) + R(24));
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) break;
                GM_LOOP();
                NV_R(24, R(24) + 1);
            }
        }
        FU(1) = FU(25);
        R(3) = gm_u32(R(25) + 1056);
        BL(0x807F41CCu, hle_fn_2_84EC0);
        FS(0, F(25) * F(30));
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 1)) {
            FU(0) = FU(31);
        }
        FU(0) = fctiw_bits(F(0), 1);
        R(4) = sp + 8;
        { uint32_t ea_ = sp + 104; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 108);
        gm_set_u8(sp + 15, (uint8_t)R(0));
        R(5) = R(0) & 0xFFu;
        R(0) = rotl32(R(0), 8) & 0xFF00u;
        R(3) = ((int32_t)R(5) * 20);
        R(0) = R(0) - R(5);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 100, R(3));
        R(3) = ((int32_t)R(5) * 80);
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = sp + 96; FU(0) = ld64(base, ea_); }
        gm_set_u32(sp + 100, R(0));
        R(0) = R(3) ^ 0x80000000u;
        FS(2, F(0) - F(26));
        gm_set_u32(sp + 92, R(0));
        { uint32_t ea_ = sp + 96; FU(0) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 88; FU(1) = ld64(base, ea_); }
        FS(2, F(2) / F(31));
        FS(1, F(1) - F(26));
        FS(0, F(0) - F(26));
        FU(2) = fctiw_bits(F(2), 1);
        FS(1, F(1) / F(31));
        { uint32_t ea_ = sp + 112; st64(base, ea_, FU(2)); }
        R(0) = gm_u32(sp + 116);
        gm_set_u8(sp + 14, (uint8_t)R(0));
        FS(0, F(0) / F(31));
        FU(1) = fctiw_bits(F(1), 1);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 120; st64(base, ea_, FU(1)); }
        { uint32_t ea_ = sp + 128; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 124);
        R(0) = gm_u32(sp + 132);
        gm_set_u8(sp + 12, (uint8_t)R(0));
        gm_set_u8(sp + 13, (uint8_t)R(3));
        R(0) = gm_u32(sp + 12);
        gm_set_u32(sp + 8, R(0));
        R(3) = gm_u32(R(25) + 1056);
        BL(0x807F4280u, hle_fn_2_84EF0);
        NV_R(22, R(22) + 1);
        NV_R(25, R(25) + 4);
        if (CMPS(R(22), 14) >= 0) break;
        GM_LOOP();
    }
    NV_R(19, R(21));
    NV_R(20, 0);
    for (;;) {
        R(3) = gm_u32(R(19) + 1056);
        if (CMPS(R(3), 0) != 0) {
            BL(0x807F42A8u, hle_fn_2_84F70);
            R(3) = gm_u32(R(19) + 1056);
            BL(0x807F42B0u, hle_fn_2_85030);
        }
        NV_R(20, R(20) + 1);
        NV_R(19, R(19) + 4);
        if (CMPS(R(20), 14) >= 0) break;
        GM_LOOP();
    }
    NV_R(19, 0);
    for (;;) {
        R(3) = gm_u32(R(21) + 1056);
        if (CMPS(R(3), 0) != 0) {
            BL(0x807F42D4u, hle_fn_2_85140);
        }
        NV_R(19, R(19) + 1);
        NV_R(21, R(21) + 4);
        if (CMPS(R(19), 14) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 192;
}

/* 0x807F4340: a member's virtual (its vtable 0x8095B5D8 + 0x24) (by use) */
static void fjcm_mvtB5D8_24(GM_CTX) {
    I2_FN(0x807F4340u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = gm_u32(R(28) + FB_PARAM);
        if (CMPS(R(31), R(3)) >= 0) break;
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        R(0) = 0;
        if (!CR_BIT(ctx, 0)) {
            if (CMPS(R(31), R(3)) < 0) {
                R(0) = 1;
            }
        }
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807F43A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = gm_u32(R(28) + FB_PROF_NAME);
        R(0) = R(0) + R(30);
        if (CMPU(R(29), R(0)) == 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            R(3) = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(28) + 16);
                if (CMPS(R(31), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(28) + 12);
                R(3) = R(28) + 12;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F43ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(28) + 20);
            R(0) = gm_u8(R(3) + R(31));
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(28) + 24);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                R(3) = 0;
                R(0) = R(4) - 1;
                gm_set_u32(R(28) + 24, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(28) + 16);
                    if (CMPS(R(31), R(0)) < 0) {
                        R(3) = 1;
                    }
                }
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(28) + 12);
                    R(3) = R(28) + 12;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807F4440u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                R(4) = gm_u32(R(28) + 20);
                R(3) = 1;
                R(0) = gm_u8(R(4) + R(31));
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(4) + R(31), (uint8_t)R(0));
                return;
            }
            R(3) = 0;
            return;
        }
        NV_R(30, R(30) + 20);
        NV_R(31, R(31) + 1);
    }
    R(3) = 0;
}

/* 0x807F44A0: a member's virtual (its vtable 0x8095B638 + 0xC) (by use) */
static void fjcm_mvtB638_C(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F44C0: not read further (by use): no calls; fields + 0, + 124 */
static void fjcm_f44c0(GM_CTX) {
    I2_FN(0x807F44C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F44E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F4500u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F4518u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807F4530: not read further (by use): no calls; fields + 124 */
static void fjcm_f4530(GM_CTX) {
    R(4) = gm_u32(R(3) + 124);
    R(0) = R(3) + 64;
    R(0) = R(0) - R(4);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x807F4550: not read further (by use): no calls; fields + 0, + 124 */
static void fjcm_f4550(GM_CTX) {
    I2_FN(0x807F4550u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F4574u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F4590u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = R(31) + FB_PARAM;
        gm_set_u32(R(31) + 124, R(0));
    }
}

/* 0x807F45B0: not read further (by use): no calls */
static void fjcm_f45b0(GM_CTX) {
    R(0) = R(3) + 64;
    gm_set_u32(R(3) + 124, R(0));
    R(3) = R(0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F45D0: not read further (by use): no calls; fields + 124 */
static void fjcm_f45d0(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F45F0: not read further (by use): no calls */
static void fjcm_f45f0(GM_CTX) {
    { uint32_t ea_ = R(3) + FB_PARAM; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F4600: not read further (by use): no calls */
static void fjcm_f4600(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F4610: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void fjcm_stateFct_build(GM_CTX) {
    I2_FN(0x807F4610u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F4640u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807F4670: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void fjcm_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807F4680: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void fjcm_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F46A0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void fjcm_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F46C0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void fjcm_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F46E0: not read further (by use): no calls; fields + 124 */
static void fjcm_f46e0(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F4700: not read further (by use): no calls; fields + 124 */
static void fjcm_f4700(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F4720: not read further (by use): no calls */
static void fjcm_f4720(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F4730: not read further (by use): no calls */
static void fjcm_f4730(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F4740: not read further (by use): no calls */
static void fjcm_f4740(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F4750: not read further (by use): no calls */
static void fjcm_f4750(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F4760: not read further (by use): no calls */
static void fjcm_f4760(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F4770: not read further (by use): no calls */
static void fjcm_f4770(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F4780: not read further (by use): no calls */
static void fjcm_f4780(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F4790: not read further (by use): no calls */
static void fjcm_f4790(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F47A0: a member's virtual (its vtable 0x8095B5D8 + 0x14) (by use) */
static void fjcm_mvtB5D8_14(GM_CTX) {
    I2_FN(0x807F47A0u);
    R(5) = R(4);
    R(6) = 0;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 12);
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 12;
    { ctx->lr = 0x807F47D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u32(R(30) + 24, R(0));
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(30) + FB_PARAM);
        if (CMPS(R(31), R(0)) >= 0) break;
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        R(3) = 0;
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(30) + 16);
            if (CMPS(R(31), R(0)) < 0) {
                R(3) = 1;
            }
        }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(30) + 12);
            R(3) = R(30) + 12;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807F4820u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(30) + 20);
        R(0) = gm_u8(R(3) + R(31));
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + R(31), (uint8_t)R(0));
        NV_R(31, R(31) + 1);
    }
}

/* 0x807F4860: a member's virtual (its vtable 0x8095B5D8 + 0x20) (by use) */
static void fjcm_mvtB5D8_20(GM_CTX) {
    I2_FN(0x807F4860u);
    NV_R(31, 0);
    NV_R(30, R(3));
    NV_R(29, 0);
    NV_R(28, R(4));
    for (;;) {
        R(0) = gm_u32(R(30) + FB_PARAM);
        if (CMPS(R(31), R(0)) >= 0) break;
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        R(3) = 0;
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(30) + 16);
            if (CMPS(R(31), R(0)) < 0) {
                R(3) = 1;
            }
        }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(30) + 12);
            R(3) = R(30) + 12;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807F48C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(30) + 20);
        R(0) = gm_u8(R(3) + R(31));
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            R(3) = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(30) + FB_PARAM);
                if (CMPS(R(31), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(30) + 0);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F4910u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(0) = gm_u32(R(30) + FB_PROF_NAME);
            R(0) = R(0) + R(29);
            if (CMPU(R(28), R(0)) == 0) {
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                R(3) = 0;
                if (!CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(30) + 16);
                    if (CMPS(R(31), R(0)) < 0) {
                        R(3) = 1;
                    }
                }
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(30) + 12);
                    R(3) = R(30) + 12;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807F4958u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                R(4) = gm_u32(R(30) + 20);
                R(3) = 1;
                R(0) = gm_u8(R(4) + R(31));
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(4) + R(31), (uint8_t)R(0));
                R(4) = gm_u32(R(30) + 24);
                R(0) = R(4) + 1;
                gm_set_u32(R(30) + 24, R(0));
                return;
            }
        }
        NV_R(29, R(29) + 20);
        NV_R(31, R(31) + 1);
    }
    R(3) = 0;
}

/* 0x807F49C0: a member's virtual (its vtable 0x8095B5D8 + 0xC) (by use) */
static void fjcm_mvtB5D8_C(GM_CTX) {
    I2_FN(0x807F49C0u);
    NV_R(31, R(3));
    gm_set_u32(R(3) + FB_PARAM, R(4));
    R(3) = ((int32_t)R(4) * 20);
    BL(0x807F49E0u, __nwa__FUl_802B9250);
    gm_set_u32(R(31) + FB_PROF_NAME, R(3));
    R(3) = R(31);
    R(4) = 0;
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F49FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807F4A10: a member's virtual (its vtable 0x8095B5D8 + 0x10) (by use) */
static void fjcm_mvtB5D8_10(GM_CTX) {
    I2_FN(0x807F4A10u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(5));
    NV_R(30, R(3));
    gm_set_u32(R(3) + FB_PARAM, R(4));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        NV_R(31, gm_u32(D_8042AE10));
    }
    R(0) = gm_u32(R(3) + 4);
    R(4) = R(31);
    R(5) = 4;
    R(3) = ((int32_t)R(0) * 20);
    BL(0x807F4A54u, __nwa__FUlPQ23EGG4Heapi_802B9270);
    gm_set_u32(R(30) + FB_PROF_NAME, R(3));
    R(3) = R(30);
    R(4) = R(31);
    R(12) = gm_u32(R(30) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F4A70u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807F4A90: a member's virtual (its vtable 0x8095B600 + 0x14) (by use) */
static void fjcm_mvtB600_14(GM_CTX) {
    return;
}

/* 0x807F4AA0: a member's virtual (its vtable 0x8095B7D4 + 0xC) (by use) */
static void fjcm_mvtB7D4_C(GM_CTX) {
    I2_FN(0x807F4AA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(30, R(3));
    gm_set_u32(R(3) + FB_PARAM, R(4));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(4));
        R(3) = R(4) + 16;
        BL(0x807F4AD0u, __nwa__FUl_802B9250);
        R(7) = R(31);
        R(4) = FN_FJCM_F4B50;
        R(5) = 0;
        R(6) = 1;
        BL(0x807F4AE8u, __construct_new_array_802DC7E0);
        gm_set_u32(R(30) + FB_PROF_NAME, R(3));
    } else {
        NV_R(31, R(4));
        R(3) = R(4) + 16;
        BL(0x807F4AFCu, __nwa__FUl_802B9250);
        R(7) = R(31);
        R(4) = FN_FJCM_F4B50;
        R(5) = 0;
        R(6) = 1;
        BL(0x807F4B14u, __construct_new_array_802DC7E0);
        gm_set_u32(R(30) + FB_PROF_NAME, R(3));
    }
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(4) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F4B30u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807F4B50: not read further (by use): no calls */
static void fjcm_f4b50(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 0, (uint8_t)R(0));
}

/* 0x807F4B60: a member's virtual (its vtable 0x8095B7D4 + 0x10) (by use) */
static void fjcm_mvtB7D4_10(GM_CTX) {
    I2_FN(0x807F4B60u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(30, R(5));
    NV_R(29, R(3));
    gm_set_u32(R(3) + FB_PARAM, R(4));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        NV_R(30, gm_u32(D_8042AE10));
    }
    if (CMPS(R(6), 0) != 0) {
        NV_R(31, gm_u32(R(3) + 4));
        R(4) = R(30);
        R(5) = 4;
        R(3) = R(31) + 16;
        BL(0x807F4BB0u, __nwa__FUlPQ23EGG4Heapi_802B9270);
        R(7) = R(31);
        R(4) = FN_FJCM_F4B50;
        R(5) = 0;
        R(6) = 1;
        BL(0x807F4BC8u, __construct_new_array_802DC7E0);
        gm_set_u32(R(29) + FB_PROF_NAME, R(3));
    } else {
        NV_R(31, gm_u32(R(3) + 4));
        R(4) = R(30);
        R(5) = 4;
        R(3) = R(31) + 16;
        BL(0x807F4BE4u, __nwa__FUlPQ23EGG4Heapi_802B9270);
        R(7) = R(31);
        R(4) = FN_FJCM_F4B50;
        R(5) = 0;
        R(6) = 1;
        BL(0x807F4BFCu, __construct_new_array_802DC7E0);
        gm_set_u32(R(29) + FB_PROF_NAME, R(3));
    }
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F4C18u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807F4C40: a member's virtual (its vtable 0x8095B7D4 + 0x14) (by use) */
static void fjcm_mvtB7D4_14(GM_CTX) {
    return;
}

/* 0x807F4C50: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void fjcm_sinit(GM_CTX) {
    I2_FN(0x807F4C50u);
    gptr sp = gm_frame_sp;
    R(7) = FJCM_PROFILE;
    R(3) = R(7) + 776;
    R(6) = R(7) + 788;
    R(5) = R(7) + 800;
    R(4) = R(7) + 812;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 776));
    R(10) = gm_u32(R(7) + 788);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 30632;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 800);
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
    BL(0x807F4CD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 30632;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, FJCM_DATA_B834);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_807F4D60;
    R(9) = gm_u32(sp + 24);
    R(5) = FJCM_BSS_8848;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 30632, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807F4D40u, __register_global_object_8076D820);
}

/* 0x807F4EE0: the profile's build (FLYDOKAN_DOWN): new daFlydokanDown_c, its constructor inlined (the vtable 0x8095B878) */
static void fd_build(GM_CTX) {
    I2_FN(0x807F4EE0u);
    R(3) = 1376;
    BL(0x807F4EF8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807F4F08u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80306D60;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807F4F1Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x807F4F2Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 960;
        R(6) = 12;
        R(4) = D_8016A2F0;
        R(5) = D_8016A340;
        R(7) = 32;
        BL(0x807F4F4Cu, __construct_array_802DC9A0);
        R(3) = R(31) + 1344;
        BL(0x807F4F54u, hle_fn_8016A2F0);
        R(3) = FD_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807F4F80: not read further (by use): no calls; fields + 4, + 176, + 260, + 1360 */
static void fd_f4f80(GM_CTX) {
    GM_FN(0x807F4F80u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = FD_RO_6F78;
    R(4) = 0x43300000u;
    R(5) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(sp + 8, R(4));
    R(0) = rotl32(R(5), 16) & 0xFFu;
    { uint32_t ea_ = (R(6) + 16); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    R(0) = R(5) & 0x1u;
    CR0(ctx, R(0));
    R(0) = -32768;
    LFS(1, R(6) + 0);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    st16(base, (R(3) + 260), R(0));
    FS(2, F(0) - F(2));
    LFS(0, R(3) + 176);
    FS(1, F(1) * F(2));
    FS(0, F(0) - F(1));
    STFS(R(3) + 176, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        LFS(0, R(6) + 4);
        R(4) = (int16_t)ld16(base, (R(4) - 18608));
        R(0) = 0;
        STFS(R(3) + 232, 0);
        st16(base, (R(3) + 1360), R(4));
        gm_set_u8(R(3) + 840, (uint8_t)R(0));
    } else {
        R(4) = 0x80430000u;
        LFS(0, R(6) + 8);
        R(4) = (int16_t)ld16(base, (R(4) - 18608));
        R(0) = 1;
        STFS(R(3) + 232, 0);
        R(4) = (uint32_t)-(int32_t)R(4);
        st16(base, (R(3) + 1360), R(4));
        gm_set_u8(R(3) + 840, (uint8_t)R(0));
    }
    LFS(0, R(6) + 12);
    STFS(R(3) + 236, 0);
}

/* 0x807F5020: (empty; no StateID or vtable here refers to it) (by use) */
static void fd_noop_f5020(GM_CTX) {
    return;
}

/* 0x807F5030: (empty; no StateID or vtable here refers to it) (by use) */
static void fd_noop_f5030(GM_CTX) {
    return;
}

/* 0x807F5040: daFlydokanDown_c::dtor (vtable 0x8095B878 + 0x48) */
static void fd_dtor(GM_CTX) {
    I2_FN(0x807F5040u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1344;
            BL(0x807F5074u, hle_fn_8016A340);
            R(3) = R(30) + 960;
            R(4) = D_8016A340;
            R(5) = 12;
            R(6) = 32;
            BL(0x807F508Cu, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = -1;
            BL(0x807F5098u, hle_fn_8016A340);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x807F50A4u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807F50B0u, hle___dt__13dStageActor_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F50C0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807F50E0: the profile's build (FLYDOKAN_LEFT): new daFlydokanLeft_c, its constructor inlined (the vtable 0x8095B968) */
static void fl_build(GM_CTX) {
    I2_FN(0x807F50E0u);
    R(3) = 1376;
    BL(0x807F50F8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807F5108u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80306D60;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807F511Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x807F512Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 960;
        R(6) = 12;
        R(4) = D_8016A2F0;
        R(5) = D_8016A340;
        R(7) = 32;
        BL(0x807F514Cu, __construct_array_802DC9A0);
        R(3) = R(31) + 1344;
        BL(0x807F5154u, hle_fn_8016A2F0);
        R(3) = FL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807F5180: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 4, + 172, + 260, + 909, + 1360, + 1368 */
static void fl_f5180(GM_CTX) {
    I2_FN(0x807F5180u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    NV_R(30, FL_RO_6F90);
    R(4) = gm_u32(R(3) + FB_PARAM);
    LFS(3, R(30) + 4);
    R(4) = rotl32(R(4), 16) & 0xFFu;
    gm_set_u32(sp + 12, R(4));
    R(4) = 16384;
    { uint32_t ea_ = (R(30) + 32); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(0, R(30) + 0);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    LFS(4, R(3) + 172);
    FS(5, F(1) - F(2));
    LFS(2, R(30) + 8);
    LFS(1, R(30) + 12);
    st16(base, (R(3) + 260), R(4));
    FS(5, F(0) * F(5));
    LFS(0, R(30) + 16);
    STFS(R(3) + 276, 3);
    FS(4, F(4) + F(5));
    STFS(R(3) + 244, 2);
    STFS(R(3) + 172, 4);
    STFS(R(3) + 248, 1);
    STFS(R(3) + 252, 0);
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x807F5208u, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1368);
        LFS(0, R(30) + 20);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        STFS(R(31) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(3) + 172);
            LFS(0, R(31) + AC_POS_X);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(3) = 0x80430000u;
                LFS(0, R(30) + 24);
                R(0) = (int16_t)ld16(base, (D_8042B750));
                R(3) = 0;
                gm_set_u8(R(31) + 840, (uint8_t)R(3));
                R(0) = (uint32_t)-(int32_t)R(0);
                STFS(R(31) + AC_SPEED_X, 0);
                st16(base, (R(31) + 1360), R(0));
                return;
            }
        }
        R(3) = 0x80430000u;
        LFS(0, R(30) + 28);
        R(0) = (int16_t)ld16(base, (D_8042B750));
        R(3) = 1;
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
        STFS(R(31) + AC_SPEED_X, 0);
        st16(base, (R(31) + 1360), R(0));
        return;
    }
    R(0) = gm_u32(R(31) + 1368);
    LFS(0, R(30) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    STFS(R(31) + AC_SPEED_Y, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 172);
        LFS(0, R(31) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = 0x80430000u;
            LFS(0, R(30) + 24);
            R(0) = (int16_t)ld16(base, (D_8042B750));
            R(3) = 0;
            gm_set_u8(R(31) + 840, (uint8_t)R(3));
            R(0) = (uint32_t)-(int32_t)R(0);
            STFS(R(31) + AC_SPEED_X, 0);
            st16(base, (R(31) + 1360), R(0));
            return;
        }
    }
    R(3) = 0x80430000u;
    LFS(0, R(30) + 28);
    R(0) = (int16_t)ld16(base, (D_8042B750));
    R(3) = 1;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    STFS(R(31) + AC_SPEED_X, 0);
    st16(base, (R(31) + 1360), R(0));
}

/* 0x807F5300: a tail call to HandleYSpeed (no StateID or vtable here refers to it) (by use) */
static void fl_thunk_f5300(GM_CTX) {
    hle_HandleYSpeed(ctx, base); return;
}

/* 0x807F5310: daFlydokanLeft_c::dtor (vtable 0x8095B968 + 0x48) */
static void fl_dtor(GM_CTX) {
    I2_FN(0x807F5310u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1344;
            BL(0x807F5344u, hle_fn_8016A340);
            R(3) = R(30) + 960;
            R(4) = D_8016A340;
            R(5) = 12;
            R(6) = 32;
            BL(0x807F535Cu, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = -1;
            BL(0x807F5368u, hle_fn_8016A340);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x807F5374u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807F5380u, hle___dt__13dStageActor_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F5390u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807F53B0: the profile's build (FLYDOKAN_RIGHT): new daFlydokanRight_c, its constructor inlined (the vtable 0x8095BA58) */
static void fr_build(GM_CTX) {
    I2_FN(0x807F53B0u);
    R(3) = 1376;
    BL(0x807F53C8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807F53D8u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80306D60;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807F53ECu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x807F53FCu, hle_fn_8016A2F0);
        R(3) = R(31) + 960;
        R(6) = 12;
        R(4) = D_8016A2F0;
        R(5) = D_8016A340;
        R(7) = 32;
        BL(0x807F541Cu, __construct_array_802DC9A0);
        R(3) = R(31) + 1344;
        BL(0x807F5424u, hle_fn_8016A2F0);
        R(3) = FR_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807F5450: not read further (by use): no calls; fields + 4, + 172, + 260, + 1360 */
static void fr_f5450(GM_CTX) {
    GM_FN(0x807F5450u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = FR_RO_6FB8;
    R(4) = 0x43300000u;
    R(5) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(sp + 8, R(4));
    R(0) = rotl32(R(5), 16) & 0xFFu;
    { uint32_t ea_ = (R(6) + 32); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    R(0) = R(5) & 0x1u;
    CR0(ctx, R(0));
    R(0) = -16384;
    LFS(1, R(6) + 0);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    st16(base, (R(3) + 260), R(0));
    FS(2, F(0) - F(2));
    LFS(0, R(3) + 172);
    FS(1, F(1) * F(2));
    FS(0, F(0) + F(1));
    STFS(R(3) + 172, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        LFS(0, R(6) + 4);
        R(0) = (int16_t)ld16(base, (D_8042B750));
        STFS(R(3) + 236, 0);
        st16(base, (R(3) + 1360), R(0));
    } else {
        R(4) = 0x80430000u;
        LFS(0, R(6) + 8);
        R(0) = (int16_t)ld16(base, (D_8042B750));
        STFS(R(3) + 236, 0);
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(3) + 1360), R(0));
    }
    LFS(4, R(6) + 12);
    R(0) = 0;
    LFS(3, R(6) + 16);
    LFS(2, R(6) + 20);
    LFS(1, R(6) + 8);
    LFS(0, R(6) + 24);
    STFS(R(3) + 276, 4);
    STFS(R(3) + 244, 3);
    STFS(R(3) + 248, 2);
    STFS(R(3) + 252, 1);
    STFS(R(3) + 232, 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x807F5510: a tail call to HandleYSpeed (no StateID or vtable here refers to it) (by use) */
static void fr_thunk_f5510(GM_CTX) {
    hle_HandleYSpeed(ctx, base); return;
}

/* 0x807F5520: daFlydokanRight_c::dtor (vtable 0x8095BA58 + 0x48) */
static void fr_dtor(GM_CTX) {
    I2_FN(0x807F5520u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1344;
            BL(0x807F5554u, hle_fn_8016A340);
            R(3) = R(30) + 960;
            R(4) = D_8016A340;
            R(5) = 12;
            R(6) = 32;
            BL(0x807F556Cu, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = -1;
            BL(0x807F5578u, hle_fn_8016A340);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x807F5584u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807F5590u, hle___dt__13dStageActor_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F55A0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807F55C0: the profile's build (FLYDOKAN_UP): new daFlydokanUp_c, its constructor inlined (the vtable 0x8095BB48) */
static void fu_build(GM_CTX) {
    I2_FN(0x807F55C0u);
    R(3) = 1376;
    BL(0x807F55D8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807F55E8u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80306D60;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807F55FCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x807F560Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 960;
        R(6) = 12;
        R(4) = D_8016A2F0;
        R(5) = D_8016A340;
        R(7) = 32;
        BL(0x807F562Cu, __construct_array_802DC9A0);
        R(3) = R(31) + 1344;
        BL(0x807F5634u, hle_fn_8016A2F0);
        R(3) = FU_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807F5660: not read further (by use): no calls; fields + 4, + 176, + 260, + 1360 */
static void fu_f5660(GM_CTX) {
    GM_FN(0x807F5660u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = FU_RO_6FE0;
    R(4) = 0x43300000u;
    R(5) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(sp + 8, R(4));
    R(0) = rotl32(R(5), 16) & 0xFFu;
    { uint32_t ea_ = (R(6) + 16); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    R(0) = R(5) & 0x1u;
    CR0(ctx, R(0));
    R(5) = 0;
    LFS(1, R(6) + 0);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    st16(base, (R(3) + 260), R(5));
    FS(2, F(0) - F(2));
    LFS(0, R(3) + 176);
    FS(1, F(1) * F(2));
    FS(0, F(0) - F(1));
    STFS(R(3) + 176, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        LFS(0, R(6) + 4);
        R(0) = (int16_t)ld16(base, (D_8042B750));
        STFS(R(3) + 232, 0);
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(3) + 1360), R(0));
        gm_set_u8(R(3) + 840, (uint8_t)R(5));
    } else {
        R(4) = 0x80430000u;
        LFS(0, R(6) + 8);
        R(4) = (int16_t)ld16(base, (R(4) - 18608));
        R(0) = 1;
        STFS(R(3) + 232, 0);
        st16(base, (R(3) + 1360), R(4));
        gm_set_u8(R(3) + 840, (uint8_t)R(0));
    }
    LFS(0, R(6) + 12);
    STFS(R(3) + 236, 0);
}

/* 0x807F5700: daFlydokanUp_c::dtor (vtable 0x8095BB48 + 0x48) */
static void fu_dtor(GM_CTX) {
    I2_FN(0x807F5700u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1344;
            BL(0x807F5734u, hle_fn_8016A340);
            R(3) = R(30) + 960;
            R(4) = D_8016A340;
            R(5) = 12;
            R(6) = 32;
            BL(0x807F574Cu, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = -1;
            BL(0x807F5758u, hle_fn_8016A340);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x807F5764u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807F5770u, hle___dt__13dStageActor_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F5780u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807F57A0: the profile's build (FOO_BALL): new daFooBall_c, its constructor inlined (the vtable 0x8095BC88) */
static void fob_build(GM_CTX) {
    I2_FN(0x807F57A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2000;
    BL(0x807F57BCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807F57CCu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = FOB_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x807F57E0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x807F57F0u, hle_fn_8016A2F0);
        gm_set_u32(R(29) + 1388, R(30));
        NV_R(27, R(29) + 1408);
        R(3) = R(27);
        gm_set_u32(R(29) + 1392, R(30));
        BL(0x807F5804u, hle___ct__Q23EGG6EffectFv);
        NV_R(28, R(29) + 1704);
        NV_R(31, LEVEL_EFFECT_VT);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x807F5834u, hle___ct__Q23EGG6EffectFv);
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

/* 0x807F5870: daFooBall_c::create (vtable 0x8095BC88 + 0x8) */
static void fob_create(GM_CTX) {
    I2_FN(0x807F5870u);
    gptr sp = gm_frame_sp;
    NV_R(31, FOB_RO_6FF8);
    NV_R(30, R(3));
    BL(0x807F5894u, hle_fn_2_88170);
    LFS(4, R(31) + 40);
    R(4) = R(30);
    LFS(3, R(31) + 44);
    R(3) = R(30) + 328;
    LFS(2, R(30) + AC_POS_X);
    R(5) = R(31) + 0;
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(30) + AC_POS_Z);
    STFS(R(30) + AC_ACCEL_Y, 4);
    STFS(R(30) + AC_SPEED_MAX_Y, 3);
    STFS(R(30) + 1396, 2);
    STFS(R(30) + 1400, 1);
    STFS(R(30) + 1404, 0);
    BL(0x807F58CCu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x807F58D4u, hle_ActivePhysics_AddToList);
    LFS(0, R(31) + 48);
    STFS(R(30) + AC_SPEED_X, 0);
    R(3) = R(30);
    R(4) = FOB_SID_READY;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F5900u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F5920: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BD0, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void fob_createModel_5920(GM_CTX) {
    I2_FN(0x807F5920u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, FOB_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807F595Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x807F5974u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) + 52;
    BL(0x807F5984u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807F59A4u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x807F59ACu, hle_sub_80064BD0);
    R(3) = R(30) + 1316;
    BL(0x807F59B4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807F59D0: daFooBall_c::execute (vtable 0x8095BC88 + 0x20) */
static void fob_execute(GM_CTX) {
    I2_FN(0x807F59D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, 1);
    NV_R(29, 1);
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807F5A08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = DEN_C_STATEID_DIEFALL;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F5A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F5A44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = FOB_SID_BREAK;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F5A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F5A8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = FOB_SID_DROP;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F5AA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 0);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    int skip_7 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x807F5AC8u, hle_GetObjectParent);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(3) + 912);
            if (CMPS(R(0), 0) == 0) {
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F5AECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = D_80358004;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x807F5B04u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    skip_7 = 1;
                }
            }
            if (!skip_7) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = FOB_SID_DROP;
                ctx->ctr = R(12);
                { ctx->lr = 0x807F5B30u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F5B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    NV_R(29, 1);
    NV_R(30, 1);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F5B60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = DEN_C_STATEID_DIEFALL;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F5B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F5B9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = FOB_SID_BREAK;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F5BB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F5BE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = FOB_SID_DROP;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F5BFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) == 0) {
        R(12) = gm_u32(R(31) + 1408);
        R(3) = R(31) + 1408;
        R(6) = R(31) + AC_POS_X;
        R(12) = gm_u32(R(12) + 160);
        R(4) = FOB_DATA_BC70;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x807F5C44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x807F5C4Cu, hle_fn_2_884F0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807F5C70: daFooBall_c::draw (vtable 0x8095BC88 + 0x2C) */
static void fob_draw(GM_CTX) {
    I2_FN(0x807F5C70u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F5C8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807F5CA0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void fob_calcModel_5ca0(GM_CTX) {
    I2_FN(0x807F5CA0u);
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
    BL(0x807F5CF4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807F5D08u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807F5D1Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807F5D30u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807F5D44u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x807F5D50u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807F5D5Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x807F5D68u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x807F5D80: daFooBall_c::deleteReady (vtable 0x8095BC88 + 0x38) */
static void fob_deleteReady(GM_CTX) {
    return;
}

/* 0x807F5D90: daFooBall_c::doDelete (vtable 0x8095BC88 + 0x14) */
static void fob_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807F5DA0: daFooBall_c::createIceActor (vtable 0x8095BC88 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void fob_createIceActor(GM_CTX) {
    I2_FN(0x807F5DA0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(6) = FOB_RO_6FF8;
    LFS(1, R(6) + 56);
    R(0) = 0;
    R(4) = sp + 32;
    LFS(0, R(6) + 52);
    LFS(4, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    STFS(sp + 20, 3);
    FS(2, F(2) - F(0));
    LFS(0, R(6) + 48);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 40, R(0));
    gm_set_u32(sp + 44, R(0));
    gm_set_u32(sp + 48, R(0));
    gm_set_u32(sp + 52, R(0));
    gm_set_u32(sp + 56, R(0));
    gm_set_u32(sp + 60, R(0));
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    STFS(sp + 24, 2);
    STFS(sp + 28, 4);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 2);
    STFS(sp + 44, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
    STFS(sp + 48, 1);
    STFS(sp + 52, 1);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x807F5E74u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = FN_FOB_F5EB0;
    R(6) = 1;
    BL(0x807F5E90u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x807F5EB0: not read further (by use): calls __dl__FPv */
static void fob_f5eb0(GM_CTX) {
    I2_FN(0x807F5EB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807F5ED8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807F5EF0: daFooBall_c::Normal_VsYoshiHitCheck (vtable 0x8095BC88 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void fob_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x807F5EF0u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x807F5F1Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x807F5F34u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    }
}

/* 0x807F5F50: not read further (by use): no calls; fields + 236, + 248, + 1376 */
static void fob_f5f50(GM_CTX) {
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(1, R(3) + AC_SPEED_MAX_Y);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(3) + 1376);
        FS(0, F(2) - F(0));
        STFS(R(3) + 236, 0);
        if (!wm_fle(GM_PASS, 0, 1)) return;
        STFS(R(3) + 236, 1);
        return;
    }
    if ((!CR_BIT(ctx, 0))) return;
    LFS(0, R(3) + 1376);
    FS(0, F(2) + F(0));
    STFS(R(3) + 236, 0);
    if (!wm_fge(GM_PASS, 0, 1)) return;
    STFS(R(3) + 236, 1);
}

/* 0x807F5FB0: not read further (by use): calls search__7fBase_cFUi; fields + 1392 */
static void fob_f5fb0(GM_CTX) {
    I2_FN(0x807F5FB0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1392);
    BL(0x807F5FCCu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(3) + 172);
            STFS(R(31) + AC_POS_X, 0);
        }
    }
}

/* 0x807F6000: daFooBall_c::initializeState_Ready (its StateID's, sinit) */
static void fob_initializeState_Ready(GM_CTX) {
    return;
}

/* 0x807F6010: daFooBall_c::finalizeState_Ready (its StateID's, sinit) */
static void fob_finalizeState_Ready(GM_CTX) {
    return;
}

/* 0x807F6020: daFooBall_c::executeState_Ready (its StateID's, sinit) */
static void fob_executeState_Ready(GM_CTX) {
    I2_FN(0x807F6020u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1392);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = FOB_SID_RISE;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F6058u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F606Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807F6080: daFooBall_c::initializeState_Rise (its StateID's, sinit) */
static void fob_initializeState_Rise(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(1, F_0_7028);
    R(0) = 0;
    LFS(0, F_2);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + AC_SPEED_MAX_X, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
    STFS(R(3) + 252, 1);
    STFS(R(3) + 1376, 1);
    gm_set_u32(R(3) + 1360, R(0));
}

/* 0x807F60C0: daFooBall_c::finalizeState_Rise (its StateID's, sinit) */
static void fob_finalizeState_Rise(GM_CTX) {
    return;
}

/* 0x807F60D0: daFooBall_c::executeState_Rise (its StateID's, sinit) */
static void fob_executeState_Rise(GM_CTX) {
    I2_FN(0x807F60D0u);
    NV_R(31, FOB_RO_6FF8);
    NV_R(30, R(3));
    LFS(1, R(31) + 100);
    LFS(2, R(3) + 1376);
    LFS(0, R(31) + 104);
    FS(1, F(2) + F(1));
    STFS(R(3) + 1376, 1);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(3) + 1376, 0);
    }
    R(3) = R(30);
    BL(0x807F611Cu, hle_fn_2_887A0);
    R(3) = R(30);
    BL(0x807F6124u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x807F612Cu, hle_fn_2_88800);
    LFS(0, R(31) + 108);
    LFS(1, R(30) + 1400);
    R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
    FS(0, F(0) + F(1));
    LFS(2, R(30) + AC_POS_Y);
    R(0) = R(4) + 1024;
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    R(0) = R(3) + 1024;
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = FOB_SID_RISE_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807F617Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(0, R(31) + 112);
    FS(0, F(0) + F(1));
    if (wm_fge(GM_PASS, 2, 0)) {
        LFS(0, R(31) + 116);
        STFS(R(30) + AC_SPEED_MAX_Y, 0);
        return;
    }
    LFS(0, R(31) + 120);
    FS(0, F(0) + F(1));
    if (wm_fge(GM_PASS, 2, 0)) {
        LFS(0, R(31) + 124);
        STFS(R(30) + AC_SPEED_MAX_Y, 0);
    }
}

/* 0x807F61E0: daFooBall_c::initializeState_Rise_Wait (its StateID's, sinit) */
static void fob_initializeState_Rise_Wait(GM_CTX) {
    R(4) = 0x80930000u;
    R(0) = 0;
    LFS(1, F_80);
    R(4) = 0x80930000u;
    LFS(0, R(3) + 1400);
    LFS(2, F_0_7028);
    FS(0, F(1) + F(0));
    st16(base, (R(3) + 1380), R(0));
    st16(base, (R(3) + 1382), R(0));
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + 1372, 0);
    gm_set_u32(R(3) + 1360, R(0));
}

/* 0x807F6220: daFooBall_c::finalizeState_Rise_Wait (its StateID's, sinit) */
static void fob_finalizeState_Rise_Wait(GM_CTX) {
    return;
}

/* 0x807F6230: daFooBall_c::executeState_Rise_Wait (its StateID's, sinit) */
static void fob_executeState_Rise_Wait(GM_CTX) {
    I2_FN(0x807F6230u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 14;
    NV_R(31, FOB_RO_6FF8);
    NV_R(29, R(3));
    NV_R(30, (int16_t)ld16(base, (R(3) + 1380)));
    LFS(31, R(3) + AC_POS_Y);
    R(0) = R(30) + 512;
    st16(base, (R(3) + 1380), R(0));
    st16(base, sp + 14, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 128);
    FS(1, F(0) * F(1));
    BL(0x807F6284u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) + 132);
    R(3) = R(29);
    LFS(0, R(29) + 1372);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(29) + AC_POS_Y, 0);
    FS(0, F(0) - F(31));
    STFS(R(29) + AC_SPEED_Y, 0);
    BL(0x807F62A8u, hle_fn_2_88800);
    R(3) = (int16_t)ld16(base, (R(29) + 1382));
    R(4) = sp + 12;
    R(0) = R(3) + 6144;
    st16(base, (R(29) + 1382), R(0));
    st16(base, sp + 12, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 128);
    FS(1, F(0) * F(1));
    BL(0x807F62CCu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 136);
    R(0) = gm_u32(R(29) + 1364);
    FS(1, F(0) * F(1));
    LFS(0, R(29) + AC_POS_X);
    R(4) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Z));
    FS(0, F(0) + F(1));
    R(4) = R(4) + 1024;
    R(0) = R(3) + 1024;
    STFS(R(29) + AC_POS_X, 0);
    st16(base, (R(29) + AC_ANGLE_Y), R(4));
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    if (!CR_BIT(ctx, 2)) {
        st16(base, sp + 10, R(30));
        R(3) = sp + 10;
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 128);
        FS(1, F(0) * F(1));
        BL(0x807F631Cu, hle_CosFIdx__Q24nw4r4mathFf);
        R(0) = (int16_t)ld16(base, (R(29) + 1380));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        FU(31) = FU(1);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 128);
        FS(1, F(0) * F(1));
        BL(0x807F633Cu, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(0, R(31) + 48);
        if (wm_fle(GM_PASS, 1, 0)) {
            cr_fcmp(ctx, 0, F(31), F(0));
            if (CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 212);
                R(4) = FOB_SID_FALL;
                ctx->ctr = R(12);
                { ctx->lr = 0x807F6370u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x807F63A0: daFooBall_c::initializeState_Fall (its StateID's, sinit) */
static void fob_initializeState_Fall(GM_CTX) {
    R(0) = 0;
    R(4) = FOB_RO_6FF8;
    gm_set_u32(R(3) + 1364, R(0));
    LFS(2, R(4) + 48);
    LFS(1, R(4) + 140);
    LFS(0, R(4) + 144);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + 252, 2);
    STFS(R(3) + 1376, 0);
}

/* 0x807F63D0: daFooBall_c::finalizeState_Fall (its StateID's, sinit) */
static void fob_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x807F63E0: daFooBall_c::executeState_Fall (its StateID's, sinit) */
static void fob_executeState_Fall(GM_CTX) {
    I2_FN(0x807F63E0u);
    NV_R(31, R(3));
    BL(0x807F63F8u, hle_fn_2_887A0);
    R(3) = R(31);
    BL(0x807F6400u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x807F6408u, hle_fn_2_88800);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1400);
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = R(4) + 1024;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(0) = R(3) + 1024;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = FOB_SID_FALL_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807F6450u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807F6470: daFooBall_c::initializeState_Fall_Wait (its StateID's, sinit) */
static void fob_initializeState_Fall_Wait(GM_CTX) {
    LFS(0, R(3) + 1400);
    R(0) = 0;
    st16(base, (R(3) + 1380), R(0));
    st16(base, (R(3) + 1382), R(0));
    STFS(R(3) + 1372, 0);
    gm_set_u32(R(3) + 1364, R(0));
}

/* 0x807F6490: daFooBall_c::finalizeState_Fall_Wait (its StateID's, sinit) */
static void fob_finalizeState_Fall_Wait(GM_CTX) {
    return;
}

/* 0x807F64A0: daFooBall_c::executeState_Fall_Wait (its StateID's, sinit) */
static void fob_executeState_Fall_Wait(GM_CTX) {
    I2_FN(0x807F64A0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 14;
    NV_R(31, FOB_RO_6FF8);
    NV_R(29, R(3));
    NV_R(30, (int16_t)ld16(base, (R(3) + 1380)));
    LFS(31, R(3) + AC_POS_Y);
    R(0) = R(30) - 512;
    st16(base, (R(3) + 1380), R(0));
    st16(base, sp + 14, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 128);
    FS(1, F(0) * F(1));
    BL(0x807F64F4u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) + 132);
    R(3) = R(29);
    LFS(0, R(29) + 1372);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(29) + AC_POS_Y, 0);
    FS(0, F(0) - F(31));
    STFS(R(29) + AC_SPEED_Y, 0);
    BL(0x807F6518u, hle_fn_2_88800);
    R(3) = (int16_t)ld16(base, (R(29) + 1382));
    R(4) = sp + 12;
    R(0) = R(3) + 6144;
    st16(base, (R(29) + 1382), R(0));
    st16(base, sp + 12, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 128);
    FS(1, F(0) * F(1));
    BL(0x807F653Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 136);
    R(0) = gm_u32(R(29) + 1360);
    FS(1, F(0) * F(1));
    LFS(0, R(29) + AC_POS_X);
    R(4) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Z));
    FS(0, F(0) + F(1));
    R(4) = R(4) + 1024;
    R(0) = R(3) + 1024;
    STFS(R(29) + AC_POS_X, 0);
    st16(base, (R(29) + AC_ANGLE_Y), R(4));
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    if (!CR_BIT(ctx, 2)) {
        st16(base, sp + 10, R(30));
        R(3) = sp + 10;
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 128);
        FS(1, F(0) * F(1));
        BL(0x807F658Cu, hle_CosFIdx__Q24nw4r4mathFf);
        R(0) = (int16_t)ld16(base, (R(29) + 1380));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        FU(31) = FU(1);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 128);
        FS(1, F(0) * F(1));
        BL(0x807F65ACu, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(0, R(31) + 48);
        if (wm_fle(GM_PASS, 1, 0)) {
            cr_fcmp(ctx, 0, F(31), F(0));
            if (CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 212);
                R(4) = FOB_SID_RISE;
                ctx->ctr = R(12);
                { ctx->lr = 0x807F65E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x807F6610: daFooBall_c::initializeState_Drop (its StateID's, sinit) */
static void fob_initializeState_Drop(GM_CTX) {
    I2_FN(0x807F6610u);
    NV_R(31, FOB_RO_6FF8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F6640u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(3, R(31) + 48);
    LFS(2, R(31) + 148);
    LFS(1, R(31) + 152);
    LFS(0, R(31) + 156);
    STFS(R(30) + AC_SPEED_MAX_X, 3);
    STFS(R(30) + AC_SPEED_MAX_Y, 2);
    STFS(R(30) + 252, 3);
    STFS(R(30) + 1376, 1);
    STFS(R(30) + AC_POS_Z, 0);
}

/* 0x807F6680: daFooBall_c::finalizeState_Drop (its StateID's, sinit) */
static void fob_finalizeState_Drop(GM_CTX) {
    return;
}

/* 0x807F6690: daFooBall_c::executeState_Drop (its StateID's, sinit) */
static void fob_executeState_Drop(GM_CTX) {
    I2_FN(0x807F6690u);
    NV_R(31, FOB_RO_6FF8);
    NV_R(30, R(3));
    BL(0x807F66B4u, hle_fn_2_887A0);
    R(3) = R(30);
    BL(0x807F66BCu, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + 1388);
    if (CMPS(R(0), 0) != 0) {
        R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        R(0) = R(4) + 640;
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
        R(0) = R(3) + 640;
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
    } else {
        R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        R(0) = R(4) + 1024;
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
        R(0) = R(3) + 1024;
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
    }
    LFS(1, R(31) + 160);
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x807F670Cu, hle_DoStuffAndMarkDead);
    R(3) = 0x80430000u;
    LFS(0, R(31) + 164);
    R(3) = gm_u32(R(3) - 25088);
    LFS(2, R(30) + AC_POS_Y);
    LFS(1, R(3) + 68);
    LFS(3, R(3) + 60);
    FS(1, F(3) - F(1));
    FS(0, F(1) - F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(30);
        BL(0x807F673Cu, hle_Delete__7fBase_cFv);
        return;
    }
    R(0) = gm_u32(R(30) + 1388);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(30) + AC_POS_X);
        R(4) = 0;
        R(3) = gm_u8(R(30) + 911);
        BL(0x807F675Cu, checkWater__5dBc_cFffUcPf_80075270);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(30) + AC_SPEED_MAX_Y);
            R(0) = 1;
            LFS(0, R(31) + 124);
            gm_set_u32(R(30) + 1388, R(0));
            FS(0, F(1) * F(0));
            STFS(R(30) + AC_SPEED_MAX_Y, 0);
        }
    }
}

/* 0x807F67A0: daFooBall_c::initializeState_Break (its StateID's, sinit) */
static void fob_initializeState_Break(GM_CTX) {
    I2_FN(0x807F67A0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80430000u;
    R(5) = 2;
    R(4) = sp + 8;
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    R(3) = gm_u32(EFFACTORMNG_P);
    R(6) = 3;
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    BL(0x807F67E4u, spawnTile__17dEffectBreakMgr_cFP7Point3dUic_800925F0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x807F67F0u, hle_Delete__13dStageActor_cFUc);
}

/* 0x807F6810: daFooBall_c::finalizeState_Break (its StateID's, sinit) */
static void fob_finalizeState_Break(GM_CTX) {
    return;
}

/* 0x807F6820: daFooBall_c::executeState_Break (its StateID's, sinit) */
static void fob_executeState_Break(GM_CTX) {
    return;
}

/* 0x807F6830: daFooBall_c::FumiScoreSet (vtable 0x8095BC88 + 0x250; the slot's name from NSMBW-Decomp's dEn_c) */
static void fob_FumiScoreSet(GM_CTX) {
    return;
}

/* 0x807F6840: daFooBall_c::hitCallback_Ice (vtable 0x8095BC88 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void fob_hitCallback_Ice(GM_CTX) {
    I2_FN(0x807F6840u);
    BL(0x807F6850u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x807F6870: daFooBall_c::hitCallback_Fire (vtable 0x8095BC88 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void fob_hitCallback_Fire(GM_CTX) {
    I2_FN(0x807F6870u);
    BL(0x807F6880u, fn_80097E50);
    R(3) = 1;
}

/* 0x807F68A0: daFooBall_c::hitCallback_PenguinSlide (vtable 0x8095BC88 + 0x124; the slot's name from NSMBW-Decomp's dEn_c) */
static void fob_hitCallback_PenguinSlide(GM_CTX) {
    R(3) = 0;
}

/* 0x807F68B0: daFooBall_c::hitCallback_YoshiHipAttk (vtable 0x8095BC88 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void fob_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x807F68B0u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x807F68C4u, fn_80096D00);
    R(3) = 0;
}

/* 0x807F68E0: daFooBall_c::hitCallback_HipAttk (vtable 0x8095BC88 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void fob_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x807F68F0: daFooBall_c::hitCallback_Spin (vtable 0x8095BC88 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void fob_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x807F6900: daFooBall_c::dtor (vtable 0x8095BC88 + 0x48) */
static void fob_dtor(GM_CTX) {
    I2_FN(0x807F6900u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x6A8u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x807F6944u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x807F6958u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x580u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x807F6974u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x807F6988u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x807F6994u, hle_fn_8016A340);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x807F69A0u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x807F69ACu, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807F69BCu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807F69E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void fob_sinit(GM_CTX) {
    I2_FN(0x807F69E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, FOB_PROFILE);
    R(3) = R(29) + 736;
    NV_R(27, gm_u32(R(29) + 736));
    R(6) = R(29) + 748;
    R(5) = R(29) + 760;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, FOB_BSS_8888);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 988;
    R(10) = gm_u32(R(29) + 748);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 760);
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
    BL(0x807F6A64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, FOB_DATA_C0D0);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x807F0000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) + 28496;
    R(10) = gm_u32(sp + 236);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x807F6ACCu, __register_global_object_8076D820);
    R(3) = R(29) + 772;
    R(6) = R(29) + 784;
    R(5) = R(29) + 796;
    NV_R(27, gm_u32(R(29) + 772));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1016;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 784);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 796);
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
    BL(0x807F6B2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 28496;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x807F6B88u, __register_global_object_8076D820);
    R(3) = R(29) + 808;
    R(6) = R(29) + 820;
    R(5) = R(29) + 832;
    NV_R(27, gm_u32(R(29) + 808));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1044;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 820);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 832);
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
    BL(0x807F6BE8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 28496;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x807F6C44u, __register_global_object_8076D820);
    R(3) = R(29) + 844;
    R(6) = R(29) + 856;
    R(5) = R(29) + 868;
    NV_R(27, gm_u32(R(29) + 844));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1076;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 856);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 868);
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
    BL(0x807F6CA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 28496;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x807F6D00u, __register_global_object_8076D820);
    R(3) = R(29) + 880;
    R(6) = R(29) + 892;
    R(5) = R(29) + 904;
    NV_R(27, gm_u32(R(29) + 880));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1104;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 892);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 904);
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
    BL(0x807F6D60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 28496;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x807F6DBCu, __register_global_object_8076D820);
    R(3) = R(29) + 916;
    R(6) = R(29) + 928;
    R(5) = R(29) + 940;
    NV_R(27, gm_u32(R(29) + 916));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1136;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 928);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 940);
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
    BL(0x807F6E1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 28496;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x807F6E78u, __register_global_object_8076D820);
    R(3) = R(29) + 952;
    R(6) = R(29) + 964;
    R(5) = R(29) + 976;
    NV_R(27, gm_u32(R(29) + 952));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1164;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 964);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 976);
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
    BL(0x807F6ED8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 28496;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 384;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 400, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807F6F34u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x807F70D0: the profile's build (FREEFALL): new daFreefall_c, its constructor inlined (the vtable 0x8095C140) */
static void fre_build(GM_CTX) {
    I2_FN(0x807F70D0u);
    R(3) = 1136;
    BL(0x807F70E8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807F70F8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = FRE_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807F710Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x807F711Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1024;
        BL(0x807F7124u, hle___ct__18StandOnTopColliderFv);
    }
    R(3) = R(31);
}

/* 0x807F7140: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void fre_createModel_7140(GM_CTX) {
    I2_FN(0x807F7140u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807F7174u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80960000u);
    R(5) = FRE_DATA_C118;
    R(4) = R(31) - 16080;
    R(3) = R(3) + 4;
    BL(0x807F7194u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) - 16080;
    BL(0x807F71A4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807F71C4u, hle_fn_8016A3A0);
    R(3) = R(30) + 1008;
    BL(0x807F71CCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x807F71D4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807F71F0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void fre_f71f0(GM_CTX) {
    I2_FN(0x807F71F0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 489;
        BL(0x807F722Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 28) & 0xFu;
        if (CMPU(R(31), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x807F7250: not read further (by use): no calls; fields + 172, + 176, + 180 */
static void fre_f7250(GM_CTX) {
    GM_FN(0x807F7250u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 1020, R(0));
    LFS(3, R(3) + AC_POS_Z);
    LFS(0, R(4) + 1012);
    LFS(2, R(3) + AC_POS_Y);
    FS(3, F(3) - F(0));
    LFS(1, R(4) + 1008);
    LFS(0, R(4) + 1004);
    FS(2, F(2) - F(1));
    LFS(1, R(3) + AC_POS_X);
    STFS(sp + 16, 3);
    FS(0, F(1) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(R(3) + 1120, 0);
    STFS(R(3) + 1124, 2);
    STFS(R(3) + 1128, 3);
}

/* 0x807F72A0: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_801995A0; fields + 0, + 200, + 1120, + 1124, + 1128 */
static void fre_f72a0(GM_CTX) {
    I2_FN(0x807F72A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80930000u;
    LFS(0, F_M4);
    R(5) = R(3);
    LFS(2, R(3) + 200);
    LFS(3, R(4) + 180);
    cr_fcmp(ctx, 0, F(2), F(0));
    LFS(1, R(3) + 1128);
    LFS(2, R(4) + 176);
    FS(3, F(3) + F(1));
    LFS(0, R(3) + 1124);
    LFS(1, R(4) + 172);
    FS(2, F(2) + F(0));
    LFS(0, R(3) + 1120);
    STFS(sp + 24, 3);
    FS(0, F(1) + F(0));
    STFS(sp + 20, 2);
    STFS(sp + 16, 0);
    STFS(R(3) + AC_POS_X, 0);
    STFS(R(3) + AC_POS_Y, 2);
    STFS(R(3) + AC_POS_Z, 3);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    NV_R(31, ctx->cr);
    R(4) = 0x80430000u;
    NV_R(30, gm_u32(R(3) + 0));
    NV_R(31, rotl32(R(31), 3) & 0x1u);
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(5) + 172;
    BL(0x807F732Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = sp + 8;
    R(7) = (int16_t)R(31);
    R(4) = 752;
    R(8) = 0;
    BL(0x807F7348u, fn_801995A0);
}

/* 0x807F7370: not read further (by use): calls search__7fBase_cFUi, fre_f72a0; fields + 1020 */
static void fre_f7370(GM_CTX) {
    I2_FN(0x807F7370u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1020);
    BL(0x807F7390u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x807F73A8u, hle_fn_2_89AF0);
    }
    R(3) = R(31);
}

/* 0x807F73D0: not read further (by use): calls fre_f71f0, fre_f7250, fre_f72a0; fields + 916 */
static void fre_f73d0(GM_CTX) {
    I2_FN(0x807F73D0u);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x807F73F0u, hle_fn_2_89A40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x807F7408u, hle_fn_2_89AA0);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x807F7414u, hle_fn_2_89AF0);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FRE_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807F7430u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x807F7450: daFreefall_c::create (vtable 0x8095C140 + 0x8) */
static void fre_create(GM_CTX) {
    I2_FN(0x807F7450u);
    gptr sp = gm_frame_sp;
    NV_R(31, FRE_RO_70A0);
    NV_R(30, R(3));
    LFS(3, R(31) + 8);
    LFS(2, R(31) + 12);
    LFS(4, R(31) + 4);
    LFS(1, R(31) + 16);
    LFS(0, R(31) + 20);
    STFS(R(3) + AC_POS_Z, 4);
    STFS(R(3) + AC_SCALE_X, 3);
    STFS(R(3) + AC_SCALE_Y, 3);
    STFS(R(3) + AC_SCALE_Z, 3);
    STFS(R(3) + 800, 2);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 0);
    BL(0x807F74A8u, hle_fn_2_89990);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = 0;
    gm_set_u32(R(30) + 1020, R(3));
    R(3) = R(30);
    R(4) = rotl32(R(0), 28) & 0xFu;
    gm_set_u8(R(30) + 1132, (uint8_t)R(4));
    BL(0x807F74C4u, hle_fn_2_89C20);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FRE_SID_SEARCH;
        ctx->ctr = R(12);
        { ctx->lr = 0x807F74E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + 12);
    R(3) = 0x80430000u;
    R(0) = gm_u8(D_80429D28);
    R(4) = R(30);
    FU(2) = FU(1);
    gm_set_u8(R(30) + 1098, (uint8_t)R(0));
    LFS(3, R(31) + 24);
    R(3) = R(30) + 1024;
    LFS(4, R(31) + 28);
    R(5) = 0;
    LFS(5, R(31) + 32);
    R(6) = 1;
    R(7) = 0;
    BL(0x807F7520u, hle_init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d);
    R(0) = 4;
    gm_set_u32(R(30) + 1084, R(0));
    R(3) = R(30) + 1024;
    BL(0x807F7530u, hle_addToList__13BasicColliderFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F7550: daFreefall_c::execute (vtable 0x8095C140 + 0x20) */
static void fre_execute(GM_CTX) {
    I2_FN(0x807F7550u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1020);
    if (CMPS(R(0), 0) != 0) {
        BL(0x807F7574u, hle_fn_2_89BC0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            R(4) = 1;
            BL(0x807F7588u, hle_Delete__13dStageActor_cFUc);
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F75A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1024);
    R(3) = R(31) + 1024;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F75B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807F75D0: daFreefall_c::draw (vtable 0x8095C140 + 0x2C) */
static void fre_draw(GM_CTX) {
    I2_FN(0x807F75D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x807F75F8u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807F7604u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807F7610u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F7624u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F7640: daFreefall_c::doDelete (vtable 0x8095C140 + 0x14) */
static void fre_doDelete(GM_CTX) {
    I2_FN(0x807F7640u);
    R(3) = R(3) + 1024;
    BL(0x807F7654u, hle_fn_800DAED0);
    R(3) = 1;
}

/* 0x807F7670: daFreefall_c::initializeState_Search (its StateID's, sinit) */
static void fre_initializeState_Search(GM_CTX) {
    return;
}

/* 0x807F7680: daFreefall_c::finalizeState_Search (its StateID's, sinit) */
static void fre_finalizeState_Search(GM_CTX) {
    return;
}

/* 0x807F7690: daFreefall_c::executeState_Search (its StateID's, sinit) */
static void fre_executeState_Search(GM_CTX) {
    R(4) = gm_u8(R(3) + 1132);
    hle_fn_2_89C20(ctx, base); return;
}

/* 0x807F76A0: daFreefall_c::initializeState_Move (its StateID's, sinit) */
static void fre_initializeState_Move(GM_CTX) {
    return;
}

/* 0x807F76B0: daFreefall_c::finalizeState_Move (its StateID's, sinit) */
static void fre_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807F76C0: daFreefall_c::executeState_Move (its StateID's, sinit) */
static void fre_executeState_Move(GM_CTX) {
    return;
}

/* 0x807F76D0: daFreefall_c::dtor (vtable 0x8095C140 + 0x48) */
static void fre_dtor(GM_CTX) {
    I2_FN(0x807F76D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x400u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807F7704u, hle___dt__13BasicColliderFv);
        }
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x807F7710u, hle_fn_8016A340);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x807F771Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807F7728u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807F7738u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807F7760: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void fre_sinit(GM_CTX) {
    I2_FN(0x807F7760u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, FRE_PROFILE);
    R(3) = R(29) + 280;
    NV_R(27, gm_u32(R(29) + 280));
    R(6) = R(29) + 292;
    R(5) = R(29) + 304;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, FRE_BSS_8A48);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 352;
    R(10) = gm_u32(R(29) + 292);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 304);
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
    BL(0x807F77E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, FRE_DATA_C2A4);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x807F0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 31008;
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
    BL(0x807F784Cu, __register_global_object_8076D820);
    R(3) = R(29) + 316;
    R(6) = R(29) + 328;
    R(5) = R(29) + 340;
    NV_R(27, gm_u32(R(29) + 316));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 384;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 328);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 340);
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
    BL(0x807F78ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 31008;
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
    BL(0x807F7908u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x807F7AA0: the profile's build (AC_FREEZER): new daFreezer_c, its constructor inlined (the vtable 0x8095C308) */
static void f2_build(GM_CTX) {
    I2_FN(0x807F7AA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 3496;
    BL(0x807F7ABCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807F7ACCu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = F2_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807F7AE0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, 0);
        gm_set_u32(R(31) + 1004, R(28));
        R(3) = R(31) + 1008;
        BL(0x807F7AF0u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(31) + 1072, R(28));
        R(3) = D_803295D8;
        gm_set_u32(R(31) + 1076, R(3));
        R(3) = R(31) + 1088;
        gm_set_u32(R(31) + 1080, R(28));
        gm_set_u32(R(31) + 1084, R(28));
        BL(0x807F7B10u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(31) + 1076, R(3));
        R(3) = R(31) + 1120;
        gm_set_u32(R(31) + 1116, R(28));
        BL(0x807F7B28u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(31) + 1372, R(28));
        R(3) = F2_DATA_C468;
        NV_R(29, 0x80930000u);
        gm_set_u32(R(31) + 1380, R(3));
        LFS(0, F_1);
        NV_R(27, R(31) + 1396);
        STFS(R(31) + 1384, 0);
        R(4) = F2_MEMBER_VT_C458;
        R(3) = R(27);
        STFS(R(31) + 1388, 0);
        STFS(R(31) + 1392, 0);
        gm_set_u32(R(31) + 1380, R(4));
        BL(0x807F7B64u, hle___ct__Q23EGG6EffectFv);
        NV_R(30, F2_DATA_FDD0);
        gm_set_u32(R(27) + 0, R(30));
        LFS(0, R(29) + 28884);
        NV_R(27, R(31) + 1688);
        STFS(R(31) + 1676, 0);
        R(4) = F2_MEMBER_VT_C448;
        R(3) = R(27);
        STFS(R(31) + 1680, 0);
        STFS(R(31) + 1684, 0);
        gm_set_u32(R(31) + 1672, R(4));
        BL(0x807F7B98u, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(27) + 0, R(3));
        NV_R(26, R(31) + 2000);
        LFS(0, R(29) + 28884);
        gm_set_u32(R(27) + 276, R(28));
        R(4) = F2_MEMBER_VT_C438;
        R(3) = R(26);
        gm_set_u32(R(27) + 280, R(28));
        gm_set_u8(R(27) + 284, (uint8_t)R(28));
        gm_set_u8(R(27) + 285, (uint8_t)R(28));
        gm_set_u32(R(27) + 288, R(28));
        gm_set_u32(R(27) + 292, R(28));
        STFS(R(31) + 1988, 0);
        STFS(R(31) + 1992, 0);
        STFS(R(31) + 1996, 0);
        gm_set_u32(R(31) + 1984, R(4));
        BL(0x807F7BE4u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) + 28884);
        NV_R(26, R(31) + 2292);
        STFS(R(31) + 2280, 0);
        R(4) = F2_MEMBER_VT_C428;
        R(3) = R(26);
        STFS(R(31) + 2284, 0);
        STFS(R(31) + 2288, 0);
        gm_set_u32(R(31) + 2276, R(4));
        BL(0x807F7C10u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) + 28884);
        NV_R(26, R(31) + 2584);
        STFS(R(31) + 2572, 0);
        R(4) = F2_MEMBER_VT_C418;
        R(3) = R(26);
        STFS(R(31) + 2576, 0);
        STFS(R(31) + 2580, 0);
        gm_set_u32(R(31) + 2568, R(4));
        BL(0x807F7C3Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) + 28884);
        NV_R(26, R(31) + 2876);
        STFS(R(31) + 2864, 0);
        R(4) = F2_MEMBER_VT_C408;
        R(3) = R(26);
        STFS(R(31) + 2868, 0);
        STFS(R(31) + 2872, 0);
        gm_set_u32(R(31) + 2860, R(4));
        BL(0x807F7C68u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) + 28884);
        NV_R(26, R(31) + 3168);
        STFS(R(31) + 3156, 0);
        R(4) = F2_MEMBER_VT_C3F8;
        R(3) = R(26);
        STFS(R(31) + 3160, 0);
        STFS(R(31) + 3164, 0);
        gm_set_u32(R(31) + 3152, R(4));
        BL(0x807F7C94u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) + 28884);
        R(9) = F2_MEMBER_VT_C3E8;
        STFS(R(31) + 3448, 0);
        R(8) = R(31) + 1380;
        R(7) = R(31) + 1672;
        R(6) = R(31) + 1984;
        STFS(R(31) + 3452, 0);
        R(5) = R(31) + 2276;
        R(4) = R(31) + 2568;
        R(3) = R(31) + 2860;
        STFS(R(31) + 3456, 0);
        R(0) = R(31) + 3152;
        R(10) = R(31) + 3444;
        gm_set_u32(R(31) + 3444, R(9));
        gm_set_u32(R(31) + 3492, R(31));
        gm_set_u32(R(31) + 3460, R(8));
        gm_set_u32(R(31) + 3464, R(7));
        gm_set_u32(R(31) + 3468, R(6));
        gm_set_u32(R(31) + 3472, R(5));
        gm_set_u32(R(31) + 3476, R(4));
        gm_set_u32(R(31) + 3480, R(3));
        gm_set_u32(R(31) + 3484, R(0));
        gm_set_u32(R(31) + 3488, R(10));
    }
    R(11) = sp + 32;
    R(3) = R(31);
}

/* 0x807F7D20: daFreezer_c::create (vtable 0x8095C308 + 0x8) */
static void f2_create(GM_CTX) {
    I2_FN(0x807F7D20u);
    gptr sp = gm_frame_sp;
    NV_R(31, F2_RO_70C8);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1368, R(0));
    BL(0x807F7D50u, hle_fn_2_8A740);
    LFS(2, R(31) + 16);
    R(3) = R(30) + 1372;
    LFS(3, R(31) + 12);
    R(4) = 0;
    LFS(0, R(31) + 24);
    R(5) = 0;
    LFS(1, R(31) + 20);
    STFS(R(30) + AC_SCALE_X, 3);
    STFS(R(30) + AC_SCALE_Y, 3);
    STFS(R(30) + AC_SCALE_Z, 3);
    STFS(R(30) + 208, 2);
    STFS(R(30) + 212, 1);
    STFS(R(30) + 216, 2);
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    BL(0x807F7D98u, hle_fn_800B80E0);
    R(5) = FN_F2_F80F0;
    LFS(1, R(31) + 28);
    LFS(2, R(31) + 32);
    R(4) = R(30);
    LFS(3, R(31) + 20);
    R(6) = R(5);
    LFS(4, R(31) + 16);
    R(3) = R(30) + 1120;
    R(7) = FN_F2_THUNK_F8150;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    BL(0x807F7DD4u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = gm_u32(R(30) + 1328);
    R(3) = R(30) + 1120;
    R(0) = R(0) | 0x24u;
    gm_set_u32(R(30) + 1328, R(0));
    BL(0x807F7DE8u, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = F2_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807F7E04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F7E20: daFreezer_c::execute (vtable 0x8095C308 + 0x20) */
static void f2_execute(GM_CTX) {
    I2_FN(0x807F7E20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807F7E48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1120;
    BL(0x807F7E50u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31) + 1372;
    BL(0x807F7E58u, hle_fn_800B8110);
    R(3) = R(31);
    BL(0x807F7E60u, hle_fn_2_8A860);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F7E80: daFreezer_c::draw (vtable 0x8095C308 + 0x2C) */
static void f2_draw(GM_CTX) {
    I2_FN(0x807F7E80u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F7E9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807F7EB0: daFreezer_c::deleteReady (vtable 0x8095C308 + 0x38) */
static void f2_deleteReady(GM_CTX) {
    R(3) = R(3) + 1372;
    hle_fn_800B81B0(ctx, base); return;
}

/* 0x807F7EC0: daFreezer_c::doDelete (vtable 0x8095C308 + 0x14) */
static void f2_doDelete(GM_CTX) {
    I2_FN(0x807F7EC0u);
    R(3) = R(3) + 1120;
    BL(0x807F7ED4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x807F7EF0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1072 (by use) */
static void f2_createModel_7ef0(GM_CTX) {
    I2_FN(0x807F7EF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807F7F28u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80960000u);
    R(5) = F2_DATA_C2E4;
    R(4) = R(30) - 15624;
    R(3) = R(3) + 4;
    BL(0x807F7F48u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) - 15624;
    BL(0x807F7F58u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x807F7F7Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x807F7F84u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) - 15624;
    BL(0x807F7F90u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1072, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x807F7FB8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1072);
    R(3) = R(29) + 1076;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1008;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x807F7FD8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80930000u;
    R(3) = R(29) + 1008;
    LFS(1, F_1);
    R(4) = R(29) + 1076;
    BL(0x807F7FECu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 976;
    BL(0x807F7FF4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807F8010: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void f2_calcModel_8010(GM_CTX) {
    I2_FN(0x807F8010u);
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
    BL(0x807F8064u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807F8078u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807F808Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807F80A0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807F80B4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807F80C0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807F80CCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x807F80D8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x807F80F0: not read further (by use): no calls */
static void f2_f80f0(GM_CTX) {
    I2_FN(0x807F80F0u);
    NV_R(31, R(3));
    R(4) = ld16(base, (R(4) + 8));
    R(0) = R(4) - 105;
    if (CMPU(R(0), 0x2u) > 0) {
        if (CMPS(R(4), 19) != 0) {
            return;
        }
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = F2_SID_MELT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F8134u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(31) + 1364, R(0));
}

/* 0x807F8150: a tail call to fn_2_8A940_807F80F0 (no StateID or vtable here refers to it) (by use) */
static void f2_thunk_f8150(GM_CTX) {
    hle_fn_2_8A940(ctx, base); return;
}

/* 0x807F8160: not read further (by use): calls setOfs__9dBg_ctr_cFffffP7mVec3_c; fields + 212, + 220, + 224 */
static void f2_f8160(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(2, R(3) + AC_SCALE_X);
    LFS(3, F_8);
    R(4) = 0;
    LFS(1, R(3) + AC_SCALE_Y);
    FU(4) = FU(3);
    LFS(0, R(3) + 212);
    FS(3, F(3) * F(2));
    R(3) = R(3) + 1120;
    FS(4, F(4) * F(1));
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    FS(2, F(0) + F(4));
    FS(4, F(0) - F(4));
    hle_setOfs__9dBg_ctr_cFffffP7mVec3_c(ctx, base); return;
}

/* 0x807F81A0: not read further (by use): no calls; fields + 1372 */
static void f2_f81a0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1372);
    R(4) = 4;
    R(0) = R(0) & 0xFFFFFFFDu;
    { uint32_t ea_ = R(3) + 1372; st32(base, ea_, R(0)); R(3) = ea_; }
    hle_fn_800B8250(ctx, base); return;
}

/* 0x807F81C0: daFreezer_c::initializeState_Wait (its StateID's, sinit) */
static void f2_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x807F81D0: daFreezer_c::finalizeState_Wait (its StateID's, sinit) */
static void f2_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807F81E0: daFreezer_c::executeState_Wait (its StateID's, sinit) */
static void f2_executeState_Wait(GM_CTX) {
    { uint32_t ea_ = R(3) + 1076; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F81F0: daFreezer_c::initializeState_Melt (its StateID's, sinit) */
static void f2_initializeState_Melt(GM_CTX) {
    I2_FN(0x807F81F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x807F821Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 624;
    R(6) = 0;
    BL(0x807F8230u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(6) = 60;
    R(0) = 0x43300000u;
    R(3) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(3));
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    gm_set_u32(sp + 32, R(0));
    R(3) = R(30);
    { uint32_t ea_ = (R(5) + 28912); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    LFS(3, R(4) + 28884);
    FS(4, F(0) - F(1));
    LFS(2, R(30) + AC_SCALE_Z);
    LFS(1, R(30) + AC_SCALE_Y);
    LFS(0, R(30) + AC_SCALE_X);
    FS(3, F(3) / F(4));
    gm_set_u32(R(30) + 1360, R(6));
    FS(2, F(2) * F(3));
    FS(1, F(1) * F(3));
    FS(0, F(0) * F(3));
    STFS(sp + 24, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 1);
    STFS(R(30) + 1348, 0);
    STFS(R(30) + 1352, 1);
    STFS(R(30) + 1356, 2);
    BL(0x807F829Cu, hle_fn_2_8A9F0);
}

/* 0x807F82C0: daFreezer_c::finalizeState_Melt (its StateID's, sinit) */
static void f2_finalizeState_Melt(GM_CTX) {
    return;
}

/* 0x807F82D0: daFreezer_c::executeState_Melt (its StateID's, sinit) */
static void f2_executeState_Melt(GM_CTX) {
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
        R(0) = gm_u32(R(3) + 1368);
        FS(2, F(3) - F(2));
        LFS(1, R(3) + 228);
        LFS(0, R(3) + 1356);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        STFS(R(3) + 220, 4);
        FS(0, F(1) - F(0));
        STFS(R(3) + 224, 2);
        STFS(R(3) + 228, 0);
        if ((!CR_BIT(ctx, 2))) return;
        hle_fn_2_8A9B0(ctx, base); return;
    }
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x807F8324: (empty; no StateID or vtable here refers to it) (by use) */
static void f2_noop_f8324(GM_CTX) {
    return;
}

/* 0x807F8330: daFreezer_c::dtor (vtable 0x8095C308 + 0x48) */
static void f2_dtor(GM_CTX) {
    I2_FN(0x807F8330u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x55Cu; ctx->xer_ca = R(31) < a_; }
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
                    BL(0x807F8380u, hle___dt__Q23EGG6EffectFv);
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
                    BL(0x807F839Cu, hle___dt__Q23EGG6EffectFv);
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
                    BL(0x807F83B8u, hle___dt__Q23EGG6EffectFv);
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
                    BL(0x807F83D4u, hle___dt__Q23EGG6EffectFv);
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
                    BL(0x807F83F0u, hle___dt__Q23EGG6EffectFv);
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
                BL(0x807F8414u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x807F8428u, hle___dt__Q23EGG6EffectFv);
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
                    BL(0x807F8444u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
    }
    R(3) = R(28) + 1120;
    R(4) = -1;
    BL(0x807F8450u, hle___dt__9dBg_ctr_cFv);
    R(3) = R(28) + 1076;
    R(4) = -1;
    BL(0x807F845Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(28) + 1008;
    R(4) = -1;
    BL(0x807F8468u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(28) + 976;
    R(4) = -1;
    BL(0x807F8474u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x807F8480u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x807F8490u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x807F84C0: a member (vtable 0x8095C3E8)'s destructor (this, flags; vtable 0x8095C3E8) (by use) */
static void f2_mvtC3E8_dtor(GM_CTX) {
    R(6) = R(3);
    R(5) = R(4);
    R(4) = 0;
    R(7) = R(6) + 4;
    R(3) = F2_DATA_C5E4;
    R(6) = 0;
    hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ctx, base); return;
}

/* 0x807F84E0: a member's virtual (its vtable 0x8095C3E8 + 0xC) (by use) */
static void f2_mvtC3E8_C(GM_CTX) {
    R(3) = 0;
}

/* 0x807F84F0: a member (vtable 0x8095C3F8)'s destructor (this, flags; vtable 0x8095C3F8) (by use) */
static void f2_mvtC3F8_dtor(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80960000u;
    R(6) = R(4);
    R(8) = R(3) + FB_PARAM;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) - 14856;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F8520: a member's virtual (its vtable 0x8095C3F8 + 0xC) (by use) */
static void f2_mvtC3F8_C(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + FB_PARAM;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F8540: a member (vtable 0x8095C408)'s destructor (this, flags; vtable 0x8095C408) (by use) */
static void f2_mvtC408_dtor(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80960000u;
    R(6) = R(4);
    R(8) = R(3) + FB_PARAM;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) - 14840;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F8570: a member's virtual (its vtable 0x8095C408 + 0xC) (by use) */
static void f2_mvtC408_C(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + FB_PARAM;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F8590: a member (vtable 0x8095C418)'s destructor (this, flags; vtable 0x8095C418) (by use) */
static void f2_mvtC418_dtor(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80960000u;
    R(6) = R(4);
    R(8) = R(3) + FB_PARAM;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) - 14820;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F85C0: a member's virtual (its vtable 0x8095C418 + 0xC) (by use) */
static void f2_mvtC418_C(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + FB_PARAM;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F85E0: a member (vtable 0x8095C428)'s destructor (this, flags; vtable 0x8095C428) (by use) */
static void f2_mvtC428_dtor(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80960000u;
    R(6) = R(4);
    R(8) = R(3) + FB_PARAM;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) - 14804;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F8610: a member's virtual (its vtable 0x8095C428 + 0xC) (by use) */
static void f2_mvtC428_C(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + FB_PARAM;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F8630: a member (vtable 0x8095C438)'s destructor (this, flags; vtable 0x8095C438) (by use) */
static void f2_mvtC438_dtor(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80960000u;
    R(6) = R(4);
    R(8) = R(3) + FB_PARAM;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) - 14788;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F8660: a member's virtual (its vtable 0x8095C438 + 0xC) (by use) */
static void f2_mvtC438_C(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + FB_PARAM;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F8680: a member (vtable 0x8095C448)'s destructor (this, flags; vtable 0x8095C448) (by use) */
static void f2_mvtC448_dtor(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F8690: a member's virtual (its vtable 0x8095C448 + 0xC) (by use) */
static void f2_mvtC448_C(GM_CTX) {
    I2_FN(0x807F8690u);
    R(5) = 0x80960000u;
    R(6) = R(4);
    R(4) = R(5) - 14772;
    R(8) = R(3) + FB_PARAM;
    R(5) = 0;
    R(12) = gm_u32(R(3) + 16);
    R(7) = 0;
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ctx->lr = 0x807F86C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807F86E0: a member (vtable 0x8095C458)'s destructor (this, flags; vtable 0x8095C458) (by use) */
static void f2_mvtC458_dtor(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80960000u;
    R(6) = R(4);
    R(8) = R(3) + FB_PARAM;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) - 14752;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F8710: a member's virtual (its vtable 0x8095C458 + 0xC) (by use) */
static void f2_mvtC458_C(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + FB_PARAM;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F8730: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void f2_sinit(GM_CTX) {
    I2_FN(0x807F8730u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, F2_PROFILE);
    R(3) = R(29) + 600;
    NV_R(27, gm_u32(R(29) + 600));
    R(6) = R(29) + 612;
    R(5) = R(29) + 624;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, F2_BSS_8AC8);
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
    BL(0x807F87B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, F2_DATA_C5B0);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80800000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 30480;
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
    BL(0x807F881Cu, __register_global_object_8076D820);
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
    BL(0x807F887Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 30480;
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
    BL(0x807F88D8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x807F8A70: the profile's build (GABON_ROCK): new daGabonRock_c, its constructor inlined (the vtable 0x8095C748) */
static void gr_build(GM_CTX) {
    I2_FN(0x807F8A70u);
    gptr sp = gm_frame_sp;
    R(3) = 1824;
    BL(0x807F8A94u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807F8AA4u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = GR_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x807F8AB8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x807F8AC8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1072);
        R(3) = R(28);
        BL(0x807F8AD4u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80930000u;
        R(4) = GR_DATA_1528;
        gm_set_u32(R(28) + 0, R(4));
        LFS(0, F_0_7100);
        NV_R(28, R(29) + 1196);
        gm_set_u32(R(29) + 1128, R(30));
        R(3) = R(28);
        gm_set_u32(R(29) + 1176, R(30));
        gm_set_u32(R(29) + 1184, R(30));
        STFS(R(29) + 1192, 0);
        BL(0x807F8B04u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 276, R(30));
        NV_R(31, D_8032989C);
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
        { ctx->lr = 0x807F8B3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(28, R(29) + 1508);
        R(3) = R(28);
        BL(0x807F8B48u, hle___ct__Q23EGG6EffectFv);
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
        { ctx->lr = 0x807F8B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807F8BA0: daGabonRock_c::create (vtable 0x8095C748 + 0x8) */
static void gr_create(GM_CTX) {
    I2_FN(0x807F8BA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, GR_RO_7100);
    NV_R(30, R(3));
    BL(0x807F8BC4u, hle_fn_2_8B4D0);
    LFS(7, R(31) + 140);
    R(4) = R(30);
    LFS(6, R(31) + 144);
    R(3) = R(30) + 328;
    LFS(5, R(31) + 0);
    R(5) = R(31) + 28;
    LFS(4, R(31) + 148);
    LFS(3, R(31) + 152);
    LFS(2, R(30) + AC_POS_X);
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(30) + AC_POS_Z);
    STFS(R(30) + AC_SCALE_X, 7);
    STFS(R(30) + AC_SCALE_Y, 7);
    STFS(R(30) + AC_SCALE_Z, 7);
    STFS(R(30) + AC_ACCEL_Y, 6);
    STFS(R(30) + AC_SPEED_MAX_X, 5);
    STFS(R(30) + AC_SPEED_MAX_Y, 4);
    STFS(R(30) + 252, 3);
    STFS(R(30) + 1132, 2);
    STFS(R(30) + 1136, 1);
    STFS(R(30) + 1140, 0);
    BL(0x807F8C1Cu, hle_ActivePhysics_InitWithStruct);
    LFS(1, R(31) + 0);
    R(3) = 0;
    LFS(0, R(31) + 156);
    R(0) = 180;
    gm_set_u8(R(30) + 877, (uint8_t)R(3));
    R(3) = R(30) + 916;
    STFS(R(30) + 800, 1);
    R(4) = GR_SID_BIND;
    STFS(R(30) + 804, 1);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    gm_set_u32(R(30) + 1188, R(0));
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F8C60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F8C80: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BD0, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 4 (by use) */
static void gr_createModel_8c80(GM_CTX) {
    I2_FN(0x807F8C80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, GR_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807F8CC4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(28) + FB_PARAM);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    R(3) = R(30) + 72;
    NV_R(29, rotl32(R(0), 2) & 0x4u);
    R(5) = R(30) + 120;
    R(4) = gm_u32(R(3) + R(29));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(29));
    BL(0x807F8CECu, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(30) + 144;
    gm_set_u32(R(28) + 1004, R(3));
    R(4) = gm_u32(R(4) + R(29));
    R(3) = R(28) + 1004;
    BL(0x807F8D00u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1008;
    R(4) = sp + 16;
    R(5) = R(28) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807F8D24u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1008;
    BL(0x807F8D2Cu, hle_sub_80064BD0);
    R(4) = R(30) + 40;
    R(3) = R(28) + 1004;
    R(4) = gm_u32(R(4) + R(29));
    BL(0x807F8D3Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1072;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(28) + 976;
    R(7) = 0;
    BL(0x807F8D5Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(28) + 976;
    BL(0x807F8D64u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807F8D90: daGabonRock_c::execute (vtable 0x8095C748 + 0x20) */
static void gr_execute(GM_CTX) {
    I2_FN(0x807F8D90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1164);
    if (CMPS(R(0), 0) != 0) {
        BL(0x807F8DB4u, hle_fn_2_8BF10);
        R(0) = 0;
        gm_set_u32(R(31) + 1164, R(0));
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F8DD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807F8DD8u, hle_fn_2_8B740);
    LFS(3, R(31) + 1148);
    R(3) = R(31) + 916;
    LFS(2, R(31) + AC_POS_Y);
    LFS(1, R(31) + 1144);
    LFS(0, R(31) + AC_POS_X);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(31) + 360, 2);
    STFS(R(31) + 356, 0);
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F8E0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = GR_SID_BIND;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F8E24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 1188);
        if (CMPS(R(3), 0) > 0) {
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(31) + 1188, R(0));
            if (!CR_BIT(ctx, 1)) {
                R(0) = 1;
                gm_set_u32(R(31) + 1184, R(0));
            }
        }
    }
    R(0) = gm_u32(R(31) + 1184);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x807F8E6Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    } else {
        R(3) = R(31);
        BL(0x807F8E78u, hle_fn_2_8BF60);
        gm_set_u32(R(31) + 1184, R(3));
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807F8EA0: daGabonRock_c::draw (vtable 0x8095C748 + 0x2C) */
static void gr_draw(GM_CTX) {
    I2_FN(0x807F8EA0u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F8EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807F8ED0: daGabonRock_c::deleteReady (vtable 0x8095C748 + 0x38) */
static void gr_deleteReady(GM_CTX) {
    return;
}

/* 0x807F8EE0: daGabonRock_c::doDelete (vtable 0x8095C748 + 0x14) */
static void gr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807F8EF0: probably the model's matrix (setDrawMatrix / calcWorld); calls gr_f9080, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 916 (by use) */
static void gr_calcModel_8ef0(GM_CTX) {
    I2_FN(0x807F8EF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807F8F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = GR_SID_BIND;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F8F30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31);
        R(3) = sp + 40;
        BL(0x807F8F4Cu, hle_fn_2_8B8D0);
        LFS(0, sp + 40);
        STFS(R(31) + 124, 0);
        LFS(0, sp + 44);
        STFS(R(31) + 128, 0);
        LFS(0, sp + 48);
        STFS(R(31) + 132, 0);
        LFS(0, sp + 52);
        STFS(R(31) + 136, 0);
        LFS(0, sp + 56);
        STFS(R(31) + 140, 0);
        LFS(0, sp + 60);
        STFS(R(31) + 144, 0);
        LFS(0, sp + 64);
        STFS(R(31) + 148, 0);
        LFS(0, sp + 68);
        STFS(R(31) + 152, 0);
        LFS(0, sp + 72);
        STFS(R(31) + 156, 0);
        LFS(0, sp + 76);
        STFS(R(31) + 160, 0);
        LFS(0, sp + 80);
        STFS(R(31) + 164, 0);
        LFS(0, sp + 84);
        STFS(R(31) + 168, 0);
    } else {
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
        BL(0x807F8FF0u, hle_fn_80064AF0);
        LFS(3, sp + 36);
        R(3) = R(31) + 124;
        LFS(2, sp + 32);
        LFS(1, sp + 28);
        BL(0x807F9004u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, sp + 22);
        R(3) = R(31) + 124;
        st16(base, sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x807F9018u, hle_applyRotationY__4mMtxFPs);
        R(0) = ld16(base, sp + 20);
        R(3) = R(31) + 124;
        st16(base, sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x807F902Cu, hle_applyRotationX__4mMtxFPs);
        R(0) = ld16(base, sp + 24);
        R(3) = R(31) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x807F9040u, hle_applyRotationZ__4mMtxFPs);
    }
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807F904Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807F9058u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x807F9064u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x807F906Cu, hle_fn_2_8B9E0);
}

/* 0x807F9080: not read further (by use): calls zero__4mMtxFv, search__7fBase_cFUi */
static void gr_f9080(GM_CTX) {
    I2_FN(0x807F9080u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x807F90A0u, zero__4mMtxFv_8016F150);
    R(3) = gm_u32(R(31) + 1128);
    BL(0x807F90A8u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(3) + 124);
        R(0) = gm_u32(R(3) + 128);
        gm_set_u32(sp + 12, R(0));
        gm_set_u32(sp + 8, R(4));
        R(4) = gm_u32(R(3) + 132);
        R(0) = gm_u32(R(3) + 136);
        gm_set_u32(sp + 20, R(0));
        LFS(0, sp + 8);
        gm_set_u32(sp + 16, R(4));
        R(4) = gm_u32(R(3) + 140);
        R(0) = gm_u32(R(3) + 144);
        gm_set_u32(sp + 28, R(0));
        gm_set_u32(sp + 24, R(4));
        R(4) = gm_u32(R(3) + 148);
        R(0) = gm_u32(R(3) + 152);
        gm_set_u32(sp + 36, R(0));
        gm_set_u32(sp + 32, R(4));
        R(4) = gm_u32(R(3) + 156);
        R(0) = gm_u32(R(3) + 160);
        gm_set_u32(sp + 44, R(0));
        gm_set_u32(sp + 40, R(4));
        R(4) = gm_u32(R(3) + 164);
        R(0) = gm_u32(R(3) + 168);
        gm_set_u32(sp + 52, R(0));
        gm_set_u32(sp + 48, R(4));
        STFS(R(30) + 0, 0);
        LFS(0, sp + 12);
        STFS(R(30) + FB_PARAM, 0);
        LFS(0, sp + 16);
        STFS(R(30) + FB_PROF_NAME, 0);
        LFS(0, sp + 20);
        STFS(R(30) + 12, 0);
        LFS(0, sp + 24);
        STFS(R(30) + 16, 0);
        LFS(0, sp + 28);
        STFS(R(30) + 20, 0);
        LFS(0, sp + 32);
        STFS(R(30) + 24, 0);
        LFS(0, sp + 36);
        STFS(R(30) + 28, 0);
        LFS(0, sp + 40);
        STFS(R(30) + 32, 0);
        LFS(0, sp + 44);
        STFS(R(30) + 36, 0);
        LFS(0, sp + 48);
        STFS(R(30) + 40, 0);
        LFS(0, sp + 52);
        STFS(R(30) + 44, 0);
    }
}

/* 0x807F9190: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 1144, + 1148, + 1152 */
static void gr_f9190(GM_CTX) {
    I2_FN(0x807F9190u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x807F91ACu, hle_fn_80168400);
    LFS(0, R(31) + 1152);
    R(3) = R(31) + 1008;
    LFS(1, R(31) + 1148);
    R(5) = sp + 48;
    LFS(2, R(31) + 1144);
    R(4) = 0;
    STFS(sp + 32, 2);
    STFS(sp + 12, 1);
    STFS(sp + 28, 0);
    BL(0x807F91D4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 48;
    R(4) = R(31) + 1144;
    BL(0x807F91E0u, hle_fn_8016F130);
}

/* 0x807F9200: not read further (by use): calls Actor_GetVec3WithValuesAdded, getUnitType__5dBc_cFffUc, getUnitKind__5dBc_cFffUc; fields + 911 */
static void gr_f9200(GM_CTX) {
    I2_FN(0x807F9200u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = sp + 8;
    R(4) = R(30);
    BL(0x807F9224u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    LFS(2, sp + 12);
    R(3) = gm_u8(R(30) + 911);
    BL(0x807F9234u, hle_getUnitType__5dBc_cFffUc);
    NV_R(31, R(3));
    LFS(1, sp + 8);
    LFS(2, sp + 12);
    R(3) = gm_u8(R(30) + 911);
    BL(0x807F9248u, hle_getUnitKind__5dBc_cFffUc);
    R(0) = R(31) & 0x8000u;
    CR0(ctx, R(0));
    R(0) = rotl32(R(3), 16) & 0xFFu;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x3u) == 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x807F9280: not read further (by use): calls Actor_GetVec3WithValuesAdded, fn_800943F0 */
static void gr_f9280(GM_CTX) {
    I2_FN(0x807F9280u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 20;
    BL(0x807F9298u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = 0x80930000u;
    LFS(2, sp + 24);
    LFS(1, sp + 20);
    R(3) = sp + 8;
    LFS(0, F_5628);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x807F92BCu, fn_800943F0);
}

/* 0x807F92D0: probably an effect created; calls fn_80064A30, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, fn_80065B80, calcPlStarCnt__10dEnCombo_cFP8dActor_c, ScoreSet__11dScoreMng_cFP8dActor_cUliff; fields + 96, + 172, + 208, + 472, + 476 (by use) */
static void gr_effect_92d0(GM_CTX) {
    I2_FN(0x807F92D0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    LFS(3, R(4) + 172);
    LFS(2, R(4) + 208);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x807F930Cu, hle_fn_80064A30);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F9320u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(29) + 476);
    R(5) = 0x80930000u;
    LFS(2, R(29) + 472);
    R(4) = 0x80960000u;
    NV_R(31, gm_u8(R(3) + 0));
    R(3) = R(4) - 14584;
    LFS(0, F_5500);
    R(5) = sp + 16;
    STFS(sp + 8, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x807F9364u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F9378u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int8_t)R(3);
    R(3) = R(30);
    R(5) = 0;
    BL(0x807F9388u, hle_fn_80065B80);
    R(3) = R(30);
    BL(0x807F9390u, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(3);
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(31), 0x4u) < 0) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(6) = 0x80430000u;
            LFS(1, DSCOREMNG_C_SMC_SCORE_X);
            LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
            R(4) = R(29);
            R(3) = gm_u32(R(3) - 24496);
            R(6) = R(31);
            BL(0x807F93C8u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F93DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807F9400: not read further (by use): calls gr_effect_92d0, gr_f97d0, gr_f98a0, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, SetIceBallMissshitEffect__15EffectManager_cFP7mVec3_c; fields + 4, + 161 */
static void gr_f9400(GM_CTX) {
    I2_FN(0x807F9400u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(29, gm_u32(R(4) + 4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    NV_R(27, R(4));
    LFS(0, R(29) + 172);
    LFS(1, R(31) + 172);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(5) = gm_u8(R(29) + 908);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = cntlzw(R(0));
    cr_cmp_u(ctx, 0, R(5), 0x1u);
    NV_R(30, rotl32(R(0), 27) & 0x7FFFFFFu);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 44);
        if (CMPU(R(0), 0x1u) == 0) {
            R(11) = sp + 64;
            return;
        }
        R(0) = gm_u8(R(4) + 45);
        if (CMPU(R(0), 0x3u) == 0) {
            R(3) = R(31);
            R(4) = R(29);
            BL(0x807F9474u, hle_fn_2_8BB20);
            R(0) = gm_u32(R(31) + 4);
            R(0) = R(0) & 0x1u;
            if (CMPU(R(0), 0x1u) == 0) {
                R(3) = R(31);
                R(4) = R(30);
                BL(0x807F9490u, hle_fn_2_8C020);
            } else {
                R(3) = R(31);
                R(4) = R(30);
                BL(0x807F94A0u, hle_fn_2_8C0F0);
            }
            R(0) = gm_u8(R(28) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(28) + 161, (uint8_t)R(0));
            R(11) = sp + 64;
            return;
        }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F94C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(4) = R(31);
            R(5) = 0;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x807F94E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = gm_u8(R(28) + 161);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(28) + 161, (uint8_t)R(0));
        R(11) = sp + 64;
        return;
    }
    if (CMPU(R(5), 0x2u) == 0) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F9514u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        if (CMPU(R(0), 0x4u) >= 0) {
            R(11) = sp + 64;
            return;
        }
        R(0) = gm_u8(R(27) + 44);
        if (CMPU(R(0), 0x1u) == 0) {
            R(11) = sp + 64;
            return;
        }
        R(0) = gm_u8(R(27) + 45);
        if (CMPU(R(0), 0x3u) == 0) {
            R(3) = R(31);
            R(4) = R(29);
            BL(0x807F9544u, hle_fn_2_8BB20);
            R(0) = gm_u32(R(31) + 4);
            R(0) = R(0) & 0x1u;
            if (CMPU(R(0), 0x1u) == 0) {
                R(3) = R(31);
                R(4) = R(30);
                BL(0x807F9560u, hle_fn_2_8C020);
            } else {
                R(3) = R(31);
                R(4) = R(30);
                BL(0x807F9570u, hle_fn_2_8C0F0);
            }
            R(0) = gm_u8(R(28) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(28) + 161, (uint8_t)R(0));
            R(11) = sp + 64;
            return;
        }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x807F9594u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(4) = R(31);
            R(5) = 0;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x807F95B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = gm_u8(R(28) + 161);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(28) + 161, (uint8_t)R(0));
        R(11) = sp + 64;
        return;
    }
    R(5) = gm_u32(R(29) + 0);
    R(0) = gm_u32(R(31) + 1128);
    if (CMPS(R(5), R(0)) != 0) {
        R(0) = gm_u8(R(4) + 45);
        if (CMPU(R(0), 0x9u) == 0) {
            R(0) = gm_u8(R(3) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(3) + 161, (uint8_t)R(0));
            R(0) = ld16(base, (R(29) + 8));
            if (CMPU(R(0), 0x176u) == 0) {
                R(3) = R(31);
                R(4) = R(30);
                BL(0x807F9608u, hle_fn_2_8C020);
            }
        } else {
            R(0) = ld16(base, (R(29) + 8));
            if (CMPU(R(0), 0x69u) == 0) {
                R(4) = 0x80430000u;
                R(3) = sp + 16;
                NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(31) + 172;
                BL(0x807F962Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(29);
                R(5) = sp + 16;
                R(4) = 614;
                R(6) = 0;
                BL(0x807F9640u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                R(0) = gm_u8(R(28) + 161);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(28) + 161, (uint8_t)R(0));
            } else {
                if (CMPU(R(0), 0x68u) == 0) {
                    R(4) = 0x80430000u;
                    R(3) = sp + 8;
                    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(4) = R(31) + 172;
                    BL(0x807F966Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(28);
                    R(5) = sp + 8;
                    R(4) = 617;
                    R(6) = 0;
                    BL(0x807F9680u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    R(4) = 0x80930000u;
                    LFS(2, R(29) + 176);
                    LFS(1, R(29) + 172);
                    R(3) = sp + 24;
                    LFS(0, F_5500);
                    STFS(sp + 24, 1);
                    STFS(sp + 28, 2);
                    STFS(sp + 32, 0);
                    BL(0x807F96A4u, SetIceBallMissshitEffect__15EffectManager_cFP7mVec3_c_800943B0);
                }
            }
        }
    }
    R(11) = sp + 64;
}

/* 0x807F96C0: not read further (by use): no calls; fields + 1164 */
static void gr_f96c0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1164);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    int skip_8 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x3u) == 0) {
            skip_8 = 1;
        }
        if (!skip_8) {
            return;
        }
    }
    if (!skip_8) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = GR_SID_CRUSH;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = GR_SID_DROPOUT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807F9708: (empty; no StateID or vtable here refers to it) (by use) */
static void gr_noop_f9708(GM_CTX) {
    return;
}

/* 0x807F9710: not read further (by use): no calls; fields + 4, + 176 */
static void gr_f9710(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = gm_u32(R(4) - 25088);
    R(0) = R(0) & 0x1u;
    LFS(2, R(4) + 56);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(0, R(4) + 64);
    LFS(1, R(4) + 60);
    LFS(3, R(4) + 68);
    FS(4, F(2) + F(0));
    FS(3, F(1) - F(3));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 176);
        if (!wm_fle(GM_PASS, 0, 1)) {
            R(3) = 0;
            return;
        }
        if (!wm_fge(GM_PASS, 0, 3)) {
            R(3) = 0;
            return;
        }
        LFS(0, R(3) + 172);
        if (!wm_fge(GM_PASS, 0, 2)) {
            R(3) = 0;
            return;
        }
        if (!wm_fle(GM_PASS, 0, 4)) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    R(4) = 0x80930000u;
    LFS(0, R(3) + 176);
    LFS(1, F_40);
    FS(0, F(1) + F(0));
    cr_fcmp(ctx, 0, F(0), F(3));
    if (CR_BIT(ctx, 0)) {
        R(3) = 1;
        return;
    }
    LFS(0, R(3) + 172);
    if (wm_fge(GM_PASS, 0, 2)) {
        if (wm_fle(GM_PASS, 0, 4)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x807F97D0: not read further (by use): calls gr_f9a90, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer_80198FC0; fields + 916 */
static void gr_f97d0(GM_CTX) {
    I2_FN(0x807F97D0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807F9808u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = GR_SID_CRUSH;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F9820u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        BL(0x807F9838u, hle_fn_2_8C2E0);
        R(4) = 0x80430000u;
        NV_R(31, R(3));
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = R(28) + AC_POS_X;
        BL(0x807F9850u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(6) = (int16_t)R(31);
        R(4) = 728;
        R(7) = 0;
        BL(0x807F9868u, YetAnotherSoundPlayer_80198FC0);
        R(0) = 2;
        gm_set_u32(R(28) + 1156, R(29));
        gm_set_u32(R(28) + 1164, R(0));
    }
}

/* 0x807F98A0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 916 (by use) */
static void gr_playSound_98a0(GM_CTX) {
    I2_FN(0x807F98A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(12) = gm_u32(R(3) + 916);
    R(0) = 0x43300000u;
    R(12) = gm_u32(R(12) + 40);
    NV_R(29, R(3));
    NV_R(30, R(4));
    gm_set_u32(sp + 16, R(0));
    NV_R(28, GR_BSS_8B48);
    NV_R(31, GR_RO_7100);
    gm_set_u32(sp + 24, R(0));
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807F98ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(28) + 464;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F9900u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(11) = sp + 64;
        return;
    }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(29) + AC_POS_X;
    BL(0x807F9924u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(27);
    R(5) = sp + 8;
    R(4) = 712;
    R(6) = 0;
    BL(0x807F9938u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F994Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(28) + 336;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F9960u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 0);
        LFS(0, R(31) + 180);
        STFS(R(29) + AC_SPEED_X, 1);
        STFS(R(29) + AC_SPEED_Y, 0);
        STFS(R(29) + AC_SPEED_MAX_X, 1);
        R(0) = 3;
        gm_set_u32(R(29) + 1164, R(0));
        R(11) = sp + 64;
        return;
    }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F999Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(28) + 208;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F99B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(31) + 140);
        R(3) = D_8042C1A0;
        LFS(0, R(31) + 192);
        R(0) = gm_u8(R(3) + R(30));
        { uint32_t ea_ = (R(31) + 200); FU(6) = ld64(base, ea_); }
        R(0) = (int8_t)R(0);
        LFS(4, R(31) + 184);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        LFS(1, R(31) + 188);
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 16; FU(5) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
        FS(5, F(5) - F(6));
        STFS(R(29) + AC_SPEED_Y, 3);
        FS(2, F(2) - F(6));
        STFS(R(29) + AC_ACCEL_Y, 0);
        FS(3, F(4) * F(5));
        FS(0, F(1) * F(2));
        STFS(R(29) + AC_SPEED_X, 3);
        STFS(R(29) + AC_SPEED_MAX_X, 0);
        R(0) = 3;
        gm_set_u32(R(29) + 1164, R(0));
        R(11) = sp + 64;
        return;
    }
    LFS(2, R(31) + 180);
    R(3) = D_8042C1A0;
    { uint32_t ea_ = (R(31) + 200); FU(5) = ld64(base, ea_); }
    R(0) = gm_u8(R(3) + R(30));
    LFS(3, R(31) + 196);
    R(0) = (int8_t)R(0);
    LFS(0, R(31) + 188);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 16; FU(4) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    FS(4, F(4) - F(5));
    STFS(R(29) + AC_SPEED_Y, 2);
    FS(1, F(1) - F(5));
    FS(2, F(3) * F(4));
    FS(0, F(0) * F(1));
    STFS(R(29) + AC_SPEED_X, 2);
    STFS(R(29) + AC_SPEED_MAX_X, 0);
    R(0) = 3;
    gm_set_u32(R(29) + 1164, R(0));
    R(11) = sp + 64;
}

/* 0x807F9A90: not read further (by use): no calls; fields + 232, + 236 */
static void gr_f9a90(GM_CTX) {
    GM_FN(0x807F9A90u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    LFS(0, R(3) + AC_SPEED_X);
    LFS(1, R(3) + AC_SPEED_Y);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(0));
    F(0) = frsp(F(1));
    if (!wm_fge(GM_PASS, 2, 0)) {
        FU(2) = FU(0);
    }
    R(3) = 0x80930000u;
    LFS(0, F_10);
    FS(0, F(0) * F(2));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
}

/* 0x807F9AE0: not read further (by use): calls getFootAttr__5dBc_cFv, rndInt__8dGameComFUl, HandleXSpeed; fields + 232, + 1156, + 1168, + 1172 */
static void gr_f9ae0(GM_CTX) {
    I2_FN(0x807F9AE0u);
    gptr sp = gm_frame_sp;
    NV_R(30, GR_RO_7100);
    R(4) = R(30) + 216;
    LFS(0, R(30) + 232);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1168);
    R(5) = gm_u32(R(3) + 1172);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(3) + AC_ACCEL_F, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
    LFS(3, R(4) + R(0));
    int skip_9 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1156);
        R(0) = R(0) ^ 0x1u;
        R(0) = (int8_t)R(0);
        skip_9 = 1;
    }
    if (!skip_9) {
        if (CMPS(R(5), 0) == 0) {
            R(0) = gm_u32(R(3) + 1156);
            R(0) = (int8_t)R(0);
            skip_9 = 1;
        }
        if (!skip_9) {
            LFS(0, R(3) + 232);
            R(0) = gm_u32(R(3) + 1156);
            FU(1) = FU(0) & ~0x8000000000000000ull;
            LFS(0, R(30) + 236);
            R(0) = (int8_t)R(0);
            F(1) = frsp(F(1));
            if (wm_fge(GM_PASS, 1, 0)) {
                LFS(0, R(30) + 0);
                STFS(R(3) + 284, 0);
            }
        }
    }
    NV_R(31, 0x43300000u);
    R(4) = D_8042C1A0;
    gm_set_u32(sp + 8, R(31));
    R(0) = gm_u8(R(4) + R(0));
    { uint32_t ea_ = (R(30) + 200); FU(2) = ld64(base, ea_); }
    R(0) = (int8_t)R(0);
    LFS(0, R(30) + 152);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(1, F(1) * F(3));
    FS(0, F(0) * F(1));
    STFS(R(3) + 244, 0);
    R(3) = R(3) + 492;
    BL(0x807F9BBCu, getFootAttr__5dBc_cFv_80070720);
    R(0) = R(3) & 0xFFFFu;
    if (CMPU(R(0), 0x3u) == 0) {
        R(3) = 5;
        BL(0x807F9BD0u, rndInt__8dGameComFUl_800B2EE0);
        gm_set_u32(sp + 12, R(3));
        LFS(0, R(30) + 0);
        gm_set_u32(sp + 8, R(31));
        { uint32_t ea_ = (R(30) + 248); FU(3) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        LFS(2, R(30) + 244);
        FS(3, F(1) - F(3));
        STFS(R(29) + AC_SPEED_MAX_X, 0);
        LFS(1, R(30) + 240);
        FS(0, F(3) / F(2));
        FS(0, F(1) + F(0));
        STFS(R(29) + AC_ACCEL_F, 0);
    }
    R(3) = R(29);
    BL(0x807F9C08u, hle_HandleXSpeed);
}

/* 0x807F9C30: not read further (by use): calls getUnitType__5dBc_cFffUc; fields + 172, + 911 */
static void gr_f9c30(GM_CTX) {
    I2_FN(0x807F9C30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x90000u;
    NV_R(30, GR_RO_7100);
    FU(30) = FU(1);
    LFS(31, R(30) + 260);
    NV_R(27, R(3));
    NV_R(31, R(4) - 32767);
    NV_R(29, 32);
    NV_R(28, 0);
    for (;;) {
        FU(2) = FU(30);
        LFS(1, R(27) + AC_POS_X);
        R(3) = gm_u8(R(27) + 911);
        BL(0x807F9C88u, hle_getUnitType__5dBc_cFffUc);
        R(0) = R(3) & R(31);
        CR0(ctx, R(0));
        R(0) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        int skip_10 = 0;
        int skip_11 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(28), 1) == 0) {
                skip_10 = 1;
            }
            if (!skip_10) {
                skip_11 = 1;
            }
        }
        if (!skip_11) {
            if (!skip_10) {
                if (CMPS(R(0), 0) != 0) {
                    skip_11 = 1;
                }
                if (!skip_11) {
                    NV_R(28, 1);
                    skip_11 = 1;
                }
            }
            if (!skip_11) {
                if (CMPS(R(0), 0) != 0) {
                    LFS(0, R(30) + 256);
                    R(0) = 0x43300000u;
                    gm_set_u32(sp + 16, R(0));
                    FS(1, F(30) * F(0));
                    { uint32_t ea_ = (R(30) + 200); FU(2) = ld64(base, ea_); }
                    LFS(0, R(30) + 260);
                    FU(1) = fctiw_bits(F(1), 1);
                    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
                    R(0) = gm_u32(sp + 12);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 20, R(0));
                    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(1, F(0) * F(1));
                    R(11) = sp + 48;
                    return;
                }
            }
        }
        FS(30, F(30) - F(31));
        { uint32_t a_ = R(29); R(29) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(29) < a_; }
        CR0(ctx, R(29));
        if (CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(30) + 264);
    R(11) = sp + 48;
}

/* 0x807F9D40: not read further (by use): no calls; fields + 172, + 176 */
static void gr_f9d40(GM_CTX) {
    I2_FN(0x807F9D40u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80930000u;
    R(5) = 0x80930000u;
    LFS(0, F_14);
    R(4) = GR_DATA_C714;
    LFS(1, R(3) + AC_POS_Y);
    R(6) = sp + 8;
    LFS(2, R(3) + AC_POS_X);
    R(7) = 0;
    FS(1, F(1) - F(0));
    LFS(0, F_5500);
    STFS(sp + 8, 2);
    R(5) = 0;
    R(8) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 1508; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x807F9D9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807F9DB0: probably an effect created; calls getUnitType__5dBc_cFffUc, getUnitKind__5dBc_cFffUc, getFootAttr__5dBc_cFv, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 911 (by use) */
static void gr_effect_9db0(GM_CTX) {
    I2_FN(0x807F9DB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, GR_RO_7100);
    LFS(0, R(31) + 268);
    NV_R(29, R(3));
    LFS(3, R(31) + 196);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    FS(5, F(2) - F(0));
    LFS(4, R(31) + 164);
    LFS(0, R(31) + 272);
    STFS(sp + 20, 1);
    FS(2, F(5) - F(0));
    STFS(sp + 24, 5);
    STFS(sp + 28, 4);
    STFS(sp + 8, 3);
    STFS(sp + 12, 3);
    STFS(sp + 16, 3);
    R(3) = gm_u8(R(3) + 911);
    BL(0x807F9E14u, hle_getUnitType__5dBc_cFffUc);
    LFS(2, sp + 24);
    NV_R(30, R(3));
    LFS(0, R(31) + 272);
    LFS(1, sp + 20);
    FS(2, F(2) - F(0));
    R(3) = gm_u8(R(29) + 911);
    BL(0x807F9E30u, hle_getUnitKind__5dBc_cFffUc);
    NV_R(31, rotl32(R(3), 16) & 0xFFu);
    R(3) = R(29) + 492;
    BL(0x807F9E3Cu, getFootAttr__5dBc_cFv_80070720);
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0xCu);
    int skip_12 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(30) & 0x8000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            skip_12 = 1;
        }
        if (!skip_12) {
            if (CMPU(R(31), 0x3u) != 0) {
                skip_12 = 1;
            }
        }
    }
    if (!skip_12) {
        R(5) = sp + 20;
        R(3) = GR_DATA_C720;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x807F9E74u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        return;
    }
    R(5) = sp + 20;
    R(3) = GR_DATA_C734;
    R(7) = sp + 8;
    R(4) = 0;
    R(6) = 0;
    BL(0x807F9E94u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x807F9EB0: daGabonRock_c::initializeState_Bind (its StateID's, sinit) */
static void gr_initializeState_Bind(GM_CTX) {
    I2_FN(0x807F9EB0u);
    gptr sp = gm_frame_sp;
    R(4) = GR_DATA_C698;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(3) = R(3) + 1004;
    R(0) = rotl32(R(0), 2) & 0x4u;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x807F9EE4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1072;
    R(4) = R(30) + 1008;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x807F9EFCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80930000u);
    R(3) = R(30) + 1008;
    LFS(1, F_0_7100);
    R(4) = R(30) + 1072;
    BL(0x807F9F10u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(0, R(31) + 28928);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x807F9F40: daGabonRock_c::finalizeState_Bind (its StateID's, sinit) */
static void gr_finalizeState_Bind(GM_CTX) {
    I2_FN(0x807F9F40u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x807F9F60u, hle_fn_80168520);
    LFS(2, R(31) + 1144);
    R(3) = R(31) + 124;
    LFS(1, R(31) + 1148);
    R(4) = R(31) + AC_ANGLE_X;
    LFS(0, R(31) + 1152);
    STFS(R(31) + AC_POS_X, 2);
    STFS(R(31) + AC_POS_Y, 1);
    STFS(R(31) + AC_POS_Z, 0);
    BL(0x807F9F84u, fn_8016F050);
    R(4) = R(31);
    R(3) = R(31) + 328;
    R(5) = GR_RO_7140;
    BL(0x807F9F98u, hle_ActivePhysics_InitWithStruct);
    R(0) = 1;
    gm_set_u8(R(31) + 486, (uint8_t)R(0));
    R(3) = R(31) + 328;
    BL(0x807F9FA8u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(31) + AC_PROPERTIES);
    R(0) = R(0) | 0x2u;
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
}

/* 0x807F9FD0: daGabonRock_c::executeState_Bind (its StateID's, sinit) */
static void gr_executeState_Bind(GM_CTX) {
    I2_FN(0x807F9FD0u);
    NV_R(31, GR_RO_7100);
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 1128);
    BL(0x807F9FFCu, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807FA024u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358004;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807FA03Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(30) + 876);
                if (CMPU(R(0), 0x1u) != 0) {
                    LFS(1, R(29) + 1192);
                    LFS(0, R(31) + 0);
                    if (wm_fge(GM_PASS, 1, 0)) {
                        LFS(1, R(30) + 176);
                        LFS(0, R(31) + 272);
                        FS(0, F(1) - F(0));
                        STFS(R(29) + 1192, 0);
                    }
                    R(3) = R(30) + 1412;
                    BL(0x807FA0C8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
                    R(3) = R(29) + 1072;
                    BL(0x807FA0D0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    LFS(1, R(31) + 276);
                    R(3) = R(29) + 1072;
                    BL(0x807FA0DCu, hle_querySomething__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(29) + 328;
                        BL(0x807FA0ECu, hle_ActivePhysics_AddToList);
                    }
                    return;
                }
            }
        }
    }
    R(3) = R(29) + 1072;
    BL(0x807FA060u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 176);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(3) = R(29);
        BL(0x807FA078u, hle_Delete__7fBase_cFv);
        return;
    }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = GR_SID_DROP;
    ctx->ctr = R(12);
    { ctx->lr = 0x807FA098u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807FA110: daGabonRock_c::initializeState_Fall (its StateID's, sinit) */
static void gr_initializeState_Fall(GM_CTX) {
    I2_FN(0x807FA110u);
    NV_R(31, GR_RO_7100);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1128);
    BL(0x807FA138u, hle_search__7fBase_cFUi);
    R(0) = gm_u8(R(3) + 840);
    R(4) = R(30);
    LFS(1, R(31) + 0);
    R(3) = R(30) + 492;
    LFS(0, R(31) + 140);
    R(5) = R(31) + 4;
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
    R(7) = R(31) + 16;
    R(6) = 0;
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    BL(0x807FA170u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(1, R(30) + 1192);
    R(3) = R(30);
    BL(0x807FA17Cu, hle_fn_2_8C480);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = 9;
    STFS(R(30) + 1192, 1);
    R(0) = rotl32(R(0), 4) & 0x1u;
    CR0(ctx, R(0));
    gm_set_u8(R(30) + 373, (uint8_t)R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 280);
        STFS(R(30) + AC_POS_Z, 0);
    }
}

/* 0x807FA1C0: daGabonRock_c::finalizeState_Fall (its StateID's, sinit) */
static void gr_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x807FA1D0: daGabonRock_c::executeState_Fall (its StateID's, sinit) */
static void gr_executeState_Fall(GM_CTX) {
    I2_FN(0x807FA1D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, GR_RO_7100);
    NV_R(29, R(3));
    BL(0x807FA1F8u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x807FA200u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(0, R(31) + 208);
    LFS(3, R(29) + 1192);
    R(4) = (int16_t)ld16(base, (R(29) + AC_ANGLE_X));
    FS(0, F(0) + F(3));
    LFS(2, R(29) + AC_POS_Y);
    R(0) = R(4) + 824;
    R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    st16(base, (R(29) + AC_ANGLE_X), R(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    R(0) = R(3) + 128;
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(29) + AC_POS_X);
        LFS(0, R(31) + 196);
        R(3) = GR_DATA_C734;
        LFS(1, R(31) + 164);
        R(5) = sp + 28;
        STFS(sp + 28, 2);
        R(7) = sp + 16;
        R(4) = 0;
        R(6) = 0;
        STFS(sp + 32, 3);
        STFS(sp + 36, 1);
        STFS(sp + 16, 0);
        STFS(sp + 20, 0);
        STFS(sp + 24, 0);
        BL(0x807FA274u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(29) + AC_POS_X;
        BL(0x807FA288u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 712;
        R(6) = 0;
        BL(0x807FA29Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        LFS(2, R(31) + 208);
        R(3) = R(29);
        LFS(1, R(29) + 1192);
        LFS(0, R(31) + 272);
        FS(3, F(2) + F(1));
        LFS(2, R(31) + 284);
        FS(1, F(1) - F(0));
        STFS(R(29) + AC_SPEED_Y, 2);
        STFS(R(29) + AC_POS_Y, 3);
        BL(0x807FA2C4u, hle_fn_2_8C480);
        STFS(R(29) + 1192, 1);
        return;
    }
    LFS(1, R(29) + AC_POS_X);
    R(4) = 0;
    R(3) = gm_u8(R(29) + 911);
    BL(0x807FA2DCu, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 1) == 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = GR_SID_FALLWATER;
        ctx->ctr = R(12);
        { ctx->lr = 0x807FA300u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807FA320: daGabonRock_c::initializeState_FallWater (its StateID's, sinit) */
static void gr_initializeState_FallWater(GM_CTX) {
    I2_FN(0x807FA320u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(6) = -1;
    R(4) = sp + 28;
    R(7) = sp + 16;
    NV_R(31, GR_RO_7100);
    LFS(1, R(31) + 288);
    NV_R(29, R(3));
    LFS(2, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 28, 0);
    LFS(0, R(31) + 140);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    R(0) = gm_u8(R(3) + 911);
    R(3) = gm_u32(EFFACTORMNG_P);
    STFS(sp + 16, 0);
    R(5) = rotl32(R(0), 16) & 0xFFFF0000u;
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    BL(0x807FA38Cu, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 28;
    BL(0x807FA3A0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 642;
    R(6) = 0;
    BL(0x807FA3B4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(31) + 120;
    LFS(0, R(31) + 120);
    LFS(1, R(3) + 4);
    R(0) = 0;
    STFS(R(29) + AC_ACCEL_Y, 1);
    STFS(R(29) + AC_SPEED_MAX_Y, 0);
    gm_set_u8(R(29) + 373, (uint8_t)R(0));
}

/* 0x807FA3F0: daGabonRock_c::finalizeState_FallWater (its StateID's, sinit) */
static void gr_finalizeState_FallWater(GM_CTX) {
    return;
}

/* 0x807FA400: daGabonRock_c::executeState_FallWater (its StateID's, sinit) */
static void gr_executeState_FallWater(GM_CTX) {
    I2_FN(0x807FA400u);
    gptr sp = gm_frame_sp;
    NV_R(31, GR_RO_7100);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_ACCEL_Y);
    LFS(1, R(3) + AC_SPEED_MAX_Y);
    R(3) = R(3) + AC_SPEED_Y;
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(2) = frsp(F(0));
    BL(0x807FA438u, fn_8015F470);
    R(3) = R(30);
    BL(0x807FA440u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(0, R(31) + 208);
    LFS(1, R(30) + 1192);
    R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
    FS(4, F(0) + F(1));
    LFS(0, R(30) + AC_POS_Y);
    R(0) = R(4) + 256;
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
    st16(base, (R(30) + AC_ANGLE_X), R(0));
    cr_fcmp(ctx, 0, F(0), F(4));
    R(0) = R(3) + 64;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 272);
        R(4) = R(31) + 120;
        LFS(3, R(4) + 12);
        R(3) = R(30);
        LFS(2, R(4) + 16);
        FS(1, F(1) - F(0));
        STFS(R(30) + AC_POS_Y, 4);
        STFS(R(30) + AC_SPEED_Y, 3);
        STFS(R(30) + AC_ACCEL_Y, 2);
        BL(0x807FA49Cu, hle_fn_2_8C480);
        STFS(R(30) + 1192, 1);
        R(5) = 0x80430000u;
        R(3) = sp + 8;
        R(4) = R(30) + AC_POS_X;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        BL(0x807FA4B4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 712;
        R(6) = 0;
        BL(0x807FA4C8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
}

/* 0x807FA4E0: daGabonRock_c::initializeState_FallWater2 (its StateID's, sinit) */
static void gr_initializeState_FallWater2(GM_CTX) {
    I2_FN(0x807FA4E0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(6) = -1;
    R(4) = sp + 28;
    R(7) = sp + 16;
    NV_R(31, GR_RO_7100);
    LFS(1, R(31) + 288);
    NV_R(29, R(3));
    LFS(2, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 28, 0);
    LFS(0, R(31) + 140);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    R(0) = gm_u8(R(3) + 911);
    R(3) = gm_u32(EFFACTORMNG_P);
    STFS(sp + 16, 0);
    R(5) = rotl32(R(0), 16) & 0xFFFF0000u;
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    BL(0x807FA54Cu, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 28;
    BL(0x807FA560u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 642;
    R(6) = 0;
    BL(0x807FA574u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(31) + 120;
    LFS(0, R(31) + 120);
    LFS(1, R(3) + 4);
    R(0) = 0;
    STFS(R(29) + AC_ACCEL_Y, 1);
    STFS(R(29) + AC_SPEED_MAX_Y, 0);
    gm_set_u8(R(29) + 373, (uint8_t)R(0));
}

/* 0x807FA5B0: daGabonRock_c::finalizeState_FallWater2 (its StateID's, sinit) */
static void gr_finalizeState_FallWater2(GM_CTX) {
    return;
}

/* 0x807FA5C0: daGabonRock_c::executeState_FallWater2 (its StateID's, sinit) */
static void gr_executeState_FallWater2(GM_CTX) {
    I2_FN(0x807FA5C0u);
    NV_R(31, R(3));
    LFS(0, R(3) + AC_ACCEL_Y);
    LFS(1, R(3) + AC_SPEED_MAX_Y);
    R(3) = R(3) + AC_SPEED_Y;
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(2) = frsp(F(0));
    BL(0x807FA5ECu, fn_8015F470);
    R(3) = R(31);
    BL(0x807FA5F4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = R(4) + 256;
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    R(0) = R(3) + 64;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x807FA620: daGabonRock_c::initializeState_Roll (its StateID's, sinit) */
static void gr_initializeState_Roll(GM_CTX) {
    I2_FN(0x807FA620u);
    NV_R(31, GR_RO_7100);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1128);
    BL(0x807FA648u, hle_search__7fBase_cFUi);
    R(8) = gm_u8(R(3) + 840);
    R(0) = 9;
    LFS(6, R(31) + 304);
    R(3) = R(31) + 296;
    R(7) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(6) = R(31) + 112;
    LFS(5, R(3) + R(7));
    R(4) = R(30);
    LFS(2, R(6) + R(7));
    R(3) = R(30) + 492;
    LFS(4, R(31) + 196);
    R(5) = R(31) + 4;
    LFS(3, R(31) + 0);
    R(7) = R(31) + 16;
    LFS(1, R(31) + 232);
    R(6) = 0;
    LFS(0, R(30) + AC_POS_Y);
    gm_set_u8(R(30) + 840, (uint8_t)R(8));
    gm_set_u32(R(30) + 1156, R(8));
    STFS(R(30) + AC_SPEED_X, 5);
    STFS(R(30) + AC_SPEED_Y, 4);
    STFS(R(30) + AC_SPEED_Z, 3);
    STFS(R(30) + AC_SPEED_MAX_X, 2);
    STFS(R(30) + AC_ACCEL_F, 1);
    STFS(R(30) + 1160, 0);
    STFS(R(30) + AC_SCALE_X, 6);
    STFS(R(30) + AC_SCALE_Y, 6);
    STFS(R(30) + AC_SCALE_Z, 6);
    gm_set_u8(R(30) + 373, (uint8_t)R(0));
    BL(0x807FA6C0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
}

/* 0x807FA6E0: daGabonRock_c::finalizeState_Roll (its StateID's, sinit) */
static void gr_finalizeState_Roll(GM_CTX) {
    return;
}

/* 0x807FA6F0: daGabonRock_c::executeState_Roll (its StateID's, sinit) */
static void gr_executeState_Roll(GM_CTX) {
    I2_FN(0x807FA6F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(30, R(3));
    NV_R(31, GR_RO_7100);
    BL(0x807FA714u, hle_fn_2_8C330);
    R(3) = R(30);
    BL(0x807FA71Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x807FA724u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(30) + AC_SPEED_X);
    LFS(0, R(31) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = 0;
        gm_set_u32(R(30) + 1156, R(0));
    } else {
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
            gm_set_u32(R(30) + 1156, R(0));
        }
    }
    R(0) = gm_u8(R(30) + 840);
    R(4) = R(31) + 308;
    R(3) = R(30) + AC_ANGLE_Y;
    R(5) = 448;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x807FA768u, hle_SmoothRotation__FPsss);
    LFS(1, R(30) + AC_SPEED_X);
    LFS(0, R(31) + 312);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 28);
    R(0) = (int16_t)R(4);
    if (CMPS(R(0), 192) < 0) {
        R(4) = 192;
    }
    R(3) = gm_u8(R(30) + 840);
    R(0) = gm_u32(R(30) + 1156);
    if (CMPS(R(3), R(0)) == 0) {
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
        R(0) = R(0) + R(4);
        st16(base, (R(30) + AC_ANGLE_X), R(0));
    } else {
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
        R(0) = R(0) - R(4);
        st16(base, (R(30) + AC_ANGLE_X), R(0));
    }
    R(3) = R(30) + 492;
    BL(0x807FA7CCu, isFoot__5dBc_cFv_80070CB0);
    NV_R(29, R(3));
    R(3) = R(30) + 492;
    BL(0x807FA7D8u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_13 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_13 = 1;
    }
    int skip_14 = 0;
    if (!skip_13) {
        if (CMPS(R(29), 0) == 0) {
            R(3) = R(30);
            BL(0x807FA7F0u, hle_fn_2_8C600);
            R(3) = R(30);
            BL(0x807FA7F8u, hle_fn_2_8C2E0);
            R(4) = 0x80430000u;
            NV_R(29, R(3));
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 16;
            R(4) = R(30) + AC_POS_X;
            BL(0x807FA810u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = sp + 16;
            R(6) = (int16_t)R(29);
            R(4) = 728;
            R(7) = 0;
            BL(0x807FA828u, YetAnotherSoundPlayer_80198FC0);
        }
        LFS(2, R(31) + 316);
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 320);
        FS(1, F(2) * F(1));
        STFS(R(30) + AC_SPEED_Y, 1);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(31) + 0);
            R(3) = R(30);
            STFS(R(30) + AC_SPEED_Y, 0);
            BL(0x807FA85Cu, hle_fn_2_8C2E0);
            R(4) = 0x80430000u;
            NV_R(29, R(3));
            NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 8;
            NV_R(28, gm_u32(R(30) + 0));
            R(4) = R(30) + AC_POS_X;
            BL(0x807FA878u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(27);
            R(5) = R(28);
            R(6) = sp + 8;
            R(7) = (int16_t)R(29);
            R(4) = 727;
            R(8) = 0;
            BL(0x807FA894u, fn_801995A0);
        }
        R(3) = R(30) + 492;
        BL(0x807FA89Cu, getSakaType__5dBc_cFv_80070760);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(30) + 1168, R(3));
        if (CR_BIT(ctx, 2)) {
            R(0) = 2;
            gm_set_u32(R(30) + 1172, R(0));
        } else {
            R(0) = gm_u32(R(30) + 1156);
            R(3) = R(30) + 492;
            R(4) = R(0) & 0xFFu;
            BL(0x807FA8C4u, getSakaUpDown__5dBc_cFUc_80070820);
            gm_set_u32(R(30) + 1172, R(3));
        }
        R(3) = R(30);
        BL(0x807FA8D0u, hle_fn_2_8BA50);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x807FA8E0u, hle_fn_2_8BAD0);
            skip_14 = 1;
        }
        if (!skip_14) {
            LFS(1, R(31) + 0);
            LFS(0, R(30) + AC_SPEED_X);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                skip_14 = 1;
            }
            if (!skip_14) {
                R(3) = R(30);
                BL(0x807FA8FCu, hle_fn_2_8C590);
                skip_14 = 1;
            }
        }
    }
    if (!skip_14) {
        if (CMPS(R(29), 0) != 0) {
            LFS(0, R(30) + AC_POS_Y);
            STFS(R(30) + 1160, 0);
        }
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x807FA91Cu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1156);
        R(3) = R(30);
        R(4) = R(0) ^ 0x1u;
        BL(0x807FA934u, hle_fn_2_8C020);
    }
    R(11) = sp + 64;
}

/* 0x807FA950: daGabonRock_c::initializeState_Drop (its StateID's, sinit) */
static void gr_initializeState_Drop(GM_CTX) {
    I2_FN(0x807FA950u);
    R(4) = 0x80930000u;
    LFS(0, F_0_7100);
    NV_R(31, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FA988u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80930000u;
    LFS(0, F_1900);
    STFS(R(31) + AC_POS_Z, 0);
}

/* 0x807FA9B0: daGabonRock_c::finalizeState_Drop (its StateID's, sinit) */
static void gr_finalizeState_Drop(GM_CTX) {
    return;
}

/* 0x807FA9C0: daGabonRock_c::executeState_Drop (its StateID's, sinit) */
static void gr_executeState_Drop(GM_CTX) {
    I2_FN(0x807FA9C0u);
    NV_R(31, R(3));
    BL(0x807FA9D8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807FA9E0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(0) = R(0) & 0x1u;
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = 0x80930000u;
        LFS(0, F_1_2);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
    } else {
        R(3) = 0x80930000u;
        LFS(0, F_1_718C);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
    }
    LFS(1, R(31) + AC_POS_X);
    R(4) = 0;
    LFS(2, R(31) + AC_POS_Y);
    R(3) = gm_u8(R(31) + 911);
    BL(0x807FAA30u, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 1) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = GR_SID_FALLWATER2;
        ctx->ctr = R(12);
        { ctx->lr = 0x807FAA54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807FAA70: daGabonRock_c::initializeState_Crush (its StateID's, sinit) */
static void gr_initializeState_Crush(GM_CTX) {
    LFS(0, R(3) + AC_SPEED_X);
    R(5) = GR_RO_7100;
    FU(1) = FU(0) & ~0x8000000000000000ull;
    LFS(0, R(5) + 140);
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 232, 0);
    }
    LFS(0, R(3) + 232);
    R(4) = R(5) + 336;
    R(0) = gm_u32(R(3) + 1156);
    FU(1) = FU(0) & ~0x8000000000000000ull;
    LFS(0, R(5) + 284);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(3) + 236, 0);
    LFS(0, R(4) + R(0));
    F(1) = frsp(F(1));
    FS(0, F(0) * F(1));
    STFS(R(3) + 232, 0);
}

/* 0x807FAAD0: daGabonRock_c::finalizeState_Crush (its StateID's, sinit) */
static void gr_finalizeState_Crush(GM_CTX) {
    return;
}

/* 0x807FAAE0: daGabonRock_c::executeState_Crush (its StateID's, sinit) */
static void gr_executeState_Crush(GM_CTX) {
    I2_FN(0x807FAAE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x807FAAF8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807FAB00u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + AC_SPEED_X);
    R(3) = 0x80930000u;
    LFS(0, F_896);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    R(3) = gm_u8(R(31) + 840);
    R(0) = gm_u32(R(31) + 1156);
    F(1) = frsp(F(1));
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
    if (CR_BIT(ctx, 2)) {
        R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
        R(0) = R(0) + R(3);
        st16(base, (R(31) + AC_ANGLE_X), R(0));
    } else {
        R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
        R(0) = R(0) - R(3);
        st16(base, (R(31) + AC_ANGLE_X), R(0));
    }
}

/* 0x807FAB70: daGabonRock_c::initializeState_DropOut (its StateID's, sinit) */
static void gr_initializeState_DropOut(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(0, F_0_0125);
    STFS(R(3) + AC_ACCEL_F, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807FAB90: daGabonRock_c::finalizeState_DropOut (its StateID's, sinit) */
static void gr_finalizeState_DropOut(GM_CTX) {
    return;
}

/* 0x807FABA0: daGabonRock_c::executeState_DropOut (its StateID's, sinit) */
static void gr_executeState_DropOut(GM_CTX) {
    I2_FN(0x807FABA0u);
    NV_R(31, R(3));
    BL(0x807FABB8u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x807FABC0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807FABC8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = R(4) + 824;
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    R(0) = R(3) + 128;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x807FAC00: daGabonRock_c::dtor (vtable 0x8095C748 + 0x48) */
static void gr_dtor(GM_CTX) {
    I2_FN(0x807FAC00u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x5E4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x807FAC48u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x807FAC5Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x4ACu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x807FAC7Cu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x807FAC90u, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807FACA0u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1008;
    R(4) = -1;
    BL(0x807FACACu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x807FACB8u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x807FACC4u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807FACD4u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807FAD00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void gr_sinit(GM_CTX) {
    I2_FN(0x807FAD00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(29, GR_PROFILE);
    R(3) = R(29) + 464;
    NV_R(27, gm_u32(R(29) + 464));
    R(6) = R(29) + 476;
    R(5) = R(29) + 488;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, GR_BSS_8B48);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 752;
    R(10) = gm_u32(R(29) + 476);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 488);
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
    BL(0x807FAD84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, GR_DATA_CA58);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x80800000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) - 19664;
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
    BL(0x807FADECu, __register_global_object_8076D820);
    R(3) = R(29) + 500;
    R(6) = R(29) + 512;
    R(5) = R(29) + 524;
    NV_R(27, gm_u32(R(29) + 500));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 780;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 512);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 524);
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
    BL(0x807FAE4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 19664;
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
    BL(0x807FAEA8u, __register_global_object_8076D820);
    R(3) = R(29) + 536;
    R(6) = R(29) + 548;
    R(5) = R(29) + 560;
    NV_R(27, gm_u32(R(29) + 536));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 808;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 548);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 560);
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
    BL(0x807FAF08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 19664;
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
    BL(0x807FAF64u, __register_global_object_8076D820);
    R(3) = R(29) + 572;
    R(6) = R(29) + 584;
    R(5) = R(29) + 596;
    NV_R(27, gm_u32(R(29) + 572));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 836;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 584);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 596);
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
    BL(0x807FAFC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 19664;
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
    BL(0x807FB020u, __register_global_object_8076D820);
    R(3) = R(29) + 608;
    R(6) = R(29) + 620;
    R(5) = R(29) + 632;
    NV_R(27, gm_u32(R(29) + 608));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 872;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 620);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 632);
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
    BL(0x807FB080u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 19664;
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
    BL(0x807FB0DCu, __register_global_object_8076D820);
    R(3) = R(29) + 644;
    R(6) = R(29) + 656;
    R(5) = R(29) + 668;
    NV_R(27, gm_u32(R(29) + 644));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 908;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 656);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 668);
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
    BL(0x807FB13Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 19664;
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
    BL(0x807FB198u, __register_global_object_8076D820);
    R(3) = R(29) + 680;
    R(6) = R(29) + 692;
    R(5) = R(29) + 704;
    NV_R(27, gm_u32(R(29) + 680));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 936;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 692);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 704);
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
    BL(0x807FB1F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 19664;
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
    BL(0x807FB254u, __register_global_object_8076D820);
    R(3) = R(29) + 716;
    R(6) = R(29) + 728;
    R(5) = R(29) + 740;
    NV_R(27, gm_u32(R(29) + 716));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 968;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 728);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 740);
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
    BL(0x807FB2B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 19664;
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
    BL(0x807FB310u, __register_global_object_8076D820);
    R(11) = sp + 320;
}

/* 0x807FB4B0: the profile's build (AC_GEAR_GYRATION): new daGearGyration_c, its constructor inlined (the vtable 0x8095CB48) */
static void gg_build(GM_CTX) {
    I2_FN(0x807FB4B0u);
    R(3) = 3200;
    BL(0x807FB4C8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807FB4D8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = GG_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(3) = R(31) + 976;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(6) = 228;
        R(7) = 9;
        BL(0x807FB504u, __construct_array_802DC9A0);
        R(3) = R(31) + 3028;
        BL(0x807FB50Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 3056, R(0));
        R(3) = R(31) + 3060;
        BL(0x807FB51Cu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x807FB540: not read further (by use): calls gg_noop_fbea0 */
static void gg_fb540(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 8;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_8E6F0(ctx, base); return;
}

/* 0x807FB560: not read further (by use): calls gg_fbe20 */
static void gg_fb560(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 8;
    hle_fn_2_8E670(ctx, base); return;
}

/* 0x807FB570: not read further (by use): calls gg_fbda0 */
static void gg_fb570(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 8;
    hle_fn_2_8E5F0(ctx, base); return;
}

/* 0x807FB580: not read further (by use): calls gg_noop_fbea0 */
static void gg_fb580(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 7;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_8E6F0(ctx, base); return;
}

/* 0x807FB5A0: not read further (by use): calls gg_fbe20 */
static void gg_fb5a0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 7;
    hle_fn_2_8E670(ctx, base); return;
}

/* 0x807FB5B0: not read further (by use): calls gg_fbda0 */
static void gg_fb5b0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 7;
    hle_fn_2_8E5F0(ctx, base); return;
}

/* 0x807FB5C0: not read further (by use): calls gg_noop_fbea0 */
static void gg_fb5c0(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 6;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_8E6F0(ctx, base); return;
}

/* 0x807FB5E0: not read further (by use): calls gg_fbe20 */
static void gg_fb5e0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 6;
    hle_fn_2_8E670(ctx, base); return;
}

/* 0x807FB5F0: not read further (by use): calls gg_fbda0 */
static void gg_fb5f0(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 6;
    hle_fn_2_8E5F0(ctx, base); return;
}

/* 0x807FB600: not read further (by use): calls gg_noop_fbea0 */
static void gg_fb600(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 5;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_8E6F0(ctx, base); return;
}

/* 0x807FB620: not read further (by use): calls gg_fbe20 */
static void gg_fb620(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 5;
    hle_fn_2_8E670(ctx, base); return;
}

/* 0x807FB630: not read further (by use): calls gg_fbda0 */
static void gg_fb630(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 5;
    hle_fn_2_8E5F0(ctx, base); return;
}

/* 0x807FB640: not read further (by use): calls gg_noop_fbea0 */
static void gg_fb640(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 4;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_8E6F0(ctx, base); return;
}

/* 0x807FB660: not read further (by use): calls gg_fbe20 */
static void gg_fb660(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 4;
    hle_fn_2_8E670(ctx, base); return;
}

/* 0x807FB670: a member's virtual (its vtable 0x8095CAA0 + 0x2C) (by use) */
static void gg_mvtCAA0_2C(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 4;
    hle_fn_2_8E5F0(ctx, base); return;
}

/* 0x807FB680: a member's virtual (its vtable 0x8095CAA0 + 0x28) (by use) */
static void gg_mvtCAA0_28(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 3;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_8E6F0(ctx, base); return;
}

/* 0x807FB6A0: a member's virtual (its vtable 0x8095CAA0 + 0x24) (by use) */
static void gg_mvtCAA0_24(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 3;
    hle_fn_2_8E670(ctx, base); return;
}

/* 0x807FB6B0: a member's virtual (its vtable 0x8095CAA0 + 0x20) (by use) */
static void gg_mvtCAA0_20(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 3;
    hle_fn_2_8E5F0(ctx, base); return;
}

/* 0x807FB6C0: a member's virtual (its vtable 0x8095CAA0 + 0x1C) (by use) */
static void gg_mvtCAA0_1C(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 2;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_8E6F0(ctx, base); return;
}

/* 0x807FB6E0: a member's virtual (its vtable 0x8095CAA0 + 0x18) (by use) */
static void gg_mvtCAA0_18(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 2;
    hle_fn_2_8E670(ctx, base); return;
}

/* 0x807FB6F0: a member's virtual (its vtable 0x8095CAA0 + 0x14) (by use) */
static void gg_mvtCAA0_14(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 2;
    hle_fn_2_8E5F0(ctx, base); return;
}

/* 0x807FB700: a member's virtual (its vtable 0x8095CAA0 + 0x10) (by use) */
static void gg_mvtCAA0_10(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = 1;
    R(4) = R(7);
    R(5) = R(0);
    hle_fn_2_8E6F0(ctx, base); return;
}

/* 0x807FB720: a member's virtual (its vtable 0x8095CAA0 + 0xC) (by use) */
static void gg_mvtCAA0_C(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 1;
    hle_fn_2_8E670(ctx, base); return;
}

/* 0x807FB730: a member (vtable 0x8095CAA0)'s destructor (this, flags; vtable 0x8095CAA0) (by use) */
static void gg_mvtCAA0_dtor(GM_CTX) {
    R(5) = R(4);
    R(4) = R(3);
    R(3) = 1;
    hle_fn_2_8E5F0(ctx, base); return;
}

/* 0x807FB740: daGearGyration_c::create (vtable 0x8095CB48 + 0x8) */
static void gg_create(GM_CTX) {
    I2_FN(0x807FB740u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    R(10) = gm_u32(R(3) + FB_PARAM);
    NV_R(31, GG_RO_7278);
    R(4) = 0x43300000u;
    R(7) = rotl32(R(10), 26) & 0x3Cu;
    R(5) = rotl32(R(10), 12) & 0xFu;
    R(6) = R(31) + 40;
    LFS(5, R(31) + 48);
    LFS(6, R(6) + R(7));
    R(6) = R(31) + 32;
    R(6) = gm_u32(R(6) + R(7));
    R(9) = rotl32(R(10), 20) & 0x1u;
    FS(1, F(5) * F(6));
    LFS(4, R(31) + 52);
    LFS(0, R(31) + 60);
    R(8) = R(10) & 0xFFu;
    R(0) = gm_u8(R(3) + 911);
    R(7) = rotl32(R(10), 24) & 0xFu;
    FS(1, F(4) / F(1));
    gm_set_u32(sp + 84, R(5));
    { uint32_t ea_ = (R(31) + 88); FU(3) = ld64(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u32(sp + 80, R(4));
    NV_R(29, R(3));
    { uint32_t ea_ = sp + 80; FU(2) = ld64(base, ea_); }
    FS(5, F(5) * F(1));
    LFS(1, R(31) + 56);
    FS(2, F(2) - F(3));
    STFS(R(3) + 180, 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(9));
    FS(2, F(4) + F(2));
    gm_set_u32(R(3) + 3132, R(8));
    FS(1, F(1) * F(2));
    gm_set_u32(R(3) + 3128, R(7));
    gm_set_u32(R(3) + 3176, R(6));
    FS(1, F(5) * F(1));
    STFS(R(3) + 3148, 6);
    FU(0) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 88; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 92);
    st16(base, (R(3) + 3144), R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 64);
        STFS(R(3) + 180, 0);
    }
    R(4) = rotl32(R(10), 16) & 0xFu;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 92, R(4));
    { uint32_t ea_ = (R(31) + 88); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 88, R(0));
    LFS(1, R(31) + 48);
    { uint32_t ea_ = sp + 88; FU(2) = ld64(base, ea_); }
    LFS(0, R(3) + 180);
    FS(2, F(2) - F(3));
    FS(1, F(1) * F(2));
    FS(0, F(0) - F(1));
    STFS(R(3) + 180, 0);
    R(3) = R(29);
    BL(0x807FB85Cu, hle_fn_2_8E700);
    R(0) = gm_u32(R(29) + 3132);
    LFS(1, R(31) + 68);
    LFS(0, R(29) + 3148);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(28, F(1) * F(0));
    int skip_15 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_15 = 1;
    }
    int skip_16 = 0;
    if (!skip_15) {
        R(3) = R(29);
        BL(0x807FB87Cu, hle_fn_2_8E7C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = GG_SID_SEARCHID;
            ctx->ctr = R(12);
            { ctx->lr = 0x807FB8A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_16 = 1;
        }
        if (!skip_16) {
            R(3) = R(29);
            BL(0x807FB8B0u, hle_fn_2_8E850);
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = GG_SID_MOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x807FB8CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_16 = 1;
        }
    }
    if (!skip_16) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = GG_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807FB8ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = (int16_t)ld16(base, (R(29) + 3198));
    R(3) = 0x80430000u;
    st16(base, (R(29) + 260), R(0));
    R(0) = 0;
    LFS(0, R(29) + 172);
    R(4) = sp + 64;
    STFS(sp + 64, 0);
    R(3) = gm_u32(R(3) - 25280);
    LFS(0, R(29) + 176);
    STFS(sp + 68, 0);
    STFS(sp + 72, 28);
    gm_set_u32(sp + 76, R(0));
    BL(0x807FB920u, fn_80066890);
    LFS(1, R(31) + 72);
    gm_set_u32(R(29) + 3136, R(3));
    FU(3) = FU(28);
    FU(2) = FU(1);
    R(9) = gm_u8(R(29) + 911);
    R(4) = R(29);
    R(3) = R(29) + 976;
    R(5) = FN_GG_FBD30;
    R(6) = 0;
    R(7) = 0;
    R(8) = 1;
    BL(0x807FB954u, hle_fn_8007FB80);
    R(0) = gm_u32(R(29) + 1184);
    R(3) = R(29) + 976;
    R(0) = R(0) | 0x800000u;
    gm_set_u32(R(29) + 1184, R(0));
    BL(0x807FB968u, hle_entry__9dBg_ctr_cFv);
    LFS(0, R(31) + 72);
    NV_R(30, 1);
    STFS(R(29) + 208, 0);
    LFS(4, R(31) + 52);
    STFS(R(29) + 212, 0);
    LFS(1, R(31) + 56);
    STFS(R(29) + 216, 0);
    FS(2, F(1) + F(28));
    LFS(0, R(31) + 84);
    LFS(3, R(31) + 76);
    FS(0, F(28) - F(0));
    LFS(1, R(31) + 80);
    STFS(sp + 48, 4);
    STFS(sp + 52, 4);
    STFS(sp + 56, 4);
    R(0) = gm_u32(R(29) + 3176);
    STFS(sp + 40, 3);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(sp + 44, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    if (CR_BIT(ctx, 1)) {
        F(31) = frsp(F(2));
        R(3) = R(31) + 12;
        F(30) = frsp(F(3));
        R(4) = GG_DATA_CA9C;
        F(29) = frsp(F(0));
        F(28) = frsp(F(1));
        NV_R(28, R(4) + 12);
        NV_R(27, R(29) + 1204);
        NV_R(26, R(3) + 2);
        NV_R(25, R(29) + 2);
        NV_R(24, R(29) + 3182);
        NV_R(23, R(29) + 228);
        NV_R(31, sp + 48);
        for (;;) {
            R(0) = gm_u32(R(29) + 3176);
            if (CMPS(R(30), R(0)) >= 0) break;
            GM_LOOP();
            STFS(sp + 24, 30);
            R(3) = R(27);
            R(7) = gm_u32(R(28) + 0);
            R(4) = R(29);
            STFS(sp + 28, 31);
            R(5) = sp + 24;
            R(8) = gm_u32(R(28) + 4);
            R(6) = sp + 16;
            STFS(sp + 16, 28);
            R(10) = 1;
            R(9) = gm_u32(R(28) + 8);
            STFS(sp + 20, 29);
            R(0) = gm_u8(R(29) + 911);
            gm_set_u32(sp + 8, R(0));
            gm_set_u32(sp + 12, R(31));
            BL(0x807FBA3Cu, hle_fn_8007FAD0);
            R(5) = (int16_t)ld16(base, (R(29) + 3198));
            R(3) = R(27);
            R(0) = (int16_t)ld16(base, (R(26) + 0));
            R(4) = R(24);
            R(0) = R(5) + R(0);
            st16(base, (R(25) + 3180), R(0));
            BL(0x807FBA58u, hle_setPtrToRotation__7PhysicsFPs);
            R(0) = gm_u32(R(23) + 1184);
            R(3) = R(27);
            R(0) = R(0) | 0x800000u;
            gm_set_u32(R(23) + 1184, R(0));
            BL(0x807FBA6Cu, hle_entry__9dBg_ctr_cFv);
            NV_R(28, R(28) + 12);
            NV_R(27, R(27) + 228);
            NV_R(26, R(26) + 2);
            NV_R(25, R(25) + 2);
            NV_R(24, R(24) + 2);
            NV_R(23, R(23) + 228);
            NV_R(30, R(30) + 1);
        }
    }
    { uint32_t ea_ = (uint32_t)sp + 200; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 192; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 184; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 176; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 168; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 160; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 152; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 144; ctx->f[28].u = ld64(base, ea_); }
    R(11) = sp + 144;
}

/* 0x807FBAD0: daGearGyration_c::execute (vtable 0x8095CB48 + 0x20) */
static void gg_execute(GM_CTX) {
    I2_FN(0x807FBAD0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807FBB08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x807FBB10u, hle_fn_2_8E8F0);
    NV_R(31, R(29) + 976);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + 3176);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x807FBB24u, hle_calc__9dBg_ctr_cFv);
        NV_R(31, R(31) + 228);
        NV_R(30, R(30) + 1);
    }
    R(0) = gm_u32(R(29) + 3140);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80930000u;
        NV_R(31, R(29));
        LFS(31, F_0_72C0);
        NV_R(30, 0);
        for (;;) {
            LFS(0, R(31) + 3152);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x807FBB68u, hle_getPlayer__9daPyMng_cFi);
                LFS(1, R(31) + 3152);
                BL(0x807FBB70u, hle_modifyPlayerPropertiesWithRollingObject);
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x807FBB8Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x807FBBC0: daGearGyration_c::draw (vtable 0x8095CB48 + 0x2C) */
static void gg_draw(GM_CTX) {
    I2_FN(0x807FBBC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(0, F_1_72AC);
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
    BL(0x807FBC20u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807FBC34u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807FBC48u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807FBC5Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 3060;
    R(4) = R(31) + 124;
    BL(0x807FBC68u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 3060;
    R(4) = sp + 28;
    BL(0x807FBC74u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 3060;
    R(4) = 0;
    BL(0x807FBC80u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 3060);
    R(3) = R(31) + 3060;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FBC94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x807FBCB0: daGearGyration_c::doDelete (vtable 0x8095CB48 + 0x14) */
static void gg_doDelete(GM_CTX) {
    I2_FN(0x807FBCB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 976);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 3176);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x807FBCE0u, hle_release__9dBg_ctr_cFv);
        NV_R(31, R(31) + 228);
        NV_R(30, R(30) + 1);
    }
    R(4) = gm_u32(R(29) + 3136);
    if (CMPS(R(4), -1) != 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25280);
        BL(0x807FBD0Cu, fn_80066860);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807FBD30: not read further (by use): no calls */
static void gg_fbd30(GM_CTX) {
    I2_FN(0x807FBD30u);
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
    { ctx->lr = 0x807FBD6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(4) = 1;
    R(0) = (int8_t)R(0);
    R(3) = R(31) + R(0);
    gm_set_u8(R(3) + 3168, (uint8_t)R(4));
}

/* 0x807FBDA0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed */
static void gg_fbda0(GM_CTX) {
    I2_FN(0x807FBDA0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(0) = ((int32_t)R(3) * 228);
    R(3) = 0x80930000u;
    LFS(0, F_0_72C0);
    R(3) = R(4) + R(0);
    LFS(3, R(3) + 1140);
    LFS(1, R(3) + 1148);
    LFS(2, R(3) + 1136);
    FS(3, F(3) - F(1));
    LFS(1, R(3) + 1144);
    FS(1, F(2) - F(1));
    STFS(sp + 12, 3);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(sp + 8, 1);
    if (CR_BIT(ctx, 1)) {
        R(3) = R(5);
        R(5) = 1;
        BL(0x807FBE04u, hle_HurtMarioBecauseOfBeingSquashed);
    }
}

/* 0x807FBE20: not read further (by use): calls HurtMarioBecauseOfBeingSquashed */
static void gg_fbe20(GM_CTX) {
    I2_FN(0x807FBE20u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(0) = ((int32_t)R(3) * 228);
    R(3) = 0x80930000u;
    LFS(0, F_0_72C0);
    R(3) = R(4) + R(0);
    LFS(3, R(3) + 1140);
    LFS(1, R(3) + 1148);
    LFS(2, R(3) + 1136);
    FS(3, F(3) - F(1));
    LFS(1, R(3) + 1144);
    FS(1, F(2) - F(1));
    STFS(sp + 12, 3);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(sp + 8, 1);
    if (CR_BIT(ctx, 0)) {
        R(3) = R(5);
        R(5) = 2;
        BL(0x807FBE84u, hle_HurtMarioBecauseOfBeingSquashed);
    }
}

/* 0x807FBEA0: (empty; no StateID or vtable here refers to it) (by use) */
static void gg_noop_fbea0(GM_CTX) {
    return;
}

/* 0x807FBEB0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv; fields + 3128 (by use) */
static void gg_createModel_beb0(GM_CTX) {
    I2_FN(0x807FBEB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, GG_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 3028;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807FBEECu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 152;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 172;
    R(3) = R(3) + 4;
    BL(0x807FBF04u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 3128);
    R(4) = R(31) + 144;
    gm_set_u32(R(30) + 3056, R(3));
    R(3) = R(30) + 3056;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x807FBF20u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 3060;
    R(4) = sp + 8;
    R(5) = R(30) + 3028;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807FBF40u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 3060;
    BL(0x807FBF48u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 3028;
    BL(0x807FBF50u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807FBF70: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 3132 */
static void gg_fbf70(GM_CTX) {
    I2_FN(0x807FBF70u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 419;
        BL(0x807FBFACu, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(31) + 3132);
        R(0) = gm_u8(R(3) + 924);
        if (CMPU(R(4), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 420;
        BL(0x807FBFDCu, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(31) + 3132);
        R(0) = gm_u8(R(3) + 994);
        if (CMPU(R(4), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x807FC000: not read further (by use): no calls; fields + 3198 */
static void gg_fc000(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 3124, R(0));
    R(0) = (int16_t)ld16(base, (R(4) + 260));
    st16(base, (R(3) + 3198), R(0));
}

/* 0x807FC020: not read further (by use): calls search__7fBase_cFUi; fields + 260, + 3124, + 3176 */
static void gg_fc020(GM_CTX) {
    I2_FN(0x807FC020u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 3124);
    BL(0x807FC03Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(5) = (int16_t)ld16(base, (R(3) + 260));
        R(3) = GG_RO_7284;
        st16(base, (R(31) + AC_ANGLE_Z), R(5));
        R(3) = R(3) + 2;
        R(4) = R(31) + 2;
        R(6) = 1;
        for (;;) {
            R(0) = gm_u32(R(31) + 3176);
            if (CMPS(R(6), R(0)) >= 0) break;
            GM_LOOP();
            R(0) = (int16_t)ld16(base, (R(3) + 0));
            R(3) = R(3) + 2;
            R(6) = R(6) + 1;
            R(0) = R(5) + R(0);
            st16(base, (R(4) + 3180), R(0));
            R(4) = R(4) + 2;
        }
    }
}

/* 0x807FC0A0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 840, + 3144, + 3148, + 3168, + 3169, + 3170, + 3171 */
static void gg_fc0a0(GM_CTX) {
    I2_FN(0x807FC0A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    R(4) = GG_RO_7278;
    R(0) = 0;
    LFS(0, R(4) + 72);
    NV_R(29, R(27));
    gm_set_u32(R(3) + 3140, R(0));
    NV_R(30, sp + 8);
    LFS(29, R(4) + 68);
    NV_R(28, 0);
    STFS(R(3) + 3152, 0);
    NV_R(31, 1);
    LFS(30, R(4) + 96);
    STFS(R(3) + 3156, 0);
    LFS(31, R(4) + 100);
    STFS(R(3) + 3160, 0);
    STFS(R(3) + 3164, 0);
    for (;;) {
        R(3) = R(27) + R(28);
        R(0) = gm_u8(R(3) + 3172);
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = gm_u8(R(3) + 3168);
            if (CMPS(R(0), 0) == 0) {
                LFS(0, R(27) + 3148);
                R(0) = (int16_t)ld16(base, (R(27) + 3144));
                st16(base, sp + 8, R(0));
                FS(28, F(29) * F(0));
                { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(30) * F(0));
                BL(0x807FC150u, hle_SinFIdx__Q24nw4r4mathFf);
                R(0) = gm_u8(R(27) + 840);
                FS(0, F(28) * F(1));
                if (CMPS(R(0), 0) == 0) {
                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                }
                FS(0, F(31) * F(0));
                STFS(R(29) + 3152, 0);
                gm_set_u32(R(27) + 3140, R(31));
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(6) = gm_u8(R(27) + 3168);
    R(5) = 0;
    R(4) = gm_u8(R(27) + 3169);
    R(3) = gm_u8(R(27) + 3170);
    R(0) = gm_u8(R(27) + 3171);
    gm_set_u8(R(27) + 3172, (uint8_t)R(6));
    gm_set_u8(R(27) + 3168, (uint8_t)R(5));
    gm_set_u8(R(27) + 3173, (uint8_t)R(4));
    gm_set_u8(R(27) + 3169, (uint8_t)R(5));
    gm_set_u8(R(27) + 3174, (uint8_t)R(3));
    gm_set_u8(R(27) + 3170, (uint8_t)R(5));
    gm_set_u8(R(27) + 3175, (uint8_t)R(0));
    gm_set_u8(R(27) + 3171, (uint8_t)R(5));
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

/* 0x807FC1F0: daGearGyration_c::initializeState_SearchID (its StateID's, sinit) */
static void gg_initializeState_SearchID(GM_CTX) {
    return;
}

/* 0x807FC200: daGearGyration_c::finalizeState_SearchID (its StateID's, sinit) */
static void gg_finalizeState_SearchID(GM_CTX) {
    return;
}

/* 0x807FC210: daGearGyration_c::executeState_SearchID (its StateID's, sinit) */
static void gg_executeState_SearchID(GM_CTX) {
    I2_FN(0x807FC210u);
    NV_R(31, R(3));
    BL(0x807FC228u, hle_fn_2_8E7C0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x807FC23Cu, hle_fn_2_8E850);
        R(0) = (int16_t)ld16(base, (R(31) + 3198));
        R(3) = GG_RO_7284;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
        R(4) = R(3) + 2;
        R(5) = R(31) + 2;
        R(6) = 1;
        for (;;) {
            R(0) = gm_u32(R(31) + 3176);
            if (CMPS(R(6), R(0)) >= 0) break;
            GM_LOOP();
            R(0) = (int16_t)ld16(base, (R(4) + 0));
            R(4) = R(4) + 2;
            R(3) = (int16_t)ld16(base, (R(31) + 3198));
            R(6) = R(6) + 1;
            R(0) = R(3) + R(0);
            st16(base, (R(5) + 3180), R(0));
            R(5) = R(5) + 2;
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = GG_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807FC2A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807FC2C0: daGearGyration_c::initializeState_Move (its StateID's, sinit) */
static void gg_initializeState_Move(GM_CTX) {
    return;
}

/* 0x807FC2D0: daGearGyration_c::finalizeState_Move (its StateID's, sinit) */
static void gg_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807FC2E0: daGearGyration_c::executeState_Move (its StateID's, sinit) */
static void gg_executeState_Move(GM_CTX) {
    R(0) = gm_u32(R(3) + 3132);
    if (CMPS(R(0), 0) != 0) {
        hle_fn_2_8E870(ctx, base); return;
    }
    R(0) = gm_u8(R(3) + 840);
    if (CMPS(R(0), 0) != 0) {
        R(4) = (int16_t)ld16(base, (R(3) + 3144));
        R(5) = R(3) + 2;
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        R(6) = 1;
        R(0) = R(0) - R(4);
        st16(base, (R(3) + 260), R(0));
        for (;;) {
            R(0) = gm_u32(R(3) + 3176);
            if (CMPS(R(6), R(0)) >= 0) break;
            GM_LOOP();
            R(4) = (int16_t)ld16(base, (R(3) + 3144));
            R(6) = R(6) + 1;
            R(0) = (int16_t)ld16(base, (R(5) + 3180));
            R(0) = R(0) - R(4);
            st16(base, (R(5) + 3180), R(0));
            R(5) = R(5) + 2;
        }
        return;
    }
    R(4) = (int16_t)ld16(base, (R(3) + 260));
    R(5) = R(3) + 2;
    R(0) = (int16_t)ld16(base, (R(3) + 3144));
    R(6) = 1;
    R(0) = R(4) + R(0);
    st16(base, (R(3) + 260), R(0));
    for (;;) {
        R(0) = gm_u32(R(3) + 3176);
        if (CMPS(R(6), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = (int16_t)ld16(base, (R(5) + 3180));
        R(6) = R(6) + 1;
        R(0) = (int16_t)ld16(base, (R(3) + 3144));
        R(0) = R(4) + R(0);
        st16(base, (R(5) + 3180), R(0));
        R(5) = R(5) + 2;
    }
}

/* 0x807FC390: daGearGyration_c::dtor (vtable 0x8095CB48 + 0x48) */
static void gg_dtor(GM_CTX) {
    I2_FN(0x807FC390u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 3060;
        BL(0x807FC3C0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 3028;
        R(4) = -1;
        BL(0x807FC3CCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30) + 976;
        R(4) = DBG_CTR_C___DT;
        R(5) = 228;
        R(6) = 9;
        BL(0x807FC3E4u, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807FC3F0u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807FC400u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807FC420: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void gg_sinit(GM_CTX) {
    I2_FN(0x807FC420u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, GG_PROFILE);
    R(3) = R(29) + 408;
    NV_R(27, gm_u32(R(29) + 408));
    R(6) = R(29) + 420;
    R(5) = R(29) + 432;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, GG_BSS_8D48);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 480;
    R(10) = gm_u32(R(29) + 420);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 432);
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
    BL(0x807FC4A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, GG_DATA_CCB4);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80800000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 14880;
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
    BL(0x807FC50Cu, __register_global_object_8076D820);
    R(3) = R(29) + 444;
    R(6) = R(29) + 456;
    R(5) = R(29) + 468;
    NV_R(27, gm_u32(R(29) + 444));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 516;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 456);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 468);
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
    BL(0x807FC56Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 14880;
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
    BL(0x807FC5C8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x807FC760: the profile's build (AC_GROUPID): new daGroupid_c, its constructor inlined (the vtable 0x8095CCF4) */
static void gro_build(GM_CTX) {
    I2_FN(0x807FC760u);
    R(3) = 920;
    BL(0x807FC778u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807FC788u, hle___ct__13dStageActor_cFv);
        R(3) = GRO_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807FC7B0: daGroupid_c::create (vtable 0x8095CCF4 + 0x8) */
static void gro_create(GM_CTX) {
    I2_FN(0x807FC7B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(30, 0x80430000u);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = rotl32(R(0), 8) & 0xFFu;
    gm_set_u32(R(3) + 916, R(4));
    R(5) = gm_u32(R(5) - 24120);
    R(3) = gm_u32(ACTORGROUPIDMNG_P);
    R(5) = gm_u8(R(5) + 4622);
    BL(0x807FC7F4u, fn_80066220);
    NV_R(29, 0);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(3) = gm_u32(R(30) - 25296);
        R(4) = R(29);
        R(5) = sp + 8;
        BL(0x807FC80Cu, fn_80066330);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(5) = gm_u32(sp + 8);
            R(3) = R(28);
            R(6) = gm_u32(R(31) - 25272);
            R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
            R(5) = R(6) + R(5);
            R(6) = R(6) + R(0);
            R(5) = R(5) + 2016;
            R(6) = R(6) + 16;
            BL(0x807FC83Cu, hle_fn_2_8F100);
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), 32) < 0) { GM_LOOP(); continue; }
        }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
}

/* 0x807FC870: daGroupid_c::execute (vtable 0x8095CCF4 + 0x20) */
static void gro_execute(GM_CTX) {
    I2_FN(0x807FC870u);
    R(4) = 0;
    BL(0x807FC884u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x807FC8A0: daGroupid_c::doDelete (vtable 0x8095CCF4 + 0x14) */
static void gro_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807FC8B0: not read further (by use): calls dProf_getName__FUs, fn_80068D70, fn_80068CE0, fn_80068C50, fn_80068BC0, __shl2i .. */
static void gro_fc8b0(GM_CTX) {
    I2_FN(0x807FC8B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(0) = ld16(base, (R(4) + 0));
    R(8) = 0x43300000u;
    gm_set_u32(sp + 24, R(8));
    R(0) = ((int32_t)R(0) * 40);
    NV_R(26, R(3));
    R(7) = DACTORDATA_C_L_ACTOR_DATA_TBL;
    gm_set_u32(sp + 32, R(8));
    NV_R(27, R(4));
    NV_R(31, ld16(base, (R(7) + R(0))));
    NV_R(30, R(7) + R(0));
    NV_R(28, R(5));
    NV_R(29, R(6));
    R(3) = R(31);
    BL(0x807FC900u, hle_dProf_getName__FUs);
    R(0) = gm_u8(R(28) + 0);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(11) = sp + 80;
        return;
    }
    R(0) = ld16(base, (R(30) + 36));
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    int skip_17 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_17 = 1;
    }
    int skip_18 = 0;
    if (!skip_17) {
        R(0) = gm_u8(R(27) + 13);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25272);
            BL(0x807FC930u, hle_fn_80068D70);
            skip_18 = 1;
        }
        if (!skip_18) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25272);
            BL(0x807FC940u, hle_fn_80068CE0);
            skip_18 = 1;
        }
    }
    if (!skip_18) {
        R(0) = gm_u8(R(27) + 13);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25272);
            BL(0x807FC95Cu, hle_fn_80068C50);
            skip_18 = 1;
        }
        if (!skip_18) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25272);
            BL(0x807FC96Cu, hle_fn_80068BC0);
        }
    }
    R(7) = gm_u32(R(30) + 8);
    R(4) = 0x80930000u;
    R(5) = ld16(base, (R(27) + 4));
    NV_R(24, 0x80430000u);
    R(3) = ld16(base, (R(27) + 2));
    R(6) = 0x80430000u;
    R(0) = gm_u32(R(30) + 4);
    R(5) = R(5) - R(7);
    R(5) = (uint32_t)-(int32_t)R(5);
    { uint32_t ea_ = (R(4) + 29416); FU(2) = ld64(base, ea_); }
    R(0) = R(3) + R(0);
    STFS(sp + 16, 1);
    R(4) = R(5) ^ 0x80000000u;
    R(3) = R(6) - 25320;
    gm_set_u32(sp + 28, R(4));
    R(0) = R(0) ^ 0x80000000u;
    NV_R(25, R(24) - 25312);
    R(4) = 0x80430000u;
    gm_set_u32(sp + 36, R(0));
    R(0) = 0;
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) - F(2));
    STFS(sp + 12, 1);
    STFS(sp + 8, 0);
    R(5) = ld16(base, (R(27) + 6));
    st16(base, (R(6) - 25320), R(5));
    R(5) = gm_u8(R(27) + 13);
    R(3) = gm_u8(R(3) + 1);
    gm_set_u8(R(4) - 25304, (uint8_t)R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(23, gm_u8(R(6) - 25320));
    gm_set_u32(R(25) + 4, R(0));
    gm_set_u32(R(24) - 25312, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(3) - 1;
        R(4) = 1;
        R(3) = 0;
        BL(0x807FCA0Cu, hle___shl2i);
        gm_set_u32(R(25) + 4, R(4));
        gm_set_u32(R(24) - 25312, R(3));
    }
    if (CMPS(R(23), 0) != 0) {
        R(5) = R(23) - 1;
        R(4) = 1;
        R(3) = 0;
        BL(0x807FCA2Cu, hle___shl2i);
        R(6) = 0x80430000u;
        R(5) = R(6) - 25312;
        gm_set_u32(D_80429D20, R(3));
        gm_set_u32(R(5) + 4, R(4));
    }
    R(5) = gm_u32(R(27) + 8);
    R(3) = R(31);
    R(8) = gm_u8(R(27) + 13);
    R(4) = R(26);
    R(6) = sp + 8;
    R(7) = 0;
    BL(0x807FCA58u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(5) = 0x80930000u;
        R(6) = gm_u32(SCSTAGE_P);
        R(4) = 0x80930000u;
        R(8) = 0x80430000u;
        R(7) = 0x80430000u;
        R(0) = gm_u8(R(6) + 4623);
        R(6) = R(7) - 25312;
        gm_set_u8(R(3) + 841, (uint8_t)R(0));
        LFS(0, F_512);
        gm_set_u32(R(3) + 844, R(28));
        { uint32_t ea_ = (R(5) + 29416); FU(2) = ld64(base, ea_); }
        gm_set_u32(R(3) + 848, R(29));
        R(0) = ld16(base, (R(8) - 25320));
        st16(base, (R(3) + 852), R(0));
        R(0) = gm_u32(R(7) - 25312);
        R(4) = gm_u32(R(6) + 4);
        gm_set_u32(R(3) + 860, R(4));
        gm_set_u32(R(3) + 856, R(0));
        R(0) = ld16(base, (R(30) + 36));
        st16(base, (R(3) + 868), R(0));
        R(0) = gm_u32(R(30) + 20);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        FS(3, F(1) - F(2));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(3) = FU(0);
        }
        R(0) = gm_u32(R(30) + 24);
        R(5) = 0x80930000u;
        R(4) = 0x80930000u;
        { uint32_t ea_ = (R(5) + 29416); FU(2) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        LFS(0, R(4) + 29408);
        { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
        FS(2, F(1) - F(2));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
        R(4) = 0x80930000u;
        LFS(0, F_2_72E4);
        FS(1, F(0) * F(3));
        FS(0, F(0) * F(2));
        STFS(R(3) + 792, 1);
        STFS(R(3) + 796, 0);
        R(0) = gm_u8(R(28) + 0);
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(28) + 0, (uint8_t)R(0));
    }
    R(11) = sp + 80;
}

/* 0x807FCB40: daGroupid_c::draw (vtable 0x8095CCF4 + 0x2C) */
static void gro_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x807FCB50: daGroupid_c::dtor (vtable 0x8095CCF4 + 0x48) */
static void gro_dtor(GM_CTX) {
    I2_FN(0x807FCB50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807FCB7Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807FCB8Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807FCBB0: the profile's build (HAMMER): new daHammer_c, its constructor inlined (the vtable 0x8095CDF8) */
static void ha_build(GM_CTX) {
    I2_FN(0x807FCBB0u);
    R(3) = 1112;
    BL(0x807FCBCCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807FCBDCu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = D_803017D0;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807FCBF0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1028;
        gm_set_u32(R(30) + 1012, R(31));
        R(4) = HA_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        gm_set_u32(R(30) + 1024, R(31));
        BL(0x807FCC14u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1056, R(31));
        st16(base, (R(30) + 1064), R(31));
        gm_set_u32(R(30) + 1104, R(31));
    }
    R(3) = R(30);
}

/* 0x807FCC40: not read further (by use): calls ActivePhysics_InitWithStruct; fields + 4, + 256, + 258, + 260, + 916, + 1096 */
static void ha_fcc40(GM_CTX) {
    I2_FN(0x807FCC40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x90000u;
    R(11) = 0;
    R(0) = 0x43300000u;
    R(6) = R(4) - 32256;
    R(12) = -8192;
    NV_R(31, HA_RO_72F0);
    R(8) = 3;
    R(9) = R(31) + 0;
    { uint32_t ea_ = (R(31) + 72); FU(2) = ld64(base, ea_); }
    R(4) = R(31) + 36;
    NV_R(30, R(3));
    LFS(7, R(31) + 52);
    R(7) = 79;
    LFS(8, R(31) + 48);
    NV_R(29, gm_u32(R(3) + 4));
    LFS(3, R(31) + 0);
    R(10) = rotl32(R(29), 16) & 0xFFu;
    NV_R(28, R(29) & 0x1u);
    R(5) = R(10) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(5));
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(5));
    FS(0, F(0) - F(2));
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 28, R(5));
    FS(6, F(7) / F(0));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    R(5) = rotl32(R(29), 1) & 0x2u;
    gm_set_u32(sp + 24, R(0));
    NV_R(29, (int16_t)ld16(base, (R(4) + R(5))));
    R(4) = R(30);
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    R(0) = gm_u32(R(9) + 32);
    R(5) = R(3) + 1068;
    FS(4, F(0) - F(2));
    LFS(2, R(9) + 4);
    FS(5, F(7) / F(1));
    LFS(1, R(9) + 8);
    LFS(0, R(9) + 12);
    gm_set_u8(R(3) + 840, (uint8_t)R(28));
    st16(base, (R(3) + 256), R(12));
    st16(base, (R(3) + 258), R(29));
    FS(4, F(7) / F(4));
    st16(base, (R(3) + 260), R(11));
    STFS(R(3) + 220, 8);
    STFS(R(3) + 224, 8);
    STFS(R(3) + 228, 8);
    gm_set_u32(R(3) + 1052, R(10));
    STFS(R(3) + 1040, 6);
    STFS(R(3) + 1044, 5);
    STFS(R(3) + 1048, 4);
    gm_set_u32(R(3) + 1060, R(11));
    STFS(R(3) + 1068, 3);
    STFS(R(3) + 1072, 2);
    STFS(R(3) + 1076, 1);
    STFS(R(3) + 1080, 0);
    gm_set_u8(R(3) + 1084, (uint8_t)R(8));
    gm_set_u8(R(3) + 1085, (uint8_t)R(11));
    gm_set_u32(R(3) + 1088, R(7));
    gm_set_u32(R(3) + 1092, R(6));
    st16(base, (R(3) + 1096), R(11));
    gm_set_u32(R(3) + 1100, R(0));
    R(3) = R(3) + 328;
    BL(0x807FCD68u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(31) + 44);
    R(0) = 1;
    LFS(2, R(31) + 56);
    LFS(1, R(31) + 60);
    R(3) = R(30) + 916;
    LFS(0, R(31) + 64);
    R(4) = HA_SID_WAIT;
    STFS(R(30) + 208, 3);
    STFS(R(30) + 212, 2);
    STFS(R(30) + 216, 3);
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 3);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FCDB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807FCDE0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BD0 (by use) */
static void ha_createModel_cde0(GM_CTX) {
    I2_FN(0x807FCDE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, HA_PROFILE);
    NV_R(30, R(3));
    R(5) = R(31) + 12;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(31) + 28;
    R(3) = R(6) + 4;
    BL(0x807FCE18u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1024, R(3));
    R(3) = R(30) + 1024;
    R(4) = R(31) + 36;
    BL(0x807FCE28u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1028;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807FCE48u, hle_fn_8016A3A0);
    R(3) = R(30) + 1028;
    BL(0x807FCE50u, hle_sub_80064BD0);
}

/* 0x807FCE70: daHammer_c::draw (vtable 0x8095CDF8 + 0x2C) */
static void ha_draw(GM_CTX) {
    I2_FN(0x807FCE70u);
    { uint32_t ea_ = R(3) + 1028; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FCE8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807FCEA0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, PSMTXConcat_801C0540, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1064 (by use) */
static void ha_calcModel_cea0(GM_CTX) {
    I2_FN(0x807FCEA0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 24;
    NV_R(31, HA_RO_72F0);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 24, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 26, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 32;
    st16(base, sp + 28, R(0));
    BL(0x807FCF00u, hle_fn_80064AF0);
    LFS(3, sp + 40);
    R(3) = R(30) + 124;
    LFS(2, sp + 36);
    LFS(1, sp + 32);
    BL(0x807FCF14u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 26);
    R(3) = R(30) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x807FCF28u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 44);
    R(3) = sp + 96;
    LFS(2, R(31) + 80);
    FU(3) = FU(1);
    BL(0x807FCF3Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 96;
    R(5) = R(3);
    BL(0x807FCF4Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807FCF60u, hle_applyRotationX__4mMtxFPs);
    R(0) = (int16_t)ld16(base, (R(30) + 1064));
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807FCF74u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 44);
    R(3) = sp + 48;
    LFS(2, R(31) + 84);
    FU(3) = FU(1);
    BL(0x807FCF88u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 48;
    R(5) = R(3);
    BL(0x807FCF98u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 28);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807FCFACu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1028;
    R(4) = R(30) + 124;
    BL(0x807FCFB8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1028;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x807FCFC4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1028;
    R(4) = 0;
    BL(0x807FCFD0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x807FCFF0: not read further (by use): no calls; fields + 176 */
static void ha_fcff0(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80930000u;
    R(5) = gm_u32(R(5) - 25088);
    LFS(1, F_32);
    LFS(2, R(5) + 60);
    LFS(3, R(5) + 68);
    LFS(0, R(3) + AC_POS_Y);
    FS(2, F(2) - F(3));
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x807FD030: not read further (by use): no calls; fields + 256, + 258, + 260, + 840, + 1064 */
static void ha_fd030(GM_CTX) {
    R(5) = gm_u8(R(3) + 840);
    R(9) = HA_RO_72F0;
    LFS(2, R(4) + 232);
    LFS(0, R(9) + 104);
    R(7) = 0;
    LFS(1, R(9) + 116);
    R(8) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    FS(2, F(0) * F(2));
    R(4) = R(9) + 88;
    LFS(0, R(4) + R(8));
    R(0) = -8192;
    LFS(5, R(9) + 108);
    R(6) = R(9) + 96;
    FS(6, F(2) + F(0));
    LFS(4, R(9) + 44);
    LFS(3, R(9) + 112);
    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(4) = R(9) + 36;
    LFS(2, R(6) + R(8));
    LFS(0, R(9) + 120);
    R(4) = (int16_t)ld16(base, (R(4) + R(5)));
    STFS(R(3) + AC_SPEED_X, 6);
    STFS(R(3) + AC_SPEED_Y, 5);
    STFS(R(3) + AC_SPEED_Z, 4);
    gm_set_u32(R(3) + 1060, R(7));
    STFS(R(3) + AC_ACCEL_Y, 3);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_MAX_FALL_SPEED, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + AC_ACCEL_F, 0);
    st16(base, (R(3) + 1064), R(7));
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    st16(base, (R(3) + AC_ANGLE_Y), R(4));
    st16(base, (R(3) + AC_ANGLE_Z), R(7));
}

/* 0x807FD0C0: daHammer_c::initializeState_Wait (its StateID's, sinit) */
static void ha_initializeState_Wait(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(0, F_0_731C);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x807FD0E0: daHammer_c::finalizeState_Wait (its StateID's, sinit) */
static void ha_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807FD0F0: daHammer_c::executeState_Wait (its StateID's, sinit) */
static void ha_executeState_Wait(GM_CTX) {
    I2_FN(0x807FD0F0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1052);
    if (CMPS(R(4), 0) > 0) {
        LFS(1, R(3) + 220);
        R(0) = R(4) - 1;
        LFS(0, R(3) + 1040);
        LFS(3, R(3) + 224);
        FS(4, F(1) + F(0));
        LFS(2, R(3) + 1044);
        LFS(1, R(3) + 228);
        LFS(0, R(3) + 1048);
        FS(2, F(3) + F(2));
        gm_set_u32(R(3) + 1052, R(0));
        FS(0, F(1) + F(0));
        STFS(R(3) + 220, 4);
        STFS(R(3) + 224, 2);
        STFS(R(3) + 228, 0);
    } else {
        R(4) = 0x80930000u;
        LFS(0, F_1_736C);
        STFS(R(3) + 220, 0);
        STFS(R(3) + 224, 0);
        STFS(R(3) + 228, 0);
    }
    R(3) = gm_u32(R(3) + 1104);
    BL(0x807FD168u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807FD18Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358004;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807FD1A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 1056);
                if (CMPS(R(0), 0) != 0) {
                    R(12) = gm_u32(R(31) + 916);
                    R(3) = R(31) + 916;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = HA_SID_MOVE;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807FD1E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(31) + 916);
                    R(3) = R(31) + 916;
                    R(12) = gm_u32(R(12) + 28);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807FD1FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                return;
            }
        }
    }
    R(3) = R(31);
    BL(0x807FD1BCu, hle_Delete__7fBase_cFv);
}

/* 0x807FD210: daHammer_c::initializeState_Move (its StateID's, sinit) */
static void ha_initializeState_Move(GM_CTX) {
    I2_FN(0x807FD210u);
    NV_R(31, HA_RO_72F0);
    R(4) = R(31) + 128;
    LFS(2, R(31) + 44);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(3, R(31) + 136);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(31) + 84);
    LFS(4, R(4) + R(0));
    LFS(0, R(31) + 140);
    STFS(R(3) + AC_SPEED_X, 4);
    STFS(R(3) + AC_SPEED_Y, 3);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + 252, 2);
    STFS(R(3) + AC_ACCEL_Y, 0);
    R(3) = R(3) + 328;
    BL(0x807FD274u, hle_ActivePhysics_AddToList);
    R(3) = gm_u32(R(30) + 1104);
    BL(0x807FD27Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(31) + 144);
        LFS(1, R(3) + 196);
        LFS(0, R(30) + AC_SPEED_X);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(0) = 0;
    st16(base, (R(30) + 1064), R(0));
}

/* 0x807FD2C0: daHammer_c::finalizeState_Move (its StateID's, sinit) */
static void ha_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807FD2D0: daHammer_c::executeState_Move (its StateID's, sinit) */
static void ha_executeState_Move(GM_CTX) {
    I2_FN(0x807FD2D0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = (int16_t)ld16(base, (R(3) + 1064));
    R(0) = R(5) + 2560;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    R(0) = R(4) + 2048;
    st16(base, (R(3) + 1064), R(0));
    BL(0x807FD308u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x807FD310u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x807FD328u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 489;
    R(7) = 0;
    BL(0x807FD340u, fn_80198660);
}

/* 0x807FD360: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80198660; fields + 0 */
static void ha_fd360(GM_CTX) {
    I2_FN(0x807FD360u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = R(3);
    NV_R(31, gm_u32(R(3) + 0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x807FD390u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 489;
    R(7) = 0;
    BL(0x807FD3A8u, fn_80198660);
}

/* 0x807FD3C0: not read further (by use): no calls; fields + 256, + 1064 */
static void ha_fd3c0(GM_CTX) {
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = (int16_t)ld16(base, (R(3) + 1064));
    R(0) = R(5) + 5120;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    R(0) = R(4) + 2048;
    st16(base, (R(3) + 1064), R(0));
}

/* 0x807FD3E0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ha_playSound_d3e0(GM_CTX) {
    I2_FN(0x807FD3E0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x807FD408u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 648;
    R(6) = 0;
    BL(0x807FD41Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x807FD430: not read further (by use): calls ha_fcff0, Delete__7fBase_cFv */
static void ha_fd430(GM_CTX) {
    I2_FN(0x807FD430u);
    NV_R(31, R(3));
    BL(0x807FD448u, hle_fn_2_8F840);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x807FD458u, hle_Delete__7fBase_cFv);
    }
}

/* 0x807FD470: daHammer_c::finalUpdate (vtable 0x8095CDF8 + 0x5C) */
static void ha_finalUpdate(GM_CTX) {
    hle_fn_2_8F6F0(ctx, base); return;
}

/* 0x807FD480: daHammer_c::dtor (vtable 0x8095CDF8 + 0x48) */
static void ha_dtor(GM_CTX) {
    I2_FN(0x807FD480u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1028;
        BL(0x807FD4B0u, hle_fn_8016A340);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 976;
            R(4) = -1;
            BL(0x807FD4C4u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807FD4D0u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807FD4E0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807FD500: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ha_sinit(GM_CTX) {
    I2_FN(0x807FD500u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, HA_PROFILE);
    R(3) = R(29) + 424;
    NV_R(27, gm_u32(R(29) + 424));
    R(6) = R(29) + 436;
    R(5) = R(29) + 448;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, HA_BSS_8DC8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 496;
    R(10) = gm_u32(R(29) + 436);
    R(3) = R(28) + 16;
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
    BL(0x807FD584u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, HA_DATA_CFF0);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80800000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 10560;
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
    BL(0x807FD5ECu, __register_global_object_8076D820);
    R(3) = R(29) + 460;
    R(6) = R(29) + 472;
    R(5) = R(29) + 484;
    NV_R(27, gm_u32(R(29) + 460));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 524;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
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
    BL(0x807FD64Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 10560;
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
    BL(0x807FD6A8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o5_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj05) */
GM_HLE_VOID(fn_2_83600, A(0), FJA_SIZE) { fja_build(GM_PASS); }
GM_HLE_INT (fn_2_83630, A(0), FJA_SIZE) { fja_ctor(GM_PASS); }
GM_HLE_INT (fn_2_836B0, A(0), FJA_SIZE) { fja_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_83750, A(0), FJA_SIZE) { fja_f0f00(GM_PASS); }
GM_HLE_INT (fn_2_83760, A(0), FJA_SIZE) { fja_create(GM_PASS); }
GM_HLE_VOID(fn_2_837E0, A(0), FJA_SIZE) { fja_createModel_f90(GM_PASS); }
GM_HLE_INT (fn_2_83890, A(0), FJA_SIZE) { fja_f1040(GM_PASS); }
GM_HLE_INT (fn_2_838E0, A(0), FJA_SIZE) { fja_execute(GM_PASS); }
GM_HLE_VOID(fn_2_83940, A(0), FJA_SIZE) { fja_f10f0(GM_PASS); }
GM_HLE_VOID(fn_2_839E0, A(0), FJA_SIZE) { fja_f1190(GM_PASS); }
GM_HLE_VOID(fn_2_83A60, A(0), FJA_SIZE) { fja_f1210(GM_PASS); }
GM_HLE_VOID(fn_2_83AD0, A(0), FJA_SIZE) { fja_calcModel_1280(GM_PASS); }
GM_HLE_INT (fn_2_83C20, A(0), FJA_SIZE) { fja_draw(GM_PASS); }
GM_HLE_INT (fn_2_83C50, A(0), FJA_SIZE) { fja_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_83C80, A(0), FJA_SIZE) { fja_initializeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_83C90, A(0), FJA_SIZE) { fja_finalizeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_83CA0, A(0), FJA_SIZE) { fja_executeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_83CB0, A(0), FJA_SIZE) { fja_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_83CC0, A(0), FJA_SIZE) { fja_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_83CD0, A(0), FJA_SIZE) { fja_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_83D10, A(0), FJA_SIZE) { fja_f14c0(GM_PASS); }
GM_HLE_VOID(fn_2_83D30, A(0), FJA_SIZE) { fja_noop_f14e0(GM_PASS); }
GM_HLE_VOID(fn_2_83D40, A(0), FJA_SIZE) { fja_f14f0(GM_PASS); }
GM_HLE_VOID(fn_2_83DB0, A(0), FJA_SIZE) { fja_sinit(GM_PASS); }
GM_HLE_INT (fn_2_841B0, A(0), FJB_SIZE) { fjb_build(GM_PASS); }
GM_HLE_INT (fn_2_84200, A(0), FJB_SIZE) { fjb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_84260, A(0), FJC_SIZE) { fjc_build(GM_PASS); }
GM_HLE_INT (fn_2_84290, A(0), FJC_SIZE) { fjc_f1a40(GM_PASS); }
GM_HLE_VOID(fn_2_843E0, A(0), FJC_SIZE) { fjc_f1b90(GM_PASS); }
GM_HLE_VOID(fn_2_84560, A(0), FJC_SIZE) { fjc_f1d10(GM_PASS); }
GM_HLE_INT (fn_2_84910, A(0), FJC_SIZE) { fjc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_84970, A(0), FJC_SIZE) { fjc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_849F0, A(0), FJC_SIZE) { fjc_create(GM_PASS); }
GM_HLE_VOID(fn_2_84A70, A(0), FJC_SIZE) { fjc_createModel_2220(GM_PASS); }
GM_HLE_INT (fn_2_84B20, A(0), FJC_SIZE) { fjc_f22d0(GM_PASS); }
GM_HLE_INT (fn_2_84C10, A(0), FJC_SIZE) { o5_selftest(GM_PASS); fjc_execute(GM_PASS); }
GM_HLE_VOID(fn_2_84C70, A(0), FJC_SIZE) { fjc_f2420(GM_PASS); }
GM_HLE_VOID(fn_2_84D20, A(0), FJC_SIZE) { fjc_calcModel_24d0(GM_PASS); }
GM_HLE_INT (fn_2_84E10, A(0), FJC_SIZE) { fjc_draw(GM_PASS); }
GM_HLE_INT (fn_2_84E40, A(0), FJC_SIZE) { fjc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_84E80, A(0), FJC_SIZE) { fjc_f2630(GM_PASS); }
GM_HLE_VOID(fn_2_84EC0, A(0), FJC_SIZE) { fjc_f2670(GM_PASS); }
GM_HLE_VOID(fn_2_84EF0, A(0), FJC_SIZE) { fjc_f26a0(GM_PASS); }
GM_HLE_VOID(fn_2_84F30, A(0), FJC_SIZE) { fjc_f26e0(GM_PASS); }
GM_HLE_VOID(fn_2_84F70, A(0), FJC_SIZE) { fjc_f2720(GM_PASS); }
GM_HLE_VOID(fn_2_85020, A(0), FJC_SIZE) { fjc_f27d0(GM_PASS); }
GM_HLE_VOID(fn_2_85030, A(0), FJC_SIZE) { fjc_f27e0(GM_PASS); }
GM_HLE_VOID(fn_2_85140, A(0), FJC_SIZE) { fjc_f28f0(GM_PASS); }
GM_HLE_INT (fn_2_851A0, A(0), FJC_SIZE) { fjc_f2950(GM_PASS); }
GM_HLE_INT (fn_2_851D0, A(0), FJC_SIZE) { fjc_f2980(GM_PASS); }
GM_HLE_VOID(fn_2_851E0, A(0), FJC_SIZE) { fjc_initializeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_851F0, A(0), FJC_SIZE) { fjc_finalizeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_85200, A(0), FJC_SIZE) { fjc_executeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_85210, A(0), FJC_SIZE) { fjc_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_85230, A(0), FJC_SIZE) { fjc_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_85240, A(0), FJC_SIZE) { fjc_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_85250, A(0), FJC_SIZE) { fjc_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_85590, A(0), FJCM_SIZE) { fjcm_build(GM_PASS); }
GM_HLE_VOID(fn_2_855C0, A(0), FJCM_SIZE) { fjcm_ctor(GM_PASS); }
GM_HLE_INT (fn_2_85750, A(0), FJCM_SIZE) { fjcm_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_85790, A(0), FJCM_SIZE) { fjcm_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_857D0, A(0), FJCM_SIZE) { fjcm_stateMgr_dtor_2f80(GM_PASS); }
GM_HLE_INT (fn_2_85830, A(0), FJCM_SIZE) { fjcm_stateMgr_dtor_2fe0(GM_PASS); }
GM_HLE_INT (fn_2_858A0, A(0), FJCM_SIZE) { fjcm_mvtB678_dtor(GM_PASS); }
GM_HLE_INT (fn_2_85930, A(0), FJCM_SIZE) { fjcm_mvtB638_dtor(GM_PASS); }
GM_HLE_INT (fn_2_859C0, A(0), FJCM_SIZE) { fjcm_stateIfB628_dtor(GM_PASS); }
GM_HLE_INT (fn_2_85A30, A(0), FJCM_SIZE) { fjcm_f31e0(GM_PASS); }
GM_HLE_INT (fn_2_85A80, A(0), FJCM_SIZE) { fjcm_stateIfB61C_dtor(GM_PASS); }
GM_HLE_INT (fn_2_85AE0, A(0), FJCM_SIZE) { fjcm_mvtB600_dtor(GM_PASS); }
GM_HLE_INT (fn_2_85B60, A(0), FJCM_SIZE) { fjcm_mvtB7D4_dtor(GM_PASS); }
GM_HLE_INT (fn_2_85BE0, A(0), FJCM_SIZE) { fjcm_mvtB5D8_dtor(GM_PASS); }
GM_HLE_INT (fn_2_85C90, A(0), FJCM_SIZE) { fjcm_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_85DA0, A(0), FJCM_SIZE) { fjcm_create(GM_PASS); }
GM_HLE_VOID(fn_2_85F90, A(0), FJCM_SIZE) { fjcm_f3740(GM_PASS); }
GM_HLE_VOID(fn_2_85FA0, A(0), FJCM_SIZE) { fjcm_f3750(GM_PASS); }
GM_HLE_VOID(fn_2_85FC0, A(0), FJCM_SIZE) { fjcm_f3770(GM_PASS); }
GM_HLE_INT (fn_2_86080, A(0), FJCM_SIZE) { fjcm_execute(GM_PASS); }
GM_HLE_INT (fn_2_860B0, A(0), FJCM_SIZE) { fjcm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_860C0, A(0), FJCM_SIZE) { fjcm_f3870(GM_PASS); }
GM_HLE_VOID(fn_2_86120, A(0), FJCM_SIZE) { fjcm_f38d0(GM_PASS); }
GM_HLE_INT (fn_2_86230, A(0), FJCM_SIZE) { fjcm_f39e0(GM_PASS); }
GM_HLE_INT (fn_2_862C0, A(0), FJCM_SIZE) { fjcm_mvtB5D8_1C(GM_PASS); }
GM_HLE_VOID(fn_2_863F0, A(0), FJCM_SIZE) { fjcm_mvtB7D4_18(GM_PASS); }
GM_HLE_VOID(fn_2_86400, A(0), FJCM_SIZE) { fjcm_mvtB5D8_18(GM_PASS); }
GM_HLE_VOID(fn_2_86410, A(0), FJCM_SIZE) { fjcm_initializeState_Idle(GM_PASS); }
GM_HLE_VOID(fn_2_86420, A(0), FJCM_SIZE) { fjcm_finalizeState_Idle(GM_PASS); }
GM_HLE_VOID(fn_2_86430, A(0), FJCM_SIZE) { fjcm_executeState_Idle(GM_PASS); }
GM_HLE_INT (fn_2_86B90, A(0), FJCM_SIZE) { fjcm_mvtB5D8_24(GM_PASS); }
GM_HLE_VOID(fn_2_86CF0, A(0), FJCM_SIZE) { fjcm_mvtB638_C(GM_PASS); }
GM_HLE_VOID(fn_2_86D10, A(0), FJCM_SIZE) { fjcm_f44c0(GM_PASS); }
GM_HLE_INT (fn_2_86D80, A(0), FJCM_SIZE) { fjcm_f4530(GM_PASS); }
GM_HLE_VOID(fn_2_86DA0, A(0), FJCM_SIZE) { fjcm_f4550(GM_PASS); }
GM_HLE_VOID(fn_2_86E00, A(0), FJCM_SIZE) { fjcm_f45b0(GM_PASS); }
GM_HLE_VOID(fn_2_86E20, A(0), FJCM_SIZE) { fjcm_f45d0(GM_PASS); }
GM_HLE_VOID(fn_2_86E40, A(0), FJCM_SIZE) { fjcm_f45f0(GM_PASS); }
GM_HLE_VOID(fn_2_86E50, A(0), FJCM_SIZE) { fjcm_f4600(GM_PASS); }
GM_HLE_INT (fn_2_86E60, A(0), FJCM_SIZE) { fjcm_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_86EC0, A(0), FJCM_SIZE) { fjcm_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_86ED0, A(0), FJCM_SIZE) { fjcm_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_86EF0, A(0), FJCM_SIZE) { fjcm_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_86F10, A(0), FJCM_SIZE) { fjcm_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_86F30, A(0), FJCM_SIZE) { fjcm_f46e0(GM_PASS); }
GM_HLE_VOID(fn_2_86F50, A(0), FJCM_SIZE) { fjcm_f4700(GM_PASS); }
GM_HLE_VOID(fn_2_86F70, A(0), FJCM_SIZE) { fjcm_f4720(GM_PASS); }
GM_HLE_VOID(fn_2_86F80, A(0), FJCM_SIZE) { fjcm_f4730(GM_PASS); }
GM_HLE_VOID(fn_2_86F90, A(0), FJCM_SIZE) { fjcm_f4740(GM_PASS); }
GM_HLE_VOID(fn_2_86FA0, A(0), FJCM_SIZE) { fjcm_f4750(GM_PASS); }
GM_HLE_VOID(fn_2_86FB0, A(0), FJCM_SIZE) { fjcm_f4760(GM_PASS); }
GM_HLE_VOID(fn_2_86FC0, A(0), FJCM_SIZE) { fjcm_f4770(GM_PASS); }
GM_HLE_VOID(fn_2_86FD0, A(0), FJCM_SIZE) { fjcm_f4780(GM_PASS); }
GM_HLE_VOID(fn_2_86FE0, A(0), FJCM_SIZE) { fjcm_f4790(GM_PASS); }
GM_HLE_VOID(fn_2_86FF0, A(0), FJCM_SIZE) { fjcm_mvtB5D8_14(GM_PASS); }
GM_HLE_INT (fn_2_870B0, A(0), FJCM_SIZE) { fjcm_mvtB5D8_20(GM_PASS); }
GM_HLE_VOID(fn_2_87210, A(0), FJCM_SIZE) { fjcm_mvtB5D8_C(GM_PASS); }
GM_HLE_VOID(fn_2_87260, A(0), FJCM_SIZE) { fjcm_mvtB5D8_10(GM_PASS); }
GM_HLE_VOID(fn_2_872E0, A(0), FJCM_SIZE) { fjcm_mvtB600_14(GM_PASS); }
GM_HLE_VOID(fn_2_872F0, A(0), FJCM_SIZE) { fjcm_mvtB7D4_C(GM_PASS); }
GM_HLE_VOID(fn_2_873A0, A(0), FJCM_SIZE) { fjcm_f4b50(GM_PASS); }
GM_HLE_VOID(fn_2_873B0, A(0), FJCM_SIZE) { fjcm_mvtB7D4_10(GM_PASS); }
GM_HLE_VOID(fn_2_87490, A(0), FJCM_SIZE) { fjcm_mvtB7D4_14(GM_PASS); }
GM_HLE_VOID(fn_2_874A0, A(0), FJCM_SIZE) { fjcm_sinit(GM_PASS); }
GM_HLE_INT (fn_2_87730, A(0), FD_SIZE) { fd_build(GM_PASS); }
GM_HLE_VOID(fn_2_877D0, A(0), FD_SIZE) { fd_f4f80(GM_PASS); }
GM_HLE_VOID(fn_2_87870, A(0), FD_SIZE) { fd_noop_f5020(GM_PASS); }
GM_HLE_VOID(fn_2_87880, A(0), FD_SIZE) { fd_noop_f5030(GM_PASS); }
GM_HLE_INT (fn_2_87890, A(0), FD_SIZE) { fd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_87930, A(0), FL_SIZE) { fl_build(GM_PASS); }
GM_HLE_VOID(fn_2_879D0, A(0), FL_SIZE) { fl_f5180(GM_PASS); }
GM_HLE_VOID(fn_2_87B50, A(0), FL_SIZE) { fl_thunk_f5300(GM_PASS); }
GM_HLE_INT (fn_2_87B60, A(0), FL_SIZE) { fl_dtor(GM_PASS); }
GM_HLE_INT (fn_2_87C00, A(0), FR_SIZE) { fr_build(GM_PASS); }
GM_HLE_VOID(fn_2_87CA0, A(0), FR_SIZE) { fr_f5450(GM_PASS); }
GM_HLE_VOID(fn_2_87D60, A(0), FR_SIZE) { fr_thunk_f5510(GM_PASS); }
GM_HLE_INT (fn_2_87D70, A(0), FR_SIZE) { fr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_87E10, A(0), FU_SIZE) { fu_build(GM_PASS); }
GM_HLE_VOID(fn_2_87EB0, A(0), FU_SIZE) { fu_f5660(GM_PASS); }
GM_HLE_INT (fn_2_87F50, A(0), FU_SIZE) { fu_dtor(GM_PASS); }
GM_HLE_INT (fn_2_87FF0, A(0), FOB_SIZE) { fob_build(GM_PASS); }
GM_HLE_INT (fn_2_880C0, A(0), FOB_SIZE) { fob_create(GM_PASS); }
GM_HLE_VOID(fn_2_88170, A(0), FOB_SIZE) { fob_createModel_5920(GM_PASS); }
GM_HLE_INT (fn_2_88220, A(0), FOB_SIZE) { fob_execute(GM_PASS); }
GM_HLE_INT (fn_2_884C0, A(0), FOB_SIZE) { fob_draw(GM_PASS); }
GM_HLE_VOID(fn_2_884F0, A(0), FOB_SIZE) { fob_calcModel_5ca0(GM_PASS); }
GM_HLE_VOID(fn_2_885D0, A(0), FOB_SIZE) { fob_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_885E0, A(0), FOB_SIZE) { fob_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_885F0, A(0), FOB_SIZE) { fob_createIceActor(GM_PASS); }
GM_HLE_INT (fn_2_88700, A(0), FOB_SIZE) { fob_f5eb0(GM_PASS); }
GM_HLE_VOID(fn_2_88740, A(0), FOB_SIZE) { fob_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_2_887A0, A(0), FOB_SIZE) { fob_f5f50(GM_PASS); }
GM_HLE_VOID(fn_2_88800, A(0), FOB_SIZE) { fob_f5fb0(GM_PASS); }
GM_HLE_VOID(fn_2_88850, A(0), FOB_SIZE) { fob_initializeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_88860, A(0), FOB_SIZE) { fob_finalizeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_88870, A(0), FOB_SIZE) { fob_executeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_888D0, A(0), FOB_SIZE) { fob_initializeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_88910, A(0), FOB_SIZE) { fob_finalizeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_88920, A(0), FOB_SIZE) { fob_executeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_88A30, A(0), FOB_SIZE) { fob_initializeState_Rise_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_88A70, A(0), FOB_SIZE) { fob_finalizeState_Rise_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_88A80, A(0), FOB_SIZE) { fob_executeState_Rise_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_88BF0, A(0), FOB_SIZE) { fob_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_88C20, A(0), FOB_SIZE) { fob_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_88C30, A(0), FOB_SIZE) { fob_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_88CC0, A(0), FOB_SIZE) { fob_initializeState_Fall_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_88CE0, A(0), FOB_SIZE) { fob_finalizeState_Fall_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_88CF0, A(0), FOB_SIZE) { fob_executeState_Fall_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_88E60, A(0), FOB_SIZE) { fob_initializeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_88ED0, A(0), FOB_SIZE) { fob_finalizeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_88EE0, A(0), FOB_SIZE) { fob_executeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_88FF0, A(0), FOB_SIZE) { fob_initializeState_Break(GM_PASS); }
GM_HLE_VOID(fn_2_89060, A(0), FOB_SIZE) { fob_finalizeState_Break(GM_PASS); }
GM_HLE_VOID(fn_2_89070, A(0), FOB_SIZE) { fob_executeState_Break(GM_PASS); }
GM_HLE_VOID(fn_2_89080, A(0), FOB_SIZE) { fob_FumiScoreSet(GM_PASS); }
GM_HLE_INT (fn_2_89090, A(0), FOB_SIZE) { fob_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_2_890C0, A(0), FOB_SIZE) { fob_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_2_890F0, A(0), FOB_SIZE) { fob_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT (fn_2_89100, A(0), FOB_SIZE) { fob_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_2_89130, A(0), FOB_SIZE) { fob_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_2_89140, A(0), FOB_SIZE) { fob_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_2_89150, A(0), FOB_SIZE) { fob_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_89230, A(0), FOB_SIZE) { fob_sinit(GM_PASS); }
GM_HLE_INT (fn_2_89920, A(0), FRE_SIZE) { fre_build(GM_PASS); }
GM_HLE_VOID(fn_2_89990, A(0), FRE_SIZE) { fre_createModel_7140(GM_PASS); }
GM_HLE_INT (fn_2_89A40, A(0), FRE_SIZE) { fre_f71f0(GM_PASS); }
GM_HLE_VOID(fn_2_89AA0, A(0), FRE_SIZE) { fre_f7250(GM_PASS); }
GM_HLE_VOID(fn_2_89AF0, A(0), FRE_SIZE) { fre_f72a0(GM_PASS); }
GM_HLE_INT (fn_2_89BC0, A(0), FRE_SIZE) { fre_f7370(GM_PASS); }
GM_HLE_INT (fn_2_89C20, A(0), FRE_SIZE) { fre_f73d0(GM_PASS); }
GM_HLE_INT (fn_2_89CA0, A(0), FRE_SIZE) { fre_create(GM_PASS); }
GM_HLE_INT (fn_2_89DA0, A(0), FRE_SIZE) { fre_execute(GM_PASS); }
GM_HLE_INT (fn_2_89E20, A(0), FRE_SIZE) { fre_draw(GM_PASS); }
GM_HLE_INT (fn_2_89E90, A(0), FRE_SIZE) { fre_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_89EC0, A(0), FRE_SIZE) { fre_initializeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_89ED0, A(0), FRE_SIZE) { fre_finalizeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_89EE0, A(0), FRE_SIZE) { fre_executeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_89EF0, A(0), FRE_SIZE) { fre_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_89F00, A(0), FRE_SIZE) { fre_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_89F10, A(0), FRE_SIZE) { fre_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_89F20, A(0), FRE_SIZE) { fre_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_89FB0, A(0), FRE_SIZE) { fre_sinit(GM_PASS); }
GM_HLE_INT (fn_2_8A2F0, A(0), F2_SIZE) { f2_build(GM_PASS); }
GM_HLE_INT (fn_2_8A570, A(0), F2_SIZE) { f2_create(GM_PASS); }
GM_HLE_INT (fn_2_8A670, A(0), F2_SIZE) { f2_execute(GM_PASS); }
GM_HLE_INT (fn_2_8A6D0, A(0), F2_SIZE) { f2_draw(GM_PASS); }
GM_HLE_VOID(fn_2_8A700, A(0), F2_SIZE) { f2_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_8A710, A(0), F2_SIZE) { f2_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_8A740, A(0), F2_SIZE) { f2_createModel_7ef0(GM_PASS); }
GM_HLE_VOID(fn_2_8A860, A(0), F2_SIZE) { f2_calcModel_8010(GM_PASS); }
GM_HLE_VOID(fn_2_8A940, A(0), F2_SIZE) { f2_f80f0(GM_PASS); }
GM_HLE_VOID(fn_2_8A9A0, A(0), F2_SIZE) { f2_thunk_f8150(GM_PASS); }
GM_HLE_VOID(fn_2_8A9B0, A(0), F2_SIZE) { f2_f8160(GM_PASS); }
GM_HLE_VOID(fn_2_8A9F0, A(0), F2_SIZE) { f2_f81a0(GM_PASS); }
GM_HLE_VOID(fn_2_8AA10, A(0), F2_SIZE) { f2_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_8AA20, A(0), F2_SIZE) { f2_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_8AA30, A(0), F2_SIZE) { f2_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_8AA40, A(0), F2_SIZE) { f2_initializeState_Melt(GM_PASS); }
GM_HLE_VOID(fn_2_8AB10, A(0), F2_SIZE) { f2_finalizeState_Melt(GM_PASS); }
GM_HLE_VOID(fn_2_8AB20, A(0), F2_SIZE) { f2_executeState_Melt(GM_PASS); }
GM_HLE_VOID(fn_2_8AB74, A(0), F2_SIZE) { f2_noop_f8324(GM_PASS); }
GM_HLE_INT (fn_2_8AB80, A(0), F2_SIZE) { f2_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_8AD10, A(0), F2_SIZE) { f2_mvtC3E8_dtor(GM_PASS); }
GM_HLE_INT (fn_2_8AD30, A(0), F2_SIZE) { f2_mvtC3E8_C(GM_PASS); }
GM_HLE_VOID(fn_2_8AD40, A(0), F2_SIZE) { f2_mvtC3F8_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_8AD70, A(0), F2_SIZE) { f2_mvtC3F8_C(GM_PASS); }
GM_HLE_VOID(fn_2_8AD90, A(0), F2_SIZE) { f2_mvtC408_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_8ADC0, A(0), F2_SIZE) { f2_mvtC408_C(GM_PASS); }
GM_HLE_VOID(fn_2_8ADE0, A(0), F2_SIZE) { f2_mvtC418_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_8AE10, A(0), F2_SIZE) { f2_mvtC418_C(GM_PASS); }
GM_HLE_VOID(fn_2_8AE30, A(0), F2_SIZE) { f2_mvtC428_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_8AE60, A(0), F2_SIZE) { f2_mvtC428_C(GM_PASS); }
GM_HLE_VOID(fn_2_8AE80, A(0), F2_SIZE) { f2_mvtC438_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_8AEB0, A(0), F2_SIZE) { f2_mvtC438_C(GM_PASS); }
GM_HLE_VOID(fn_2_8AED0, A(0), F2_SIZE) { f2_mvtC448_dtor(GM_PASS); }
GM_HLE_INT (fn_2_8AEE0, A(0), F2_SIZE) { f2_mvtC448_C(GM_PASS); }
GM_HLE_VOID(fn_2_8AF30, A(0), F2_SIZE) { f2_mvtC458_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_8AF60, A(0), F2_SIZE) { f2_mvtC458_C(GM_PASS); }
GM_HLE_VOID(fn_2_8AF80, A(0), F2_SIZE) { f2_sinit(GM_PASS); }
GM_HLE_INT (fn_2_8B2C0, A(0), GR_SIZE) { gr_build(GM_PASS); }
GM_HLE_INT (fn_2_8B3F0, A(0), GR_SIZE) { gr_create(GM_PASS); }
GM_HLE_VOID(fn_2_8B4D0, A(0), GR_SIZE) { gr_createModel_8c80(GM_PASS); }
GM_HLE_INT (fn_2_8B5E0, A(0), GR_SIZE) { gr_execute(GM_PASS); }
GM_HLE_INT (fn_2_8B6F0, A(0), GR_SIZE) { gr_draw(GM_PASS); }
GM_HLE_VOID(fn_2_8B720, A(0), GR_SIZE) { gr_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_8B730, A(0), GR_SIZE) { gr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_8B740, A(0), GR_SIZE) { gr_calcModel_8ef0(GM_PASS); }
GM_HLE_VOID(fn_2_8B8D0, A(0), GR_SIZE) { gr_f9080(GM_PASS); }
GM_HLE_VOID(fn_2_8B9E0, A(0), GR_SIZE) { gr_f9190(GM_PASS); }
GM_HLE_INT (fn_2_8BA50, A(0), GR_SIZE) { gr_f9200(GM_PASS); }
GM_HLE_VOID(fn_2_8BAD0, A(0), GR_SIZE) { gr_f9280(GM_PASS); }
GM_HLE_VOID(fn_2_8BB20, A(0), GR_SIZE) { gr_effect_92d0(GM_PASS); }
GM_HLE_VOID(fn_2_8BC50, A(0), GR_SIZE) { gr_f9400(GM_PASS); }
GM_HLE_VOID(fn_2_8BF10, A(0), GR_SIZE) { gr_f96c0(GM_PASS); }
GM_HLE_VOID(fn_2_8BF58, A(0), GR_SIZE) { gr_noop_f9708(GM_PASS); }
GM_HLE_INT (fn_2_8BF60, A(0), GR_SIZE) { gr_f9710(GM_PASS); }
GM_HLE_VOID(fn_2_8C020, A(0), GR_SIZE) { gr_f97d0(GM_PASS); }
GM_HLE_VOID(fn_2_8C0F0, A(0), GR_SIZE) { gr_playSound_98a0(GM_PASS); }
GM_HLE_INT (fn_2_8C2E0, A(0), GR_SIZE) { gr_f9a90(GM_PASS); }
GM_HLE_VOID(fn_2_8C330, A(0), GR_SIZE) { gr_f9ae0(GM_PASS); }
GM_HLE_VOID(fn_2_8C480, A(0), GR_SIZE) { gr_f9c30(GM_PASS); }
GM_HLE_VOID(fn_2_8C590, A(0), GR_SIZE) { gr_f9d40(GM_PASS); }
GM_HLE_VOID(fn_2_8C600, A(0), GR_SIZE) { gr_effect_9db0(GM_PASS); }
GM_HLE_VOID(fn_2_8C700, A(0), GR_SIZE) { gr_initializeState_Bind(GM_PASS); }
GM_HLE_VOID(fn_2_8C790, A(0), GR_SIZE) { gr_finalizeState_Bind(GM_PASS); }
GM_HLE_VOID(fn_2_8C820, A(0), GR_SIZE) { gr_executeState_Bind(GM_PASS); }
GM_HLE_VOID(fn_2_8C960, A(0), GR_SIZE) { gr_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_8CA10, A(0), GR_SIZE) { gr_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_8CA20, A(0), GR_SIZE) { gr_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_8CB70, A(0), GR_SIZE) { gr_initializeState_FallWater(GM_PASS); }
GM_HLE_VOID(fn_2_8CC40, A(0), GR_SIZE) { gr_finalizeState_FallWater(GM_PASS); }
GM_HLE_VOID(fn_2_8CC50, A(0), GR_SIZE) { gr_executeState_FallWater(GM_PASS); }
GM_HLE_VOID(fn_2_8CD30, A(0), GR_SIZE) { gr_initializeState_FallWater2(GM_PASS); }
GM_HLE_VOID(fn_2_8CE00, A(0), GR_SIZE) { gr_finalizeState_FallWater2(GM_PASS); }
GM_HLE_VOID(fn_2_8CE10, A(0), GR_SIZE) { gr_executeState_FallWater2(GM_PASS); }
GM_HLE_VOID(fn_2_8CE70, A(0), GR_SIZE) { gr_initializeState_Roll(GM_PASS); }
GM_HLE_VOID(fn_2_8CF30, A(0), GR_SIZE) { gr_finalizeState_Roll(GM_PASS); }
GM_HLE_VOID(fn_2_8CF40, A(0), GR_SIZE) { gr_executeState_Roll(GM_PASS); }
GM_HLE_VOID(fn_2_8D1A0, A(0), GR_SIZE) { gr_initializeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_8D200, A(0), GR_SIZE) { gr_finalizeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_8D210, A(0), GR_SIZE) { gr_executeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_8D2C0, A(0), GR_SIZE) { gr_initializeState_Crush(GM_PASS); }
GM_HLE_VOID(fn_2_8D320, A(0), GR_SIZE) { gr_finalizeState_Crush(GM_PASS); }
GM_HLE_VOID(fn_2_8D330, A(0), GR_SIZE) { gr_executeState_Crush(GM_PASS); }
GM_HLE_VOID(fn_2_8D3C0, A(0), GR_SIZE) { gr_initializeState_DropOut(GM_PASS); }
GM_HLE_VOID(fn_2_8D3E0, A(0), GR_SIZE) { gr_finalizeState_DropOut(GM_PASS); }
GM_HLE_VOID(fn_2_8D3F0, A(0), GR_SIZE) { gr_executeState_DropOut(GM_PASS); }
GM_HLE_INT (fn_2_8D450, A(0), GR_SIZE) { gr_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_8D550, A(0), GR_SIZE) { gr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_8DD00, A(0), GG_SIZE) { gg_build(GM_PASS); }
GM_HLE_VOID(fn_2_8DD90, A(0), GG_SIZE) { gg_fb540(GM_PASS); }
GM_HLE_VOID(fn_2_8DDB0, A(0), GG_SIZE) { gg_fb560(GM_PASS); }
GM_HLE_VOID(fn_2_8DDC0, A(0), GG_SIZE) { gg_fb570(GM_PASS); }
GM_HLE_VOID(fn_2_8DDD0, A(0), GG_SIZE) { gg_fb580(GM_PASS); }
GM_HLE_VOID(fn_2_8DDF0, A(0), GG_SIZE) { gg_fb5a0(GM_PASS); }
GM_HLE_VOID(fn_2_8DE00, A(0), GG_SIZE) { gg_fb5b0(GM_PASS); }
GM_HLE_VOID(fn_2_8DE10, A(0), GG_SIZE) { gg_fb5c0(GM_PASS); }
GM_HLE_VOID(fn_2_8DE30, A(0), GG_SIZE) { gg_fb5e0(GM_PASS); }
GM_HLE_VOID(fn_2_8DE40, A(0), GG_SIZE) { gg_fb5f0(GM_PASS); }
GM_HLE_VOID(fn_2_8DE50, A(0), GG_SIZE) { gg_fb600(GM_PASS); }
GM_HLE_VOID(fn_2_8DE70, A(0), GG_SIZE) { gg_fb620(GM_PASS); }
GM_HLE_VOID(fn_2_8DE80, A(0), GG_SIZE) { gg_fb630(GM_PASS); }
GM_HLE_VOID(fn_2_8DE90, A(0), GG_SIZE) { gg_fb640(GM_PASS); }
GM_HLE_VOID(fn_2_8DEB0, A(0), GG_SIZE) { gg_fb660(GM_PASS); }
GM_HLE_VOID(fn_2_8DEC0, A(0), GG_SIZE) { gg_mvtCAA0_2C(GM_PASS); }
GM_HLE_VOID(fn_2_8DED0, A(0), GG_SIZE) { gg_mvtCAA0_28(GM_PASS); }
GM_HLE_VOID(fn_2_8DEF0, A(0), GG_SIZE) { gg_mvtCAA0_24(GM_PASS); }
GM_HLE_VOID(fn_2_8DF00, A(0), GG_SIZE) { gg_mvtCAA0_20(GM_PASS); }
GM_HLE_VOID(fn_2_8DF10, A(0), GG_SIZE) { gg_mvtCAA0_1C(GM_PASS); }
GM_HLE_VOID(fn_2_8DF30, A(0), GG_SIZE) { gg_mvtCAA0_18(GM_PASS); }
GM_HLE_VOID(fn_2_8DF40, A(0), GG_SIZE) { gg_mvtCAA0_14(GM_PASS); }
GM_HLE_VOID(fn_2_8DF50, A(0), GG_SIZE) { gg_mvtCAA0_10(GM_PASS); }
GM_HLE_VOID(fn_2_8DF70, A(0), GG_SIZE) { gg_mvtCAA0_C(GM_PASS); }
GM_HLE_VOID(fn_2_8DF80, A(0), GG_SIZE) { gg_mvtCAA0_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_8DF90, A(0), GG_SIZE) { gg_create(GM_PASS); }
GM_HLE_INT (fn_2_8E320, A(0), GG_SIZE) { gg_execute(GM_PASS); }
GM_HLE_INT (fn_2_8E410, A(0), GG_SIZE) { gg_draw(GM_PASS); }
GM_HLE_INT (fn_2_8E500, A(0), GG_SIZE) { gg_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_8E580, A(0), GG_SIZE) { gg_fbd30(GM_PASS); }
GM_HLE_VOID(fn_2_8E5F0, A(0), GG_SIZE) { gg_fbda0(GM_PASS); }
GM_HLE_VOID(fn_2_8E670, A(0), GG_SIZE) { gg_fbe20(GM_PASS); }
GM_HLE_VOID(fn_2_8E6F0, A(0), GG_SIZE) { gg_noop_fbea0(GM_PASS); }
GM_HLE_VOID(fn_2_8E700, A(0), GG_SIZE) { gg_createModel_beb0(GM_PASS); }
GM_HLE_INT (fn_2_8E7C0, A(0), GG_SIZE) { gg_fbf70(GM_PASS); }
GM_HLE_VOID(fn_2_8E850, A(0), GG_SIZE) { gg_fc000(GM_PASS); }
GM_HLE_VOID(fn_2_8E870, A(0), GG_SIZE) { gg_fc020(GM_PASS); }
GM_HLE_VOID(fn_2_8E8F0, A(0), GG_SIZE) { gg_fc0a0(GM_PASS); }
GM_HLE_VOID(fn_2_8EA40, A(0), GG_SIZE) { gg_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_8EA50, A(0), GG_SIZE) { gg_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_8EA60, A(0), GG_SIZE) { gg_executeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_8EB10, A(0), GG_SIZE) { gg_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_8EB20, A(0), GG_SIZE) { gg_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_8EB30, A(0), GG_SIZE) { gg_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_8EBE0, A(0), GG_SIZE) { gg_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_8EC70, A(0), GG_SIZE) { gg_sinit(GM_PASS); }
GM_HLE_INT (fn_2_8EFB0, A(0), GRO_SIZE) { gro_build(GM_PASS); }
GM_HLE_INT (fn_2_8F000, A(0), GRO_SIZE) { gro_create(GM_PASS); }
GM_HLE_INT (fn_2_8F0C0, A(0), GRO_SIZE) { gro_execute(GM_PASS); }
GM_HLE_INT (fn_2_8F0F0, A(0), GRO_SIZE) { gro_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_8F100, A(0), GRO_SIZE) { gro_fc8b0(GM_PASS); }
GM_HLE_INT (fn_2_8F390, A(0), GRO_SIZE) { gro_draw(GM_PASS); }
GM_HLE_INT (fn_2_8F3A0, A(0), GRO_SIZE) { gro_dtor(GM_PASS); }
GM_HLE_INT (fn_2_8F400, A(0), HA_SIZE) { ha_build(GM_PASS); }
GM_HLE_VOID(fn_2_8F490, A(0), HA_SIZE) { ha_fcc40(GM_PASS); }
GM_HLE_VOID(fn_2_8F630, A(0), HA_SIZE) { ha_createModel_cde0(GM_PASS); }
GM_HLE_INT (fn_2_8F6C0, A(0), HA_SIZE) { ha_draw(GM_PASS); }
GM_HLE_VOID(fn_2_8F6F0, A(0), HA_SIZE) { ha_calcModel_cea0(GM_PASS); }
GM_HLE_INT (fn_2_8F840, A(0), HA_SIZE) { ha_fcff0(GM_PASS); }
GM_HLE_VOID(fn_2_8F880, A(0), HA_SIZE) { ha_fd030(GM_PASS); }
GM_HLE_VOID(fn_2_8F910, A(0), HA_SIZE) { ha_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_8F930, A(0), HA_SIZE) { ha_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_8F940, A(0), HA_SIZE) { ha_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_8FA60, A(0), HA_SIZE) { ha_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_8FB10, A(0), HA_SIZE) { ha_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_8FB20, A(0), HA_SIZE) { ha_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_8FBB0, A(0), HA_SIZE) { ha_fd360(GM_PASS); }
GM_HLE_VOID(fn_2_8FC10, A(0), HA_SIZE) { ha_fd3c0(GM_PASS); }
GM_HLE_VOID(fn_2_8FC30, A(0), HA_SIZE) { ha_playSound_d3e0(GM_PASS); }
GM_HLE_VOID(fn_2_8FC80, A(0), HA_SIZE) { ha_fd430(GM_PASS); }
GM_HLE_VOID(fn_2_8FCC0, A(0), HA_SIZE) { ha_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_8FCD0, A(0), HA_SIZE) { ha_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_8FD50, A(0), HA_SIZE) { ha_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj05)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-05.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O5_SCRATCH          0x80380000u
#define O5_SCRATCH_LEN      0x2000
#define O5_S_PTR            (O5_SCRATCH + 0x1FF0)
#define O5_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O5_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O5_LOWMEM_LEN       0x20000
static const gm_test_t o5_tests[] = {
    GM_TEST(fn_2_83750, 0, "ii"), GM_TEST(fn_2_83C80, 0, ""), GM_TEST(fn_2_83C90, 0, ""), GM_TEST(fn_2_83CA0, 0, ""),
    GM_TEST(fn_2_83CB0, 0, ""), GM_TEST(fn_2_83CC0, 0, ""), GM_TEST(fn_2_83D30, 0, ""), GM_TEST(fn_2_84EC0, 0, "P"),
    GM_TEST(fn_2_84F30, 0, "P"), GM_TEST(fn_2_85020, 0, ""), GM_TEST(fn_2_85140, 0, "ii"), GM_TEST(fn_2_851A0, 0, "P"),
    GM_TEST(fn_2_851D0, 0, ""), GM_TEST(fn_2_851E0, 0, ""), GM_TEST(fn_2_851F0, 0, ""), GM_TEST(fn_2_85200, 0, ""),
    GM_TEST(fn_2_85210, 0, "i"), GM_TEST(fn_2_85230, 0, ""), GM_TEST(fn_2_85240, 0, ""), GM_TEST(fn_2_860B0, 0, ""),
    GM_TEST(fn_2_863F0, 0, ""), GM_TEST(fn_2_86400, 0, ""), GM_TEST(fn_2_86410, 0, ""), GM_TEST(fn_2_86420, 0, ""),
    GM_TEST(fn_2_86D80, 0, "i"), GM_TEST(fn_2_86EC0, 0, "i"), GM_TEST(fn_2_872E0, 0, ""), GM_TEST(fn_2_873A0, 0, ""),
    GM_TEST(fn_2_87490, 0, ""), GM_TEST(fn_2_87870, 0, ""), GM_TEST(fn_2_87880, 0, ""), GM_TEST(fn_2_885D0, 0, ""),
    GM_TEST(fn_2_885E0, 0, ""), GM_TEST(fn_2_887A0, 0, ""), GM_TEST(fn_2_88850, 0, ""), GM_TEST(fn_2_88860, 0, ""),
    GM_TEST(fn_2_888D0, 0, "ii"), GM_TEST(fn_2_88910, 0, ""), GM_TEST(fn_2_88A70, 0, ""), GM_TEST(fn_2_88BF0, 0, "P"),
    GM_TEST(fn_2_88C20, 0, ""), GM_TEST(fn_2_88CE0, 0, ""), GM_TEST(fn_2_88ED0, 0, ""), GM_TEST(fn_2_89060, 0, ""),
    GM_TEST(fn_2_89070, 0, ""), GM_TEST(fn_2_89080, 0, ""), GM_TEST(fn_2_890F0, 0, ""), GM_TEST(fn_2_89130, 0, ""),
    GM_TEST(fn_2_89140, 0, ""), GM_TEST(fn_2_89EC0, 0, ""), GM_TEST(fn_2_89ED0, 0, ""), GM_TEST(fn_2_89EF0, 0, ""),
    GM_TEST(fn_2_89F00, 0, ""), GM_TEST(fn_2_89F10, 0, ""), GM_TEST(fn_2_8AA10, 0, ""), GM_TEST(fn_2_8AA20, 0, ""),
    GM_TEST(fn_2_8AB10, 0, ""), GM_TEST(fn_2_8AB74, 0, ""), GM_TEST(fn_2_8AD30, 0, ""), GM_TEST(fn_2_8B720, 0, ""),
    GM_TEST(fn_2_8B730, 0, ""), GM_TEST(fn_2_8BF58, 0, ""), GM_TEST(fn_2_8BF60, 0, "P"), GM_TEST(fn_2_8CA10, 0, ""),
    GM_TEST(fn_2_8CC40, 0, ""), GM_TEST(fn_2_8CE00, 0, ""), GM_TEST(fn_2_8CF30, 0, ""), GM_TEST(fn_2_8D200, 0, ""),
    GM_TEST(fn_2_8D2C0, 0, "iP"), GM_TEST(fn_2_8D320, 0, ""), GM_TEST(fn_2_8D3E0, 0, ""), GM_TEST(fn_2_8E6F0, 0, ""),
    GM_TEST(fn_2_8EA40, 0, ""), GM_TEST(fn_2_8EA50, 0, ""), GM_TEST(fn_2_8EB10, 0, ""), GM_TEST(fn_2_8EB20, 0, ""),
    GM_TEST(fn_2_8F0F0, 0, ""), GM_TEST(fn_2_8F390, 0, ""), GM_TEST(fn_2_8F840, 0, "iP"), GM_TEST(fn_2_8F910, 0, "i"),
    GM_TEST(fn_2_8F930, 0, ""), GM_TEST(fn_2_8FB10, 0, ""),
};
static void o5_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O5_SCRATCH_LEN; a += 4)
        gm_set_u32(O5_SCRATCH + a, gm_rand() % 2 ? O5_SCRATCH + (gm_rand() % O5_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o5_arg(char k) {
    if (k == 'P') return O5_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o5_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj05")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O5_SCRATCH, O5_SCRATCH_LEN, O5_LOWMEM, O5_LOWMEM_LEN };
    const gm_selftest_t t = { "obj05", o5_tests, (int)(sizeof o5_tests / sizeof *o5_tests), 300, r, 2, o5_randomize, o5_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
