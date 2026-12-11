/* gm_obj_03.c - d_basesNP's stage-object units (linked 0x807D5B10-0x807E38AF), the profiles built
 * at 0x807D5B10-0x807E2050: daWaterBubble_c (AC_WATER_BUBBLE), daCageBlock_c (CAGE_BLOCK),
 * daCannonPipe_c (CANNON_PIPE), daCastleBossDoor_c / daCastleBossKey_c (the castles' boss door and
 * key), daCastleKokoopaDemo1st_c / 2nd_c (CASTLE_KOKOOPA_DEMO_1ST / _2ND: the Koopalings' castle
 * scenes), daCastleLemmyBall_c / daCastleLemmyThrowBall_c (Lemmy's balls), daChengeBlock_c
 * (AC_CHENGE_BLOCK), daChoropooShadow_c (CHOROPOO_SHADOW) and daChukanPoint_c (CHUKAN_POINT: the
 * midway flag): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_obj-03.md). Functions that were in gm_bs_bases.c (the module's transliteration) or
 * recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daWaterBubble_c, daCageBlock_c, daChengeBlock_c); the virtuals by their vtable slots
 * (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's from NSMBW-Decomp's d_enemy.hpp); the rest
 * by use (a name whose comment starts "probably" is a reading of its calls and fields, not of
 * every branch; "not read further" lists what a function calls and reads). No upstream source for
 * these. Not here: the StateID template copies (gm_state_ids.c) and two functions rt_lyt.c owns.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define WB_SIZE             984         /* daWaterBubble_c */
#define CG_SIZE             2416        /* daCageBlock_c */
#define CP_SIZE             1904        /* daCannonPipe_c */
#define CBD_SIZE            1664        /* daCastleBossDoor_c */
#define CBK_SIZE            2416        /* daCastleBossKey_c */
#define KD1_SIZE            1424        /* daCastleKokoopaDemo1st_c */
#define KD2_SIZE            1088        /* daCastleKokoopaDemo2nd_c */
#define LB_SIZE             3104        /* daCastleLemmyBall_c */
#define LTB_SIZE            1784        /* daCastleLemmyThrowBall_c */
#define CHB_SIZE            960         /* daChengeBlock_c */
#define CHS_SIZE            1416        /* daChoropooShadow_c */
#define CK_SIZE             1248        /* daChukanPoint_c */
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
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
#define AC_VISIBLE          292         /* dBaseActor_c: bool mVisible (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define CBD_BSS_7560        0x80997560u /* (daCastleBossDoor_c's bss, by use) */
#define CBD_DATA_64E0       0x809564E0u /* (daCastleBossDoor_c's data, by use) */
#define CBD_DATA_6880       0x80956880u /* (daCastleBossDoor_c's data, by use) */
#define CBD_PROFILE         0x80956478u /* the profile CASTLE_BOSS_DOOR (its build first) and the unit's data after it */
#define CBD_RO_64E8         0x809364E8u /* (daCastleBossDoor_c's rodata, by use) */
#define CBD_SID_DEMODOWN    0x809975ACu /* daCastleBossDoor_c StateID_DemoDown (sFStateID_c, its static init) */
#define CBD_SID_DEMOUP      0x809975ECu /* daCastleBossDoor_c StateID_DemoUp (sFStateID_c, its static init) */
#define CBD_SID_DEMOWAIT    0x8099756Cu /* daCastleBossDoor_c StateID_DemoWait (sFStateID_c, its static init) */
#define CBD_VTABLE          0x809564F0u /* daCastleBossDoor_c's vtable */
#define CBK_BSS_7620        0x80997620u /* (daCastleBossKey_c's bss, by use) */
#define CBK_DATA_68F4       0x809568F4u /* (daCastleBossKey_c's data, by use) */
#define CBK_DATA_6920       0x80956920u /* (daCastleBossKey_c's data, by use) */
#define CBK_DATA_6930       0x80956930u /* (daCastleBossKey_c's data, by use) */
#define CBK_DATA_6940       0x80956940u /* (daCastleBossKey_c's data, by use) */
#define CBK_DATA_6950       0x80956950u /* (daCastleBossKey_c's data, by use) */
#define CBK_DATA_6DF4       0x80956DF4u /* (daCastleBossKey_c's data, by use) */
#define CBK_PROFILE         0x809568E8u /* the profile CASTLE_BOSS_KEY (its build first) and the unit's data after it */
#define CBK_RO_6538         0x80936538u /* (daCastleBossKey_c's rodata, by use) */
#define CBK_SID_DEMOCATCH   0x80997730u /* daCastleBossKey_c StateID_DemoCatch (sFStateID_c, its static init) */
#define CBK_SID_DEMOFALL    0x80997670u /* daCastleBossKey_c StateID_DemoFall (sFStateID_c, its static init) */
#define CBK_SID_DEMOFLAUNT  0x80997770u /* daCastleBossKey_c StateID_DemoFlaunt (sFStateID_c, its static init) */
#define CBK_SID_DEMOINVISIBLE 0x809977B0u /* daCastleBossKey_c StateID_DemoInvisible (sFStateID_c, its static init) */
#define CBK_SID_DEMOWAFT    0x809976B0u /* daCastleBossKey_c StateID_DemoWaft (sFStateID_c, its static init) */
#define CBK_SID_DEMOWAIT    0x80997630u /* daCastleBossKey_c StateID_DemoWait (sFStateID_c, its static init) */
#define CBK_VTABLE          0x80956960u /* daCastleBossKey_c's vtable */
#define CG_BSS_71A0         0x809971A0u /* (daCageBlock_c's bss, by use) */
#define CG_BSS_71B0         0x809971B0u /* (daCageBlock_c's bss, by use) */
#define CG_BSS_71F0         0x809971F0u /* (daCageBlock_c's bss, by use) */
#define CG_BSS_7240         0x80997240u /* (daCageBlock_c's bss, by use) */
#define CG_BSS_7280         0x80997280u /* (daCageBlock_c's bss, by use) */
#define CG_BSS_72C0         0x809972C0u /* (daCageBlock_c's bss, by use) */
#define CG_DATA_5DC0        0x80955DC0u /* (daCageBlock_c's data, by use) */
#define CG_DATA_5DE0        0x80955DE0u /* (daCageBlock_c's data, by use) */
#define CG_RO_63D0          0x809363D0u /* (daCageBlock_c's rodata, by use) */
#define CG_VTABLE           0x80955DF0u /* daCageBlock_c's vtable */
#define CHB_RO_6878         0x80936878u /* (daChengeBlock_c's rodata, by use) */
#define CHB_VTABLE          0x809580B4u /* daChengeBlock_c's vtable */
#define CHS_BSS_7D70        0x80997D70u /* (daChoropooShadow_c's bss, by use) */
#define CHS_DATA_8490       0x80958490u /* (daChoropooShadow_c's data, by use) */
#define CHS_PROFILE         0x80958188u /* the profile CHOROPOO_SHADOW (its build first) and the unit's data after it */
#define CHS_RO_6898         0x80936898u /* (daChoropooShadow_c's rodata, by use) */
#define CHS_VTABLE          0x809581C8u /* daChoropooShadow_c's vtable */
#define CK_BSS_7DB0         0x80997DB0u /* (daChukanPoint_c's bss, by use) */
#define CK_DATA_1528        0x80951528u /* (daChukanPoint_c's data, by use) */
#define CK_DATA_8500        0x80958500u /* (daChukanPoint_c's data, by use) */
#define CK_DATA_8514        0x80958514u /* (daChukanPoint_c's data, by use) */
#define CK_DATA_8730        0x80958730u /* (daChukanPoint_c's data, by use) */
#define CK_DATA_8764        0x80958764u /* (daChukanPoint_c's data, by use) */
#define CK_PROFILE          0x809584C8u /* the profile CHUKAN_POINT (its build first) and the unit's data after it */
#define CK_RO_68A8          0x809368A8u /* (daChukanPoint_c's rodata, by use) */
#define CK_SID_SEASWING     0x80997E80u /* daChukanPoint_c StateID_SeaSwing (sFStateID_c, its static init) */
#define CK_SID_SEAWAIT      0x80997E40u /* daChukanPoint_c StateID_SeaWait (sFStateID_c, its static init) */
#define CK_SID_SWING        0x80997E00u /* daChukanPoint_c StateID_Swing (sFStateID_c, its static init) */
#define CK_SID_WAIT         0x80997DC0u /* daChukanPoint_c StateID_Wait (sFStateID_c, its static init) */
#define CK_VTABLE           0x80958520u /* daChukanPoint_c's vtable */
#define CP_BSS_7320         0x80997320u /* (daCannonPipe_c's bss, by use) */
#define CP_BSS_7528         0x80997528u /* (daCannonPipe_c's bss, by use) */
#define CP_DATA_6128        0x80956128u /* (daCannonPipe_c's data, by use) */
#define CP_DATA_6440        0x80956440u /* (daCannonPipe_c's data, by use) */
#define CP_PROFILE          0x80955EF8u /* the profile CANNON_PIPE (its build first) and the unit's data after it */
#define CP_RO_6450          0x80936450u /* (daCannonPipe_c's rodata, by use) */
#define CP_SID_CANNONSET    0x809973F0u /* daCannonPipe_c StateID_CannonSet (sFStateID_c, its static init) */
#define CP_SID_CANSTWAIT    0x809973B0u /* daCannonPipe_c StateID_CanstWait (sFStateID_c, its static init) */
#define CP_SID_PILDERON     0x80997370u /* daCannonPipe_c StateID_PilderOn (sFStateID_c, its static init) */
#define CP_SID_RETURN       0x809974F0u /* daCannonPipe_c StateID_Return (sFStateID_c, its static init) */
#define CP_SID_WAIT         0x80997330u /* daCannonPipe_c StateID_Wait (sFStateID_c, its static init) */
#define CP_SID_WAITSHOOT    0x809974B0u /* daCannonPipe_c StateID_WaitShoot (sFStateID_c, its static init) */
#define CP_SID_WAITSHOOT2   0x80997470u /* daCannonPipe_c StateID_WaitShoot2 (sFStateID_c, its static init) */
#define CP_SID_WAITSHOOT3   0x80997430u /* daCannonPipe_c StateID_WaitShoot3 (sFStateID_c, its static init) */
#define CP_STATE_FCT_VT     0x809560F8u /* sFStateFct_c<daCannonPipe_c>'s vtable */
#define CP_STATE_MGR_VT_6018 0x80956018u /* dStateMgr_c<daCannonPipe_c>'s vtable */
#define CP_STATE_MGR_VT_6058 0x80956058u /* dStateMgr_c<daCannonPipe_c>'s vtable */
#define CP_STATE_MGR_VT_6098 0x80956098u /* dStateMgr_c<daCannonPipe_c>'s vtable */
#define CP_STATE_MGR_VT_60C8 0x809560C8u /* dStateMgr_c<daCannonPipe_c>'s vtable */
#define CP_STATE_VT         0x80956110u /* sFState_c<daCannonPipe_c>'s vtable */
#define CP_VTABLE           0x80955F40u /* daCannonPipe_c's vtable */
#define DAPYDEMOMNG_C_MSPINSTANCE 0x80429C94u /* daPyDemoMng_c::mspInstance */
#define DAPYMNG_C_MACTPLAYERINFO 0x80429CA8u /* daPyMng_c::mActPlayerInfo */
#define DAPYMNG_C_MNUM      0x80429CA0u /* daPyMng_c::mNum */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_CTR_C___CT      0x8007F7A0u /* dBg_ctr_c::__ct */
#define DBG_CTR_C___DT      0x8007F810u /* dBg_ctr_c::__dt */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define DSCSTAGE_C_M_EXEFRAME 0x8042A200u /* dScStage_c::m_exeFrame */
#define DSCSTAGE_C_M_KOOPAJRESCAPE 0x8042A227u /* dScStage_c::m_KoopaJrEscape */
#define DSTAGEACTORMGR_C_INSTANCE 0x80429D48u /* dStageActorMgr_c::instance */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_803074A8          0x803074A8u /* (by use) */
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80350068          0x80350068u /* (by use) */
#define D_803526B0          0x803526B0u /* (by use) */
#define D_803526F0          0x803526F0u /* (by use) */
#define D_80352730          0x80352730u /* (by use) */
#define D_80358584          0x80358584u /* (by use) */
#define D_80358704          0x80358704u /* (by use) */
#define D_80429010          0x80429010u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429E18          0x80429E18u /* (by use) */
#define D_80429F30          0x80429F30u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_807C4890          0x807C4890u /* (by use) */
#define D_807C95E0          0x807C95E0u /* (by use) */
#define D_807DD990          0x807DD990u /* (by use) */
#define D_807E10E0          0x807E10E0u /* (by use) */
#define D_807E1ED0          0x807E1ED0u /* (by use) */
#define FN_CG_D6310         0x807D6310u /* cg_d6310 (a function pointer) */
#define FN_CG_D6330         0x807D6330u /* cg_d6330 (a function pointer) */
#define FN_CG_D6370         0x807D6370u /* cg_d6370 (a function pointer) */
#define FN_CG_D6390         0x807D6390u /* cg_d6390 (a function pointer) */
#define FN_CG_D63B0         0x807D63B0u /* cg_d63b0 (a function pointer) */
#define FN_CG_D63D0         0x807D63D0u /* cg_d63d0 (a function pointer) */
#define FN_CP_D6860         0x807D6860u /* cp_d6860 (a function pointer) */
#define FN_CP_D7450         0x807D7450u /* cp_d7450 (a function pointer) */
#define FN_KD1_DC9A0        0x807DC9A0u /* kd1_dc9a0 (a function pointer) */
#define FN_LB_E0220         0x807E0220u /* lb_e0220 (a function pointer) */
#define FN_LB_E02D0         0x807E02D0u /* lb_e02d0 (a function pointer) */
#define FN_LB_STATEIF7C40_DTOR 0x807E01B0u /* lb_stateIf7C40_dtor (a function pointer) */
#define FN_LB_STATEIF7C80_DTOR 0x807E0270u /* lb_stateIf7C80_dtor (a function pointer) */
#define FN_LTB_E0760        0x807E0760u /* ltb_e0760 (a function pointer) */
#define FN_LTB_E0800        0x807E0800u /* ltb_e0800 (a function pointer) */
#define FN_LTB_E08A0        0x807E08A0u /* ltb_e08a0 (a function pointer) */
#define FN_LTB_E1060        0x807E1060u /* ltb_e1060 (a function pointer) */
#define FORCE_LIST_DTOR     0x80776060u /* dWmLib::ForceInCourseList_t::~ForceInCourseList_t, the COLLECTION_COIN unit's copy (gm_coin_course.c) */
#define F_0                 0x809364B8u /* 0f */
#define F_0_00390625        0x809365BCu /* 0.00390625f */
#define F_0_01              0x809365C8u /* 0.01f */
#define F_0_0133333         0x809367BCu /* 0.0133333f */
#define F_0_01_6860         0x80936860u /* 0.01f */
#define F_0_5               0x80936908u /* 0.5f */
#define F_0_6518            0x80936518u /* 0f */
#define F_0_65A0            0x809365A0u /* 0f */
#define F_0_674C            0x8093674Cu /* 0f */
#define F_0_681C            0x8093681Cu /* 0f */
#define F_0_68DC            0x809368DCu /* 0f */
#define F_0_75              0x809364D8u /* 0.75f */
#define F_1                 0x809364D4u /* 1f */
#define F_16                0x8042B7D4u /* 16f */
#define F_1600              0x809365C0u /* 1600f */
#define F_16_661C           0x8093661Cu /* 16f */
#define F_16_68F4           0x809368F4u /* 16f */
#define F_16_B7D8           0x8042B7D8u /* 16f */
#define F_182_044           0x8042DCDCu /* 182.044f */
#define F_1_2               0x80936710u /* 1.2f */
#define F_1_2_67F0          0x809367F0u /* 1.2f */
#define F_1_2_6864          0x80936864u /* 1.2f */
#define F_1_3               0x80936868u /* 1.3f */
#define F_1_65CC            0x809365CCu /* 1f */
#define F_1_6748            0x80936748u /* 1f */
#define F_1_68D8            0x809368D8u /* 1f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_2_4               0x8093678Cu /* 2.4f */
#define F_2_7               0x80936784u /* 2.7f */
#define F_2_8               0x80936788u /* 2.8f */
#define F_32                0x8042B7D0u /* 32f */
#define F_32_6618           0x80936618u /* 32f */
#define F_32_68F8           0x809368F8u /* 32f */
#define F_3_3               0x80936790u /* 3.3f */
#define F_5500              0x80936794u /* 5500f */
#define F_60                0x8093690Cu /* 60f */
#define F_80                0x8042BB08u /* 80f */
#define F_8_3125            0x80936450u /* 8.3125f */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define KD1_BSS_7810        0x80997810u /* (daCastleKokoopaDemo1st_c's bss, by use) */
#define KD1_BSS_9C6C        0x80999C6Cu /* (daCastleKokoopaDemo1st_c's bss, by use) */
#define KD1_BSS_9CAC        0x80999CACu /* (daCastleKokoopaDemo1st_c's bss, by use) */
#define KD1_DATA_6E28       0x80956E28u /* (daCastleKokoopaDemo1st_c's data, by use) */
#define KD1_DATA_6E38       0x80956E38u /* (daCastleKokoopaDemo1st_c's data, by use) */
#define KD1_DATA_6E68       0x80956E68u /* (daCastleKokoopaDemo1st_c's data, by use) */
#define KD1_DATA_6F48       0x80956F48u /* (daCastleKokoopaDemo1st_c's data, by use) */
#define KD1_DATA_71D4       0x809571D4u /* (daCastleKokoopaDemo1st_c's data, by use) */
#define KD1_RO_65E0         0x809365E0u /* (daCastleKokoopaDemo1st_c's rodata, by use) */
#define KD1_RO_6644         0x80936644u /* (daCastleKokoopaDemo1st_c's rodata, by use) */
#define KD1_SID_BATTLEEDDEMO 0x809978ACu /* daCastleKokoopaDemo1st_c StateID_BattleEdDemo (sFStateID_c, its static init) */
#define KD1_VTABLE          0x80956FA0u /* daCastleKokoopaDemo1st_c's vtable */
#define KD2_BSS_78E0        0x809978E0u /* (daCastleKokoopaDemo2nd_c's bss, by use) */
#define KD2_BSS_A7F0        0x8099A7F0u /* (daCastleKokoopaDemo2nd_c's bss, by use) */
#define KD2_BSS_A8B0        0x8099A8B0u /* (daCastleKokoopaDemo2nd_c's bss, by use) */
#define KD2_BSS_E234        0x8099E234u /* (daCastleKokoopaDemo2nd_c's bss, by use) */
#define KD2_BSS_E274        0x8099E274u /* (daCastleKokoopaDemo2nd_c's bss, by use) */
#define KD2_DATA_73E8       0x809573E8u /* (daCastleKokoopaDemo2nd_c's data, by use) */
#define KD2_PROFILE         0x80957240u /* the profile CASTLE_KOKOOPA_DEMO_2ND (its build first) and the unit's data after it */
#define KD2_RO_66B8         0x809366B8u /* (daCastleKokoopaDemo2nd_c's rodata, by use) */
#define KD2_SID_DEMOST      0x809978ECu /* daCastleKokoopaDemo2nd_c StateID_DemoSt (sFStateID_c, its static init) */
#define KD2_VTABLE          0x80957250u /* daCastleKokoopaDemo2nd_c's vtable */
#define LB_BSS_7920         0x80997920u /* (daCastleLemmyBall_c's bss, by use) */
#define LB_BSS_792C         0x8099792Cu /* (daCastleLemmyBall_c's bss, by use) */
#define LB_BSS_7958         0x80997958u /* (daCastleLemmyBall_c's bss, by use) */
#define LB_BSS_AB2C         0x8099AB2Cu /* (daCastleLemmyBall_c's bss, by use) */
#define LB_BSS_AD2C         0x8099AD2Cu /* (daCastleLemmyBall_c's bss, by use) */
#define LB_DATA_1528        0x80951528u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_2F10        0x80962F10u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_5890        0x80965890u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_5C00        0x80965C00u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_7470        0x80957470u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_7504        0x80957504u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_7540        0x80957540u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_7554        0x80957554u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_7560        0x80957560u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_7570        0x80957570u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_757C        0x8095757Cu /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_7C0C        0x80957C0Cu /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_7C40        0x80957C40u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_7C4C        0x80957C4Cu /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_7C80        0x80957C80u /* (daCastleLemmyBall_c's data, by use) */
#define LB_DATA_FDD0        0x8094FDD0u /* (daCastleLemmyBall_c's data, by use) */
#define LB_PROFILE          0x80957450u /* the profile CASTLE_LEMMY_BALL (its build first) and the unit's data after it */
#define LB_RO_6710          0x80936710u /* (daCastleLemmyBall_c's rodata, by use) */
#define LB_VTABLE           0x80957590u /* daCastleLemmyBall_c's vtable */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define LTB_BSS_7C08        0x80997C08u /* (daCastleLemmyThrowBall_c's bss, by use) */
#define LTB_BSS_7C14        0x80997C14u /* (daCastleLemmyThrowBall_c's bss, by use) */
#define LTB_BSS_7C40        0x80997C40u /* (daCastleLemmyThrowBall_c's bss, by use) */
#define LTB_BSS_A3A4        0x8099A3A4u /* (daCastleLemmyThrowBall_c's bss, by use) */
#define LTB_BSS_A424        0x8099A424u /* (daCastleLemmyThrowBall_c's bss, by use) */
#define LTB_DATA_1528       0x80951528u /* (daCastleLemmyThrowBall_c's data, by use) */
#define LTB_DATA_2F10       0x80962F10u /* (daCastleLemmyThrowBall_c's data, by use) */
#define LTB_DATA_7C40       0x80957C40u /* (daCastleLemmyThrowBall_c's data, by use) */
#define LTB_DATA_8018       0x80958018u /* (daCastleLemmyThrowBall_c's data, by use) */
#define LTB_PROFILE         0x80957C90u /* the profile CASTLE_LEMMY_THROW_BALL (its build first) and the unit's data after it */
#define LTB_RO_67F0         0x809367F0u /* (daCastleLemmyThrowBall_c's rodata, by use) */
#define LTB_VTABLE          0x80957CA0u /* daCastleLemmyThrowBall_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define OBJ_INIT_G          0x8042CF84u /* (the static init's constant, as gm_py_demo.c names it) */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define SCOREMNG_P          0x8042A050u /* dScoreMng_c::m_instance */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */
#define STAGETIMER_P        0x8042A070u /* dStageTimer_c::m_instance */
#define STANDONTOPCOLLIDER___CT 0x800DB130u /* StandOnTopCollider::__ct */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */
#define WB_VTABLE           0x80955C70u /* daWaterBubble_c's vtable */

/* 0x807D5B10: the profile's build (AC_WATER_BUBBLE): new daWaterBubble_c, its constructor inlined (the vtable 0x80955C70) */
static void wb_build(GM_CTX) {
    I2_FN(0x807D5B10u);
    R(3) = 984;
    BL(0x807D5B28u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807D5B38u, __ct__13dActorState_cFv_80066FC0);
        R(3) = WB_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807D5B60: daWaterBubble_c::create (vtable 0x80955C70 + 0x8) */
static void wb_create(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 976, R(0));
    R(3) = 1;
}

/* 0x807D5B80: daWaterBubble_c::execute (vtable 0x80955C70 + 0x20) */
static void wb_execute(GM_CTX) {
    I2_FN(0x807D5B80u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x807D5B9Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
    R(0) = R(0) & 0x7Fu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + 976);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25136);
        R(5) = 1;
        R(0) = R(4) + 1;
        LFS(1, R(31) + AC_POS_X);
        LFS(2, R(31) + AC_POS_Y);
        R(4) = R(0) & 0xFFu;
        BL(0x807D5BD0u, fn_80078470);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807D5BF0: daWaterBubble_c::draw (vtable 0x80955C70 + 0x2C) */
static void wb_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x807D5C00: daWaterBubble_c::doDelete (vtable 0x80955C70 + 0x14) */
static void wb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807D5C10: daWaterBubble_c::dtor (vtable 0x80955C70 + 0x48) */
static void wb_dtor(GM_CTX) {
    I2_FN(0x807D5C10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807D5C3Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807D5C4Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807D5C70: the profile's build (CAGE_BLOCK): new daCageBlock_c, its constructor inlined (the vtable 0x80955DF0) */
static void cg_build(GM_CTX) {
    I2_FN(0x807D5C70u);
    R(3) = 2416;
    BL(0x807D5C88u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807D5C98u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 1004;
        R(4) = CG_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807D5CACu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1032, R(0));
        R(3) = R(31) + 1036;
        BL(0x807D5CBCu, hle_fn_8016A2F0);
        R(3) = R(31) + 1048;
        R(6) = 228;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(7) = 6;
        BL(0x807D5CDCu, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x807D5D00: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void cg_createModel_5d00(GM_CTX) {
    I2_FN(0x807D5D00u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(4));
    R(4) = -1;
    NV_R(30, R(3));
    R(3) = R(3) + 1004;
    R(5) = gm_u32(R(5) + 31816);
    BL(0x807D5D38u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = CG_DATA_5DC0;
    R(4) = CG_DATA_5DE0;
    R(3) = R(3) + 4;
    BL(0x807D5D58u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1032, R(3));
    R(4) = R(31);
    R(3) = R(30) + 1032;
    BL(0x807D5D68u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1036;
    R(4) = sp + 8;
    R(5) = R(30) + 1004;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807D5D88u, hle_fn_8016A3A0);
    R(3) = R(30) + 1036;
    BL(0x807D5D90u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1004;
    BL(0x807D5D98u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807D5DB0: daCageBlock_c::draw (vtable 0x80955DF0 + 0x2C) */
static void cg_draw(GM_CTX) {
    I2_FN(0x807D5DB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x807D5DD8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807D5DECu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1036;
    R(4) = R(31) + 124;
    BL(0x807D5DF8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1036;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807D5E04u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1036);
    R(3) = R(31) + 1036;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D5E18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807D5E30: not read further (by use): calls cg_createModel_5d00, fn_80062600; fields + 4 */
static void cg_d5e30(GM_CTX) {
    I2_FN(0x807D5E30u);
    gptr sp = gm_frame_sp;
    R(5) = CG_RO_63D0;
    LFS(1, R(5) + 60);
    LFS(0, R(5) + 64);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    STFS(R(3) + 800, 1);
    R(0) = rotl32(R(0), 24) & 0x7u;
    cr_cmp_u(ctx, 0, R(0), 0x5u);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 0);
    STFS(R(3) + 796, 0);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0;
    }
    R(4) = ((int32_t)R(0) * 12);
    R(0) = R(5) + 0;
    R(3) = R(30);
    NV_R(31, R(0) + R(4));
    R(4) = gm_u32(R(4) + R(0));
    BL(0x807D5E94u, hle_fn_2_68550);
    R(0) = gm_u8(R(31) + 8);
    R(3) = R(30);
    R(6) = gm_u32(R(31) + 4);
    R(4) = R(30) + 1048;
    R(0) = ((int32_t)R(0) * 228);
    R(5) = R(30) + R(0);
    R(5) = R(5) + 1048;
    BL(0x807D5EB4u, fn_80062600);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807D5ED0: daCageBlock_c::dtor (vtable 0x80955DF0 + 0x48) */
static void cg_dtor(GM_CTX) {
    I2_FN(0x807D5ED0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 228;
        R(4) = DBG_CTR_C___DT;
        R(6) = 6;
        R(3) = R(3) + 1048;
        BL(0x807D5F0Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1036;
        R(4) = -1;
        BL(0x807D5F18u, hle_fn_8016A340);
        R(3) = R(30) + 1004;
        R(4) = -1;
        BL(0x807D5F24u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x807D5F38u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807D5F48u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807D5F70: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void cg_sinit(GM_CTX) {
    I2_FN(0x807D5F70u);
    gptr sp = gm_frame_sp;
    R(3) = 0;
    R(4) = FN_CG_D6310;
    NV_R(31, CG_RO_63D0);
    NV_R(30, CG_BSS_71A0);
    LFS(2, R(31) + 72);
    R(6) = R(30) + 16;
    LFS(3, R(31) + 68);
    LFS(1, R(31) + 76);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 80);
    STFS(sp + 304, 3);
    STFS(sp + 308, 2);
    STFS(R(30) + 16, 3);
    STFS(R(6) + 4, 2);
    STFS(sp + 296, 2);
    STFS(sp + 300, 1);
    STFS(R(6) + 8, 2);
    STFS(R(6) + 12, 1);
    STFS(sp + 288, 1);
    STFS(sp + 292, 2);
    STFS(R(6) + 16, 1);
    STFS(R(6) + 20, 2);
    STFS(sp + 280, 2);
    STFS(sp + 284, 3);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 3);
    STFS(sp + 272, 3);
    STFS(sp + 276, 0);
    STFS(R(6) + 32, 3);
    STFS(R(6) + 36, 0);
    STFS(sp + 264, 2);
    STFS(sp + 268, 3);
    STFS(R(6) + 40, 2);
    STFS(R(6) + 44, 3);
    BL(0x807D601Cu, __register_global_object_8076D820);
    LFS(5, R(31) + 68);
    R(6) = R(30) + 80;
    LFS(4, R(31) + 72);
    LFS(2, R(31) + 80);
    R(4) = FN_CG_D6370;
    LFS(3, R(31) + 76);
    R(5) = R(30) + 64;
    LFS(1, R(31) + 84);
    R(3) = 0;
    LFS(0, R(31) + 88);
    STFS(sp + 256, 5);
    STFS(sp + 260, 4);
    STFS(R(30) + 80, 5);
    STFS(R(6) + 4, 4);
    STFS(sp + 248, 4);
    STFS(sp + 252, 3);
    STFS(R(6) + 8, 4);
    STFS(R(6) + 12, 3);
    STFS(sp + 240, 5);
    STFS(sp + 244, 4);
    STFS(R(6) + 16, 5);
    STFS(R(6) + 20, 4);
    STFS(sp + 232, 2);
    STFS(sp + 236, 5);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 5);
    STFS(sp + 224, 1);
    STFS(sp + 228, 4);
    STFS(R(6) + 32, 1);
    STFS(R(6) + 36, 4);
    STFS(sp + 216, 4);
    STFS(sp + 220, 0);
    STFS(R(6) + 40, 4);
    STFS(R(6) + 44, 0);
    STFS(sp + 208, 5);
    STFS(sp + 212, 2);
    STFS(R(6) + 48, 5);
    STFS(R(6) + 52, 2);
    STFS(sp + 200, 4);
    STFS(sp + 204, 5);
    STFS(R(6) + 56, 4);
    STFS(R(6) + 60, 5);
    BL(0x807D60CCu, __register_global_object_8076D820);
    LFS(7, R(31) + 92);
    R(6) = R(30) + 160;
    LFS(6, R(31) + 96);
    LFS(3, R(31) + 84);
    R(4) = FN_CG_D6390;
    LFS(2, R(31) + 108);
    R(5) = R(30) + 144;
    LFS(5, R(31) + 100);
    R(3) = 0;
    LFS(4, R(31) + 104);
    LFS(1, R(31) + 112);
    LFS(0, R(31) + 116);
    STFS(sp + 192, 7);
    STFS(sp + 196, 6);
    STFS(R(30) + 160, 7);
    STFS(R(6) + 4, 6);
    STFS(sp + 184, 5);
    STFS(sp + 188, 4);
    STFS(R(6) + 8, 5);
    STFS(R(6) + 12, 4);
    STFS(sp + 176, 7);
    STFS(sp + 180, 6);
    STFS(R(6) + 16, 7);
    STFS(R(6) + 20, 6);
    STFS(sp + 168, 3);
    STFS(sp + 172, 2);
    STFS(R(6) + 24, 3);
    STFS(R(6) + 28, 2);
    STFS(sp + 160, 1);
    STFS(sp + 164, 0);
    STFS(R(6) + 32, 1);
    STFS(R(6) + 36, 0);
    STFS(sp + 152, 3);
    STFS(sp + 156, 2);
    STFS(R(6) + 40, 3);
    STFS(R(6) + 44, 2);
    BL(0x807D6164u, __register_global_object_8076D820);
    LFS(7, R(31) + 104);
    R(6) = R(30) + 224;
    LFS(5, R(31) + 96);
    LFS(4, R(31) + 92);
    R(4) = FN_CG_D63B0;
    LFS(3, R(31) + 108);
    R(5) = R(30) + 208;
    LFS(2, R(31) + 84);
    R(3) = 0;
    LFS(6, R(31) + 100);
    LFS(1, R(31) + 116);
    LFS(0, R(31) + 112);
    STFS(sp + 144, 7);
    STFS(sp + 148, 6);
    STFS(R(30) + 224, 7);
    STFS(R(6) + 4, 6);
    STFS(sp + 136, 5);
    STFS(sp + 140, 4);
    STFS(R(6) + 8, 5);
    STFS(R(6) + 12, 4);
    STFS(sp + 128, 3);
    STFS(sp + 132, 2);
    STFS(R(6) + 16, 3);
    STFS(R(6) + 20, 2);
    STFS(sp + 120, 5);
    STFS(sp + 124, 4);
    STFS(R(6) + 24, 5);
    STFS(R(6) + 28, 4);
    STFS(sp + 112, 3);
    STFS(sp + 116, 2);
    STFS(R(6) + 32, 3);
    STFS(R(6) + 36, 2);
    STFS(sp + 104, 1);
    STFS(sp + 108, 0);
    STFS(R(6) + 40, 1);
    STFS(R(6) + 44, 0);
    BL(0x807D61FCu, __register_global_object_8076D820);
    LFS(5, R(31) + 68);
    R(6) = R(30) + 288;
    LFS(4, R(31) + 72);
    LFS(3, R(31) + 104);
    R(4) = FN_CG_D63D0;
    LFS(1, R(31) + 116);
    R(5) = R(30) + 272;
    LFS(2, R(31) + 120);
    R(3) = 0;
    LFS(0, R(31) + 124);
    STFS(sp + 96, 5);
    STFS(sp + 100, 4);
    STFS(R(30) + 288, 5);
    STFS(R(6) + 4, 4);
    STFS(sp + 88, 3);
    STFS(sp + 92, 2);
    STFS(R(6) + 8, 3);
    STFS(R(6) + 12, 2);
    STFS(sp + 80, 5);
    STFS(sp + 84, 4);
    STFS(R(6) + 16, 5);
    STFS(R(6) + 20, 4);
    STFS(sp + 72, 4);
    STFS(sp + 76, 1);
    STFS(R(6) + 24, 4);
    STFS(R(6) + 28, 1);
    STFS(sp + 64, 1);
    STFS(sp + 68, 4);
    STFS(R(6) + 32, 1);
    STFS(R(6) + 36, 4);
    STFS(sp + 56, 4);
    STFS(sp + 60, 2);
    STFS(R(6) + 40, 4);
    STFS(R(6) + 44, 2);
    STFS(sp + 48, 5);
    STFS(sp + 52, 0);
    STFS(R(6) + 48, 5);
    STFS(R(6) + 52, 0);
    STFS(sp + 40, 3);
    STFS(sp + 44, 5);
    STFS(R(6) + 56, 3);
    STFS(R(6) + 60, 5);
    STFS(sp + 32, 5);
    STFS(sp + 36, 3);
    STFS(R(6) + 64, 5);
    STFS(R(6) + 68, 3);
    STFS(sp + 24, 4);
    STFS(sp + 28, 5);
    STFS(R(6) + 72, 4);
    STFS(R(6) + 76, 5);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    STFS(R(6) + 80, 1);
    STFS(R(6) + 84, 0);
    STFS(sp + 8, 4);
    STFS(sp + 12, 5);
    STFS(R(6) + 88, 4);
    STFS(R(6) + 92, 5);
    BL(0x807D62ECu, __register_global_object_8076D820);
}

/* 0x807D6310: not read further (by use): calls __destroy_arr */
static void cg_d6310(GM_CTX) {
    R(3) = CG_BSS_71B0;
    R(5) = 16;
    R(4) = FN_CG_D6330;
    R(6) = 3;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x807D6330: not read further (by use): calls __dl__FPv */
static void cg_d6330(GM_CTX) {
    I2_FN(0x807D6330u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807D6358u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807D6370: not read further (by use): calls __destroy_arr */
static void cg_d6370(GM_CTX) {
    R(3) = CG_BSS_71F0;
    R(5) = 16;
    R(4) = FN_CG_D6330;
    R(6) = 4;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x807D6390: not read further (by use): calls __destroy_arr */
static void cg_d6390(GM_CTX) {
    R(3) = CG_BSS_7240;
    R(5) = 16;
    R(4) = FN_CG_D6330;
    R(6) = 3;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x807D63B0: not read further (by use): calls __destroy_arr */
static void cg_d63b0(GM_CTX) {
    R(3) = CG_BSS_7280;
    R(5) = 16;
    R(4) = FN_CG_D6330;
    R(6) = 3;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x807D63D0: not read further (by use): calls __destroy_arr */
static void cg_d63d0(GM_CTX) {
    R(3) = CG_BSS_72C0;
    R(5) = 16;
    R(4) = FN_CG_D6330;
    R(6) = 6;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x807D63F0: the profile's build (CANNON_PIPE): new daCannonPipe_c, its constructor inlined (the vtable 0x80955F40) */
static void cp_build(GM_CTX) {
    I2_FN(0x807D63F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 1904;
    BL(0x807D640Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(24, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807D641Cu, hle___ct__13dStageActor_cFv);
        R(3) = R(24) + 936;
        R(4) = D_803074A8;
        gm_set_u32(R(24) + 96, R(4));
        BL(0x807D6430u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(23, R(24) + 968);
        NV_R(25, 0);
        gm_set_u32(R(24) + 964, R(25));
        R(3) = R(23);
        BL(0x807D6444u, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(22, R(24) + 1112);
        R(3) = CP_DATA_6128;
        gm_set_u32(R(23) + 0, R(3));
        R(0) = -1;
        gm_set_u32(R(23) + 40, R(0));
        R(0) = 255;
        gm_set_u32(R(23) + 44, R(0));
        gm_set_u8(R(23) + 56, (uint8_t)R(25));
        R(6) = CP_VTABLE;
        R(3) = CP_STATE_MGR_VT_6058;
        NV_R(26, CP_STATE_MGR_VT_60C8);
        gm_set_u32(R(24) + 96, R(6));
        NV_R(30, 0x80370000u);
        NV_R(27, STATE_ID_CHK_VT);
        NV_R(28, CP_STATE_FCT_VT);
        gm_set_u32(R(24) + 1108, R(3));
        NV_R(29, CP_STATE_VT);
        R(4) = R(22) + 4;
        R(5) = R(22) + 8;
        gm_set_u32(R(24) + 1112, R(26));
        R(3) = R(22) + 24;
        R(6) = R(30) + 31236;
        gm_set_u32(R(24) + 1116, R(27));
        gm_set_u32(R(24) + 1120, R(28));
        gm_set_u32(R(24) + 1124, R(29));
        gm_set_u32(R(24) + 1128, R(24));
        gm_set_u32(R(24) + 1132, R(25));
        BL(0x807D64D0u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        NV_R(23, R(24) + 1172);
        NV_R(31, CP_STATE_MGR_VT_6098);
        gm_set_u32(R(22) + 0, R(31));
        R(4) = R(23) + 4;
        R(5) = R(23) + 8;
        gm_set_u32(R(24) + 1172, R(26));
        R(3) = R(23) + 24;
        R(6) = R(30) + 31236;
        gm_set_u32(R(24) + 1176, R(27));
        gm_set_u32(R(24) + 1180, R(28));
        gm_set_u32(R(24) + 1184, R(29));
        gm_set_u32(R(24) + 1188, R(24));
        gm_set_u32(R(24) + 1192, R(25));
        BL(0x807D650Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        gm_set_u32(R(23) + 0, R(31));
        R(0) = R(22);
        gm_set_u32(R(24) + 1232, R(0));
        R(6) = CP_STATE_MGR_VT_6018;
        R(3) = R(24) + 1236;
        gm_set_u32(R(24) + 1108, R(6));
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(6) = 228;
        R(7) = 2;
        BL(0x807D6544u, __construct_array_802DC9A0);
        R(3) = R(24) + 1692;
        R(6) = 96;
        R(4) = STANDONTOPCOLLIDER___CT;
        R(5) = FN_CP_D6860;
        R(7) = 2;
        BL(0x807D6564u, __construct_array_802DC9A0);
        gm_set_u8(R(24) + 1892, (uint8_t)R(25));
    }
    R(11) = sp + 48;
    R(3) = R(24);
}

/* 0x807D6590: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80956128) (by use) */
static void cp_stateIf6128_dtor(GM_CTX) {
    I2_FN(0x807D6590u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807D65C4u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807D65D4u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807D65F0: sFState_c<daCannonPipe_c>'s destructor (this, flags; vtable 0x80956110) (by use) */
static void cp_state_dtor(GM_CTX) {
    I2_FN(0x807D65F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807D6618u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807D6630: sFStateFct_c<daCannonPipe_c>'s destructor (this, flags; vtable 0x809560F8) (by use) */
static void cp_stateFct_dtor(GM_CTX) {
    I2_FN(0x807D6630u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807D6658u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807D6670: dStateMgr_c<daCannonPipe_c>'s destructor (this, flags; vtable 0x809560C8) (by use) */
static void cp_stateMgr_dtor_6670(GM_CTX) {
    I2_FN(0x807D6670u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807D66A4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807D66B4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807D66D0: dStateMgr_c<daCannonPipe_c>'s destructor (this, flags; vtable 0x80956098) (by use) */
static void cp_stateMgr_dtor_66d0(GM_CTX) {
    I2_FN(0x807D66D0u);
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
            BL(0x807D6708u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807D6718u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807D6740: dStateMgr_c<daCannonPipe_c>'s destructor (this, flags; vtable 0x80956058) (by use) */
static void cp_stateMgr_dtor_6740(GM_CTX) {
    I2_FN(0x807D6740u);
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
                BL(0x807D6780u, hle___dt__15dStateMgrBase_cFv);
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
                BL(0x807D679Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807D67ACu, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807D67D0: dStateMgr_c<daCannonPipe_c>'s destructor (this, flags; vtable 0x80956018) (by use) */
static void cp_stateMgr_dtor_67d0(GM_CTX) {
    I2_FN(0x807D67D0u);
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
                    BL(0x807D6814u, hle___dt__15dStateMgrBase_cFv);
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
                    BL(0x807D6830u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807D6840u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807D6860: not read further (by use): calls __dt__13BasicColliderFv, __dl__FPv */
static void cp_d6860(GM_CTX) {
    I2_FN(0x807D6860u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807D688Cu, __dt__13BasicColliderFv_800DAE00);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807D689Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807D68C0: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 1894 */
static void cp_d68c0(GM_CTX) {
    I2_FN(0x807D68C0u);
    NV_R(30, R(3));
    NV_R(31, gm_u8(R(3) + 1894));
    NV_R(31, (int8_t)R(31));
    if (CMPU(R(31), 0x4u) < 0) {
        R(3) = R(31);
        BL(0x807D68F0u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(5) = 0x80430000u;
            R(0) = R(31) & 0xFFu;
            R(4) = 1;
            R(5) = gm_u8(R(5) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
            R(0) = R(5) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                return;
            }
        }
        R(0) = -1;
        gm_set_u8(R(30) + 1894, (uint8_t)R(0));
    }
    R(3) = 0;
}

/* 0x807D6940: not read further (by use): no calls; fields + 172, + 1108, + 1894 */
static void cp_d6940(GM_CTX) {
    I2_FN(0x807D6940u);
    NV_R(31, CP_RO_6450);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1108);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 1108;
    { ctx->lr = 0x807D697Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = CP_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D6994u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(29) + 1894);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(30) + 4240);
    if (CMPS(R(0), 3) == 0) {
        LFS(4, R(31) + 80);
    } else {
        LFS(4, R(31) + 84);
    }
    LFS(1, R(30) + 172);
    LFS(3, R(29) + AC_POS_X);
    LFS(2, R(31) + 88);
    FS(0, F(4) + F(1));
    FS(5, F(2) + F(3));
    FS(2, F(3) - F(2));
    if (wm_fle(GM_PASS, 0, 5)) {
        FS(0, F(1) - F(4));
        if (wm_fge(GM_PASS, 0, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x807D6A40: not read further (by use): no calls; fields + 124 */
static void cp_d6a40(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D6A60: not read further (by use): no calls; fields + 1894 */
static void cp_d6a60(GM_CTX) {
    R(0) = gm_u8(R(3) + 1894);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) return;
    gm_set_u8(R(3) + 1894, (uint8_t)R(4));
}

/* 0x807D6A80: not read further (by use): calls addToList__13BasicColliderFv; fields + 1892 */
static void cp_d6a80(GM_CTX) {
    I2_FN(0x807D6A80u);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 1892);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, R(3) + 1692);
        NV_R(30, R(3) + 1884);
        for (;;) {
            R(3) = R(31);
            BL(0x807D6AB8u, addToList__13BasicColliderFv_800DAE80);
            NV_R(31, R(31) + 96);
            if (CMPU(R(31), R(30)) >= 0) break;
            GM_LOOP();
        }
        R(0) = 1;
        gm_set_u8(R(29) + 1892, (uint8_t)R(0));
    }
}

/* 0x807D6AF0: not read further (by use): no calls; fields + 1892 */
static void cp_d6af0(GM_CTX) {
    I2_FN(0x807D6AF0u);
    R(0) = gm_u8(R(3) + 1892);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, R(3) + 1692);
        NV_R(30, R(3) + 1884);
        for (;;) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D6B2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(31, R(31) + 96);
            if (CMPU(R(31), R(30)) >= 0) break;
            GM_LOOP();
        }
    }
}

/* 0x807D6B50: not read further (by use): calls fn_800DAED0; fields + 1892 */
static void cp_d6b50(GM_CTX) {
    I2_FN(0x807D6B50u);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 1892);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, R(3) + 1692);
        NV_R(30, R(3) + 1884);
        for (;;) {
            R(3) = R(31);
            BL(0x807D6B88u, fn_800DAED0);
            NV_R(31, R(31) + 96);
            if (CMPU(R(31), R(30)) >= 0) break;
            GM_LOOP();
        }
        R(0) = 0;
        gm_set_u8(R(29) + 1892, (uint8_t)R(0));
    }
}

/* 0x807D6BC0: not read further (by use): no calls; fields + 4 */
static void cp_d6bc0(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = CP_RO_6450;
    R(0) = R(0) & 0xFu;
    if (CMPU(R(0), 0x7u) < 0) {
        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
        R(4) = R(4) + R(0);
    }
    gm_set_u32(R(3) + 1888, R(4));
}

/* 0x807D6BF0: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, fn_800DB210, fn_801611C0, FrSqrt__Q24nw4r4mathFf, cp_d6a80 ..; fields + 928, + 932, + 1102, + 1896 */
static void cp_d6bf0(GM_CTX) {
    I2_FN(0x807D6BF0u);
    gptr sp = gm_frame_sp;
    NV_R(30, CP_RO_6450);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 1896);
    NV_R(31, ld16(base, (R(3) + 1102)));
    if (CMPU(R(0), 0x1u) == 0) {
        NV_R(31, R(31) - 16384);
        st16(base, sp + 14, R(31));
        R(3) = sp + 14;
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(30) + 92);
        FS(1, F(0) * F(1));
        BL(0x807D6C6Cu, hle_CosFIdx__Q24nw4r4mathFf);
        st16(base, sp + 12, R(31));
        R(3) = sp + 12;
        FU(29) = FU(1);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(30) + 92);
        FS(1, F(0) * F(1));
        BL(0x807D6C88u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, R(30) + 96);
        R(4) = R(28);
        LFS(3, R(28) + 928);
        R(3) = R(28) + 1692;
        FS(8, F(0) * F(1));
        LFS(7, R(28) + 932);
        FS(4, F(0) * F(29));
        LFS(5, R(28) + 932);
        LFS(0, R(28) + 928);
        R(5) = sp + 48;
        FU(9) = FU(8) ^ 0x8000000000000000ull;
        STFS(sp + 88, 4);
        FU(10) = FU(4) ^ 0x8000000000000000ull;
        LFS(2, R(30) + 100);
        FS(29, F(4) + F(3));
        LFS(1, R(30) + 104);
        F(6) = frsp(F(9));
        STFS(sp + 92, 8);
        F(4) = frsp(F(10));
        R(6) = (int16_t)R(31);
        FU(3) = FU(1);
        STFS(sp + 56, 10);
        FS(5, F(6) + F(5));
        STFS(sp + 60, 9);
        FS(0, F(4) + F(0));
        R(7) = 1;
        FS(31, F(29) - F(2));
        STFS(sp + 84, 5);
        FS(30, F(8) + F(7));
        STFS(sp + 80, 0);
        R(8) = 0;
        STFS(sp + 48, 0);
        STFS(sp + 52, 5);
        BL(0x807D6D10u, fn_800DB210);
        R(3) = 0x80990000u;
        LFS(3, R(30) + 108);
        LFS(2, sp + 80);
        LFS(1, CP_BSS_7528);
        LFS(0, sp + 84);
        FS(28, F(3) - F(2));
        FS(27, F(1) - F(0));
        FU(2) = FU(28);
        FU(1) = FU(27);
        BL(0x807D6D38u, hle_fn_801611C0);
        FS(2, F(28) * F(28));
        LFS(0, R(30) + 104);
        FS(1, F(27) * F(27));
        NV_R(31, R(3));
        FS(1, F(2) + F(1));
        if (!wm_fle(GM_PASS, 1, 0)) {
            BL(0x807D6D60u, hle_FrSqrt__Q24nw4r4mathFf);
            FS(2, F(28) * F(28));
            FS(0, F(27) * F(27));
            FS(0, F(2) + F(0));
            FS(0, F(0) * F(1));
        }
        LFS(1, R(30) + 104);
        FU(3) = FU(0) ^ 0x8000000000000000ull;
        R(3) = R(31) + 0x10000u;
        LFS(0, sp + 84);
        LFS(4, sp + 80);
        FU(2) = FU(1);
        R(0) = R(3) - 32768;
        STFS(sp + 40, 4);
        R(4) = R(28);
        R(3) = R(28) + 1788;
        R(5) = sp + 40;
        STFS(sp + 44, 0);
        R(6) = (int16_t)R(0);
        R(7) = 1;
        R(8) = 0;
        BL(0x807D6DB0u, fn_800DB210);
    } else {
        NV_R(29, R(31) + 16384);
        st16(base, sp + 10, R(29));
        R(3) = sp + 10;
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(30) + 92);
        FS(1, F(0) * F(1));
        BL(0x807D6DD0u, hle_CosFIdx__Q24nw4r4mathFf);
        st16(base, sp + 8, R(29));
        R(3) = sp + 8;
        FU(29) = FU(1);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(30) + 92);
        FS(1, F(0) * F(1));
        BL(0x807D6DECu, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, R(30) + 96);
        R(0) = R(31) - 16384;
        LFS(2, R(28) + 928);
        R(4) = R(28);
        FS(3, F(0) * F(29));
        LFS(5, R(28) + 932);
        FS(9, F(0) * F(1));
        LFS(7, R(28) + 932);
        LFS(0, R(28) + 928);
        R(3) = R(28) + 1692;
        FU(10) = FU(9) ^ 0x8000000000000000ull;
        LFS(1, R(30) + 104);
        FU(11) = FU(3) ^ 0x8000000000000000ull;
        LFS(8, R(30) + 100);
        FS(31, F(3) + F(2));
        STFS(sp + 72, 3);
        F(6) = frsp(F(10));
        STFS(sp + 76, 9);
        F(4) = frsp(F(11));
        LFS(3, R(30) + 112);
        FU(2) = FU(1);
        STFS(sp + 32, 11);
        FS(5, F(6) + F(5));
        STFS(sp + 36, 10);
        FS(0, F(4) + F(0));
        R(5) = sp + 24;
        FS(29, F(8) + F(31));
        STFS(sp + 68, 5);
        FS(30, F(9) + F(7));
        STFS(sp + 64, 0);
        R(6) = (int16_t)R(0);
        R(7) = 1;
        STFS(sp + 24, 0);
        R(8) = 0;
        STFS(sp + 28, 5);
        BL(0x807D6E7Cu, fn_800DB210);
        R(3) = 0x80990000u;
        LFS(3, R(30) + 96);
        LFS(2, sp + 64);
        LFS(1, CP_BSS_7528);
        LFS(0, sp + 68);
        FS(27, F(3) - F(2));
        FS(28, F(1) - F(0));
        FU(2) = FU(27);
        FU(1) = FU(28);
        BL(0x807D6EA4u, hle_fn_801611C0);
        FS(1, F(27) * F(27));
        LFS(2, R(30) + 104);
        FS(0, F(28) * F(28));
        NV_R(31, R(3));
        FS(1, F(1) + F(0));
        if (!wm_fle(GM_PASS, 1, 2)) {
            BL(0x807D6ECCu, hle_FrSqrt__Q24nw4r4mathFf);
            FS(2, F(27) * F(27));
            FS(0, F(28) * F(28));
            FS(0, F(2) + F(0));
            FS(2, F(0) * F(1));
        }
        LFS(1, R(30) + 104);
        R(4) = R(28);
        LFS(0, sp + 68);
        R(3) = R(28) + 1788;
        LFS(4, sp + 64);
        FU(3) = FU(1);
        STFS(sp + 16, 4);
        R(5) = sp + 16;
        R(6) = (int16_t)R(31);
        R(7) = 1;
        STFS(sp + 20, 0);
        R(8) = 0;
        BL(0x807D6F10u, fn_800DB210);
    }
    R(3) = R(28);
    BL(0x807D6F18u, hle_fn_2_692D0);
    FU(1) = FU(31);
    R(3) = R(28) + 1236;
    BL(0x807D6F24u, hle_fn_8007FCE0);
    FU(1) = FU(30);
    R(3) = R(28) + 1236;
    BL(0x807D6F30u, hle_fn_8007FD10);
    FU(1) = FU(29);
    R(3) = R(28) + 1236;
    BL(0x807D6F3Cu, hle_fn_8007FD40);
}

/* 0x807D6F90: probably an effect created; calls cp_d68c0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, fn_8013FAA0, cvtSndObjctPos__6dAudioFRC7mVec3_c ..; fields + 172, + 176, + 180, + 928, + 932, + 1102, + 1888 (by use) */
static void cp_effect_6f90(GM_CTX) {
    I2_FN(0x807D6F90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(25, R(3));
    NV_R(26, CP_PROFILE);
    NV_R(27, CP_BSS_7320);
    NV_R(28, CP_RO_6450);
    BL(0x807D6FDCu, hle_fn_2_69110);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, gm_u32(R(25) + 1888));
        R(3) = sp + 10;
        NV_R(29, (int16_t)ld16(base, (R(25) + 1102)));
        LFS(29, R(30) + 0);
        st16(base, sp + 10, R(29));
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(28) + 92);
        FS(1, F(0) * F(1));
        BL(0x807D700Cu, hle_CosFIdx__Q24nw4r4mathFf);
        st16(base, sp + 8, R(29));
        R(3) = sp + 8;
        FU(30) = FU(1);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(28) + 92);
        FS(1, F(0) * F(1));
        BL(0x807D7028u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(2, R(25) + AC_POS_X);
        R(3) = R(29) - 16384;
        STFS(sp + 32, 2);
        FU(31) = FU(1);
        R(0) = gm_u8(R(27) + 536);
        R(4) = 0;
        LFS(1, R(25) + AC_POS_Y);
        NV_R(29, sp + 32);
        STFS(sp + 36, 1);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        LFS(0, R(25) + AC_POS_Z);
        STFS(sp + 40, 0);
        LFS(0, R(25) + 928);
        FS(0, F(2) + F(0));
        STFS(sp + 32, 0);
        LFS(0, R(25) + 932);
        FS(0, F(1) + F(0));
        st16(base, sp + 24, R(4));
        STFS(sp + 36, 0);
        st16(base, sp + 26, R(4));
        st16(base, sp + 28, R(3));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(28) + 116);
            R(3) = R(27) + 540;
            R(0) = 1;
            STFS(R(27) + 540, 0);
            STFS(R(3) + 4, 0);
            STFS(R(3) + 8, 0);
            gm_set_u8(R(27) + 536, (uint8_t)R(0));
        }
        R(0) = gm_u8(R(27) + 552);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(28) + 120);
            R(3) = R(27) + 556;
            R(0) = 1;
            STFS(R(27) + 556, 0);
            STFS(R(3) + 4, 0);
            STFS(R(3) + 8, 0);
            gm_set_u8(R(27) + 552, (uint8_t)R(0));
        }
        R(5) = R(29);
        R(3) = R(26) + 16;
        R(6) = sp + 24;
        R(7) = R(27) + 540;
        R(4) = 0;
        BL(0x807D70DCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(5) = R(29);
        R(3) = R(26) + 32;
        R(6) = sp + 24;
        R(7) = R(27) + 556;
        R(4) = 0;
        BL(0x807D70F4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(5) = R(29);
        R(3) = R(26) + 52;
        R(6) = sp + 24;
        R(7) = R(27) + 556;
        R(4) = 0;
        BL(0x807D710Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = R(31);
        R(4) = sp + 32;
        BL(0x807D7118u, fn_8013FAA0);
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(26, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 32;
        BL(0x807D712Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(26);
        R(5) = sp + 16;
        R(4) = 667;
        R(6) = 0;
        BL(0x807D7140u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        FS(2, F(29) * F(30));
        R(4) = gm_u8(R(30) + 6);
        FS(1, F(29) * F(31));
        R(3) = R(31);
        BL(0x807D7154u, fn_80146E20);
    }
    R(11) = sp + 80;
}

/* 0x807D7190: daCannonPipe_c::create (vtable 0x80955F40 + 0x8) */
static void cp_create(GM_CTX) {
    I2_FN(0x807D7190u);
    R(5) = 0;
    NV_R(31, CP_RO_6450);
    NV_R(30, CP_BSS_7320);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    gm_set_u8(R(3) + 1892, (uint8_t)R(5));
    R(4) = rotl32(R(0), 28) & 0x1u;
    R(0) = (uint32_t)-(int32_t)R(4);
    R(0) = R(0) | R(4);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(3) + 1893, (uint8_t)R(0));
    BL(0x807D71E0u, fn_80044760);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        LFS(5, R(31) + 104);
        LFS(2, R(31) + 100);
        R(4) = R(29);
        LFS(3, R(31) + 124);
        R(3) = R(29) + 1236;
        LFS(0, R(31) + 128);
        R(5) = FN_CP_D7450;
        STFS(R(29) + 804, 2);
        R(6) = 0;
        LFS(1, R(31) + 108);
        R(7) = 0;
        STFS(R(29) + 792, 3);
        R(8) = 3;
        LFS(2, R(30) + 512);
        R(9) = 0;
        STFS(R(29) + 800, 5);
        R(10) = 0;
        LFS(3, R(31) + 96);
        STFS(R(29) + 796, 0);
        LFS(4, R(30) + 516);
        STFS(R(29) + 1884, 5);
        BL(0x807D724Cu, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
        LFS(1, R(31) + 108);
        R(4) = R(29);
        LFS(2, R(30) + 520);
        R(3) = R(29) + 1464;
        LFS(3, R(31) + 96);
        R(5) = 0;
        LFS(4, R(31) + 104);
        R(6) = 0;
        R(7) = 0;
        R(8) = 3;
        R(9) = 0;
        R(10) = 0;
        BL(0x807D7280u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
        R(3) = R(29) + 1236;
        BL(0x807D7288u, hle_entry__9dBg_ctr_cFv);
        R(3) = R(29) + 1464;
        BL(0x807D7290u, hle_entry__9dBg_ctr_cFv);
        R(12) = gm_u32(R(29) + 1108);
        R(3) = R(29) + 1108;
        R(4) = R(30) + 16;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D72A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x807D72D0: not read further (by use): no calls; fields + 124 */
static void cp_d72d0(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D72F0: daCannonPipe_c::execute (vtable 0x80955F40 + 0x20) */
static void cp_execute(GM_CTX) {
    I2_FN(0x807D72F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1108);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 1108;
    { ctx->lr = 0x807D7318u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = CP_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D7330u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1108);
        R(3) = R(31) + 1108;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D7354u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = CP_SID_RETURN;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D736Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_1 = 1;
    }
    if (!skip_1) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x807D7388u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 1108);
    R(3) = R(31) + 1108;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D73ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1236;
    BL(0x807D73B4u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31) + 1464;
    BL(0x807D73BCu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x807D73C4u, hle_fn_2_69340);
    R(3) = 1;
}

/* 0x807D73E0: not read further (by use): no calls; fields + 124 */
static void cp_d73e0(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7400: daCannonPipe_c::doDelete (vtable 0x80955F40 + 0x14) */
static void cp_doDelete(GM_CTX) {
    I2_FN(0x807D7400u);
    NV_R(31, R(3));
    R(3) = R(3) + 1236;
    BL(0x807D741Cu, hle_release__9dBg_ctr_cFv);
    R(3) = R(31) + 1464;
    BL(0x807D7424u, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x807D742Cu, hle_fn_2_693A0);
    R(3) = R(31);
    BL(0x807D7434u, fn_80044850);
}

/* 0x807D7450: not read further (by use): calls fn_8005E500, cp_d6940, fn_8013F9E0, cp_d6a60; fields + 172, + 176, + 180, + 916, + 920, + 924, + 1893 */
static void cp_d7450(GM_CTX) {
    I2_FN(0x807D7450u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D7490u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u8(R(3) + 0));
        NV_R(31, (int8_t)R(31));
        if (CMPU(R(31), 0x4u) < 0) {
            R(4) = 0x80430000u;
            R(0) = R(31) & 0xFFu;
            R(3) = 1;
            R(4) = gm_u8(R(4) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
            R(0) = R(4) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30) + 3748;
                BL(0x807D74C4u, fn_8005E500);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(29);
                    R(4) = R(30);
                    BL(0x807D74D8u, hle_fn_2_69190);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(1, R(29) + AC_POS_Z);
                        R(5) = 0;
                        LFS(0, R(29) + 924);
                        LFS(3, R(29) + AC_POS_Y);
                        FS(4, F(1) + F(0));
                        LFS(2, R(29) + 920);
                        LFS(1, R(29) + AC_POS_X);
                        LFS(0, R(29) + 916);
                        FS(2, F(3) + F(2));
                        FS(0, F(1) + F(0));
                        STFS(sp + 12, 2);
                        STFS(sp + 8, 0);
                        STFS(sp + 16, 4);
                        R(0) = gm_u8(R(29) + 1893);
                        if (CMPS(R(0), 0) != 0) {
                            R(5) = 1;
                        }
                        R(3) = R(30);
                        R(4) = sp + 8;
                        BL(0x807D7530u, fn_8013F9E0);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = R(29);
                            R(4) = R(31);
                            BL(0x807D7544u, hle_fn_2_692B0);
                        }
                    }
                }
            }
        }
    }
}

/* 0x807D7560: daCannonPipe_c::initializeState_Wait (its StateID's, sinit) */
static void cp_initializeState_Wait(GM_CTX) {
    R(4) = 0x80930000u;
    R(0) = -1;
    LFS(0, F_0);
    STFS(R(3) + 1884, 0);
    STFS(R(3) + 1020, 0);
    gm_set_u8(R(3) + 1894, (uint8_t)R(0));
}

/* 0x807D7580: daCannonPipe_c::finalizeState_Wait (its StateID's, sinit) */
static void cp_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807D7590: daCannonPipe_c::executeState_Wait (its StateID's, sinit) */
static void cp_executeState_Wait(GM_CTX) {
    R(0) = gm_u8(R(3) + 1894);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) == 0) return;
    { uint32_t ea_ = R(3) + 1108; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CP_SID_PILDERON;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D75B8: (empty; no StateID or vtable here refers to it) (by use) */
static void cp_noop_d75b8(GM_CTX) {
    return;
}

/* 0x807D75C0: daCannonPipe_c::initializeState_PilderOn (its StateID's, sinit) */
static void cp_initializeState_PilderOn(GM_CTX) {
    R(0) = gm_u8(R(3) + 1893);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = 0x80430000u;
    R(0) = 1;
    R(3) = gm_u32(R(3) - 25136);
    R(3) = R(3) + 0x90000u;
    gm_set_u8(R(3) + 252, (uint8_t)R(0));
}

/* 0x807D75F0: daCannonPipe_c::finalizeState_PilderOn (its StateID's, sinit) */
static void cp_finalizeState_PilderOn(GM_CTX) {
    return;
}

/* 0x807D7600: daCannonPipe_c::executeState_PilderOn (its StateID's, sinit) */
static void cp_executeState_PilderOn(GM_CTX) {
    I2_FN(0x807D7600u);
    NV_R(31, R(3));
    BL(0x807D7618u, hle_fn_2_69110);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 1108);
        R(3) = R(31) + 1108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CP_SID_CANSTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807D763Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    BL(0x807D7644u, fn_8013FAC0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1108);
        R(3) = R(31) + 1108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CP_SID_CANSTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807D7668u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807D7680: daCannonPipe_c::initializeState_CanstWait (its StateID's, sinit) */
static void cp_initializeState_CanstWait(GM_CTX) {
    R(0) = 16;
    gm_set_u8(R(3) + 1895, (uint8_t)R(0));
}

/* 0x807D7690: daCannonPipe_c::finalizeState_CanstWait (its StateID's, sinit) */
static void cp_finalizeState_CanstWait(GM_CTX) {
    return;
}

/* 0x807D76A0: daCannonPipe_c::executeState_CanstWait (its StateID's, sinit) */
static void cp_executeState_CanstWait(GM_CTX) {
    R(4) = gm_u8(R(3) + 1895);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1895, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 1108; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CP_SID_CANNONSET;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D76CC: (empty; no StateID or vtable here refers to it) (by use) */
static void cp_noop_d76cc(GM_CTX) {
    return;
}

/* 0x807D76D0: daCannonPipe_c::initializeState_CannonSet (its StateID's, sinit) */
static void cp_initializeState_CannonSet(GM_CTX) {
    I2_FN(0x807D76D0u);
    NV_R(31, R(3));
    BL(0x807D76E8u, hle_fn_2_69410);
    R(3) = gm_u32(R(31) + 1888);
    R(0) = ld16(base, (R(3) + 4));
    st16(base, (R(31) + 1100), R(0));
    if (CMPU(R(0), 0x4000u) < 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 1896, (uint8_t)R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(31) + 1896, (uint8_t)R(0));
    }
}

/* 0x807D7730: daCannonPipe_c::finalizeState_CannonSet (its StateID's, sinit) */
static void cp_finalizeState_CannonSet(GM_CTX) {
    return;
}

/* 0x807D7740: daCannonPipe_c::executeState_CannonSet (its StateID's, sinit) */
static void cp_executeState_CannonSet(GM_CTX) {
    I2_FN(0x807D7740u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = (int16_t)ld16(base, (R(3) + 1100));
    NV_R(27, R(3));
    R(5) = 256;
    R(3) = R(3) + 1102;
    BL(0x807D7768u, hle_SmoothRotation__FPsss);
    NV_R(31, R(3));
    R(3) = R(27);
    BL(0x807D7774u, fn_80044550);
    R(3) = R(27);
    BL(0x807D777Cu, hle_fn_2_69440);
    R(3) = gm_u8(R(27) + 1894);
    R(3) = (int8_t)R(3);
    if (CMPU(R(3), 0x4u) < 0) {
        BL(0x807D7790u, getRemotePlayer__6dAudioFi_80069530);
        R(4) = 0x80430000u;
        NV_R(29, R(3));
        NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        NV_R(30, gm_u32(R(27) + 0));
        R(4) = R(27) + AC_POS_X;
        BL(0x807D77ACu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(28);
        R(5) = R(30);
        R(7) = R(29);
        R(6) = sp + 8;
        R(4) = 666;
        BL(0x807D77C4u, fn_80199390);
    }
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(27) + 1108);
        R(3) = R(27) + 1108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CP_SID_WAITSHOOT3;
        ctx->ctr = R(12);
        { ctx->lr = 0x807D77E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 48;
}

/* 0x807D7800: daCannonPipe_c::initializeState_WaitShoot3 (its StateID's, sinit) */
static void cp_initializeState_WaitShoot3(GM_CTX) {
    R(0) = 30;
    gm_set_u8(R(3) + 1895, (uint8_t)R(0));
}

/* 0x807D7810: daCannonPipe_c::finalizeState_WaitShoot3 (its StateID's, sinit) */
static void cp_finalizeState_WaitShoot3(GM_CTX) {
    return;
}

/* 0x807D7820: daCannonPipe_c::executeState_WaitShoot3 (its StateID's, sinit) */
static void cp_executeState_WaitShoot3(GM_CTX) {
    R(4) = gm_u8(R(3) + 1895);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1895, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 1108; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CP_SID_WAITSHOOT2;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D784C: (empty; no StateID or vtable here refers to it) (by use) */
static void cp_noop_d784c(GM_CTX) {
    return;
}

/* 0x807D7850: daCannonPipe_c::initializeState_WaitShoot2 (its StateID's, sinit) */
static void cp_initializeState_WaitShoot2(GM_CTX) {
    R(0) = 8;
    gm_set_u8(R(3) + 1895, (uint8_t)R(0));
}

/* 0x807D7860: daCannonPipe_c::finalizeState_WaitShoot2 (its StateID's, sinit) */
static void cp_finalizeState_WaitShoot2(GM_CTX) {
    return;
}

/* 0x807D7870: daCannonPipe_c::executeState_WaitShoot2 (its StateID's, sinit) */
static void cp_executeState_WaitShoot2(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = gm_u8(R(3) + 1895);
    LFS(1, R(3) + 1884);
    LFS(0, F_1);
    R(4) = R(4) - 1;
    R(0) = R(4) & 0xFFu;
    CR0(ctx, R(0));
    gm_set_u8(R(3) + 1895, (uint8_t)R(4));
    FS(0, F(1) + F(0));
    STFS(R(3) + 1884, 0);
    STFS(R(3) + 1020, 0);
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 1108; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CP_SID_WAITSHOOT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D78B4: (empty; no StateID or vtable here refers to it) (by use) */
static void cp_noop_d78b4(GM_CTX) {
    return;
}

/* 0x807D78C0: daCannonPipe_c::initializeState_WaitShoot (its StateID's, sinit) */
static void cp_initializeState_WaitShoot(GM_CTX) {
    R(0) = 8;
    gm_set_u8(R(3) + 1895, (uint8_t)R(0));
    hle_fn_2_697E0(ctx, base); return;
}

/* 0x807D78D0: daCannonPipe_c::finalizeState_WaitShoot (its StateID's, sinit) */
static void cp_finalizeState_WaitShoot(GM_CTX) {
    return;
}

/* 0x807D78E0: daCannonPipe_c::executeState_WaitShoot (its StateID's, sinit) */
static void cp_executeState_WaitShoot(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = gm_u8(R(3) + 1895);
    LFS(1, R(3) + 1884);
    LFS(0, F_1);
    R(4) = R(4) - 1;
    R(0) = R(4) & 0xFFu;
    CR0(ctx, R(0));
    gm_set_u8(R(3) + 1895, (uint8_t)R(4));
    FS(0, F(1) - F(0));
    STFS(R(3) + 1884, 0);
    STFS(R(3) + 1020, 0);
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 1108; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CP_SID_RETURN;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7924: (empty; no StateID or vtable here refers to it) (by use) */
static void cp_noop_d7924(GM_CTX) {
    return;
}

/* 0x807D7930: daCannonPipe_c::initializeState_Return (its StateID's, sinit) */
static void cp_initializeState_Return(GM_CTX) {
    R(0) = 16384;
    st16(base, (R(3) + 1100), R(0));
}

/* 0x807D7940: daCannonPipe_c::finalizeState_Return (its StateID's, sinit) */
static void cp_finalizeState_Return(GM_CTX) {
    hle_fn_2_693A0(ctx, base); return;
}

/* 0x807D7950: daCannonPipe_c::executeState_Return (its StateID's, sinit) */
static void cp_executeState_Return(GM_CTX) {
    I2_FN(0x807D7950u);
    R(5) = 256;
    NV_R(30, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + 1100));
    R(3) = R(3) + 1102;
    BL(0x807D7978u, hle_SmoothRotation__FPsss);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x807D7984u, fn_80044550);
    R(3) = R(30);
    BL(0x807D798Cu, hle_fn_2_69440);
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(30) + 1108);
        R(3) = R(30) + 1108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CP_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807D79B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807D79D0: daCannonPipe_c::dtor (vtable 0x80955F40 + 0x48) */
static void cp_dtor(GM_CTX) {
    I2_FN(0x807D79D0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    R(5) = 96;
    R(4) = FN_CP_D6860;
    R(6) = 2;
    R(3) = R(3) + 1692;
    BL(0x807D7A10u, __destroy_arr_802DCA98);
    R(3) = R(29) + 1236;
    R(4) = DBG_CTR_C___DT;
    R(5) = 228;
    R(6) = 2;
    BL(0x807D7A28u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x454u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(31); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x807D7A50u, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
            { uint32_t a_ = R(31); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x807D7A6Cu, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
        }
    }
    if (CMPS(R(29), 0) != 0) {
        { uint32_t a_ = R(29); R(3) = a_ + 0x3C8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x807D7A8Cu, hle___dt__Q23m3d9scnLeaf_cFv);
                }
            }
        }
        R(3) = R(29) + 936;
        R(4) = -1;
        BL(0x807D7A98u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x807D7AA4u, hle___dt__13dStageActor_cFv);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807D7AB4u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807D7AE0: a tail call to fn_8000E060 (no StateID or vtable here refers to it) (by use) */
static void cp_thunk_d7ae0(GM_CTX) {
    fn_8000E060(ctx, base); return;
}

/* 0x807D7AF0: a tail call to fn_8000E060 (no StateID or vtable here refers to it) (by use) */
static void cp_thunk_d7af0(GM_CTX) {
    fn_8000E060(ctx, base); return;
}

/* 0x807D7B00: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void cp_stateFct_build(GM_CTX) {
    I2_FN(0x807D7B00u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D7B30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807D7B60: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void cp_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807D7B70: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void cp_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7B90: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void cp_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7BB0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void cp_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7BD0: not read further (by use): no calls; fields + 124 */
static void cp_d7bd0(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7BF0: not read further (by use): no calls; fields + 0, + 124 */
static void cp_d7bf0(GM_CTX) {
    I2_FN(0x807D7BF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D7C14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D7C30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D7C48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807D7C60: not read further (by use): no calls; fields + 124 */
static void cp_d7c60(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7C80: not read further (by use): no calls */
static void cp_d7c80(GM_CTX) {
    R(0) = R(3) + 64;
    gm_set_u32(R(3) + 124, R(0));
    R(3) = R(0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7CA0: not read further (by use): no calls; fields + 0, + 124 */
static void cp_d7ca0(GM_CTX) {
    I2_FN(0x807D7CA0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D7CC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D7CE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = R(31) + FB_PARAM;
        gm_set_u32(R(31) + 124, R(0));
    }
}

/* 0x807D7D00: not read further (by use): no calls; fields + 124 */
static void cp_d7d00(GM_CTX) {
    R(4) = gm_u32(R(3) + 124);
    R(0) = R(3) + 64;
    R(0) = R(0) - R(4);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x807D7D20: not read further (by use): no calls; fields + 124 */
static void cp_d7d20(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7D40: not read further (by use): no calls; fields + 124 */
static void cp_d7d40(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7D60: not read further (by use): no calls; fields + 124 */
static void cp_d7d60(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7D80: not read further (by use): no calls */
static void cp_d7d80(GM_CTX) {
    { uint32_t ea_ = R(3) + FB_PARAM; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7D90: not read further (by use): no calls */
static void cp_d7d90(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7DA0: not read further (by use): no calls */
static void cp_d7da0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7DB0: not read further (by use): no calls */
static void cp_d7db0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7DC0: not read further (by use): no calls */
static void cp_d7dc0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7DD0: not read further (by use): no calls */
static void cp_d7dd0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7DE0: not read further (by use): no calls */
static void cp_d7de0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7DF0: not read further (by use): no calls */
static void cp_d7df0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7E00: not read further (by use): no calls */
static void cp_d7e00(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7E10: not read further (by use): no calls */
static void cp_d7e10(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D7EB0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void cp_sinit(GM_CTX) {
    I2_FN(0x807D7EB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(28, CP_PROFILE);
    R(3) = R(28) + 784;
    NV_R(27, gm_u32(R(28) + 784));
    R(6) = R(28) + 796;
    R(5) = R(28) + 808;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, CP_BSS_7320);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 1072;
    R(10) = gm_u32(R(28) + 796);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 808);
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
    BL(0x807D7F34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, CP_DATA_6440);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x807E0000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) - 31408;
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
    BL(0x807D7F9Cu, __register_global_object_8076D820);
    R(3) = R(28) + 820;
    R(6) = R(28) + 832;
    R(5) = R(28) + 844;
    NV_R(27, gm_u32(R(28) + 820));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1104;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 832);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 844);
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
    BL(0x807D7FFCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 31408;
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
    BL(0x807D8058u, __register_global_object_8076D820);
    R(3) = R(28) + 856;
    R(6) = R(28) + 868;
    R(5) = R(28) + 880;
    NV_R(27, gm_u32(R(28) + 856));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1140;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 868);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 880);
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
    BL(0x807D80B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 31408;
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
    BL(0x807D8114u, __register_global_object_8076D820);
    R(3) = R(28) + 892;
    R(6) = R(28) + 904;
    R(5) = R(28) + 916;
    NV_R(27, gm_u32(R(28) + 892));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1176;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 904);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 916);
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
    BL(0x807D8174u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 31408;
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
    BL(0x807D81D0u, __register_global_object_8076D820);
    R(3) = R(28) + 928;
    R(6) = R(28) + 940;
    R(5) = R(28) + 952;
    NV_R(27, gm_u32(R(28) + 928));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1212;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 940);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 952);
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
    BL(0x807D8230u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 31408;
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
    BL(0x807D828Cu, __register_global_object_8076D820);
    R(3) = R(28) + 964;
    R(6) = R(28) + 976;
    R(5) = R(28) + 988;
    NV_R(27, gm_u32(R(28) + 964));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 976);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 988);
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
    BL(0x807D82ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 31408;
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
    BL(0x807D8348u, __register_global_object_8076D820);
    R(3) = R(28) + 1000;
    R(6) = R(28) + 1012;
    R(5) = R(28) + 1024;
    NV_R(27, gm_u32(R(28) + 1000));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1284;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 1012);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1024);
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
    BL(0x807D83A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 31408;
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
    BL(0x807D8404u, __register_global_object_8076D820);
    R(3) = R(28) + 1036;
    R(6) = R(28) + 1048;
    R(5) = R(28) + 1060;
    NV_R(27, gm_u32(R(28) + 1036));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1320;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 1048);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1060);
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
    BL(0x807D8464u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 31408;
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
    BL(0x807D84C0u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    LFS(3, F_32);
    R(4) = 0x80430000u;
    LFS(1, F_16);
    R(3) = 0x80930000u;
    LFS(0, F_0_75);
    FS(2, F(3) + F(1));
    LFS(1, F_16_B7D8);
    R(0) = gm_u8(R(29) + 568);
    FS(0, F(0) * F(3));
    FS(1, F(1) + F(2));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    STFS(R(29) + 516, 0);
    STFS(R(29) + 512, 1);
    STFS(R(29) + 520, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80930000u;
        R(0) = 1;
        LFS(0, F_8_3125);
        R(4) = R(29) + 524;
        R(5) = 9728;
        R(3) = 6;
        STFS(R(29) + 524, 0);
        gm_set_u32(R(4) + 4, R(5));
        gm_set_u8(R(4) + 8, (uint8_t)R(3));
        gm_set_u8(R(29) + 568, (uint8_t)R(0));
    }
    R(11) = sp + 320;
}

/* 0x807D8640: the profile's build (CASTLE_BOSS_DOOR): new daCastleBossDoor_c, its constructor inlined (the vtable 0x809564F0) */
static void cbd_build(GM_CTX) {
    I2_FN(0x807D8640u);
    R(3) = 1664;
    BL(0x807D8654u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807D8660u, hle_fn_2_6AEF0);
    }
}

/* 0x807D8670: not read further (by use): no calls */
static void cbd_d8670(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807D8680: not read further (by use): no calls */
static void cbd_d8680(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807D8690: not read further (by use): no calls */
static void cbd_d8690(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807D86A0: daCastleBossDoor_c::daCastleBossDoor_c (by use: the build's constructor, the vtable 0x809564F0) */
static void cbd_ctor(GM_CTX) {
    I2_FN(0x807D86A0u);
    NV_R(31, R(3));
    BL(0x807D86B8u, hle___ct__5dEn_cFv);
    R(3) = R(31) + 1316;
    R(4) = CBD_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x807D86CCu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 1344, R(0));
    R(3) = R(31) + 1348;
    BL(0x807D86DCu, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31) + 1428;
    BL(0x807D86E4u, hle___ct__9dBg_ctr_cFv);
    R(3) = R(31);
}

/* 0x807D8700: daCastleBossDoor_c::dtor (vtable 0x809564F0 + 0x48) */
static void cbd_dtor(GM_CTX) {
    I2_FN(0x807D8700u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1428;
        BL(0x807D8730u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x807D873Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x807D8748u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807D8754u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807D8764u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807D8780: daCastleBossDoor_c::create (vtable 0x809564F0 + 0x8) */
static void cbd_create(GM_CTX) {
    I2_FN(0x807D8780u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D87A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 680);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D87B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = CBD_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807D87D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D87E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807D8800: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv; fields + 4 (by use) */
static void cbd_createModel_8800(GM_CTX) {
    I2_FN(0x807D8800u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, CBD_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807D883Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(5) = R(31) + 36;
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(31) + 12;
    }
    R(3) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 84;
    R(3) = R(3) + 4;
    if (CR_BIT(ctx, 2)) {
        R(4) = R(31) + 68;
    }
    BL(0x807D8870u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(4) = R(31) + 84;
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(31) + 68;
    }
    BL(0x807D8890u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x807D88B0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x807D88B8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x807D88C0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807D88E0: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv; fields + 4, + 172, + 176, + 180, + 911, + 1424 */
static void cbd_d88e0(GM_CTX) {
    I2_FN(0x807D88E0u);
    gptr sp = gm_frame_sp;
    R(4) = CBD_RO_64E8;
    LFS(0, R(4) + 20);
    R(0) = 0;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_Z);
    STFS(R(3) + 1412, 3);
    STFS(R(3) + 1416, 2);
    STFS(R(3) + 1420, 1);
    st16(base, (R(3) + 1424), R(0));
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(4) + 24);
        LFS(2, R(4) + 28);
        LFS(1, R(4) + 32);
        LFS(0, R(4) + 36);
        STFS(sp + 20, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(sp + 32, 0);
    } else {
        LFS(3, R(4) + 24);
        LFS(2, R(4) + 40);
        LFS(1, R(4) + 32);
        LFS(0, R(4) + 44);
        STFS(sp + 20, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(sp + 32, 0);
    }
    R(0) = 0;
    gm_set_u32(sp + 36, R(0));
    R(4) = R(31);
    R(5) = sp + 20;
    gm_set_u32(sp + 40, R(0));
    R(8) = sp + 8;
    R(6) = 3;
    gm_set_u32(sp + 44, R(0));
    R(7) = gm_u8(R(3) + 911);
    R(3) = R(3) + 1428;
    BL(0x807D89B4u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(31) + 1428;
    BL(0x807D89BCu, hle_entry__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x807D89E0: daCastleBossDoor_c::execute (vtable 0x809564F0 + 0x20) */
static void cbd_execute(GM_CTX) {
    I2_FN(0x807D89E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807D8A08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D8A1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1428;
    BL(0x807D8A24u, hle_calc__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807D8A40: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; fields + 172, + 176, + 180 (by use) */
static void cbd_calcModel_8a40(GM_CTX) {
    I2_FN(0x807D8A40u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x807D8A68u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x807D8A74u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807D8A80u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x807D8AA0: daCastleBossDoor_c::draw (vtable 0x809564F0 + 0x2C) */
static void cbd_draw(GM_CTX) {
    I2_FN(0x807D8AA0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D8ABCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807D8AD0: daCastleBossDoor_c::doDelete (vtable 0x809564F0 + 0x14) */
static void cbd_doDelete(GM_CTX) {
    I2_FN(0x807D8AD0u);
    R(3) = R(3) + 1428;
    BL(0x807D8AE4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x807D8B00: not read further (by use): no calls */
static void cbd_d8b00(GM_CTX) {
    STFS(R(3) + 1416, 1);
    STFS(R(3) + AC_POS_Y, 1);
}

/* 0x807D8B10: (empty; no StateID or vtable here refers to it) (by use) */
static void cbd_noop_d8b10(GM_CTX) {
    return;
}

/* 0x807D8B20: (empty; no StateID or vtable here refers to it) (by use) */
static void cbd_noop_d8b20(GM_CTX) {
    return;
}

/* 0x807D8B30: (empty; no StateID or vtable here refers to it) (by use) */
static void cbd_noop_d8b30(GM_CTX) {
    return;
}

/* 0x807D8B40: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 4, + 1424 (by use) */
static void cbd_playSound_8b40(GM_CTX) {
    I2_FN(0x807D8B40u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(6) = CBD_RO_64E8;
    R(5) = R(6) + 0;
    LFS(2, R(6) + 48);
    LFS(1, R(5) + 4);
    R(5) = R(3);
    R(0) = gm_u32(R(3) + FB_PARAM);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    LFS(0, R(6) + 52);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_ACCEL_Y, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
    st16(base, (R(3) + 1424), R(4));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(5) + 172;
        BL(0x807D8BACu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 762;
        R(6) = 0;
        BL(0x807D8BC0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(5) + 172;
        BL(0x807D8BE0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 765;
        R(6) = 0;
        BL(0x807D8BF4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
}

/* 0x807D8C10: (empty; no StateID or vtable here refers to it) (by use) */
static void cbd_noop_d8c10(GM_CTX) {
    return;
}

/* 0x807D8C20: probably an effect created; calls HandleYSpeed, doSpriteMovement, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib; fields + 4, + 96, + 172, + 176, + 180, + 236, + 1416, + 1424 (by use) */
static void cbd_effect_8c20(GM_CTX) {
    I2_FN(0x807D8C20u);
    gptr sp = gm_frame_sp;
    NV_R(31, CBD_RO_64E8);
    NV_R(30, R(3));
    BL(0x807D8C44u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x807D8C4Cu, hle_doSpriteMovement);
    LFS(0, R(30) + AC_POS_Y);
    LFS(2, R(30) + 1416);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    R(0) = (int16_t)ld16(base, (R(30) + 1424));
    if (CMPS(R(0), 1) < 0) {
        LFS(0, R(30) + AC_POS_Z);
        LFS(1, R(30) + AC_POS_Y);
        LFS(2, R(30) + AC_POS_X);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        R(0) = gm_u32(R(30) + FB_PARAM);
        R(0) = R(0) & 0xFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 28);
            FS(0, F(1) - F(0));
            STFS(sp + 24, 0);
        } else {
            if (CMPS(R(0), 1) == 0) {
                LFS(0, R(31) + 40);
                FS(0, F(1) - F(0));
                STFS(sp + 24, 0);
            }
        }
        LFS(0, R(31) + 60);
        LFS(1, R(31) + 56);
        R(3) = CBD_DATA_64E0;
        STFS(sp + 28, 1);
        R(5) = sp + 20;
        R(7) = sp + 8;
        R(4) = 0;
        STFS(sp + 8, 0);
        R(6) = 0;
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        BL(0x807D8CE4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(0) = gm_u32(R(30) + FB_PARAM);
        R(0) = R(0) & 0xFu;
        if (CMPS(R(0), 1) == 0) {
            R(3) = 0x80430000u;
            R(4) = 23;
            R(3) = gm_u32(R(3) - 24568);
            R(5) = 1;
            R(6) = 0;
            R(7) = 0;
            BL(0x807D8D10u, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
        }
        R(4) = R(31) + 0;
        R(3) = (int16_t)ld16(base, (R(30) + 1424));
        LFS(1, R(30) + 1416);
        LFS(0, R(4) + 12);
        R(0) = R(3) + 1;
        STFS(R(30) + AC_POS_Y, 1);
        STFS(R(30) + AC_SPEED_Y, 0);
        st16(base, (R(30) + 1424), R(0));
        return;
    }
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 48);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + AC_POS_Y, 2);
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = CBD_SID_DEMOWAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D8D64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807D8D80: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void cbd_playSound_8d80(GM_CTX) {
    I2_FN(0x807D8D80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    R(5) = CBD_RO_64E8;
    LFS(0, F_0_6518);
    R(4) = R(3) + AC_POS_X;
    LFS(1, R(5) + 16);
    R(5) = 0x80430000u;
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x807D8DC4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 764;
    R(6) = 0;
    BL(0x807D8DD8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x807D8DF0: (empty; no StateID or vtable here refers to it) (by use) */
static void cbd_noop_d8df0(GM_CTX) {
    return;
}

/* 0x807D8E00: not read further (by use): calls doSpriteMovement; fields + 96, + 176, + 1416 */
static void cbd_d8e00(GM_CTX) {
    I2_FN(0x807D8E00u);
    NV_R(31, CBD_RO_64E8);
    NV_R(30, R(3));
    LFS(1, R(31) + 64);
    LFS(0, R(3) + 1416);
    FS(31, F(1) + F(0));
    BL(0x807D8E38u, hle_doSpriteMovement);
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(31) + 48);
    FS(1, F(31) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    LFS(0, R(31) + 20);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(31) + 64);
        LFS(0, R(30) + 1416);
        R(3) = R(30);
        R(4) = CBD_SID_DEMOWAIT;
        FS(0, F(1) + F(0));
        STFS(R(30) + AC_POS_Y, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D8E8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807D8EB0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void cbd_sinit(GM_CTX) {
    I2_FN(0x807D8EB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, CBD_PROFILE);
    R(5) = R(29) + 808;
    R(11) = gm_u32(R(29) + 808);
    R(4) = R(29) + 820;
    R(3) = R(29) + 832;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, CBD_BSS_7560);
    R(9) = gm_u32(R(5) + 8);
    NV_R(26, R(29) + 916);
    R(8) = gm_u32(R(29) + 820);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 832);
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
    BL(0x807D8F30u, hle_fn_2_6AEC0);
    NV_R(27, R(3));
    R(4) = R(26);
    R(3) = R(28) + 12;
    BL(0x807D8F40u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(11) = gm_u32(sp + 112);
    NV_R(30, CBD_DATA_6880);
    R(10) = gm_u32(sp + 92);
    NV_R(31, 0x807E0000u);
    R(9) = gm_u32(sp + 96);
    R(4) = R(31) - 28224;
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
    BL(0x807D8FACu, __register_global_object_8076D820);
    R(5) = R(29) + 844;
    R(4) = R(29) + 856;
    R(3) = R(29) + 868;
    R(11) = gm_u32(R(29) + 844);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 956);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 856);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 868);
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
    BL(0x807D9008u, hle_fn_2_6AED0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x807D9018u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 28224;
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
    BL(0x807D9078u, __register_global_object_8076D820);
    R(5) = R(29) + 880;
    R(4) = R(29) + 892;
    R(3) = R(29) + 904;
    R(11) = gm_u32(R(29) + 880);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 996);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 892);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 904);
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
    BL(0x807D90D4u, hle_fn_2_6AEE0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x807D90E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 28224;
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
    BL(0x807D9144u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x807D9500: the profile's build (CASTLE_BOSS_KEY): new daCastleBossKey_c, its constructor inlined (the vtable 0x80956960) */
static void cbk_build(GM_CTX) {
    I2_FN(0x807D9500u);
    R(3) = 2416;
    BL(0x807D9514u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807D9520u, hle_fn_2_6BE60);
    }
}

/* 0x807D9530: not read further (by use): calls cbk_d9720, setFlag__10daPlBase_cFi; fields + 4 */
static void cbk_d9530(GM_CTX) {
    I2_FN(0x807D9530u);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    NV_R(30, gm_u32(R(4) + 4));
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D9560u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = CBK_SID_DEMOFALL;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D9578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D9594u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = CBK_SID_DEMOWAFT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D95ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            return;
        }
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(5) = gm_u32(R(3) + 24);
    if (CMPS(R(5), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(5) + 1108, R(0));
        R(3) = R(31);
        R(4) = R(30);
        gm_set_u32(R(5) + 1112, R(30));
        BL(0x807D95E0u, hle_fn_2_6BF70);
        R(3) = R(30);
        R(4) = 86;
        BL(0x807D95ECu, hle_setFlag__10daPlBase_cFi);
    }
}

/* 0x807D9610: daCastleBossKey_c::daCastleBossKey_c (by use: the build's constructor, the vtable 0x80956960) */
static void cbk_ctor(GM_CTX) {
    I2_FN(0x807D9610u);
    NV_R(31, R(3));
    BL(0x807D9628u, hle___ct__5dEn_cFv);
    R(3) = R(31) + 1316;
    R(4) = CBK_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x807D963Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 1344, R(0));
    R(3) = R(31) + 1348;
    BL(0x807D964Cu, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31) + 1524;
    R(6) = 296;
    R(4) = D_807C95E0;
    R(5) = D_807C4890;
    R(7) = 3;
    BL(0x807D966Cu, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x807D9690: daCastleBossKey_c::dtor (vtable 0x80956960 + 0x48) */
static void cbk_dtor(GM_CTX) {
    I2_FN(0x807D9690u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 296;
        R(4) = D_807C4890;
        R(6) = 3;
        R(3) = R(3) + 1524;
        BL(0x807D96CCu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x807D96D8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x807D96E4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807D96F0u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807D9700u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807D9720: not read further (by use): no calls; fields + 96 */
static void cbk_d9720(GM_CTX) {
    gm_set_u32(R(3) + 1452, R(4));
    R(4) = CBK_SID_DEMOCATCH;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D9740: daCastleBossKey_c::create (vtable 0x80956960 + 0x8) */
static void cbk_create(GM_CTX) {
    I2_FN(0x807D9740u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D9764u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D9778u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = CBK_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807D9794u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D97A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807D97C0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void cbk_createModel_97c0(GM_CTX) {
    I2_FN(0x807D97C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807D97F4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80950000u);
    R(5) = CBK_DATA_68F4;
    R(4) = R(31) + 26896;
    R(3) = R(3) + 4;
    BL(0x807D9814u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) + 26896;
    BL(0x807D9824u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x807D9844u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x807D984Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x807D9854u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807D9870: not read further (by use): calls fn_802BE540, ActivePhysics_InitWithStruct; fields + 172, + 176, + 180, + 288, + 1448, + 1520 */
static void cbk_d9870(GM_CTX) {
    I2_FN(0x807D9870u);
    NV_R(31, 0);
    NV_R(30, CBK_RO_6538);
    R(4) = R(30) + 0;
    LFS(0, R(30) + 104);
    NV_R(29, R(3));
    LFS(4, R(4) + 4);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_Z);
    STFS(R(3) + 1412, 3);
    STFS(R(3) + 1416, 2);
    STFS(R(3) + 1420, 1);
    STFS(R(3) + AC_SCALE_X, 4);
    STFS(R(3) + AC_SCALE_Y, 4);
    STFS(R(3) + AC_SCALE_Z, 4);
    STFS(R(3) + 1432, 0);
    STFS(R(3) + 1428, 0);
    STFS(R(3) + 1424, 0);
    STFS(R(3) + 1436, 0);
    gm_set_u8(R(3) + 1440, (uint8_t)R(31));
    gm_set_u32(R(3) + 1444, R(31));
    st16(base, (R(3) + 1448), R(31));
    gm_set_u32(R(3) + 1452, R(31));
    STFS(R(3) + 1464, 0);
    STFS(R(3) + 1460, 0);
    STFS(R(3) + 1456, 0);
    R(3) = R(3) + 1468;
    BL(0x807D98FCu, hle_fn_802BE540);
    LFS(0, R(30) + 104);
    R(4) = R(29);
    STFS(R(29) + 1516, 0);
    R(3) = R(29) + 328;
    R(5) = R(30) + 68;
    st16(base, (R(29) + 1520), R(31));
    BL(0x807D9918u, hle_ActivePhysics_InitWithStruct);
    R(3) = gm_u32(R(29) + AC_PROPERTIES);
    R(0) = 2;
    gm_set_u32(R(29) + 896, R(0));
    R(0) = R(3) & 0xFFFFFFF7u;
    R(3) = 1;
    gm_set_u32(R(29) + AC_PROPERTIES, R(0));
    gm_set_u8(R(29) + 1522, (uint8_t)R(31));
}

/* 0x807D9950: daCastleBossKey_c::execute (vtable 0x80956960 + 0x20) */
static void cbk_execute(GM_CTX) {
    I2_FN(0x807D9950u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807D9978u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D998Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807D99B0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 124, + 128, + 132, + 140, + 144, + 148, + 156, + 160 (by use) */
static void cbk_calcModel_99b0(GM_CTX) {
    I2_FN(0x807D99B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, CBK_RO_6538);
    NV_R(29, CBK_BSS_7620);
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807D99F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(29) + 336;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D9A04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(31) + AC_POS_X);
        R(3) = R(31) + 124;
        LFS(2, R(31) + AC_POS_Y);
        LFS(3, R(31) + AC_POS_Z);
        BL(0x807D9C90u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
        R(3) = R(31) + 124;
        st16(base, sp + 28, R(0));
        R(4) = sp + 28;
        BL(0x807D9CA4u, hle_applyRotationY__4mMtxFPs);
        R(0) = ld16(base, (R(31) + AC_ANGLE_X));
        R(3) = R(31) + 124;
        st16(base, sp + 24, R(0));
        R(4) = sp + 24;
        BL(0x807D9CB8u, hle_applyRotationX__4mMtxFPs);
        R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
        R(3) = R(31) + 124;
        st16(base, sp + 20, R(0));
        R(4) = sp + 20;
        BL(0x807D9CCCu, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(31) + 1348;
        R(4) = R(31) + 124;
        BL(0x807D9CD8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1348;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x807D9CE4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        return;
    }
    R(0) = gm_u8(R(29) + 448);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(30) + 108);
        R(3) = R(29) + 456;
        LFS(2, R(30) + 112);
        R(0) = 1;
        LFS(1, R(30) + 116);
        LFS(0, R(30) + 120);
        STFS(R(29) + 456, 3);
        STFS(R(3) + 4, 2);
        STFS(R(3) + 8, 1);
        STFS(R(3) + 12, 0);
        STFS(R(3) + 16, 2);
        STFS(R(3) + 20, 1);
        gm_set_u8(R(29) + 448, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(29) + 480);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(0) = 1;
        LFS(2, R(30) + 124);
        R(3) = R(29) + 484;
        LFS(3, F_182_044);
        LFS(1, R(30) + 128);
        LFS(0, R(30) + 104);
        FS(2, F(2) * F(3));
        FS(1, F(1) * F(3));
        gm_set_u8(R(29) + 480, (uint8_t)R(0));
        FS(0, F(0) * F(3));
        FU(2) = fctiw_bits(F(2), 1);
        FU(1) = fctiw_bits(F(1), 1);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 128; st64(base, ea_, FU(2)); }
        { uint32_t ea_ = sp + 136; st64(base, ea_, FU(1)); }
        R(0) = gm_u32(sp + 132);
        { uint32_t ea_ = sp + 144; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 140);
        R(5) = gm_u32(sp + 148);
        st16(base, (R(29) + 484), R(5));
        st16(base, (R(3) + 2), R(4));
        st16(base, (R(3) + 4), R(0));
    }
    R(3) = gm_u32(R(31) + 1452);
    R(4) = R(29) + 456;
    LFS(0, R(4) + 8);
    R(0) = gm_u32(R(3) + 5332);
    LFS(1, R(4) + 4);
    LFS(2, R(29) + 456);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    STFS(sp + 68, 2);
    STFS(sp + 72, 1);
    STFS(sp + 76, 0);
    int skip_2 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 3) != 0) skip_2 = 1;
    }
    if (!skip_2) {
        R(3) = R(29) + 456;
        LFS(2, R(3) + 12);
        LFS(1, R(3) + 16);
        LFS(0, R(3) + 20);
        STFS(sp + 68, 2);
        STFS(sp + 72, 1);
        STFS(sp + 76, 0);
    }
    LFS(0, R(31) + 1468);
    R(3) = sp + 56;
    STFS(R(31) + 124, 0);
    LFS(0, R(31) + 1472);
    STFS(R(31) + 128, 0);
    LFS(0, R(31) + 1476);
    STFS(R(31) + 132, 0);
    LFS(0, R(31) + 1480);
    STFS(R(31) + 136, 0);
    LFS(0, R(31) + 1484);
    STFS(R(31) + 140, 0);
    LFS(0, R(31) + 1488);
    STFS(R(31) + 144, 0);
    LFS(0, R(31) + 1492);
    STFS(R(31) + 148, 0);
    LFS(0, R(31) + 1496);
    STFS(R(31) + 152, 0);
    LFS(0, R(31) + 1500);
    STFS(R(31) + 156, 0);
    LFS(0, R(31) + 1504);
    STFS(R(31) + 160, 0);
    LFS(0, R(31) + 1508);
    STFS(R(31) + 164, 0);
    LFS(0, R(31) + 1512);
    STFS(R(31) + 168, 0);
    LFS(0, R(31) + 124);
    STFS(sp + 56, 0);
    LFS(0, R(31) + 140);
    STFS(sp + 60, 0);
    LFS(0, R(31) + 156);
    STFS(sp + 64, 0);
    LFS(0, R(31) + 128);
    STFS(sp + 44, 0);
    LFS(0, R(31) + 144);
    STFS(sp + 48, 0);
    LFS(0, R(31) + 160);
    STFS(sp + 52, 0);
    LFS(0, R(31) + 132);
    STFS(sp + 32, 0);
    LFS(0, R(31) + 148);
    STFS(sp + 36, 0);
    LFS(0, R(31) + 164);
    STFS(sp + 40, 0);
    BL(0x807D9BB4u, hle_fn_80170980);
    R(3) = sp + 44;
    BL(0x807D9BBCu, hle_fn_80170980);
    R(3) = sp + 32;
    BL(0x807D9BC4u, hle_fn_80170980);
    LFS(0, sp + 56);
    R(3) = sp + 80;
    STFS(R(31) + 124, 0);
    LFS(1, sp + 68);
    LFS(0, sp + 60);
    STFS(R(31) + 140, 0);
    LFS(2, sp + 72);
    LFS(0, sp + 64);
    STFS(R(31) + 156, 0);
    LFS(3, sp + 76);
    LFS(0, sp + 44);
    STFS(R(31) + 128, 0);
    LFS(0, sp + 48);
    STFS(R(31) + 144, 0);
    LFS(0, sp + 52);
    STFS(R(31) + 160, 0);
    LFS(0, sp + 32);
    STFS(R(31) + 132, 0);
    LFS(0, sp + 36);
    STFS(R(31) + 148, 0);
    LFS(0, sp + 40);
    STFS(R(31) + 164, 0);
    BL(0x807D9C20u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 80;
    R(5) = R(3);
    BL(0x807D9C30u, PSMTXConcat_801C0540);
    R(4) = R(29) + 484;
    R(0) = ld16(base, (R(29) + 484));
    R(5) = ld16(base, (R(4) + 4));
    R(3) = R(31) + 124;
    R(7) = ld16(base, (R(4) + 2));
    R(4) = sp + 8;
    st16(base, sp + 16, R(5));
    R(5) = sp + 12;
    R(6) = sp + 16;
    st16(base, sp + 12, R(7));
    st16(base, sp + 8, R(0));
    BL(0x807D9C60u, applyRotationZYX__4mMtxFPsPsPs_8016EFD0);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x807D9C6Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807D9C78u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x807D9D00: daCastleBossKey_c::draw (vtable 0x80956960 + 0x2C) */
static void cbk_draw(GM_CTX) {
    I2_FN(0x807D9D00u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D9D1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807D9D30: not read further (by use): calls fn_80056E30, fn_8016F130; fields + 1452, + 1456, + 1460, + 1464 */
static void cbk_d9d30(GM_CTX) {
    I2_FN(0x807D9D30u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1452);
    BL(0x807D9D4Cu, hle_fn_80056E30);
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 1468;
    R(5) = 11;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D9D64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1468;
    R(4) = R(31) + 1456;
    BL(0x807D9D70u, hle_fn_8016F130);
    LFS(2, R(31) + 1456);
    LFS(1, R(31) + 1460);
    LFS(0, R(31) + 1464);
    STFS(R(31) + AC_POS_X, 2);
    STFS(R(31) + AC_POS_Y, 1);
    STFS(R(31) + AC_POS_Z, 0);
}

/* 0x807D9DA0: daCastleBossKey_c::doDelete (vtable 0x80956960 + 0x14) */
static void cbk_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807D9DB0: not read further (by use): no calls */
static void cbk_d9db0(GM_CTX) {
    LFS(2, R(4) + 176);
    R(5) = CBK_RO_6538;
    LFS(1, R(4) + 180);
    LFS(0, R(5) + 64);
    LFS(3, R(4) + 172);
    FS(0, F(2) + F(0));
    STFS(R(3) + 0, 3);
    STFS(R(3) + FB_PROF_NAME, 1);
    STFS(R(3) + FB_PARAM, 0);
}

/* 0x807D9DE0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 1522 (by use) */
static void cbk_playSound_9de0(GM_CTX) {
    I2_FN(0x807D9DE0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1522);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x807D9E18u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 768;
        R(6) = 0;
        BL(0x807D9E2Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    R(0) = 1;
    gm_set_u8(R(30) + 1522, (uint8_t)R(0));
}

/* 0x807D9E50: daCastleBossKey_c::initializeState_DemoWait (its StateID's, sinit) */
static void cbk_initializeState_DemoWait(GM_CTX) {
    return;
}

/* 0x807D9E60: daCastleBossKey_c::finalizeState_DemoWait (its StateID's, sinit) */
static void cbk_finalizeState_DemoWait(GM_CTX) {
    return;
}

/* 0x807D9E70: daCastleBossKey_c::executeState_DemoWait (its StateID's, sinit) */
static void cbk_executeState_DemoWait(GM_CTX) {
    return;
}

/* 0x807D9E80: daCastleBossKey_c::initializeState_DemoFall (its StateID's, sinit) */
static void cbk_initializeState_DemoFall(GM_CTX) {
    I2_FN(0x807D9E80u);
    R(4) = 0x80930000u;
    R(5) = CBK_RO_6538;
    LFS(1, R(5) + 8);
    R(0) = 0;
    NV_R(31, R(3));
    LFS(0, F_0_65A0);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
    gm_set_u8(R(3) + 1440, (uint8_t)R(0));
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    gm_set_u32(R(3) + 1444, R(0));
    R(3) = R(3) + 328;
    BL(0x807D9ED0u, hle_ActivePhysics_AddToList);
    R(0) = 1;
    gm_set_u8(R(31) + AC_VISIBLE, (uint8_t)R(0));
}

/* 0x807D9EF0: daCastleBossKey_c::finalizeState_DemoFall (its StateID's, sinit) */
static void cbk_finalizeState_DemoFall(GM_CTX) {
    return;
}

/* 0x807D9F00: daCastleBossKey_c::executeState_DemoFall (its StateID's, sinit) */
static void cbk_executeState_DemoFall(GM_CTX) {
    I2_FN(0x807D9F00u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = sp + 16;
    R(4) = R(30);
    BL(0x807D9F24u, hle_fn_2_6C600);
    R(12) = gm_u32(R(30) + 1524);
    R(3) = R(30) + 1524;
    R(6) = sp + 16;
    R(12) = gm_u32(R(12) + 160);
    R(4) = CBK_DATA_6920;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x807D9F50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1820);
    R(3) = R(30) + 1820;
    R(6) = sp + 16;
    R(12) = gm_u32(R(12) + 160);
    R(4) = CBK_DATA_6930;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x807D9F7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x807D9F84u, hle_doSpriteMovement);
    R(4) = (int16_t)ld16(base, (R(30) + 258));
    R(5) = 0x80430000u;
    NV_R(31, gm_u32(R(30) + 0));
    R(3) = sp + 8;
    R(0) = R(4) + 1024;
    st16(base, (R(30) + 258), R(0));
    R(4) = R(30) + 172;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x807D9FA8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 766;
    R(7) = 0;
    BL(0x807D9FC0u, fn_80199390);
}

/* 0x807D9FE0: daCastleBossKey_c::initializeState_DemoWaft (its StateID's, sinit) */
static void cbk_initializeState_DemoWaft(GM_CTX) {
    R(5) = gm_u32(R(3) + AC_PROPERTIES);
    R(4) = 1;
    LFS(0, R(3) + AC_POS_Y);
    R(0) = 0;
    R(5) = R(5) | 0x8u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(5));
    gm_set_u8(R(3) + AC_VISIBLE, (uint8_t)R(4));
    STFS(R(3) + 1516, 0);
    st16(base, (R(3) + 1520), R(0));
    { uint32_t ea_ = R(3) + 1524; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807DA020: daCastleBossKey_c::finalizeState_DemoWaft (its StateID's, sinit) */
static void cbk_finalizeState_DemoWaft(GM_CTX) {
    return;
}

/* 0x807DA030: daCastleBossKey_c::executeState_DemoWaft (its StateID's, sinit) */
static void cbk_executeState_DemoWaft(GM_CTX) {
    I2_FN(0x807DA030u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = sp + 24;
    R(4) = R(30);
    BL(0x807DA054u, hle_fn_2_6C600);
    R(12) = gm_u32(R(30) + 1820);
    R(3) = R(30) + 1820;
    R(6) = sp + 24;
    R(12) = gm_u32(R(12) + 160);
    R(4) = CBK_DATA_6930;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x807DA080u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int16_t)ld16(base, (R(30) + 258));
    R(5) = sp + 8;
    R(3) = (int16_t)ld16(base, (R(30) + 1520));
    R(0) = R(4) + 1024;
    st16(base, (R(30) + 258), R(0));
    R(0) = R(3) + 256;
    st16(base, (R(30) + 1520), R(0));
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80930000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x807DA0B4u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + 1516);
    R(3) = CBK_RO_6538;
    R(5) = 0x80430000u;
    LFS(2, R(3) + 40);
    R(4) = R(30) + 172;
    NV_R(31, gm_u32(R(30) + 0));
    R(3) = sp + 16;
    FS(1, F(2) * F(1));
    FS(0, F(0) - F(1));
    STFS(R(30) + 176, 0);
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x807DA0E8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 16;
    R(4) = 766;
    R(7) = 0;
    BL(0x807DA100u, fn_80199390);
}

/* 0x807DA120: daCastleBossKey_c::initializeState_DemoRise (its StateID's, sinit) */
static void cbk_initializeState_DemoRise(GM_CTX) {
    R(4) = 0x80930000u;
    R(5) = CBK_RO_6538;
    LFS(3, F_0_65A0);
    LFS(4, R(5) + 20);
    LFS(2, R(3) + 1424);
    LFS(1, R(3) + 1428);
    LFS(0, R(3) + 1432);
    STFS(R(3) + AC_SPEED_X, 3);
    STFS(R(3) + AC_SPEED_Y, 4);
    STFS(R(3) + AC_SPEED_Z, 3);
    STFS(R(3) + AC_ACCEL_Y, 3);
    STFS(R(3) + AC_POS_X, 2);
    STFS(R(3) + AC_POS_Y, 1);
    STFS(R(3) + AC_POS_Z, 0);
}

/* 0x807DA160: daCastleBossKey_c::finalizeState_DemoRise (its StateID's, sinit) */
static void cbk_finalizeState_DemoRise(GM_CTX) {
    return;
}

/* 0x807DA170: daCastleBossKey_c::executeState_DemoRise (its StateID's, sinit) */
static void cbk_executeState_DemoRise(GM_CTX) {
    I2_FN(0x807DA170u);
    NV_R(31, R(3));
    BL(0x807DA188u, hle_doSpriteMovement);
    R(3) = 0x80930000u;
    LFS(1, R(31) + 1428);
    LFS(2, F_1600);
    LFS(0, R(31) + AC_POS_Y);
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + AC_POS_Y, 1);
    }
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(0) = R(3) + 1024;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x807DA1D0: daCastleBossKey_c::initializeState_DemoCatch (its StateID's, sinit) */
static void cbk_initializeState_DemoCatch(GM_CTX) {
    I2_FN(0x807DA1D0u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, CBK_RO_6538);
    NV_R(30, R(3));
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    R(3) = R(3) + 328;
    BL(0x807DA200u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 0;
    LFS(1, R(31) + 104);
    LFS(0, R(3) + 52);
    R(4) = 0x80430000u;
    LFS(4, R(3) + 48);
    FU(3) = FU(0) ^ 0x8000000000000000ull;
    R(0) = gm_u32(R(30) + AC_PROPERTIES);
    LFS(2, R(30) + AC_POS_Y);
    LFS(0, R(31) + 140);
    R(0) = R(0) & 0xFFFFFFF7u;
    STFS(R(30) + AC_ACCEL_Y, 3);
    R(3) = gm_u32(R(30) + 1452);
    STFS(R(30) + 1436, 2);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 4);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    STFS(R(30) + 252, 1);
    gm_set_u32(R(30) + AC_PROPERTIES, R(0));
    R(12) = gm_u32(R(3) + 96);
    NV_R(31, gm_u32(SCOREMNG_P));
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DA264u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    LFS(1, DSCOREMNG_C_SMC_SCORE_X);
    LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
    R(3) = R(31);
    R(4) = R(30);
    R(6) = (int8_t)R(0);
    R(5) = 5;
    BL(0x807DA28Cu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
    R(4) = R(30);
    R(3) = sp + 16;
    BL(0x807DA2A0u, hle_fn_2_6C600);
    R(5) = sp + 16;
    R(3) = CBK_DATA_6940;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x807DA2BCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(12) = gm_u32(R(30) + 1524);
    R(3) = R(30) + 1524;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DA2D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x807DA2E4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 767;
    R(6) = 0;
    BL(0x807DA2F8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x807DA310: daCastleBossKey_c::finalizeState_DemoCatch (its StateID's, sinit) */
static void cbk_finalizeState_DemoCatch(GM_CTX) {
    return;
}

/* 0x807DA320: daCastleBossKey_c::executeState_DemoCatch (its StateID's, sinit) */
static void cbk_executeState_DemoCatch(GM_CTX) {
    I2_FN(0x807DA320u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) == 0) {
        BL(0x807DA344u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x807DA34Cu, hle_doSpriteMovement);
        LFS(1, R(31) + AC_POS_Y);
        LFS(0, R(31) + 1436);
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = R(3) + 7000;
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 0x80930000u;
            LFS(1, R(31) + AC_SPEED_Y);
            LFS(0, F_0_65A0);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(3) = gm_u32(R(31) + 864);
                R(0) = 0;
                gm_set_u8(R(31) + AC_VISIBLE, (uint8_t)R(0));
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 864, R(0));
            }
        }
    }
}

/* 0x807DA3B0: daCastleBossKey_c::initializeState_DemoFlaunt (its StateID's, sinit) */
static void cbk_initializeState_DemoFlaunt(GM_CTX) {
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    R(4) = 0x80930000u;
    LFS(0, F_0_01);
    R(6) = 16384;
    R(0) = R(0) & 0xFFFFFFF7u;
    R(5) = 42;
    R(4) = 1;
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    st16(base, (R(3) + AC_ANGLE_Y), R(6));
    st16(base, (R(3) + 1448), R(5));
    gm_set_u32(R(3) + 864, R(4));
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
}

/* 0x807DA3F0: daCastleBossKey_c::finalizeState_DemoFlaunt (its StateID's, sinit) */
static void cbk_finalizeState_DemoFlaunt(GM_CTX) {
    return;
}

/* 0x807DA400: daCastleBossKey_c::executeState_DemoFlaunt (its StateID's, sinit) */
static void cbk_executeState_DemoFlaunt(GM_CTX) {
    I2_FN(0x807DA400u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1522);
    if (CMPS(R(0), 0) != 0) {
        R(4) = R(31);
        R(3) = sp + 12;
        BL(0x807DA42Cu, hle_fn_2_6C600);
        R(12) = gm_u32(R(31) + 1524);
        R(3) = R(31) + 1524;
        R(6) = sp + 12;
        R(12) = gm_u32(R(12) + 160);
        R(4) = CBK_DATA_6950;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x807DA458u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(0, R(31) + AC_SCALE_X);
            R(4) = CBK_RO_6538;
            R(5) = 0x80930000u;
            STFS(sp + 8, 0);
            R(3) = sp + 8;
            LFS(1, F_1_65CC);
            LFS(2, R(4) + 56);
            BL(0x807DA4BCu, fn_8015F470);
            LFS(0, sp + 8);
            R(3) = R(31);
            STFS(R(31) + AC_SCALE_X, 0);
            STFS(R(31) + AC_SCALE_Y, 0);
            STFS(R(31) + AC_SCALE_Z, 0);
            BL(0x807DA4D4u, hle_fn_2_6C580);
            return;
        }
        return;
    }
    R(3) = (int16_t)ld16(base, (R(31) + 1448));
    R(0) = R(3) - 1;
    st16(base, (R(31) + 1448), R(0));
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    R(3) = 1;
    R(0) = 2;
    gm_set_u8(R(31) + AC_VISIBLE, (uint8_t)R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x807DA4F0: daCastleBossKey_c::initializeState_DemoInvisible (its StateID's, sinit) */
static void cbk_initializeState_DemoInvisible(GM_CTX) {
    R(4) = gm_u32(R(3) + AC_PROPERTIES);
    R(0) = 0;
    gm_set_u8(R(3) + AC_VISIBLE, (uint8_t)R(0));
    R(0) = R(4) & 0xFFFFFFF7u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
}

/* 0x807DA510: daCastleBossKey_c::finalizeState_DemoInvisible (its StateID's, sinit) */
static void cbk_finalizeState_DemoInvisible(GM_CTX) {
    return;
}

/* 0x807DA520: daCastleBossKey_c::executeState_DemoInvisible (its StateID's, sinit) */
static void cbk_executeState_DemoInvisible(GM_CTX) {
    return;
}

/* 0x807DA530: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void cbk_sinit(GM_CTX) {
    I2_FN(0x807DA530u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(28, CBK_PROFILE);
    R(3) = R(28) + 772;
    NV_R(27, gm_u32(R(28) + 772));
    R(6) = R(28) + 784;
    R(5) = R(28) + 796;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, CBK_BSS_7620);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 1024;
    R(10) = gm_u32(R(28) + 784);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 796);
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
    BL(0x807DA5B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, CBK_DATA_6DF4);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x807E0000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) - 21856;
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
    BL(0x807DA61Cu, __register_global_object_8076D820);
    R(3) = R(28) + 808;
    R(6) = R(28) + 820;
    R(5) = R(28) + 832;
    NV_R(27, gm_u32(R(28) + 808));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1060;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 820);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 832);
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
    BL(0x807DA67Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 21856;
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
    BL(0x807DA6D8u, __register_global_object_8076D820);
    R(3) = R(28) + 844;
    R(6) = R(28) + 856;
    R(5) = R(28) + 868;
    NV_R(27, gm_u32(R(28) + 844));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1096;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 856);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 868);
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
    BL(0x807DA738u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 21856;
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
    BL(0x807DA794u, __register_global_object_8076D820);
    R(3) = R(28) + 880;
    R(6) = R(28) + 892;
    R(5) = R(28) + 904;
    NV_R(27, gm_u32(R(28) + 880));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1132;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 892);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 904);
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
    BL(0x807DA7F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 21856;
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
    BL(0x807DA850u, __register_global_object_8076D820);
    R(3) = R(28) + 916;
    R(6) = R(28) + 928;
    R(5) = R(28) + 940;
    NV_R(27, gm_u32(R(28) + 916));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1168;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 928);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 940);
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
    BL(0x807DA8B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 21856;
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
    BL(0x807DA90Cu, __register_global_object_8076D820);
    R(3) = R(28) + 952;
    R(6) = R(28) + 964;
    R(5) = R(28) + 976;
    NV_R(27, gm_u32(R(28) + 952));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1208;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 964);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 976);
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
    BL(0x807DA96Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 21856;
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
    BL(0x807DA9C8u, __register_global_object_8076D820);
    R(3) = R(28) + 988;
    R(6) = R(28) + 1000;
    R(5) = R(28) + 1012;
    NV_R(27, gm_u32(R(28) + 988));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 1000);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1012);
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
    BL(0x807DAA28u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 21856;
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
    BL(0x807DAA84u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x807DAC20: the profile's build (CASTLE_KOKOOPA_DEMO_1ST): new daCastleKokoopaDemo1st_c, its constructor inlined (the vtable 0x80956FA0) */
static void kd1_build(GM_CTX) {
    I2_FN(0x807DAC20u);
    R(3) = 1424;
    BL(0x807DAC40u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807DAC50u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u32(R(30) + 984, R(31));
        NV_R(29, R(30) + 1120);
        R(3) = KD1_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x807DAC70u, hle___ct__Q23EGG6EffectFv);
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

/* 0x807DACC0: not read further (by use): calls getPlayer__9daPyMng_cFi, kd1_db930, demoControlAllPlayers__7WLClassFv, kd1_db960, kd1_dba30, kd1_db450; fields + 172, + 1032 */
static void kd1_dacc0(GM_CTX) {
    I2_FN(0x807DACC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(3) + 1032);
    NV_R(30, R(3));
    NV_R(31, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_3 = 0;
    int skip_4 = 0;
    int skip_5 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_3 = 1;
        }
        if (!skip_3) {
            if (CMPS(R(0), 3) == 0) {
                skip_4 = 1;
            }
            if (!skip_4) {
                skip_5 = 1;
            }
        }
    }
    if (!skip_5) {
        if (!skip_4) {
            if (!skip_3) {
                R(3) = 0x80930000u;
                NV_R(28, 0);
                LFS(31, F_32_6618);
                for (;;) {
                    LFS(0, R(30) + AC_POS_X);
                    R(3) = R(28);
                    FS(30, F(0) - F(31));
                    BL(0x807DAD28u, hle_getPlayer__9daPyMng_cFi);
                    NV_R(29, R(3));
                    R(3) = R(30);
                    R(4) = R(28);
                    BL(0x807DAD38u, hle_fn_2_6E180);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(0, R(29) + 172);
                        cr_fcmp(ctx, 0, F(0), F(30));
                        if (CR_BIT(ctx, 1)) {
                            R(3) = 0x80430000u;
                            R(3) = gm_u32(R(3) - 25452);
                            BL(0x807DAD58u, hle_demoControlAllPlayers__7WLClassFv);
                            R(3) = 0x80430000u;
                            R(0) = 1;
                            R(5) = gm_u32(D_80429E18);
                            R(4) = 0x80430000u;
                            R(3) = R(30);
                            gm_set_u32(R(5) + 0, R(0));
                            R(4) = gm_u32(R(4) - 24816);
                            gm_set_u32(R(4) + 348, R(0));
                            BL(0x807DAD7Cu, hle_fn_2_6E1B0);
                            R(3) = gm_u32(R(30) + 1032);
                            R(0) = R(3) + 1;
                            gm_set_u32(R(30) + 1032, R(0));
                            skip_5 = 1;
                            break;
                        }
                        if (skip_5) break;
                    }
                    if (skip_5) break;
                    NV_R(28, R(28) + 1);
                    if (CMPS(R(28), 4) >= 0) break;
                    GM_LOOP();
                }
                if (!skip_5) {
                    skip_5 = 1;
                }
            }
            if (!skip_5) {
                NV_R(28, R(30));
                NV_R(27, 0);
                for (;;) {
                    R(3) = R(27);
                    BL(0x807DADACu, hle_getPlayer__9daPyMng_cFi);
                    NV_R(29, R(3));
                    R(3) = R(30);
                    R(4) = R(27);
                    BL(0x807DADBCu, hle_fn_2_6E180);
                    if (CMPS(R(3), 0) != 0) {
                        gm_set_u32(R(28) + 1068, R(29));
                        NV_R(28, R(28) + 4);
                    }
                    NV_R(27, R(27) + 1);
                    if (CMPS(R(27), 4) >= 0) break;
                    GM_LOOP();
                }
                R(6) = 0;
                for (;;) {
                    { uint32_t a_ = R(6); R(4) = 0x4u - a_; ctx->xer_ca = 0x4u >= a_; }
                    R(3) = R(30) + FB_PARAM;
                    R(0) = R(4) - 1;
                    ctx->ctr = R(0);
                    if (CMPS(R(4), 1) > 0) {
                        for (;;) {
                            R(5) = gm_u32(R(3) + 1068);
                            if (CMPS(R(5), 0) != 0) {
                                R(4) = gm_u32(R(3) + 1064);
                                if (CMPS(R(4), 0) != 0) {
                                    LFS(1, R(5) + 172);
                                    LFS(0, R(4) + 172);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    if (CR_BIT(ctx, 0)) {
                                        gm_set_u32(R(3) + 1064, R(5));
                                        gm_set_u32(R(3) + 1068, R(4));
                                    }
                                }
                            }
                            R(3) = R(3) + 4;
                            ctx->ctr--;
                            if (!(ctx->ctr != 0)) break;
                            GM_LOOP();
                        }
                    }
                    R(6) = R(6) + 1;
                    if (CMPS(R(6), 3) >= 0) break;
                    GM_LOOP();
                }
                R(3) = R(30);
                BL(0x807DAE44u, hle_fn_2_6E280);
                R(3) = gm_u32(R(30) + 1032);
                R(0) = R(3) + 1;
                gm_set_u32(R(30) + 1032, R(0));
                skip_5 = 1;
            }
        }
        if (!skip_5) {
            BL(0x807DAE58u, hle_fn_2_6E280);
            R(3) = R(30);
            BL(0x807DAE60u, hle_fn_2_6DCA0);
            NV_R(31, 1);
        }
    }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(31);
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 32;
}

/* 0x807DAE90: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc, kd1_db9e0; fields + 4, + 172, + 176, + 992, + 1000, + 1096 */
static void kd1_dae90(GM_CTX) {
    I2_FN(0x807DAE90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(0) = gm_u32(R(3) + FB_PARAM);
    NV_R(29, KD1_RO_65E0);
    R(4) = R(0) & 0xFu;
    gm_set_u32(R(3) + 992, R(4));
    R(0) = ((int32_t)R(4) * 28);
    NV_R(30, KD1_DATA_6E68);
    NV_R(27, R(3));
    LFS(1, R(29) + 64);
    LFS(8, R(29) + 68);
    R(9) = 0x80430000u;
    LFS(0, R(30) + R(0));
    R(10) = R(30) + R(0);
    LFS(7, R(29) + 60);
    NV_R(31, 0);
    FS(0, F(1) + F(0));
    LFS(3, R(3) + AC_POS_X);
    LFS(5, R(29) + 72);
    R(4) = R(27);
    LFS(4, R(29) + 80);
    NV_R(28, sp + 44);
    FS(1, F(0) * F(8));
    LFS(0, R(29) + 76);
    LFS(2, R(3) + AC_POS_Y);
    R(6) = sp + 32;
    R(5) = 0;
    R(7) = 0;
    FS(6, F(7) * F(1));
    LFS(1, R(29) + 84);
    R(8) = 0;
    FS(6, F(3) + F(6));
    STFS(R(3) + 1000, 6);
    FS(0, F(0) + F(6));
    LFS(3, R(10) + 12);
    FS(3, F(7) * F(3));
    STFS(R(3) + 1008, 5);
    STFS(R(3) + 1012, 5);
    FS(3, F(6) + F(3));
    STFS(R(3) + 1016, 5);
    STFS(R(3) + 1004, 3);
    STFS(R(3) + 1020, 5);
    R(9) = gm_u32(R(9) - 25088);
    LFS(3, R(9) + 64);
    FS(3, F(3) * F(8));
    STFS(R(3) + 1024, 0);
    gm_set_u8(R(3) + 1028, (uint8_t)R(31));
    FS(0, F(6) - F(3));
    STFS(R(3) + 1084, 5);
    STFS(R(3) + 1088, 0);
    gm_set_u32(R(3) + 1108, R(31));
    gm_set_u32(R(3) + 1112, R(31));
    gm_set_u32(R(3) + 1116, R(31));
    gm_set_u32(R(3) + 996, R(31));
    R(3) = 33;
    LFS(0, R(30) + R(0));
    LFS(3, R(10) + 20);
    FS(5, F(0) * F(8));
    LFS(0, R(10) + 24);
    FS(3, F(7) * F(3));
    STFS(sp + 40, 1);
    FS(0, F(7) * F(0));
    STFS(sp + 52, 1);
    FS(3, F(2) + F(3));
    FS(1, F(2) + F(0));
    FS(4, F(4) + F(5));
    STFS(sp + 36, 3);
    STFS(sp + 48, 1);
    FS(0, F(7) * F(4));
    FS(1, F(6) - F(0));
    FS(0, F(6) + F(0));
    STFS(sp + 32, 1);
    STFS(sp + 44, 0);
    BL(0x807DAFCCu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    gm_set_u32(R(27) + 1096, R(3));
    R(4) = R(27);
    R(6) = R(28);
    R(3) = 33;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    BL(0x807DAFECu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    gm_set_u32(R(27) + 1100, R(3));
    R(3) = R(27);
    LFS(1, R(29) + 88);
    LFS(2, sp + 36);
    LFS(0, sp + 32);
    FS(1, F(2) + F(1));
    STFS(sp + 36, 1);
    R(4) = gm_u32(R(27) + 1096);
    STFS(R(4) + 172, 0);
    LFS(0, sp + 36);
    STFS(R(4) + 176, 0);
    LFS(0, sp + 40);
    STFS(R(4) + 180, 0);
    BL(0x807DB024u, hle_fn_2_6E230);
    LFS(0, R(29) + 92);
    R(4) = R(27);
    LFS(2, R(29) + 60);
    R(6) = sp + 20;
    FS(3, F(0) + F(1));
    LFS(1, R(27) + AC_POS_Y);
    LFS(4, R(27) + 1000);
    R(3) = 34;
    LFS(0, R(29) + 72);
    R(5) = 0;
    FS(2, F(2) * F(3));
    STFS(sp + 28, 0);
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 20, 4);
    FS(0, F(1) + F(2));
    STFS(sp + 24, 0);
    BL(0x807DB06Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    gm_set_u32(R(27) + 1104, R(3));
    R(4) = CBK_SID_DEMOINVISIBLE;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DB088u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(27) + 992);
    R(4) = R(27);
    LFS(1, R(27) + AC_POS_Y);
    R(6) = sp + 8;
    R(0) = ((int32_t)R(0) * 28);
    LFS(2, R(27) + 1000);
    LFS(0, R(29) + 96);
    R(3) = 30;
    LFS(3, R(29) + 60);
    R(5) = 0;
    R(7) = R(30) + R(0);
    STFS(sp + 8, 2);
    LFS(2, R(7) + 16);
    R(7) = 0;
    STFS(sp + 16, 0);
    R(8) = 0;
    FS(0, F(3) * F(2));
    FS(0, F(1) + F(0));
    STFS(sp + 12, 0);
    BL(0x807DB0D8u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    R(0) = 1;
    gm_set_u32(R(27) + 1092, R(3));
    R(11) = sp + 80;
    gm_set_u32(R(27) + 1036, R(0));
    gm_set_u32(R(27) + 1040, R(0));
    gm_set_u32(R(27) + 1044, R(0));
    gm_set_u32(R(27) + 1048, R(0));
    gm_set_u32(R(27) + 1052, R(0));
    gm_set_u32(R(27) + 1056, R(0));
    gm_set_u32(R(27) + 1060, R(0));
    gm_set_u32(R(27) + 1064, R(0));
    gm_set_u32(R(27) + 1068, R(31));
    gm_set_u32(R(27) + 1072, R(31));
    gm_set_u32(R(27) + 1076, R(31));
    gm_set_u32(R(27) + 1080, R(31));
    gm_set_u32(R(27) + 1032, R(0));
}

/* 0x807DB130: not read further (by use): calls cbd_d8b00; fields + 1100 */
static void kd1_db130(GM_CTX) {
    I2_FN(0x807DB130u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1100);
    BL(0x807DB14Cu, hle_fn_2_6B350);
    R(3) = gm_u32(R(31) + 1100);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DB160u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807DB180: not read further (by use): calls fn_800FBFB0, IsCourseClear__6dWmLibFii; fields + 992 */
static void kd1_db180(GM_CTX) {
    I2_FN(0x807DB180u);
    NV_R(31, 0);
    NV_R(30, gm_u32(R(3) + 992));
    BL(0x807DB1A0u, hle_fn_800FBFB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = 23;
        BL(0x807DB1B4u, hle_IsCourseClear__6dWmLibFii);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(DINFO_C_MGAMEFLAG);
            R(0) = R(0) & 0x10u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                return;
            }
        }
    }
    NV_R(31, 1);
    R(3) = R(31);
}

/* 0x807DB1F0: not read further (by use): calls kd1_db180, setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e */
static void kd1_db1f0(GM_CTX) {
    I2_FN(0x807DB1F0u);
    BL(0x807DB200u, hle_fn_2_6D9D0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 3;
        R(4) = 0;
        R(5) = 0;
        R(6) = 4;
        BL(0x807DB21Cu, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x807DB240: daCastleKokoopaDemo1st_c::execute (vtable 0x80956FA0 + 0x20) */
static void kd1_execute(GM_CTX) {
    I2_FN(0x807DB240u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1028);
    if (CMPS(R(0), 0) == 0) {
        BL(0x807DB264u, hle_fn_2_6DBD0);
    }
    R(3) = R(31);
    BL(0x807DB26Cu, onExecute__12daBossDemo_cFv_8001CCB0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807DB290: daCastleKokoopaDemo1st_c::doDelete (vtable 0x80956FA0 + 0x14) */
static void kd1_doDelete(GM_CTX) {
    I2_FN(0x807DB290u);
    BL(0x807DB2A0u, onDelete__12daBossDemo_cFv_8001CD10);
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 25452);
    BL(0x807DB2B0u, hle_disableDemoControl__7WLClassFb);
    R(3) = 1;
}

/* 0x807DB2D0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 992 */
static void kd1_db2d0(GM_CTX) {
    R(0) = gm_u32(R(3) + 992);
    R(3) = KD1_RO_6644;
    R(4) = 0;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = ld16(base, (R(3) + R(0)));
    hle_search__7fBase_cF6ActorsP7fBase_c(ctx, base); return;
}

/* 0x807DB2F0: not read further (by use): calls kd1_dba30, fn_8015F470, kd1_db750; fields + 992, + 1084, + 1088 */
static void kd1_db2f0(GM_CTX) {
    I2_FN(0x807DB2F0u);
    NV_R(30, R(3));
    BL(0x807DB30Cu, hle_fn_2_6E280);
    NV_R(31, 0x80430000u);
    R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(4) = KD1_RO_65E0;
    LFS(1, R(30) + 1088);
    R(3) = R(30) + 1084;
    LFS(0, R(5) + 56);
    STFS(R(30) + 1084, 0);
    LFS(2, R(4) + 12);
    BL(0x807DB334u, fn_8015F470);
    R(4) = gm_u32(R(31) - 25088);
    NV_R(31, R(3));
    LFS(0, R(30) + 1084);
    STFS(R(4) + 88, 0);
    R(0) = gm_u32(R(30) + 992);
    if (CMPS(R(0), 4) == 0) {
        R(3) = R(30);
        BL(0x807DB358u, hle_fn_2_6DFA0);
        NV_R(31, R(31) & R(3));
    }
    R(3) = R(31);
}

/* 0x807DB380: not read further (by use): calls fn_800B30C0; fields + 992, + 1096 */
static void kd1_db380(GM_CTX) {
    I2_FN(0x807DB380u);
    gptr sp = gm_frame_sp;
    R(9) = 788;
    R(8) = 789;
    R(7) = 790;
    R(6) = 791;
    R(5) = 792;
    R(4) = 793;
    R(0) = 794;
    NV_R(31, R(3));
    gm_set_u32(sp + 8, R(9));
    gm_set_u32(sp + 12, R(8));
    gm_set_u32(sp + 16, R(7));
    gm_set_u32(sp + 20, R(6));
    gm_set_u32(sp + 24, R(5));
    gm_set_u32(sp + 28, R(4));
    gm_set_u32(sp + 32, R(0));
    BL(0x807DB3D0u, fn_800B30C0);
    R(5) = gm_u32(R(31) + 1096);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25244);
    R(4) = sp + 8;
    LFS(0, R(5) + 172);
    R(6) = 0;
    R(12) = gm_u32(R(3) + 0);
    FS(0, F(1) - F(0));
    R(0) = gm_u32(R(31) + 992);
    R(12) = gm_u32(R(12) + 44);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    FU(0) = fctiw_bits(F(0), 1);
    R(4) = gm_u32(R(4) + R(0));
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    R(5) = gm_u32(sp + 44);
    R(5) = (int16_t)R(5);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DB418u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807DB450: not read further (by use): calls fn_2_5C0F0, moveInDirection__10daPlBase_cFPfPf, isReadyForDemoControlAction__10daPlBase_cFv, justFaceSpecificDirection__10daPlBase_cFi, setAnimePlayWithAnimID__10daPlBase_cFi; fields + 1004 */
static void kd1_db450(GM_CTX) {
    I2_FN(0x807DB450u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(4) = 0x80430000u;
    R(0) = gm_u32(DAPYMNG_C_MNUM);
    R(5) = KD1_RO_65E0;
    NV_R(30, R(5) + 0);
    NV_R(31, 0x43300000u);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    NV_R(23, R(3));
    { uint32_t ea_ = (R(5) + 120); FU(30) = ld64(base, ea_); }
    gm_set_u32(sp + 40, R(31));
    NV_R(28, R(23));
    LFS(0, R(5) + 80);
    NV_R(27, R(3) + 1036);
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    NV_R(29, sp + 8);
    LFS(31, R(30) + 8);
    NV_R(25, 0);
    FS(1, F(1) - F(30));
    NV_R(26, gm_u32(R(4) - 25440));
    LFS(26, R(5) + 72);
    LFS(28, R(30) + 16);
    FS(0, F(0) + F(1));
    LFS(25, R(5) + 68);
    LFS(27, R(30) + 4);
    FS(29, F(31) / F(0));
    for (;;) {
        if (CMPS(R(25), R(26)) >= 0) break;
        GM_LOOP();
        NV_R(24, gm_u32(R(28) + 1068));
        R(12) = gm_u32(R(24) + 96);
        R(3) = R(24);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DB520u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(27) + 0);
        R(3) = gm_u8(R(3) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        R(3) = (int8_t)R(3);
        int skip_6 = 0;
        int skip_7 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(0), 2) == 0) {
                skip_6 = 1;
            }
            if (!skip_6) {
                skip_7 = 1;
            }
        }
        if (!skip_7) {
            if (!skip_6) {
                R(0) = R(25) + 1;
                R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 44, R(0));
                FS(1, F(31) * F(25));
                LFS(0, R(23) + 1004);
                gm_set_u32(sp + 40, R(31));
                NV_R(22, R(23) + R(3));
                { uint32_t ea_ = sp + 40; FU(2) = ld64(base, ea_); }
                FS(0, F(0) - F(1));
                FS(1, F(2) - F(30));
                FS(1, F(29) * F(1));
                FS(0, F(1) + F(0));
                { uint32_t ea_ = R(22) + 1008; stfs(base, ea_, F(0)); R(22) = ea_; }
                R(0) = gm_u32(R(24) + 4308);
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    skip_7 = 1;
                }
                if (!skip_7) {
                    R(0) = R(26) - 1;
                    if (CMPS(R(25), R(0)) == 0) {
                        LFS(0, R(24) + 232);
                        cr_fcmp(ctx, 0, F(0), F(26));
                        if (!CR_BIT(ctx, 1)) {
                            FU(0) = FU(0) ^ 0x8000000000000000ull;
                        }
                        STFS(sp + 20, 0);
                        R(3) = sp + 20;
                        LFS(1, R(30) + 20);
                        R(4) = R(30) + 16;
                        BL(0x807DB5B8u, hle_fn_2_5C0F0);
                        STFS(sp + 32, 1);
                        R(3) = R(24);
                        R(4) = R(22);
                        R(5) = sp + 32;
                        BL(0x807DB5CCu, moveInDirection__10daPlBase_cFPfPf_80052080);
                        LFS(0, sp + 32);
                        cr_fcmp(ctx, 0, F(0), F(28));
                        if (!CR_BIT(ctx, 2)) {
                            skip_7 = 1;
                        }
                        if (!skip_7) {
                            R(3) = gm_u32(R(27) + 0);
                            R(0) = R(3) + 1;
                            gm_set_u32(R(27) + 0, R(0));
                            skip_7 = 1;
                        }
                    }
                    if (!skip_7) {
                        R(4) = gm_u32(R(28) + 1072);
                        R(3) = gm_u32(R(28) + 1068);
                        LFS(1, R(4) + 172);
                        LFS(0, R(3) + 172);
                        FS(0, F(1) - F(0));
                        cr_fcmp(ctx, 0, F(0), F(27));
                        if (CR_BIT(ctx, 1)) {
                            LFS(0, R(24) + 232);
                            cr_fcmp(ctx, 0, F(0), F(26));
                            if (!CR_BIT(ctx, 1)) {
                                FU(0) = FU(0) ^ 0x8000000000000000ull;
                            }
                            STFS(sp + 16, 0);
                            R(3) = sp + 16;
                            LFS(1, R(30) + 20);
                            R(4) = R(30) + 16;
                            BL(0x807DB62Cu, hle_fn_2_5C0F0);
                            STFS(sp + 28, 1);
                            R(3) = R(24);
                            R(4) = R(22);
                            R(5) = sp + 28;
                            BL(0x807DB640u, moveInDirection__10daPlBase_cFPfPf_80052080);
                            R(0) = gm_u32(R(28) + 1040);
                            if (CMPS(R(0), 2) != 0) {
                                skip_7 = 1;
                            }
                            if (!skip_7) {
                                LFS(0, sp + 28);
                                cr_fcmp(ctx, 0, F(0), F(28));
                                if (!CR_BIT(ctx, 2)) {
                                    skip_7 = 1;
                                }
                                if (!skip_7) {
                                    R(3) = gm_u32(R(27) + 0);
                                    R(0) = R(3) + 1;
                                    gm_set_u32(R(27) + 0, R(0));
                                    skip_7 = 1;
                                }
                            }
                        }
                        if (!skip_7) {
                            FS(0, F(28) * F(25));
                            STFS(sp + 8, 0);
                            LFS(0, R(24) + 232);
                            cr_fcmp(ctx, 0, F(0), F(26));
                            if (!CR_BIT(ctx, 1)) {
                                FU(0) = FU(0) ^ 0x8000000000000000ull;
                            }
                            STFS(sp + 12, 0);
                            R(4) = R(29);
                            LFS(1, R(30) + 20);
                            R(3) = sp + 12;
                            BL(0x807DB698u, hle_fn_2_5C0F0);
                            STFS(sp + 24, 1);
                            R(3) = R(24);
                            R(4) = R(22);
                            R(5) = sp + 24;
                            BL(0x807DB6ACu, moveInDirection__10daPlBase_cFPfPf_80052080);
                            skip_7 = 1;
                        }
                    }
                }
            }
            if (!skip_7) {
                R(3) = R(24);
                BL(0x807DB6B8u, isReadyForDemoControlAction__10daPlBase_cFv_80052030);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(24);
                    R(4) = 0;
                    BL(0x807DB6CCu, justFaceSpecificDirection__10daPlBase_cFi_80051F30);
                    R(3) = R(24);
                    R(4) = 145;
                    BL(0x807DB6D8u, setAnimePlayWithAnimID__10daPlBase_cFi_80052170);
                    R(3) = gm_u32(R(27) + 0);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(27) + 0, R(0));
                }
            }
        }
        NV_R(28, R(28) + 4);
        NV_R(27, R(27) + 4);
        NV_R(25, R(25) + 1);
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
    { uint32_t ea_ = (uint32_t)sp + 136; psq_l(ctx, base, 27, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 128; ctx->f[27].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 120; psq_l(ctx, base, 26, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 112; ctx->f[26].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 25, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[25].u = ld64(base, ea_); }
    R(11) = sp + 96;
}

/* 0x807DB750: not read further (by use): calls getPlayer__9daPyMng_cFi, kd1_db930, setPermanentForcedButtons__14dPlayerInput_cFUi, moveInDirection__10daPlBase_cFPfPf, unsetPermanentForcedButtons__14dPlayerInput_cFUi; fields + 176, + 1000 */
static void kd1_db750(GM_CTX) {
    I2_FN(0x807DB750u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    R(4) = KD1_RO_65E0;
    NV_R(31, R(3) + 1052);
    LFS(30, R(4) + 136);
    NV_R(30, 1);
    LFS(31, R(4) + 140);
    NV_R(29, 0);
    LFS(28, R(4) + 128);
    LFS(29, R(4) + 132);
    for (;;) {
        R(3) = R(29);
        BL(0x807DB7B4u, hle_getPlayer__9daPyMng_cFi);
        NV_R(26, R(3));
        R(3) = R(27);
        R(4) = R(29);
        BL(0x807DB7C4u, hle_fn_2_6E180);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(27) + 1000);
            NV_R(28, 0);
            LFS(0, R(27) + AC_POS_Y);
            R(0) = gm_u32(R(31) + 0);
            FS(1, F(1) - F(28));
            FS(2, F(29) + F(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            int skip_8 = 0;
            int skip_9 = 0;
            int skip_10 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(0), 2) == 0) {
                    skip_8 = 1;
                }
                if (!skip_8) {
                    if (CMPS(R(0), 3) == 0) {
                        skip_9 = 1;
                    }
                    if (!skip_9) {
                        skip_10 = 1;
                    }
                }
            }
            if (!skip_10) {
                if (!skip_9) {
                    if (!skip_8) {
                        LFS(0, R(26) + 172);
                        if (!wm_fge(GM_PASS, 0, 1)) {
                            skip_10 = 1;
                        }
                        if (!skip_10) {
                            R(3) = R(26) + 3748;
                            R(4) = 260;
                            BL(0x807DB81Cu, setPermanentForcedButtons__14dPlayerInput_cFUi_8005E910);
                            STFS(sp + 8, 30);
                            R(3) = R(26);
                            R(12) = gm_u32(R(26) + 96);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x807DB834u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = gm_u8(R(3) + 0);
                            R(3) = R(26);
                            R(5) = sp + 8;
                            R(0) = (int8_t)R(0);
                            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            R(4) = R(27) + R(0);
                            R(4) = R(4) + 1008;
                            BL(0x807DB854u, moveInDirection__10daPlBase_cFPfPf_80052080);
                            R(3) = gm_u32(R(31) + 0);
                            R(0) = R(3) + 1;
                            gm_set_u32(R(31) + 0, R(0));
                            skip_10 = 1;
                        }
                    }
                    if (!skip_10) {
                        R(0) = gm_u32(R(26) + 4240);
                        if (CMPS(R(0), 3) == 0) {
                            FS(2, F(31) + F(0));
                        }
                        LFS(0, R(26) + 176);
                        cr_fcmp(ctx, 0, F(0), F(2));
                        if (!CR_BIT(ctx, 1)) {
                            R(12) = gm_u32(R(26) + 96);
                            R(3) = R(26);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x807DB894u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = gm_u8(R(3) + 0);
                            LFS(0, R(26) + 172);
                            R(0) = (int8_t)R(0);
                            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            R(3) = R(27) + R(0);
                            LFS(1, R(3) + 1008);
                            if (!wm_fle(GM_PASS, 1, 0)) {
                                skip_10 = 1;
                            }
                        }
                        if (!skip_10) {
                            R(3) = R(26) + 3748;
                            R(4) = 260;
                            BL(0x807DB8C4u, unsetPermanentForcedButtons__14dPlayerInput_cFUi_8005E930);
                            R(3) = gm_u32(R(31) + 0);
                            R(0) = R(3) + 1;
                            gm_set_u32(R(31) + 0, R(0));
                            skip_10 = 1;
                        }
                    }
                }
                if (!skip_10) {
                    NV_R(28, 1);
                }
            }
            NV_R(30, R(30) & R(28));
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(30);
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[28].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x807DB930: not read further (by use): no calls */
static void kd1_db930(GM_CTX) {
    R(5) = 0x80430000u;
    R(0) = R(4) & 0xFFu;
    R(3) = 1;
    R(4) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(3) = R(4) & R(0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x807DB960: not read further (by use): calls getPlayer__9daPyMng_cFi, kd1_db930, setFlag__10daPlBase_cFi */
static void kd1_db960(GM_CTX) {
    I2_FN(0x807DB960u);
    NV_R(31, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x807DB988u, hle_getPlayer__9daPyMng_cFi);
        NV_R(30, R(3));
        R(3) = R(29);
        R(4) = R(31);
        BL(0x807DB998u, hle_fn_2_6E180);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = 115;
            BL(0x807DB9ACu, hle_setFlag__10daPlBase_cFi);
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807DB9E0: not read further (by use): no calls; fields + 992 */
static void kd1_db9e0(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 992);
        R(3) = KD1_DATA_6E68;
        R(0) = ((int32_t)R(0) * 28);
        R(3) = R(3) + R(0);
        LFS(1, R(3) + 8);
        return;
    }
    R(0) = gm_u32(R(3) + 992);
    R(3) = KD1_DATA_6E68;
    R(0) = ((int32_t)R(0) * 28);
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 4);
}

/* 0x807DBA30: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, isFoot__5dBc_cFv, fn_80040EC0, fn_80123A00 */
static void kd1_dba30(GM_CTX) {
    I2_FN(0x807DBA30u);
    R(3) = 105;
    R(4) = 0;
    BL(0x807DBA50u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(30, R(3));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(30) + 1032);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30) + 492;
            BL(0x807DBA6Cu, isFoot__5dBc_cFv_80070CB0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x807DBA7Cu, fn_80040EC0);
            }
        }
        R(4) = R(30);
        R(3) = 105;
        BL(0x807DBA88u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(30, R(3));
    }
    R(4) = R(30);
    R(3) = 104;
    BL(0x807DBAA0u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(30, R(3));
    NV_R(31, 1);
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(30) + 980);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30) + 492;
            BL(0x807DBAC0u, isFoot__5dBc_cFv_80070CB0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x807DBAD0u, fn_80123A00);
                gm_set_u32(R(30) + 980, R(31));
            }
        }
        R(4) = R(30);
        R(3) = 104;
        BL(0x807DBAE0u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(30, R(3));
    }
}

/* 0x807DBB10: not read further (by use): no calls */
static void kd1_dbb10(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x807DBB20: (empty; no StateID or vtable here refers to it) (by use) */
static void kd1_noop_dbb20(GM_CTX) {
    return;
}

/* 0x807DBB30: not read further (by use): calls getPlayer__9daPyMng_cFi, kd1_db930, setAnimePlayWithAnimID__10daPlBase_cFi, fn_800FFF50, fn_2_ABAA0_80819250, search__7fBase_cFUi ..; fields + 864, + 916, + 984, + 992, + 1092, + 1096 */
static void kd1_dbb30(GM_CTX) {
    I2_FN(0x807DBB30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(3) + 864);
    R(4) = 0x80430000u;
    NV_R(30, gm_u32(DAPYDEMOMNG_C_MSPINSTANCE));
    NV_R(31, R(3));
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u32(R(3) + 1096);
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DBC70u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = CBD_SID_DEMOWAIT;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DBC88u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(11) = sp + 32;
                return;
            }
            NV_R(27, 0);
            for (;;) {
                R(3) = R(27);
                BL(0x807DBCA4u, hle_getPlayer__9daPyMng_cFi);
                NV_R(28, R(3));
                R(3) = R(31);
                R(4) = R(27);
                BL(0x807DBCB4u, hle_fn_2_6E180);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(28);
                    R(4) = 147;
                    BL(0x807DBCC8u, setAnimePlayWithAnimID__10daPlBase_cFi_80052170);
                }
                NV_R(27, R(27) + 1);
                if (CMPS(R(27), 4) >= 0) break;
                GM_LOOP();
            }
            R(3) = gm_u32(R(31) + 864);
            R(0) = 30;
            gm_set_u32(R(31) + 976, R(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 32;
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(0) = gm_u32(R(3) + 976);
            { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 976, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(11) = sp + 32;
                return;
            }
            R(3) = gm_u32(R(3) + 992);
            BL(0x807DBD04u, hle_fn_800FFF50);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(31) + 1092);
                R(4) = KD1_BSS_9CAC;
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x807DBD28u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(3) = gm_u32(R(31) + 1092);
                R(4) = KD1_BSS_9C6C;
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x807DBD48u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 32;
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = gm_u32(R(3) + 1092);
            BL(0x807DBD60u, fn_2_ABAA0_80819250);
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 32;
                return;
            }
            R(3) = gm_u32(R(31) + 984);
            BL(0x807DBD70u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 96);
                R(4) = D_80358704;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x807DBD90u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(5) = gm_u32(R(31) + 864);
            R(4) = 0x80430000u;
            R(0) = gm_u32(R(31) + 992);
            R(3) = 1;
            R(5) = R(5) + 1;
            gm_set_u32(R(31) + 864, R(5));
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
            R(3) = gm_u8(R(4) - 24200);
            R(0) = R(0) & 0xFFu;
            R(0) = R(3) | R(0);
            gm_set_u8(R(4) - 24200, (uint8_t)R(0));
            R(3) = gm_u32(R(31) + 1092);
            BL(0x807DBDC4u, hle_Delete__7fBase_cFv);
            R(11) = sp + 32;
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            R(3) = gm_u32(R(3) + 984);
            BL(0x807DBDD0u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 32;
                return;
            }
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DBDE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358704;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DBE00u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(11) = sp + 32;
                return;
            }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 32;
            return;
        }
        if (CMPS(R(0), 6) == 0) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 280);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DBE30u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = 170;
            gm_set_u32(R(31) + 976, R(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 32;
            return;
        }
        if (CMPS(R(0), 7) == 0) {
            R(4) = gm_u32(R(3) + 976);
            { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 976, R(0));
            if (!CR_BIT(ctx, 1)) {
                R(3) = R(30);
                R(4) = 1;
                BL(0x807DBE64u, hle_disableDemoControl__7WLClassFb);
                R(3) = 0x80430000u;
                R(6) = gm_u32(D_80429E18);
                R(0) = 0;
                R(5) = 0x80430000u;
                R(3) = R(31) + 916;
                gm_set_u32(R(6) + 0, R(0));
                R(4) = D_803526F0;
                R(5) = gm_u32(R(5) - 24816);
                gm_set_u32(R(5) + 348, R(0));
                R(12) = gm_u32(R(31) + 916);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807DBE9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(11) = sp + 32;
            return;
        }
        R(11) = sp + 32;
        return;
    }
    BL(0x807DBB94u, hle_fn_2_6E280);
    NV_R(29, 1);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(28);
        BL(0x807DBBA4u, hle_getPlayer__9daPyMng_cFi);
        NV_R(27, R(3));
        R(3) = R(31);
        R(4) = R(28);
        BL(0x807DBBB4u, hle_fn_2_6E180);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(27);
            BL(0x807DBBC4u, fn_80052120);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 0);
            }
            R(3) = R(27);
            BL(0x807DBBD8u, isReadyForDemoControlAction__10daPlBase_cFv_80052030);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(27) + 4308);
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(27);
                    R(4) = 0;
                    BL(0x807DBBF8u, justFaceSpecificDirection__10daPlBase_cFi_80051F30);
                    R(3) = R(27);
                    R(4) = 145;
                    BL(0x807DBC04u, setAnimePlayWithAnimID__10daPlBase_cFi_80052170);
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(29), 0) == 0) {
        R(11) = sp + 32;
        return;
    }
    R(3) = R(30);
    BL(0x807DBC20u, hle_fn_8005CDD0);
    if (CMPS(R(3), 0) == 0) {
        R(11) = sp + 32;
        return;
    }
    R(3) = gm_u32(R(31) + 1096);
    R(4) = CBD_SID_DEMODOWN;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DBC44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 864);
    R(0) = 1;
    gm_set_u8(R(31) + 1028, (uint8_t)R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
    R(11) = sp + 32;
}

/* 0x807DBEC0: a tail call to beginState_BattleIn__12daBossDemo_cFv (no StateID or vtable here refers to it) (by use) */
static void kd1_thunk_dbec0(GM_CTX) {
    beginState_BattleIn__12daBossDemo_cFv_8001D090(ctx, base); return;
}

/* 0x807DBED0: (empty; no StateID or vtable here refers to it) (by use) */
static void kd1_noop_dbed0(GM_CTX) {
    return;
}

/* 0x807DBEE0: not read further (by use): no calls; fields + 980 */
static void kd1_dbee0(GM_CTX) {
    R(0) = gm_u32(R(3) + 980);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = KD1_SID_BATTLEEDDEMO;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807DBF04: (empty; no StateID or vtable here refers to it) (by use) */
static void kd1_noop_dbf04(GM_CTX) {
    return;
}

/* 0x807DBF10: not read further (by use): calls fn_8001CD20, allEnemyDeath__11dActorMng_cFi */
static void kd1_dbf10(GM_CTX) {
    I2_FN(0x807DBF10u);
    NV_R(30, R(3));
    BL(0x807DBF2Cu, fn_8001CD20);
    R(3) = 0x80430000u;
    NV_R(31, 1);
    R(5) = gm_u32(STAGETIMER_P);
    R(0) = 60;
    R(3) = 0x80430000u;
    R(4) = 0;
    gm_set_u8(R(5) + 12, (uint8_t)R(31));
    gm_set_u32(R(30) + 976, R(0));
    R(3) = gm_u32(R(3) - 25280);
    BL(0x807DBF54u, allEnemyDeath__11dActorMng_cFi_80066A40);
    gm_set_u32(R(30) + 864, R(31));
}

/* 0x807DBF70: (empty; no StateID or vtable here refers to it) (by use) */
static void kd1_noop_dbf70(GM_CTX) {
    return;
}

/* 0x807DBF80: not read further (by use): calls kd1_db9e0, fn_8005CB70, fn_8005CC00, fn_80102220, sub_8019C390_8019C250, getPlayer__9daPyMng_cFi ..; fields + 176, + 864, + 976, + 1100, + 1104, + 1108, + 1112, + 1116 */
static void kd1_dbf80(GM_CTX) {
    I2_FN(0x807DBF80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = gm_u32(R(3) + 976);
    NV_R(31, R(3));
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 976, R(0));
    }
    R(5) = gm_u32(R(3) + 864);
    if (CMPU(R(5), 0x15u) > 0) {
        R(11) = sp + 48;
        return;
    }
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = KD1_DATA_6F48;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x807DBFD0u: {
        R(0) = gm_u32(R(3) + 976);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(0) = gm_u32(R(3) + 1116);
        if (CMPS(R(0), 0) == 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = gm_u32(R(3) + 1104);
        R(4) = CBK_SID_DEMOFALL;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DC004u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC014u: {
        R(3) = R(31);
        BL(0x807DC01Cu, hle_fn_2_6E230);
        R(3) = 0x80930000u;
        R(4) = KD1_RO_65E0;
        LFS(2, F_16_661C);
        LFS(0, R(4) + 48);
        R(5) = gm_u32(R(31) + 1104);
        FS(3, F(1) + F(0));
        LFS(1, R(31) + AC_POS_Y);
        LFS(0, R(5) + 176);
        FS(2, F(2) * F(3));
        FS(1, F(1) + F(2));
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(5) + 288);
            R(0) = R(0) | 0x8u;
            gm_set_u32(R(5) + 288, R(0));
        }
        R(3) = R(31);
        BL(0x807DC064u, hle_fn_2_6E230);
        R(3) = 0x80930000u;
        LFS(2, R(31) + AC_POS_Y);
        LFS(0, F_16_661C);
        R(4) = gm_u32(R(31) + 1104);
        FS(1, F(0) * F(1));
        LFS(0, R(4) + 176);
        FS(1, F(2) + F(1));
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            R(12) = gm_u32(R(4) + 916);
            R(3) = R(4) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DC09Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = CBK_SID_DEMOFALL;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DC0B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(31) + 1104);
                R(4) = CBK_SID_DEMOWAFT;
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x807DC0D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(0) = gm_u32(R(31) + 1108);
        if (CMPS(R(0), 0) == 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = gm_u32(R(31) + 1112);
        R(0) = 3300;
        R(4) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(4));
        R(0) = 0x43300000u;
        R(12) = gm_u32(R(3) + 96);
        gm_set_u32(sp + 16, R(0));
        R(5) = 0x80930000u;
        { uint32_t ea_ = (R(5) + 26200); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        R(12) = gm_u32(R(12) + 1064);
        FS(1, F(0) - F(1));
        ctx->ctr = R(12);
        { ctx->lr = 0x807DC11Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25452);
        BL(0x807DC128u, hle_fn_8005CB70);
        R(3) = 0x80430000u;
        R(0) = 1;
        R(3) = gm_u32(R(3) - 25280);
        gm_set_u32(R(3) + 20, R(0));
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC148u: {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25452);
        BL(0x807DC154u, hle_fn_8005CC00);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 48;
            return;
        }
        BL(0x807DC160u, hle_fn_80102220);
        R(3) = 0x80430000u;
        R(5) = 1;
        R(4) = gm_u32(D_80429E18);
        R(0) = 20;
        R(3) = 0x80430000u;
        gm_set_u32(R(4) + 0, R(5));
        gm_set_u32(R(31) + 976, R(0));
        R(3) = gm_u32(R(3) - 24816);
        gm_set_u32(R(3) + 348, R(5));
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC194u: {
        R(0) = gm_u32(R(3) + 976);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 1;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x807DC1B0u, sub_8019C390_8019C250);
        NV_R(27, 0);
        for (;;) {
            R(3) = R(27);
            BL(0x807DC1BCu, hle_getPlayer__9daPyMng_cFi);
            NV_R(28, R(3));
            R(3) = R(31);
            R(4) = R(27);
            BL(0x807DC1CCu, hle_fn_2_6E180);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(31) + 1112);
                if (CMPU(R(28), R(0)) == 0) {
                    R(3) = R(28);
                    R(4) = 4;
                    BL(0x807DC1ECu, setAnimePlayStandardType__10daPlBase_cFi_80052290);
                } else {
                    R(3) = R(28);
                    R(4) = 2;
                    BL(0x807DC1FCu, setAnimePlayStandardType__10daPlBase_cFi_80052290);
                }
            }
            NV_R(27, R(27) + 1);
            if (CMPS(R(27), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = 260;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC220u: {
        R(4) = gm_u32(R(3) + 1112);
        R(4) = gm_u32(R(4) + 3560);
        R(4) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(4) + 340);
        if (CMPS(R(0), 148) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = gm_u32(R(3) + 1104);
        R(4) = CBK_SID_DEMOFLAUNT;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DC254u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC264u: {
        R(3) = gm_u32(R(3) + 1112);
        R(3) = gm_u32(R(3) + 3560);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 340);
        if (CMPS(R(0), 148) == 0) {
            R(3) = R(3) + 40;
            BL(0x807DC284u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(31) + 1104);
                BL(0x807DC294u, hle_fn_2_6C630);
            }
        }
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = 0x80430000u;
        R(0) = 1;
        R(5) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
        R(4) = 0x80430000u;
        R(3) = R(31);
        gm_set_u8(R(5) + 3018, (uint8_t)R(0));
        R(4) = gm_u32(R(4) - 23768);
        gm_set_u8(R(4) + 1100, (uint8_t)R(0));
        BL(0x807DC2C4u, GameMgrBossEndFunc_8001CDB0);
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC2D4u: {
        R(4) = 0x80430000u;
        R(4) = gm_u32(R(4) - 23768);
        R(0) = gm_u32(R(4) + 1092);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(0) = R(5) + 1;
        R(4) = 40;
        gm_set_u32(R(3) + 976, R(4));
        gm_set_u32(R(3) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC2FCu: {
        R(0) = gm_u32(R(3) + 976);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = R(31);
        BL(0x807DC310u, hle_fn_2_6D9D0);
        R(0) = cntlzw(R(3));
        R(3) = R(31);
        R(4) = rotl32(R(0), 27) & 0x7FFFFFFu;
        BL(0x807DC320u, fn_8001CE60);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = R(31);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (v_ >> 31); }
        R(0) = R(0) & 0x3Cu;
        gm_set_u32(R(31) + 976, R(0));
        BL(0x807DC33Cu, hle_fn_2_6D9D0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 30;
            R(0) = 20;
            gm_set_u32(R(31) + 976, R(3));
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 48;
            return;
        }
        NV_R(26, 0);
        NV_R(28, 0x80990000u);
        NV_R(29, 40);
        NV_R(30, 0x80430000u);
        for (;;) {
            R(3) = R(26);
            BL(0x807DC370u, hle_getPlayer__9daPyMng_cFi);
            NV_R(27, R(3));
            R(3) = R(31);
            R(4) = R(26);
            BL(0x807DC380u, hle_fn_2_6E180);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(31) + 1104);
                R(4) = R(28) + 30640;
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x807DC3A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(27);
                R(4) = 0;
                BL(0x807DC3ACu, justFaceSpecificDirection__10daPlBase_cFi_80051F30);
                R(3) = R(27);
                R(4) = 147;
                BL(0x807DC3B8u, setAnimePlayWithAnimID__10daPlBase_cFi_80052170);
                gm_set_u32(R(31) + 976, R(29));
                R(3) = sp + 8;
                R(4) = gm_u32(R(31) + 1100);
                NV_R(27, gm_u32(R(30) - 25248));
                R(4) = R(4) + 172;
                BL(0x807DC3D0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(27);
                R(5) = sp + 8;
                R(4) = 763;
                R(6) = 0;
                BL(0x807DC3E4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC400u: {
        R(0) = gm_u32(R(3) + 976);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = gm_u32(R(3) + 1100);
        R(4) = CBD_SID_DEMOUP;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DC428u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 864);
        R(0) = 60;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC440u: {
        R(0) = gm_u32(R(3) + 976);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = gm_u32(R(3) + 1100);
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DC460u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = CBD_SID_DEMOWAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DC478u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 48;
            return;
        }
        NV_R(26, 0);
        NV_R(30, KD1_RO_65E0);
        for (;;) {
            R(3) = R(26);
            BL(0x807DC49Cu, hle_getPlayer__9daPyMng_cFi);
            NV_R(27, R(3));
            R(3) = R(31);
            R(4) = R(26);
            BL(0x807DC4ACu, hle_fn_2_6E180);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(27);
                R(4) = R(31) + 1024;
                R(5) = R(30) + 40;
                BL(0x807DC4C4u, moveInDirection__10daPlBase_cFPfPf_80052080);
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC4E0u: {
        NV_R(26, 1);
        NV_R(27, 0);
        for (;;) {
            R(3) = R(27);
            BL(0x807DC4F0u, hle_getPlayer__9daPyMng_cFi);
            NV_R(28, R(3));
            R(3) = R(31);
            R(4) = R(27);
            BL(0x807DC500u, hle_fn_2_6E180);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(28);
                BL(0x807DC510u, isReadyForDemoControlAction__10daPlBase_cFv_80052030);
                if (CMPS(R(3), 0) == 0) {
                    NV_R(26, 0);
                }
            }
            NV_R(27, R(27) + 1);
            if (CMPS(R(27), 4) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(26), 0) == 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC540u: {
        R(3) = 0x80430000u;
        R(0) = 0;
        R(3) = gm_u32(R(3) - 25064);
        NV_R(26, 0);
        gm_set_u32(R(3) + 0, R(0));
        for (;;) {
            R(3) = R(26);
            BL(0x807DC55Cu, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(4) = 85;
                BL(0x807DC56Cu, hle_setFlag__10daPlBase_cFi);
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(0) = 1;
        gm_set_u8(DSCSTAGE_C_M_KOOPAJRESCAPE, (uint8_t)R(0));
        R(3) = gm_u32(R(3) - 24640);
        R(4) = 3;
        R(5) = 0;
        BL(0x807DC598u, hle_fn_800D0010);
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(D_80429010, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC5A8u: {
        R(0) = gm_u32(R(3) + 976);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(0) = R(5) + 1;
        gm_set_u32(R(3) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    case 0x807DC5C0u: {
        R(3) = 3;
        R(4) = 0;
        R(5) = 0;
        R(6) = 4;
        BL(0x807DC5D4u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
    }
    case 0x807DC5D4u: {
        R(11) = sp + 48;
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x807DC5F0: daCastleKokoopaDemo1st_c::dtor (vtable 0x80956FA0 + 0x48) */
static void kd1_dtor(GM_CTX) {
    I2_FN(0x807DC5F0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x460u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x807DC638u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x807DC64Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x807DC660u, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807DC670u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807DC690: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kd1_sinit(GM_CTX) {
    I2_FN(0x807DC690u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(4) = KD1_RO_65E0;
    R(3) = 0x80430000u;
    NV_R(29, KD1_DATA_6E28);
    LFS(2, R(4) + 148);
    R(6) = R(29) + 16;
    LFS(1, R(4) + 152);
    LFS(0, R(4) + 156);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(28, KD1_BSS_7810);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_KD1_DC9A0;
    R(5) = R(28) + 0;
    STFS(sp + 116, 2);
    R(3) = 0;
    STFS(sp + 120, 1);
    STFS(sp + 124, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x807DC704u, __register_global_object_8076D820);
    R(5) = R(29) + 692;
    R(4) = R(29) + 704;
    R(3) = R(29) + 716;
    R(6) = 0x80430000u;
    R(12) = gm_u32(OBJ_INIT_G);
    NV_R(26, R(29) + 800);
    R(11) = gm_u32(R(29) + 692);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 704);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 716);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(28) + 12, R(12));
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x807DC76Cu, hle_fn_2_6F2F0);
    NV_R(27, R(3));
    R(4) = R(26);
    R(3) = R(28) + 28;
    BL(0x807DC77Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 28;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(11) = gm_u32(sp + 112);
    NV_R(30, KD1_DATA_71D4);
    R(10) = gm_u32(sp + 92);
    NV_R(31, 0x807E0000u);
    R(9) = gm_u32(sp + 96);
    R(4) = R(31) - 13792;
    R(8) = gm_u32(sp + 100);
    R(5) = R(28) + 16;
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
    gm_set_u32(R(28) + 28, R(30));
    gm_set_u32(R(3) + 48, R(27));
    BL(0x807DC7E8u, __register_global_object_8076D820);
    R(5) = R(29) + 728;
    R(4) = R(29) + 740;
    R(3) = R(29) + 752;
    R(11) = gm_u32(R(29) + 728);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 848);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 740);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 752);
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
    BL(0x807DC844u, hle_fn_2_6F2E0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 92;
    BL(0x807DC854u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 92;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 13792;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 80;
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
    gm_set_u32(R(28) + 92, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x807DC8B4u, __register_global_object_8076D820);
    R(5) = R(29) + 764;
    R(4) = R(29) + 776;
    R(3) = R(29) + 788;
    R(11) = gm_u32(R(29) + 764);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 892);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 776);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 788);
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
    BL(0x807DC910u, hle_fn_2_6F2D0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 156;
    BL(0x807DC920u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 156;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 13792;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 144;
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
    gm_set_u32(R(28) + 156, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x807DC980u, __register_global_object_8076D820);
    R(11) = sp + 160;
}

/* 0x807DC9A0: not read further (by use): calls __destroy_arr */
static void kd1_dc9a0(GM_CTX) {
    R(3) = KD1_DATA_6E38;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x807DCA80: not read further (by use): no calls */
static void kd1_dca80(GM_CTX) {
    R(3) = D_80352730;
}

/* 0x807DCA90: not read further (by use): no calls */
static void kd1_dca90(GM_CTX) {
    R(3) = D_803526F0;
}

/* 0x807DCAA0: not read further (by use): no calls */
static void kd1_dcaa0(GM_CTX) {
    R(3) = D_803526B0;
}

/* 0x807DCD90: the profile's build (CASTLE_KOKOOPA_DEMO_2ND): new daCastleKokoopaDemo2nd_c, its constructor inlined (the vtable 0x80957250) */
static void kd2_build(GM_CTX) {
    I2_FN(0x807DCD90u);
    R(3) = 1088;
    BL(0x807DCDA8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807DCDB8u, __ct__13dActorState_cFv_80066FC0);
        R(0) = 0;
        gm_set_u32(R(31) + 984, R(0));
        R(3) = KD2_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807DCDF0: not read further (by use): no calls */
static void kd2_dcdf0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807DCE00: daCastleKokoopaDemo2nd_c::create (vtable 0x80957250 + 0x8) */
static void kd2_create(GM_CTX) {
    I2_FN(0x807DCE00u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) - 25280);
    R(0) = gm_u32(R(4) + 24);
    if (CMPS(R(0), 0) != 0) {
        BL(0x807DCE2Cu, hle_Delete__7fBase_cFv);
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 312);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DCE44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KD2_SID_DEMOST;
        ctx->ctr = R(12);
        { ctx->lr = 0x807DCE60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DCE74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x807DCE90: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc, demoControlAllPlayers__7WLClassFv; fields + 4, + 172, + 176, + 180 */
static void kd2_dce90(GM_CTX) {
    I2_FN(0x807DCE90u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(7) = KD2_RO_66B8;
    LFS(1, R(7) + 24);
    R(6) = sp + 8;
    R(8) = 0;
    LFS(6, R(7) + 28);
    LFS(4, R(7) + 36);
    NV_R(31, sp + 20);
    LFS(2, R(7) + 44);
    NV_R(30, 0);
    LFS(5, R(7) + 32);
    NV_R(29, sp + 32);
    NV_R(28, R(3));
    R(4) = R(28);
    LFS(0, R(3) + AC_POS_X);
    LFS(10, R(3) + AC_POS_X);
    FS(7, F(1) + F(0));
    LFS(1, R(7) + 48);
    LFS(9, R(3) + AC_POS_Y);
    FS(3, F(4) + F(10));
    FS(12, F(1) + F(10));
    LFS(1, R(3) + AC_POS_Y);
    FS(1, F(6) + F(1));
    LFS(0, R(7) + 40);
    R(0) = gm_u32(R(3) + FB_PARAM);
    FS(13, F(2) + F(9));
    FS(11, F(0) + F(7));
    LFS(0, R(7) + 56);
    LFS(8, R(3) + AC_POS_Z);
    R(0) = R(0) & 0xFu;
    FS(31, F(0) + F(7));
    LFS(0, R(7) + 52);
    STFS(R(3) + 996, 10);
    FS(4, F(1) - F(4));
    FS(2, F(1) - F(2));
    R(7) = 0;
    STFS(R(3) + 1000, 9);
    STFS(R(3) + 1004, 8);
    STFS(R(3) + 1008, 7);
    STFS(R(3) + 1012, 1);
    STFS(R(3) + 1016, 5);
    STFS(R(3) + 1020, 3);
    STFS(R(3) + 1024, 5);
    STFS(R(3) + 1040, 5);
    gm_set_u32(R(3) + 1056, R(30));
    STFS(R(3) + 1028, 5);
    STFS(R(3) + 1044, 5);
    gm_set_u32(R(3) + 1060, R(30));
    STFS(R(3) + 1032, 5);
    STFS(R(3) + 1048, 5);
    gm_set_u32(R(3) + 1064, R(30));
    STFS(R(3) + 1036, 5);
    STFS(R(3) + 1052, 5);
    gm_set_u32(R(3) + 1068, R(30));
    gm_set_u32(R(3) + 992, R(0));
    R(3) = 27;
    STFS(sp + 8, 11);
    STFS(sp + 12, 4);
    STFS(sp + 16, 5);
    STFS(sp + 20, 12);
    STFS(sp + 24, 13);
    STFS(sp + 28, 0);
    STFS(sp + 32, 31);
    STFS(sp + 36, 2);
    STFS(sp + 40, 0);
    BL(0x807DCFC0u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    gm_set_u32(R(28) + 1080, R(3));
    R(4) = R(28);
    R(6) = R(31);
    R(3) = 28;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    BL(0x807DCFE0u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    gm_set_u32(R(28) + 1072, R(3));
    R(4) = R(28);
    R(6) = R(29);
    R(3) = 29;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    BL(0x807DD000u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    gm_set_u32(R(28) + 1076, R(3));
    R(4) = 0x80430000u;
    NV_R(31, 1);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25272);
    gm_set_u8(R(4) + 3018, (uint8_t)R(31));
    R(3) = gm_u32(R(3) - 25452);
    BL(0x807DD020u, hle_demoControlAllPlayers__7WLClassFv);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(4) - 23768);
    gm_set_u8(R(4) + 1106, (uint8_t)R(30));
    R(3) = gm_u32(R(3) - 25208);
    gm_set_u32(R(3) + 32, R(31));
}

/* 0x807DD060: daCastleKokoopaDemo2nd_c::doDelete (vtable 0x80957250 + 0x14) */
static void kd2_doDelete(GM_CTX) {
    I2_FN(0x807DD060u);
    BL(0x807DD070u, onDelete__12daBossDemo_cFv_8001CD10);
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 25452);
    BL(0x807DD080u, hle_disableDemoControl__7WLClassFb);
    R(3) = 1;
}

/* 0x807DD0A0: not read further (by use): calls getPlayer__9daPyMng_cFi, moveInDirection__10daPlBase_cFPfPf; fields + 1020, + 1072 */
static void kd2_dd0a0(GM_CTX) {
    I2_FN(0x807DD0A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    NV_R(25, R(30));
    NV_R(31, gm_u32(DAPYMNG_C_MNUM));
    NV_R(26, R(30));
    gm_set_u32(sp + 16, R(0));
    NV_R(29, KD2_RO_66B8);
    NV_R(28, 0);
    NV_R(27, 0);
    for (;;) {
        R(3) = R(28);
        BL(0x807DD10Cu, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(28);
            BL(0x807DD11Cu, hle_getPlayer__9daPyMng_cFi);
            gm_set_u32(R(25) + 1056, R(3));
            NV_R(25, R(25) + 4);
        } else {
            gm_set_u32(R(26) + 1056, R(27));
        }
        NV_R(28, R(28) + 1);
        NV_R(26, R(26) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(6) = 0;
    for (;;) {
        { uint32_t a_ = R(6); R(4) = 0x4u - a_; ctx->xer_ca = 0x4u >= a_; }
        R(3) = R(30) + FB_PARAM;
        R(0) = R(4) - 1;
        ctx->ctr = R(0);
        if (CMPS(R(4), 1) > 0) {
            for (;;) {
                R(5) = gm_u32(R(3) + 1056);
                if (CMPS(R(5), 0) != 0) {
                    R(4) = gm_u32(R(3) + 1052);
                    if (CMPS(R(4), 0) != 0) {
                        LFS(1, R(5) + 172);
                        LFS(0, R(4) + 172);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            gm_set_u32(R(3) + 1052, R(5));
                            gm_set_u32(R(3) + 1056, R(4));
                        }
                    }
                }
                R(3) = R(3) + 4;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        R(6) = R(6) + 1;
        if (CMPS(R(6), 3) >= 0) break;
        GM_LOOP();
    }
    NV_R(27, R(29) + 0);
    R(0) = R(31) + 1;
    LFS(31, R(27) + 4);
    NV_R(26, R(30));
    LFS(0, R(29) + 60);
    NV_R(25, R(30) + 1024);
    { uint32_t ea_ = (R(29) + 72); FU(30) = ld64(base, ea_); }
    NV_R(28, R(0) ^ 0x80000000u);
    LFS(29, R(29) + 64);
    FS(28, F(31) * F(0));
    NV_R(29, R(31) ^ 0x80000000u);
    NV_R(24, 0);
    for (;;) {
        if (CMPS(R(24), R(31)) >= 0) break;
        GM_LOOP();
        gm_set_u32(sp + 12, R(28));
        R(0) = R(24) + 1;
        LFS(0, R(30) + 1020);
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        R(4) = R(25);
        FS(2, F(0) - F(28));
        gm_set_u32(sp + 20, R(0));
        FS(0, F(1) - F(30));
        R(3) = gm_u32(R(26) + 1056);
        gm_set_u32(sp + 12, R(29));
        R(5) = R(27) + 8;
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(4, F(31) / F(0));
        { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(1, F(1) - F(30));
        FS(3, F(3) - F(30));
        FS(0, F(0) - F(30));
        FS(1, F(31) / F(1));
        FS(3, F(4) * F(3));
        FS(1, F(1) * F(0));
        FS(0, F(3) + F(2));
        STFS(R(26) + 1024, 0);
        R(6) = gm_u32(R(30) + 1072);
        LFS(0, R(6) + 172);
        FS(0, F(29) + F(0));
        FS(0, F(0) - F(31));
        FS(0, F(1) + F(0));
        STFS(R(26) + 1040, 0);
        BL(0x807DD250u, moveInDirection__10daPlBase_cFPfPf_80052080);
        NV_R(26, R(26) + 4);
        NV_R(25, R(25) + 4);
        NV_R(24, R(24) + 1);
    }
    R(11) = sp + 64;
}

/* 0x807DD2A0: not read further (by use): no calls */
static void kd2_dd2a0(GM_CTX) {
    R(5) = 0x80430000u;
    R(0) = R(4) & 0xFFu;
    R(3) = 1;
    R(4) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(3) = R(4) & R(0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x807DD2D0: not read further (by use): no calls */
static void kd2_dd2d0(GM_CTX) {
    R(4) = 45;
    R(0) = 1;
    gm_set_u32(R(3) + 976, R(4));
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x807DD2F0: (empty; no StateID or vtable here refers to it) (by use) */
static void kd2_noop_dd2f0(GM_CTX) {
    return;
}

/* 0x807DD300: not read further (by use): calls setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e, kd2_dd3f0, kd2_dd590, kd2_dd640, kd2_dd640, kd2_dd6c0; fields + 864 */
static void kd2_dd300(GM_CTX) {
    R(5) = gm_u32(R(3) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
    int skip_14 = 0;
    int skip_15 = 0;
    int skip_16 = 0;
    int skip_17 = 0;
    int skip_18 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 2) == 0) {
            skip_14 = 1;
        }
        if (!skip_14) {
            if (CMPS(R(5), 3) == 0) {
                skip_15 = 1;
            }
            if (!skip_15) {
                if (CMPS(R(5), 4) == 0) {
                    skip_16 = 1;
                }
                if (!skip_16) {
                    if (CMPS(R(5), 5) == 0) {
                        skip_17 = 1;
                    }
                    if (!skip_17) {
                        if (CMPS(R(5), 6) == 0) {
                            skip_18 = 1;
                        }
                        if (!skip_18) {
                            if (CMPS(R(5), 7) == 0) {
                                R(3) = 3;
                                R(4) = 0;
                                R(5) = 0;
                                R(6) = 4;
                                hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e(ctx, base);
                                return;
                            }
                            return;
                        }
                    }
                }
            }
        }
    }
    if (!skip_18) {
        if (!skip_17) {
            if (!skip_16) {
                if (!skip_15) {
                    if (!skip_14) {
                        hle_fn_2_6FC40(ctx, base); return;
                    }
                    hle_fn_2_6FC90(ctx, base); return;
                }
                R(0) = gm_u32(R(3) + 992);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                int skip_11 = 0;
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(0), 5) != 0) skip_11 = 1;
                }
                if (!skip_11) {
                    hle_fn_2_6FDE0(ctx, base); return;
                }
                hle_fn_2_6FD60(ctx, base); return;
            }
            R(0) = gm_u32(R(3) + 992);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            int skip_12 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(0), 5) != 0) skip_12 = 1;
            }
            if (!skip_12) {
                R(4) = gm_u32(R(3) + 1072);
                R(0) = gm_u32(R(4) + 3136);
                if (CMPS(R(0), 0) == 0) return;
                hle_fn_2_6FE90(ctx, base); return;
            }
            R(4) = gm_u32(R(3) + 1072);
            R(0) = gm_u32(R(4) + 3140);
            if (CMPS(R(0), 0) == 0) return;
            hle_fn_2_6FE90(ctx, base); return;
        }
        R(0) = gm_u32(R(3) + 992);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        int skip_13 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(0), 5) != 0) skip_13 = 1;
        }
        if (!skip_13) {
            hle_fn_2_6FF10(ctx, base); return;
        }
        hle_fn_2_6FE60(ctx, base); return;
    }
    R(4) = gm_u32(R(3) + 976);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 976, R(0));
    if ((!CR_BIT(ctx, 0))) return;
    R(0) = R(5) + 1;
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x807DD3EC: (empty; no StateID or vtable here refers to it) (by use) */
static void kd2_noop_dd3ec(GM_CTX) {
    return;
}

/* 0x807DD3F0: not read further (by use): calls kd2_dd0a0; fields + 864, + 976 */
static void kd2_dd3f0(GM_CTX) {
    I2_FN(0x807DD3F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 976);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 976, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x807DD418u, hle_fn_2_6F8F0);
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
    }
}

/* 0x807DD440: not read further (by use): calls kd2_dd2a0, getPlayer__9daPyMng_cFi, isReadyForDemoControlAction__10daPlBase_cFv, setAnimePlayWithAnimID__10daPlBase_cFi; fields + 864 */
static void kd2_dd440(GM_CTX) {
    I2_FN(0x807DD440u);
    NV_R(31, 1);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(29);
        R(4) = R(30);
        BL(0x807DD470u, hle_fn_2_6FAF0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x807DD480u, hle_getPlayer__9daPyMng_cFi);
            BL(0x807DD484u, isReadyForDemoControlAction__10daPlBase_cFv_80052030);
            if (CMPS(R(3), 0) == 0) {
                NV_R(31, 0);
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(31), 0) != 0) {
        NV_R(30, 0);
        for (;;) {
            R(3) = R(29);
            R(4) = R(30);
            BL(0x807DD4B4u, hle_fn_2_6FAF0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x807DD4C4u, hle_getPlayer__9daPyMng_cFi);
                R(4) = 147;
                BL(0x807DD4CCu, setAnimePlayWithAnimID__10daPlBase_cFi_80052170);
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(29) + 864);
        R(0) = 15;
        gm_set_u32(R(29) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
    }
}

/* 0x807DD510: not read further (by use): no calls; fields + 864, + 976, + 1072, + 1076 */
static void kd2_dd510(GM_CTX) {
    I2_FN(0x807DD510u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 976);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 976, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1072);
        R(4) = KD2_BSS_A7F0;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DD550u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 1076);
        R(4) = KD2_BSS_E234;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DD56Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
    }
}

/* 0x807DD590: not read further (by use): no calls; fields + 864, + 976, + 1072, + 1076 */
static void kd2_dd590(GM_CTX) {
    I2_FN(0x807DD590u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 976);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 976, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1072);
        R(4) = KD2_BSS_A8B0;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DD5D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 1076);
        R(4) = KD2_BSS_E274;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DD5ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
    }
}

/* 0x807DD610: not read further (by use): no calls; fields + 864, + 1080 */
static void kd2_dd610(GM_CTX) {
    R(4) = gm_u32(R(3) + 1080);
    R(0) = gm_u32(R(4) + 2368);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = gm_u32(R(3) + 864);
    R(0) = 0;
    gm_set_u32(R(3) + 976, R(0));
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x807DD640: not read further (by use): calls moveInDirection__10daPlBase_cFPfPf; fields + 864 */
static void kd2_dd640(GM_CTX) {
    I2_FN(0x807DD640u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(26, R(3));
    NV_R(28, R(26));
    NV_R(29, R(3) + 1040);
    NV_R(30, KD2_RO_66B8);
    NV_R(27, 0);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(31) - 25440);
        if (CMPS(R(27), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(28) + 1056);
        R(4) = R(29);
        R(5) = R(30) + 8;
        BL(0x807DD684u, moveInDirection__10daPlBase_cFPfPf_80052080);
        NV_R(29, R(29) + 4);
        NV_R(28, R(28) + 4);
        NV_R(27, R(27) + 1);
    }
    R(3) = gm_u32(R(26) + 864);
    R(11) = sp + 32;
    R(0) = R(3) + 1;
    gm_set_u32(R(26) + 864, R(0));
}

/* 0x807DD6C0: not read further (by use): calls kd2_dd2a0, getPlayer__9daPyMng_cFi, isReadyForDemoControlAction__10daPlBase_cFv, setAnimePlayWithAnimID__10daPlBase_cFi; fields + 864 */
static void kd2_dd6c0(GM_CTX) {
    I2_FN(0x807DD6C0u);
    NV_R(31, 1);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(29);
        R(4) = R(30);
        BL(0x807DD6F0u, hle_fn_2_6FAF0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x807DD700u, hle_getPlayer__9daPyMng_cFi);
            BL(0x807DD704u, isReadyForDemoControlAction__10daPlBase_cFv_80052030);
            if (CMPS(R(3), 0) == 0) {
                NV_R(31, 0);
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(31), 0) != 0) {
        NV_R(30, 0);
        for (;;) {
            R(3) = R(29);
            R(4) = R(30);
            BL(0x807DD734u, hle_fn_2_6FAF0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x807DD744u, hle_getPlayer__9daPyMng_cFi);
                R(4) = 147;
                BL(0x807DD74Cu, setAnimePlayWithAnimID__10daPlBase_cFi_80052170);
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(29) + 864);
        R(0) = 40;
        gm_set_u32(R(29) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
    }
}

/* 0x807DD790: (empty; no StateID or vtable here refers to it) (by use) */
static void kd2_noop_dd790(GM_CTX) {
    return;
}

/* 0x807DD7A0: daCastleKokoopaDemo2nd_c::dtor (vtable 0x80957250 + 0x48) */
static void kd2_dtor(GM_CTX) {
    I2_FN(0x807DD7A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807DD7D0u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807DD7E0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807DD800: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kd2_sinit(GM_CTX) {
    I2_FN(0x807DD800u);
    gptr sp = gm_frame_sp;
    R(12) = KD2_PROFILE;
    R(5) = R(12) + 344;
    R(4) = R(12) + 356;
    R(3) = R(12) + 368;
    NV_R(30, R(12) + 380);
    R(11) = gm_u32(R(12) + 344);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 356);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 368);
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
    BL(0x807DD880u, hle_fn_2_6F640);
    NV_R(29, 0x80990000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 30956;
    BL(0x807DD894u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 30956;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = KD2_DATA_73E8;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_807DD990;
    R(8) = gm_u32(sp + 8);
    R(5) = KD2_BSS_78E0;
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
    gm_set_u32(R(29) + 30956, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x807DD904u, __register_global_object_8076D820);
}

/* 0x807DDCD0: the profile's build (CASTLE_LEMMY_BALL): new daCastleLemmyBall_c, its constructor inlined (the vtable 0x80957590) */
static void lb_build(GM_CTX) {
    I2_FN(0x807DDCD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 3104;
    BL(0x807DDCECu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807DDCFCu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = LB_DATA_2F10;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x807DDD10u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x807DDD20u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1412);
        R(3) = R(27);
        BL(0x807DDD2Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(29) + 1504;
        R(4) = LB_DATA_1528;
        gm_set_u32(R(27) + 0, R(4));
        BL(0x807DDD40u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(29) + 1740, R(30));
        R(3) = R(29) + 1756;
        gm_set_u32(R(29) + 1744, R(30));
        BL(0x807DDD50u, fn_800E8130);
        NV_R(27, R(29) + 1788);
        R(3) = LB_DATA_5890;
        gm_set_u32(R(29) + 96, R(3));
        R(3) = R(27);
        BL(0x807DDD68u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        NV_R(31, D_80310ED8);
        R(5) = LB_DATA_5C00;
        R(4) = D_803295D8;
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        R(3) = R(29) + 2124;
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(27) + 0, R(31));
        gm_set_u32(R(29) + 2100, R(5));
        gm_set_u32(R(29) + 2104, R(29));
        gm_set_u32(R(29) + 2108, R(30));
        gm_set_u32(R(29) + 2112, R(4));
        gm_set_u32(R(29) + 2116, R(30));
        gm_set_u32(R(29) + 2120, R(30));
        BL(0x807DDDBCu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 2112, R(3));
        NV_R(28, R(29) + 2232);
        R(4) = LB_VTABLE;
        gm_set_u32(R(29) + 2152, R(30));
        R(3) = R(28);
        gm_set_u32(R(29) + 2160, R(30));
        gm_set_u32(R(29) + 2164, R(30));
        gm_set_u32(R(29) + 2168, R(30));
        gm_set_u32(R(29) + 2172, R(30));
        gm_set_u32(R(29) + 2176, R(30));
        gm_set_u32(R(29) + 2180, R(30));
        gm_set_u32(R(29) + 2184, R(30));
        gm_set_u32(R(29) + 2188, R(30));
        gm_set_u32(R(29) + 2192, R(30));
        gm_set_u32(R(29) + 2196, R(30));
        gm_set_u32(R(29) + 96, R(4));
        BL(0x807DDE0Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 276, R(30));
        NV_R(27, R(29) + 2528);
        R(3) = R(27);
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(28) + 0, R(31));
        BL(0x807DDE34u, hle___ct__Q23EGG6EffectFv);
        NV_R(28, R(29) + 2804);
        R(3) = LB_DATA_FDD0;
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(28);
        BL(0x807DDE4Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(28) + 0, R(31));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x807DDE90: not read further (by use): calls fn_800E8160, __dt__9dBg_ctr_cFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv, __dt__5dEn_cFv .. */
static void lb_dde90(GM_CTX) {
    I2_FN(0x807DDE90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1756;
        BL(0x807DDEC0u, fn_800E8160);
        R(3) = R(30) + 1504;
        R(4) = -1;
        BL(0x807DDECCu, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807DDEDCu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x807DDEE8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x807DDEF4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807DDF00u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807DDF10u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807DDF30: not read further (by use): calls __dl__FPv */
static void lb_ddf30(GM_CTX) {
    I2_FN(0x807DDF30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807DDF58u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807DDF70: not read further (by use): calls __dt__Q23m3d11anmTexSrt_cFv, cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, fn_800E8160, __dt__9dBg_ctr_cFv, __dt__Q23m3d6fanm_cFv .. */
static void lb_ddf70(GM_CTX) {
    I2_FN(0x807DDF70u);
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
    R(3) = R(3) + 2112;
    BL(0x807DDFA4u, hle___dt__Q23m3d11anmTexSrt_cFv);
    { uint32_t a_ = R(29); R(31) = a_ + 0x6FCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x807DDFC4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x807DDFD8u, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29) + 1756;
        R(4) = -1;
        BL(0x807DDFECu, fn_800E8160);
        R(3) = R(29) + 1504;
        R(4) = -1;
        BL(0x807DDFF8u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807DE008u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x807DE014u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x807DE020u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x807DE02Cu, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807DE03Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807DE060: daCastleLemmyBall_c::execute (vtable 0x80957590 + 0x20) */
static void lb_execute(GM_CTX) {
    I2_FN(0x807DE060u);
    NV_R(31, R(3));
    BL(0x807DE078u, hle_fn_2_70F40);
    R(3) = R(31);
    BL(0x807DE080u, fn_2_C3C80_80831430);
}

/* 0x807DE0A0: daCastleLemmyBall_c::create (vtable 0x80957590 + 0x8) */
static void lb_create(GM_CTX) {
    I2_FN(0x807DE0A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3));
    NV_R(29, LB_RO_6710);
    BL(0x807DE0CCu, fn_2_C3870_80831020);
    LFS(1, R(29) + 56);
    R(0) = 0;
    LFS(0, R(29) + 60);
    NV_R(27, R(3));
    gm_set_u8(R(25) + 2205, (uint8_t)R(0));
    R(3) = R(25);
    STFS(R(25) + 2212, 1);
    STFS(R(25) + 2208, 0);
    STFS(R(25) + 2220, 1);
    STFS(R(25) + 2224, 1);
    gm_set_u8(R(25) + 2228, (uint8_t)R(0));
    BL(0x807DE0FCu, hle_GetObjectParent);
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    R(4) = LB_DATA_7470;
    st16(base, (R(25) + 2216), R(0));
    R(3) = R(25);
    gm_set_u32(R(25) + 2084, R(4));
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 772);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE124u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80990000u;
    NV_R(30, R(3) + 31020);
    R(0) = gm_u32(R(30) + 24);
    if (CMPS(R(0), 0) == 0) {
        LFS(8, R(29) + 56);
        NV_R(28, LB_BSS_7958);
        LFS(31, R(29) + 60);
        LFS(13, R(29) + 64);
        NV_R(31, R(30) + 12);
        LFS(12, R(29) + 68);
        NV_R(26, 0);
        LFS(11, R(29) + 72);
        LFS(10, R(29) + 76);
        LFS(9, R(29) + 80);
        LFS(7, R(29) + 84);
        LFS(6, R(29) + 88);
        LFS(5, R(29) + 92);
        LFS(4, R(29) + 96);
        LFS(3, R(29) + 100);
        LFS(2, R(29) + 104);
        LFS(1, R(29) + 108);
        LFS(0, R(29) + 112);
        STFS(R(28) + 36, 31);
        STFS(R(28) + 76, 13);
        STFS(R(28) + 116, 12);
        STFS(R(28) + 156, 11);
        STFS(R(28) + 196, 10);
        STFS(R(28) + 236, 9);
        STFS(R(28) + 12, 8);
        STFS(R(28) + 16, 8);
        STFS(R(28) + 20, 8);
        STFS(R(28) + 52, 7);
        STFS(R(28) + 56, 6);
        STFS(R(28) + 60, 8);
        STFS(R(28) + 92, 5);
        STFS(R(28) + 96, 4);
        STFS(R(28) + 100, 8);
        STFS(R(28) + 132, 3);
        STFS(R(28) + 136, 2);
        STFS(R(28) + 140, 8);
        STFS(R(28) + 172, 1);
        STFS(R(28) + 176, 0);
        STFS(R(28) + 180, 8);
        STFS(R(28) + 212, 8);
        STFS(R(28) + 216, 8);
        STFS(R(28) + 220, 8);
        for (;;) {
            R(3) = R(31);
            R(4) = R(28);
            BL(0x807DE1F0u, fn_802BE800);
            R(3) = gm_u32(R(30) + 24);
            NV_R(26, R(26) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 6);
            NV_R(28, R(28) + 40);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 24, R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    LFS(1, R(29) + 60);
    R(3) = R(25) + 1756;
    LFS(2, R(29) + 80);
    BL(0x807DE21Cu, fn_800E81A0);
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(27);
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x807DE240: daCastleLemmyBall_c::draw (vtable 0x80957590 + 0x2C) */
static void lb_draw(GM_CTX) {
    I2_FN(0x807DE240u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(6) = 2;
    NV_R(31, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 1348;
    BL(0x807DE268u, fn_8000D5B0);
    R(0) = gm_u8(R(31) + 2205);
    R(3) = R(31) + 1348;
    gm_set_u8(sp + 15, (uint8_t)R(0));
    R(6) = sp + 8;
    R(4) = 0;
    R(5) = 2;
    R(0) = gm_u32(sp + 12);
    R(7) = 0;
    gm_set_u32(sp + 8, R(0));
    BL(0x807DE290u, hle_fn_80168880);
    R(3) = R(31);
    BL(0x807DE298u, fn_2_B57C0_80822F70);
}

/* 0x807DE2B0: not read further (by use): no calls */
static void lb_de2b0(GM_CTX) {
    R(12) = LB_PROFILE;
    R(0) = R(12) + 64;
    gm_set_u32(R(3) + 2160, R(0));
    R(11) = R(12) + 72;
    R(10) = R(12) + 88;
    R(9) = R(12) + 104;
    R(8) = R(12) + 116;
    R(7) = R(12) + 136;
    R(6) = R(12) + 160;
    R(5) = R(12) + 180;
    R(4) = R(12) + 204;
    R(0) = R(12) + 224;
    gm_set_u32(R(3) + 2164, R(11));
    gm_set_u32(R(3) + 2168, R(10));
    gm_set_u32(R(3) + 2172, R(9));
    gm_set_u32(R(3) + 2176, R(8));
    gm_set_u32(R(3) + 2180, R(7));
    gm_set_u32(R(3) + 2184, R(6));
    gm_set_u32(R(3) + 2188, R(5));
    gm_set_u32(R(3) + 2192, R(4));
    gm_set_u32(R(3) + 2196, R(0));
}

/* 0x807DE310: not read further (by use): calls fn_800E81E0, fn_800E8770; fields + 96, + 1750, + 1756, + 2220, + 2224 */
static void lb_de310(GM_CTX) {
    I2_FN(0x807DE310u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1756;
    BL(0x807DE32Cu, fn_800E81E0);
    LFS(1, R(31) + 1756);
    R(3) = sp + 8;
    R(4) = LB_BSS_792C;
    BL(0x807DE340u, fn_800E8770);
    R(0) = (int16_t)ld16(base, (R(31) + 1750));
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DE360u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, sp + 8);
        R(3) = R(31);
        LFS(0, R(31) + 2220);
        FS(1, F(2) * F(1));
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_X, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DE388u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, sp + 12);
        LFS(0, R(31) + 2224);
        FS(1, F(2) * F(1));
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_Y, 0);
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DE3B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, sp + 12);
        R(3) = R(31);
        LFS(0, R(31) + 2220);
        FS(1, F(2) * F(1));
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_X, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DE3DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, sp + 8);
        LFS(0, R(31) + 2224);
        FS(1, F(2) * F(1));
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_Y, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE404u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 16);
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_SCALE_Z, 0);
}

/* 0x807DE430: not read further (by use): calls GetObjectParent, fn_8015F2E0; fields + 256, + 260, + 840 */
static void lb_de430(GM_CTX) {
    I2_FN(0x807DE430u);
    NV_R(30, R(3));
    BL(0x807DE44Cu, hle_GetObjectParent);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 172);
        R(5) = 10;
        R(0) = gm_u8(R(30) + 840);
        R(6) = 1280;
        STFS(R(30) + AC_POS_X, 0);
        gm_set_u32(R(30) + 2156, R(0));
        R(0) = gm_u8(R(3) + 840);
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
        R(4) = (int16_t)ld16(base, (R(3) + 258));
        R(3) = R(30) + AC_ANGLE_Y;
        BL(0x807DE484u, hle_fn_8015F2E0);
        R(0) = (int16_t)ld16(base, (R(31) + 256));
        st16(base, (R(30) + AC_ANGLE_X), R(0));
        R(0) = (int16_t)ld16(base, (R(31) + 260));
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
    }
}

/* 0x807DE4B0: not read further (by use): calls GetObjectParent, getCurrentFrame__Q23m3d6banm_cFv, setCurrentFrame__Q23m3d6fanm_cFf; fields + 1348 */
static void lb_de4b0(GM_CTX) {
    I2_FN(0x807DE4B0u);
    NV_R(31, R(3));
    BL(0x807DE4C8u, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(3) + 1604;
        BL(0x807DE4D8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = R(31) + 1412;
        BL(0x807DE4E0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE4F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807DE510: not read further (by use): calls GetObjectParent */
static void lb_de510(GM_CTX) {
    I2_FN(0x807DE510u);
    BL(0x807DE528u, hle_GetObjectParent);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(30, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE544u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DE560u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, F_2_7);
    } else {
        R(3) = 0x80930000u;
        LFS(1, F_2_8);
    }
}

/* 0x807DE5A0: not read further (by use): calls GetObjectParent */
static void lb_de5a0(GM_CTX) {
    I2_FN(0x807DE5A0u);
    BL(0x807DE5B8u, hle_GetObjectParent);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(30, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE5D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807DE5F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, F_2_4);
    } else {
        R(3) = 0x80930000u;
        LFS(1, F_3_3);
    }
}

/* 0x807DE630: not read further (by use): no calls; fields + 96, + 172, + 176, + 224, + 2528 */
static void lb_de630(GM_CTX) {
    I2_FN(0x807DE630u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 8, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE664u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE67Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FS(2, F(1) / F(31));
    LFS(0, R(31) + AC_SCALE_Y);
    R(5) = 0x80930000u;
    LFS(1, R(31) + AC_POS_Y);
    R(3) = R(31) + 2528;
    FS(2, F(0) * F(2));
    LFS(0, F_5500);
    STFS(sp + 16, 0);
    R(4) = LB_DATA_7540;
    R(6) = sp + 8;
    R(5) = 0;
    FS(0, F(1) + F(2));
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 12, 0);
    R(12) = gm_u32(R(31) + 2528);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE6CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807DE6F0: not read further (by use): no calls; fields + 96, + 172, + 176, + 224, + 2528 */
static void lb_de6f0(GM_CTX) {
    I2_FN(0x807DE6F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 8, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE724u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE73Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FS(3, F(1) / F(31));
    LFS(2, R(31) + AC_SCALE_Y);
    R(3) = 0x80930000u;
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, F_5500);
    R(3) = R(31) + 2528;
    FS(2, F(2) * F(3));
    STFS(sp + 16, 0);
    R(4) = sp + 8;
    R(5) = 0;
    R(6) = 0;
    FS(0, F(1) + F(2));
    STFS(sp + 12, 0);
    R(12) = gm_u32(R(31) + 2528);
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE780u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807DE7A0: not read further (by use): calls GetObjectParent; fields + 1736, + 2208 */
static void lb_de7a0(GM_CTX) {
    I2_FN(0x807DE7A0u);
    NV_R(30, R(3));
    BL(0x807DE7BCu, hle_GetObjectParent);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE7D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80930000u;
        LFS(1, R(30) + 2208);
        R(3) = R(4) + 26384;
        LFS(3, F_1_2);
        LFS(2, R(3) + 4);
        LFS(0, R(30) + 1736);
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(2));
        FS(1, F(3) + F(1));
        FS(1, F(0) * F(1));
        return;
    }
    R(3) = gm_u32(R(31) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE81Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 2208);
        R(3) = LB_RO_6710;
        LFS(0, R(30) + 1736);
        LFS(2, R(3) + 8);
        LFS(3, R(3) + 4);
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(2));
        FS(1, F(3) + F(1));
        FS(1, F(0) * F(1));
        return;
    }
    LFS(1, R(30) + 2208);
    R(3) = LB_RO_6710;
    LFS(0, R(30) + 1736);
    LFS(2, R(3) + 12);
    LFS(3, R(3) + 8);
    FS(2, F(2) - F(3));
    FS(1, F(1) * F(2));
    FS(1, F(3) + F(1));
    FS(1, F(0) * F(1));
}

/* 0x807DE890: not read further (by use): no calls */
static void lb_de890(GM_CTX) {
    R(3) = LB_RO_6710;
    LFS(1, R(3) + 28);
}

/* 0x807DE8A0: not read further (by use): no calls */
static void lb_de8a0(GM_CTX) {
    R(3) = LB_RO_6710;
    LFS(1, R(3) + 32);
}

/* 0x807DE8B0: not read further (by use): no calls */
static void lb_de8b0(GM_CTX) {
    R(3) = LB_RO_6710;
    LFS(1, R(3) + 36);
}

/* 0x807DE8C0: not read further (by use): no calls */
static void lb_de8c0(GM_CTX) {
    R(3) = LB_RO_6710;
    LFS(1, R(3) + 40);
}

/* 0x807DE8D0: not read further (by use): no calls; fields + 176 */
static void lb_de8d0(GM_CTX) {
    LFS(2, R(3) + AC_POS_Y);
    R(4) = LB_RO_6710;
    R(3) = 1;
    LFS(1, R(4) + 16);
    LFS(0, R(4) + 24);
    FS(1, F(1) - F(0));
    FS(3, F(2) + F(1));
    for (;;) {
        cr_fcmp(ctx, 0, F(3), F(2));
        if (!CR_BIT(ctx, 1)) break;
        GM_LOOP();
        FS(1, F(1) - F(0));
        R(3) = R(3) + 1;
        FS(3, F(3) + F(1));
    }
}

/* 0x807DE910: not read further (by use): no calls; fields + 2208, + 2212 */
static void lb_de910(GM_CTX) {
    LFS(2, R(3) + 2208);
    R(4) = LB_RO_6710;
    R(5) = 0;
    LFS(1, R(4) + 44);
    for (;;) {
        LFS(0, R(3) + 2212);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        FS(2, F(2) + F(1));
        R(5) = R(5) + 1;
    }
    R(3) = R(5);
}

/* 0x807DE950: not read further (by use): no calls; fields + 96, + 176, + 224 */
static void lb_de950(GM_CTX) {
    I2_FN(0x807DE950u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE97Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DE994u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FS(2, F(1) / F(31));
    LFS(1, R(31) + AC_SCALE_Y);
    { uint32_t ea_ = (uint32_t)sp + 24; psq_l(ctx, base, 31, ea_, 0, 0); }
    LFS(0, R(31) + AC_POS_Y);
    { uint32_t ea_ = (uint32_t)sp + 16; ctx->f[31].u = ld64(base, ea_); }
    NV_R(31, gm_u32(sp + 12));
    FS(1, F(1) * F(2));
    FS(1, F(0) + F(1));
}

/* 0x807DE9D0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, getCurrentFrame__Q23m3d6banm_cFv, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, setCurrentFrame__Q23m3d6fanm_cFf ..; fields + 96, + 1348, + 2108 (by use) */
static void lb_setAnim_e9d0(GM_CTX) {
    I2_FN(0x807DE9D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LB_RO_6710);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DEA08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 0;
    LFS(0, R(3) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(30) + 1344;
        R(4) = LB_DATA_7554;
        BL(0x807DEA28u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    } else {
        R(3) = R(30) + 1344;
        R(4) = LB_DATA_7560;
        BL(0x807DEA3Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    }
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x807DEA54u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(3) = R(30) + 1412;
    BL(0x807DEA5Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FU(31) = FU(1);
    LFS(1, R(31) + 136);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x807DEA70u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 56);
    R(3) = R(30) + 1412;
    BL(0x807DEA7Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    FU(1) = FU(31);
    R(3) = R(30) + 1412;
    BL(0x807DEA88u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(0, R(31) + 60);
    R(3) = R(30) + 2112;
    STFS(R(30) + AC_SPEED_X, 0);
    R(4) = R(30) + 1348;
    R(0) = gm_u32(R(30) + 2108);
    R(5) = sp + 8;
    STFS(R(30) + AC_SPEED_Y, 0);
    R(6) = 0;
    R(7) = 0;
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(sp + 8, R(0));
    BL(0x807DEAB8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 2112;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DEAD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 56);
    R(3) = R(30) + 2112;
    R(4) = 0;
    BL(0x807DEAE0u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(0) = 1;
    gm_set_u32(R(30) + 1784, R(0));
}

/* 0x807DEB10: (empty; no StateID or vtable here refers to it) (by use) */
static void lb_noop_deb10(GM_CTX) {
    return;
}

/* 0x807DEB20: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 2112 */
static void lb_deb20(GM_CTX) {
    I2_FN(0x807DEB20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2112);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 2112;
    { ctx->lr = 0x807DEB48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 880);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DEB5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807DEB64u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807DEB6Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x807DEB74u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(0, F_0_674C);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x807DEBA0: daCastleLemmyBall_c::initializeState_FillAir (its StateID's, sinit) */
static void lb_initializeState_FillAir(GM_CTX) {
    I2_FN(0x807DEBA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(0, F_0_674C);
    NV_R(30, R(3));
    STFS(R(3) + 2208, 0);
    BL(0x807DEBD8u, hle_fn_2_71160);
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 28, R(3));
    R(4) = 0x80930000u;
    { uint32_t ea_ = (R(4) + 26528); FU(1) = ld64(base, ea_); }
    R(3) = R(30) + 1412;
    gm_set_u32(sp + 24, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x807DEC00u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FU(30) = FU(1);
    R(3) = R(30) + 1344;
    R(4) = LB_DATA_7560;
    BL(0x807DEC14u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x807DEC2Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x807DEC3Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(30);
    R(3) = R(30) + 1412;
    BL(0x807DEC48u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x807DEC5Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 16;
    R(4) = 1355;
    R(6) = 0;
    BL(0x807DEC70u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x807DECA0: daCastleLemmyBall_c::finalizeState_FillAir (its StateID's, sinit) */
static void lb_finalizeState_FillAir(GM_CTX) {
    return;
}

/* 0x807DECB0: daCastleLemmyBall_c::executeState_FillAir (its StateID's, sinit) */
static void lb_executeState_FillAir(GM_CTX) {
    I2_FN(0x807DECB0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 880);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DECD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 2112);
    R(3) = R(30) + 2112;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DECECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 2212);
    R(4) = LB_RO_6710;
    R(3) = R(30) + 2208;
    LFS(2, R(4) + 44);
    BL(0x807DED04u, fn_8015F470);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 772);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DED24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x807DED2Cu, fn_2_B52D0_80822A80);
    if (CMPS(R(31), 0) == 0) {
        R(3) = R(30) + 1348;
        BL(0x807DED3Cu, hle_fn_80168400);
        gm_set_u32(sp + 8, R(3));
        R(3) = sp + 8;
        R(4) = LB_DATA_7570;
        BL(0x807DED50u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
        R(4) = R(3);
        CR0(ctx, R(4));
        R(3) = R(30) + 1348;
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(4) + 12);
        } else {
            R(4) = 0;
        }
        R(5) = sp + 16;
        BL(0x807DED70u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(12) = gm_u32(R(30) + 2232);
        R(3) = R(30) + 2232;
        R(6) = sp + 16;
        R(12) = gm_u32(R(12) + 164);
        R(4) = LB_DATA_757C;
        R(5) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x807DED94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30) + 492;
    BL(0x807DED9Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(0, F_0_674C);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
}

/* 0x807DEDD0: daCastleLemmyBall_c::initializeState_FillAirOnDamage (its StateID's, sinit) */
static void lb_initializeState_FillAirOnDamage(GM_CTX) {
    I2_FN(0x807DEDD0u);
    gptr sp = gm_frame_sp;
    R(4) = LB_DATA_7504;
    NV_R(31, LB_RO_6710);
    NV_R(30, R(3));
    LFS(0, R(31) + 60);
    STFS(R(3) + 2208, 0);
    R(3) = R(3) + 1344;
    BL(0x807DEE08u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x807DEE20u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 136);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x807DEE30u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 56);
    R(3) = R(30) + 1412;
    BL(0x807DEE3Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = 10;
    R(0) = 1;
    gm_set_u8(R(30) + 2205, (uint8_t)R(3));
    R(5) = 0x80430000u;
    R(3) = sp + 16;
    R(4) = R(30) + AC_POS_X;
    gm_set_u32(R(30) + 864, R(0));
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x807DEE60u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 16;
    R(4) = 1347;
    R(6) = 0;
    BL(0x807DEE74u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x807DEE90: daCastleLemmyBall_c::finalizeState_FillAirOnDamage (its StateID's, sinit) */
static void lb_finalizeState_FillAirOnDamage(GM_CTX) {
    hle_fn_2_714F0(ctx, base); return;
}

/* 0x807DEEA0: daCastleLemmyBall_c::executeState_FillAirOnDamage (its StateID's, sinit) */
static void lb_executeState_FillAirOnDamage(GM_CTX) {
    I2_FN(0x807DEEA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LB_RO_6710);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 880);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DEED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 2112);
    R(3) = R(30) + 2112;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DEEE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    int skip_19 = 0;
    int skip_20 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 2) == 0) {
            skip_19 = 1;
        }
        if (!skip_19) {
            skip_20 = 1;
        }
    }
    if (!skip_20) {
        if (!skip_19) {
            R(3) = R(31) + 0;
            LFS(1, R(30) + 2212);
            LFS(2, R(3) + 44);
            R(3) = R(30) + 2208;
            BL(0x807DEF14u, fn_8015F470);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 772);
            NV_R(29, rotl32(R(0), 1) & 0x1u);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DEF34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(30);
            BL(0x807DEF3Cu, fn_2_B52D0_80822A80);
            R(3) = gm_u8(R(30) + 2205);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 68, R(3));
            { uint32_t ea_ = (R(31) + 160); FU(3) = ld64(base, ea_); }
            gm_set_u32(sp + 64, R(0));
            LFS(1, R(31) + 84);
            { uint32_t ea_ = sp + 64; FU(2) = ld64(base, ea_); }
            LFS(0, R(31) + 152);
            FS(2, F(2) - F(3));
            FS(1, F(1) * F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                FU(1) = FU(0);
            }
            FU(0) = fctiw_bits(F(1), 1);
            R(3) = R(30) + 1348;
            { uint32_t ea_ = sp + 72; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 76);
            gm_set_u8(R(30) + 2205, (uint8_t)R(0));
            BL(0x807DEF88u, hle_fn_80168400);
            gm_set_u32(sp + 8, R(3));
            R(3) = sp + 8;
            R(4) = LB_DATA_7570;
            BL(0x807DEF9Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
            R(4) = R(3);
            CR0(ctx, R(4));
            R(3) = R(30) + 1348;
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(4) + 12);
            } else {
                R(4) = 0;
            }
            R(5) = sp + 16;
            BL(0x807DEFBCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
            R(12) = gm_u32(R(30) + 2232);
            R(3) = R(30) + 2232;
            R(6) = sp + 16;
            R(12) = gm_u32(R(12) + 164);
            R(4) = LB_DATA_757C;
            R(5) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x807DEFE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(29), 0) == 0) {
                skip_20 = 1;
            }
            if (!skip_20) {
                R(3) = gm_u32(R(30) + 864);
                R(0) = R(3) + 1;
                gm_set_u32(R(30) + 864, R(0));
                skip_20 = 1;
            }
        }
        if (!skip_20) {
            R(3) = gm_u8(R(30) + 2205);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 76, R(3));
            { uint32_t ea_ = (R(31) + 160); FU(2) = ld64(base, ea_); }
            gm_set_u32(sp + 72, R(0));
            LFS(0, R(31) + 156);
            { uint32_t ea_ = sp + 72; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(0) * F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 64; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 68);
            gm_set_u8(R(30) + 2205, (uint8_t)R(0));
            R(0) = R(0) & 0xFFu;
            if (CMPU(R(0), 0xAu) < 0) {
                R(0) = R(4) + 1;
                R(3) = 0;
                gm_set_u8(R(30) + 2205, (uint8_t)R(3));
                gm_set_u32(R(30) + 864, R(0));
            }
        }
    }
    R(3) = R(30) + 492;
    BL(0x807DF050u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 60);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
}

/* 0x807DF080: daCastleLemmyBall_c::initializeState_Dent (its StateID's, sinit) */
static void lb_initializeState_Dent(GM_CTX) {
    I2_FN(0x807DF080u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    R(0) = 0;
    LFS(1, F_0_674C);
    R(5) = 0x80430000u;
    LFS(0, F_1_6748);
    R(4) = R(3) + AC_POS_X;
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + 2220, 0);
    STFS(R(3) + 2224, 0);
    gm_set_u8(R(3) + 2228, (uint8_t)R(0));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x807DF0CCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1345;
    R(6) = 0;
    BL(0x807DF0E0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x807DF100: daCastleLemmyBall_c::finalizeState_Dent (its StateID's, sinit) */
static void lb_finalizeState_Dent(GM_CTX) {
    return;
}

/* 0x807DF110: daCastleLemmyBall_c::executeState_Dent (its StateID's, sinit) */
static void lb_executeState_Dent(GM_CTX) {
    I2_FN(0x807DF110u);
    NV_R(31, LB_RO_6710);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x807DF14Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 168);
    R(3) = R(30) + 2220;
    LFS(2, R(31) + 172);
    BL(0x807DF15Cu, fn_8015F470);
    LFS(1, R(31) + 176);
    R(3) = R(30) + 2224;
    LFS(2, R(31) + 172);
    BL(0x807DF16Cu, fn_8015F470);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF180u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 2220);
    R(3) = R(30);
    FS(0, F(0) * F(1));
    STFS(R(30) + AC_SCALE_X, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF1A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 2224);
    R(3) = R(30);
    FS(0, F(0) * F(1));
    STFS(R(30) + AC_SCALE_Y, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF1C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF1D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FS(2, F(1) / F(31));
    LFS(1, R(30) + AC_SCALE_Y);
    LFS(0, R(30) + 1732);
    FS(1, F(1) * F(2));
    FS(0, F(0) + F(1));
    STFS(R(30) + AC_POS_Y, 0);
}

/* 0x807DF210: daCastleLemmyBall_c::initializeState_Jump (its StateID's, sinit) */
static void lb_initializeState_Jump(GM_CTX) {
    R(4) = 0x80930000u;
    R(5) = LB_RO_6710;
    LFS(0, F_0_674C);
    LFS(2, R(5) + 24);
    R(0) = 0;
    LFS(1, R(5) + 16);
    FU(2) = FU(2) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_ACCEL_Y, 2);
    STFS(R(3) + AC_SPEED_X, 0);
    gm_set_u8(R(3) + 2228, (uint8_t)R(0));
    fn_2_B4E70_80822620(ctx, base); return;
}

/* 0x807DF250: daCastleLemmyBall_c::finalizeState_Jump (its StateID's, sinit) */
static void lb_finalizeState_Jump(GM_CTX) {
    return;
}

/* 0x807DF260: daCastleLemmyBall_c::executeState_Jump (its StateID's, sinit) */
static void lb_executeState_Jump(GM_CTX) {
    I2_FN(0x807DF260u);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x807DF290u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x807DF298u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x807DF2A0u, hle_doSpriteMovement);
    NV_R(30, 0x80930000u);
    NV_R(31, 0x80930000u);
    LFS(1, F_1_6748);
    R(3) = R(29) + 2220;
    LFS(2, F_0_0133333);
    BL(0x807DF2B8u, fn_8015F470);
    LFS(1, R(30) + 26440);
    R(3) = R(29) + 2224;
    LFS(2, R(31) + 26556);
    BL(0x807DF2C8u, fn_8015F470);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 644);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF2E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(29) + 2220);
    R(3) = R(29);
    FS(0, F(0) * F(1));
    STFS(R(29) + AC_SCALE_X, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF308u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(29) + 2224);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    FS(0, F(0) * F(1));
    STFS(R(29) + AC_SCALE_Y, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 492;
        BL(0x807DF324u, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(29);
            BL(0x807DF334u, fn_2_B4E70_80822620);
            R(0) = 1;
            gm_set_u8(R(29) + 2228, (uint8_t)R(0));
        }
    }
}

/* 0x807DF360: daCastleLemmyBall_c::initializeState_Jump_Ed (its StateID's, sinit) */
static void lb_initializeState_Jump_Ed(GM_CTX) {
    I2_FN(0x807DF360u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    R(5) = LB_RO_6710;
    LFS(2, R(5) + 24);
    LFS(1, R(5) + 16);
    FU(2) = FU(2) ^ 0x8000000000000000ull;
    R(5) = 0x80430000u;
    LFS(0, F_0_674C);
    NV_R(30, R(3));
    STFS(R(3) + AC_SPEED_Y, 1);
    R(4) = R(30) + AC_POS_X;
    STFS(R(3) + AC_ACCEL_Y, 2);
    STFS(R(3) + AC_SPEED_X, 0);
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x807DF3B4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1345;
    R(6) = 0;
    BL(0x807DF3C8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x807DF3F0: daCastleLemmyBall_c::finalizeState_Jump_Ed (its StateID's, sinit) */
static void lb_finalizeState_Jump_Ed(GM_CTX) {
    return;
}

/* 0x807DF400: daCastleLemmyBall_c::executeState_Jump_Ed (its StateID's, sinit) */
static void lb_executeState_Jump_Ed(GM_CTX) {
    I2_FN(0x807DF400u);
    NV_R(31, LB_RO_6710);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x807DF43Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x807DF444u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x807DF44Cu, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(1, R(31) + 56);
            R(3) = R(30) + 2220;
            LFS(2, R(31) + 184);
            BL(0x807DF53Cu, fn_8015F470);
            LFS(1, R(31) + 56);
            R(3) = R(30) + 2224;
            LFS(2, R(31) + 184);
            BL(0x807DF54Cu, fn_8015F470);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 644);
            NV_R(31, rotl32(R(0), 1) & 0x1u);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DF56Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, R(30) + 2220);
            R(3) = R(30);
            FS(0, F(0) * F(1));
            STFS(R(30) + AC_SCALE_X, 0);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 644);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DF58Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, R(30) + 2224);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            FS(0, F(0) * F(1));
            STFS(R(30) + AC_SCALE_Y, 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x807DF5A8u, fn_2_B4E70_80822620);
                R(3) = R(30) + 492;
                BL(0x807DF5B0u, checkFootEnm__5dBc_cFv_80072BC0);
                return;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 644);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DF5C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            FU(31) = FU(1);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 648);
            ctx->ctr = R(12);
            { ctx->lr = 0x807DF5E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            FS(2, F(1) / F(31));
            LFS(1, R(30) + AC_SCALE_Y);
            LFS(0, R(30) + 1732);
            FS(1, F(1) * F(2));
            FS(0, F(0) + F(1));
            STFS(R(30) + AC_POS_Y, 0);
            return;
        }
        return;
    }
    LFS(1, R(31) + 168);
    R(3) = R(30) + 2220;
    LFS(2, R(31) + 180);
    BL(0x807DF474u, fn_8015F470);
    LFS(1, R(31) + 176);
    R(3) = R(30) + 2224;
    LFS(2, R(31) + 180);
    BL(0x807DF484u, fn_8015F470);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 644);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF4A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 2220);
    R(3) = R(30);
    FS(0, F(0) * F(1));
    STFS(R(30) + AC_SCALE_X, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF4C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 2224);
    R(3) = R(30);
    FS(0, F(0) * F(1));
    STFS(R(30) + AC_SCALE_Y, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF4E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF4FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FS(2, F(1) / F(31));
    LFS(1, R(30) + AC_SCALE_Y);
    LFS(0, R(30) + 1732);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    FS(1, F(1) * F(2));
    FS(0, F(0) + F(1));
    STFS(R(30) + AC_POS_Y, 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = gm_u32(R(30) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x807DF620: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96 (by use) */
static void lb_setAnim_f620(GM_CTX) {
    I2_FN(0x807DF620u);
    gptr sp = gm_frame_sp;
    NV_R(31, LB_RO_6710);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF650u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 0;
    LFS(0, R(3) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(30) + 1344;
        R(4) = LB_DATA_7554;
        BL(0x807DF670u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    } else {
        R(3) = R(30) + 1344;
        R(4) = LB_DATA_7560;
        BL(0x807DF684u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    }
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x807DF69Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 188);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x807DF6ACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 56);
    R(3) = R(30) + 1412;
    BL(0x807DF6B8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 60);
    R(0) = 1;
    LFS(0, R(31) + 56);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + 2220, 0);
    STFS(R(30) + 2224, 0);
    gm_set_u32(R(30) + 1784, R(0));
}

/* 0x807DF700: (empty; no StateID or vtable here refers to it) (by use) */
static void lb_noop_df700(GM_CTX) {
    return;
}

/* 0x807DF710: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 224, + 1348, + 1732 */
static void lb_df710(GM_CTX) {
    I2_FN(0x807DF710u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x807DF740u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807DF748u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807DF750u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF764u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x807DF77Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FS(2, F(1) / F(31));
    LFS(1, R(31) + AC_SCALE_Y);
    LFS(0, R(31) + 1732);
    R(3) = R(31) + 492;
    FS(1, F(1) * F(2));
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_Y, 0);
    BL(0x807DF79Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(0, F_0_674C);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x807DF7D0: daCastleLemmyBall_c::hitCallback_PenguinSlide (vtable 0x80957590 + 0x124; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_hitCallback_PenguinSlide(GM_CTX) {
    I2_FN(0x807DF7D0u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x807DF7E4u, fn_2_B5880_80823030);
    R(3) = 1;
}

/* 0x807DF800: daCastleLemmyBall_c::hitCallback_Screw (vtable 0x80957590 + 0x120; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_hitCallback_Screw(GM_CTX) {
    I2_FN(0x807DF800u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x807DF814u, fn_2_B5880_80823030);
    R(3) = 1;
}

/* 0x807DF830: daCastleLemmyBall_c::hitCallback_YoshiHipAttk (vtable 0x80957590 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x807DF830u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x807DF844u, fn_2_B5880_80823030);
    R(3) = 1;
}

/* 0x807DF860: daCastleLemmyBall_c::hitCallback_HipAttk (vtable 0x80957590 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x807DF860u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x807DF874u, fn_2_B5880_80823030);
    R(3) = 1;
}

/* 0x807DF890: daCastleLemmyBall_c::hitCallback_Rolling (vtable 0x80957590 + 0x110; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_hitCallback_Rolling(GM_CTX) {
    I2_FN(0x807DF890u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x807DF8A4u, fn_2_B5880_80823030);
    R(3) = 1;
}

/* 0x807DF8C0: daCastleLemmyBall_c::hitCallback_Spin (vtable 0x80957590 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_hitCallback_Spin(GM_CTX) {
    I2_FN(0x807DF8C0u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x807DF8D4u, fn_2_B5880_80823030);
    R(3) = 1;
}

/* 0x807DF8F0: daCastleLemmyBall_c::hitCallback_Large (vtable 0x80957590 + 0x108; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_hitCallback_Large(GM_CTX) {
    I2_FN(0x807DF8F0u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x807DF904u, fn_2_B5880_80823030);
    R(3) = 1;
}

/* 0x807DF920: daCastleLemmyBall_c::hitCallback_Slip (vtable 0x80957590 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_hitCallback_Slip(GM_CTX) {
    I2_FN(0x807DF920u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x807DF934u, fn_2_B5880_80823030);
    R(3) = 1;
}

/* 0x807DF950: daCastleLemmyBall_c::hitCallback_Star (vtable 0x80957590 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_hitCallback_Star(GM_CTX) {
    I2_FN(0x807DF950u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x807DF964u, fn_2_B5880_80823030);
    R(3) = 1;
}

/* 0x807DF980: daCastleLemmyBall_c::FumiScoreSet (vtable 0x80957590 + 0x250; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_FumiScoreSet(GM_CTX) {
    return;
}

/* 0x807DF990: daCastleLemmyBall_c::isQuakeDamage (vtable 0x80957590 + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_isQuakeDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x807DF9A0: daCastleLemmyBall_c::setDeathInfo_Quake (vtable 0x80957590 + 0x144; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_setDeathInfo_Quake(GM_CTX) {
    return;
}

/* 0x807DF9B0: not read further (by use): no calls */
static void lb_df9b0(GM_CTX) {
    LFS(2, R(4) + 0);
    LFS(1, R(4) + 4);
    LFS(0, R(4) + 8);
    STFS(R(3) + 2088, 2);
    STFS(R(3) + 2092, 1);
    STFS(R(3) + 2096, 0);
}

/* 0x807DF9D0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void lb_playSound_f9d0(GM_CTX) {
    I2_FN(0x807DF9D0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x807DF9F8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1346;
    R(6) = 0;
    BL(0x807DFA0Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x807DFA20: daCastleLemmyBall_c::dtor (vtable 0x80957590 + 0x48) */
static void lb_dtor(GM_CTX) {
    I2_FN(0x807DFA20u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0xAF4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x807DFA68u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x807DFA7Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x9E0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807DFA90u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x8B8u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x807DFAB0u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x807DFAC4u, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29) + 2112;
        R(4) = -1;
        BL(0x807DFAD8u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(29); R(31) = a_ + 0x6FCu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = LEVEL_EFFECT_VT;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x807DFAF8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                if (CMPS(R(31), 0) != 0) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x807DFB0Cu, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29) + 1756;
            R(4) = -1;
            BL(0x807DFB20u, fn_800E8160);
            R(3) = R(29) + 1504;
            R(4) = -1;
            BL(0x807DFB2Cu, hle___dt__9dBg_ctr_cFv);
            { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807DFB3Cu, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 1348;
            R(4) = -1;
            BL(0x807DFB48u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1316;
            R(4) = -1;
            BL(0x807DFB54u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x807DFB60u, hle___dt__5dEn_cFv);
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807DFB70u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807DFB90: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lb_sinit(GM_CTX) {
    I2_FN(0x807DFB90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 304;
    NV_R(26, LB_BSS_7920);
    R(3) = R(26) + 12;
    R(7) = 0;
    R(5) = D_80350068;
    R(6) = LB_DATA_7C40;
    R(0) = R(3) + 12;
    gm_set_u32(R(3) + 12, R(5));
    NV_R(27, LB_PROFILE);
    R(5) = R(26) + 0;
    gm_set_u32(R(3) + 8, R(0));
    R(4) = FN_LB_STATEIF7C40_DTOR;
    gm_set_u32(R(3) + 4, R(7));
    gm_set_u32(R(3) + 16, R(3));
    gm_set_u32(R(3) + 20, R(7));
    gm_set_u32(R(3) + 24, R(7));
    gm_set_u32(R(26) + 12, R(6));
    BL(0x807DFBFCu, __register_global_object_8076D820);
    R(3) = R(26) + 56;
    R(6) = 40;
    R(4) = FN_LB_E0220;
    R(5) = FN_LB_STATEIF7C80_DTOR;
    R(7) = 6;
    BL(0x807DFC1Cu, __construct_array_802DC9A0);
    R(5) = R(26) + 40;
    R(4) = FN_LB_E02D0;
    R(3) = 0;
    BL(0x807DFC30u, __register_global_object_8076D820);
    R(5) = R(27) + 1452;
    R(4) = R(27) + 1464;
    R(3) = R(27) + 1476;
    R(11) = gm_u32(R(27) + 1452);
    R(10) = gm_u32(R(5) + 4);
    NV_R(24, R(27) + 1704);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1464);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1476);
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
    BL(0x807DFC8Cu, hle_fn_2_72C10);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(26) + 308;
    BL(0x807DFC9Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 308;
    NV_R(24, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(11) = gm_u32(sp + 256);
    NV_R(29, LB_DATA_7C0C);
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    NV_R(30, 0x807E0000u);
    R(8) = gm_u32(sp + 244);
    NV_R(28, LB_DATA_7C4C);
    R(7) = gm_u32(sp + 224);
    R(4) = R(30) + 848;
    R(6) = gm_u32(sp + 228);
    R(5) = R(26) + 296;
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
    gm_set_u32(R(26) + 308, R(29));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807DFD10u, __register_global_object_8076D820);
    R(3) = R(27) + 1488;
    R(6) = R(27) + 1500;
    R(5) = R(27) + 1512;
    NV_R(24, gm_u32(R(27) + 1488));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1744;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 376;
    R(10) = gm_u32(R(27) + 1500);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1512);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 188, R(24));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x807DFD70u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 376;
    NV_R(24, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x807E0000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) + 752;
    R(10) = gm_u32(sp + 200);
    R(5) = R(26) + 360;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(26) + 376, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807DFDD0u, __register_global_object_8076D820);
    R(3) = R(27) + 1524;
    R(6) = R(27) + 1536;
    R(5) = R(27) + 1548;
    NV_R(24, gm_u32(R(27) + 1524));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1784;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 440;
    R(10) = gm_u32(R(27) + 1536);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1548);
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
    BL(0x807DFE30u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 440;
    NV_R(24, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 752;
    R(11) = gm_u32(sp + 184);
    R(5) = R(26) + 424;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(26) + 440, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807DFE8Cu, __register_global_object_8076D820);
    R(5) = R(27) + 1560;
    R(4) = R(27) + 1572;
    R(3) = R(27) + 1584;
    R(11) = gm_u32(R(27) + 1560);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 1832);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1572);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1584);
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
    BL(0x807DFEE8u, hle_fn_2_72C00);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 500;
    BL(0x807DFEF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 500;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) + 848;
    R(11) = gm_u32(sp + 148);
    R(5) = R(26) + 488;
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
    gm_set_u32(R(26) + 500, R(29));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x807DFF58u, __register_global_object_8076D820);
    R(3) = R(27) + 1596;
    R(6) = R(27) + 1608;
    R(5) = R(27) + 1620;
    NV_R(25, gm_u32(R(27) + 1596));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1868;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 568;
    R(10) = gm_u32(R(27) + 1608);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1620);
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
    BL(0x807DFFB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 568;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 752;
    R(11) = gm_u32(sp + 112);
    R(5) = R(26) + 552;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(26) + 568, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807E0014u, __register_global_object_8076D820);
    R(3) = R(27) + 1632;
    R(6) = R(27) + 1644;
    R(5) = R(27) + 1656;
    NV_R(25, gm_u32(R(27) + 1632));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1904;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 632;
    R(10) = gm_u32(R(27) + 1644);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1656);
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
    BL(0x807E0074u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 632;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 752;
    R(11) = gm_u32(sp + 76);
    R(5) = R(26) + 616;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(26) + 632, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807E00D0u, __register_global_object_8076D820);
    R(3) = R(27) + 1668;
    R(6) = R(27) + 1680;
    R(5) = R(27) + 1692;
    NV_R(25, gm_u32(R(27) + 1668));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1940;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 696;
    R(10) = gm_u32(R(27) + 1680);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1692);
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
    BL(0x807E0130u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 696;
    NV_R(25, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 752;
    R(11) = gm_u32(sp + 40);
    R(5) = R(26) + 680;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(26) + 696, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807E018Cu, __register_global_object_8076D820);
    R(11) = sp + 304;
}

/* 0x807E01B0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80957C40) (by use) */
static void lb_stateIf7C40_dtor(GM_CTX) {
    I2_FN(0x807E01B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 12;
            BL(0x807E01E4u, fn_802BE7C0);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807E01F0u, fn_802BE7C0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E0200u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807E0220: not read further (by use): calls fn_800E8340 */
static void lb_e0220(GM_CTX) {
    I2_FN(0x807E0220u);
    R(0) = 0;
    R(4) = LB_DATA_7C80;
    NV_R(31, R(3));
    gm_set_u32(R(3) + FB_PARAM, R(0));
    gm_set_u32(R(3) + FB_PROF_NAME, R(0));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 12;
    BL(0x807E0254u, fn_800E8340);
    R(3) = R(31);
}

/* 0x807E0270: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80957C80) (by use) */
static void lb_stateIf7C80_dtor(GM_CTX) {
    I2_FN(0x807E0270u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807E029Cu, fn_802BE7C0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E02ACu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807E02D0: not read further (by use): calls __destroy_arr */
static void lb_e02d0(GM_CTX) {
    R(3) = LB_BSS_7958;
    R(5) = 40;
    R(4) = FN_LB_STATEIF7C80_DTOR;
    R(6) = 6;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x807E03B0: not read further (by use): no calls */
static void lb_e03b0(GM_CTX) {
    R(3) = LB_BSS_AB2C;
}

/* 0x807E03C0: not read further (by use): no calls */
static void lb_e03c0(GM_CTX) {
    R(3) = LB_BSS_AD2C;
}

/* 0x807E06B0: the profile's build (CASTLE_LEMMY_THROW_BALL): new daCastleLemmyThrowBall_c, its constructor inlined (the vtable 0x80957CA0) */
static void ltb_build(GM_CTX) {
    I2_FN(0x807E06B0u);
    R(3) = 1784;
    BL(0x807E06D0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E06E0u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = LTB_DATA_2F10;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807E06F4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x807E0704u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x807E0710u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(30) + 1504;
        R(4) = LTB_DATA_1528;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x807E0724u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(30) + 1740, R(31));
        R(3) = R(30) + 1756;
        gm_set_u32(R(30) + 1744, R(31));
        BL(0x807E0734u, fn_800E8130);
        R(3) = LTB_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
    }
    R(3) = R(30);
}

/* 0x807E0760: not read further (by use): calls fn_2_B48F0_808220A0; fields + 96 */
static void ltb_e0760(GM_CTX) {
    I2_FN(0x807E0760u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        BL(0x807E0784u, fn_2_B48F0_808220A0);
        return;
    }
    if (CMPU(R(0), 0x3u) == 0) {
        R(12) = gm_u32(R(4) + 916);
        R(3) = R(4) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E07A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358584;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E07BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = LTB_BSS_A424;
            ctx->ctr = R(12);
            { ctx->lr = 0x807E07E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807E0800: not read further (by use): calls fn_2_B4A00_808221B0; fields + 96 */
static void ltb_e0800(GM_CTX) {
    I2_FN(0x807E0800u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        BL(0x807E0824u, fn_2_B4A00_808221B0);
        return;
    }
    if (CMPU(R(0), 0x3u) == 0) {
        R(12) = gm_u32(R(4) + 916);
        R(3) = R(4) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E0844u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358584;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E085Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = LTB_BSS_A424;
            ctx->ctr = R(12);
            { ctx->lr = 0x807E0880u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807E08A0: not read further (by use): calls fn_2_B4A80_80822230; fields + 96 */
static void ltb_e08a0(GM_CTX) {
    I2_FN(0x807E08A0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        BL(0x807E08C4u, fn_2_B4A80_80822230);
        return;
    }
    if (CMPU(R(0), 0x3u) == 0) {
        R(12) = gm_u32(R(4) + 916);
        R(3) = R(4) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E08E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358584;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E08FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = LTB_BSS_A424;
            ctx->ctr = R(12);
            { ctx->lr = 0x807E0920u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807E0940: daCastleLemmyThrowBall_c::create (vtable 0x80957CA0 + 0x8) */
static void ltb_create(GM_CTX) {
    I2_FN(0x807E0940u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3));
    NV_R(29, LTB_RO_67F0);
    BL(0x807E096Cu, fn_2_B5060_80822810);
    R(4) = 0x80990000u;
    NV_R(27, R(3));
    NV_R(30, R(4) + 31764);
    R(0) = gm_u32(R(30) + 24);
    if (CMPS(R(0), 0) == 0) {
        LFS(8, R(29) + 68);
        NV_R(28, LTB_BSS_7C40);
        LFS(31, R(29) + 44);
        LFS(13, R(29) + 48);
        NV_R(31, R(30) + 12);
        LFS(12, R(29) + 52);
        NV_R(26, 0);
        LFS(11, R(29) + 56);
        LFS(10, R(29) + 60);
        LFS(9, R(29) + 64);
        LFS(7, R(29) + 72);
        LFS(6, R(29) + 76);
        LFS(5, R(29) + 80);
        LFS(4, R(29) + 84);
        LFS(3, R(29) + 88);
        LFS(2, R(29) + 92);
        LFS(1, R(29) + 96);
        LFS(0, R(29) + 100);
        STFS(R(28) + 36, 31);
        STFS(R(28) + 76, 13);
        STFS(R(28) + 116, 12);
        STFS(R(28) + 156, 11);
        STFS(R(28) + 196, 10);
        STFS(R(28) + 236, 9);
        STFS(R(28) + 12, 8);
        STFS(R(28) + 16, 8);
        STFS(R(28) + 20, 8);
        STFS(R(28) + 52, 7);
        STFS(R(28) + 56, 6);
        STFS(R(28) + 60, 8);
        STFS(R(28) + 92, 5);
        STFS(R(28) + 96, 4);
        STFS(R(28) + 100, 8);
        STFS(R(28) + 132, 3);
        STFS(R(28) + 136, 2);
        STFS(R(28) + 140, 8);
        STFS(R(28) + 172, 1);
        STFS(R(28) + 176, 0);
        STFS(R(28) + 180, 8);
        STFS(R(28) + 212, 8);
        STFS(R(28) + 216, 8);
        STFS(R(28) + 220, 8);
        for (;;) {
            R(3) = R(31);
            R(4) = R(28);
            BL(0x807E0A3Cu, fn_802BE800);
            R(3) = gm_u32(R(30) + 24);
            NV_R(26, R(26) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 6);
            NV_R(28, R(28) + 40);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 24, R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    LFS(1, R(29) + 44);
    R(3) = R(25) + 1756;
    LFS(2, R(29) + 64);
    BL(0x807E0A68u, fn_800E81A0);
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(27);
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x807E0A90: not read further (by use): calls fn_800E81E0, fn_800E8770; fields + 96, + 1750, + 1756 */
static void ltb_e0a90(GM_CTX) {
    I2_FN(0x807E0A90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1756;
    BL(0x807E0AACu, fn_800E81E0);
    LFS(1, R(31) + 1756);
    R(3) = sp + 8;
    R(4) = LTB_BSS_7C14;
    BL(0x807E0AC0u, fn_800E8770);
    R(0) = (int16_t)ld16(base, (R(31) + 1750));
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E0AE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 8);
        R(3) = R(31);
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_X, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E0B00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 12);
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_Y, 0);
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E0B24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 12);
        R(3) = R(31);
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_X, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E0B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 8);
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_Y, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E0B64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 16);
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_SCALE_Z, 0);
}

/* 0x807E0B90: not read further (by use): calls fn_8007FB80, entry__9dBg_ctr_cFv; fields + 96, + 911 */
static void ltb_e0b90(GM_CTX) {
    I2_FN(0x807E0B90u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E0BB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80930000u;
    FU(3) = FU(1);
    LFS(1, F_0_681C);
    FU(2) = FU(1);
    R(9) = gm_u8(R(31) + 911);
    R(4) = R(31);
    R(3) = R(31) + 1504;
    R(5) = FN_LTB_E0760;
    R(6) = FN_LTB_E0800;
    R(7) = FN_LTB_E08A0;
    R(8) = 1;
    BL(0x807E0BF0u, fn_8007FB80);
    R(3) = R(31) + 1504;
    BL(0x807E0BF8u, hle_entry__9dBg_ctr_cFv);
}

/* 0x807E0C10: not read further (by use): no calls; fields + 1736 */
static void ltb_e0c10(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(1, R(3) + 1736);
    LFS(0, F_1_2_67F0);
    FS(1, F(1) * F(0));
}

/* 0x807E0C30: not read further (by use): no calls */
static void ltb_e0c30(GM_CTX) {
    R(3) = LTB_RO_67F0;
    LFS(1, R(3) + 16);
}

/* 0x807E0C40: not read further (by use): no calls */
static void ltb_e0c40(GM_CTX) {
    R(3) = LTB_RO_67F0;
    LFS(1, R(3) + 24);
}

/* 0x807E0C50: not read further (by use): no calls */
static void ltb_e0c50(GM_CTX) {
    R(3) = LTB_RO_67F0;
    LFS(1, R(3) + 28);
}

/* 0x807E0C60: not read further (by use): no calls */
static void ltb_e0c60(GM_CTX) {
    R(3) = LTB_RO_67F0;
    LFS(1, R(3) + 32);
}

/* 0x807E0C70: not read further (by use): no calls */
static void ltb_e0c70(GM_CTX) {
    R(3) = LTB_RO_67F0;
    LFS(1, R(3) + 36);
}

/* 0x807E0C80: not read further (by use): no calls */
static void ltb_e0c80(GM_CTX) {
    R(3) = LTB_RO_67F0;
    LFS(1, R(3) + 20);
}

/* 0x807E0C90: not read further (by use): no calls; fields + 232 */
static void ltb_e0c90(GM_CTX) {
    GM_FN(0x807E0C90u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 2304;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    R(4) = 0x80930000u;
    LFS(0, R(3) + AC_SPEED_X);
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 26712); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(3) = (int16_t)R(0);
}

/* 0x807E0CE0: not read further (by use): calls fn_2_B5BC0_80823370; fields + 840 */
static void ltb_e0ce0(GM_CTX) {
    I2_FN(0x807E0CE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x807E0CF8u, fn_2_B5BC0_80823370);
    R(4) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(5) = gm_u8(R(3) + R(4));
    R(4) = 0x80930000u;
    gm_set_u32(sp + 8, R(0));
    R(3) = 0x80930000u;
    R(0) = (int8_t)R(5);
    { uint32_t ea_ = (R(4) + 26712); FU(2) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    R(3) = R(3) + 26608;
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    LFS(0, R(3) + 12);
    FS(2, F(1) - F(2));
    LFS(1, R(3) + 4);
    STFS(R(31) + AC_SPEED_Y, 0);
    FS(0, F(2) * F(1));
    STFS(R(31) + AC_SPEED_X, 0);
}

/* 0x807E0D60: a tail call to fn_2_B5CD0_80823480 (no StateID or vtable here refers to it) (by use) */
static void ltb_thunk_e0d60(GM_CTX) {
    fn_2_B5CD0_80823480(ctx, base); return;
}

/* 0x807E0D70: not read further (by use): calls fn_8015F470, fn_2_B5CE0_80823490; fields + 840 */
static void ltb_e0d70(GM_CTX) {
    I2_FN(0x807E0D70u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80930000u;
    R(0) = 0x43300000u;
    R(4) = D_8042C1A0;
    { uint32_t ea_ = (R(7) + 26712); FU(3) = ld64(base, ea_); }
    NV_R(31, R(3));
    R(5) = gm_u8(R(3) + 840);
    R(3) = R(3) + 232;
    gm_set_u32(sp + 8, R(0));
    R(6) = gm_u8(R(4) + R(5));
    R(5) = LTB_RO_67F0;
    R(4) = 0x80930000u;
    R(6) = (int8_t)R(6);
    LFS(0, R(5) + 8);
    R(6) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(6));
    LFS(2, F_0_01_6860);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(3));
    FS(1, F(1) * F(0));
    BL(0x807E0DD8u, fn_8015F470);
    R(3) = R(31);
    BL(0x807E0DE0u, fn_2_B5CE0_80823490);
}

/* 0x807E0E00: not read further (by use): no calls */
static void ltb_e0e00(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_1_2_6864);
}

/* 0x807E0E10: not read further (by use): no calls */
static void ltb_e0e10(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_1_3);
}

/* 0x807E0E20: daCastleLemmyThrowBall_c::dtor (vtable 0x80957CA0 + 0x48) */
static void ltb_dtor(GM_CTX) {
    I2_FN(0x807E0E20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1756;
            BL(0x807E0E54u, fn_800E8160);
            R(3) = R(30) + 1504;
            R(4) = -1;
            BL(0x807E0E60u, hle___dt__9dBg_ctr_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807E0E70u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x807E0E7Cu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x807E0E88u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807E0E94u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E0EA4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807E0EC0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ltb_sinit(GM_CTX) {
    I2_FN(0x807E0EC0u);
    gptr sp = gm_frame_sp;
    R(7) = 0;
    R(5) = D_80350068;
    NV_R(31, LTB_BSS_7C08);
    R(6) = LTB_DATA_7C40;
    R(3) = R(31) + 12;
    R(0) = R(3) + 12;
    R(4) = FN_LB_STATEIF7C40_DTOR;
    NV_R(28, LTB_PROFILE);
    gm_set_u32(R(3) + 12, R(5));
    R(5) = R(31) + 0;
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 4, R(7));
    gm_set_u32(R(3) + 16, R(3));
    gm_set_u32(R(3) + 20, R(7));
    gm_set_u32(R(3) + 24, R(7));
    gm_set_u32(R(31) + 12, R(6));
    BL(0x807E0F34u, __register_global_object_8076D820);
    R(3) = R(31) + 56;
    R(6) = 40;
    R(4) = FN_LB_E0220;
    R(5) = FN_LB_STATEIF7C80_DTOR;
    R(7) = 6;
    BL(0x807E0F54u, __construct_array_802DC9A0);
    R(5) = R(31) + 40;
    R(4) = FN_LTB_E1060;
    R(3) = 0;
    BL(0x807E0F68u, __register_global_object_8076D820);
    R(5) = R(28) + 828;
    R(4) = R(28) + 840;
    R(3) = R(28) + 852;
    R(11) = gm_u32(R(28) + 828);
    R(10) = gm_u32(R(5) + 4);
    NV_R(29, R(28) + 864);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 840);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 852);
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
    BL(0x807E0FC4u, hle_fn_2_73990);
    NV_R(28, R(3));
    R(4) = R(29);
    R(3) = R(31) + 308;
    BL(0x807E0FD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(31) + 308;
    NV_R(29, gm_u32(sp + 32));
    NV_R(30, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = LTB_DATA_8018;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_807E10E0;
    R(9) = gm_u32(sp + 28);
    R(5) = R(31) + 296;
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
    gm_set_u32(R(31) + 308, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x807E1040u, __register_global_object_8076D820);
}

/* 0x807E1060: not read further (by use): calls __destroy_arr */
static void ltb_e1060(GM_CTX) {
    R(3) = LTB_BSS_7C40;
    R(5) = 40;
    R(4) = FN_LB_STATEIF7C80_DTOR;
    R(6) = 6;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x807E1140: not read further (by use): no calls */
static void ltb_e1140(GM_CTX) {
    R(3) = LTB_BSS_A3A4;
}

/* 0x807E1430: the profile's build (AC_CHENGE_BLOCK): new daChengeBlock_c, its constructor inlined (the vtable 0x809580B4) */
static void chb_build(GM_CTX) {
    I2_FN(0x807E1430u);
    R(3) = 960;
    BL(0x807E1448u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E1458u, hle___ct__13dStageActor_cFv);
        R(3) = CHB_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807E1480: daChengeBlock_c::create (vtable 0x809580B4 + 0x8) */
static void chb_create(GM_CTX) {
    I2_FN(0x807E1480u);
    R(0) = 0;
    NV_R(31, R(3));
    R(8) = gm_u32(R(3) + FB_PARAM);
    st16(base, (R(3) + 952), R(0));
    R(6) = rotl32(R(8), 28) & 0xFu;
    CR0(ctx, R(6));
    R(7) = R(8) & 0xFu;
    R(5) = rotl32(R(8), 20) & 0xFu;
    R(4) = rotl32(R(8), 16) & 0xFu;
    R(0) = rotl32(R(8), 4) & 0xFu;
    gm_set_u32(R(3) + 932, R(7));
    gm_set_u32(R(3) + 928, R(6));
    gm_set_u32(R(3) + 940, R(5));
    gm_set_u32(R(3) + 948, R(4));
    gm_set_u32(R(3) + 944, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(6) + 1;
        gm_set_u32(R(3) + 928, R(0));
    }
    R(4) = gm_u32(R(3) + 932);
    if (CMPS(R(4), 0) == 0) {
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 932, R(0));
    }
    R(8) = rotl32(R(8), 24) & 0xFu;
    gm_set_u32(R(3) + 936, R(8));
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(7) = gm_u32(SWITCHFLAGMNG_P);
    R(4) = R(5) - 25312;
    R(0) = gm_u32(D_80429D20);
    R(6) = gm_u32(R(7) + 0);
    R(5) = gm_u32(R(4) + 4);
    R(7) = gm_u32(R(7) + 4);
    R(4) = R(6) & R(0);
    R(0) = R(7) & R(5);
    gm_set_u32(R(3) + 924, R(0));
    R(0) = R(0) | R(4);
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 920, R(4));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(8), 0) == 0) {
            R(3) = R(31);
            R(4) = 0;
            R(5) = 1;
            BL(0x807E1540u, hle_fn_2_73E30);
        } else {
            R(3) = R(31);
            R(4) = 1;
            R(5) = 1;
            BL(0x807E1554u, hle_fn_2_73E30);
            R(0) = 1;
            st16(base, (R(31) + 952), R(0));
        }
        R(0) = gm_u32(R(31) + 944);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 2;
            return;
        }
    }
    R(3) = 1;
}

/* 0x807E1590: daChengeBlock_c::execute (vtable 0x809580B4 + 0x20) */
static void chb_execute(GM_CTX) {
    I2_FN(0x807E1590u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x807E15A8u, hle_fn_2_740C0);
    R(0) = ld16(base, (R(31) + 952));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x807E15C0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807E15E0: probably a sound at a position (startSound / holdSound); calls placeTile__8BgGmBaseFUsUsii, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 172, + 176, + 180, + 928, + 932, + 940, + 948 (by use) */
static void chb_playSound_15e0(GM_CTX) {
    I2_FN(0x807E15E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    LFS(0, R(3) + AC_POS_Y);
    R(7) = 0x43300000u;
    LFS(1, R(3) + AC_POS_X);
    NV_R(20, R(5));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(0) = gm_u32(R(3) + 948);
    FU(1) = fctiw_bits(F(1), 1);
    gm_set_u32(sp + 32, R(7));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    NV_R(18, R(3));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(1)); }
    NV_R(19, R(4));
    NV_R(24, 1);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
    NV_R(23, 1);
    R(6) = gm_u32(sp + 52);
    R(5) = gm_u32(sp + 60);
    NV_R(28, R(6) & 0xFFF0u);
    gm_set_u32(sp + 40, R(7));
    NV_R(26, R(28));
    NV_R(27, R(5) & 0xFFF0u);
    if (CR_BIT(ctx, 2)) {
        NV_R(24, 0);
        NV_R(23, 0);
    }
    if (CMPS(R(4), 0) != 0) {
        R(4) = gm_u32(R(3) + 940);
        R(3) = CHB_RO_6878;
        R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
        NV_R(25, ld16(base, (R(3) + R(4))));
    } else {
        NV_R(25, 0);
    }
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    R(3) = 0x80930000u;
    { uint32_t ea_ = (R(5) + 26760); FU(29) = ld64(base, ea_); }
    LFS(30, R(4) + 26756);
    NV_R(22, 0);
    { uint32_t ea_ = (R(3) + 26768); FU(31) = ld64(base, ea_); }
    NV_R(29, 0x80430000u);
    NV_R(30, 0x80960000u);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(3) = gm_u32(R(18) + 932);
        R(4) = R(22) & 0xFFFFu;
        if (CMPU(R(4), R(3)) >= 0) break;
        GM_LOOP();
        NV_R(21, 0);
        for (;;) {
            R(3) = gm_u32(R(18) + 928);
            R(4) = R(21) & 0xFFFFu;
            if (CMPU(R(4), R(3)) >= 0) break;
            GM_LOOP();
            R(0) = R(24) & 0xFFFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(29) - 25136);
                R(7) = R(25);
                R(4) = R(28) & 0xFFFFu;
                R(5) = R(27) & 0xFFFFu;
                R(6) = 0;
                BL(0x807E16E8u, hle_placeTile__8BgGmBaseFUsUsii);
                if (CMPS(R(20), 0) == 0) {
                    if (CMPS(R(19), 0) == 0) {
                        R(0) = gm_u32(R(18) + 940);
                        if (CMPU(R(0), 0x2u) != 0) {
                            R(0) = R(27) & 0xFFFFu;
                            R(3) = R(28) & 0xFFFFu;
                            R(0) = (uint32_t)-(int32_t)R(0);
                            gm_set_u32(sp + 36, R(3));
                            R(0) = R(0) ^ 0x80000000u;
                            R(3) = R(30) - 32604;
                            gm_set_u32(sp + 44, R(0));
                            R(5) = sp + 16;
                            { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
                            R(4) = 0;
                            { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
                            R(6) = 0;
                            FS(1, F(1) - F(29));
                            R(7) = 0;
                            FS(0, F(0) - F(31));
                            FS(1, F(30) + F(1));
                            FS(0, F(0) - F(30));
                            STFS(sp + 16, 1);
                            STFS(sp + 20, 0);
                            LFS(0, R(18) + AC_POS_Z);
                            STFS(sp + 24, 0);
                            BL(0x807E175Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                            NV_R(17, gm_u32(R(31) - 25248));
                            R(3) = sp + 8;
                            R(4) = sp + 16;
                            BL(0x807E176Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                            R(3) = R(17);
                            R(5) = sp + 8;
                            R(4) = 628;
                            R(6) = 0;
                            BL(0x807E1780u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                        }
                    } else {
                        R(0) = R(27) & 0xFFFFu;
                        R(3) = R(28) & 0xFFFFu;
                        R(0) = (uint32_t)-(int32_t)R(0);
                        gm_set_u32(sp + 36, R(3));
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(sp + 44, R(0));
                        { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
                        { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
                        FS(1, F(1) - F(29));
                        FS(0, F(0) - F(31));
                        FS(1, F(30) + F(1));
                        FS(0, F(30) + F(0));
                        STFS(sp + 16, 1);
                        STFS(sp + 20, 0);
                        LFS(0, R(18) + AC_POS_Z);
                        STFS(sp + 24, 0);
                        R(0) = gm_u32(R(18) + 940);
                        if (CMPU(R(0), 0x2u) != 0) {
                            R(3) = R(30) - 32604;
                            R(5) = sp + 16;
                            R(4) = 0;
                            R(6) = 0;
                            R(7) = 0;
                            BL(0x807E17E8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                        }
                    }
                }
            }
            R(0) = gm_u32(R(18) + 948);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(24) ^ 0x1u;
                NV_R(24, R(3) & 0xFFFFu);
            }
            NV_R(28, R(28) + 16);
            NV_R(21, R(21) + 1);
        }
        if (CMPS(R(0), 0) != 0) {
            NV_R(23, R(23) ^ 0x1u);
            NV_R(24, R(23));
        }
        NV_R(28, R(26));
        NV_R(27, R(27) + 16);
        NV_R(22, R(22) + 1);
    }
    R(11) = sp + 128;
}

/* 0x807E1870: not read further (by use): calls chb_playSound_15e0, Delete__7fBase_cFv; fields + 856, + 860, + 920, + 924, + 936, + 944, + 952 */
static void chb_e1870(GM_CTX) {
    I2_FN(0x807E1870u);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 936);
    R(4) = gm_u32(R(4) - 24456);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(5) = gm_u32(R(3) + 856);
    R(0) = gm_u32(R(4) + 0);
    R(6) = gm_u32(R(3) + 860);
    R(4) = gm_u32(R(4) + 4);
    NV_R(31, R(5) & R(0));
    NV_R(30, R(6) & R(4));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 920);
        R(4) = gm_u32(R(3) + 924);
        R(0) = R(31) ^R(0);
        R(4) = R(30) ^R(4);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = R(30) | R(31);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            R(5) = 0;
            BL(0x807E18E4u, hle_fn_2_73E30);
            R(0) = 1;
            st16(base, (R(29) + 952), R(0));
        } else {
            R(4) = 1;
            R(5) = 0;
            BL(0x807E18FCu, hle_fn_2_73E30);
            R(0) = 0;
            st16(base, (R(29) + 952), R(0));
        }
        R(0) = gm_u32(R(29) + 944);
        gm_set_u32(R(29) + 924, R(30));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        gm_set_u32(R(29) + 920, R(31));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(29);
        BL(0x807E1920u, hle_Delete__7fBase_cFv);
        return;
    }
    R(0) = gm_u32(R(3) + 920);
    R(4) = gm_u32(R(3) + 924);
    R(0) = R(31) ^R(0);
    R(4) = R(30) ^R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(30) | R(31);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 1;
            R(5) = 0;
            BL(0x807E1950u, hle_fn_2_73E30);
            R(0) = 1;
            st16(base, (R(29) + 952), R(0));
        } else {
            R(4) = 0;
            R(5) = 0;
            BL(0x807E1968u, hle_fn_2_73E30);
            R(0) = 0;
            st16(base, (R(29) + 952), R(0));
        }
        R(0) = gm_u32(R(29) + 944);
        gm_set_u32(R(29) + 924, R(30));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        gm_set_u32(R(29) + 920, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x807E198Cu, hle_Delete__7fBase_cFv);
        }
    }
}

/* 0x807E19B0: daChengeBlock_c::dtor (vtable 0x809580B4 + 0x48) */
static void chb_dtor(GM_CTX) {
    I2_FN(0x807E19B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807E19DCu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E19ECu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807E1A10: the profile's build (CHOROPOO_SHADOW): new daChoropooShadow_c, its constructor inlined (the vtable 0x809581C8) */
static void chs_build(GM_CTX) {
    I2_FN(0x807E1A10u);
    R(3) = 1416;
    BL(0x807E1A28u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E1A38u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = CHS_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807E1A4Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x807E1A5Cu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x807E1A80: daChoropooShadow_c::create (vtable 0x809581C8 + 0x8) */
static void chs_create(GM_CTX) {
    I2_FN(0x807E1A80u);
    NV_R(31, CHS_RO_6898);
    NV_R(30, R(3));
    BL(0x807E1AA4u, hle_fn_2_743D0);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    LFS(4, R(31) + 0);
    R(3) = 1;
    LFS(3, R(31) + 4);
    LFS(2, R(31) + 8);
    LFS(1, F_80);
    LFS(0, F_256);
    STFS(R(30) + AC_SCALE_X, 4);
    STFS(R(30) + AC_SCALE_Y, 4);
    STFS(R(30) + AC_SCALE_Z, 4);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 3);
    STFS(R(30) + 792, 2);
    STFS(R(30) + 796, 2);
    STFS(R(30) + 808, 1);
    STFS(R(30) + 812, 0);
}

/* 0x807E1B00: daChoropooShadow_c::preExecute (vtable 0x809581C8 + 0x24) */
static void chs_preExecute(GM_CTX) {
    I2_FN(0x807E1B00u);
    NV_R(31, R(3));
    BL(0x807E1B18u, beforeExecute__5dEn_cFv_80095240);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        R(4) = 2;
        BL(0x807E1B34u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x807E1B50: daChoropooShadow_c::execute (vtable 0x809581C8 + 0x20) */
static void chs_execute(GM_CTX) {
    I2_FN(0x807E1B50u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E1B6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807E1B80: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BD0, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void chs_createModel_1b80(GM_CTX) {
    I2_FN(0x807E1B80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, CHS_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807E1BBCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x807E1BD4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) + 44;
    BL(0x807E1BE4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807E1C04u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x807E1C0Cu, hle_sub_80064BD0);
    R(3) = R(30) + 1316;
    BL(0x807E1C14u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807E1C30: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void chs_calcModel_1c30(GM_CTX) {
    I2_FN(0x807E1C30u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 8;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 8, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 10, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 16;
    st16(base, sp + 12, R(0));
    BL(0x807E1C84u, hle_fn_80064AF0);
    LFS(3, sp + 24);
    R(3) = R(31) + 124;
    LFS(2, sp + 20);
    LFS(1, sp + 16);
    BL(0x807E1C98u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x807E1CA4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807E1CB0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x807E1CBCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x807E1CD0: daChoropooShadow_c::finalUpdate (vtable 0x809581C8 + 0x5C) */
static void chs_finalUpdate(GM_CTX) {
    hle_fn_2_74480(ctx, base); return;
}

/* 0x807E1CE0: daChoropooShadow_c::draw (vtable 0x809581C8 + 0x2C) */
static void chs_draw(GM_CTX) {
    I2_FN(0x807E1CE0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E1CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807E1D10: daChoropooShadow_c::initializeState_Wait (its StateID's, sinit) */
static void chs_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x807E1D20: daChoropooShadow_c::finalizeState_Wait (its StateID's, sinit) */
static void chs_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807E1D30: daChoropooShadow_c::executeState_Wait (its StateID's, sinit) */
static void chs_executeState_Wait(GM_CTX) {
    return;
}

/* 0x807E1D40: daChoropooShadow_c::dtor (vtable 0x809581C8 + 0x48) */
static void chs_dtor(GM_CTX) {
    I2_FN(0x807E1D40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1348;
        BL(0x807E1D70u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x807E1D7Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807E1D88u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E1D98u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807E1DC0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void chs_sinit(GM_CTX) {
    I2_FN(0x807E1DC0u);
    gptr sp = gm_frame_sp;
    R(7) = CHS_PROFILE;
    R(3) = R(7) + 704;
    R(6) = R(7) + 716;
    R(5) = R(7) + 728;
    R(4) = R(7) + 740;
    NV_R(29, 0x80990000u);
    NV_R(30, gm_u32(R(7) + 704));
    R(10) = gm_u32(R(7) + 716);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 32128;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 728);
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
    BL(0x807E1E44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 32128;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, CHS_DATA_8490);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_807E1ED0;
    R(9) = gm_u32(sp + 24);
    R(5) = CHS_BSS_7D70;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 32128, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807E1EB0u, __register_global_object_8076D820);
}

/* 0x807E2050: the profile's build (CHUKAN_POINT): new daChukanPoint_c, its constructor inlined (the vtable 0x80958520) */
static void ck_build(GM_CTX) {
    I2_FN(0x807E2050u);
    gptr sp = gm_frame_sp;
    R(3) = 1248;
    BL(0x807E2074u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807E2084u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = CK_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x807E2098u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x807E20A8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1072);
        R(3) = R(28);
        BL(0x807E20B4u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = CK_DATA_1528;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1128, R(30));
        R(3) = R(29) + 1144;
        gm_set_u32(R(29) + 1132, R(31));
        gm_set_u32(R(29) + 1136, R(30));
        gm_set_u32(R(29) + 1140, R(30));
        BL(0x807E20E0u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1132, R(3));
        R(3) = R(29) + 1192;
        gm_set_u32(R(29) + 1172, R(30));
        gm_set_u32(R(29) + 1176, R(30));
        gm_set_u32(R(29) + 1180, R(31));
        gm_set_u32(R(29) + 1184, R(30));
        gm_set_u32(R(29) + 1188, R(30));
        BL(0x807E2108u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1180, R(3));
        gm_set_u32(R(29) + 1220, R(30));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807E2140: daChukanPoint_c::create (vtable 0x80958520 + 0x8) */
static void ck_create(GM_CTX) {
    I2_FN(0x807E2140u);
    R(4) = 0x80430000u;
    NV_R(31, CK_RO_68A8);
    NV_R(30, R(3));
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 1;
        BL(0x807E2178u, hle_Delete__13dStageActor_cFUc);
        R(3) = 0;
        return;
    }
    BL(0x807E2184u, hle_fn_2_74AE0);
    LFS(0, R(31) + 48);
    R(4) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    R(3) = R(30) + 328;
    R(5) = R(31) + 0;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x807E21A4u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x807E21ACu, hle_ActivePhysics_AddToList);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(5, R(31) + 52);
    R(4) = -16384;
    LFS(4, R(31) + 56);
    R(0) = -1;
    LFS(3, R(31) + 60);
    R(3) = R(30);
    LFS(2, F_80);
    LFS(1, F_256);
    LFS(0, R(31) + 48);
    STFS(R(30) + 800, 5);
    STFS(R(30) + 804, 4);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 808, 2);
    STFS(R(30) + 812, 1);
    STFS(R(30) + 208, 5);
    STFS(R(30) + 212, 4);
    STFS(R(30) + 216, 5);
    st16(base, (R(30) + AC_ANGLE_Y), R(4));
    gm_set_u32(R(30) + 1236, R(0));
    STFS(R(30) + 1240, 0);
    BL(0x807E220Cu, hle_fn_2_74F70);
    LFS(2, R(31) + 64);
    R(4) = 0;
    LFS(0, R(30) + AC_POS_Y);
    LFS(1, R(30) + AC_POS_X);
    FS(2, F(2) + F(0));
    R(3) = gm_u8(R(30) + 911);
    BL(0x807E2228u, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 1) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CK_SID_SEAWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807E224Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CK_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807E226Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x807E2290: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1128, + 1176 (by use) */
static void ck_createModel_2290(GM_CTX) {
    I2_FN(0x807E2290u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, CK_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807E22D0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 36;
    R(3) = R(3) + 4;
    BL(0x807E22E8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) + 36;
    BL(0x807E22F8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 32;
    R(5) = R(29) + 976;
    R(6) = 551;
    R(7) = 1;
    R(8) = 0;
    BL(0x807E231Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x807E2324u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 48;
    BL(0x807E2330u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(29) + 1072;
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 28, R(31));
    R(6) = R(29) + 976;
    R(7) = 0;
    BL(0x807E2350u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 36;
    BL(0x807E235Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1128, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1132;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(31));
    BL(0x807E2384u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1128);
    R(3) = R(29) + 1132;
    gm_set_u32(sp + 40, R(0));
    R(4) = R(29) + 1008;
    R(5) = sp + 40;
    R(6) = 0;
    R(7) = 1;
    BL(0x807E23A4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 48;
    BL(0x807E23B0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1176, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1180;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x807E23D8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1176);
    R(3) = R(29) + 1180;
    gm_set_u32(sp + 36, R(0));
    R(4) = R(29) + 1008;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 0;
    BL(0x807E23F8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(29) + 976;
    BL(0x807E2400u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807E2420: daChukanPoint_c::execute (vtable 0x80958520 + 0x20) */
static void ck_execute(GM_CTX) {
    I2_FN(0x807E2420u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 909);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        BL(0x807E2448u, hle_fn_2_74F20);
    }
    R(3) = R(31);
    BL(0x807E2450u, hle_fn_2_74E70);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E2464u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807E246Cu, hle_fn_2_74D30);
    R(3) = R(31);
    R(4) = 0;
    BL(0x807E2478u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807E2490: daChukanPoint_c::draw (vtable 0x80958520 + 0x2C) */
static void ck_draw(GM_CTX) {
    I2_FN(0x807E2490u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E24ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807E24C0: daChukanPoint_c::deleteReady (vtable 0x80958520 + 0x38) */
static void ck_deleteReady(GM_CTX) {
    return;
}

/* 0x807E24D0: daChukanPoint_c::doDelete (vtable 0x80958520 + 0x14) */
static void ck_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807E24E0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ck_calcModel_24e0(GM_CTX) {
    I2_FN(0x807E24E0u);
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
    BL(0x807E2534u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807E2548u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807E255Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807E2570u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807E2584u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807E2590u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807E259Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x807E25A8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x807E25B0u, hle_fn_2_74E20);
}

/* 0x807E25D0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ck_e25d0(GM_CTX) {
    I2_FN(0x807E25D0u);
    gptr sp = gm_frame_sp;
    R(4) = 4;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x807E25F4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1224;
    BL(0x807E2600u, hle_fn_8016F130);
}

/* 0x807E2620: not read further (by use): calls ck_e2680 */
static void ck_e2620(GM_CTX) {
    I2_FN(0x807E2620u);
    NV_R(31, CK_RO_68A8);
    NV_R(30, R(3));
    BL(0x807E2644u, hle_fn_2_74ED0);
    LFS(0, R(31) + 68);
    LFS(2, R(31) + 48);
    FS(1, F(0) * F(1));
    LFS(0, R(31) + 72);
    FS(1, F(2) + F(1));
    STFS(R(30) + 1240, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + 1240, 0);
    }
}

/* 0x807E2680: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void ck_e2680(GM_CTX) {
    I2_FN(0x807E2680u);
    R(3) = 121;
    R(4) = 0;
    BL(0x807E2698u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80930000u;
        LFS(1, F_0_68DC);
    } else {
        LFS(0, R(3) + 916);
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(1) = frsp(F(0));
    }
}

/* 0x807E26D0: not read further (by use): calls ScoreSet__11dScoreMng_cFP8dActor_cUliff; fields + 909, + 1236 */
static void ck_e26d0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1236);
    R(4) = R(3);
    if (CMPS(R(0), 0) <= 0) return;
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1236, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(6) = gm_u8(R(4) + 909);
    R(3) = 0x80430000u;
    R(7) = 0x80930000u;
    R(5) = 0x80930000u;
    LFS(2, F_32_68F8);
    R(6) = (int8_t)R(6);
    R(3) = gm_u32(R(3) - 24496);
    R(5) = 5;
    LFS(1, F_16_68F4);
    ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0(ctx, base); return;
}

/* 0x807E2714: (empty; no StateID or vtable here refers to it) (by use) */
static void ck_noop_e2714(GM_CTX) {
    return;
}

/* 0x807E2720: probably an animation bound (bind / bindAnim); calls fn_8008F000, fn_8008F070, RestoreObjectState_800B0FD0, getPlayer__9daPyMng_cFi, StoreObjectState_800B1100, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf ..; fields + 4, + 172, + 176, + 909 (by use) */
static void ck_setAnim_2720(GM_CTX) {
    I2_FN(0x807E2720u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = -1;
    NV_R(30, R(3));
    gm_set_u8(R(3) + 909, (uint8_t)R(0));
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(4) = gm_u32(R(4) - 24120);
    R(3) = gm_u32(INFO_P);
    NV_R(31, gm_u8(R(4) + 4622));
    NV_R(29, R(3) + 8);
    R(5) = gm_u8(R(4) + 4620);
    R(6) = gm_u8(R(4) + 4621);
    R(3) = R(29);
    R(4) = R(0) & 0x1u;
    BL(0x807E277Cu, fn_8008F000);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + FB_PARAM);
        R(3) = R(29);
        R(4) = R(0) & 0x1u;
        BL(0x807E2794u, fn_8008F070);
        gm_set_u8(R(30) + 909, (uint8_t)R(3));
    } else {
        R(3) = 0x80430000u;
        LFS(1, R(30) + AC_POS_X);
        R(3) = gm_u32(R(3) - 24784);
        R(4) = R(31);
        LFS(2, R(30) + AC_POS_Y);
        BL(0x807E27B4u, RestoreObjectState_800B0FD0);
        R(0) = R(3) - 1;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x4u) < 0) {
            gm_set_u8(R(30) + 909, (uint8_t)R(0));
        }
    }
    R(0) = gm_u8(R(30) + 909);
    R(3) = 0x80930000u;
    LFS(31, F_0_68DC);
    if (CMPU(R(0), 0x3u) <= 0) {
        R(3) = (int8_t)R(0);
        BL(0x807E27E4u, hle_getPlayer__9daPyMng_cFi);
        R(3) = gm_u32(R(3) + 5332);
        R(5) = 0x43300000u;
        R(6) = 0x80930000u;
        gm_set_u32(sp + 8, R(5));
        R(3) = R(3) + 1;
        R(0) = gm_u8(R(30) + 909);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(3));
        R(3) = (int8_t)R(0);
        { uint32_t ea_ = (R(6) + 26880); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        R(0) = R(3) + 1;
        R(4) = 0x80430000u;
        LFS(1, R(30) + AC_POS_X);
        FS(31, F(0) - F(2));
        R(3) = gm_u32(D_80429F30);
        LFS(2, R(30) + AC_POS_Y);
        R(4) = R(31);
        R(5) = R(0) & 0xFFFFu;
        BL(0x807E2834u, StoreObjectState_800B1100);
    }
    R(4) = 0x80930000u;
    R(3) = R(30) + 1008;
    LFS(1, F_0_68DC);
    R(4) = R(30) + 1132;
    BL(0x807E2848u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(31);
    R(3) = R(30) + 1132;
    R(4) = 0;
    BL(0x807E2858u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x807E2880: not read further (by use): no calls; fields + 916 */
static void ck_e2880(GM_CTX) {
    I2_FN(0x807E2880u);
    NV_R(31, CK_BSS_7DB0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807E28B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 144;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E28C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 208;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E28F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 80;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E290Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807E2930: not read further (by use): calls getPlayer__9daPyMng_cFi, setFrameForEntry__Q23m3d11anmTexPat_cFfi, fn_80060090, testFlag__10daPlBase_cFi, StoreObjectState_800B1100, fn_8008EF30; fields + 4, + 172, + 176 */
static void ck_e2930(GM_CTX) {
    I2_FN(0x807E2930u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E2960u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, gm_u8(R(3) + 0));
    NV_R(30, (int8_t)R(30));
    CR0(ctx, R(30));
    if (CR_BIT(ctx, 0)) {
        return;
    }
    R(0) = 30;
    gm_set_u32(R(29) + 1236, R(0));
    R(3) = R(30);
    BL(0x807E297Cu, hle_getPlayer__9daPyMng_cFi);
    R(5) = gm_u32(R(3) + 5332);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    R(4) = 0x80930000u;
    R(0) = R(5) + 1;
    { uint32_t ea_ = (R(4) + 26880); FU(1) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    R(3) = R(29) + 1132;
    R(4) = 0;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x807E29B0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    NV_R(31, R(3) + 8);
    BL(0x807E29C0u, hle_fn_80060090);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 182;
        BL(0x807E29D0u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 28, (uint8_t)R(0));
        }
    }
    R(3) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(SCSTAGE_P);
    R(0) = R(30) + 1;
    R(3) = gm_u32(D_80429F30);
    R(5) = R(0) & 0xFFFFu;
    R(4) = gm_u8(R(4) + 4622);
    LFS(1, R(29) + AC_POS_X);
    LFS(2, R(29) + AC_POS_Y);
    BL(0x807E2A08u, StoreObjectState_800B1100);
    R(0) = gm_u32(R(29) + FB_PARAM);
    R(3) = R(31);
    R(6) = R(30);
    R(4) = R(0) & 0x1u;
    R(5) = rotl32(R(0), 16) & 0xFFu;
    R(7) = rotl32(R(0), 28) & 0x1u;
    BL(0x807E2A24u, fn_8008EF30);
}

/* 0x807E2A40: probably an effect created; calls testFlag__10daPlBase_cFi, ck_e2cb0, getPlayerRideOn__9daYoshi_cCFv, getPlayer__9daPyMng_cFi, fn_800D8B00, ck_e2930 ..; fields + 4 (by use) */
static void ck_effect_2a40(GM_CTX) {
    I2_FN(0x807E2A40u);
    NV_R(31, gm_u32(R(4) + 4));
    R(4) = gm_u8(R(31) + 908);
    R(0) = R(4) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) > 0) {
        return;
    }
    NV_R(30, gm_u32(R(3) + 4));
    NV_R(29, 1);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E2A8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = CK_SID_SWING;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E2AA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E2AC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = CK_SID_SEASWING;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E2AE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E2B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(29, gm_u8(R(3) + 0));
    R(0) = (int8_t)R(29);
    if (CMPS(R(0), -1) == 0) {
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E2B34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E2B50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        return;
    }
    R(0) = gm_u8(R(31) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(31);
        R(4) = 69;
        BL(0x807E2B78u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        R(3) = R(30);
        R(4) = R(31);
        BL(0x807E2B8Cu, hle_fn_2_75500);
    } else {
        if (CMPU(R(0), 0x2u) == 0) {
            R(3) = R(31);
            BL(0x807E2BA0u, hle_getPlayerRideOn__9daYoshi_cCFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 224);
                ctx->ctr = R(12);
                { ctx->lr = 0x807E2BB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    return;
                }
            }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E2BD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u8(R(3) + 0);
            if (CMPU(R(3), 0x4u) < 0) {
                BL(0x807E2BE4u, hle_getPlayer__9daPyMng_cFi);
                R(4) = R(3);
                R(3) = R(30);
                BL(0x807E2BF0u, hle_fn_2_75500);
            }
        }
    }
    if (CMPU(R(29), 0x3u) <= 0) {
        R(3) = 0x80430000u;
        R(4) = (int8_t)R(29);
        R(3) = gm_u32(R(3) - 24568);
        R(5) = 6;
        R(6) = 2;
        R(7) = 0;
        R(8) = 0;
        BL(0x807E2C18u, fn_800D8B00);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x807E2C24u, hle_fn_2_75180);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1052);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E2C38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u8(R(30) + 909, (uint8_t)R(29));
    R(3) = CK_DATA_8764;
    R(5) = R(30) + 1224;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x807E2C58u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = 0x80430000u;
    R(4) = 172;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x807E2C6Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = 0x80430000u;
    R(0) = 1;
    R(5) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(30);
    R(4) = R(31);
    R(5) = R(5) + 0x90000u;
    gm_set_u8(R(5) + 292, (uint8_t)R(0));
    BL(0x807E2C8Cu, hle_fn_2_750D0);
}

/* 0x807E2CB0: not read further (by use): calls dAcPy_c__ChangePowerupWithAnimation, fn_801474D0, fn_800D8D30 */
static void ck_e2cb0(GM_CTX) {
    I2_FN(0x807E2CB0u);
    NV_R(31, R(4));
    R(0) = gm_u32(R(4) + 4240);
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x807E2CDCu, hle_dAcPy_c__ChangePowerupWithAnimation);
        R(3) = R(31);
        BL(0x807E2CE4u, fn_801474D0);
        R(12) = gm_u32(R(31) + 96);
        R(4) = 0x80430000u;
        R(3) = R(31);
        NV_R(31, gm_u32(QUAKE_P));
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x807E2D00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(3);
        R(3) = R(31);
        R(0) = gm_u8(R(4) + 0);
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        R(4) = (int8_t)R(0);
        BL(0x807E2D20u, fn_800D8D30);
    }
}

/* 0x807E2D40: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf (by use) */
static void ck_setAnim_2d40(GM_CTX) {
    I2_FN(0x807E2D40u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1004;
    BL(0x807E2D6Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1072;
    R(4) = R(30) + 1008;
    R(5) = sp + 8;
    BL(0x807E2D84u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1008;
    R(4) = R(30) + 1072;
    BL(0x807E2D94u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x807E2DB0: probably an animation bound (bind / bindAnim); calls GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf (by use) */
static void ck_setAnim_2db0(GM_CTX) {
    I2_FN(0x807E2DB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1004;
    BL(0x807E2DD4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1176, R(3));
    R(7) = R(31);
    R(4) = R(30) + 1008;
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1180;
    R(6) = 0;
    BL(0x807E2DF4u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80930000u;
    R(3) = R(30) + 1008;
    LFS(1, F_0_68DC);
    R(4) = R(30) + 1180;
    BL(0x807E2E08u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x807E2E20: daChukanPoint_c::initializeState_Wait (its StateID's, sinit) */
static void ck_initializeState_Wait(GM_CTX) {
    I2_FN(0x807E2E20u);
    gptr sp = gm_frame_sp;
    R(4) = 8;
    R(5) = 0;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    R(4) = 0x80930000u;
    { uint32_t ea_ = (R(4) + 26880); FU(1) = ld64(base, ea_); }
    NV_R(31, 0x80960000u);
    R(4) = R(31) - 31496;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    NV_R(30, R(3));
    FS(1, F(0) - F(1));
    BL(0x807E2E6Cu, hle_fn_2_75590);
    R(3) = R(30);
    R(4) = R(31) - 31496;
    R(5) = 0;
    BL(0x807E2E7Cu, hle_fn_2_75600);
}

/* 0x807E2EA0: daChukanPoint_c::finalizeState_Wait (its StateID's, sinit) */
static void ck_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807E2EB0: daChukanPoint_c::executeState_Wait (its StateID's, sinit) */
static void ck_executeState_Wait(GM_CTX) {
    I2_FN(0x807E2EB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1072;
    BL(0x807E2ECCu, hle_getUpdateRate__Q23m3d6banm_cFv);
    STFS(sp + 8, 1);
    R(3) = 0x80930000u;
    LFS(2, F_0_5);
    R(3) = sp + 8;
    LFS(1, R(31) + 1240);
    BL(0x807E2EE4u, fn_8015F470);
    LFS(1, sp + 8);
    R(3) = R(31) + 1072;
    BL(0x807E2EF0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, sp + 8);
    R(3) = R(31) + 1180;
    R(4) = 0;
    BL(0x807E2F00u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E2F14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1180);
    R(3) = R(31) + 1180;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E2F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807E2F40: daChukanPoint_c::initializeState_Swing (its StateID's, sinit) */
static void ck_initializeState_Swing(GM_CTX) {
    I2_FN(0x807E2F40u);
    gptr sp = gm_frame_sp;
    R(4) = 4;
    R(5) = 1;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    R(4) = 0x80930000u;
    { uint32_t ea_ = (R(4) + 26880); FU(1) = ld64(base, ea_); }
    NV_R(31, 0x80960000u);
    R(4) = R(31) - 31488;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    NV_R(30, R(3));
    FS(1, F(0) - F(1));
    BL(0x807E2F8Cu, hle_fn_2_75590);
    R(3) = R(30);
    R(4) = R(31) - 31488;
    R(5) = 1;
    BL(0x807E2F9Cu, hle_fn_2_75600);
    NV_R(31, 0x80930000u);
    R(3) = R(30) + 1072;
    LFS(1, F_1_68D8);
    BL(0x807E2FACu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 26840);
    R(3) = R(30) + 1180;
    R(4) = 0;
    BL(0x807E2FBCu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x807E2FE0: daChukanPoint_c::finalizeState_Swing (its StateID's, sinit) */
static void ck_finalizeState_Swing(GM_CTX) {
    return;
}

/* 0x807E2FF0: daChukanPoint_c::executeState_Swing (its StateID's, sinit) */
static void ck_executeState_Swing(GM_CTX) {
    I2_FN(0x807E2FF0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x807E3014u, hle_removeFromList__13ActivePhysicsFv);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E3028u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1180);
    R(3) = R(31) + 1180;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E303Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1072;
    BL(0x807E3044u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = 0x80930000u;
    LFS(0, F_60);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(31) + 1072;
        BL(0x807E305Cu, hle_getUpdateRate__Q23m3d6banm_cFv);
        LFS(31, R(31) + 1240);
        R(3) = R(31) + 1072;
        FU(1) = FU(31);
        BL(0x807E306Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        FU(1) = FU(31);
        R(3) = R(31) + 1180;
        R(4) = 0;
        BL(0x807E307Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    }
    R(3) = R(31) + 1072;
    BL(0x807E3084u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 328;
        R(4) = 1;
        BL(0x807E3098u, fn_8008C4B0);
        R(0) = R(3) & 0xFFFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CK_SID_WAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807E30BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E30D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807E30F0: daChukanPoint_c::initializeState_SeaWait (its StateID's, sinit) */
static void ck_initializeState_SeaWait(GM_CTX) {
    I2_FN(0x807E30F0u);
    gptr sp = gm_frame_sp;
    R(4) = 30;
    R(5) = 0;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    R(4) = 0x80930000u;
    { uint32_t ea_ = (R(4) + 26880); FU(1) = ld64(base, ea_); }
    NV_R(31, 0x80960000u);
    R(4) = R(31) - 31480;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    NV_R(30, R(3));
    FS(1, F(0) - F(1));
    BL(0x807E313Cu, hle_fn_2_75590);
    R(3) = R(30);
    R(4) = R(31) - 31480;
    R(5) = 0;
    BL(0x807E314Cu, hle_fn_2_75600);
}

/* 0x807E3170: daChukanPoint_c::finalizeState_SeaWait (its StateID's, sinit) */
static void ck_finalizeState_SeaWait(GM_CTX) {
    return;
}

/* 0x807E3180: daChukanPoint_c::executeState_SeaWait (its StateID's, sinit) */
static void ck_executeState_SeaWait(GM_CTX) {
    I2_FN(0x807E3180u);
    NV_R(31, R(3));
    LFS(1, R(3) + 1240);
    R(3) = R(3) + 1072;
    BL(0x807E31A0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 1240);
    R(3) = R(31) + 1180;
    R(4) = 0;
    BL(0x807E31B0u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E31C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1180);
    R(3) = R(31) + 1180;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E31D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807E31F0: daChukanPoint_c::initializeState_SeaSwing (its StateID's, sinit) */
static void ck_initializeState_SeaSwing(GM_CTX) {
    I2_FN(0x807E31F0u);
    gptr sp = gm_frame_sp;
    R(4) = 4;
    R(5) = 0x80930000u;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) + 26880); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(4));
    R(4) = CK_DATA_8514;
    R(5) = 1;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    NV_R(30, R(3));
    BL(0x807E323Cu, hle_fn_2_75590);
    R(3) = R(30);
    R(4) = CK_DATA_8500;
    R(5) = 1;
    BL(0x807E3250u, hle_fn_2_75600);
    NV_R(31, 0x80930000u);
    R(3) = R(30) + 1072;
    LFS(1, F_1_68D8);
    BL(0x807E3260u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 26840);
    R(3) = R(30) + 1180;
    R(4) = 0;
    BL(0x807E3270u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x807E3290: daChukanPoint_c::finalizeState_SeaSwing (its StateID's, sinit) */
static void ck_finalizeState_SeaSwing(GM_CTX) {
    return;
}

/* 0x807E32A0: daChukanPoint_c::executeState_SeaSwing (its StateID's, sinit) */
static void ck_executeState_SeaSwing(GM_CTX) {
    I2_FN(0x807E32A0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x807E32BCu, hle_removeFromList__13ActivePhysicsFv);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E32D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1180);
    R(3) = R(31) + 1180;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807E32E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1072;
    BL(0x807E32ECu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 328;
        R(4) = 1;
        BL(0x807E3300u, fn_8008C4B0);
        R(0) = R(3) & 0xFFFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CK_SID_SEAWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807E3324u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x807E3338u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807E3350: daChukanPoint_c::dtor (vtable 0x80958520 + 0x48) */
static void ck_dtor(GM_CTX) {
    I2_FN(0x807E3350u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1180;
        BL(0x807E3380u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1132;
        R(4) = -1;
        BL(0x807E338Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807E339Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x807E33A8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x807E33B4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807E33C0u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807E33D0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807E33F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ck_sinit(GM_CTX) {
    I2_FN(0x807E33F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, CK_PROFILE);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(R(29) + 336));
    R(6) = R(29) + 348;
    R(5) = R(29) + 360;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, CK_BSS_7DB0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 480;
    R(10) = gm_u32(R(29) + 348);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 360);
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
    BL(0x807E3474u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, CK_DATA_8730);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x807E0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 14128;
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
    BL(0x807E34DCu, __register_global_object_8076D820);
    R(3) = R(29) + 372;
    R(6) = R(29) + 384;
    R(5) = R(29) + 396;
    NV_R(27, gm_u32(R(29) + 372));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 512;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 384);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 396);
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
    BL(0x807E353Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 14128;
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
    BL(0x807E3598u, __register_global_object_8076D820);
    R(3) = R(29) + 408;
    R(6) = R(29) + 420;
    R(5) = R(29) + 432;
    NV_R(27, gm_u32(R(29) + 408));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 544;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 420);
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
    BL(0x807E35F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 14128;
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
    BL(0x807E3654u, __register_global_object_8076D820);
    R(3) = R(29) + 444;
    R(6) = R(29) + 456;
    R(5) = R(29) + 468;
    NV_R(27, gm_u32(R(29) + 444));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 580;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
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
    BL(0x807E36B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 14128;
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
    BL(0x807E3710u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o3_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj03) */
GM_HLE_INT (fn_2_68360, A(0), WB_SIZE) { wb_build(GM_PASS); }
GM_HLE_INT (fn_2_683B0, A(0), WB_SIZE) { wb_create(GM_PASS); }
GM_HLE_INT (fn_2_683D0, A(0), WB_SIZE) { wb_execute(GM_PASS); }
GM_HLE_INT (fn_2_68440, A(0), WB_SIZE) { wb_draw(GM_PASS); }
GM_HLE_INT (fn_2_68450, A(0), WB_SIZE) { wb_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_68460, A(0), WB_SIZE) { wb_dtor(GM_PASS); }
GM_HLE_INT (fn_2_684C0, A(0), CG_SIZE) { cg_build(GM_PASS); }
GM_HLE_VOID(fn_2_68550, A(0), CG_SIZE) { cg_createModel_5d00(GM_PASS); }
GM_HLE_INT (fn_2_68600, A(0), CG_SIZE) { cg_draw(GM_PASS); }
GM_HLE_INT (fn_2_68680, A(0), CG_SIZE) { cg_d5e30(GM_PASS); }
GM_HLE_INT (fn_2_68720, A(0), CG_SIZE) { cg_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_687C0, A(0), CG_SIZE) { cg_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_68B60, A(0), CG_SIZE) { cg_d6310(GM_PASS); }
GM_HLE_INT (fn_2_68B80, A(0), CG_SIZE) { cg_d6330(GM_PASS); }
GM_HLE_VOID(fn_2_68BC0, A(0), CG_SIZE) { cg_d6370(GM_PASS); }
GM_HLE_VOID(fn_2_68BE0, A(0), CG_SIZE) { cg_d6390(GM_PASS); }
GM_HLE_VOID(fn_2_68C00, A(0), CG_SIZE) { cg_d63b0(GM_PASS); }
GM_HLE_VOID(fn_2_68C20, A(0), CG_SIZE) { cg_d63d0(GM_PASS); }
GM_HLE_INT (fn_2_68C40, A(0), CP_SIZE) { cp_build(GM_PASS); }
GM_HLE_INT (fn_2_68DE0, A(0), CP_SIZE) { cp_stateIf6128_dtor(GM_PASS); }
GM_HLE_INT (fn_2_68E40, A(0), CP_SIZE) { cp_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_68E80, A(0), CP_SIZE) { cp_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_68EC0, A(0), CP_SIZE) { cp_stateMgr_dtor_6670(GM_PASS); }
GM_HLE_INT (fn_2_68F20, A(0), CP_SIZE) { cp_stateMgr_dtor_66d0(GM_PASS); }
GM_HLE_INT (fn_2_68F90, A(0), CP_SIZE) { cp_stateMgr_dtor_6740(GM_PASS); }
GM_HLE_INT (fn_2_69020, A(0), CP_SIZE) { cp_stateMgr_dtor_67d0(GM_PASS); }
GM_HLE_INT (fn_2_690B0, A(0), CP_SIZE) { cp_d6860(GM_PASS); }
GM_HLE_INT (fn_2_69110, A(0), CP_SIZE) { cp_d68c0(GM_PASS); }
GM_HLE_INT (fn_2_69190, A(0), CP_SIZE) { cp_d6940(GM_PASS); }
GM_HLE_VOID(fn_2_69290, A(0), CP_SIZE) { cp_d6a40(GM_PASS); }
GM_HLE_VOID(fn_2_692B0, A(0), CP_SIZE) { cp_d6a60(GM_PASS); }
GM_HLE_VOID(fn_2_692D0, A(0), CP_SIZE) { cp_d6a80(GM_PASS); }
GM_HLE_VOID(fn_2_69340, A(0), CP_SIZE) { cp_d6af0(GM_PASS); }
GM_HLE_VOID(fn_2_693A0, A(0), CP_SIZE) { cp_d6b50(GM_PASS); }
GM_HLE_VOID(fn_2_69410, A(0), CP_SIZE) { cp_d6bc0(GM_PASS); }
GM_HLE_VOID(fn_2_69440, A(0), CP_SIZE) { cp_d6bf0(GM_PASS); }
GM_HLE_VOID(fn_2_697E0, A(0), CP_SIZE) { cp_effect_6f90(GM_PASS); }
GM_HLE_INT (fn_2_699E0, A(0), CP_SIZE) { cp_create(GM_PASS); }
GM_HLE_VOID(fn_2_69B20, A(0), CP_SIZE) { cp_d72d0(GM_PASS); }
GM_HLE_INT (fn_2_69B40, A(0), CP_SIZE) { cp_execute(GM_PASS); }
GM_HLE_VOID(fn_2_69C30, A(0), CP_SIZE) { cp_d73e0(GM_PASS); }
GM_HLE_VOID(fn_2_69C50, A(0), CP_SIZE) { cp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_69CA0, A(0), CP_SIZE) { cp_d7450(GM_PASS); }
GM_HLE_VOID(fn_2_69DB0, A(0), CP_SIZE) { cp_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_69DD0, A(0), CP_SIZE) { cp_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_69DE0, A(0), CP_SIZE) { cp_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_69E08, A(0), CP_SIZE) { cp_noop_d75b8(GM_PASS); }
GM_HLE_VOID(fn_2_69E10, A(0), CP_SIZE) { cp_initializeState_PilderOn(GM_PASS); }
GM_HLE_VOID(fn_2_69E40, A(0), CP_SIZE) { cp_finalizeState_PilderOn(GM_PASS); }
GM_HLE_VOID(fn_2_69E50, A(0), CP_SIZE) { cp_executeState_PilderOn(GM_PASS); }
GM_HLE_VOID(fn_2_69ED0, A(0), CP_SIZE) { cp_initializeState_CanstWait(GM_PASS); }
GM_HLE_VOID(fn_2_69EE0, A(0), CP_SIZE) { cp_finalizeState_CanstWait(GM_PASS); }
GM_HLE_VOID(fn_2_69EF0, A(0), CP_SIZE) { cp_executeState_CanstWait(GM_PASS); }
GM_HLE_VOID(fn_2_69F1C, A(0), CP_SIZE) { cp_noop_d76cc(GM_PASS); }
GM_HLE_VOID(fn_2_69F20, A(0), CP_SIZE) { cp_initializeState_CannonSet(GM_PASS); }
GM_HLE_VOID(fn_2_69F80, A(0), CP_SIZE) { cp_finalizeState_CannonSet(GM_PASS); }
GM_HLE_VOID(fn_2_69F90, A(0), CP_SIZE) { cp_executeState_CannonSet(GM_PASS); }
GM_HLE_VOID(fn_2_6A050, A(0), CP_SIZE) { cp_initializeState_WaitShoot3(GM_PASS); }
GM_HLE_VOID(fn_2_6A060, A(0), CP_SIZE) { cp_finalizeState_WaitShoot3(GM_PASS); }
GM_HLE_VOID(fn_2_6A070, A(0), CP_SIZE) { cp_executeState_WaitShoot3(GM_PASS); }
GM_HLE_VOID(fn_2_6A09C, A(0), CP_SIZE) { cp_noop_d784c(GM_PASS); }
GM_HLE_VOID(fn_2_6A0A0, A(0), CP_SIZE) { cp_initializeState_WaitShoot2(GM_PASS); }
GM_HLE_VOID(fn_2_6A0B0, A(0), CP_SIZE) { cp_finalizeState_WaitShoot2(GM_PASS); }
GM_HLE_VOID(fn_2_6A0C0, A(0), CP_SIZE) { cp_executeState_WaitShoot2(GM_PASS); }
GM_HLE_VOID(fn_2_6A104, A(0), CP_SIZE) { cp_noop_d78b4(GM_PASS); }
GM_HLE_VOID(fn_2_6A110, A(0), CP_SIZE) { cp_initializeState_WaitShoot(GM_PASS); }
GM_HLE_VOID(fn_2_6A120, A(0), CP_SIZE) { cp_finalizeState_WaitShoot(GM_PASS); }
GM_HLE_VOID(fn_2_6A130, A(0), CP_SIZE) { cp_executeState_WaitShoot(GM_PASS); }
GM_HLE_VOID(fn_2_6A174, A(0), CP_SIZE) { cp_noop_d7924(GM_PASS); }
GM_HLE_VOID(fn_2_6A180, A(0), CP_SIZE) { cp_initializeState_Return(GM_PASS); }
GM_HLE_VOID(fn_2_6A190, A(0), CP_SIZE) { cp_finalizeState_Return(GM_PASS); }
GM_HLE_VOID(fn_2_6A1A0, A(0), CP_SIZE) { cp_executeState_Return(GM_PASS); }
GM_HLE_INT (fn_2_6A220, A(0), CP_SIZE) { cp_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_6A330, A(0), CP_SIZE) { cp_thunk_d7ae0(GM_PASS); }
GM_HLE_VOID(fn_2_6A340, A(0), CP_SIZE) { cp_thunk_d7af0(GM_PASS); }
GM_HLE_INT (fn_2_6A350, A(0), CP_SIZE) { cp_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_6A3B0, A(0), CP_SIZE) { cp_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_6A3C0, A(0), CP_SIZE) { cp_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_6A3E0, A(0), CP_SIZE) { cp_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_6A400, A(0), CP_SIZE) { cp_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_6A420, A(0), CP_SIZE) { cp_d7bd0(GM_PASS); }
GM_HLE_VOID(fn_2_6A440, A(0), CP_SIZE) { cp_d7bf0(GM_PASS); }
GM_HLE_VOID(fn_2_6A4B0, A(0), CP_SIZE) { cp_d7c60(GM_PASS); }
GM_HLE_VOID(fn_2_6A4D0, A(0), CP_SIZE) { cp_d7c80(GM_PASS); }
GM_HLE_VOID(fn_2_6A4F0, A(0), CP_SIZE) { cp_d7ca0(GM_PASS); }
GM_HLE_INT (fn_2_6A550, A(0), CP_SIZE) { cp_d7d00(GM_PASS); }
GM_HLE_VOID(fn_2_6A570, A(0), CP_SIZE) { cp_d7d20(GM_PASS); }
GM_HLE_VOID(fn_2_6A590, A(0), CP_SIZE) { cp_d7d40(GM_PASS); }
GM_HLE_VOID(fn_2_6A5B0, A(0), CP_SIZE) { cp_d7d60(GM_PASS); }
GM_HLE_VOID(fn_2_6A5D0, A(0), CP_SIZE) { cp_d7d80(GM_PASS); }
GM_HLE_VOID(fn_2_6A5E0, A(0), CP_SIZE) { cp_d7d90(GM_PASS); }
GM_HLE_VOID(fn_2_6A5F0, A(0), CP_SIZE) { cp_d7da0(GM_PASS); }
GM_HLE_VOID(fn_2_6A600, A(0), CP_SIZE) { cp_d7db0(GM_PASS); }
GM_HLE_VOID(fn_2_6A610, A(0), CP_SIZE) { cp_d7dc0(GM_PASS); }
GM_HLE_VOID(fn_2_6A620, A(0), CP_SIZE) { cp_d7dd0(GM_PASS); }
GM_HLE_VOID(fn_2_6A630, A(0), CP_SIZE) { cp_d7de0(GM_PASS); }
GM_HLE_VOID(fn_2_6A640, A(0), CP_SIZE) { cp_d7df0(GM_PASS); }
GM_HLE_VOID(fn_2_6A650, A(0), CP_SIZE) { cp_d7e00(GM_PASS); }
GM_HLE_VOID(fn_2_6A660, A(0), CP_SIZE) { cp_d7e10(GM_PASS); }
GM_HLE_VOID(fn_2_6A700, A(0), CP_SIZE) { cp_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_6AE90, A(0), CBD_SIZE) { cbd_build(GM_PASS); }
GM_HLE_INT (fn_2_6AEC0, A(0), CBD_SIZE) { cbd_d8670(GM_PASS); }
GM_HLE_INT (fn_2_6AED0, A(0), CBD_SIZE) { cbd_d8680(GM_PASS); }
GM_HLE_INT (fn_2_6AEE0, A(0), CBD_SIZE) { cbd_d8690(GM_PASS); }
GM_HLE_INT (fn_2_6AEF0, A(0), CBD_SIZE) { cbd_ctor(GM_PASS); }
GM_HLE_INT (fn_2_6AF50, A(0), CBD_SIZE) { cbd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_6AFD0, A(0), CBD_SIZE) { cbd_create(GM_PASS); }
GM_HLE_VOID(fn_2_6B050, A(0), CBD_SIZE) { cbd_createModel_8800(GM_PASS); }
GM_HLE_INT (fn_2_6B130, A(0), CBD_SIZE) { cbd_d88e0(GM_PASS); }
GM_HLE_INT (fn_2_6B230, A(0), CBD_SIZE) { cbd_execute(GM_PASS); }
GM_HLE_VOID(fn_2_6B290, A(0), CBD_SIZE) { cbd_calcModel_8a40(GM_PASS); }
GM_HLE_INT (fn_2_6B2F0, A(0), CBD_SIZE) { cbd_draw(GM_PASS); }
GM_HLE_INT (fn_2_6B320, A(0), CBD_SIZE) { cbd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_6B350, A(0), CBD_SIZE) { cbd_d8b00(GM_PASS); }
GM_HLE_VOID(fn_2_6B360, A(0), CBD_SIZE) { cbd_noop_d8b10(GM_PASS); }
GM_HLE_VOID(fn_2_6B370, A(0), CBD_SIZE) { cbd_noop_d8b20(GM_PASS); }
GM_HLE_VOID(fn_2_6B380, A(0), CBD_SIZE) { cbd_noop_d8b30(GM_PASS); }
GM_HLE_VOID(fn_2_6B390, A(0), CBD_SIZE) { cbd_playSound_8b40(GM_PASS); }
GM_HLE_VOID(fn_2_6B460, A(0), CBD_SIZE) { cbd_noop_d8c10(GM_PASS); }
GM_HLE_VOID(fn_2_6B470, A(0), CBD_SIZE) { cbd_effect_8c20(GM_PASS); }
GM_HLE_VOID(fn_2_6B5D0, A(0), CBD_SIZE) { cbd_playSound_8d80(GM_PASS); }
GM_HLE_VOID(fn_2_6B640, A(0), CBD_SIZE) { cbd_noop_d8df0(GM_PASS); }
GM_HLE_VOID(fn_2_6B650, A(0), CBD_SIZE) { cbd_d8e00(GM_PASS); }
GM_HLE_VOID(fn_2_6B700, A(0), CBD_SIZE) { cbd_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_6BD50, A(0), CBK_SIZE) { cbk_build(GM_PASS); }
GM_HLE_VOID(fn_2_6BD80, A(0), CBK_SIZE) { cbk_d9530(GM_PASS); }
GM_HLE_INT (fn_2_6BE60, A(0), CBK_SIZE) { cbk_ctor(GM_PASS); }
GM_HLE_INT (fn_2_6BEE0, A(0), CBK_SIZE) { cbk_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_6BF70, A(0), CBK_SIZE) { cbk_d9720(GM_PASS); }
GM_HLE_INT (fn_2_6BF90, A(0), CBK_SIZE) { cbk_create(GM_PASS); }
GM_HLE_VOID(fn_2_6C010, A(0), CBK_SIZE) { cbk_createModel_97c0(GM_PASS); }
GM_HLE_VOID(fn_2_6C0C0, A(0), CBK_SIZE) { cbk_d9870(GM_PASS); }
GM_HLE_INT (fn_2_6C1A0, A(0), CBK_SIZE) { cbk_execute(GM_PASS); }
GM_HLE_VOID(fn_2_6C200, A(0), CBK_SIZE) { cbk_calcModel_99b0(GM_PASS); }
GM_HLE_INT (fn_2_6C550, A(0), CBK_SIZE) { cbk_draw(GM_PASS); }
GM_HLE_VOID(fn_2_6C580, A(0), CBK_SIZE) { cbk_d9d30(GM_PASS); }
GM_HLE_INT (fn_2_6C5F0, A(0), CBK_SIZE) { cbk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_6C600, A(0), CBK_SIZE) { cbk_d9db0(GM_PASS); }
GM_HLE_VOID(fn_2_6C630, A(0), CBK_SIZE) { cbk_playSound_9de0(GM_PASS); }
GM_HLE_VOID(fn_2_6C6A0, A(0), CBK_SIZE) { cbk_initializeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_6C6B0, A(0), CBK_SIZE) { cbk_finalizeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_6C6C0, A(0), CBK_SIZE) { cbk_executeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_6C6D0, A(0), CBK_SIZE) { cbk_initializeState_DemoFall(GM_PASS); }
GM_HLE_VOID(fn_2_6C740, A(0), CBK_SIZE) { cbk_finalizeState_DemoFall(GM_PASS); }
GM_HLE_VOID(fn_2_6C750, A(0), CBK_SIZE) { cbk_executeState_DemoFall(GM_PASS); }
GM_HLE_VOID(fn_2_6C830, A(0), CBK_SIZE) { cbk_initializeState_DemoWaft(GM_PASS); }
GM_HLE_VOID(fn_2_6C870, A(0), CBK_SIZE) { cbk_finalizeState_DemoWaft(GM_PASS); }
GM_HLE_VOID(fn_2_6C880, A(0), CBK_SIZE) { cbk_executeState_DemoWaft(GM_PASS); }
GM_HLE_VOID(fn_2_6C970, A(0), CBK_SIZE) { cbk_initializeState_DemoRise(GM_PASS); }
GM_HLE_VOID(fn_2_6C9B0, A(0), CBK_SIZE) { cbk_finalizeState_DemoRise(GM_PASS); }
GM_HLE_VOID(fn_2_6C9C0, A(0), CBK_SIZE) { cbk_executeState_DemoRise(GM_PASS); }
GM_HLE_VOID(fn_2_6CA20, A(0), CBK_SIZE) { cbk_initializeState_DemoCatch(GM_PASS); }
GM_HLE_VOID(fn_2_6CB60, A(0), CBK_SIZE) { cbk_finalizeState_DemoCatch(GM_PASS); }
GM_HLE_VOID(fn_2_6CB70, A(0), CBK_SIZE) { cbk_executeState_DemoCatch(GM_PASS); }
GM_HLE_VOID(fn_2_6CC00, A(0), CBK_SIZE) { cbk_initializeState_DemoFlaunt(GM_PASS); }
GM_HLE_VOID(fn_2_6CC40, A(0), CBK_SIZE) { cbk_finalizeState_DemoFlaunt(GM_PASS); }
GM_HLE_VOID(fn_2_6CC50, A(0), CBK_SIZE) { cbk_executeState_DemoFlaunt(GM_PASS); }
GM_HLE_VOID(fn_2_6CD40, A(0), CBK_SIZE) { cbk_initializeState_DemoInvisible(GM_PASS); }
GM_HLE_VOID(fn_2_6CD60, A(0), CBK_SIZE) { cbk_finalizeState_DemoInvisible(GM_PASS); }
GM_HLE_VOID(fn_2_6CD70, A(0), CBK_SIZE) { cbk_executeState_DemoInvisible(GM_PASS); }
GM_HLE_VOID(fn_2_6CD80, A(0), CBK_SIZE) { cbk_sinit(GM_PASS); }
GM_HLE_INT (fn_2_6D470, A(0), KD1_SIZE) { kd1_build(GM_PASS); }
GM_HLE_VOID(fn_2_6D510, A(0), KD1_SIZE) { kd1_dacc0(GM_PASS); }
GM_HLE_VOID(fn_2_6D6E0, A(0), KD1_SIZE) { kd1_dae90(GM_PASS); }
GM_HLE_VOID(fn_2_6D980, A(0), KD1_SIZE) { kd1_db130(GM_PASS); }
GM_HLE_INT (fn_2_6D9D0, A(0), KD1_SIZE) { kd1_db180(GM_PASS); }
GM_HLE_INT (fn_2_6DA40, A(0), KD1_SIZE) { kd1_db1f0(GM_PASS); }
GM_HLE_INT (fn_2_6DA90, A(0), KD1_SIZE) { kd1_execute(GM_PASS); }
GM_HLE_INT (fn_2_6DAE0, A(0), KD1_SIZE) { kd1_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_6DB20, A(0), KD1_SIZE) { kd1_db2d0(GM_PASS); }
GM_HLE_INT (fn_2_6DB40, A(0), KD1_SIZE) { kd1_db2f0(GM_PASS); }
GM_HLE_VOID(fn_2_6DBD0, A(0), KD1_SIZE) { kd1_db380(GM_PASS); }
GM_HLE_VOID(fn_2_6DCA0, A(0), KD1_SIZE) { kd1_db450(GM_PASS); }
GM_HLE_VOID(fn_2_6DFA0, A(0), KD1_SIZE) { kd1_db750(GM_PASS); }
GM_HLE_INT (fn_2_6E180, A(0), KD1_SIZE) { kd1_db930(GM_PASS); }
GM_HLE_VOID(fn_2_6E1B0, A(0), KD1_SIZE) { kd1_db960(GM_PASS); }
GM_HLE_VOID(fn_2_6E230, A(0), KD1_SIZE) { kd1_db9e0(GM_PASS); }
GM_HLE_VOID(fn_2_6E280, A(0), KD1_SIZE) { kd1_dba30(GM_PASS); }
GM_HLE_VOID(fn_2_6E360, A(0), KD1_SIZE) { kd1_dbb10(GM_PASS); }
GM_HLE_VOID(fn_2_6E370, A(0), KD1_SIZE) { kd1_noop_dbb20(GM_PASS); }
GM_HLE_VOID(fn_2_6E380, A(0), KD1_SIZE) { kd1_dbb30(GM_PASS); }
GM_HLE_VOID(fn_2_6E710, A(0), KD1_SIZE) { kd1_thunk_dbec0(GM_PASS); }
GM_HLE_VOID(fn_2_6E720, A(0), KD1_SIZE) { kd1_noop_dbed0(GM_PASS); }
GM_HLE_VOID(fn_2_6E730, A(0), KD1_SIZE) { kd1_dbee0(GM_PASS); }
GM_HLE_VOID(fn_2_6E754, A(0), KD1_SIZE) { kd1_noop_dbf04(GM_PASS); }
GM_HLE_VOID(fn_2_6E760, A(0), KD1_SIZE) { kd1_dbf10(GM_PASS); }
GM_HLE_VOID(fn_2_6E7C0, A(0), KD1_SIZE) { kd1_noop_dbf70(GM_PASS); }
GM_HLE_VOID(fn_2_6E7D0, A(0), KD1_SIZE) { kd1_dbf80(GM_PASS); }
GM_HLE_INT (fn_2_6EE40, A(0), KD1_SIZE) { kd1_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_6EEE0, A(0), KD1_SIZE) { kd1_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_6F1F0, A(0), KD1_SIZE) { kd1_dc9a0(GM_PASS); }
GM_HLE_INT (fn_2_6F2D0, A(0), KD1_SIZE) { kd1_dca80(GM_PASS); }
GM_HLE_INT (fn_2_6F2E0, A(0), KD1_SIZE) { kd1_dca90(GM_PASS); }
GM_HLE_INT (fn_2_6F2F0, A(0), KD1_SIZE) { kd1_dcaa0(GM_PASS); }
GM_HLE_INT (fn_2_6F5E0, A(0), KD2_SIZE) { kd2_build(GM_PASS); }
GM_HLE_INT (fn_2_6F640, A(0), KD2_SIZE) { kd2_dcdf0(GM_PASS); }
GM_HLE_INT (fn_2_6F650, A(0), KD2_SIZE) { kd2_create(GM_PASS); }
GM_HLE_VOID(fn_2_6F6E0, A(0), KD2_SIZE) { kd2_dce90(GM_PASS); }
GM_HLE_INT (fn_2_6F8B0, A(0), KD2_SIZE) { kd2_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_6F8F0, A(0), KD2_SIZE) { kd2_dd0a0(GM_PASS); }
GM_HLE_INT (fn_2_6FAF0, A(0), KD2_SIZE) { kd2_dd2a0(GM_PASS); }
GM_HLE_VOID(fn_2_6FB20, A(0), KD2_SIZE) { kd2_dd2d0(GM_PASS); }
GM_HLE_VOID(fn_2_6FB40, A(0), KD2_SIZE) { kd2_noop_dd2f0(GM_PASS); }
GM_HLE_VOID(fn_2_6FB50, A(0), KD2_SIZE) { kd2_dd300(GM_PASS); }
GM_HLE_VOID(fn_2_6FC3C, A(0), KD2_SIZE) { kd2_noop_dd3ec(GM_PASS); }
GM_HLE_VOID(fn_2_6FC40, A(0), KD2_SIZE) { kd2_dd3f0(GM_PASS); }
GM_HLE_VOID(fn_2_6FC90, A(0), KD2_SIZE) { kd2_dd440(GM_PASS); }
GM_HLE_VOID(fn_2_6FD60, A(0), KD2_SIZE) { kd2_dd510(GM_PASS); }
GM_HLE_VOID(fn_2_6FDE0, A(0), KD2_SIZE) { kd2_dd590(GM_PASS); }
GM_HLE_VOID(fn_2_6FE60, A(0), KD2_SIZE) { kd2_dd610(GM_PASS); }
GM_HLE_VOID(fn_2_6FE90, A(0), KD2_SIZE) { kd2_dd640(GM_PASS); }
GM_HLE_VOID(fn_2_6FF10, A(0), KD2_SIZE) { kd2_dd6c0(GM_PASS); }
GM_HLE_VOID(fn_2_6FFE0, A(0), KD2_SIZE) { kd2_noop_dd790(GM_PASS); }
GM_HLE_INT (fn_2_6FFF0, A(0), KD2_SIZE) { kd2_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_70050, A(0), KD2_SIZE) { kd2_sinit(GM_PASS); }
GM_HLE_INT (fn_2_70520, A(0), LB_SIZE) { lb_build(GM_PASS); }
GM_HLE_INT (fn_2_706E0, A(0), LB_SIZE) { lb_dde90(GM_PASS); }
GM_HLE_INT (fn_2_70780, A(0), LB_SIZE) { lb_ddf30(GM_PASS); }
GM_HLE_INT (fn_2_707C0, A(0), LB_SIZE) { lb_ddf70(GM_PASS); }
GM_HLE_VOID(fn_2_708B0, A(0), LB_SIZE) { lb_execute(GM_PASS); }
GM_HLE_VOID(fn_2_708F0, A(0), LB_SIZE) { lb_create(GM_PASS); }
GM_HLE_VOID(fn_2_70A90, A(0), LB_SIZE) { lb_draw(GM_PASS); }
GM_HLE_VOID(fn_2_70B00, A(0), LB_SIZE) { lb_de2b0(GM_PASS); }
GM_HLE_VOID(fn_2_70B60, A(0), LB_SIZE) { lb_de310(GM_PASS); }
GM_HLE_VOID(fn_2_70C80, A(0), LB_SIZE) { lb_de430(GM_PASS); }
GM_HLE_VOID(fn_2_70D00, A(0), LB_SIZE) { lb_de4b0(GM_PASS); }
GM_HLE_VOID(fn_2_70D60, A(0), LB_SIZE) { lb_de510(GM_PASS); }
GM_HLE_VOID(fn_2_70DF0, A(0), LB_SIZE) { lb_de5a0(GM_PASS); }
GM_HLE_VOID(fn_2_70E80, A(0), LB_SIZE) { lb_de630(GM_PASS); }
GM_HLE_VOID(fn_2_70F40, A(0), LB_SIZE) { lb_de6f0(GM_PASS); }
GM_HLE_VOID(fn_2_70FF0, A(0), LB_SIZE) { lb_de7a0(GM_PASS); }
GM_HLE_VOID(fn_2_710E0, A(0), LB_SIZE) { lb_de890(GM_PASS); }
GM_HLE_VOID(fn_2_710F0, A(0), LB_SIZE) { lb_de8a0(GM_PASS); }
GM_HLE_VOID(fn_2_71100, A(0), LB_SIZE) { lb_de8b0(GM_PASS); }
GM_HLE_VOID(fn_2_71110, A(0), LB_SIZE) { lb_de8c0(GM_PASS); }
GM_HLE_VOID(fn_2_71120, A(0), LB_SIZE) { lb_de8d0(GM_PASS); }
GM_HLE_INT (fn_2_71160, A(0), LB_SIZE) { lb_de910(GM_PASS); }
GM_HLE_VOID(fn_2_711A0, A(0), LB_SIZE) { lb_de950(GM_PASS); }
GM_HLE_VOID(fn_2_71220, A(0), LB_SIZE) { lb_setAnim_e9d0(GM_PASS); }
GM_HLE_VOID(fn_2_71360, A(0), LB_SIZE) { lb_noop_deb10(GM_PASS); }
GM_HLE_VOID(fn_2_71370, A(0), LB_SIZE) { lb_deb20(GM_PASS); }
GM_HLE_VOID(fn_2_713F0, A(0), LB_SIZE) { lb_initializeState_FillAir(GM_PASS); }
GM_HLE_VOID(fn_2_714F0, A(0), LB_SIZE) { lb_finalizeState_FillAir(GM_PASS); }
GM_HLE_VOID(fn_2_71500, A(0), LB_SIZE) { lb_executeState_FillAir(GM_PASS); }
GM_HLE_VOID(fn_2_71620, A(0), LB_SIZE) { lb_initializeState_FillAirOnDamage(GM_PASS); }
GM_HLE_VOID(fn_2_716E0, A(0), LB_SIZE) { lb_finalizeState_FillAirOnDamage(GM_PASS); }
GM_HLE_VOID(fn_2_716F0, A(0), LB_SIZE) { lb_executeState_FillAirOnDamage(GM_PASS); }
GM_HLE_VOID(fn_2_718D0, A(0), LB_SIZE) { lb_initializeState_Dent(GM_PASS); }
GM_HLE_VOID(fn_2_71950, A(0), LB_SIZE) { lb_finalizeState_Dent(GM_PASS); }
GM_HLE_VOID(fn_2_71960, A(0), LB_SIZE) { lb_executeState_Dent(GM_PASS); }
GM_HLE_VOID(fn_2_71A60, A(0), LB_SIZE) { lb_initializeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_2_71AA0, A(0), LB_SIZE) { lb_finalizeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_2_71AB0, A(0), LB_SIZE) { lb_executeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_2_71BB0, A(0), LB_SIZE) { lb_initializeState_Jump_Ed(GM_PASS); }
GM_HLE_VOID(fn_2_71C40, A(0), LB_SIZE) { lb_finalizeState_Jump_Ed(GM_PASS); }
GM_HLE_VOID(fn_2_71C50, A(0), LB_SIZE) { lb_executeState_Jump_Ed(GM_PASS); }
GM_HLE_VOID(fn_2_71E70, A(0), LB_SIZE) { lb_setAnim_f620(GM_PASS); }
GM_HLE_VOID(fn_2_71F50, A(0), LB_SIZE) { lb_noop_df700(GM_PASS); }
GM_HLE_VOID(fn_2_71F60, A(0), LB_SIZE) { lb_df710(GM_PASS); }
GM_HLE_INT (fn_2_72020, A(0), LB_SIZE) { lb_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT (fn_2_72050, A(0), LB_SIZE) { lb_hitCallback_Screw(GM_PASS); }
GM_HLE_INT (fn_2_72080, A(0), LB_SIZE) { lb_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_2_720B0, A(0), LB_SIZE) { lb_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_2_720E0, A(0), LB_SIZE) { lb_hitCallback_Rolling(GM_PASS); }
GM_HLE_INT (fn_2_72110, A(0), LB_SIZE) { lb_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_2_72140, A(0), LB_SIZE) { lb_hitCallback_Large(GM_PASS); }
GM_HLE_INT (fn_2_72170, A(0), LB_SIZE) { lb_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_2_721A0, A(0), LB_SIZE) { lb_hitCallback_Star(GM_PASS); }
GM_HLE_VOID(fn_2_721D0, A(0), LB_SIZE) { lb_FumiScoreSet(GM_PASS); }
GM_HLE_INT (fn_2_721E0, A(0), LB_SIZE) { lb_isQuakeDamage(GM_PASS); }
GM_HLE_VOID(fn_2_721F0, A(0), LB_SIZE) { lb_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_2_72200, A(0), LB_SIZE) { lb_df9b0(GM_PASS); }
GM_HLE_VOID(fn_2_72220, A(0), LB_SIZE) { lb_playSound_f9d0(GM_PASS); }
GM_HLE_INT (fn_2_72270, A(0), LB_SIZE) { lb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_723E0, A(0), LB_SIZE) { lb_sinit(GM_PASS); }
GM_HLE_INT (fn_2_72A00, A(0), LB_SIZE) { lb_stateIf7C40_dtor(GM_PASS); }
GM_HLE_INT (fn_2_72A70, A(0), LB_SIZE) { lb_e0220(GM_PASS); }
GM_HLE_INT (fn_2_72AC0, A(0), LB_SIZE) { lb_stateIf7C80_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_72B20, A(0), LB_SIZE) { lb_e02d0(GM_PASS); }
GM_HLE_INT (fn_2_72C00, A(0), LB_SIZE) { lb_e03b0(GM_PASS); }
GM_HLE_INT (fn_2_72C10, A(0), LB_SIZE) { lb_e03c0(GM_PASS); }
GM_HLE_INT (fn_2_72F00, A(0), LTB_SIZE) { ltb_build(GM_PASS); }
GM_HLE_VOID(fn_2_72FB0, A(0), LTB_SIZE) { ltb_e0760(GM_PASS); }
GM_HLE_VOID(fn_2_73050, A(0), LTB_SIZE) { ltb_e0800(GM_PASS); }
GM_HLE_VOID(fn_2_730F0, A(0), LTB_SIZE) { ltb_e08a0(GM_PASS); }
GM_HLE_VOID(fn_2_73190, A(0), LTB_SIZE) { ltb_create(GM_PASS); }
GM_HLE_VOID(fn_2_732E0, A(0), LTB_SIZE) { ltb_e0a90(GM_PASS); }
GM_HLE_VOID(fn_2_733E0, A(0), LTB_SIZE) { ltb_e0b90(GM_PASS); }
GM_HLE_VOID(fn_2_73460, A(0), LTB_SIZE) { ltb_e0c10(GM_PASS); }
GM_HLE_VOID(fn_2_73480, A(0), LTB_SIZE) { ltb_e0c30(GM_PASS); }
GM_HLE_VOID(fn_2_73490, A(0), LTB_SIZE) { ltb_e0c40(GM_PASS); }
GM_HLE_VOID(fn_2_734A0, A(0), LTB_SIZE) { ltb_e0c50(GM_PASS); }
GM_HLE_VOID(fn_2_734B0, A(0), LTB_SIZE) { ltb_e0c60(GM_PASS); }
GM_HLE_VOID(fn_2_734C0, A(0), LTB_SIZE) { ltb_e0c70(GM_PASS); }
GM_HLE_VOID(fn_2_734D0, A(0), LTB_SIZE) { ltb_e0c80(GM_PASS); }
GM_HLE_INT (fn_2_734E0, A(0), LTB_SIZE) { ltb_e0c90(GM_PASS); }
GM_HLE_VOID(fn_2_73530, A(0), LTB_SIZE) { ltb_e0ce0(GM_PASS); }
GM_HLE_VOID(fn_2_735B0, A(0), LTB_SIZE) { ltb_thunk_e0d60(GM_PASS); }
GM_HLE_VOID(fn_2_735C0, A(0), LTB_SIZE) { ltb_e0d70(GM_PASS); }
GM_HLE_VOID(fn_2_73650, A(0), LTB_SIZE) { ltb_e0e00(GM_PASS); }
GM_HLE_VOID(fn_2_73660, A(0), LTB_SIZE) { ltb_e0e10(GM_PASS); }
GM_HLE_INT (fn_2_73670, A(0), LTB_SIZE) { ltb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_73710, A(0), LTB_SIZE) { ltb_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_738B0, A(0), LTB_SIZE) { ltb_e1060(GM_PASS); }
GM_HLE_INT (fn_2_73990, A(0), LTB_SIZE) { ltb_e1140(GM_PASS); }
GM_HLE_INT (fn_2_73C80, A(0), CHB_SIZE) { chb_build(GM_PASS); }
GM_HLE_INT (fn_2_73CD0, A(0), CHB_SIZE) { chb_create(GM_PASS); }
GM_HLE_INT (fn_2_73DE0, A(0), CHB_SIZE) { chb_execute(GM_PASS); }
GM_HLE_VOID(fn_2_73E30, A(0), CHB_SIZE) { chb_playSound_15e0(GM_PASS); }
GM_HLE_VOID(fn_2_740C0, A(0), CHB_SIZE) { chb_e1870(GM_PASS); }
GM_HLE_INT (fn_2_74200, A(0), CHB_SIZE) { chb_dtor(GM_PASS); }
GM_HLE_INT (fn_2_74260, A(0), CHS_SIZE) { chs_build(GM_PASS); }
GM_HLE_VOID(fn_2_742D0, A(0), CHS_SIZE) { chs_create(GM_PASS); }
GM_HLE_INT (fn_2_74350, A(0), CHS_SIZE) { chs_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_743A0, A(0), CHS_SIZE) { chs_execute(GM_PASS); }
GM_HLE_VOID(fn_2_743D0, A(0), CHS_SIZE) { chs_createModel_1b80(GM_PASS); }
GM_HLE_VOID(fn_2_74480, A(0), CHS_SIZE) { chs_calcModel_1c30(GM_PASS); }
GM_HLE_VOID(fn_2_74520, A(0), CHS_SIZE) { chs_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_74530, A(0), CHS_SIZE) { chs_draw(GM_PASS); }
GM_HLE_VOID(fn_2_74560, A(0), CHS_SIZE) { chs_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_74570, A(0), CHS_SIZE) { chs_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_74580, A(0), CHS_SIZE) { chs_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_74590, A(0), CHS_SIZE) { chs_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_74610, A(0), CHS_SIZE) { chs_sinit(GM_PASS); }
GM_HLE_INT (fn_2_748A0, A(0), CK_SIZE) { ck_build(GM_PASS); }
GM_HLE_INT (fn_2_74990, A(0), CK_SIZE) { ck_create(GM_PASS); }
GM_HLE_VOID(fn_2_74AE0, A(0), CK_SIZE) { ck_createModel_2290(GM_PASS); }
GM_HLE_INT (fn_2_74C70, A(0), CK_SIZE) { o3_selftest(GM_PASS); ck_execute(GM_PASS); }
GM_HLE_INT (fn_2_74CE0, A(0), CK_SIZE) { ck_draw(GM_PASS); }
GM_HLE_VOID(fn_2_74D10, A(0), CK_SIZE) { ck_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_74D20, A(0), CK_SIZE) { ck_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_74D30, A(0), CK_SIZE) { ck_calcModel_24e0(GM_PASS); }
GM_HLE_VOID(fn_2_74E20, A(0), CK_SIZE) { ck_e25d0(GM_PASS); }
GM_HLE_VOID(fn_2_74E70, A(0), CK_SIZE) { ck_e2620(GM_PASS); }
GM_HLE_VOID(fn_2_74ED0, A(0), CK_SIZE) { ck_e2680(GM_PASS); }
GM_HLE_VOID(fn_2_74F20, A(0), CK_SIZE) { ck_e26d0(GM_PASS); }
GM_HLE_VOID(fn_2_74F64, A(0), CK_SIZE) { ck_noop_e2714(GM_PASS); }
GM_HLE_VOID(fn_2_74F70, A(0), CK_SIZE) { ck_setAnim_2720(GM_PASS); }
GM_HLE_VOID(fn_2_750D0, A(0), CK_SIZE) { ck_e2880(GM_PASS); }
GM_HLE_VOID(fn_2_75180, A(0), CK_SIZE) { ck_e2930(GM_PASS); }
GM_HLE_VOID(fn_2_75290, A(0), CK_SIZE) { ck_effect_2a40(GM_PASS); }
GM_HLE_VOID(fn_2_75500, A(0), CK_SIZE) { ck_e2cb0(GM_PASS); }
GM_HLE_VOID(fn_2_75590, A(0), CK_SIZE) { ck_setAnim_2d40(GM_PASS); }
GM_HLE_VOID(fn_2_75600, A(0), CK_SIZE) { ck_setAnim_2db0(GM_PASS); }
GM_HLE_VOID(fn_2_75670, A(0), CK_SIZE) { ck_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_756F0, A(0), CK_SIZE) { ck_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_75700, A(0), CK_SIZE) { ck_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_75790, A(0), CK_SIZE) { ck_initializeState_Swing(GM_PASS); }
GM_HLE_VOID(fn_2_75830, A(0), CK_SIZE) { ck_finalizeState_Swing(GM_PASS); }
GM_HLE_VOID(fn_2_75840, A(0), CK_SIZE) { ck_executeState_Swing(GM_PASS); }
GM_HLE_VOID(fn_2_75940, A(0), CK_SIZE) { ck_initializeState_SeaWait(GM_PASS); }
GM_HLE_VOID(fn_2_759C0, A(0), CK_SIZE) { ck_finalizeState_SeaWait(GM_PASS); }
GM_HLE_VOID(fn_2_759D0, A(0), CK_SIZE) { ck_executeState_SeaWait(GM_PASS); }
GM_HLE_VOID(fn_2_75A40, A(0), CK_SIZE) { ck_initializeState_SeaSwing(GM_PASS); }
GM_HLE_VOID(fn_2_75AE0, A(0), CK_SIZE) { ck_finalizeState_SeaSwing(GM_PASS); }
GM_HLE_VOID(fn_2_75AF0, A(0), CK_SIZE) { ck_executeState_SeaSwing(GM_PASS); }
GM_HLE_INT (fn_2_75BA0, A(0), CK_SIZE) { ck_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_75C40, A(0), CK_SIZE) { ck_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj03)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from the midway flag's execute (run with
   the goal recipe: s_stock_1-1's input with RT_TEST_POS=5500,4600,-480, which passes the flag).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O3_SCRATCH          0x80380000u
#define O3_SCRATCH_LEN      0x2000
#define O3_S_PTR            (O3_SCRATCH + 0x1FF0)
#define O3_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O3_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O3_LOWMEM_LEN       0x20000
static const gm_test_t o3_tests[] = {
    GM_TEST(fn_2_683B0, 0, ""), GM_TEST(fn_2_68440, 0, ""), GM_TEST(fn_2_68450, 0, ""), GM_TEST(fn_2_692B0, 0, "i"),
    GM_TEST(fn_2_69410, 0, "i"), GM_TEST(fn_2_69DB0, 0, "i"), GM_TEST(fn_2_69DD0, 0, ""), GM_TEST(fn_2_69E08, 0, ""),
    GM_TEST(fn_2_69E10, 0, ""), GM_TEST(fn_2_69E40, 0, ""), GM_TEST(fn_2_69ED0, 0, ""), GM_TEST(fn_2_69EE0, 0, ""),
    GM_TEST(fn_2_69F1C, 0, ""), GM_TEST(fn_2_69F80, 0, ""), GM_TEST(fn_2_6A050, 0, ""), GM_TEST(fn_2_6A060, 0, ""),
    GM_TEST(fn_2_6A09C, 0, ""), GM_TEST(fn_2_6A0A0, 0, ""), GM_TEST(fn_2_6A0B0, 0, ""), GM_TEST(fn_2_6A104, 0, ""),
    GM_TEST(fn_2_6A120, 0, ""), GM_TEST(fn_2_6A174, 0, ""), GM_TEST(fn_2_6A3B0, 0, "i"), GM_TEST(fn_2_6A550, 0, "i"),
    GM_TEST(fn_2_6AEC0, 0, ""), GM_TEST(fn_2_6AED0, 0, ""), GM_TEST(fn_2_6AEE0, 0, ""), GM_TEST(fn_2_6B350, 0, ""),
    GM_TEST(fn_2_6B360, 0, ""), GM_TEST(fn_2_6B370, 0, ""), GM_TEST(fn_2_6B380, 0, ""), GM_TEST(fn_2_6B460, 0, ""),
    GM_TEST(fn_2_6B640, 0, ""), GM_TEST(fn_2_6C5F0, 0, ""), GM_TEST(fn_2_6C600, 0, "PP"), GM_TEST(fn_2_6C6A0, 0, ""),
    GM_TEST(fn_2_6C6B0, 0, ""), GM_TEST(fn_2_6C6C0, 0, ""), GM_TEST(fn_2_6C740, 0, ""), GM_TEST(fn_2_6C870, 0, ""),
    GM_TEST(fn_2_6C970, 0, "iP"), GM_TEST(fn_2_6C9B0, 0, ""), GM_TEST(fn_2_6CB60, 0, ""), GM_TEST(fn_2_6CC40, 0, ""),
    GM_TEST(fn_2_6CD40, 0, "i"), GM_TEST(fn_2_6CD60, 0, ""), GM_TEST(fn_2_6CD70, 0, ""), GM_TEST(fn_2_6E180, 0, "ii"),
    GM_TEST(fn_2_6E230, 0, "i"), GM_TEST(fn_2_6E360, 0, ""), GM_TEST(fn_2_6E370, 0, ""), GM_TEST(fn_2_6E720, 0, ""),
    GM_TEST(fn_2_6E754, 0, ""), GM_TEST(fn_2_6E7C0, 0, ""), GM_TEST(fn_2_6F2D0, 0, ""), GM_TEST(fn_2_6F2E0, 0, ""),
    GM_TEST(fn_2_6F2F0, 0, ""), GM_TEST(fn_2_6F640, 0, ""), GM_TEST(fn_2_6FAF0, 0, "ii"), GM_TEST(fn_2_6FB20, 0, "i"),
    GM_TEST(fn_2_6FB40, 0, ""), GM_TEST(fn_2_6FC3C, 0, ""), GM_TEST(fn_2_6FE60, 0, "P"), GM_TEST(fn_2_6FFE0, 0, ""),
    GM_TEST(fn_2_70B00, 0, "ii"), GM_TEST(fn_2_710E0, 0, ""), GM_TEST(fn_2_710F0, 0, ""), GM_TEST(fn_2_71100, 0, ""),
    GM_TEST(fn_2_71110, 0, ""), GM_TEST(fn_2_71360, 0, ""), GM_TEST(fn_2_714F0, 0, ""), GM_TEST(fn_2_71950, 0, ""),
    GM_TEST(fn_2_71AA0, 0, ""), GM_TEST(fn_2_71C40, 0, ""), GM_TEST(fn_2_71F50, 0, ""), GM_TEST(fn_2_721D0, 0, ""),
    GM_TEST(fn_2_721E0, 0, ""), GM_TEST(fn_2_721F0, 0, ""), GM_TEST(fn_2_72200, 0, "P"), GM_TEST(fn_2_72C00, 0, ""),
    GM_TEST(fn_2_72C10, 0, ""), GM_TEST(fn_2_73460, 0, "i"), GM_TEST(fn_2_73480, 0, ""), GM_TEST(fn_2_73490, 0, ""),
    GM_TEST(fn_2_734A0, 0, ""), GM_TEST(fn_2_734B0, 0, ""), GM_TEST(fn_2_734C0, 0, ""), GM_TEST(fn_2_734D0, 0, ""),
    GM_TEST(fn_2_73650, 0, ""), GM_TEST(fn_2_73660, 0, ""), GM_TEST(fn_2_73990, 0, ""), GM_TEST(fn_2_74560, 0, ""),
    GM_TEST(fn_2_74570, 0, ""), GM_TEST(fn_2_74580, 0, ""), GM_TEST(fn_2_74D10, 0, ""), GM_TEST(fn_2_74D20, 0, ""),
    GM_TEST(fn_2_74F64, 0, ""), GM_TEST(fn_2_756F0, 0, ""), GM_TEST(fn_2_75830, 0, ""), GM_TEST(fn_2_759C0, 0, ""),
    GM_TEST(fn_2_75AE0, 0, ""),
};
static void o3_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O3_SCRATCH_LEN; a += 4)
        gm_set_u32(O3_SCRATCH + a, gm_rand() % 2 ? O3_SCRATCH + (gm_rand() % O3_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o3_arg(char k) {
    if (k == 'P') return O3_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o3_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj03")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O3_SCRATCH, O3_SCRATCH_LEN, O3_LOWMEM, O3_LOWMEM_LEN };
    const gm_selftest_t t = { "obj03", o3_tests, (int)(sizeof o3_tests / sizeof *o3_tests), 300, r, 2, o3_randomize, o3_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
