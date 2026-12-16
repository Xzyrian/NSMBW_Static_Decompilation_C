/* gm_obj_12.c - d_basesNP's stage-object units (linked 0x8085CD30-0x8086C8FF), the profiles built
 * at 0x8085CD30-0x8086A080: daManhole_c (MANHOLE), daManta_c (MANTA), daMantaMgr_c (MANTA_MGR),
 * daMantaMgr2_c (MANTA_MGR2), daMdActor_c (MD_ACTOR), daMegaHammer_c (MEGA_HAMMER),
 * daMiddleBgForCastleLudwig_c (MIDDLE_BG_FOR_CASTLE_LUDWIG), daMiddleBGForCastleLudwig_c
 * (BOTTOM_BG_FOR_CASTLE_LUDWIG), daMiniGameBalloon_c (MINI_GAME_BALLOON), daMiniGameBalloonStick_c
 * (MINI_GAME_BALLOON_STICK), daMiniGameGunBatteryMgr_c (MINI_GAME_GUN_BATTERY_MGR),
 * daMiniGameGunBatteryMgrObj_c (MINI_GAME_GUN_BATTERY_MGR_OBJ), daMiniGameKinopio_c
 * (MINI_GAME_KINOPIO), daMiniGameWireMesh_c (MINI_GAME_WIRE_MESH), daMiniGameWireMeshMgr_c
 * (MINI_GAME_WIRE_MESH_MGR), daMiniGameWireMeshMgrObj_c (MINI_GAME_WIRE_MESH_MGR_OBJ): the game's
 * own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_obj-12.md). Functions that
 * were in gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daMantaMgr_c, daMdActor_c, daMiddleBgForCastleLudwig_c, daMiniGameGunBatteryMgr_c,
 * daMiniGameWireMeshMgr_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-
 * Decomp's headers; dEn_c's from its d_enemy.hpp); the rest by use (a name whose comment starts
 * "probably" is a reading of its calls and fields, not of every branch; "not read further" lists
 * what a function calls and reads). Not here: the StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define MA_SIZE             1112        /* daManhole_c */
#define MAN_SIZE            2408        /* daManta_c */
#define MM_SIZE             1184        /* daMantaMgr_c */
#define MAM_SIZE            2016        /* daMantaMgr2_c */
#define MD_SIZE             0           /* daMdActor_c */
#define MH_SIZE             1056        /* daMegaHammer_c */
#define MBFCL_SIZE          1896        /* daMiddleBgForCastleLudwig_c */
#define BBFCL_SIZE          1896        /* daMiddleBGForCastleLudwig_c */
#define MGB_SIZE            2136        /* daMiniGameBalloon_c */
#define MGBS_SIZE           1816        /* daMiniGameBalloonStick_c */
#define MGGBM_SIZE          920         /* daMiniGameGunBatteryMgr_c */
#define MGGBMO_SIZE         244         /* daMiniGameGunBatteryMgrObj_c */
#define MGK_SIZE            1608        /* daMiniGameKinopio_c */
#define MGWM_SIZE           2312        /* daMiniGameWireMesh_c */
#define MGWMM_SIZE          920         /* daMiniGameWireMeshMgr_c */
#define MGWMMO_SIZE         1800        /* daMiniGameWireMeshMgrObj_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_PROF_NAME        8           /* u16 fBase_c::mProfName */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define MGGBMO_STATE        160         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define AC_POS_X            172         /* dBaseActor_c: mVec3_c dBaseActor_c::mPos (x, y + 4, z + 8) (NSMBW-Decomp's member order) */
#define AC_POS_Y            176         /* dBaseActor_c: mPos.y (NSMBW-Decomp's member order) */
#define AC_POS_Z            180         /* dBaseActor_c: mPos.z (NSMBW-Decomp's member order) */
#define MGGBMO_STATE_MGR    184         /* its dStateMgr_c */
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
#define MGWMMO_STATE        404         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define MGWMMO_STATE_MGR    428         /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define BBFCL_BSS_C9C8      0x8099C9C8u /* (daMiddleBGForCastleLudwig_c's bss, by use) */
#define BBFCL_DATA_EBC0     0x8096EBC0u /* (daMiddleBGForCastleLudwig_c's data, by use) */
#define BBFCL_DATA_EBC8     0x8096EBC8u /* (daMiddleBGForCastleLudwig_c's data, by use) */
#define BBFCL_DATA_EBF8     0x8096EBF8u /* (daMiddleBGForCastleLudwig_c's data, by use) */
#define BBFCL_DATA_F1C4     0x8096F1C4u /* (daMiddleBGForCastleLudwig_c's data, by use) */
#define BBFCL_RO_9850       0x80939850u /* (daMiddleBGForCastleLudwig_c's rodata, by use) */
#define BBFCL_SID_DEMOWAIT  0x8099C9D4u /* daMiddleBGForCastleLudwig_c StateID_DemoWait (sFStateID_c, its static init) */
#define BBFCL_VTABLE        0x8096EC28u /* daMiddleBGForCastleLudwig_c's vtable */
#define DACTORDATA_C_L_ACTOR_DATA_TBL 0x8030A040u /* dActorData_c::l_actor_data_tbl */
#define DAPYDEMOMNG_C_MSPINSTANCE 0x80429C94u /* daPyDemoMng_c::mspInstance */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBG_CTR_C___CT      0x8007F7A0u /* dBg_ctr_c::__ct */
#define DBG_CTR_C___DT      0x8007F810u /* dBg_ctr_c::__dt */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DEN_C_COLLISIONCALLBACK 0x80095950u /* dEn_c::collisionCallback */
#define DEN_C_STATEID_DIEFALL 0x80357BF4u /* dEn_c::StateID_DieFall */
#define DSCSTAGE_C_M_MINIGAME 0x8042A220u /* dScStage_c::m_miniGame */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80165E70          0x80165E70u /* (by use) */
#define D_80166A70          0x80166A70u /* (by use) */
#define D_801676A0          0x801676A0u /* (by use) */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_802F8FF0          0x802F8FF0u /* (by use) */
#define D_803017D0          0x803017D0u /* (by use) */
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_80315BF8          0x80315BF8u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80329A20          0x80329A20u /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8076F3D0          0x8076F3D0u /* (by use) */
#define D_807B8900          0x807B8900u /* (by use) */
#define D_807BAE10          0x807BAE10u /* (by use) */
#define D_80801F80          0x80801F80u /* (by use) */
#define D_80836C20          0x80836C20u /* (by use) */
#define D_80863590          0x80863590u /* (by use) */
#define D_80865DB0          0x80865DB0u /* (by use) */
#define FADER_P             0x8042A440u /* mFader_c::mFader */
#define FN_MAM_5FAB0        0x8085FAB0u /* mam_5fab0 (a function pointer) */
#define FN_MAM_NOOP_5FAA0   0x8085FAA0u /* mam_noop_5faa0 (a function pointer) */
#define FN_MAN___CT__Q23M3D8ANMCHR_CFV 0x8085D6F0u /* man___ct__Q23m3d8anmChr_cFv (a function pointer) */
#define FN_MD_60710         0x80860710u /* md_60710 (a function pointer) */
#define FN_MD___CT__Q23M3D11ANMTEXSRT_CFV 0x808606A0u /* md___ct__Q23m3d11anmTexSrt_cFv (a function pointer) */
#define FN_MGK_68020        0x80868020u /* mgk_68020 (a function pointer) */
#define FN_MGWMMO_6A2C0     0x8086A2C0u /* mgwmmo_6a2c0 (a function pointer) */
#define FN_MGWMMO_6A2F0     0x8086A2F0u /* mgwmmo_6a2f0 (a function pointer) */
#define FN_MM_5F3C0         0x8085F3C0u /* mm_5f3c0 (a function pointer) */
#define FN_MM_NOOP_5F3B0    0x8085F3B0u /* mm_noop_5f3b0 (a function pointer) */
#define FORCE_LIST_DTOR     0x80776060u /* dWmLib::ForceInCourseList_t::~ForceInCourseList_t, the COLLECTION_COIN unit's copy (gm_coin_course.c) */
#define F_0                 0x8093966Cu /* 0f */
#define F_0_00390625        0x80939A80u /* 0.00390625f */
#define F_0_6               0x80939680u /* 0.6f */
#define F_0_6_99FC          0x809399FCu /* 0.6f */
#define F_0_9718            0x80939718u /* 0f */
#define F_0_97A4            0x809397A4u /* 0f */
#define F_0_97F0            0x809397F0u /* 0f */
#define F_0_98A8            0x809398A8u /* 0f */
#define F_0_99C0            0x809399C0u /* 0f */
#define F_0_99F0            0x809399F0u /* 0f */
#define F_0_9A48            0x80939A48u /* 0f */
#define F_0_9A98            0x80939A98u /* 0f */
#define F_1                 0x80939668u /* 1f */
#define F_128               0x80939760u /* 128f */
#define F_16                0x80939758u /* 16f */
#define F_1_972C            0x8093972Cu /* 1f */
#define F_1_97A0            0x809397A0u /* 1f */
#define F_1_98B8            0x809398B8u /* 1f */
#define F_1_9970            0x80939970u /* 1f */
#define F_1_99E8            0x809399E8u /* 1f */
#define F_1_9A44            0x80939A44u /* 1f */
#define F_2                 0x80939714u /* 2f */
#define F_20                0x80939744u /* 20f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_4500              0x80939678u /* 4500f */
#define F_5500              0x80939908u /* 5500f */
#define F_5500_9A88         0x80939A88u /* 5500f */
#define F_5500_9A9C         0x80939A9Cu /* 5500f */
#define F_8                 0x809397FCu /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MAM_BSS_C8C8        0x8099C8C8u /* (daMantaMgr2_c's bss, by use) */
#define MAM_DATA_C9A4       0x8096C9A4u /* (daMantaMgr2_c's data, by use) */
#define MAM_PROFILE         0x8096C830u /* the profile MANTA_MGR2 (its build first) and the unit's data after it */
#define MAM_RO_9780         0x80939780u /* (daMantaMgr2_c's rodata, by use) */
#define MAM_SID_READY       0x8099C8D8u /* daMantaMgr2_c StateID_Ready (sFStateID_c, its static init) */
#define MAM_SID_RUN         0x8099C918u /* daMantaMgr2_c StateID_Run (sFStateID_c, its static init) */
#define MAM_VTABLE          0x8096C840u /* daMantaMgr2_c's vtable */
#define MAN_BSS_C7C0        0x8099C7C0u /* (daManta_c's bss, by use) */
#define MAN_DATA_1528       0x80951528u /* (daManta_c's data, by use) */
#define MAN_DATA_C500       0x8096C500u /* (daManta_c's data, by use) */
#define MAN_DATA_C718       0x8096C718u /* (daManta_c's data, by use) */
#define MAN_DATA_FDD0       0x8094FDD0u /* (daManta_c's data, by use) */
#define MAN_M3D_BANM_VT_C5D0 0x8096C5D0u /* an m3d::banm_c-derived member's vtable (its destructor, getType, then m3d::banm_c's) */
#define MAN_PROFILE         0x8096C3C8u /* the profile MANTA (its build first) and the unit's data after it */
#define MAN_RO_9680         0x80939680u /* (daManta_c's rodata, by use) */
#define MAN_SID_FLY_FALL    0x8099C858u /* daManta_c StateID_Fly_Fall (sFStateID_c, its static init) */
#define MAN_SID_FLY_RISE    0x8099C7D8u /* daManta_c StateID_Fly_Rise (sFStateID_c, its static init) */
#define MAN_SID_FLY_WAIT    0x8099C818u /* daManta_c StateID_Fly_Wait (sFStateID_c, its static init) */
#define MAN_SID_WAIT        0x8099C898u /* daManta_c StateID_Wait (sFStateID_c, its static init) */
#define MAN_VTABLE          0x8096C420u /* daManta_c's vtable */
#define MA_BSS_C740         0x8099C740u /* (daManhole_c's bss, by use) */
#define MA_DATA_C390        0x8096C390u /* (daManhole_c's data, by use) */
#define MA_PROFILE          0x8096C160u /* the profile MANHOLE (its build first) and the unit's data after it */
#define MA_RO_9668          0x80939668u /* (daManhole_c's rodata, by use) */
#define MA_SID_MOVE         0x8099C790u /* daManhole_c StateID_Move (sFStateID_c, its static init) */
#define MA_SID_WAIT         0x8099C750u /* daManhole_c StateID_Wait (sFStateID_c, its static init) */
#define MA_VTABLE           0x8096C198u /* daManhole_c's vtable */
#define MBFCL_PROFILE       0x8096EB88u /* the profile MIDDLE_BG_FOR_CASTLE_LUDWIG (its build first) and the unit's data after it */
#define MBFCL_VTABLE        0x8096EECCu /* daMiddleBgForCastleLudwig_c's vtable */
#define MD_PROFILE          0x8096C9D8u /* the profile MD_ACTOR (its build first) and the unit's data after it */
#define MD_VTABLE           0x8096E8A0u /* daMdActor_c's vtable */
#define MGBS_BSS_CAC8       0x8099CAC8u /* (daMiniGameBalloonStick_c's bss, by use) */
#define MGBS_DATA_1528      0x80951528u /* (daMiniGameBalloonStick_c's data, by use) */
#define MGBS_DATA_F6F8      0x8096F6F8u /* (daMiniGameBalloonStick_c's data, by use) */
#define MGBS_DATA_F708      0x8096F708u /* (daMiniGameBalloonStick_c's data, by use) */
#define MGBS_DATA_F720      0x8096F720u /* (daMiniGameBalloonStick_c's data, by use) */
#define MGBS_DATA_FB40      0x8096FB40u /* (daMiniGameBalloonStick_c's data, by use) */
#define MGBS_DATA_FB74      0x8096FB74u /* (daMiniGameBalloonStick_c's data, by use) */
#define MGBS_MEMBER_VT_F9B0 0x8096F9B0u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define MGBS_PROFILE        0x8096F6A0u /* the profile MINI_GAME_BALLOON_STICK (its build first) and the unit's data after it */
#define MGBS_RO_9920        0x80939920u /* (daMiniGameBalloonStick_c's rodata, by use) */
#define MGBS_RO_9960        0x80939960u /* (daMiniGameBalloonStick_c's rodata, by use) */
#define MGBS_SID_MOVE       0x8099CB18u /* daMiniGameBalloonStick_c StateID_Move (sFStateID_c, its static init) */
#define MGBS_SID_SHOWRESULTWAIT 0x8099CB98u /* daMiniGameBalloonStick_c StateID_ShowResultWait (sFStateID_c, its static init) */
#define MGBS_SID_SHOWRULEWAIT 0x8099CAD8u /* daMiniGameBalloonStick_c StateID_ShowRuleWait (sFStateID_c, its static init) */
#define MGBS_VTABLE         0x8096F730u /* daMiniGameBalloonStick_c's vtable */
#define MGB_BSS_CA08        0x8099CA08u /* (daMiniGameBalloon_c's bss, by use) */
#define MGB_BSS_CC88        0x8099CC88u /* (daMiniGameBalloon_c's bss, by use) */
#define MGB_DATA_1528       0x80951528u /* (daMiniGameBalloon_c's data, by use) */
#define MGB_DATA_F270       0x8096F270u /* (daMiniGameBalloon_c's data, by use) */
#define MGB_DATA_F668       0x8096F668u /* (daMiniGameBalloon_c's data, by use) */
#define MGB_PROFILE         0x8096F230u /* the profile MINI_GAME_BALLOON (its build first) and the unit's data after it */
#define MGB_RO_9870         0x80939870u /* (daMiniGameBalloon_c's rodata, by use) */
#define MGB_RO_9898         0x80939898u /* (daMiniGameBalloon_c's rodata, by use) */
#define MGB_SID_MOVE        0x8099CA58u /* daMiniGameBalloon_c StateID_Move (sFStateID_c, its static init) */
#define MGB_SID_SHOWRESULTWAIT 0x8099CA98u /* daMiniGameBalloon_c StateID_ShowResultWait (sFStateID_c, its static init) */
#define MGB_SID_SHOWRULEWAIT 0x8099CA18u /* daMiniGameBalloon_c StateID_ShowRuleWait (sFStateID_c, its static init) */
#define MGB_VTABLE          0x8096F2E8u /* daMiniGameBalloon_c's vtable */
#define MGGBMO_BSS_CBC8     0x8099CBC8u /* (daMiniGameGunBatteryMgrObj_c's bss, by use) */
#define MGGBMO_BSS_CC88     0x8099CC88u /* (daMiniGameGunBatteryMgrObj_c's bss, by use) */
#define MGGBMO_DATA_FCE8    0x8096FCE8u /* (daMiniGameGunBatteryMgrObj_c's data, by use) */
#define MGGBMO_DATA_FD18    0x8096FD18u /* (daMiniGameGunBatteryMgrObj_c's data, by use) */
#define MGGBMO_DATA_FD48    0x8096FD48u /* (daMiniGameGunBatteryMgrObj_c's data, by use) */
#define MGGBMO_DATA_FD60    0x8096FD60u /* (daMiniGameGunBatteryMgrObj_c's data, by use) */
#define MGGBMO_DATA_FEF4    0x8096FEF4u /* (daMiniGameGunBatteryMgrObj_c's data, by use) */
#define MGGBMO_RO_99C0      0x809399C0u /* (daMiniGameGunBatteryMgrObj_c's rodata, by use) */
#define MGGBMO_SID_PLAY     0x8099CC18u /* daMiniGameGunBatteryMgrObj_c StateID_Play (sFStateID_c, its static init) */
#define MGGBMO_SID_SHOWRESULT 0x8099CC58u /* daMiniGameGunBatteryMgrObj_c StateID_ShowResult (sFStateID_c, its static init) */
#define MGGBMO_SID_SHOWRULE 0x8099CBD8u /* daMiniGameGunBatteryMgrObj_c StateID_ShowRule (sFStateID_c, its static init) */
#define MGGBMO_VTABLE       0x8096FC98u /* daMiniGameGunBatteryMgrObj_c's vtable */
#define MGGBM_PROFILE       0x8096FBA8u /* the profile MINI_GAME_GUN_BATTERY_MGR (its build first) and the unit's data after it */
#define MGGBM_VTABLE        0x8096FBC0u /* daMiniGameGunBatteryMgr_c's vtable */
#define MGK_BSS_CC90        0x8099CC90u /* (daMiniGameKinopio_c's bss, by use) */
#define MGK_DATA_0340       0x80970340u /* (daMiniGameKinopio_c's data, by use) */
#define MGK_DATA_1528       0x80951528u /* (daMiniGameKinopio_c's data, by use) */
#define MGK_DATA_FF28       0x8096FF28u /* (daMiniGameKinopio_c's data, by use) */
#define MGK_DATA_FF38       0x8096FF38u /* (daMiniGameKinopio_c's data, by use) */
#define MGK_DATA_FFD0       0x8096FFD0u /* (daMiniGameKinopio_c's data, by use) */
#define MGK_DATA_FFD8       0x8096FFD8u /* (daMiniGameKinopio_c's data, by use) */
#define MGK_MEMBER_VT_0268  0x80970268u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define MGK_RO_99E8         0x809399E8u /* (daMiniGameKinopio_c's rodata, by use) */
#define MGK_SID_READY       0x8099CCB0u /* daMiniGameKinopio_c StateID_Ready (sFStateID_c, its static init) */
#define MGK_SID_WAIT        0x8099CCF0u /* daMiniGameKinopio_c StateID_Wait (sFStateID_c, its static init) */
#define MGK_VTABLE          0x8096FFE8u /* daMiniGameKinopio_c's vtable */
#define MGWMMO_BSS_CE60     0x8099CE60u /* (daMiniGameWireMeshMgrObj_c's bss, by use) */
#define MGWMMO_BSS_CFA0     0x8099CFA0u /* (daMiniGameWireMeshMgrObj_c's bss, by use) */
#define MGWMMO_DATA_0978    0x80970978u /* (daMiniGameWireMeshMgrObj_c's data, by use) */
#define MGWMMO_DATA_0988    0x80970988u /* (daMiniGameWireMeshMgrObj_c's data, by use) */
#define MGWMMO_DATA_099C    0x8097099Cu /* (daMiniGameWireMeshMgrObj_c's data, by use) */
#define MGWMMO_DATA_09B0    0x809709B0u /* (daMiniGameWireMeshMgrObj_c's data, by use) */
#define MGWMMO_DATA_0AE8    0x80970AE8u /* (daMiniGameWireMeshMgrObj_c's data, by use) */
#define MGWMMO_DATA_0B18    0x80970B18u /* (daMiniGameWireMeshMgrObj_c's data, by use) */
#define MGWMMO_DATA_0B48    0x80970B48u /* (daMiniGameWireMeshMgrObj_c's data, by use) */
#define MGWMMO_DATA_0B60    0x80970B60u /* (daMiniGameWireMeshMgrObj_c's data, by use) */
#define MGWMMO_DATA_0D94    0x80970D94u /* (daMiniGameWireMeshMgrObj_c's data, by use) */
#define MGWMMO_RO_9A98      0x80939A98u /* (daMiniGameWireMeshMgrObj_c's rodata, by use) */
#define MGWMMO_SID_ALLTURNUP 0x8099CEF0u /* daMiniGameWireMeshMgrObj_c StateID_AllTurnUp (sFStateID_c, its static init) */
#define MGWMMO_SID_PLAY     0x8099CEB0u /* daMiniGameWireMeshMgrObj_c StateID_Play (sFStateID_c, its static init) */
#define MGWMMO_SID_READY    0x8099CF70u /* daMiniGameWireMeshMgrObj_c StateID_Ready (sFStateID_c, its static init) */
#define MGWMMO_SID_SHOWRESULT 0x8099CF30u /* daMiniGameWireMeshMgrObj_c StateID_ShowResult (sFStateID_c, its static init) */
#define MGWMMO_SID_SHOWRULE 0x8099CE70u /* daMiniGameWireMeshMgrObj_c StateID_ShowRule (sFStateID_c, its static init) */
#define MGWMMO_VTABLE       0x80970A98u /* daMiniGameWireMeshMgrObj_c's vtable */
#define MGWMM_PROFILE       0x80970960u /* the profile MINI_GAME_WIRE_MESH_MGR (its build first) and the unit's data after it */
#define MGWMM_VTABLE        0x809709C0u /* daMiniGameWireMeshMgr_c's vtable */
#define MGWM_BSS_CD20       0x8099CD20u /* (daMiniGameWireMesh_c's bss, by use) */
#define MGWM_BSS_CFA0       0x8099CFA0u /* (daMiniGameWireMesh_c's bss, by use) */
#define MGWM_DATA_0384      0x80970384u /* (daMiniGameWireMesh_c's data, by use) */
#define MGWM_DATA_03B0      0x809703B0u /* (daMiniGameWireMesh_c's data, by use) */
#define MGWM_DATA_03C0      0x809703C0u /* (daMiniGameWireMesh_c's data, by use) */
#define MGWM_DATA_03E4      0x809703E4u /* (daMiniGameWireMesh_c's data, by use) */
#define MGWM_DATA_04BC      0x809704BCu /* (daMiniGameWireMesh_c's data, by use) */
#define MGWM_DATA_04E0      0x809704E0u /* (daMiniGameWireMesh_c's data, by use) */
#define MGWM_DATA_04F4      0x809704F4u /* (daMiniGameWireMesh_c's data, by use) */
#define MGWM_DATA_092C      0x8097092Cu /* (daMiniGameWireMesh_c's data, by use) */
#define MGWM_PROFILE        0x80970378u /* the profile MINI_GAME_WIRE_MESH (its build first) and the unit's data after it */
#define MGWM_RO_9A10        0x80939A10u /* (daMiniGameWireMesh_c's rodata, by use) */
#define MGWM_RO_9A1C        0x80939A1Cu /* (daMiniGameWireMesh_c's rodata, by use) */
#define MGWM_RO_9A84        0x80939A84u /* (daMiniGameWireMesh_c's rodata, by use) */
#define MGWM_RO_9A8C        0x80939A8Cu /* (daMiniGameWireMesh_c's rodata, by use) */
#define MGWM_SID_FORCETURNUP 0x8099CDF0u /* daMiniGameWireMesh_c StateID_ForceTurnUp (sFStateID_c, its static init) */
#define MGWM_SID_PLAYMOVE   0x8099CDB0u /* daMiniGameWireMesh_c StateID_PlayMove (sFStateID_c, its static init) */
#define MGWM_SID_PLAYWAIT   0x8099CD70u /* daMiniGameWireMesh_c StateID_PlayWait (sFStateID_c, its static init) */
#define MGWM_SID_SHOWRESULTWAIT 0x8099CE30u /* daMiniGameWireMesh_c StateID_ShowResultWait (sFStateID_c, its static init) */
#define MGWM_SID_SHOWRULEWAIT 0x8099CD30u /* daMiniGameWireMesh_c StateID_ShowRuleWait (sFStateID_c, its static init) */
#define MGWM_VTABLE         0x80970508u /* daMiniGameWireMesh_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define MH_BSS_C948         0x8099C948u /* (daMegaHammer_c's bss, by use) */
#define MH_DATA_EB50        0x8096EB50u /* (daMegaHammer_c's data, by use) */
#define MH_PROFILE          0x8096E918u /* the profile MEGA_HAMMER (its build first) and the unit's data after it */
#define MH_RO_97A8          0x809397A8u /* (daMegaHammer_c's rodata, by use) */
#define MH_RO_9844          0x80939844u /* (daMegaHammer_c's rodata, by use) */
#define MH_SID_MOVE         0x8099C998u /* daMegaHammer_c StateID_Move (sFStateID_c, its static init) */
#define MH_SID_WAIT         0x8099C958u /* daMegaHammer_c StateID_Wait (sFStateID_c, its static init) */
#define MH_VTABLE           0x8096E950u /* daMegaHammer_c's vtable */
#define MM_RO_9760          0x80939760u /* (daMantaMgr_c's rodata, by use) */
#define MM_VTABLE           0x8096C75Cu /* daMantaMgr_c's vtable */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define OBJ_INIT_G          0x8042CF84u /* (the static init's constant, as gm_py_demo.c names it) */
#define RIDEABLEACTORCOLLIDER___CT 0x800DB450u /* RideableActorCollider::__ct */
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define SCMOVIE_P           0x8042A1B8u /* dScMovie_c::m_instance */
#define SCOREMNG_P          0x8042A050u /* dScoreMng_c::m_instance */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */

/* 0x8085CD30: the profile's build (MANHOLE): new daManhole_c, its constructor inlined (the vtable 0x8096C198) */
static void ma_build(GM_CTX) {
    I2_FN(0x8085CD30u);
    R(3) = 1112;
    BL(0x8085CD4Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8085CD5Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = D_803017D0;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8085CD70u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1028;
        gm_set_u32(R(30) + 1012, R(31));
        R(4) = MA_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        gm_set_u32(R(30) + 1024, R(31));
        BL(0x8085CD94u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1040, R(31));
        gm_set_u32(R(30) + 1092, R(31));
    }
    R(3) = R(30);
}

/* 0x8085CDC0: not read further (by use): no calls; fields + 4, + 256, + 258, + 260 */
static void ma_5cdc0(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = 0;
    LFS(1, F_1);
    R(4) = 0x80940000u;
    LFS(0, F_0);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = MA_SID_WAIT;
    STFS(R(3) + AC_SCALE_X, 1);
    R(6) = R(0) & 0x1u;
    R(0) = 8192;
    STFS(R(3) + AC_SCALE_Y, 1);
    STFS(R(3) + AC_SCALE_Z, 1);
    gm_set_u8(R(3) + 840, (uint8_t)R(6));
    st16(base, (R(3) + AC_ANGLE_X), R(5));
    st16(base, (R(3) + AC_ANGLE_Y), R(5));
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    STFS(R(3) + 800, 0);
    STFS(R(3) + 804, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8085CE20: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BD0 (by use) */
static void ma_createModel_ce20(GM_CTX) {
    I2_FN(0x8085CE20u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, MA_PROFILE);
    NV_R(30, R(3));
    R(5) = R(31) + 12;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(31) + 32;
    R(3) = R(6) + 4;
    BL(0x8085CE58u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1024, R(3));
    R(3) = R(30) + 1024;
    R(4) = R(31) + 48;
    BL(0x8085CE68u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1028;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8085CE88u, hle_fn_8016A3A0);
    R(3) = R(30) + 1028;
    BL(0x8085CE90u, hle_sub_80064BD0);
}

/* 0x8085CEB0: daManhole_c::execute (vtable 0x8096C198 + 0x20) */
static void ma_execute(GM_CTX) {
    I2_FN(0x8085CEB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8085CED8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x8085CEE4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8085CF00: daManhole_c::finalUpdate (vtable 0x8096C198 + 0x5C) */
static void ma_finalUpdate(GM_CTX) {
    hle_fn_2_EF760(ctx, base); return;
}

/* 0x8085CF10: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ma_calcModel_cf10(GM_CTX) {
    I2_FN(0x8085CF10u);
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
    BL(0x8085CF64u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8085CF78u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8085CF8Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8085CFA0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8085CFB4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1028;
    R(4) = R(31) + 124;
    BL(0x8085CFC0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1028;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8085CFCCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1028;
    R(4) = 0;
    BL(0x8085CFD8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8085CFF0: daManhole_c::draw (vtable 0x8096C198 + 0x2C) */
static void ma_draw(GM_CTX) {
    I2_FN(0x8085CFF0u);
    { uint32_t ea_ = R(3) + 1028; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085D00Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8085D020: daManhole_c::initializeState_Wait (its StateID's, sinit) */
static void ma_initializeState_Wait(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x8085D040: daManhole_c::finalizeState_Wait (its StateID's, sinit) */
static void ma_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8085D050: daManhole_c::executeState_Wait (its StateID's, sinit) */
static void ma_executeState_Wait(GM_CTX) {
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MA_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8085D070: daManhole_c::initializeState_Move (its StateID's, sinit) */
static void ma_initializeState_Move(GM_CTX) {
    I2_FN(0x8085D070u);
    gptr sp = gm_frame_sp;
    NV_R(31, MA_RO_9668);
    NV_R(30, R(3));
    LFS(5, R(3) + AC_POS_X);
    LFS(0, R(3) + 1080);
    LFS(4, R(3) + AC_POS_Y);
    FS(2, F(0) - F(5));
    LFS(1, R(3) + 1084);
    LFS(3, R(3) + AC_POS_Z);
    LFS(0, R(3) + 1088);
    FS(1, F(1) - F(4));
    STFS(R(3) + 1096, 5);
    FS(0, F(0) - F(3));
    STFS(R(3) + 1100, 4);
    STFS(R(3) + 1104, 3);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x8085D0D0u, hle_fn_801611C0);
    LFS(1, R(31) + 4);
    LFS(2, R(31) + 8);
    LFS(0, R(31) + 12);
    STFS(R(30) + AC_ACCEL_Y, 2);
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    STFS(R(30) + 252, 1);
}

/* 0x8085D110: daManhole_c::finalizeState_Move (its StateID's, sinit) */
static void ma_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x8085D120: daManhole_c::executeState_Move (its StateID's, sinit) */
static void ma_executeState_Move(GM_CTX) {
    I2_FN(0x8085D120u);
    NV_R(31, R(3));
    BL(0x8085D138u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x8085D140u, hle_HandleYSpeed);
    R(3) = 0x80940000u;
    LFS(1, R(31) + AC_POS_Z);
    LFS(0, F_4500);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(31) + AC_POS_Z, 0);
    }
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(0) = R(3) + 2048;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x8085D180: (empty; no StateID or vtable here refers to it) (by use) */
static void ma_noop_5d180(GM_CTX) {
    return;
}

/* 0x8085D190: (empty; no StateID or vtable here refers to it) (by use) */
static void ma_noop_5d190(GM_CTX) {
    return;
}

/* 0x8085D1A0: not read further (by use): calls checkZoneBoundaries__13dStageActor_cFUi */
static void ma_5d1a0(GM_CTX) {
    R(4) = 0;
    hle_checkZoneBoundaries__13dStageActor_cFUi(ctx, base); return;
}

/* 0x8085D1B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ma_noop_5d1b0(GM_CTX) {
    return;
}

/* 0x8085D1C0: daManhole_c::dtor (vtable 0x8096C198 + 0x48) */
static void ma_dtor(GM_CTX) {
    I2_FN(0x8085D1C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1028;
        BL(0x8085D1F0u, hle_fn_8016A340);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 976;
            R(4) = -1;
            BL(0x8085D204u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x8085D210u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8085D220u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8085D240: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ma_sinit(GM_CTX) {
    I2_FN(0x8085D240u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, MA_PROFILE);
    R(3) = R(29) + 432;
    NV_R(27, gm_u32(R(29) + 432));
    R(6) = R(29) + 444;
    R(5) = R(29) + 456;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MA_BSS_C740);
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
    BL(0x8085D2C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, MA_DATA_C390);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80860000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 11264;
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
    BL(0x8085D32Cu, __register_global_object_8076D820);
    R(3) = R(29) + 468;
    R(6) = R(29) + 480;
    R(5) = R(29) + 492;
    NV_R(27, gm_u32(R(29) + 468));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 532;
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
    BL(0x8085D38Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 11264;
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
    BL(0x8085D3E8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x8085D580: the profile's build (MANTA): new daManta_c, its constructor inlined (the vtable 0x8096C420) */
static void man_build(GM_CTX) {
    I2_FN(0x8085D580u);
    gptr sp = gm_frame_sp;
    R(3) = 2408;
    BL(0x8085D5A0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8085D5B0u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = MAN_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x8085D5C4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x8085D5D4u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1072;
        R(6) = 56;
        R(4) = FN_MAN___CT__Q23M3D8ANMCHR_CFV;
        R(5) = D_807B8900;
        R(7) = 2;
        BL(0x8085D5F4u, __construct_array_802DC9A0);
        R(3) = R(29) + 1196;
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1184, R(31));
        gm_set_u32(R(29) + 1188, R(30));
        gm_set_u32(R(29) + 1192, R(30));
        BL(0x8085D610u, hle___ct__12mAllocator_cFv);
        R(3) = MAN_M3D_BANM_VT_C5D0;
        gm_set_u32(R(29) + 1184, R(3));
        R(3) = R(29) + 1236;
        gm_set_u32(R(29) + 1224, R(31));
        gm_set_u32(R(29) + 1228, R(30));
        gm_set_u32(R(29) + 1232, R(30));
        BL(0x8085D630u, hle___ct__12mAllocator_cFv);
        NV_R(31, R(29) + 1268);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1224, R(3));
        R(3) = R(31);
        gm_set_u32(R(29) + 1264, R(30));
        BL(0x8085D64Cu, hle___ct__Q23EGG6EffectFv);
        R(4) = MAN_DATA_FDD0;
        gm_set_u32(R(31) + 0, R(4));
        R(3) = MAN_DATA_C500;
        gm_set_u32(R(29) + 1544, R(3));
        R(3) = R(29) + 1552;
        R(5) = D_80801F80;
        gm_set_u32(R(29) + 1548, R(29));
        R(4) = RIDEABLEACTORCOLLIDER___CT;
        R(6) = 92;
        R(7) = 2;
        BL(0x8085D688u, __construct_array_802DC9A0);
        R(3) = R(29) + 1792;
        R(6) = 8;
        R(4) = D_807BAE10;
        R(5) = D_8076F3D0;
        R(7) = 3;
        BL(0x8085D6A8u, __construct_array_802DC9A0);
        gm_set_u8(R(29) + 2391, (uint8_t)R(30));
        gm_set_u8(R(29) + 2392, (uint8_t)R(30));
        gm_set_u8(R(29) + 2393, (uint8_t)R(30));
        st16(base, (R(29) + 1866), R(30));
        st16(base, (R(29) + 1868), R(30));
        st16(base, (R(29) + 1870), R(30));
        st16(base, (R(29) + 1872), R(30));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8085D6F0: __ct__Q23m3d8anmChr_cFv (the symbol's name) */
static void man___ct__Q23m3d8anmChr_cFv(GM_CTX) {
    I2_FN(0x8085D6F0u);
    NV_R(31, R(3));
    BL(0x8085D708u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(31);
    R(4) = MAN_DATA_1528;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x8085D730: an m3d::banm_c member's destructor (this, flags; vtable 0x8096C5D0) (by use) */
static void man_m3d_banm_dtor(GM_CTX) {
    I2_FN(0x8085D730u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8085D75Cu, hle___dt__Q23m3d6banm_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8085D76Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8085D790: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8096C500) (by use) */
static void man_stateIfC500_dtor(GM_CTX) {
    I2_FN(0x8085D790u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8085D7B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8085D7D0: daManta_c::create (vtable 0x8096C420 + 0x8) */
static void man_create(GM_CTX) {
    I2_FN(0x8085D7D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(30, R(3));
    NV_R(31, MAN_RO_9680);
    LFS(4, R(31) + 152);
    LFS(0, R(31) + 136);
    FU(5) = FU(4);
    STFS(R(3) + AC_POS_Z, 0);
    LFS(1, R(31) + 140);
    R(3) = R(3) + 1736;
    LFS(2, R(31) + 144);
    LFS(3, R(31) + 148);
    LFS(6, R(31) + 156);
    BL(0x8085D818u, hle_fn_800D80B0);
    R(0) = 128;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(30) + 1760;
    R(4) = 64;
    R(5) = 32;
    R(6) = 2;
    R(7) = 2048;
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    BL(0x8085D844u, fn_800DF860);
    R(4) = gm_u32(R(30) + FB_PARAM);
    R(3) = R(31) + 120;
    R(0) = rotl32(R(4), 24) & 0xCu;
    R(4) = R(4) & 0xFu;
    R(0) = gm_u32(R(3) + R(0));
    gm_set_u32(R(30) + 1856, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
    gm_set_u32(R(30) + 1844, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(30) + 1856, R(0));
    }
    R(0) = gm_u32(R(30) + 1856);
    R(3) = 1;
    gm_set_u32(R(30) + 1844, R(3));
    if (CMPS(R(0), 0) > 0) {
        R(0) = gm_u32(R(30) + FB_PARAM);
        R(0) = R(0) & 0x80000000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 1;
            BL(0x8085D89Cu, hle_Delete__13dStageActor_cFUc);
            R(3) = 0;
            R(11) = sp + 80;
            return;
        }
    }
    R(3) = R(30);
    BL(0x8085D8ACu, hle_fn_2_F02C0);
    R(3) = R(30) + 1008;
    R(4) = R(30) + 1544;
    BL(0x8085D8B8u, hle_fn_8016A000);
    R(4) = 0x80430000u;
    LFS(3, R(31) + 160);
    LFS(0, F_80);
    R(6) = R(31) + 0;
    R(3) = gm_u32(R(30) + FB_PARAM);
    R(5) = 0x80430000u;
    FS(2, F(3) + F(0));
    R(4) = R(31) + 116;
    LFS(4, F_256);
    R(0) = rotl32(R(3), 25) & 0x2u;
    LFS(5, R(6) + 20);
    R(5) = rotl32(R(3), 24) & 0x1u;
    LFS(1, R(31) + 152);
    R(3) = 0x80430000u;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(4) = 0x80430000u;
    LFS(0, R(31) + 164);
    LFS(6, R(6) + 16);
    STFS(R(30) + AC_SCALE_X, 5);
    STFS(R(30) + AC_SCALE_Y, 5);
    STFS(R(30) + AC_SCALE_Z, 5);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 1);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 824, 4);
    STFS(R(30) + 828, 4);
    STFS(R(30) + 832, 2);
    STFS(R(30) + 836, 2);
    gm_set_u8(R(30) + 840, (uint8_t)R(5));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    STFS(R(30) + AC_ACCEL_Y, 6);
    R(3) = gm_u32(R(3) - 24120);
    R(4) = gm_u32(R(4) - 24936);
    R(0) = gm_u8(R(3) + 4622);
    STFS(sp + 32, 4);
    R(0) = ((int32_t)R(0) * 944);
    STFS(sp + 36, 4);
    R(3) = R(4) + R(0);
    STFS(sp + 40, 2);
    R(0) = gm_u32(R(3) + 44);
    STFS(sp + 44, 2);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(30) + 841);
    R(5) = sp + 16;
    BL(0x8085D980u, hle_fn_8008E410);
    LFS(1, sp + 20);
    R(3) = 0x10000u;
    LFS(0, sp + 28);
    NV_R(26, R(30) + 1552);
    R(0) = gm_u32(R(30) + FB_PARAM);
    NV_R(25, R(30) + 1736);
    FS(1, F(1) - F(0));
    LFS(0, R(31) + 168);
    R(0) = rotl32(R(0), 28) & 0x3u;
    gm_set_u32(R(30) + 1852, R(0));
    NV_R(29, R(3) - 32768);
    NV_R(27, 10);
    FS(0, F(1) - F(0));
    NV_R(28, 1);
    STFS(R(30) + AC_POS_Y, 0);
    for (;;) {
        LFS(1, R(31) + 152);
        R(3) = R(26);
        R(4) = R(30);
        FU(2) = FU(1);
        FU(3) = FU(1);
        FU(4) = FU(1);
        BL(0x8085D9D8u, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
        gm_set_u8(R(26) + 71, (uint8_t)R(27));
        R(3) = R(26);
        gm_set_u8(R(26) + 69, (uint8_t)R(28));
        gm_set_u32(R(26) + 60, R(29));
        BL(0x8085D9ECu, addToList__13BasicColliderFv_800DAE80);
        NV_R(26, R(26) + 92);
        if (CMPU(R(26), R(25)) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(30) + 1856);
    if (CMPS(R(0), 0) > 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MAN_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8085DA20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MAN_SID_FLY_RISE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8085DA40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    BL(0x8085DA48u, hle_fn_2_F0AF0);
    R(3) = 1;
    R(11) = sp + 80;
}

/* 0x8085DA70: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BD0, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1008, + 1076, + 1132 (by use) */
static void man_createModel_da70(GM_CTX) {
    I2_FN(0x8085DA70u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, MAN_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8085DAB4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 32;
    R(3) = R(3) + 4;
    BL(0x8085DACCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1004, R(3));
    R(3) = R(28) + 1004;
    R(4) = R(29) + 32;
    BL(0x8085DADCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1008;
    R(4) = sp + 36;
    R(5) = R(28) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x8085DB00u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1008;
    BL(0x8085DB08u, hle_sub_80064BD0);
    R(3) = R(28) + 1004;
    R(4) = R(29) + 44;
    BL(0x8085DB14u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1072;
    R(4) = sp + 32;
    gm_set_u32(sp + 32, R(30));
    R(5) = sp + 28;
    R(6) = R(28) + 976;
    R(7) = 0;
    BL(0x8085DB38u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 56, R(31));
    R(3) = R(28) + 1072;
    R(4) = R(28) + 1008;
    R(5) = sp + 56;
    R(6) = 0;
    BL(0x8085DB50u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, gm_u32(R(28) + 1076));
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085DB68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(sp + 52, R(30));
    R(3) = R(31);
    R(4) = sp + 52;
    R(5) = 0;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085DB8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1004;
    R(4) = R(29) + 52;
    BL(0x8085DB98u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1128;
    R(4) = sp + 24;
    gm_set_u32(sp + 24, R(30));
    R(5) = sp + 20;
    R(6) = R(28) + 976;
    R(7) = 0;
    BL(0x8085DBBCu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 48, R(31));
    R(3) = R(28) + 1128;
    R(4) = R(28) + 1008;
    R(5) = sp + 48;
    R(6) = 1;
    BL(0x8085DBD4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(3) = gm_u32(R(28) + 1132);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085DBE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(sp + 16, R(30));
    R(3) = R(28) + 1184;
    R(4) = sp + 16;
    R(6) = R(28) + 976;
    R(5) = 2;
    R(7) = 0;
    BL(0x8085DC04u, hle_fn_80165520);
    NV_R(31, 0x80940000u);
    R(3) = R(28) + 1184;
    LFS(1, F_1_972C);
    R(5) = R(28) + 1072;
    R(4) = 0;
    BL(0x8085DC1Cu, hle_fn_801656C0);
    LFS(1, R(31) - 26836);
    R(3) = R(28) + 1184;
    R(5) = R(28) + 1128;
    R(4) = 1;
    BL(0x8085DC30u, hle_fn_801656C0);
    R(4) = 0x80940000u;
    R(3) = R(28) + 1008;
    LFS(1, F_2);
    R(4) = R(28) + 1184;
    BL(0x8085DC44u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1004;
    R(4) = R(29) + 60;
    BL(0x8085DC50u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1224;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(28) + 976;
    R(7) = 0;
    R(8) = 2;
    BL(0x8085DC78u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 44, R(31));
    R(3) = R(28) + 1224;
    R(4) = R(28) + 1008;
    R(5) = sp + 44;
    R(6) = 0;
    R(7) = 0;
    BL(0x8085DC94u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(28) + 1008);
    R(3) = R(28) + 1008;
    R(4) = R(28) + 1224;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085DCACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1004;
    R(4) = R(29) + 44;
    BL(0x8085DCB8u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    R(3) = R(28) + 1224;
    R(4) = R(28) + 1008;
    R(5) = sp + 40;
    R(6) = 1;
    R(7) = 0;
    BL(0x8085DCD4u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(28) + 1008);
    R(3) = R(28) + 1008;
    R(4) = R(28) + 1224;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085DCECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 976;
    BL(0x8085DCF4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8085DD20: daManta_c::execute (vtable 0x8096C420 + 0x20) */
static void man_execute(GM_CTX) {
    I2_FN(0x8085DD20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(4) = gm_u8(R(3) + 2405);
    NV_R(31, MAN_RO_9680);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    NV_R(27, R(31) + 0);
    NV_R(28, R(3));
    R(8) = R(27) + R(4);
    NV_R(30, MAN_PROFILE);
    R(4) = R(27) + R(0);
    R(7) = (int16_t)ld16(base, (R(8) + 70));
    LFS(0, R(4) + 32);
    LFS(1, R(4) + 40);
    LFS(2, R(4) + 48);
    LFS(3, R(4) + 56);
    R(6) = (int16_t)ld16(base, (R(8) + 74));
    R(5) = (int16_t)ld16(base, (R(8) + 78));
    R(4) = (int16_t)ld16(base, (R(8) + 82));
    R(0) = (int16_t)ld16(base, (R(8) + 86));
    STFS(R(3) + 1744, 0);
    STFS(R(3) + 1748, 1);
    STFS(R(3) + 1756, 2);
    STFS(R(3) + 1752, 3);
    st16(base, (R(3) + 1774), R(7));
    st16(base, (R(3) + 1764), R(6));
    st16(base, (R(3) + 1766), R(5));
    st16(base, (R(3) + 1770), R(4));
    st16(base, (R(3) + 1772), R(0));
    { uint32_t ea_ = R(3) + 1072; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085DDB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 1128);
    R(3) = R(28) + 1128;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085DDCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 1008);
    R(3) = R(28) + 1008;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085DDE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 1224);
    R(3) = R(28) + 1224;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085DDF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085DE08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(28) + 840);
    R(3) = D_8042C1A0;
    LFS(0, R(27) + 20);
    R(4) = gm_u8(R(3) + R(0));
    NV_R(29, 0);
    R(0) = gm_u8(R(28) + 2392);
    R(3) = R(28);
    R(4) = (int8_t)R(4);
    STFS(R(28) + AC_SCALE_X, 0);
    R(5) = ((int32_t)R(4) * 11520);
    STFS(R(28) + AC_SCALE_Y, 0);
    R(4) = sp + 24;
    STFS(R(28) + AC_SCALE_Z, 0);
    st16(base, (R(28) + AC_ANGLE_Y), R(5));
    gm_set_u8(R(28) + 2393, (uint8_t)R(0));
    gm_set_u32(sp + 24, R(29));
    BL(0x8085DE50u, hle_fn_2_F0C90);
    R(0) = (uint32_t)-(int32_t)R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(28) + 2392, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 2393);
        if (CMPS(R(0), 0) == 0) {
            NV_R(29, 1);
        }
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24568);
    R(0) = gm_u32(R(3) + 48);
    NV_R(27, rotl32(R(0), 30) & 0x1u);
    CR0(ctx, R(27));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 2395);
        if (CMPS(R(0), 0) == 0) {
            NV_R(29, 1);
        }
    }
    R(0) = (uint32_t)-(int32_t)R(27);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(0) = R(0) | R(27);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(28) + 2395, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 32;
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(28) + AC_POS_X;
        BL(0x8085DEC8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(5) = sp + 32;
        R(4) = 560;
        R(6) = 0;
        BL(0x8085DEDCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(3) = R(28) + 1004;
        R(4) = R(30) + 32;
        BL(0x8085DEE8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        NV_R(29, R(3));
        R(3) = R(28) + 1004;
        R(4) = R(30) + 52;
        BL(0x8085DEF8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 20, R(3));
        R(3) = R(28) + 1128;
        R(4) = R(28) + 1008;
        R(5) = sp + 20;
        R(6) = 1;
        BL(0x8085DF10u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        NV_R(26, gm_u32(R(28) + 1132));
        R(12) = gm_u32(R(26) + 0);
        R(3) = R(26);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085DF28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        gm_set_u32(sp + 16, R(29));
        R(3) = R(26);
        R(4) = sp + 16;
        R(5) = 20;
        R(12) = gm_u32(R(26) + 0);
        R(6) = 1;
        R(12) = gm_u32(R(12) + 80);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085DF4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) + 148);
        R(3) = R(28) + 1008;
        R(4) = R(28) + 1184;
        BL(0x8085DF5Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(3) = R(28) + 1004;
        R(4) = R(30) + 52;
        BL(0x8085DF68u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(28) + 1224;
        R(4) = R(28) + 1008;
        R(5) = sp + 12;
        R(6) = 1;
        R(7) = 1;
        BL(0x8085DF84u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        R(12) = gm_u32(R(28) + 1008);
        R(3) = R(28) + 1008;
        R(4) = R(28) + 1224;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085DF9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(sp + 24);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_1 = 0;
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(27), 0) == 0) skip_1 = 1;
        }
        if (!skip_1) {
            NV_R(27, 1);
        } else {
            NV_R(27, 0);
        }
        R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
        NV_R(29, R(31) + 0);
        R(4) = R(29) + R(0);
        gm_set_u8(R(28) + 2405, (uint8_t)R(27));
        LFS(0, R(4) + 32);
        R(3) = R(28) + 1736;
        LFS(2, R(4) + 40);
        LFS(3, R(4) + 48);
        LFS(4, R(4) + 56);
        STFS(R(28) + 1744, 0);
        LFS(1, R(4) + 24);
        STFS(R(28) + 1748, 2);
        STFS(R(28) + 1756, 3);
        STFS(R(28) + 1752, 4);
        BL(0x8085DFF8u, hle_fn_800D81D0);
        R(3) = rotl32(R(27), 1) & 0xFFFFFFFEu;
        R(0) = (int16_t)ld16(base, (R(28) + 1760));
        R(3) = R(29) + R(3);
        R(7) = (int16_t)ld16(base, (R(3) + 70));
        R(6) = (int16_t)ld16(base, (R(3) + 74));
        R(5) = (int16_t)ld16(base, (R(3) + 78));
        R(0) = R(0) + R(7);
        R(4) = (int16_t)ld16(base, (R(3) + 82));
        R(3) = (int16_t)ld16(base, (R(3) + 86));
        st16(base, (R(28) + 1774), R(7));
        st16(base, (R(28) + 1764), R(6));
        st16(base, (R(28) + 1766), R(5));
        st16(base, (R(28) + 1770), R(4));
        st16(base, (R(28) + 1772), R(3));
        st16(base, (R(28) + 1760), R(0));
    }
    R(3) = R(28) + 1224;
    R(4) = 1;
    BL(0x8085E040u, hle_isEntryAnimationDone__Q23m3d11anmTexSrt_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(28) + 1004;
        R(4) = R(30) + 44;
        BL(0x8085E054u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(28) + 1224;
        R(4) = R(28) + 1008;
        R(5) = sp + 8;
        R(6) = 1;
        R(7) = 0;
        BL(0x8085E070u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        R(12) = gm_u32(R(28) + 1008);
        R(3) = R(28) + 1008;
        R(4) = R(28) + 1224;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085E088u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(28) + 1736;
    BL(0x8085E090u, hle_fn_800D80D0);
    NV_R(26, (int16_t)ld16(base, (R(28) + 2386)));
    R(3) = R(28) + 1760;
    BL(0x8085E09Cu, fn_800DF890);
    NV_R(26, R(26) + R(3));
    st16(base, (R(28) + AC_ANGLE_Z), R(26));
    R(3) = R(28);
    BL(0x8085E0ACu, hle_fn_2_F0BE0);
    R(3) = R(28);
    BL(0x8085E0B4u, hle_fn_2_F1050);
    R(3) = R(28);
    BL(0x8085E0BCu, hle_fn_2_F0AF0);
    R(0) = gm_u8(R(28) + 2391);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(28);
        R(4) = 0;
        BL(0x8085E0D4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    LFS(0, R(28) + AC_POS_X);
    STFS(sp + 40, 0);
    LFS(2, R(31) + 176);
    LFS(0, R(28) + AC_POS_Y);
    STFS(sp + 44, 0);
    LFS(0, R(31) + 180);
    LFS(1, R(28) + AC_POS_Z);
    STFS(sp + 48, 1);
    LFS(1, R(28) + AC_POS_Z);
    FS(1, F(2) + F(1));
    STFS(sp + 48, 1);
    LFS(1, R(28) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    int skip_2 = 0;
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u8(R(28) + 2394);
        if (CMPS(R(0), 0) != 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            R(12) = gm_u32(R(28) + 1268);
            R(3) = R(28) + 1268;
            R(4) = R(30) + 68;
            R(6) = sp + 40;
            R(12) = gm_u32(R(12) + 160);
            R(7) = R(28) + AC_ANGLE_X;
            R(5) = 0;
            R(8) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x8085E140u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 1;
            gm_set_u8(R(28) + 2394, (uint8_t)R(0));
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        R(0) = 0;
        gm_set_u8(R(28) + 2394, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(28) + 2394);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(28) + 1268);
        R(3) = R(28) + 1268;
        R(4) = sp + 40;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 176);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x8085E180u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 80;
    R(3) = 1;
}

/* 0x8085E1A0: daManta_c::preDraw (vtable 0x8096C420 + 0x30) */
static void man_preDraw(GM_CTX) {
    I2_FN(0x8085E1A0u);
    NV_R(31, R(3));
    BL(0x8085E1B8u, hle_AlwaysDrawFlag);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085E1DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = MAN_SID_WAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085E1F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8085E220: daManta_c::draw (vtable 0x8096C420 + 0x2C) */
static void man_draw(GM_CTX) {
    I2_FN(0x8085E220u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085E23Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8085E250: daManta_c::doDelete (vtable 0x8096C420 + 0x14) */
static void man_doDelete(GM_CTX) {
    I2_FN(0x8085E250u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1552);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x8085E274u, fn_800DAED0);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 92);
        if (CMPS(R(30), 2) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8085E2A0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1736 (by use) */
static void man_calcModel_e2a0(GM_CTX) {
    I2_FN(0x8085E2A0u);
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
    LFS(0, R(3) + 1736);
    FS(0, F(1) + F(0));
    STFS(sp + 32, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x8085E300u, hle_fn_80064AF0);
    LFS(1, sp + 28);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    BL(0x8085E314u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8085E328u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8085E33Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8085E350u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x8085E35Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8085E368u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x8085E374u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x8085E37Cu, hle_fn_2_F0E00);
}

/* 0x8085E390: not read further (by use): calls setPosition__21RideableActorColliderFP7Point2dP7Point2d; fields + 1552, + 1644, + 1792, + 1796, + 1800, + 1804, + 1808, + 1812 */
static void man_5e390(GM_CTX) {
    I2_FN(0x8085E390u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 32;
    R(5) = sp + 24;
    NV_R(31, R(3));
    LFS(0, R(3) + 1812);
    LFS(1, R(3) + 1808);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    LFS(0, R(3) + 1804);
    LFS(1, R(3) + 1800);
    R(3) = R(3) + 1552;
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    BL(0x8085E3D4u, setPosition__21RideableActorColliderFP7Point2dP7Point2d_800DB590);
    R(12) = gm_u32(R(31) + 1552);
    R(3) = R(31) + 1552;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085E3E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 1804);
    R(3) = R(31) + 1644;
    LFS(1, R(31) + 1800);
    R(4) = sp + 16;
    STFS(sp + 16, 1);
    R(5) = sp + 8;
    STFS(sp + 20, 0);
    LFS(0, R(31) + 1796);
    LFS(1, R(31) + 1792);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x8085E418u, setPosition__21RideableActorColliderFP7Point2dP7Point2d_800DB590);
    R(12) = gm_u32(R(31) + 1644);
    R(3) = R(31) + 1644;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085E42Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8085E440: not read further (by use): calls testFlag__10daPlBase_cFi */
static void man_5e440(GM_CTX) {
    I2_FN(0x8085E440u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(29, R(3));
    NV_R(30, R(4));
    R(5) = R(3) + 2396;
    R(6) = R(3) + 2400;
    for (;;) {
        R(4) = gm_u8(R(5) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u8(R(5) + 0, (uint8_t)R(0));
        }
        R(5) = R(5) + 1;
        if (CMPU(R(5), R(6)) >= 0) break;
        GM_LOOP();
    }
    R(5) = R(3) + 2400;
    R(6) = R(3) + 2404;
    for (;;) {
        R(4) = gm_u8(R(5) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u8(R(5) + 0, (uint8_t)R(0));
        }
        R(5) = R(5) + 1;
        if (CMPU(R(5), R(6)) >= 0) break;
        GM_LOOP();
    }
    NV_R(24, R(3) + 1552);
    NV_R(23, R(3) + 1736);
    NV_R(25, 8);
    NV_R(27, 1);
    NV_R(28, 4);
    for (;;) {
        NV_R(22, gm_u32(R(24) + 16));
        for (;;) {
            if (CMPS(R(22), 0) == 0) break;
            GM_LOOP();
            NV_R(26, gm_u32(R(22) + 4));
            NV_R(21, 0);
            R(0) = gm_u8(R(26) + 908);
            if (CMPU(R(0), 0x1u) == 0) {
                R(12) = gm_u32(R(26) + 96);
                R(3) = R(26);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x8085E4F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                NV_R(31, gm_u8(R(3) + 0));
                NV_R(31, (int8_t)R(31));
                if (CMPU(R(31), 0x4u) < 0) {
                    R(3) = R(29) + R(31);
                    NV_R(21, R(26));
                    gm_set_u8(R(3) + 2396, (uint8_t)R(25));
                }
            }
            if (CMPS(R(21), 0) != 0) {
                NV_R(26, R(29) + R(31));
                R(0) = gm_u8(R(26) + 2400);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(21);
                    R(4) = 28;
                    BL(0x8085E534u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) != 0) {
                        gm_set_u32(R(30) + 0, R(27));
                        gm_set_u8(R(26) + 2400, (uint8_t)R(28));
                    }
                }
            }
            NV_R(22, gm_u32(R(22) + 12));
        }
        NV_R(24, R(24) + 92);
        if (CMPU(R(24), R(23)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29) + 2396;
    R(4) = R(29) + 2400;
    for (;;) {
        R(0) = gm_u8(R(3) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 1;
        } else {
            R(3) = R(3) + 1;
            if (CMPU(R(3), R(4)) < 0) { GM_LOOP(); continue; }
            R(3) = 0;
        }
        R(11) = sp + 64;
        return;
    }
}

/* 0x8085E5B0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, PSMTXMultVec_801C1160; fields + 172, + 176, + 840 */
static void man_5e5b0(GM_CTX) {
    I2_FN(0x8085E5B0u);
    gptr sp = gm_frame_sp;
    R(4) = 5;
    R(5) = sp + 96;
    NV_R(31, MAN_RO_9680);
    NV_R(29, R(3));
    R(3) = R(3) + 1008;
    BL(0x8085E5ECu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 96;
    R(4) = sp + 80;
    BL(0x8085E5F8u, hle_fn_8016F130);
    R(0) = gm_u8(R(29) + 840);
    R(4) = R(31) + 184;
    LFS(3, sp + 80);
    R(3) = R(29) + 1008;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, sp + 84);
    LFS(2, R(4) + R(0));
    R(5) = sp + 96;
    LFS(0, R(31) + 192);
    R(4) = 1;
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(sp + 80, 2);
    STFS(sp + 84, 0);
    LFS(1, R(29) + AC_POS_X);
    LFS(0, R(29) + AC_POS_Y);
    FS(1, F(2) - F(1));
    STFS(R(29) + 1808, 1);
    LFS(1, sp + 84);
    FS(0, F(1) - F(0));
    STFS(R(29) + 1812, 0);
    BL(0x8085E650u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(1, R(31) + 152);
    R(3) = sp + 96;
    LFS(0, R(31) + 196);
    R(4) = sp + 56;
    STFS(sp + 56, 1);
    R(5) = sp + 44;
    STFS(sp + 60, 0);
    STFS(sp + 64, 1);
    BL(0x8085E674u, PSMTXMultVec_801C1160);
    LFS(6, R(31) + 200);
    R(3) = R(29) + 1008;
    LFS(0, sp + 80);
    R(5) = sp + 96;
    LFS(2, sp + 44);
    R(4) = 1;
    LFS(1, sp + 84);
    FS(5, F(6) * F(0));
    FS(4, F(6) * F(2));
    LFS(0, sp + 48);
    FS(3, F(6) * F(1));
    LFS(1, R(29) + AC_POS_X);
    FS(2, F(6) * F(0));
    FS(4, F(5) + F(4));
    LFS(0, R(29) + AC_POS_Y);
    FS(2, F(3) + F(2));
    STFS(sp + 68, 4);
    FS(1, F(4) - F(1));
    STFS(sp + 72, 2);
    FS(0, F(2) - F(0));
    STFS(R(29) + 1800, 1);
    STFS(R(29) + 1804, 0);
    BL(0x8085E6D0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 96;
    R(4) = sp + 32;
    BL(0x8085E6DCu, hle_fn_8016F130);
    LFS(1, sp + 36);
    R(3) = R(29) + 1008;
    LFS(0, R(31) + 192);
    R(5) = sp + 96;
    LFS(2, sp + 32);
    R(4) = 1;
    FS(0, F(1) + F(0));
    STFS(sp + 36, 0);
    LFS(1, R(29) + AC_POS_X);
    LFS(0, R(29) + AC_POS_Y);
    FS(1, F(2) - F(1));
    STFS(R(29) + 1792, 1);
    LFS(1, sp + 36);
    FS(0, F(1) - F(0));
    STFS(R(29) + 1796, 0);
    BL(0x8085E71Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 96;
    R(4) = sp + 20;
    BL(0x8085E728u, hle_fn_8016F130);
    LFS(31, R(31) + 152);
    NV_R(31, R(29));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(29) + 1008;
        R(4) = R(30) + 2;
        R(5) = sp + 96;
        BL(0x8085E744u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = sp + 96;
        R(4) = sp + 8;
        BL(0x8085E750u, hle_fn_8016F130);
        LFS(1, sp + 8);
        LFS(0, sp + 20);
        FS(0, F(1) - F(0));
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 0)) {
            FU(0) = FU(0) ^ 0x8000000000000000ull;
        }
        NV_R(30, R(30) + 1);
        STFS(R(31) + 1816, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x8085E7A0: not read further (by use): no calls; fields + 256 */
static void man_5e7a0(GM_CTX) {
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = R(3) + 1874;
    R(3) = R(3) + 2386;
    for (;;) {
        st16(base, (R(4) + 0), R(0));
        R(4) = R(4) + 2;
        if (CMPU(R(4), R(3)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8085E7D0: not read further (by use): no calls; fields + 256, + 2388 */
static void man_5e7d0(GM_CTX) {
    R(6) = ld16(base, (R(3) + 2388));
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(6) = R(6) + 1;
    R(6) = R(6) & 0xFFu;
    st16(base, (R(3) + 2388), R(6));
    R(0) = rotl32(R(6), 1) & 0xFFFFFFFEu;
    R(4) = R(3) + R(0);
    R(3) = R(6);
    st16(base, (R(4) + 1874), R(5));
}

/* 0x8085E800: not read further (by use): calls man_5e7d0, __cvt_fp2unsigned; fields + 256 */
static void man_5e800(GM_CTX) {
    I2_FN(0x8085E800u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(26, R(3));
    BL(0x8085E824u, hle_fn_2_F1020);
    R(4) = 0x80940000u;
    NV_R(30, (int16_t)ld16(base, (R(26) + AC_ANGLE_X)));
    LFS(31, F_0_6);
    NV_R(31, R(3));
    NV_R(29, R(26) + 1816);
    NV_R(28, R(26) + 1866);
    NV_R(27, R(26) + 1874);
    for (;;) {
        LFS(0, R(29) + 0);
        FS(1, F(0) / F(31));
        BL(0x8085E84Cu, __cvt_fp2unsigned_802DCC4C);
        R(0) = R(31) - R(3);
        NV_R(29, R(29) + 4);
        R(0) = rotl32(R(0), 1) & 0x1FEu;
        R(3) = R(26) + R(0);
        R(3) = (int16_t)ld16(base, (R(3) + 1874));
        R(0) = R(3) - R(30);
        st16(base, (R(28) + 0), R(0));
        NV_R(28, R(28) + 2);
        NV_R(30, R(3));
        if (CMPU(R(28), R(27)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x8085E8A0: daManta_c::initializeState_Fly_Rise (its StateID's, sinit) */
static void man_initializeState_Fly_Rise(GM_CTX) {
    I2_FN(0x8085E8A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x43300000u;
    R(4) = 0x80940000u;
    R(12) = 16;
    LFS(8, F_0_6);
    R(6) = R(12) ^ 0x80000000u;
    R(7) = 0x80940000u;
    FU(7) = FU(8) ^ 0x8000000000000000ull;
    NV_R(31, 0x80940000u);
    NV_R(30, R(4) - 27008);
    LFS(4, R(30) + 12);
    R(10) = sp + 8;
    R(4) = 0;
    { uint32_t ea_ = (R(7) - 26800); FU(2) = ld64(base, ea_); }
    R(0) = -4864;
    R(11) = gm_u8(R(3) + 840);
    R(8) = sp + 16;
    LFS(6, R(30) + 4);
    NV_R(29, R(3));
    LFS(5, R(30) + 8);
    R(11) = rotl32(R(11), 2) & 0xFFFFFFFCu;
    R(9) = gm_u32(R(3) + 1852);
    gm_set_u32(sp + 36, R(6));
    R(7) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    LFS(3, R(31) - 26856);
    gm_set_u32(sp + 32, R(5));
    LFS(9, R(30) + 16);
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 44, R(6));
    FS(1, F(0) - F(2));
    gm_set_u32(sp + 40, R(5));
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    STFS(sp + 8, 8);
    FS(0, F(0) - F(2));
    STFS(sp + 12, 7);
    LFS(2, R(10) + R(11));
    STFS(sp + 16, 6);
    FS(1, F(2) / F(1));
    STFS(sp + 20, 5);
    STFS(sp + 24, 4);
    STFS(sp + 28, 4);
    LFS(2, R(8) + R(7));
    STFS(R(3) + 232, 3);
    FS(0, F(2) / F(0));
    STFS(R(3) + 236, 3);
    STFS(R(3) + 240, 3);
    gm_set_u32(R(3) + 1832, R(12));
    STFS(R(3) + 1780, 1);
    STFS(R(3) + 1788, 3);
    STFS(R(3) + 1784, 0);
    st16(base, (R(3) + 1860), R(4));
    STFS(R(3) + 284, 3);
    STFS(R(3) + 276, 9);
    st16(base, (R(3) + 256), R(0));
    BL(0x8085E990u, hle_fn_2_F0FF0);
    R(0) = 1;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x8085E9C0: daManta_c::finalizeState_Fly_Rise (its StateID's, sinit) */
static void man_finalizeState_Fly_Rise(GM_CTX) {
    return;
}

/* 0x8085E9D0: daManta_c::executeState_Fly_Rise (its StateID's, sinit) */
static void man_executeState_Fly_Rise(GM_CTX) {
    I2_FN(0x8085E9D0u);
    R(4) = 0;
    R(5) = 10;
    NV_R(31, R(3));
    R(3) = R(3) + AC_ANGLE_X;
    BL(0x8085E9FCu, hle_SmoothRotation__FPsss);
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(31, R(31) + AC_SPEED_Y);
            R(3) = R(31);
            BL(0x8085EA7Cu, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x8085EA84u, hle_UpdateObjectPosBasedOnSpeedValues_real);
            R(3) = 0x80940000u;
            LFS(1, F_0_9718);
            cr_fcmp(ctx, 0, F(31), F(1));
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(31) + AC_SPEED_Y);
                if (wm_fle(GM_PASS, 0, 1)) {
                    R(12) = gm_u32(R(31) + 916);
                    R(3) = R(31) + 916;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = MAN_SID_FLY_WAIT;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8085EAC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    LFS(1, R(31) + AC_SPEED_X);
    R(3) = R(31);
    LFS(0, R(31) + 1780);
    LFS(3, R(31) + AC_SPEED_Y);
    FS(4, F(1) + F(0));
    LFS(2, R(31) + 1784);
    LFS(1, R(31) + AC_SPEED_Z);
    LFS(0, R(31) + 1788);
    FS(2, F(3) + F(2));
    STFS(R(31) + AC_SPEED_X, 4);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_SPEED_Y, 2);
    STFS(R(31) + AC_SPEED_Z, 0);
    BL(0x8085EA4Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = gm_u32(R(31) + 1832);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1832, R(0));
    if (CR_BIT(ctx, 1)) {
        return;
    }
    R(3) = 0;
    R(0) = 2;
    st16(base, (R(31) + 1860), R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x8085EAE0: daManta_c::initializeState_Fly_Wait (its StateID's, sinit) */
static void man_initializeState_Fly_Wait(GM_CTX) {
    R(5) = 1;
    R(4) = 64;
    R(0) = 80;
    gm_set_u8(R(3) + 2391, (uint8_t)R(5));
    st16(base, (R(3) + 1860), R(4));
    gm_set_u32(R(3) + 1836, R(0));
}

/* 0x8085EB00: daManta_c::finalizeState_Fly_Wait (its StateID's, sinit) */
static void man_finalizeState_Fly_Wait(GM_CTX) {
    return;
}

/* 0x8085EB10: daManta_c::executeState_Fly_Wait (its StateID's, sinit) */
static void man_executeState_Fly_Wait(GM_CTX) {
    I2_FN(0x8085EB10u);
    NV_R(31, R(3));
    BL(0x8085EB28u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x8085EB30u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + AC_ANGLE_X;
    R(4) = 0;
    R(5) = 12;
    BL(0x8085EB40u, hle_SmoothRotation__FPsss);
    R(3) = gm_u32(R(31) + 1836);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1836, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MAN_SID_FLY_FALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x8085EB6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8085EB80: daManta_c::initializeState_Fly_Fall (its StateID's, sinit) */
static void man_initializeState_Fly_Fall(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(2, F_0_6);
    R(6) = 0;
    LFS(0, F_20);
    R(0) = 64;
    FU(1) = FU(2) ^ 0x8000000000000000ull;
    FS(3, F(2) / F(0));
    R(4) = gm_u8(R(3) + 840);
    STFS(sp + 8, 2);
    R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = sp + 8;
    STFS(sp + 12, 1);
    LFS(0, R(4) + R(5));
    st16(base, (R(3) + 1860), R(6));
    STFS(R(3) + AC_SPEED_MAX_X, 0);
    STFS(R(3) + AC_ACCEL_F, 3);
    gm_set_u8(R(3) + 2404, (uint8_t)R(0));
}

/* 0x8085EBE0: daManta_c::finalizeState_Fly_Fall (its StateID's, sinit) */
static void man_finalizeState_Fly_Fall(GM_CTX) {
    return;
}

/* 0x8085EBF0: daManta_c::executeState_Fly_Fall (its StateID's, sinit) */
static void man_executeState_Fly_Fall(GM_CTX) {
    I2_FN(0x8085EBF0u);
    NV_R(31, R(3));
    BL(0x8085EC08u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x8085EC10u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8085EC18u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + AC_ANGLE_X;
    R(4) = 5376;
    R(5) = 12;
    BL(0x8085EC28u, hle_SmoothRotation__FPsss);
    R(3) = gm_u8(R(31) + 2404);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u8(R(31) + 2404, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 2404);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(31) + 840);
        R(4) = 2000;
        if (CMPS(R(0), 0) != 0) {
            R(4) = -2000;
        }
        R(3) = R(31) + 2386;
        R(5) = 8;
        BL(0x8085EC68u, hle_SmoothRotation__FPsss);
    }
}

/* 0x8085EC80: daManta_c::initializeState_Wait (its StateID's, sinit) */
static void man_initializeState_Wait(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 24) & 0xFFF0u;
    gm_set_u32(R(3) + 1848, R(0));
}

/* 0x8085EC90: daManta_c::finalizeState_Wait (its StateID's, sinit) */
static void man_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8085ECA0: daManta_c::executeState_Wait (its StateID's, sinit) */
static void man_executeState_Wait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1848);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1848, R(0));
    if ((CR_BIT(ctx, 1))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MAN_SID_FLY_RISE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8085ECC8: (empty; no StateID or vtable here refers to it) (by use) */
static void man_noop_5ecc8(GM_CTX) {
    return;
}

/* 0x8085ECD0: not read further (by use): calls PSMTXCopy_801C0500, applyRotationZ__4mMtxFPs; fields + 4 */
static void man_5ecd0(GM_CTX) {
    I2_FN(0x8085ECD0u);
    gptr sp = gm_frame_sp;
    R(0) = R(4) - 2;
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    NV_R(30, R(5));
    if (!CR_BIT(ctx, 1)) {
        R(3) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        { uint32_t a_ = sp; R(4) = a_ + 0x10u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        R(3) = R(3) + R(0);
        NV_R(31, (int16_t)ld16(base, (R(3) + 1866)));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x8085ED14u, PSMTXCopy_801C0500);
        }
        st16(base, sp + 8, R(31));
        R(3) = sp + 16;
        R(4) = sp + 8;
        BL(0x8085ED24u, hle_applyRotationZ__4mMtxFPs);
        R(4) = gm_u32(R(30) + 0);
        R(3) = sp + 16;
        BL(0x8085ED30u, PSMTXCopy_801C0500);
    }
}

/* 0x8085ED50: daManta_c::dtor (vtable 0x8096C420 + 0x48) */
static void man_dtor(GM_CTX) {
    I2_FN(0x8085ED50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 8;
    R(4) = D_8076F3D0;
    R(6) = 3;
    R(3) = R(3) + 1792;
    BL(0x8085ED8Cu, __destroy_arr_802DCA98);
    R(3) = R(30) + 1552;
    R(4) = D_80801F80;
    R(5) = 92;
    R(6) = 2;
    BL(0x8085EDA4u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(30); R(3) = a_ + 0x4F4u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8085EDB8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(30) + 1224;
    R(4) = -1;
    BL(0x8085EDC4u, hle___dt__Q23m3d11anmTexSrt_cFv);
    { uint32_t a_ = R(30); R(3) = a_ + 0x4A0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8085EDD4u, hle___dt__Q23m3d6banm_cFv);
    }
    R(3) = R(30) + 1072;
    R(4) = D_807B8900;
    R(5) = 56;
    R(6) = 2;
    BL(0x8085EDECu, __destroy_arr_802DCA98);
    R(3) = R(30) + 1008;
    R(4) = -1;
    BL(0x8085EDF8u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    R(4) = -1;
    BL(0x8085EE04u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8085EE10u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8085EE20u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8085EE60: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void man_sinit(GM_CTX) {
    I2_FN(0x8085EE60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, MAN_PROFILE);
    R(4) = 0x80940000u;
    R(7) = R(29) + 592;
    NV_R(28, MAN_BSS_C7C0);
    R(6) = R(29) + 604;
    LFS(1, F_0_9718);
    R(3) = 0x80940000u;
    R(5) = R(29) + 616;
    NV_R(27, gm_u32(R(29) + 592));
    NV_R(30, R(28) + 0);
    LFS(0, F_16);
    R(4) = R(29) + 736;
    R(12) = gm_u32(R(7) + 4);
    R(3) = R(28) + 24;
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 604);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 616);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(28) + 0, 1);
    STFS(R(30) + 4, 0);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x8085EF00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 24;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, MAN_DATA_C718);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80860000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 3648;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 8;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x8085EF68u, __register_global_object_8076D820);
    R(3) = R(29) + 628;
    R(6) = R(29) + 640;
    R(5) = R(29) + 652;
    NV_R(27, gm_u32(R(29) + 628));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 764;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 88;
    R(10) = gm_u32(R(29) + 640);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 652);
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
    BL(0x8085EFC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 88;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 3648;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 72;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x8085F024u, __register_global_object_8076D820);
    R(3) = R(29) + 664;
    R(6) = R(29) + 676;
    R(5) = R(29) + 688;
    NV_R(27, gm_u32(R(29) + 664));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 792;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 152;
    R(10) = gm_u32(R(29) + 676);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 688);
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
    BL(0x8085F084u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 152;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 3648;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 136;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x8085F0E0u, __register_global_object_8076D820);
    R(3) = R(29) + 700;
    R(6) = R(29) + 712;
    R(5) = R(29) + 724;
    NV_R(27, gm_u32(R(29) + 700));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 824;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 216;
    R(10) = gm_u32(R(29) + 712);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 724);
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
    BL(0x8085F140u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 216;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 3648;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 200;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 216, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8085F19Cu, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x8085F340: the profile's build (MANTA_MGR): new daMantaMgr_c, its constructor inlined (the vtable 0x8096C75C) */
static void mm_build(GM_CTX) {
    I2_FN(0x8085F340u);
    R(3) = 1184;
    BL(0x8085F358u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8085F368u, hle___ct__13dStageActor_cFv);
        R(3) = MM_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(3) = R(31) + 924;
        R(4) = FN_MM_NOOP_5F3B0;
        R(5) = FN_MM_5F3C0;
        R(6) = 16;
        R(7) = 16;
        BL(0x8085F394u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x8085F3B0: (empty; no StateID or vtable here refers to it) (by use) */
static void mm_noop_5f3b0(GM_CTX) {
    return;
}

/* 0x8085F3C0: not read further (by use): calls __dl__FPv */
static void mm_5f3c0(GM_CTX) {
    I2_FN(0x8085F3C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8085F3E8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8085F400: daMantaMgr_c::create (vtable 0x8096C75C + 0x8) */
static void mm_create(GM_CTX) {
    I2_FN(0x8085F400u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(1, F_128);
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    LFS(0, F_80);
    R(0) = gm_u32(R(3) + FB_PARAM);
    FS(0, F(1) + F(0));
    LFS(1, F_256);
    R(0) = rotl32(R(0), 24) & 0xFFF0u;
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(3) + 824, 1);
    STFS(R(3) + 828, 1);
    STFS(R(3) + 832, 0);
    STFS(R(3) + 836, 0);
    gm_set_u32(R(3) + 916, R(0));
    BL(0x8085F460u, hle_fn_2_F1FE0);
    R(0) = gm_u32(R(31) + 920);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x8085F478u, hle_Delete__13dStageActor_cFUc);
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x8085F488u, hle_fn_2_F1EB0);
        R(3) = 1;
    }
}

/* 0x8085F4A0: daMantaMgr_c::execute (vtable 0x8096C75C + 0x20) */
static void mm_execute(GM_CTX) {
    I2_FN(0x8085F4A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8085F4B8u, hle_fn_2_F1D80);
    R(3) = R(31);
    R(4) = 0;
    BL(0x8085F4C4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8085F4E0: daMantaMgr_c::draw (vtable 0x8096C75C + 0x2C) */
static void mm_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8085F4F0: daMantaMgr_c::deleteReady (vtable 0x8096C75C + 0x38) */
static void mm_deleteReady(GM_CTX) {
    return;
}

/* 0x8085F500: daMantaMgr_c::doDelete (vtable 0x8096C75C + 0x14) */
static void mm_doDelete(GM_CTX) {
    I2_FN(0x8085F500u);
    BL(0x8085F510u, hle_fn_2_F1DD0);
    R(3) = 1;
}

/* 0x8085F530: not read further (by use): calls mm_5f5d0, mm_5f660; fields + 4, + 916 */
static void mm_5f530(GM_CTX) {
    I2_FN(0x8085F530u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 916);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 916, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 24) & 0xFFF0u;
        gm_set_u32(R(3) + 916, R(0));
        BL(0x8085F564u, hle_fn_2_F1E20);
        R(3) = R(31);
        BL(0x8085F56Cu, hle_fn_2_F1EB0);
    }
}

/* 0x8085F580: not read further (by use): calls fn_801625B0, Delete__7fBase_cFv, fn_801625D0 */
static void mm_5f580(GM_CTX) {
    I2_FN(0x8085F580u);
    BL(0x8085F594u, hle_fn_801625B0);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x8085F5A4u, hle_Delete__7fBase_cFv);
        R(3) = R(31);
        BL(0x8085F5ACu, hle_fn_801625D0);
        NV_R(31, R(3));
    }
}

/* 0x8085F5D0: not read further (by use): calls fn_801625B0, Delete__7fBase_cFv, fn_801625D0 */
static void mm_5f5d0(GM_CTX) {
    I2_FN(0x8085F5D0u);
    BL(0x8085F5E8u, hle_fn_801625B0);
    NV_R(30, R(3));
    NV_R(31, 0x809A0000u);
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085F608u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) - 14184;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085F61Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x8085F634u, hle_Delete__7fBase_cFv);
        }
        R(3) = R(30);
        BL(0x8085F63Cu, hle_fn_801625D0);
        NV_R(30, R(3));
    }
}

/* 0x8085F660: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 841, + 920 */
static void mm_5f660(GM_CTX) {
    I2_FN(0x8085F660u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    NV_R(29, 0x80310000u);
    { uint32_t ea_ = (R(5) - 26776); FU(30) = ld64(base, ea_); }
    LFS(31, R(4) - 26780);
    NV_R(26, R(3));
    NV_R(29, R(29) - 24512);
    NV_R(28, R(3) + 924);
    NV_R(27, 0);
    NV_R(30, 0);
    NV_R(31, 0x43300000u);
    for (;;) {
        R(0) = gm_u32(R(26) + 920);
        if (CMPS(R(27), R(0)) >= 0) break;
        GM_LOOP();
        LFS(0, R(28) + 8);
        R(4) = R(26);
        LFS(1, R(28) + 4);
        R(6) = sp + 8;
        LFS(2, R(28) + 0);
        R(3) = 527;
        STFS(sp + 8, 2);
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        R(0) = gm_u32(R(28) + 12);
        R(5) = R(0) | 0x80000000u;
        BL(0x8085F6ECu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(26) + 841);
            gm_set_u8(R(3) + 841, (uint8_t)R(0));
            gm_set_u8(R(3) + 870, (uint8_t)R(30));
            R(0) = ld16(base, (R(29) + 8996));
            st16(base, (R(3) + 868), R(0));
            R(0) = gm_u32(R(29) + 8980);
            gm_set_u32(sp + 32, R(31));
            R(0) = R(0) ^ 0x80000000u;
            R(4) = gm_u32(R(29) + 8984);
            gm_set_u32(sp + 36, R(0));
            R(0) = R(4) ^ 0x80000000u;
            { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
            gm_set_u32(sp + 28, R(0));
            FS(0, F(0) - F(30));
            gm_set_u32(sp + 24, R(31));
            FS(2, F(31) * F(0));
            { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
            FS(0, F(1) - F(30));
            STFS(R(3) + 792, 2);
            FS(0, F(31) * F(0));
            STFS(R(3) + 796, 0);
        }
        NV_R(28, R(28) + 16);
        NV_R(27, R(27) + 1);
    }
    R(11) = sp + 64;
}

/* 0x8085F790: not read further (by use): calls fn_8008E770; fields + 4, + 841, + 920 */
static void mm_5f790(GM_CTX) {
    I2_FN(0x8085F790u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24120);
    R(5) = gm_u32(R(5) - 24936);
    NV_R(24, R(3));
    R(0) = gm_u8(R(4) + 4622);
    R(6) = MM_RO_9760;
    R(0) = ((int32_t)R(0) * 944);
    NV_R(29, R(5) + R(0));
    R(0) = gm_u32(R(29) + 44);
    if (CMPS(R(0), 0) == 0) {
        NV_R(29, 0);
    }
    NV_R(28, gm_u32(R(29) + 36));
    R(0) = gm_u32(R(3) + 4);
    R(4) = 0;
    NV_R(27, gm_u32(R(29) + 148));
    NV_R(30, DACTORDATA_C_L_ACTOR_DATA_TBL);
    { uint32_t ea_ = (R(6) + 8); FU(28) = ld64(base, ea_); }
    NV_R(26, R(0) & 0xFu);
    gm_set_u32(R(3) + 920, R(4));
    NV_R(25, 0);
    LFS(30, R(6) + 20);
    NV_R(31, 0x43300000u);
    LFS(29, R(6) + 16);
    LFS(31, R(6) + 24);
    for (;;) {
        if (CMPS(R(25), R(27)) >= 0) break;
        GM_LOOP();
        R(3) = ld16(base, (R(28) + 0));
        R(0) = gm_u32(R(28) + 8);
        cr_cmp_u(ctx, 0, R(3), 0xE0u);
        R(0) = R(0) & 0xFu;
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(0), R(26)) == 0) {
                R(0) = ((int32_t)R(3) * 40);
                R(4) = ld16(base, (R(28) + 2));
                gm_set_u32(sp + 24, R(31));
                R(3) = R(30) + R(0);
                gm_set_u32(sp + 32, R(31));
                R(0) = gm_u32(R(3) + 4);
                R(3) = gm_u32(R(3) + 8);
                R(0) = R(4) + R(0);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 28, R(0));
                { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
                FS(0, F(0) - F(28));
                STFS(sp + 8, 0);
                R(0) = ld16(base, (R(28) + 4));
                R(0) = R(0) - R(3);
                R(0) = (uint32_t)-(int32_t)R(0);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 36, R(0));
                { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                FS(0, F(0) - F(28));
                STFS(sp + 12, 0);
                R(0) = gm_u8(R(28) + 13);
                if (CMPS(R(0), 0) != 0) {
                    STFS(sp + 16, 29);
                } else {
                    STFS(sp + 16, 30);
                }
                R(0) = gm_u32(R(24) + 920);
                R(3) = R(29);
                gm_set_u32(sp + 32, R(31));
                R(4) = sp + 8;
                R(0) = R(0) & 0x3u;
                LFS(0, sp + 16);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 36, R(0));
                { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
                FS(1, F(1) - F(28));
                FS(1, F(31) * F(1));
                FS(0, F(0) + F(1));
                STFS(sp + 16, 0);
                NV_R(23, gm_u8(R(24) + 841));
                BL(0x8085F900u, hle_fn_8008E770);
                R(0) = R(3) & 0xFFu;
                if (CMPU(R(0), R(23)) == 0) {
                    R(0) = gm_u32(R(24) + 920);
                    LFS(0, sp + 8);
                    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
                    R(3) = R(24) + R(0);
                    STFS(R(3) + 924, 0);
                    LFS(0, sp + 12);
                    STFS(R(3) + 928, 0);
                    LFS(0, sp + 16);
                    STFS(R(3) + 932, 0);
                    R(0) = gm_u32(R(24) + 920);
                    R(4) = gm_u32(R(28) + 8);
                    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
                    R(3) = R(24) + R(0);
                    gm_set_u32(R(3) + 936, R(4));
                    R(3) = gm_u32(R(24) + 920);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(24) + 920, R(0));
                }
            }
        }
        NV_R(28, R(28) + 16);
        NV_R(25, R(25) + 1);
    }
    R(11) = sp + 80;
}

/* 0x8085F9A0: daMantaMgr_c::dtor (vtable 0x8096C75C + 0x48) */
static void mm_dtor(GM_CTX) {
    I2_FN(0x8085F9A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 16;
        R(4) = FN_MM_5F3C0;
        R(6) = 16;
        R(3) = R(3) + 924;
        BL(0x8085F9DCu, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8085F9E8u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8085F9F8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8085FA20: the profile's build (MANTA_MGR2): new daMantaMgr2_c, its constructor inlined (the vtable 0x8096C840) */
static void mam_build(GM_CTX) {
    I2_FN(0x8085FA20u);
    R(3) = 2016;
    BL(0x8085FA38u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8085FA48u, __ct__13dActorState_cFv_80066FC0);
        R(3) = MAM_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(3) = R(31) + 988;
        R(4) = FN_MAM_NOOP_5FAA0;
        R(5) = FN_MAM_5FAB0;
        R(6) = 16;
        R(7) = 64;
        BL(0x8085FA74u, __construct_array_802DC9A0);
        R(0) = 0;
        gm_set_u32(R(31) + 2012, R(0));
    }
    R(3) = R(31);
}

/* 0x8085FAA0: (empty; no StateID or vtable here refers to it) (by use) */
static void mam_noop_5faa0(GM_CTX) {
    return;
}

/* 0x8085FAB0: not read further (by use): calls __dl__FPv */
static void mam_5fab0(GM_CTX) {
    I2_FN(0x8085FAB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8085FAD8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8085FAF0: daMantaMgr2_c::create (vtable 0x8096C840 + 0x8) */
static void mam_create(GM_CTX) {
    I2_FN(0x8085FAF0u);
    NV_R(31, R(3));
    BL(0x8085FB08u, hle_fn_2_F25F0);
    R(0) = gm_u32(R(31) + 984);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x8085FB20u, hle_Delete__13dStageActor_cFUc);
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x8085FB30u, hle_fn_2_F2490);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MAM_SID_READY;
        ctx->ctr = R(12);
        { ctx->lr = 0x8085FB4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x8085FB70: daMantaMgr2_c::execute (vtable 0x8096C840 + 0x20) */
static void mam_execute(GM_CTX) {
    I2_FN(0x8085FB70u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085FB8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8085FBA0: daMantaMgr2_c::draw (vtable 0x8096C840 + 0x2C) */
static void mam_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8085FBB0: daMantaMgr2_c::deleteReady (vtable 0x8096C840 + 0x38) */
static void mam_deleteReady(GM_CTX) {
    return;
}

/* 0x8085FBC0: daMantaMgr2_c::doDelete (vtable 0x8096C840 + 0x14) */
static void mam_doDelete(GM_CTX) {
    I2_FN(0x8085FBC0u);
    BL(0x8085FBD0u, hle_fn_2_F2440);
    R(3) = 1;
}

/* 0x8085FBF0: not read further (by use): calls fn_801625B0, Delete__7fBase_cFv, fn_801625D0 */
static void mam_5fbf0(GM_CTX) {
    I2_FN(0x8085FBF0u);
    BL(0x8085FC04u, hle_fn_801625B0);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x8085FC14u, hle_Delete__7fBase_cFv);
        R(3) = R(31);
        BL(0x8085FC1Cu, hle_fn_801625D0);
        NV_R(31, R(3));
    }
}

/* 0x8085FC40: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 841, + 984 */
static void mam_5fc40(GM_CTX) {
    I2_FN(0x8085FC40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    NV_R(28, 0x80310000u);
    { uint32_t ea_ = (R(5) - 26744); FU(30) = ld64(base, ea_); }
    LFS(31, R(4) - 26752);
    NV_R(31, R(3));
    NV_R(28, R(28) - 24512);
    NV_R(25, R(3) + 988);
    NV_R(27, 0);
    NV_R(26, 0);
    NV_R(24, 0);
    NV_R(29, 0);
    NV_R(30, 0x43300000u);
    for (;;) {
        R(0) = gm_u32(R(31) + 984);
        if (CMPS(R(24), R(0)) >= 0) break;
        GM_LOOP();
        LFS(0, R(25) + 8);
        R(4) = R(31);
        LFS(1, R(25) + 4);
        R(6) = sp + 8;
        LFS(2, R(25) + 0);
        R(3) = 527;
        STFS(sp + 8, 2);
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        R(0) = gm_u32(R(25) + 12);
        NV_R(23, R(0) | 0x80000000u);
        R(5) = R(23);
        BL(0x8085FCD8u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        if (CMPS(R(3), 0) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
            R(0) = rotl32(R(23), 20) & 0xFFFu;
            int skip_3 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(0), R(26)) < 0) skip_3 = 1;
            }
            if (!skip_3) {
                NV_R(27, R(3));
                NV_R(26, R(0));
            }
            R(0) = gm_u8(R(31) + 841);
            gm_set_u8(R(3) + 841, (uint8_t)R(0));
            gm_set_u8(R(3) + 870, (uint8_t)R(29));
            R(0) = ld16(base, (R(28) + 8996));
            st16(base, (R(3) + 868), R(0));
            R(0) = gm_u32(R(28) + 8980);
            gm_set_u32(sp + 32, R(30));
            R(0) = R(0) ^ 0x80000000u;
            R(4) = gm_u32(R(28) + 8984);
            gm_set_u32(sp + 36, R(0));
            R(0) = R(4) ^ 0x80000000u;
            { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
            gm_set_u32(sp + 28, R(0));
            FS(0, F(0) - F(30));
            gm_set_u32(sp + 24, R(30));
            FS(2, F(31) * F(0));
            { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
            FS(0, F(1) - F(30));
            STFS(R(3) + 792, 2);
            FS(0, F(31) * F(0));
            STFS(R(3) + 796, 0);
        }
        NV_R(25, R(25) + 16);
        NV_R(24, R(24) + 1);
    }
    R(0) = gm_u32(R(27) + 0);
    gm_set_u32(R(31) + 2012, R(0));
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 80;
}

/* 0x8085FDA0: not read further (by use): calls fn_8008E770; fields + 4, + 841, + 984 */
static void mam_5fda0(GM_CTX) {
    I2_FN(0x8085FDA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24120);
    R(5) = gm_u32(R(5) - 24936);
    NV_R(24, R(3));
    R(0) = gm_u8(R(4) + 4622);
    R(6) = MAM_RO_9780;
    R(0) = ((int32_t)R(0) * 944);
    NV_R(29, R(5) + R(0));
    R(0) = gm_u32(R(29) + 44);
    if (CMPS(R(0), 0) == 0) {
        NV_R(29, 0);
    }
    NV_R(28, gm_u32(R(29) + 36));
    R(0) = gm_u32(R(3) + 4);
    R(4) = 0;
    NV_R(27, gm_u32(R(29) + 148));
    NV_R(30, DACTORDATA_C_L_ACTOR_DATA_TBL);
    { uint32_t ea_ = (R(6) + 8); FU(28) = ld64(base, ea_); }
    NV_R(26, R(0) & 0xFu);
    gm_set_u32(R(3) + 984, R(4));
    NV_R(25, 0);
    LFS(30, R(6) + 20);
    NV_R(31, 0x43300000u);
    LFS(29, R(6) + 16);
    LFS(31, R(6) + 24);
    for (;;) {
        if (CMPS(R(25), R(27)) >= 0) break;
        GM_LOOP();
        R(3) = ld16(base, (R(28) + 0));
        R(0) = gm_u32(R(28) + 8);
        cr_cmp_u(ctx, 0, R(3), 0xE0u);
        R(0) = R(0) & 0xFu;
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(0), R(26)) == 0) {
                R(0) = ((int32_t)R(3) * 40);
                R(4) = ld16(base, (R(28) + 2));
                gm_set_u32(sp + 24, R(31));
                R(3) = R(30) + R(0);
                gm_set_u32(sp + 32, R(31));
                R(0) = gm_u32(R(3) + 4);
                R(3) = gm_u32(R(3) + 8);
                R(0) = R(4) + R(0);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 28, R(0));
                { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
                FS(0, F(0) - F(28));
                STFS(sp + 8, 0);
                R(0) = ld16(base, (R(28) + 4));
                R(0) = R(0) - R(3);
                R(0) = (uint32_t)-(int32_t)R(0);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 36, R(0));
                { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                FS(0, F(0) - F(28));
                STFS(sp + 12, 0);
                R(0) = gm_u8(R(28) + 13);
                if (CMPS(R(0), 0) != 0) {
                    STFS(sp + 16, 29);
                } else {
                    STFS(sp + 16, 30);
                }
                R(0) = gm_u32(R(24) + 984);
                R(3) = R(29);
                gm_set_u32(sp + 32, R(31));
                R(4) = sp + 8;
                R(0) = R(0) & 0x3u;
                LFS(0, sp + 16);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 36, R(0));
                { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
                FS(1, F(1) - F(28));
                FS(1, F(31) * F(1));
                FS(0, F(0) + F(1));
                STFS(sp + 16, 0);
                NV_R(23, gm_u8(R(24) + 841));
                BL(0x8085FF10u, hle_fn_8008E770);
                R(0) = R(3) & 0xFFu;
                if (CMPU(R(0), R(23)) == 0) {
                    R(0) = gm_u32(R(24) + 984);
                    LFS(0, sp + 8);
                    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
                    R(3) = R(24) + R(0);
                    STFS(R(3) + 988, 0);
                    LFS(0, sp + 12);
                    STFS(R(3) + 992, 0);
                    LFS(0, sp + 16);
                    STFS(R(3) + 996, 0);
                    R(0) = gm_u32(R(24) + 984);
                    R(4) = gm_u32(R(28) + 8);
                    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
                    R(3) = R(24) + R(0);
                    gm_set_u32(R(3) + 1000, R(4));
                    R(3) = gm_u32(R(24) + 984);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(24) + 984, R(0));
                }
            }
        }
        NV_R(28, R(28) + 16);
        NV_R(25, R(25) + 1);
    }
    R(11) = sp + 80;
}

/* 0x8085FFB0: not read further (by use): calls fn_801625B0, fn_801625D0 */
static void mam_5ffb0(GM_CTX) {
    I2_FN(0x8085FFB0u);
    BL(0x8085FFC0u, hle_fn_801625B0);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 2392);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 1;
            return;
        }
        BL(0x8085FFDCu, hle_fn_801625D0);
    }
    R(3) = 0;
}

/* 0x80860000: daMantaMgr2_c::initializeState_Ready (its StateID's, sinit) */
static void mam_initializeState_Ready(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 12) & 0xFF0u;
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x80860010: daMantaMgr2_c::finalizeState_Ready (its StateID's, sinit) */
static void mam_finalizeState_Ready(GM_CTX) {
    return;
}

/* 0x80860020: daMantaMgr2_c::executeState_Ready (its StateID's, sinit) */
static void mam_executeState_Ready(GM_CTX) {
    I2_FN(0x80860020u);
    NV_R(31, R(3));
    BL(0x80860038u, hle_fn_2_F2800);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MAM_SID_RUN;
        ctx->ctr = R(12);
        { ctx->lr = 0x8086005Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(31) + 976);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 976, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(31) + FB_PARAM);
        R(3) = R(31);
        R(0) = rotl32(R(0), 12) & 0xFF0u;
        gm_set_u32(R(31) + 976, R(0));
        BL(0x80860084u, hle_fn_2_F2440);
        R(3) = R(31);
        BL(0x8086008Cu, hle_fn_2_F2490);
    }
}

/* 0x808600A0: daMantaMgr2_c::initializeState_Run (its StateID's, sinit) */
static void mam_initializeState_Run(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 24) & 0xFFF0u;
    gm_set_u32(R(3) + 980, R(0));
}

/* 0x808600B0: daMantaMgr2_c::finalizeState_Run (its StateID's, sinit) */
static void mam_finalizeState_Run(GM_CTX) {
    return;
}

/* 0x808600C0: daMantaMgr2_c::executeState_Run (its StateID's, sinit) */
static void mam_executeState_Run(GM_CTX) {
    I2_FN(0x808600C0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 980);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 980, R(0));
    if (!CR_BIT(ctx, 1)) {
        BL(0x808600E8u, hle_fn_2_F2440);
        R(3) = R(31);
        BL(0x808600F0u, hle_fn_2_F2490);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MAM_SID_READY;
        ctx->ctr = R(12);
        { ctx->lr = 0x8086010Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80860120: daMantaMgr2_c::dtor (vtable 0x8096C840 + 0x48) */
static void mam_dtor(GM_CTX) {
    I2_FN(0x80860120u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 16;
        R(4) = FN_MAM_5FAB0;
        R(6) = 64;
        R(3) = R(3) + 988;
        BL(0x8086015Cu, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80860168u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80860178u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808601A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mam_sinit(GM_CTX) {
    I2_FN(0x808601A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, MAM_PROFILE);
    R(3) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 240));
    R(6) = R(29) + 252;
    R(5) = R(29) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MAM_BSS_C8C8);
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
    BL(0x80860224u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, MAM_DATA_C9A4);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80860000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 864;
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
    BL(0x8086028Cu, __register_global_object_8076D820);
    R(3) = R(29) + 276;
    R(6) = R(29) + 288;
    R(5) = R(29) + 300;
    NV_R(27, gm_u32(R(29) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 344;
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
    BL(0x808602ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 864;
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
    BL(0x80860348u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x808604E0: the profile's build (MD_ACTOR): new daMdActor_c, its constructor inlined (the vtable 0x8096E8A0) */
static void md_build(GM_CTX) {
    I2_FN(0x808604E0u);
    R(3) = 0x10000u;
    R(3) = R(3) - 16704;
    BL(0x808604FCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        return;
    }
    BL(0x8086050Cu, fn_800CD710);
    R(3) = R(31) + 312;
    R(4) = MD_VTABLE;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x80860520u, __ct__16dHeapAllocator_cFv_80069020);
    R(5) = R(31) + 344;
    R(3) = R(31) + 500;
    cr_cmp_u(ctx, 0, R(5), R(3));
    R(0) = 0;
    gm_set_u32(R(31) + 340, R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = R(31) + 344;
        R(4) = R(31) + 468;
        cr_cmp_u(ctx, 0, R(0), R(3));
        R(3) = 0;
        R(0) = 0;
        if (!CR_BIT(ctx, 1)) {
            R(3) = 1;
        }
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
        }
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(4) + 31;
            R(3) = 0;
            R(0) = R(0) - R(5);
            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
            ctx->ctr = R(0);
            if (CMPU(R(5), R(4)) < 0) {
                for (;;) {
                    gm_set_u32(R(5) + 0, R(3));
                    gm_set_u32(R(5) + 4, R(3));
                    gm_set_u32(R(5) + 8, R(3));
                    gm_set_u32(R(5) + 12, R(3));
                    gm_set_u32(R(5) + 16, R(3));
                    gm_set_u32(R(5) + 20, R(3));
                    gm_set_u32(R(5) + 24, R(3));
                    gm_set_u32(R(5) + 28, R(3));
                    R(5) = R(5) + 32;
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
        R(3) = R(31) + 500;
        R(4) = 0;
        R(0) = R(3) + 3;
        R(0) = R(0) - R(5);
        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
        ctx->ctr = R(0);
        if (CMPU(R(5), R(3)) < 0) {
            for (;;) {
                gm_set_u32(R(5) + 0, R(4));
                R(5) = R(5) + 4;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(3) = R(31) + 500;
    R(6) = 64;
    R(4) = D_80169CD0;
    R(5) = D_80169D20;
    R(7) = 40;
    BL(0x808605F8u, __construct_array_802DC9A0);
    R(3) = R(31) + 3060;
    R(6) = 56;
    R(4) = FN_MAN___CT__Q23M3D8ANMCHR_CFV;
    R(5) = D_807B8900;
    R(7) = 240;
    BL(0x80860618u, __construct_array_802DC9A0);
    R(3) = R(31) + 16500;
    R(6) = 44;
    R(4) = D_80836C20;
    R(5) = D_80166A70;
    R(7) = 240;
    BL(0x80860638u, __construct_array_802DC9A0);
    R(3) = R(31) + 27060;
    R(6) = 44;
    R(4) = FN_MD___CT__Q23M3D11ANMTEXSRT_CFV;
    R(5) = D_801676A0;
    R(7) = 240;
    BL(0x80860658u, __construct_array_802DC9A0);
    R(3) = R(31) + 0x10000u;
    R(6) = 44;
    R(4) = FN_MD_60710;
    R(7) = 240;
    R(5) = D_80165E70;
    R(3) = R(3) - 27916;
    BL(0x8086067Cu, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808606A0: __ct__Q23m3d11anmTexSrt_cFv (the symbol's name) */
static void md___ct__Q23m3d11anmTexSrt_cFv(GM_CTX) {
    I2_FN(0x808606A0u);
    R(4) = D_803295D8;
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + FB_PARAM, R(31));
    gm_set_u32(R(3) + FB_PROF_NAME, R(31));
    R(3) = R(3) + 12;
    BL(0x808606D8u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(30) + 40, R(31));
    R(3) = D_80329578;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(30);
}

/* 0x80860710: not read further (by use): calls __ct__12mAllocator_cFv */
static void md_60710(GM_CTX) {
    I2_FN(0x80860710u);
    R(4) = D_803295D8;
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + FB_PARAM, R(31));
    gm_set_u32(R(3) + FB_PROF_NAME, R(31));
    R(3) = R(3) + 12;
    BL(0x80860748u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(30) + 40, R(31));
    R(3) = D_80329518;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(30);
}

/* 0x80860780: daMdActor_c::create (vtable 0x8096E8A0 + 0x8) */
static void md_create(GM_CTX) {
    I2_FN(0x80860780u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(23, R(3));
    NV_R(29, MD_PROFILE);
    BL(0x808607A4u, hle_fn_2_F3230);
    NV_R(26, R(23) + 500);
    NV_R(31, R(23) + 0x10000u);
    NV_R(25, 0);
    NV_R(30, D_802F8FF0);
    for (;;) {
        R(0) = gm_u32(R(31) - 16708);
        if (CMPS(R(25), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(26);
        BL(0x808607C4u, hle_fn_80168400);
        gm_set_u32(sp + 16, R(3));
        R(4) = R(26);
        R(3) = R(29) + 7668;
        R(5) = 0;
        BL(0x808607D8u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7676;
        R(5) = 0;
        BL(0x808607E8u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7684;
        R(5) = 0;
        BL(0x808607F8u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7692;
        R(5) = 0;
        BL(0x80860808u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7700;
        R(5) = 0;
        BL(0x80860818u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7708;
        R(5) = 0;
        BL(0x80860828u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7716;
        R(5) = 0;
        BL(0x80860838u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7724;
        R(5) = 0;
        BL(0x80860848u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7732;
        R(5) = 0;
        BL(0x80860858u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7740;
        R(5) = 0;
        BL(0x80860868u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7748;
        R(5) = 0;
        BL(0x80860878u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7756;
        R(5) = 0;
        BL(0x80860888u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7764;
        R(5) = 0;
        BL(0x80860898u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7772;
        R(5) = 0;
        BL(0x808608A8u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7784;
        R(5) = 0;
        BL(0x808608B8u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7792;
        R(5) = 0;
        BL(0x808608C8u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7800;
        R(5) = 0;
        BL(0x808608D8u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7808;
        R(5) = 0;
        BL(0x808608E8u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7816;
        R(5) = 0;
        BL(0x808608F8u, hle_fn_80164C50);
        R(4) = R(26);
        R(3) = R(29) + 7824;
        R(5) = 0;
        BL(0x80860908u, hle_fn_80164C50);
        NV_R(24, 0);
        for (;;) {
            R(3) = sp + 16;
            BL(0x80860998u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
            if (CMPU(R(24), R(3)) >= 0) break;
            GM_LOOP();
            NV_R(28, gm_u32(R(23) + 504));
            NV_R(27, 0);
            if (CMPS(R(28), 0) != 0) {
                gm_set_u32(sp + 8, R(30));
                R(3) = R(28);
                R(4) = sp + 8;
                R(12) = gm_u32(R(28) + 0);
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                { ctx->lr = 0x8086093Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    NV_R(27, 1);
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            R(3) = sp + 20;
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(28);
            } else {
                R(4) = 0;
            }
            R(5) = R(24);
            BL(0x80860968u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
            R(3) = sp + 20;
            R(4) = 0;
            BL(0x80860974u, hle_GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            gm_set_u32(sp + 12, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = sp + 12;
                R(4) = 0;
                BL(0x8086098Cu, hle_SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi);
            }
            NV_R(24, R(24) + 1);
        }
        NV_R(26, R(26) + 64);
        NV_R(23, R(23) + 64);
        NV_R(25, R(25) + 1);
    }
    R(11) = sp + 112;
    R(3) = 1;
}

/* 0x808609E0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, memcmp__FPCvPCvUi, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void md_createModel_9e0(GM_CTX) {
    I2_FN(0x808609E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(16, R(3));
    NV_R(27, MD_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 312;
    BL(0x80860A1Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24136);
    R(0) = gm_u32(R(3) + 408);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_4 = 0;
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(16) + 0x10000u;
        R(4) = R(27) + 1320;
        R(0) = 33;
        gm_set_u32(R(3) - 16712, R(4));
        gm_set_u32(R(3) - 16708, R(0));
        skip_4 = 1;
    }
    if (!skip_4) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(16) + 0x10000u;
            R(4) = R(27) + 5072;
            R(0) = 9;
            gm_set_u32(R(3) - 16712, R(4));
            gm_set_u32(R(3) - 16708, R(0));
            skip_4 = 1;
        }
        if (!skip_4) {
            R(3) = R(16) + 0x10000u;
            R(4) = R(27) + 6368;
            R(0) = 13;
            gm_set_u32(R(3) - 16712, R(4));
            gm_set_u32(R(3) - 16708, R(0));
        }
    }
    NV_R(22, R(16) + 0x10000u);
    R(0) = R(16) + 3060;
    gm_set_u32(sp + 68, R(0));
    R(0) = R(16) + 16500;
    NV_R(25, R(16));
    NV_R(24, R(16) + 340);
    gm_set_u32(sp + 64, R(0));
    R(0) = R(16) + 27060;
    NV_R(23, R(16) + 500);
    NV_R(14, 0);
    gm_set_u32(sp + 72, R(22));
    NV_R(26, 0);
    NV_R(30, 0x80940000u);
    NV_R(31, 0x80940000u);
    gm_set_u32(sp + 76, R(22));
    NV_R(22, R(22) - 27916);
    gm_set_u32(sp + 60, R(0));
    for (;;) {
        R(3) = gm_u32(sp + 76);
        R(0) = gm_u32(R(3) - 16708);
        if (CMPS(R(14), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(sp + 72);
        R(3) = gm_u32(R(3) - 16712);
        NV_R(15, gm_u32(R(3) + R(26)));
        if (CMPS(R(15), 0) != 0) {
            R(3) = R(15);
            R(4) = R(27) + 7832;
            R(5) = 13;
            BL(0x80860AE8u, hle_memcmp__FPCvPCvUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_5 = 0;
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(5) = R(27) + 7848;
                R(3) = gm_u32(R(3) - 24520);
                R(4) = R(27) + 7832;
                R(3) = R(3) + 4;
                BL(0x80860B08u, hle__Z19RetrieveFileFromArcPvPcS0_);
                skip_5 = 1;
            }
            if (!skip_5) {
                R(3) = R(15);
                R(4) = R(27) + 7864;
                R(5) = 14;
                BL(0x80860B1Cu, hle_memcmp__FPCvPCvUi);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0x80430000u;
                    R(5) = R(27) + 7848;
                    R(3) = gm_u32(R(3) - 24520);
                    R(4) = R(27) + 7864;
                    R(3) = R(3) + 4;
                    BL(0x80860B3Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
                    skip_5 = 1;
                }
                if (!skip_5) {
                    R(3) = 0x80430000u;
                    R(4) = R(15);
                    R(3) = gm_u32(R(3) - 24520);
                    R(5) = R(27) + 7848;
                    R(3) = R(3) + 4;
                    BL(0x80860B58u, hle__Z19RetrieveFileFromArcPvPcS0_);
                }
            }
            gm_set_u32(R(25) + 340, R(3));
            R(4) = R(16) + 0x10000u;
            R(3) = R(24);
            R(4) = gm_u32(R(4) - 16712);
            R(4) = gm_u32(R(4) + R(26));
            BL(0x80860B70u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 40, R(3));
            NV_R(28, R(3));
            R(3) = R(23);
            R(4) = sp + 40;
            R(5) = R(16) + 312;
            R(6) = 29551;
            R(7) = 1;
            R(8) = 0;
            BL(0x80860B94u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
            NV_R(21, gm_u32(sp + 68));
            NV_R(18, R(22));
            NV_R(20, gm_u32(sp + 64));
            NV_R(29, R(25) + 0x10000u);
            NV_R(19, gm_u32(sp + 60));
            NV_R(17, 0);
            for (;;) {
                cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                int skip_6 = 0;
                int skip_7 = 0;
                int skip_8 = 0;
                int skip_9 = 0;
                int skip_10 = 0;
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(17), 1) == 0) {
                        skip_6 = 1;
                    }
                    if (!skip_6) {
                        if (CMPS(R(17), 2) == 0) {
                            skip_7 = 1;
                        }
                        if (!skip_7) {
                            if (CMPS(R(17), 3) == 0) {
                                skip_8 = 1;
                            }
                            if (!skip_8) {
                                if (CMPS(R(17), 4) == 0) {
                                    skip_9 = 1;
                                }
                                if (!skip_9) skip_10 = 1;
                            }
                        }
                    }
                }
                int skip_11 = 0;
                if (!skip_10) {
                    if (!skip_9) {
                        if (!skip_8) {
                            if (!skip_7) {
                                if (!skip_6) {
                                    R(4) = R(16) + 0x10000u;
                                    R(3) = R(25) + 0x10000u;
                                    R(0) = gm_u32(R(4) - 16712);
                                    R(4) = R(26) + R(0);
                                    R(0) = gm_u32(R(4) + 4);
                                    gm_set_u32(R(3) - 17356, R(0));
                                    skip_11 = 1;
                                }
                                if (!skip_11) {
                                    R(4) = R(16) + 0x10000u;
                                    R(3) = R(25) + 0x10000u;
                                    R(0) = gm_u32(R(4) - 16712);
                                    R(4) = R(26) + R(0);
                                    R(0) = gm_u32(R(4) + 20);
                                    gm_set_u32(R(3) - 17356, R(0));
                                    skip_11 = 1;
                                }
                            }
                            if (!skip_11) {
                                R(4) = R(16) + 0x10000u;
                                R(3) = R(25) + 0x10000u;
                                R(0) = gm_u32(R(4) - 16712);
                                R(4) = R(26) + R(0);
                                R(0) = gm_u32(R(4) + 36);
                                gm_set_u32(R(3) - 17356, R(0));
                                skip_11 = 1;
                            }
                        }
                        if (!skip_11) {
                            R(4) = R(16) + 0x10000u;
                            R(3) = R(25) + 0x10000u;
                            R(0) = gm_u32(R(4) - 16712);
                            R(4) = R(26) + R(0);
                            R(0) = gm_u32(R(4) + 52);
                            gm_set_u32(R(3) - 17356, R(0));
                            skip_11 = 1;
                        }
                    }
                    if (!skip_11) {
                        R(4) = R(16) + 0x10000u;
                        R(3) = R(25) + 0x10000u;
                        R(0) = gm_u32(R(4) - 16712);
                        R(4) = R(26) + R(0);
                        R(0) = gm_u32(R(4) + 68);
                        gm_set_u32(R(3) - 17356, R(0));
                        skip_11 = 1;
                    }
                }
                if (!skip_11) {
                    R(4) = R(16) + 0x10000u;
                    R(3) = R(25) + 0x10000u;
                    R(0) = gm_u32(R(4) - 16712);
                    R(4) = R(26) + R(0);
                    R(0) = gm_u32(R(4) + 68);
                    gm_set_u32(R(3) - 17356, R(0));
                }
                R(4) = gm_u32(R(29) - 17356);
                if (CMPS(R(4), 0) != 0) {
                    R(3) = R(24);
                    BL(0x80860C90u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                    gm_set_u32(sp + 32, R(3));
                    NV_R(15, R(3));
                    R(3) = R(21);
                    R(4) = sp + 36;
                    gm_set_u32(sp + 36, R(28));
                    R(5) = sp + 32;
                    R(6) = R(16) + 312;
                    R(7) = 0;
                    BL(0x80860CB4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
                    if (CMPS(R(17), 0) == 0) {
                        gm_set_u32(sp + 56, R(15));
                        R(3) = R(21);
                        R(4) = R(23);
                        R(5) = sp + 56;
                        R(6) = 1;
                        BL(0x80860CD4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                        LFS(1, R(30) - 26720);
                        R(3) = R(23);
                        R(4) = R(21);
                        BL(0x80860CE4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                        LFS(1, R(30) - 26720);
                        R(3) = R(21);
                        BL(0x80860CF0u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        LFS(1, R(31) - 26716);
                        R(3) = R(21);
                        BL(0x80860CFCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                int skip_12 = 0;
                int skip_13 = 0;
                int skip_14 = 0;
                int skip_15 = 0;
                int skip_16 = 0;
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(17), 1) == 0) {
                        skip_12 = 1;
                    }
                    if (!skip_12) {
                        if (CMPS(R(17), 2) == 0) {
                            skip_13 = 1;
                        }
                        if (!skip_13) {
                            if (CMPS(R(17), 3) == 0) {
                                skip_14 = 1;
                            }
                            if (!skip_14) {
                                if (CMPS(R(17), 4) == 0) {
                                    skip_15 = 1;
                                }
                                if (!skip_15) skip_16 = 1;
                            }
                        }
                    }
                }
                int skip_17 = 0;
                if (!skip_16) {
                    if (!skip_15) {
                        if (!skip_14) {
                            if (!skip_13) {
                                if (!skip_12) {
                                    R(4) = R(16) + 0x10000u;
                                    R(3) = R(25) + 0x10000u;
                                    R(0) = gm_u32(R(4) - 16712);
                                    R(4) = R(26) + R(0);
                                    R(0) = gm_u32(R(4) + 8);
                                    gm_set_u32(R(3) - 17196, R(0));
                                    skip_17 = 1;
                                }
                                if (!skip_17) {
                                    R(4) = R(16) + 0x10000u;
                                    R(3) = R(25) + 0x10000u;
                                    R(0) = gm_u32(R(4) - 16712);
                                    R(4) = R(26) + R(0);
                                    R(0) = gm_u32(R(4) + 24);
                                    gm_set_u32(R(3) - 17196, R(0));
                                    skip_17 = 1;
                                }
                            }
                            if (!skip_17) {
                                R(4) = R(16) + 0x10000u;
                                R(3) = R(25) + 0x10000u;
                                R(0) = gm_u32(R(4) - 16712);
                                R(4) = R(26) + R(0);
                                R(0) = gm_u32(R(4) + 40);
                                gm_set_u32(R(3) - 17196, R(0));
                                skip_17 = 1;
                            }
                        }
                        if (!skip_17) {
                            R(4) = R(16) + 0x10000u;
                            R(3) = R(25) + 0x10000u;
                            R(0) = gm_u32(R(4) - 16712);
                            R(4) = R(26) + R(0);
                            R(0) = gm_u32(R(4) + 56);
                            gm_set_u32(R(3) - 17196, R(0));
                            skip_17 = 1;
                        }
                    }
                    if (!skip_17) {
                        R(4) = R(16) + 0x10000u;
                        R(3) = R(25) + 0x10000u;
                        R(0) = gm_u32(R(4) - 16712);
                        R(4) = R(26) + R(0);
                        R(0) = gm_u32(R(4) + 72);
                        gm_set_u32(R(3) - 17196, R(0));
                        skip_17 = 1;
                    }
                }
                if (!skip_17) {
                    R(4) = R(16) + 0x10000u;
                    R(3) = R(25) + 0x10000u;
                    R(0) = gm_u32(R(4) - 16712);
                    R(4) = R(26) + R(0);
                    R(0) = gm_u32(R(4) + 88);
                    gm_set_u32(R(3) - 17196, R(0));
                }
                R(4) = gm_u32(R(29) - 17196);
                if (CMPS(R(4), 0) != 0) {
                    R(3) = R(24);
                    BL(0x80860DE0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
                    gm_set_u32(sp + 24, R(3));
                    NV_R(15, R(3));
                    R(3) = R(20);
                    R(4) = sp + 28;
                    gm_set_u32(sp + 28, R(28));
                    R(5) = sp + 24;
                    R(6) = R(16) + 312;
                    R(7) = 0;
                    R(8) = 1;
                    BL(0x80860E08u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
                    if (CMPS(R(17), 0) == 0) {
                        gm_set_u32(sp + 52, R(15));
                        R(3) = R(20);
                        R(4) = R(23);
                        R(5) = sp + 52;
                        R(6) = 0;
                        R(7) = 0;
                        BL(0x80860E2Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
                        LFS(1, R(30) - 26720);
                        R(3) = R(20);
                        R(4) = 0;
                        BL(0x80860E3Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
                        LFS(1, R(31) - 26716);
                        R(3) = R(20);
                        R(4) = 0;
                        BL(0x80860E4Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
                        R(12) = gm_u32(R(23) + 0);
                        R(3) = R(23);
                        R(4) = R(20);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80860E64u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                int skip_18 = 0;
                int skip_19 = 0;
                int skip_20 = 0;
                int skip_21 = 0;
                int skip_22 = 0;
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(17), 1) == 0) {
                        skip_18 = 1;
                    }
                    if (!skip_18) {
                        if (CMPS(R(17), 2) == 0) {
                            skip_19 = 1;
                        }
                        if (!skip_19) {
                            if (CMPS(R(17), 3) == 0) {
                                skip_20 = 1;
                            }
                            if (!skip_20) {
                                if (CMPS(R(17), 4) == 0) {
                                    skip_21 = 1;
                                }
                                if (!skip_21) skip_22 = 1;
                            }
                        }
                    }
                }
                int skip_23 = 0;
                if (!skip_22) {
                    if (!skip_21) {
                        if (!skip_20) {
                            if (!skip_19) {
                                if (!skip_18) {
                                    R(4) = R(16) + 0x10000u;
                                    R(3) = R(25) + 0x10000u;
                                    R(0) = gm_u32(R(4) - 16712);
                                    R(4) = R(26) + R(0);
                                    R(0) = gm_u32(R(4) + 16);
                                    gm_set_u32(R(3) - 16876, R(0));
                                    skip_23 = 1;
                                }
                                if (!skip_23) {
                                    R(4) = R(16) + 0x10000u;
                                    R(3) = R(25) + 0x10000u;
                                    R(0) = gm_u32(R(4) - 16712);
                                    R(4) = R(26) + R(0);
                                    R(0) = gm_u32(R(4) + 32);
                                    gm_set_u32(R(3) - 16876, R(0));
                                    skip_23 = 1;
                                }
                            }
                            if (!skip_23) {
                                R(4) = R(16) + 0x10000u;
                                R(3) = R(25) + 0x10000u;
                                R(0) = gm_u32(R(4) - 16712);
                                R(4) = R(26) + R(0);
                                R(0) = gm_u32(R(4) + 48);
                                gm_set_u32(R(3) - 16876, R(0));
                                skip_23 = 1;
                            }
                        }
                        if (!skip_23) {
                            R(4) = R(16) + 0x10000u;
                            R(3) = R(25) + 0x10000u;
                            R(0) = gm_u32(R(4) - 16712);
                            R(4) = R(26) + R(0);
                            R(0) = gm_u32(R(4) + 64);
                            gm_set_u32(R(3) - 16876, R(0));
                            skip_23 = 1;
                        }
                    }
                    if (!skip_23) {
                        R(4) = R(16) + 0x10000u;
                        R(3) = R(25) + 0x10000u;
                        R(0) = gm_u32(R(4) - 16712);
                        R(4) = R(26) + R(0);
                        R(0) = gm_u32(R(4) + 80);
                        gm_set_u32(R(3) - 16876, R(0));
                        skip_23 = 1;
                    }
                }
                if (!skip_23) {
                    R(4) = R(16) + 0x10000u;
                    R(3) = R(25) + 0x10000u;
                    R(0) = gm_u32(R(4) - 16712);
                    R(4) = R(26) + R(0);
                    R(0) = gm_u32(R(4) + 96);
                    gm_set_u32(R(3) - 16876, R(0));
                }
                R(4) = gm_u32(R(29) - 16876);
                if (CMPS(R(4), 0) != 0) {
                    R(3) = R(24);
                    BL(0x80860F48u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
                    gm_set_u32(sp + 16, R(3));
                    NV_R(15, R(3));
                    R(3) = R(19);
                    R(4) = sp + 20;
                    gm_set_u32(sp + 20, R(28));
                    R(5) = sp + 16;
                    R(6) = R(16) + 312;
                    R(7) = 0;
                    R(8) = 1;
                    BL(0x80860F70u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
                    if (CMPS(R(17), 0) == 0) {
                        gm_set_u32(sp + 48, R(15));
                        R(3) = R(19);
                        R(4) = R(23);
                        R(5) = sp + 48;
                        R(6) = 0;
                        R(7) = 0;
                        BL(0x80860F94u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
                        LFS(1, R(30) - 26720);
                        R(3) = R(19);
                        R(4) = 0;
                        BL(0x80860FA4u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
                        LFS(1, R(31) - 26716);
                        R(3) = R(19);
                        R(4) = 0;
                        BL(0x80860FB4u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
                        R(12) = gm_u32(R(23) + 0);
                        R(3) = R(23);
                        R(4) = R(19);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80860FCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                int skip_24 = 0;
                int skip_25 = 0;
                int skip_26 = 0;
                int skip_27 = 0;
                int skip_28 = 0;
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(17), 1) == 0) {
                        skip_24 = 1;
                    }
                    if (!skip_24) {
                        if (CMPS(R(17), 2) == 0) {
                            skip_25 = 1;
                        }
                        if (!skip_25) {
                            if (CMPS(R(17), 3) == 0) {
                                skip_26 = 1;
                            }
                            if (!skip_26) {
                                if (CMPS(R(17), 4) == 0) {
                                    skip_27 = 1;
                                }
                                if (!skip_27) skip_28 = 1;
                            }
                        }
                    }
                }
                int skip_29 = 0;
                if (!skip_28) {
                    if (!skip_27) {
                        if (!skip_26) {
                            if (!skip_25) {
                                if (!skip_24) {
                                    R(4) = R(16) + 0x10000u;
                                    R(3) = R(25) + 0x10000u;
                                    R(0) = gm_u32(R(4) - 16712);
                                    R(4) = R(26) + R(0);
                                    R(0) = gm_u32(R(4) + 12);
                                    gm_set_u32(R(3) - 17036, R(0));
                                    skip_29 = 1;
                                }
                                if (!skip_29) {
                                    R(4) = R(16) + 0x10000u;
                                    R(3) = R(25) + 0x10000u;
                                    R(0) = gm_u32(R(4) - 16712);
                                    R(4) = R(26) + R(0);
                                    R(0) = gm_u32(R(4) + 28);
                                    gm_set_u32(R(3) - 17036, R(0));
                                    skip_29 = 1;
                                }
                            }
                            if (!skip_29) {
                                R(4) = R(16) + 0x10000u;
                                R(3) = R(25) + 0x10000u;
                                R(0) = gm_u32(R(4) - 16712);
                                R(4) = R(26) + R(0);
                                R(0) = gm_u32(R(4) + 44);
                                gm_set_u32(R(3) - 17036, R(0));
                                skip_29 = 1;
                            }
                        }
                        if (!skip_29) {
                            R(4) = R(16) + 0x10000u;
                            R(3) = R(25) + 0x10000u;
                            R(0) = gm_u32(R(4) - 16712);
                            R(4) = R(26) + R(0);
                            R(0) = gm_u32(R(4) + 60);
                            gm_set_u32(R(3) - 17036, R(0));
                            skip_29 = 1;
                        }
                    }
                    if (!skip_29) {
                        R(4) = R(16) + 0x10000u;
                        R(3) = R(25) + 0x10000u;
                        R(0) = gm_u32(R(4) - 16712);
                        R(4) = R(26) + R(0);
                        R(0) = gm_u32(R(4) + 76);
                        gm_set_u32(R(3) - 17036, R(0));
                        skip_29 = 1;
                    }
                }
                if (!skip_29) {
                    R(4) = R(16) + 0x10000u;
                    R(3) = R(25) + 0x10000u;
                    R(0) = gm_u32(R(4) - 16712);
                    R(4) = R(26) + R(0);
                    R(0) = gm_u32(R(4) + 92);
                    gm_set_u32(R(3) - 17036, R(0));
                }
                R(4) = gm_u32(R(29) - 17036);
                if (CMPS(R(4), 0) != 0) {
                    R(3) = R(24);
                    BL(0x808610B0u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
                    gm_set_u32(sp + 8, R(3));
                    NV_R(15, R(3));
                    R(3) = R(18);
                    R(4) = sp + 12;
                    gm_set_u32(sp + 12, R(28));
                    R(5) = sp + 8;
                    R(6) = R(16) + 312;
                    R(7) = 0;
                    R(8) = 1;
                    BL(0x808610D8u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
                    if (CMPS(R(17), 0) == 0) {
                        gm_set_u32(sp + 44, R(15));
                        R(3) = R(18);
                        R(4) = R(23);
                        R(5) = sp + 44;
                        R(6) = 0;
                        R(7) = 0;
                        BL(0x808610FCu, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
                        LFS(1, R(30) - 26720);
                        R(3) = R(18);
                        R(4) = 0;
                        BL(0x8086110Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
                        LFS(1, R(31) - 26716);
                        R(3) = R(18);
                        R(4) = 0;
                        BL(0x8086111Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
                        R(12) = gm_u32(R(23) + 0);
                        R(3) = R(23);
                        R(4) = R(18);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80861134u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
                NV_R(17, R(17) + 1);
                NV_R(20, R(20) + 44);
                cr_cmp_s(ctx, 0, (int32_t)R(17), 6);
                NV_R(19, R(19) + 44);
                NV_R(18, R(18) + 44);
                NV_R(21, R(21) + 56);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            R(5) = R(16) + 0x10000u;
            R(4) = R(25) + 0x10000u;
            R(0) = gm_u32(R(5) - 16712);
            R(3) = R(0) + R(26);
            R(0) = gm_u32(R(3) + 4);
            gm_set_u32(R(4) - 17356, R(0));
            R(0) = gm_u32(R(5) - 16712);
            R(3) = R(0) + R(26);
            R(0) = gm_u32(R(3) + 8);
            gm_set_u32(R(4) - 17196, R(0));
            R(0) = gm_u32(R(5) - 16712);
            R(3) = R(0) + R(26);
            R(0) = gm_u32(R(3) + 16);
            gm_set_u32(R(4) - 16876, R(0));
            R(0) = gm_u32(R(5) - 16712);
            R(3) = R(0) + R(26);
            R(0) = gm_u32(R(3) + 12);
            gm_set_u32(R(4) - 17036, R(0));
        }
        R(3) = gm_u32(sp + 68);
        NV_R(26, R(26) + 100);
        NV_R(25, R(25) + 4);
        NV_R(24, R(24) + 4);
        R(3) = R(3) + 336;
        gm_set_u32(sp + 68, R(3));
        R(3) = gm_u32(sp + 64);
        NV_R(23, R(23) + 64);
        NV_R(22, R(22) + 264);
        NV_R(14, R(14) + 1);
        R(3) = R(3) + 264;
        gm_set_u32(sp + 64, R(3));
        R(3) = gm_u32(sp + 60);
        R(3) = R(3) + 264;
        gm_set_u32(sp + 60, R(3));
    }
    R(0) = 0;
    gm_set_u8(R(3) - 16715, (uint8_t)R(0));
    R(3) = R(16) + 312;
    BL(0x808611F4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 160;
}

/* 0x80861210: daMdActor_c::execute (vtable 0x8096E8A0 + 0x20) */
static void md_execute(GM_CTX) {
    I2_FN(0x80861210u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(4) = 0x80430000u;
    R(5) = R(3) + 0x10000u;
    R(6) = gm_u32(SCMOVIE_P);
    NV_R(15, R(3));
    R(4) = gm_u8(R(5) - 16715);
    NV_R(14, 0);
    R(0) = gm_u8(R(6) + 412);
    NV_R(18, 0);
    NV_R(17, 0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        R(11) = sp + 112;
        return;
    }
    R(0) = gm_u32(R(6) + 360);
    if (CMPS(R(4), R(0)) != 0) {
        gm_set_u8(R(5) - 16715, (uint8_t)R(0));
        NV_R(14, 1);
    }
    R(0) = ((int32_t)R(4) * 44);
    NV_R(19, R(3) + 0x10000u);
    gm_set_u32(sp + 28, R(19));
    NV_R(26, R(15));
    NV_R(27, R(19));
    gm_set_u32(sp + 24, R(0));
    NV_R(28, R(19));
    NV_R(29, R(19));
    gm_set_u32(sp + 32, R(19));
    NV_R(24, R(3) + 340);
    NV_R(23, R(3) + 500);
    NV_R(22, R(3) + 3060);
    NV_R(21, R(3) + 16500);
    NV_R(20, R(3) + 27060);
    NV_R(16, 0);
    NV_R(25, 0);
    NV_R(30, 0x80940000u);
    NV_R(31, 0x80940000u);
    NV_R(19, R(19) - 27916);
    for (;;) {
        R(3) = gm_u32(sp + 32);
        R(0) = gm_u32(R(3) - 16708);
        if (CMPS(R(16), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(sp + 28);
        R(0) = gm_u8(R(3) - 16715);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(26) + 0x10000u;
            NV_R(18, gm_u32(R(3) - 17036));
            NV_R(17, gm_u32(R(3) - 16876));
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_30 = 0;
        int skip_31 = 0;
        int skip_32 = 0;
        int skip_33 = 0;
        int skip_34 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(0), 1) == 0) {
                skip_30 = 1;
            }
            if (!skip_30) {
                if (CMPS(R(0), 2) == 0) {
                    skip_31 = 1;
                }
                if (!skip_31) {
                    if (CMPS(R(0), 3) == 0) {
                        skip_32 = 1;
                    }
                    if (!skip_32) {
                        if (CMPS(R(0), 4) == 0) {
                            skip_33 = 1;
                        }
                        if (!skip_33) skip_34 = 1;
                    }
                }
            }
        }
        int skip_35 = 0;
        if (!skip_34) {
            if (!skip_33) {
                if (!skip_32) {
                    if (!skip_31) {
                        if (!skip_30) {
                            R(4) = R(15) + 0x10000u;
                            R(3) = R(26) + 0x10000u;
                            R(0) = gm_u32(R(4) - 16712);
                            R(4) = R(0) + R(25);
                            R(0) = gm_u32(R(4) + 4);
                            gm_set_u32(R(3) - 17356, R(0));
                            skip_35 = 1;
                        }
                        if (!skip_35) {
                            R(4) = R(15) + 0x10000u;
                            R(3) = R(26) + 0x10000u;
                            R(0) = gm_u32(R(4) - 16712);
                            R(4) = R(0) + R(25);
                            R(0) = gm_u32(R(4) + 20);
                            gm_set_u32(R(3) - 17356, R(0));
                            skip_35 = 1;
                        }
                    }
                    if (!skip_35) {
                        R(4) = R(15) + 0x10000u;
                        R(3) = R(26) + 0x10000u;
                        R(0) = gm_u32(R(4) - 16712);
                        R(4) = R(0) + R(25);
                        R(0) = gm_u32(R(4) + 36);
                        gm_set_u32(R(3) - 17356, R(0));
                        skip_35 = 1;
                    }
                }
                if (!skip_35) {
                    R(4) = R(15) + 0x10000u;
                    R(3) = R(26) + 0x10000u;
                    R(0) = gm_u32(R(4) - 16712);
                    R(4) = R(0) + R(25);
                    R(0) = gm_u32(R(4) + 52);
                    gm_set_u32(R(3) - 17356, R(0));
                    skip_35 = 1;
                }
            }
            if (!skip_35) {
                R(4) = R(15) + 0x10000u;
                R(3) = R(26) + 0x10000u;
                R(0) = gm_u32(R(4) - 16712);
                R(4) = R(0) + R(25);
                R(0) = gm_u32(R(4) + 68);
                gm_set_u32(R(3) - 17356, R(0));
                skip_35 = 1;
            }
        }
        if (!skip_35) {
            R(4) = R(15) + 0x10000u;
            R(3) = R(26) + 0x10000u;
            R(0) = gm_u32(R(4) - 16712);
            R(4) = R(0) + R(25);
            R(0) = gm_u32(R(4) + 84);
            gm_set_u32(R(3) - 17356, R(0));
        }
        R(0) = gm_u8(R(27) - 16715);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_36 = 0;
        int skip_37 = 0;
        int skip_38 = 0;
        int skip_39 = 0;
        int skip_40 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(0), 1) == 0) {
                skip_36 = 1;
            }
            if (!skip_36) {
                if (CMPS(R(0), 2) == 0) {
                    skip_37 = 1;
                }
                if (!skip_37) {
                    if (CMPS(R(0), 3) == 0) {
                        skip_38 = 1;
                    }
                    if (!skip_38) {
                        if (CMPS(R(0), 4) == 0) {
                            skip_39 = 1;
                        }
                        if (!skip_39) skip_40 = 1;
                    }
                }
            }
        }
        int skip_41 = 0;
        if (!skip_40) {
            if (!skip_39) {
                if (!skip_38) {
                    if (!skip_37) {
                        if (!skip_36) {
                            R(0) = gm_u32(R(27) - 16712);
                            R(3) = R(26) + 0x10000u;
                            R(4) = R(0) + R(25);
                            R(0) = gm_u32(R(4) + 8);
                            gm_set_u32(R(3) - 17196, R(0));
                            skip_41 = 1;
                        }
                        if (!skip_41) {
                            R(0) = gm_u32(R(27) - 16712);
                            R(3) = R(26) + 0x10000u;
                            R(4) = R(0) + R(25);
                            R(0) = gm_u32(R(4) + 24);
                            gm_set_u32(R(3) - 17196, R(0));
                            skip_41 = 1;
                        }
                    }
                    if (!skip_41) {
                        R(0) = gm_u32(R(27) - 16712);
                        R(3) = R(26) + 0x10000u;
                        R(4) = R(0) + R(25);
                        R(0) = gm_u32(R(4) + 40);
                        gm_set_u32(R(3) - 17196, R(0));
                        skip_41 = 1;
                    }
                }
                if (!skip_41) {
                    R(0) = gm_u32(R(27) - 16712);
                    R(3) = R(26) + 0x10000u;
                    R(4) = R(0) + R(25);
                    R(0) = gm_u32(R(4) + 56);
                    gm_set_u32(R(3) - 17196, R(0));
                    skip_41 = 1;
                }
            }
            if (!skip_41) {
                R(0) = gm_u32(R(27) - 16712);
                R(3) = R(26) + 0x10000u;
                R(4) = R(0) + R(25);
                R(0) = gm_u32(R(4) + 72);
                gm_set_u32(R(3) - 17196, R(0));
                skip_41 = 1;
            }
        }
        if (!skip_41) {
            R(0) = gm_u32(R(27) - 16712);
            R(3) = R(26) + 0x10000u;
            R(4) = R(0) + R(25);
            R(0) = gm_u32(R(4) + 88);
            gm_set_u32(R(3) - 17196, R(0));
        }
        R(0) = gm_u8(R(28) - 16715);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_42 = 0;
        int skip_43 = 0;
        int skip_44 = 0;
        int skip_45 = 0;
        int skip_46 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(0), 1) == 0) {
                skip_42 = 1;
            }
            if (!skip_42) {
                if (CMPS(R(0), 2) == 0) {
                    skip_43 = 1;
                }
                if (!skip_43) {
                    if (CMPS(R(0), 3) == 0) {
                        skip_44 = 1;
                    }
                    if (!skip_44) {
                        if (CMPS(R(0), 4) == 0) {
                            skip_45 = 1;
                        }
                        if (!skip_45) skip_46 = 1;
                    }
                }
            }
        }
        int skip_47 = 0;
        if (!skip_46) {
            if (!skip_45) {
                if (!skip_44) {
                    if (!skip_43) {
                        if (!skip_42) {
                            R(0) = gm_u32(R(28) - 16712);
                            R(3) = R(26) + 0x10000u;
                            R(4) = R(0) + R(25);
                            R(0) = gm_u32(R(4) + 16);
                            gm_set_u32(R(3) - 16876, R(0));
                            skip_47 = 1;
                        }
                        if (!skip_47) {
                            R(0) = gm_u32(R(28) - 16712);
                            R(3) = R(26) + 0x10000u;
                            R(4) = R(0) + R(25);
                            R(0) = gm_u32(R(4) + 32);
                            gm_set_u32(R(3) - 16876, R(0));
                            skip_47 = 1;
                        }
                    }
                    if (!skip_47) {
                        R(0) = gm_u32(R(28) - 16712);
                        R(3) = R(26) + 0x10000u;
                        R(4) = R(0) + R(25);
                        R(0) = gm_u32(R(4) + 48);
                        gm_set_u32(R(3) - 16876, R(0));
                        skip_47 = 1;
                    }
                }
                if (!skip_47) {
                    R(0) = gm_u32(R(28) - 16712);
                    R(3) = R(26) + 0x10000u;
                    R(4) = R(0) + R(25);
                    R(0) = gm_u32(R(4) + 64);
                    gm_set_u32(R(3) - 16876, R(0));
                    skip_47 = 1;
                }
            }
            if (!skip_47) {
                R(0) = gm_u32(R(28) - 16712);
                R(3) = R(26) + 0x10000u;
                R(4) = R(0) + R(25);
                R(0) = gm_u32(R(4) + 80);
                gm_set_u32(R(3) - 16876, R(0));
                skip_47 = 1;
            }
        }
        if (!skip_47) {
            R(0) = gm_u32(R(28) - 16712);
            R(3) = R(26) + 0x10000u;
            R(4) = R(0) + R(25);
            R(0) = gm_u32(R(4) + 96);
            gm_set_u32(R(3) - 16876, R(0));
        }
        R(0) = gm_u8(R(29) - 16715);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_48 = 0;
        int skip_49 = 0;
        int skip_50 = 0;
        int skip_51 = 0;
        int skip_52 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(0), 1) == 0) {
                skip_48 = 1;
            }
            if (!skip_48) {
                if (CMPS(R(0), 2) == 0) {
                    skip_49 = 1;
                }
                if (!skip_49) {
                    if (CMPS(R(0), 3) == 0) {
                        skip_50 = 1;
                    }
                    if (!skip_50) {
                        if (CMPS(R(0), 4) == 0) {
                            skip_51 = 1;
                        }
                        if (!skip_51) skip_52 = 1;
                    }
                }
            }
        }
        int skip_53 = 0;
        if (!skip_52) {
            if (!skip_51) {
                if (!skip_50) {
                    if (!skip_49) {
                        if (!skip_48) {
                            R(0) = gm_u32(R(29) - 16712);
                            R(3) = R(26) + 0x10000u;
                            R(4) = R(0) + R(25);
                            R(0) = gm_u32(R(4) + 12);
                            gm_set_u32(R(3) - 17036, R(0));
                            skip_53 = 1;
                        }
                        if (!skip_53) {
                            R(0) = gm_u32(R(29) - 16712);
                            R(3) = R(26) + 0x10000u;
                            R(4) = R(0) + R(25);
                            R(0) = gm_u32(R(4) + 28);
                            gm_set_u32(R(3) - 17036, R(0));
                            skip_53 = 1;
                        }
                    }
                    if (!skip_53) {
                        R(0) = gm_u32(R(29) - 16712);
                        R(3) = R(26) + 0x10000u;
                        R(4) = R(0) + R(25);
                        R(0) = gm_u32(R(4) + 44);
                        gm_set_u32(R(3) - 17036, R(0));
                        skip_53 = 1;
                    }
                }
                if (!skip_53) {
                    R(0) = gm_u32(R(29) - 16712);
                    R(3) = R(26) + 0x10000u;
                    R(4) = R(0) + R(25);
                    R(0) = gm_u32(R(4) + 60);
                    gm_set_u32(R(3) - 17036, R(0));
                    skip_53 = 1;
                }
            }
            if (!skip_53) {
                R(0) = gm_u32(R(29) - 16712);
                R(3) = R(26) + 0x10000u;
                R(4) = R(0) + R(25);
                R(0) = gm_u32(R(4) + 76);
                gm_set_u32(R(3) - 17036, R(0));
                skip_53 = 1;
            }
        }
        if (!skip_53) {
            R(0) = gm_u32(R(29) - 16712);
            R(3) = R(26) + 0x10000u;
            R(4) = R(0) + R(25);
            R(0) = gm_u32(R(4) + 92);
            gm_set_u32(R(3) - 17036, R(0));
        }
        if (CMPS(R(14), 0) != 0) {
            R(3) = R(26) + 0x10000u;
            R(4) = gm_u32(R(3) - 17356);
            if (CMPS(R(4), 0) != 0) {
                R(3) = R(24);
                BL(0x808615FCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 20, R(3));
                R(3) = R(15) + 0x10000u;
                R(4) = R(23);
                R(5) = sp + 20;
                R(0) = gm_u8(R(3) - 16715);
                R(6) = 1;
                R(0) = ((int32_t)R(0) * 56);
                R(3) = R(22) + R(0);
                BL(0x80861620u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                R(3) = R(15) + 0x10000u;
                LFS(1, R(30) - 26720);
                R(0) = gm_u8(R(3) - 16715);
                R(3) = R(23);
                R(0) = ((int32_t)R(0) * 56);
                R(4) = R(22) + R(0);
                BL(0x8086163Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                R(3) = R(15) + 0x10000u;
                LFS(1, R(30) - 26720);
                R(0) = gm_u8(R(3) - 16715);
                R(0) = ((int32_t)R(0) * 56);
                R(3) = R(22) + R(0);
                BL(0x80861654u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(3) = R(15) + 0x10000u;
                LFS(1, R(31) - 26716);
                R(0) = gm_u8(R(3) - 16715);
                R(0) = ((int32_t)R(0) * 56);
                R(3) = R(22) + R(0);
                BL(0x8086166Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            }
            R(3) = R(26) + 0x10000u;
            R(4) = gm_u32(R(3) - 17196);
            if (CMPS(R(4), 0) != 0) {
                R(3) = R(24);
                BL(0x80861684u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 16, R(3));
                R(3) = R(15) + 0x10000u;
                R(4) = R(23);
                R(5) = sp + 16;
                R(0) = gm_u8(R(3) - 16715);
                R(6) = 0;
                R(7) = 0;
                R(0) = ((int32_t)R(0) * 44);
                R(3) = R(21) + R(0);
                BL(0x808616ACu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
                R(3) = R(15) + 0x10000u;
                LFS(1, R(30) - 26720);
                R(0) = gm_u8(R(3) - 16715);
                R(3) = R(23);
                R(0) = ((int32_t)R(0) * 44);
                R(4) = R(21) + R(0);
                BL(0x808616C8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                R(3) = R(15) + 0x10000u;
                LFS(1, R(30) - 26720);
                R(0) = gm_u8(R(3) - 16715);
                R(4) = 0;
                R(0) = ((int32_t)R(0) * 44);
                R(3) = R(21) + R(0);
                BL(0x808616E4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
                R(3) = R(15) + 0x10000u;
                LFS(1, R(31) - 26716);
                R(0) = gm_u8(R(3) - 16715);
                R(4) = 0;
                R(0) = ((int32_t)R(0) * 44);
                R(3) = R(21) + R(0);
                BL(0x80861700u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
            }
            R(3) = R(26) + 0x10000u;
            R(4) = gm_u32(R(3) - 16876);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            int skip_54 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(24);
                BL(0x80861718u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 12, R(3));
                R(3) = R(15) + 0x10000u;
                R(4) = R(23);
                R(5) = sp + 12;
                R(0) = gm_u8(R(3) - 16715);
                R(6) = 0;
                R(7) = 0;
                R(0) = ((int32_t)R(0) * 44);
                R(3) = R(20) + R(0);
                BL(0x80861740u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
                R(3) = R(15) + 0x10000u;
                LFS(1, R(30) - 26720);
                R(0) = gm_u8(R(3) - 16715);
                R(3) = R(23);
                R(0) = ((int32_t)R(0) * 44);
                R(4) = R(20) + R(0);
                BL(0x8086175Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                R(3) = R(15) + 0x10000u;
                LFS(1, R(30) - 26720);
                R(0) = gm_u8(R(3) - 16715);
                R(4) = 0;
                R(0) = ((int32_t)R(0) * 44);
                R(3) = R(20) + R(0);
                BL(0x80861778u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
                R(3) = R(26) + 0x10000u;
                R(0) = gm_u32(R(3) - 16876);
                if (CMPU(R(17), R(0)) == 0) {
                    R(3) = R(15) + 0x10000u;
                    R(0) = gm_u8(R(3) - 16715);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u32(sp + 24);
                        R(4) = 0;
                        R(3) = R(20) + R(0);
                        BL(0x808617A8u, hle_getFrameForEntry__Q23m3d11anmTexSrt_cFi);
                        R(3) = R(15) + 0x10000u;
                        R(4) = 0;
                        R(0) = gm_u8(R(3) - 16715);
                        R(0) = ((int32_t)R(0) * 44);
                        R(3) = R(20) + R(0);
                        BL(0x808617C0u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
                        skip_54 = 1;
                    }
                }
                if (!skip_54) {
                    R(3) = R(15) + 0x10000u;
                    LFS(1, R(31) - 26716);
                    R(0) = gm_u8(R(3) - 16715);
                    R(4) = 0;
                    R(0) = ((int32_t)R(0) * 44);
                    R(3) = R(20) + R(0);
                    BL(0x808617E0u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
                }
            }
            R(3) = R(26) + 0x10000u;
            R(4) = gm_u32(R(3) - 17036);
            if (CMPS(R(4), 0) != 0) {
                if (CMPU(R(18), R(4)) != 0) {
                    R(3) = R(24);
                    BL(0x80861800u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
                    gm_set_u32(sp + 8, R(3));
                    R(3) = R(15) + 0x10000u;
                    R(4) = R(23);
                    R(5) = sp + 8;
                    R(0) = gm_u8(R(3) - 16715);
                    R(6) = 0;
                    R(7) = 0;
                    R(0) = ((int32_t)R(0) * 44);
                    R(3) = R(19) + R(0);
                    BL(0x80861828u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
                    R(3) = R(15) + 0x10000u;
                    LFS(1, R(30) - 26720);
                    R(0) = gm_u8(R(3) - 16715);
                    R(3) = R(23);
                    R(0) = ((int32_t)R(0) * 44);
                    R(4) = R(19) + R(0);
                    BL(0x80861844u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                    R(3) = R(15) + 0x10000u;
                    LFS(1, R(30) - 26720);
                    R(0) = gm_u8(R(3) - 16715);
                    R(4) = 0;
                    R(0) = ((int32_t)R(0) * 44);
                    R(3) = R(19) + R(0);
                    BL(0x80861860u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
                    R(3) = R(15) + 0x10000u;
                    LFS(1, R(31) - 26716);
                    R(0) = gm_u8(R(3) - 16715);
                    R(4) = 0;
                    R(0) = ((int32_t)R(0) * 44);
                    R(3) = R(19) + R(0);
                    BL(0x8086187Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
                }
            }
        }
        R(3) = R(26) + 0x10000u;
        R(0) = gm_u32(R(3) - 17356);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(23) + 0);
            R(3) = R(23);
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x808618A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(26) + 0x10000u;
        R(0) = gm_u32(R(3) - 17196);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(15) + 0x10000u;
            R(0) = gm_u8(R(3) - 16715);
            R(0) = ((int32_t)R(0) * 44);
            R(12) = gm_u32(R(21) + R(0));
            R(3) = R(21) + R(0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x808618D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(26) + 0x10000u;
        R(0) = gm_u32(R(3) - 16876);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(15) + 0x10000u;
            R(0) = gm_u8(R(3) - 16715);
            R(0) = ((int32_t)R(0) * 44);
            R(12) = gm_u32(R(20) + R(0));
            R(3) = R(20) + R(0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80861900u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(26) + 0x10000u;
        R(0) = gm_u32(R(3) - 17036);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(15) + 0x10000u;
            R(0) = gm_u8(R(3) - 16715);
            R(0) = ((int32_t)R(0) * 44);
            R(12) = gm_u32(R(19) + R(0));
            R(3) = R(19) + R(0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80861930u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(26, R(26) + 4);
        NV_R(25, R(25) + 100);
        NV_R(24, R(24) + 4);
        NV_R(23, R(23) + 64);
        NV_R(22, R(22) + 336);
        NV_R(21, R(21) + 264);
        NV_R(20, R(20) + 264);
        NV_R(19, R(19) + 264);
        NV_R(16, R(16) + 1);
    }
    R(3) = 1;
    R(11) = sp + 112;
}

/* 0x80861980: daMdActor_c::draw (vtable 0x8096E8A0 + 0x2C) */
static void md_draw(GM_CTX) {
    I2_FN(0x80861980u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_0_97A4);
    NV_R(30, 0);
    LFS(0, F_1_97A0);
    NV_R(26, R(3));
    STFS(sp + 40, 1);
    NV_R(29, R(26));
    NV_R(28, R(3) + 500);
    NV_R(31, R(3) + 0x10000u);
    STFS(sp + 44, 1);
    NV_R(27, 0);
    STFS(sp + 48, 1);
    st16(base, sp + 20, R(30));
    st16(base, sp + 22, R(30));
    st16(base, sp + 24, R(30));
    STFS(sp + 28, 0);
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    for (;;) {
        R(0) = gm_u32(R(31) - 16708);
        if (CMPS(R(27), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(29) + 0x10000u;
        R(0) = gm_u32(R(3) - 17356);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_55 = 0;
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) - 17196);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u32(R(3) - 17036);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = gm_u32(R(3) - 16876);
                    if (CMPS(R(0), 0) == 0) skip_55 = 1;
                }
            }
        }
        if (!skip_55) {
            LFS(3, sp + 48);
            R(3) = R(26) + 124;
            LFS(2, sp + 44);
            LFS(1, sp + 40);
            BL(0x80861A2Cu, PSMTXTrans_801C0BD0);
            st16(base, sp + 16, R(30));
            R(3) = R(26) + 124;
            R(4) = sp + 16;
            BL(0x80861A3Cu, hle_applyRotationY__4mMtxFPs);
            R(0) = ld16(base, sp + 20);
            R(3) = R(26) + 124;
            st16(base, sp + 12, R(0));
            R(4) = sp + 12;
            BL(0x80861A50u, hle_applyRotationX__4mMtxFPs);
            st16(base, sp + 8, R(30));
            R(3) = R(26) + 124;
            R(4) = sp + 8;
            BL(0x80861A60u, hle_applyRotationZ__4mMtxFPs);
            R(3) = R(28);
            R(4) = R(26) + 124;
            BL(0x80861A6Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(28);
            R(4) = sp + 28;
            BL(0x80861A78u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(28);
            R(4) = 0;
            BL(0x80861A84u, hle_calcWorld__Q23m3d5mdl_cFb);
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80861A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(29, R(29) + 4);
        NV_R(28, R(28) + 64);
        NV_R(27, R(27) + 1);
    }
    R(11) = sp + 80;
    R(3) = 1;
}

/* 0x80861AD0: daMdActor_c::doDelete (vtable 0x8096E8A0 + 0x14) */
static void md_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80861AE0: daMdActor_c::dtor (vtable 0x8096E8A0 + 0x48) */
static void md_dtor(GM_CTX) {
    I2_FN(0x80861AE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 0x10000u;
        R(4) = D_80165E70;
        R(5) = 44;
        R(6) = 240;
        R(3) = R(3) - 27916;
        BL(0x80861B20u, __destroy_arr_802DCA98);
        R(3) = R(30) + 27060;
        R(4) = D_801676A0;
        R(5) = 44;
        R(6) = 240;
        BL(0x80861B38u, __destroy_arr_802DCA98);
        R(3) = R(30) + 16500;
        R(4) = D_80166A70;
        R(5) = 44;
        R(6) = 240;
        BL(0x80861B50u, __destroy_arr_802DCA98);
        R(3) = R(30) + 3060;
        R(4) = D_807B8900;
        R(5) = 56;
        R(6) = 240;
        BL(0x80861B68u, __destroy_arr_802DCA98);
        R(3) = R(30) + 500;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 40;
        BL(0x80861B80u, __destroy_arr_802DCA98);
        R(3) = R(30) + 312;
        R(4) = -1;
        BL(0x80861B8Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80861B98u, fn_800CD770);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80861BA8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80861BD0: daMdActor_c::GetActorType (vtable 0x8096E8A0 + 0x58) */
static void md_GetActorType(GM_CTX) {
    R(3) = 0;
}

/* 0x80861BE0: the profile's build (MEGA_HAMMER): new daMegaHammer_c, its constructor inlined (the vtable 0x8096E950) */
static void mh_build(GM_CTX) {
    I2_FN(0x80861BE0u);
    R(3) = 1056;
    BL(0x80861BFCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80861C0Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = D_803017D0;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80861C20u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1028;
        gm_set_u32(R(30) + 1012, R(31));
        R(4) = MH_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        gm_set_u32(R(30) + 1024, R(31));
        BL(0x80861C44u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1040, R(31));
        gm_set_u32(R(30) + 1044, R(31));
    }
    R(3) = R(30);
}

/* 0x80861C70: not read further (by use): calls ActivePhysics_InitWithStruct; fields + 4, + 916 */
static void mh_61c70(GM_CTX) {
    I2_FN(0x80861C70u);
    R(5) = MH_RO_97A8;
    LFS(1, R(5) + 36);
    NV_R(31, R(3));
    LFS(0, R(5) + 40);
    R(4) = R(31);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(5) = R(5) + 0;
    STFS(R(3) + AC_SCALE_X, 1);
    R(6) = R(0) & 0x1u;
    R(0) = 1;
    STFS(R(3) + AC_SCALE_Y, 1);
    STFS(R(3) + AC_SCALE_Z, 1);
    gm_set_u8(R(3) + 840, (uint8_t)R(6));
    gm_set_u8(R(3) + 877, (uint8_t)R(0));
    STFS(R(3) + 792, 0);
    STFS(R(3) + 796, 0);
    R(3) = R(3) + 328;
    BL(0x80861CCCu, hle_ActivePhysics_InitWithStruct);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = MH_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80861CE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80861D00: daMegaHammer_c::draw (vtable 0x8096E950 + 0x2C) */
static void mh_draw(GM_CTX) {
    I2_FN(0x80861D00u);
    { uint32_t ea_ = R(3) + 1028; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80861D1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80861D30: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BD0 (by use) */
static void mh_createModel_1d30(GM_CTX) {
    I2_FN(0x80861D30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, MH_PROFILE);
    NV_R(30, R(3));
    R(5) = R(31) + 12;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(31) + 32;
    R(3) = R(6) + 4;
    BL(0x80861D68u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1024, R(3));
    R(3) = R(30) + 1024;
    R(4) = R(31) + 44;
    BL(0x80861D78u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1028;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80861D98u, hle_fn_8016A3A0);
    R(3) = R(30) + 1028;
    BL(0x80861DA0u, hle_sub_80064BD0);
}

/* 0x80861DC0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, PSMTXConcat_801C0540, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 916 (by use) */
static void mh_calcModel_1dc0(GM_CTX) {
    I2_FN(0x80861DC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, MH_RO_97A8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80861DF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MH_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80861E0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_POS_Z);
        R(3) = sp + 28;
        LFS(1, R(30) + AC_POS_Y);
        R(4) = sp + 20;
        LFS(2, R(30) + AC_POS_X);
        R(5) = 1;
        STFS(sp + 28, 2);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
        st16(base, sp + 20, R(0));
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        st16(base, sp + 22, R(0));
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        st16(base, sp + 24, R(0));
        BL(0x80861E5Cu, hle_fn_80064AF0);
        LFS(3, sp + 36);
        R(3) = R(30) + 124;
        LFS(2, sp + 32);
        LFS(1, sp + 28);
        BL(0x80861E70u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, sp + 22);
        R(3) = R(30) + 124;
        st16(base, sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x80861E84u, hle_applyRotationY__4mMtxFPs);
        LFS(1, R(31) + 72);
        R(3) = sp + 88;
        LFS(2, R(31) + 76);
        FU(3) = FU(1);
        BL(0x80861E98u, PSMTXTrans_801C0BD0);
        R(3) = R(30) + 124;
        R(4) = sp + 88;
        R(5) = R(3);
        BL(0x80861EA8u, PSMTXConcat_801C0540);
        R(0) = ld16(base, sp + 20);
        R(3) = R(30) + 124;
        st16(base, sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x80861EBCu, hle_applyRotationX__4mMtxFPs);
        LFS(1, R(31) + 72);
        R(3) = sp + 40;
        LFS(2, R(31) + 80);
        FU(3) = FU(1);
        BL(0x80861ED0u, PSMTXTrans_801C0BD0);
        R(3) = R(30) + 124;
        R(4) = sp + 40;
        R(5) = R(3);
        BL(0x80861EE0u, PSMTXConcat_801C0540);
        R(0) = ld16(base, sp + 24);
        R(3) = R(30) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80861EF4u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(30) + 1028;
        R(4) = R(30) + 124;
        BL(0x80861F00u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(30) + 1028;
        R(4) = R(30) + AC_SCALE_X;
        BL(0x80861F0Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(30) + 1028;
        R(4) = 0;
        BL(0x80861F18u, hle_calcWorld__Q23m3d5mdl_cFb);
    }
}

/* 0x80861F30: probably the model's matrix (setDrawMatrix / calcWorld); calls setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb (by use) */
static void mh_calcModel_1f30(GM_CTX) {
    I2_FN(0x80861F30u);
    LFS(0, R(4) + 0);
    NV_R(31, R(3));
    STFS(R(3) + 124, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 128, 0);
    LFS(0, R(4) + 8);
    STFS(R(3) + 132, 0);
    LFS(0, R(4) + 12);
    STFS(R(3) + 136, 0);
    LFS(0, R(4) + 16);
    STFS(R(3) + 140, 0);
    LFS(0, R(4) + 20);
    STFS(R(3) + 144, 0);
    LFS(0, R(4) + 24);
    STFS(R(3) + 148, 0);
    LFS(0, R(4) + 28);
    STFS(R(3) + 152, 0);
    LFS(0, R(4) + 32);
    STFS(R(3) + 156, 0);
    LFS(0, R(4) + 36);
    STFS(R(3) + 160, 0);
    LFS(0, R(4) + 40);
    STFS(R(3) + 164, 0);
    LFS(0, R(4) + 44);
    R(4) = R(31) + 124;
    STFS(R(3) + 168, 0);
    R(3) = R(3) + 1028;
    BL(0x80861FB0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1028;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80861FBCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1028;
    R(4) = 0;
    BL(0x80861FC8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80861FE0: daMegaHammer_c::eatMove (vtable 0x8096E950 + 0x94) */
static void mh_eatMove(GM_CTX) {
    I2_FN(0x80861FE0u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 144;
    NV_R(31, R(4));
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = R(3) + 1028;
    BL(0x8086201Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_0_97F0);
    R(3) = sp + 48;
    LFS(2, F_8);
    FU(3) = FU(1);
    BL(0x80862038u, PSMTXTrans_801C0BD0);
    R(3) = sp + 144;
    R(4) = sp + 48;
    R(5) = R(3);
    BL(0x80862048u, PSMTXConcat_801C0540);
    R(3) = sp + 144;
    R(4) = sp + 32;
    BL(0x80862054u, hle_fn_8016F130);
    LFS(3, sp + 32);
    R(3) = R(31);
    LFS(2, R(30) + AC_POS_X);
    R(4) = sp + 96;
    LFS(1, sp + 36);
    LFS(0, R(30) + AC_POS_Y);
    FS(31, F(3) - F(2));
    FS(30, F(1) - F(0));
    BL(0x80862078u, hle_getTongueTipMtx__9daYoshi_cFP6mMtx_c);
    LFS(1, sp + 108);
    LFS(2, sp + 124);
    LFS(3, sp + 140);
    FS(0, F(1) - F(31));
    STFS(sp + 20, 1);
    STFS(R(30) + AC_POS_X, 0);
    LFS(4, sp + 124);
    LFS(1, sp + 108);
    LFS(5, sp + 140);
    FS(0, F(4) - F(30));
    STFS(sp + 24, 2);
    STFS(R(30) + AC_POS_Y, 0);
    { uint32_t ea_ = (uint32_t)sp + 232; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 224; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 216; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 208; ctx->f[30].u = ld64(base, ea_); }
    NV_R(31, gm_u32(sp + 204));
    NV_R(30, gm_u32(sp + 200));
    STFS(sp + 28, 3);
    STFS(sp + 8, 1);
    STFS(sp + 12, 4);
    STFS(sp + 16, 5);
}

/* 0x808620E0: not read further (by use): no calls; fields + 256, + 258, + 260, + 840 */
static void mh_620e0(GM_CTX) {
    R(5) = gm_u8(R(3) + 840);
    R(9) = MH_RO_97A8;
    LFS(2, R(4) + 232);
    LFS(0, R(9) + 116);
    R(7) = 0;
    LFS(1, R(9) + 88);
    R(8) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    FS(2, F(0) * F(2));
    R(4) = R(9) + 96;
    LFS(0, R(4) + R(8));
    R(0) = -8192;
    LFS(5, R(9) + 120);
    R(6) = R(9) + 104;
    FS(6, F(2) + F(0));
    LFS(4, R(9) + 72);
    LFS(3, R(9) + 124);
    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(4) = R(9) + 112;
    LFS(2, R(6) + R(8));
    LFS(0, R(9) + 128);
    R(4) = (int16_t)ld16(base, (R(4) + R(5)));
    STFS(R(3) + AC_SPEED_X, 6);
    STFS(R(3) + AC_SPEED_Y, 5);
    STFS(R(3) + AC_SPEED_Z, 4);
    gm_set_u32(R(3) + 1048, R(7));
    STFS(R(3) + AC_ACCEL_Y, 3);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_MAX_FALL_SPEED, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + AC_ACCEL_F, 0);
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    st16(base, (R(3) + AC_ANGLE_Y), R(4));
    st16(base, (R(3) + AC_ANGLE_Z), R(7));
}

/* 0x80862170: daMegaHammer_c::initializeState_Wait (its StateID's, sinit) */
static void mh_initializeState_Wait(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_97F0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80862190: daMegaHammer_c::finalizeState_Wait (its StateID's, sinit) */
static void mh_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808621A0: daMegaHammer_c::executeState_Wait (its StateID's, sinit) */
static void mh_executeState_Wait(GM_CTX) {
    I2_FN(0x808621A0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1040);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    R(3) = R(0);
    BL(0x808621C8u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x808621ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358004;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80862204u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 1044);
                if (CMPS(R(0), 0) != 0) {
                    R(12) = gm_u32(R(31) + 916);
                    R(3) = R(31) + 916;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = MH_SID_MOVE;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80862248u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(31) + 916);
                    R(3) = R(31) + 916;
                    R(12) = gm_u32(R(12) + 28);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8086225Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                return;
            }
        }
    }
    R(3) = R(31);
    BL(0x8086221Cu, hle_Delete__7fBase_cFv);
}

/* 0x80862270: daMegaHammer_c::initializeState_Move (its StateID's, sinit) */
static void mh_initializeState_Move(GM_CTX) {
    I2_FN(0x80862270u);
    R(5) = MH_RO_97A8;
    R(4) = R(5) + 136;
    LFS(3, R(5) + 144);
    NV_R(31, R(3));
    LFS(2, R(5) + 72);
    R(0) = gm_u8(R(3) + 840);
    LFS(1, R(5) + 148);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(5) + 152);
    LFS(4, R(4) + R(0));
    R(4) = R(31) + AC_POS_X;
    STFS(R(3) + AC_SPEED_X, 4);
    STFS(R(3) + AC_SPEED_Y, 3);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
    R(3) = R(3) + 124;
    BL(0x808622CCu, hle_fn_8016F130);
    R(3) = R(31) + 124;
    R(4) = R(31) + AC_ANGLE_X;
    BL(0x808622D8u, fn_8016F050);
    R(0) = 4;
    gm_set_u32(R(31) + 1052, R(0));
    R(3) = R(31) + 328;
    BL(0x808622E8u, hle_ActivePhysics_AddToList);
}

/* 0x80862300: daMegaHammer_c::finalizeState_Move (its StateID's, sinit) */
static void mh_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80862310: daMegaHammer_c::executeState_Move (its StateID's, sinit) */
static void mh_executeState_Move(GM_CTX) {
    I2_FN(0x80862310u);
    gptr sp = gm_frame_sp;
    R(4) = MH_RO_9844;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(0) = R(5) + R(0);
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    BL(0x80862350u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80862358u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(29) + 1052);
    if (CMPS(R(0), 0) > 0) {
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(29) + 1052, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 380);
            R(0) = R(0) | 0x200u;
            gm_set_u32(R(29) + 380, R(0));
        }
    }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x80862394u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 493;
    R(7) = 0;
    BL(0x808623ACu, fn_80198660);
}

/* 0x808623D0: not read further (by use): no calls; fields + 232, + 256, + 258, + 260, + 1016, + 1018, + 1020 */
static void mh_623d0(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(1, R(3) + AC_SPEED_X);
    LFS(0, F_0_97F0);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(5) = ld16(base, (R(3) + 1016));
        R(0) = ld16(base, (R(3) + 1020));
        R(4) = ld16(base, (R(3) + 1018));
        R(7) = (int16_t)R(5);
        R(8) = (int16_t)ld16(base, (R(3) + 256));
        R(0) = (int16_t)R(0);
        R(5) = (int16_t)R(4);
        R(6) = (int16_t)ld16(base, (R(3) + 258));
        R(4) = (int16_t)ld16(base, (R(3) + 260));
        R(7) = R(8) + R(7);
        R(5) = R(6) + R(5);
        st16(base, (R(3) + 256), R(7));
        R(0) = R(4) + R(0);
        st16(base, (R(3) + 258), R(5));
        st16(base, (R(3) + 260), R(0));
        return;
    }
    R(5) = ld16(base, (R(3) + 1016));
    R(4) = ld16(base, (R(3) + 1018));
    R(8) = (int16_t)R(5);
    R(7) = (int16_t)ld16(base, (R(3) + 256));
    R(0) = ld16(base, (R(3) + 1020));
    R(6) = (int16_t)R(4);
    R(5) = (int16_t)ld16(base, (R(3) + 258));
    R(7) = R(7) - R(8);
    R(4) = (int16_t)R(0);
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(5) = R(5) - R(6);
    st16(base, (R(3) + 256), R(7));
    R(0) = R(0) - R(4);
    st16(base, (R(3) + 258), R(5));
    st16(base, (R(3) + 260), R(0));
}

/* 0x80862470: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80198660; fields + 0 */
static void mh_62470(GM_CTX) {
    I2_FN(0x80862470u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = R(3);
    NV_R(31, gm_u32(R(3) + 0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x808624A0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 493;
    R(7) = 0;
    BL(0x808624B8u, fn_80198660);
}

/* 0x808624D0: not read further (by use): no calls; fields + 256 */
static void mh_624d0(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(0) = R(4) + 5120;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
}

/* 0x808624E0: daMegaHammer_c::finalUpdate (vtable 0x8096E950 + 0x5C) */
static void mh_finalUpdate(GM_CTX) {
    hle_fn_2_F4610(ctx, base); return;
}

/* 0x808624F0: daMegaHammer_c::dtor (vtable 0x8096E950 + 0x48) */
static void mh_dtor(GM_CTX) {
    I2_FN(0x808624F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1028;
        BL(0x80862520u, hle_fn_8016A340);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 976;
            R(4) = -1;
            BL(0x80862534u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80862540u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80862550u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80862570: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mh_sinit(GM_CTX) {
    I2_FN(0x80862570u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, MH_PROFILE);
    R(3) = R(29) + 432;
    NV_R(27, gm_u32(R(29) + 432));
    R(6) = R(29) + 444;
    R(5) = R(29) + 456;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MH_BSS_C948);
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
    BL(0x808625F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, MH_DATA_EB50);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80860000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 10032;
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
    BL(0x8086265Cu, __register_global_object_8076D820);
    R(3) = R(29) + 468;
    R(6) = R(29) + 480;
    R(5) = R(29) + 492;
    NV_R(27, gm_u32(R(29) + 468));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 536;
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
    BL(0x808626BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 10032;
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
    BL(0x80862718u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x808628B0: the profile's build (MIDDLE_BG_FOR_CASTLE_LUDWIG): new daMiddleBgForCastleLudwig_c, its constructor inlined (the vtable 0x8096EECC) */
static void mbfcl_build(GM_CTX) {
    I2_FN(0x808628B0u);
    R(3) = 1896;
    BL(0x808628C4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808628D0u, hle_fn_2_F5190);
    }
}

/* 0x808628E0: the profile's build (BOTTOM_BG_FOR_CASTLE_LUDWIG): new daMiddleBGForCastleLudwig_c, its constructor inlined (the vtable 0x8096EC28) */
static void bbfcl_build(GM_CTX) {
    I2_FN(0x808628E0u);
    R(3) = 1896;
    BL(0x808628F8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80862908u, hle_fn_2_F5190);
        R(3) = BBFCL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80862930: not read further (by use): no calls */
static void bbfcl_62930(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80862940: daMiddleBgForCastleLudwig_c::daMiddleBgForCastleLudwig_c (by use: the build's constructor, the vtable 0x8096EECC) */
static void mbfcl_ctor(GM_CTX) {
    I2_FN(0x80862940u);
    NV_R(31, R(3));
    BL(0x80862958u, hle___ct__5dEn_cFv);
    R(3) = R(31) + 1316;
    R(4) = MBFCL_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x8086296Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 1344, R(0));
    R(3) = R(31) + 1348;
    BL(0x8086297Cu, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31) + 1412;
    R(6) = 228;
    R(4) = DBG_CTR_C___CT;
    R(5) = DBG_CTR_C___DT;
    R(7) = 2;
    BL(0x8086299Cu, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808629C0: not read further (by use): calls __destroy_arr, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv, __dt__5dEn_cFv, _Z17FreeFromGameHeap1Pv */
static void bbfcl_629c0(GM_CTX) {
    I2_FN(0x808629C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 228;
        R(4) = DBG_CTR_C___DT;
        R(6) = 2;
        R(3) = R(3) + 1412;
        BL(0x808629FCu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80862A08u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80862A14u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80862A20u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80862A30u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80862A50: not read further (by use): calls entry__9dBg_ctr_cFv, release__9dBg_ctr_cFv */
static void bbfcl_62a50(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1412;
        hle_entry__9dBg_ctr_cFv(ctx, base); return;
    }
    R(3) = R(3) + 1412;
    hle_release__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x80862A70: not read further (by use): calls fn_8016A0F0, entry__9dBg_ctr_cFv, release__9dBg_ctr_cFv */
static void bbfcl_62a70(GM_CTX) {
    I2_FN(0x80862A70u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 1;
        R(5) = 0;
        R(3) = R(3) + 1348;
        BL(0x80862AA4u, hle_fn_8016A0F0);
    } else {
        R(4) = 1;
        R(5) = 1;
        R(3) = R(3) + 1348;
        BL(0x80862AB8u, hle_fn_8016A0F0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(30) + 1640;
        BL(0x80862AC8u, hle_entry__9dBg_ctr_cFv);
        R(3) = R(30) + 1412;
        BL(0x80862AD0u, hle_entry__9dBg_ctr_cFv);
    } else {
        R(3) = R(30) + 1640;
        BL(0x80862ADCu, hle_release__9dBg_ctr_cFv);
        R(3) = R(30) + 1412;
        BL(0x80862AE4u, hle_release__9dBg_ctr_cFv);
    }
}

/* 0x80862B00: not read further (by use): calls fn_80168400, rndInt__8dGameComFUl, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, fn_8000D660 */
static void bbfcl_62b00(GM_CTX) {
    I2_FN(0x80862B00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    R(3) = R(3) + 1348;
    BL(0x80862B20u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, BBFCL_DATA_EBC0);
    NV_R(28, 0);
    NV_R(31, 10);
    for (;;) {
        NV_R(29, R(27) + R(28));
        R(3) = 100;
        BL(0x80862B40u, hle_rndInt__8dGameComFUl);
        R(0) = R(3) ^ 0xAu;
        R(3) = sp + 8;
        R(0) = cntlzw(R(0));
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u8(R(29) + 1892, (uint8_t)R(0));
        R(4) = gm_u32(R(30) + 0);
        BL(0x80862B60u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
        R(4) = R(3);
        CR0(ctx, R(4));
        R(3) = R(27) + 1348;
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(4) + 12);
        } else {
            R(4) = 0;
        }
        R(5) = gm_u8(R(29) + 1892);
        BL(0x80862B80u, hle_fn_8000D660);
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(28), 2) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80862BB0: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, fn_8000D660 */
static void bbfcl_62bb0(GM_CTX) {
    I2_FN(0x80862BB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    NV_R(28, R(4));
    R(3) = R(3) + 1348;
    BL(0x80862BD4u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, BBFCL_DATA_EBC0);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(28) + R(29);
        NV_R(30, R(27) + R(29));
        R(0) = gm_u8(R(3) + 1892);
        R(3) = sp + 8;
        gm_set_u8(R(30) + 1892, (uint8_t)R(0));
        R(4) = gm_u32(R(31) + 0);
        BL(0x80862C00u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
        R(4) = R(3);
        CR0(ctx, R(4));
        R(3) = R(27) + 1348;
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(4) + 12);
        } else {
            R(4) = 0;
        }
        R(5) = gm_u8(R(30) + 1892);
        BL(0x80862C20u, hle_fn_8000D660);
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 2) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80862C50: daMiddleBGForCastleLudwig_c::create (vtable 0x8096EC28 + 0x8) */
static void bbfcl_create(GM_CTX) {
    I2_FN(0x80862C50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    { ctx->lr = 0x80862C74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    { ctx->lr = 0x80862C88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = BBFCL_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80862CA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80862CB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80862CD0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064BE0, adjustFrmHeap__16dHeapAllocator_cFv; fields + 1352 (by use) */
static void bbfcl_createModel_2cd0(GM_CTX) {
    I2_FN(0x80862CD0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80862D08u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = BBFCL_DATA_EBC8;
    R(4) = R(31) - 5148;
    R(3) = R(3) + 4;
    BL(0x80862D28u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) - 5148;
    BL(0x80862D38u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 12;
    R(5) = R(29) + 1316;
    R(6) = 96;
    R(7) = 1;
    R(8) = 0;
    BL(0x80862D58u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(31, gm_u32(R(29) + 1352));
    NV_R(30, 0);
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80862D8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(31);
    } else {
        R(3) = 0;
    }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x30000u;
    R(4) = R(4) + 1;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80862DC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1348;
    BL(0x80862DD0u, hle_fn_80064BE0);
    R(3) = R(29) + 1316;
    BL(0x80862DD8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80862E00: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv, fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, fn_8000D660; fields + 172, + 176, + 180, + 911 */
static void bbfcl_62e00(GM_CTX) {
    I2_FN(0x80862E00u);
    gptr sp = gm_frame_sp;
    R(6) = 3;
    R(5) = sp + 24;
    R(8) = sp + 12;
    NV_R(31, 0);
    NV_R(30, BBFCL_RO_9850);
    LFS(4, R(30) + 4);
    NV_R(28, R(3));
    LFS(3, R(30) + 8);
    R(4) = R(28);
    LFS(0, R(3) + AC_POS_X);
    LFS(6, R(3) + AC_POS_Y);
    LFS(5, R(3) + AC_POS_Z);
    STFS(R(3) + 1868, 0);
    LFS(2, R(30) + 12);
    STFS(R(3) + 1880, 0);
    LFS(1, R(30) + 16);
    STFS(R(3) + 1872, 6);
    LFS(0, R(30) + 20);
    STFS(R(3) + 1876, 5);
    STFS(R(3) + 1884, 6);
    STFS(R(3) + 1888, 5);
    STFS(R(3) + AC_SCALE_X, 4);
    STFS(R(3) + AC_SCALE_Y, 4);
    STFS(R(3) + AC_SCALE_Z, 4);
    STFS(sp + 12, 4);
    STFS(sp + 16, 4);
    STFS(sp + 20, 4);
    STFS(sp + 24, 3);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    gm_set_u32(sp + 40, R(31));
    gm_set_u32(sp + 44, R(31));
    gm_set_u32(sp + 48, R(31));
    R(7) = gm_u8(R(3) + 911);
    R(3) = R(3) + 1412;
    BL(0x80862EB4u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(28) + 1412;
    BL(0x80862EBCu, hle_entry__9dBg_ctr_cFv);
    LFS(3, R(30) + 24);
    R(4) = R(28);
    LFS(2, R(30) + 12);
    R(3) = R(28) + 1640;
    LFS(1, R(30) + 28);
    R(5) = sp + 24;
    LFS(0, R(30) + 20);
    R(8) = sp + 12;
    STFS(sp + 24, 3);
    R(6) = 3;
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    gm_set_u32(sp + 40, R(31));
    gm_set_u32(sp + 44, R(31));
    gm_set_u32(sp + 48, R(31));
    R(7) = gm_u8(R(28) + 911);
    BL(0x80862F04u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(28) + 1640;
    BL(0x80862F0Cu, hle_entry__9dBg_ctr_cFv);
    R(3) = R(28) + 1348;
    BL(0x80862F14u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, BBFCL_DATA_EBC0);
    NV_R(29, 0);
    for (;;) {
        R(4) = R(28) + R(29);
        R(3) = sp + 8;
        gm_set_u8(R(4) + 1892, (uint8_t)R(31));
        R(4) = gm_u32(R(30) + 0);
        BL(0x80862F38u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
        R(4) = R(3);
        CR0(ctx, R(4));
        R(3) = R(28) + 1348;
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(4) + 12);
        } else {
            R(4) = 0;
        }
        R(5) = 0;
        BL(0x80862F58u, hle_fn_8000D660);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 2) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 76));
    R(3) = 1;
}

/* 0x80862F90: daMiddleBGForCastleLudwig_c::execute (vtable 0x8096EC28 + 0x20) */
static void bbfcl_execute(GM_CTX) {
    I2_FN(0x80862F90u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80862FBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 672);
    ctx->ctr = R(12);
    { ctx->lr = 0x80862FD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(30) + 1412);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x80862FE0u, hle_calc__9dBg_ctr_cFv);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 228);
        if (CMPS(R(30), 2) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80863010: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; fields + 172, + 176, + 180 (by use) */
static void bbfcl_calcModel_3010(GM_CTX) {
    I2_FN(0x80863010u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80863038u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80863044u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80863050u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x80863070: daMiddleBGForCastleLudwig_c::doDelete (vtable 0x8096EC28 + 0x14) */
static void bbfcl_doDelete(GM_CTX) {
    I2_FN(0x80863070u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1412);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x80863094u, hle_release__9dBg_ctr_cFv);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 228);
        if (CMPS(R(30), 2) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808630C0: daMiddleBGForCastleLudwig_c::draw (vtable 0x8096EC28 + 0x2C) */
static void bbfcl_draw(GM_CTX) {
    I2_FN(0x808630C0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808630DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808630F0: (empty; no StateID or vtable here refers to it) (by use) */
static void bbfcl_noop_630f0(GM_CTX) {
    return;
}

/* 0x80863100: (empty; no StateID or vtable here refers to it) (by use) */
static void bbfcl_noop_63100(GM_CTX) {
    return;
}

/* 0x80863110: not read further (by use): no calls */
static void bbfcl_63110(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80863120: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064BE0, adjustFrmHeap__16dHeapAllocator_cFv; fields + 1352 (by use) */
static void bbfcl_createModel_3120(GM_CTX) {
    I2_FN(0x80863120u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80863158u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = BBFCL_DATA_EBF8;
    R(4) = R(31) - 5100;
    R(3) = R(3) + 4;
    BL(0x80863178u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) - 5100;
    BL(0x80863188u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 12;
    R(5) = R(29) + 1316;
    R(6) = 96;
    R(7) = 1;
    R(8) = 0;
    BL(0x808631A8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(31, gm_u32(R(29) + 1352));
    NV_R(30, 0);
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x808631DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(31);
    } else {
        R(3) = 0;
    }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x30000u;
    R(4) = R(4) + 1;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80863218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1348;
    BL(0x80863220u, hle_fn_80064BE0);
    R(3) = R(29) + 1316;
    BL(0x80863228u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80863250: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv; fields + 172, + 176, + 180, + 911 */
static void bbfcl_63250(GM_CTX) {
    I2_FN(0x80863250u);
    gptr sp = gm_frame_sp;
    R(6) = 3;
    R(5) = sp + 20;
    R(8) = sp + 8;
    NV_R(31, 0);
    NV_R(30, BBFCL_RO_9850);
    NV_R(29, R(3));
    LFS(4, R(30) + 4);
    R(4) = R(29);
    LFS(0, R(3) + AC_POS_X);
    LFS(6, R(3) + AC_POS_Y);
    LFS(5, R(3) + AC_POS_Z);
    STFS(R(3) + 1868, 0);
    LFS(3, R(30) + 8);
    STFS(R(3) + 1880, 0);
    LFS(2, R(30) + 12);
    STFS(R(3) + 1872, 6);
    LFS(1, R(30) + 16);
    STFS(R(3) + 1876, 5);
    LFS(0, R(30) + 20);
    STFS(R(3) + 1884, 6);
    STFS(R(3) + 1888, 5);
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
    gm_set_u32(sp + 36, R(31));
    gm_set_u32(sp + 40, R(31));
    gm_set_u32(sp + 44, R(31));
    R(7) = gm_u8(R(3) + 911);
    R(3) = R(3) + 1412;
    BL(0x80863300u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(29) + 1412;
    BL(0x80863308u, hle_entry__9dBg_ctr_cFv);
    LFS(3, R(30) + 24);
    R(4) = R(29);
    LFS(2, R(30) + 12);
    R(3) = R(29) + 1640;
    LFS(1, R(30) + 28);
    R(5) = sp + 20;
    LFS(0, R(30) + 20);
    R(8) = sp + 8;
    STFS(sp + 20, 3);
    R(6) = 3;
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    gm_set_u32(sp + 36, R(31));
    gm_set_u32(sp + 40, R(31));
    gm_set_u32(sp + 44, R(31));
    R(7) = gm_u8(R(29) + 911);
    BL(0x80863350u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(29) + 1640;
    BL(0x80863358u, hle_entry__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x80863380: not read further (by use): no calls; fields + 96 */
static void bbfcl_63380(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 672);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80863390: (empty; no StateID or vtable here refers to it) (by use) */
static void bbfcl_noop_63390(GM_CTX) {
    return;
}

/* 0x808633A0: daMiddleBGForCastleLudwig_c::dtor (vtable 0x8096EC28 + 0x48) */
static void bbfcl_dtor(GM_CTX) {
    I2_FN(0x808633A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808633CCu, hle_fn_2_F5210);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808633DCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80863400: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bbfcl_sinit(GM_CTX) {
    I2_FN(0x80863400u);
    gptr sp = gm_frame_sp;
    R(12) = MBFCL_PROFILE;
    R(5) = R(12) + 1512;
    R(4) = R(12) + 1524;
    R(3) = R(12) + 1536;
    NV_R(30, R(12) + 1548);
    R(11) = gm_u32(R(12) + 1512);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 1524);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 1536);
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
    BL(0x80863480u, hle_fn_2_F5180);
    NV_R(29, 0x809A0000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) - 13868;
    BL(0x80863494u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 13868;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = BBFCL_DATA_F1C4;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_80863590;
    R(8) = gm_u32(sp + 8);
    R(5) = BBFCL_BSS_C9C8;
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
    gm_set_u32(R(29) - 13868, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x80863504u, __register_global_object_8076D820);
}

/* 0x808638D0: the profile's build (MINI_GAME_BALLOON): new daMiniGameBalloon_c, its constructor inlined (the vtable 0x8096F2E8) */
static void mgb_build(GM_CTX) {
    I2_FN(0x808638D0u);
    R(3) = 2136;
    BL(0x808638ECu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808638FCu, hle___ct__5dEn_cFv);
        R(3) = MGB_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        NV_R(31, 0);
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1324, R(31));
        R(3) = R(30) + 1340;
        gm_set_u32(R(30) + 1328, R(4));
        gm_set_u32(R(30) + 1332, R(31));
        gm_set_u32(R(30) + 1336, R(31));
        BL(0x8086392Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1328, R(3));
        R(3) = R(30) + 1376;
        gm_set_u32(R(30) + 1368, R(31));
        BL(0x80863944u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(30) + 1404, R(31));
        R(3) = R(30) + 1408;
        BL(0x80863950u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(31, R(30) + 1472);
        R(3) = R(31);
        BL(0x8086395Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(30) + 1528;
        R(4) = MGB_DATA_1528;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80863970u, fn_800C0D70);
        NV_R(31, R(30) + 1828);
        R(3) = R(31);
        BL(0x8086397Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = D_80329A20;
        gm_set_u32(R(31) + 0, R(3));
    }
    R(3) = R(30);
}

/* 0x808639B0: daMiniGameBalloon_c::create (vtable 0x8096F2E8 + 0x8) */
static void mgb_create(GM_CTX) {
    I2_FN(0x808639B0u);
    gptr sp = gm_frame_sp;
    NV_R(29, MGB_RO_9870);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 20) & 0x3u;
    gm_set_u32(R(3) + 1316, R(0));
    BL(0x808639E8u, hle_fn_2_F6390);
    NV_R(31, 0x80430000u);
    LFS(3, R(29) + 56);
    R(4) = gm_u32(R(28) + 1316);
    NV_R(30, 0x80430000u);
    LFS(1, R(29) + 60);
    R(3) = R(29) + 40;
    LFS(0, F_80);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(2, F_256);
    R(4) = R(4) + 1;
    FS(0, F(1) + F(0));
    LFS(1, R(3) + R(0));
    gm_set_u32(R(28) + 1824, R(4));
    R(4) = R(28);
    R(3) = R(28) + 328;
    R(5) = R(29) + 0;
    STFS(R(28) + AC_SCALE_X, 1);
    STFS(R(28) + AC_SCALE_Y, 1);
    STFS(R(28) + AC_SCALE_Z, 1);
    STFS(R(28) + 208, 3);
    STFS(R(28) + 212, 3);
    STFS(R(28) + 216, 3);
    STFS(R(28) + 800, 3);
    STFS(R(28) + 804, 3);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(28) + 824, 2);
    STFS(R(28) + 828, 2);
    STFS(R(28) + 832, 0);
    STFS(R(28) + 836, 0);
    STFS(R(28) + AC_SPEED_X, 3);
    STFS(R(28) + AC_SPEED_Y, 3);
    STFS(R(28) + AC_SPEED_Z, 3);
    BL(0x80863A78u, hle_ActivePhysics_InitWithStruct);
    R(0) = 1;
    gm_set_u8(R(28) + 486, (uint8_t)R(0));
    R(3) = R(28) + 328;
    BL(0x80863A88u, hle_ActivePhysics_AddToList);
    LFS(4, R(29) + 64);
    R(3) = R(28);
    LFS(3, R(29) + 56);
    FU(5) = FU(4);
    LFS(2, R(29) + 68);
    LFS(1, R(28) + AC_SCALE_X);
    LFS(0, R(28) + AC_SCALE_Y);
    FS(4, F(4) * F(1));
    LFS(1, R(31) - 17656);
    FS(5, F(5) * F(0));
    LFS(0, R(30) - 17652);
    STFS(R(28) + 364, 4);
    STFS(R(28) + 368, 5);
    STFS(R(28) + 800, 3);
    STFS(R(28) + 804, 3);
    STFS(R(28) + 792, 2);
    STFS(R(28) + 796, 2);
    STFS(R(28) + 808, 1);
    STFS(R(28) + 812, 0);
    BL(0x80863AD8u, hle_fn_2_F65E0);
    R(3) = R(28);
    BL(0x80863AE0u, hle_fn_2_F6930);
    LFS(2, R(28) + AC_POS_X);
    LFS(1, R(28) + AC_POS_Y);
    R(3) = R(28);
    LFS(0, R(28) + AC_POS_Z);
    R(4) = MGB_SID_SHOWRULEWAIT;
    STFS(R(28) + 2116, 2);
    STFS(R(28) + 2120, 1);
    STFS(R(28) + 2124, 0);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80863B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1376;
    BL(0x80863B1Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80863B40: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 4, + 1316, + 1324, + 1408 (by use) */
static void mgb_createModel_3b40(GM_CTX) {
    I2_FN(0x80863B40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, MGB_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1376;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80863B84u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 36;
    R(3) = R(3) + 4;
    BL(0x80863B9Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1404, R(3));
    R(3) = R(28) + 1404;
    R(4) = R(29) + 36;
    BL(0x80863BACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1408;
    R(4) = sp + 32;
    R(5) = R(28) + 1376;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80863BD0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1408;
    BL(0x80863BD8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(28) + FB_PARAM);
    R(3) = R(28) + 1404;
    R(4) = R(29) + 56;
    R(0) = rotl32(R(0), 28) & 0x1u;
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = R(29) + 48;
    }
    BL(0x80863BF8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1472;
    R(4) = sp + 28;
    gm_set_u32(sp + 28, R(30));
    R(5) = sp + 24;
    R(6) = R(28) + 1376;
    R(7) = 0;
    BL(0x80863C1Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(28) + 1472;
    R(4) = R(28) + 1408;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x80863C34u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(28) + 1408;
    LFS(1, F_1_98B8);
    R(4) = R(28) + 1472;
    BL(0x80863C48u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 26440);
    R(3) = R(28) + 1472;
    BL(0x80863C54u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1404;
    R(4) = R(29) + 36;
    BL(0x80863C60u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1324, R(3));
    R(4) = sp + 16;
    R(5) = sp + 12;
    R(6) = R(28) + 1376;
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1328;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 16, R(30));
    BL(0x80863C88u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1324);
    R(3) = R(28) + 1328;
    gm_set_u32(sp + 8, R(0));
    R(4) = R(28) + 1408;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 1;
    BL(0x80863CA8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1408);
    R(3) = R(28) + 1408;
    R(4) = R(28) + 1328;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80863CC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(28) + 1316);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 40, R(0));
    R(3) = 0x80940000u;
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(3) - 26432); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 44, R(0));
    R(3) = R(28) + 1328;
    R(4) = 0;
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80863CF0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = 0x80940000u;
    R(3) = R(28) + 1328;
    LFS(1, F_0_98A8);
    R(4) = 0;
    BL(0x80863D04u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1376;
    BL(0x80863D0Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80863D30: daMiniGameBalloon_c::execute (vtable 0x8096F2E8 + 0x20) */
static void mgb_execute(GM_CTX) {
    I2_FN(0x80863D30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80863D58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1316);
    R(4) = MGB_RO_9898;
    R(3) = 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
}

/* 0x80863D90: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void mgb_calcModel_3d90(GM_CTX) {
    I2_FN(0x80863D90u);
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
    BL(0x80863DE4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80863DF8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80863E0Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80863E20u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80863E34u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1408;
    R(4) = R(31) + 124;
    BL(0x80863E40u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1408;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80863E4Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1408;
    R(4) = 0;
    BL(0x80863E58u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80863E70: daMiniGameBalloon_c::finalUpdate (vtable 0x8096F2E8 + 0x5C) */
static void mgb_finalUpdate(GM_CTX) {
    I2_FN(0x80863E70u);
    NV_R(31, R(3));
    BL(0x80863E88u, hle_fn_2_F65E0);
    R(3) = R(31);
    BL(0x80863E90u, hle_fn_2_F6930);
}

/* 0x80863EB0: daMiniGameBalloon_c::draw (vtable 0x8096F2E8 + 0x2C) */
static void mgb_draw(GM_CTX) {
    I2_FN(0x80863EB0u);
    { uint32_t ea_ = R(3) + 1408; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80863ECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80863EE0: daMiniGameBalloon_c::deleteReady (vtable 0x8096F2E8 + 0x38) */
static void mgb_deleteReady(GM_CTX) {
    return;
}

/* 0x80863EF0: daMiniGameBalloon_c::doDelete (vtable 0x8096F2E8 + 0x14) */
static void mgb_doDelete(GM_CTX) {
    I2_FN(0x80863EF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80863F08u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1396);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1328);
        R(3) = R(31) + 1328;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80863F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1472);
        R(3) = R(31) + 1472;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80863F3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1408);
        R(3) = R(31) + 1408;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80863F50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80863F70: daMiniGameBalloon_c::initializeState_ShowRuleWait (its StateID's, sinit) */
static void mgb_initializeState_ShowRuleWait(GM_CTX) {
    return;
}

/* 0x80863F80: daMiniGameBalloon_c::executeState_ShowRuleWait (its StateID's, sinit) */
static void mgb_executeState_ShowRuleWait(GM_CTX) {
    I2_FN(0x80863F80u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1408);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1408;
    { ctx->lr = 0x80863FA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x809A0000u;
    R(3) = gm_u32(R(3) - 13176);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 224);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MGB_SID_MOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80863FE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80864000: daMiniGameBalloon_c::finalizeState_ShowRuleWait (its StateID's, sinit) */
static void mgb_finalizeState_ShowRuleWait(GM_CTX) {
    return;
}

/* 0x80864010: daMiniGameBalloon_c::initializeState_Move (its StateID's, sinit) */
static void mgb_initializeState_Move(GM_CTX) {
    return;
}

/* 0x80864020: daMiniGameBalloon_c::executeState_Move (its StateID's, sinit) */
static void mgb_executeState_Move(GM_CTX) {
    I2_FN(0x80864020u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1408);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1408;
    { ctx->lr = 0x80864048u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x809A0000u;
    R(3) = gm_u32(R(3) - 13176);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 224);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MGB_SID_SHOWRESULTWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80864080u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808640A0: daMiniGameBalloon_c::finalizeState_Move (its StateID's, sinit) */
static void mgb_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808640B0: daMiniGameBalloon_c::initializeState_ShowResultWait (its StateID's, sinit) */
static void mgb_initializeState_ShowResultWait(GM_CTX) {
    return;
}

/* 0x808640C0: daMiniGameBalloon_c::executeState_ShowResultWait (its StateID's, sinit) */
static void mgb_executeState_ShowResultWait(GM_CTX) {
    return;
}

/* 0x808640D0: daMiniGameBalloon_c::finalizeState_ShowResultWait (its StateID's, sinit) */
static void mgb_finalizeState_ShowResultWait(GM_CTX) {
    return;
}

/* 0x808640E0: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void mgb_640e0(GM_CTX) {
    I2_FN(0x808640E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1408;
    BL(0x808640FCu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = MGB_DATA_F270;
    BL(0x80864110u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1408;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = R(31) + 1764;
    BL(0x80864130u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(31) + 1764;
    R(4) = R(31) + 1812;
    BL(0x8086413Cu, hle_fn_8016F130);
}

/* 0x80864150: daMiniGameBalloon_c::Normal_VsPlHitCheck (vtable 0x8096F2E8 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_Normal_VsPlHitCheck(GM_CTX) {
    return;
}

/* 0x80864160: daMiniGameBalloon_c::Normal_VsYoshiHitCheck (vtable 0x8096F2E8 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_Normal_VsYoshiHitCheck(GM_CTX) {
    return;
}

/* 0x80864170: daMiniGameBalloon_c::Normal_VsEnHitCheck (vtable 0x8096F2E8 + 0xF4; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_Normal_VsEnHitCheck(GM_CTX) {
    return;
}

/* 0x80864180: daMiniGameBalloon_c::hitCallback_Cannon (vtable 0x8096F2E8 + 0x128; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_hitCallback_Cannon(GM_CTX) {
    I2_FN(0x80864180u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(30, gm_u32(R(5) + 4));
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    NV_R(28, gm_u32(SCOREMNG_P));
    NV_R(31, MGB_PROFILE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x808641C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(28);
    R(5) = gm_u32(R(29) + 1824);
    R(4) = R(29) + AC_POS_X;
    R(6) = (int8_t)R(0);
    R(5) = R(5) - 1;
    BL(0x808641DCu, hle_fn_800E2410);
    R(3) = 0x809A0000u;
    NV_R(27, gm_u32(MGB_BSS_CC88));
    if (CMPS(R(27), 0) != 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80864200u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(27);
        R(5) = gm_u32(R(29) + 1824);
        R(4) = (int8_t)R(0);
        BL(0x80864214u, hle_fn_2_F8D90);
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80864228u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(3) + 0);
    R(3) = 0x809A0000u;
    R(5) = gm_u32(R(29) + 1824);
    R(4) = (int8_t)R(4);
    R(0) = gm_u32(MGB_BSS_CC88);
    R(3) = ((int32_t)R(4) * 12);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
    R(3) = R(0) + R(3);
    NV_R(27, gm_u32(R(3) + 120));
    int skip_56 = 0;
    int skip_57 = 0;
    int skip_58 = 0;
    int skip_59 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 2) == 0) {
            skip_56 = 1;
        }
        if (!skip_56) {
            if (CMPS(R(5), 3) == 0) {
                skip_57 = 1;
            }
            if (!skip_57) {
                if (CMPS(R(5), 4) == 0) {
                    skip_58 = 1;
                }
                if (!skip_58) {
                    skip_59 = 1;
                }
            }
        }
    }
    if (!skip_59) {
        if (!skip_58) {
            if (!skip_57) {
                if (!skip_56) {
                    R(4) = 0x80430000u;
                    R(3) = sp + 40;
                    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(4) = R(29) + AC_POS_X;
                    BL(0x80864280u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(28);
                    R(5) = sp + 40;
                    R(6) = (int16_t)R(27);
                    R(4) = 1527;
                    R(7) = 0;
                    BL(0x80864298u, YetAnotherSoundPlayer_80198FC0);
                    skip_59 = 1;
                }
                if (!skip_59) {
                    R(4) = 0x80430000u;
                    R(3) = sp + 32;
                    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(4) = R(29) + AC_POS_X;
                    BL(0x808642B0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(28);
                    R(5) = sp + 32;
                    R(6) = (int16_t)R(27);
                    R(4) = 1528;
                    R(7) = 0;
                    BL(0x808642C8u, YetAnotherSoundPlayer_80198FC0);
                    skip_59 = 1;
                }
            }
            if (!skip_59) {
                R(4) = 0x80430000u;
                R(3) = sp + 24;
                NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(29) + AC_POS_X;
                BL(0x808642E0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(28);
                R(5) = sp + 24;
                R(6) = (int16_t)R(27);
                R(4) = 1529;
                R(7) = 0;
                BL(0x808642F8u, YetAnotherSoundPlayer_80198FC0);
                skip_59 = 1;
            }
        }
        if (!skip_59) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(29) + AC_POS_X;
            BL(0x80864310u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = sp + 16;
            R(6) = (int16_t)R(27);
            R(4) = 1530;
            R(7) = 0;
            BL(0x80864328u, YetAnotherSoundPlayer_80198FC0);
        }
    }
    R(3) = 0x80940000u;
    LFS(2, R(29) + AC_POS_Y);
    LFS(1, R(29) + AC_POS_X);
    R(0) = -1;
    LFS(0, F_5500);
    STFS(sp + 48, 1);
    STFS(sp + 52, 2);
    STFS(sp + 56, 0);
    R(3) = gm_u32(R(29) + 1316);
    gm_set_u32(sp + 8, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_60 = 0;
    int skip_61 = 0;
    int skip_62 = 0;
    int skip_63 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 1) == 0) {
            skip_60 = 1;
        }
        if (!skip_60) {
            if (CMPS(R(3), 2) == 0) {
                skip_61 = 1;
            }
            if (!skip_61) {
                if (CMPS(R(3), 3) == 0) {
                    skip_62 = 1;
                }
                if (!skip_62) {
                    skip_63 = 1;
                }
            }
        }
    }
    if (!skip_63) {
        if (!skip_62) {
            if (!skip_61) {
                if (!skip_60) {
                    R(3) = 255;
                    R(0) = 0;
                    gm_set_u8(sp + 8, (uint8_t)R(3));
                    gm_set_u8(sp + 9, (uint8_t)R(3));
                    gm_set_u8(sp + 10, (uint8_t)R(0));
                    gm_set_u8(sp + 11, (uint8_t)R(3));
                    skip_63 = 1;
                }
                if (!skip_63) {
                    R(3) = 255;
                    R(4) = 115;
                    R(0) = 0;
                    gm_set_u8(sp + 8, (uint8_t)R(4));
                    gm_set_u8(sp + 9, (uint8_t)R(3));
                    gm_set_u8(sp + 10, (uint8_t)R(0));
                    gm_set_u8(sp + 11, (uint8_t)R(3));
                    skip_63 = 1;
                }
            }
            if (!skip_63) {
                R(0) = 255;
                R(4) = 0;
                R(3) = 203;
                gm_set_u8(sp + 8, (uint8_t)R(4));
                gm_set_u8(sp + 9, (uint8_t)R(3));
                gm_set_u8(sp + 10, (uint8_t)R(0));
                gm_set_u8(sp + 11, (uint8_t)R(0));
                skip_63 = 1;
            }
        }
        if (!skip_63) {
            R(0) = 255;
            R(4) = 220;
            R(3) = 0;
            gm_set_u8(sp + 8, (uint8_t)R(4));
            gm_set_u8(sp + 9, (uint8_t)R(3));
            gm_set_u8(sp + 10, (uint8_t)R(0));
            gm_set_u8(sp + 11, (uint8_t)R(0));
        }
    }
    R(12) = gm_u32(R(29) + 1828);
    R(3) = R(29) + 1828;
    R(4) = R(31) + 80;
    R(6) = sp + 48;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80864414u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1828);
    R(3) = R(29) + 1828;
    R(4) = gm_u8(sp + 8);
    R(8) = 3;
    R(12) = gm_u32(R(12) + 88);
    R(5) = gm_u8(sp + 9);
    R(6) = gm_u8(sp + 10);
    R(7) = gm_u8(sp + 11);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086443Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1828);
    R(3) = R(29) + 1828;
    R(12) = gm_u32(R(12) + 148);
    ctx->ctr = R(12);
    { ctx->lr = 0x80864450u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 5332);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_64 = 0;
    int skip_65 = 0;
    int skip_66 = 0;
    int skip_67 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_64 = 1;
        }
        if (!skip_64) {
            if (CMPS(R(0), 2) == 0) {
                skip_65 = 1;
            }
            if (!skip_65) {
                if (CMPS(R(0), 3) == 0) {
                    skip_66 = 1;
                }
                if (!skip_66) {
                    skip_67 = 1;
                }
            }
        }
    }
    if (!skip_67) {
        if (!skip_66) {
            if (!skip_65) {
                if (!skip_64) {
                    NV_R(30, R(31) + 100);
                    skip_67 = 1;
                }
                if (!skip_67) {
                    NV_R(30, R(31) + 120);
                    skip_67 = 1;
                }
            }
            if (!skip_67) {
                NV_R(30, R(31) + 140);
                skip_67 = 1;
            }
        }
        if (!skip_67) {
            NV_R(30, R(31) + 160);
        }
    }
    R(3) = R(30);
    R(5) = sp + 48;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x808644ACu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(29);
    BL(0x808644B4u, hle_Delete__7fBase_cFv);
    R(11) = sp + 96;
    R(3) = 1;
}

/* 0x808644D0: daMiniGameBalloon_c::hitCallback_PenguinSlide (vtable 0x8096F2E8 + 0x124; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_hitCallback_PenguinSlide(GM_CTX) {
    R(3) = 0;
}

/* 0x808644E0: daMiniGameBalloon_c::hitCallback_Screw (vtable 0x8096F2E8 + 0x120; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_hitCallback_Screw(GM_CTX) {
    R(3) = 0;
}

/* 0x808644F0: daMiniGameBalloon_c::hitCallback_YoshiHipAttk (vtable 0x8096F2E8 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_hitCallback_YoshiHipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80864500: daMiniGameBalloon_c::hitCallback_HipAttk (vtable 0x8096F2E8 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80864510: daMiniGameBalloon_c::hitCallback_WireNet (vtable 0x8096F2E8 + 0x114; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_hitCallback_WireNet(GM_CTX) {
    R(3) = 0;
}

/* 0x80864520: daMiniGameBalloon_c::hitCallback_Rolling (vtable 0x8096F2E8 + 0x110; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_hitCallback_Rolling(GM_CTX) {
    R(3) = 0;
}

/* 0x80864530: daMiniGameBalloon_c::hitCallback_Spin (vtable 0x8096F2E8 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x80864540: daMiniGameBalloon_c::hitCallback_Large (vtable 0x8096F2E8 + 0x108; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_hitCallback_Large(GM_CTX) {
    R(3) = 0;
}

/* 0x80864550: daMiniGameBalloon_c::hitCallback_Slip (vtable 0x8096F2E8 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x80864560: daMiniGameBalloon_c::hitCallback_Star (vtable 0x8096F2E8 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgb_hitCallback_Star(GM_CTX) {
    R(3) = 0;
}

/* 0x80864570: daMiniGameBalloon_c::dtor (vtable 0x8096F2E8 + 0x48) */
static void mgb_dtor(GM_CTX) {
    I2_FN(0x80864570u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x724u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808645ACu, hle___dt__Q23EGG6EffectFv);
    }
    { uint32_t a_ = R(28); R(31) = a_ + 0x5F8u; ctx->xer_ca = R(31) < a_; }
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
                            BL(0x808645DCu, hle___dt__15dStateMgrBase_cFv);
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
                            BL(0x808645F8u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(31);
        R(4) = D_8076F3D0;
        R(5) = 8;
        R(6) = 7;
        BL(0x80864610u, __destroy_arr_802DCA98);
    }
    { uint32_t a_ = R(28); R(3) = a_ + 0x5C0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80864620u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(28) + 1408;
    R(4) = -1;
    BL(0x8086462Cu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1376;
    R(4) = -1;
    BL(0x80864638u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28) + 1328;
    R(4) = -1;
    BL(0x80864644u, hle___dt__Q23m3d11anmTexPat_cFv);
    R(3) = R(28);
    R(4) = 0;
    BL(0x80864650u, hle___dt__5dEn_cFv);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x80864660u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80864690: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mgb_sinit(GM_CTX) {
    I2_FN(0x80864690u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, MGB_PROFILE);
    R(3) = R(29) + 848;
    NV_R(27, gm_u32(R(29) + 848));
    R(6) = R(29) + 860;
    R(5) = R(29) + 872;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MGB_BSS_CA08);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 956;
    R(10) = gm_u32(R(29) + 860);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 872);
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
    BL(0x80864714u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, MGB_DATA_F668);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80860000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 18704;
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
    BL(0x8086477Cu, __register_global_object_8076D820);
    R(3) = R(29) + 884;
    R(6) = R(29) + 896;
    R(5) = R(29) + 908;
    NV_R(27, gm_u32(R(29) + 884));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1000;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 896);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 908);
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
    BL(0x808647DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 18704;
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
    BL(0x80864838u, __register_global_object_8076D820);
    R(3) = R(29) + 920;
    R(6) = R(29) + 932;
    R(5) = R(29) + 944;
    NV_R(27, gm_u32(R(29) + 920));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1036;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 932);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 944);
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
    BL(0x80864898u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 18704;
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
    BL(0x808648F4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80864A90: the profile's build (MINI_GAME_BALLOON_STICK): new daMiniGameBalloonStick_c, its constructor inlined (the vtable 0x8096F730) */
static void mgbs_build(GM_CTX) {
    I2_FN(0x80864A90u);
    R(3) = 1816;
    BL(0x80864AA4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80864AB0u, hle_fn_2_F7310);
    }
}

/* 0x80864AC0: daMiniGameBalloonStick_c::daMiniGameBalloonStick_c (by use: the build's constructor, the vtable 0x8096F730) */
static void mgbs_ctor(GM_CTX) {
    I2_FN(0x80864AC0u);
    NV_R(30, R(3));
    BL(0x80864ADCu, hle___ct__5dEn_cFv);
    R(3) = MGBS_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(4) = MGBS_MEMBER_VT_F9B0;
    gm_set_u32(R(30) + 1316, R(4));
    R(3) = R(30) + 1424;
    gm_set_u32(R(30) + 1320, R(30));
    BL(0x80864B00u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(30) + 1452, R(0));
    R(3) = R(30) + 1456;
    BL(0x80864B10u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, R(30) + 1520);
    R(3) = R(31);
    BL(0x80864B1Cu, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(30) + 1576;
    R(4) = MGBS_DATA_1528;
    gm_set_u32(R(31) + 0, R(4));
    BL(0x80864B30u, fn_800C0D70);
    R(3) = R(30);
}

/* 0x80864B50: a member (vtable 0x8096F9B0)'s destructor (this, flags; vtable 0x8096F9B0) (by use) */
static void mgbs_mvtF9B0_dtor(GM_CTX) {
    I2_FN(0x80864B50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80864B78u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80864B90: daMiniGameBalloonStick_c::create (vtable 0x8096F730 + 0x8) */
static void mgbs_create(GM_CTX) {
    I2_FN(0x80864B90u);
    gptr sp = gm_frame_sp;
    NV_R(31, MGBS_RO_9920);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 28) & 0x1u;
    gm_set_u32(R(3) + 1396, R(0));
    BL(0x80864BC0u, hle_fn_2_F7570);
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(30) + FB_PARAM);
    LFS(2, F_80);
    R(3) = 0x80430000u;
    LFS(3, F_256);
    R(4) = rotl32(R(0), 20) & 0x3u;
    R(3) = rotl32(R(0), 24) & 0x3u;
    LFS(0, R(31) + 88);
    LFS(4, R(31) + 84);
    R(5) = 0;
    FS(1, F(0) + F(2));
    LFS(5, R(31) + 80);
    LFS(0, R(31) + 92);
    R(0) = gm_u32(R(30) + 1396);
    STFS(R(30) + AC_SCALE_X, 5);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(30) + AC_SCALE_Y, 5);
    STFS(R(30) + AC_SCALE_Z, 5);
    STFS(R(30) + 1404, 5);
    STFS(R(30) + 208, 4);
    STFS(R(30) + 212, 4);
    STFS(R(30) + 216, 4);
    STFS(sp + 8, 3);
    STFS(sp + 12, 3);
    STFS(sp + 16, 1);
    STFS(sp + 20, 1);
    STFS(R(30) + 824, 3);
    STFS(R(30) + 828, 3);
    STFS(R(30) + 832, 1);
    STFS(R(30) + 836, 1);
    st16(base, (R(30) + AC_ANGLE_X), R(5));
    st16(base, (R(30) + AC_ANGLE_Y), R(5));
    st16(base, (R(30) + AC_ANGLE_Z), R(5));
    STFS(R(30) + AC_SPEED_X, 4);
    STFS(R(30) + AC_SPEED_Y, 4);
    STFS(R(30) + AC_SPEED_Z, 4);
    STFS(R(30) + 800, 4);
    STFS(R(30) + 804, 4);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    STFS(R(30) + 808, 2);
    STFS(R(30) + 812, 3);
    gm_set_u32(R(30) + 1392, R(4));
    gm_set_u32(R(30) + 1388, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 0) != 0) {
            gm_set_u32(R(30) + 1388, R(5));
        }
    }
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = rotl32(R(0), 16) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + AC_POS_X);
        LFS(0, R(31) + 96);
        FS(0, F(1) + F(0));
        STFS(R(30) + AC_POS_X, 0);
    } else {
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(31) + 96);
        FS(0, F(1) - F(0));
        STFS(R(30) + AC_POS_Y, 0);
    }
    R(3) = R(30);
    BL(0x80864CB8u, hle_fn_2_F7920);
    R(3) = R(30);
    BL(0x80864CC0u, hle_fn_2_F7710);
    R(3) = R(30);
    BL(0x80864CC8u, hle_fn_2_F7FB0);
    R(3) = R(30);
    BL(0x80864CD0u, hle_fn_2_F7F30);
    gm_set_u32(R(30) + 1384, R(3));
    R(3) = R(30);
    BL(0x80864CDCu, hle_fn_2_F8040);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = MGBS_SID_SHOWRULEWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80864CF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1424;
    BL(0x80864D00u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80864D20: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 ..; fields + 1396 (by use) */
static void mgbs_createModel_4d20(GM_CTX) {
    I2_FN(0x80864D20u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, MGBS_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1424;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80864D5Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x80864D74u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1396);
    R(4) = R(31) + 72;
    gm_set_u32(R(30) + 1452, R(3));
    R(3) = R(30) + 1452;
    if (CMPS(R(0), 0) != 0) {
        R(4) = R(31) + 48;
    }
    BL(0x80864D94u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1456;
    R(4) = sp + 8;
    R(5) = R(30) + 1424;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80864DB4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1456;
    BL(0x80864DBCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1456;
    R(4) = R(30) + 1316;
    BL(0x80864DC8u, hle_fn_8016A000);
    R(3) = R(30) + 1424;
    BL(0x80864DD0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80864DF0: daMiniGameBalloonStick_c::execute (vtable 0x8096F730 + 0x20) */
static void mgbs_execute(GM_CTX) {
    I2_FN(0x80864DF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80864E18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1388);
        R(3) = MGBS_RO_9960;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(3) + R(0));
        FU(0) = FU(0) ^ 0x8000000000000000ull;
    } else {
        R(0) = gm_u32(R(31) + 1388);
        R(3) = MGBS_RO_9960;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(3) + R(0));
    }
    F(1) = frsp(F(0));
    STFS(R(31) + 1420, 0);
    R(3) = R(31) + 1576;
    BL(0x80864E64u, fn_800C1510);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80864E80: daMiniGameBalloonStick_c::finalUpdate (vtable 0x8096F730 + 0x5C) */
static void mgbs_finalUpdate(GM_CTX) {
    I2_FN(0x80864E80u);
    NV_R(31, R(3));
    BL(0x80864E98u, hle_fn_2_F7710);
    R(3) = R(31);
    BL(0x80864EA0u, hle_fn_2_F7FB0);
    R(3) = R(31);
    BL(0x80864EA8u, hle_fn_2_F8040);
}

/* 0x80864EC0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void mgbs_calcModel_4ec0(GM_CTX) {
    I2_FN(0x80864EC0u);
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
    BL(0x80864F14u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80864F28u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80864F3Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80864F50u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80864F64u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1456;
    R(4) = R(31) + 124;
    BL(0x80864F70u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1456;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80864F7Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1456;
    R(4) = 0;
    BL(0x80864F88u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80864FA0: daMiniGameBalloonStick_c::draw (vtable 0x8096F730 + 0x2C) */
static void mgbs_draw(GM_CTX) {
    I2_FN(0x80864FA0u);
    { uint32_t ea_ = R(3) + 1456; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80864FBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80864FD0: daMiniGameBalloonStick_c::doDelete (vtable 0x8096F730 + 0x14) */
static void mgbs_doDelete(GM_CTX) {
    I2_FN(0x80864FD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80864FE8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1444);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1520);
        R(3) = R(31) + 1520;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80865008u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1456);
        R(3) = R(31) + 1456;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086501Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80865040: a member's virtual (its vtable 0x8096F9B0 + 0xC) (by use) */
static void mgbs_mvtF9B0_C(GM_CTX) {
    I2_FN(0x80865040u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80865064u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = MGBS_DATA_F6F8;
    BL(0x80865088u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(4) = gm_u32(R(30) + 4);
        R(3) = 0x80940000u;
        LFS(0, F_1_9970);
        R(3) = R(31);
        LFS(1, R(4) + 1404);
        R(4) = sp + 8;
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        BL(0x808650B8u, fn_80241A00);
    }
}

/* 0x808650D0: not read further (by use): calls fn_800C10F0, fn_800C1580; fields + 4, + 172, + 176 */
static void mgbs_650d0(GM_CTX) {
    I2_FN(0x808650D0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(7) = MGBS_RO_9920;
    R(4) = sp + 8;
    R(6) = 1;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 5) & 0x20u;
    R(7) = R(7) + R(0);
    LFS(1, R(7) + 4);
    STFS(R(3) + 1420, 1);
    R(3) = R(3) + 1576;
    BL(0x80865124u, fn_800C10F0);
    R(3) = R(31) + 1576;
    BL(0x8086512Cu, fn_800C1580);
}

/* 0x80865140: not read further (by use): calls fn_800C1230, fn_800C12B0 */
static void mgbs_65140(GM_CTX) {
    I2_FN(0x80865140u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1576;
    BL(0x8086515Cu, fn_800C1230);
    R(3) = sp + 8;
    R(4) = R(31) + 1576;
    BL(0x80865168u, fn_800C12B0);
    LFS(1, sp + 8);
    LFS(0, sp + 12);
    STFS(R(31) + AC_POS_Y, 0);
    STFS(R(31) + AC_POS_X, 1);
    NV_R(31, gm_u32(sp + 28));
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
}

/* 0x808651A0: daMiniGameBalloonStick_c::initializeState_ShowRuleWait (its StateID's, sinit) */
static void mgbs_initializeState_ShowRuleWait(GM_CTX) {
    return;
}

/* 0x808651B0: daMiniGameBalloonStick_c::executeState_ShowRuleWait (its StateID's, sinit) */
static void mgbs_executeState_ShowRuleWait(GM_CTX) {
    R(4) = 0x809A0000u;
    R(4) = gm_u32(R(4) - 13176);
    if (CMPS(R(4), 0) == 0) return;
    R(0) = gm_u8(R(4) + 224);
    if (CMPS(R(0), 0) == 0) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = MGBS_SID_MOVE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808651E4: (empty; no StateID or vtable here refers to it) (by use) */
static void mgbs_noop_651e4(GM_CTX) {
    return;
}

/* 0x808651F0: daMiniGameBalloonStick_c::finalizeState_ShowRuleWait (its StateID's, sinit) */
static void mgbs_finalizeState_ShowRuleWait(GM_CTX) {
    return;
}

/* 0x80865200: daMiniGameBalloonStick_c::initializeState_Move (its StateID's, sinit) */
static void mgbs_initializeState_Move(GM_CTX) {
    R(4) = 1;
    R(5) = MGBS_RO_9920;
    R(0) = 0;
    LFS(2, R(5) + 84);
    LFS(1, R(5) + 100);
    LFS(0, R(5) + 104);
    gm_set_u8(R(3) + 1400, (uint8_t)R(4));
    gm_set_u8(R(3) + 1401, (uint8_t)R(4));
    gm_set_u8(R(3) + 1402, (uint8_t)R(0));
    STFS(R(3) + 1408, 2);
    STFS(R(3) + 1412, 1);
    STFS(R(3) + 1416, 0);
}

/* 0x80865240: daMiniGameBalloonStick_c::executeState_Move (its StateID's, sinit) */
static void mgbs_executeState_Move(GM_CTX) {
    I2_FN(0x80865240u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(4) = MGBS_RO_9920;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1388);
    gm_set_u32(sp + 8, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
    gm_set_u32(sp + 16, R(0));
    int skip_68 = 0;
    int skip_71 = 0;
    int skip_72 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 2) == 0) {
            skip_68 = 1;
        }
        if (!skip_68) {
            if (CMPS(R(5), 3) == 0) {
                skip_71 = 1;
            }
            if (!skip_71) {
                skip_72 = 1;
            }
        }
    }
    if (!skip_72) {
        if (!skip_71) {
            if (!skip_68) {
                R(0) = gm_u8(R(3) + 1401);
                if (CMPS(R(0), 0) != 0) {
                    LFS(2, R(3) + 1408);
                    LFS(1, R(4) + 108);
                    LFS(0, R(3) + 1404);
                    FS(1, F(2) + F(1));
                    STFS(R(3) + 1408, 1);
                    FS(0, F(0) + F(1));
                    STFS(R(3) + 1404, 0);
                } else {
                    LFS(1, R(4) + 112);
                    LFS(0, R(3) + 1404);
                    STFS(R(3) + 1408, 1);
                    FS(0, F(0) - F(1));
                    STFS(R(3) + 1404, 0);
                }
                LFS(0, R(3) + 1404);
                LFS(1, R(4) + 116);
                if (wm_fge(GM_PASS, 0, 1)) {
                    R(0) = gm_u8(R(3) + 1401);
                    if (CMPS(R(0), 0) != 0) {
                        LFS(0, R(4) + 84);
                        R(0) = 0;
                        STFS(R(3) + 1404, 1);
                        STFS(R(3) + 1408, 0);
                        gm_set_u8(R(3) + 1401, (uint8_t)R(0));
                        skip_72 = 1;
                    }
                }
                if (!skip_72) {
                    LFS(0, R(3) + 1404);
                    LFS(1, R(4) + 80);
                    if (!wm_fle(GM_PASS, 0, 1)) {
                        skip_72 = 1;
                    }
                    if (!skip_72) {
                        R(0) = gm_u8(R(3) + 1401);
                        if (CMPS(R(0), 0) != 0) {
                            skip_72 = 1;
                        }
                        if (!skip_72) {
                            LFS(0, R(4) + 84);
                            R(0) = 1;
                            STFS(R(3) + 1404, 1);
                            STFS(R(3) + 1408, 0);
                            gm_set_u8(R(3) + 1401, (uint8_t)R(0));
                            skip_72 = 1;
                        }
                    }
                }
            }
            if (!skip_72) {
                R(0) = gm_u8(R(3) + 1400);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                int skip_69 = 0;
                if (CR_BIT(ctx, 2)) {
                    skip_69 = 1;
                }
                int skip_70 = 0;
                if (!skip_69) {
                    R(0) = (int16_t)ld16(base, (R(3) + 260));
                    if (CMPS(R(0), 0) <= 0) {
                        LFS(1, R(3) + 1412);
                        LFS(0, R(4) + 120);
                        FS(0, F(1) * F(0));
                        STFS(R(3) + 1412, 0);
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
                        R(5) = gm_u32(sp + 28);
                        R(0) = R(0) + R(5);
                        st16(base, (R(3) + 260), R(0));
                        skip_70 = 1;
                    }
                    if (!skip_70) {
                        LFS(1, R(3) + 1412);
                        LFS(0, R(4) + 124);
                        FS(0, F(1) * F(0));
                        STFS(R(3) + 1412, 0);
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
                        R(5) = gm_u32(sp + 28);
                        R(0) = R(0) + R(5);
                        st16(base, (R(3) + 260), R(0));
                        skip_70 = 1;
                    }
                }
                if (!skip_70) {
                    R(0) = (int16_t)ld16(base, (R(3) + 260));
                    if (CMPS(R(0), 0) >= 0) {
                        LFS(1, R(3) + 1412);
                        LFS(0, R(4) + 120);
                        FS(0, F(1) * F(0));
                        STFS(R(3) + 1412, 0);
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
                        R(5) = gm_u32(sp + 28);
                        R(0) = R(0) - R(5);
                        st16(base, (R(3) + 260), R(0));
                        skip_70 = 1;
                    }
                    if (!skip_70) {
                        LFS(1, R(3) + 1412);
                        LFS(0, R(4) + 124);
                        FS(0, F(1) * F(0));
                        STFS(R(3) + 1412, 0);
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
                        R(5) = gm_u32(sp + 28);
                        R(0) = R(0) - R(5);
                        st16(base, (R(3) + 260), R(0));
                    }
                }
                R(5) = (int16_t)ld16(base, (R(3) + 260));
                if (CMPS(R(5), 16384) >= 0) {
                    R(0) = gm_u8(R(3) + 1400);
                    if (CMPS(R(0), 0) != 0) {
                        LFS(0, R(4) + 128);
                        R(4) = 16384;
                        R(0) = 0;
                        st16(base, (R(3) + 260), R(4));
                        STFS(R(3) + 1412, 0);
                        gm_set_u8(R(3) + 1400, (uint8_t)R(0));
                        skip_72 = 1;
                    }
                }
                if (!skip_72) {
                    if (CMPS(R(5), -16384) > 0) {
                        skip_72 = 1;
                    }
                    if (!skip_72) {
                        R(0) = gm_u8(R(3) + 1400);
                        if (CMPS(R(0), 0) != 0) {
                            skip_72 = 1;
                        }
                        if (!skip_72) {
                            LFS(0, R(4) + 128);
                            R(4) = -16384;
                            R(0) = 1;
                            st16(base, (R(3) + 260), R(4));
                            STFS(R(3) + 1412, 0);
                            gm_set_u8(R(3) + 1400, (uint8_t)R(0));
                            skip_72 = 1;
                        }
                    }
                }
            }
        }
        if (!skip_72) {
            R(0) = gm_u8(R(3) + 1402);
            if (CMPS(R(0), 0) != 0) {
                LFS(2, R(3) + 1416);
                LFS(1, R(4) + 132);
                LFS(0, R(4) + 104);
                FS(1, F(2) * F(1));
                STFS(R(3) + 1416, 1);
                if (wm_fge(GM_PASS, 1, 0)) {
                    STFS(R(3) + 1416, 0);
                }
                LFS(0, R(3) + 1416);
                R(0) = (int16_t)ld16(base, (R(3) + 260));
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
                R(5) = gm_u32(sp + 28);
                R(0) = R(0) + R(5);
                st16(base, (R(3) + 260), R(0));
            } else {
                LFS(2, R(3) + 1416);
                LFS(0, R(4) + 136);
                { uint32_t ea_ = (R(4) + 152); FU(1) = ld64(base, ea_); }
                FS(0, F(2) * F(0));
                R(0) = (int16_t)ld16(base, (R(3) + 260));
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
                R(5) = gm_u32(sp + 28);
                R(5) = (int16_t)R(5);
                R(5) = R(5) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(5));
                { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                FS(0, F(0) - F(1));
                STFS(R(3) + 1416, 0);
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
                R(5) = gm_u32(sp + 36);
                R(0) = R(0) + R(5);
                st16(base, (R(3) + 260), R(0));
            }
            R(6) = (int16_t)ld16(base, (R(3) + 260));
            R(5) = 0x80430000u;
            { uint32_t ea_ = (R(4) + 152); FU(3) = ld64(base, ea_); }
            R(0) = R(6) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            LFS(2, R(5) - 9000);
            { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
            LFS(0, R(4) + 84);
            FS(1, F(1) - F(3));
            FS(1, F(1) * F(2));
            if (wm_fge(GM_PASS, 1, 0)) {
                gm_set_u32(sp + 12, R(0));
                LFS(0, R(4) + 140);
                { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
                FS(1, F(1) - F(3));
                FS(1, F(1) * F(2));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(0) = gm_u8(R(3) + 1402);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = 0;
                        gm_set_u8(R(3) + 1402, (uint8_t)R(0));
                        skip_72 = 1;
                    }
                }
            }
            if (!skip_72) {
                R(0) = R(6) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                R(5) = 0x80430000u;
                { uint32_t ea_ = (R(4) + 152); FU(3) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                LFS(2, R(5) - 9000);
                FS(1, F(0) - F(3));
                LFS(0, R(4) + 84);
                FS(1, F(1) * F(2));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    gm_set_u32(sp + 12, R(0));
                    LFS(0, R(4) + 144);
                    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
                    FS(1, F(1) - F(3));
                    FS(1, F(1) * F(2));
                    if (wm_fge(GM_PASS, 1, 0)) {
                        R(0) = gm_u8(R(3) + 1402);
                        if (CMPS(R(0), 0) == 0) {
                            LFS(0, R(4) + 148);
                            R(0) = 1;
                            STFS(R(3) + 1416, 0);
                            gm_set_u8(R(3) + 1402, (uint8_t)R(0));
                        }
                    }
                }
            }
        }
    }
    { uint32_t ea_ = R(3) + 1456; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808655D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808655E0u, hle_fn_2_F7990);
    R(3) = 0x809A0000u;
    R(3) = gm_u32(R(3) - 13176);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 224);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MGBS_SID_SHOWRESULTWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80865618u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80865630: daMiniGameBalloonStick_c::finalizeState_Move (its StateID's, sinit) */
static void mgbs_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80865640: daMiniGameBalloonStick_c::initializeState_ShowResultWait (its StateID's, sinit) */
static void mgbs_initializeState_ShowResultWait(GM_CTX) {
    return;
}

/* 0x80865650: daMiniGameBalloonStick_c::executeState_ShowResultWait (its StateID's, sinit) */
static void mgbs_executeState_ShowResultWait(GM_CTX) {
    return;
}

/* 0x80865660: daMiniGameBalloonStick_c::finalizeState_ShowResultWait (its StateID's, sinit) */
static void mgbs_finalizeState_ShowResultWait(GM_CTX) {
    return;
}

/* 0x80865670: a tail call to dieFall_Begin__5dEn_cFv (no StateID or vtable here refers to it) (by use) */
static void mgbs_thunk_65670(GM_CTX) {
    hle_dieFall_Begin__5dEn_cFv(ctx, base); return;
}

/* 0x80865680: not read further (by use): calls dieFall_Execute__5dEn_cFv; fields + 1456 */
static void mgbs_65680(GM_CTX) {
    I2_FN(0x80865680u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1456);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1456;
    { ctx->lr = 0x808656A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808656B0u, dieFall_Execute__5dEn_cFv_800A1830);
}

/* 0x808656D0: a tail call to dieFumi_End__5dEn_cFv (no StateID or vtable here refers to it) (by use) */
static void mgbs_thunk_656d0(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x808656E0: not read further (by use): calls fn_8016F130, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 0, + 4 */
static void mgbs_656e0(GM_CTX) {
    I2_FN(0x808656E0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1336;
    R(4) = R(31) + 1324;
    BL(0x80865700u, hle_fn_8016F130);
    R(4) = gm_u32(R(31) + FB_PARAM);
    R(5) = R(31) + 1324;
    R(3) = 351;
    R(6) = 0;
    R(7) = 0;
    BL(0x80865718u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 1320);
        R(4) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            gm_set_u32(R(3) + 1320, R(4));
        }
        R(3) = gm_u32(R(3) + 0);
    } else {
        R(3) = 0;
    }
}

/* 0x80865760: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 1396 */
static void mgbs_65760(GM_CTX) {
    I2_FN(0x80865760u);
    gptr sp = gm_frame_sp;
    NV_R(31, MGBS_DATA_F720);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1396);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, MGBS_DATA_F708);
    }
    R(3) = R(3) + 1456;
    BL(0x8086579Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x808657ACu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(30) + 1456;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = R(30) + 1336;
    BL(0x808657CCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(30) + 1336;
    R(4) = R(30) + 1324;
    BL(0x808657D8u, hle_fn_8016F130);
}

/* 0x808657F0: not read further (by use): calls search__7fBase_cFUi; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1324, + 1328 */
static void mgbs_657f0(GM_CTX) {
    I2_FN(0x808657F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1384);
    BL(0x8086580Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1396);
        if (CMPS(R(0), 0) != 0) {
            R(5) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
            R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
            R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
            st16(base, (R(3) + 256), R(0));
            st16(base, (R(3) + 258), R(4));
            st16(base, (R(3) + 260), R(5));
            LFS(0, R(31) + AC_POS_X);
            STFS(R(3) + 172, 0);
            LFS(0, R(31) + AC_POS_Y);
            STFS(R(3) + 176, 0);
            LFS(0, R(31) + AC_POS_Z);
            STFS(R(3) + 180, 0);
        } else {
            R(5) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
            R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
            R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
            st16(base, (R(3) + 256), R(0));
            st16(base, (R(3) + 258), R(4));
            st16(base, (R(3) + 260), R(5));
            LFS(3, R(3) + 1812);
            LFS(0, R(3) + 172);
            LFS(4, R(3) + 1816);
            FS(7, F(3) - F(0));
            LFS(1, R(3) + 176);
            LFS(0, R(31) + 1324);
            FS(6, F(4) - F(1));
            LFS(5, R(3) + 1820);
            FS(8, F(0) - F(7));
            LFS(2, R(3) + 180);
            LFS(0, R(31) + 1328);
            LFS(1, R(31) + 1332);
            FS(2, F(5) - F(2));
            STFS(sp + 20, 3);
            FS(3, F(0) - F(6));
            STFS(R(3) + 172, 8);
            FS(0, F(1) - F(2));
            STFS(R(3) + 176, 3);
            STFS(sp + 24, 4);
            STFS(sp + 28, 5);
            STFS(sp + 32, 7);
            STFS(sp + 36, 6);
            STFS(sp + 40, 2);
            STFS(sp + 8, 8);
            STFS(sp + 12, 3);
            STFS(sp + 16, 0);
            STFS(R(3) + 180, 0);
        }
    }
}

/* 0x808658F0: daMiniGameBalloonStick_c::dtor (vtable 0x8096F730 + 0x48) */
static void mgbs_dtor(GM_CTX) {
    I2_FN(0x808658F0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x628u; ctx->xer_ca = R(31) < a_; }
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
                            BL(0x8086594Cu, hle___dt__15dStateMgrBase_cFv);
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
                            BL(0x80865968u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(31);
        R(4) = D_8076F3D0;
        R(5) = 8;
        R(6) = 7;
        BL(0x80865980u, __destroy_arr_802DCA98);
    }
    { uint32_t a_ = R(28); R(3) = a_ + 0x5F0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80865990u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(28) + 1456;
    R(4) = -1;
    BL(0x8086599Cu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1424;
    R(4) = -1;
    BL(0x808659A8u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x808659B4u, hle___dt__5dEn_cFv);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x808659C4u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x808659F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mgbs_sinit(GM_CTX) {
    I2_FN(0x808659F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    NV_R(29, MGBS_PROFILE);
    R(3) = R(29) + 856;
    NV_R(25, gm_u32(R(29) + 856));
    R(6) = R(29) + 868;
    R(5) = R(29) + 880;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MGBS_BSS_CAC8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1000;
    R(10) = gm_u32(R(29) + 868);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 880);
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
    BL(0x80865A74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(25, gm_u32(sp + 140));
    NV_R(30, MGBS_DATA_FB74);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80860000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 23888;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 16, R(30));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80865ADCu, __register_global_object_8076D820);
    R(3) = R(29) + 892;
    R(6) = R(29) + 904;
    R(5) = R(29) + 916;
    NV_R(25, gm_u32(R(29) + 892));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1048;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 904);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 916);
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
    BL(0x80865B3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 23888;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80865B98u, __register_global_object_8076D820);
    R(5) = R(29) + 928;
    R(4) = R(29) + 940;
    R(3) = R(29) + 952;
    R(11) = gm_u32(R(29) + 928);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1088);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 940);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 952);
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
    BL(0x80865BF4u, hle_fn_2_F8660);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80865C04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(26, gm_u32(sp + 68));
    NV_R(27, gm_u32(sp + 72));
    R(12) = gm_u32(sp + 76);
    R(6) = MGBS_DATA_FB40;
    R(11) = gm_u32(sp + 56);
    R(10) = gm_u32(sp + 60);
    R(4) = D_80865DB0;
    R(9) = gm_u32(sp + 64);
    R(5) = R(28) + 128;
    R(8) = gm_u32(sp + 44);
    R(7) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(27));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 140, R(6));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80865C70u, __register_global_object_8076D820);
    R(3) = R(29) + 964;
    R(6) = R(29) + 976;
    R(5) = R(29) + 988;
    NV_R(27, gm_u32(R(29) + 964));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1132;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 976);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 988);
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
    BL(0x80865CD0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 23888;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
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
    BL(0x80865D2Cu, __register_global_object_8076D820);
    R(11) = sp + 192;
}

/* 0x80865E10: not read further (by use): no calls */
static void mgbs_65e10(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x80866100: the profile's build (MINI_GAME_GUN_BATTERY_MGR): new daMiniGameGunBatteryMgr_c, its constructor inlined (the vtable 0x8096FBC0) */
static void mggbm_build(GM_CTX) {
    I2_FN(0x80866100u);
    R(3) = 920;
    BL(0x80866114u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80866120u, hle_fn_2_F89B0);
    }
}

/* 0x80866130: the profile's build (MINI_GAME_GUN_BATTERY_MGR_OBJ): new daMiniGameGunBatteryMgrObj_c, its constructor inlined (the vtable 0x8096FC98) */
static void mggbmo_build(GM_CTX) {
    I2_FN(0x80866130u);
    R(3) = 244;
    BL(0x80866144u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80866150u, hle_fn_2_F8A70);
    }
}

/* 0x80866160: daMiniGameGunBatteryMgr_c::daMiniGameGunBatteryMgr_c (by use: the build's constructor, the vtable 0x8096FBC0) */
static void mggbm_ctor(GM_CTX) {
    I2_FN(0x80866160u);
    NV_R(31, R(3));
    BL(0x80866178u, hle___ct__13dStageActor_cFv);
    R(4) = R(31);
    R(3) = MGGBM_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(3));
    R(3) = 356;
    R(5) = 0;
    R(6) = 0;
    BL(0x80866198u, hle__Z20CreateParentedObjectsPvic);
    R(4) = 0x809A0000u;
    gm_set_u32(MGGBMO_BSS_CC88, R(3));
    R(3) = R(31);
}

/* 0x808661C0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8096FBC0) (by use) */
static void mggbmo_stateIfFBC0_dtor(GM_CTX) {
    R(3) = 1;
}

/* 0x808661D0: not read further (by use): calls Delete__7fBase_cFv */
static void mggbmo_661d0(GM_CTX) {
    I2_FN(0x808661D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x809A0000u);
    R(3) = gm_u32(MGGBMO_BSS_CC88);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808661F4u, hle_Delete__7fBase_cFv);
        R(0) = 0;
        gm_set_u32(R(31) - 13176, R(0));
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80866220: daMiniGameGunBatteryMgrObj_c::daMiniGameGunBatteryMgrObj_c (by use: the build's constructor, the vtable 0x8096FC98) */
static void mggbmo_ctor(GM_CTX) {
    I2_FN(0x80866220u);
    NV_R(31, R(3));
    BL(0x80866238u, __ct__7dBase_cFv_8006C420);
    R(7) = R(31) + 124;
    R(3) = R(31) + MGGBMO_STATE;
    R(5) = 0;
    R(6) = MGGBMO_VTABLE;
    R(4) = -1;
    cr_cmp_u(ctx, 0, R(7), R(3));
    gm_set_u32(R(31) + FB_VTABLE, R(6));
    gm_set_u8(R(31) + 112, (uint8_t)R(5));
    gm_set_u32(R(31) + 116, R(5));
    gm_set_u32(R(31) + 120, R(4));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(3) + 11;
        R(0) = 12;
        R(3) = R(3) - R(7);
        R(3) = divwu(R(3), R(0));
        ctx->ctr = R(3);
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                gm_set_u8(R(7) + 0, (uint8_t)R(5));
                gm_set_u32(R(7) + 4, R(5));
                gm_set_u32(R(7) + 8, R(4));
                R(7) = R(7) + 12;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(3) = MGGBMO_DATA_FD18;
    R(9) = STATE_ID_CHK_VT;
    R(8) = MGGBMO_DATA_FD48;
    R(7) = MGGBMO_DATA_FD60;
    R(0) = 0;
    gm_set_u32(R(31) + MGGBMO_STATE, R(3));
    R(5) = R(31) + 168;
    R(4) = R(31) + 164;
    R(3) = R(31) + MGGBMO_STATE_MGR;
    gm_set_u32(R(31) + 164, R(9));
    R(6) = MGGBMO_SID_SHOWRULE;
    gm_set_u32(R(31) + 168, R(8));
    gm_set_u32(R(31) + AC_POS_X, R(7));
    gm_set_u32(R(31) + AC_POS_Y, R(31));
    gm_set_u32(R(31) + AC_POS_Z, R(0));
    BL(0x808662E8u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(31);
    R(4) = MGGBMO_DATA_FCE8;
    gm_set_u32(R(31) + MGGBMO_STATE, R(4));
}

/* 0x80866310: daMiniGameGunBatteryMgrObj_c::GetActorType (vtable 0x8096FC98 + 0x58) */
static void mggbmo_GetActorType(GM_CTX) {
    I2_FN(0x80866310u);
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
            BL(0x80866348u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80866358u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80866380: daMiniGameGunBatteryMgrObj_c::setEatMouth (vtable 0x8096FC98 + 0x88) */
static void mggbmo_setEatMouth(GM_CTX) {
    I2_FN(0x80866380u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808663B4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808663C4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x808663E0: daMiniGameGunBatteryMgrObj_c::funsuiMoveX (vtable 0x8096FC98 + 0xB8) */
static void mggbmo_funsuiMoveX(GM_CTX) {
    I2_FN(0x808663E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80866408u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80866420: daMiniGameGunBatteryMgrObj_c::poisonSplashEffect (vtable 0x8096FC98 + 0xD0) */
static void mggbmo_poisonSplashEffect(GM_CTX) {
    I2_FN(0x80866420u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80866448u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80866460: daMiniGameGunBatteryMgrObj_c::create (vtable 0x8096FC98 + 0x8) */
static void mggbmo_create(GM_CTX) {
    I2_FN(0x80866460u);
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u8(R(3) + AC_SCALE_Y, (uint8_t)R(31));
    gm_set_u32(R(3) + AC_SCALE_Z, R(31));
    BL(0x80866488u, hle_getNumInGame__9daPyMng_cFv);
    gm_set_u32(R(30) + AC_SPEED_X, R(3));
    R(0) = 7;
    R(3) = 1;
    gm_set_u32(R(30) + AC_SPEED_Y, R(31));
    gm_set_u32(R(30) + AC_SPEED_Z, R(31));
    gm_set_u32(R(30) + AC_SCALE_X, R(0));
}

/* 0x808664C0: daMiniGameGunBatteryMgrObj_c::preExecute (vtable 0x8096FC98 + 0x24) */
static void mggbmo_preExecute(GM_CTX) {
    I2_FN(0x808664C0u);
    BL(0x808664D0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x808664E4u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80866500: daMiniGameGunBatteryMgrObj_c::execute (vtable 0x8096FC98 + 0x20) */
static void mggbmo_execute(GM_CTX) {
    I2_FN(0x80866500u);
    { uint32_t ea_ = R(3) + MGGBMO_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086651Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80866530: daMiniGameGunBatteryMgrObj_c::setEatGlupDown (vtable 0x8096FC98 + 0x90) */
static void mggbmo_setEatGlupDown(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80866540: not read further (by use): no calls */
static void mggbmo_66540(GM_CTX) {
    R(0) = ((int32_t)R(4) * 12);
    R(4) = R(3) + R(0);
    R(0) = gm_u32(R(4) + 116);
    R(0) = R(0) + R(5);
    gm_set_u32(R(4) + 116, R(0));
    R(3) = gm_u32(R(4) + 120);
    R(0) = R(3) + 1;
    gm_set_u32(R(4) + 120, R(0));
}

/* 0x80866570: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_80060460; fields + 116 */
static void mggbmo_66570(GM_CTX) {
    I2_FN(0x80866570u);
    NV_R(31, R(3));
    NV_R(29, 0);
    for (;;) {
        R(3) = R(29);
        BL(0x80866598u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, gm_u32(R(31) + 116));
            if (CMPS(R(30), 0) > 0) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x808665BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(4) = R(30);
                R(5) = 0;
                R(3) = (int8_t)R(0);
                BL(0x808665D0u, hle_fn_80060460);
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 12);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80866600: not read further (by use): no calls; fields + 240 */
static void mggbmo_66600(GM_CTX) {
    R(5) = gm_u32(R(3) + AC_SPEED_Z);
    R(4) = 0x80430000u;
    R(6) = 0;
    R(5) = R(5) - 1;
    gm_set_u32(R(3) + AC_SPEED_Z, R(5));
    R(4) = gm_u32(R(4) - 24752);
    R(4) = gm_u32(R(4) + 4);
    R(4) = gm_u32(R(4) + 28);
    R(0) = R(4) & 0x800u;
    R(0) = (rotl32(R(4), 0) & 0x100u) | (R(0) & ~0x100u);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 0) <= 0) {
            R(0) = 0;
            gm_set_u32(R(3) + 240, R(0));
            R(6) = 1;
        }
    }
    R(3) = R(6);
}

/* 0x80866650: not read further (by use): no calls */
static void mggbmo_66650(GM_CTX) {
    gm_set_u32(R(3) + AC_SPEED_Z, R(4));
}

/* 0x80866660: not read further (by use): no calls; fields + 228 */
static void mggbmo_66660(GM_CTX) {
    if (CMPS(R(4), -1) == 0) return;
    R(0) = ((int32_t)R(4) * 12);
    R(4) = R(3) + R(0);
    R(0) = gm_u8(R(4) + 112);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 1;
    gm_set_u8(R(4) + 112, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + AC_SCALE_Z);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + AC_SCALE_Z, R(0));
}

/* 0x808666A0: daMiniGameGunBatteryMgrObj_c::initializeState_ShowRule (its StateID's, sinit) */
static void mggbmo_initializeState_ShowRule(GM_CTX) {
    I2_FN(0x808666A0u);
    R(4) = 0x80430000u;
    R(0) = 0;
    gm_set_u32(R(3) + AC_SPEED_Y, R(0));
    gm_set_u32(R(3) + AC_SCALE_X, R(0));
    gm_set_u8(R(3) + AC_SCALE_Y, (uint8_t)R(0));
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    BL(0x808666C8u, hle_demoControlAllPlayers__7WLClassFv);
    R(3) = 0x80430000u;
    R(0) = 1;
    R(3) = gm_u32(R(3) - 24616);
    gm_set_u8(R(3) + 29, (uint8_t)R(0));
}

/* 0x808666F0: daMiniGameGunBatteryMgrObj_c::executeState_ShowRule (its StateID's, sinit) */
static void mggbmo_executeState_ShowRule(GM_CTX) {
    I2_FN(0x808666F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + AC_SCALE_X);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = gm_u32(R(3) + 236);
            { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 236, R(0));
            if (CR_BIT(ctx, 1)) {
                return;
            }
            BL(0x80866798u, hle_fn_800B49B0);
            R(3) = 0;
            R(0) = 2;
            gm_set_u32(R(31) + AC_SPEED_Y, R(3));
            gm_set_u32(R(31) + AC_SCALE_X, R(0));
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            BL(0x808667B0u, hle_fn_800B4980);
            if (CMPS(R(3), 0) != 0) {
                return;
            }
            BL(0x808667BCu, hle_fn_800B4920);
            R(3) = 0x80430000u;
            R(4) = 2;
            R(3) = gm_u32(R(3) - 23384);
            BL(0x808667CCu, fn_8019BED0);
            R(3) = 0x80430000u;
            R(4) = 1500;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x808667E0u, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(3) = R(31);
            R(4) = 45;
            BL(0x808667ECu, hle_fn_2_F8EA0);
            R(3) = 480;
            R(0) = 3;
            gm_set_u32(R(31) + AC_SPEED_Y, R(3));
            gm_set_u32(R(31) + AC_SCALE_X, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(4) = gm_u32(R(3) + 236);
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 236, R(0));
            BL(0x80866810u, hle_fn_2_F8E50);
            R(0) = gm_u32(R(31) + AC_SPEED_Y);
            R(4) = (uint32_t)-(int32_t)R(3);
            R(3) = R(4) | R(3);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(0) = rotl32(R(3), 1) & 0x1u;
            if (CR_BIT(ctx, 1)) {
                if (CMPS(R(0), 0) == 0) {
                    return;
                }
            }
            if (CMPS(R(0), 0) != 0) {
                R(3) = 0x80430000u;
                R(4) = 1498;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x8086684Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
            } else {
                R(3) = 0x80430000u;
                R(4) = 1499;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x80866864u, hle_startSystemSe__11SndAudioMgrFUiUl);
            }
            BL(0x80866868u, hle_fn_800B49E0);
            R(3) = 0;
            R(0) = 4;
            gm_set_u32(R(31) + AC_SPEED_Y, R(3));
            gm_set_u32(R(31) + AC_SCALE_X, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            BL(0x80866880u, hle_fn_800B4980);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(31) + MGGBMO_STATE);
                R(3) = R(31) + MGGBMO_STATE;
                R(12) = gm_u32(R(12) + 24);
                R(4) = MGGBMO_SID_PLAY;
                ctx->ctr = R(12);
                { ctx->lr = 0x808668A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 5;
                gm_set_u32(R(31) + AC_SCALE_X, R(0));
            }
            return;
        }
        return;
    }
    R(4) = gm_u32(R(3) + 236);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 236, R(0));
    if (CR_BIT(ctx, 1)) {
        return;
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23488);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086675Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    BL(0x80866770u, hle_fn_800B48F0);
    R(3) = 150;
    R(0) = 1;
    gm_set_u32(R(31) + AC_SPEED_Y, R(3));
    gm_set_u32(R(31) + AC_SCALE_X, R(0));
}

/* 0x808668C0: daMiniGameGunBatteryMgrObj_c::removeCc (vtable 0x8096FC98 + 0x98) */
static void mggbmo_removeCc(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808668D0: daMiniGameGunBatteryMgrObj_c::finalizeState_ShowRule (its StateID's, sinit) */
static void mggbmo_finalizeState_ShowRule(GM_CTX) {
    return;
}

/* 0x808668E0: daMiniGameGunBatteryMgrObj_c::initializeState_Play (its StateID's, sinit) */
static void mggbmo_initializeState_Play(GM_CTX) {
    I2_FN(0x808668E0u);
    R(4) = 0x80940000u;
    R(7) = 0x80430000u;
    R(0) = 15;
    LFS(0, F_0_99C0);
    R(6) = 0x80430000u;
    NV_R(31, R(3));
    R(5) = gm_u32(DBG_C_M_BG_P);
    R(4) = R(5) + 0x90000u;
    R(5) = 1;
    gm_set_u8(R(4) + 276, (uint8_t)R(0));
    R(4) = 1501;
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    STFS(R(3) + 272, 0);
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    BL(0x80866930u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(0) = 1;
    gm_set_u8(R(31) + AC_SCALE_Y, (uint8_t)R(0));
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 25452);
    BL(0x80866948u, hle_disableDemoControl__7WLClassFb);
    R(3) = 0x80430000u;
    R(4) = 3;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x80866958u, fn_8019BED0);
    R(0) = 0;
    gm_set_u32(R(31) + AC_SCALE_X, R(0));
}

/* 0x80866980: daMiniGameGunBatteryMgrObj_c::executeState_Play (its StateID's, sinit) */
static void mggbmo_executeState_Play(GM_CTX) {
    I2_FN(0x80866980u);
    gptr sp = gm_frame_sp;
    R(5) = MGGBMO_RO_99C0;
    LFS(3, R(5) + 12);
    NV_R(31, 0x80430000u);
    FU(4) = FU(3);
    LFS(1, R(5) + 4);
    NV_R(30, R(3));
    LFS(2, R(5) + 8);
    R(4) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(4) + 0x90000u;
    LFS(0, R(3) + 272);
    R(3) = sp + 8;
    STFS(sp + 8, 0);
    BL(0x808669CCu, hle_fn_8015F140);
    R(3) = gm_u32(R(31) - 25136);
    LFS(0, sp + 8);
    R(3) = R(3) + 0x90000u;
    STFS(R(3) + 272, 0);
    R(3) = gm_u32(R(30) + AC_SPEED_X);
    R(0) = gm_u32(R(30) + AC_SCALE_Z);
    if (CMPS(R(0), R(3)) == 0) {
        if (CMPS(R(0), 0) > 0) {
            if (CMPS(R(3), 0) > 0) {
                R(12) = gm_u32(R(30) + MGGBMO_STATE);
                R(3) = R(30) + MGGBMO_STATE;
                R(12) = gm_u32(R(12) + 24);
                R(4) = MGGBMO_SID_SHOWRESULT;
                ctx->ctr = R(12);
                { ctx->lr = 0x80866A18u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80866A30: daMiniGameGunBatteryMgrObj_c::finalizeState_Play (its StateID's, sinit) */
static void mggbmo_finalizeState_Play(GM_CTX) {
    return;
}

/* 0x80866A40: daMiniGameGunBatteryMgrObj_c::initializeState_ShowResult (its StateID's, sinit) */
static void mggbmo_initializeState_ShowResult(GM_CTX) {
    I2_FN(0x80866A40u);
    R(4) = 0x80430000u;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + AC_SCALE_X, R(0));
    gm_set_u32(R(3) + AC_SPEED_Y, R(0));
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    BL(0x80866A6Cu, hle_demoControlAllPlayers__7WLClassFv);
    R(3) = R(31);
    BL(0x80866A74u, hle_fn_2_F8DC0);
    R(3) = R(31);
    R(4) = 45;
    BL(0x80866A80u, hle_fn_2_F8EA0);
}

/* 0x80866AA0: daMiniGameGunBatteryMgrObj_c::executeState_ShowResult (its StateID's, sinit) */
static void mggbmo_executeState_ShowResult(GM_CTX) {
    I2_FN(0x80866AA0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + AC_SCALE_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_73 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_73 = 1;
        }
        if (!skip_73) {
            if (CMPS(R(0), 2) == 0) {
                R(4) = gm_u32(R(3) + 236);
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 236, R(0));
                BL(0x80866BE8u, hle_fn_2_F8E50);
                R(0) = gm_u32(R(31) + AC_SPEED_Y);
                R(4) = (uint32_t)-(int32_t)R(3);
                R(3) = R(4) | R(3);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                R(0) = rotl32(R(3), 1) & 0x1u;
                if (CR_BIT(ctx, 1)) {
                    if (CMPS(R(0), 0) == 0) {
                        return;
                    }
                }
                if (CMPS(R(0), 0) != 0) {
                    R(3) = 0x80430000u;
                    R(4) = 1498;
                    R(3) = gm_u32(R(3) - 23416);
                    R(5) = 1;
                    BL(0x80866C24u, hle_startSystemSe__11SndAudioMgrFUiUl);
                } else {
                    R(3) = 0x80430000u;
                    R(4) = 1499;
                    R(3) = gm_u32(R(3) - 23416);
                    R(5) = 1;
                    BL(0x80866C3Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
                }
                BL(0x80866C40u, hle_fn_800B4A10);
                R(0) = 3;
                gm_set_u32(R(31) + AC_SCALE_X, R(0));
                return;
            }
            if (CMPS(R(0), 3) == 0) {
                BL(0x80866C50u, hle_fn_800B4980);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 3;
                    R(4) = 0;
                    R(5) = 0;
                    R(6) = 4;
                    BL(0x80866C6Cu, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
                    R(0) = 4;
                    gm_set_u32(R(31) + AC_SCALE_X, R(0));
                }
                return;
            }
            return;
        }
    }
    if (!skip_73) {
        R(4) = gm_u32(R(3) + 236);
        { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(3) + 236, R(0));
        if (CR_BIT(ctx, 1)) {
            return;
        }
        R(4) = 1;
        R(0) = 80;
        gm_set_u32(R(3) + 220, R(4));
        gm_set_u32(R(3) + 236, R(0));
        return;
    }
    R(4) = gm_u32(R(3) + 236);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 236, R(0));
    if (CR_BIT(ctx, 1)) {
        return;
    }
    R(0) = 0;
    gm_set_u8(R(3) + 224, (uint8_t)R(0));
    BL(0x80866B1Cu, hle_fn_800B4950);
    R(0) = gm_u32(R(31) + 116);
    R(4) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_74 = 0;
    if (CR_BIT(ctx, 1)) {
        R(4) = 1;
        skip_74 = 1;
    }
    if (!skip_74) {
        R(0) = gm_u32(R(31) + 128);
        if (CMPS(R(0), 0) > 0) {
            R(4) = 1;
            skip_74 = 1;
        }
        if (!skip_74) {
            R(0) = gm_u32(R(31) + 140);
            R(3) = R(31) + 24;
            if (CMPS(R(0), 0) > 0) {
                R(4) = 1;
                skip_74 = 1;
            }
            if (!skip_74) {
                R(0) = gm_u32(R(3) + 128);
                if (CMPS(R(0), 0) > 0) {
                    R(4) = 1;
                }
            }
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 1535;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80866B8Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(3) = 0x80430000u;
        R(4) = 10;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x80866B9Cu, fn_8019BED0);
    } else {
        R(3) = 0x80430000u;
        R(4) = 1533;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80866BB4u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(3) = 0x80430000u;
        R(4) = 9;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x80866BC4u, fn_8019BED0);
    }
    R(3) = 2;
    R(0) = 300;
    gm_set_u32(R(31) + AC_SCALE_X, R(3));
    gm_set_u32(R(31) + AC_SPEED_Y, R(0));
}

/* 0x80866C90: daMiniGameGunBatteryMgrObj_c::finalizeState_ShowResult (its StateID's, sinit) */
static void mggbmo_finalizeState_ShowResult(GM_CTX) {
    return;
}

/* 0x80866CA0: not read further (by use): calls __dt__13dStageActor_cFv, _Z17FreeFromGameHeap1Pv */
static void mggbmo_66ca0(GM_CTX) {
    I2_FN(0x80866CA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80866CCCu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80866CDCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80866D00: daMiniGameGunBatteryMgrObj_c::dtor (vtable 0x8096FC98 + 0x48) */
static void mggbmo_dtor(GM_CTX) {
    I2_FN(0x80866D00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0xA0u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80866D40u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80866D4Cu, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80866D5Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80866D80: daMiniGameGunBatteryMgrObj_c::cancelFunsuiActUpper (vtable 0x8096FC98 + 0xBC) */
static void mggbmo_cancelFunsuiActUpper(GM_CTX) {
    I2_FN(0x80866D80u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80866DB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + FB_PARAM;
    } else {
        R(3) = 0;
    }
}

/* 0x80866DE0: daMiniGameGunBatteryMgrObj_c::cancelFunsuiActSide (vtable 0x8096FC98 + 0xC0) */
static void mggbmo_cancelFunsuiActSide(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80866DF0: not read further (by use): no calls; fields + 4, + 8 */
static void mggbmo_66df0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + FB_PROF_NAME);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80866E10: not read further (by use): no calls; fields + 4, + 8 */
static void mggbmo_66e10(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + FB_PROF_NAME);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80866E30: not read further (by use): no calls; fields + 4, + 8 */
static void mggbmo_66e30(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + FB_PROF_NAME);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80866E50: daMiniGameGunBatteryMgrObj_c::setEatSpitOut (vtable 0x8096FC98 + 0x8C) */
static void mggbmo_setEatSpitOut(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80866E60: daMiniGameGunBatteryMgrObj_c::eatMove (vtable 0x8096FC98 + 0x94) */
static void mggbmo_eatMove(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80866E70: daMiniGameGunBatteryMgrObj_c::reviveCc (vtable 0x8096FC98 + 0x9C) */
static void mggbmo_reviveCc(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80866E80: daMiniGameGunBatteryMgrObj_c::setAfterEatScale (vtable 0x8096FC98 + 0xA0) */
static void mggbmo_setAfterEatScale(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80866E90: daMiniGameGunBatteryMgrObj_c::calcSpitOutPos (vtable 0x8096FC98 + 0xA4) */
static void mggbmo_calcSpitOutPos(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80866EA0: daMiniGameGunBatteryMgrObj_c::calcEatScaleRate (vtable 0x8096FC98 + 0xA8) */
static void mggbmo_calcEatScaleRate(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80866EB0: daMiniGameGunBatteryMgrObj_c::calcEatInScale (vtable 0x8096FC98 + 0xAC) */
static void mggbmo_calcEatInScale(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80866F50: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mggbmo_sinit(GM_CTX) {
    I2_FN(0x80866F50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, MGGBM_PROFILE);
    R(3) = R(29) + 592;
    NV_R(27, gm_u32(R(29) + 592));
    R(6) = R(29) + 604;
    R(5) = R(29) + 616;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MGGBMO_BSS_CBC8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 700;
    R(10) = gm_u32(R(29) + 604);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 616);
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
    BL(0x80866FD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, MGGBMO_DATA_FEF4);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80860000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 29136;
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
    BL(0x8086703Cu, __register_global_object_8076D820);
    R(3) = R(29) + 628;
    R(6) = R(29) + 640;
    R(5) = R(29) + 652;
    NV_R(27, gm_u32(R(29) + 628));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 748;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 640);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 652);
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
    BL(0x8086709Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 29136;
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
    BL(0x808670F8u, __register_global_object_8076D820);
    R(3) = R(29) + 664;
    R(6) = R(29) + 676;
    R(5) = R(29) + 688;
    NV_R(27, gm_u32(R(29) + 664));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 792;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 676);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 688);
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
    BL(0x80867158u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 29136;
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
    BL(0x808671B4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x808672C0: the profile's build (MINI_GAME_KINOPIO): new daMiniGameKinopio_c, its constructor inlined (the vtable 0x8096FFE8) */
static void mgk_build(GM_CTX) {
    I2_FN(0x808672C0u);
    R(3) = 1608;
    BL(0x808672E0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808672F0u, hle___ct__5dEn_cFv);
        R(3) = MGK_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(4) = MGK_MEMBER_VT_0268;
        gm_set_u32(R(30) + 1316, R(4));
        R(3) = R(30) + 1324;
        gm_set_u32(R(30) + 1320, R(30));
        BL(0x80867314u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1352, R(31));
        R(3) = R(30) + 1360;
        gm_set_u32(R(30) + 1356, R(31));
        BL(0x80867328u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1424;
        BL(0x80867330u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1488);
        R(3) = R(29);
        BL(0x8086733Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = MGK_DATA_1528;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1544, R(31));
        R(3) = R(30) + 1560;
        gm_set_u32(R(30) + 1548, R(4));
        gm_set_u32(R(30) + 1552, R(31));
        gm_set_u32(R(30) + 1556, R(31));
        BL(0x80867368u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1548, R(3));
        gm_set_u32(R(30) + 1588, R(31));
    }
    R(3) = R(30);
}

/* 0x808673A0: a member (vtable 0x80970268)'s destructor (this, flags; vtable 0x80970268) (by use) */
static void mgk_mvt0268_dtor(GM_CTX) {
    I2_FN(0x808673A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808673C8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808673E0: daMiniGameKinopio_c::create (vtable 0x8096FFE8 + 0x8) */
static void mgk_create(GM_CTX) {
    I2_FN(0x808673E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, MGK_RO_99E8);
    NV_R(30, R(3));
    BL(0x80867404u, hle_fn_2_F9D00);
    LFS(0, R(31) + 0);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80867420u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(4, R(31) + 4);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    LFS(3, R(31) + 8);
    R(4) = D_8042C1A4;
    LFS(2, R(31) + 12);
    R(5) = (int16_t)ld16(base, (R(4) + R(0)));
    R(0) = 2;
    LFS(1, R(30) + AC_POS_X);
    LFS(0, R(30) + AC_POS_Y);
    R(4) = MGK_SID_READY;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    STFS(R(30) + AC_POS_Z, 4);
    st16(base, (R(30) + AC_ANGLE_Y), R(5));
    STFS(R(30) + 208, 3);
    STFS(R(30) + 212, 2);
    STFS(R(30) + 216, 3);
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    STFS(R(30) + 1596, 1);
    STFS(R(30) + 1600, 0);
    STFS(R(30) + 1604, 4);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086748Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808674B0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064BC0, fn_8016A000 .. (by use) */
static void mgk_createModel_74b0(GM_CTX) {
    I2_FN(0x808674B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(27, R(3));
    NV_R(28, MGK_DATA_FF28);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1324;
    BL(0x808674ECu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    NV_R(31, 0x80430000u);
    R(5) = R(28) + 64;
    R(3) = gm_u32(D_8042A038);
    R(4) = R(28) + 88;
    R(3) = R(3) + 4;
    BL(0x80867504u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1352, R(3));
    R(3) = R(27) + 1352;
    R(4) = R(28) + 100;
    BL(0x80867514u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(29, R(3));
    R(3) = R(27) + 1360;
    R(4) = sp + 32;
    R(5) = R(27) + 1324;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80867538u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1360;
    BL(0x80867540u, fn_80064BC0);
    R(3) = R(27) + 1360;
    R(4) = R(27) + 1316;
    BL(0x8086754Cu, hle_fn_8016A000);
    R(3) = R(27) + 1352;
    R(4) = R(28) + 112;
    BL(0x80867558u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1424;
    R(4) = sp + 28;
    R(5) = R(27) + 1324;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x8086757Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1424;
    BL(0x80867584u, fn_80064BC0);
    R(3) = gm_u32(R(31) - 24520);
    R(5) = R(28) + 128;
    R(4) = R(28) + 144;
    R(3) = R(3) + 4;
    BL(0x80867598u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1356, R(3));
    R(3) = R(27) + 1356;
    R(4) = R(28) + 152;
    BL(0x808675A8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1488;
    R(4) = sp + 24;
    gm_set_u32(sp + 24, R(29));
    R(5) = sp + 20;
    R(6) = R(27) + 1324;
    R(7) = 0;
    BL(0x808675CCu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 16, R(31));
    R(3) = R(27) + 1488;
    R(4) = R(27) + 1360;
    R(5) = sp + 16;
    R(6) = 0;
    BL(0x808675E4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(27) + 1360;
    LFS(1, F_1_99E8);
    R(4) = R(27) + 1488;
    BL(0x808675F8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 26136);
    R(3) = R(27) + 1488;
    BL(0x80867604u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(27) + 1352;
    R(4) = R(28) + 160;
    BL(0x80867610u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(27) + 1544, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(27) + 1324;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1548;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x80867638u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(4) = 0x80940000u;
    R(3) = R(27) + 1324;
    LFS(0, F_0_99F0);
    STFS(R(27) + 1592, 0);
    BL(0x8086764Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x80867670: daMiniGameKinopio_c::execute (vtable 0x8096FFE8 + 0x20) */
static void mgk_execute(GM_CTX) {
    I2_FN(0x80867670u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80867698u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x808676A4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808676C0: not read further (by use): calls fn_80064AF0, fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 */
static void mgk_676c0(GM_CTX) {
    I2_FN(0x808676C0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 24;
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
    BL(0x80867718u, hle_fn_80064AF0);
    R(3) = R(30) + 1360;
    BL(0x80867720u, hle_fn_80168400);
    gm_set_u32(sp + 20, R(3));
    R(3) = sp + 20;
    R(4) = MGK_DATA_FFD0;
    BL(0x80867734u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    LFS(3, sp + 40);
    NV_R(31, R(3));
    LFS(2, sp + 36);
    R(3) = sp + 96;
    LFS(1, sp + 32);
    BL(0x8086774Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 26);
    R(3) = sp + 96;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80867760u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = sp + 96;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80867774u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 28);
    R(3) = sp + 96;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80867788u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1360;
    R(4) = sp + 96;
    BL(0x80867794u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1360;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x808677A0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1360;
    R(4) = 0;
    BL(0x808677ACu, hle_calcWorld__Q23m3d5mdl_cFb);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(3) = R(30) + 1360;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 48;
    BL(0x808677CCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(30) + 1424;
    R(4) = sp + 48;
    BL(0x808677D8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1424;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x808677E4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1424;
    R(4) = 0;
    BL(0x808677F0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80867810: daMiniGameKinopio_c::finalUpdate (vtable 0x8096FFE8 + 0x5C) */
static void mgk_finalUpdate(GM_CTX) {
    hle_fn_2_F9F10(ctx, base); return;
}

/* 0x80867820: daMiniGameKinopio_c::draw (vtable 0x8096FFE8 + 0x2C) */
static void mgk_draw(GM_CTX) {
    I2_FN(0x80867820u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1360);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1360;
    { ctx->lr = 0x80867848u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1424);
    R(3) = R(31) + 1424;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086785Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80867880: daMiniGameKinopio_c::doDelete (vtable 0x8096FFE8 + 0x14) */
static void mgk_doDelete(GM_CTX) {
    I2_FN(0x80867880u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80867898u, hle_fn_800B4DB0);
    BL(0x8086789Cu, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1344);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1488);
        R(3) = R(31) + 1488;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808678BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1360);
        R(3) = R(31) + 1360;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808678D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1424);
        R(3) = R(31) + 1424;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808678E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80867900: daMiniGameKinopio_c::initializeState_Ready (its StateID's, sinit) */
static void mgk_initializeState_Ready(GM_CTX) {
    I2_FN(0x80867900u);
    R(4) = 0;
    NV_R(31, 0x80940000u);
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1596, 1);
    LFS(1, F_0_99F0);
    STFS(R(3) + 1600, 2);
    STFS(R(3) + 1604, 0);
    R(3) = R(3) + 1548;
    BL(0x80867944u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = 0x80940000u;
    R(3) = R(30) + 1548;
    LFS(1, F_1_99E8);
    R(4) = 0;
    BL(0x80867958u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30) + 1548;
    R(4) = 0;
    R(5) = 0;
    BL(0x80867968u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    LFS(1, R(31) - 26128);
    R(3) = R(30) + 1424;
    R(4) = R(30) + 1548;
    BL(0x80867978u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x80867988u, fn_8019BED0);
}

/* 0x808679A0: daMiniGameKinopio_c::executeState_Ready (its StateID's, sinit) */
static void mgk_executeState_Ready(GM_CTX) {
    I2_FN(0x808679A0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808679CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MGK_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808679F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1548);
    R(3) = R(31) + 1548;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80867A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1360);
    R(3) = R(31) + 1360;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80867A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1424);
    R(3) = R(31) + 1424;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80867A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80867A50: daMiniGameKinopio_c::finalizeState_Ready (its StateID's, sinit) */
static void mgk_finalizeState_Ready(GM_CTX) {
    return;
}

/* 0x80867A60: daMiniGameKinopio_c::initializeState_Wait (its StateID's, sinit) */
static void mgk_initializeState_Wait(GM_CTX) {
    I2_FN(0x80867A60u);
    R(4) = 0x80430000u;
    NV_R(31, -1);
    NV_R(30, 0);
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1596, 2);
    STFS(R(3) + 1600, 1);
    STFS(R(3) + 1604, 0);
    R(0) = gm_u32(DSCSTAGE_C_M_MINIGAME);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, 4);
        R(3) = R(31);
        BL(0x80867B64u, hle_fn_800B4D70);
        return;
    }
    BL(0x80867AA8u, hle_getStartPointKinokoHouseKindNum__6dWmLibFv);
    R(0) = R(3) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x4u);
    int skip_75 = 0;
    if (!CR_BIT(ctx, 2)) {
        BL(0x80867AB8u, hle_getStartPointKinokoHouseKindNum__6dWmLibFv);
        R(0) = R(3) & 0xFFu;
        if (CMPU(R(0), 0x5u) != 0) {
            BL(0x80867AC8u, hle_getStartPointKinokoHouseKindNum__6dWmLibFv);
            R(0) = R(3) & 0xFFu;
            if (CMPU(R(0), 0x6u) != 0) skip_75 = 1;
        }
    }
    if (!skip_75) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24120);
        R(0) = gm_u8(R(3) + 4621);
        if (CMPU(R(0), 0x26u) == 0) {
            NV_R(30, 1);
        }
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_MINIGAME);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            if (CMPS(R(30), 0) != 0) {
                NV_R(31, 16);
                R(3) = R(31);
                BL(0x80867B64u, hle_fn_800B4D70);
                return;
            }
            NV_R(31, 2);
            R(3) = R(31);
            BL(0x80867B64u, hle_fn_800B4D70);
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            if (CMPS(R(30), 0) != 0) {
                NV_R(31, 15);
                R(3) = R(31);
                BL(0x80867B64u, hle_fn_800B4D70);
                return;
            }
            NV_R(31, 1);
            R(3) = R(31);
            BL(0x80867B64u, hle_fn_800B4D70);
            return;
        }
        R(3) = R(31);
        BL(0x80867B64u, hle_fn_800B4D70);
        return;
    }
    if (CMPS(R(30), 0) != 0) {
        NV_R(31, 17);
        R(3) = R(31);
        BL(0x80867B64u, hle_fn_800B4D70);
        return;
    }
    NV_R(31, 3);
    R(3) = R(31);
    BL(0x80867B64u, hle_fn_800B4D70);
}

/* 0x80867B80: daMiniGameKinopio_c::finalizeState_Wait (its StateID's, sinit) */
static void mgk_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80867B90: daMiniGameKinopio_c::executeState_Wait (its StateID's, sinit) */
static void mgk_executeState_Wait(GM_CTX) {
    I2_FN(0x80867B90u);
    R(4) = R(3) + AC_POS_X;
    NV_R(31, MGK_RO_99E8);
    NV_R(30, R(3));
    BL(0x80867BB8u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = D_8042C1A4;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    R(3) = R(30) + AC_ANGLE_Y;
    R(5) = 1024;
    BL(0x80867BD8u, hle_SmoothRotation__FPsss);
    LFS(0, R(30) + 1592);
    LFS(1, R(31) + 0);
    if (wm_fge(GM_PASS, 0, 1)) {
        LFS(1, R(31) + 8);
        R(3) = R(30) + 1548;
        R(4) = 0;
        BL(0x80867BFCu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, R(30) + 1592);
        LFS(0, R(31) + 0);
        FS(0, F(1) - F(0));
        STFS(R(30) + 1592, 0);
    } else {
        R(3) = R(30) + 1548;
        R(4) = 0;
        BL(0x80867C1Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, R(31) + 8);
        R(3) = R(30) + 1548;
        R(4) = 0;
        BL(0x80867C2Cu, hle_queryEntrySomething__Q23m3d11anmTexPat_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(31) + 16);
            BL(0x80867C3Cu, hle_fn_800B2F10);
            STFS(R(30) + 1592, 1);
        }
    }
    R(12) = gm_u32(R(30) + 1548);
    R(3) = R(30) + 1548;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80867C54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1360);
    R(3) = R(30) + 1360;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80867C68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1424);
    R(3) = R(30) + 1424;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80867C7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80867CA0: a member's virtual (its vtable 0x80970268 + 0xC) (by use) */
static void mgk_mvt0268_C(GM_CTX) {
    I2_FN(0x80867CA0u);
    gptr sp = gm_frame_sp;
    R(3) = R(6);
    NV_R(30, R(5));
    BL(0x80867CC0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = MGK_DATA_FFD8;
    BL(0x80867CE8u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x80867CFCu, hle_fn_802418B0);
        R(3) = 0x80940000u;
        LFS(2, sp + 8);
        LFS(3, F_0_6_99FC);
        R(3) = R(30);
        LFS(1, sp + 12);
        R(4) = sp + 8;
        LFS(0, sp + 16);
        FS(2, F(2) * F(3));
        FS(1, F(1) * F(3));
        FS(0, F(0) * F(3));
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x80867D34u, hle_fn_80241BE0);
    } else {
        R(3) = R(30);
        R(4) = R(31) + 56;
        BL(0x80867D44u, hle_fn_80241BE0);
    }
}

/* 0x80867D60: daMiniGameKinopio_c::dtor (vtable 0x8096FFE8 + 0x48) */
static void mgk_dtor(GM_CTX) {
    I2_FN(0x80867D60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1548;
        BL(0x80867D90u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x5D0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80867DA0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1424;
        R(4) = -1;
        BL(0x80867DACu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1360;
        R(4) = -1;
        BL(0x80867DB8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1324;
        R(4) = -1;
        BL(0x80867DC4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80867DD0u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80867DE0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80867E00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mgk_sinit(GM_CTX) {
    I2_FN(0x80867E00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(4) = MGK_RO_99E8;
    R(3) = 0x80430000u;
    NV_R(29, MGK_DATA_FF28);
    LFS(2, R(4) + 24);
    R(6) = R(29) + 16;
    LFS(1, R(4) + 28);
    LFS(0, R(4) + 32);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(28, MGK_BSS_CC90);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_MGK_68020;
    R(5) = R(28) + 0;
    STFS(sp + 80, 2);
    R(3) = 0;
    STFS(sp + 84, 1);
    STFS(sp + 88, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80867E74u, __register_global_object_8076D820);
    R(7) = R(29) + 904;
    R(6) = R(29) + 916;
    R(5) = R(29) + 928;
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(OBJ_INIT_G));
    R(4) = R(29) + 976;
    NV_R(27, gm_u32(R(29) + 904));
    R(3) = R(28) + 32;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 916);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 928);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80867EE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 32;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, MGK_DATA_0340);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80870000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 32704;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 16;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 32, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80867F48u, __register_global_object_8076D820);
    R(3) = R(29) + 940;
    R(6) = R(29) + 952;
    R(5) = R(29) + 964;
    NV_R(27, gm_u32(R(29) + 940));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1012;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 96;
    R(10) = gm_u32(R(29) + 952);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 964);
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
    BL(0x80867FA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 96;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 32704;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 80;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 96, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80868004u, __register_global_object_8076D820);
    R(11) = sp + 128;
}

/* 0x80868020: not read further (by use): calls __destroy_arr */
static void mgk_68020(GM_CTX) {
    R(3) = MGK_DATA_FF38;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x808681C0: the profile's build (MINI_GAME_WIRE_MESH): new daMiniGameWireMesh_c, its constructor inlined (the vtable 0x80970508) */
static void mgwm_build(GM_CTX) {
    I2_FN(0x808681C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2312;
    BL(0x808681DCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808681ECu, hle___ct__5dEn_cFv);
        R(3) = R(28) + 1316;
        R(4) = MGWM_VTABLE;
        gm_set_u32(R(28) + 96, R(4));
        BL(0x80868200u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1344, R(29));
        R(3) = R(28) + 1348;
        BL(0x80868210u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(28) + 1412);
        R(3) = D_80315BF8;
        gm_set_u32(R(28) + 1412, R(3));
        R(3) = R(27) + 8;
        gm_set_u32(R(27) + 4, R(27));
        BL(0x8086822Cu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(27) + 36, R(29));
        R(3) = R(27) + 40;
        BL(0x80868238u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, 0x80770000u);
        NV_R(31, 0x80770000u);
        R(3) = R(27) + 116;
        R(6) = 12;
        R(4) = R(30) - 2784;
        R(5) = R(31) - 3184;
        R(7) = 8;
        BL(0x80868258u, __construct_array_802DC9A0);
        R(3) = R(27) + 212;
        R(4) = R(30) - 2784;
        R(5) = R(31) - 3184;
        R(6) = 12;
        R(7) = 6;
        BL(0x80868270u, __construct_array_802DC9A0);
        gm_set_u32(R(28) + 2252, R(29));
        R(3) = D_803295D8;
        gm_set_u32(R(28) + 2256, R(3));
        R(3) = R(28) + 2268;
        gm_set_u32(R(28) + 2260, R(29));
        gm_set_u32(R(28) + 2264, R(29));
        BL(0x80868290u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(28) + 2256, R(3));
        gm_set_u32(R(28) + 2296, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x808682C0: daMiniGameWireMesh_c::create (vtable 0x80970508 + 0x8) */
static void mgwm_create(GM_CTX) {
    I2_FN(0x808682C0u);
    NV_R(31, 0);
    NV_R(30, MGWM_RO_9A10);
    NV_R(29, R(3));
    LFS(0, R(30) + 48);
    LFS(1, R(3) + AC_POS_X);
    LFS(3, R(3) + AC_POS_Y);
    FS(1, F(1) - F(0));
    LFS(2, R(3) + AC_POS_Z);
    FS(0, F(3) + F(0));
    STFS(R(3) + 1844, 2);
    gm_set_u32(R(3) + 2220, R(31));
    STFS(R(3) + 1836, 1);
    STFS(R(3) + 1840, 0);
    BL(0x80868314u, hle_fn_2_FB2C0);
    LFS(1, R(30) + 52);
    R(0) = -1;
    LFS(0, R(30) + 56);
    R(3) = R(29) + 328;
    gm_set_u8(R(29) + 877, (uint8_t)R(31));
    STFS(R(29) + AC_SCALE_X, 1);
    STFS(R(29) + AC_SCALE_Y, 1);
    STFS(R(29) + AC_SCALE_Z, 1);
    STFS(R(29) + AC_POS_Z, 0);
    gm_set_u8(R(29) + 2248, (uint8_t)R(0));
    gm_set_u8(R(29) + 2244, (uint8_t)R(31));
    gm_set_u8(R(29) + 2249, (uint8_t)R(0));
    gm_set_u8(R(29) + 2245, (uint8_t)R(31));
    gm_set_u8(R(29) + 2250, (uint8_t)R(0));
    gm_set_u8(R(29) + 2246, (uint8_t)R(31));
    gm_set_u8(R(29) + 2251, (uint8_t)R(0));
    gm_set_u8(R(29) + 2247, (uint8_t)R(31));
    st16(base, (R(29) + 2234), R(31));
    st16(base, (R(29) + 2230), R(31));
    gm_set_u8(R(29) + 2300, (uint8_t)R(31));
    gm_set_u8(R(29) + 2301, (uint8_t)R(31));
    gm_set_u8(R(29) + 2302, (uint8_t)R(31));
    gm_set_u8(R(29) + 2303, (uint8_t)R(31));
    gm_set_u32(R(29) + 2304, R(0));
    BL(0x80868378u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = MGWM_SID_SHOWRULEWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80868394u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 56);
    R(3) = 1;
    STFS(R(29) + 800, 0);
    STFS(R(29) + 804, 0);
}

/* 0x808683C0: daMiniGameWireMesh_c::preExecute (vtable 0x80970508 + 0x24) */
static void mgwm_preExecute(GM_CTX) {
    I2_FN(0x808683C0u);
    NV_R(31, R(3));
    BL(0x808683D8u, beforeExecute__5dEn_cFv_80095240);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(31) + 2303);
    R(3) = 0;
    st16(base, (R(31) + 2230), R(3));
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 2302, (uint8_t)R(0));
    } else {
        gm_set_u8(R(31) + 2302, (uint8_t)R(3));
    }
    R(0) = 0;
    gm_set_u8(R(31) + 2303, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x80868430: daMiniGameWireMesh_c::execute (vtable 0x80970508 + 0x20) */
static void mgwm_execute(GM_CTX) {
    I2_FN(0x80868430u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80868458u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = -1;
    gm_set_u8(R(31) + 2248, (uint8_t)R(4));
    R(0) = 0;
    R(3) = 1;
    gm_set_u8(R(31) + 2249, (uint8_t)R(4));
    gm_set_u8(R(31) + 2250, (uint8_t)R(4));
    gm_set_u8(R(31) + 2251, (uint8_t)R(4));
    gm_set_u32(R(31) + 1700, R(0));
    gm_set_u32(R(31) + 1704, R(0));
    gm_set_u32(R(31) + 1708, R(0));
    gm_set_u32(R(31) + 1712, R(0));
    gm_set_u32(R(31) + 1716, R(0));
    gm_set_u32(R(31) + 1720, R(0));
    gm_set_u32(R(31) + 1724, R(0));
    gm_set_u32(R(31) + 1728, R(0));
    gm_set_u32(R(31) + 1732, R(0));
    gm_set_u32(R(31) + 1736, R(0));
    gm_set_u32(R(31) + 1740, R(0));
    gm_set_u32(R(31) + 1744, R(0));
    gm_set_u32(R(31) + 1748, R(0));
    gm_set_u32(R(31) + 1752, R(0));
    gm_set_u32(R(31) + 1756, R(0));
    gm_set_u32(R(31) + 1760, R(0));
    gm_set_u32(R(31) + 1764, R(0));
    st16(base, (R(31) + 2230), R(0));
}

/* 0x808684D0: daMiniGameWireMesh_c::draw (vtable 0x80970508 + 0x2C) */
static void mgwm_draw(GM_CTX) {
    I2_FN(0x808684D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(3) + 124;
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 3);
    BL(0x80868504u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80868518u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8086852Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80868540u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8086854Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80868558u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80868564u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80868578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80868590: daMiniGameWireMesh_c::doDelete (vtable 0x80970508 + 0x14) */
static void mgwm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808685A0: not read further (by use): calls fn_8008C590, testFlag__10daPlBase_cFi, fn_80133640, fn_80044AC0; fields + 4 */
static void mgwm_685a0(GM_CTX) {
    I2_FN(0x808685A0u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    NV_R(30, gm_u32(R(4) + 4));
    R(0) = gm_u8(R(31) + 2300);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(30) + 908);
        if (CMPU(R(0), 0x1u) == 0) {
            R(4) = R(30) + 328;
            BL(0x80868780u, hle_fn_8008C590);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                R(4) = 73;
                BL(0x80868794u, hle_testFlag__10daPlBase_cFi);
            }
        }
        return;
    }
    R(0) = gm_u8(R(30) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        return;
    }
    R(4) = R(30) + 328;
    BL(0x808685ECu, hle_fn_8008C590);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(30) + 908);
        if (CMPU(R(0), 0x3u) != 0) {
            return;
        }
        R(3) = R(28);
        R(4) = R(29);
        BL(0x8086870Cu, hle_fn_8008C590);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = ld16(base, (R(30) + 8));
        if (CMPU(R(3), 0x8Du) != 0) {
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) - 170;
            R(0) = R(0) & 0xFFFFu;
            if (CMPU(R(0), 0x1u) > 0) {
                return;
            }
        }
        R(0) = ld16(base, (R(31) + 2230));
        R(4) = gm_u32(R(30) + 0);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + R(0);
        gm_set_u32(R(3) + 1700, R(4));
        R(3) = ld16(base, (R(31) + 2230));
        R(0) = R(3) + 1;
        st16(base, (R(31) + 2230), R(0));
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x11u) < 0) {
            return;
        }
        R(0) = 0;
        st16(base, (R(31) + 2230), R(0));
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80868608u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(3) + 0);
    R(0) = (int8_t)R(4);
    R(3) = R(31) + R(0);
    gm_set_u8(R(3) + 2248, (uint8_t)R(4));
    R(0) = ld16(base, (R(31) + 2234));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(4) = 0x809A0000u;
    R(4) = gm_u32(R(4) - 12384);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    NV_R(29, gm_u32(R(4) + 520));
    ctx->ctr = R(12);
    { ctx->lr = 0x80868644u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), R(29)) != 0) {
        R(3) = R(30);
        R(4) = 73;
        BL(0x808686F0u, hle_testFlag__10daPlBase_cFi);
        return;
    }
    R(3) = R(30);
    BL(0x8086865Cu, hle_fn_80133640);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = gm_u8(R(30) + 4149);
    LFS(1, R(30) + 172);
    LFS(0, R(31) + 172);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    FS(1, F(1) - F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(0, F_0_9A48);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 1;
            st16(base, (R(31) + 2232), R(0));
            R(0) = 1;
            st16(base, (R(31) + 2234), R(0));
            R(3) = 1;
            BL(0x808686E0u, fn_80044AC0);
            return;
        }
        R(0) = 0;
        st16(base, (R(31) + 2232), R(0));
        R(0) = 1;
        st16(base, (R(31) + 2234), R(0));
        R(3) = 1;
        BL(0x808686E0u, fn_80044AC0);
        return;
    }
    R(3) = 0x80940000u;
    LFS(0, F_0_9A48);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = 0;
        st16(base, (R(31) + 2232), R(0));
        R(0) = 1;
        st16(base, (R(31) + 2234), R(0));
        R(3) = 1;
        BL(0x808686E0u, fn_80044AC0);
        return;
    }
    R(0) = 1;
    st16(base, (R(31) + 2232), R(0));
    R(0) = 1;
    st16(base, (R(31) + 2234), R(0));
    R(3) = 1;
    BL(0x808686E0u, fn_80044AC0);
}

/* 0x808687C0: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_801336E0; fields + 172, + 176, + 180 */
static void mgwm_687c0(GM_CTX) {
    I2_FN(0x808687C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = (int8_t)R(4);
    BL(0x808687E8u, hle_getPlayer__9daPyMng_cFi);
    NV_R(31, R(3));
    R(4) = R(29) + AC_POS_X;
    BL(0x808687F4u, hle_fn_801336E0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        R(0) = (int8_t)R(30);
        LFS(2, F_0_9A48);
        R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        STFS(R(31) + 268, 2);
        R(4) = R(29) + R(3);
        R(3) = R(29) + R(0);
        R(0) = 1;
        STFS(R(31) + 232, 2);
        STFS(R(31) + 236, 2);
        STFS(R(31) + 240, 2);
        LFS(1, R(31) + 172);
        LFS(0, R(29) + AC_POS_X);
        STFS(sp + 8, 2);
        FS(0, F(1) - F(0));
        STFS(sp + 12, 2);
        STFS(R(4) + 1860, 0);
        LFS(1, R(31) + 176);
        LFS(0, R(29) + AC_POS_Y);
        STFS(sp + 16, 2);
        FS(0, F(1) - F(0));
        STFS(R(4) + 1876, 0);
        LFS(1, R(31) + 180);
        LFS(0, R(29) + AC_POS_Z);
        FS(0, F(1) - F(0));
        STFS(R(4) + 1892, 0);
        R(4) = gm_u8(R(31) + 4149);
        gm_set_u8(R(3) + 2240, (uint8_t)R(4));
        gm_set_u8(R(3) + 2244, (uint8_t)R(0));
    }
}

/* 0x80868890: not read further (by use): calls mgwm_687c0, search__7fBase_cFUi; fields + 96, + 172, + 176, + 180, + 2234 */
static void mgwm_68890(GM_CTX) {
    I2_FN(0x80868890u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = ld16(base, (R(3) + 2234));
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        NV_R(24, 0);
        for (;;) {
            R(3) = R(31) + R(24);
            R(0) = gm_u8(R(3) + 2248);
            R(0) = (int8_t)R(0);
            if (CMPS(R(0), -1) != 0) {
                R(3) = R(31);
                R(4) = (int8_t)R(24);
                BL(0x808688D8u, hle_fn_2_FB010);
            }
            NV_R(24, R(24) + 1);
            if (CMPS(R(24), 4) >= 0) break;
            GM_LOOP();
        }
        NV_R(28, 0);
        gm_set_u32(R(31) + 1768, R(28));
        R(3) = 0x80940000u;
        NV_R(27, R(31));
        gm_set_u32(R(31) + 1772, R(28));
        NV_R(26, R(31));
        NV_R(25, R(31));
        NV_R(29, R(3) - 26032);
        gm_set_u32(R(31) + 1776, R(28));
        NV_R(24, 0);
        NV_R(30, 1);
        gm_set_u32(R(31) + 1780, R(28));
        gm_set_u32(R(31) + 1784, R(28));
        gm_set_u32(R(31) + 1788, R(28));
        gm_set_u32(R(31) + 1792, R(28));
        gm_set_u32(R(31) + 1796, R(28));
        gm_set_u32(R(31) + 1800, R(28));
        gm_set_u32(R(31) + 1804, R(28));
        gm_set_u32(R(31) + 1808, R(28));
        gm_set_u32(R(31) + 1812, R(28));
        gm_set_u32(R(31) + 1816, R(28));
        gm_set_u32(R(31) + 1820, R(28));
        gm_set_u32(R(31) + 1824, R(28));
        gm_set_u32(R(31) + 1828, R(28));
        gm_set_u32(R(31) + 1832, R(28));
        for (;;) {
            R(3) = gm_u32(R(27) + 1700);
            if (CMPS(R(3), 0) != 0) {
                BL(0x80868958u, hle_search__7fBase_cFUi);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(27) + 1700);
                    R(4) = 0;
                    gm_set_u32(R(26) + 1768, R(0));
                    R(0) = ld16(base, (R(3) + 8));
                    if (CMPU(R(0), 0x8Du) == 0) {
                        R(4) = 1;
                    }
                    R(0) = gm_u8(R(3) + 913);
                    if (CMPU(R(0), 0x1u) == 0) {
                        R(0) = rotl32(R(4), 2) & 0x3FCu;
                        LFS(0, R(29) + R(0));
                        FU(0) = FU(0) ^ 0x8000000000000000ull;
                        STFS(R(3) + 180, 0);
                    } else {
                        R(0) = rotl32(R(4), 2) & 0x3FCu;
                        LFS(0, R(29) + R(0));
                        STFS(R(3) + 180, 0);
                    }
                    LFS(1, R(3) + 172);
                    LFS(0, R(31) + AC_POS_X);
                    FS(0, F(1) - F(0));
                    STFS(R(26) + 1908, 0);
                    LFS(1, R(3) + 176);
                    LFS(0, R(31) + AC_POS_Y);
                    FS(0, F(1) - F(0));
                    STFS(R(26) + 1976, 0);
                    LFS(1, R(3) + 180);
                    LFS(0, R(31) + AC_POS_Z);
                    FS(0, F(1) - F(0));
                    STFS(R(26) + 2044, 0);
                    NV_R(26, R(26) + 4);
                    LFS(0, R(3) + 176);
                    STFS(R(27) + 2112, 0);
                    R(0) = (int16_t)ld16(base, (R(3) + 258));
                    st16(base, (R(25) + 2180), R(0));
                    NV_R(25, R(25) + 2);
                    gm_set_u32(R(3) + 1316, R(30));
                    gm_set_u32(R(3) + 388, R(28));
                }
            }
            NV_R(24, R(24) + 1);
            NV_R(27, R(27) + 4);
            if (CMPS(R(24), 17) >= 0) break;
            GM_LOOP();
        }
        LFS(2, R(31) + AC_POS_X);
        LFS(1, R(31) + AC_POS_Y);
        R(3) = R(31);
        LFS(0, R(31) + AC_POS_Z);
        R(4) = MGWM_SID_PLAYMOVE;
        STFS(R(31) + 1848, 2);
        STFS(R(31) + 1852, 1);
        STFS(R(31) + 1856, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80868A3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 48;
}

/* 0x80868A60: daMiniGameWireMesh_c::hitCallback_HipAttk (vtable 0x80970508 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void mgwm_hitCallback_HipAttk(GM_CTX) {
    R(3) = 1;
}

/* 0x80868A70: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348, + 2252 (by use) */
static void mgwm_createModel_8a70(GM_CTX) {
    I2_FN(0x80868A70u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80868AA8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80970000u);
    R(5) = MGWM_DATA_0384;
    R(4) = R(30) + 928;
    R(3) = R(3) + 4;
    BL(0x80868AC8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 928;
    BL(0x80868AD8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 8;
    R(5) = R(29) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80868AFCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80868B04u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 928;
    BL(0x80868B10u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 2252, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 2256;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(31));
    BL(0x80868B38u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 2252);
    R(3) = R(29) + 2256;
    gm_set_u32(sp + 12, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    R(7) = 1;
    BL(0x80868B58u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 2256;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80868B70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80940000u);
    R(3) = R(29) + 2256;
    LFS(1, F_0_9A48);
    R(4) = 0;
    BL(0x80868B84u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) - 26040);
    R(3) = R(29) + 2256;
    R(4) = 0;
    BL(0x80868B94u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(29) + 1316;
    BL(0x80868B9Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(6) = 3;
    R(5) = MGWM_RO_9A1C;
    BL(0x80868BB4u, hle_fn_8008C440);
}

/* 0x80868BD0: not read further (by use): calls abs_802DE514; fields + 2232 */
static void mgwm_68bd0(GM_CTX) {
    I2_FN(0x80868BD0u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, MGWM_RO_9A10);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x80868C04u, abs_802DE514);
    R(4) = (int16_t)R(3);
    if (CMPS(R(4), 16384) > 0) {
        R(3) = 0x10000u;
        R(0) = R(3) - 32768;
        R(0) = R(0) - R(4);
        R(4) = (int16_t)R(0);
    }
    R(3) = R(4) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(31) + 104); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(3));
    R(0) = ld16(base, (R(30) + 2232));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(2, R(31) + 92);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(3, F(0) - F(1));
    LFS(1, R(31) + 96);
    LFS(0, R(31) + 100);
    FS(2, F(2) * F(3));
    FS(1, F(2) / F(1));
    FS(1, F(31) * F(1));
    FS(1, F(1) * F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 52);
        FS(1, F(0) - F(1));
    } else {
        LFS(0, R(31) + 52);
        FS(1, F(0) + F(1));
    }
}

/* 0x80868CA0: not read further (by use): calls search__7fBase_cFUi, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, mgwm_68bd0; fields + 258, + 1848, + 1856 */
static void mgwm_68ca0(GM_CTX) {
    I2_FN(0x80868CA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, rotl32(R(5), 2) & 0xFFFFFFFCu);
    NV_R(27, R(3));
    R(3) = R(3) + R(31);
    NV_R(28, R(4));
    R(3) = gm_u32(R(3) + 1768);
    NV_R(29, R(5));
    BL(0x80868CE8u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(29), 1) & 0xFFFFFFFEu;
        R(4) = R(27) + R(31);
        R(5) = R(27) + R(0);
        R(6) = sp + 10;
        R(0) = (int16_t)ld16(base, (R(5) + 2180));
        R(0) = R(28) + R(0);
        st16(base, (R(3) + 258), R(0));
        LFS(30, R(4) + 1908);
        LFS(29, R(4) + 2044);
        st16(base, sp + 10, R(28));
        { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        NV_R(31, 0x80940000u);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x80868D30u, hle_CosFIdx__Q24nw4r4mathFf);
        st16(base, sp + 8, R(28));
        R(3) = sp + 8;
        FU(31) = FU(1);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) - 25984);
        FS(1, F(0) * F(1));
        BL(0x80868D4Cu, hle_SinFIdx__Q24nw4r4mathFf);
        FS(5, F(31) * F(30));
        LFS(0, R(27) + 1848);
        FS(4, F(1) * F(29));
        R(3) = R(27);
        FS(2, F(1) * F(30));
        FS(3, F(31) * F(29));
        FS(4, F(5) + F(4));
        FU(1) = FU(30);
        FS(2, F(3) - F(2));
        FS(0, F(0) + F(4));
        STFS(R(30) + 172, 0);
        LFS(0, R(27) + 1856);
        FS(0, F(0) + F(2));
        STFS(R(30) + 180, 0);
        R(4) = (int16_t)ld16(base, (R(27) + AC_ANGLE_Y));
        BL(0x80868D8Cu, hle_fn_2_FB420);
        STFS(R(30) + 220, 1);
        STFS(R(30) + 224, 1);
        STFS(R(30) + 228, 1);
    }
    R(11) = sp + 48;
}

/* 0x80868DD0: not read further (by use): calls mgwm_68ca0 */
static void mgwm_68dd0(GM_CTX) {
    I2_FN(0x80868DD0u);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {
        R(0) = gm_u32(R(31) + 1768);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(29);
            R(5) = R(30);
            BL(0x80868E18u, hle_fn_2_FB4F0);
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            if (CMPS(R(30), 17) < 0) { GM_LOOP(); continue; }
        }
        return;
    }
}

/* 0x80868E50: not read further (by use): calls search__7fBase_cFUi, fn_80044AC0; fields + 1768, + 2112, + 2180 */
static void mgwm_68e50(GM_CTX) {
    I2_FN(0x80868E50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(5) = 0x80940000u;
    LFS(31, F_1_9A44);
    NV_R(26, R(4));
    NV_R(29, R(3));
    NV_R(28, R(3));
    NV_R(31, DEN_C_COLLISIONCALLBACK);
    NV_R(27, 0);
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(29) + 1768);
        if (CMPS(R(3), 0) != 0) {
            BL(0x80868EA0u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = (int16_t)ld16(base, (R(28) + 2180));
                R(0) = R(26) + R(0);
                st16(base, (R(3) + 258), R(0));
                LFS(0, R(29) + 2112);
                STFS(R(3) + 176, 0);
                gm_set_u32(R(3) + 1316, R(30));
                STFS(R(3) + 220, 31);
                STFS(R(3) + 224, 31);
                STFS(R(3) + 228, 31);
                gm_set_u32(R(3) + 388, R(31));
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 2);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 17);
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
    BL(0x80868EECu, fn_80044AC0);
    R(11) = sp + 32;
}

/* 0x80868F10: not read further (by use): calls getPlayer__9daPyMng_cFi, mgwm_68bd0, fn_80133860; fields + 258, + 2228 */
static void mgwm_68f10(GM_CTX) {
    I2_FN(0x80868F10u);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {
        R(3) = R(28) + R(29);
        R(0) = gm_u8(R(3) + 2244);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(29);
            BL(0x80868F50u, hle_getPlayer__9daPyMng_cFi);
            LFS(1, R(31) + 1860);
            NV_R(30, R(3));
            R(4) = (int16_t)ld16(base, (R(28) + AC_ANGLE_Y));
            R(3) = R(28);
            BL(0x80868F64u, hle_fn_2_FB420);
            R(4) = (int16_t)ld16(base, (R(28) + 2228));
            R(3) = R(30);
            BL(0x80868F70u, hle_fn_80133860);
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80868FA0: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_801339E0; fields + 2228 */
static void mgwm_68fa0(GM_CTX) {
    I2_FN(0x80868FA0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(30) + R(31);
        R(0) = gm_u8(R(3) + 2244);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x80868FD4u, hle_getPlayer__9daPyMng_cFi);
            R(4) = (int16_t)ld16(base, (R(30) + 2228));
            BL(0x80868FDCu, hle_fn_801339E0);
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80869000: daMiniGameWireMesh_c::initializeState_PlayWait (its StateID's, sinit) */
static void mgwm_initializeState_PlayWait(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 2234), R(0));
    gm_set_u8(R(3) + 2244, (uint8_t)R(0));
    gm_set_u8(R(3) + 2245, (uint8_t)R(0));
    gm_set_u8(R(3) + 2246, (uint8_t)R(0));
    gm_set_u8(R(3) + 2247, (uint8_t)R(0));
}

/* 0x80869020: daMiniGameWireMesh_c::finalizeState_PlayWait (its StateID's, sinit) */
static void mgwm_finalizeState_PlayWait(GM_CTX) {
    return;
}

/* 0x80869030: daMiniGameWireMesh_c::executeState_PlayWait (its StateID's, sinit) */
static void mgwm_executeState_PlayWait(GM_CTX) {
    R(4) = 0x809A0000u;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(7) = gm_u32(MGWM_BSS_CFA0);
    R(4) = R(0) & 0xFFu;
    R(6) = gm_u32(R(3) + 2304);
    R(4) = R(7) + R(4);
    R(5) = gm_u8(R(3) + 2302);
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    gm_set_u8(R(4) + 1699, (uint8_t)R(5));
    R(4) = R(7) + R(0);
    gm_set_u32(R(4) + 1720, R(6));
    hle_fn_2_FB0E0(ctx, base); return;
}

/* 0x80869060: daMiniGameWireMesh_c::initializeState_PlayMove (its StateID's, sinit) */
static void mgwm_initializeState_PlayMove(GM_CTX) {
    I2_FN(0x80869060u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(0) = 0;
    NV_R(30, R(3));
    R(4) = R(30) + AC_POS_X;
    st16(base, (R(3) + 2228), R(0));
    gm_set_u32(R(3) + 2224, R(0));
    gm_set_u8(R(3) + 2236, (uint8_t)R(0));
    gm_set_u8(R(3) + 2237, (uint8_t)R(0));
    gm_set_u8(R(3) + 2238, (uint8_t)R(0));
    gm_set_u8(R(3) + 2239, (uint8_t)R(0));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x808690A8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1514;
    R(6) = 0;
    BL(0x808690BCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(6) = 0x809A0000u;
    R(0) = gm_u32(MGWM_BSS_CFA0);
    if (CMPS(R(0), 0) != 0) {
        R(5) = 1;
        gm_set_u8(R(30) + 2300, (uint8_t)R(5));
        R(0) = gm_u32(R(30) + FB_PARAM);
        R(4) = 0;
        R(3) = gm_u32(R(6) - 12384);
        R(0) = rotl32(R(0), 4) & 0xFF0u;
        R(3) = R(3) + R(0);
        gm_set_u8(R(3) + 125, (uint8_t)R(5));
        R(3) = gm_u32(R(6) - 12384);
        BL(0x808690F4u, hle_fn_2_FD320);
    }
}

/* 0x80869110: daMiniGameWireMesh_c::finalizeState_PlayMove (its StateID's, sinit) */
static void mgwm_finalizeState_PlayMove(GM_CTX) {
    return;
}

/* 0x80869120: daMiniGameWireMesh_c::executeState_PlayMove (its StateID's, sinit) */
static void mgwm_executeState_PlayMove(GM_CTX) {
    I2_FN(0x80869120u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = ld16(base, (R(3) + 2232));
    R(4) = MGWM_RO_9A84;
    R(6) = (int16_t)ld16(base, (R(3) + 2228));
    R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(5) = (int16_t)ld16(base, (R(4) + R(5)));
    NV_R(31, R(3));
    R(4) = R(6) + R(5);
    R(0) = R(0) + R(5);
    st16(base, (R(3) + 2228), R(4));
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    R(3) = R(5);
    BL(0x8086916Cu, abs_802DE514);
    R(0) = gm_u32(R(31) + 2224);
    NV_R(27, 0);
    R(0) = R(0) + R(3);
    gm_set_u32(R(31) + 2224, R(0));
    if (CMPU(R(0), 0x71Cu) >= 0) {
        NV_R(27, 1);
    }
    if (CMPU(R(0), 0x2000u) >= 0) {
        NV_R(27, 2);
    }
    if (CMPU(R(0), 0x4000u) >= 0) {
        R(0) = gm_u8(R(31) + 2301);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 2301, (uint8_t)R(0));
            R(3) = R(31);
            BL(0x808691B8u, hle_fn_2_FBBA0);
        }
    }
    if (CMPS(R(27), 0) != 0) {
        NV_R(26, 0);
        NV_R(30, 1);
        NV_R(29, 2);
        for (;;) {
            NV_R(28, R(31) + R(26));
            R(0) = gm_u8(R(28) + 2244);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(28) + 2236);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(26);
                    BL(0x808691F0u, hle_getPlayer__9daPyMng_cFi);
                    R(0) = gm_u8(R(28) + 2240);
                    if (CMPU(R(0), 0x1u) == 0) {
                        gm_set_u8(R(3) + 4149, (uint8_t)R(29));
                        gm_set_u8(R(28) + 2236, (uint8_t)R(30));
                    } else {
                        if (CMPU(R(27), 0x2u) == 0) {
                            gm_set_u8(R(3) + 4149, (uint8_t)R(30));
                            gm_set_u8(R(28) + 2236, (uint8_t)R(30));
                        }
                    }
                }
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = R(31);
    BL(0x8086922Cu, hle_fn_2_FB760);
    R(4) = (int16_t)ld16(base, (R(31) + 2228));
    R(3) = R(31);
    BL(0x80869238u, hle_fn_2_FB620);
    R(0) = gm_u32(R(31) + 2224);
    R(3) = 0;
    if (CMPU(R(0), 0xFFFFu) >= 0) {
        R(3) = 1;
    }
    if (CMPS(R(3), 0) != 0) {
        NV_R(30, 0);
        st16(base, (R(31) + 2228), R(30));
        R(3) = R(31);
        gm_set_u32(R(31) + 2224, R(30));
        BL(0x80869268u, hle_fn_2_FB7F0);
        R(4) = (int16_t)ld16(base, (R(31) + 2228));
        R(3) = R(31);
        BL(0x80869274u, hle_fn_2_FB6A0);
        gm_set_u8(R(31) + 2236, (uint8_t)R(30));
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        gm_set_u8(R(31) + 2237, (uint8_t)R(30));
        gm_set_u8(R(31) + 2238, (uint8_t)R(30));
        gm_set_u8(R(31) + 2239, (uint8_t)R(30));
        BL(0x8086928Cu, abs_802DE514);
        if (CMPS(R(3), 16384) >= 0) {
            R(0) = -32768;
            st16(base, (R(31) + AC_ANGLE_Y), R(0));
        } else {
            st16(base, (R(31) + AC_ANGLE_Y), R(30));
        }
        NV_R(30, 0x809A0000u);
        NV_R(26, 0);
        R(3) = gm_u32(MGWM_BSS_CFA0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + FB_PARAM);
            R(4) = R(0) & 0xFFu;
            BL(0x808692C4u, hle_fn_2_FCED0);
            NV_R(26, R(3));
            R(3) = gm_u32(R(30) - 12384);
            BL(0x808692D0u, hle_fn_2_FE050);
            R(3) = gm_u32(R(30) - 12384);
            R(4) = 1;
            BL(0x808692DCu, hle_fn_2_FD320);
        }
        if (CMPS(R(26), 0) == 0) {
            R(4) = 0x80940000u;
            LFS(2, R(31) + AC_POS_Y);
            LFS(1, R(31) + AC_POS_X);
            LFS(0, F_5500_9A88);
            R(3) = MGWM_DATA_03B0;
            STFS(sp + 8, 1);
            R(5) = sp + 8;
            R(4) = 0;
            R(6) = 0;
            STFS(sp + 12, 2);
            R(7) = 0;
            STFS(sp + 16, 0);
            BL(0x8086931Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MGWM_SID_PLAYWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80869338u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 48;
}

/* 0x80869350: not read further (by use): calls mgwm_69930, setFrameForEntry__Q23m3d11anmTexPat_cFfi, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi */
static void mgwm_69350(GM_CTX) {
    I2_FN(0x80869350u);
    gptr sp = gm_frame_sp;
    NV_R(31, 19);
    NV_R(30, R(3));
    BL(0x80869370u, hle_fn_2_FC180);
    if (CMPU(R(3), 0x8u) <= 0) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = MGWM_DATA_03C0;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x80869390u: {
            NV_R(31, 1);
            break;
        }
        case 0x80869398u: {
            NV_R(31, 2);
            break;
        }
        case 0x808693A0u: {
            NV_R(31, 3);
            break;
        }
        case 0x808693A8u: {
            NV_R(31, 4);
            break;
        }
        case 0x808693B0u: {
            NV_R(31, 5);
            break;
        }
        case 0x808693B8u: {
            NV_R(31, 6);
            break;
        }
        case 0x808693C0u: {
            NV_R(31, 7);
            break;
        }
        case 0x808693C8u: {
            NV_R(31, 8);
            break;
        }
        case 0x808693D0u: {
            NV_R(31, 9);
            break;                                  /* (the original runs on into the code after the table) */
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = R(31) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    R(4) = 0x80940000u;
    { uint32_t ea_ = (R(4) - 25992); FU(1) = ld64(base, ea_); }
    R(3) = R(30) + 2256;
    gm_set_u32(sp + 8, R(0));
    R(4) = 0;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80869400u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = 0x80940000u;
    R(3) = R(30) + 2256;
    LFS(1, F_0_9A48);
    R(4) = 0;
    BL(0x80869414u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80869430: not read further (by use): no calls; fields + 96 */
static void mgwm_69430(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = MGWM_SID_FORCETURNUP;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80869450: not read further (by use): calls mgwm_69930, setFrameForEntry__Q23m3d11anmTexPat_cFfi, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi, mgwm_69540 */
static void mgwm_69450(GM_CTX) {
    I2_FN(0x80869450u);
    gptr sp = gm_frame_sp;
    NV_R(31, 19);
    NV_R(30, R(3));
    BL(0x80869470u, hle_fn_2_FC180);
    if (CMPU(R(3), 0x8u) <= 0) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = MGWM_DATA_03E4;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x80869490u: {
            NV_R(31, 10);
            break;
        }
        case 0x80869498u: {
            NV_R(31, 11);
            break;
        }
        case 0x808694A0u: {
            NV_R(31, 12);
            break;
        }
        case 0x808694A8u: {
            NV_R(31, 13);
            break;
        }
        case 0x808694B0u: {
            NV_R(31, 14);
            break;
        }
        case 0x808694B8u: {
            NV_R(31, 15);
            break;
        }
        case 0x808694C0u: {
            NV_R(31, 16);
            break;
        }
        case 0x808694C8u: {
            NV_R(31, 17);
            break;
        }
        case 0x808694D0u: {
            NV_R(31, 18);
            break;                                  /* (the original runs on into the code after the table) */
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = R(31) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    R(4) = 0x80940000u;
    { uint32_t ea_ = (R(4) - 25992); FU(1) = ld64(base, ea_); }
    R(3) = R(30) + 2256;
    gm_set_u32(sp + 8, R(0));
    R(4) = 0;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80869500u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = 0x80940000u;
    R(3) = R(30) + 2256;
    LFS(1, F_0_9A48);
    R(4) = 0;
    BL(0x80869514u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30);
    BL(0x8086951Cu, hle_fn_2_FBD90);
}

/* 0x80869540: probably an effect created; calls mgwm_69930, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176 (by use) */
static void mgwm_effect_9540(GM_CTX) {
    I2_FN(0x80869540u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_5500_9A88);
    NV_R(31, MGWM_PROFILE);
    NV_R(30, 0);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x80869580u, hle_fn_2_FC180);
    if (CMPU(R(3), 0x8u) <= 0) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = MGWM_DATA_04BC;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x808695A0u: {
            NV_R(30, R(31) + 144);
            break;
        }
        case 0x808695A8u: {
            NV_R(30, R(31) + 164);
            break;
        }
        case 0x808695B0u: {
            NV_R(30, R(31) + 184);
            break;
        }
        case 0x808695B8u: {
            NV_R(30, R(31) + 204);
            break;
        }
        case 0x808695C0u: {
            NV_R(30, R(31) + 224);
            break;
        }
        case 0x808695C8u: {
            NV_R(30, R(31) + 244);
            break;
        }
        case 0x808695D0u: {
            NV_R(30, R(31) + 264);
            break;
        }
        case 0x808695D8u: {
            NV_R(30, R(31) + 288);
            break;
        }
        case 0x808695E0u: {
            NV_R(30, R(31) + 304);
            break;                                  /* (the original runs on into the code after the table) */
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x808695FCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80869620: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176 (by use) */
static void mgwm_effect_9620(GM_CTX) {
    I2_FN(0x80869620u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 7);
    LFS(0, F_5500_9A88);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    STFS(sp + 8, 1);
    R(3) = MGWM_DATA_04F4;
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = MGWM_DATA_04E0;
    }
    R(5) = sp + 8;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80869674u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80869690: daMiniGameWireMesh_c::initializeState_ForceTurnUp (its StateID's, sinit) */
static void mgwm_initializeState_ForceTurnUp(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 2228), R(0));
    gm_set_u32(R(3) + 2224, R(0));
    gm_set_u8(R(3) + 2236, (uint8_t)R(0));
    gm_set_u8(R(3) + 2237, (uint8_t)R(0));
    gm_set_u8(R(3) + 2238, (uint8_t)R(0));
    gm_set_u8(R(3) + 2239, (uint8_t)R(0));
}

/* 0x808696B0: daMiniGameWireMesh_c::executeState_ForceTurnUp (its StateID's, sinit) */
static void mgwm_executeState_ForceTurnUp(GM_CTX) {
    I2_FN(0x808696B0u);
    R(4) = MGWM_RO_9A8C;
    NV_R(31, R(3));
    R(0) = ld16(base, (R(3) + 2232));
    R(6) = (int16_t)ld16(base, (R(3) + 2228));
    R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(5) = (int16_t)ld16(base, (R(4) + R(5)));
    R(4) = R(6) + R(5);
    R(0) = R(0) + R(5);
    st16(base, (R(3) + 2228), R(4));
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    R(3) = R(5);
    BL(0x808696FCu, abs_802DE514);
    R(0) = gm_u32(R(31) + 2224);
    R(0) = R(0) + R(3);
    gm_set_u32(R(31) + 2224, R(0));
    if (CMPU(R(0), 0x4000u) >= 0) {
        R(0) = gm_u8(R(31) + 2301);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 2301, (uint8_t)R(0));
            R(3) = R(31);
            BL(0x8086972Cu, hle_fn_2_FBBA0);
        }
    }
    R(3) = R(31);
    BL(0x80869734u, hle_fn_2_FB760);
    R(4) = (int16_t)ld16(base, (R(31) + 2228));
    R(3) = R(31);
    BL(0x80869740u, hle_fn_2_FB620);
    R(0) = gm_u32(R(31) + 2224);
    R(3) = 0;
    if (CMPU(R(0), 0xFFFFu) >= 0) {
        R(3) = 1;
    }
    if (CMPS(R(3), 0) != 0) {
        NV_R(30, 0);
        st16(base, (R(31) + 2228), R(30));
        R(3) = R(31);
        gm_set_u32(R(31) + 2224, R(30));
        BL(0x80869770u, hle_fn_2_FB7F0);
        R(4) = (int16_t)ld16(base, (R(31) + 2228));
        R(3) = R(31);
        BL(0x8086977Cu, hle_fn_2_FB6A0);
        gm_set_u8(R(31) + 2236, (uint8_t)R(30));
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        gm_set_u8(R(31) + 2237, (uint8_t)R(30));
        gm_set_u8(R(31) + 2238, (uint8_t)R(30));
        gm_set_u8(R(31) + 2239, (uint8_t)R(30));
        BL(0x80869794u, abs_802DE514);
        if (CMPS(R(3), 16384) >= 0) {
            R(0) = -32768;
            st16(base, (R(31) + AC_ANGLE_Y), R(0));
        } else {
            st16(base, (R(31) + AC_ANGLE_Y), R(30));
        }
        R(3) = 0x809A0000u;
        R(0) = gm_u32(MGWM_BSS_CFA0);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 1;
            gm_set_u8(R(31) + 2300, (uint8_t)R(4));
            R(0) = gm_u32(R(31) + FB_PARAM);
            R(3) = gm_u32(R(3) - 12384);
            R(0) = rotl32(R(0), 4) & 0xFF0u;
            R(3) = R(3) + R(0);
            gm_set_u8(R(3) + 125, (uint8_t)R(4));
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MGWM_SID_SHOWRESULTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808697F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80869810: daMiniGameWireMesh_c::finalizeState_ForceTurnUp (its StateID's, sinit) */
static void mgwm_finalizeState_ForceTurnUp(GM_CTX) {
    return;
}

/* 0x80869820: daMiniGameWireMesh_c::initializeState_ShowRuleWait (its StateID's, sinit) */
static void mgwm_initializeState_ShowRuleWait(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80869830: daMiniGameWireMesh_c::executeState_ShowRuleWait (its StateID's, sinit) */
static void mgwm_executeState_ShowRuleWait(GM_CTX) {
    I2_FN(0x80869830u);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(4) = 0x809A0000u;
            R(4) = gm_u32(R(4) - 12384);
            R(0) = gm_u8(R(4) + 468);
            if (CMPS(R(0), 0) != 0) {
                R(12) = gm_u32(R(3) + 96);
                R(4) = MGWM_SID_PLAYWAIT;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x808698CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(4) = 0x809A0000u;
    NV_R(30, gm_u32(MGWM_BSS_CFA0));
    if (CMPS(R(30), 0) == 0) {
        return;
    }
    R(0) = gm_u32(R(3) + 4);
    NV_R(31, R(0) & 0xFFu);
    BL(0x80869880u, hle_fn_2_FC180);
    R(6) = R(3);
    R(3) = R(30);
    R(4) = R(29);
    R(5) = R(31);
    BL(0x80869894u, hle_fn_2_FCE70);
    R(0) = 2;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x808698F0: daMiniGameWireMesh_c::finalizeState_ShowRuleWait (its StateID's, sinit) */
static void mgwm_finalizeState_ShowRuleWait(GM_CTX) {
    return;
}

/* 0x80869900: daMiniGameWireMesh_c::initializeState_ShowResultWait (its StateID's, sinit) */
static void mgwm_initializeState_ShowResultWait(GM_CTX) {
    return;
}

/* 0x80869910: daMiniGameWireMesh_c::executeState_ShowResultWait (its StateID's, sinit) */
static void mgwm_executeState_ShowResultWait(GM_CTX) {
    return;
}

/* 0x80869920: daMiniGameWireMesh_c::finalizeState_ShowResultWait (its StateID's, sinit) */
static void mgwm_finalizeState_ShowResultWait(GM_CTX) {
    return;
}

/* 0x80869930: not read further (by use): calls mgwmmo_6a610; fields + 4 */
static void mgwm_69930(GM_CTX) {
    I2_FN(0x80869930u);
    R(4) = 0x809A0000u;
    NV_R(31, R(3));
    R(3) = gm_u32(MGWM_BSS_CFA0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + FB_PARAM);
        R(3) = rotl32(R(0), 24) & 0xFu;
        return;
    }
    BL(0x80869958u, hle_fn_2_FCE60);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) == 0) {
            R(0) = gm_u32(R(31) + FB_PARAM);
            R(3) = rotl32(R(0), 20) & 0xFu;
            return;
        }
        if (CMPS(R(3), 2) == 0) {
            R(0) = gm_u32(R(31) + FB_PARAM);
            R(3) = rotl32(R(0), 16) & 0xFu;
            return;
        }
        if (CMPS(R(3), 3) == 0) {
            R(0) = gm_u32(R(31) + FB_PARAM);
            R(3) = rotl32(R(0), 12) & 0xFu;
            return;
        }
        if (CMPS(R(3), 4) == 0) {
            R(0) = gm_u32(R(31) + FB_PARAM);
            R(3) = rotl32(R(0), 8) & 0xFu;
            return;
        }
        if (CMPS(R(3), 5) == 0) {
            R(0) = gm_u32(R(31) + FB_PARAM);
            R(3) = rotl32(R(0), 4) & 0xFu;
            return;
        }
        R(0) = gm_u32(R(31) + FB_PARAM);
        R(3) = rotl32(R(0), 24) & 0xFu;
        return;
    }
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(3) = rotl32(R(0), 24) & 0xFu;
}

/* 0x808699F0: daMiniGameWireMesh_c::dtor (vtable 0x80970508 + 0x48) */
static void mgwm_dtor(GM_CTX) {
    I2_FN(0x808699F0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 2256;
        BL(0x80869A28u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(28); R(30) = a_ + 0x584u; ctx->xer_ca = R(30) < a_; }
        CR0(ctx, R(30));
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, 0x80770000u);
            R(3) = R(30) + 212;
            R(4) = R(31) - 3184;
            R(5) = 12;
            R(6) = 6;
            BL(0x80869A48u, __destroy_arr_802DCA98);
            R(3) = R(30) + 116;
            R(4) = R(31) - 3184;
            R(5) = 12;
            R(6) = 8;
            BL(0x80869A5Cu, __destroy_arr_802DCA98);
            R(3) = R(30) + 40;
            R(4) = -1;
            BL(0x80869A68u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 8;
            R(4) = -1;
            BL(0x80869A74u, __dt__16dHeapAllocator_cFv_80069060);
        }
        R(3) = R(28) + 1348;
        R(4) = -1;
        BL(0x80869A80u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1316;
        R(4) = -1;
        BL(0x80869A8Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(28);
        R(4) = 0;
        BL(0x80869A98u, hle___dt__5dEn_cFv);
        if (CMPS(R(29), 0) > 0) {
            R(3) = R(28);
            BL(0x80869AA8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80869AD0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mgwm_sinit(GM_CTX) {
    I2_FN(0x80869AD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, MGWM_PROFILE);
    R(3) = R(29) + 1064;
    NV_R(27, gm_u32(R(29) + 1064));
    R(6) = R(29) + 1076;
    R(5) = R(29) + 1088;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MGWM_BSS_CD20);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1244;
    R(10) = gm_u32(R(29) + 1076);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1088);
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
    BL(0x80869B54u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, MGWM_DATA_092C);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80870000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) - 24880;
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
    BL(0x80869BBCu, __register_global_object_8076D820);
    R(3) = R(29) + 1100;
    R(6) = R(29) + 1112;
    R(5) = R(29) + 1124;
    NV_R(27, gm_u32(R(29) + 1100));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1288;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1112);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1124);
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
    BL(0x80869C1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 24880;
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
    BL(0x80869C78u, __register_global_object_8076D820);
    R(3) = R(29) + 1136;
    R(6) = R(29) + 1148;
    R(5) = R(29) + 1160;
    NV_R(27, gm_u32(R(29) + 1136));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1328;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1148);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1160);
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
    BL(0x80869CD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 24880;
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
    BL(0x80869D34u, __register_global_object_8076D820);
    R(3) = R(29) + 1172;
    R(6) = R(29) + 1184;
    R(5) = R(29) + 1196;
    NV_R(27, gm_u32(R(29) + 1172));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1368;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1184);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1196);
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
    BL(0x80869D94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 24880;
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
    BL(0x80869DF0u, __register_global_object_8076D820);
    R(3) = R(29) + 1208;
    R(6) = R(29) + 1220;
    R(5) = R(29) + 1232;
    NV_R(27, gm_u32(R(29) + 1208));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1412;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1220);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1232);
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
    BL(0x80869E50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 24880;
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
    BL(0x80869EACu, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* 0x8086A050: the profile's build (MINI_GAME_WIRE_MESH_MGR): new daMiniGameWireMeshMgr_c, its constructor inlined (the vtable 0x809709C0) */
static void mgwmm_build(GM_CTX) {
    I2_FN(0x8086A050u);
    R(3) = 920;
    BL(0x8086A064u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8086A070u, hle_fn_2_FC900);
    }
}

/* 0x8086A080: the profile's build (MINI_GAME_WIRE_MESH_MGR_OBJ): new daMiniGameWireMeshMgrObj_c, its constructor inlined (the vtable 0x80970A98) */
static void mgwmmo_build(GM_CTX) {
    I2_FN(0x8086A080u);
    R(3) = 1800;
    BL(0x8086A094u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8086A0A0u, hle_fn_2_FC9C0);
    }
}

/* 0x8086A0B0: daMiniGameWireMeshMgr_c::daMiniGameWireMeshMgr_c (by use: the build's constructor, the vtable 0x809709C0) */
static void mgwmm_ctor(GM_CTX) {
    I2_FN(0x8086A0B0u);
    NV_R(31, R(3));
    BL(0x8086A0C8u, hle___ct__13dStageActor_cFv);
    R(4) = R(31);
    R(3) = MGWMM_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(3));
    R(3) = 358;
    R(5) = 0;
    R(6) = 0;
    BL(0x8086A0E8u, hle__Z20CreateParentedObjectsPvic);
    R(4) = 0x809A0000u;
    gm_set_u32(MGWMMO_BSS_CFA0, R(3));
    R(3) = R(31);
}

/* 0x8086A110: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x809709C0) (by use) */
static void mgwmmo_stateIf9C0_dtor(GM_CTX) {
    R(3) = 1;
}

/* 0x8086A120: not read further (by use): calls Delete__7fBase_cFv */
static void mgwmmo_6a120(GM_CTX) {
    I2_FN(0x8086A120u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x809A0000u);
    R(3) = gm_u32(MGWMMO_BSS_CFA0);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8086A144u, hle_Delete__7fBase_cFv);
        R(0) = 0;
        gm_set_u32(R(31) - 12384, R(0));
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8086A170: daMiniGameWireMeshMgrObj_c::daMiniGameWireMeshMgrObj_c (by use: the build's constructor, the vtable 0x80970A98) */
static void mgwmmo_ctor(GM_CTX) {
    I2_FN(0x8086A170u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(26, R(3));
    BL(0x8086A18Cu, __ct__7dBase_cFv_8006C420);
    R(3) = MGWMMO_VTABLE;
    gm_set_u32(R(26) + FB_VTABLE, R(3));
    R(3) = R(26) + 116;
    R(4) = FN_MGWMMO_6A2C0;
    R(5) = FN_MGWMMO_6A2F0;
    R(6) = 16;
    R(7) = 18;
    BL(0x8086A1B8u, __construct_array_802DC9A0);
    R(3) = MGWMMO_DATA_0B18;
    R(9) = STATE_ID_CHK_VT;
    R(8) = MGWMMO_DATA_0B48;
    R(7) = MGWMMO_DATA_0B60;
    NV_R(29, 0);
    gm_set_u32(R(26) + MGWMMO_STATE, R(3));
    R(5) = R(26) + 412;
    R(4) = R(26) + 408;
    R(3) = R(26) + MGWMMO_STATE_MGR;
    gm_set_u32(R(26) + 408, R(9));
    R(6) = MGWMMO_SID_READY;
    gm_set_u32(R(26) + 412, R(8));
    gm_set_u32(R(26) + 416, R(7));
    gm_set_u32(R(26) + 420, R(26));
    gm_set_u32(R(26) + 424, R(29));
    BL(0x8086A20Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    NV_R(31, R(26) + 548);
    R(3) = MGWMMO_DATA_0AE8;
    gm_set_u32(R(26) + MGWMMO_STATE, R(3));
    R(3) = R(31);
    BL(0x8086A224u, hle___ct__Q23EGG6EffectFv);
    NV_R(28, R(26) + 844);
    NV_R(30, D_80310ED8);
    gm_set_u32(R(31) + 276, R(29));
    R(3) = R(28);
    gm_set_u32(R(31) + 280, R(29));
    gm_set_u8(R(31) + 284, (uint8_t)R(29));
    gm_set_u8(R(31) + 285, (uint8_t)R(29));
    gm_set_u32(R(31) + 288, R(29));
    gm_set_u32(R(31) + 292, R(29));
    gm_set_u32(R(31) + 0, R(30));
    BL(0x8086A254u, hle___ct__Q23EGG6EffectFv);
    NV_R(27, R(26) + 1124);
    NV_R(31, D_80329A20);
    gm_set_u32(R(28) + 0, R(31));
    R(3) = R(27);
    BL(0x8086A26Cu, hle___ct__Q23EGG6EffectFv);
    NV_R(28, R(26) + 1420);
    gm_set_u32(R(27) + 276, R(29));
    R(3) = R(28);
    gm_set_u32(R(27) + 280, R(29));
    gm_set_u8(R(27) + 284, (uint8_t)R(29));
    gm_set_u8(R(27) + 285, (uint8_t)R(29));
    gm_set_u32(R(27) + 288, R(29));
    gm_set_u32(R(27) + 292, R(29));
    gm_set_u32(R(27) + 0, R(30));
    BL(0x8086A294u, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(28) + 0, R(31));
    R(11) = sp + 32;
    R(3) = R(26);
}

/* 0x8086A2C0: not read further (by use): no calls */
static void mgwmmo_6a2c0(GM_CTX) {
    R(0) = 0;
    R(5) = -1;
    R(4) = 9;
    gm_set_u32(R(3) + 0, R(5));
    gm_set_u32(R(3) + FB_PARAM, R(4));
    gm_set_u8(R(3) + FB_PROF_NAME, (uint8_t)R(0));
    gm_set_u8(R(3) + 9, (uint8_t)R(0));
    gm_set_u32(R(3) + 12, R(0));
}

/* 0x8086A2F0: not read further (by use): calls __dl__FPv */
static void mgwmmo_6a2f0(GM_CTX) {
    I2_FN(0x8086A2F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8086A318u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8086A330: daMiniGameWireMeshMgrObj_c::GetActorType (vtable 0x80970A98 + 0x58) */
static void mgwmmo_GetActorType(GM_CTX) {
    I2_FN(0x8086A330u);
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
            BL(0x8086A368u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8086A378u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x8086A3A0: daMiniGameWireMeshMgrObj_c::setEatMouth (vtable 0x80970A98 + 0x88) */
static void mgwmmo_setEatMouth(GM_CTX) {
    I2_FN(0x8086A3A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8086A3D4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8086A3E4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8086A400: daMiniGameWireMeshMgrObj_c::funsuiMoveX (vtable 0x80970A98 + 0xB8) */
static void mgwmmo_funsuiMoveX(GM_CTX) {
    I2_FN(0x8086A400u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8086A428u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8086A440: daMiniGameWireMeshMgrObj_c::poisonSplashEffect (vtable 0x80970A98 + 0xD0) */
static void mgwmmo_poisonSplashEffect(GM_CTX) {
    I2_FN(0x8086A440u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8086A468u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8086A480: daMiniGameWireMeshMgrObj_c::create (vtable 0x80970A98 + 0x8) */
static void mgwmmo_create(GM_CTX) {
    I2_FN(0x8086A480u);
    R(0) = 0;
    NV_R(29, R(3));
    gm_set_u8(R(3) + 468, (uint8_t)R(0));
    gm_set_u8(R(3) + 469, (uint8_t)R(0));
    gm_set_u8(R(3) + 470, (uint8_t)R(0));
    gm_set_u32(R(3) + 472, R(0));
    gm_set_u32(R(3) + 480, R(0));
    gm_set_u32(R(3) + 484, R(0));
    gm_set_u32(R(3) + 476, R(0));
    gm_set_u32(R(3) + 488, R(0));
    gm_set_u8(R(3) + 1696, (uint8_t)R(0));
    R(3) = 1000;
    BL(0x8086A4CCu, hle_fn_800B2ED0);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        if (CMPS(R(30), R(31)) >= 0) break;
        GM_LOOP();
        R(3) = 1000;
        BL(0x8086A4E0u, hle_fn_800B2ED0);
        NV_R(30, R(30) + 1);
    }
    R(3) = 6;
    BL(0x8086A4F4u, hle_fn_800B2ED0);
    gm_set_u32(R(29) + 464, R(3));
    BL(0x8086A4FCu, hle_getNumInGame__9daPyMng_cFv);
    gm_set_u32(R(29) + 528, R(3));
    BL(0x8086A504u, hle_fn_800B2ED0);
    gm_set_u32(R(29) + 520, R(3));
    R(4) = R(3);
    R(3) = R(29);
    BL(0x8086A514u, hle_fn_2_FE170);
    R(5) = 0;
    R(4) = 255;
    R(0) = 7;
    gm_set_u32(R(29) + 520, R(3));
    gm_set_u32(R(29) + 524, R(3));
    R(3) = 1;
    gm_set_u8(R(29) + 544, (uint8_t)R(5));
    gm_set_u8(R(29) + 1120, (uint8_t)R(5));
    gm_set_u8(R(29) + 1697, (uint8_t)R(5));
    gm_set_u8(R(29) + 1698, (uint8_t)R(4));
    gm_set_u32(R(29) + 532, R(5));
    gm_set_u32(R(29) + 536, R(5));
    gm_set_u32(R(29) + 540, R(0));
    gm_set_u32(R(29) + 1792, R(5));
    gm_set_u32(R(29) + 112, R(5));
    gm_set_u8(R(29) + 1796, (uint8_t)R(5));
    gm_set_u32(R(29) + 492, R(5));
    gm_set_u32(R(29) + 496, R(5));
    gm_set_u32(R(29) + 500, R(5));
    gm_set_u32(R(29) + 504, R(5));
    gm_set_u32(R(29) + 508, R(5));
    gm_set_u32(R(29) + 512, R(5));
    gm_set_u32(R(29) + 516, R(5));
}

/* 0x8086A590: daMiniGameWireMeshMgrObj_c::preExecute (vtable 0x80970A98 + 0x24) */
static void mgwmmo_preExecute(GM_CTX) {
    I2_FN(0x8086A590u);
    BL(0x8086A5A0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8086A5B4u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8086A5D0: daMiniGameWireMeshMgrObj_c::execute (vtable 0x80970A98 + 0x20) */
static void mgwmmo_execute(GM_CTX) {
    I2_FN(0x8086A5D0u);
    { uint32_t ea_ = R(3) + MGWMMO_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086A5ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8086A600: daMiniGameWireMeshMgrObj_c::setEatGlupDown (vtable 0x80970A98 + 0x90) */
static void mgwmmo_setEatGlupDown(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086A610: not read further (by use): no calls; fields + 464 */
static void mgwmmo_6a610(GM_CTX) {
    R(3) = gm_u32(R(3) + 464);
}

/* 0x8086A620: not read further (by use): no calls; fields + 112, + 1792 */
static void mgwmmo_6a620(GM_CTX) {
    R(0) = rotl32(R(5), 4) & 0xFFFFFFF0u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(7) = R(3) + R(0);
    gm_set_u32(R(7) + 116, R(5));
    gm_set_u32(R(7) + 120, R(6));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(7) + 128, R(4));
    }
    R(4) = gm_u32(R(7) + 120);
    R(0) = R(4) - 7;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(4) = gm_u32(R(3) + 112);
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 112, R(0));
        R(0) = gm_u32(R(7) + 120);
        if (CMPS(R(0), 8) == 0) {
            R(0) = 1;
            gm_set_u8(R(3) + 1796, (uint8_t)R(0));
        }
    }
    R(4) = gm_u32(R(3) + 1792);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1792, R(0));
}

/* 0x8086A680: not read further (by use): calls mgwm_69450, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, mgwmmo_6a9a0, mgwm_effect_9620, fn_8019BED0; fields + 112, + 472, + 476, + 480, + 484 */
static void mgwmmo_6a680(GM_CTX) {
    I2_FN(0x8086A680u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(5) = gm_u32(R(3) + 472);
    NV_R(30, rotl32(R(4), 4) & 0xFFFFFFF0u);
    NV_R(31, R(3) + R(30));
    NV_R(29, R(3));
    R(0) = R(5) + 1;
    gm_set_u32(R(3) + 472, R(0));
    R(0) = gm_u32(R(31) + 120);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    int skip_77 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 480);
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 480, R(0));
        skip_77 = 1;
    }
    if (!skip_77) {
        if (CMPS(R(0), 8) == 0) {
            R(4) = gm_u32(R(3) + 484);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 484, R(0));
            skip_77 = 1;
        }
        if (!skip_77) {
            R(4) = gm_u32(R(3) + 476);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 476, R(0));
        }
    }
    R(0) = 19;
    R(5) = R(29);
    R(6) = R(3) + R(30);
    R(7) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(4) = gm_u32(R(5) + 116);
        if (CMPS(R(4), -1) != 0) {
            R(0) = gm_u32(R(6) + 116);
            if (CMPS(R(4), R(0)) != 0) {
                R(0) = gm_u8(R(5) + 124);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = gm_u8(R(5) + 125);
                    if (CMPS(R(0), 0) != 0) {
                        R(4) = gm_u32(R(6) + 120);
                        R(0) = gm_u32(R(5) + 120);
                        if (CMPS(R(4), R(0)) == 0) {
                            NV_R(27, rotl32(R(7), 4) & 0xFFFFFFF0u);
                            R(4) = R(3) + R(30);
                            R(3) = R(3) + R(27);
                            NV_R(28, 1);
                            gm_set_u8(R(3) + 124, (uint8_t)R(28));
                            gm_set_u8(R(4) + 124, (uint8_t)R(28));
                            R(3) = gm_u32(R(3) + 128);
                            BL(0x8086A760u, hle_fn_2_FBCA0);
                            NV_R(30, R(29) + R(30));
                            R(3) = gm_u32(R(30) + 128);
                            BL(0x8086A76Cu, hle_fn_2_FBCA0);
                            R(4) = gm_u32(R(31) + 120);
                            cr_cmp_s(ctx, 0, (int32_t)R(4), 7);
                            int skip_80 = 0;
                            if (CR_BIT(ctx, 2)) {
                                R(3) = R(29) + R(27);
                                R(0) = gm_u32(R(3) + 120);
                                if (CMPS(R(0), 7) == 0) {
                                    R(4) = gm_u32(R(30) + 128);
                                    R(3) = 0x80430000u;
                                    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                                    R(3) = sp + 40;
                                    R(4) = R(4) + 172;
                                    BL(0x8086A7A0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                                    R(3) = R(30);
                                    R(5) = sp + 40;
                                    R(4) = 1518;
                                    R(6) = 0;
                                    BL(0x8086A7B4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                                    gm_set_u8(R(29) + 470, (uint8_t)R(28));
                                    skip_80 = 1;
                                }
                            }
                            if (!skip_80) {
                                if (CMPS(R(4), 8) == 0) {
                                    R(3) = R(29) + R(27);
                                    R(0) = gm_u32(R(3) + 120);
                                    if (CMPS(R(0), 8) == 0) {
                                        R(4) = gm_u32(R(30) + 128);
                                        R(3) = 0x80430000u;
                                        NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
                                        R(3) = sp + 32;
                                        R(4) = R(4) + 172;
                                        BL(0x8086A7ECu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                                        R(3) = R(28);
                                        R(5) = sp + 32;
                                        R(4) = 1519;
                                        R(6) = 0;
                                        BL(0x8086A800u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                                        R(0) = 1;
                                        gm_set_u8(R(29) + 470, (uint8_t)R(0));
                                        skip_80 = 1;
                                    }
                                }
                                if (!skip_80) {
                                    R(4) = gm_u32(R(30) + 128);
                                    R(3) = 0x80430000u;
                                    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
                                    R(3) = sp + 24;
                                    R(4) = R(4) + 172;
                                    BL(0x8086A824u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                                    R(3) = R(28);
                                    R(5) = sp + 24;
                                    R(4) = 1516;
                                    R(6) = 0;
                                    BL(0x8086A838u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                                    R(4) = gm_u32(R(31) + 120);
                                    R(3) = R(29);
                                    BL(0x8086A844u, hle_fn_2_FD1F0);
                                }
                            }
                            R(3) = gm_u32(R(29) + 112);
                            R(0) = gm_u32(R(29) + 476);
                            { uint32_t a_ = R(3); R(3) = 0x12u - a_; ctx->xer_ca = 0x12u >= a_; }
                            if (CMPS(R(3), R(0)) <= 0) {
                                R(0) = 1;
                                gm_set_u8(R(29) + 469, (uint8_t)R(0));
                            }
                            R(3) = 1;
                            R(11) = sp + 80;
                            return;
                        }
                    }
                }
            }
        }
        R(5) = R(5) + 16;
        R(7) = R(7) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(31) + 120);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    int skip_79 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 8) != 0) {
            R(3) = R(29) + R(30);
            R(5) = 0x80430000u;
            R(4) = gm_u32(R(3) + 128);
            R(3) = sp + 16;
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(4) + 172;
            BL(0x8086A8A4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = sp + 16;
            R(4) = 1515;
            R(6) = 0;
            BL(0x8086A8B8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            skip_79 = 1;
        }
    }
    if (!skip_79) {
        NV_R(30, R(3) + R(30));
        R(5) = 0x80430000u;
        R(4) = gm_u32(R(30) + 128);
        R(3) = sp + 8;
        NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(4) + 172;
        BL(0x8086A8D8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(28);
        R(5) = sp + 8;
        R(4) = 1517;
        R(6) = 0;
        BL(0x8086A8ECu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = gm_u32(R(30) + 128);
        R(4) = gm_u32(R(31) + 120);
        BL(0x8086A8F8u, hle_fn_2_FBE70);
        R(3) = gm_u32(R(29) + 480);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_76 = 0;
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 484);
            if (CMPS(R(0), 1) == 0) skip_76 = 1;
        }
        int skip_78 = 0;
        if (!skip_76) {
            if (CMPS(R(3), 1) != 0) {
                skip_78 = 1;
            }
            if (!skip_78) {
                R(0) = gm_u32(R(29) + 484);
                if (CMPS(R(0), 0) != 0) {
                    skip_78 = 1;
                }
            }
        }
        if (!skip_78) {
            R(3) = 0x80430000u;
            R(4) = 4;
            R(3) = gm_u32(R(3) - 23384);
            BL(0x8086A934u, fn_8019BED0);
            skip_79 = 1;
        }
        if (!skip_79) {
            if (CMPS(R(3), 1) == 0) {
                R(0) = gm_u32(R(29) + 484);
                if (CMPS(R(0), 1) == 0) {
                    R(3) = 0x80430000u;
                    R(4) = 5;
                    R(3) = gm_u32(R(3) - 23384);
                    BL(0x8086A95Cu, fn_8019BED0);
                }
            }
        }
    }
    R(3) = gm_u32(R(29) + 112);
    R(0) = gm_u32(R(29) + 476);
    { uint32_t a_ = R(3); R(3) = 0x12u - a_; ctx->xer_ca = 0x12u >= a_; }
    if (CMPS(R(3), R(0)) <= 0) {
        R(0) = 1;
        gm_set_u8(R(29) + 469, (uint8_t)R(0));
    }
    R(3) = 0;
    R(11) = sp + 80;
}

/* 0x8086A9A0: not read further (by use): no calls; fields + 488, + 492, + 496, + 500, + 504, + 508, + 512, + 516 */
static void mgwmmo_6a9a0(GM_CTX) {
    R(5) = gm_u32(R(3) + 488);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(5) + 1;
    gm_set_u32(R(3) + 488, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 2) == 0) {
            R(4) = gm_u32(R(3) + 496);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 496, R(0));
            return;
        }
        if (CMPS(R(4), 5) == 0) {
            R(4) = gm_u32(R(3) + 500);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 500, R(0));
            return;
        }
        if (CMPS(R(4), 6) == 0) {
            R(4) = gm_u32(R(3) + 516);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 516, R(0));
            return;
        }
        if (CMPS(R(4), 4) == 0) {
            R(4) = gm_u32(R(3) + 508);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 508, R(0));
            return;
        }
        if (CMPS(R(4), 1) == 0) {
            R(4) = gm_u32(R(3) + 512);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 512, R(0));
            return;
        }
        if (CMPS(R(4), 3) == 0) {
            R(4) = gm_u32(R(3) + 504);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 504, R(0));
            return;
        }
        return;
    }
    R(4) = gm_u32(R(3) + 492);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 492, R(0));
}

/* 0x8086AA60: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 520 */
static void mgwmmo_6aa60(GM_CTX) {
    I2_FN(0x8086AA60u);
    R(3) = gm_u32(R(3) + 520);
    BL(0x8086AA78u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = 69;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1076);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086AA9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = 70;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1076);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086AAB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8086AAD0: not read further (by use): calls copyExEffectParam__Q23mEf8effect_cFv, mgwmmo_6aa60, getPlayer__9daPyMng_cFi, fn_800B4C70, mgwmmo_6aba0; fields + 469, + 470, + 520, + 528 */
static void mgwmmo_6aad0(GM_CTX) {
    I2_FN(0x8086AAD0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 528);
    if (CMPS(R(0), 1) > 0) {
        R(0) = gm_u8(R(3) + 469);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 470);
            if (CMPS(R(0), 0) == 0) {
                if (CMPS(R(4), 0) == 0) {
                    R(0) = 1;
                    gm_set_u8(R(3) + 1697, (uint8_t)R(0));
                } else {
                    R(4) = 1;
                    R(0) = 255;
                    gm_set_u8(R(3) + 544, (uint8_t)R(4));
                    R(4) = 255;
                    R(5) = 255;
                    R(6) = 255;
                    gm_set_u8(R(3) + 1698, (uint8_t)R(0));
                    R(7) = 255;
                    R(8) = 3;
                    { uint32_t ea_ = R(3) + 548; R(12) = ld32(base, ea_); R(3) = ea_; }
                    R(12) = gm_u32(R(12) + 88);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8086AB50u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = R(31) + 548;
                    BL(0x8086AB58u, copyExEffectParam__Q23mEf8effect_cFv_8016CFD0);
                    R(3) = R(31);
                    BL(0x8086AB60u, hle_fn_2_FD2B0);
                    R(3) = gm_u32(R(31) + 520);
                    BL(0x8086AB68u, hle_getPlayer__9daPyMng_cFi);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = gm_u32(R(3) + 5332);
                        BL(0x8086AB78u, hle_fn_800B4C70);
                        R(3) = R(31);
                        BL(0x8086AB80u, hle_fn_2_FD3F0);
                    }
                }
            }
        }
    }
}

/* 0x8086ABA0: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_800B4CA0; fields + 520, + 1420 */
static void mgwmmo_6aba0(GM_CTX) {
    I2_FN(0x8086ABA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 520);
    BL(0x8086ABBCu, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = -1;
    gm_set_u32(sp + 12, R(0));
    gm_set_u32(sp + 8, R(0));
    R(0) = gm_u32(R(3) + 5332);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_81 = 0;
    int skip_82 = 0;
    int skip_83 = 0;
    int skip_84 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_81 = 1;
        }
        if (!skip_81) {
            if (CMPS(R(0), 2) == 0) {
                skip_82 = 1;
            }
            if (!skip_82) {
                if (CMPS(R(0), 3) == 0) {
                    skip_83 = 1;
                }
                if (!skip_83) {
                    skip_84 = 1;
                }
            }
        }
    }
    if (!skip_84) {
        if (!skip_83) {
            if (!skip_82) {
                if (!skip_81) {
                    R(5) = 255;
                    R(3) = 0;
                    R(4) = 171;
                    R(0) = 27;
                    gm_set_u8(sp + 12, (uint8_t)R(5));
                    gm_set_u8(sp + 13, (uint8_t)R(4));
                    gm_set_u8(sp + 14, (uint8_t)R(3));
                    gm_set_u8(sp + 15, (uint8_t)R(5));
                    gm_set_u8(sp + 8, (uint8_t)R(5));
                    gm_set_u8(sp + 9, (uint8_t)R(0));
                    gm_set_u8(sp + 10, (uint8_t)R(3));
                    gm_set_u8(sp + 11, (uint8_t)R(5));
                    skip_84 = 1;
                }
                if (!skip_84) {
                    R(4) = 255;
                    R(3) = 0;
                    R(5) = 102;
                    R(0) = 21;
                    gm_set_u8(sp + 12, (uint8_t)R(5));
                    gm_set_u8(sp + 13, (uint8_t)R(4));
                    gm_set_u8(sp + 14, (uint8_t)R(3));
                    gm_set_u8(sp + 15, (uint8_t)R(4));
                    gm_set_u8(sp + 8, (uint8_t)R(3));
                    gm_set_u8(sp + 9, (uint8_t)R(4));
                    gm_set_u8(sp + 10, (uint8_t)R(0));
                    gm_set_u8(sp + 11, (uint8_t)R(4));
                    skip_84 = 1;
                }
            }
            if (!skip_84) {
                R(3) = 255;
                R(4) = 0;
                R(0) = 108;
                gm_set_u8(sp + 12, (uint8_t)R(4));
                gm_set_u8(sp + 13, (uint8_t)R(3));
                gm_set_u8(sp + 14, (uint8_t)R(3));
                gm_set_u8(sp + 15, (uint8_t)R(3));
                gm_set_u8(sp + 8, (uint8_t)R(4));
                gm_set_u8(sp + 9, (uint8_t)R(0));
                gm_set_u8(sp + 10, (uint8_t)R(3));
                gm_set_u8(sp + 11, (uint8_t)R(3));
                skip_84 = 1;
            }
        }
        if (!skip_84) {
            R(5) = 255;
            R(4) = 68;
            R(3) = 192;
            R(0) = 0;
            gm_set_u8(sp + 12, (uint8_t)R(5));
            gm_set_u8(sp + 13, (uint8_t)R(5));
            gm_set_u8(sp + 14, (uint8_t)R(4));
            gm_set_u8(sp + 15, (uint8_t)R(5));
            gm_set_u8(sp + 8, (uint8_t)R(5));
            gm_set_u8(sp + 9, (uint8_t)R(3));
            gm_set_u8(sp + 10, (uint8_t)R(0));
            gm_set_u8(sp + 11, (uint8_t)R(5));
        }
    }
    R(3) = sp + 16;
    BL(0x8086ACC8u, hle_fn_800B4CA0);
    R(3) = 0x80940000u;
    LFS(0, F_0_9A98);
    R(3) = R(31) + 1420;
    STFS(sp + 24, 0);
    R(4) = MGWMMO_DATA_0978;
    R(6) = sp + 16;
    R(5) = 0;
    R(12) = gm_u32(R(31) + 1420);
    R(7) = 0;
    R(8) = 0;
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086AD00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1420);
    R(3) = R(31) + 1420;
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(12) = gm_u32(R(12) + 92);
    R(6) = 0;
    R(7) = 3;
    ctx->ctr = R(12);
    { ctx->lr = 0x8086AD24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1420);
    R(3) = R(31) + 1420;
    R(4) = gm_u8(sp + 15);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 96);
    R(7) = 3;
    R(5) = gm_u8(sp + 11);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086AD48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1420);
    R(3) = R(31) + 1420;
    R(12) = gm_u32(R(12) + 148);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086AD5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8086AD70: not read further (by use): calls copyExEffectParam__Q23mEf8effect_cFv; fields + 469, + 470, + 528, + 544, + 548, + 1697, + 1698 */
static void mgwmmo_6ad70(GM_CTX) {
    I2_FN(0x8086AD70u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 528);
    if (CMPS(R(0), 1) > 0) {
        R(0) = gm_u8(R(3) + 469);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 470);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u8(R(3) + 544);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u8(R(3) + 1697);
                    if (CMPS(R(0), 0) != 0) {
                        R(4) = gm_u8(R(3) + 1698);
                        R(0) = R(4) - 25;
                        gm_set_u8(R(3) + 1698, (uint8_t)R(0));
                        R(0) = R(0) & 0xFFu;
                        if (CMPU(R(0), 0x5u) <= 0) {
                            R(0) = 0;
                            gm_set_u8(R(3) + 1698, (uint8_t)R(0));
                            gm_set_u8(R(3) + 1697, (uint8_t)R(0));
                            gm_set_u8(R(3) + 544, (uint8_t)R(0));
                            gm_set_u8(R(3) + 1120, (uint8_t)R(0));
                        }
                        R(12) = gm_u32(R(3) + 548);
                        R(4) = 255;
                        R(7) = gm_u8(R(3) + 1698);
                        R(5) = 255;
                        R(12) = gm_u32(R(12) + 88);
                        R(6) = 255;
                        R(8) = 3;
                        ctx->ctr = R(12);
                        R(3) = R(3) + 548;
                        { ctx->lr = 0x8086AE14u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = R(31) + 548;
                        BL(0x8086AE1Cu, copyExEffectParam__Q23mEf8effect_cFv_8016CFD0);
                    }
                }
            }
        }
    }
}

/* 0x8086AE30: not read further (by use): calls fn_800B30C0, getDispCenterY__8dGameComFv; fields + 1124, + 1696 */
static void mgwmmo_6ae30(GM_CTX) {
    I2_FN(0x8086AE30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1696);
    if (CMPS(R(0), 0) != 0) {
        BL(0x8086AE54u, hle_fn_800B30C0);
        STFS(sp + 8, 1);
        BL(0x8086AE5Cu, hle_getDispCenterY__8dGameComFv);
        R(3) = 0x80940000u;
        LFS(0, F_5500_9A9C);
        R(3) = R(31) + 1124;
        STFS(sp + 12, 1);
        R(4) = MGWMMO_DATA_0988;
        R(6) = sp + 8;
        R(5) = 0;
        STFS(sp + 16, 0);
        R(7) = 0;
        R(8) = 0;
        R(12) = gm_u32(R(31) + 1124);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086AE98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8086AEB0: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_80056E30, fn_8016F130; fields + 469, + 470, + 520, + 528, + 544, + 548, + 844, + 1120 */
static void mgwmmo_6aeb0(GM_CTX) {
    I2_FN(0x8086AEB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, MGWMMO_RO_9A98);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 528);
    if (CMPS(R(0), 1) <= 0) {
        return;
    }
    R(0) = gm_u8(R(3) + 544);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    R(0) = gm_u8(R(3) + 469);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = gm_u8(R(3) + 470);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(3) = gm_u32(R(3) + 520);
    BL(0x8086AF1Cu, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = -1;
    gm_set_u32(sp + 12, R(0));
    gm_set_u32(sp + 8, R(0));
    R(0) = gm_u32(R(3) + 5332);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_87 = 0;
    int skip_88 = 0;
    int skip_89 = 0;
    int skip_90 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_87 = 1;
        }
        if (!skip_87) {
            if (CMPS(R(0), 2) == 0) {
                skip_88 = 1;
            }
            if (!skip_88) {
                if (CMPS(R(0), 3) == 0) {
                    skip_89 = 1;
                }
                if (!skip_89) {
                    skip_90 = 1;
                }
            }
        }
    }
    if (!skip_90) {
        if (!skip_89) {
            if (!skip_88) {
                if (!skip_87) {
                    R(5) = 255;
                    R(3) = 0;
                    R(4) = 171;
                    R(0) = 27;
                    gm_set_u8(sp + 12, (uint8_t)R(5));
                    gm_set_u8(sp + 13, (uint8_t)R(4));
                    gm_set_u8(sp + 14, (uint8_t)R(3));
                    gm_set_u8(sp + 15, (uint8_t)R(5));
                    gm_set_u8(sp + 8, (uint8_t)R(5));
                    gm_set_u8(sp + 9, (uint8_t)R(0));
                    gm_set_u8(sp + 10, (uint8_t)R(3));
                    gm_set_u8(sp + 11, (uint8_t)R(5));
                    skip_90 = 1;
                }
                if (!skip_90) {
                    R(4) = 255;
                    R(3) = 0;
                    R(5) = 102;
                    R(0) = 21;
                    gm_set_u8(sp + 12, (uint8_t)R(5));
                    gm_set_u8(sp + 13, (uint8_t)R(4));
                    gm_set_u8(sp + 14, (uint8_t)R(3));
                    gm_set_u8(sp + 15, (uint8_t)R(4));
                    gm_set_u8(sp + 8, (uint8_t)R(3));
                    gm_set_u8(sp + 9, (uint8_t)R(4));
                    gm_set_u8(sp + 10, (uint8_t)R(0));
                    gm_set_u8(sp + 11, (uint8_t)R(4));
                    skip_90 = 1;
                }
            }
            if (!skip_90) {
                R(3) = 255;
                R(4) = 0;
                R(0) = 108;
                gm_set_u8(sp + 12, (uint8_t)R(4));
                gm_set_u8(sp + 13, (uint8_t)R(3));
                gm_set_u8(sp + 14, (uint8_t)R(3));
                gm_set_u8(sp + 15, (uint8_t)R(3));
                gm_set_u8(sp + 8, (uint8_t)R(4));
                gm_set_u8(sp + 9, (uint8_t)R(0));
                gm_set_u8(sp + 10, (uint8_t)R(3));
                gm_set_u8(sp + 11, (uint8_t)R(3));
                skip_90 = 1;
            }
        }
        if (!skip_90) {
            R(5) = 255;
            R(4) = 68;
            R(3) = 192;
            R(0) = 0;
            gm_set_u8(sp + 12, (uint8_t)R(5));
            gm_set_u8(sp + 13, (uint8_t)R(5));
            gm_set_u8(sp + 14, (uint8_t)R(4));
            gm_set_u8(sp + 15, (uint8_t)R(5));
            gm_set_u8(sp + 8, (uint8_t)R(5));
            gm_set_u8(sp + 9, (uint8_t)R(3));
            gm_set_u8(sp + 10, (uint8_t)R(0));
            gm_set_u8(sp + 11, (uint8_t)R(5));
        }
    }
    R(3) = R(30);
    BL(0x8086B02Cu, hle_fn_80056E30);
    R(12) = gm_u32(R(3) + 0);
    R(4) = sp + 56;
    R(5) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086B044u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = sp + 56;
    R(4) = sp + 16;
    BL(0x8086B050u, hle_fn_8016F130);
    LFS(2, sp + 16);
    LFS(1, sp + 20);
    LFS(0, R(31) + 4);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = gm_u32(R(30) + 5332);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_85 = 0;
    if (!CR_BIT(ctx, 0)) {
        if (CMPS(R(0), 1) <= 0) skip_85 = 1;
    }
    int skip_91 = 0;
    int skip_92 = 0;
    if (!skip_85) {
        if (CMPS(R(0), 2) < 0) {
            skip_92 = 1;
        }
        if (!skip_92) {
            if (CMPS(R(0), 3) <= 0) {
                skip_91 = 1;
            }
            if (!skip_91) {
                skip_92 = 1;
            }
        }
    }
    if (!skip_92) {
        if (!skip_91) {
            LFS(31, R(31) + 8);
            LFS(30, R(31) + 12);
            skip_92 = 1;
        }
        if (!skip_92) {
            LFS(31, R(31) + 16);
            FU(30) = FU(31);
        }
    }
    R(0) = gm_u32(R(30) + 4240);
    if (CMPS(R(0), 3) == 0) {
        LFS(0, R(31) + 20);
        FS(31, F(31) - F(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_86 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 3) != 0) skip_86 = 1;
    }
    if (!skip_86) {
        LFS(0, sp + 32);
        LFS(1, R(31) + 24);
        FS(0, F(0) + F(31));
        STFS(sp + 40, 1);
        STFS(sp + 44, 1);
        STFS(sp + 48, 1);
        STFS(sp + 32, 0);
    } else {
        LFS(0, sp + 32);
        LFS(1, R(31) + 28);
        FS(0, F(0) + F(30));
        STFS(sp + 40, 1);
        STFS(sp + 44, 1);
        STFS(sp + 48, 1);
        STFS(sp + 32, 0);
    }
    R(12) = gm_u32(R(29) + 548);
    R(3) = R(29) + 548;
    R(6) = sp + 28;
    R(12) = gm_u32(R(12) + 160);
    R(4) = MGWMMO_DATA_099C;
    R(8) = sp + 40;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x8086B130u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 548);
    R(3) = R(29) + 548;
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(12) = gm_u32(R(12) + 92);
    R(6) = 0;
    R(7) = 3;
    ctx->ctr = R(12);
    { ctx->lr = 0x8086B154u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 548);
    R(3) = R(29) + 548;
    R(4) = gm_u8(sp + 15);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 96);
    R(7) = 3;
    R(5) = gm_u8(sp + 11);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086B178u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(29) + 1120);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(29) + 844);
        R(3) = R(29) + 844;
        R(6) = sp + 28;
        R(12) = gm_u32(R(12) + 160);
        R(4) = MGWMMO_DATA_09B0;
        R(8) = sp + 40;
        R(5) = 0;
        R(7) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x8086B1B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 844);
        R(3) = R(29) + 844;
        R(4) = sp + 12;
        R(5) = sp + 8;
        R(12) = gm_u32(R(12) + 92);
        R(6) = 0;
        R(7) = 3;
        ctx->ctr = R(12);
        { ctx->lr = 0x8086B1D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 844);
        R(3) = R(29) + 844;
        R(4) = gm_u8(sp + 15);
        R(6) = 0;
        R(12) = gm_u32(R(12) + 96);
        R(7) = 3;
        R(5) = gm_u8(sp + 11);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086B1F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 844);
        R(3) = R(29) + 844;
        R(12) = gm_u32(R(12) + 148);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086B20Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 1;
        gm_set_u8(R(29) + 1120, (uint8_t)R(0));
    }
}

/* 0x8086B240: not read further (by use): calls getSaveGame__10dSaveMng_cFSc, fn_800CE330; fields + 488, + 492 */
static void mgwmmo_6b240(GM_CTX) {
    I2_FN(0x8086B240u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    NV_R(27, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    R(4) = -1;
    BL(0x8086B268u, hle_getSaveGame__10dSaveMng_cFSc);
    R(0) = gm_u32(R(27) + 488);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) > 0) {
        NV_R(29, 0);
        for (;;) {
            NV_R(31, R(30) + R(29));
            NV_R(28, 0);
            for (;;) {
                R(0) = gm_u32(R(27) + 492);
                if (CMPS(R(28), R(0)) >= 0) break;
                GM_LOOP();
                R(5) = gm_u8(R(31) + 9);
                R(3) = R(30);
                R(4) = R(29);
                R(0) = R(5) + 1;
                R(5) = (int8_t)R(0);
                BL(0x8086B2A0u, hle_fn_800CE330);
                NV_R(28, R(28) + 1);
            }
            NV_R(29, R(29) + 1);
            NV_R(27, R(27) + 4);
            if (CMPS(R(29), 7) >= 0) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 32;
}

/* 0x8086B2E0: not read further (by use): no calls; fields + 536 */
static void mgwmmo_6b2e0(GM_CTX) {
    R(5) = gm_u32(R(3) + 536);
    R(4) = 0x80430000u;
    R(6) = 0;
    R(5) = R(5) - 1;
    gm_set_u32(R(3) + 536, R(5));
    R(4) = gm_u32(R(4) - 24752);
    R(4) = gm_u32(R(4) + 4);
    R(4) = gm_u32(R(4) + 28);
    R(0) = R(4) & 0x800u;
    R(0) = (rotl32(R(4), 0) & 0x100u) | (R(0) & ~0x100u);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 0) <= 0) {
            R(0) = 0;
            gm_set_u32(R(3) + 536, R(0));
            R(6) = 1;
        }
    }
    R(3) = R(6);
}

/* 0x8086B330: not read further (by use): no calls */
static void mgwmmo_6b330(GM_CTX) {
    gm_set_u32(R(3) + 536, R(4));
}

/* 0x8086B340: daMiniGameWireMeshMgrObj_c::initializeState_Ready (its StateID's, sinit) */
static void mgwmmo_initializeState_Ready(GM_CTX) {
    I2_FN(0x8086B340u);
    R(0) = 0;
    gm_set_u8(R(3) + 468, (uint8_t)R(0));
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25452);
    BL(0x8086B360u, hle_demoControlAllPlayers__7WLClassFv);
    R(3) = 0x80430000u;
    R(0) = 1;
    R(3) = gm_u32(R(3) - 24616);
    gm_set_u8(R(3) + 29, (uint8_t)R(0));
}

/* 0x8086B380: daMiniGameWireMeshMgrObj_c::executeState_Ready (its StateID's, sinit) */
static void mgwmmo_executeState_Ready(GM_CTX) {
    R(0) = gm_u32(R(3) + 1792);
    if (CMPS(R(0), 18) != 0) return;
    { uint32_t ea_ = R(3) + MGWMMO_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MGWMMO_SID_SHOWRULE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086B3A4: (empty; no StateID or vtable here refers to it) (by use) */
static void mgwmmo_noop_6b3a4(GM_CTX) {
    return;
}

/* 0x8086B3B0: daMiniGameWireMeshMgrObj_c::removeCc (vtable 0x80970A98 + 0x98) */
static void mgwmmo_removeCc(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086B3C0: daMiniGameWireMeshMgrObj_c::finalizeState_Ready (its StateID's, sinit) */
static void mgwmmo_finalizeState_Ready(GM_CTX) {
    return;
}

/* 0x8086B3D0: daMiniGameWireMeshMgrObj_c::initializeState_ShowRule (its StateID's, sinit) */
static void mgwmmo_initializeState_ShowRule(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 532, R(0));
    gm_set_u32(R(3) + 540, R(0));
}

/* 0x8086B3E0: daMiniGameWireMeshMgrObj_c::executeState_ShowRule (its StateID's, sinit) */
static void mgwmmo_executeState_ShowRule(GM_CTX) {
    I2_FN(0x8086B3E0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 540);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = gm_u32(R(3) + 532);
            { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 532, R(0));
            if (CR_BIT(ctx, 1)) {
                return;
            }
            BL(0x8086B490u, hle_fn_800B4B70);
            R(3) = 0;
            R(0) = 2;
            gm_set_u32(R(31) + 532, R(3));
            gm_set_u32(R(31) + 540, R(0));
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            BL(0x8086B4A8u, hle_fn_800B4B40);
            if (CMPS(R(3), 0) != 0) {
                return;
            }
            R(0) = gm_u8(R(31) + 1796);
            if (CMPS(R(0), 0) != 0) {
                BL(0x8086B4C0u, hle_fn_800B4AA0);
            } else {
                BL(0x8086B4C8u, hle_fn_800B4A70);
            }
            R(3) = 0x80430000u;
            R(4) = 2;
            R(3) = gm_u32(R(3) - 23384);
            BL(0x8086B4D8u, fn_8019BED0);
            R(3) = 0x80430000u;
            R(4) = 1500;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x8086B4ECu, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(3) = R(31);
            R(4) = 45;
            BL(0x8086B4F8u, hle_fn_2_FDB80);
            R(3) = 540;
            R(0) = 3;
            gm_set_u32(R(31) + 532, R(3));
            gm_set_u32(R(31) + 540, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(4) = gm_u32(R(3) + 532);
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 532, R(0));
            BL(0x8086B51Cu, hle_fn_2_FDB30);
            R(0) = gm_u32(R(31) + 532);
            R(4) = (uint32_t)-(int32_t)R(3);
            R(3) = R(4) | R(3);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(0) = rotl32(R(3), 1) & 0x1u;
            if (CR_BIT(ctx, 1)) {
                if (CMPS(R(0), 0) == 0) {
                    return;
                }
            }
            if (CMPS(R(0), 0) != 0) {
                R(3) = 0x80430000u;
                R(4) = 1498;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x8086B558u, hle_startSystemSe__11SndAudioMgrFUiUl);
            } else {
                R(3) = 0x80430000u;
                R(4) = 1499;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x8086B570u, hle_startSystemSe__11SndAudioMgrFUiUl);
            }
            BL(0x8086B574u, hle_fn_800B4BA0);
            R(3) = 0;
            R(0) = 4;
            gm_set_u32(R(31) + 532, R(3));
            gm_set_u32(R(31) + 540, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            BL(0x8086B58Cu, hle_fn_800B4B40);
            if (CMPS(R(3), 0) != 0) {
                return;
            }
            R(0) = gm_u32(R(31) + 528);
            if (CMPS(R(0), 1) > 0) {
                R(3) = gm_u32(R(31) + 520);
                BL(0x8086B5A8u, hle_getPlayer__9daPyMng_cFi);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(3) + 5332);
                    BL(0x8086B5B8u, hle_fn_800B4C30);
                }
            }
            R(0) = 5;
            gm_set_u32(R(31) + 540, R(0));
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            { uint32_t ea_ = R(3) + 404; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = MGWMMO_SID_PLAY;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8086B5DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 6;
            gm_set_u32(R(31) + 540, R(0));
            return;
        }
        return;
    }
    R(4) = gm_u32(R(3) + 532);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 532, R(0));
    if (CR_BIT(ctx, 1)) {
        return;
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23488);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086B454u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    BL(0x8086B468u, hle_fn_800B4A40);
    R(3) = 150;
    R(0) = 1;
    gm_set_u32(R(31) + 532, R(3));
    gm_set_u32(R(31) + 540, R(0));
}

/* 0x8086B600: daMiniGameWireMeshMgrObj_c::finalizeState_ShowRule (its StateID's, sinit) */
static void mgwmmo_finalizeState_ShowRule(GM_CTX) {
    return;
}

/* 0x8086B610: daMiniGameWireMeshMgrObj_c::initializeState_Play (its StateID's, sinit) */
static void mgwmmo_initializeState_Play(GM_CTX) {
    I2_FN(0x8086B610u);
    R(4) = 0x80940000u;
    R(7) = 0x80430000u;
    R(0) = 11;
    LFS(0, F_0_9A98);
    R(6) = 0x80430000u;
    NV_R(31, R(3));
    R(5) = gm_u32(DBG_C_M_BG_P);
    R(4) = R(5) + 0x90000u;
    R(5) = 1;
    gm_set_u8(R(4) + 276, (uint8_t)R(0));
    R(4) = 1501;
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    STFS(R(3) + 272, 0);
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    BL(0x8086B660u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(0) = 1;
    gm_set_u8(R(31) + 468, (uint8_t)R(0));
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 25452);
    BL(0x8086B678u, hle_disableDemoControl__7WLClassFb);
    R(3) = 0x80430000u;
    R(4) = 3;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x8086B688u, fn_8019BED0);
    R(3) = R(31);
    R(4) = 1;
    BL(0x8086B694u, hle_fn_2_FD320);
}

/* 0x8086B6B0: daMiniGameWireMeshMgrObj_c::executeState_Play (its StateID's, sinit) */
static void mgwmmo_executeState_Play(GM_CTX) {
    I2_FN(0x8086B6B0u);
    gptr sp = gm_frame_sp;
    R(5) = MGWMMO_RO_9A98;
    LFS(3, R(5) + 36);
    NV_R(31, 0x80430000u);
    FU(4) = FU(3);
    LFS(1, R(5) + 28);
    LFS(2, R(5) + 32);
    NV_R(28, R(3));
    R(4) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(4) + 0x90000u;
    LFS(0, R(3) + 272);
    R(3) = sp + 8;
    STFS(sp + 8, 0);
    BL(0x8086B704u, hle_fn_8015F140);
    R(4) = gm_u32(R(31) - 25136);
    R(3) = R(28);
    LFS(0, sp + 8);
    R(4) = R(4) + 0x90000u;
    STFS(R(4) + 272, 0);
    BL(0x8086B71Cu, hle_fn_2_FD700);
    R(3) = R(28);
    BL(0x8086B724u, hle_fn_2_FD5C0);
    R(3) = R(28);
    BL(0x8086B72Cu, hle_fn_2_FD680);
    R(3) = R(28);
    BL(0x8086B734u, hle_fn_2_FE1F0);
    R(0) = gm_u8(R(28) + 469);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_93 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 470);
        if (CMPS(R(0), 0) == 0) skip_93 = 1;
    }
    if (!skip_93) {
        R(12) = gm_u32(R(28) + 404);
        R(3) = R(28) + 404;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MGWMMO_SID_ALLTURNUP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8086B768u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(28, 0);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(3) = R(28);
        BL(0x8086B778u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 73;
            BL(0x8086B78Cu, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                NV_R(30, gm_u32(R(31) - 25248));
                R(3) = sp + 16;
                R(4) = R(29) + 172;
                BL(0x8086B7A4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 16;
                R(4) = 1513;
                R(6) = 0;
                BL(0x8086B7B8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8086B7F0: daMiniGameWireMeshMgrObj_c::finalizeState_Play (its StateID's, sinit) */
static void mgwmmo_finalizeState_Play(GM_CTX) {
    return;
}

/* 0x8086B800: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 469, + 470, + 520, + 524, + 528 */
static void mgwmmo_6b800(GM_CTX) {
    I2_FN(0x8086B800u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 528);
    if (CMPS(R(0), 1) > 0) {
        R(0) = gm_u8(R(3) + 469);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 470);
            if (CMPS(R(0), 0) == 0) {
                R(4) = gm_u32(R(3) + 524);
                R(0) = gm_u32(R(3) + 520);
                if (CMPS(R(4), R(0)) != 0) {
                    gm_set_u32(R(3) + 520, R(4));
                }
                NV_R(31, 0);
                for (;;) {
                    R(3) = gm_u32(R(30) + 520);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 520, R(0));
                    if (CMPS(R(0), 4) >= 0) {
                        gm_set_u32(R(30) + 520, R(31));
                    }
                    R(3) = gm_u32(R(30) + 520);
                    BL(0x8086B874u, hle_getPlayer__9daPyMng_cFi);
                    if (CMPS(R(3), 0) != 0) break;
                    GM_LOOP();
                }
                R(0) = gm_u32(R(30) + 520);
                gm_set_u32(R(30) + 524, R(0));
            }
        }
    }
}

/* 0x8086B8A0: not read further (by use): calls mgwmmo_6aa60, getPlayer__9daPyMng_cFi, fn_800B4C70, mgwmmo_6aba0; fields + 469, + 470, + 520, + 528 */
static void mgwmmo_6b8a0(GM_CTX) {
    I2_FN(0x8086B8A0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 528);
    if (CMPS(R(0), 1) > 0) {
        R(0) = gm_u8(R(3) + 469);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 470);
            if (CMPS(R(0), 0) == 0) {
                gm_set_u32(R(3) + 520, R(4));
                BL(0x8086B8E0u, hle_fn_2_FD2B0);
                R(3) = gm_u32(R(31) + 520);
                BL(0x8086B8E8u, hle_getPlayer__9daPyMng_cFi);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(3) + 5332);
                    BL(0x8086B8F8u, hle_fn_800B4C70);
                    R(3) = R(31);
                    BL(0x8086B900u, hle_fn_2_FD3F0);
                }
            }
        }
    }
}

/* 0x8086B920: not read further (by use): calls getPlayer__9daPyMng_cFi */
static void mgwmmo_6b920(GM_CTX) {
    I2_FN(0x8086B920u);
    NV_R(31, -1);
    NV_R(30, R(4));
    for (;;) {
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
        R(3) = R(30);
        BL(0x8086B948u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8086B960u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(31, gm_u8(R(3) + 0));
            NV_R(31, (int8_t)R(31));
            break;
        }
        NV_R(30, R(30) + 1);
    }
    R(3) = R(31);
}

/* 0x8086B9A0: not read further (by use): calls getPlayer__9daPyMng_cFi, testFlag__10daPlBase_cFi, fn_80054220, mgwmmo_6b8a0; fields + 520, + 544, + 1697 */
static void mgwmmo_6b9a0(GM_CTX) {
    I2_FN(0x8086B9A0u);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(30);
        BL(0x8086B9C8u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 35;
            BL(0x8086B9DCu, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x8086B9F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = gm_u8(R(3) + 0);
                R(0) = gm_u32(R(29) + 520);
                R(3) = (int8_t)R(3);
                if (CMPS(R(0), R(3)) == 0) {
                    R(0) = gm_u8(R(29) + 544);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u8(R(29) + 1697);
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = R(31);
                            BL(0x8086BA2Cu, hle_fn_80054220);
                            R(12) = gm_u32(R(3) + 96);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8086BA3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = gm_u8(R(3) + 0);
                            R(3) = R(29);
                            R(4) = (int8_t)R(0);
                            BL(0x8086BA4Cu, hle_fn_2_FE0F0);
                        }
                    }
                }
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8086BA80: daMiniGameWireMeshMgrObj_c::initializeState_AllTurnUp (its StateID's, sinit) */
static void mgwmmo_initializeState_AllTurnUp(GM_CTX) {
    I2_FN(0x8086BA80u);
    R(4) = 0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 470);
    gm_set_u8(R(3) + 468, (uint8_t)R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(3) + 540, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = 6;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x8086BABCu, fn_8019BED0);
        R(0) = 150;
        gm_set_u32(R(31) + 532, R(0));
    } else {
        R(0) = 60;
        gm_set_u32(R(3) + 532, R(0));
    }
    R(0) = gm_u32(R(31) + 528);
    if (CMPS(R(0), 1) > 0) {
        BL(0x8086BAE0u, hle_fn_800B4C00);
    }
    NV_R(31, 0x80430000u);
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    BL(0x8086BAECu, hle_demoControlAllPlayers__7WLClassFv);
    R(3) = gm_u32(R(31) - 25452);
    R(0) = 1;
    gm_set_u32(R(3) + 148, R(0));
}

/* 0x8086BB10: daMiniGameWireMeshMgrObj_c::executeState_AllTurnUp (its StateID's, sinit) */
static void mgwmmo_executeState_AllTurnUp(GM_CTX) {
    I2_FN(0x8086BB10u);
    NV_R(31, R(3));
    BL(0x8086BB30u, hle_fn_2_FD680);
    R(0) = gm_u32(R(31) + 540);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(0) = gm_u8(R(31) + 470);
            R(3) = gm_u32(R(31) + 532);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 532, R(0));
            int skip_95 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(4) = 1887;
                R(3) = gm_u32(R(3) - 23416);
                BL(0x8086BCACu, CheckIfPlayingSound_80196600);
                if (CMPS(R(3), 0) == 0) skip_95 = 1;
            }
            if (!skip_95) {
                R(0) = gm_u8(R(31) + 469);
                if (CMPS(R(0), 0) == 0) {
                    return;
                }
                R(3) = 0x80430000u;
                R(4) = 1888;
                R(3) = gm_u32(R(3) - 23416);
                BL(0x8086BCD0u, CheckIfPlayingSound_80196600);
                if (CMPS(R(3), 0) != 0) {
                    return;
                }
            }
            NV_R(30, 0x80430000u);
            R(4) = 1520;
            R(3) = gm_u32(SND_AUDIO_MGR_P);
            R(5) = 1;
            BL(0x8086BCECu, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(0) = gm_u8(R(31) + 469);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(30) - 23416);
                R(4) = 1534;
                R(5) = 1;
                BL(0x8086BD08u, hle_startSystemSe__11SndAudioMgrFUiUl);
            }
            NV_R(30, R(31));
            NV_R(29, 0);
            for (;;) {
                R(0) = gm_u8(R(30) + 125);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = gm_u32(R(30) + 128);
                    BL(0x8086BD24u, hle_fn_2_FBC80);
                }
                NV_R(29, R(29) + 1);
                NV_R(30, R(30) + 16);
                if (CMPS(R(29), 18) >= 0) break;
                GM_LOOP();
            }
            R(3) = 2;
            R(0) = 0;
            gm_set_u32(R(31) + 540, R(3));
            gm_set_u32(R(31) + 532, R(0));
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u32(R(31) + 532);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(31) + 532, R(0));
            if (CR_BIT(ctx, 1)) {
                return;
            }
            R(0) = 2;
            R(3) = R(31);
            R(4) = 0;
            R(5) = 0;
            ctx->ctr = R(0);
            for (;;) {
                R(0) = gm_u8(R(3) + 125);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(4) + 1;
                }
                R(0) = gm_u8(R(3) + 141);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(4) + 1;
                }
                R(0) = gm_u8(R(3) + 157);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(4) + 1;
                }
                R(0) = gm_u8(R(3) + 173);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(4) + 1;
                }
                R(0) = gm_u8(R(3) + 189);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(4) + 1;
                }
                R(0) = gm_u8(R(3) + 205);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(4) + 1;
                }
                R(0) = gm_u8(R(3) + 221);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(4) + 1;
                }
                R(0) = gm_u8(R(3) + 237);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(4) + 1;
                }
                R(0) = gm_u8(R(3) + 253);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(4) + 1;
                }
                R(3) = R(3) + 144;
                R(5) = R(5) + 8;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
            if (CMPS(R(4), 18) != 0) {
                return;
            }
            R(3) = 0x80430000u;
            R(4) = 1521;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x8086BE28u, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(3) = 3;
            R(0) = 70;
            gm_set_u32(R(31) + 540, R(3));
            gm_set_u32(R(31) + 532, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = gm_u32(R(31) + 532);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(31) + 532, R(0));
            if (!CR_BIT(ctx, 1)) {
                R(0) = 0;
                gm_set_u32(R(31) + 532, R(0));
                R(3) = R(31) + MGWMMO_STATE;
                R(12) = gm_u32(R(31) + MGWMMO_STATE);
                R(4) = MGWMMO_SID_SHOWRESULT;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8086BE70u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(0) = gm_u8(R(31) + 470);
    R(3) = gm_u32(R(31) + 532);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = R(3) - 1;
    gm_set_u32(R(31) + 532, R(0));
    int skip_94 = 0;
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, 0x80430000u);
        R(4) = 1518;
        R(3) = gm_u32(SND_AUDIO_MGR_P);
        BL(0x8086BB80u, CheckIfPlayingSound_80196600);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u8(R(31) + 470);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(30) - 23416);
                R(4) = 1519;
                BL(0x8086BBA0u, CheckIfPlayingSound_80196600);
                if (CMPS(R(3), 0) == 0) skip_94 = 1;
            }
        }
    }
    if (!skip_94) {
        R(0) = gm_u8(R(31) + 469);
        if (CMPS(R(0), 0) == 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 1516;
        R(3) = gm_u32(R(3) - 23416);
        BL(0x8086BBC4u, CheckIfPlayingSound_80196600);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
    }
    R(0) = gm_u8(R(31) + 470);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = 7;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x8086BBE8u, fn_8019BED0);
        R(0) = 1;
        gm_set_u8(R(31) + 1696, (uint8_t)R(0));
        NV_R(29, 0);
        NV_R(30, 0);
        for (;;) {
            R(4) = R(31) + R(30);
            R(0) = gm_u8(R(4) + 125);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(4) + 120);
                R(0) = R(3) - 7;
                if (CMPU(R(0), 0x2u) > 0) {
                    R(3) = gm_u32(R(4) + 128);
                    BL(0x8086BC20u, hle_fn_2_FBD90);
                }
            }
            NV_R(29, R(29) + 1);
            NV_R(30, R(30) + 16);
            if (CMPS(R(29), 18) >= 0) break;
            GM_LOOP();
        }
    }
    NV_R(29, 0);
    for (;;) {
        R(3) = R(29);
        BL(0x8086BC3Cu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 95;
            BL(0x8086BC50u, hle_setFlag__10daPlBase_cFi);
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 928);
            ctx->ctr = R(12);
            { ctx->lr = 0x8086BC64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 30;
    R(0) = 1;
    gm_set_u32(R(31) + 532, R(3));
    gm_set_u32(R(31) + 540, R(0));
}

/* 0x8086BE90: daMiniGameWireMeshMgrObj_c::finalizeState_AllTurnUp (its StateID's, sinit) */
static void mgwmmo_finalizeState_AllTurnUp(GM_CTX) {
    return;
}

/* 0x8086BEA0: daMiniGameWireMeshMgrObj_c::initializeState_ShowResult (its StateID's, sinit) */
static void mgwmmo_initializeState_ShowResult(GM_CTX) {
    I2_FN(0x8086BEA0u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 468, (uint8_t)R(0));
    gm_set_u32(R(3) + 540, R(0));
    BL(0x8086BEC4u, hle_fn_2_FDA90);
    R(3) = R(31);
    R(4) = 45;
    BL(0x8086BED0u, hle_fn_2_FDB80);
}

/* 0x8086BEF0: daMiniGameWireMeshMgrObj_c::executeState_ShowResult (its StateID's, sinit) */
static void mgwmmo_executeState_ShowResult(GM_CTX) {
    I2_FN(0x8086BEF0u);
    NV_R(31, R(3));
    BL(0x8086BF10u, hle_fn_2_FD680);
    R(0) = gm_u32(R(31) + 540);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = gm_u32(R(31) + 532);
            R(3) = R(31);
            R(0) = R(4) - 1;
            gm_set_u32(R(31) + 532, R(0));
            BL(0x8086BFFCu, hle_fn_2_FDB30);
            R(0) = gm_u32(R(31) + 532);
            R(4) = (uint32_t)-(int32_t)R(3);
            R(3) = R(4) | R(3);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(0) = rotl32(R(3), 1) & 0x1u;
            if (CR_BIT(ctx, 1)) {
                if (CMPS(R(0), 0) == 0) {
                    return;
                }
            }
            if (CMPS(R(0), 0) != 0) {
                R(3) = 0x80430000u;
                R(4) = 1498;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x8086C038u, hle_startSystemSe__11SndAudioMgrFUiUl);
            } else {
                R(3) = 0x80430000u;
                R(4) = 1499;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x8086C050u, hle_startSystemSe__11SndAudioMgrFUiUl);
            }
            BL(0x8086C054u, hle_fn_800B4BD0);
            R(0) = 2;
            gm_set_u32(R(31) + 540, R(0));
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            BL(0x8086C064u, hle_fn_800B4B40);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 3;
                R(4) = 0;
                R(5) = 0;
                R(6) = 4;
                BL(0x8086C080u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
                R(0) = 3;
                gm_set_u32(R(31) + 540, R(0));
            }
            return;
        }
        return;
    }
    R(0) = gm_u8(R(31) + 469);
    if (CMPS(R(0), 0) != 0) {
        NV_R(30, 0);
        for (;;) {
            R(3) = R(30);
            BL(0x8086BF48u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(29, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 36;
                BL(0x8086BF5Cu, hle_setFlag__10daPlBase_cFi);
                R(3) = R(29);
                R(4) = 174;
                BL(0x8086BF68u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = R(31) + 492;
    BL(0x8086BF7Cu, hle_fn_800B4AD0);
    R(0) = gm_u32(R(31) + 488);
    if (CMPS(R(0), 0) > 0) {
        R(3) = 0x80430000u;
        R(4) = 1522;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x8086BF9Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(3) = 0x80430000u;
        R(4) = 8;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x8086BFACu, fn_8019BED0);
    } else {
        R(3) = 0x80430000u;
        R(4) = 1523;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x8086BFC4u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(3) = 0x80430000u;
        R(4) = 9;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x8086BFD4u, fn_8019BED0);
    }
    R(3) = 1;
    R(0) = 300;
    gm_set_u32(R(31) + 540, R(3));
    gm_set_u32(R(31) + 532, R(0));
}

/* 0x8086C0B0: daMiniGameWireMeshMgrObj_c::finalizeState_ShowResult (its StateID's, sinit) */
static void mgwmmo_finalizeState_ShowResult(GM_CTX) {
    return;
}

/* 0x8086C0C0: not read further (by use): calls __dt__13dStageActor_cFv, _Z17FreeFromGameHeap1Pv */
static void mgwmmo_6c0c0(GM_CTX) {
    I2_FN(0x8086C0C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8086C0ECu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8086C0FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8086C120: daMiniGameWireMeshMgrObj_c::dtor (vtable 0x80970A98 + 0x48) */
static void mgwmmo_dtor(GM_CTX) {
    I2_FN(0x8086C120u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x58Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8086C158u, hle___dt__Q23EGG6EffectFv);
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x464u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x8086C178u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8086C18Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x34Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8086C19Cu, hle___dt__Q23EGG6EffectFv);
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x224u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x8086C1BCu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8086C1D0u, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(0) = a_ + 0x194u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8086C1ECu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(29) + 116;
    R(4) = FN_MGWMMO_6A2F0;
    R(5) = 16;
    R(6) = 18;
    BL(0x8086C204u, __destroy_arr_802DCA98);
    R(3) = R(29);
    R(4) = 0;
    BL(0x8086C210u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8086C220u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8086C240: daMiniGameWireMeshMgrObj_c::cancelFunsuiActUpper (vtable 0x80970A98 + 0xBC) */
static void mgwmmo_cancelFunsuiActUpper(GM_CTX) {
    I2_FN(0x8086C240u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086C270u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + FB_PARAM;
    } else {
        R(3) = 0;
    }
}

/* 0x8086C2A0: daMiniGameWireMeshMgrObj_c::cancelFunsuiActSide (vtable 0x80970A98 + 0xC0) */
static void mgwmmo_cancelFunsuiActSide(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8086C2B0: not read further (by use): no calls; fields + 4, + 8 */
static void mgwmmo_6c2b0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + FB_PROF_NAME);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086C2D0: not read further (by use): no calls; fields + 4, + 8 */
static void mgwmmo_6c2d0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + FB_PROF_NAME);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086C2F0: not read further (by use): no calls; fields + 4, + 8 */
static void mgwmmo_6c2f0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + FB_PROF_NAME);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086C310: daMiniGameWireMeshMgrObj_c::setEatSpitOut (vtable 0x80970A98 + 0x8C) */
static void mgwmmo_setEatSpitOut(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086C320: daMiniGameWireMeshMgrObj_c::eatMove (vtable 0x80970A98 + 0x94) */
static void mgwmmo_eatMove(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086C330: daMiniGameWireMeshMgrObj_c::reviveCc (vtable 0x80970A98 + 0x9C) */
static void mgwmmo_reviveCc(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086C340: daMiniGameWireMeshMgrObj_c::setAfterEatScale (vtable 0x80970A98 + 0xA0) */
static void mgwmmo_setAfterEatScale(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086C350: daMiniGameWireMeshMgrObj_c::calcSpitOutPos (vtable 0x80970A98 + 0xA4) */
static void mgwmmo_calcSpitOutPos(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086C360: daMiniGameWireMeshMgrObj_c::calcEatScaleRate (vtable 0x80970A98 + 0xA8) */
static void mgwmmo_calcEatScaleRate(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086C370: daMiniGameWireMeshMgrObj_c::calcEatInScale (vtable 0x80970A98 + 0xAC) */
static void mgwmmo_calcEatInScale(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086C410: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mgwmmo_sinit(GM_CTX) {
    I2_FN(0x8086C410u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, MGWMM_PROFILE);
    R(3) = R(29) + 664;
    NV_R(27, gm_u32(R(29) + 664));
    R(6) = R(29) + 676;
    R(5) = R(29) + 688;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MGWMMO_BSS_CE60);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 844;
    R(10) = gm_u32(R(29) + 676);
    R(3) = R(28) + 16;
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
    BL(0x8086C494u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, MGWMMO_DATA_0D94);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80870000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) - 14320;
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
    BL(0x8086C4FCu, __register_global_object_8076D820);
    R(3) = R(29) + 700;
    R(6) = R(29) + 712;
    R(5) = R(29) + 724;
    NV_R(27, gm_u32(R(29) + 700));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 892;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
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
    BL(0x8086C55Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 14320;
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
    BL(0x8086C5B8u, __register_global_object_8076D820);
    R(3) = R(29) + 736;
    R(6) = R(29) + 748;
    R(5) = R(29) + 760;
    NV_R(27, gm_u32(R(29) + 736));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 936;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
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
    BL(0x8086C618u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 14320;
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
    BL(0x8086C674u, __register_global_object_8076D820);
    R(3) = R(29) + 772;
    R(6) = R(29) + 784;
    R(5) = R(29) + 796;
    NV_R(27, gm_u32(R(29) + 772));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 984;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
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
    BL(0x8086C6D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 14320;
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
    BL(0x8086C730u, __register_global_object_8076D820);
    R(3) = R(29) + 808;
    R(6) = R(29) + 820;
    R(5) = R(29) + 832;
    NV_R(27, gm_u32(R(29) + 808));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1032;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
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
    BL(0x8086C790u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 14320;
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
    BL(0x8086C7ECu, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o12_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj12) */
GM_HLE_INT (fn_2_EF580, A(0), MA_SIZE) { ma_build(GM_PASS); }
GM_HLE_VOID(fn_2_EF610, A(0), MA_SIZE) { ma_5cdc0(GM_PASS); }
GM_HLE_VOID(fn_2_EF670, A(0), MA_SIZE) { ma_createModel_ce20(GM_PASS); }
GM_HLE_INT (fn_2_EF700, A(0), MA_SIZE) { ma_execute(GM_PASS); }
GM_HLE_VOID(fn_2_EF750, A(0), MA_SIZE) { ma_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_2_EF760, A(0), MA_SIZE) { ma_calcModel_cf10(GM_PASS); }
GM_HLE_INT (fn_2_EF840, A(0), MA_SIZE) { ma_draw(GM_PASS); }
GM_HLE_VOID(fn_2_EF870, A(0), MA_SIZE) { ma_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EF890, A(0), MA_SIZE) { ma_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EF8A0, A(0), MA_SIZE) { ma_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EF8C0, A(0), MA_SIZE) { ma_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_EF960, A(0), MA_SIZE) { ma_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_EF970, A(0), MA_SIZE) { ma_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_EF9D0, A(0), MA_SIZE) { ma_noop_5d180(GM_PASS); }
GM_HLE_VOID(fn_2_EF9E0, A(0), MA_SIZE) { ma_noop_5d190(GM_PASS); }
GM_HLE_VOID(fn_2_EF9F0, A(0), MA_SIZE) { ma_5d1a0(GM_PASS); }
GM_HLE_VOID(fn_2_EFA00, A(0), MA_SIZE) { ma_noop_5d1b0(GM_PASS); }
GM_HLE_INT (fn_2_EFA10, A(0), MA_SIZE) { ma_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_EFA90, A(0), MA_SIZE) { ma_sinit(GM_PASS); }
GM_HLE_INT (fn_2_EFDD0, A(0), MAN_SIZE) { man_build(GM_PASS); }
GM_HLE_VOID(__ct__Q23m3d8anmChr_cFv, A(0), MAN_SIZE) { man___ct__Q23m3d8anmChr_cFv(GM_PASS); }
GM_HLE_INT (__dt__Q23m3d13anmChrBlend_cFv, A(0), MAN_SIZE) { man_m3d_banm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_EFFE0, A(0), MAN_SIZE) { man_stateIfC500_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_F0020, A(0), MAN_SIZE) { man_create(GM_PASS); }
GM_HLE_VOID(fn_2_F02C0, A(0), MAN_SIZE) { man_createModel_da70(GM_PASS); }
GM_HLE_INT (fn_2_F0570, A(0), MAN_SIZE) { man_execute(GM_PASS); }
GM_HLE_INT (fn_2_F09F0, A(0), MAN_SIZE) { man_preDraw(GM_PASS); }
GM_HLE_INT (fn_2_F0A70, A(0), MAN_SIZE) { man_draw(GM_PASS); }
GM_HLE_INT (fn_2_F0AA0, A(0), MAN_SIZE) { man_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_F0AF0, A(0), MAN_SIZE) { man_calcModel_e2a0(GM_PASS); }
GM_HLE_VOID(fn_2_F0BE0, A(0), MAN_SIZE) { man_5e390(GM_PASS); }
GM_HLE_VOID(fn_2_F0C90, A(0), MAN_SIZE) { man_5e440(GM_PASS); }
GM_HLE_VOID(fn_2_F0E00, A(0), MAN_SIZE) { man_5e5b0(GM_PASS); }
GM_HLE_VOID(fn_2_F0FF0, A(0), MAN_SIZE) { man_5e7a0(GM_PASS); }
GM_HLE_VOID(fn_2_F1020, A(0), MAN_SIZE) { man_5e7d0(GM_PASS); }
GM_HLE_VOID(fn_2_F1050, A(0), MAN_SIZE) { man_5e800(GM_PASS); }
GM_HLE_VOID(fn_2_F10F0, A(0), MAN_SIZE) { man_initializeState_Fly_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_F1210, A(0), MAN_SIZE) { man_finalizeState_Fly_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_F1220, A(0), MAN_SIZE) { man_executeState_Fly_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_F1330, A(0), MAN_SIZE) { man_initializeState_Fly_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_F1350, A(0), MAN_SIZE) { man_finalizeState_Fly_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_F1360, A(0), MAN_SIZE) { man_executeState_Fly_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_F13D0, A(0), MAN_SIZE) { man_initializeState_Fly_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_F1430, A(0), MAN_SIZE) { man_finalizeState_Fly_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_F1440, A(0), MAN_SIZE) { man_executeState_Fly_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_F14D0, A(0), MAN_SIZE) { man_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_F14E0, A(0), MAN_SIZE) { man_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_F14F0, A(0), MAN_SIZE) { man_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_F1518, A(0), MAN_SIZE) { man_noop_5ecc8(GM_PASS); }
GM_HLE_VOID(fn_2_F1520, A(0), MAN_SIZE) { man_5ecd0(GM_PASS); }
GM_HLE_INT (fn_2_F15A0, A(0), MAN_SIZE) { man_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_F16B0, A(0), MAN_SIZE) { man_sinit(GM_PASS); }
GM_HLE_INT (fn_2_F1B90, A(0), MM_SIZE) { mm_build(GM_PASS); }
GM_HLE_VOID(fn_2_F1C00, A(0), MM_SIZE) { mm_noop_5f3b0(GM_PASS); }
GM_HLE_INT (fn_2_F1C10, A(0), MM_SIZE) { mm_5f3c0(GM_PASS); }
GM_HLE_INT (fn_2_F1C50, A(0), MM_SIZE) { mm_create(GM_PASS); }
GM_HLE_INT (fn_2_F1CF0, A(0), MM_SIZE) { mm_execute(GM_PASS); }
GM_HLE_INT (fn_2_F1D30, A(0), MM_SIZE) { mm_draw(GM_PASS); }
GM_HLE_VOID(fn_2_F1D40, A(0), MM_SIZE) { mm_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_F1D50, A(0), MM_SIZE) { mm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_F1D80, A(0), MM_SIZE) { mm_5f530(GM_PASS); }
GM_HLE_VOID(fn_2_F1DD0, A(0), MM_SIZE) { mm_5f580(GM_PASS); }
GM_HLE_VOID(fn_2_F1E20, A(0), MM_SIZE) { mm_5f5d0(GM_PASS); }
GM_HLE_VOID(fn_2_F1EB0, A(0), MM_SIZE) { mm_5f660(GM_PASS); }
GM_HLE_VOID(fn_2_F1FE0, A(0), MM_SIZE) { mm_5f790(GM_PASS); }
GM_HLE_INT (fn_2_F21F0, A(0), MM_SIZE) { mm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_F2270, A(0), MAM_SIZE) { mam_build(GM_PASS); }
GM_HLE_VOID(fn_2_F22F0, A(0), MAM_SIZE) { mam_noop_5faa0(GM_PASS); }
GM_HLE_INT (fn_2_F2300, A(0), MAM_SIZE) { mam_5fab0(GM_PASS); }
GM_HLE_INT (fn_2_F2340, A(0), MAM_SIZE) { mam_create(GM_PASS); }
GM_HLE_INT (fn_2_F23C0, A(0), MAM_SIZE) { mam_execute(GM_PASS); }
GM_HLE_INT (fn_2_F23F0, A(0), MAM_SIZE) { mam_draw(GM_PASS); }
GM_HLE_VOID(fn_2_F2400, A(0), MAM_SIZE) { mam_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_F2410, A(0), MAM_SIZE) { mam_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_F2440, A(0), MAM_SIZE) { mam_5fbf0(GM_PASS); }
GM_HLE_VOID(fn_2_F2490, A(0), MAM_SIZE) { mam_5fc40(GM_PASS); }
GM_HLE_VOID(fn_2_F25F0, A(0), MAM_SIZE) { mam_5fda0(GM_PASS); }
GM_HLE_INT (fn_2_F2800, A(0), MAM_SIZE) { mam_5ffb0(GM_PASS); }
GM_HLE_VOID(fn_2_F2850, A(0), MAM_SIZE) { mam_initializeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_F2860, A(0), MAM_SIZE) { mam_finalizeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_F2870, A(0), MAM_SIZE) { mam_executeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_F28F0, A(0), MAM_SIZE) { mam_initializeState_Run(GM_PASS); }
GM_HLE_VOID(fn_2_F2900, A(0), MAM_SIZE) { mam_finalizeState_Run(GM_PASS); }
GM_HLE_VOID(fn_2_F2910, A(0), MAM_SIZE) { mam_executeState_Run(GM_PASS); }
GM_HLE_INT (fn_2_F2970, A(0), MAM_SIZE) { mam_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_F29F0, A(0), MAM_SIZE) { mam_sinit(GM_PASS); }
GM_HLE_INT (fn_2_F2D30, A(0), MD_SIZE) { md_build(GM_PASS); }
GM_HLE_INT (__ct__Q23m3d11anmTexSrt_cFv, A(0), MD_SIZE) { md___ct__Q23m3d11anmTexSrt_cFv(GM_PASS); }
GM_HLE_INT (fn_2_F2F60, A(0), MD_SIZE) { md_60710(GM_PASS); }
GM_HLE_INT (fn_2_F2FD0, A(0), MD_SIZE) { md_create(GM_PASS); }
GM_HLE_VOID(fn_2_F3230, A(0), MD_SIZE) { md_createModel_9e0(GM_PASS); }
GM_HLE_VOID(fn_2_F3A60, A(0), MD_SIZE) { o12_selftest(GM_PASS); md_execute(GM_PASS); }
GM_HLE_INT (fn_2_F41D0, A(0), MD_SIZE) { md_draw(GM_PASS); }
GM_HLE_INT (fn_2_F4320, A(0), MD_SIZE) { md_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_F4330, A(0), MD_SIZE) { md_dtor(GM_PASS); }
GM_HLE_INT (fn_2_F4420, A(0), MD_SIZE) { md_GetActorType(GM_PASS); }
GM_HLE_INT (fn_2_F4430, A(0), MH_SIZE) { mh_build(GM_PASS); }
GM_HLE_VOID(fn_2_F44C0, A(0), MH_SIZE) { mh_61c70(GM_PASS); }
GM_HLE_INT (fn_2_F4550, A(0), MH_SIZE) { mh_draw(GM_PASS); }
GM_HLE_VOID(fn_2_F4580, A(0), MH_SIZE) { mh_createModel_1d30(GM_PASS); }
GM_HLE_VOID(fn_2_F4610, A(0), MH_SIZE) { mh_calcModel_1dc0(GM_PASS); }
GM_HLE_VOID(fn_2_F4780, A(0), MH_SIZE) { mh_calcModel_1f30(GM_PASS); }
GM_HLE_VOID(fn_2_F4830, A(0), MH_SIZE) { mh_eatMove(GM_PASS); }
GM_HLE_VOID(fn_2_F4930, A(0), MH_SIZE) { mh_620e0(GM_PASS); }
GM_HLE_VOID(fn_2_F49C0, A(0), MH_SIZE) { mh_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_F49E0, A(0), MH_SIZE) { mh_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_F49F0, A(0), MH_SIZE) { mh_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_F4AC0, A(0), MH_SIZE) { mh_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_F4B50, A(0), MH_SIZE) { mh_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_F4B60, A(0), MH_SIZE) { mh_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_F4C20, A(0), MH_SIZE) { mh_623d0(GM_PASS); }
GM_HLE_VOID(fn_2_F4CC0, A(0), MH_SIZE) { mh_62470(GM_PASS); }
GM_HLE_VOID(fn_2_F4D20, A(0), MH_SIZE) { mh_624d0(GM_PASS); }
GM_HLE_VOID(fn_2_F4D30, A(0), MH_SIZE) { mh_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_F4D40, A(0), MH_SIZE) { mh_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_F4DC0, A(0), MH_SIZE) { mh_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_F5100, A(0), MBFCL_SIZE) { mbfcl_build(GM_PASS); }
GM_HLE_INT (fn_2_F5130, A(0), BBFCL_SIZE) { bbfcl_build(GM_PASS); }
GM_HLE_INT (fn_2_F5180, A(0), BBFCL_SIZE) { bbfcl_62930(GM_PASS); }
GM_HLE_INT (fn_2_F5190, A(0), BBFCL_SIZE) { mbfcl_ctor(GM_PASS); }
GM_HLE_INT (fn_2_F5210, A(0), BBFCL_SIZE) { bbfcl_629c0(GM_PASS); }
GM_HLE_VOID(fn_2_F52A0, A(0), BBFCL_SIZE) { bbfcl_62a50(GM_PASS); }
GM_HLE_VOID(fn_2_F52C0, A(0), BBFCL_SIZE) { bbfcl_62a70(GM_PASS); }
GM_HLE_VOID(fn_2_F5350, A(0), BBFCL_SIZE) { bbfcl_62b00(GM_PASS); }
GM_HLE_VOID(fn_2_F5400, A(0), BBFCL_SIZE) { bbfcl_62bb0(GM_PASS); }
GM_HLE_INT (fn_2_F54A0, A(0), BBFCL_SIZE) { bbfcl_create(GM_PASS); }
GM_HLE_VOID(fn_2_F5520, A(0), BBFCL_SIZE) { bbfcl_createModel_2cd0(GM_PASS); }
GM_HLE_INT (fn_2_F5650, A(0), BBFCL_SIZE) { bbfcl_62e00(GM_PASS); }
GM_HLE_INT (fn_2_F57E0, A(0), BBFCL_SIZE) { bbfcl_execute(GM_PASS); }
GM_HLE_VOID(fn_2_F5860, A(0), BBFCL_SIZE) { bbfcl_calcModel_3010(GM_PASS); }
GM_HLE_INT (fn_2_F58C0, A(0), BBFCL_SIZE) { bbfcl_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_F5910, A(0), BBFCL_SIZE) { bbfcl_draw(GM_PASS); }
GM_HLE_VOID(fn_2_F5940, A(0), BBFCL_SIZE) { bbfcl_noop_630f0(GM_PASS); }
GM_HLE_VOID(fn_2_F5950, A(0), BBFCL_SIZE) { bbfcl_noop_63100(GM_PASS); }
GM_HLE_VOID(fn_2_F5960, A(0), BBFCL_SIZE) { bbfcl_63110(GM_PASS); }
GM_HLE_VOID(fn_2_F5970, A(0), BBFCL_SIZE) { bbfcl_createModel_3120(GM_PASS); }
GM_HLE_INT (fn_2_F5AA0, A(0), BBFCL_SIZE) { bbfcl_63250(GM_PASS); }
GM_HLE_VOID(fn_2_F5BD0, A(0), BBFCL_SIZE) { bbfcl_63380(GM_PASS); }
GM_HLE_VOID(fn_2_F5BE0, A(0), BBFCL_SIZE) { bbfcl_noop_63390(GM_PASS); }
GM_HLE_INT (fn_2_F5BF0, A(0), BBFCL_SIZE) { bbfcl_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_F5C50, A(0), BBFCL_SIZE) { bbfcl_sinit(GM_PASS); }
GM_HLE_INT (fn_2_F6120, A(0), MGB_SIZE) { mgb_build(GM_PASS); }
GM_HLE_INT (fn_2_F6200, A(0), MGB_SIZE) { mgb_create(GM_PASS); }
GM_HLE_VOID(fn_2_F6390, A(0), MGB_SIZE) { mgb_createModel_3b40(GM_PASS); }
GM_HLE_VOID(fn_2_F6580, A(0), MGB_SIZE) { mgb_execute(GM_PASS); }
GM_HLE_VOID(fn_2_F65E0, A(0), MGB_SIZE) { mgb_calcModel_3d90(GM_PASS); }
GM_HLE_VOID(fn_2_F66C0, A(0), MGB_SIZE) { mgb_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_F6700, A(0), MGB_SIZE) { mgb_draw(GM_PASS); }
GM_HLE_VOID(fn_2_F6730, A(0), MGB_SIZE) { mgb_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_F6740, A(0), MGB_SIZE) { mgb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_F67C0, A(0), MGB_SIZE) { mgb_initializeState_ShowRuleWait(GM_PASS); }
GM_HLE_VOID(fn_2_F67D0, A(0), MGB_SIZE) { mgb_executeState_ShowRuleWait(GM_PASS); }
GM_HLE_VOID(fn_2_F6850, A(0), MGB_SIZE) { mgb_finalizeState_ShowRuleWait(GM_PASS); }
GM_HLE_VOID(fn_2_F6860, A(0), MGB_SIZE) { mgb_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_F6870, A(0), MGB_SIZE) { mgb_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_F68F0, A(0), MGB_SIZE) { mgb_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_F6900, A(0), MGB_SIZE) { mgb_initializeState_ShowResultWait(GM_PASS); }
GM_HLE_VOID(fn_2_F6910, A(0), MGB_SIZE) { mgb_executeState_ShowResultWait(GM_PASS); }
GM_HLE_VOID(fn_2_F6920, A(0), MGB_SIZE) { mgb_finalizeState_ShowResultWait(GM_PASS); }
GM_HLE_VOID(fn_2_F6930, A(0), MGB_SIZE) { mgb_640e0(GM_PASS); }
GM_HLE_VOID(fn_2_F69A0, A(0), MGB_SIZE) { mgb_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_2_F69B0, A(0), MGB_SIZE) { mgb_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_2_F69C0, A(0), MGB_SIZE) { mgb_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_INT (fn_2_F69D0, A(0), MGB_SIZE) { mgb_hitCallback_Cannon(GM_PASS); }
GM_HLE_INT (fn_2_F6D20, A(0), MGB_SIZE) { mgb_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT (fn_2_F6D30, A(0), MGB_SIZE) { mgb_hitCallback_Screw(GM_PASS); }
GM_HLE_INT (fn_2_F6D40, A(0), MGB_SIZE) { mgb_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_2_F6D50, A(0), MGB_SIZE) { mgb_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_2_F6D60, A(0), MGB_SIZE) { mgb_hitCallback_WireNet(GM_PASS); }
GM_HLE_INT (fn_2_F6D70, A(0), MGB_SIZE) { mgb_hitCallback_Rolling(GM_PASS); }
GM_HLE_INT (fn_2_F6D80, A(0), MGB_SIZE) { mgb_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_2_F6D90, A(0), MGB_SIZE) { mgb_hitCallback_Large(GM_PASS); }
GM_HLE_INT (fn_2_F6DA0, A(0), MGB_SIZE) { mgb_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_2_F6DB0, A(0), MGB_SIZE) { mgb_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_2_F6DC0, A(0), MGB_SIZE) { mgb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_F6EE0, A(0), MGB_SIZE) { mgb_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_F72E0, A(0), MGBS_SIZE) { mgbs_build(GM_PASS); }
GM_HLE_INT (fn_2_F7310, A(0), MGBS_SIZE) { mgbs_ctor(GM_PASS); }
GM_HLE_INT (fn_2_F73A0, A(0), MGBS_SIZE) { mgbs_mvtF9B0_dtor(GM_PASS); }
GM_HLE_INT (fn_2_F73E0, A(0), MGBS_SIZE) { mgbs_create(GM_PASS); }
GM_HLE_VOID(fn_2_F7570, A(0), MGBS_SIZE) { mgbs_createModel_4d20(GM_PASS); }
GM_HLE_INT (fn_2_F7640, A(0), MGBS_SIZE) { mgbs_execute(GM_PASS); }
GM_HLE_VOID(fn_2_F76D0, A(0), MGBS_SIZE) { mgbs_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_2_F7710, A(0), MGBS_SIZE) { mgbs_calcModel_4ec0(GM_PASS); }
GM_HLE_INT (fn_2_F77F0, A(0), MGBS_SIZE) { mgbs_draw(GM_PASS); }
GM_HLE_INT (fn_2_F7820, A(0), MGBS_SIZE) { mgbs_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_F7890, A(0), MGBS_SIZE) { mgbs_mvtF9B0_C(GM_PASS); }
GM_HLE_VOID(fn_2_F7920, A(0), MGBS_SIZE) { mgbs_650d0(GM_PASS); }
GM_HLE_VOID(fn_2_F7990, A(0), MGBS_SIZE) { mgbs_65140(GM_PASS); }
GM_HLE_VOID(fn_2_F79F0, A(0), MGBS_SIZE) { mgbs_initializeState_ShowRuleWait(GM_PASS); }
GM_HLE_VOID(fn_2_F7A00, A(0), MGBS_SIZE) { mgbs_executeState_ShowRuleWait(GM_PASS); }
GM_HLE_VOID(fn_2_F7A34, A(0), MGBS_SIZE) { mgbs_noop_651e4(GM_PASS); }
GM_HLE_VOID(fn_2_F7A40, A(0), MGBS_SIZE) { mgbs_finalizeState_ShowRuleWait(GM_PASS); }
GM_HLE_VOID(fn_2_F7A50, A(0), MGBS_SIZE) { mgbs_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_F7A90, A(0), MGBS_SIZE) { mgbs_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_F7E80, A(0), MGBS_SIZE) { mgbs_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_F7E90, A(0), MGBS_SIZE) { mgbs_initializeState_ShowResultWait(GM_PASS); }
GM_HLE_VOID(fn_2_F7EA0, A(0), MGBS_SIZE) { mgbs_executeState_ShowResultWait(GM_PASS); }
GM_HLE_VOID(fn_2_F7EB0, A(0), MGBS_SIZE) { mgbs_finalizeState_ShowResultWait(GM_PASS); }
GM_HLE_VOID(fn_2_F7EC0, A(0), MGBS_SIZE) { mgbs_thunk_65670(GM_PASS); }
GM_HLE_VOID(fn_2_F7ED0, A(0), MGBS_SIZE) { mgbs_65680(GM_PASS); }
GM_HLE_VOID(fn_2_F7F20, A(0), MGBS_SIZE) { mgbs_thunk_656d0(GM_PASS); }
GM_HLE_INT (fn_2_F7F30, A(0), MGBS_SIZE) { mgbs_656e0(GM_PASS); }
GM_HLE_VOID(fn_2_F7FB0, A(0), MGBS_SIZE) { mgbs_65760(GM_PASS); }
GM_HLE_VOID(fn_2_F8040, A(0), MGBS_SIZE) { mgbs_657f0(GM_PASS); }
GM_HLE_INT (fn_2_F8140, A(0), MGBS_SIZE) { mgbs_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_F8240, A(0), MGBS_SIZE) { mgbs_sinit(GM_PASS); }
GM_HLE_INT (fn_2_F8660, A(0), MGBS_SIZE) { mgbs_65e10(GM_PASS); }
GM_HLE_VOID(fn_2_F8950, A(0), MGGBM_SIZE) { mggbm_build(GM_PASS); }
GM_HLE_VOID(fn_2_F8980, A(0), MGGBMO_SIZE) { mggbmo_build(GM_PASS); }
GM_HLE_INT (fn_2_F89B0, A(0), MGGBMO_SIZE) { mggbm_ctor(GM_PASS); }
GM_HLE_INT (fn_2_F8A10, A(0), MGGBMO_SIZE) { mggbmo_stateIfFBC0_dtor(GM_PASS); }
GM_HLE_INT (fn_2_F8A20, A(0), MGGBMO_SIZE) { mggbmo_661d0(GM_PASS); }
GM_HLE_VOID(fn_2_F8A70, A(0), MGGBMO_SIZE) { mggbmo_ctor(GM_PASS); }
GM_HLE_INT (fn_2_F8B60, A(0), MGGBMO_SIZE) { mggbmo_GetActorType(GM_PASS); }
GM_HLE_INT (fn_2_F8BD0, A(0), MGGBMO_SIZE) { mggbmo_setEatMouth(GM_PASS); }
GM_HLE_INT (fn_2_F8C30, A(0), MGGBMO_SIZE) { mggbmo_funsuiMoveX(GM_PASS); }
GM_HLE_INT (fn_2_F8C70, A(0), MGGBMO_SIZE) { mggbmo_poisonSplashEffect(GM_PASS); }
GM_HLE_VOID(fn_2_F8CB0, A(0), MGGBMO_SIZE) { mggbmo_create(GM_PASS); }
GM_HLE_INT (fn_2_F8D10, A(0), MGGBMO_SIZE) { mggbmo_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_F8D50, A(0), MGGBMO_SIZE) { mggbmo_execute(GM_PASS); }
GM_HLE_VOID(fn_2_F8D80, A(0), MGGBMO_SIZE) { mggbmo_setEatGlupDown(GM_PASS); }
GM_HLE_VOID(fn_2_F8D90, A(0), MGGBMO_SIZE) { mggbmo_66540(GM_PASS); }
GM_HLE_VOID(fn_2_F8DC0, A(0), MGGBMO_SIZE) { mggbmo_66570(GM_PASS); }
GM_HLE_INT (fn_2_F8E50, A(0), MGGBMO_SIZE) { mggbmo_66600(GM_PASS); }
GM_HLE_VOID(fn_2_F8EA0, A(0), MGGBMO_SIZE) { mggbmo_66650(GM_PASS); }
GM_HLE_VOID(fn_2_F8EB0, A(0), MGGBMO_SIZE) { mggbmo_66660(GM_PASS); }
GM_HLE_VOID(fn_2_F8EF0, A(0), MGGBMO_SIZE) { mggbmo_initializeState_ShowRule(GM_PASS); }
GM_HLE_VOID(fn_2_F8F40, A(0), MGGBMO_SIZE) { mggbmo_executeState_ShowRule(GM_PASS); }
GM_HLE_VOID(fn_2_F9110, A(0), MGGBMO_SIZE) { mggbmo_removeCc(GM_PASS); }
GM_HLE_VOID(fn_2_F9120, A(0), MGGBMO_SIZE) { mggbmo_finalizeState_ShowRule(GM_PASS); }
GM_HLE_VOID(fn_2_F9130, A(0), MGGBMO_SIZE) { mggbmo_initializeState_Play(GM_PASS); }
GM_HLE_VOID(fn_2_F91D0, A(0), MGGBMO_SIZE) { mggbmo_executeState_Play(GM_PASS); }
GM_HLE_VOID(fn_2_F9280, A(0), MGGBMO_SIZE) { mggbmo_finalizeState_Play(GM_PASS); }
GM_HLE_VOID(fn_2_F9290, A(0), MGGBMO_SIZE) { mggbmo_initializeState_ShowResult(GM_PASS); }
GM_HLE_VOID(fn_2_F92F0, A(0), MGGBMO_SIZE) { mggbmo_executeState_ShowResult(GM_PASS); }
GM_HLE_VOID(fn_2_F94E0, A(0), MGGBMO_SIZE) { mggbmo_finalizeState_ShowResult(GM_PASS); }
GM_HLE_INT (fn_2_F94F0, A(0), MGGBMO_SIZE) { mggbmo_66ca0(GM_PASS); }
GM_HLE_INT (fn_2_F9550, A(0), MGGBMO_SIZE) { mggbmo_dtor(GM_PASS); }
GM_HLE_INT (fn_2_F95D0, A(0), MGGBMO_SIZE) { mggbmo_cancelFunsuiActUpper(GM_PASS); }
GM_HLE_VOID(fn_2_F9630, A(0), MGGBMO_SIZE) { mggbmo_cancelFunsuiActSide(GM_PASS); }
GM_HLE_VOID(fn_2_F9640, A(0), MGGBMO_SIZE) { mggbmo_66df0(GM_PASS); }
GM_HLE_VOID(fn_2_F9660, A(0), MGGBMO_SIZE) { mggbmo_66e10(GM_PASS); }
GM_HLE_VOID(fn_2_F9680, A(0), MGGBMO_SIZE) { mggbmo_66e30(GM_PASS); }
GM_HLE_VOID(fn_2_F96A0, A(0), MGGBMO_SIZE) { mggbmo_setEatSpitOut(GM_PASS); }
GM_HLE_VOID(fn_2_F96B0, A(0), MGGBMO_SIZE) { mggbmo_eatMove(GM_PASS); }
GM_HLE_VOID(fn_2_F96C0, A(0), MGGBMO_SIZE) { mggbmo_reviveCc(GM_PASS); }
GM_HLE_VOID(fn_2_F96D0, A(0), MGGBMO_SIZE) { mggbmo_setAfterEatScale(GM_PASS); }
GM_HLE_VOID(fn_2_F96E0, A(0), MGGBMO_SIZE) { mggbmo_calcSpitOutPos(GM_PASS); }
GM_HLE_VOID(fn_2_F96F0, A(0), MGGBMO_SIZE) { mggbmo_calcEatScaleRate(GM_PASS); }
GM_HLE_VOID(fn_2_F9700, A(0), MGGBMO_SIZE) { mggbmo_calcEatInScale(GM_PASS); }
GM_HLE_VOID(fn_2_F97A0, A(0), MGGBMO_SIZE) { mggbmo_sinit(GM_PASS); }
GM_HLE_INT (fn_2_F9B10, A(0), MGK_SIZE) { mgk_build(GM_PASS); }
GM_HLE_INT (fn_2_F9BF0, A(0), MGK_SIZE) { mgk_mvt0268_dtor(GM_PASS); }
GM_HLE_INT (fn_2_F9C30, A(0), MGK_SIZE) { mgk_create(GM_PASS); }
GM_HLE_VOID(fn_2_F9D00, A(0), MGK_SIZE) { mgk_createModel_74b0(GM_PASS); }
GM_HLE_INT (fn_2_F9EC0, A(0), MGK_SIZE) { mgk_execute(GM_PASS); }
GM_HLE_VOID(fn_2_F9F10, A(0), MGK_SIZE) { mgk_676c0(GM_PASS); }
GM_HLE_VOID(fn_2_FA060, A(0), MGK_SIZE) { mgk_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_FA070, A(0), MGK_SIZE) { mgk_draw(GM_PASS); }
GM_HLE_INT (fn_2_FA0D0, A(0), MGK_SIZE) { mgk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_FA150, A(0), MGK_SIZE) { mgk_initializeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_FA1F0, A(0), MGK_SIZE) { mgk_executeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_FA2A0, A(0), MGK_SIZE) { mgk_finalizeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_FA2B0, A(0), MGK_SIZE) { mgk_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_FA3D0, A(0), MGK_SIZE) { mgk_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_FA3E0, A(0), MGK_SIZE) { mgk_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_FA4F0, A(0), MGK_SIZE) { mgk_mvt0268_C(GM_PASS); }
GM_HLE_INT (fn_2_FA5B0, A(0), MGK_SIZE) { mgk_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_FA650, A(0), MGK_SIZE) { mgk_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_FA870, A(0), MGK_SIZE) { mgk_68020(GM_PASS); }
GM_HLE_INT (fn_2_FAA10, A(0), MGWM_SIZE) { mgwm_build(GM_PASS); }
GM_HLE_VOID(fn_2_FAB10, A(0), MGWM_SIZE) { mgwm_create(GM_PASS); }
GM_HLE_INT (fn_2_FAC10, A(0), MGWM_SIZE) { mgwm_preExecute(GM_PASS); }
GM_HLE_VOID(fn_2_FAC80, A(0), MGWM_SIZE) { mgwm_execute(GM_PASS); }
GM_HLE_INT (fn_2_FAD20, A(0), MGWM_SIZE) { mgwm_draw(GM_PASS); }
GM_HLE_INT (fn_2_FADE0, A(0), MGWM_SIZE) { mgwm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_FADF0, A(0), MGWM_SIZE) { mgwm_685a0(GM_PASS); }
GM_HLE_VOID(fn_2_FB010, A(0), MGWM_SIZE) { mgwm_687c0(GM_PASS); }
GM_HLE_VOID(fn_2_FB0E0, A(0), MGWM_SIZE) { mgwm_68890(GM_PASS); }
GM_HLE_INT (fn_2_FB2B0, A(0), MGWM_SIZE) { mgwm_hitCallback_HipAttk(GM_PASS); }
GM_HLE_VOID(fn_2_FB2C0, A(0), MGWM_SIZE) { mgwm_createModel_8a70(GM_PASS); }
GM_HLE_VOID(fn_2_FB420, A(0), MGWM_SIZE) { mgwm_68bd0(GM_PASS); }
GM_HLE_VOID(fn_2_FB4F0, A(0), MGWM_SIZE) { mgwm_68ca0(GM_PASS); }
GM_HLE_VOID(fn_2_FB620, A(0), MGWM_SIZE) { mgwm_68dd0(GM_PASS); }
GM_HLE_VOID(fn_2_FB6A0, A(0), MGWM_SIZE) { mgwm_68e50(GM_PASS); }
GM_HLE_VOID(fn_2_FB760, A(0), MGWM_SIZE) { mgwm_68f10(GM_PASS); }
GM_HLE_VOID(fn_2_FB7F0, A(0), MGWM_SIZE) { mgwm_68fa0(GM_PASS); }
GM_HLE_VOID(fn_2_FB850, A(0), MGWM_SIZE) { mgwm_initializeState_PlayWait(GM_PASS); }
GM_HLE_VOID(fn_2_FB870, A(0), MGWM_SIZE) { mgwm_finalizeState_PlayWait(GM_PASS); }
GM_HLE_VOID(fn_2_FB880, A(0), MGWM_SIZE) { mgwm_executeState_PlayWait(GM_PASS); }
GM_HLE_VOID(fn_2_FB8B0, A(0), MGWM_SIZE) { mgwm_initializeState_PlayMove(GM_PASS); }
GM_HLE_VOID(fn_2_FB960, A(0), MGWM_SIZE) { mgwm_finalizeState_PlayMove(GM_PASS); }
GM_HLE_VOID(fn_2_FB970, A(0), MGWM_SIZE) { mgwm_executeState_PlayMove(GM_PASS); }
GM_HLE_VOID(fn_2_FBBA0, A(0), MGWM_SIZE) { mgwm_69350(GM_PASS); }
GM_HLE_VOID(fn_2_FBC80, A(0), MGWM_SIZE) { mgwm_69430(GM_PASS); }
GM_HLE_VOID(fn_2_FBCA0, A(0), MGWM_SIZE) { mgwm_69450(GM_PASS); }
GM_HLE_VOID(fn_2_FBD90, A(0), MGWM_SIZE) { mgwm_effect_9540(GM_PASS); }
GM_HLE_VOID(fn_2_FBE70, A(0), MGWM_SIZE) { mgwm_effect_9620(GM_PASS); }
GM_HLE_VOID(fn_2_FBEE0, A(0), MGWM_SIZE) { mgwm_initializeState_ForceTurnUp(GM_PASS); }
GM_HLE_VOID(fn_2_FBF00, A(0), MGWM_SIZE) { mgwm_executeState_ForceTurnUp(GM_PASS); }
GM_HLE_VOID(fn_2_FC060, A(0), MGWM_SIZE) { mgwm_finalizeState_ForceTurnUp(GM_PASS); }
GM_HLE_VOID(fn_2_FC070, A(0), MGWM_SIZE) { mgwm_initializeState_ShowRuleWait(GM_PASS); }
GM_HLE_VOID(fn_2_FC080, A(0), MGWM_SIZE) { mgwm_executeState_ShowRuleWait(GM_PASS); }
GM_HLE_VOID(fn_2_FC140, A(0), MGWM_SIZE) { mgwm_finalizeState_ShowRuleWait(GM_PASS); }
GM_HLE_VOID(fn_2_FC150, A(0), MGWM_SIZE) { mgwm_initializeState_ShowResultWait(GM_PASS); }
GM_HLE_VOID(fn_2_FC160, A(0), MGWM_SIZE) { mgwm_executeState_ShowResultWait(GM_PASS); }
GM_HLE_VOID(fn_2_FC170, A(0), MGWM_SIZE) { mgwm_finalizeState_ShowResultWait(GM_PASS); }
GM_HLE_INT (fn_2_FC180, A(0), MGWM_SIZE) { mgwm_69930(GM_PASS); }
GM_HLE_INT (fn_2_FC240, A(0), MGWM_SIZE) { mgwm_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_FC320, A(0), MGWM_SIZE) { mgwm_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_FC8A0, A(0), MGWMM_SIZE) { mgwmm_build(GM_PASS); }
GM_HLE_VOID(fn_2_FC8D0, A(0), MGWMMO_SIZE) { mgwmmo_build(GM_PASS); }
GM_HLE_INT (fn_2_FC900, A(0), MGWMMO_SIZE) { mgwmm_ctor(GM_PASS); }
GM_HLE_INT (fn_2_FC960, A(0), MGWMMO_SIZE) { mgwmmo_stateIf9C0_dtor(GM_PASS); }
GM_HLE_INT (fn_2_FC970, A(0), MGWMMO_SIZE) { mgwmmo_6a120(GM_PASS); }
GM_HLE_INT (fn_2_FC9C0, A(0), MGWMMO_SIZE) { mgwmmo_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_FCB10, A(0), MGWMMO_SIZE) { mgwmmo_6a2c0(GM_PASS); }
GM_HLE_INT (fn_2_FCB40, A(0), MGWMMO_SIZE) { mgwmmo_6a2f0(GM_PASS); }
GM_HLE_INT (fn_2_FCB80, A(0), MGWMMO_SIZE) { mgwmmo_GetActorType(GM_PASS); }
GM_HLE_INT (fn_2_FCBF0, A(0), MGWMMO_SIZE) { mgwmmo_setEatMouth(GM_PASS); }
GM_HLE_INT (fn_2_FCC50, A(0), MGWMMO_SIZE) { mgwmmo_funsuiMoveX(GM_PASS); }
GM_HLE_INT (fn_2_FCC90, A(0), MGWMMO_SIZE) { mgwmmo_poisonSplashEffect(GM_PASS); }
GM_HLE_VOID(fn_2_FCCD0, A(0), MGWMMO_SIZE) { mgwmmo_create(GM_PASS); }
GM_HLE_INT (fn_2_FCDE0, A(0), MGWMMO_SIZE) { mgwmmo_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_FCE20, A(0), MGWMMO_SIZE) { mgwmmo_execute(GM_PASS); }
GM_HLE_VOID(fn_2_FCE50, A(0), MGWMMO_SIZE) { mgwmmo_setEatGlupDown(GM_PASS); }
GM_HLE_INT (fn_2_FCE60, A(0), MGWMMO_SIZE) { mgwmmo_6a610(GM_PASS); }
GM_HLE_VOID(fn_2_FCE70, A(0), MGWMMO_SIZE) { mgwmmo_6a620(GM_PASS); }
GM_HLE_VOID(fn_2_FCED0, A(0), MGWMMO_SIZE) { mgwmmo_6a680(GM_PASS); }
GM_HLE_VOID(fn_2_FD1F0, A(0), MGWMMO_SIZE) { mgwmmo_6a9a0(GM_PASS); }
GM_HLE_VOID(fn_2_FD2B0, A(0), MGWMMO_SIZE) { mgwmmo_6aa60(GM_PASS); }
GM_HLE_VOID(fn_2_FD320, A(0), MGWMMO_SIZE) { mgwmmo_6aad0(GM_PASS); }
GM_HLE_VOID(fn_2_FD3F0, A(0), MGWMMO_SIZE) { mgwmmo_6aba0(GM_PASS); }
GM_HLE_VOID(fn_2_FD5C0, A(0), MGWMMO_SIZE) { mgwmmo_6ad70(GM_PASS); }
GM_HLE_VOID(fn_2_FD680, A(0), MGWMMO_SIZE) { mgwmmo_6ae30(GM_PASS); }
GM_HLE_VOID(fn_2_FD700, A(0), MGWMMO_SIZE) { mgwmmo_6aeb0(GM_PASS); }
GM_HLE_VOID(fn_2_FDA90, A(0), MGWMMO_SIZE) { mgwmmo_6b240(GM_PASS); }
GM_HLE_INT (fn_2_FDB30, A(0), MGWMMO_SIZE) { mgwmmo_6b2e0(GM_PASS); }
GM_HLE_VOID(fn_2_FDB80, A(0), MGWMMO_SIZE) { mgwmmo_6b330(GM_PASS); }
GM_HLE_VOID(fn_2_FDB90, A(0), MGWMMO_SIZE) { mgwmmo_initializeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_FDBD0, A(0), MGWMMO_SIZE) { mgwmmo_executeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_FDBF4, A(0), MGWMMO_SIZE) { mgwmmo_noop_6b3a4(GM_PASS); }
GM_HLE_VOID(fn_2_FDC00, A(0), MGWMMO_SIZE) { mgwmmo_removeCc(GM_PASS); }
GM_HLE_VOID(fn_2_FDC10, A(0), MGWMMO_SIZE) { mgwmmo_finalizeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_FDC20, A(0), MGWMMO_SIZE) { mgwmmo_initializeState_ShowRule(GM_PASS); }
GM_HLE_VOID(fn_2_FDC30, A(0), MGWMMO_SIZE) { mgwmmo_executeState_ShowRule(GM_PASS); }
GM_HLE_VOID(fn_2_FDE50, A(0), MGWMMO_SIZE) { mgwmmo_finalizeState_ShowRule(GM_PASS); }
GM_HLE_VOID(fn_2_FDE60, A(0), MGWMMO_SIZE) { mgwmmo_initializeState_Play(GM_PASS); }
GM_HLE_VOID(fn_2_FDF00, A(0), MGWMMO_SIZE) { mgwmmo_executeState_Play(GM_PASS); }
GM_HLE_VOID(fn_2_FE040, A(0), MGWMMO_SIZE) { mgwmmo_finalizeState_Play(GM_PASS); }
GM_HLE_VOID(fn_2_FE050, A(0), MGWMMO_SIZE) { mgwmmo_6b800(GM_PASS); }
GM_HLE_VOID(fn_2_FE0F0, A(0), MGWMMO_SIZE) { mgwmmo_6b8a0(GM_PASS); }
GM_HLE_INT (fn_2_FE170, A(0), MGWMMO_SIZE) { mgwmmo_6b920(GM_PASS); }
GM_HLE_VOID(fn_2_FE1F0, A(0), MGWMMO_SIZE) { mgwmmo_6b9a0(GM_PASS); }
GM_HLE_VOID(fn_2_FE2D0, A(0), MGWMMO_SIZE) { mgwmmo_initializeState_AllTurnUp(GM_PASS); }
GM_HLE_VOID(fn_2_FE360, A(0), MGWMMO_SIZE) { mgwmmo_executeState_AllTurnUp(GM_PASS); }
GM_HLE_VOID(fn_2_FE6E0, A(0), MGWMMO_SIZE) { mgwmmo_finalizeState_AllTurnUp(GM_PASS); }
GM_HLE_VOID(fn_2_FE6F0, A(0), MGWMMO_SIZE) { mgwmmo_initializeState_ShowResult(GM_PASS); }
GM_HLE_VOID(fn_2_FE740, A(0), MGWMMO_SIZE) { mgwmmo_executeState_ShowResult(GM_PASS); }
GM_HLE_VOID(fn_2_FE900, A(0), MGWMMO_SIZE) { mgwmmo_finalizeState_ShowResult(GM_PASS); }
GM_HLE_INT (fn_2_FE910, A(0), MGWMMO_SIZE) { mgwmmo_6c0c0(GM_PASS); }
GM_HLE_INT (fn_2_FE970, A(0), MGWMMO_SIZE) { mgwmmo_dtor(GM_PASS); }
GM_HLE_INT (fn_2_FEA90, A(0), MGWMMO_SIZE) { mgwmmo_cancelFunsuiActUpper(GM_PASS); }
GM_HLE_VOID(fn_2_FEAF0, A(0), MGWMMO_SIZE) { mgwmmo_cancelFunsuiActSide(GM_PASS); }
GM_HLE_VOID(fn_2_FEB00, A(0), MGWMMO_SIZE) { mgwmmo_6c2b0(GM_PASS); }
GM_HLE_VOID(fn_2_FEB20, A(0), MGWMMO_SIZE) { mgwmmo_6c2d0(GM_PASS); }
GM_HLE_VOID(fn_2_FEB40, A(0), MGWMMO_SIZE) { mgwmmo_6c2f0(GM_PASS); }
GM_HLE_VOID(fn_2_FEB60, A(0), MGWMMO_SIZE) { mgwmmo_setEatSpitOut(GM_PASS); }
GM_HLE_VOID(fn_2_FEB70, A(0), MGWMMO_SIZE) { mgwmmo_eatMove(GM_PASS); }
GM_HLE_VOID(fn_2_FEB80, A(0), MGWMMO_SIZE) { mgwmmo_reviveCc(GM_PASS); }
GM_HLE_VOID(fn_2_FEB90, A(0), MGWMMO_SIZE) { mgwmmo_setAfterEatScale(GM_PASS); }
GM_HLE_VOID(fn_2_FEBA0, A(0), MGWMMO_SIZE) { mgwmmo_calcSpitOutPos(GM_PASS); }
GM_HLE_VOID(fn_2_FEBB0, A(0), MGWMMO_SIZE) { mgwmmo_calcEatScaleRate(GM_PASS); }
GM_HLE_VOID(fn_2_FEBC0, A(0), MGWMMO_SIZE) { mgwmmo_calcEatInScale(GM_PASS); }
GM_HLE_VOID(fn_2_FEC60, A(0), MGWMMO_SIZE) { mgwmmo_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj12)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-12.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O12_SCRATCH          0x80380000u
#define O12_SCRATCH_LEN      0x2000
#define O12_S_PTR            (O12_SCRATCH + 0x1FF0)
#define O12_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O12_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O12_LOWMEM_LEN       0x20000
static const gm_test_t o12_tests[] = {
    GM_TEST(fn_2_EF870, 0, "i"), GM_TEST(fn_2_EF890, 0, ""), GM_TEST(fn_2_EF960, 0, ""), GM_TEST(fn_2_EF9D0, 0, ""),
    GM_TEST(fn_2_EF9E0, 0, ""), GM_TEST(fn_2_EFA00, 0, ""), GM_TEST(fn_2_F1210, 0, ""), GM_TEST(fn_2_F1350, 0, ""),
    GM_TEST(fn_2_F1430, 0, ""), GM_TEST(fn_2_F14D0, 0, ""), GM_TEST(fn_2_F14E0, 0, ""), GM_TEST(fn_2_F1518, 0, ""),
    GM_TEST(fn_2_F1C00, 0, ""), GM_TEST(fn_2_F1D30, 0, ""), GM_TEST(fn_2_F1D40, 0, ""), GM_TEST(fn_2_F22F0, 0, ""),
    GM_TEST(fn_2_F23F0, 0, ""), GM_TEST(fn_2_F2400, 0, ""), GM_TEST(fn_2_F2850, 0, ""), GM_TEST(fn_2_F2860, 0, ""),
    GM_TEST(fn_2_F28F0, 0, ""), GM_TEST(fn_2_F2900, 0, ""), GM_TEST(fn_2_F4320, 0, ""), GM_TEST(fn_2_F4420, 0, ""),
    GM_TEST(fn_2_F49C0, 0, "i"), GM_TEST(fn_2_F49E0, 0, ""), GM_TEST(fn_2_F4B50, 0, ""), GM_TEST(fn_2_F5180, 0, ""),
    GM_TEST(fn_2_F5940, 0, ""), GM_TEST(fn_2_F5950, 0, ""), GM_TEST(fn_2_F5BE0, 0, ""), GM_TEST(fn_2_F6730, 0, ""),
    GM_TEST(fn_2_F67C0, 0, ""), GM_TEST(fn_2_F6850, 0, ""), GM_TEST(fn_2_F6860, 0, ""), GM_TEST(fn_2_F68F0, 0, ""),
    GM_TEST(fn_2_F6900, 0, ""), GM_TEST(fn_2_F6910, 0, ""), GM_TEST(fn_2_F6920, 0, ""), GM_TEST(fn_2_F69A0, 0, ""),
    GM_TEST(fn_2_F69B0, 0, ""), GM_TEST(fn_2_F69C0, 0, ""), GM_TEST(fn_2_F6D20, 0, ""), GM_TEST(fn_2_F6D30, 0, ""),
    GM_TEST(fn_2_F6D40, 0, ""), GM_TEST(fn_2_F6D50, 0, ""), GM_TEST(fn_2_F6D60, 0, ""), GM_TEST(fn_2_F6D70, 0, ""),
    GM_TEST(fn_2_F6D80, 0, ""), GM_TEST(fn_2_F6D90, 0, ""), GM_TEST(fn_2_F6DA0, 0, ""), GM_TEST(fn_2_F6DB0, 0, ""),
    GM_TEST(fn_2_F79F0, 0, ""), GM_TEST(fn_2_F7A34, 0, ""), GM_TEST(fn_2_F7A40, 0, ""), GM_TEST(fn_2_F7A50, 0, "iP"),
    GM_TEST(fn_2_F7E80, 0, ""), GM_TEST(fn_2_F7E90, 0, ""), GM_TEST(fn_2_F7EA0, 0, ""), GM_TEST(fn_2_F7EB0, 0, ""),
    GM_TEST(fn_2_F8660, 0, ""), GM_TEST(fn_2_F8A10, 0, ""), GM_TEST(fn_2_F8D90, 0, "Pi"), GM_TEST(fn_2_F8E50, 0, "Pi"),
    GM_TEST(fn_2_F8EA0, 0, "i"), GM_TEST(fn_2_F8EB0, 0, "P"), GM_TEST(fn_2_F9120, 0, ""), GM_TEST(fn_2_F9280, 0, ""),
    GM_TEST(fn_2_F94E0, 0, ""), GM_TEST(fn_2_F9630, 0, "i"), GM_TEST(fn_2_FA2A0, 0, ""), GM_TEST(fn_2_FA3D0, 0, ""),
    GM_TEST(fn_2_FADE0, 0, ""), GM_TEST(fn_2_FB2B0, 0, ""), GM_TEST(fn_2_FB870, 0, ""), GM_TEST(fn_2_FB960, 0, ""),
    GM_TEST(fn_2_FC060, 0, ""), GM_TEST(fn_2_FC070, 0, ""), GM_TEST(fn_2_FC140, 0, ""), GM_TEST(fn_2_FC150, 0, ""),
    GM_TEST(fn_2_FC160, 0, ""), GM_TEST(fn_2_FC170, 0, ""), GM_TEST(fn_2_FC960, 0, ""), GM_TEST(fn_2_FCB10, 0, "ii"),
    GM_TEST(fn_2_FCE60, 0, ""), GM_TEST(fn_2_FCE70, 0, "ii"), GM_TEST(fn_2_FD1F0, 0, "ii"), GM_TEST(fn_2_FDB30, 0, "Pi"),
    GM_TEST(fn_2_FDB80, 0, "i"), GM_TEST(fn_2_FDBF4, 0, ""), GM_TEST(fn_2_FDC10, 0, ""), GM_TEST(fn_2_FDC20, 0, ""),
    GM_TEST(fn_2_FDE50, 0, ""), GM_TEST(fn_2_FE040, 0, ""), GM_TEST(fn_2_FE6E0, 0, ""), GM_TEST(fn_2_FE900, 0, ""),
    GM_TEST(fn_2_FEAF0, 0, "i"),
};
static void o12_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O12_SCRATCH_LEN; a += 4)
        gm_set_u32(O12_SCRATCH + a, gm_rand() % 2 ? O12_SCRATCH + (gm_rand() % O12_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o12_arg(char k) {
    if (k == 'P') return O12_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o12_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj12")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O12_SCRATCH, O12_SCRATCH_LEN, O12_LOWMEM, O12_LOWMEM_LEN };
    const gm_selftest_t t = { "obj12", o12_tests, (int)(sizeof o12_tests / sizeof *o12_tests), 300, r, 2, o12_randomize, o12_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
