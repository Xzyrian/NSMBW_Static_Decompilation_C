/* gm_obj_02.c - d_basesNP's stage-object units (linked 0x807C0E70-0x807D5B0F), the profiles built
 * at 0x807C0E70-0x807D4F30: daBlockOneUp_c (AC_BLOCK_ONEUP), daBlockTaru_c (BLOCK_TARU: the
 * barrel), daBlockWindTag_c (AC_BLOCK_WIND_TAG), daBombJrC_c (BOMB_JR_C: Bowser Jr.'s clown's
 * bomb), daBoomerang_c (BOOMERANG), daBossKameckDemo_c (BOSS_KAMECK_DEMO), daBossKoopaBGEffect_c
 * (AC_BOSS_KOOPA_BG_EFFECT), daBossKoopaDemo_c (BOSS_KOOPA_DEMO), daBossKoopaJrDemo_c
 * (BOSS_KOOPA_JR_DEMO), daBossKoopaRubble_c (AC_BOSS_KOOPA_RUBBLE), daBossKoopaScaffold_c
 * (AC_BOSS_KOOPA_SCAFFOLD), daBranch_c (BRANCH) and daBrosIceball_c (BROS_ICEBALL): the game's
 * own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_obj-02.md). Functions that
 * were in gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daBlockOneUp_c, daBranch_c); the virtuals by their vtable slots (fBase_c .. dActor_c,
 * NSMBW-Decomp's headers); the rest by use (a name whose comment starts "probably" is a reading of
 * its calls and fields, not of every branch; "not read further" lists what a function calls and
 * reads). No upstream source for these. Not here: the StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define B1U_SIZE            920         /* daBlockOneUp_c */
#define BT_SIZE             1712        /* daBlockTaru_c */
#define BWT_SIZE            1032        /* daBlockWindTag_c */
#define BJC_SIZE            1968        /* daBombJrC_c */
#define BMR_SIZE            1144        /* daBoomerang_c */
#define BKD_SIZE            1000        /* daBossKameckDemo_c */
#define KBE_SIZE            1024        /* daBossKoopaBGEffect_c */
#define BKP_SIZE            40168       /* daBossKoopaDemo_c */
#define BKJ_SIZE            1168        /* daBossKoopaJrDemo_c */
#define KRU_SIZE            1328        /* daBossKoopaRubble_c */
#define KSC_SIZE            1320        /* daBossKoopaScaffold_c */
#define BR_SIZE             920         /* daBranch_c */
#define BIB_SIZE            1000        /* daBrosIceball_c */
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
#define AC_ANGLE3D_X        262         /* dBaseActor_c: mAng3_c mAngle3D (NSMBW-Decomp's member order) */
#define AC_ANGLE3D_Y        264         /* dBaseActor_c: mAngle3D.y (NSMBW-Decomp's member order) */
#define AC_ANGLE3D_Z        266         /* dBaseActor_c: mAngle3D.z (NSMBW-Decomp's member order) */
#define AC_SPEED_F          268         /* dBaseActor_c: float mSpeedF (NSMBW-Decomp's member order) */
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_MAX_FALL_SPEED   280         /* dBaseActor_c: float mMaxFallSpeed (NSMBW-Decomp's member order) */
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
#define AC_VISIBLE          292         /* dBaseActor_c: bool mVisible (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define B1U_RO_5E50         0x80935E50u /* (daBlockOneUp_c's rodata, by use) */
#define B1U_VTABLE          0x8095310Cu /* daBlockOneUp_c's vtable */
#define BALLOONRELATEDCLASS_INSTANCE 0x80429D88u /* BalloonRelatedClass::instance */
#define BIB_BSS_70E0        0x809970E0u /* (daBrosIceball_c's bss, by use) */
#define BIB_DATA_5C28       0x80955C28u /* (daBrosIceball_c's data, by use) */
#define BIB_PROFILE         0x80955A68u /* the profile BROS_ICEBALL (its build first) and the unit's data after it */
#define BIB_RO_6348         0x80936348u /* (daBrosIceball_c's rodata, by use) */
#define BIB_SID_EATIN       0x80997130u /* daBrosIceball_c StateID_EatIn (sFStateID_c, its static init) */
#define BIB_SID_EATNOW      0x80997170u /* daBrosIceball_c StateID_EatNow (sFStateID_c, its static init) */
#define BIB_SID_MOVE        0x809970F0u /* daBrosIceball_c StateID_Move (sFStateID_c, its static init) */
#define BIB_VTABLE          0x80955A78u /* daBrosIceball_c's vtable */
#define BJC_BSS_6878        0x80996878u /* (daBombJrC_c's bss, by use) */
#define BJC_DATA_1528       0x80951528u /* (daBombJrC_c's data, by use) */
#define BJC_DATA_371C       0x8095371Cu /* (daBombJrC_c's data, by use) */
#define BJC_DATA_3770       0x80953770u /* (daBombJrC_c's data, by use) */
#define BJC_DATA_377C       0x8095377Cu /* (daBombJrC_c's data, by use) */
#define BJC_DATA_3790       0x80953790u /* (daBombJrC_c's data, by use) */
#define BJC_DATA_3A78       0x80953A78u /* (daBombJrC_c's data, by use) */
#define BJC_DATA_3A84       0x80953A84u /* (daBombJrC_c's data, by use) */
#define BJC_DATA_3C84       0x80953C84u /* (daBombJrC_c's data, by use) */
#define BJC_DATA_3CB8       0x80953CB8u /* (daBombJrC_c's data, by use) */
#define BJC_PROFILE         0x80953710u /* the profile BOMB_JR_C (its build first) and the unit's data after it */
#define BJC_RO_5FB0         0x80935FB0u /* (daBombJrC_c's rodata, by use) */
#define BJC_SID_APPEAR      0x809968C8u /* daBombJrC_c StateID_Appear (sFStateID_c, its static init) */
#define BJC_SID_DIEFALL     0x80996A04u /* daBombJrC_c StateID_DieFall (sFStateID_c, its static init) */
#define BJC_SID_EXPLODE     0x809969C8u /* daBombJrC_c StateID_Explode (sFStateID_c, its static init) */
#define BJC_SID_FALL        0x80996908u /* daBombJrC_c StateID_Fall (sFStateID_c, its static init) */
#define BJC_SID_ROLLOVER    0x80996948u /* daBombJrC_c StateID_RollOver (sFStateID_c, its static init) */
#define BJC_VTABLE          0x809537D4u /* daBombJrC_c's vtable */
#define BKD_BSS_6B78        0x80996B78u /* (daBossKameckDemo_c's bss, by use) */
#define BKD_BSS_9C6C        0x80999C6Cu /* (daBossKameckDemo_c's bss, by use) */
#define BKD_DATA_402C       0x8095402Cu /* (daBossKameckDemo_c's data, by use) */
#define BKD_DATA_422C       0x8095422Cu /* (daBossKameckDemo_c's data, by use) */
#define BKD_PROFILE         0x80954020u /* the profile BOSS_KAMECK_DEMO (its build first) and the unit's data after it */
#define BKD_VTABLE          0x80954050u /* daBossKameckDemo_c's vtable */
#define BKJ_BSS_6E00        0x80996E00u /* (daBossKoopaJrDemo_c's bss, by use) */
#define BKJ_BSS_93C4        0x809993C4u /* (daBossKoopaJrDemo_c's bss, by use) */
#define BKJ_BSS_9404        0x80999404u /* (daBossKoopaJrDemo_c's bss, by use) */
#define BKJ_BSS_9494        0x80999494u /* (daBossKoopaJrDemo_c's bss, by use) */
#define BKJ_BSS_94D4        0x809994D4u /* (daBossKoopaJrDemo_c's bss, by use) */
#define BKJ_BSS_9BEC        0x80999BECu /* (daBossKoopaJrDemo_c's bss, by use) */
#define BKJ_BSS_C508        0x80B8C508u /* (daBossKoopaJrDemo_c's bss, by use) */
#define BKJ_BSS_C640        0x80B8C640u /* (daBossKoopaJrDemo_c's bss, by use) */
#define BKJ_BSS_C880        0x80B8C880u /* (daBossKoopaJrDemo_c's bss, by use) */
#define BKJ_BSS_C8BC        0x80B8C8BCu /* (daBossKoopaJrDemo_c's bss, by use) */
#define BKJ_DATA_4F38       0x80954F38u /* (daBossKoopaJrDemo_c's data, by use) */
#define BKJ_DATA_4F48       0x80954F48u /* (daBossKoopaJrDemo_c's data, by use) */
#define BKJ_DATA_4F78       0x80954F78u /* (daBossKoopaJrDemo_c's data, by use) */
#define BKJ_DATA_4FA8       0x80954FA8u /* (daBossKoopaJrDemo_c's data, by use) */
#define BKJ_DATA_5000       0x80955000u /* (daBossKoopaJrDemo_c's data, by use) */
#define BKJ_DATA_52F8       0x809552F8u /* (daBossKoopaJrDemo_c's data, by use) */
#define BKJ_DATA_532C       0x8095532Cu /* (daBossKoopaJrDemo_c's data, by use) */
#define BKJ_RO_6210         0x80936210u /* (daBossKoopaJrDemo_c's rodata, by use) */
#define BKJ_RO_629C         0x8093629Cu /* (daBossKoopaJrDemo_c's rodata, by use) */
#define BKJ_SID_BATTLEEDDEMO 0x80996EDCu /* daBossKoopaJrDemo_c StateID_BattleEdDemo (sFStateID_c, its static init) */
#define BKJ_SID_DEMOAFTERJRCBATTLE 0x80996F20u /* daBossKoopaJrDemo_c StateID_DemoAfterJrCBattle (sFStateID_c, its static init) */
#define BKJ_VTABLE          0x80955034u /* daBossKoopaJrDemo_c's vtable */
#define BKP_BSS_5E08        0x80B15E08u /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_5E48        0x80B15E48u /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_5F48        0x80B15F48u /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_6C38        0x80996C38u /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_756C        0x8099756Cu /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_75AC        0x809975ACu /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_B8D0        0x8099B8D0u /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_BDDC        0x80B8BDDCu /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_BF9C        0x80B8BF9Cu /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_BFDC        0x80B8BFDCu /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_C01C        0x80B8C01Cu /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_C0DC        0x80B8C0DCu /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_C11C        0x80B8C11Cu /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_C15C        0x80B8C15Cu /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_C2EC        0x80B8C2ECu /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_C32C        0x80B8C32Cu /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_C400        0x80B8C400u /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_C440        0x80B8C440u /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_C480        0x80B8C480u /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_BSS_C4C0        0x80B8C4C0u /* (daBossKoopaDemo_c's bss, by use) */
#define BKP_DATA_44C4       0x809544C4u /* (daBossKoopaDemo_c's data, by use) */
#define BKP_DATA_44D2       0x809544D2u /* (daBossKoopaDemo_c's data, by use) */
#define BKP_DATA_44D4       0x809544D4u /* (daBossKoopaDemo_c's data, by use) */
#define BKP_DATA_44D8       0x809544D8u /* (daBossKoopaDemo_c's data, by use) */
#define BKP_DATA_44DC       0x809544DCu /* (daBossKoopaDemo_c's data, by use) */
#define BKP_DATA_4500       0x80954500u /* (daBossKoopaDemo_c's data, by use) */
#define BKP_DATA_4504       0x80954504u /* (daBossKoopaDemo_c's data, by use) */
#define BKP_DATA_4550       0x80954550u /* (daBossKoopaDemo_c's data, by use) */
#define BKP_DATA_4ED0       0x80954ED0u /* (daBossKoopaDemo_c's data, by use) */
#define BKP_PROFILE         0x809544B8u /* the profile BOSS_KOOPA_DEMO (its build first) and the unit's data after it */
#define BKP_RO_6178         0x80936178u /* (daBossKoopaDemo_c's rodata, by use) */
#define BKP_SID_BATTLE      0x80996CC4u /* daBossKoopaDemo_c StateID_Battle (sFStateID_c, its static init) */
#define BKP_SID_END         0x80996DC4u /* daBossKoopaDemo_c StateID_End (sFStateID_c, its static init) */
#define BKP_SID_ESCAPE      0x80996D84u /* daBossKoopaDemo_c StateID_Escape (sFStateID_c, its static init) */
#define BKP_SID_FALL        0x80996D04u /* daBossKoopaDemo_c StateID_Fall (sFStateID_c, its static init) */
#define BKP_SID_MAGIC       0x80996D44u /* daBossKoopaDemo_c StateID_Magic (sFStateID_c, its static init) */
#define BKP_SID_START       0x80996C84u /* daBossKoopaDemo_c StateID_Start (sFStateID_c, its static init) */
#define BKP_VTABLE          0x80954AA0u /* daBossKoopaDemo_c's vtable */
#define BMR_BSS_6A38        0x80996A38u /* (daBoomerang_c's bss, by use) */
#define BMR_DATA_3FE8       0x80953FE8u /* (daBoomerang_c's data, by use) */
#define BMR_PROFILE         0x80953CF0u /* the profile BOOMERANG (its build first) and the unit's data after it */
#define BMR_RO_6078         0x80936078u /* (daBoomerang_c's rodata, by use) */
#define BMR_SID_FALL        0x80996B08u /* daBoomerang_c StateID_Fall (sFStateID_c, its static init) */
#define BMR_SID_GO          0x80996A88u /* daBoomerang_c StateID_Go (sFStateID_c, its static init) */
#define BMR_SID_RETURN      0x80996AC8u /* daBoomerang_c StateID_Return (sFStateID_c, its static init) */
#define BMR_SID_VANISH      0x80996B48u /* daBoomerang_c StateID_Vanish (sFStateID_c, its static init) */
#define BMR_SID_WAIT        0x80996A48u /* daBoomerang_c StateID_Wait (sFStateID_c, its static init) */
#define BMR_VTABLE          0x80953D28u /* daBoomerang_c's vtable */
#define BR_VTABLE           0x80955994u /* daBranch_c's vtable */
#define BT_BSS_6678         0x80996678u /* (daBlockTaru_c's bss, by use) */
#define BT_BSS_6688         0x80996688u /* (daBlockTaru_c's bss, by use) */
#define BT_BSS_6690         0x80996690u /* (daBlockTaru_c's bss, by use) */
#define BT_DATA_1528        0x80951528u /* (daBlockTaru_c's data, by use) */
#define BT_DATA_31EC        0x809531ECu /* (daBlockTaru_c's data, by use) */
#define BT_DATA_3210        0x80953210u /* (daBlockTaru_c's data, by use) */
#define BT_DATA_3234        0x80953234u /* (daBlockTaru_c's data, by use) */
#define BT_DATA_327C        0x8095327Cu /* (daBlockTaru_c's data, by use) */
#define BT_DATA_3288        0x80953288u /* (daBlockTaru_c's data, by use) */
#define BT_DATA_34D8        0x809534D8u /* (daBlockTaru_c's data, by use) */
#define BT_PROFILE          0x809531E0u /* the profile BLOCK_TARU (its build first) and the unit's data after it */
#define BT_RO_5E78          0x80935E78u /* (daBlockTaru_c's rodata, by use) */
#define BT_SID_CARRY        0x809966E8u /* daBlockTaru_c StateID_Carry (sFStateID_c, its static init) */
#define BT_SID_QUIT         0x80996768u /* daBlockTaru_c StateID_Quit (sFStateID_c, its static init) */
#define BT_SID_THROW        0x80996728u /* daBlockTaru_c StateID_Throw (sFStateID_c, its static init) */
#define BT_SID_WAIT         0x809966A8u /* daBlockTaru_c StateID_Wait (sFStateID_c, its static init) */
#define BT_VTABLE           0x809532D8u /* daBlockTaru_c's vtable */
#define BWT_BSS_67B8        0x809967B8u /* (daBlockWindTag_c's bss, by use) */
#define BWT_DATA_36D8       0x809536D8u /* (daBlockWindTag_c's data, by use) */
#define BWT_PROFILE         0x80953510u /* the profile AC_BLOCK_WIND_TAG (its build first) and the unit's data after it */
#define BWT_RO_5F88         0x80935F88u /* (daBlockWindTag_c's rodata, by use) */
#define BWT_SID_MOVE        0x80996808u /* daBlockWindTag_c StateID_Move (sFStateID_c, its static init) */
#define BWT_SID_TIMINGMOVE  0x80996848u /* daBlockWindTag_c StateID_TimingMove (sFStateID_c, its static init) */
#define BWT_VTABLE          0x80953520u /* daBlockWindTag_c's vtable */
#define CD_P                0x80429E98u /* dCd_c::m_instance */
#define DAPYDEMOMNG_C_MSPINSTANCE 0x80429C94u /* daPyDemoMng_c::mspInstance */
#define DAPYMNG_C_MACTPLAYERINFO 0x80429CA8u /* daPyMng_c::mActPlayerInfo */
#define DAPYMNG_C_MNUM      0x80429CA0u /* daPyMng_c::mNum */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DEN_C_STATEID_DIEFALL 0x80357BF4u /* dEn_c::StateID_DieFall */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define DINFO_C_M_STARTGAMEINFO 0x80315B90u /* dInfo_c::m_startGameInfo */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define DSTAGEACTORMGR_C_INSTANCE 0x80429D48u /* dStageActorMgr_c::instance */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_803017D0          0x803017D0u /* (by use) */
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_8032989C          0x8032989Cu /* (by use) */
#define D_80350068          0x80350068u /* (by use) */
#define D_80352670          0x80352670u /* (by use) */
#define D_803526B0          0x803526B0u /* (by use) */
#define D_803526F0          0x803526F0u /* (by use) */
#define D_80352730          0x80352730u /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80358704          0x80358704u /* (by use) */
#define D_80358804          0x80358804u /* (by use) */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_80429010          0x80429010u /* (by use) */
#define D_80429D08          0x80429D08u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042A178          0x8042A178u /* (by use) */
#define D_8042A180          0x8042A180u /* (by use) */
#define D_8042A310          0x8042A310u /* (by use) */
#define D_8042A328          0x8042A328u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_807AF4A0          0x807AF4A0u /* (by use) */
#define D_807AF4E0          0x807AF4E0u /* (by use) */
#define D_807B4320          0x807B4320u /* (by use) */
#define D_807B43E0          0x807B43E0u /* (by use) */
#define D_807C91D0          0x807C91D0u /* (by use) */
#define D_807D26F0          0x807D26F0u /* (by use) */
#define ENEMYMNG_P          0x80429F10u /* dEnemyMng_c::m_instance */
#define FN_BJC_C4540        0x807C4540u /* bjc_c4540 (a function pointer) */
#define FN_BJC_C47E0        0x807C47E0u /* bjc_c47e0 (a function pointer) */
#define FN_BJC_C4890        0x807C4890u /* bjc_c4890 (a function pointer) */
#define FN_BJC_STATEIF3A78_DTOR 0x807C4830u /* bjc_stateIf3A78_dtor (a function pointer) */
#define FN_BKJ_D26D0        0x807D26D0u /* bkj_d26d0 (a function pointer) */
#define FN_BKP_C95E0        0x807C95E0u /* bkp_c95e0 (a function pointer) */
#define FN_BT_C18D0         0x807C18D0u /* bt_c18d0 (a function pointer) */
#define FORCE_LIST_DTOR     0x80776060u /* dWmLib::ForceInCourseList_t::~ForceInCourseList_t, the COLLECTION_COIN unit's copy (gm_coin_course.c) */
#define F_0                 0x80935EE0u /* 0f */
#define F_0_5               0x8093617Cu /* 0.5f */
#define F_0_5FA0            0x80935FA0u /* 0f */
#define F_0_5_62F8          0x809362F8u /* 0.5f */
#define F_0_6018            0x80936018u /* 0f */
#define F_0_60C4            0x809360C4u /* 0f */
#define F_0_6178            0x80936178u /* 0f */
#define F_0_627C            0x8093627Cu /* 0f */
#define F_0_62E8            0x809362E8u /* 0f */
#define F_0_632C            0x8093632Cu /* 0f */
#define F_0_63A4            0x809363A4u /* 0f */
#define F_1                 0x80935F08u /* 1f */
#define F_1500              0x809362E0u /* 1500f */
#define F_1_5               0x80936010u /* 1.5f */
#define F_1_60B8            0x809360B8u /* 1f */
#define F_1_6160            0x80936160u /* 1f */
#define F_1_6184            0x80936184u /* 1f */
#define F_1_6280            0x80936280u /* 1f */
#define F_1_62E4            0x809362E4u /* 1f */
#define F_1_6328            0x80936328u /* 1f */
#define F_24                0x80936040u /* 24f */
#define F_32                0x80935F88u /* 32f */
#define F_32_6298           0x80936298u /* 32f */
#define F_3856              0x80936158u /* 3856f */
#define F_500               0x80935FA4u /* 500f */
#define F_5500              0x80935EF0u /* 5500f */
#define F_5500_619C         0x8093619Cu /* 5500f */
#define F_5500_6330         0x80936330u /* 5500f */
#define F_5500_63AC         0x809363ACu /* 5500f */
#define F_7100              0x80936180u /* 7100f */
#define KBE_BSS_6BF8        0x80996BF8u /* (daBossKoopaBGEffect_c's bss, by use) */
#define KBE_DATA_444C       0x8095444Cu /* (daBossKoopaBGEffect_c's data, by use) */
#define KBE_PROFILE         0x80954298u /* the profile AC_BOSS_KOOPA_BG_EFFECT (its build first) and the unit's data after it */
#define KBE_RO_6160         0x80936160u /* (daBossKoopaBGEffect_c's rodata, by use) */
#define KBE_SID_WAIT        0x80996C04u /* daBossKoopaBGEffect_c StateID_Wait (sFStateID_c, its static init) */
#define KBE_VTABLE          0x80954318u /* daBossKoopaBGEffect_c's vtable */
#define KRU_BSS_6F50        0x80996F50u /* (daBossKoopaRubble_c's bss, by use) */
#define KRU_DATA_53B4       0x809553B4u /* (daBossKoopaRubble_c's data, by use) */
#define KRU_DATA_53C8       0x809553C8u /* (daBossKoopaRubble_c's data, by use) */
#define KRU_DATA_5668       0x80955668u /* (daBossKoopaRubble_c's data, by use) */
#define KRU_PROFILE         0x80955360u /* the profile AC_BOSS_KOOPA_RUBBLE (its build first) and the unit's data after it */
#define KRU_RO_62E0         0x809362E0u /* (daBossKoopaRubble_c's rodata, by use) */
#define KRU_SID_WAIT        0x80996F5Cu /* daBossKoopaRubble_c StateID_Wait (sFStateID_c, its static init) */
#define KRU_VTABLE          0x80955438u /* daBossKoopaRubble_c's vtable */
#define KSC_BSS_7058        0x80997058u /* (daBossKoopaScaffold_c's bss, by use) */
#define KSC_DATA_5758       0x80955758u /* (daBossKoopaScaffold_c's data, by use) */
#define KSC_DATA_5920       0x80955920u /* (daBossKoopaScaffold_c's data, by use) */
#define KSC_PROFILE         0x809556D0u /* the profile AC_BOSS_KOOPA_SCAFFOLD (its build first) and the unit's data after it */
#define KSC_RO_6328         0x80936328u /* (daBossKoopaScaffold_c's rodata, by use) */
#define KSC_SID_FALL        0x809970A4u /* daBossKoopaScaffold_c StateID_Fall (sFStateID_c, its static init) */
#define KSC_SID_WAIT        0x80997064u /* daBossKoopaScaffold_c StateID_Wait (sFStateID_c, its static init) */
#define KSC_VTABLE          0x80955798u /* daBossKoopaScaffold_c's vtable */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define OBJ_INIT_G          0x8042CF84u /* (the static init's constant, as gm_py_demo.c names it) */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */
#define SNDSCENEMGR_P       0x8042A4A8u /* SndSceneMgr::sInstance */
#define STAGETIMER_P        0x8042A070u /* dStageTimer_c::m_instance */

/* 0x807C0E70: the profile's build (AC_BLOCK_ONEUP): new daBlockOneUp_c, its constructor inlined (the vtable 0x8095310C) */
static void b1u_build(GM_CTX) {
    I2_FN(0x807C0E70u);
    R(3) = 920;
    BL(0x807C0E88u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807C0E98u, hle___ct__13dStageActor_cFv);
        R(3) = B1U_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807C0EC0: daBlockOneUp_c::create (vtable 0x8095310C + 0x8) */
static void b1u_create(GM_CTX) {
    I2_FN(0x807C0EC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = 0x80430000u;
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, R(31) + AC_POS_X);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(6) = gm_u8(D_80429D28);
    FU(1) = fctiw_bits(F(1), 1);
    R(3) = gm_u32(R(3) - 25136);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    R(5) = gm_u32(sp + 20);
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    BL(0x807C0F14u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = 2;
        R(4) = gm_u32(R(4) - 25324);
        R(0) = gm_u8(R(4) + 0);
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 0, (uint8_t)R(0));
    } else {
        R(4) = R(31);
        R(3) = R(31) + 328;
        R(5) = B1U_RO_5E50;
        BL(0x807C0F4Cu, hle_ActivePhysics_InitWithStruct);
        R(0) = gm_u8(R(31) + 911);
        R(3) = R(31) + 328;
        gm_set_u8(R(31) + 488, (uint8_t)R(0));
        BL(0x807C0F5Cu, hle_ActivePhysics_AddToList);
        R(0) = -1;
        gm_set_u8(R(31) + 914, (uint8_t)R(0));
        R(3) = 1;
    }
}

/* 0x807C0F80: daBlockOneUp_c::execute (vtable 0x8095310C + 0x20) */
static void b1u_execute(GM_CTX) {
    I2_FN(0x807C0F80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 914);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        LFS(0, R(31) + AC_POS_Y);
        R(3) = 0x80430000u;
        LFS(1, R(31) + AC_POS_X);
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
        BL(0x807C0FE0u, hle_CoinGetBitSet__5dBg_cFUsUsi);
        R(5) = gm_u8(R(31) + 914);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24496);
        R(4) = 8;
        R(5) = (int8_t)R(5);
        R(6) = 1;
        BL(0x807C0FFCu, fn_800e25a0__11dScoreMng_cFUlii_800E24B0);
        R(3) = R(31);
        R(4) = 1;
        BL(0x807C1008u, hle_Delete__13dStageActor_cFUc);
        R(3) = 1;
    } else {
        R(4) = 0;
        BL(0x807C1018u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        R(0) = -1;
        gm_set_u8(R(31) + 914, (uint8_t)R(0));
        R(3) = 1;
    }
}

/* 0x807C1040: daBlockOneUp_c::doDelete (vtable 0x8095310C + 0x14) */
static void b1u_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807C1050: not read further (by use): no calls; fields + 4 */
static void b1u_c1050(GM_CTX) {
    I2_FN(0x807C1050u);
    R(4) = gm_u32(R(4) + 4);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u32(R(4) + 4240);
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(4) + 96);
            R(3) = R(4);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C1094u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            gm_set_u8(R(31) + 914, (uint8_t)R(0));
        }
    }
}

/* 0x807C10B0: daBlockOneUp_c::dtor (vtable 0x8095310C + 0x48) */
static void b1u_dtor(GM_CTX) {
    I2_FN(0x807C10B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807C10DCu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807C10ECu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807C1110: the profile's build (BLOCK_TARU): new daBlockTaru_c, its constructor inlined (the vtable 0x809532D8) */
static void bt_build(GM_CTX) {
    I2_FN(0x807C1110u);
    R(3) = 1712;
    BL(0x807C1134u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807C1144u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = BT_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807C1158u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x807C1168u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(30) + 1072);
        R(3) = R(28);
        BL(0x807C1174u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(29, R(30) + 1128);
        R(3) = BT_DATA_1528;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(29);
        BL(0x807C118Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(29) + 276, R(31));
        R(4) = D_8032989C;
        R(3) = R(29);
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(29) + 0, R(4));
        R(12) = gm_u32(R(29) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C11C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + 1440;
        BL(0x807C11CCu, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x807C11F0: probably a sound at a position (startSound / holdSound); calls Actor_GetVec3WithValuesAdded, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void bt_playSound_11f0(GM_CTX) {
    I2_FN(0x807C11F0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 16;
    BL(0x807C120Cu, hle_Actor_GetVec3WithValuesAdded);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 16;
    BL(0x807C1220u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 351;
    R(6) = 0;
    BL(0x807C1234u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x807C1250: probably a sound at a position (startSound / holdSound); calls Actor_GetVec3WithValuesAdded, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void bt_playSound_1250(GM_CTX) {
    I2_FN(0x807C1250u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 16;
    BL(0x807C126Cu, hle_Actor_GetVec3WithValuesAdded);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 16;
    BL(0x807C1280u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 352;
    R(6) = 0;
    BL(0x807C1294u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x807C12B0: not read further (by use): no calls */
static void bt_c12b0(GM_CTX) {
    R(4) = 0x10000u;
    R(5) = 0;
    R(0) = R(4) - 32768;
    gm_set_u32(R(3) + 1668, R(5));
    gm_set_u32(R(3) + 1672, R(5));
    gm_set_u32(R(3) + 1676, R(4));
    gm_set_u32(R(3) + 1680, R(5));
    gm_set_u32(R(3) + 1684, R(0));
    gm_set_u32(R(3) + 1688, R(0));
}

/* 0x807C12E0: not read further (by use): no calls */
static void bt_c12e0(GM_CTX) {
    R(4) = 0x10000u;
    R(0) = 12288;
    R(4) = R(4) - 16384;
    gm_set_u32(R(3) + 1676, R(4));
    gm_set_u32(R(3) + 1684, R(0));
}

/* 0x807C1300: not read further (by use): no calls; fields + 916 */
static void bt_c1300(GM_CTX) {
    I2_FN(0x807C1300u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C1330u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(30) + 909, (uint8_t)R(0));
    R(3) = R(30) + 916;
    R(4) = BT_SID_CARRY;
    gm_set_u32(R(30) + 1496, R(31));
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C1358u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807C1370: not read further (by use): no calls; fields + 112, + 116 */
static void bt_c1370(GM_CTX) {
    R(5) = gm_u32(R(4) + 4);
    R(6) = BT_RO_5E78;
    LFS(1, R(5) + 236);
    LFS(0, R(6) + 104);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(5) = ctx->cr;
    R(0) = gm_u8(R(4) + 45);
    R(5) = rotl32(R(5), 2) & 0x1u;
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    R(4) = cntlzw(R(5));
    R(0) = rotl32(R(4), 27) & 0xFFu;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 116);
    } else {
        LFS(1, R(3) + 112);
    }
    LFS(0, R(6) + 104);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(2) = FU(1) ^ 0x8000000000000000ull;
        LFS(1, R(6) + 108);
        R(0) = rotl32(R(0), 2) & 0x3FCu;
        R(3) = R(6) + 96;
        LFS(0, R(3) + R(0));
        FS(1, F(1) * F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x807C13F0: not read further (by use): calls bt_c1d90; fields + 4 */
static void bt_c13f0(GM_CTX) {
    R(4) = gm_u32(R(4) + 4);
    R(3) = gm_u32(R(3) + FB_PARAM);
    R(0) = ld16(base, (R(4) + 8));
    if (CMPU(R(0), 0x176u) != 0) return;
    R(0) = gm_u32(R(4) + 4);
    R(0) = R(0) & 0x1u;
    if (CMPU(R(0), 0x1u) != 0) return;
    hle_fn_2_545E0(ctx, base); return;
}

/* 0x807C1418: (empty; no StateID or vtable here refers to it) (by use) */
static void bt_noop_c1418(GM_CTX) {
    return;
}

/* 0x807C1420: not read further (by use): calls bt_c1d90; fields + 4 */
static void bt_c1420(GM_CTX) {
    I2_FN(0x807C1420u);
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(0) = ld16(base, (R(31) + 8));
    if (CMPU(R(0), 0x153u) == 0) {
        return;
    }
    cr_cmp_u(ctx, 0, R(0), 0x176u);
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 4);
        R(0) = R(0) & 0x1u;
        if (CMPU(R(0), 0x1u) != 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            R(3) = R(30);
            BL(0x807C1468u, hle_fn_2_545E0);
            return;
        }
    }
    if (!skip_1) {
        if (CMPU(R(0), 0x1A2u) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C1488u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BT_SID_WAIT;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C14A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C14C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BT_SID_CARRY;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C14DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(3) = R(30);
            BL(0x807C14F4u, hle_fn_2_545E0);
            return;
        }
    }
    R(0) = gm_u8(R(31) + 908);
    if (CMPU(R(0), 0x3u) == 0) {
        R(3) = R(30);
        BL(0x807C150Cu, hle_fn_2_545E0);
    }
}

/* 0x807C1530: not read further (by use): calls bt_c1d90, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, SetIceBallMissshitEffect__15EffectManager_cFP7mVec3_c, fn_80056BD0, testFlag__10daPlBase_cFi ..; fields + 4, + 80, + 161 */
static void bt_c1530(GM_CTX) {
    I2_FN(0x807C1530u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    NV_R(29, R(3));
    R(0) = gm_u8(R(30) + 908);
    NV_R(24, R(4));
    NV_R(28, BT_RO_5E78);
    if (CMPU(R(0), 0x1u) != 0) {
        R(0) = ld16(base, (R(30) + 8));
        if (CMPU(R(0), 0x1A2u) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C17BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BT_SID_WAIT;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C17D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(11) = sp + 80;
                return;
            }
            R(3) = R(31);
            BL(0x807C17ECu, hle_fn_2_545E0);
            R(11) = sp + 80;
            return;
        }
        if (CMPU(R(0), 0x176u) == 0) {
            R(0) = gm_u32(R(30) + 4);
            R(0) = R(0) & 0x1u;
            if (CMPU(R(0), 0x1u) != 0) {
                R(11) = sp + 80;
                return;
            }
            R(3) = R(31);
            BL(0x807C1810u, hle_fn_2_545E0);
            R(11) = sp + 80;
            return;
        }
        R(0) = gm_u8(R(4) + 45);
        if (CMPU(R(0), 0x1u) == 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(31) + 172;
            BL(0x807C1834u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = sp + 16;
            R(4) = 614;
            R(6) = 0;
            BL(0x807C1848u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(0) = gm_u8(R(29) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(29) + 161, (uint8_t)R(0));
            R(11) = sp + 80;
            return;
        }
        if (CMPU(R(0), 0x2u) == 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(31) + 172;
            BL(0x807C1874u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(27);
            R(5) = sp + 8;
            R(4) = 617;
            R(6) = 0;
            BL(0x807C1888u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            LFS(2, R(30) + 176);
            R(3) = sp + 24;
            LFS(1, R(30) + 172);
            LFS(0, R(28) + 120);
            STFS(sp + 24, 1);
            STFS(sp + 28, 2);
            STFS(sp + 32, 0);
            BL(0x807C18A8u, SetIceBallMissshitEffect__15EffectManager_cFP7mVec3_c_800943B0);
            R(0) = gm_u8(R(29) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(29) + 161, (uint8_t)R(0));
        }
        R(11) = sp + 80;
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C157Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(24) + 45);
    NV_R(27, gm_u8(R(3) + 0));
    NV_R(26, gm_u8(R(31) + 909));
    cr_cmp_u(ctx, 0, R(0), 0x7u);
    NV_R(27, (int8_t)R(27));
    NV_R(26, (int8_t)R(26));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x807C15A0u, hle_fn_80056BD0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x807C15B0u, hle_fn_2_545E0);
            R(0) = gm_u8(R(29) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(29) + 161, (uint8_t)R(0));
            R(11) = sp + 80;
            return;
        }
    }
    if (CMPU(R(27), 0x4u) >= 0) {
        R(11) = sp + 80;
        return;
    }
    R(3) = R(31) + R(27);
    R(0) = gm_u8(R(3) + 1700);
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 80;
        return;
    }
    R(0) = 5;
    gm_set_u8(R(3) + 1700, (uint8_t)R(0));
    R(3) = R(30);
    NV_R(25, 0);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C15F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_3 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 1704);
        if (CMPS(R(0), 0) == 0) {
            skip_3 = 1;
        }
        if (!skip_3) {
            NV_R(25, 1);
            skip_3 = 1;
        }
    }
    if (!skip_3) {
        R(0) = gm_u32(R(30) + 4240);
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(30);
            R(4) = 28;
            BL(0x807C162Cu, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                NV_R(25, 1);
                skip_3 = 1;
            }
            if (!skip_3) {
                R(3) = R(29);
                R(4) = R(24);
                BL(0x807C1648u, hle_fn_2_53BC0);
                if (CMPS(R(3), 0) == 0) {
                    skip_3 = 1;
                }
                if (!skip_3) {
                    R(3) = R(30);
                    BL(0x807C1658u, hle_fn_80056BD0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(25, 2);
                        skip_3 = 1;
                    }
                    if (!skip_3) {
                        NV_R(25, 1);
                        skip_3 = 1;
                    }
                }
            }
        }
        if (!skip_3) {
            R(3) = R(29);
            R(4) = R(24);
            BL(0x807C167Cu, hle_fn_2_53BC0);
            if (CMPS(R(3), 0) != 0) {
                NV_R(25, 1);
            }
        }
    }
    if (CMPS(R(25), 0) != 0) {
        if (CMPS(R(25), 2) == 0) {
            R(3) = R(31);
            BL(0x807C16A0u, hle_fn_2_53AA0);
            R(3) = 0x80430000u;
            LFS(2, R(28) + 112);
            LFS(1, D_8042A310);
            LFS(0, R(28) + 116);
            FS(1, F(2) + F(1));
            FS(1, F(1) * F(0));
        } else {
            R(3) = R(31);
            BL(0x807C16C4u, hle_fn_2_53A40);
            R(3) = 0x80430000u;
            LFS(1, R(28) + 112);
            LFS(0, D_8042A310);
            FS(1, F(1) + F(0));
        }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        LFS(2, R(30) + 268);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 1020);
        R(5) = 0;
        R(6) = 2;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C16F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 80;
        return;
    }
    if (CMPU(R(26), 0x4u) < 0) {
        if (CMPS(R(26), R(27)) == 0) {
            R(0) = gm_u8(R(31) + 840);
            R(3) = 0;
            LFS(1, R(29) + 80);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int skip_4 = 0;
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(28) + 104);
                if (!wm_fle(GM_PASS, 1, 0)) {
                    skip_4 = 1;
                }
                if (!skip_4) {
                    R(3) = 1;
                    skip_4 = 1;
                }
            }
            if (!skip_4) {
                LFS(0, R(28) + 104);
                if (wm_fge(GM_PASS, 1, 0)) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(4) = R(31);
                R(5) = 5;
                R(12) = gm_u32(R(12) + 1012);
                ctx->ctr = R(12);
                { ctx->lr = 0x807C1770u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(11) = sp + 80;
                return;
            }
        }
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(4) = R(31);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C1790u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807C1798u, hle_fn_2_545E0);
    R(11) = sp + 80;
}

/* 0x807C18D0: not read further (by use): calls bt_c1d90 */
static void bt_c18d0(GM_CTX) {
    I2_FN(0x807C18D0u);
    NV_R(31, R(3));
    R(0) = ld16(base, (R(4) + 8));
    if (CMPU(R(0), 0x1A2u) == 0) {
        R(12) = gm_u32(R(4) + 916);
        R(3) = R(4) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C1904u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BT_SID_WAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C191Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        BL(0x807C1934u, hle_fn_2_545E0);
        return;
    }
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(4) + 96);
    R(3) = R(4);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C1960u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 5;
        gm_set_u8(R(31) + 1704, (uint8_t)R(0));
    }
}

/* 0x807C1990: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void bt_createModel_1990(GM_CTX) {
    I2_FN(0x807C1990u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, BT_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807C19D0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 120;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 144;
    R(3) = R(3) + 4;
    BL(0x807C19E8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) + 144;
    BL(0x807C19F8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807C1A1Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x807C1A24u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 156;
    BL(0x807C1A30u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1072;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 976;
    R(7) = 0;
    BL(0x807C1A50u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 976;
    BL(0x807C1A58u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807C1A80: probably the model's matrix (setDrawMatrix / calcWorld); calls bt_c1f10, Actor_GetVec3WithValuesAdded, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs ..; fields + 208, + 212, + 216, + 256, + 258, + 260, + 916, + 1694 (by use) */
static void bt_calcModel_1a80(GM_CTX) {
    I2_FN(0x807C1A80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807C1AA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BT_SID_CARRY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C1AC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31);
        R(3) = sp + 40;
        BL(0x807C1ADCu, hle_fn_2_54760);
        LFS(1, sp + 44);
        LFS(0, sp + 48);
        LFS(2, sp + 40);
        STFS(sp + 56, 1);
        STFS(sp + 60, 0);
        STFS(sp + 52, 2);
        STFS(R(31) + AC_POS_X, 2);
        LFS(0, R(31) + 208);
        LFS(1, sp + 56);
        STFS(R(31) + AC_POS_Y, 1);
        LFS(1, sp + 52);
        LFS(2, sp + 56);
        FS(0, F(1) + F(0));
        LFS(1, sp + 60);
        STFS(sp + 52, 0);
        LFS(0, R(31) + 212);
        FS(0, F(2) + F(0));
        STFS(sp + 56, 0);
        LFS(0, R(31) + 216);
        FS(0, F(1) + F(0));
        STFS(sp + 60, 0);
    } else {
        R(4) = R(31);
        R(3) = sp + 28;
        BL(0x807C1B40u, hle_Actor_GetVec3WithValuesAdded);
        LFS(2, sp + 28);
        LFS(1, sp + 32);
        LFS(0, sp + 36);
        STFS(sp + 52, 2);
        STFS(sp + 56, 1);
        STFS(sp + 60, 0);
    }
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = sp + 52;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    R(5) = 1;
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    st16(base, sp + 24, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + 1694));
    st16(base, sp + 24, R(0));
    BL(0x807C1B88u, hle_fn_80064AF0);
    LFS(1, sp + 52);
    R(3) = R(31) + 124;
    LFS(2, sp + 56);
    LFS(3, sp + 60);
    BL(0x807C1B9Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807C1BB0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807C1BC4u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807C1BD8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807C1BE4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807C1BF0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x807C1BFCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x807C1C10: not read further (by use): calls Actor_GetVec3WithValuesAdded, getUnitType__5dBc_cFffUc, getUnitKind__5dBc_cFffUc; fields + 911 */
static void bt_c1c10(GM_CTX) {
    I2_FN(0x807C1C10u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = sp + 8;
    R(4) = R(30);
    BL(0x807C1C34u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    LFS(2, sp + 12);
    R(3) = gm_u8(R(30) + 911);
    BL(0x807C1C44u, hle_getUnitType__5dBc_cFffUc);
    NV_R(31, R(3));
    LFS(1, sp + 8);
    LFS(2, sp + 12);
    R(3) = gm_u8(R(30) + 911);
    BL(0x807C1C58u, hle_getUnitKind__5dBc_cFffUc);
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

/* 0x807C1C90: not read further (by use): calls Actor_GetVec3WithValuesAdded; fields + 1128 */
static void bt_c1c90(GM_CTX) {
    I2_FN(0x807C1C90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x807C1CB0u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80930000u;
    LFS(0, F_5500);
    R(3) = R(31) + 1128;
    STFS(sp + 16, 0);
    R(4) = BT_DATA_3288;
    R(6) = sp + 8;
    R(5) = 0;
    R(12) = gm_u32(R(31) + 1128);
    R(7) = 0;
    R(8) = 0;
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C1CE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807C1D00: not read further (by use): calls testFlag__10daPlBase_cFi; fields + 1452 */
static void bt_c1d00(GM_CTX) {
    I2_FN(0x807C1D00u);
    NV_R(31, gm_u32(R(3) + 1452));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_5 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 908);
            if (CMPU(R(0), 0x1u) != 0) {
                if (CMPU(R(0), 0x2u) != 0) {
                    skip_5 = 1;
                }
            }
            if (!skip_5) {
                R(0) = gm_u32(R(3) + 4308);
                R(0) = R(0) & 0x2u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 1;
                    return;
                }
                R(4) = 28;
                BL(0x807C1D54u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 1;
                    return;
                }
            }
        }
        NV_R(31, gm_u32(R(31) + 108));
    }
    R(3) = 0;
}

/* 0x807C1D90: not read further (by use): calls release__9dBg_ctr_cFv */
static void bt_c1d90(GM_CTX) {
    I2_FN(0x807C1D90u);
    NV_R(31, R(3));
    R(3) = R(3) + 1440;
    BL(0x807C1DACu, hle_release__9dBg_ctr_cFv);
    R(0) = 1;
    gm_set_u8(R(31) + 1696, (uint8_t)R(0));
}

/* 0x807C1DD0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, Delete__13dStageActor_cFUc; fields + 172, + 176, + 208, + 212 (by use) */
static void bt_playSound_1dd0(GM_CTX) {
    I2_FN(0x807C1DD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80430000u;
    NV_R(27, R(3));
    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
    NV_R(29, BT_BSS_6678);
    NV_R(30, BT_PROFILE);
    NV_R(31, BT_RO_5E78);
    R(3) = sp + 8;
    R(4) = R(27) + AC_POS_X;
    BL(0x807C1E14u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 8;
    R(4) = 719;
    R(6) = 0;
    BL(0x807C1E28u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    LFS(3, R(27) + AC_POS_Y);
    LFS(0, R(27) + 212);
    R(0) = gm_u8(R(29) + 288);
    FS(3, F(3) + F(0));
    LFS(2, R(27) + AC_POS_X);
    LFS(1, R(27) + 208);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    LFS(0, R(31) + 120);
    FS(1, F(2) + F(1));
    STFS(sp + 20, 3);
    STFS(sp + 16, 1);
    STFS(sp + 24, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 124);
        R(3) = R(29) + 292;
        R(0) = 1;
        STFS(R(29) + 292, 0);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 0);
        gm_set_u8(R(29) + 288, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(29) + 304);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 128);
        R(3) = R(29) + 308;
        R(0) = 1;
        STFS(R(29) + 308, 0);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 0);
        gm_set_u8(R(29) + 304, (uint8_t)R(0));
    }
    R(3) = R(30) + 184;
    R(5) = sp + 16;
    R(7) = R(29) + 292;
    R(4) = 0;
    R(6) = 0;
    BL(0x807C1EB8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(30) + 204;
    R(5) = sp + 16;
    R(7) = R(29) + 308;
    R(4) = 0;
    R(6) = 0;
    BL(0x807C1ED0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(30) + 224;
    R(5) = sp + 16;
    R(7) = R(29) + 292;
    R(4) = 0;
    R(6) = 0;
    BL(0x807C1EE8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(27);
    R(4) = 0;
    BL(0x807C1EF4u, hle_Delete__13dStageActor_cFUc);
    R(11) = sp + 64;
}

/* 0x807C1F10: not read further (by use): calls getPlayer__9daPyMng_cFi, testFlag__10daPlBase_cFi, fn_8012DE80, PSMTXTrans_801C0BD0, fn_80056E30, PSMTXConcat_801C0540 .. */
static void bt_c1f10(GM_CTX) {
    I2_FN(0x807C1F10u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = gm_u8(R(4) + 909);
    R(3) = (int8_t)R(3);
    BL(0x807C1F3Cu, hle_getPlayer__9daPyMng_cFi);
    NV_R(31, R(3));
    R(4) = 4;
    BL(0x807C1F48u, hle_testFlag__10daPlBase_cFi);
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
        BL(0x807C1F78u, hle_fn_8012DE80);
        LFS(1, sp + 8);
        R(3) = sp + 32;
        LFS(2, sp + 12);
        LFS(3, sp + 16);
        BL(0x807C1F8Cu, PSMTXTrans_801C0BD0);
        R(3) = R(31);
        BL(0x807C1F94u, hle_fn_80056E30);
        R(4) = R(3);
        R(3) = sp + 32;
        R(5) = R(3);
        R(4) = R(4) + 264;
        BL(0x807C1FA8u, PSMTXConcat_801C0540);
        R(3) = sp + 32;
        R(4) = sp + 20;
        BL(0x807C1FB4u, hle_fn_8016F130);
        LFS(0, sp + 28);
        LFS(1, sp + 24);
        LFS(2, sp + 20);
        STFS(R(29) + 0, 2);
        STFS(R(29) + FB_PARAM, 1);
        STFS(R(29) + FB_PROF_NAME, 0);
    }
}

/* 0x807C1FF0: not read further (by use): no calls; fields + 1704 */
static void bt_c1ff0(GM_CTX) {
    R(4) = R(3) + 1700;
    R(5) = R(3) + 1704;
    for (;;) {
        R(6) = gm_u8(R(4) + 0);
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(6) - 1;
            gm_set_u8(R(4) + 0, (uint8_t)R(0));
        }
        R(4) = R(4) + 1;
        if (CMPU(R(4), R(5)) >= 0) break;
        GM_LOOP();
    }
    R(4) = gm_u8(R(3) + 1704);
    if (CMPS(R(4), 0) == 0) return;
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1704, (uint8_t)R(0));
}

/* 0x807C2030: not read further (by use): calls checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c; fields + 172, + 180, + 911 */
static void bt_c2030(GM_CTX) {
    I2_FN(0x807C2030u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80990000u;
    R(8) = BT_RO_5E78;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    LFS(2, R(8) + 144);
    LFS(0, BT_BSS_6690);
    R(6) = R(8) + 136;
    LFS(1, R(8) + 148);
    R(9) = R(3);
    FS(2, F(2) + F(0));
    LFS(3, R(4) + 364);
    LFS(0, R(6) + R(0));
    R(5) = 0;
    FS(4, F(1) * F(3));
    LFS(1, R(3) + AC_POS_X);
    FS(2, F(2) * F(0));
    LFS(3, R(3) + AC_POS_Z);
    FS(0, F(4) * F(0));
    R(7) = 1;
    R(3) = sp + 20;
    R(8) = 0;
    FS(4, F(1) + F(2));
    LFS(2, R(4) + 188);
    LFS(1, R(4) + 212);
    R(4) = sp + 8;
    FS(1, F(2) + F(1));
    STFS(sp + 20, 4);
    FS(0, F(4) + F(0));
    STFS(sp + 24, 1);
    STFS(sp + 28, 3);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 3);
    R(6) = gm_u8(R(9) + 911);
    BL(0x807C20C8u, checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c_80075FD0);
}

/* 0x807C20E0: not read further (by use): calls bt_c2030, fn_80075230; fields + 172, + 1460 */
static void bt_c20e0(GM_CTX) {
    I2_FN(0x807C20E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(5) + 0, R(0));
    }
    NV_R(28, gm_u32(R(3) + 1460));
    NV_R(29, 0);
    NV_R(30, 1);
    NV_R(31, 2);
    for (;;) {
        if (CMPS(R(28), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(28) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        int skip_6 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(4) + 908);
            if (CMPU(R(0), 0x1u) != 0) {
                if (CMPU(R(0), 0x2u) != 0) {
                    skip_6 = 1;
                }
            }
            if (!skip_6) {
                if (CMPS(R(26), 0) == 0) {
                    LFS(1, R(4) + 172);
                    LFS(0, R(25) + AC_POS_X);
                    if (wm_fge(GM_PASS, 1, 0)) {
                        if (CMPS(R(27), 0) != 0) {
                            R(0) = gm_u32(R(4) + 4308);
                            R(0) = R(0) & 0x40u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                gm_set_u32(R(27) + 0, R(30));
                                R(3) = R(25);
                                R(5) = R(26);
                                BL(0x807C2184u, hle_fn_2_54880);
                                if (CMPS(R(3), 0) != 0) {
                                    gm_set_u32(R(27) + 0, R(31));
                                }
                            }
                        }
                        NV_R(29, 1);
                    }
                } else {
                    LFS(1, R(4) + 172);
                    LFS(0, R(25) + AC_POS_X);
                    if (wm_fle(GM_PASS, 1, 0)) {
                        if (CMPS(R(27), 0) != 0) {
                            R(0) = gm_u32(R(4) + 4308);
                            R(0) = R(0) & 0x20u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                gm_set_u32(R(27) + 0, R(30));
                                R(3) = R(25);
                                R(5) = R(26);
                                BL(0x807C21D0u, hle_fn_2_54880);
                                if (CMPS(R(3), 0) != 0) {
                                    gm_set_u32(R(27) + 0, R(31));
                                }
                            }
                        }
                        NV_R(29, 1);
                    }
                }
            }
        }
        R(3) = R(28);
        R(4) = R(25) + 1440;
        BL(0x807C21ECu, fn_80075230);
        NV_R(28, R(3));
    }
    R(11) = sp + 48;
    R(3) = R(29);
}

/* 0x807C2220: not read further (by use): calls checkWater__5dBc_cFffUcPf, checkWaterDepth__5dBc_cFffUcUcPf, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, setWaterInWave__5dBg_cFffUc; fields + 172, + 176, + 232, + 236, + 721, + 911, + 1699 */
static void bt_c2220(GM_CTX) {
    I2_FN(0x807C2220u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, BT_RO_5E78);
    R(0) = gm_u8(R(3) + 1699);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(30) + 104);
        R(4) = sp + 8;
        STFS(sp + 8, 0);
        LFS(2, R(30) + 152);
        LFS(0, R(3) + 176);
        LFS(1, R(3) + 172);
        FS(2, F(2) + F(0));
        R(3) = gm_u8(R(3) + 911);
        BL(0x807C2274u, checkWater__5dBc_cFffUcPf_80075270);
        R(0) = R(3) - 1;
        if (CMPU(R(0), 0x1u) <= 0) {
            LFS(1, R(31) + AC_POS_X);
            R(5) = 0;
            LFS(2, sp + 8);
            LFS(0, R(30) + 156);
            STFS(sp + 100, 1);
            STFS(sp + 104, 2);
            STFS(sp + 108, 0);
            R(3) = gm_u8(R(31) + 911);
            R(4) = gm_u8(R(31) + 721);
            BL(0x807C22A8u, checkWaterDepth__5dBc_cFffUcUcPf_80076530);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
            R(5) = 0;
            if (CR_BIT(ctx, 0)) {
                R(5) = 1;
            }
            R(0) = gm_u8(R(31) + 911);
            R(3) = 0x80430000u;
            LFS(0, R(30) + 144);
            R(4) = sp + 100;
            R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
            STFS(sp + 64, 0);
            R(3) = gm_u32(R(3) - 24856);
            R(5) = R(5) | R(0);
            STFS(sp + 68, 0);
            R(7) = sp + 64;
            R(6) = -1;
            STFS(sp + 72, 0);
            BL(0x807C22ECu, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
            R(4) = 0x80430000u;
            R(3) = sp + 32;
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = sp + 100;
            BL(0x807C2300u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = sp + 32;
            R(4) = 642;
            R(6) = 0;
            BL(0x807C2314u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(3) = 0x80430000u;
            LFS(1, sp + 100);
            R(3) = gm_u32(R(3) - 25136);
            R(4) = 4;
            LFS(2, sp + 104);
            BL(0x807C232Cu, hle_setWaterInWave__5dBg_cFffUc);
            LFS(2, R(31) + AC_SPEED_X);
            LFS(1, R(30) + 168);
            LFS(3, R(30) + 164);
            FS(1, F(2) * F(1));
            LFS(0, R(31) + AC_SPEED_Y);
            LFS(2, R(30) + 160);
            cr_fcmp(ctx, 0, F(0), F(3));
            STFS(R(31) + AC_ACCEL_Y, 2);
            STFS(R(31) + AC_SPEED_MAX_Y, 3);
            STFS(R(31) + AC_SPEED_X, 1);
            if (CR_BIT(ctx, 0)) {
                STFS(R(31) + AC_SPEED_Y, 3);
            }
            R(0) = 1;
            gm_set_u8(R(31) + 1699, (uint8_t)R(0));
        } else {
            if (CMPS(R(3), 4) == 0) {
                LFS(0, R(31) + AC_POS_X);
                R(3) = 0x80430000u;
                LFS(2, sp + 8);
                R(4) = sp + 88;
                LFS(1, R(30) + 156);
                R(7) = sp + 52;
                STFS(sp + 88, 0);
                R(6) = -1;
                LFS(0, R(30) + 144);
                STFS(sp + 92, 2);
                R(3) = gm_u32(R(3) - 24856);
                STFS(sp + 96, 1);
                R(0) = gm_u8(R(31) + 911);
                R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
                STFS(sp + 52, 0);
                R(5) = R(0) | 0x7u;
                STFS(sp + 56, 0);
                STFS(sp + 60, 0);
                BL(0x807C23BCu, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
                R(4) = 0x80430000u;
                R(3) = sp + 24;
                NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = sp + 88;
                BL(0x807C23D0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(29);
                R(5) = sp + 24;
                R(4) = 643;
                R(6) = 0;
                BL(0x807C23E4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                R(3) = 0x80430000u;
                LFS(1, sp + 88);
                R(3) = gm_u32(R(3) - 25136);
                R(4) = 6;
                LFS(2, sp + 92);
                BL(0x807C23FCu, hle_setWaterInWave__5dBg_cFffUc);
                R(0) = 1;
                gm_set_u8(R(31) + 1699, (uint8_t)R(0));
            } else {
                if (CMPS(R(3), 3) == 0) {
                    LFS(0, R(31) + AC_POS_X);
                    R(3) = 0x80430000u;
                    LFS(2, sp + 8);
                    R(4) = sp + 76;
                    LFS(1, R(30) + 156);
                    R(7) = sp + 40;
                    STFS(sp + 76, 0);
                    R(6) = -1;
                    LFS(0, R(30) + 144);
                    STFS(sp + 80, 2);
                    R(3) = gm_u32(R(3) - 24856);
                    STFS(sp + 84, 1);
                    R(0) = gm_u8(R(31) + 911);
                    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
                    STFS(sp + 40, 0);
                    R(5) = R(0) | 0x5u;
                    STFS(sp + 44, 0);
                    STFS(sp + 48, 0);
                    BL(0x807C245Cu, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
                    R(4) = 0x80430000u;
                    R(3) = sp + 16;
                    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(4) = sp + 76;
                    BL(0x807C2470u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(29);
                    R(5) = sp + 16;
                    R(4) = 644;
                    R(6) = 0;
                    BL(0x807C2484u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    R(3) = 0x80430000u;
                    LFS(1, sp + 76);
                    R(3) = gm_u32(R(3) - 25136);
                    R(4) = 6;
                    LFS(2, sp + 80);
                    BL(0x807C249Cu, hle_setWaterInWave__5dBg_cFffUc);
                    R(0) = 1;
                    gm_set_u8(R(31) + 1699, (uint8_t)R(0));
                }
            }
        }
    }
}

/* 0x807C24C0: daBlockTaru_c::create (vtable 0x809532D8 + 0x8) */
static void bt_create(GM_CTX) {
    I2_FN(0x807C24C0u);
    gptr sp = gm_frame_sp;
    R(0) = -1;
    NV_R(31, BT_RO_5E78);
    LFS(0, R(31) + 172);
    NV_R(30, BT_BSS_6678);
    NV_R(29, R(3));
    STFS(R(3) + AC_POS_Z, 0);
    gm_set_u8(R(3) + 909, (uint8_t)R(0));
    BL(0x807C2500u, hle_fn_2_541E0);
    LFS(2, R(31) + 104);
    LFS(1, R(31) + 176);
    R(4) = R(29);
    LFS(0, R(31) + 180);
    R(3) = R(29) + 328;
    STFS(R(29) + 800, 2);
    R(5) = BT_DATA_31EC;
    STFS(R(29) + 804, 1);
    STFS(R(29) + 792, 0);
    STFS(R(29) + 796, 0);
    STFS(R(29) + 208, 2);
    STFS(R(29) + 212, 1);
    STFS(R(29) + 216, 2);
    BL(0x807C253Cu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x807C2544u, hle_ActivePhysics_AddToList);
    R(3) = R(29);
    BL(0x807C254Cu, hle_fn_2_53B00);
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(31) + 56;
    R(6) = R(29) + 1668;
    R(7) = R(29) + 1680;
    BL(0x807C2564u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(3, R(30) + 8);
    R(3) = R(30) + 0;
    LFS(2, R(3) + 4);
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    LFS(4, R(31) + 104);
    R(4) = R(29);
    R(3) = R(29) + 1440;
    R(5) = FN_BT_C18D0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    BL(0x807C25A0u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = gm_u8(R(29) + 911);
    R(0) = 2049;
    gm_set_u8(R(29) + 1662, (uint8_t)R(3));
    R(3) = R(29) + 1440;
    gm_set_u32(R(29) + 1648, R(0));
    BL(0x807C25B8u, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(4) = R(30) + 48;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C25D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807C25F0: daBlockTaru_c::execute (vtable 0x809532D8 + 0x20) */
static void bt_execute(GM_CTX) {
    I2_FN(0x807C25F0u);
    NV_R(31, R(3));
    BL(0x807C2608u, hle_fn_2_54840);
    R(3) = R(31);
    BL(0x807C2610u, hle_fn_2_54550);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x807C2620u, hle_fn_2_545E0);
    }
    R(0) = gm_u8(R(31) + 1696);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BT_SID_QUIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C2648u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x807C265Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C2680u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1440;
    BL(0x807C2688u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x807C2690u, hle_fn_2_54460);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x807C26A0u, hle_fn_2_544E0);
    }
    R(3) = 1;
}

/* 0x807C26C0: daBlockTaru_c::draw (vtable 0x809532D8 + 0x2C) */
static void bt_draw(GM_CTX) {
    I2_FN(0x807C26C0u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C26DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807C26F0: daBlockTaru_c::doDelete (vtable 0x809532D8 + 0x14) */
static void bt_doDelete(GM_CTX) {
    I2_FN(0x807C26F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x807C270Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1440;
    BL(0x807C2714u, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807C2730: daBlockTaru_c::finalUpdate (vtable 0x809532D8 + 0x5C) */
static void bt_finalUpdate(GM_CTX) {
    hle_fn_2_542D0(ctx, base); return;
}

/* 0x807C2740: not read further (by use): no calls; fields + 916 */
static void bt_c2740(GM_CTX) {
    I2_FN(0x807C2740u);
    NV_R(31, BT_RO_5E78);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807C277Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BT_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C2794u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + 40;
        LFS(2, R(3) + R(0));
        R(0) = -1;
        LFS(1, R(31) + 184);
        LFS(0, R(31) + 104);
        R(3) = R(29) + 916;
        gm_set_u8(R(29) + 909, (uint8_t)R(0));
        R(4) = BT_SID_THROW;
        gm_set_u8(R(29) + 840, (uint8_t)R(30));
        STFS(R(29) + AC_SPEED_X, 2);
        STFS(R(29) + AC_SPEED_Y, 1);
        STFS(R(29) + AC_SPEED_Z, 0);
        R(12) = gm_u32(R(29) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C27ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x807C2820: daBlockTaru_c::initializeState_Wait (its StateID's, sinit) */
static void bt_initializeState_Wait(GM_CTX) {
    R(4) = BT_RO_5E78;
    LFS(2, R(4) + 104);
    LFS(1, R(4) + 188);
    LFS(0, R(4) + 192);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x807C2850: daBlockTaru_c::finalizeState_Wait (its StateID's, sinit) */
static void bt_finalizeState_Wait(GM_CTX) {
    R(5) = gm_u8(R(3) + 909);
    R(4) = 6;
    R(5) = (int8_t)R(5);
    fn_80065480(ctx, base); return;
}

/* 0x807C2860: daBlockTaru_c::executeState_Wait (its StateID's, sinit) */
static void bt_executeState_Wait(GM_CTX) {
    I2_FN(0x807C2860u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x807C2878u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807C2880u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    BL(0x807C2888u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807C28A8u, checkWall__5dBc_cFPf_8006FA40);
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
    R(4) = 6;
    STFS(sp + 12, 0);
    BL(0x807C28E0u, fn_800651C0);
}

/* 0x807C2900: daBlockTaru_c::initializeState_Carry (its StateID's, sinit) */
static void bt_initializeState_Carry(GM_CTX) {
    I2_FN(0x807C2900u);
    NV_R(31, R(3));
    BL(0x807C2918u, hle_fn_2_53B30);
    R(3) = gm_u8(R(31) + 909);
    R(6) = -16384;
    R(0) = 0;
    gm_set_u8(R(31) + 644, (uint8_t)R(3));
    R(4) = R(31);
    R(3) = R(31) + 328;
    R(5) = BT_DATA_3210;
    st16(base, (R(31) + AC_ANGLE_X), R(6));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    BL(0x807C2944u, hle_ActivePhysics_InitWithStruct);
    R(3) = 0x80990000u;
    LFS(3, BT_BSS_6690);
    R(4) = BT_BSS_6688;
    R(3) = 0x80930000u;
    LFS(2, R(4) + 4);
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    LFS(4, F_0);
    R(3) = R(31) + 1440;
    R(4) = 0;
    BL(0x807C2970u, hle_setOfs__9dBg_ctr_cFffffP7mVec3_c);
    R(0) = gm_u32(R(31) + AC_PROPERTIES);
    R(0) = R(0) & 0xFFFFFFFDu;
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
}

/* 0x807C2990: daBlockTaru_c::finalizeState_Carry (its StateID's, sinit) */
static void bt_finalizeState_Carry(GM_CTX) {
    I2_FN(0x807C2990u);
    NV_R(31, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x807C29B0u, hle_getPlayer__9daPyMng_cFi);
    R(4) = R(31);
    BL(0x807C29B8u, hle_fn_8012E510);
    R(4) = gm_u32(R(31) + 300);
    R(3) = R(31);
    R(0) = gm_u32(R(31) + AC_PROPERTIES);
    R(4) = R(4) & 0xFFFFFFFCu;
    gm_set_u32(R(31) + 300, R(4));
    R(0) = R(0) | 0x2u;
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    BL(0x807C29D8u, hle_fn_2_53B00);
}

/* 0x807C29F0: daBlockTaru_c::executeState_Carry (its StateID's, sinit) */
static void bt_executeState_Carry(GM_CTX) {
    I2_FN(0x807C29F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, BT_RO_5E78);
    NV_R(30, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x807C2A20u, hle_getPlayer__9daPyMng_cFi);
    NV_R(29, R(3));
    BL(0x807C2A28u, hle_fn_80129910);
    R(0) = gm_u32(R(30) + 300);
    R(4) = (int16_t)ld16(base, (R(29) + 258));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    R(3) = R(3) + R(4);
    R(0) = R(3) + 16384;
    st16(base, (R(30) + 1694), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 304);
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
        R(5) = R(31) + 40;
        LFS(2, R(31) + 196);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(29) + 232);
        R(3) = R(30) + 916;
        LFS(1, R(31) + 184);
        R(4) = BT_SID_THROW;
        FS(3, F(2) * F(0));
        LFS(0, R(31) + 104);
        LFS(2, R(5) + R(0));
        STFS(R(30) + AC_SPEED_Y, 1);
        FS(1, F(2) + F(3));
        STFS(R(30) + AC_SPEED_Z, 0);
        STFS(R(30) + AC_SPEED_X, 1);
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C2A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(29);
    R(4) = 70;
    BL(0x807C2AA8u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    LFS(2, R(29) + 200);
    LFS(0, R(31) + 104);
    LFS(1, R(29) + 204);
    LFS(3, R(29) + 196);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    if (CR_BIT(ctx, 1)) {
        R(3) = R(30) + 492;
        R(4) = 0;
        BL(0x807C2AE0u, checkHead__5dBc_cFUl_8006EF40);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = BT_SID_QUIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807C2B04u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    LFS(1, sp + 12);
    LFS(0, R(31) + 104);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(3) = R(30) + 492;
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(4) = sp + 12;
    R(0) = cntlzw(R(0));
    NV_R(29, rotl32(R(0), 27) & 0x7FFFFFFu);
    BL(0x807C2B34u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(5) = R(29) ^ 0x1u;
        LFS(2, R(31) + 200);
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + 48;
        LFS(3, R(3) + R(0));
        R(0) = 1;
        LFS(1, R(31) + 204);
        LFS(0, R(31) + 104);
        R(3) = R(30) + 916;
        gm_set_u8(R(30) + 840, (uint8_t)R(5));
        R(4) = BT_SID_THROW;
        STFS(R(30) + AC_ACCEL_Y, 2);
        STFS(R(30) + AC_SPEED_X, 3);
        STFS(R(30) + AC_SPEED_Y, 1);
        STFS(R(30) + AC_SPEED_Z, 0);
        gm_set_u8(R(30) + 1697, (uint8_t)R(0));
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C2B90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = 0;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(30);
    R(4) = R(29);
    R(5) = sp + 8;
    BL(0x807C2BACu, hle_fn_2_54930);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(sp + 8);
        if (CMPS(R(0), 0) != 0) {
            R(5) = R(29) ^ 0x1u;
            LFS(2, R(31) + 200);
            R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
            R(3) = R(31) + 48;
            LFS(3, R(3) + R(0));
            R(0) = 1;
            LFS(1, R(31) + 204);
            LFS(0, R(31) + 104);
            R(3) = R(30) + 916;
            gm_set_u8(R(30) + 840, (uint8_t)R(5));
            R(4) = BT_SID_THROW;
            STFS(R(30) + AC_ACCEL_Y, 2);
            STFS(R(30) + AC_SPEED_X, 3);
            STFS(R(30) + AC_SPEED_Y, 1);
            STFS(R(30) + AC_SPEED_Z, 0);
            gm_set_u8(R(30) + 1697, (uint8_t)R(0));
            R(12) = gm_u32(R(30) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C2C14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807C2C30: daBlockTaru_c::initializeState_Throw (its StateID's, sinit) */
static void bt_initializeState_Throw(GM_CTX) {
    I2_FN(0x807C2C30u);
    gptr sp = gm_frame_sp;
    R(4) = BT_DATA_327C;
    NV_R(31, R(3));
    R(3) = R(3) + 1004;
    BL(0x807C2C54u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1072;
    R(4) = R(31) + 1008;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x807C2C6Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80930000u;
    R(3) = R(31) + 1008;
    LFS(1, F_0);
    R(4) = R(31) + 1072;
    BL(0x807C2C80u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80930000u;
    R(3) = R(31) + 1072;
    LFS(1, F_1);
    BL(0x807C2C90u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 0;
    R(3) = -16384;
    st16(base, (R(31) + AC_ANGLE_X), R(3));
    R(4) = R(31);
    R(3) = R(31) + 328;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(5) = BT_DATA_3234;
    st16(base, (R(31) + 1694), R(0));
    BL(0x807C2CB8u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 1440;
    BL(0x807C2CC0u, hle_release__9dBg_ctr_cFv);
    R(6) = gm_u8(R(31) + 909);
    R(6) = (int8_t)R(6);
    if (CMPU(R(6), 0x4u) < 0) {
        R(5) = gm_u32(R(31) + 1668);
        R(3) = R(31) + R(6);
        R(4) = gm_u32(R(31) + 1680);
        R(0) = 30;
        R(5) = R(5) | 0x9C0000u;
        gm_set_u8(R(31) + 644, (uint8_t)R(6));
        R(4) = R(4) | 0x9C0000u;
        gm_set_u32(R(31) + 1668, R(5));
        gm_set_u32(R(31) + 1680, R(4));
        gm_set_u8(R(3) + 1700, (uint8_t)R(0));
    } else {
        R(0) = -1;
        gm_set_u8(R(31) + 644, (uint8_t)R(0));
    }
    R(0) = 0;
    st16(base, (R(31) + 1692), R(0));
    gm_set_u8(R(31) + 1698, (uint8_t)R(0));
    gm_set_u8(R(31) + 1699, (uint8_t)R(0));
}

/* 0x807C2D30: daBlockTaru_c::finalizeState_Throw (its StateID's, sinit) */
static void bt_finalizeState_Throw(GM_CTX) {
    return;
}

/* 0x807C2D40: daBlockTaru_c::executeState_Throw (its StateID's, sinit) */
static void bt_executeState_Throw(GM_CTX) {
    I2_FN(0x807C2D40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(12) = gm_u32(R(3) + 1008);
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 28);
    NV_R(28, BT_RO_5E78);
    ctx->ctr = R(12);
    R(3) = R(3) + 1008;
    { ctx->lr = 0x807C2D74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807C2D7Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807C2D84u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x807C2D8Cu, hle_fn_2_54A70);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807C2D98u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807C2DA4u, checkWall__5dBc_cFPf_8006FA40);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = R(31) + 492;
    NV_R(29, rotl32(R(0), 1) & 0x1u);
    BL(0x807C2DB8u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 1697);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = BT_SID_QUIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807C2DE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 64;
            return;
        }
        LFS(0, R(28) + 104);
        R(4) = 0x80990000u;
        STFS(R(31) + AC_SPEED_Y, 0);
        NV_R(30, 0x80430000u);
        LFS(2, R(28) + 212);
        R(3) = sp + 16;
        LFS(0, BT_BSS_6678);
        R(4) = R(31) + AC_POS_X;
        LFS(1, R(28) + 208);
        FS(2, F(2) * F(0));
        LFS(0, R(31) + AC_SPEED_X);
        NV_R(28, gm_u32(R(31) + 0));
        FS(1, F(1) / F(2));
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 28);
        st16(base, (R(31) + 1692), R(0));
        NV_R(27, gm_u32(R(30) - 25248));
        BL(0x807C2E3Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(27);
        R(5) = R(28);
        R(6) = sp + 16;
        R(4) = 718;
        R(7) = 0;
        BL(0x807C2E54u, fn_80199390);
        R(0) = gm_u8(R(31) + 1698);
        if (CMPS(R(0), 0) == 0) {
            NV_R(27, gm_u32(R(30) - 25248));
            R(3) = sp + 8;
            R(4) = R(31) + AC_POS_X;
            BL(0x807C2E70u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(27);
            R(5) = sp + 8;
            R(4) = 720;
            R(6) = 0;
            BL(0x807C2E84u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(0) = 1;
        gm_set_u8(R(31) + 1698, (uint8_t)R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(31) + 1698, (uint8_t)R(0));
    }
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(0) = (int16_t)ld16(base, (R(31) + 1692));
    R(0) = R(3) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BT_SID_QUIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C2ECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 64;
}

/* 0x807C2EF0: daBlockTaru_c::initializeState_Quit (its StateID's, sinit) */
static void bt_initializeState_Quit(GM_CTX) {
    hle_fn_2_54620(ctx, base); return;
}

/* 0x807C2F00: daBlockTaru_c::finalizeState_Quit (its StateID's, sinit) */
static void bt_finalizeState_Quit(GM_CTX) {
    return;
}

/* 0x807C2F10: daBlockTaru_c::executeState_Quit (its StateID's, sinit) */
static void bt_executeState_Quit(GM_CTX) {
    return;
}

/* 0x807C2F20: daBlockTaru_c::setSpinLiftUpActor (vtable 0x809532D8 + 0x78) */
static void bt_setSpinLiftUpActor(GM_CTX) {
    hle_fn_2_53B50(ctx, base); return;
}

/* 0x807C2F30: daBlockTaru_c::isSpinLiftUpEnable (vtable 0x809532D8 + 0x74) */
static void bt_isSpinLiftUpEnable(GM_CTX) {
    I2_FN(0x807C2F30u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C2F4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BT_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C2F64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x807C2F90: daBlockTaru_c::dtor (vtable 0x809532D8 + 0x48) */
static void bt_dtor(GM_CTX) {
    I2_FN(0x807C2F90u);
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
    R(3) = R(3) + 1440;
    BL(0x807C2FC4u, hle___dt__9dBg_ctr_cFv);
    { uint32_t a_ = R(29); R(31) = a_ + 0x468u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x807C2FE4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x807C2FF8u, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807C3008u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1008;
    R(4) = -1;
    BL(0x807C3014u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x807C3020u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x807C302Cu, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807C303Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807C3060: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bt_sinit(GM_CTX) {
    I2_FN(0x807C3060u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    R(3) = BT_RO_5E78;
    LFS(5, R(3) + 216);
    NV_R(29, BT_PROFILE);
    LFS(1, R(3) + 168);
    NV_R(28, BT_BSS_6678);
    LFS(4, R(3) + 220);
    R(4) = R(29) + 496;
    LFS(3, R(3) + 224);
    FS(6, F(5) * F(1));
    LFS(0, R(3) + 108);
    FS(8, F(4) * F(1));
    R(3) = R(29) + 508;
    R(5) = R(29) + 520;
    FS(7, F(3) * F(1));
    NV_R(26, R(29) + 12);
    FS(2, F(0) + F(6));
    FS(1, F(0) + F(8));
    NV_R(31, R(29) + 48);
    NV_R(30, R(29) + 84);
    FS(0, F(0) + F(7));
    NV_R(22, R(28) + 0);
    NV_R(23, R(28) + 8);
    NV_R(24, R(28) + 16);
    NV_R(25, R(28) + 24);
    NV_R(27, gm_u32(R(29) + 496));
    R(12) = gm_u32(R(4) + 4);
    R(11) = gm_u32(R(4) + 8);
    R(4) = R(29) + 640;
    R(10) = gm_u32(R(29) + 508);
    R(9) = gm_u32(R(3) + 4);
    R(8) = gm_u32(R(3) + 8);
    R(3) = R(28) + 48;
    R(7) = gm_u32(R(29) + 520);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(28) + 0, 5);
    STFS(R(22) + 4, 5);
    STFS(R(28) + 8, 6);
    STFS(R(23) + 4, 6);
    STFS(R(28) + 16, 4);
    STFS(R(24) + 4, 3);
    STFS(R(28) + 24, 8);
    STFS(R(25) + 4, 7);
    STFS(R(26) + 4, 6);
    STFS(R(26) + 8, 2);
    STFS(R(26) + 12, 2);
    STFS(R(31) + 4, 7);
    STFS(R(31) + 8, 1);
    STFS(R(31) + 12, 0);
    STFS(R(30) + 4, 7);
    STFS(R(30) + 8, 1);
    STFS(R(30) + 12, 0);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x807C3178u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 48;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, BT_DATA_34D8);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x807C0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 13360;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 32;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 48, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807C31E0u, __register_global_object_8076D820);
    R(3) = R(29) + 532;
    R(6) = R(29) + 544;
    R(5) = R(29) + 556;
    NV_R(27, gm_u32(R(29) + 532));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 668;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 112;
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
    BL(0x807C3240u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 112;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 13360;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 96;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 112, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807C329Cu, __register_global_object_8076D820);
    R(3) = R(29) + 568;
    R(6) = R(29) + 580;
    R(5) = R(29) + 592;
    NV_R(27, gm_u32(R(29) + 568));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 700;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 176;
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
    BL(0x807C32FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 176;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 13360;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 160;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 176, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807C3358u, __register_global_object_8076D820);
    R(3) = R(29) + 604;
    R(6) = R(29) + 616;
    R(5) = R(29) + 628;
    NV_R(27, gm_u32(R(29) + 604));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 732;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 240;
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
    BL(0x807C33B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 240;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 13360;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 224;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 240, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807C3414u, __register_global_object_8076D820);
    R(11) = sp + 192;
}

/* 0x807C35B0: the profile's build (AC_BLOCK_WIND_TAG): new daBlockWindTag_c, its constructor inlined (the vtable 0x80953520) */
static void bwt_build(GM_CTX) {
    I2_FN(0x807C35B0u);
    R(3) = 1032;
    BL(0x807C35C8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807C35D8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = BWT_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807C3600: daBlockWindTag_c::create (vtable 0x80953520 + 0x8) */
static void bwt_create(GM_CTX) {
    I2_FN(0x807C3600u);
    gptr sp = gm_frame_sp;
    NV_R(31, BWT_BSS_67B8);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(4), 12) & 0xFu;
    R(6) = R(4) & 0xFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(5) = rotl32(R(4), 24) & 0xFFu;
    R(4) = rotl32(R(4), 16) & 0xFu;
    gm_set_u32(R(3) + 980, R(6));
    gm_set_u32(R(3) + 984, R(5));
    gm_set_u32(R(3) + 988, R(4));
    gm_set_u32(R(3) + 1000, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(3) + 980, R(0));
        gm_set_u32(R(3) + 984, R(0));
        gm_set_u32(R(3) + 976, R(0));
        BL(0x807C3660u, hle_fn_2_563E0);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 16;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C3680u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(31, gm_u32(sp + 12));
            R(3) = 1;
            return;
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 144;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C369Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 12));
        R(3) = 1;
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(31) + 80;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C36B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807C36D0: daBlockWindTag_c::execute (vtable 0x80953520 + 0x20) */
static void bwt_execute(GM_CTX) {
    I2_FN(0x807C36D0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C36ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807C3700: daBlockWindTag_c::doDelete (vtable 0x80953520 + 0x14) */
static void bwt_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807C3710: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, getPlayer__9daPyMng_cFi; fields + 980 */
static void bwt_c3710(GM_CTX) {
    I2_FN(0x807C3710u);
    gptr sp = gm_frame_sp;
    NV_R(30, 1);
    R(0) = gm_u32(R(3) + 980);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24120);
    R(4) = R(0) & 0xFFu;
    CR0(ctx, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 4622);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24936);
        R(0) = ((int32_t)R(0) * 944);
        R(3) = R(3) + R(0);
        R(0) = gm_u32(R(3) + 44);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        }
        R(5) = sp + 8;
        BL(0x807C3770u, hle_getRectByID__9dCourse_cFUcP5mRect);
        if (CMPS(R(3), 0) != 0) {
            NV_R(29, 0);
            NV_R(31, 0x80430000u);
            for (;;) {
                R(0) = gm_u8(R(31) - 25432);
                R(0) = R(30) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    BL(0x807C37A4u, hle_getPlayer__9daPyMng_cFi);
                    LFS(3, R(3) + 172);
                    LFS(4, sp + 8);
                    LFS(0, sp + 16);
                    cr_fcmp(ctx, 0, F(4), F(3));
                    LFS(2, R(3) + 176);
                    FS(5, F(4) + F(0));
                    LFS(1, R(3) + 180);
                    LFS(4, sp + 12);
                    LFS(0, sp + 20);
                    STFS(sp + 24, 3);
                    FS(0, F(4) - F(0));
                    STFS(sp + 28, 2);
                    STFS(sp + 32, 1);
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        if (wm_fge(GM_PASS, 5, 3)) {
                            if (wm_fge(GM_PASS, 4, 2)) {
                                if (wm_fle(GM_PASS, 0, 2)) {
                                    R(3) = 1;
                                    return;
                                }
                            }
                        }
                    }
                }
                NV_R(29, R(29) + 1);
                NV_R(30, rotl32(R(30), 1) & 0xFEu);
                if (CMPS(R(29), 4) >= 0) break;
                GM_LOOP();
            }
            R(3) = 0;
            return;
        }
        R(3) = 0;
        return;
    }
    R(3) = 0;
}

/* 0x807C3840: not read further (by use): calls rndInt__8dGameComFUl; fields + 996 */
static void bwt_c3840(GM_CTX) {
    I2_FN(0x807C3840u);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x807C3860u, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u32(R(30) + 996);
    NV_R(31, R(3));
    if (CMPS(R(3), R(0)) == 0) {
        R(3) = 4;
        BL(0x807C3878u, rndInt__8dGameComFUl_800B2EE0);
        NV_R(31, R(31) - R(3));
    }
    gm_set_u32(R(30) + 996, R(31));
    R(3) = R(31);
}

/* 0x807C38A0: not read further (by use): no calls */
static void bwt_c38a0(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = 0x80930000u;
        R(4) = gm_u32(R(4) - 25088);
        LFS(0, F_32);
        LFS(1, R(4) + 64);
        LFS(2, R(4) + 56);
        FS(1, F(2) + F(1));
        FS(1, F(0) + F(1));
        return;
    }
    R(4) = 0x80430000u;
    R(3) = 0x80930000u;
    R(4) = gm_u32(R(4) - 25088);
    LFS(0, F_32);
    LFS(1, R(4) + 56);
    FS(1, F(1) - F(0));
}

/* 0x807C38F0: not read further (by use): calls bwt_c3840 */
static void bwt_c38f0(GM_CTX) {
    I2_FN(0x807C38F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, BWT_RO_5F88);
    R(4) = gm_u32(R(4) - 25088);
    LFS(0, R(31) + 4);
    LFS(1, R(4) + 60);
    LFS(2, R(4) + 68);
    FS(31, F(1) - F(0));
    LFS(1, R(31) + 0);
    LFS(0, R(31) + 8);
    FS(2, F(31) - F(2));
    FS(1, F(1) + F(2));
    FS(1, F(1) - F(31));
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    BL(0x807C3958u, hle_fn_2_56090);
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 20, R(3));
    { uint32_t ea_ = (R(31) + 16); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    LFS(0, R(31) + 4);
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    FS(1, F(31) - F(0));
}

/* 0x807C39A0: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, bwt_c38f0, bwt_c3840, bwt_c38a0, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 911, + 984, + 988 */
static void bwt_c39a0(GM_CTX) {
    I2_FN(0x807C39A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(31, BWT_RO_5F88);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 984);
    R(5) = gm_u32(R(5) - 24120);
    R(6) = R(0) & 0xFFu;
    CR0(ctx, R(6));
    int skip_7 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(5) + 4622);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24936);
        R(0) = ((int32_t)R(0) * 944);
        R(3) = R(3) + R(0);
        R(0) = gm_u32(R(3) + 44);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        }
        R(4) = R(6);
        R(5) = sp + 8;
        BL(0x807C3A20u, hle_getRectByID__9dCourse_cFUcP5mRect);
        if (CMPS(R(3), 0) != 0) {
            skip_7 = 1;
        }
        if (!skip_7) {
            NV_R(30, 1);
            skip_7 = 1;
        }
    }
    if (!skip_7) {
        NV_R(30, 1);
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(28);
        BL(0x807C3A44u, hle_fn_2_56140);
        STFS(sp + 28, 1);
    } else {
        LFS(31, sp + 12);
        R(3) = R(28);
        LFS(1, sp + 20);
        LFS(0, R(31) + 8);
        FS(1, F(31) - F(1));
        FS(1, F(1) - F(31));
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 44);
        BL(0x807C3A80u, hle_fn_2_56090);
        R(3) = R(3) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 52, R(3));
        { uint32_t ea_ = (R(31) + 16); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 48, R(0));
        LFS(0, R(31) + 4);
        { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        FS(0, F(31) - F(0));
        STFS(sp + 28, 0);
    }
    R(3) = R(28);
    R(4) = R(29);
    BL(0x807C3AB8u, hle_fn_2_560F0);
    LFS(0, R(31) + 24);
    STFS(sp + 24, 1);
    STFS(sp + 32, 0);
    R(0) = gm_u32(R(28) + 988);
    if (CMPS(R(0), 0) == 0) {
        R(7) = gm_u8(R(28) + 911);
        R(5) = sp + 24;
        R(3) = 514;
        R(4) = 4096;
        R(6) = 0;
        BL(0x807C3AE8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    } else {
        R(7) = gm_u8(R(28) + 911);
        R(5) = sp + 24;
        R(3) = 401;
        R(4) = 0x200000u;
        R(6) = 0;
        BL(0x807C3B04u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    }
}

/* 0x807C3B30: not read further (by use): calls bwt_c38a0, bwt_c38f0, rndInt__8dGameComFUl, fn_3_46E70 */
static void bwt_c3b30(GM_CTX) {
    I2_FN(0x807C3B30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x807C3B48u, hle_fn_2_560F0);
    STFS(sp + 8, 1);
    R(3) = R(31);
    BL(0x807C3B54u, hle_fn_2_56140);
    R(3) = 0x80930000u;
    STFS(sp + 12, 1);
    LFS(0, F_500);
    R(3) = 2;
    STFS(sp + 16, 0);
    BL(0x807C3B6Cu, rndInt__8dGameComFUl_800B2EE0);
    R(4) = R(3);
    R(3) = sp + 8;
    BL(0x807C3B78u, hle_fn_3_46E70);
}

/* 0x807C3B90: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void bwt_c3b90(GM_CTX) {
    I2_FN(0x807C3B90u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = 121;
    BL(0x807C3BB0u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 0);
        R(3) = 1;
        gm_set_u32(R(31) + 976, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x807C3BE0: daBlockWindTag_c::initializeState_SearchID (its StateID's, sinit) */
static void bwt_initializeState_SearchID(GM_CTX) {
    return;
}

/* 0x807C3BF0: daBlockWindTag_c::finalizeState_SearchID (its StateID's, sinit) */
static void bwt_finalizeState_SearchID(GM_CTX) {
    return;
}

/* 0x807C3C00: daBlockWindTag_c::executeState_SearchID (its StateID's, sinit) */
static void bwt_executeState_SearchID(GM_CTX) {
    I2_FN(0x807C3C00u);
    NV_R(31, R(3));
    BL(0x807C3C18u, hle_fn_2_563E0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1000);
        if (CMPS(R(0), 1) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = BWT_SID_TIMINGMOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x807C3C48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = BWT_SID_MOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x807C3C68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807C3C80: daBlockWindTag_c::initializeState_Move (its StateID's, sinit) */
static void bwt_initializeState_Move(GM_CTX) {
    return;
}

/* 0x807C3C90: daBlockWindTag_c::finalizeState_Move (its StateID's, sinit) */
static void bwt_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807C3CA0: daBlockWindTag_c::executeState_Move (its StateID's, sinit) */
static void bwt_executeState_Move(GM_CTX) {
    I2_FN(0x807C3CA0u);
    NV_R(31, R(3));
    BL(0x807C3CB8u, hle_fn_2_55F60);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 992);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 992, R(0));
        }
        R(0) = gm_u32(R(31) + 992);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(5) = gm_u32(DBG_C_M_BG_P);
            R(3) = 0x80930000u;
            R(4) = gm_u32(R(4) - 25088);
            R(5) = R(5) + 0x90000u;
            LFS(0, F_0_5FA0);
            LFS(1, R(5) - 344);
            LFS(2, R(4) + 56);
            FS(1, F(2) - F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = 32;
                gm_set_u32(R(31) + 992, R(0));
            } else {
                R(0) = 8;
                gm_set_u32(R(31) + 992, R(0));
            }
            R(3) = R(31);
            R(4) = 1;
            BL(0x807C3D30u, hle_fn_2_561F0);
        }
    }
}

/* 0x807C3D50: daBlockWindTag_c::initializeState_TimingMove (its StateID's, sinit) */
static void bwt_initializeState_TimingMove(GM_CTX) {
    R(4) = 1;
    R(0) = 150;
    gm_set_u32(R(3) + 1020, R(4));
    gm_set_u32(R(3) + 1024, R(0));
}

/* 0x807C3D70: daBlockWindTag_c::finalizeState_TimingMove (its StateID's, sinit) */
static void bwt_finalizeState_TimingMove(GM_CTX) {
    return;
}

/* 0x807C3D80: daBlockWindTag_c::executeState_TimingMove (its StateID's, sinit) */
static void bwt_executeState_TimingMove(GM_CTX) {
    I2_FN(0x807C3D80u);
    NV_R(31, BWT_RO_5F88);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 976);
    BL(0x807C3DA8u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    LFS(0, R(3) + 916);
    LFS(1, R(31) + 24);
    STFS(R(30) + 1004, 0);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 1008);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(30) + 1012);
            R(4) = 0;
            R(0) = gm_u32(R(30) + 1024);
            R(5) = R(5) + 1;
            gm_set_u32(R(30) + 992, R(4));
            R(5) = R(5) & 0x3u;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            gm_set_u32(R(30) + 1012, R(5));
            gm_set_u32(R(30) + 1016, R(4));
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(30) + 1020, R(4));
            }
        }
    }
    LFS(0, R(30) + 1004);
    STFS(R(30) + 1008, 0);
    LFS(1, R(3) + 920);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(30) + 1016, R(0));
    }
    R(0) = gm_u32(R(30) + 1012);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u32(R(30) + 1016);
    R(4) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_8 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(30) + 1004);
        LFS(0, R(31) + 32);
        if (!wm_fge(GM_PASS, 1, 0)) {
            skip_8 = 1;
        }
        if (!skip_8) {
            R(4) = 1;
            skip_8 = 1;
        }
    }
    if (!skip_8) {
        R(0) = gm_u32(R(30) + 1020);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(30) + 1024);
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 1024, R(0));
            }
            R(0) = gm_u32(R(30) + 1024);
            if (CMPS(R(0), 0) != 0) {
                LFS(0, R(30) + 1004);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 2)) {
                    R(4) = 1;
                }
            }
        }
    }
    if (CMPS(R(4), 0) != 0) {
        LFS(1, R(30) + 1004);
        R(4) = 1;
        LFS(0, R(31) + 24);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(4) = 0;
        }
        R(3) = gm_u32(R(30) + 992);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(30) + 992, R(0));
        }
        R(0) = gm_u32(R(30) + 992);
        if (CMPS(R(0), 0) == 0) {
            LFS(1, R(30) + 1004);
            LFS(0, R(31) + 36);
            if (wm_fge(GM_PASS, 1, 0)) {
                R(0) = 8;
                gm_set_u32(R(30) + 992, R(0));
            } else {
                R(0) = 32;
                gm_set_u32(R(30) + 992, R(0));
            }
            R(3) = R(30);
            BL(0x807C3EFCu, hle_fn_2_56380);
        }
    }
}

/* 0x807C3F20: daBlockWindTag_c::dtor (vtable 0x80953520 + 0x48) */
static void bwt_dtor(GM_CTX) {
    I2_FN(0x807C3F20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807C3F4Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807C3F5Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807C3F80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bwt_sinit(GM_CTX) {
    I2_FN(0x807C3F80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(28, BWT_PROFILE);
    R(3) = R(28) + 240;
    NV_R(27, gm_u32(R(28) + 240));
    R(6) = R(28) + 252;
    R(5) = R(28) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, BWT_BSS_67B8);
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
    BL(0x807C4004u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, BWT_DATA_36D8);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x807C0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 16896;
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
    BL(0x807C406Cu, __register_global_object_8076D820);
    R(3) = R(28) + 276;
    R(6) = R(28) + 288;
    R(5) = R(28) + 300;
    NV_R(27, gm_u32(R(28) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 384;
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
    BL(0x807C40CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 16896;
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
    BL(0x807C4128u, __register_global_object_8076D820);
    R(3) = R(28) + 312;
    R(6) = R(28) + 324;
    R(5) = R(28) + 336;
    NV_R(27, gm_u32(R(28) + 312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 416;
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
    BL(0x807C4188u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 16896;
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
    BL(0x807C41E4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x807C4380: the profile's build (BOMB_JR_C): new daBombJrC_c, its constructor inlined (the vtable 0x809537D4) */
static void bjc_build(GM_CTX) {
    I2_FN(0x807C4380u);
    R(3) = 1968;
    BL(0x807C4394u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807C43A0u, hle_fn_2_56E40);
    }
}

/* 0x807C43B0: not read further (by use): calls collisionCallback__5dEn_cFP13ActivePhysicsP13ActivePhysics, bjc_c4a20, normalise__Q23EGG8Vector2fFv, PSVECMag_801C14C0 */
static void bjc_c43b0(GM_CTX) {
    I2_FN(0x807C43B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, BJC_RO_5FB0);
    NV_R(29, gm_u32(R(4) + 4));
    R(0) = ld16(base, (R(29) + 8));
    if (CMPU(R(0), 0x12Au) != 0) {
        BL(0x807C451Cu, collisionCallback__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095950);
        return;
    }
    NV_R(30, gm_u32(R(3) + 4));
    R(0) = gm_u8(R(30) + 1529);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x807C43F8u, hle_fn_2_57270);
        return;
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C4410u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BJC_SID_APPEAR;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C4428u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    LFS(1, R(30) + 172);
    R(3) = sp + 24;
    LFS(0, R(29) + 172);
    FS(0, F(1) - F(0));
    STFS(sp + 24, 0);
    LFS(1, R(30) + 176);
    LFS(0, R(29) + 176);
    FS(0, F(1) - F(0));
    STFS(sp + 28, 0);
    BL(0x807C4458u, hle_normalise__Q23EGG8Vector2fFv);
    R(3) = R(29) + 232;
    BL(0x807C4460u, PSVECMag_801C14C0);
    R(3) = R(29) + 232;
    BL(0x807C4468u, PSVECMag_801C14C0);
    LFS(0, R(31) + 88);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    } else {
        LFS(0, R(31) + 92);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(1) = FU(0);
        }
    }
    LFS(3, sp + 28);
    R(3) = R(31) + 0;
    LFS(2, sp + 24);
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    FS(4, F(3) * F(1));
    LFS(6, R(3) + 72);
    FS(1, F(2) * F(1));
    LFS(7, R(3) + 76);
    FS(5, F(2) * F(0));
    FS(3, F(3) * F(0));
    FS(0, F(1) * F(6));
    STFS(sp + 16, 1);
    FS(2, F(4) * F(7));
    R(3) = R(29);
    FS(1, F(5) * F(6));
    STFS(sp + 32, 0);
    FS(0, F(3) * F(7));
    R(4) = sp + 40;
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    R(12) = gm_u32(R(29) + 96);
    STFS(sp + 20, 4);
    R(12) = gm_u32(R(12) + 752);
    STFS(sp + 8, 5);
    STFS(sp + 12, 3);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C44FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(4) = sp + 32;
    R(12) = gm_u32(R(12) + 652);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C4514u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807C4540: not read further (by use): calls fn_2_9E910_8080C0C0; fields + 4 */
static void bjc_c4540(GM_CTX) {
    I2_FN(0x807C4540u);
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(3) = gm_u8(R(31) + 908);
    R(0) = R(3) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C458Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = ld16(base, (R(31) + 8));
    if (CMPU(R(0), 0x12Au) == 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C45ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(31);
        R(4) = (int8_t)R(0);
        BL(0x807C45BCu, hle_fn_2_9E910);
    }
}

/* 0x807C45E0: not read further (by use): no calls */
static void bjc_c45e0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807C45F0: daBombJrC_c::daBombJrC_c (by use: the build's constructor, the vtable 0x809537D4) */
static void bjc_ctor(GM_CTX) {
    I2_FN(0x807C45F0u);
    NV_R(29, R(3));
    BL(0x807C4610u, hle___ct__5dEn_cFv);
    R(3) = R(29) + 1316;
    R(4) = BJC_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x807C4624u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(29) + 1344, R(31));
    R(3) = R(29) + 1348;
    BL(0x807C4634u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(30, R(29) + 1412);
    R(3) = R(30);
    BL(0x807C4640u, hle___ct__Q23m3d6fanm_cFv);
    R(9) = R(29) + 1560;
    R(3) = BJC_DATA_1528;
    R(0) = R(9) + 12;
    R(6) = D_80350068;
    R(8) = BJC_DATA_3A84;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(29) + 1588;
    R(4) = FN_BJC_C47E0;
    R(5) = FN_BJC_STATEIF3A78_DTOR;
    gm_set_u32(R(29) + 1572, R(6));
    R(6) = 24;
    R(7) = 2;
    gm_set_u32(R(29) + 1568, R(0));
    gm_set_u32(R(29) + 1564, R(31));
    gm_set_u32(R(9) + 16, R(9));
    gm_set_u32(R(29) + 1580, R(31));
    gm_set_u32(R(29) + 1584, R(31));
    gm_set_u32(R(29) + 1560, R(8));
    BL(0x807C46A0u, __construct_array_802DC9A0);
    R(3) = R(29) + 1636;
    BL(0x807C46A8u, hle_fn_800E8130);
    NV_R(30, R(29) + 1668);
    R(3) = R(30);
    BL(0x807C46B4u, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(30) + 276, R(31));
    R(4) = D_80310ED8;
    R(3) = R(29);
    gm_set_u32(R(30) + 280, R(31));
    gm_set_u8(R(30) + 284, (uint8_t)R(31));
    gm_set_u8(R(30) + 285, (uint8_t)R(31));
    gm_set_u32(R(30) + 288, R(31));
    gm_set_u32(R(30) + 292, R(31));
    gm_set_u32(R(30) + 0, R(4));
}

/* 0x807C4700: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80953AA8) (by use) */
static void bjc_stateIf3AA8_dtor(GM_CTX) {
    I2_FN(0x807C4700u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 12;
        BL(0x807C4730u, fn_802BE7C0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807C473Cu, fn_802BE7C0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807C474Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807C4770: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80953A84) (by use) */
static void bjc_stateIf3A84_dtor(GM_CTX) {
    I2_FN(0x807C4770u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 12;
            BL(0x807C47A4u, fn_802BE7C0);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807C47B0u, fn_802BE7C0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807C47C0u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807C47E0: not read further (by use): calls fn_800E8320 */
static void bjc_c47e0(GM_CTX) {
    I2_FN(0x807C47E0u);
    R(0) = 0;
    R(4) = BJC_DATA_3A78;
    NV_R(31, R(3));
    gm_set_u32(R(3) + FB_PARAM, R(0));
    gm_set_u32(R(3) + FB_PROF_NAME, R(0));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 12;
    BL(0x807C4814u, fn_800E8320);
    R(3) = R(31);
}

/* 0x807C4830: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80953A78) (by use) */
static void bjc_stateIf3A78_dtor(GM_CTX) {
    I2_FN(0x807C4830u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807C485Cu, fn_802BE7C0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807C486Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807C4890: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dl__FPv */
static void bjc_c4890(GM_CTX) {
    I2_FN(0x807C4890u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x807C48C8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x807C48DCu, hle___dt__Q23EGG6EffectFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807C48ECu, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807C4910: daBombJrC_c::dtor (vtable 0x809537D4 + 0x48) */
static void bjc_dtor(GM_CTX) {
    I2_FN(0x807C4910u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x684u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x807C4958u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x807C496Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    R(3) = R(29) + 1636;
    R(4) = -1;
    BL(0x807C4978u, hle_fn_800E8160);
    R(3) = R(29) + 1588;
    R(4) = FN_BJC_STATEIF3A78_DTOR;
    R(5) = 24;
    R(6) = 2;
    BL(0x807C4990u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x618u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x807C49A8u, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x807C49B4u, fn_802BE7C0);
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807C49C4u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x807C49D0u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x807C49DCu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x807C49E8u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807C49F8u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807C4A20: not read further (by use): no calls; fields + 96 */
static void bjc_c4a20(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = BJC_SID_EXPLODE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807C4A40: not read further (by use): no calls; fields + 916, + 1528 */
static void bjc_c4a40(GM_CTX) {
    I2_FN(0x807C4A40u);
    NV_R(31, 0);
    NV_R(30, 1);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807C4A78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BJC_SID_EXPLODE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C4A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C4AACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BJC_SID_DIEFALL;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C4AC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(0) = gm_u8(R(29) + 1528);
        if (CMPS(R(0), 0) == 0) {
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x807C4B10: daBombJrC_c::create (vtable 0x809537D4 + 0x8) */
static void bjc_create(GM_CTX) {
    I2_FN(0x807C4B10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 656);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C4B34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 660);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C4B48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807C4B60: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void bjc_createModel_4b60(GM_CTX) {
    I2_FN(0x807C4B60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, BJC_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807C4BA0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 48;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 76;
    R(3) = R(3) + 4;
    BL(0x807C4BB8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 76;
    BL(0x807C4BC8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x807C4BECu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x807C4BF4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 96;
    BL(0x807C4C00u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x807C4C20u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x807C4C28u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807C4C50: not read further (by use): calls bjc_c5670, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, fn_802BE800, hle_fn_800E81A0 ..; fields + 4, + 96, + 172, + 176, + 180, + 916, + 1524, + 1526 */
static void bjc_c4c50(GM_CTX) {
    I2_FN(0x807C4C50u);
    gptr sp = gm_frame_sp;
    NV_R(29, BJC_RO_5FB0);
    R(4) = R(29) + 0;
    LFS(3, R(4) + 4);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1512, 2);
    STFS(R(3) + 1516, 1);
    STFS(R(3) + 1520, 0);
    STFS(R(3) + AC_SCALE_X, 3);
    STFS(R(3) + AC_SCALE_Y, 3);
    STFS(R(3) + AC_SCALE_Z, 3);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(29) + 96);
        FS(0, F(3) * F(0));
        STFS(R(3) + 220, 0);
        STFS(R(3) + 224, 0);
        STFS(R(3) + 228, 0);
    }
    NV_R(30, 0);
    gm_set_u8(R(3) + 1528, (uint8_t)R(30));
    gm_set_u32(R(3) + 1468, R(30));
    gm_set_u32(R(3) + 1472, R(30));
    R(3) = R(28);
    BL(0x807C4CE4u, hle_fn_2_57EC0);
    FU(0) = fctiw_bits(F(1), 1);
    NV_R(31, 1);
    gm_set_u32(R(28) + 1480, R(31));
    R(3) = R(28);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(28) + 1476, R(0));
    BL(0x807C4D08u, hle_fn_2_57EC0);
    LFS(0, R(29) + 100);
    R(3) = R(28);
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(28) + 1484, R(0));
    BL(0x807C4D30u, hle_fn_2_57EC0);
    LFS(0, R(29) + 100);
    R(3) = R(28);
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(28) + 1488, R(0));
    BL(0x807C4D54u, hle_fn_2_57EC0);
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(28) + 1496, R(30));
    R(3) = R(28);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(28) + 1492, R(0));
    BL(0x807C4D78u, hle_fn_2_57EC0);
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(28) + 1508, R(30));
    R(4) = R(28);
    R(3) = R(28) + 492;
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    R(5) = R(28) + 1480;
    R(0) = gm_u32(sp + 44);
    R(6) = R(28) + 1468;
    R(7) = R(28) + 1496;
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(28) + 1500, R(0));
    BL(0x807C4DA8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(28);
    R(3) = R(28) + 328;
    R(5) = BJC_DATA_371C;
    BL(0x807C4DBCu, hle_ActivePhysics_InitWithStruct);
    gm_set_u8(R(28) + 486, (uint8_t)R(31));
    R(3) = R(28);
    BL(0x807C4DC8u, hle_fn_2_57EC0);
    FU(31) = FU(1);
    R(3) = R(28);
    BL(0x807C4DD4u, hle_fn_2_57EC0);
    STFS(R(28) + 364, 1);
    R(3) = R(28) + 328;
    STFS(R(28) + 368, 31);
    BL(0x807C4DE4u, hle_ActivePhysics_AddToList);
    gm_set_u8(R(28) + 1530, (uint8_t)R(30));
    R(0) = 255;
    LFS(1, R(29) + 104);
    R(3) = R(28) + 1572;
    gm_set_u8(R(28) + 1544, (uint8_t)R(30));
    R(4) = R(28) + 1588;
    LFS(0, R(29) + 108);
    gm_set_u8(R(28) + 1531, (uint8_t)R(30));
    gm_set_u8(R(28) + 1545, (uint8_t)R(30));
    gm_set_u8(R(28) + 1532, (uint8_t)R(30));
    gm_set_u8(R(28) + 1546, (uint8_t)R(30));
    gm_set_u8(R(28) + 1533, (uint8_t)R(30));
    gm_set_u8(R(28) + 1547, (uint8_t)R(30));
    gm_set_u8(R(28) + 1534, (uint8_t)R(30));
    gm_set_u8(R(28) + 1548, (uint8_t)R(30));
    gm_set_u8(R(28) + 1535, (uint8_t)R(30));
    gm_set_u8(R(28) + 1549, (uint8_t)R(30));
    gm_set_u8(R(28) + 1536, (uint8_t)R(30));
    gm_set_u8(R(28) + 1550, (uint8_t)R(30));
    gm_set_u8(R(28) + 1537, (uint8_t)R(30));
    gm_set_u8(R(28) + 1551, (uint8_t)R(30));
    gm_set_u8(R(28) + 1538, (uint8_t)R(30));
    gm_set_u8(R(28) + 1552, (uint8_t)R(30));
    gm_set_u8(R(28) + 1539, (uint8_t)R(30));
    gm_set_u8(R(28) + 1553, (uint8_t)R(30));
    gm_set_u8(R(28) + 1540, (uint8_t)R(30));
    gm_set_u8(R(28) + 1554, (uint8_t)R(30));
    gm_set_u8(R(28) + 1541, (uint8_t)R(30));
    gm_set_u8(R(28) + 1555, (uint8_t)R(30));
    gm_set_u8(R(28) + 1542, (uint8_t)R(30));
    gm_set_u8(R(28) + 1556, (uint8_t)R(30));
    gm_set_u8(R(28) + 1543, (uint8_t)R(30));
    gm_set_u8(R(28) + 1557, (uint8_t)R(30));
    STFS(R(28) + 1608, 1);
    gm_set_u32(R(28) + 1600, R(30));
    STFS(R(28) + 1632, 0);
    gm_set_u32(R(28) + 1624, R(0));
    BL(0x807C4E7Cu, fn_802BE800);
    R(5) = gm_u32(R(28) + 1584);
    R(3) = R(28) + 1572;
    R(4) = R(28) + 1612;
    R(0) = R(5) + 1;
    gm_set_u32(R(28) + 1584, R(0));
    BL(0x807C4E94u, fn_802BE800);
    R(4) = gm_u32(R(28) + 1584);
    R(3) = R(28) + 1636;
    LFS(1, R(28) + 1608);
    R(0) = R(4) + 1;
    gm_set_u32(R(28) + 1584, R(0));
    LFS(2, R(28) + 1632);
    BL(0x807C4EB0u, hle_fn_800E81A0);
    BL(0x807C4EB4u, fn_800B30C0);
    LFS(3, R(29) + 112);
    R(3) = R(29) + 0;
    LFS(0, R(3) + 12);
    FS(2, F(1) - F(3));
    st16(base, (R(28) + 1524), R(30));
    FS(1, F(3) + F(1));
    R(3) = R(28);
    STFS(R(28) + 1664, 2);
    R(4) = BJC_SID_APPEAR;
    STFS(R(28) + 1660, 1);
    st16(base, (R(28) + 1526), R(30));
    gm_set_u8(R(28) + 1528, (uint8_t)R(30));
    gm_set_u8(R(28) + 1529, (uint8_t)R(31));
    STFS(R(28) + AC_SPEED_MAX_Y, 0);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C4F00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C4F14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x807C4F40: not read further (by use): no calls; fields + 124 */
static void bjc_c4f40(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807C4F60: daBombJrC_c::execute (vtable 0x809537D4 + 0x20) */
static void bjc_execute(GM_CTX) {
    I2_FN(0x807C4F60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C4F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C4F98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x807C4FA4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807C4FC0: not read further (by use): calls hle_fn_800E81C0, hle_fn_800E81E0, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_801995A0; fields + 0, + 1280 */
static void bjc_c4fc0(GM_CTX) {
    I2_FN(0x807C4FC0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x43300000u;
    R(6) = BJC_RO_5FB0;
    R(0) = 300;
    { uint32_t ea_ = (R(6) + 128); FU(4) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    LFS(1, R(6) + 120);
    LFS(2, R(6) + 116);
    NV_R(29, 0);
    NV_R(28, R(3));
    R(7) = ld16(base, (R(3) + 1280));
    gm_set_u32(sp + 16, R(5));
    R(4) = R(7) ^ 0x80000000u;
    cr_cmp_s(ctx, 0, (int32_t)R(7), 300);
    gm_set_u32(sp + 20, R(4));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 24, R(5));
    FS(3, F(0) - F(4));
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(4));
    FS(0, F(3) / F(0));
    FS(0, F(1) - F(0));
    FS(0, F(2) * F(0));
    FS(6, F(2) + F(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 2;
        R(3) = R(3) + 1636;
        BL(0x807C5050u, hle_fn_800E81C0);
    } else {
        if (CR_BIT(ctx, 0)) {
            R(4) = 32;
            R(0) = 245;
            R(4) = R(4) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(4));
            R(0) = R(0) ^ 0x80000000u;
            LFS(5, R(3) + 1648);
            gm_set_u32(sp + 28, R(0));
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
            FS(3, F(0) - F(4));
            LFS(0, R(6) + 104);
            FS(2, F(2) - F(4));
            cr_fcmp(ctx, 0, F(5), F(0));
            FS(3, F(6) * F(3));
            FS(0, F(6) * F(2));
            FU(2) = fctiw_bits(F(3), 1);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 32; st64(base, ea_, FU(2)); }
            { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 36);
            R(0) = gm_u32(sp + 44);
            gm_set_u32(R(3) + 1600, R(4));
            gm_set_u32(R(3) + 1624, R(0));
            if (!CR_BIT(ctx, 1)) {
                LFS(1, R(6) + 124);
            }
            R(4) = R(6) + 0;
            LFS(0, R(4) + 36);
            FS(0, F(6) * F(0));
            FS(0, F(1) * F(0));
            STFS(R(3) + 1648, 0);
            R(3) = R(3) + 1636;
            BL(0x807C50DCu, hle_fn_800E81E0);
            NV_R(29, 1);
        }
    }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(28) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(28) + 172;
    BL(0x807C50F8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(7) = R(29);
    R(6) = sp + 8;
    R(4) = 1472;
    R(8) = 0;
    BL(0x807C5114u, fn_801995A0);
}

/* 0x807C5140: not read further (by use): no calls */
static void bjc_c5140(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 580);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = ld16(base, (R(3) + 8));
            if (CMPU(R(0), 0x12Eu) == 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x807C5180: not read further (by use): no calls */
static void bjc_c5180(GM_CTX) {
    R(5) = 0x80930000u;
    LFS(2, R(4) + 0);
    LFS(0, F_0_6018);
    LFS(1, R(4) + 4);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 1);
    if (CR_BIT(ctx, 1)) {
        R(0) = 0;
    } else {
        R(0) = 1;
    }
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x807C51C0: probably the model's matrix (setDrawMatrix / calcWorld); calls calcWorld__Q23m3d5mdl_cFb, fn_80168230; fields + 96, + 1668 (by use) */
static void bjc_calcModel_51c0(GM_CTX) {
    I2_FN(0x807C51C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C51E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x807C51F0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1348;
    R(5) = sp + 8;
    R(4) = 1;
    BL(0x807C5200u, hle_fn_80168230);
    R(12) = gm_u32(R(31) + 1668);
    R(3) = R(31) + 1668;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = BJC_DATA_377C;
    R(8) = R(31) + AC_SCALE_X;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x807C522Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807C5240: probably an effect created; calls bjc_c5670, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180 (by use) */
static void bjc_effect_5240(GM_CTX) {
    I2_FN(0x807C5240u);
    gptr sp = gm_frame_sp;
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x807C5268u, hle_fn_2_57EC0);
    LFS(0, sp + 12);
    R(3) = BJC_DATA_3790;
    R(5) = sp + 8;
    FS(0, F(0) - F(1));
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 12, 0);
    BL(0x807C5290u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x807C52A0: daBombJrC_c::postExecute (vtable 0x809537D4 + 0x28) */
static void bjc_postExecute(GM_CTX) {
    I2_FN(0x807C52A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 664);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C52D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(30) + 1530);
        R(3) = 0;
        gm_set_u8(R(30) + 1544, (uint8_t)R(0));
        gm_set_u8(R(30) + 1530, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1531);
        gm_set_u8(R(30) + 1545, (uint8_t)R(0));
        gm_set_u8(R(30) + 1531, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1532);
        gm_set_u8(R(30) + 1546, (uint8_t)R(0));
        gm_set_u8(R(30) + 1532, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1533);
        gm_set_u8(R(30) + 1547, (uint8_t)R(0));
        gm_set_u8(R(30) + 1533, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1534);
        gm_set_u8(R(30) + 1548, (uint8_t)R(0));
        gm_set_u8(R(30) + 1534, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1535);
        gm_set_u8(R(30) + 1549, (uint8_t)R(0));
        gm_set_u8(R(30) + 1535, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1536);
        gm_set_u8(R(30) + 1550, (uint8_t)R(0));
        gm_set_u8(R(30) + 1536, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1537);
        gm_set_u8(R(30) + 1551, (uint8_t)R(0));
        gm_set_u8(R(30) + 1537, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1538);
        gm_set_u8(R(30) + 1552, (uint8_t)R(0));
        gm_set_u8(R(30) + 1538, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1539);
        gm_set_u8(R(30) + 1553, (uint8_t)R(0));
        gm_set_u8(R(30) + 1539, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1540);
        gm_set_u8(R(30) + 1554, (uint8_t)R(0));
        gm_set_u8(R(30) + 1540, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1541);
        gm_set_u8(R(30) + 1555, (uint8_t)R(0));
        gm_set_u8(R(30) + 1541, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1542);
        gm_set_u8(R(30) + 1556, (uint8_t)R(0));
        gm_set_u8(R(30) + 1542, (uint8_t)R(3));
        R(0) = gm_u8(R(30) + 1543);
        gm_set_u8(R(30) + 1557, (uint8_t)R(0));
        gm_set_u8(R(30) + 1543, (uint8_t)R(3));
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x807C538Cu, hle_afterExecute__5dEn_cFi);
}

/* 0x807C53B0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, PSMTXConcat_801C0540, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void bjc_calcModel_53b0(GM_CTX) {
    I2_FN(0x807C53B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, BJC_RO_5FB0);
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x807C53E4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(30) + AC_ANGLE_Y));
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807C53F8u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 104);
    R(3) = sp + 72;
    LFS(2, R(31) + 136);
    FU(3) = FU(1);
    BL(0x807C540Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 72;
    R(5) = R(3);
    BL(0x807C541Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, (R(30) + AC_ANGLE_X));
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807C5430u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 104);
    R(3) = sp + 24;
    LFS(2, R(31) + 140);
    FU(3) = FU(1);
    BL(0x807C5444u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 24;
    R(5) = R(3);
    BL(0x807C5454u, PSMTXConcat_801C0540);
    R(0) = ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807C5468u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x807C5474u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x807C5480u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x807C54A0: daBombJrC_c::draw (vtable 0x809537D4 + 0x2C) */
static void bjc_draw(GM_CTX) {
    I2_FN(0x807C54A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x807C54C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = sp + 12;
    R(4) = R(31) + 1348;
    R(5) = 0;
    R(6) = 3;
    BL(0x807C54DCu, fn_8000D5B0);
    LFS(1, R(31) + 1636);
    R(3) = R(31) + 1560;
    BL(0x807C54E8u, fn_800E8370);
    gm_set_u8(sp + 12, (uint8_t)R(3));
    R(3) = R(31) + 1348;
    R(6) = sp + 8;
    R(4) = 0;
    R(0) = gm_u32(sp + 12);
    R(5) = 3;
    gm_set_u32(sp + 8, R(0));
    R(7) = 0;
    BL(0x807C550Cu, hle_fn_80168880);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807C5530: probably a sound at a position (startSound / holdSound); calls bjc_c5670, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 172, + 232, + 1660, + 1664 (by use) */
static void bjc_playSound_5530(GM_CTX) {
    I2_FN(0x807C5530u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x807C554Cu, hle_fn_2_57EC0);
    LFS(2, R(30) + 1664);
    LFS(0, R(30) + AC_POS_X);
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x807C5574u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 1470;
        R(6) = 0;
        BL(0x807C5588u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = R(30);
        BL(0x807C5590u, hle_fn_2_57EC0);
        LFS(2, R(30) + 1664);
        R(3) = 0x80930000u;
        LFS(3, R(30) + AC_SPEED_X);
        LFS(0, F_0_6018);
        FS(1, F(2) + F(1));
        cr_fcmp(ctx, 0, F(3), F(0));
        STFS(R(30) + AC_POS_X, 1);
        if (!CR_BIT(ctx, 1)) {
            FU(3) = FU(3) ^ 0x8000000000000000ull;
        }
        R(0) = 0;
        STFS(R(30) + AC_SPEED_X, 3);
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
        return;
    }
    R(3) = R(30);
    BL(0x807C55D0u, hle_fn_2_57EC0);
    LFS(2, R(30) + 1660);
    LFS(0, R(30) + AC_POS_X);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x807C55F8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 1470;
        R(6) = 0;
        BL(0x807C560Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = R(30);
        BL(0x807C5614u, hle_fn_2_57EC0);
        LFS(2, R(30) + 1660);
        R(3) = 0x80930000u;
        LFS(3, R(30) + AC_SPEED_X);
        LFS(0, F_0_6018);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(3), F(0));
        STFS(R(30) + AC_POS_X, 1);
        if (!CR_BIT(ctx, 1)) {
            FU(3) = FU(3) ^ 0x8000000000000000ull;
        }
        FU(0) = FU(3) ^ 0x8000000000000000ull;
        R(0) = 1;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
        STFS(R(30) + AC_SPEED_X, 0);
    }
}

/* 0x807C5670: not read further (by use): no calls; fields + 220 */
static void bjc_c5670(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(0, R(3) + AC_SCALE_X);
    LFS(1, F_24);
    FS(1, F(1) * F(0));
}

/* 0x807C5690: daBombJrC_c::doDelete (vtable 0x809537D4 + 0x14) */
static void bjc_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807C56A0: (empty; no StateID or vtable here refers to it) (by use) */
static void bjc_noop_c56a0(GM_CTX) {
    return;
}

/* 0x807C56B0: (empty; no StateID or vtable here refers to it) (by use) */
static void bjc_noop_c56b0(GM_CTX) {
    return;
}

/* 0x807C56C0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv */
static void bjc_c56c0(GM_CTX) {
    I2_FN(0x807C56C0u);
    NV_R(31, R(3));
    BL(0x807C56D8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807C56E0u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x807C56E8u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(0, F_0_6018);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x807C5710: daBombJrC_c::initializeState_Appear (its StateID's, sinit) */
static void bjc_initializeState_Appear(GM_CTX) {
    I2_FN(0x807C5710u);
    gptr sp = gm_frame_sp;
    R(4) = BJC_DATA_3770;
    NV_R(31, BJC_RO_5FB0);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x807C5740u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x807C5758u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 104);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x807C5768u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 120);
    R(3) = R(30) + 1412;
    BL(0x807C5774u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31) + 0;
    LFS(0, R(31) + 104);
    LFS(1, R(3) + 8);
    R(3) = 0;
    R(0) = 800;
    STFS(R(30) + AC_SPEED_X, 0);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
    st16(base, (R(30) + 1524), R(3));
    st16(base, (R(30) + 1280), R(0));
}

/* 0x807C57C0: daBombJrC_c::finalizeState_Appear (its StateID's, sinit) */
static void bjc_finalizeState_Appear(GM_CTX) {
    return;
}

/* 0x807C57D0: daBombJrC_c::executeState_Appear (its StateID's, sinit) */
static void bjc_executeState_Appear(GM_CTX) {
    I2_FN(0x807C57D0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x807C580Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x807C5814u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x807C581Cu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x807C5824u, hle_fn_2_57A10);
    R(3) = R(30);
    BL(0x807C582Cu, hle_GetObjectParent);
    LFS(1, R(3) + 180);
    NV_R(31, R(3));
    LFS(0, R(30) + AC_POS_Z);
    LFS(3, R(3) + 176);
    FS(4, F(1) - F(0));
    LFS(2, R(30) + AC_POS_Y);
    LFS(1, R(3) + 172);
    R(3) = sp + 8;
    LFS(0, R(30) + AC_POS_X);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(sp + 16, 4);
    BL(0x807C5868u, PSVECMag_801C14C0);
    FU(30) = FU(1);
    R(3) = R(30);
    BL(0x807C5874u, hle_fn_2_57EC0);
    R(12) = gm_u32(R(31) + 96);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C588Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80930000u;
    FS(1, F(1) + F(31));
    LFS(0, F_1_5);
    FS(0, F(0) * F(1));
    cr_fcmp(ctx, 0, F(30), F(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = BJC_SID_FALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C58C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807C58F0: daBombJrC_c::initializeState_Fall (its StateID's, sinit) */
static void bjc_initializeState_Fall(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x807C5900: daBombJrC_c::finalizeState_Fall (its StateID's, sinit) */
static void bjc_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x807C5910: daBombJrC_c::executeState_Fall (its StateID's, sinit) */
static void bjc_executeState_Fall(GM_CTX) {
    I2_FN(0x807C5910u);
    gptr sp = gm_frame_sp;
    NV_R(31, BJC_RO_5FB0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x807C5944u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + AC_SPEED_X);
    LFS(0, R(31) + 104);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + 120);
    } else {
        LFS(0, R(31) + 124);
    }
    FU(0) = fctiw_bits(F(0), 1);
    R(4) = (int16_t)ld16(base, (R(30) + 1524));
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = R(30);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(5) = gm_u32(sp + 20);
    R(5) = (int16_t)R(5);
    R(4) = ((int32_t)R(4) * (int32_t)R(5));
    R(4) = (int16_t)R(4);
    R(0) = R(0) - R(4);
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    BL(0x807C5990u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x807C5998u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x807C59A0u, hle_fn_2_57A10);
    R(0) = ld16(base, (R(30) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = BJC_SID_EXPLODE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C59C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30) + 492;
    BL(0x807C59D0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 1529);
        R(3) = R(31) + 0;
        LFS(0, R(3) + 60);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(30) + AC_SPEED_Y, 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(30) + AC_POS_X;
            BL(0x807C59FCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
            R(3) = R(3) ^ 0x1u;
            R(0) = 0;
            gm_set_u8(R(30) + 840, (uint8_t)R(3));
            gm_set_u8(R(30) + 1529, (uint8_t)R(0));
        }
        R(3) = R(30);
        BL(0x807C5A14u, hle_fn_2_57A90);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x807C5A28u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 1469;
        R(6) = 0;
        BL(0x807C5A3Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = BJC_SID_ROLLOVER;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C5A58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807C5A70: daBombJrC_c::initializeState_RollOver (its StateID's, sinit) */
static void bjc_initializeState_RollOver(GM_CTX) {
    I2_FN(0x807C5A70u);
    gptr sp = gm_frame_sp;
    NV_R(31, BJC_RO_5FB0);
    NV_R(30, R(3));
    BL(0x807C5A94u, hle_fn_2_57EC0);
    LFS(5, R(31) + 88);
    R(3) = R(31) + 0;
    R(0) = 0x43300000u;
    FS(1, F(5) * F(1));
    LFS(0, R(31) + 148);
    LFS(3, R(3) + 16);
    R(4) = D_8042C1A0;
    R(5) = gm_u8(R(30) + 840);
    FS(0, F(0) * F(1));
    R(4) = gm_u8(R(4) + R(5));
    LFS(1, R(31) + 152);
    FS(2, F(3) / F(0));
    R(4) = (int8_t)R(4);
    R(4) = R(4) ^ 0x80000000u;
    LFS(0, R(3) + 24);
    gm_set_u32(sp + 12, R(4));
    { uint32_t ea_ = (R(31) + 128); FU(4) = ld64(base, ea_); }
    FS(1, F(1) * F(2));
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    FS(1, F(5) * F(1));
    FS(2, F(2) - F(4));
    FS(0, F(1) * F(0));
    FS(1, F(2) * F(3));
    FU(0) = fctiw_bits(F(0), 1);
    STFS(R(30) + AC_SPEED_X, 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(30) + 1526), R(0));
}

/* 0x807C5B30: daBombJrC_c::finalizeState_RollOver (its StateID's, sinit) */
static void bjc_finalizeState_RollOver(GM_CTX) {
    return;
}

/* 0x807C5B40: daBombJrC_c::executeState_RollOver (its StateID's, sinit) */
static void bjc_executeState_RollOver(GM_CTX) {
    I2_FN(0x807C5B40u);
    gptr sp = gm_frame_sp;
    NV_R(31, BJC_RO_5FB0);
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x807C5B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int16_t)ld16(base, (R(28) + 1526));
    R(3) = R(28) + 1524;
    R(5) = 48;
    BL(0x807C5B8Cu, hle_SmoothRotation__FPsss);
    LFS(1, R(28) + AC_SPEED_X);
    LFS(0, R(31) + 104);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + 120);
    } else {
        LFS(0, R(31) + 124);
    }
    FU(0) = fctiw_bits(F(0), 1);
    R(4) = (int16_t)ld16(base, (R(28) + 1524));
    R(0) = (int16_t)ld16(base, (R(28) + AC_ANGLE_Z));
    R(3) = R(28);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(5) = gm_u32(sp + 20);
    R(5) = (int16_t)R(5);
    R(4) = ((int32_t)R(4) * (int32_t)R(5));
    R(4) = (int16_t)R(4);
    R(0) = R(0) - R(4);
    st16(base, (R(28) + AC_ANGLE_Z), R(0));
    BL(0x807C5BD8u, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x807C5BE0u, hle_doSpriteMovement);
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(28) + 0));
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(28) + AC_POS_X;
    BL(0x807C5BF8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = sp + 8;
    R(4) = 1471;
    R(7) = 0;
    BL(0x807C5C10u, fn_80199390);
    R(3) = R(28);
    BL(0x807C5C18u, hle_fn_2_57A10);
    R(3) = R(28) + 492;
    BL(0x807C5C20u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(28) + AC_SPEED_Y);
        { uint32_t ea_ = (R(31) + 160); FU(0) = ld64(base, ea_); }
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(31) + 104);
            STFS(R(28) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(28) + 492;
    R(4) = 0;
    BL(0x807C5C4Cu, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(28);
    BL(0x807C5C54u, hle_fn_2_57D80);
    R(0) = ld16(base, (R(28) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 212);
        R(4) = BJC_SID_EXPLODE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C5C7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807C5CA0: daBombJrC_c::initializeState_Rise (its StateID's, sinit) */
static void bjc_initializeState_Rise(GM_CTX) {
    I2_FN(0x807C5CA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x807C5CCCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1473;
    R(6) = 0;
    BL(0x807C5CE0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = BJC_RO_5FB0;
    LFS(0, R(3) + 52);
    STFS(R(30) + AC_SPEED_Y, 0);
}

/* 0x807C5D10: daBombJrC_c::finalizeState_Rise (its StateID's, sinit) */
static void bjc_finalizeState_Rise(GM_CTX) {
    return;
}

/* 0x807C5D20: daBombJrC_c::executeState_Rise (its StateID's, sinit) */
static void bjc_executeState_Rise(GM_CTX) {
    I2_FN(0x807C5D20u);
    gptr sp = gm_frame_sp;
    NV_R(31, BJC_RO_5FB0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x807C5D54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int16_t)ld16(base, (R(30) + 1526));
    R(3) = R(30) + 1524;
    R(5) = 48;
    BL(0x807C5D64u, hle_SmoothRotation__FPsss);
    LFS(1, R(30) + AC_SPEED_X);
    LFS(0, R(31) + 104);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + 120);
    } else {
        LFS(0, R(31) + 124);
    }
    FU(0) = fctiw_bits(F(0), 1);
    R(4) = (int16_t)ld16(base, (R(30) + 1524));
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = R(30);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(5) = gm_u32(sp + 12);
    R(5) = (int16_t)R(5);
    R(4) = ((int32_t)R(4) * (int32_t)R(5));
    R(4) = (int16_t)R(4);
    R(0) = R(0) - R(4);
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    BL(0x807C5DB0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x807C5DB8u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x807C5DC0u, hle_fn_2_57A10);
    R(3) = R(30);
    BL(0x807C5DC8u, hle_fn_2_57D80);
    LFS(1, R(30) + AC_SPEED_Y);
    { uint32_t ea_ = (R(31) + 160); FU(0) = ld64(base, ea_); }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = BJC_SID_FALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C5DF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = ld16(base, (R(30) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = BJC_SID_EXPLODE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C5E1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807C5E40: daBombJrC_c::initializeState_Explode (its StateID's, sinit) */
static void bjc_initializeState_Explode(GM_CTX) {
    I2_FN(0x807C5E40u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(6) = 0;
    R(5) = sp + 16;
    R(7) = sp + 28;
    NV_R(31, BJC_PROFILE);
    NV_R(30, BJC_RO_5FB0);
    NV_R(29, R(30) + 0);
    LFS(0, R(29) + 68);
    NV_R(28, R(3));
    LFS(1, R(3) + AC_SCALE_X);
    FS(0, F(1) * F(0));
    STFS(sp + 28, 0);
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(3) = R(31) + 144;
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x807C5EBCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(31) + 156;
    R(5) = sp + 16;
    R(7) = sp + 28;
    R(4) = 0;
    R(6) = 0;
    BL(0x807C5ED4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    LFS(2, sp + 28);
    R(3) = R(31) + 176;
    LFS(3, R(30) + 168);
    R(5) = sp + 16;
    LFS(1, sp + 32);
    R(7) = sp + 28;
    LFS(0, sp + 36);
    FS(2, F(2) * F(3));
    FS(1, F(1) * F(3));
    R(4) = 0;
    FS(0, F(0) * F(3));
    STFS(sp + 28, 2);
    R(6) = 0;
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    BL(0x807C5F14u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(28) + 172;
    BL(0x807C5F28u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1474;
    R(6) = 0;
    BL(0x807C5F3Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    LFS(1, R(30) + 144);
    LFS(0, R(29) + 44);
    R(6) = FN_BJC_C4540;
    R(0) = gm_u32(R(28) + 376);
    R(10) = 20;
    FS(1, F(1) * F(0));
    LFS(0, R(30) + 104);
    R(9) = R(0) | 0xCFu;
    R(3) = ld16(base, (R(28) + 384));
    R(8) = 0;
    R(0) = 16;
    R(7) = R(3) | 0x1u;
    STFS(R(28) + 356, 0);
    R(3) = R(28) + 1348;
    R(4) = 1;
    STFS(R(28) + 360, 0);
    R(5) = 1;
    STFS(R(28) + 364, 1);
    STFS(R(28) + 368, 1);
    gm_set_u8(R(28) + 373, (uint8_t)R(10));
    gm_set_u32(R(28) + 376, R(9));
    gm_set_u32(R(28) + 380, R(8));
    st16(base, (R(28) + 384), R(7));
    gm_set_u32(R(28) + 388, R(6));
    st16(base, (R(28) + 1280), R(0));
    BL(0x807C5FA8u, hle_fn_8016A0F0);
    NV_R(28, 0);
    NV_R(31, 0x80430000u);
    NV_R(29, 0x80430000u);
    NV_R(30, 1);
    for (;;) {
        R(0) = R(28) & 0xFFu;
        R(3) = gm_u8(R(29) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) - 24568);
            R(4) = (int8_t)R(28);
            R(5) = 2;
            R(6) = 1;
            R(7) = 0;
            R(8) = 0;
            BL(0x807C5FE8u, fn_800D8B00);
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807C6020: daBombJrC_c::finalizeState_Explode (its StateID's, sinit) */
static void bjc_finalizeState_Explode(GM_CTX) {
    return;
}

/* 0x807C6030: daBombJrC_c::executeState_Explode (its StateID's, sinit) */
static void bjc_executeState_Explode(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1280));
    if (CMPS(R(0), 0) != 0) return;
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x807C6040: (empty; no StateID or vtable here refers to it) (by use) */
static void bjc_noop_c6040(GM_CTX) {
    return;
}

/* 0x807C6050: not read further (by use): calls bjc_initializeState_Explode, ScoreSet__11dScoreMng_cFP8dActor_cUliff, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff; fields + 1064, + 1073 */
static void bjc_c6050(GM_CTX) {
    I2_FN(0x807C6050u);
    NV_R(31, R(3));
    BL(0x807C6068u, hle_fn_2_58690);
    R(5) = gm_u32(R(31) + 1064);
    R(6) = gm_u8(R(31) + 1073);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(6) = (int8_t)R(6);
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, DSCOREMNG_C_SMC_SCORE_X);
            R(3) = gm_u32(R(3) - 24496);
            R(4) = R(31);
            LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
            BL(0x807C60A4u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        } else {
            if (CMPS(R(6), 50) == 0) {
                R(3) = 0x80430000u;
                R(4) = 0x80930000u;
                R(6) = 0x80930000u;
                LFS(1, F_0_6018);
                R(3) = gm_u32(R(3) - 24496);
                R(4) = R(31);
                LFS(2, F_24);
                BL(0x807C60D0u, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
            }
        }
    }
}

/* 0x807C60F0: a tail call to fn_2_58870_807C6020 (no StateID or vtable here refers to it) (by use) */
static void bjc_thunk_c60f0(GM_CTX) {
    hle_fn_2_58870(ctx, base); return;
}

/* 0x807C6100: a tail call to fn_2_58880_807C6030 (no StateID or vtable here refers to it) (by use) */
static void bjc_thunk_c6100(GM_CTX) {
    hle_fn_2_58880(ctx, base); return;
}

/* 0x807C6110: not read further (by use): calls fn_80097EA0 */
static void bjc_c6110(GM_CTX) {
    I2_FN(0x807C6110u);
    BL(0x807C6120u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x807C6140: not read further (by use): calls fn_80097E50 */
static void bjc_c6140(GM_CTX) {
    I2_FN(0x807C6140u);
    BL(0x807C6150u, fn_80097E50);
    R(3) = 1;
}

/* 0x807C6170: not read further (by use): no calls */
static void bjc_c6170(GM_CTX) {
    R(3) = 0;
}

/* 0x807C6180: not read further (by use): no calls */
static void bjc_c6180(GM_CTX) {
    R(3) = 0;
}

/* 0x807C6190: not read further (by use): no calls */
static void bjc_c6190(GM_CTX) {
    R(3) = 0;
}

/* 0x807C61A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bjc_sinit(GM_CTX) {
    I2_FN(0x807C61A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 304;
    NV_R(27, BJC_PROFILE);
    R(5) = R(27) + 932;
    R(11) = gm_u32(R(27) + 932);
    R(4) = R(27) + 944;
    R(3) = R(27) + 956;
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, BJC_BSS_6878);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(27) + 1184);
    R(8) = gm_u32(R(27) + 944);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 956);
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
    BL(0x807C6220u, hle_fn_2_56E30);
    NV_R(31, R(3));
    R(4) = R(25);
    R(3) = R(26) + 12;
    BL(0x807C6230u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 12;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(11) = gm_u32(sp + 256);
    NV_R(29, BJC_DATA_3C84);
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    NV_R(30, 0x807C0000u);
    R(8) = gm_u32(sp + 244);
    NV_R(28, BJC_DATA_3CB8);
    R(7) = gm_u32(sp + 224);
    R(4) = R(30) + 26528;
    R(6) = gm_u32(sp + 228);
    R(5) = R(26) + 0;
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
    gm_set_u32(R(26) + 12, R(29));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x807C62A4u, __register_global_object_8076D820);
    R(3) = R(27) + 968;
    R(6) = R(27) + 980;
    R(5) = R(27) + 992;
    NV_R(25, gm_u32(R(27) + 968));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1216;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 80;
    R(10) = gm_u32(R(27) + 980);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 992);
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
    BL(0x807C6304u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 80;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x807C0000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) + 26432;
    R(10) = gm_u32(sp + 200);
    R(5) = R(26) + 64;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(26) + 80, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807C6364u, __register_global_object_8076D820);
    R(3) = R(27) + 1004;
    R(6) = R(27) + 1016;
    R(5) = R(27) + 1028;
    NV_R(25, gm_u32(R(27) + 1004));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1244;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 144;
    R(10) = gm_u32(R(27) + 1016);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1028);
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
    BL(0x807C63C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 144;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 26432;
    R(11) = gm_u32(sp + 184);
    R(5) = R(26) + 128;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(26) + 144, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807C6420u, __register_global_object_8076D820);
    R(3) = R(27) + 1040;
    R(6) = R(27) + 1052;
    R(5) = R(27) + 1064;
    NV_R(25, gm_u32(R(27) + 1040));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1272;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 208;
    R(10) = gm_u32(R(27) + 1052);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1064);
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
    BL(0x807C6480u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 208;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 26432;
    R(11) = gm_u32(sp + 148);
    R(5) = R(26) + 192;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x807C64DCu, __register_global_object_8076D820);
    R(3) = R(27) + 1076;
    R(6) = R(27) + 1088;
    R(5) = R(27) + 1100;
    NV_R(25, gm_u32(R(27) + 1076));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1304;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 272;
    R(10) = gm_u32(R(27) + 1088);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1100);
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
    BL(0x807C653Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 272;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 26432;
    R(11) = gm_u32(sp + 112);
    R(5) = R(26) + 256;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x807C6598u, __register_global_object_8076D820);
    R(3) = R(27) + 1112;
    R(6) = R(27) + 1124;
    R(5) = R(27) + 1136;
    NV_R(25, gm_u32(R(27) + 1112));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1332;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 336;
    R(10) = gm_u32(R(27) + 1124);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1136);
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
    BL(0x807C65F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 336;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 26432;
    R(11) = gm_u32(sp + 76);
    R(5) = R(26) + 320;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x807C6654u, __register_global_object_8076D820);
    R(5) = R(27) + 1148;
    R(4) = R(27) + 1160;
    R(3) = R(27) + 1172;
    R(11) = gm_u32(R(27) + 1148);
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, R(27) + 1364);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1160);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1172);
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
    BL(0x807C66B0u, hle_fn_2_59050);
    NV_R(31, R(3));
    R(4) = R(28);
    R(3) = R(26) + 396;
    BL(0x807C66C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 396;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(30) + 26528;
    R(11) = gm_u32(sp + 40);
    R(5) = R(26) + 384;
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
    gm_set_u32(R(26) + 396, R(29));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x807C6720u, __register_global_object_8076D820);
    R(11) = sp + 304;
}

/* 0x807C6800: not read further (by use): no calls */
static void bjc_c6800(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x807C6AF0: the profile's build (BOOMERANG): new daBoomerang_c, its constructor inlined (the vtable 0x80953D28) */
static void bmr_build(GM_CTX) {
    I2_FN(0x807C6AF0u);
    R(3) = 1144;
    BL(0x807C6B0Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807C6B1Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = D_803017D0;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807C6B30u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1028;
        gm_set_u32(R(30) + 1012, R(31));
        R(4) = BMR_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        gm_set_u32(R(30) + 1024, R(31));
        BL(0x807C6B54u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1040, R(31));
        gm_set_u32(R(30) + 1136, R(31));
    }
    R(3) = R(30);
}

/* 0x807C6B80: not read further (by use): calls ActivePhysics_InitWithStruct; fields + 4, + 256, + 258, + 916, + 1128 */
static void bmr_c6b80(GM_CTX) {
    I2_FN(0x807C6B80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(0) = 0x43300000u;
    R(8) = 0;
    R(12) = rotl32(R(30), 16) & 0xFFu;
    R(4) = 0x90000u;
    R(5) = R(12) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(5));
    NV_R(27, BMR_RO_6078);
    R(6) = R(4) - 32256;
    gm_set_u32(sp + 8, R(0));
    NV_R(28, R(30) & 0x1u);
    { uint32_t ea_ = (R(27) + 88); FU(2) = ld64(base, ea_); }
    NV_R(29, -8192);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    R(11) = 1;
    gm_set_u32(sp + 20, R(5));
    R(9) = 3;
    FS(1, F(0) - F(2));
    LFS(7, R(27) + 72);
    gm_set_u32(sp + 16, R(0));
    R(7) = 79;
    LFS(10, R(27) + 68);
    R(10) = R(27) + 16;
    gm_set_u32(sp + 28, R(5));
    FS(9, F(7) / F(1));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    R(5) = rotl32(R(30), 1) & 0x2u;
    gm_set_u32(sp + 24, R(0));
    R(4) = R(27) + 60;
    LFS(6, R(27) + 76);
    FS(1, F(0) - F(2));
    LFS(4, R(27) + 84);
    NV_R(30, (int16_t)ld16(base, (R(4) + R(5))));
    NV_R(31, R(3));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(4) = R(31);
    FS(8, F(7) / F(1));
    LFS(5, R(27) + 80);
    LFS(3, R(27) + 16);
    R(5) = R(3) + 1100;
    LFS(1, R(10) + 8);
    R(0) = gm_u32(R(10) + 32);
    FS(0, F(0) - F(2));
    LFS(2, R(10) + 4);
    gm_set_u8(R(3) + 840, (uint8_t)R(28));
    FS(7, F(7) / F(0));
    LFS(0, R(10) + 12);
    st16(base, (R(3) + 256), R(29));
    st16(base, (R(3) + 258), R(30));
    STFS(R(3) + 220, 10);
    STFS(R(3) + 224, 10);
    STFS(R(3) + 228, 10);
    gm_set_u32(R(3) + 1076, R(12));
    STFS(R(3) + 1064, 9);
    STFS(R(3) + 1068, 8);
    STFS(R(3) + 1072, 7);
    gm_set_u8(R(3) + 877, (uint8_t)R(11));
    STFS(R(3) + 208, 6);
    STFS(R(3) + 212, 5);
    STFS(R(3) + 216, 6);
    STFS(R(3) + 792, 4);
    STFS(R(3) + 796, 4);
    STFS(R(3) + 1100, 3);
    STFS(R(3) + 1104, 2);
    STFS(R(3) + 1108, 1);
    STFS(R(3) + 1112, 0);
    gm_set_u8(R(3) + 1116, (uint8_t)R(9));
    gm_set_u8(R(3) + 1117, (uint8_t)R(8));
    gm_set_u32(R(3) + 1120, R(7));
    gm_set_u32(R(3) + 1124, R(6));
    st16(base, (R(3) + 1128), R(8));
    gm_set_u32(R(3) + 1132, R(0));
    R(3) = R(3) + 328;
    BL(0x807C6CC0u, hle_ActivePhysics_InitWithStruct);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = BMR_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807C6CDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 64;
}

/* 0x807C6D00: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BD0 (by use) */
static void bmr_createModel_6d00(GM_CTX) {
    I2_FN(0x807C6D00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, BMR_PROFILE);
    NV_R(30, R(3));
    R(5) = R(31) + 12;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(31) + 28;
    R(3) = R(6) + 4;
    BL(0x807C6D38u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1024, R(3));
    R(3) = R(30) + 1024;
    R(4) = R(31) + 36;
    BL(0x807C6D48u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1028;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807C6D68u, hle_fn_8016A3A0);
    R(3) = R(30) + 1028;
    BL(0x807C6D70u, hle_sub_80064BD0);
}

/* 0x807C6D90: daBoomerang_c::draw (vtable 0x80953D28 + 0x2C) */
static void bmr_draw(GM_CTX) {
    I2_FN(0x807C6D90u);
    { uint32_t ea_ = R(3) + 1028; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C6DACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807C6DC0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, PSMTXConcat_801C0540, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void bmr_calcModel_6dc0(GM_CTX) {
    I2_FN(0x807C6DC0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, BMR_RO_6078);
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
    BL(0x807C6E20u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807C6E34u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807C6E48u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 96);
    R(3) = sp + 88;
    LFS(2, R(31) + 100);
    LFS(3, R(31) + 76);
    BL(0x807C6E5Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x807C6E6Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807C6E80u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 80);
    R(3) = sp + 40;
    LFS(2, R(31) + 104);
    LFS(3, R(31) + 76);
    BL(0x807C6E94u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x807C6EA4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807C6EB8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1028;
    R(4) = R(30) + 124;
    BL(0x807C6EC4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1028;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x807C6ED0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1028;
    R(4) = 0;
    BL(0x807C6EDCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x807C6F00: not read further (by use): calls bmr_c6f50, Delete__7fBase_cFv; fields + 1040 */
static void bmr_c6f00(GM_CTX) {
    I2_FN(0x807C6F00u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1040);
    if (CMPS(R(0), 0) != 0) {
        BL(0x807C6F24u, hle_fn_2_597A0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x807C6F34u, hle_Delete__7fBase_cFv);
        }
    }
}

/* 0x807C6F50: not read further (by use): calls screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc; fields + 841 */
static void bmr_c6f50(GM_CTX) {
    I2_FN(0x807C6F50u);
    gptr sp = gm_frame_sp;
    R(6) = BMR_RO_6078;
    LFS(1, R(6) + 128);
    R(4) = R(6) + 112;
    LFS(0, R(6) + 132);
    R(5) = sp + 8;
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(3) + 841);
    R(3) = R(3) + AC_POS_X;
    BL(0x807C6F90u, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x807C6FB0: not read further (by use): no calls; fields + 258, + 840 */
static void bmr_c6fb0(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(7) = BMR_RO_6078;
    LFS(2, R(4) + 232);
    LFS(0, R(7) + 152);
    R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(7) + 164);
    R(4) = R(7) + 136;
    FS(2, F(0) * F(2));
    LFS(0, R(4) + R(6));
    LFS(5, R(7) + 156);
    R(5) = R(7) + 144;
    LFS(4, R(7) + 76);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    FS(6, F(2) + F(0));
    R(4) = R(7) + 60;
    LFS(3, R(7) + 160);
    LFS(2, R(5) + R(6));
    LFS(0, R(7) + 168);
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    STFS(R(3) + AC_SPEED_X, 6);
    STFS(R(3) + AC_SPEED_Y, 5);
    STFS(R(3) + AC_SPEED_Z, 4);
    STFS(R(3) + AC_ACCEL_Y, 3);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_MAX_FALL_SPEED, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + AC_ACCEL_F, 0);
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
}

/* 0x807C7030: daBoomerang_c::initializeState_Wait (its StateID's, sinit) */
static void bmr_initializeState_Wait(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(0, F_0_60C4);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x807C7050: daBoomerang_c::finalizeState_Wait (its StateID's, sinit) */
static void bmr_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807C7060: daBoomerang_c::executeState_Wait (its StateID's, sinit) */
static void bmr_executeState_Wait(GM_CTX) {
    I2_FN(0x807C7060u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1076);
    if (CMPS(R(4), 0) > 0) {
        LFS(1, R(3) + 220);
        R(0) = R(4) - 1;
        LFS(0, R(3) + 1064);
        LFS(3, R(3) + 224);
        FS(4, F(1) + F(0));
        LFS(2, R(3) + 1068);
        LFS(1, R(3) + 228);
        LFS(0, R(3) + 1072);
        FS(2, F(3) + F(2));
        gm_set_u32(R(3) + 1076, R(0));
        FS(0, F(1) + F(0));
        STFS(R(3) + 220, 4);
        STFS(R(3) + 224, 2);
        STFS(R(3) + 228, 0);
    } else {
        R(4) = 0x80930000u;
        LFS(0, F_1_60B8);
        STFS(R(3) + 220, 0);
        STFS(R(3) + 224, 0);
        STFS(R(3) + 228, 0);
    }
    R(3) = gm_u32(R(3) + 1136);
    BL(0x807C70D8u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C70FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358004;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C7114u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 1040);
                if (CMPS(R(0), 0) != 0) {
                    R(12) = gm_u32(R(31) + 916);
                    R(3) = R(31) + 916;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = BMR_SID_GO;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807C7158u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(31) + 916);
                    R(3) = R(31) + 916;
                    R(12) = gm_u32(R(12) + 28);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807C716Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                return;
            }
        }
    }
    R(3) = R(31);
    BL(0x807C712Cu, hle_Delete__7fBase_cFv);
}

/* 0x807C7180: daBoomerang_c::initializeState_Go (its StateID's, sinit) */
static void bmr_initializeState_Go(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = BMR_RO_6078;
    LFS(1, R(3) + AC_POS_X);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(5) + 176);
    R(4) = R(5) + 0;
    LFS(4, R(5) + 172);
    LFS(5, R(4) + R(0));
    R(4) = 80;
    LFS(3, R(5) + 76);
    R(0) = 30;
    LFS(0, R(3) + AC_POS_Y);
    STFS(R(3) + AC_SPEED_X, 5);
    STFS(R(3) + AC_SPEED_Y, 4);
    STFS(R(3) + AC_SPEED_Z, 3);
    STFS(R(3) + AC_POS_Z, 2);
    STFS(R(3) + 1044, 1);
    STFS(R(3) + 1048, 0);
    STFS(R(3) + 1052, 2);
    gm_set_u32(R(3) + 1056, R(4));
    gm_set_u32(R(3) + 1060, R(0));
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x807C71E0: daBoomerang_c::finalizeState_Go (its StateID's, sinit) */
static void bmr_finalizeState_Go(GM_CTX) {
    return;
}

/* 0x807C71F0: daBoomerang_c::executeState_Go (its StateID's, sinit) */
static void bmr_executeState_Go(GM_CTX) {
    I2_FN(0x807C71F0u);
    gptr sp = gm_frame_sp;
    R(7) = BMR_RO_6078;
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 1060);
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(5) + 2048;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1060, R(0));
    } else {
        LFS(2, R(3) + 236);
        LFS(1, R(7) + 180);
        LFS(0, R(7) + 184);
        FS(1, F(2) - F(1));
        STFS(R(3) + 236, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(3) + 236, 0);
        }
    }
    R(4) = gm_u32(R(3) + 1056);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1056, R(0));
    } else {
        R(0) = gm_u8(R(3) + 840);
        R(5) = R(7) + 8;
        LFS(3, R(3) + 232);
        R(4) = R(7) + 0;
        R(6) = R(0) ^ 0x1u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        LFS(1, R(4) + R(0));
        LFS(2, R(5) + R(6));
        LFS(0, R(7) + 76);
        FS(2, F(3) + F(2));
        STFS(R(3) + 232, 2);
        FS(1, F(2) * F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = BMR_SID_RETURN;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C72C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = R(29);
    BL(0x807C72D0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x807C72E8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 492;
    R(7) = 0;
    BL(0x807C7300u, fn_80198660);
}

/* 0x807C7320: daBoomerang_c::initializeState_Vanish (its StateID's, sinit) */
static void bmr_initializeState_Vanish(GM_CTX) {
    GM_FN(0x807C7320u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(7) = 8;
    R(6) = 0x80930000u;
    R(5) = R(7) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(5));
    R(4) = 0x80930000u;
    { uint32_t ea_ = (R(6) + 24784); FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(3, R(4) + 24760);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(5));
    FS(0, F(0) - F(4));
    LFS(5, R(3) + 232);
    gm_set_u32(sp + 24, R(0));
    FS(2, F(3) / F(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(5));
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    gm_set_u32(R(3) + 1076, R(7));
    FS(0, F(0) - F(4));
    STFS(R(3) + 1064, 2);
    FS(1, F(1) - F(4));
    FU(2) = FU(5) & ~0x8000000000000000ull;
    FS(0, F(3) / F(0));
    STFS(R(3) + 1072, 0);
    FS(1, F(3) / F(1));
    STFS(R(3) + 1068, 1);
    F(0) = frsp(F(2));
    STFS(R(3) + 268, 0);
}

/* 0x807C73B0: daBoomerang_c::finalizeState_Vanish (its StateID's, sinit) */
static void bmr_finalizeState_Vanish(GM_CTX) {
    return;
}

/* 0x807C73C0: daBoomerang_c::executeState_Vanish (its StateID's, sinit) */
static void bmr_executeState_Vanish(GM_CTX) {
    I2_FN(0x807C73C0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    LFS(1, R(3) + 1096);
    LFS(0, R(3) + AC_POS_Z);
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    FS(4, F(1) - F(0));
    R(0) = (int16_t)ld16(base, (R(3) + 1084));
    LFS(3, R(3) + 1092);
    LFS(2, R(3) + AC_POS_Y);
    R(0) = R(4) + R(0);
    LFS(1, R(3) + 1088);
    LFS(0, R(3) + AC_POS_X);
    FS(2, F(3) - F(2));
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    R(3) = sp + 16;
    FS(0, F(1) - F(0));
    STFS(sp + 20, 2);
    STFS(sp + 16, 0);
    STFS(sp + 24, 4);
    BL(0x807C7424u, hle_fn_80170980);
    LFS(4, R(29) + AC_SPEED_F);
    R(5) = 0x80430000u;
    LFS(0, sp + 16);
    R(3) = sp + 8;
    LFS(2, R(29) + AC_POS_X);
    R(4) = R(29) + AC_POS_X;
    FS(3, F(4) * F(0));
    LFS(1, R(29) + AC_POS_Y);
    LFS(0, R(29) + AC_POS_Z);
    NV_R(31, gm_u32(R(29) + 0));
    FS(2, F(2) + F(3));
    STFS(R(29) + AC_POS_X, 2);
    LFS(2, sp + 20);
    FS(2, F(4) * F(2));
    FS(1, F(1) + F(2));
    STFS(R(29) + AC_POS_Y, 1);
    LFS(1, sp + 24);
    FS(1, F(4) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(29) + AC_POS_Z, 0);
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    BL(0x807C747Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 492;
    R(7) = 0;
    BL(0x807C7494u, fn_80198660);
    R(3) = gm_u32(R(29) + 1076);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(29) + 1076, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(29);
        BL(0x807C74ACu, hle_Delete__7fBase_cFv);
    } else {
        LFS(1, R(29) + AC_SCALE_X);
        LFS(0, R(29) + 1064);
        LFS(3, R(29) + AC_SCALE_Y);
        FS(4, F(1) - F(0));
        LFS(2, R(29) + 1068);
        LFS(1, R(29) + AC_SCALE_Z);
        LFS(0, R(29) + 1072);
        FS(2, F(3) - F(2));
        STFS(R(29) + AC_SCALE_X, 4);
        FS(0, F(1) - F(0));
        STFS(R(29) + AC_SCALE_Y, 2);
        STFS(R(29) + AC_SCALE_Z, 0);
    }
}

/* 0x807C7500: daBoomerang_c::initializeState_Return (its StateID's, sinit) */
static void bmr_initializeState_Return(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = 240;
    LFS(0, F_0_60C4);
    R(0) = 2048;
    STFS(R(3) + AC_SPEED_Y, 0);
    gm_set_u32(R(3) + 1080, R(4));
    st16(base, (R(3) + 1084), R(0));
}

/* 0x807C7520: daBoomerang_c::finalizeState_Return (its StateID's, sinit) */
static void bmr_finalizeState_Return(GM_CTX) {
    return;
}

/* 0x807C7530: daBoomerang_c::executeState_Return (its StateID's, sinit) */
static void bmr_executeState_Return(GM_CTX) {
    I2_FN(0x807C7530u);
    gptr sp = gm_frame_sp;
    NV_R(31, BMR_RO_6078);
    R(4) = R(31) + 8;
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(1, R(3) + AC_SPEED_X);
    R(0) = R(0) ^ 0x1u;
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    R(4) = R(31) + 0;
    LFS(2, R(4) + R(0));
    FS(0, F(1) + F(0));
    R(0) = (int16_t)ld16(base, (R(3) + 1084));
    FU(1) = FU(2) & ~0x8000000000000000ull;
    R(0) = R(5) + R(0);
    STFS(R(3) + AC_SPEED_X, 0);
    FU(3) = FU(0) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    F(0) = frsp(F(3));
    if (wm_fge(GM_PASS, 0, 1)) {
        STFS(R(3) + 232, 2);
    }
    R(3) = R(28);
    BL(0x807C75B8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(28) + 0));
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(28) + AC_POS_X;
    BL(0x807C75D0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = sp + 8;
    R(4) = 492;
    R(7) = 0;
    BL(0x807C75E8u, fn_80198660);
    R(0) = gm_u32(R(28) + 1080);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(28) + 1080, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BMR_SID_FALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C7614u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(28) + 1136);
    BL(0x807C7620u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 876);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 912);
            if (CMPS(R(0), 0) == 0) {
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x807C7654u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = D_80358004;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x807C766Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(29) + 172);
                    LFS(0, R(28) + AC_POS_X);
                    LFS(2, R(31) + 188);
                    FS(0, F(1) - F(0));
                    FU(0) = FU(0) & ~0x8000000000000000ull;
                    F(0) = frsp(F(0));
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (CR_BIT(ctx, 0)) {
                        LFS(0, R(29) + 172);
                        STFS(R(28) + 1088, 0);
                        R(3) = R(28) + 916;
                        LFS(0, R(31) + 192);
                        R(4) = BMR_SID_VANISH;
                        LFS(1, R(29) + 176);
                        STFS(R(28) + 1092, 1);
                        FS(0, F(1) + F(0));
                        LFS(1, R(29) + 180);
                        STFS(R(28) + 1096, 1);
                        STFS(R(28) + 1092, 0);
                        R(12) = gm_u32(R(28) + 916);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x807C76DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x807C7700: daBoomerang_c::initializeState_Fall (its StateID's, sinit) */
static void bmr_initializeState_Fall(GM_CTX) {
    LFS(0, R(3) + AC_SPEED_X);
    R(5) = BMR_RO_6078;
    LFS(3, R(5) + 76);
    cr_fcmp(ctx, 0, F(0), F(3));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    LFS(2, R(5) + 208);
    R(0) = rotl32(R(0), 3) & 0x1u;
    LFS(1, R(5) + 212);
    R(0) = cntlzw(R(0));
    LFS(0, R(5) + 216);
    R(0) = rotl32(R(0), 29) & 0x1FFFFFFCu;
    R(4) = R(5) + 200;
    LFS(4, R(4) + R(0));
    STFS(R(3) + AC_SPEED_MAX_X, 4);
    STFS(R(3) + AC_SPEED_MAX_Y, 2);
    STFS(R(3) + 252, 3);
    STFS(R(3) + AC_ACCEL_F, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x807C7760: daBoomerang_c::finalizeState_Fall (its StateID's, sinit) */
static void bmr_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x807C7770: daBoomerang_c::executeState_Fall (its StateID's, sinit) */
static void bmr_executeState_Fall(GM_CTX) {
    I2_FN(0x807C7770u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + 1084));
    R(0) = R(4) - 2;
    st16(base, (R(3) + 1084), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), 1792) < 0) {
        R(0) = 1792;
        st16(base, (R(3) + 1084), R(0));
    }
    R(4) = (int16_t)ld16(base, (R(3) + 256));
    R(0) = (int16_t)ld16(base, (R(3) + 1084));
    R(0) = R(4) + R(0);
    st16(base, (R(3) + 256), R(0));
    R(3) = R(29);
    BL(0x807C77C4u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x807C77CCu, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x807C77D4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x807C77ECu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 492;
    R(7) = 0;
    BL(0x807C7804u, fn_80198660);
}

/* 0x807C7820: not read further (by use): no calls; fields + 256, + 258, + 260, + 1016, + 1018, + 1020 */
static void bmr_c7820(GM_CTX) {
    R(5) = ld16(base, (R(3) + 1016));
    R(0) = ld16(base, (R(3) + 1020));
    R(4) = ld16(base, (R(3) + 1018));
    R(7) = (int16_t)R(5);
    R(8) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(0) = (int16_t)R(0);
    R(5) = (int16_t)R(4);
    R(6) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(7) = R(8) + R(7);
    R(5) = R(6) + R(5);
    st16(base, (R(3) + AC_ANGLE_X), R(7));
    R(0) = R(4) + R(0);
    st16(base, (R(3) + AC_ANGLE_Y), R(5));
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
}

/* 0x807C7860: (empty; no StateID or vtable here refers to it) (by use) */
static void bmr_noop_c7860(GM_CTX) {
    return;
}

/* 0x807C7870: (empty; no StateID or vtable here refers to it) (by use) */
static void bmr_noop_c7870(GM_CTX) {
    return;
}

/* 0x807C7880: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80198660; fields + 0 */
static void bmr_c7880(GM_CTX) {
    I2_FN(0x807C7880u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = R(3);
    NV_R(31, gm_u32(R(3) + 0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x807C78B0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 492;
    R(7) = 0;
    BL(0x807C78C8u, fn_80198660);
}

/* 0x807C78E0: not read further (by use): no calls; fields + 256 */
static void bmr_c78e0(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(0) = R(4) + 5120;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
}

/* 0x807C78F0: daBoomerang_c::finalUpdate (vtable 0x80953D28 + 0x5C) */
static void bmr_finalUpdate(GM_CTX) {
    hle_fn_2_59610(ctx, base); return;
}

/* 0x807C7900: daBoomerang_c::dtor (vtable 0x80953D28 + 0x48) */
static void bmr_dtor(GM_CTX) {
    I2_FN(0x807C7900u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1028;
        BL(0x807C7930u, hle_fn_8016A340);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 976;
            R(4) = -1;
            BL(0x807C7944u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807C7950u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807C7960u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807C7980: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bmr_sinit(GM_CTX) {
    I2_FN(0x807C7980u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, BMR_PROFILE);
    R(3) = R(29) + 432;
    NV_R(27, gm_u32(R(29) + 432));
    R(6) = R(29) + 444;
    R(5) = R(29) + 456;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, BMR_BSS_6A38);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 612;
    R(10) = gm_u32(R(29) + 444);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 456);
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
    BL(0x807C7A04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, BMR_DATA_3FE8);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x807C0000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) + 32128;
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
    BL(0x807C7A6Cu, __register_global_object_8076D820);
    R(3) = R(29) + 468;
    R(6) = R(29) + 480;
    R(5) = R(29) + 492;
    NV_R(27, gm_u32(R(29) + 468));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 640;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 480);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 492);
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
    BL(0x807C7ACCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 32128;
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
    BL(0x807C7B28u, __register_global_object_8076D820);
    R(3) = R(29) + 504;
    R(6) = R(29) + 516;
    R(5) = R(29) + 528;
    NV_R(27, gm_u32(R(29) + 504));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 668;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 516);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 528);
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
    BL(0x807C7B88u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 32128;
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
    BL(0x807C7BE4u, __register_global_object_8076D820);
    R(3) = R(29) + 540;
    R(6) = R(29) + 552;
    R(5) = R(29) + 564;
    NV_R(27, gm_u32(R(29) + 540));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 700;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 552);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 564);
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
    BL(0x807C7C44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 32128;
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
    BL(0x807C7CA0u, __register_global_object_8076D820);
    R(3) = R(29) + 576;
    R(6) = R(29) + 588;
    R(5) = R(29) + 600;
    NV_R(27, gm_u32(R(29) + 576));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 728;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 588);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 600);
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
    BL(0x807C7D00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 32128;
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
    BL(0x807C7D5Cu, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* 0x807C7F00: the profile's build (BOSS_KAMECK_DEMO): new daBossKameckDemo_c, its constructor inlined (the vtable 0x80954050) */
static void bkd_build(GM_CTX) {
    I2_FN(0x807C7F00u);
    R(3) = 1000;
    BL(0x807C7F18u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807C7F28u, __ct__13dActorState_cFv_80066FC0);
        R(0) = 0;
        gm_set_u32(R(31) + 984, R(0));
        R(3) = BKD_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807C7F60: not read further (by use): calls demoControlAllPlayers__7WLClassFv */
static void bkd_c7f60(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25452);
    hle_demoControlAllPlayers__7WLClassFv(ctx, base); return;
}

/* 0x807C7F70: daBossKameckDemo_c::postExecute (vtable 0x80954050 + 0x28) */
static void bkd_postExecute(GM_CTX) {
    if (CMPS(R(4), 2) == 0) {
        R(5) = gm_u32(R(3) + 976);
        R(0) = R(5) + 1;
        gm_set_u32(R(3) + 976, R(0));
    }
    hle_afterExecute__13dStageActor_cFi(ctx, base); return;
}

/* 0x807C7F90: daBossKameckDemo_c::draw (vtable 0x80954050 + 0x2C) */
static void bkd_draw(GM_CTX) {
    I2_FN(0x807C7F90u);
    BL(0x807C7FA0u, onDraw__12daBossDemo_cFv_8001CCF0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x807C7FC0: daBossKameckDemo_c::doDelete (vtable 0x80954050 + 0x14) */
static void bkd_doDelete(GM_CTX) {
    I2_FN(0x807C7FC0u);
    BL(0x807C7FD0u, onDelete__12daBossDemo_cFv_8001CD10);
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 25452);
    BL(0x807C7FE0u, hle_disableDemoControl__7WLClassFb);
    R(3) = 1;
}

/* 0x807C8000: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void bkd_c8000(GM_CTX) {
    R(3) = 195;
    R(4) = 0;
    hle_search__7fBase_cF6ActorsP7fBase_c(ctx, base); return;
}

/* 0x807C8010: not read further (by use): calls fn_8019bd90__11SndSceneMgrFi */
static void bkd_c8010(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23384);
    fn_8019bd90__11SndSceneMgrFi_8019BC50(ctx, base); return;
}

/* 0x807C8020: not read further (by use): calls fn_8019be60__11SndSceneMgrFi */
static void bkd_c8020(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23384);
    fn_8019be60__11SndSceneMgrFi_8019BD20(ctx, base); return;
}

/* 0x807C8030: not read further (by use): no calls */
static void bkd_c8030(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = 1;
    R(4) = gm_u32(R(4) - 24816);
    gm_set_u32(R(4) + 348, R(0));
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x807C8050: not read further (by use): calls fn_8005CDD0, getDispCenterY__8dGameComFv, fn_800B30C0, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, getPlayer__9daPyMng_cFi, setAnimePlayWithAnimID__10daPlBase_cFi ..; fields + 96, + 864, + 916, + 984 */
static void bkd_c8050(GM_CTX) {
    I2_FN(0x807C8050u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + 864);
    NV_R(31, R(3));
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25452);
            BL(0x807C80DCu, hle_fn_8005CDD0);
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 48;
                return;
            }
            R(3) = gm_u32(R(31) + 864);
            R(0) = 0;
            gm_set_u32(R(31) + 976, R(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 48;
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(0) = gm_u32(R(3) + 976);
            if (CMPS(R(0), 30) < 0) {
                R(11) = sp + 48;
                return;
            }
            BL(0x807C810Cu, getDispCenterY__8dGameComFv_800B30E0);
            FU(31) = FU(1);
            BL(0x807C8114u, fn_800B30C0);
            R(3) = 0x80930000u;
            STFS(sp + 8, 1);
            LFS(0, F_3856);
            R(5) = sp + 8;
            STFS(sp + 12, 31);
            R(3) = 30;
            R(4) = 0;
            R(6) = 0;
            STFS(sp + 16, 0);
            R(7) = 0;
            BL(0x807C8140u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
            R(12) = gm_u32(R(3) + 96);
            NV_R(28, R(3));
            R(12) = gm_u32(R(12) + 212);
            R(4) = BKD_BSS_9C6C;
            ctx->ctr = R(12);
            { ctx->lr = 0x807C815Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(27, 0);
            NV_R(29, 0x80430000u);
            NV_R(30, 1);
            for (;;) {
                R(0) = R(27) & 0xFFu;
                R(3) = gm_u8(R(29) - 25432);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
                R(0) = R(3) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(27);
                    BL(0x807C8184u, hle_getPlayer__9daPyMng_cFi);
                    R(4) = 147;
                    BL(0x807C818Cu, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                }
                NV_R(27, R(27) + 1);
                if (CMPS(R(27), 4) >= 0) break;
                GM_LOOP();
            }
            R(3) = gm_u32(R(28) + 288);
            R(0) = 3;
            R(3) = R(3) | 0x8u;
            gm_set_u32(R(28) + 288, R(3));
            gm_set_u32(R(28) + 896, R(0));
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 48;
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = 30;
            R(4) = 0;
            BL(0x807C81C8u, hle_search__7fBase_cF6ActorsP7fBase_c);
            NV_R(27, R(3));
            BL(0x807C81D0u, hle_fn_2_ABAA0);
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 48;
                return;
            }
            R(0) = gm_u32(R(27) + 288);
            R(3) = R(27);
            R(0) = R(0) & 0xFFFFFFF7u;
            gm_set_u32(R(27) + 288, R(0));
            BL(0x807C81ECu, hle_Delete__7fBase_cFv);
            R(3) = gm_u32(R(31) + 984);
            BL(0x807C81F4u, hle_search__7fBase_cFUi);
            R(12) = gm_u32(R(3) + 96);
            R(4) = D_80358704;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C820Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 48;
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            R(3) = gm_u32(R(3) + 984);
            BL(0x807C8224u, hle_search__7fBase_cFUi);
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C8234u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358704;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C824Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(11) = sp + 48;
                return;
            }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 280);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C8270u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = 0;
            gm_set_u32(R(31) + 976, R(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 48;
            return;
        }
        if (CMPS(R(0), 6) == 0) {
            R(0) = gm_u32(R(3) + 976);
            if (CMPS(R(0), 0) >= 0) {
                R(3) = 0x80430000u;
                R(4) = 1;
                R(3) = gm_u32(R(3) - 25452);
                BL(0x807C82A4u, hle_disableDemoControl__7WLClassFb);
                R(3) = 0x80430000u;
                R(5) = gm_u32(ENEMYMNG_P);
                R(0) = 0;
                R(3) = R(31) + 916;
                R(4) = D_803526F0;
                gm_set_u32(R(5) + 348, R(0));
                R(12) = gm_u32(R(31) + 916);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807C82D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(11) = sp + 48;
            return;
        }
        R(11) = sp + 48;
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 25452);
    BL(0x807C80B8u, hle_fn_8005CCD0);
    if (CMPS(R(3), 0) == 0) {
        R(11) = sp + 48;
        return;
    }
    R(3) = gm_u32(R(31) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
    R(11) = sp + 48;
}

/* 0x807C82F0: (empty; no StateID or vtable here refers to it) (by use) */
static void bkd_noop_c82f0(GM_CTX) {
    return;
}

/* 0x807C8300: not read further (by use): calls demoControlAllPlayers__7WLClassFv, fn_8001CD20 */
static void bkd_c8300(GM_CTX) {
    I2_FN(0x807C8300u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, 1);
    NV_R(30, R(3));
    R(6) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
    R(4) = 0x80430000u;
    gm_set_u8(R(6) + 3018, (uint8_t)R(31));
    R(3) = gm_u32(ENEMYMNG_P);
    gm_set_u32(R(3) + 348, R(31));
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    BL(0x807C8340u, hle_demoControlAllPlayers__7WLClassFv);
    R(3) = R(30);
    BL(0x807C8348u, fn_8001CD20);
    gm_set_u32(R(30) + 864, R(31));
}

/* 0x807C8370: not read further (by use): calls fn_8005CCD0, sub_8019C390_8019C250, GameMgrBossEndFunc_8001CDB0, search__7fBase_cFUi, fn_8001CE60, setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e; fields + 864 */
static void bkd_c8370(GM_CTX) {
    I2_FN(0x807C8370u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 864);
    if (CMPU(R(5), 0x8u) > 0) {
        return;
    }
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = BKD_DATA_402C;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x807C83A8u: {
        R(3) = 0x80430000u;
        R(4) = 2;
        R(3) = gm_u32(R(3) - 25452);
        BL(0x807C83B8u, hle_fn_8005CCD0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807C83D0u: {
        R(0) = gm_u32(R(3) + 992);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(4) = gm_u32(R(3) + 992);
        R(0) = R(5) + 1;
        gm_set_u32(R(3) + 864, R(0));
        R(0) = R(4) & 0xFFFFFFFEu;
        gm_set_u32(R(3) + 992, R(0));
        return;
    }
    case 0x807C83F4u: {
        R(3) = 0x80430000u;
        R(4) = 3;
        R(3) = gm_u32(R(3) - 25452);
        BL(0x807C8404u, hle_fn_8005CCD0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 0;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x807C841Cu, sub_8019C390_8019C250);
        R(3) = gm_u32(R(31) + 864);
        R(0) = -1;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807C8434u: {
        R(0) = gm_u32(R(3) + 976);
        if (CMPS(R(0), 260) < 0) {
            return;
        }
        R(4) = 0x80430000u;
        R(0) = 1;
        R(4) = gm_u32(R(4) - 23768);
        gm_set_u8(R(4) + 1100, (uint8_t)R(0));
        BL(0x807C8454u, GameMgrBossEndFunc_8001CDB0);
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807C8464u: {
        R(4) = 0x80430000u;
        R(4) = gm_u32(R(4) - 23768);
        R(0) = gm_u32(R(4) + 1092);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = R(5) + 1;
        R(4) = -1;
        gm_set_u32(R(3) + 976, R(4));
        gm_set_u32(R(3) + 864, R(0));
        return;
    }
    case 0x807C848Cu: {
        R(0) = gm_u32(R(3) + 976);
        if (CMPS(R(0), 1) < 0) {
            return;
        }
        R(3) = gm_u32(R(3) + 984);
        BL(0x807C84A0u, hle_search__7fBase_cFUi);
        R(0) = 3;
        gm_set_u32(R(3) + 896, R(0));
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_80358804;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C84C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807C84D0u: {
        R(3) = 0x80430000u;
        R(4) = 4;
        R(3) = gm_u32(R(3) - 25452);
        BL(0x807C84E0u, hle_fn_8005CCD0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = -1;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807C8500u: {
        R(0) = gm_u32(R(3) + 976);
        if (CMPS(R(0), 200) >= 0) {
            R(4) = 0;
            BL(0x807C8514u, fn_8001CE60);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 3;
                R(4) = 0;
                R(5) = 0;
                R(6) = 5;
                BL(0x807C8530u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
            }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
        }
    }
    case 0x807C853Cu: {
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x807C8550: (empty; no StateID or vtable here refers to it) (by use) */
static void bkd_noop_c8550(GM_CTX) {
    return;
}

/* 0x807C8560: not read further (by use): no calls */
static void bkd_c8560(GM_CTX) {
    R(3) = 1;
}

/* 0x807C8570: not read further (by use): no calls; fields + 980 */
static void bkd_c8570(GM_CTX) {
    R(3) = gm_u32(R(3) + 980);
}

/* 0x807C8580: not read further (by use): no calls */
static void bkd_c8580(GM_CTX) {
    gm_set_u32(R(3) + 984, R(4));
}

/* 0x807C8590: not read further (by use): no calls; fields + 984 */
static void bkd_c8590(GM_CTX) {
    R(3) = gm_u32(R(3) + 984);
}

/* 0x807C85A0: not read further (by use): no calls */
static void bkd_c85a0(GM_CTX) {
    R(3) = 1;
}

/* 0x807C85B0: daBossKameckDemo_c::dtor (vtable 0x80954050 + 0x48) */
static void bkd_dtor(GM_CTX) {
    I2_FN(0x807C85B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807C85E0u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807C85F0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807C8610: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bkd_sinit(GM_CTX) {
    I2_FN(0x807C8610u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, BKD_PROFILE);
    R(5) = R(29) + 364;
    R(11) = gm_u32(R(29) + 364);
    R(4) = R(29) + 376;
    R(3) = R(29) + 388;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, BKD_BSS_6B78);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 436);
    R(8) = gm_u32(R(29) + 376);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 388);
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
    BL(0x807C8690u, hle_fn_2_5B110);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x807C86A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, BKD_DATA_422C);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x807D0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 30640;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 0;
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
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x807C870Cu, __register_global_object_8076D820);
    R(5) = R(29) + 400;
    R(4) = R(29) + 412;
    R(3) = R(29) + 424;
    R(11) = gm_u32(R(29) + 400);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 480);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 412);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 424);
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
    BL(0x807C8768u, hle_fn_2_5B100);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x807C8778u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 30640;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 64;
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
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x807C87D8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x807C88B0: not read further (by use): no calls */
static void bkd_c88b0(GM_CTX) {
    R(3) = D_80352730;
}

/* 0x807C88C0: not read further (by use): no calls */
static void bkd_c88c0(GM_CTX) {
    R(3) = D_803526B0;
}

/* 0x807C8BB0: the profile's build (AC_BOSS_KOOPA_BG_EFFECT): new daBossKoopaBGEffect_c, its constructor inlined (the vtable 0x80954318) */
static void kbe_build(GM_CTX) {
    I2_FN(0x807C8BB0u);
    R(3) = 1024;
    BL(0x807C8BC8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807C8BD8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = KBE_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807C8BECu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x807C8BFCu, hle_fn_8016A2F0);
    }
    R(3) = R(31);
}

/* 0x807C8C20: not read further (by use): no calls */
static void kbe_c8c20(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807C8C30: daBossKoopaBGEffect_c::create (vtable 0x80954318 + 0x8) */
static void kbe_create(GM_CTX) {
    I2_FN(0x807C8C30u);
    gptr sp = gm_frame_sp;
    NV_R(31, KBE_RO_6160);
    NV_R(30, R(3));
    BL(0x807C8C54u, hle_fn_2_5B540);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = 0;
    LFS(0, R(31) + 0);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    st16(base, (R(30) + AC_ANGLE_X), R(3));
    st16(base, (R(30) + AC_ANGLE_Y), R(3));
    st16(base, (R(30) + AC_ANGLE_Z), R(3));
    int skip_9 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 4);
        skip_9 = 1;
    }
    if (!skip_9) {
        if (CMPU(R(0), 0x1u) == 0) {
            LFS(0, R(31) + 4);
            skip_9 = 1;
        }
        if (!skip_9) {
            if (CMPU(R(0), 0x2u) == 0) {
                LFS(0, R(31) + 8);
                skip_9 = 1;
            }
            if (!skip_9) {
                LFS(0, R(31) + 12);
            }
        }
    }
    STFS(R(30) + AC_POS_Z, 0);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(30) + 916);
    R(4) = KBE_SID_WAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C8CCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807C8CF0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv; fields + 4 (by use) */
static void kbe_createModel_8cf0(GM_CTX) {
    I2_FN(0x807C8CF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, KBE_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807C8D2Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(5) = R(31) + 12;
        R(3) = gm_u32(R(3) - 24520);
        R(4) = R(31) + 40;
        R(3) = R(3) + 4;
        BL(0x807C8D50u, hle__Z19RetrieveFileFromArcPvPcS0_);
        gm_set_u32(R(30) + 1004, R(3));
        R(3) = R(30) + 1004;
        R(4) = R(31) + 40;
        BL(0x807C8D60u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        R(3) = R(30) + 1008;
        R(4) = sp + 16;
        R(5) = R(30) + 976;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x807C8D80u, hle_fn_8016A3A0);
        R(3) = R(30) + 1008;
        BL(0x807C8D88u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        BL(0x807C8E48u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
        return;
    }
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = 0x80430000u;
        R(5) = R(31) + 60;
        R(3) = gm_u32(R(3) - 24520);
        R(4) = R(31) + 84;
        R(3) = R(3) + 4;
        BL(0x807C8DACu, hle__Z19RetrieveFileFromArcPvPcS0_);
        gm_set_u32(R(30) + 1004, R(3));
        R(3) = R(30) + 1004;
        R(4) = R(31) + 84;
        BL(0x807C8DBCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(30) + 1008;
        R(4) = sp + 12;
        R(5) = R(30) + 976;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x807C8DDCu, hle_fn_8016A3A0);
        R(3) = R(30) + 1008;
        BL(0x807C8DE4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        BL(0x807C8E48u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
        return;
    }
    if (CMPU(R(0), 0x2u) == 0) {
        R(3) = 0x80430000u;
        R(5) = R(31) + 96;
        R(3) = gm_u32(R(3) - 24520);
        R(4) = R(31) + 116;
        R(3) = R(3) + 4;
        BL(0x807C8E08u, hle__Z19RetrieveFileFromArcPvPcS0_);
        gm_set_u32(R(30) + 1004, R(3));
        R(3) = R(30) + 1004;
        R(4) = R(31) + 116;
        BL(0x807C8E18u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1008;
        R(4) = sp + 8;
        R(5) = R(30) + 976;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x807C8E38u, hle_fn_8016A3A0);
        R(3) = R(30) + 1008;
        BL(0x807C8E40u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    }
    R(3) = R(30) + 976;
    BL(0x807C8E48u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807C8E60: daBossKoopaBGEffect_c::execute (vtable 0x80954318 + 0x20) */
static void kbe_execute(GM_CTX) {
    I2_FN(0x807C8E60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807C8E88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807C8E90u, hle_fn_2_5B700);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807C8EB0: probably the model's matrix (setDrawMatrix / calcWorld); calls setScale__Q23m3d5mdl_cFfff, fn_80064AF0, PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void kbe_calcModel_8eb0(GM_CTX) {
    I2_FN(0x807C8EB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(1, F_1_6160);
    FU(2) = FU(1);
    NV_R(31, R(3));
    FU(3) = FU(1);
    R(3) = R(3) + 1008;
    BL(0x807C8EDCu, hle_setScale__Q23m3d5mdl_cFfff);
    LFS(0, R(31) + AC_POS_Z);
    R(3) = sp + 16;
    LFS(1, R(31) + AC_POS_Y);
    R(4) = sp + 8;
    LFS(2, R(31) + AC_POS_X);
    R(5) = 1;
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    st16(base, sp + 8, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 10, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    st16(base, sp + 12, R(0));
    BL(0x807C8F1Cu, hle_fn_80064AF0);
    LFS(3, sp + 24);
    R(3) = R(31) + 124;
    LFS(2, sp + 20);
    LFS(1, sp + 16);
    BL(0x807C8F30u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807C8F3Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
}

/* 0x807C8F50: daBossKoopaBGEffect_c::draw (vtable 0x80954318 + 0x2C) */
static void kbe_draw(GM_CTX) {
    I2_FN(0x807C8F50u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C8F6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807C8F80: daBossKoopaBGEffect_c::doDelete (vtable 0x80954318 + 0x14) */
static void kbe_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807C8F90: (empty; no StateID or vtable here refers to it) (by use) */
static void kbe_noop_c8f90(GM_CTX) {
    return;
}

/* 0x807C8FA0: (empty; no StateID or vtable here refers to it) (by use) */
static void kbe_noop_c8fa0(GM_CTX) {
    return;
}

/* 0x807C8FB0: (empty; no StateID or vtable here refers to it) (by use) */
static void kbe_noop_c8fb0(GM_CTX) {
    return;
}

/* 0x807C8FC0: daBossKoopaBGEffect_c::dtor (vtable 0x80954318 + 0x48) */
static void kbe_dtor(GM_CTX) {
    I2_FN(0x807C8FC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1008;
        BL(0x807C8FF0u, hle_fn_8016A340);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x807C8FFCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807C9008u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807C9018u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807C9040: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kbe_sinit(GM_CTX) {
    I2_FN(0x807C9040u);
    gptr sp = gm_frame_sp;
    R(12) = KBE_PROFILE;
    R(5) = R(12) + 364;
    R(4) = R(12) + 376;
    R(3) = R(12) + 388;
    NV_R(30, R(12) + 400);
    R(11) = gm_u32(R(12) + 364);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 376);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 388);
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
    BL(0x807C90C0u, hle_fn_2_5B470);
    NV_R(29, 0x80990000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 27652;
    BL(0x807C90D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 27652;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = KBE_DATA_444C;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_807C91D0;
    R(8) = gm_u32(sp + 8);
    R(5) = KBE_BSS_6BF8;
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
    gm_set_u32(R(29) + 27652, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x807C9144u, __register_global_object_8076D820);
}

/* 0x807C9510: the profile's build (BOSS_KOOPA_DEMO): new daBossKoopaDemo_c, its constructor inlined (the vtable 0x80954AA0) */
static void bkp_build(GM_CTX) {
    I2_FN(0x807C9510u);
    R(3) = 0x10000u;
    R(3) = R(3) - 25368;
    BL(0x807C952Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807C953Cu, __ct__13dActorState_cFv_80066FC0);
        R(0) = 0;
        gm_set_u32(R(31) + 984, R(0));
        R(3) = R(31) + 0x10000u;
        R(6) = BKP_VTABLE;
        gm_set_u32(R(31) + 96, R(6));
        R(4) = D_807AF4A0;
        R(6) = 276;
        R(5) = D_807AF4E0;
        R(7) = 1;
        R(3) = R(3) - 26140;
        BL(0x807C9574u, __construct_array_802DC9A0);
        R(3) = R(31) + 0x10000u;
        R(6) = 296;
        R(4) = FN_BKP_C95E0;
        R(7) = 1;
        R(5) = FN_BJC_C4890;
        R(3) = R(3) - 25864;
        BL(0x807C9598u, __construct_array_802DC9A0);
        R(3) = R(31) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807C95A4u, hle_fn_800E7BA0);
        R(3) = R(31) + 0x10000u;
        R(6) = 4;
        R(4) = D_807B43E0;
        R(7) = 8;
        R(5) = D_807B4320;
        R(3) = R(3) - 25516;
        BL(0x807C95C8u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x807C95E0: not read further (by use): calls __ct__Q23EGG6EffectFv */
static void bkp_c95e0(GM_CTX) {
    I2_FN(0x807C95E0u);
    NV_R(31, R(3));
    BL(0x807C95F8u, hle___ct__Q23EGG6EffectFv);
    R(0) = 0;
    R(4) = D_80310ED8;
    gm_set_u32(R(31) + AC_ACCEL_Y, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + AC_MAX_FALL_SPEED, R(0));
    gm_set_u8(R(31) + AC_ACCEL_F, (uint8_t)R(0));
    gm_set_u8(R(31) + 285, (uint8_t)R(0));
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    gm_set_u32(R(31) + AC_VISIBLE, R(0));
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x807C9640: not read further (by use): no calls */
static void bkp_c9640(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807C9650: not read further (by use): no calls */
static void bkp_c9650(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807C9660: not read further (by use): no calls */
static void bkp_c9660(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807C9670: not read further (by use): no calls */
static void bkp_c9670(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807C9680: not read further (by use): no calls */
static void bkp_c9680(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807C9690: not read further (by use): no calls */
static void bkp_c9690(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807C96A0: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, bkp_c9a00; fields + 172, + 176, + 180 */
static void bkp_c96a0(GM_CTX) {
    I2_FN(0x807C96A0u);
    gptr sp = gm_frame_sp;
    R(4) = 1;
    R(6) = 0;
    R(5) = sp + 20;
    R(7) = 0;
    NV_R(30, BKP_DATA_4550);
    NV_R(29, R(3));
    LFS(4, R(3) + AC_POS_Z);
    LFS(0, R(30) + 12);
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, R(30) + 8);
    FS(4, F(4) + F(0));
    LFS(1, R(3) + AC_POS_X);
    R(3) = 33;
    LFS(0, R(30) + 4);
    FS(2, F(3) + F(2));
    STFS(sp + 28, 4);
    FS(0, F(1) + F(0));
    STFS(sp + 24, 2);
    STFS(sp + 20, 0);
    BL(0x807C970Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    LFS(2, R(3) + 176);
    NV_R(31, 0x80930000u);
    LFS(1, R(30) + 16);
    LFS(0, F_0_6178);
    R(4) = BKP_DATA_44C4;
    FS(1, F(2) + F(1));
    R(6) = sp + 8;
    R(5) = 0;
    R(7) = 0;
    STFS(R(3) + 176, 1);
    R(3) = R(29) + 0x10000u;
    STFS(sp + 8, 0);
    R(8) = 0;
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) - 26140; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C975Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x807C9764u, hle_fn_2_5C250);
    R(3) = R(29) + 0x10000u;
    LFS(0, R(31) + 24952);
    STFS(R(3) - 25404, 0);
}

/* 0x807C9790: not read further (by use): calls hle_fn_800E7E30, hle_fn_800E7E40, hle_fn_800E7E20, hle_fn_800E80B0, bkp_c98a0; fields + 172 */
static void bkp_c9790(GM_CTX) {
    I2_FN(0x807C9790u);
    gptr sp = gm_frame_sp;
    R(4) = BKP_DATA_4550;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(3) + 0x10000u;
    LFS(0, R(4) + 44);
    R(3) = R(3) - 25568;
    FS(30, F(1) + F(0));
    BL(0x807C97D4u, hle_fn_800E7E30);
    R(4) = 0x80930000u;
    R(3) = R(31) + 0x10000u;
    LFS(0, F_0_5);
    R(3) = R(3) - 25568;
    FS(31, F(0) * F(1));
    BL(0x807C97ECu, hle_fn_800E7E40);
    FS(0, F(1) + F(31));
    cr_fcmp(ctx, 0, F(0), F(30));
    if (!CR_BIT(ctx, 0)) {
        FU(30) = FU(0);
    }
    R(3) = R(31) + 0x10000u;
    R(3) = R(3) - 25568;
    BL(0x807C980Cu, hle_fn_800E7E20);
    FU(31) = FU(1);
    R(3) = R(31) + 0x10000u;
    R(3) = R(3) - 25568;
    BL(0x807C981Cu, hle_fn_800E80B0);
    FS(31, F(1) - F(31));
    R(3) = R(31) + 0x10000u;
    R(4) = BKP_DATA_4550;
    LFS(1, R(3) - 25400);
    R(3) = R(4) + 48;
    R(4) = R(4) + 52;
    BL(0x807C983Cu, hle_fn_2_5C0F0);
    FS(1, F(1) + F(31));
    R(3) = 0x80930000u;
    LFS(0, F_7100);
    R(3) = R(31) + 0x10000u;
    STFS(sp + 8, 30);
    R(4) = sp + 8;
    STFS(sp + 12, 1);
    R(5) = 0;
    R(6) = 0;
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) - 26140; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C9874u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807C98A0: not read further (by use): no calls; fields + 0 */
static void bkp_c98a0(GM_CTX) {
    R(5) = 0x80930000u;
    LFS(0, F_0_6178);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(3) + 0);
        return;
    }
    R(5) = 0x80930000u;
    LFS(0, F_1_6184);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(1, R(4) + 0);
        return;
    }
    LFS(0, R(4) + 0);
    LFS(2, R(3) + 0);
    FS(0, F(0) - F(2));
    FS(0, F(1) * F(0));
    FS(1, F(2) + F(0));
}

/* 0x807C98F0: not read further (by use): calls hle_fn_800E7E30, hle_fn_800E7E40, hle_fn_800E7E20, hle_fn_800E80B0; fields + 172, + 176 */
static void bkp_c98f0(GM_CTX) {
    I2_FN(0x807C98F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, BKP_DATA_4550);
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(3) + 0x10000u;
    LFS(0, R(31) + 44);
    R(3) = R(3) - 25568;
    FS(30, F(1) + F(0));
    BL(0x807C9938u, hle_fn_800E7E30);
    FU(31) = FU(1);
    R(3) = R(30) + 0x10000u;
    R(3) = R(3) - 25568;
    BL(0x807C9948u, hle_fn_800E7E40);
    FS(0, F(1) + F(31));
    if (wm_fle(GM_PASS, 30, 0)) {
        LFS(1, R(30) + AC_POS_Y);
        R(3) = R(30) + 0x10000u;
        LFS(0, R(31) + 1192);
        R(3) = R(3) - 25568;
        FS(30, F(1) + F(0));
        BL(0x807C9970u, hle_fn_800E7E20);
        R(4) = 0x80930000u;
        R(3) = R(30) + 0x10000u;
        LFS(0, F_0_5);
        R(3) = R(3) - 25568;
        FS(31, F(0) * F(1));
        BL(0x807C9988u, hle_fn_800E80B0);
        FS(31, F(1) - F(31));
        R(3) = R(30) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807C9998u, hle_fn_800E7E20);
        FS(0, F(31) - F(30));
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25244);
        R(4) = 796;
        R(6) = 0;
        FS(0, F(0) + F(1));
        R(12) = gm_u32(R(3) + 0);
        FU(0) = fctiw_bits(F(0), 1);
        R(12) = gm_u32(R(12) + 44);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 12);
        R(5) = (int16_t)R(0);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C99D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807C9A00: not read further (by use): calls GetSceneLightInfo */
static void bkp_c9a00(GM_CTX) {
    I2_FN(0x807C9A00u);
    NV_R(31, R(3));
    R(3) = 0;
    BL(0x807C9A1Cu, hle_GetSceneLightInfo);
    R(7) = 0;
    R(4) = BKP_DATA_4550;
    R(6) = gm_u32(R(4) + 56);
    cr_cmp_s(ctx, 1, (int32_t)R(6), 0);
    if (CR_BIT(ctx, 5)) {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 8);
        R(8) = R(6) - 8;
        if (CR_BIT(ctx, 1)) {
            R(5) = 0;
            if (!CR_BIT(ctx, 4)) {
                R(4) = 0x80000000u;
                R(0) = R(4) - 2;
                if (CMPS(R(6), R(0)) <= 0) {
                    R(5) = 1;
                }
            }
            if (CMPS(R(5), 0) != 0) {
                R(0) = R(8) + 7;
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                R(5) = R(31) + 0x10000u;
                R(4) = BKP_DATA_4550;
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                R(5) = R(5) - 25516;
                if (CR_BIT(ctx, 1)) {
                    for (;;) {
                        R(0) = gm_u32(R(4) + 60);
                        R(7) = R(7) + 8;
                        R(8) = gm_u32(R(3) + 12);
                        R(0) = ((int32_t)R(0) * 12);
                        R(0) = gm_u32(R(8) + R(0));
                        gm_set_u32(R(5) + 0, R(0));
                        R(0) = gm_u32(R(4) + 68);
                        R(8) = gm_u32(R(3) + 12);
                        R(0) = ((int32_t)R(0) * 12);
                        R(0) = gm_u32(R(8) + R(0));
                        gm_set_u32(R(5) + 4, R(0));
                        R(0) = gm_u32(R(4) + 76);
                        R(8) = gm_u32(R(3) + 12);
                        R(0) = ((int32_t)R(0) * 12);
                        R(0) = gm_u32(R(8) + R(0));
                        gm_set_u32(R(5) + 8, R(0));
                        R(0) = gm_u32(R(4) + 84);
                        R(8) = gm_u32(R(3) + 12);
                        R(0) = ((int32_t)R(0) * 12);
                        R(0) = gm_u32(R(8) + R(0));
                        gm_set_u32(R(5) + 12, R(0));
                        R(0) = gm_u32(R(4) + 92);
                        R(8) = gm_u32(R(3) + 12);
                        R(0) = ((int32_t)R(0) * 12);
                        R(0) = gm_u32(R(8) + R(0));
                        gm_set_u32(R(5) + 16, R(0));
                        R(0) = gm_u32(R(4) + 100);
                        R(8) = gm_u32(R(3) + 12);
                        R(0) = ((int32_t)R(0) * 12);
                        R(0) = gm_u32(R(8) + R(0));
                        gm_set_u32(R(5) + 20, R(0));
                        R(0) = gm_u32(R(4) + 108);
                        R(8) = gm_u32(R(3) + 12);
                        R(0) = ((int32_t)R(0) * 12);
                        R(0) = gm_u32(R(8) + R(0));
                        gm_set_u32(R(5) + 24, R(0));
                        R(0) = gm_u32(R(4) + 116);
                        R(4) = R(4) + 64;
                        R(8) = gm_u32(R(3) + 12);
                        R(0) = ((int32_t)R(0) * 12);
                        R(0) = gm_u32(R(8) + R(0));
                        gm_set_u32(R(5) + 28, R(0));
                        R(5) = R(5) + 32;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(5) = R(31) + 0x10000u;
        R(4) = rotl32(R(7), 2) & 0xFFFFFFFCu;
        R(9) = rotl32(R(7), 3) & 0xFFFFFFF8u;
        R(8) = BKP_DATA_4550;
        R(0) = R(6) - R(7);
        R(4) = R(5) + R(4);
        R(5) = R(8) + R(9);
        R(8) = R(4) - 25516;
        ctx->ctr = R(0);
        if (CMPS(R(7), R(6)) < 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 60);
                R(5) = R(5) + 8;
                R(4) = gm_u32(R(3) + 12);
                R(0) = ((int32_t)R(0) * 12);
                R(0) = gm_u32(R(4) + R(0));
                gm_set_u32(R(8) + 0, R(0));
                R(8) = R(8) + 4;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(8) = 0;
    R(4) = BKP_DATA_4550;
    R(7) = gm_u32(R(4) + 124);
    cr_cmp_s(ctx, 1, (int32_t)R(7), 0);
    if (CR_BIT(ctx, 5)) {
        cr_cmp_s(ctx, 0, (int32_t)R(7), 8);
        R(9) = R(7) - 8;
        if (CR_BIT(ctx, 1)) {
            R(5) = 0;
            if (!CR_BIT(ctx, 4)) {
                R(4) = 0x80000000u;
                R(0) = R(4) - 2;
                if (CMPS(R(7), R(0)) <= 0) {
                    R(5) = 1;
                }
            }
            if (CMPS(R(5), 0) != 0) {
                R(0) = R(9) + 7;
                R(4) = BKP_DATA_4550;
                R(6) = R(31);
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                R(5) = R(4) + 128;
                ctx->ctr = R(0);
                if (CMPS(R(9), 0) > 0) {
                    for (;;) {
                        R(9) = gm_u32(R(3) + 20);
                        R(4) = R(6) + 0x10000u;
                        R(0) = ld16(base, (R(5) + 0));
                        R(6) = R(6) + 32;
                        R(10) = gm_u32(R(9) + 8);
                        R(8) = R(8) + 8;
                        R(9) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(0) = gm_u32(R(5) + 4);
                        R(9) = gm_u32(R(10) + R(9));
                        R(0) = rotl32(R(0), 2) & 0x3FFFCu;
                        R(9) = gm_u32(R(9) + 68);
                        LFS(0, R(9) + R(0));
                        STFS(R(4) - 25484, 0);
                        R(9) = gm_u32(R(3) + 20);
                        R(0) = ld16(base, (R(5) + 12));
                        R(10) = gm_u32(R(9) + 8);
                        R(9) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(0) = gm_u32(R(5) + 16);
                        R(9) = gm_u32(R(10) + R(9));
                        R(0) = rotl32(R(0), 2) & 0x3FFFCu;
                        R(9) = gm_u32(R(9) + 68);
                        LFS(0, R(9) + R(0));
                        STFS(R(4) - 25480, 0);
                        R(9) = gm_u32(R(3) + 20);
                        R(0) = ld16(base, (R(5) + 24));
                        R(10) = gm_u32(R(9) + 8);
                        R(9) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(0) = gm_u32(R(5) + 28);
                        R(9) = gm_u32(R(10) + R(9));
                        R(0) = rotl32(R(0), 2) & 0x3FFFCu;
                        R(9) = gm_u32(R(9) + 68);
                        LFS(0, R(9) + R(0));
                        STFS(R(4) - 25476, 0);
                        R(9) = gm_u32(R(3) + 20);
                        R(0) = ld16(base, (R(5) + 36));
                        R(10) = gm_u32(R(9) + 8);
                        R(9) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(0) = gm_u32(R(5) + 40);
                        R(9) = gm_u32(R(10) + R(9));
                        R(0) = rotl32(R(0), 2) & 0x3FFFCu;
                        R(9) = gm_u32(R(9) + 68);
                        LFS(0, R(9) + R(0));
                        STFS(R(4) - 25472, 0);
                        R(9) = gm_u32(R(3) + 20);
                        R(0) = ld16(base, (R(5) + 48));
                        R(10) = gm_u32(R(9) + 8);
                        R(9) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(0) = gm_u32(R(5) + 52);
                        R(9) = gm_u32(R(10) + R(9));
                        R(0) = rotl32(R(0), 2) & 0x3FFFCu;
                        R(9) = gm_u32(R(9) + 68);
                        LFS(0, R(9) + R(0));
                        STFS(R(4) - 25468, 0);
                        R(9) = gm_u32(R(3) + 20);
                        R(0) = ld16(base, (R(5) + 60));
                        R(10) = gm_u32(R(9) + 8);
                        R(9) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(0) = gm_u32(R(5) + 64);
                        R(9) = gm_u32(R(10) + R(9));
                        R(0) = rotl32(R(0), 2) & 0x3FFFCu;
                        R(9) = gm_u32(R(9) + 68);
                        LFS(0, R(9) + R(0));
                        STFS(R(4) - 25464, 0);
                        R(9) = gm_u32(R(3) + 20);
                        R(0) = ld16(base, (R(5) + 72));
                        R(10) = gm_u32(R(9) + 8);
                        R(9) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(0) = gm_u32(R(5) + 76);
                        R(9) = gm_u32(R(10) + R(9));
                        R(0) = rotl32(R(0), 2) & 0x3FFFCu;
                        R(9) = gm_u32(R(9) + 68);
                        LFS(0, R(9) + R(0));
                        STFS(R(4) - 25460, 0);
                        R(9) = gm_u32(R(3) + 20);
                        R(0) = ld16(base, (R(5) + 84));
                        R(10) = gm_u32(R(9) + 8);
                        R(9) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(0) = gm_u32(R(5) + 88);
                        R(9) = gm_u32(R(10) + R(9));
                        R(5) = R(5) + 96;
                        R(0) = rotl32(R(0), 2) & 0x3FFFCu;
                        R(9) = gm_u32(R(9) + 68);
                        LFS(0, R(9) + R(0));
                        STFS(R(4) - 25456, 0);
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(0) = ((int32_t)R(8) * 12);
        R(4) = rotl32(R(8), 2) & 0xFFFFFFFCu;
        R(5) = BKP_DATA_4550;
        R(5) = R(5) + R(0);
        R(10) = R(31) + R(4);
        R(0) = R(7) - R(8);
        R(9) = R(5) + 128;
        ctx->ctr = R(0);
        if (CMPS(R(8), R(7)) < 0) {
            for (;;) {
                R(5) = gm_u32(R(3) + 20);
                R(4) = R(10) + 0x10000u;
                R(0) = ld16(base, (R(9) + 0));
                R(10) = R(10) + 4;
                R(6) = gm_u32(R(5) + 8);
                R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(0) = gm_u32(R(9) + 4);
                R(5) = gm_u32(R(6) + R(5));
                R(9) = R(9) + 12;
                R(0) = rotl32(R(0), 2) & 0x3FFFCu;
                R(5) = gm_u32(R(5) + 68);
                LFS(0, R(5) + R(0));
                STFS(R(4) - 25484, 0);
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(4) = 0x80930000u;
    R(3) = R(31) + 0x10000u;
    LFS(0, F_0_6178);
    STFS(R(3) - 25400, 0);
}

/* 0x807C9DD0: not read further (by use): calls GetSceneLightInfo, fn_8016AA70, bkp_c98a0 */
static void bkp_c9dd0(GM_CTX) {
    I2_FN(0x807C9DD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(30, R(3));
    NV_R(28, BKP_DATA_4550);
    R(0) = gm_u8(R(28) + 368);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        BL(0x807C9E04u, hle_GetSceneLightInfo);
        NV_R(26, R(30) + 0x10000u);
        NV_R(25, gm_u32(R(28) + 56));
        NV_R(29, R(26));
        NV_R(27, R(28) + 60);
        NV_R(31, R(3));
        NV_R(24, 0);
        NV_R(28, -1);
        NV_R(26, R(26) - 25516);
        for (;;) {
            if (CMPS(R(24), R(25)) >= 0) break;
            GM_LOOP();
            gm_set_u32(sp + 8, R(28));
            R(4) = R(26);
            R(3) = sp + 8;
            R(5) = R(27) + 4;
            LFS(1, R(29) - 25400);
            BL(0x807C9E40u, fn_8016AA70);
            R(0) = gm_u32(R(27) + 0);
            NV_R(27, R(27) + 8);
            R(4) = gm_u32(R(31) + 12);
            NV_R(26, R(26) + 4);
            R(3) = ((int32_t)R(0) * 12);
            R(0) = gm_u8(sp + 8);
            { uint32_t ea_ = R(3) + R(4); st8(base, ea_, R(0)); R(3) = ea_; }
            NV_R(24, R(24) + 1);
            R(0) = gm_u8(sp + 9);
            gm_set_u8(R(3) + 1, (uint8_t)R(0));
            R(0) = gm_u8(sp + 10);
            gm_set_u8(R(3) + 2, (uint8_t)R(0));
            R(0) = gm_u8(sp + 11);
            gm_set_u8(R(3) + 3, (uint8_t)R(0));
        }
        NV_R(27, R(30) + 0x10000u);
        R(3) = BKP_DATA_4550;
        NV_R(25, 0);
        NV_R(24, gm_u32(R(3) + 124));
        NV_R(30, R(27));
        NV_R(29, R(3) + 128);
        NV_R(27, R(27) - 25484);
        for (;;) {
            if (CMPS(R(25), R(24)) >= 0) break;
            GM_LOOP();
            R(5) = gm_u32(R(31) + 20);
            R(3) = R(27);
            R(0) = ld16(base, (R(29) + 0));
            R(4) = R(29) + 8;
            R(5) = gm_u32(R(5) + 8);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(1, R(30) - 25400);
            NV_R(28, gm_u32(R(5) + R(0)));
            BL(0x807C9EC8u, hle_fn_2_5C0F0);
            R(0) = gm_u32(R(29) + 4);
            NV_R(29, R(29) + 12);
            R(3) = gm_u32(R(28) + 68);
            NV_R(27, R(27) + 4);
            R(0) = rotl32(R(0), 2) & 0x3FFFCu;
            NV_R(25, R(25) + 1);
            STFS(R(3) + R(0), 1);
        }
    }
    R(11) = sp + 48;
}

/* 0x807C9F10: daBossKoopaDemo_c::execute (vtable 0x80954AA0 + 0x20) */
static void bkp_execute(GM_CTX) {
    I2_FN(0x807C9F10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807C9F38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807C9F40u, hle_fn_2_5C620);
    R(4) = gm_u32(R(31) + 976);
    R(3) = 1;
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 976, R(0));
}

/* 0x807C9F70: daBossKoopaDemo_c::draw (vtable 0x80954AA0 + 0x2C) */
static void bkp_draw(GM_CTX) {
    I2_FN(0x807C9F70u);
    BL(0x807C9F80u, onDraw__12daBossDemo_cFv_8001CCF0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x807C9FA0: daBossKoopaDemo_c::doDelete (vtable 0x80954AA0 + 0x14) */
static void bkp_doDelete(GM_CTX) {
    I2_FN(0x807C9FA0u);
    BL(0x807C9FB0u, onDelete__12daBossDemo_cFv_8001CD10);
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 25452);
    BL(0x807C9FC0u, hle_disableDemoControl__7WLClassFb);
    R(3) = 1;
}

/* 0x807C9FE0: not read further (by use): no calls */
static void bkp_c9fe0(GM_CTX) {
    R(3) = 1;
}

/* 0x807C9FF0: not read further (by use): calls setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e */
static void bkp_c9ff0(GM_CTX) {
    R(3) = 3;
    R(4) = 0;
    R(5) = 2;
    R(6) = 5;
    hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e(ctx, base); return;
}

/* 0x807CA010: not read further (by use): calls fn_8019bd90__11SndSceneMgrFi */
static void bkp_ca010(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23384);
    fn_8019bd90__11SndSceneMgrFi_8019BC50(ctx, base); return;
}

/* 0x807CA020: not read further (by use): calls fn_8019be60__11SndSceneMgrFi */
static void bkp_ca020(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23384);
    fn_8019be60__11SndSceneMgrFi_8019BD20(ctx, base); return;
}

/* 0x807CA030: not read further (by use): calls bkp_ca1b0, bkp_cb090, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib, cvtSndObjctPos__6dAudioFRC7mVec2_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul */
static void bkp_ca030(GM_CTX) {
    I2_FN(0x807CA030u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(3);
    FU(30) = FU(2);
    FU(29) = FU(1);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x807CA080u, hle_fn_2_5CA00);
    NV_R(31, R(3));
    FU(1) = FU(29);
    R(0) = ((int32_t)R(31) * 12);
    FU(2) = FU(30);
    FU(3) = FU(31);
    R(3) = R(28);
    R(4) = R(29) - R(31);
    R(5) = R(30) + R(0);
    BL(0x807CA0A4u, hle_fn_2_5D8E0);
    R(4) = 0x43300000u;
    R(5) = BKP_DATA_4550;
    NV_R(30, R(31) + R(3));
    R(3) = gm_u32(R(5) + 376);
    R(5) = 0x80930000u;
    R(0) = R(30) ^ 0x80000000u;
    gm_set_u32(sp + 24, R(4));
    R(3) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) + 24968); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(3));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 36, R(0));
    FS(2, F(0) - F(1));
    gm_set_u32(sp + 32, R(4));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x80430000u;
        R(4) = 6;
        R(3) = gm_u32(R(3) - 24568);
        R(5) = 1;
        R(6) = 0;
        R(7) = 0;
        BL(0x807CA10Cu, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
    } else {
        if (CMPS(R(30), 0) > 0) {
            R(3) = 0x80430000u;
            R(4) = 7;
            R(3) = gm_u32(R(3) - 24568);
            R(5) = 1;
            R(6) = 0;
            R(7) = 0;
            BL(0x807CA134u, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = 0x80430000u;
        STFS(sp + 16, 29);
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        STFS(sp + 20, 30);
        R(4) = sp + 16;
        BL(0x807CA158u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 1486;
        R(6) = 0;
        BL(0x807CA16Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(30);
}

/* 0x807CA1B0: probably an effect created; calls fn_800775A0, fn_802E8868, fn_800B2EF0, placeTile__8BgGmBaseFUsUsii, hle_fn_800E7E40, hle_fn_800E7E30 .. (by use) */
static void bkp_effect_a1b0(GM_CTX) {
    I2_FN(0x807CA1B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    R(6) = 0x43300000u;
    NV_R(29, BKP_RO_6178);
    NV_R(16, R(4));
    LFS(28, R(29) + 24);
    R(0) = 0x80950000u;
    NV_R(15, R(3));
    FU(25) = FU(1);
    FS(0, F(3) * F(28));
    R(3) = R(0);
    R(3) = R(3) + 17744;
    R(0) = 0;
    gm_set_u8(sp + 84, (uint8_t)R(0));
    FU(0) = fctiw_bits(F(0), 1);
    R(0) = 0;
    gm_set_u32(sp + 96, R(0));
    R(0) = 0;
    FU(26) = FU(2);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    FU(27) = FU(3);
    { uint32_t ea_ = (R(29) + 16); FU(30) = ld64(base, ea_); }
    R(4) = gm_u32(sp + 52);
    NV_R(17, R(5));
    gm_set_u32(sp + 92, R(0));
    R(0) = 0;
    NV_R(22, R(4) + 3);
    gm_set_u32(sp + 32, R(6));
    NV_R(25, rotl32(R(22), 1) & 0xFFFFFFFEu);
    LFS(31, R(29) + 32);
    gm_set_u32(sp + 40, R(6));
    NV_R(23, 0);
    LFS(23, R(29) + 28);
    NV_R(21, 0);
    gm_set_u32(sp + 108, R(3));
    NV_R(24, R(25) + 1);
    NV_R(30, 0x80430000u);
    NV_R(31, 0);
    gm_set_u32(sp + 88, R(0));
    NV_R(14, 662);
    for (;;) {
        if (CMPS(R(21), R(24)) >= 0) break;
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
        NV_R(20, 0);
        if (CR_BIT(ctx, 1)) {
            R(0) = gm_u32(sp + 96);
            FS(1, F(25) * F(28));
            FS(0, F(26) * F(28));
            R(3) = gm_u32(sp + 108);
            NV_R(28, R(15) + R(0));
            R(0) = gm_u32(sp + 92);
            FU(29) = fctiw_bits(F(1), 1);
            NV_R(27, R(15) + R(0));
            R(0) = gm_u32(sp + 88);
            FU(24) = fctiw_bits(F(0), 1);
            NV_R(19, R(3) + 380);
            NV_R(18, R(3) + 896);
            NV_R(26, R(15) + R(0));
            for (;;) {
                if (CMPS(R(20), R(24)) >= 0) break;
                GM_LOOP();
                { uint32_t ea_ = (uint32_t)sp + 64; st64(base, ea_, ctx->f[24].u); }
                R(6) = 0;
                R(7) = 1;
                { uint32_t ea_ = (uint32_t)sp + 48; st64(base, ea_, ctx->f[29].u); }
                R(0) = gm_u32(sp + 68);
                R(3) = gm_u32(sp + 52);
                R(0) = R(0) + R(21);
                R(3) = R(3) + R(20);
                R(0) = R(0) - R(22);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 44, R(0));
                R(3) = R(3) - R(22);
                R(0) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 36, R(0));
                { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
                FS(0, F(0) - F(30));
                FS(1, F(1) - F(30));
                FS(0, F(31) * F(0));
                FS(1, F(31) * F(1));
                FS(0, F(0) - F(23));
                FS(1, F(23) + F(1));
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                FU(1) = fctiw_bits(F(1), 1);
                { uint32_t ea_ = sp + 56; st64(base, ea_, FU(1)); }
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 72; st64(base, ea_, FU(0)); }
                R(4) = gm_u32(sp + 60);
                st16(base, (R(28) + 996), R(4));
                R(0) = gm_u32(sp + 76);
                R(4) = R(4) & 0xFFFFu;
                st16(base, (R(28) + 998), R(0));
                R(5) = R(0) & 0xFFFFu;
                R(3) = gm_u32(R(30) - 25136);
                BL(0x807CA37Cu, hle_fn_800775A0);
                st16(base, (R(27) + 7396), R(3));
                R(6) = 1;
                R(7) = 1;
                R(3) = gm_u32(R(30) - 25136);
                R(4) = ld16(base, (R(28) + 996));
                R(5) = ld16(base, (R(28) + 998));
                BL(0x807CA398u, hle_fn_800775A0);
                st16(base, (R(27) + 10596), R(3));
                R(0) = ld16(base, (R(27) + 7396));
                if (CMPU(R(0), 0x1Eu) == 0) {
                    st16(base, (R(27) + 7396), R(31));
                }
                R(0) = ld16(base, (R(27) + 7396));
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 1;
                    gm_set_u8(sp + 84, (uint8_t)R(0));
                }
                gm_set_u8(R(26) + 20204, (uint8_t)R(31));
                R(0) = 43;
                R(4) = R(19);
                R(5) = 0;
                gm_set_u8(R(26) + 20205, (uint8_t)R(31));
                ctx->ctr = R(0);
                for (;;) {
                    R(3) = ld16(base, (R(4) + 0));
                    R(0) = ld16(base, (R(27) + 7396));
                    if (CMPU(R(3), R(0)) == 0) {
                        R(0) = ((int32_t)R(5) * 12);
                        R(3) = R(19) + R(0);
                        R(0) = gm_u8(R(3) + 8);
                        gm_set_u8(R(26) + 20204, (uint8_t)R(0));
                        R(0) = gm_u8(R(3) + 9);
                        gm_set_u8(R(26) + 20205, (uint8_t)R(0));
                    } else {
                        R(4) = R(4) + 12;
                        R(5) = R(5) + 1;
                        ctx->ctr--;
                        if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
                    }
                    R(0) = 7;
                    R(4) = R(18);
                    gm_set_u8(R(26) + 20206, (uint8_t)R(31));
                    R(5) = 0;
                    ctx->ctr = R(0);
                    for (;;) {
                        R(3) = ld16(base, (R(4) + 0));
                        R(0) = ld16(base, (R(27) + 10596));
                        if (CMPU(R(3), R(0)) == 0) {
                            R(0) = ((int32_t)R(5) * 12);
                            R(3) = R(18) + R(0);
                            R(0) = gm_u8(R(3) + 8);
                            gm_set_u8(R(26) + 20206, (uint8_t)R(0));
                        } else {
                            R(4) = R(4) + 12;
                            R(5) = R(5) + 1;
                            ctx->ctr--;
                            if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
                        }
                        st16(base, (R(27) + 13796), R(14));
                        NV_R(28, R(28) + 160);
                        NV_R(26, R(26) + 480);
                        NV_R(20, R(20) + 1);
                        st16(base, (R(27) + 16996), R(14));
                        NV_R(27, R(27) + 80);
                        break;
                    }
                    break;
                }
            }
        }
        R(3) = gm_u32(sp + 96);
        NV_R(21, R(21) + 1);
        R(3) = R(3) + 4;
        gm_set_u32(sp + 96, R(3));
        R(3) = gm_u32(sp + 92);
        R(3) = R(3) + 2;
        gm_set_u32(sp + 92, R(3));
        R(3) = gm_u32(sp + 88);
        R(3) = R(3) + 12;
        gm_set_u32(sp + 88, R(3));
    }
    R(0) = gm_u8(sp + 84);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        R(11) = sp + 192;
        return;
    }
    NV_R(14, 0x80950000u);
    R(0) = 2;
    gm_set_u32(sp + 104, R(0));
    R(0) = 4;
    { uint32_t ea_ = (R(29) + 40); FU(28) = ld64(base, ea_); }
    NV_R(14, R(14) + 17744);
    gm_set_u32(sp + 100, R(0));
    NV_R(27, 0);
    NV_R(28, 1);
    NV_R(31, 12);
    NV_R(19, 255);
    NV_R(18, 0);
    for (;;) {
        if (CMPS(R(28), R(25)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(sp + 104);
        NV_R(26, R(15) + R(31));
        NV_R(30, 1);
        NV_R(20, R(15) + R(0));
        R(0) = gm_u32(sp + 100);
        NV_R(26, R(26) + 480);
        NV_R(21, R(15) + R(0));
        NV_R(20, R(20) + 80);
        NV_R(21, R(21) + 160);
        for (;;) {
            if (CMPS(R(30), R(25)) >= 0) break;
            GM_LOOP();
            R(3) = ld16(base, (R(20) + 7396));
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) - 704;
            R(0) = R(0) & 0xFFFFu;
            if (CMPU(R(0), 0x3Fu) <= 0) {
                R(0) = ld16(base, (R(21) + 998));
                gm_set_u32(sp + 36, R(0));
                R(0) = ld16(base, (R(21) + 996));
                { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                gm_set_u32(sp + 44, R(0));
                FS(1, F(0) - F(28));
                { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
                FU(1) = FU(1) ^ 0x8000000000000000ull;
                FS(0, F(0) - F(28));
                FS(1, F(1) - F(26));
                FS(2, F(0) - F(25));
                STFS(sp + 12, 1);
                FS(0, F(1) * F(1));
                FS(1, F(2) * F(2));
                STFS(sp + 8, 2);
                FS(1, F(1) + F(0));
                BL(0x807CA574u, hle_fn_802E8868);
                F(0) = frsp(F(1));
                cr_fcmp(ctx, 0, F(0), F(27));
                if (!CR_BIT(ctx, 1)) {
                    st16(base, (R(20) + 7396), R(19));
                    st16(base, (R(20) + 13796), R(18));
                    R(0) = ld16(base, (R(20) + 10596));
                    if (CMPS(R(0), 0) != 0) {
                        st16(base, (R(20) + 10596), R(19));
                        st16(base, (R(20) + 16996), R(18));
                    }
                    R(0) = gm_u8(R(26) + 20216);
                    R(0) = R(0) | 0x4u;
                    gm_set_u8(R(26) + 20216, (uint8_t)R(0));
                    R(0) = gm_u8(R(26) + 20684);
                    R(0) = R(0) | 0x8u;
                    gm_set_u8(R(26) + 20684, (uint8_t)R(0));
                    R(0) = gm_u8(R(26) + 20192);
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(26) + 20192, (uint8_t)R(0));
                    R(0) = gm_u8(R(26) + 19724);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(26) + 19724, (uint8_t)R(0));
                    R(0) = gm_u8(R(26) + 20217);
                    R(0) = R(0) | 0x6u;
                    gm_set_u8(R(26) + 20217, (uint8_t)R(0));
                    R(0) = gm_u8(R(26) + 20697);
                    R(0) = R(0) | 0xCu;
                    gm_set_u8(R(26) + 20697, (uint8_t)R(0));
                    R(0) = gm_u8(R(26) + 20685);
                    R(0) = R(0) | 0x9u;
                    gm_set_u8(R(26) + 20685, (uint8_t)R(0));
                    R(0) = gm_u8(R(26) + 20206);
                    R(0) = R(0) | 0xAu;
                    gm_set_u8(R(26) + 20206, (uint8_t)R(0));
                    LFS(23, R(14) + 980);
                    BL(0x807CA604u, fn_800B2EF0);
                    cr_fcmp(ctx, 0, F(23), F(1));
                    R(3) = gm_u8(R(26) + 20206);
                    if (CR_BIT(ctx, 1)) {
                        R(0) = 4;
                    } else {
                        R(0) = 0;
                    }
                    R(0) = R(3) | R(0);
                    gm_set_u8(R(26) + 20206, (uint8_t)R(0));
                    NV_R(27, 1);
                }
            }
            NV_R(20, R(20) + 80);
            NV_R(21, R(21) + 160);
            NV_R(26, R(26) + 480);
            NV_R(30, R(30) + 1);
        }
        R(3) = gm_u32(sp + 104);
        NV_R(31, R(31) + 12);
        NV_R(28, R(28) + 1);
        R(3) = R(3) + 2;
        gm_set_u32(sp + 104, R(3));
        R(3) = gm_u32(sp + 100);
        R(3) = R(3) + 4;
        gm_set_u32(sp + 100, R(3));
    }
    if (CMPS(R(27), 0) == 0) {
        R(3) = 0;
        R(11) = sp + 192;
        return;
    }
    R(0) = R(25) - 1;
    R(7) = 1;
    R(3) = 2;
    R(4) = 12;
    for (;;) {
        if (CMPS(R(7), R(25)) >= 0) break;
        GM_LOOP();
        R(5) = R(15) + R(3);
        R(6) = R(15) + R(4);
        ctx->ctr = R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 1);
        R(6) = R(6) + 480;
        R(5) = R(5) + 80;
        if (CR_BIT(ctx, 1)) {
            for (;;) {
                R(8) = ld16(base, (R(5) + 7396));
                R(8) = R(8) + 0x10000u;
                R(8) = R(8) - 704;
                R(8) = R(8) & 0xFFFFu;
                cr_cmp_u(ctx, 0, R(8), 0x3Fu);
                int skip_19 = 0;
                if (!CR_BIT(ctx, 1)) {
                    R(8) = gm_u8(R(6) + 20204);
                    R(8) = R(8) & 0x5u;
                    CR0(ctx, R(8));
                    int skip_17 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        R(8) = ld16(base, (R(5) + 7476));
                        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                        int skip_10 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            if (CMPU(R(8), 0xFFu) != 0) skip_10 = 1;
                        }
                        if (!skip_10) {
                            R(8) = gm_u8(R(6) + 20204);
                            R(8) = R(8) | 0x2u;
                            gm_set_u8(R(6) + 20204, (uint8_t)R(8));
                        }
                        R(8) = ld16(base, (R(5) + 7316));
                        if (CMPS(R(8), 0) != 0) {
                            if (CMPU(R(8), 0xFFu) != 0) {
                                skip_17 = 1;
                            }
                        }
                        if (!skip_17) {
                            R(8) = gm_u8(R(6) + 20204);
                            R(8) = R(8) | 0x8u;
                            gm_set_u8(R(6) + 20204, (uint8_t)R(8));
                        }
                    }
                    R(8) = gm_u8(R(6) + 20204);
                    R(8) = R(8) & 0xAu;
                    CR0(ctx, R(8));
                    int skip_18 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        R(8) = ld16(base, (R(5) + 7398));
                        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                        int skip_11 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            if (CMPU(R(8), 0xFFu) != 0) skip_11 = 1;
                        }
                        if (!skip_11) {
                            R(8) = gm_u8(R(6) + 20204);
                            R(8) = R(8) | 0x1u;
                            gm_set_u8(R(6) + 20204, (uint8_t)R(8));
                        }
                        R(8) = ld16(base, (R(5) + 7394));
                        if (CMPS(R(8), 0) != 0) {
                            if (CMPU(R(8), 0xFFu) != 0) {
                                skip_18 = 1;
                            }
                        }
                        if (!skip_18) {
                            R(8) = gm_u8(R(6) + 20204);
                            R(8) = R(8) | 0x4u;
                            gm_set_u8(R(6) + 20204, (uint8_t)R(8));
                        }
                    }
                    R(8) = gm_u8(R(6) + 20204);
                    R(8) = R(8) & 0x5u;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) {
                        R(8) = ld16(base, (R(5) + 7476));
                        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                        int skip_12 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            if (CMPU(R(8), 0xFFu) != 0) skip_12 = 1;
                        }
                        if (!skip_12) {
                            R(8) = gm_u8(R(6) + 20204);
                            R(8) = R(8) | 0x2u;
                            gm_set_u8(R(6) + 20204, (uint8_t)R(8));
                        }
                        R(8) = ld16(base, (R(5) + 7316));
                        if (CMPS(R(8), 0) != 0) {
                            if (CMPU(R(8), 0xFFu) != 0) {
                                skip_19 = 1;
                            }
                        }
                        if (!skip_19) {
                            R(8) = gm_u8(R(6) + 20204);
                            R(8) = R(8) | 0x8u;
                            gm_set_u8(R(6) + 20204, (uint8_t)R(8));
                        }
                    }
                }
                R(5) = R(5) + 80;
                R(6) = R(6) + 480;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        R(3) = R(3) + 2;
        R(4) = R(4) + 12;
        R(7) = R(7) + 1;
    }
    R(0) = R(25) - 1;
    R(8) = 1;
    R(4) = 2;
    R(5) = 12;
    for (;;) {
        if (CMPS(R(8), R(25)) >= 0) break;
        GM_LOOP();
        R(6) = R(15) + R(4);
        R(7) = R(15) + R(5);
        ctx->ctr = R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 1);
        R(7) = R(7) + 480;
        R(6) = R(6) + 80;
        if (CR_BIT(ctx, 1)) {
            for (;;) {
                R(3) = ld16(base, (R(6) + 7396));
                R(3) = R(3) + 0x10000u;
                R(3) = R(3) - 704;
                R(3) = R(3) & 0xFFFFu;
                cr_cmp_u(ctx, 0, R(3), 0x3Fu);
                int skip_20 = 0;
                if (!CR_BIT(ctx, 1)) {
                    R(3) = ld16(base, (R(6) + 7394));
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    int skip_13 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPU(R(3), 0xFFu) != 0) skip_13 = 1;
                    }
                    if (!skip_13) {
                        R(3) = gm_u8(R(7) + 20205);
                        R(3) = R(3) | 0x6u;
                        gm_set_u8(R(7) + 20205, (uint8_t)R(3));
                    }
                    R(3) = ld16(base, (R(6) + 7314));
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    int skip_14 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPU(R(3), 0xFFu) != 0) skip_14 = 1;
                    }
                    if (!skip_14) {
                        R(3) = gm_u8(R(7) + 20205);
                        R(3) = R(3) | 0xCu;
                        gm_set_u8(R(7) + 20205, (uint8_t)R(3));
                    }
                    R(3) = ld16(base, (R(6) + 7316));
                    if (CMPS(R(3), 0) != 0) {
                        if (CMPU(R(3), 0xFFu) != 0) {
                            skip_20 = 1;
                        }
                    }
                    if (!skip_20) {
                        R(3) = gm_u8(R(7) + 20205);
                        R(3) = R(3) | 0x9u;
                        gm_set_u8(R(7) + 20205, (uint8_t)R(3));
                    }
                }
                R(6) = R(6) + 80;
                R(7) = R(7) + 480;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        R(4) = R(4) + 2;
        R(5) = R(5) + 12;
        R(8) = R(8) + 1;
    }
    R(0) = R(25) - 1;
    R(3) = 1;
    R(5) = 2;
    R(6) = 12;
    for (;;) {
        if (CMPS(R(3), R(25)) >= 0) break;
        GM_LOOP();
        R(7) = R(15) + R(5);
        R(8) = R(15) + R(6);
        ctx->ctr = R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 1);
        R(8) = R(8) + 480;
        R(7) = R(7) + 80;
        if (CR_BIT(ctx, 1)) {
            for (;;) {
                R(4) = ld16(base, (R(7) + 7396));
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                int skip_21 = 0;
                if (!CR_BIT(ctx, 2)) {
                    if (CMPU(R(4), 0xFFu) != 0) {
                        skip_21 = 1;
                    }
                }
                if (!skip_21) {
                    R(9) = ld16(base, (R(7) + 10596));
                    R(4) = R(9) + 0x10000u;
                    R(4) = R(4) - 640;
                    R(4) = R(4) & 0xFFFFu;
                    if (CMPU(R(4), 0x1Fu) > 0) {
                        if (CMPU(R(9), 0xFFu) != 0) {
                            skip_21 = 1;
                        }
                    }
                    if (!skip_21) {
                        R(4) = ld16(base, (R(7) + 7476));
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        int skip_15 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            if (CMPU(R(4), 0xFFu) != 0) skip_15 = 1;
                        }
                        if (!skip_15) {
                            R(4) = gm_u8(R(8) + 20206);
                            R(4) = R(4) & 0xFDu;
                            CR0(ctx, R(4));
                            gm_set_u8(R(8) + 20206, (uint8_t)R(4));
                        }
                        R(4) = ld16(base, (R(7) + 7394));
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        int skip_16 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            if (CMPU(R(4), 0xFFu) != 0) skip_16 = 1;
                        }
                        if (!skip_16) {
                            R(4) = gm_u8(R(8) + 20206);
                            R(4) = R(4) & 0xFBu;
                            CR0(ctx, R(4));
                            gm_set_u8(R(8) + 20206, (uint8_t)R(4));
                        }
                        R(4) = ld16(base, (R(7) + 7316));
                        if (CMPS(R(4), 0) != 0) {
                            if (CMPU(R(4), 0xFFu) != 0) {
                                skip_21 = 1;
                            }
                        }
                        if (!skip_21) {
                            R(4) = gm_u8(R(8) + 20206);
                            R(4) = R(4) & 0xF7u;
                            CR0(ctx, R(4));
                            gm_set_u8(R(8) + 20206, (uint8_t)R(4));
                        }
                    }
                }
                R(7) = R(7) + 80;
                R(8) = R(8) + 480;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        R(5) = R(5) + 2;
        R(6) = R(6) + 12;
        R(3) = R(3) + 1;
    }
    R(3) = 0x80950000u;
    R(0) = 0;
    LFS(25, R(29) + 12);
    NV_R(19, R(3) + 17744);
    gm_set_u32(sp + 80, R(0));
    NV_R(14, 0);
    NV_R(20, 0);
    NV_R(31, 348);
    for (;;) {
        R(0) = gm_u32(sp + 80);
        NV_R(18, R(25) + 1);
        if (CMPS(R(0), R(18)) >= 0) break;
        GM_LOOP();
        NV_R(25, rotl32(R(22), 1) & 0xFFFFFFFEu);
        NV_R(27, 0);
        NV_R(18, 0);
        NV_R(21, 0);
        for (;;) {
            if (CMPS(R(27), R(24)) >= 0) break;
            GM_LOOP();
            R(3) = R(15) + R(21);
            NV_R(26, R(3) + 7396);
            R(4) = ld16(base, (R(26) + R(20)));
            R(3) = R(4) + 0x10000u;
            R(0) = R(3) - 704;
            R(0) = R(0) & 0xFFFFu;
            cr_cmp_u(ctx, 0, R(0), 0x3Fu);
            int skip_25 = 0;
            if (CR_BIT(ctx, 1)) {
                skip_25 = 1;
            }
            int skip_26 = 0;
            if (!skip_25) {
                NV_R(28, R(19) + 380);
                NV_R(30, 43);
                BL(0x807CA9E8u, fn_800B2EF0);
                R(0) = R(15) + R(21);
                R(4) = R(15) + R(18);
                R(5) = R(20) + R(0);
                R(3) = R(28);
                R(0) = 43;
                LFS(2, R(29) + 0);
                R(4) = R(14) + R(4);
                R(6) = 0;
                ctx->ctr = R(0);
                for (;;) {
                    R(7) = gm_u8(R(3) + 8);
                    R(0) = gm_u8(R(4) + 20204);
                    if (CMPU(R(7), R(0)) == 0) {
                        R(7) = gm_u8(R(3) + 9);
                        R(0) = gm_u8(R(4) + 20205);
                        if (CMPU(R(7), R(0)) == 0) {
                            R(7) = ld16(base, (R(3) + 0));
                            R(0) = ld16(base, (R(5) + 7396));
                            if (CMPU(R(7), R(0)) == 0) {
                                NV_R(30, R(6));
                                break;
                            }
                            FU(3) = FU(2);
                            LFS(0, R(3) + 4);
                            FS(2, F(2) + F(0));
                            cr_fcmp(ctx, 0, F(3), F(1));
                            if (CR_BIT(ctx, 0)) {
                                if (wm_fle(GM_PASS, 1, 2)) {
                                    NV_R(30, R(6));
                                }
                            }
                            if (wm_fge(GM_PASS, 2, 25)) break;
                        }
                    }
                    R(3) = R(3) + 12;
                    R(6) = R(6) + 1;
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
                if (CMPS(R(30), 43) < 0) {
                    R(4) = ((int32_t)R(30) * 12);
                    R(0) = ld16(base, (R(26) + R(20)));
                    R(3) = ld16(base, (R(28) + R(4)));
                    if (CMPU(R(3), R(0)) == 0) {
                        skip_26 = 1;
                    }
                    if (!skip_26) {
                        R(4) = R(28) + R(4);
                        R(3) = R(15) + R(21);
                        R(0) = ld16(base, (R(4) + 2));
                        R(4) = R(3) + R(20);
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 23);
                        st16(base, (R(4) + 13796), R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = R(3) + 10596;
                            R(5) = ld16(base, (R(3) + R(20)));
                            R(3) = R(5) + 0x10000u;
                            R(0) = R(3) - 512;
                            R(0) = R(0) & 0xFFFFu;
                            if (CMPU(R(0), 0x7Fu) <= 0) {
                                R(0) = R(5) - 106;
                                st16(base, (R(4) + 16996), R(0));
                                skip_26 = 1;
                            }
                        }
                        if (!skip_26) {
                            if (CMPS(R(30), 25) == 0) {
                                R(4) = R(15) + R(21);
                                R(3) = R(4) + 10596;
                                R(5) = ld16(base, (R(3) + R(20)));
                                R(3) = R(5) + 0x10000u;
                                R(0) = R(3) - 512;
                                R(0) = R(0) & 0xFFFFu;
                                if (CMPU(R(0), 0x7Fu) <= 0) {
                                    R(3) = R(4) + R(20);
                                    R(0) = R(5) + 22;
                                    st16(base, (R(3) + 16996), R(0));
                                    skip_26 = 1;
                                }
                            }
                            if (!skip_26) {
                                if (CMPS(R(30), 38) != 0) {
                                    skip_26 = 1;
                                }
                                if (!skip_26) {
                                    R(4) = R(15) + R(21);
                                    R(3) = R(4) + 10596;
                                    R(5) = ld16(base, (R(3) + R(20)));
                                    R(3) = R(5) + 0x10000u;
                                    R(0) = R(3) - 512;
                                    R(0) = R(0) & 0xFFFFu;
                                    if (CMPU(R(0), 0x7Fu) > 0) {
                                        skip_26 = 1;
                                    }
                                    if (!skip_26) {
                                        R(3) = R(4) + R(20);
                                        R(0) = R(5) + 22;
                                        st16(base, (R(3) + 16996), R(0));
                                        skip_26 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
                if (!skip_26) {
                    R(3) = R(15) + R(18);
                    R(3) = R(3) + 20204;
                    R(3) = gm_u8(R(3) + R(14));
                    R(0) = R(3) + 243;
                    R(0) = R(0) & 0xFFu;
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    int skip_24 = 0;
                    if (CR_BIT(ctx, 1)) {
                        R(0) = R(3) + 246;
                        R(0) = R(0) & 0xFFu;
                        if (CMPU(R(0), 0x1u) > 0) {
                            if (CMPU(R(3), 0x7u) != 0) {
                                if (CMPU(R(3), 0x5u) != 0) skip_24 = 1;
                            }
                        }
                    }
                    if (!skip_24) {
                        R(3) = R(15) + R(18);
                        R(0) = gm_u8(R(28) + 69);
                        R(3) = R(3) + 20205;
                        R(3) = gm_u8(R(3) + R(14));
                        cr_cmp_u(ctx, 0, R(0), R(3));
                        int skip_23 = 0;
                        if (CR_BIT(ctx, 2)) {
                            R(0) = R(15) + R(21);
                            R(4) = ld16(base, (R(28) + 62));
                            R(3) = R(0) + R(20);
                            st16(base, (R(3) + 13796), R(4));
                            skip_23 = 1;
                        }
                        if (!skip_23) {
                            R(0) = gm_u8(R(28) + 165);
                            if (CMPU(R(0), R(3)) == 0) {
                                R(0) = R(15) + R(21);
                                R(4) = ld16(base, (R(28) + 158));
                                R(3) = R(0) + R(20);
                                st16(base, (R(3) + 13796), R(4));
                                skip_23 = 1;
                            }
                            if (!skip_23) {
                                R(0) = gm_u8(R(28) + 225);
                                if (CMPU(R(0), R(3)) == 0) {
                                    R(0) = R(15) + R(21);
                                    R(4) = ld16(base, (R(28) + 218));
                                    R(3) = R(0) + R(20);
                                    st16(base, (R(3) + 13796), R(4));
                                    skip_23 = 1;
                                }
                                if (!skip_23) {
                                    R(0) = gm_u8(R(28) + 357);
                                    if (CMPU(R(0), R(3)) == 0) {
                                        R(0) = R(15) + R(21);
                                        R(4) = ld16(base, (R(28) + 350));
                                        R(3) = R(0) + R(20);
                                        st16(base, (R(3) + 13796), R(4));
                                        skip_23 = 1;
                                    }
                                    if (!skip_23) {
                                        R(0) = gm_u8(R(28) + 513);
                                        if (CMPU(R(0), R(3)) == 0) {
                                            R(0) = R(15) + R(21);
                                            R(4) = ld16(base, (R(28) + 506));
                                            R(3) = R(0) + R(20);
                                            st16(base, (R(3) + 13796), R(4));
                                            skip_23 = 1;
                                        }
                                        if (!skip_23) {
                                            R(0) = R(15) + R(21);
                                            R(4) = ld16(base, (R(28) + 74));
                                            R(3) = R(0) + R(20);
                                            st16(base, (R(3) + 13796), R(4));
                                        }
                                    }
                                }
                            }
                        }
                        R(3) = R(15) + R(21);
                        R(3) = R(3) + 10596;
                        R(4) = ld16(base, (R(3) + R(20)));
                        R(3) = R(4) + 0x10000u;
                        R(0) = R(3) - 768;
                        R(0) = R(0) & 0xFFFFu;
                        if (CMPU(R(0), 0x7Fu) <= 0) {
                            R(0) = R(15) + R(21);
                            R(4) = R(4) - 618;
                            R(3) = R(0) + R(20);
                            st16(base, (R(3) + 16996), R(4));
                            skip_26 = 1;
                        }
                        if (!skip_26) {
                            R(0) = R(3) - 896;
                            R(0) = R(0) & 0xFFFFu;
                            if (CMPU(R(0), 0x7Fu) > 0) {
                                skip_26 = 1;
                            }
                            if (!skip_26) {
                                R(0) = R(15) + R(21);
                                R(4) = R(4) - 746;
                                R(3) = R(0) + R(20);
                                st16(base, (R(3) + 16996), R(4));
                                skip_26 = 1;
                            }
                        }
                    }
                    if (!skip_26) {
                        R(0) = R(15) + R(21);
                        R(3) = R(0) + R(20);
                        st16(base, (R(3) + 13796), R(31));
                        R(0) = 173;
                        st16(base, (R(3) + 16996), R(0));
                        skip_26 = 1;
                    }
                }
            }
            if (!skip_26) {
                if (CMPS(R(4), 0) != 0) {
                    if (CMPU(R(4), 0xFFu) != 0) {
                        skip_26 = 1;
                    }
                }
                if (!skip_26) {
                    R(3) = R(15) + R(21);
                    NV_R(26, R(3) + 10596);
                    R(4) = ld16(base, (R(26) + R(20)));
                    R(3) = R(4) + 0x10000u;
                    R(0) = R(3) - 640;
                    R(0) = R(0) & 0xFFFFu;
                    if (CMPU(R(0), 0x1Fu) > 0) {
                        if (CMPU(R(4), 0xFFu) != 0) {
                            skip_26 = 1;
                        }
                    }
                    if (!skip_26) {
                        NV_R(28, R(19) + 896);
                        NV_R(30, 7);
                        BL(0x807CAD00u, fn_800B2EF0);
                        R(0) = R(15) + R(18);
                        R(4) = R(28);
                        R(5) = R(14) + R(0);
                        LFS(2, R(29) + 0);
                        R(0) = 7;
                        R(6) = 0;
                        ctx->ctr = R(0);
                        for (;;) {
                            R(3) = gm_u8(R(4) + 8);
                            R(0) = gm_u8(R(5) + 20206);
                            if (CMPU(R(3), R(0)) == 0) {
                                R(3) = ld16(base, (R(4) + 0));
                                R(0) = ld16(base, (R(26) + R(20)));
                                if (CMPU(R(3), R(0)) == 0) {
                                    NV_R(30, R(6));
                                    break;
                                }
                                FU(3) = FU(2);
                                LFS(0, R(4) + 4);
                                FS(2, F(2) + F(0));
                                cr_fcmp(ctx, 0, F(3), F(1));
                                if (CR_BIT(ctx, 0)) {
                                    if (wm_fle(GM_PASS, 1, 2)) {
                                        NV_R(30, R(6));
                                    }
                                }
                                if (wm_fge(GM_PASS, 2, 25)) break;
                            }
                            R(4) = R(4) + 12;
                            R(6) = R(6) + 1;
                            ctx->ctr--;
                            if (!(ctx->ctr != 0)) break;
                            GM_LOOP();
                        }
                        if (CMPS(R(30), 7) < 0) {
                            R(4) = ((int32_t)R(30) * 12);
                            R(0) = ld16(base, (R(26) + R(20)));
                            R(3) = ld16(base, (R(28) + R(4)));
                            if (CMPU(R(3), R(0)) == 0) {
                                skip_26 = 1;
                            }
                            if (!skip_26) {
                                R(0) = R(15) + R(21);
                                R(4) = R(28) + R(4);
                                R(3) = R(0) + R(20);
                                R(0) = ld16(base, (R(4) + 2));
                                st16(base, (R(3) + 16996), R(0));
                                skip_26 = 1;
                            }
                        }
                        if (!skip_26) {
                            R(0) = R(15) + R(21);
                            R(3) = R(0) + R(20);
                            R(0) = 0;
                            st16(base, (R(3) + 16996), R(0));
                        }
                    }
                }
            }
            NV_R(27, R(27) + 1);
            NV_R(18, R(18) + 480);
            NV_R(21, R(21) + 80);
        }
        R(3) = gm_u32(sp + 80);
        NV_R(14, R(14) + 12);
        NV_R(20, R(20) + 2);
        R(3) = R(3) + 1;
        gm_set_u32(sp + 80, R(3));
    }
    NV_R(28, 0x80950000u);
    { uint32_t ea_ = (R(29) + 40); FU(31) = ld64(base, ea_); }
    LFS(27, R(29) + 0);
    NV_R(28, R(28) + 17744);
    LFS(26, R(29) + 36);
    NV_R(24, 0);
    NV_R(19, 0);
    NV_R(20, 0);
    NV_R(14, 0x80430000u);
    NV_R(27, 0x80430000u);
    for (;;) {
        if (CMPS(R(24), R(18)) >= 0) break;
        GM_LOOP();
        NV_R(21, R(15) + R(19));
        NV_R(22, R(15) + R(20));
        NV_R(25, 0);
        for (;;) {
            if (CMPS(R(25), R(18)) >= 0) break;
            GM_LOOP();
            R(0) = ld16(base, (R(21) + 7396));
            if (CMPS(R(0), 0) != 0) {
                R(7) = ld16(base, (R(21) + 13796));
                if (CMPU(R(7), 0x296u) < 0) {
                    R(3) = gm_u32(R(14) - 25136);
                    R(6) = 0;
                    R(4) = ld16(base, (R(22) + 996));
                    R(5) = ld16(base, (R(22) + 998));
                    BL(0x807CAE68u, hle_placeTile__8BgGmBaseFUsUsii);
                }
            }
            R(0) = ld16(base, (R(21) + 10596));
            if (CMPS(R(0), 0) != 0) {
                R(7) = ld16(base, (R(21) + 16996));
                if (CMPU(R(7), 0x296u) < 0) {
                    R(3) = gm_u32(R(14) - 25136);
                    R(6) = 1;
                    R(4) = ld16(base, (R(22) + 996));
                    R(5) = ld16(base, (R(22) + 998));
                    BL(0x807CAE94u, hle_placeTile__8BgGmBaseFUsUsii);
                }
            }
            R(0) = ld16(base, (R(21) + 13796));
            if (CMPS(R(0), 0) == 0) {
                if (CMPS(R(23), R(16)) < 0) {
                    R(0) = ld16(base, (R(22) + 998));
                    gm_set_u32(sp + 36, R(0));
                    R(0) = ld16(base, (R(22) + 996));
                    gm_set_u32(sp + 44, R(0));
                    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
                    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
                    FS(1, F(1) - F(31));
                    FS(0, F(0) - F(31));
                    STFS(R(17) + 0, 0);
                    FU(0) = FU(1) ^ 0x8000000000000000ull;
                    STFS(R(17) + 4, 0);
                    STFS(R(17) + 8, 27);
                }
                R(0) = ld16(base, (R(22) + 998));
                NV_R(26, 0);
                gm_set_u32(sp + 36, R(0));
                R(4) = R(25) + R(24);
                R(5) = ld16(base, (R(22) + 996));
                R(0) = rotl32(R(4), 30) & 0xC0000000u;
                { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                R(4) = rotl32(R(4), 1) & 0x1u;
                gm_set_u32(sp + 44, R(5));
                R(0) = R(0) - R(4);
                FS(1, F(0) - F(31));
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFFu;
                { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
                R(0) = R(0) + R(4);
                R(3) = R(15) + 0x10000u;
                STFS(sp + 24, 26);
                FU(1) = FU(1) ^ 0x8000000000000000ull;
                NV_R(26, R(26) | 0x800u);
                FS(0, F(0) - F(31));
                R(0) = R(0) & 0x3u;
                STFS(sp + 20, 1);
                NV_R(26, R(26) | R(0));
                STFS(sp + 16, 0);
                NV_R(17, R(17) + 12);
                LFS(23, R(28) + 372);
                NV_R(23, R(23) + 1);
                R(3) = R(3) - 25568;
                BL(0x807CAF48u, hle_fn_800E7E40);
                FS(1, F(1) - F(23));
                LFS(0, sp + 16);
                if (wm_fge(GM_PASS, 0, 1)) {
                    R(3) = R(15) + 0x10000u;
                    R(3) = R(3) - 25568;
                    BL(0x807CAF68u, hle_fn_800E7E30);
                    FU(25) = FU(1);
                    R(3) = R(15) + 0x10000u;
                    R(3) = R(3) - 25568;
                    BL(0x807CAF78u, hle_fn_800E7E40);
                    FS(1, F(23) + F(1));
                    LFS(0, sp + 16);
                    FS(1, F(1) + F(25));
                    if (wm_fle(GM_PASS, 0, 1)) {
                        R(3) = R(15) + 0x10000u;
                        R(3) = R(3) - 25568;
                        BL(0x807CAF9Cu, hle_fn_800E7E20);
                        FU(25) = FU(1);
                        R(3) = R(15) + 0x10000u;
                        R(3) = R(3) - 25568;
                        BL(0x807CAFACu, hle_fn_800E80B0);
                        FS(1, F(1) - F(23));
                        LFS(0, sp + 20);
                        FS(1, F(1) - F(25));
                        if (wm_fge(GM_PASS, 0, 1)) {
                            R(3) = R(15) + 0x10000u;
                            R(3) = R(3) - 25568;
                            BL(0x807CAFD0u, hle_fn_800E80B0);
                            FS(1, F(23) + F(1));
                            LFS(0, sp + 20);
                            if (wm_fle(GM_PASS, 0, 1)) {
                                R(3) = gm_u32(R(27) - 24856);
                                R(5) = R(26);
                                R(4) = sp + 16;
                                R(6) = -1;
                                BL(0x807CAFF8u, spawnTile__17dEffectBreakMgr_cFP7Point3dUic_800925F0);
                            }
                        }
                    }
                }
            }
            NV_R(21, R(21) + 80);
            NV_R(22, R(22) + 160);
            NV_R(25, R(25) + 1);
        }
        NV_R(19, R(19) + 2);
        NV_R(20, R(20) + 4);
        NV_R(24, R(24) + 1);
    }
    R(3) = R(23);
    R(11) = sp + 192;
}

/* 0x807CB090: probably an effect created; calls searchByBaseType__7fBase_cFiP7fBase_c, Actor_GetVec3WithValuesAdded, fn_802E8868, Delete__7fBase_cFv, spawnTile__17dEffectBreakMgr_cFP7Point3dUic, fn_8011EBB0 .. (by use) */
static void bkp_effect_b090(GM_CTX) {
    I2_FN(0x807CB090u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    FU(28) = FU(1);
    NV_R(27, R(3));
    FU(29) = FU(2);
    NV_R(28, R(4));
    FU(30) = FU(3);
    NV_R(29, R(5));
    NV_R(31, 0);
    R(3) = 2;
    R(4) = 0;
    BL(0x807CB0ECu, hle_searchByBaseType__7fBase_cFiP7fBase_c);
    R(4) = 0x80930000u;
    NV_R(30, R(3));
    LFS(31, F_5500_619C);
    NV_R(23, 0x80B20000u);
    NV_R(24, 0x80430000u);
    NV_R(25, 0x80360000u);
    NV_R(26, 1);
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(4) = R(30);
        R(3) = sp + 40;
        BL(0x807CB118u, hle_Actor_GetVec3WithValuesAdded);
        LFS(1, sp + 44);
        LFS(0, sp + 40);
        FS(1, F(1) - F(29));
        FS(2, F(0) - F(28));
        STFS(sp + 12, 1);
        FS(0, F(1) * F(1));
        FS(1, F(2) * F(2));
        STFS(sp + 8, 2);
        FS(1, F(1) + F(0));
        BL(0x807CB140u, hle_fn_802E8868);
        F(0) = frsp(F(1));
        cr_fcmp(ctx, 0, F(0), F(30));
        if (!CR_BIT(ctx, 1)) {
            R(0) = ld16(base, (R(30) + 8));
            if (CMPU(R(0), 0x200u) == 0) {
                R(3) = R(30);
                BL(0x807CB160u, hle_Delete__7fBase_cFv);
                LFS(1, sp + 44);
                R(3) = R(30) + 916;
                LFS(0, sp + 40);
                STFS(sp + 28, 0);
                STFS(sp + 32, 1);
                STFS(sp + 36, 31);
                R(12) = gm_u32(R(30) + 916);
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CB188u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(23) - 27248;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CB19Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(4) = sp + 28;
                R(0) = R(0) | R(3);
                R(3) = gm_u32(R(24) - 24856);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                R(5) = 1026;
                if (!CR_BIT(ctx, 2)) {
                    R(5) = 770;
                }
                R(6) = -1;
                BL(0x807CB1C4u, spawnTile__17dEffectBreakMgr_cFP7Point3dUic_800925F0);
                if (CMPS(R(31), R(28)) < 0) {
                    R(4) = R(30);
                    R(3) = sp + 16;
                    BL(0x807CB1D8u, hle_Actor_GetVec3WithValuesAdded);
                    LFS(0, sp + 16);
                    STFS(R(29) + 0, 0);
                    LFS(0, sp + 20);
                    STFS(R(29) + 4, 0);
                    LFS(0, sp + 24);
                    STFS(R(29) + 8, 0);
                }
                NV_R(29, R(29) + 12);
                NV_R(31, R(31) + 1);
            } else {
                if (CMPU(R(0), 0x19Bu) == 0) {
                    R(0) = gm_u32(R(30) + 1548);
                    R(3) = 1;
                    if (CMPS(R(0), 0) == 0) {
                        R(5) = gm_u32(R(30) + 1564);
                        R(4) = 0;
                        if (CMPS(R(5), 0) != 0) {
                            R(0) = gm_u32(R(5) + 24);
                            if (CMPS(R(0), 0) != 0) {
                                R(4) = 1;
                            }
                        }
                        if (CMPS(R(4), 0) == 0) {
                            R(3) = 0;
                        }
                    }
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(30);
                        BL(0x807CB250u, fn_8011EBB0);
                    }
                } else {
                    if (CMPU(R(0), 0x33u) == 0) {
                        R(12) = gm_u32(R(30) + 916);
                        R(3) = R(30) + 916;
                        R(12) = gm_u32(R(12) + 40);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x807CB270u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = R(25) - 32764;
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x807CB284u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = (uint32_t)-(int32_t)R(3);
                        R(0) = R(0) | R(3);
                        R(0) = rotl32(R(0), 1) & 0x1u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = R(30);
                            R(4) = R(27);
                            R(5) = 0;
                            BL(0x807CB2A4u, fn_800A0B30);
                        }
                    } else {
                        if (CMPU(R(0), 0x69u) == 0) {
                            R(3) = R(30);
                            BL(0x807CB2B8u, fn_80040EC0);
                        } else {
                            if (CMPU(R(0), 0x68u) == 0) {
                                R(3) = R(30);
                                BL(0x807CB2CCu, fn_80123A00);
                                gm_set_u32(R(30) + 980, R(26));
                            }
                        }
                    }
                }
            }
        }
        R(4) = R(30);
        R(3) = 2;
        BL(0x807CB2DCu, hle_searchByBaseType__7fBase_cFiP7fBase_c);
        NV_R(30, R(3));
    }
    { uint32_t ea_ = (uint32_t)sp + 152; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(31);
    { uint32_t ea_ = (uint32_t)sp + 144; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 136; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 128; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 120; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 112; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[28].u = ld64(base, ea_); }
    R(11) = sp + 96;
}

/* 0x807CB330: not read further (by use): calls fn_800FFF50 */
static void bkp_cb330(GM_CTX) {
    R(3) = 7;
    hle_fn_800FFF50(ctx, base); return;
}

/* 0x807CB340: not read further (by use): no calls */
static void bkp_cb340(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = gm_u8(D_8042A178);
    R(0) = R(0) | 0x80u;
    gm_set_u8(D_8042A178, (uint8_t)R(0));
}

/* 0x807CB360: not read further (by use): calls hle_fn_800E7DE0, hle_fn_800E80C0; fields + 176 */
static void bkp_cb360(GM_CTX) {
    I2_FN(0x807CB360u);
    R(5) = 0x80930000u;
    R(4) = R(3) + 0x10000u;
    LFS(0, F_0_6178);
    NV_R(31, BKP_DATA_4550);
    NV_R(30, R(3));
    R(3) = R(4);
    STFS(R(4) - 25404, 0);
    R(3) = R(3) - 25568;
    LFS(1, R(31) + 1000);
    BL(0x807CB3A0u, hle_fn_800E7DE0);
    LFS(1, R(30) + AC_POS_Y);
    R(3) = R(30) + 0x10000u;
    LFS(0, R(31) + 1004);
    R(3) = R(3) - 25568;
    FS(1, F(1) + F(0));
    BL(0x807CB3B8u, hle_fn_800E80C0);
    R(3) = -1;
    R(0) = 0;
    gm_set_u32(R(30) + 976, R(3));
    gm_set_u32(R(30) + 992, R(0));
}

/* 0x807CB3E0: not read further (by use): calls bkp_c9790, hle_fn_800E7E30, fn_800B30C0, bkp_cbb70, bkp_cbaf0, fn_8019C510 ..; fields + 172, + 176, + 916, + 992 */
static void bkp_cb3e0(GM_CTX) {
    I2_FN(0x807CB3E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(28, BKP_DATA_4550);
    NV_R(25, R(3));
    R(4) = gm_u8(R(28) + 1012);
    NV_R(27, BKP_RO_6178);
    R(0) = (uint32_t)-(int32_t)R(4);
    R(0) = R(0) | R(4);
    NV_R(29, rotl32(R(0), 1) & 0x1u);
    BL(0x807CB43Cu, hle_fn_2_5BFE0);
    R(3) = R(25) + 0x10000u;
    LFS(29, R(28) + 996);
    LFS(30, R(28) + 1008);
    R(3) = R(3) - 25568;
    BL(0x807CB450u, hle_fn_800E7E30);
    LFS(2, R(27) + 4);
    R(3) = R(25) + 0x10000u;
    LFS(0, R(25) + AC_POS_X);
    R(3) = R(3) - 25568;
    FS(1, F(2) * F(1));
    FS(0, F(30) + F(0));
    FS(0, F(0) - F(1));
    STFS(sp + 8, 0);
    BL(0x807CB474u, hle_fn_800E7E30);
    LFS(2, R(27) + 4);
    LFS(0, R(25) + AC_POS_X);
    FS(1, F(2) * F(1));
    FS(0, F(29) + F(0));
    FS(0, F(0) + F(1));
    STFS(sp + 12, 0);
    BL(0x807CB490u, fn_800B30C0);
    STFS(sp + 16, 1);
    R(3) = sp + 16;
    R(4) = sp + 12;
    R(5) = sp + 8;
    BL(0x807CB4A4u, hle_fn_2_5E3C0);
    R(4) = R(25) + 0x10000u;
    STFS(R(4) - 25404, 1);
    F(1) = frsp(F(1));
    R(3) = BKP_DATA_44D2;
    R(4) = BKP_DATA_44D4;
    BL(0x807CB4C4u, hle_fn_2_5E340);
    R(4) = 0x80430000u;
    R(0) = R(3);
    R(3) = gm_u32(SNDSCENEMGR_P);
    R(4) = (int16_t)R(0);
    BL(0x807CB4D8u, fn_8019C510);
    R(3) = 33;
    R(4) = 0;
    BL(0x807CB4E4u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(24, R(3));
    BL(0x807CB4ECu, fn_800B30C0);
    LFS(0, R(24) + 172);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25244);
    R(4) = 795;
    FS(0, F(1) - F(0));
    R(6) = 0;
    R(12) = gm_u32(R(3) + 0);
    FU(0) = fctiw_bits(F(0), 1);
    R(12) = gm_u32(R(12) + 44);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    R(5) = (int16_t)R(0);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CB524u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(25) + 992);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(28) + 1008);
        NV_R(26, 0);
        LFS(1, R(25) + AC_POS_X);
        NV_R(22, 0);
        NV_R(28, 0x80430000u);
        NV_R(24, 1);
        FS(28, F(1) + F(0));
        for (;;) {
            R(0) = R(22) & 0xFFu;
            R(3) = gm_u8(R(28) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(24) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(22);
                BL(0x807CB568u, hle_getPlayer__9daPyMng_cFi);
                LFS(0, R(3) + 172);
                cr_fcmp(ctx, 0, F(0), F(28));
                if (CR_BIT(ctx, 1)) {
                    NV_R(26, 1);
                    break;
                }
            }
            NV_R(22, R(22) + 1);
            if (CMPS(R(22), 4) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(29), 0) != 0) {
            LFS(31, R(27) + 48);
            NV_R(22, 0);
            LFS(30, R(27) + 12);
            NV_R(29, 0x80430000u);
            LFS(29, R(27) + 52);
            NV_R(28, 1);
            for (;;) {
                R(0) = R(22) & 0xFFu;
                R(3) = gm_u8(R(29) - 25432);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(28) << s_; }
                R(0) = R(3) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(22);
                    BL(0x807CB5C4u, hle_getPlayer__9daPyMng_cFi);
                    NV_R(24, R(3));
                    R(3) = R(25) + 0x10000u;
                    R(3) = R(3) - 25568;
                    BL(0x807CB5D4u, hle_fn_800E7E30);
                    FS(1, F(31) * F(1));
                    LFS(0, R(24) + 172);
                    FS(1, F(28) - F(1));
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = R(25) + 0x10000u;
                        R(3) = R(3) - 25568;
                        BL(0x807CB5F4u, hle_fn_800E7E30);
                        FS(0, F(31) * F(1));
                        FS(0, F(28) - F(0));
                        STFS(R(24) + 172, 0);
                    } else {
                        FS(0, F(30) + F(0));
                        STFS(R(24) + 172, 0);
                    }
                    R(3) = R(25) + 0x10000u;
                    R(3) = R(3) - 25568;
                    BL(0x807CB618u, hle_fn_800E7E30);
                    FS(1, F(29) * F(1));
                    LFS(0, R(24) + 172);
                    R(3) = R(25) + 0x10000u;
                    R(3) = R(3) - 25568;
                    FS(1, F(0) - F(1));
                    BL(0x807CB630u, hle_fn_800E7ED0);
                }
                NV_R(22, R(22) + 1);
                if (CMPS(R(22), 4) >= 0) break;
                GM_LOOP();
            }
        }
        if (CMPS(R(26), 0) == 0) {
            R(11) = sp + 96;
            return;
        }
        R(3) = 25;
        R(4) = 0;
        BL(0x807CB650u, fn_8006A730);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25452);
        BL(0x807CB65Cu, hle_demoControlAllPlayers__7WLClassFv);
        R(3) = 0x80430000u;
        NV_R(30, 1);
        R(3) = gm_u32(R(3) - 24464);
        NV_R(29, R(25) + 0x10000u);
        R(0) = 0;
        NV_R(26, 0);
        gm_set_u8(R(3) + 12, (uint8_t)R(30));
        NV_R(28, 0x80430000u);
        gm_set_u32(R(29) - 25392, R(0));
        for (;;) {
            R(0) = R(26) & 0xFFu;
            R(3) = gm_u8(R(28) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(26);
                BL(0x807CB69Cu, hle_getPlayer__9daPyMng_cFi);
                NV_R(22, R(3));
                R(4) = 115;
                BL(0x807CB6A8u, hle_setFlag__10daPlBase_cFi);
                R(0) = gm_u32(R(29) - 25392);
                R(4) = gm_u32(R(22) + 4);
                R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + 0x10000u;
                R(4) = R(4) & 0xFu;
                R(0) = R(3) - 25388;
                gm_set_u32(R(25) + R(0), R(4));
                R(3) = gm_u32(R(29) - 25392);
                R(0) = R(3) + 1;
                gm_set_u32(R(29) - 25392, R(0));
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        NV_R(31, R(25) + 0x10000u);
        NV_R(30, R(25));
        NV_R(26, R(31));
        NV_R(21, 0);
        NV_R(28, R(31));
        NV_R(24, R(31));
        NV_R(31, R(31) - 25388);
        for (;;) {
            R(0) = gm_u32(R(24) - 25392);
            if (CMPS(R(21), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = R(30) + 0x10000u;
            R(3) = gm_u32(R(3) - 25388);
            BL(0x807CB708u, hle_getPlayer__9daPyMng_cFi);
            NV_R(20, R(21) + 1);
            NV_R(29, R(3));
            R(0) = rotl32(R(20), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            NV_R(23, R(25) + R(0));
            NV_R(22, R(3) - 25388);
            for (;;) {
                R(0) = gm_u32(R(26) - 25392);
                if (CMPS(R(20), R(0)) >= 0) break;
                GM_LOOP();
                R(3) = R(23) + 0x10000u;
                R(3) = gm_u32(R(3) - 25388);
                BL(0x807CB730u, hle_getPlayer__9daPyMng_cFi);
                LFS(1, R(29) + 172);
                LFS(0, R(3) + 172);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(31);
                    R(4) = R(22);
                    BL(0x807CB74Cu, hle_fn_2_5E320);
                }
                NV_R(23, R(23) + 4);
                NV_R(22, R(22) + 4);
                NV_R(20, R(20) + 1);
            }
            NV_R(30, R(30) + 4);
            NV_R(31, R(31) + 4);
            NV_R(21, R(21) + 1);
        }
        R(3) = R(24);
        R(3) = R(3) - 25568;
        BL(0x807CB788u, hle_fn_800E7EE0);
        R(3) = R(25) + 0x10000u;
        STFS(R(3) - 25548, 1);
        R(3) = R(3) - 25568;
        BL(0x807CB798u, hle_fn_800E7E30);
        LFS(0, R(27) + 4);
        NV_R(24, BKP_DATA_4550);
        R(3) = R(25) + 0x10000u;
        FS(2, F(0) * F(1));
        LFS(1, R(25) + AC_POS_X);
        LFS(0, R(24) + 1016);
        FS(1, F(1) - F(2));
        FS(0, F(0) + F(1));
        STFS(R(3) - 25544, 0);
        R(3) = R(3) - 25568;
        BL(0x807CB7C8u, hle_fn_800E80D0);
        R(5) = R(25) + 0x10000u;
        LFS(2, R(25) + AC_POS_Y);
        STFS(R(5) - 25532, 1);
        R(3) = 0x80430000u;
        R(4) = 1;
        R(0) = -1;
        LFS(0, R(24) + 1024);
        FS(0, F(2) + F(0));
        STFS(R(5) - 25528, 0);
        R(3) = gm_u32(R(3) - 24816);
        gm_set_u32(R(3) + 348, R(4));
        gm_set_u32(R(25) + 976, R(0));
        gm_set_u32(R(25) + 992, R(4));
        R(11) = sp + 96;
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(3) = 2;
        R(4) = 0;
        BL(0x807CB814u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
        NV_R(20, R(3));
        NV_R(24, 1);
        for (;;) {
            if (CMPS(R(20), 0) == 0) break;
            GM_LOOP();
            R(0) = ld16(base, (R(20) + 8));
            cr_cmp_u(ctx, 0, R(0), 0x69u);
            int skip_27 = 0;
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(20) + 1032);
                if (CMPS(R(0), 0) != 0) {
                    skip_27 = 1;
                }
                if (!skip_27) {
                    { uint32_t a_ = R(20); R(3) = a_ + 0x1ECu; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (CR_BIT(ctx, 2)) {
                        skip_27 = 1;
                    }
                    if (!skip_27) {
                        BL(0x807CB844u, isFoot__5dBc_cFv_80070CB0);
                        if (CMPS(R(3), 0) == 0) {
                            skip_27 = 1;
                        }
                        if (!skip_27) {
                            R(3) = R(20);
                            BL(0x807CB854u, fn_80040EC0);
                            skip_27 = 1;
                        }
                    }
                }
            }
            if (!skip_27) {
                if (CMPU(R(0), 0x68u) == 0) {
                    R(0) = gm_u32(R(20) + 980);
                    if (CMPS(R(0), 0) == 0) {
                        { uint32_t a_ = R(20); R(3) = a_ + 0x1ECu; ctx->xer_ca = R(3) < a_; }
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            BL(0x807CB878u, isFoot__5dBc_cFv_80070CB0);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = R(20);
                                BL(0x807CB888u, fn_80123A00);
                                gm_set_u32(R(20) + 980, R(24));
                            }
                        }
                    }
                }
            }
            R(4) = R(20);
            R(3) = 2;
            BL(0x807CB898u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
            NV_R(20, R(3));
        }
        R(4) = 0x80950000u;
        R(3) = R(25) + 0x10000u;
        NV_R(28, R(4) + 17744);
        LFS(1, R(3) - 25544);
        LFS(2, R(28) + 1020);
        R(3) = R(3) - 25568;
        BL(0x807CB8C0u, hle_fn_800E7E50);
        R(4) = R(25) + 0x10000u;
        NV_R(29, R(3));
        R(3) = R(4);
        LFS(2, R(28) + 1028);
        LFS(1, R(4) - 25528);
        R(3) = R(3) - 25568;
        BL(0x807CB8DCu, hle_fn_800E8030);
        NV_R(31, R(25) + 0x10000u);
        NV_R(24, 0x43300000u);
        R(4) = gm_u32(R(31) - 25392);
        NV_R(30, R(3));
        gm_set_u32(sp + 32, R(24));
        NV_R(26, R(25));
        R(0) = R(4) + 1;
        { uint32_t ea_ = (R(27) + 16); FU(29) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        LFS(4, R(28) + 1048);
        NV_R(20, 1);
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        NV_R(21, 0);
        LFS(1, R(27) + 4);
        FS(0, F(0) - F(29));
        LFS(2, R(25) + AC_POS_X);
        FS(3, F(1) * F(4));
        LFS(1, R(28) + 1032);
        LFS(30, R(27) + 0);
        FS(31, F(4) / F(0));
        FS(0, F(3) + F(2));
        FS(28, F(0) + F(1));
        for (;;) {
            R(0) = gm_u32(R(31) - 25392);
            if (CMPS(R(21), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = R(26) + 0x10000u;
            R(3) = gm_u32(R(3) - 25388);
            BL(0x807CB948u, hle_getPlayer__9daPyMng_cFi);
            R(0) = gm_u32(R(3) + 4308);
            NV_R(22, R(3));
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(21) + 1;
                gm_set_u32(sp + 32, R(24));
                R(0) = R(0) ^ 0x80000000u;
                cr_cmp_s(ctx, 0, (int32_t)R(21), 1);
                gm_set_u32(sp + 36, R(0));
                LFS(2, R(27) + 12);
                { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                FS(0, F(0) - F(29));
                FS(0, F(31) * F(0));
                FS(0, F(28) - F(0));
                STFS(sp + 28, 0);
                if (!CR_BIT(ctx, 0)) {
                    R(3) = R(26) + 0x10000u;
                    R(3) = gm_u32(R(3) - 25392);
                    BL(0x807CB994u, hle_getPlayer__9daPyMng_cFi);
                    LFS(1, R(3) + 172);
                    LFS(0, R(22) + 172);
                    FS(0, F(1) - F(0));
                    if (wm_fle(GM_PASS, 0, 30)) {
                        FU(2) = FU(30);
                    } else {
                        if (wm_fle(GM_PASS, 0, 31)) {
                            FS(0, F(31) - F(0));
                            FS(2, F(0) / F(31));
                        } else {
                            FS(0, F(0) - F(31));
                            FS(2, F(0) / F(31));
                        }
                    }
                }
                LFS(0, R(28) + 1036);
                LFS(1, R(28) + 1040);
                FS(0, F(2) * F(0));
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 1)) {
                    FU(1) = FU(0);
                }
                STFS(sp + 24, 1);
                LFS(0, sp + 28);
                LFS(1, R(22) + 172);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, R(28) + 1044);
                    R(3) = R(22) + 232;
                    R(4) = sp + 24;
                    BL(0x807CBA14u, hle_fn_2_5C0F0);
                    STFS(sp + 20, 1);
                    R(3) = R(22);
                    R(4) = sp + 28;
                    R(5) = sp + 20;
                    BL(0x807CBA28u, hle_moveInDirection__10daPlBase_cFPfPf);
                    NV_R(20, 0);
                }
            }
            NV_R(26, R(26) + 4);
            NV_R(21, R(21) + 1);
        }
        if (CMPS(R(29), 0) != 0) {
            if (CMPS(R(30), 0) != 0) {
                if (CMPS(R(20), 0) != 0) {
                    R(3) = R(31);
                    LFS(1, R(31) - 25544);
                    R(3) = R(3) - 25568;
                    BL(0x807CBA68u, hle_fn_800E7ED0);
                    R(3) = R(25) + 0x10000u;
                    LFS(1, R(3) - 25528);
                    R(3) = R(3) - 25568;
                    BL(0x807CBA78u, hle_fn_800E80C0);
                    R(12) = gm_u32(R(25) + 916);
                    R(3) = R(25) + 916;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = BKP_SID_START;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807CBA94u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    R(11) = sp + 96;
}

/* 0x807CBAD0: not read further (by use): no calls; fields + 0 */
static void bkp_cbad0(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 0, R(0));
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x807CBAF0: not read further (by use): no calls; fields + 0 */
static void bkp_cbaf0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions, which
                                    leave r1 alone: gm_prologue.c has no entry size for it, so GM_FN(0x807CBAF0) made
                                    none and the locals at sp + 8 .. landed in the caller's frame) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80930000u;
    LFS(0, F_0_6178);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = (int16_t)ld16(base, (R(3) + 0));
        return;
    }
    R(5) = 0x80930000u;
    LFS(0, F_1_6184);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = (int16_t)ld16(base, (R(4) + 0));
        return;
    }
    R(5) = (int16_t)ld16(base, (R(3) + 0));
    R(0) = 0x43300000u;
    R(4) = (int16_t)ld16(base, (R(4) + 0));
    R(3) = 0x80930000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = R(4) - R(5);
    { uint32_t ea_ = (R(3) + 24968); FU(2) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = R(5) + R(0);
    R(3) = (int16_t)R(0);
}

/* 0x807CBB70: not read further (by use): no calls */
static void bkp_cbb70(GM_CTX) {
    LFS(3, R(4) + 0);
    LFS(2, R(5) + 0);
    cr_fcmp(ctx, 1, F(3), F(2));
    if (CR_BIT(ctx, 6)) {
        R(3) = 0x80930000u;
        LFS(1, F_0_6178);
        return;
    }
    cr_fcmp(ctx, 0, F(3), F(2));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 0);
        if (!wm_fle(GM_PASS, 0, 3)) {
            if (!CR_BIT(ctx, 6)) {
                if (wm_fge(GM_PASS, 0, 2)) {
                    R(3) = 0x80930000u;
                    LFS(1, F_1_6184);
                    return;
                }
                FS(1, F(0) - F(3));
                FS(0, F(2) - F(3));
                FS(1, F(1) / F(0));
                return;
            }
        }
        R(3) = 0x80930000u;
        LFS(1, F_0_6178);
        return;
    }
    LFS(0, R(3) + 0);
    if (!wm_fge(GM_PASS, 0, 3)) {
        if (!CR_BIT(ctx, 6)) {
            if (wm_fle(GM_PASS, 0, 2)) {
                R(3) = 0x80930000u;
                LFS(1, F_1_6184);
                return;
            }
            FS(1, F(0) - F(3));
            FS(0, F(2) - F(3));
            FS(1, F(1) / F(0));
            return;
        }
    }
    R(3) = 0x80930000u;
    LFS(1, F_0_6178);
}

/* 0x807CBC30: (empty; no StateID or vtable here refers to it) (by use) */
static void bkp_noop_cbc30(GM_CTX) {
    return;
}

/* 0x807CBC40: not read further (by use): calls getPlayer__9daPyMng_cFi, justFaceSpecificDirection__10daPlBase_cFi, fn_80051FD0, search__7fBase_cF6ActorsP7fBase_c, fn_8019be60__11SndSceneMgrFi */
static void bkp_cbc40(GM_CTX) {
    I2_FN(0x807CBC40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(29, 0);
    NV_R(30, 0x80430000u);
    NV_R(31, 1);
    for (;;) {
        R(0) = R(29) & 0xFFu;
        R(3) = gm_u8(R(30) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x807CBC80u, hle_getPlayer__9daPyMng_cFi);
            NV_R(28, R(3));
            R(4) = 0;
            BL(0x807CBC8Cu, hle_justFaceSpecificDirection__10daPlBase_cFi);
            R(3) = R(28);
            BL(0x807CBC94u, hle_fn_80051FD0);
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 33;
    R(4) = 0;
    BL(0x807CBCACu, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(12) = gm_u32(R(3) + 96);
    R(4) = BKP_BSS_75AC;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CBCC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x807CBCD4u, fn_8019be60__11SndSceneMgrFi_8019BD20);
    R(0) = 0;
    gm_set_u32(R(27) + 992, R(0));
    R(11) = sp + 32;
}

/* 0x807CBD00: not read further (by use): calls bkp_c9790, bkp_c98f0, search__7fBase_cF6ActorsP7fBase_c, searchByBaseType__7fBase_cFiP7fBase_c, Delete__7fBase_cFv, getPlayer__9daPyMng_cFi ..; fields + 916, + 976, + 992 */
static void bkp_cbd00(GM_CTX) {
    I2_FN(0x807CBD00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3));
    NV_R(30, BKP_DATA_4550);
    R(4) = gm_u8(R(30) + 1056);
    R(0) = (uint32_t)-(int32_t)R(4);
    R(0) = R(0) | R(4);
    NV_R(29, rotl32(R(0), 1) & 0x1u);
    BL(0x807CBD34u, hle_fn_2_5BFE0);
    R(3) = R(31);
    BL(0x807CBD3Cu, hle_fn_2_5C140);
    R(0) = gm_u32(R(31) + 992);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 33;
        R(4) = 0;
        BL(0x807CBD54u, hle_search__7fBase_cF6ActorsP7fBase_c);
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CBD64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_756C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CBD7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(29), 0) == 0) {
                R(11) = sp + 32;
                return;
            }
        }
        R(3) = 2;
        R(4) = 0;
        BL(0x807CBDA0u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
        NV_R(28, R(3));
        for (;;) {
            if (CMPS(R(28), 0) == 0) break;
            GM_LOOP();
            R(0) = ld16(base, (R(28) + 8));
            if (CMPU(R(0), 0x114u) == 0) {
                R(3) = R(28);
                BL(0x807CBDBCu, hle_Delete__7fBase_cFv);
            }
            R(4) = R(28);
            R(3) = 2;
            BL(0x807CBDC8u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
            NV_R(28, R(3));
        }
        R(3) = -1;
        R(0) = 1;
        gm_set_u32(R(31) + 976, R(3));
        gm_set_u32(R(31) + 992, R(0));
        R(11) = sp + 32;
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(3) = gm_u32(R(31) + 976);
        R(0) = gm_u32(R(30) + 1052);
        if (CMPS(R(3), R(0)) < 0) {
            R(11) = sp + 32;
            return;
        }
        R(3) = 257;
        R(4) = 0;
        BL(0x807CBE0Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(12) = gm_u32(R(3) + 96);
        NV_R(28, R(3));
        R(12) = gm_u32(R(12) + 212);
        R(4) = BKP_BSS_BDDC;
        ctx->ctr = R(12);
        { ctx->lr = 0x807CBE28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(28) + 288);
        R(0) = 2;
        NV_R(27, 0);
        NV_R(29, 0x80430000u);
        R(3) = R(3) | 0x8u;
        gm_set_u32(R(28) + 288, R(3));
        NV_R(30, 1);
        gm_set_u32(R(28) + 896, R(0));
        for (;;) {
            R(0) = R(27) & 0xFFu;
            R(3) = gm_u8(R(29) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(27);
                BL(0x807CBE64u, hle_getPlayer__9daPyMng_cFi);
                R(4) = 147;
                BL(0x807CBE6Cu, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
            }
            NV_R(27, R(27) + 1);
            if (CMPS(R(27), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = 0x80430000u;
        R(4) = 1;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x807CBE88u, fn_8019bd90__11SndSceneMgrFi_8019BC50);
        R(0) = 2;
        gm_set_u32(R(31) + 992, R(0));
        R(11) = sp + 32;
        return;
    }
    if (CMPS(R(0), 2) != 0) {
        R(11) = sp + 32;
        return;
    }
    R(3) = 257;
    R(4) = 0;
    BL(0x807CBEA8u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(12) = gm_u32(R(3) + 916);
    NV_R(30, R(3));
    NV_R(28, 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807CBEC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BKP_BSS_BDDC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CBEDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1912);
        if (CMPS(R(0), 1) < 0) {
            NV_R(28, 1);
        }
    }
    if (CMPS(R(28), 0) != 0) {
        if (CMPS(R(29), 0) == 0) {
            R(11) = sp + 32;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = BKP_SID_BATTLE;
    ctx->ctr = R(12);
    { ctx->lr = 0x807CBF28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 32;
}

/* 0x807CBF40: (empty; no StateID or vtable here refers to it) (by use) */
static void bkp_noop_cbf40(GM_CTX) {
    return;
}

/* 0x807CBF50: not read further (by use): calls releaseDemoMode__13daPyDemoMng_cFi */
static void bkp_cbf50(GM_CTX) {
    I2_FN(0x807CBF50u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    R(4) = 1;
    BL(0x807CBF74u, hle_releaseDemoMode__13daPyDemoMng_cFi);
    R(3) = 0x80430000u;
    R(5) = 0;
    R(4) = gm_u32(STAGETIMER_P);
    R(3) = 0x80430000u;
    R(0) = 1;
    gm_set_u8(R(4) + 12, (uint8_t)R(5));
    R(3) = gm_u32(R(3) - 24816);
    gm_set_u32(R(3) + 348, R(5));
    gm_set_u32(R(31) + 992, R(0));
}

/* 0x807CBFB0: not read further (by use): calls bkp_c9790, bkp_c98f0, search__7fBase_cF6ActorsP7fBase_c, getPlayer__9daPyMng_cFi, fn_80051E70, setFlag__10daPlBase_cFi ..; fields + 916, + 992 */
static void bkp_cbfb0(GM_CTX) {
    I2_FN(0x807CBFB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(29, R(3));
    R(4) = BKP_DATA_4550;
    R(4) = gm_u8(R(4) + 1057);
    R(0) = (uint32_t)-(int32_t)R(4);
    R(0) = R(0) | R(4);
    NV_R(28, rotl32(R(0), 1) & 0x1u);
    BL(0x807CBFE4u, hle_fn_2_5BFE0);
    R(3) = R(29);
    BL(0x807CBFECu, hle_fn_2_5C140);
    R(0) = gm_u32(R(29) + 992);
    if (CMPS(R(0), 1) != 0) {
        R(11) = sp + 32;
        return;
    }
    R(3) = 75;
    R(4) = 0;
    BL(0x807CC004u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 32;
        return;
    }
    if (CMPS(R(28), 0) != 0) {
        NV_R(26, 0);
        NV_R(28, 0x80430000u);
        NV_R(30, 1);
        for (;;) {
            R(0) = R(26) & 0xFFu;
            R(3) = gm_u8(R(28) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(26);
                BL(0x807CC040u, hle_getPlayer__9daPyMng_cFi);
                LFS(0, R(31) + 172);
                STFS(R(3) + 172, 0);
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CC068u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BKP_BSS_5E08;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CC080u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC0A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_5E48;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC0BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC0E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKP_BSS_5F48;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC0F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(11) = sp + 32;
                return;
            }
        }
    }
    NV_R(31, gm_u8(R(31) + 2216));
    NV_R(31, (int8_t)R(31));
    if (CMPU(R(31), 0x3u) <= 0) {
        R(3) = R(31);
        BL(0x807CC120u, hle_getPlayer__9daPyMng_cFi);
        NV_R(26, R(3));
        BL(0x807CC128u, hle_fn_80051E70);
        R(3) = R(26);
        R(4) = 115;
        BL(0x807CC134u, hle_setFlag__10daPlBase_cFi);
        R(3) = 257;
        R(4) = 0;
        BL(0x807CC140u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(12) = gm_u32(R(3) + 916);
        NV_R(30, R(3));
        NV_R(28, 1);
        NV_R(27, 1);
        R(12) = gm_u32(R(12) + 40);
        NV_R(26, 0);
        ctx->ctr = R(12);
        R(3) = R(3) + 916;
        { ctx->lr = 0x807CC164u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_BFDC;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC17Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 1912);
            if (CMPS(R(0), 4) < 0) {
                NV_R(26, 1);
            }
        }
        if (CMPS(R(26), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            NV_R(26, 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC1BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKP_BSS_C11C;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC1D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 1912);
                if (CMPS(R(0), 3) < 0) {
                    NV_R(26, 1);
                }
            }
            if (CMPS(R(26), 0) == 0) {
                NV_R(27, 0);
            }
        }
        if (CMPS(R(27), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            NV_R(26, 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC220u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKP_BSS_C15C;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC238u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 1912);
                if (CMPS(R(0), 3) < 0) {
                    NV_R(26, 1);
                }
            }
            if (CMPS(R(26), 0) == 0) {
                NV_R(28, 0);
            }
        }
        if (CMPS(R(28), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            NV_R(26, 1);
            NV_R(27, 1);
            R(12) = gm_u32(R(12) + 40);
            NV_R(28, 0);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC28Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKP_BSS_BFDC;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC2A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 1912);
                if (CMPS(R(0), 4) >= 0) {
                    NV_R(28, 1);
                }
            }
            if (CMPS(R(28), 0) == 0) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                NV_R(28, 0);
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CC2E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = BKP_BSS_C11C;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CC2FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(30) + 1912);
                    if (CMPS(R(0), 3) >= 0) {
                        NV_R(28, 1);
                    }
                }
                if (CMPS(R(28), 0) == 0) {
                    NV_R(27, 0);
                }
            }
            if (CMPS(R(27), 0) == 0) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                NV_R(27, 0);
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CC348u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = BKP_BSS_C15C;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CC360u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(30) + 1912);
                    if (CMPS(R(0), 3) >= 0) {
                        NV_R(27, 1);
                    }
                }
                if (CMPS(R(27), 0) == 0) {
                    NV_R(26, 0);
                }
            }
            if (CMPS(R(26), 0) == 0) {
                R(3) = 0x80430000u;
                R(4) = R(31);
                R(3) = gm_u32(R(3) - 24656);
                BL(0x807CC3A4u, hle_fn_800CEA20);
            }
        }
    }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = BKP_SID_FALL;
    ctx->ctr = R(12);
    { ctx->lr = 0x807CC3C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 32;
}

/* 0x807CC3E0: (empty; no StateID or vtable here refers to it) (by use) */
static void bkp_noop_cc3e0(GM_CTX) {
    return;
}

/* 0x807CC3F0: not read further (by use): calls fn_8019be60__11SndSceneMgrFi, search__7fBase_cF6ActorsP7fBase_c, getDispCenterY__8dGameComFv, fn_800B30C0, cvtSndObjctPos__6dAudioFRC7mVec2_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul .. */
static void bkp_cc3f0(GM_CTX) {
    I2_FN(0x807CC3F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 56;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(3) = gm_u32(SNDSCENEMGR_P);
    R(4) = 1;
    BL(0x807CC41Cu, fn_8019be60__11SndSceneMgrFi_8019BD20);
    R(3) = 257;
    R(4) = 0;
    BL(0x807CC428u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(12) = gm_u32(R(3) + 916);
    NV_R(31, R(3));
    NV_R(29, 1);
    NV_R(28, 1);
    R(12) = gm_u32(R(12) + 40);
    NV_R(27, 0);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807CC44Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BKP_BSS_BFDC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CC464u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1912);
        if (CMPS(R(0), 4) < 0) {
            NV_R(27, 1);
        }
    }
    if (CMPS(R(27), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        NV_R(27, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC4A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C11C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC4BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1912);
            if (CMPS(R(0), 3) < 0) {
                NV_R(27, 1);
            }
        }
        if (CMPS(R(27), 0) == 0) {
            NV_R(28, 0);
        }
    }
    if (CMPS(R(28), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        NV_R(27, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC508u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C15C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC520u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1912);
            if (CMPS(R(0), 3) < 0) {
                NV_R(27, 1);
            }
        }
        if (CMPS(R(27), 0) == 0) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        NV_R(27, 1);
        NV_R(28, 1);
        R(12) = gm_u32(R(12) + 40);
        NV_R(29, 0);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC574u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_BFDC;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC58Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1912);
            if (CMPS(R(0), 4) >= 0) {
                NV_R(29, 1);
            }
        }
        if (CMPS(R(29), 0) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            NV_R(29, 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC5CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKP_BSS_C11C;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC5E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 1912);
                if (CMPS(R(0), 3) >= 0) {
                    NV_R(29, 1);
                }
            }
            if (CMPS(R(29), 0) == 0) {
                NV_R(28, 0);
            }
        }
        if (CMPS(R(28), 0) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            NV_R(28, 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC630u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKP_BSS_C15C;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC648u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 1912);
                if (CMPS(R(0), 3) >= 0) {
                    NV_R(28, 1);
                }
            }
            if (CMPS(R(28), 0) == 0) {
                NV_R(27, 0);
            }
        }
        if (CMPS(R(27), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = BKP_BSS_BF9C;
            ctx->ctr = R(12);
            { ctx->lr = 0x807CC698u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    BL(0x807CC69Cu, getDispCenterY__8dGameComFv_800B30E0);
    FU(31) = FU(1);
    BL(0x807CC6A4u, fn_800B30C0);
    R(3) = 0x80430000u;
    STFS(sp + 16, 1);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    STFS(sp + 20, 31);
    R(4) = sp + 16;
    BL(0x807CC6C0u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1488;
    R(6) = 0;
    BL(0x807CC6D4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 25280);
    BL(0x807CC6E4u, allEnemyDeath__11dActorMng_cFi_80066A40);
    R(3) = 0x80430000u;
    R(5) = 1;
    R(4) = gm_u32(STAGETIMER_P);
    R(3) = -1;
    R(0) = 0;
    gm_set_u8(R(4) + 12, (uint8_t)R(5));
    gm_set_u32(R(30) + 976, R(3));
    gm_set_u32(R(30) + 992, R(0));
    { uint32_t ea_ = (uint32_t)sp + 56; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 56;
}

/* 0x807CC720: not read further (by use): calls bkp_c9790, bkp_c98f0, getPlayer__9daPyMng_cFi, fn_8004DB40, fn_80051E70, testFlag__10daPlBase_cFi ..; fields + 916, + 976, + 992 */
static void bkp_cc720(GM_CTX) {
    I2_FN(0x807CC720u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(30, R(3));
    BL(0x807CC73Cu, hle_fn_2_5BFE0);
    R(3) = R(30);
    BL(0x807CC744u, hle_fn_2_5C140);
    NV_R(27, 0);
    NV_R(31, 0x80430000u);
    NV_R(29, 1);
    for (;;) {
        R(0) = R(27) & 0xFFu;
        R(3) = gm_u8(R(31) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27);
            BL(0x807CC76Cu, hle_getPlayer__9daPyMng_cFi);
            R(0) = gm_u32(R(3) + 4308);
            NV_R(28, R(3));
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(3) + 4312);
                R(0) = R(0) & 0x2u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(4) = 4;
                    BL(0x807CC790u, hle_fn_8004DB40);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(28);
                        BL(0x807CC7A0u, hle_fn_80051E70);
                    } else {
                        R(3) = R(28);
                        R(4) = 95;
                        BL(0x807CC7B0u, hle_testFlag__10daPlBase_cFi);
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = R(28);
                            R(4) = 95;
                            BL(0x807CC7C4u, hle_setFlag__10daPlBase_cFi);
                        }
                        R(3) = R(28);
                        R(4) = 114;
                        BL(0x807CC7D0u, hle_testFlag__10daPlBase_cFi);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u8(R(28) + 840);
                            if (CMPU(R(0), 0x1u) != 0) {
                                R(3) = R(28);
                                R(4) = 1;
                                BL(0x807CC7F0u, hle_justFaceSpecificDirection__10daPlBase_cFi);
                            }
                            R(3) = R(28);
                            R(4) = 146;
                            BL(0x807CC7FCu, hle_fn_80052220);
                            if (CMPS(R(3), 0) == 0) {
                                R(3) = R(28);
                                R(4) = 146;
                                BL(0x807CC810u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                            }
                        }
                    }
                }
            }
        }
        NV_R(27, R(27) + 1);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(27, 1);
    NV_R(28, 0);
    NV_R(29, 0x80430000u);
    NV_R(31, 1);
    for (;;) {
        R(0) = R(28) & 0xFFu;
        R(3) = gm_u8(R(29) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x807CC848u, hle_getPlayer__9daPyMng_cFi);
            R(4) = 4;
            BL(0x807CC850u, hle_fn_8004DB40);
            if (CMPS(R(3), 0) == 0) {
                NV_R(27, 0);
                break;
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(27), 0) != 0) {
        R(3) = 0x80430000u;
        R(0) = 1;
        R(3) = gm_u32(R(3) - 24816);
        gm_set_u32(R(3) + 348, R(0));
    }
    R(0) = gm_u32(R(30) + 992);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = 257;
            R(4) = 0;
            BL(0x807CCC64u, hle_search__7fBase_cF6ActorsP7fBase_c);
            R(12) = gm_u32(R(3) + 916);
            NV_R(27, R(3));
            NV_R(28, 1);
            NV_R(29, 1);
            R(12) = gm_u32(R(12) + 40);
            NV_R(31, 0);
            ctx->ctr = R(12);
            R(3) = R(3) + 916;
            { ctx->lr = 0x807CCC88u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKP_BSS_BFDC;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CCCA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(27) + 1912);
                if (CMPS(R(0), 4) >= 0) {
                    NV_R(31, 1);
                }
            }
            if (CMPS(R(31), 0) == 0) {
                R(12) = gm_u32(R(27) + 916);
                R(3) = R(27) + 916;
                NV_R(31, 0);
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CCCE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = BKP_BSS_C11C;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CCCF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(27) + 1912);
                    if (CMPS(R(0), 3) >= 0) {
                        NV_R(31, 1);
                    }
                }
                if (CMPS(R(31), 0) == 0) {
                    NV_R(29, 0);
                }
            }
            if (CMPS(R(29), 0) == 0) {
                R(12) = gm_u32(R(27) + 916);
                R(3) = R(27) + 916;
                NV_R(29, 0);
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CCD44u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = BKP_BSS_C15C;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CCD5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(27) + 1912);
                    if (CMPS(R(0), 3) >= 0) {
                        NV_R(29, 1);
                    }
                }
                if (CMPS(R(29), 0) == 0) {
                    NV_R(28, 0);
                }
            }
            if (CMPS(R(28), 0) == 0) {
                R(11) = sp + 32;
                return;
            }
            R(3) = -1;
            R(0) = 2;
            gm_set_u32(R(30) + 976, R(3));
            gm_set_u32(R(30) + 992, R(0));
            R(11) = sp + 32;
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(3) = 0x80430000u;
            R(4) = BKP_DATA_4550;
            R(3) = gm_u32(R(3) - 25452);
            NV_R(27, gm_u32(R(4) + 1068));
            BL(0x807CCDC4u, hle_fn_8005C9D0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(30) + 976);
                if (CMPS(R(0), R(27)) >= 0) {
                    R(12) = gm_u32(R(30) + 916);
                    R(3) = R(30) + 916;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = BKP_SID_MAGIC;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807CCDF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        R(11) = sp + 32;
        return;
    }
    NV_R(27, 0);
    NV_R(28, 0);
    NV_R(31, 0x80990000u);
    int skip_28 = 0;
    for (;;) {
        R(4) = R(28);
        R(3) = 274;
        BL(0x807CC8A8u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(28, R(3));
        if (CR_BIT(ctx, 2)) {
            skip_28 = 1;
            break;
        }
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC8C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 28836;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC8D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if ((!CR_BIT(ctx, 2))) { GM_LOOP(); continue; }
        if (CMPS(R(27), 0) != 0) {
            LFS(1, R(27) + 172);
            LFS(0, R(28) + 172);
            cr_fcmp(ctx, 0, F(1), F(0));
            if ((!CR_BIT(ctx, 0))) { GM_LOOP(); continue; }
        }
        NV_R(27, R(28));
        GM_LOOP(); continue;
        break;
    }
    if (CMPS(R(27), 0) != 0) {
        R(4) = gm_u32(R(30) + 976);
        R(3) = BKP_DATA_4550;
        R(0) = gm_u32(R(3) + 1060);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 32;
            return;
        }
        R(12) = gm_u32(R(27) + 916);
        R(3) = R(27) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KSC_SID_FALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x807CC944u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = -1;
        gm_set_u32(R(30) + 976, R(0));
        R(11) = sp + 32;
        return;
    }
    R(4) = gm_u32(R(30) + 976);
    R(3) = BKP_DATA_4550;
    R(0) = gm_u32(R(3) + 1064);
    if (CMPS(R(4), R(0)) < 0) {
        R(11) = sp + 32;
        return;
    }
    R(3) = 257;
    R(4) = 0;
    BL(0x807CC974u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(12) = gm_u32(R(3) + 916);
    NV_R(31, R(3));
    NV_R(29, 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807CC990u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BKP_BSS_BF9C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CC9A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1912);
        if (CMPS(R(0), 1) < 0) {
            NV_R(29, 1);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(11) = sp + 32;
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    NV_R(29, 1);
    NV_R(28, 1);
    R(12) = gm_u32(R(12) + 40);
    NV_R(27, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CC9F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BKP_BSS_BFDC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CCA08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1912);
        if (CMPS(R(0), 4) < 0) {
            NV_R(27, 1);
        }
    }
    if (CMPS(R(27), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        NV_R(27, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CCA48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C11C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CCA60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1912);
            if (CMPS(R(0), 3) < 0) {
                NV_R(27, 1);
            }
        }
        if (CMPS(R(27), 0) == 0) {
            NV_R(28, 0);
        }
    }
    if (CMPS(R(28), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        NV_R(27, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CCAACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C15C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CCAC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1912);
            if (CMPS(R(0), 3) < 0) {
                NV_R(27, 1);
            }
        }
        if (CMPS(R(27), 0) == 0) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        NV_R(27, 1);
        NV_R(28, 1);
        R(12) = gm_u32(R(12) + 40);
        NV_R(29, 0);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CCB18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_BFDC;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CCB30u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1912);
            if (CMPS(R(0), 4) >= 0) {
                NV_R(29, 1);
            }
        }
        if (CMPS(R(29), 0) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            NV_R(29, 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CCB70u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKP_BSS_C11C;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CCB88u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 1912);
                if (CMPS(R(0), 3) >= 0) {
                    NV_R(29, 1);
                }
            }
            if (CMPS(R(29), 0) == 0) {
                NV_R(28, 0);
            }
        }
        if (CMPS(R(28), 0) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            NV_R(28, 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CCBD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKP_BSS_C15C;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CCBECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 1912);
                if (CMPS(R(0), 3) >= 0) {
                    NV_R(28, 1);
                }
            }
            if (CMPS(R(28), 0) == 0) {
                NV_R(27, 0);
            }
        }
        if (CMPS(R(27), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = BKP_BSS_BFDC;
            ctx->ctr = R(12);
            { ctx->lr = 0x807CCC3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = -1;
    R(0) = 1;
    gm_set_u32(R(30) + 976, R(3));
    gm_set_u32(R(30) + 992, R(0));
    R(11) = sp + 32;
}

/* 0x807CCE10: (empty; no StateID or vtable here refers to it) (by use) */
static void bkp_noop_cce10(GM_CTX) {
    return;
}

/* 0x807CCE20: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, demoControlAllPlayers__7WLClassFv, getPlayer__9daPyMng_cFi, clearFlag__10daPlBase_cFi, setAnimePlayWithAnimID__10daPlBase_cFi, setFlag__10daPlBase_cFi .. */
static void bkp_cce20(GM_CTX) {
    I2_FN(0x807CCE20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3));
    R(3) = 257;
    R(4) = 0;
    BL(0x807CCE44u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(0) = gm_u32(R(3) + 288);
    R(4) = 0x80430000u;
    R(0) = R(0) & 0xFFFFFFF7u;
    gm_set_u32(R(3) + 288, R(0));
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    BL(0x807CCE5Cu, hle_demoControlAllPlayers__7WLClassFv);
    R(3) = 0x80430000u;
    NV_R(30, 1);
    R(3) = gm_u32(R(3) - 24816);
    NV_R(28, 0);
    NV_R(29, 0x80430000u);
    gm_set_u32(R(3) + 348, R(30));
    for (;;) {
        R(0) = R(28) & 0xFFu;
        R(3) = gm_u8(R(29) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x807CCE90u, hle_getPlayer__9daPyMng_cFi);
            R(4) = 95;
            BL(0x807CCE98u, hle_clearFlag__10daPlBase_cFi);
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = BKP_DATA_4550;
    R(0) = gm_u8(R(3) + 1073);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80430000u;
        R(5) = 0;
        R(3) = 1;
        R(4) = gm_u8(R(4) - 25432);
        { uint32_t s_ = R(5) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = 1;
        }
        R(0) = 1;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) + 1;
        }
        R(0) = 2;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) + 1;
        }
        R(0) = 3;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) + 1;
        }
        if (CMPS(R(5), 1) > 0) {
            NV_R(28, 0);
            NV_R(29, 0x80430000u);
            NV_R(30, 1);
            for (;;) {
                R(0) = R(28) & 0xFFu;
                R(3) = gm_u8(R(29) - 25432);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
                R(0) = R(3) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(28);
                    BL(0x807CCF44u, hle_getPlayer__9daPyMng_cFi);
                    NV_R(27, R(3));
                    R(4) = 0;
                    BL(0x807CCF50u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                    R(3) = R(27);
                    R(4) = 36;
                    BL(0x807CCF5Cu, hle_setFlag__10daPlBase_cFi);
                }
                NV_R(28, R(28) + 1);
                if (CMPS(R(28), 4) >= 0) break;
                GM_LOOP();
            }
        }
    }
    R(3) = 0x80430000u;
    R(4) = 3;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x807CCF78u, sub_8019C390_8019C250);
    R(3) = -1;
    R(0) = 0;
    gm_set_u32(R(31) + 976, R(3));
    R(11) = sp + 32;
    gm_set_u32(R(31) + 992, R(0));
}

/* 0x807CCFA0: not read further (by use): calls bkp_c9790, bkp_c98f0, getPlayer__9daPyMng_cFi, clearFlag__10daPlBase_cFi, fn_8005CE50, fn_8006A730 ..; fields + 172, + 176, + 180, + 916, + 976, + 992 */
static void bkp_ccfa0(GM_CTX) {
    I2_FN(0x807CCFA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    R(4) = 0x80950000u;
    NV_R(30, R(4) + 17744);
    NV_R(26, R(3));
    R(4) = gm_u8(R(30) + 1188);
    NV_R(29, BKP_RO_6178);
    R(0) = (uint32_t)-(int32_t)R(4);
    R(0) = R(0) | R(4);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    BL(0x807CCFECu, hle_fn_2_5BFE0);
    R(3) = R(26);
    BL(0x807CCFF4u, hle_fn_2_5C140);
    R(0) = gm_u32(R(26) + 992);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80430000u;
        R(5) = 0;
        R(3) = 1;
        R(4) = gm_u8(R(4) - 25432);
        { uint32_t s_ = R(5) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = 1;
        }
        R(0) = 1;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) + 1;
        }
        R(0) = 2;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) + 1;
        }
        R(0) = 3;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) + 1;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
        R(3) = BKP_DATA_4550;
        R(4) = gm_u32(R(3) + 1076);
        if (CR_BIT(ctx, 1)) {
            R(4) = gm_u32(R(3) + 1080);
        }
        R(0) = gm_u32(R(26) + 976);
        if (CMPS(R(0), R(4)) == 0) {
            R(3) = BKP_DATA_4550;
            R(0) = gm_u8(R(3) + 1073);
            if (CMPS(R(0), 0) != 0) {
                NV_R(29, 0);
                NV_R(28, 0x80430000u);
                NV_R(27, 1);
                for (;;) {
                    R(0) = R(29) & 0xFFu;
                    R(3) = gm_u8(R(28) - 25432);
                    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(27) << s_; }
                    R(0) = R(3) & R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(29);
                        BL(0x807CD0BCu, hle_getPlayer__9daPyMng_cFi);
                        R(4) = 36;
                        BL(0x807CD0C4u, hle_clearFlag__10daPlBase_cFi);
                    }
                    NV_R(29, R(29) + 1);
                    if (CMPS(R(29), 4) >= 0) break;
                    GM_LOOP();
                }
            }
            R(3) = 0x80430000u;
            R(4) = 2;
            R(3) = gm_u32(R(3) - 25452);
            BL(0x807CD0E0u, hle_fn_8005CE50);
        }
        R(4) = gm_u32(R(26) + 976);
        R(3) = BKP_DATA_4550;
        R(0) = gm_u32(R(3) + 1084);
        if (CMPS(R(4), R(0)) < 0) {
            if (CMPS(R(31), 0) == 0) {
                R(11) = sp + 144;
                return;
            }
        }
        R(3) = 26;
        R(4) = 0;
        BL(0x807CD10Cu, fn_8006A730);
        R(3) = 258;
        R(4) = 0;
        BL(0x807CD118u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(4) = gm_u32(R(3) + 288);
        R(0) = 3;
        NV_R(27, R(3));
        R(4) = R(4) | 0x8u;
        gm_set_u32(R(3) + 288, R(4));
        gm_set_u32(R(3) + 896, R(0));
        R(3) = R(26);
        BL(0x807CD138u, hle_fn_2_5DB80);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(27) + 96);
            R(3) = R(27);
            R(12) = gm_u32(R(12) + 212);
            R(4) = BKP_BSS_C2EC;
            ctx->ctr = R(12);
            { ctx->lr = 0x807CD15Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = -1;
            R(0) = 2;
            gm_set_u32(R(26) + 976, R(3));
            gm_set_u32(R(26) + 992, R(0));
            R(11) = sp + 144;
            return;
        }
        R(3) = -1;
        R(0) = 1;
        gm_set_u32(R(26) + 976, R(3));
        gm_set_u32(R(26) + 992, R(0));
        R(11) = sp + 144;
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(3) = 258;
        R(4) = 0;
        BL(0x807CD198u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(0) = gm_u8(R(30) + 1088);
        NV_R(31, R(3));
        NV_R(25, 1);
        if (CMPS(R(0), 0) != 0) {
            LFS(31, R(29) + 0);
            NV_R(29, R(30));
            NV_R(24, 0);
            NV_R(28, 0x80430000u);
            NV_R(27, 1);
            for (;;) {
                R(0) = R(24) & 0xFFu;
                R(3) = gm_u8(R(28) - 25432);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(27) << s_; }
                R(0) = R(3) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(24);
                    BL(0x807CD1DCu, hle_getPlayer__9daPyMng_cFi);
                    LFS(2, R(29) + 1092);
                    cr_fcmp(ctx, 0, F(2), F(31));
                    if (CR_BIT(ctx, 0)) {
                        R(4) = 0;
                    } else {
                        R(4) = 1;
                    }
                    LFS(0, R(31) + 172);
                    LFS(1, R(3) + 172);
                    FS(0, F(2) + F(0));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, R(30) + 1108);
                        R(4) = sp + 12;
                        STFS(sp + 20, 0);
                        R(5) = sp + 20;
                        LFS(0, R(31) + 172);
                        FS(0, F(2) + F(0));
                        STFS(sp + 12, 0);
                        BL(0x807CD228u, hle_moveInDirection__10daPlBase_cFPfPf);
                        NV_R(25, 0);
                    } else {
                        R(0) = gm_u8(R(3) + 840);
                        if (CMPU(R(4), R(0)) != 0) {
                            BL(0x807CD240u, hle_justFaceSpecificDirection__10daPlBase_cFi);
                        }
                    }
                    NV_R(29, R(29) + 4);
                }
                NV_R(24, R(24) + 1);
                if (CMPS(R(24), 4) >= 0) break;
                GM_LOOP();
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
        R(3) = BKP_DATA_4550;
        R(3) = gm_u32(R(3) + 1112);
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 144;
            return;
        }
        R(0) = gm_u32(R(26) + 976);
        if (CMPS(R(0), R(3)) < 0) {
            R(11) = sp + 144;
            return;
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = BKP_BSS_C2EC;
        ctx->ctr = R(12);
        { ctx->lr = 0x807CD28Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0x80430000u;
        R(4) = 5;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x807CD29Cu, sub_8019C390_8019C250);
        R(3) = -1;
        R(0) = 2;
        gm_set_u32(R(26) + 976, R(3));
        gm_set_u32(R(26) + 992, R(0));
        R(11) = sp + 144;
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(3) = 258;
        R(4) = 0;
        BL(0x807CD2C4u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(28, R(3));
        R(3) = 257;
        R(4) = 0;
        BL(0x807CD2D4u, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(1, R(28) + 1912);
        NV_R(27, R(3));
        LFS(0, R(29) + 0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(2, R(30) + 1128);
            LFS(3, R(30) + 1124);
            R(3) = R(26) + 0x10000u;
            LFS(0, R(26) + AC_POS_Y);
            R(4) = BKP_DATA_44DC;
            LFS(1, R(26) + AC_POS_X);
            R(6) = sp + 84;
            FS(4, F(2) + F(0));
            LFS(0, R(29) + 36);
            FS(1, F(3) + F(1));
            STFS(sp + 92, 0);
            R(5) = 0;
            R(7) = 0;
            STFS(sp + 84, 1);
            R(8) = 0;
            STFS(sp + 88, 4);
            { uint32_t ea_ = R(3) - 25864; R(12) = ld32(base, ea_); R(3) = ea_; }
            STFS(sp + 40, 3);
            R(12) = gm_u32(R(12) + 160);
            STFS(sp + 44, 2);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CD344u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, R(30) + 1152);
            R(3) = R(26) + 0x10000u;
            LFS(1, R(30) + 1148);
            R(4) = sp + 72;
            LFS(2, R(30) + 1144);
            R(5) = 0;
            STFS(sp + 72, 2);
            R(6) = 3;
            STFS(sp + 76, 1);
            STFS(sp + 80, 0);
            { uint32_t ea_ = R(3) - 25864; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 116);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CD37Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(26) + 0x10000u;
            { uint32_t ea_ = R(3) - 25864; R(12) = ld32(base, ea_); R(3) = ea_; }
            LFS(1, R(30) + 1156);
            R(4) = 3;
            R(12) = gm_u32(R(12) + 44);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CD398u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = gm_u32(R(26) + 976);
        R(3) = BKP_DATA_4550;
        LFS(0, R(3) + 1120);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 96; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 100);
        if (CMPS(R(0), R(3)) == 0) {
            R(3) = 0x80430000u;
            R(4) = 5;
            R(3) = gm_u32(R(3) - 24568);
            R(5) = 1;
            R(6) = 0;
            BL(0x807CD3D4u, fn_800D8960);
            BL(0x807CD3D8u, getDispCenterY__8dGameComFv_800B30E0);
            FU(31) = FU(1);
            BL(0x807CD3E0u, fn_800B30C0);
            R(3) = 0x80430000u;
            STFS(sp + 32, 1);
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 24;
            STFS(sp + 36, 31);
            R(4) = sp + 32;
            BL(0x807CD3FCu, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
            R(3) = R(30);
            R(5) = sp + 24;
            R(4) = 1492;
            R(6) = 0;
            BL(0x807CD410u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        NV_R(30, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CD428u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C2EC;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CD440u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(28) + 1344);
            if (CMPS(R(0), 14) == 0) {
                NV_R(30, 1);
            }
        }
        if (CMPS(R(30), 0) == 0) {
            if (CMPS(R(31), 0) == 0) {
                R(11) = sp + 144;
                return;
            }
        }
        R(3) = 0x80430000u;
        R(4) = 1;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x807CD480u, fn_8019bd90__11SndSceneMgrFi_8019BC50);
        R(3) = R(26) + 0x10000u;
        LFS(0, R(29) + 0);
        STFS(R(3) - 25404, 0);
        NV_R(30, BKP_DATA_4550);
        R(3) = 257;
        R(0) = gm_u32(R(28) + 288);
        R(4) = 0;
        R(0) = R(0) & 0xFFFFFFF7u;
        gm_set_u32(R(28) + 288, R(0));
        LFS(4, R(30) + 1132);
        LFS(0, R(26) + AC_POS_X);
        LFS(2, R(30) + 1140);
        FS(6, F(0) + F(4));
        LFS(3, R(30) + 1136);
        LFS(1, R(26) + AC_POS_Z);
        LFS(0, R(26) + AC_POS_Y);
        FS(1, F(1) + F(2));
        LFS(7, R(30) + 1208);
        FS(5, F(0) + F(3));
        LFS(8, R(30) + 1220);
        LFS(9, R(30) + 1212);
        LFS(10, R(30) + 1216);
        STFS(sp + 60, 4);
        STFS(R(27) + 172, 6);
        STFS(R(27) + 176, 5);
        STFS(R(27) + 180, 1);
        LFS(0, R(26) + AC_POS_X);
        STFS(sp + 64, 3);
        FS(0, F(7) + F(0));
        STFS(sp + 68, 2);
        STFS(R(27) + 1880, 0);
        LFS(0, R(26) + AC_POS_X);
        STFS(sp + 48, 6);
        FS(0, F(8) + F(0));
        STFS(sp + 52, 5);
        STFS(R(27) + 1884, 0);
        LFS(0, R(26) + AC_POS_Y);
        STFS(sp + 56, 1);
        FS(0, F(3) + F(0));
        STFS(R(27) + 1892, 0);
        LFS(0, R(26) + AC_POS_Y);
        FS(0, F(9) + F(0));
        STFS(R(27) + 1896, 0);
        LFS(0, R(26) + AC_POS_X);
        FS(0, F(10) + F(0));
        STFS(R(27) + 1888, 0);
        BL(0x807CD540u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(12) = gm_u32(R(3) + 96);
        NV_R(24, R(3));
        R(12) = gm_u32(R(12) + 212);
        R(4) = BKP_BSS_C01C;
        ctx->ctr = R(12);
        { ctx->lr = 0x807CD55Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(24) + 288);
        R(3) = R(26) + 0x10000u;
        R(0) = 2;
        R(4) = R(4) | 0x8u;
        gm_set_u32(R(24) + 288, R(4));
        R(3) = R(3) - 25568;
        gm_set_u32(R(24) + 896, R(0));
        BL(0x807CD57Cu, hle_fn_800E7E20);
        R(3) = R(26) + 0x10000u;
        LFS(0, R(29) + 56);
        STFS(R(3) - 25556, 1);
        STFS(R(3) - 25552, 0);
        R(3) = R(3) - 25568;
        BL(0x807CD594u, hle_fn_800E7EE0);
        R(3) = R(26) + 0x10000u;
        LFS(0, R(29) + 60);
        LFS(2, R(3) - 25552);
        STFS(R(3) - 25548, 1);
        R(3) = R(3) - 25568;
        FS(30, F(0) * F(2));
        BL(0x807CD5B0u, hle_fn_800E7E30);
        FU(31) = FU(1);
        R(3) = R(26) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CD5C0u, hle_fn_800E7EE0);
        FS(0, F(1) + F(31));
        R(3) = R(26) + 0x10000u;
        FS(0, F(0) - F(30));
        STFS(R(3) - 25544, 0);
        R(3) = R(3) - 25568;
        BL(0x807CD5D8u, hle_fn_800E80D0);
        R(5) = R(26) + 0x10000u;
        LFS(2, R(26) + AC_POS_Y);
        STFS(R(5) - 25532, 1);
        R(3) = 0x80430000u;
        R(4) = 1;
        LFS(0, R(30) + 1168);
        FS(0, F(2) + F(0));
        STFS(R(5) - 25528, 0);
        R(3) = gm_u32(R(3) - 25452);
        BL(0x807CD600u, hle_releaseDemoMode__13daPyDemoMng_cFi);
        R(3) = 0x80430000u;
        R(5) = 0;
        R(4) = gm_u32(STAGETIMER_P);
        R(3) = -1;
        R(0) = 6;
        gm_set_u8(R(4) + 12, (uint8_t)R(5));
        gm_set_u32(R(26) + 976, R(3));
        gm_set_u32(R(26) + 992, R(0));
        R(11) = sp + 144;
        return;
    }
    if (CMPS(R(0), 6) != 0) {
        R(11) = sp + 144;
        return;
    }
    R(3) = gm_u32(R(26) + 976);
    R(0) = gm_u32(R(30) + 1160);
    if (CMPS(R(3), R(0)) == 0) {
        R(3) = 258;
        R(4) = 0;
        BL(0x807CD648u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(12) = gm_u32(R(3) + 96);
        R(4) = BKP_BSS_C32C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CD660u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = gm_u32(R(26) + 976);
    R(3) = BKP_DATA_4550;
    R(0) = gm_u32(R(3) + 1164);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 33;
        R(4) = 0;
        BL(0x807CD684u, hle_search__7fBase_cF6ActorsP7fBase_c);
        BL(0x807CD688u, hle_Delete__7fBase_cFv);
    }
    R(0) = 60;
    gm_set_u32(sp + 16, R(0));
    R(3) = sp + 8;
    R(0) = gm_u32(R(26) + 976);
    R(4) = BKP_DATA_44D8;
    gm_set_u32(sp + 8, R(0));
    R(5) = sp + 16;
    BL(0x807CD6ACu, hle_fn_2_60090);
    R(3) = R(26) + 0x10000u;
    FU(30) = FU(1);
    R(4) = R(3);
    R(4) = R(4) - 25552;
    R(3) = R(3) - 25556;
    BL(0x807CD6C4u, hle_fn_2_5C0F0);
    R(3) = R(26) + 0x10000u;
    R(3) = R(3) - 25568;
    BL(0x807CD6D0u, hle_fn_800E7DE0);
    R(3) = R(26) + 0x10000u;
    FU(1) = FU(30);
    R(4) = R(3);
    R(3) = R(3) - 25548;
    R(4) = R(4) - 25544;
    BL(0x807CD6E8u, hle_fn_2_5C0F0);
    R(3) = R(26) + 0x10000u;
    R(3) = R(3) - 25568;
    BL(0x807CD6F4u, hle_fn_800E7ED0);
    R(3) = R(26) + 0x10000u;
    FU(1) = FU(30);
    R(4) = R(3);
    R(3) = R(3) - 25532;
    R(4) = R(4) - 25528;
    BL(0x807CD70Cu, hle_fn_2_5C0F0);
    R(3) = R(26) + 0x10000u;
    R(3) = R(3) - 25568;
    BL(0x807CD718u, hle_fn_800E80C0);
    R(7) = gm_u32(R(26) + 976);
    R(3) = 257;
    R(0) = gm_u32(sp + 16);
    R(4) = 0;
    { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(6) = (v_ >> 31); }
    R(5) = rotl32(R(0), 1) & 0x1u;
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(7)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    { uint64_t t_ = (uint64_t)(R(6)) + (R(5)) + ctx->xer_ca; R(24) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    BL(0x807CD73Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
    NV_R(27, R(3));
    int skip_29 = 0;
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        NV_R(28, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CD75Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C01C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CD774u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(27) + 1912);
            if (CMPS(R(0), 1) < 0) {
                NV_R(28, 1);
            }
        }
        if (CMPS(R(28), 0) == 0) skip_29 = 1;
    }
    if (!skip_29) {
        if (CMPS(R(31), 0) == 0) {
            R(11) = sp + 144;
            return;
        }
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24568);
    BL(0x807CD7B0u, fn_800D8A80);
    R(3) = R(26) + 0x10000u;
    LFS(1, R(3) - 25552);
    R(3) = R(3) - 25568;
    BL(0x807CD7C0u, hle_fn_800E7DE0);
    R(3) = R(26) + 0x10000u;
    LFS(1, R(3) - 25544);
    R(3) = R(3) - 25568;
    BL(0x807CD7D0u, hle_fn_800E7ED0);
    R(3) = R(26) + 0x10000u;
    LFS(1, R(3) - 25528);
    R(3) = R(3) - 25568;
    BL(0x807CD7E0u, hle_fn_800E80C0);
    if (CMPS(R(31), 0) != 0) {
        R(3) = 258;
        R(4) = 0;
        BL(0x807CD7F4u, hle_search__7fBase_cF6ActorsP7fBase_c);
        BL(0x807CD7F8u, hle_Delete__7fBase_cFv);
    }
    R(12) = gm_u32(R(26) + 916);
    R(3) = R(26) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = BKP_SID_ESCAPE;
    ctx->ctr = R(12);
    { ctx->lr = 0x807CD814u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 144;
}

/* 0x807CD840: (value*, lo*, hi*): where *value lies between *lo and *hi, as a float clamped to
   0 .. 1 (by use; also called by OBJ_ROY, OBJ_WENDY, OBJ_KAMECK - their timers) */
static void bkp_cd840(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions, which
                                    leave r1 alone: gm_prologue.c has no entry size for it, so GM_FN(0x807CD840) made
                                    none and the locals at sp + 8 .. landed in the caller's frame) */
    gptr sp = gm_frame_sp;
    R(5) = gm_u32(R(5) + 0);
    R(0) = 0x43300000u;
    R(4) = gm_u32(R(4) + 0);
    gm_set_u32(sp + 8, R(0));
    cr_cmp_s(ctx, 1, (int32_t)R(4), (int32_t)R(5));
    gm_set_u32(sp + 16, R(0));
    if (CR_BIT(ctx, 6)) {
        R(3) = 0x80930000u;
        LFS(1, F_0_6178);
        return;
    }
    if (CR_BIT(ctx, 4)) {
        R(0) = gm_u32(R(3) + 0);
        if (CMPS(R(0), R(4)) > 0) {
            if (!CR_BIT(ctx, 6)) {
                if (CMPS(R(0), R(5)) >= 0) {
                    R(3) = 0x80930000u;
                    LFS(1, F_1_6184);
                    return;
                }
                R(3) = R(0) - R(4);
                R(0) = R(5) - R(4);
                R(3) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(3));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                R(3) = 0x80930000u;
                { uint32_t ea_ = (R(3) + 24968); FU(2) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(0) - F(2));
                FS(1, F(1) / F(0));
                return;
            }
        }
        R(3) = 0x80930000u;
        LFS(1, F_0_6178);
        return;
    }
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), R(4)) < 0) {
        if (!CR_BIT(ctx, 6)) {
            if (CMPS(R(0), R(5)) <= 0) {
                R(3) = 0x80930000u;
                LFS(1, F_1_6184);
                return;
            }
            R(3) = R(0) - R(4);
            R(0) = R(5) - R(4);
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(3));
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            R(3) = 0x80930000u;
            { uint32_t ea_ = (R(3) + 24968); FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(0) - F(2));
            FS(1, F(1) / F(0));
            return;
        }
    }
    R(3) = 0x80930000u;
    LFS(1, F_0_6178);
}

/* 0x807CD950: (empty; no StateID or vtable here refers to it) (by use) */
static void bkp_noop_cd950(GM_CTX) {
    return;
}

/* 0x807CD960: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, releaseDemoMode__13daPyDemoMng_cFi */
static void bkp_cd960(GM_CTX) {
    I2_FN(0x807CD960u);
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 257;
    BL(0x807CD984u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 712);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CD994u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(31, 0);
    R(5) = gm_u32(ENEMYMNG_P);
    R(3) = 0x80430000u;
    R(4) = 1;
    gm_set_u32(R(5) + 348, R(31));
    R(3) = gm_u32(R(3) - 25452);
    BL(0x807CD9B4u, hle_releaseDemoMode__13daPyDemoMng_cFi);
    R(0) = -1;
    gm_set_u32(R(30) + 976, R(0));
    gm_set_u32(R(30) + 992, R(31));
}

/* 0x807CD9E0: not read further (by use): calls bkp_c9790, bkp_c98f0, search__7fBase_cF6ActorsP7fBase_c, hle_fn_800E7F80, hle_fn_800E7E50, hle_fn_800E7EE0 ..; fields + 172, + 176, + 916, + 992 */
static void bkp_cd9e0(GM_CTX) {
    I2_FN(0x807CD9E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(31, BKP_DATA_4550);
    R(4) = gm_u8(R(31) + 1268);
    NV_R(29, R(3));
    NV_R(26, BKP_PROFILE);
    NV_R(30, BKP_RO_6178);
    R(0) = (uint32_t)-(int32_t)R(4);
    R(0) = R(0) | R(4);
    NV_R(28, rotl32(R(0), 1) & 0x1u);
    BL(0x807CDA54u, hle_fn_2_5BFE0);
    R(3) = R(29);
    BL(0x807CDA5Cu, hle_fn_2_5C140);
    R(0) = gm_u32(R(29) + 992);
    if (CMPS(R(0), 0) == 0) {
        LFS(27, R(30) + 0);
        R(3) = 257;
        R(4) = 0;
        BL(0x807CDA78u, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(1, R(3) + 172);
        LFS(0, R(31) + 1232);
        FS(28, F(1) + F(0));
        cr_fcmp(ctx, 0, F(27), F(28));
        if (!CR_BIT(ctx, 0)) {
            FU(28) = FU(27);
        }
        R(3) = R(29) + 0x10000u;
        R(4) = BKP_DATA_4550;
        LFS(27, R(4) + 1180);
        R(3) = R(3) - 25568;
        LFS(29, R(4) + 1224);
        BL(0x807CDAB0u, hle_fn_800E7F80);
        cr_fcmp(ctx, 0, F(1), F(28));
        if (!CR_BIT(ctx, 0)) {
            FU(28) = FU(1);
        }
        FU(2) = FU(29);
        R(3) = R(29) + 0x10000u;
        FS(1, F(28) + F(27));
        R(3) = R(3) - 25568;
        BL(0x807CDAD4u, hle_fn_800E7E50);
        R(3) = R(29) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CDAE0u, hle_fn_800E7F80);
        FS(28, F(27) + F(1));
        R(3) = R(29) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CDAF0u, hle_fn_800E7EE0);
        if (!wm_fge(GM_PASS, 1, 28)) {
            R(11) = sp + 144;
            return;
        }
        R(3) = R(29) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CDB08u, hle_fn_800E7F20);
        FU(1) = FU(27);
        R(3) = R(29) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CDB18u, hle_fn_800E8010);
        R(0) = 1;
        gm_set_u32(R(29) + 992, R(0));
        R(11) = sp + 144;
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        LFS(27, R(30) + 0);
        R(3) = 257;
        R(4) = 0;
        BL(0x807CDB3Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(1, R(3) + 172);
        LFS(0, R(31) + 1232);
        FS(28, F(1) + F(0));
        cr_fcmp(ctx, 0, F(27), F(28));
        if (!CR_BIT(ctx, 0)) {
            FU(28) = FU(27);
        }
        R(3) = R(29) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CDB64u, hle_fn_800E7F80);
        cr_fcmp(ctx, 0, F(1), F(28));
        if (!CR_BIT(ctx, 0)) {
            FU(28) = FU(1);
        }
        FU(1) = FU(28);
        R(3) = R(29) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CDB84u, hle_fn_800E7ED0);
        R(3) = 484;
        R(4) = 0;
        BL(0x807CDB90u, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(1, R(29) + AC_POS_X);
        R(4) = BKP_DATA_4550;
        NV_R(31, R(3));
        LFS(0, R(4) + 1196);
        NV_R(25, 0);
        NV_R(27, 0x80430000u);
        NV_R(26, 1);
        FS(26, F(1) + F(0));
        for (;;) {
            R(0) = R(25) & 0xFFu;
            R(3) = gm_u8(R(27) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(26) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(25);
                BL(0x807CDBD0u, hle_getPlayer__9daPyMng_cFi);
                LFS(0, R(3) + 172);
                if (wm_fge(GM_PASS, 0, 26)) {
                    if (CMPS(R(31), 0) == 0) break;
                    R(12) = gm_u32(R(31) + 916);
                    R(3) = R(31) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807CDBFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    NV_R(26, 0x809A0000u);
                    R(4) = R(26) - 18224;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807CDC14u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) break;
                    R(12) = gm_u32(R(31) + 916);
                    R(3) = R(31) + 916;
                    R(4) = R(26) - 18224;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807CDC3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    break;
                }
            }
            NV_R(25, R(25) + 1);
            if (CMPS(R(25), 4) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(28), 0) != 0) {
            LFS(28, R(30) + 64);
            NV_R(25, 0);
            LFS(29, R(30) + 68);
            NV_R(26, 0x80430000u);
            LFS(31, R(30) + 72);
            NV_R(27, 1);
            for (;;) {
                R(0) = R(25) & 0xFFu;
                R(3) = gm_u8(R(26) - 25432);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(27) << s_; }
                R(0) = R(3) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(25);
                    BL(0x807CDC88u, hle_getPlayer__9daPyMng_cFi);
                    LFS(1, R(29) + AC_POS_Y);
                    FS(0, F(26) - F(29));
                    LFS(27, R(3) + 180);
                    NV_R(28, R(3));
                    FS(30, F(28) + F(1));
                    LFS(1, R(30) + 12);
                    STFS(sp + 20, 0);
                    R(4) = sp + 20;
                    R(3) = R(3) + 172;
                    BL(0x807CDCB0u, hle_fn_2_60CE0);
                    R(3) = R(29) + 0x10000u;
                    STFS(sp + 88, 1);
                    R(3) = R(3) - 25568;
                    STFS(sp + 92, 30);
                    STFS(sp + 96, 27);
                    BL(0x807CDCC8u, hle_fn_800E7E30);
                    FU(30) = FU(1);
                    R(3) = R(29) + 0x10000u;
                    R(3) = R(3) - 25568;
                    BL(0x807CDCD8u, hle_fn_800E7E40);
                    FS(1, F(1) + F(30));
                    LFS(0, sp + 88);
                    FS(1, F(1) - F(29));
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (CR_BIT(ctx, 0)) {
                        LFS(0, R(28) + 172);
                        FS(0, F(31) + F(0));
                        STFS(sp + 88, 0);
                    }
                    LFS(0, sp + 88);
                    STFS(R(28) + 172, 0);
                    LFS(0, sp + 92);
                    STFS(R(28) + 176, 0);
                    LFS(0, sp + 96);
                    STFS(R(28) + 180, 0);
                }
                NV_R(25, R(25) + 1);
                if (CMPS(R(25), 4) >= 0) break;
                GM_LOOP();
            }
        }
        if (CMPS(R(31), 0) == 0) {
            R(11) = sp + 144;
            return;
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CDD38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_B8D0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CDD50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 144;
            return;
        }
        R(3) = 257;
        R(4) = 0;
        BL(0x807CDD6Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        BL(0x807CDD70u, hle_fn_4_23CB0);
        R(4) = R(29) + 0x10000u;
        R(5) = 1;
        R(3) = -1;
        R(0) = 2;
        gm_set_u8(R(4) - 25372, (uint8_t)R(5));
        gm_set_u32(R(29) + 976, R(3));
        gm_set_u32(R(29) + 992, R(0));
        R(11) = sp + 144;
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(4) = gm_u32(R(31) + 988);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 104, R(0));
        R(3) = R(29) + 0x10000u;
        R(0) = R(4) ^ 0x80000000u;
        { uint32_t ea_ = (R(30) + 16); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 108, R(0));
        R(4) = R(26) + 56;
        LFS(0, R(30) + 12);
        R(3) = R(3) - 25404;
        { uint32_t ea_ = sp + 104; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(1, F(0) / F(1));
        BL(0x807CDDD0u, hle_fn_2_60CE0);
        R(4) = R(29) + 0x10000u;
        R(3) = R(26) + 60;
        STFS(R(4) - 25404, 1);
        F(1) = frsp(F(1));
        R(4) = R(26) + 62;
        BL(0x807CDDE8u, hle_fn_2_5E340);
        R(4) = 0x80430000u;
        R(0) = R(3);
        R(3) = gm_u32(SNDSCENEMGR_P);
        R(4) = (int16_t)R(0);
        BL(0x807CDDFCu, fn_8019C510);
        LFS(26, R(30) + 0);
        R(3) = 257;
        R(4) = 0;
        BL(0x807CDE0Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(1, R(3) + 172);
        LFS(0, R(31) + 1232);
        FS(27, F(1) + F(0));
        cr_fcmp(ctx, 0, F(26), F(27));
        if (!CR_BIT(ctx, 0)) {
            FU(27) = FU(26);
        }
        R(3) = 484;
        R(4) = 0;
        BL(0x807CDE34u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(26, R(3));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(3) + 172);
            NV_R(28, BKP_DATA_4550);
            R(3) = R(29) + 0x10000u;
            LFS(0, R(28) + 1240);
            R(3) = R(3) - 25568;
            FS(0, F(1) + F(0));
            STFS(sp + 36, 0);
            BL(0x807CDE64u, hle_fn_800E7EE0);
            STFS(sp + 16, 1);
            R(3) = sp + 16;
            LFS(1, R(28) + 1224);
            R(4) = sp + 36;
            BL(0x807CDE78u, hle_fn_2_60CE0);
            F(0) = frsp(F(1));
            STFS(sp + 36, 1);
            cr_fcmp(ctx, 0, F(27), F(0));
            if (!CR_BIT(ctx, 0)) {
                FU(0) = FU(27);
            }
            FU(27) = FU(0);
        }
        R(3) = R(29) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CDEA0u, hle_fn_800E7F80);
        cr_fcmp(ctx, 0, F(1), F(27));
        if (!CR_BIT(ctx, 0)) {
            FU(27) = FU(1);
        }
        FU(1) = FU(27);
        R(3) = R(29) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CDEC0u, hle_fn_800E7ED0);
        R(3) = R(29) + 0x10000u;
        R(4) = BKP_DATA_4550;
        LFS(1, R(4) + 1264);
        R(3) = R(3) - 25568;
        LFS(2, R(4) + 1224);
        BL(0x807CDEDCu, hle_fn_800E7F90);
        LFS(26, R(30) + 0);
        NV_R(25, 0);
        NV_R(27, 0);
        NV_R(31, 0x80430000u);
        FU(27) = FU(26);
        NV_R(28, 1);
        for (;;) {
            R(0) = R(27) & 0xFFu;
            R(3) = gm_u8(R(31) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(28) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(27);
                BL(0x807CDF10u, hle_getPlayer__9daPyMng_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                NV_R(24, R(3));
                if (!CR_BIT(ctx, 1)) {
                    R(4) = R(24);
                    R(3) = sp + 76;
                    BL(0x807CDF28u, hle_Actor_GetVec3WithValuesAdded);
                    LFS(27, sp + 80);
                    R(4) = R(24);
                    R(3) = sp + 64;
                    BL(0x807CDF38u, hle_Actor_GetVec3WithValuesAdded);
                    LFS(26, sp + 68);
                } else {
                    R(4) = R(24);
                    R(3) = sp + 52;
                    BL(0x807CDF4Cu, hle_Actor_GetVec3WithValuesAdded);
                    LFS(0, sp + 56);
                    cr_fcmp(ctx, 0, F(26), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        FU(0) = FU(26);
                    }
                    FU(26) = FU(0);
                    R(4) = R(24);
                    R(3) = sp + 40;
                    BL(0x807CDF70u, hle_Actor_GetVec3WithValuesAdded);
                    LFS(0, sp + 44);
                    cr_fcmp(ctx, 0, F(27), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        FU(0) = FU(27);
                    }
                    FU(27) = FU(0);
                }
                NV_R(25, R(25) + 1);
            }
            NV_R(27, R(27) + 1);
            if (CMPS(R(27), 4) >= 0) break;
            GM_LOOP();
        }
        LFS(2, R(29) + AC_POS_Y);
        R(3) = BKP_DATA_4550;
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        LFS(0, R(3) + 1192);
        LFS(1, R(3) + 1168);
        FS(28, F(2) + F(0));
        FS(0, F(2) + F(1));
        STFS(sp + 28, 28);
        STFS(sp + 32, 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(26) + 176);
            LFS(0, R(3) + 1244);
            FS(28, F(1) + F(0));
        }
        FU(29) = FU(28);
        if (CMPS(R(25), 0) > 0) {
            FS(1, F(26) + F(27));
            R(3) = BKP_DATA_4550;
            LFS(0, R(30) + 4);
            LFS(2, R(3) + 1200);
            FS(0, F(0) * F(1));
            FS(1, F(27) + F(2));
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 1)) {
                FU(1) = FU(0);
            }
            R(3) = BKP_DATA_4550;
            LFS(0, R(3) + 1248);
            FS(29, F(1) + F(0));
        }
        cr_fcmp(ctx, 0, F(29), F(28));
        int skip_30 = 0;
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29) + 0x10000u;
            R(0) = gm_u8(R(3) - 25372);
            if (CMPS(R(0), 0) != 0) {
                FU(1) = FU(28);
                R(4) = BKP_DATA_4550;
                R(3) = R(3) - 25568;
                LFS(2, R(4) + 1204);
                BL(0x807CE048u, hle_fn_800E8030);
                skip_30 = 1;
            }
        }
        if (!skip_30) {
            R(3) = R(29) + 0x10000u;
            R(0) = 0;
            gm_set_u8(R(3) - 25372, (uint8_t)R(0));
            R(3) = R(3) - 25568;
            BL(0x807CE060u, hle_fn_800E80D0);
            cr_fcmp(ctx, 0, F(29), F(1));
            LFS(27, sp + 28);
            if (CR_BIT(ctx, 1)) {
                FU(27) = FU(1);
            } else {
                cr_fcmp(ctx, 0, F(29), F(27));
                if (!CR_BIT(ctx, 0)) {
                    FU(27) = FU(29);
                }
            }
            R(3) = R(29) + 0x10000u;
            R(3) = R(3) - 25568;
            BL(0x807CE090u, hle_fn_800E80D0);
            cr_fcmp(ctx, 0, F(1), F(28));
            if (!CR_BIT(ctx, 1)) {
                FU(28) = FU(1);
            }
            FS(0, F(28) - F(27));
            R(3) = BKP_DATA_4550;
            LFS(1, R(3) + 1260);
            LFS(2, R(3) + 1256);
            FS(0, F(1) * F(0));
            LFS(1, R(3) + 1252);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (!CR_BIT(ctx, 1)) {
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 0)) {
                    FU(1) = FU(0);
                }
                FU(2) = FU(1);
            }
            FU(1) = FU(27);
            R(3) = R(29) + 0x10000u;
            R(3) = R(3) - 25568;
            BL(0x807CE0ECu, hle_fn_800E8030);
        }
        R(3) = R(29) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CE0F8u, hle_fn_800E80D0);
        STFS(sp + 12, 1);
        R(3) = sp + 12;
        R(4) = sp + 32;
        R(5) = sp + 28;
        BL(0x807CE10Cu, hle_fn_2_5E3C0);
        R(3) = R(29) + 0x10000u;
        STFS(R(3) - 25400, 1);
        R(3) = R(3) - 25568;
        BL(0x807CE11Cu, hle_fn_800E80D0);
        LFS(0, sp + 28);
        if (!wm_fle(GM_PASS, 1, 0)) {
            R(11) = sp + 144;
            return;
        }
        R(3) = R(29) + 0x10000u;
        LFS(0, R(30) + 12);
        STFS(R(3) - 25400, 0);
        R(3) = R(3) - 25568;
        LFS(1, sp + 28);
        BL(0x807CE144u, hle_fn_800E80C0);
        R(3) = -1;
        R(0) = 3;
        gm_set_u32(R(29) + 976, R(3));
        gm_set_u32(R(29) + 992, R(0));
        R(11) = sp + 144;
        return;
    }
    if (CMPS(R(0), 3) != 0) {
        R(11) = sp + 144;
        return;
    }
    R(4) = gm_u32(R(31) + 988);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 104, R(0));
    R(3) = R(29) + 0x10000u;
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(30) + 16); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 108, R(0));
    R(4) = R(26) + 64;
    LFS(0, R(30) + 12);
    R(3) = R(3) - 25404;
    { uint32_t ea_ = sp + 104; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(1, F(0) / F(1));
    BL(0x807CE198u, hle_fn_2_60CE0);
    R(4) = R(29) + 0x10000u;
    R(3) = R(26) + 68;
    STFS(R(4) - 25404, 1);
    F(1) = frsp(F(1));
    R(4) = R(26) + 70;
    BL(0x807CE1B0u, hle_fn_2_5E340);
    R(4) = 0x80430000u;
    R(0) = R(3);
    R(3) = gm_u32(SNDSCENEMGR_P);
    R(4) = (int16_t)R(0);
    BL(0x807CE1C4u, fn_8019C510);
    LFS(26, R(30) + 0);
    R(3) = 257;
    R(4) = 0;
    BL(0x807CE1D4u, hle_search__7fBase_cF6ActorsP7fBase_c);
    LFS(1, R(3) + 172);
    LFS(0, R(31) + 1232);
    FS(27, F(1) + F(0));
    cr_fcmp(ctx, 0, F(26), F(27));
    if (!CR_BIT(ctx, 0)) {
        FU(27) = FU(26);
    }
    R(3) = 484;
    R(4) = 0;
    BL(0x807CE1FCu, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(3) + 172);
        NV_R(28, BKP_DATA_4550);
        R(3) = R(29) + 0x10000u;
        LFS(0, R(28) + 1240);
        R(3) = R(3) - 25568;
        FS(0, F(1) + F(0));
        STFS(sp + 24, 0);
        BL(0x807CE228u, hle_fn_800E7EE0);
        STFS(sp + 8, 1);
        R(3) = sp + 8;
        LFS(1, R(28) + 1224);
        R(4) = sp + 24;
        BL(0x807CE23Cu, hle_fn_2_60CE0);
        F(0) = frsp(F(1));
        STFS(sp + 24, 1);
        cr_fcmp(ctx, 0, F(27), F(0));
        if (!CR_BIT(ctx, 0)) {
            FU(0) = FU(27);
        }
        FU(27) = FU(0);
    }
    R(3) = R(29) + 0x10000u;
    R(3) = R(3) - 25568;
    BL(0x807CE264u, hle_fn_800E7E30);
    LFS(0, R(29) + AC_POS_X);
    R(3) = R(29) + 0x10000u;
    R(4) = BKP_DATA_4550;
    FS(1, F(0) - F(1));
    LFS(0, R(4) + 1236);
    R(3) = R(3) - 25568;
    FS(26, F(0) + F(1));
    BL(0x807CE288u, hle_fn_800E7F80);
    cr_fcmp(ctx, 0, F(1), F(27));
    if (!CR_BIT(ctx, 0)) {
        FU(27) = FU(1);
    }
    cr_fcmp(ctx, 0, F(27), F(26));
    if (!CR_BIT(ctx, 1)) {
        FU(26) = FU(27);
    }
    FU(1) = FU(26);
    R(3) = R(29) + 0x10000u;
    R(3) = R(3) - 25568;
    BL(0x807CE2B8u, hle_fn_800E7ED0);
    LFS(1, R(29) + AC_POS_X);
    R(3) = BKP_DATA_4550;
    NV_R(24, 0);
    LFS(0, R(3) + 1228);
    NV_R(28, 0x80430000u);
    LFS(26, R(3) + 1224);
    NV_R(31, 1);
    FS(28, F(1) + F(0));
    LFS(27, R(3) + 1180);
    for (;;) {
        R(0) = R(24) & 0xFFu;
        R(3) = gm_u8(R(28) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(24);
            BL(0x807CE2FCu, hle_getPlayer__9daPyMng_cFi);
            LFS(0, R(3) + 172);
            cr_fcmp(ctx, 0, F(0), F(28));
            if (CR_BIT(ctx, 1)) {
                LFS(27, R(30) + 0);
                break;
            }
        }
        NV_R(24, R(24) + 1);
        if (CMPS(R(24), 4) >= 0) break;
        GM_LOOP();
    }
    FU(1) = FU(27);
    R(3) = R(29) + 0x10000u;
    FU(2) = FU(26);
    R(3) = R(3) - 25568;
    BL(0x807CE330u, hle_fn_800E7F90);
    R(3) = 76;
    R(4) = 0;
    BL(0x807CE33Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, R(3));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 144;
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CE358u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BKP_BSS_5E08;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807CE370u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(26) + 916);
        R(3) = R(26) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CE394u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_5E48;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CE3ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(26) + 1074);
            R(3) = 0;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int skip_31 = 0;
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(26) + 912);
                if (CMPS(R(0), 0) == 0) skip_31 = 1;
            }
            if (!skip_31) {
                R(3) = 1;
            }
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 144;
                return;
            }
        }
    }
    NV_R(26, gm_u8(R(26) + 2216));
    NV_R(26, (int8_t)R(26));
    if (CMPU(R(26), 0x3u) <= 0) {
        R(3) = R(26);
        BL(0x807CE3FCu, hle_getPlayer__9daPyMng_cFi);
        NV_R(24, R(3));
        BL(0x807CE404u, hle_fn_80051E70);
        R(3) = R(24);
        R(4) = 115;
        BL(0x807CE410u, hle_setFlag__10daPlBase_cFi);
        R(3) = 0x80430000u;
        R(4) = R(26);
        R(3) = gm_u32(R(3) - 24656);
        BL(0x807CE420u, hle_fn_800CEA20);
    }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = BKP_SID_END;
    ctx->ctr = R(12);
    { ctx->lr = 0x807CE43Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 144;
}

/* 0x807CE490: not read further (by use): no calls; fields + 0 */
static void bkp_ce490(GM_CTX) {
    LFS(2, R(3) + 0);
    LFS(0, R(4) + 0);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 2)) {
        FU(1) = FU(0);
        return;
    }
    R(5) = 0x80930000u;
    LFS(0, F_0_6178);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    LFS(0, R(3) + 0);
    LFS(2, R(4) + 0);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 0)) {
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            FS(0, F(0) + F(1));
            if (wm_fge(GM_PASS, 0, 2)) {
                FU(1) = FU(2);
                return;
            }
        }
        LFS(0, R(3) + 0);
        FS(1, F(0) + F(1));
        return;
    }
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        FS(0, F(0) - F(1));
        if (wm_fle(GM_PASS, 0, 2)) {
            FU(1) = FU(2);
            return;
        }
    }
    LFS(0, R(3) + 0);
    FS(1, F(0) - F(1));
}

/* 0x807CE530: (empty; no StateID or vtable here refers to it) (by use) */
static void bkp_noop_ce530(GM_CTX) {
    return;
}

/* 0x807CE540: not read further (by use): calls fn_800D8960, allEnemyDeath__11dActorMng_cFi, searchByBaseType__7fBase_cFiP7fBase_c, search__7fBase_cF6ActorsP7fBase_c, fn_4_23CC0_80B40710, fn_8019be60__11SndSceneMgrFi .. */
static void bkp_ce540(GM_CTX) {
    I2_FN(0x807CE540u);
    R(4) = 0x80430000u;
    R(5) = 3;
    R(6) = 0;
    NV_R(31, R(3));
    R(3) = gm_u32(QUAKE_P);
    R(4) = 3;
    BL(0x807CE578u, fn_800D8960);
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 25280);
    BL(0x807CE588u, allEnemyDeath__11dActorMng_cFi_80066A40);
    R(3) = 2;
    R(4) = 0;
    BL(0x807CE594u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
    NV_R(28, R(3));
    NV_R(29, 0x809A0000u);
    NV_R(30, 0x809A0000u);
    for (;;) {
        if (CMPS(R(28), 0) == 0) break;
        GM_LOOP();
        R(0) = ld16(base, (R(28) + 8));
        cr_cmp_u(ctx, 0, R(0), 0x1C9u);
        int skip_32 = 0;
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + 916);
            R(3) = R(28) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CE5C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(29) - 18416;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807CE5D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                skip_32 = 1;
            }
            if (!skip_32) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                R(4) = R(29) - 18416;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CE600u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_32 = 1;
            }
        }
        if (!skip_32) {
            if (CMPU(R(0), 0x1B0u) == 0) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CE620u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(30) - 18888;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CE634u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(28) + 916);
                    R(3) = R(28) + 916;
                    R(4) = R(30) - 18888;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807CE65Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        R(4) = R(28);
        R(3) = 2;
        BL(0x807CE668u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
        NV_R(28, R(3));
    }
    R(3) = 257;
    R(4) = 0;
    BL(0x807CE680u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(28, R(3));
    BL(0x807CE688u, hle_fn_4_23CC0);
    R(3) = 0x80430000u;
    NV_R(30, 1);
    R(5) = gm_u32(BALLOONRELATEDCLASS_INSTANCE);
    R(0) = 3;
    R(3) = 0x80430000u;
    R(4) = 1;
    gm_set_u32(R(5) + 32, R(30));
    R(5) = gm_u32(R(28) + 288);
    R(5) = R(5) | 0x8u;
    gm_set_u32(R(28) + 288, R(5));
    gm_set_u32(R(28) + 896, R(0));
    R(3) = gm_u32(R(3) - 23384);
    BL(0x807CE6BCu, fn_8019be60__11SndSceneMgrFi_8019BD20);
    R(3) = 0x80430000u;
    R(4) = gm_u32(STAGETIMER_P);
    R(3) = R(31);
    gm_set_u8(R(4) + 12, (uint8_t)R(30));
    BL(0x807CE6D0u, fn_8001CD20);
    R(3) = -1;
    R(0) = 0;
    gm_set_u32(R(31) + 976, R(3));
    gm_set_u32(R(31) + 992, R(0));
}

/* 0x807CE700: not read further (by use): calls hle_fn_800E7E30, hle_fn_800E7E50, hle_fn_800E7F90, getPlayer__9daPyMng_cFi, fn_8004DB40, fn_80051E70 ..; fields + 0, + 172, + 176, + 976, + 992 */
static void bkp_ce700(GM_CTX) {
    I2_FN(0x807CE700u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(0) = gm_u32(R(3) + 992);
    NV_R(24, R(3));
    cr_cmp_u(ctx, 0, R(0), 0x11u);
    NV_R(30, BKP_RO_6178);
    if (CR_BIT(ctx, 1)) {
        R(11) = sp + 112;
        return;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = BKP_DATA_4504;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x807CE75Cu: {
        R(3) = R(3) + 0x10000u;
        NV_R(22, BKP_DATA_4550);
        LFS(29, R(22) + 1224);
        R(3) = R(3) - 25568;
        BL(0x807CE774u, hle_fn_800E7E30);
        LFS(3, R(24) + AC_POS_X);
        R(3) = R(24) + 0x10000u;
        LFS(0, R(22) + 1308);
        FU(2) = FU(29);
        FS(1, F(3) - F(1));
        R(3) = R(3) - 25568;
        FS(1, F(0) + F(1));
        BL(0x807CE794u, hle_fn_800E7E50);
        FU(2) = FU(29);
        R(3) = R(24) + 0x10000u;
        LFS(1, R(30) + 0);
        R(3) = R(3) - 25568;
        BL(0x807CE7A8u, hle_fn_800E7F90);
        NV_R(25, 0);
        NV_R(23, 0x80430000u);
        NV_R(22, 1);
        for (;;) {
            R(0) = R(25) & 0xFFu;
            R(3) = gm_u8(R(23) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(22) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(25);
                BL(0x807CE7D0u, hle_getPlayer__9daPyMng_cFi);
                R(0) = gm_u32(R(3) + 4308);
                NV_R(26, R(3));
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(3) + 4312);
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(4) = 4;
                        BL(0x807CE7F4u, hle_fn_8004DB40);
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = R(26);
                            BL(0x807CE804u, hle_fn_80051E70);
                        } else {
                            R(3) = R(26);
                            R(4) = 95;
                            BL(0x807CE814u, hle_testFlag__10daPlBase_cFi);
                            if (CMPS(R(3), 0) == 0) {
                                R(3) = R(26);
                                R(4) = 95;
                                BL(0x807CE828u, hle_setFlag__10daPlBase_cFi);
                            }
                            R(3) = R(26);
                            R(4) = 114;
                            BL(0x807CE834u, hle_testFlag__10daPlBase_cFi);
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = gm_u8(R(26) + 840);
                                if (CMPU(R(0), 0x1u) != 0) {
                                    R(3) = R(26);
                                    R(4) = 1;
                                    BL(0x807CE854u, hle_justFaceSpecificDirection__10daPlBase_cFi);
                                }
                                R(3) = R(26);
                                R(4) = 146;
                                BL(0x807CE860u, hle_fn_80052220);
                                if (CMPS(R(3), 0) == 0) {
                                    R(3) = R(26);
                                    R(4) = 146;
                                    BL(0x807CE874u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                                }
                            }
                        }
                    }
                }
            }
            NV_R(25, R(25) + 1);
            if (CMPS(R(25), 4) >= 0) break;
            GM_LOOP();
        }
        NV_R(25, 1);
        NV_R(26, 0);
        NV_R(23, 0x80430000u);
        NV_R(22, 1);
        for (;;) {
            R(0) = R(26) & 0xFFu;
            R(3) = gm_u8(R(23) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(22) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(26);
                BL(0x807CE8ACu, hle_getPlayer__9daPyMng_cFi);
                R(4) = 4;
                BL(0x807CE8B4u, hle_fn_8004DB40);
                if (CMPS(R(3), 0) == 0) {
                    NV_R(25, 0);
                    break;
                }
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(25), 0) != 0) {
            R(3) = 0x80430000u;
            R(0) = 2;
            R(3) = gm_u32(R(3) - 24816);
            gm_set_u32(R(3) + 348, R(0));
        }
        R(3) = R(24);
        BL(0x807CE8F0u, hle_fn_2_5BFE0);
        R(3) = 257;
        R(4) = 0;
        BL(0x807CE8FCu, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(29, R(3));
        R(3) = R(24) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CE90Cu, hle_fn_800E7E20);
        LFS(0, R(30) + 4);
        R(3) = R(24) + 0x10000u;
        R(3) = R(3) - 25568;
        FS(30, F(0) * F(1));
        BL(0x807CE920u, hle_fn_800E80B0);
        FS(31, F(1) - F(30));
        R(3) = R(24) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CE930u, hle_fn_800E7E30);
        LFS(0, R(30) + 4);
        R(3) = R(24) + 0x10000u;
        R(3) = R(3) - 25568;
        FS(30, F(0) * F(1));
        BL(0x807CE944u, hle_fn_800E7E40);
        FS(0, F(1) + F(30));
        STFS(sp + 44, 31);
        R(3) = R(29) + 916;
        NV_R(25, 0);
        STFS(sp + 40, 0);
        R(12) = gm_u32(R(29) + 916);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CE968u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C0DC;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CE980u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 1912);
            if (CMPS(R(0), 4) < 0) {
                NV_R(25, 1);
            }
        }
        R(3) = 0x80430000u;
        NV_R(22, gm_u32(R(24) + 0));
        NV_R(23, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 32;
        R(4) = sp + 40;
        BL(0x807CE9B8u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(23);
        R(5) = R(22);
        R(7) = R(25);
        R(6) = sp + 32;
        R(4) = 1494;
        R(8) = 0;
        BL(0x807CE9D4u, fn_801995A0);
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        NV_R(22, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CE9ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C0DC;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CEA04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 1912);
            if (CMPS(R(0), 4) >= 0) {
                NV_R(22, 1);
            }
        }
        if (CMPS(R(22), 0) == 0) {
            R(11) = sp + 112;
            return;
        }
        R(0) = gm_u32(R(29) + 288);
        R(3) = R(29);
        R(0) = R(0) & 0xFFFFFFF7u;
        gm_set_u32(R(29) + 288, R(0));
        BL(0x807CEA40u, hle_Delete__7fBase_cFv);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24568);
        BL(0x807CEA4Cu, fn_800D8A80);
        R(3) = 259;
        R(4) = 0;
        BL(0x807CEA58u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(22, R(3));
        R(3) = R(24) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CEA68u, hle_fn_800E7E20);
        R(3) = R(24) + 0x10000u;
        LFS(0, R(30) + 76);
        STFS(R(3) - 25556, 1);
        STFS(R(3) - 25552, 0);
        R(3) = R(3) - 25568;
        BL(0x807CEA80u, hle_fn_800E7EE0);
        R(3) = R(24) + 0x10000u;
        LFS(0, R(30) + 60);
        LFS(2, R(3) - 25552);
        STFS(R(3) - 25548, 1);
        FS(2, F(0) * F(2));
        LFS(1, R(30) + 4);
        LFS(0, R(22) + 172);
        FS(1, F(1) * F(2));
        FS(0, F(0) - F(1));
        STFS(R(3) - 25544, 0);
        R(3) = R(3) - 25568;
        BL(0x807CEAB0u, hle_fn_800E80D0);
        R(5) = R(24) + 0x10000u;
        LFS(2, R(5) - 25552);
        R(4) = BKP_DATA_4550;
        LFS(0, R(24) + AC_POS_Y);
        R(3) = 0x80430000u;
        STFS(R(5) - 25532, 1);
        FS(1, F(0) + F(2));
        LFS(0, R(4) + 1312);
        FS(0, F(0) + F(1));
        STFS(R(5) - 25528, 0);
        R(3) = gm_u32(R(3) - 25452);
        BL(0x807CEAE4u, hle_demoControlAllPlayers__7WLClassFv);
        R(3) = 0x80430000u;
        R(0) = 2;
        R(3) = gm_u32(R(3) - 24816);
        NV_R(25, 0);
        NV_R(23, 0x80430000u);
        NV_R(22, 1);
        gm_set_u32(R(3) + 348, R(0));
        for (;;) {
            R(0) = R(25) & 0xFFu;
            R(3) = gm_u8(R(23) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(22) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(25);
                BL(0x807CEB1Cu, hle_getPlayer__9daPyMng_cFi);
                R(4) = 95;
                BL(0x807CEB24u, hle_clearFlag__10daPlBase_cFi);
            }
            NV_R(25, R(25) + 1);
            if (CMPS(R(25), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = 0x80430000u;
        R(4) = 4;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x807CEB40u, sub_8019C390_8019C250);
        BL(0x807CEB44u, hle_fn_80102220);
        R(3) = -1;
        R(0) = 2;
        gm_set_u32(R(24) + 976, R(3));
        gm_set_u32(R(24) + 992, R(0));
        R(11) = sp + 112;
        return;
    }
    case 0x807CEB58u: {
        R(5) = 0x80430000u;
        NV_R(28, 0);
        R(4) = 1;
        R(5) = gm_u8(R(5) - 25432);
        { uint32_t s_ = R(28) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
        R(0) = R(5) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(28, 1);
        }
        R(0) = 1;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
        R(0) = R(5) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(28, R(28) + 1);
        }
        R(0) = 2;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
        R(0) = R(5) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(28, R(28) + 1);
        }
        R(0) = 3;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
        R(0) = R(5) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(28, R(28) + 1);
        }
        R(3) = gm_u32(R(3) + 976);
        R(4) = BKP_DATA_4550;
        NV_R(27, 1);
        R(0) = gm_u32(R(4) + 1272);
        if (CMPS(R(3), R(0)) >= 0) {
            R(3) = rotl32(R(28), 1) & 0x1u;
            R(0) = R(28) & 0x1u;
            R(0) = R(0) ^R(3);
            NV_R(26, 0);
            R(0) = R(0) - R(3);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                LFS(29, R(30) + 80);
            } else {
                LFS(29, R(30) + 0);
            }
            R(3) = 259;
            R(4) = 0;
            BL(0x807CEC00u, hle_search__7fBase_cF6ActorsP7fBase_c);
            R(4) = 0x80950000u;
            { uint32_t ea_ = (R(30) + 16); FU(30) = ld64(base, ea_); }
            LFS(31, R(30) + 4);
            NV_R(29, R(3));
            NV_R(23, R(4) + 17744);
            NV_R(25, 0);
            NV_R(22, 0x43300000u);
            NV_R(30, 0x80430000u);
            NV_R(31, 1);
            for (;;) {
                R(0) = R(25) & 0xFFu;
                R(3) = gm_u8(R(30) - 25432);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                R(0) = R(3) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(25);
                    BL(0x807CEC40u, hle_getPlayer__9daPyMng_cFi);
                    R(4) = rotl32(R(26), 1) & 0x1u;
                    R(0) = R(26) & 0x1u;
                    R(0) = R(0) ^R(4);
                    LFS(1, R(23) + 1284);
                    R(0) = R(0) - R(4);
                    CR0(ctx, R(0));
                    NV_R(21, R(3));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = (uint32_t)-(int32_t)R(26);
                        gm_set_u32(sp + 48, R(22));
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(sp + 52, R(0));
                        { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
                        FS(0, F(0) - F(30));
                        FS(0, F(31) * F(0));
                        FS(0, F(0) + F(29));
                        FS(2, F(1) * F(0));
                    } else {
                        R(0) = R(26) + 1;
                        gm_set_u32(sp + 56, R(22));
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(sp + 60, R(0));
                        { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
                        FS(0, F(0) - F(30));
                        FS(0, F(31) * F(0));
                        FS(0, F(0) + F(29));
                        FS(2, F(1) * F(0));
                    }
                    LFS(0, R(29) + 172);
                    LFS(1, R(3) + 172);
                    FS(0, F(2) + F(0));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, R(23) + 1344);
                        R(3) = R(21);
                        STFS(sp + 28, 0);
                        R(4) = sp + 16;
                        R(5) = sp + 28;
                        LFS(0, R(29) + 172);
                        FS(0, F(2) + F(0));
                        STFS(sp + 16, 0);
                        BL(0x807CECE0u, hle_moveInDirection__10daPlBase_cFPfPf);
                        NV_R(27, 0);
                    } else {
                        R(3) = R(21);
                        R(4) = 36;
                        BL(0x807CECF4u, hle_testFlag__10daPlBase_cFi);
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = R(21);
                            R(4) = 0;
                            BL(0x807CED08u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                            R(3) = R(21);
                            R(4) = 36;
                            BL(0x807CED14u, hle_setFlag__10daPlBase_cFi);
                        }
                    }
                    NV_R(26, R(26) + 1);
                }
                NV_R(25, R(25) + 1);
                if (CMPS(R(25), 4) >= 0) break;
                GM_LOOP();
            }
        }
        NV_R(25, BKP_DATA_4550);
        R(3) = sp + 12;
        R(0) = gm_u32(R(25) + 1316);
        R(4) = BKP_DATA_4500;
        gm_set_u32(sp + 24, R(0));
        R(5) = sp + 24;
        R(0) = gm_u32(R(24) + 976);
        gm_set_u32(sp + 12, R(0));
        BL(0x807CED50u, hle_fn_2_60090);
        R(3) = R(24) + 0x10000u;
        FU(29) = FU(1);
        R(4) = R(3);
        R(4) = R(4) - 25552;
        R(3) = R(3) - 25556;
        BL(0x807CED68u, hle_fn_2_5C0F0);
        R(3) = R(24) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CED74u, hle_fn_800E7DE0);
        R(3) = R(24) + 0x10000u;
        FU(1) = FU(29);
        R(4) = R(3);
        R(3) = R(3) - 25548;
        R(4) = R(4) - 25544;
        BL(0x807CED8Cu, hle_fn_2_5C0F0);
        R(3) = R(24) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CED98u, hle_fn_800E7ED0);
        R(3) = R(24) + 0x10000u;
        FU(1) = FU(29);
        R(4) = R(3);
        R(3) = R(3) - 25532;
        R(4) = R(4) - 25528;
        BL(0x807CEDB0u, hle_fn_2_5C0F0);
        R(3) = R(24) + 0x10000u;
        R(3) = R(3) - 25568;
        BL(0x807CEDBCu, hle_fn_800E80C0);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 1);
        R(3) = gm_u32(R(25) + 1276);
        if (CR_BIT(ctx, 1)) {
            R(3) = gm_u32(R(25) + 1280);
        }
        R(0) = gm_u32(R(24) + 976);
        if (CMPS(R(0), R(3)) == 0) {
            R(3) = 0x80430000u;
            R(4) = 5;
            R(3) = gm_u32(R(3) - 25452);
            BL(0x807CEDE8u, hle_fn_8005CE50);
        }
        R(4) = gm_u32(R(24) + 976);
        R(3) = BKP_DATA_4550;
        R(0) = gm_u32(R(3) + 1288);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 112;
            return;
        }
        if (CMPS(R(27), 0) == 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = R(24) + 0x10000u;
        LFS(1, R(3) - 25552);
        R(3) = R(3) - 25568;
        BL(0x807CEE18u, hle_fn_800E7DE0);
        R(3) = R(24) + 0x10000u;
        LFS(1, R(3) - 25544);
        R(3) = R(3) - 25568;
        BL(0x807CEE28u, hle_fn_800E7ED0);
        R(3) = R(24) + 0x10000u;
        LFS(1, R(3) - 25528);
        R(3) = R(3) - 25568;
        BL(0x807CEE38u, hle_fn_800E80C0);
        R(3) = 0x80430000u;
        R(0) = 1;
        R(5) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
        R(4) = 0x80430000u;
        R(3) = R(24);
        gm_set_u8(R(5) + 3018, (uint8_t)R(0));
        R(4) = gm_u32(R(4) - 23768);
        gm_set_u8(R(4) + 1100, (uint8_t)R(0));
        BL(0x807CEE5Cu, GameMgrBossEndFunc_8001CDB0);
        R(3) = -1;
        R(0) = 3;
        gm_set_u32(R(24) + 976, R(3));
        gm_set_u32(R(24) + 992, R(0));
        R(11) = sp + 112;
        return;
    }
    case 0x807CEE70u: {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23768);
        R(0) = gm_u32(R(3) + 1092);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = 27;
        R(4) = 0;
        BL(0x807CEE90u, fn_8006A730);
        R(3) = -1;
        R(0) = 4;
        gm_set_u32(R(24) + 976, R(3));
        gm_set_u32(R(24) + 992, R(0));
        R(11) = sp + 112;
        return;
    }
    case 0x807CEEA4u: {
        R(0) = gm_u32(R(3) + 976);
        R(4) = BKP_DATA_4550;
        NV_R(21, gm_u32(R(4) + 1292));
        if (CMPS(R(0), R(21)) < 0) {
            R(11) = sp + 112;
            return;
        }
        R(4) = 1;
        BL(0x807CEEC4u, fn_8001CE60);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(4) = -1;
        R(3) = R(0) | R(3);
        gm_set_u32(R(24) + 976, R(4));
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (v_ >> 31); }
        R(0) = 12;
        R(3) = R(24) + 0x10000u;
        gm_set_u32(R(24) + 992, R(0));
        R(5) = R(21) & R(5);
        gm_set_u32(R(3) - 25396, R(5));
        R(11) = sp + 112;
        return;
    }
    case 0x807CEEF0u: {
        R(4) = R(3) + 0x10000u;
        R(3) = gm_u32(R(3) + 976);
        R(0) = gm_u32(R(4) - 25396);
        if (CMPS(R(3), R(0)) < 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = 259;
        R(4) = 0;
        BL(0x807CEF10u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(12) = gm_u32(R(3) + 96);
        NV_R(21, R(3));
        R(12) = gm_u32(R(12) + 212);
        R(4) = BKP_BSS_C400;
        ctx->ctr = R(12);
        { ctx->lr = 0x807CEF2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(5) = gm_u32(R(21) + 288);
        R(4) = 3;
        R(3) = -1;
        R(0) = 13;
        R(5) = R(5) | 0x8u;
        gm_set_u32(R(21) + 288, R(5));
        gm_set_u32(R(21) + 896, R(4));
        gm_set_u32(R(24) + 976, R(3));
        gm_set_u32(R(24) + 992, R(0));
        R(11) = sp + 112;
        return;
    }
    case 0x807CEF54u: {
        R(3) = 259;
        R(4) = 0;
        BL(0x807CEF60u, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(31, R(30) + 0);
        NV_R(23, BKP_DATA_4550);
        NV_R(22, R(3));
        NV_R(21, 1);
        NV_R(28, 0);
        NV_R(25, R(23));
        NV_R(27, 0x80430000u);
        NV_R(26, 1);
        for (;;) {
            R(0) = R(28) & 0xFFu;
            R(3) = gm_u8(R(27) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(26) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x807CEFA0u, hle_getPlayer__9daPyMng_cFi);
                LFS(29, R(23) + 1328);
                NV_R(29, R(3));
                LFS(0, R(22) + 172);
                LFS(1, R(3) + 172);
                FS(0, F(29) + F(0));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, R(25) + 1344);
                    R(4) = sp + 8;
                    STFS(sp + 20, 0);
                    R(5) = sp + 20;
                    LFS(0, R(22) + 172);
                    FS(0, F(29) + F(0));
                    STFS(sp + 8, 0);
                    BL(0x807CEFDCu, hle_moveInDirection__10daPlBase_cFPfPf);
                    NV_R(21, 0);
                } else {
                    R(4) = 36;
                    BL(0x807CEFECu, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(29);
                        R(4) = 36;
                        BL(0x807CF000u, hle_clearFlag__10daPlBase_cFi);
                        R(3) = R(29);
                        BL(0x807CF008u, hle_fn_80051FD0);
                    }
                    cr_fcmp(ctx, 0, F(29), F(31));
                    if (CR_BIT(ctx, 0)) {
                        R(4) = 0;
                    } else {
                        R(4) = 1;
                    }
                    R(0) = gm_u8(R(29) + 840);
                    if (CMPU(R(4), R(0)) != 0) {
                        R(3) = R(29);
                        BL(0x807CF030u, hle_justFaceSpecificDirection__10daPlBase_cFi);
                    }
                }
                NV_R(23, R(23) + 4);
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(21), 0) == 0) {
            R(11) = sp + 112;
            return;
        }
        R(12) = gm_u32(R(22) + 916);
        R(3) = R(22) + 916;
        NV_R(23, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CF060u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C400;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CF078u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(22) + 1344);
            if (CMPS(R(0), 1) < 0) {
                NV_R(23, 1);
            }
        }
        if (CMPS(R(23), 0) != 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = -1;
        R(0) = 10;
        gm_set_u32(R(24) + 976, R(3));
        gm_set_u32(R(24) + 992, R(0));
        R(11) = sp + 112;
        return;
    }
    case 0x807CF0B4u: {
        R(3) = gm_u32(R(3) + 976);
        R(4) = BKP_DATA_4550;
        R(0) = gm_u32(R(4) + 1356);
        if (CMPS(R(3), R(0)) < 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = 259;
        R(4) = 0;
        BL(0x807CF0D8u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(12) = gm_u32(R(3) + 96);
        R(4) = BKP_BSS_C440;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CF0F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = -1;
        R(0) = 11;
        gm_set_u32(R(24) + 976, R(3));
        gm_set_u32(R(24) + 992, R(0));
        R(11) = sp + 112;
        return;
    }
    case 0x807CF104u: {
        R(3) = 259;
        R(4) = 0;
        BL(0x807CF110u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(12) = gm_u32(R(3) + 916);
        NV_R(22, R(3));
        NV_R(23, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        R(3) = R(3) + 916;
        { ctx->lr = 0x807CF12Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C440;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CF144u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(22) + 1344);
            if (CMPS(R(0), 1) < 0) {
                NV_R(23, 1);
            }
        }
        if (CMPS(R(23), 0) != 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = -1;
        R(0) = 5;
        gm_set_u32(R(24) + 976, R(3));
        gm_set_u32(R(24) + 992, R(0));
        R(11) = sp + 112;
        return;
    }
    case 0x807CF180u: {
        R(3) = gm_u32(R(3) + 976);
        R(4) = BKP_DATA_4550;
        R(0) = gm_u32(R(4) + 1296);
        if (CMPS(R(3), R(0)) < 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 1;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x807CF1A8u, fn_8019bd90__11SndSceneMgrFi_8019BC50);
        R(3) = -1;
        R(0) = 14;
        gm_set_u32(R(24) + 976, R(3));
        gm_set_u32(R(24) + 992, R(0));
        R(11) = sp + 112;
        return;
    }
    case 0x807CF1BCu: {
        R(3) = gm_u32(R(3) + 976);
        R(4) = BKP_DATA_4550;
        R(0) = gm_u32(R(4) + 1324);
        if (CMPS(R(3), R(0)) < 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = 259;
        R(4) = 0;
        BL(0x807CF1E0u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(12) = gm_u32(R(3) + 96);
        R(4) = BKP_BSS_C480;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CF1F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = -1;
        R(0) = 15;
        gm_set_u32(R(24) + 976, R(3));
        gm_set_u32(R(24) + 992, R(0));
        R(11) = sp + 112;
        return;
    }
    case 0x807CF20Cu: {
        R(3) = 259;
        R(4) = 0;
        BL(0x807CF218u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(12) = gm_u32(R(3) + 916);
        NV_R(21, R(3));
        NV_R(22, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        R(3) = R(3) + 916;
        { ctx->lr = 0x807CF234u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C480;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CF24Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(21) + 1344);
            if (CMPS(R(0), 3) < 0) {
                NV_R(22, 1);
            }
        }
        if (CMPS(R(22), 0) != 0) {
            R(11) = sp + 112;
            return;
        }
        R(12) = gm_u32(R(21) + 96);
        R(3) = R(21);
        R(12) = gm_u32(R(12) + 212);
        R(4) = BKP_BSS_C4C0;
        ctx->ctr = R(12);
        { ctx->lr = 0x807CF290u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(21) + 288);
        R(3) = -1;
        R(0) = 16;
        R(4) = R(4) & 0xFFFFFFF7u;
        gm_set_u32(R(21) + 288, R(4));
        gm_set_u32(R(24) + 976, R(3));
        gm_set_u32(R(24) + 992, R(0));
        R(11) = sp + 112;
        return;
    }
    case 0x807CF2B0u: {
        R(3) = 259;
        R(4) = 0;
        BL(0x807CF2BCu, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(12) = gm_u32(R(3) + 916);
        NV_R(22, R(3));
        NV_R(23, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        R(3) = R(3) + 916;
        { ctx->lr = 0x807CF2D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = BKP_BSS_C4C0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807CF2F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(22) + 1344);
            if (CMPS(R(0), 7) < 0) {
                NV_R(23, 1);
            }
        }
        if (CMPS(R(23), 0) != 0) {
            R(11) = sp + 112;
            return;
        }
        NV_R(21, 0);
        NV_R(26, 0x80430000u);
        NV_R(25, 1);
        for (;;) {
            R(0) = R(21) & 0xFFu;
            R(3) = gm_u8(R(26) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(25) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(21);
                BL(0x807CF340u, hle_getPlayer__9daPyMng_cFi);
                NV_R(22, R(3));
                R(4) = 192;
                BL(0x807CF34Cu, hle_setFlag__10daPlBase_cFi);
                R(12) = gm_u32(R(22) + 96);
                R(3) = R(22);
                R(4) = 63;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 1076);
                ctx->ctr = R(12);
                { ctx->lr = 0x807CF368u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            NV_R(21, R(21) + 1);
            if (CMPS(R(21), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = -1;
        R(0) = 17;
        gm_set_u32(R(24) + 976, R(3));
        gm_set_u32(R(24) + 992, R(0));
        R(11) = sp + 112;
        return;
    }
    case 0x807CF388u: {
        LFS(29, R(30) + 4);
        NV_R(25, BKP_DATA_4550);
        NV_R(21, 0);
        NV_R(27, 0x80430000u);
        NV_R(26, 1);
        for (;;) {
            R(0) = R(21) & 0xFFu;
            R(3) = gm_u8(R(27) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(26) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(21);
                BL(0x807CF3BCu, hle_getPlayer__9daPyMng_cFi);
                R(0) = gm_u8(R(25) + 1352);
                NV_R(22, R(3));
                if (CMPS(R(0), 0) != 0) {
                    R(4) = 174;
                    BL(0x807CF3D4u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                } else {
                    BL(0x807CF3DCu, fn_800B2EF0);
                    cr_fcmp(ctx, 0, F(1), F(29));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = R(22) + 3748;
                        R(4) = 256;
                        BL(0x807CF3F0u, setTransientForcedButtons__14dPlayerInput_cFUi_8005E960);
                    }
                }
            }
            NV_R(21, R(21) + 1);
            if (CMPS(R(21), 4) >= 0) break;
            GM_LOOP();
        }
        R(4) = gm_u32(R(24) + 976);
        R(3) = BKP_DATA_4550;
        R(0) = gm_u32(R(3) + 1348);
        if (CMPS(R(4), R(0)) >= 0) {
            R(3) = 8;
            R(4) = 2;
            R(5) = 0;
            R(6) = 5;
            BL(0x807CF428u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
            R(3) = -1;
            R(0) = 19;
            gm_set_u32(R(24) + 976, R(3));
            gm_set_u32(R(24) + 992, R(0));
        }
    }
    case 0x807CF438u: {
        R(11) = sp + 112;
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x807CF470: (empty; no StateID or vtable here refers to it) (by use) */
static void bkp_noop_cf470(GM_CTX) {
    return;
}

/* 0x807CF480: not read further (by use): no calls */
static void bkp_cf480(GM_CTX) {
    R(3) = 0;
}

/* 0x807CF490: not read further (by use): no calls */
static void bkp_cf490(GM_CTX) {
    R(3) = 0;
}

/* 0x807CF4A0: daBossKoopaDemo_c::dtor (vtable 0x80954AA0 + 0x48) */
static void bkp_dtor(GM_CTX) {
    I2_FN(0x807CF4A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 0x10000u;
        R(4) = D_807B4320;
        R(5) = 4;
        R(6) = 8;
        R(3) = R(3) - 25516;
        BL(0x807CF4E0u, __destroy_arr_802DCA98);
        R(3) = R(30) + 0x10000u;
        R(4) = -1;
        R(3) = R(3) - 25568;
        BL(0x807CF4F0u, hle_fn_800E7C70);
        R(3) = R(30) + 0x10000u;
        R(4) = FN_BJC_C4890;
        R(5) = 296;
        R(6) = 1;
        R(3) = R(3) - 25864;
        BL(0x807CF50Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 0x10000u;
        R(4) = D_807AF4E0;
        R(5) = 276;
        R(6) = 1;
        R(3) = R(3) - 26140;
        BL(0x807CF528u, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x807CF53Cu, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807CF54Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807CF570: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bkp_sinit(GM_CTX) {
    I2_FN(0x807CF570u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 384;
    NV_R(28, BKP_PROFILE);
    R(5) = R(28) + 2088;
    R(11) = gm_u32(R(28) + 2088);
    R(4) = R(28) + 2100;
    R(3) = R(28) + 2112;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, BKP_BSS_6C38);
    R(9) = gm_u32(R(5) + 8);
    NV_R(29, BKP_RO_6178);
    R(8) = gm_u32(R(28) + 2100);
    NV_R(24, R(28) + 2340);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2112);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 316, R(11));
    gm_set_u32(sp + 320, R(10));
    gm_set_u32(sp + 324, R(9));
    gm_set_u32(sp + 328, R(8));
    gm_set_u32(sp + 332, R(7));
    gm_set_u32(sp + 336, R(6));
    gm_set_u32(sp + 340, R(5));
    gm_set_u32(sp + 344, R(4));
    gm_set_u32(sp + 348, R(0));
    BL(0x807CF5F8u, hle_fn_2_625E0);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(27) + 12;
    BL(0x807CF608u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 12;
    NV_R(24, gm_u32(sp + 340));
    R(12) = gm_u32(sp + 344);
    R(11) = gm_u32(sp + 348);
    NV_R(30, BKP_DATA_4ED0);
    R(10) = gm_u32(sp + 328);
    NV_R(31, 0x807D0000u);
    R(9) = gm_u32(sp + 332);
    R(4) = R(31) - 720;
    R(8) = gm_u32(sp + 336);
    R(5) = R(27) + 0;
    R(7) = gm_u32(sp + 316);
    R(6) = gm_u32(sp + 320);
    R(0) = gm_u32(sp + 324);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 12, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807CF674u, __register_global_object_8076D820);
    R(5) = R(28) + 2124;
    R(4) = R(28) + 2136;
    R(3) = R(28) + 2148;
    R(11) = gm_u32(R(28) + 2124);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2376);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2136);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2148);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 280, R(11));
    gm_set_u32(sp + 284, R(10));
    gm_set_u32(sp + 288, R(9));
    gm_set_u32(sp + 292, R(8));
    gm_set_u32(sp + 296, R(7));
    gm_set_u32(sp + 300, R(6));
    gm_set_u32(sp + 304, R(5));
    gm_set_u32(sp + 308, R(4));
    gm_set_u32(sp + 312, R(0));
    BL(0x807CF6D0u, hle_fn_2_5BE90);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 76;
    BL(0x807CF6E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 76;
    NV_R(24, gm_u32(sp + 304));
    R(12) = gm_u32(sp + 308);
    R(4) = R(31) - 720;
    R(11) = gm_u32(sp + 312);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 292);
    R(9) = gm_u32(sp + 296);
    R(8) = gm_u32(sp + 300);
    R(7) = gm_u32(sp + 280);
    R(6) = gm_u32(sp + 284);
    R(0) = gm_u32(sp + 288);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 76, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807CF740u, __register_global_object_8076D820);
    R(5) = R(28) + 2160;
    R(4) = R(28) + 2172;
    R(3) = R(28) + 2184;
    R(11) = gm_u32(R(28) + 2160);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2412);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2172);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2184);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 244, R(11));
    gm_set_u32(sp + 248, R(10));
    gm_set_u32(sp + 252, R(9));
    gm_set_u32(sp + 256, R(8));
    gm_set_u32(sp + 260, R(7));
    gm_set_u32(sp + 264, R(6));
    gm_set_u32(sp + 268, R(5));
    gm_set_u32(sp + 272, R(4));
    gm_set_u32(sp + 276, R(0));
    BL(0x807CF79Cu, hle_fn_2_5BEA0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 140;
    BL(0x807CF7ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 140;
    NV_R(24, gm_u32(sp + 268));
    R(12) = gm_u32(sp + 272);
    R(4) = R(31) - 720;
    R(11) = gm_u32(sp + 276);
    R(5) = R(27) + 128;
    R(10) = gm_u32(sp + 256);
    R(9) = gm_u32(sp + 260);
    R(8) = gm_u32(sp + 264);
    R(7) = gm_u32(sp + 244);
    R(6) = gm_u32(sp + 248);
    R(0) = gm_u32(sp + 252);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 140, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807CF80Cu, __register_global_object_8076D820);
    R(5) = R(28) + 2196;
    R(4) = R(28) + 2208;
    R(3) = R(28) + 2220;
    R(11) = gm_u32(R(28) + 2196);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2448);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2208);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2220);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 208, R(11));
    gm_set_u32(sp + 212, R(10));
    gm_set_u32(sp + 216, R(9));
    gm_set_u32(sp + 220, R(8));
    gm_set_u32(sp + 224, R(7));
    gm_set_u32(sp + 228, R(6));
    gm_set_u32(sp + 232, R(5));
    gm_set_u32(sp + 236, R(4));
    gm_set_u32(sp + 240, R(0));
    BL(0x807CF868u, hle_fn_2_5BEB0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 204;
    BL(0x807CF878u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 204;
    NV_R(24, gm_u32(sp + 232));
    R(12) = gm_u32(sp + 236);
    R(4) = R(31) - 720;
    R(11) = gm_u32(sp + 240);
    R(5) = R(27) + 192;
    R(10) = gm_u32(sp + 220);
    R(9) = gm_u32(sp + 224);
    R(8) = gm_u32(sp + 228);
    R(7) = gm_u32(sp + 208);
    R(6) = gm_u32(sp + 212);
    R(0) = gm_u32(sp + 216);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 204, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807CF8D8u, __register_global_object_8076D820);
    R(5) = R(28) + 2232;
    R(4) = R(28) + 2244;
    R(3) = R(28) + 2256;
    R(11) = gm_u32(R(28) + 2232);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2480);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2244);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2256);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 172, R(11));
    gm_set_u32(sp + 176, R(10));
    gm_set_u32(sp + 180, R(9));
    gm_set_u32(sp + 184, R(8));
    gm_set_u32(sp + 188, R(7));
    gm_set_u32(sp + 192, R(6));
    gm_set_u32(sp + 196, R(5));
    gm_set_u32(sp + 200, R(4));
    gm_set_u32(sp + 204, R(0));
    BL(0x807CF934u, hle_fn_2_5BEC0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 268;
    BL(0x807CF944u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 268;
    NV_R(24, gm_u32(sp + 196));
    R(12) = gm_u32(sp + 200);
    R(4) = R(31) - 720;
    R(11) = gm_u32(sp + 204);
    R(5) = R(27) + 256;
    R(10) = gm_u32(sp + 184);
    R(9) = gm_u32(sp + 188);
    R(8) = gm_u32(sp + 192);
    R(7) = gm_u32(sp + 172);
    R(6) = gm_u32(sp + 176);
    R(0) = gm_u32(sp + 180);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 268, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807CF9A4u, __register_global_object_8076D820);
    R(5) = R(28) + 2268;
    R(4) = R(28) + 2280;
    R(3) = R(28) + 2292;
    R(11) = gm_u32(R(28) + 2268);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2516);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2280);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2292);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 136, R(11));
    gm_set_u32(sp + 140, R(10));
    gm_set_u32(sp + 144, R(9));
    gm_set_u32(sp + 148, R(8));
    gm_set_u32(sp + 152, R(7));
    gm_set_u32(sp + 156, R(6));
    gm_set_u32(sp + 160, R(5));
    gm_set_u32(sp + 164, R(4));
    gm_set_u32(sp + 168, R(0));
    BL(0x807CFA00u, hle_fn_2_5BED0);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(27) + 332;
    BL(0x807CFA10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 332;
    NV_R(25, gm_u32(sp + 160));
    R(12) = gm_u32(sp + 164);
    R(4) = R(31) - 720;
    R(11) = gm_u32(sp + 168);
    R(5) = R(27) + 320;
    R(10) = gm_u32(sp + 148);
    R(9) = gm_u32(sp + 152);
    R(8) = gm_u32(sp + 156);
    R(7) = gm_u32(sp + 136);
    R(6) = gm_u32(sp + 140);
    R(0) = gm_u32(sp + 144);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 332, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x807CFA70u, __register_global_object_8076D820);
    R(5) = R(28) + 2304;
    R(4) = R(28) + 2316;
    R(3) = R(28) + 2328;
    R(11) = gm_u32(R(28) + 2304);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2552);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2316);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2328);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 100, R(11));
    gm_set_u32(sp + 104, R(10));
    gm_set_u32(sp + 108, R(9));
    gm_set_u32(sp + 112, R(8));
    gm_set_u32(sp + 116, R(7));
    gm_set_u32(sp + 120, R(6));
    gm_set_u32(sp + 124, R(5));
    gm_set_u32(sp + 128, R(4));
    gm_set_u32(sp + 132, R(0));
    BL(0x807CFACCu, hle_fn_2_5BEE0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 396;
    BL(0x807CFADCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 396;
    NV_R(26, gm_u32(sp + 124));
    R(12) = gm_u32(sp + 128);
    R(4) = R(31) - 720;
    R(11) = gm_u32(sp + 132);
    R(5) = R(27) + 384;
    R(10) = gm_u32(sp + 112);
    R(9) = gm_u32(sp + 116);
    R(8) = gm_u32(sp + 120);
    R(7) = gm_u32(sp + 100);
    R(6) = gm_u32(sp + 104);
    R(0) = gm_u32(sp + 108);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 396, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807CFB3Cu, __register_global_object_8076D820);
    R(0) = gm_u8(R(27) + 448);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(6) = 79;
        R(9) = 0;
        R(4) = 100;
        R(5) = 63;
        LFS(9, R(29) + 0);
        R(10) = R(28) + 152;
        LFS(8, R(29) + 96);
        R(3) = -1;
        LFS(0, R(29) + 12);
        R(0) = 1;
        LFS(13, R(29) + 84);
        LFS(12, R(29) + 68);
        LFS(11, R(29) + 88);
        LFS(10, R(29) + 92);
        LFS(7, R(29) + 100);
        LFS(6, R(29) + 104);
        LFS(5, R(29) + 108);
        LFS(4, R(29) + 112);
        LFS(3, R(29) + 116);
        LFS(2, R(29) + 120);
        LFS(1, R(29) + 124);
        gm_set_u8(sp + 24, (uint8_t)R(6));
        gm_set_u8(sp + 25, (uint8_t)R(6));
        gm_set_u8(sp + 26, (uint8_t)R(6));
        gm_set_u8(sp + 27, (uint8_t)R(9));
        R(8) = gm_u32(sp + 24);
        gm_set_u8(sp + 20, (uint8_t)R(6));
        gm_set_u8(sp + 21, (uint8_t)R(6));
        gm_set_u8(sp + 22, (uint8_t)R(6));
        gm_set_u8(sp + 23, (uint8_t)R(9));
        R(7) = gm_u32(sp + 20);
        gm_set_u8(sp + 16, (uint8_t)R(6));
        gm_set_u8(sp + 17, (uint8_t)R(6));
        gm_set_u8(sp + 18, (uint8_t)R(6));
        gm_set_u8(sp + 19, (uint8_t)R(9));
        R(6) = gm_u32(sp + 16);
        gm_set_u8(sp + 12, (uint8_t)R(5));
        gm_set_u8(sp + 13, (uint8_t)R(5));
        gm_set_u8(sp + 14, (uint8_t)R(4));
        gm_set_u8(sp + 15, (uint8_t)R(9));
        R(5) = gm_u32(sp + 12);
        gm_set_u8(sp + 8, (uint8_t)R(4));
        gm_set_u8(sp + 9, (uint8_t)R(4));
        gm_set_u8(sp + 10, (uint8_t)R(4));
        gm_set_u8(sp + 11, (uint8_t)R(9));
        R(4) = gm_u32(sp + 8);
        STFS(sp + 88, 13);
        STFS(sp + 92, 12);
        STFS(sp + 96, 11);
        STFS(R(10) + 4, 13);
        STFS(R(10) + 8, 12);
        STFS(R(10) + 12, 11);
        STFS(sp + 76, 10);
        STFS(sp + 80, 9);
        STFS(sp + 84, 8);
        STFS(R(10) + 20, 10);
        STFS(R(10) + 24, 9);
        STFS(R(10) + 28, 8);
        STFS(sp + 64, 7);
        STFS(sp + 68, 6);
        STFS(sp + 72, 8);
        STFS(R(10) + 32, 7);
        STFS(R(10) + 36, 6);
        STFS(R(10) + 40, 8);
        gm_set_u32(R(10) + 64, R(8));
        gm_set_u32(R(10) + 72, R(7));
        gm_set_u32(R(10) + 80, R(6));
        gm_set_u32(R(10) + 88, R(5));
        gm_set_u32(R(10) + 96, R(4));
        gm_set_u32(R(10) + 104, R(3));
        gm_set_u32(R(10) + 112, R(3));
        gm_set_u32(R(10) + 120, R(3));
        STFS(sp + 32, 5);
        STFS(sp + 36, 4);
        STFS(R(10) + 1124, 5);
        STFS(R(10) + 1128, 4);
        STFS(sp + 52, 3);
        STFS(sp + 56, 2);
        STFS(sp + 60, 9);
        STFS(R(10) + 1132, 3);
        STFS(R(10) + 1136, 2);
        STFS(R(10) + 1140, 9);
        STFS(sp + 40, 1);
        STFS(sp + 44, 0);
        STFS(sp + 48, 0);
        STFS(R(10) + 1144, 1);
        STFS(R(10) + 1148, 0);
        STFS(R(10) + 1152, 0);
        gm_set_u8(R(27) + 448, (uint8_t)R(0));
    }
    R(11) = sp + 384;
}

/* 0x807CFD90: not read further (by use): no calls */
static void bkp_cfd90(GM_CTX) {
    R(3) = D_80352670;
}

/* 0x807D0080: the profile's build (BOSS_KOOPA_JR_DEMO): new daBossKoopaJrDemo_c, its constructor inlined (the vtable 0x80955034) */
static void bkj_build(GM_CTX) {
    I2_FN(0x807D0080u);
    R(3) = 1168;
    BL(0x807D0098u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807D00A8u, __ct__13dActorState_cFv_80066FC0);
        R(0) = 0;
        gm_set_u32(R(31) + 984, R(0));
        R(3) = R(31) + 1084;
        R(4) = BKJ_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807D00C4u, hle_fn_800E7BA0);
    }
    R(3) = R(31);
}

/* 0x807D00E0: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 4, + 172, + 176, + 992, + 996, + 1000, + 1020, + 1024 */
static void bkj_d00e0(GM_CTX) {
    I2_FN(0x807D00E0u);
    gptr sp = gm_frame_sp;
    R(9) = 0;
    R(6) = BKJ_DATA_4F78;
    NV_R(31, BKJ_RO_6210);
    R(5) = R(31) + 0;
    NV_R(30, R(3));
    LFS(9, R(31) + 104);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(8) = R(30);
    LFS(8, R(31) + 100);
    R(4) = R(0) & 0xFu;
    LFS(0, R(5) + 4);
    R(0) = ((int32_t)R(4) * 12);
    gm_set_u32(R(3) + 992, R(4));
    FS(5, F(8) * F(0));
    R(4) = 0x43300000u;
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(6) + R(0));
    R(7) = R(6) + R(0);
    LFS(0, R(31) + 108);
    FS(1, F(1) * F(9));
    LFS(3, R(3) + AC_POS_Y);
    R(6) = 0x80430000u;
    gm_set_u32(sp + 24, R(4));
    { uint32_t ea_ = (R(31) + 128); FU(4) = ld64(base, ea_); }
    R(0) = 2;
    FS(6, F(8) * F(1));
    LFS(1, R(31) + 112);
    FS(7, F(2) + F(6));
    FS(2, F(5) * F(9));
    STFS(R(3) + 996, 7);
    STFS(R(3) + 1020, 7);
    LFS(6, R(7) + 4);
    FS(6, F(6) * F(9));
    STFS(R(3) + 1028, 0);
    FS(0, F(8) * F(6));
    FS(0, F(3) - F(0));
    STFS(R(3) + 1024, 0);
    R(5) = gm_u32(R(6) - 25440);
    LFS(0, R(7) + 8);
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(5));
    FS(0, F(8) * F(0));
    R(5) = gm_u32(R(6) - 25440);
    { uint32_t ea_ = sp + 24; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(4));
    FS(0, F(7) + F(0));
    FS(1, F(1) + F(3));
    STFS(R(3) + 1000, 0);
    FS(3, F(5) / F(1));
    ctx->ctr = R(0);
    for (;;) {
        if (CMPS(R(9), R(5)) < 0) {
            R(0) = R(9) + 1;
            LFS(0, R(3) + 1000);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            FS(1, F(0) + F(2));
            gm_set_u32(sp + 24, R(4));
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            FS(0, F(0) - F(4));
            FS(0, F(3) * F(0));
            FS(0, F(1) - F(0));
            STFS(R(8) + 1004, 0);
        } else {
            LFS(0, R(3) + 996);
            STFS(R(8) + 1004, 0);
        }
        R(9) = R(9) + 1;
        if (CMPS(R(9), R(5)) < 0) {
            R(0) = R(9) + 1;
            LFS(0, R(3) + 1000);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            FS(1, F(0) + F(2));
            gm_set_u32(sp + 24, R(4));
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            FS(0, F(0) - F(4));
            FS(0, F(3) * F(0));
            FS(0, F(1) - F(0));
            STFS(R(8) + 1008, 0);
        } else {
            LFS(0, R(3) + 996);
            STFS(R(8) + 1008, 0);
        }
        R(8) = R(8) + 8;
        R(9) = R(9) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    LFS(1, R(31) + 108);
    R(0) = 0;
    gm_set_u32(R(3) + 1032, R(0));
    R(4) = R(30);
    LFS(2, R(3) + 1024);
    R(6) = sp + 8;
    gm_set_u32(R(3) + 1036, R(0));
    R(5) = 0;
    LFS(3, R(3) + 1020);
    R(7) = 0;
    gm_set_u32(R(3) + 1040, R(0));
    R(8) = 0;
    LFS(0, R(31) + 116);
    gm_set_u32(R(3) + 1044, R(0));
    STFS(R(3) + 1048, 1);
    STFS(R(3) + 1052, 1);
    gm_set_u32(R(3) + 1056, R(0));
    gm_set_u32(R(3) + 1060, R(0));
    R(3) = 312;
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x807D02B4u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    R(0) = gm_u32(R(30) + 992);
    gm_set_u32(R(30) + 1056, R(3));
    if (CMPS(R(0), 3) == 0) {
        R(7) = 0x80430000u;
        R(3) = R(31) + 0;
        R(5) = gm_u32(DBG_C_M_BG_P);
        R(0) = 18;
        LFS(0, R(3) + 56);
        R(4) = R(30);
        R(5) = R(5) + 0x90000u;
        LFS(1, R(31) + 100);
        gm_set_u8(R(5) + 276, (uint8_t)R(0));
        R(6) = sp + 8;
        FS(1, F(1) * F(0));
        R(3) = 313;
        R(8) = gm_u32(DBG_C_M_BG_P);
        R(5) = 0;
        LFS(0, R(30) + 1048);
        R(7) = 0;
        R(9) = R(8) + 0x90000u;
        R(8) = 0;
        STFS(R(9) + 272, 0);
        LFS(0, sp + 8);
        FS(0, F(0) + F(1));
        STFS(sp + 8, 0);
        BL(0x807D0320u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        gm_set_u32(R(30) + 1060, R(3));
        R(4) = R(30);
        R(5) = gm_u32(R(30) + 1056);
        R(6) = sp + 8;
        LFS(0, R(3) + 172);
        R(3) = 314;
        STFS(R(5) + 2136, 0);
        R(5) = 0;
        LFS(0, R(31) + 108);
        R(7) = 0;
        STFS(sp + 16, 0);
        R(8) = 0;
        LFS(0, R(31) + 120);
        LFS(1, R(30) + 1024);
        FS(0, F(1) - F(0));
        STFS(sp + 12, 0);
        BL(0x807D0364u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    }
    LFS(0, R(31) + 108);
    R(0) = 0;
    LFS(1, R(31) + 124);
    STFS(R(30) + 1064, 1);
    gm_set_u8(R(30) + 1080, (uint8_t)R(0));
    STFS(R(30) + 1068, 1);
    gm_set_u8(R(30) + 1081, (uint8_t)R(0));
    STFS(R(30) + 1072, 1);
    gm_set_u8(R(30) + 1082, (uint8_t)R(0));
    STFS(R(30) + 1076, 1);
    gm_set_u8(R(30) + 1083, (uint8_t)R(0));
    gm_set_u32(R(30) + 1136, R(0));
    STFS(R(30) + 1140, 0);
    STFS(R(30) + 1144, 0);
    STFS(R(30) + 1148, 0);
    STFS(R(30) + 1152, 0);
    STFS(R(30) + 1156, 0);
}

/* 0x807D03C0: not read further (by use): calls bkj_d0810, getPlayer__9daPyMng_cFi */
static void bkj_d03c0(GM_CTX) {
    I2_FN(0x807D03C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(28, 0);
    NV_R(30, R(27));
    NV_R(31, 0);
    NV_R(29, R(27));
    for (;;) {
        R(3) = R(27);
        R(4) = R(28);
        BL(0x807D03F4u, hle_fn_2_63060);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(28);
            BL(0x807D0404u, hle_getPlayer__9daPyMng_cFi);
            gm_set_u32(R(30) + 1032, R(3));
            NV_R(30, R(30) + 4);
        } else {
            gm_set_u32(R(29) + 1032, R(31));
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(6) = 0;
    for (;;) {
        { uint32_t a_ = R(6); R(4) = 0x4u - a_; ctx->xer_ca = 0x4u >= a_; }
        R(3) = R(27) + FB_PARAM;
        R(0) = R(4) - 1;
        ctx->ctr = R(0);
        if (CMPS(R(4), 1) > 0) {
            for (;;) {
                R(5) = gm_u32(R(3) + 1032);
                if (CMPS(R(5), 0) != 0) {
                    R(4) = gm_u32(R(3) + 1028);
                    if (CMPS(R(4), 0) != 0) {
                        LFS(1, R(5) + 172);
                        LFS(0, R(4) + 172);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            gm_set_u32(R(3) + 1028, R(5));
                            gm_set_u32(R(3) + 1032, R(4));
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
    R(11) = sp + 32;
}

/* 0x807D04A0: not read further (by use): calls moveInDirection__10daPlBase_cFPfPf; fields + 996, + 1000 */
static void bkj_d04a0(GM_CTX) {
    I2_FN(0x807D04A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    R(0) = gm_u32(DAPYMNG_C_MNUM);
    R(5) = BKJ_RO_6210;
    NV_R(30, 0x43300000u);
    NV_R(31, R(3));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    NV_R(29, R(5) + 0);
    { uint32_t ea_ = (R(5) + 128); FU(31) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(30));
    NV_R(28, R(31));
    LFS(3, R(5) + 100);
    NV_R(27, R(3) + 1004);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    NV_R(25, 0);
    LFS(2, R(29) + 4);
    FS(1, F(0) - F(31));
    LFS(0, R(5) + 112);
    FS(2, F(3) * F(2));
    NV_R(26, gm_u32(R(4) - 25440));
    FS(0, F(0) + F(1));
    FS(30, F(2) / F(0));
    for (;;) {
        if (CMPS(R(25), R(26)) < 0) {
            R(0) = R(25) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            R(0) = R(25) + 1;
            LFS(0, R(31) + 1000);
            gm_set_u32(sp + 8, R(30));
            R(0) = R(26) - R(0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(27);
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            R(3) = R(31) + R(0);
            R(5) = R(29) + 8;
            FS(1, F(1) - F(31));
            FS(1, F(30) * F(1));
            FS(0, F(0) - F(1));
            STFS(R(28) + 1004, 0);
            R(3) = gm_u32(R(3) + 1032);
            BL(0x807D056Cu, hle_moveInDirection__10daPlBase_cFPfPf);
        } else {
            LFS(0, R(31) + 996);
            STFS(R(28) + 1004, 0);
        }
        NV_R(25, R(25) + 1);
        NV_R(27, R(27) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = R(26) - 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(0) = gm_u32(R(3) + 1032);
    gm_set_u32(R(31) + 1136, R(0));
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x807D05D0: not read further (by use): calls moveInDirection__10daPlBase_cFPfPf */
static void bkj_d05d0(GM_CTX) {
    I2_FN(0x807D05D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    R(4) = gm_u32(DAPYMNG_C_MNUM);
    R(6) = BKJ_RO_6210;
    NV_R(27, R(3));
    R(0) = 0x43300000u;
    R(3) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(3));
    NV_R(29, gm_u32(DAPYMNG_C_MNUM));
    NV_R(30, R(27));
    gm_set_u32(sp + 16, R(0));
    NV_R(31, R(6) + 0);
    LFS(31, R(6) + 136);
    NV_R(28, 0);
    for (;;) {
        if (CMPS(R(28), R(29)) < 0) {
            R(0) = R(28) + 1;
            LFS(0, R(30) + 1004);
            R(0) = R(29) - R(0);
            R(4) = sp + 8;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            FS(0, F(31) + F(0));
            R(3) = R(27) + R(0);
            R(5) = R(31) + 88;
            R(3) = gm_u32(R(3) + 1032);
            STFS(sp + 8, 0);
            BL(0x807D0658u, hle_moveInDirection__10daPlBase_cFPfPf);
        }
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x807D0690: not read further (by use): no calls; fields + 1004, + 1136 */
static void bkj_d0690(GM_CTX) {
    R(5) = gm_u32(R(3) + 1136);
    R(4) = 0x80930000u;
    LFS(2, R(3) + 1004);
    LFS(1, R(5) + 172);
    LFS(0, F_0_627C);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    R(3) = BKJ_RO_6210;
    LFS(0, R(3) + 68);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x807D06E0: not read further (by use): calls moveInDirection__10daPlBase_cFPfPf */
static void bkj_d06e0(GM_CTX) {
    I2_FN(0x807D06E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(6) = 0x80430000u;
    R(5) = BKJ_RO_6210;
    R(4) = 0x80930000u;
    NV_R(26, R(3));
    NV_R(29, gm_u32(DAPYMNG_C_MNUM));
    LFS(28, R(5) + 16);
    NV_R(31, R(26));
    LFS(29, F_0_627C);
    NV_R(30, R(3) + 1004);
    LFS(30, R(5) + 68);
    NV_R(28, 1);
    LFS(31, R(5) + 8);
    NV_R(27, 0);
    for (;;) {
        if (CMPS(R(27), R(29)) < 0) {
            R(0) = R(27) + 1;
            LFS(1, R(31) + 1004);
            R(0) = R(29) - R(0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(26) + R(0);
            R(3) = gm_u32(R(3) + 1032);
            LFS(0, R(3) + 172);
            FS(0, F(1) - F(0));
            cr_fcmp(ctx, 0, F(0), F(29));
            if (!CR_BIT(ctx, 1)) {
                FU(0) = FU(0) ^ 0x8000000000000000ull;
            }
            FS(0, F(0) / F(30));
            FS(0, F(31) * F(0));
            cr_fcmp(ctx, 0, F(0), F(28));
            if (CR_BIT(ctx, 0)) {
                FU(0) = FU(28);
            }
            STFS(sp + 8, 0);
            R(4) = R(30);
            R(5) = sp + 8;
            BL(0x807D07A8u, hle_moveInDirection__10daPlBase_cFPfPf);
            LFS(0, sp + 8);
            cr_fcmp(ctx, 0, F(0), F(28));
            if (!CR_BIT(ctx, 2)) {
                NV_R(28, 0);
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(28);
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[28].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x807D0810: not read further (by use): no calls */
static void bkj_d0810(GM_CTX) {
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

/* 0x807D0840: daBossKoopaJrDemo_c::draw (vtable 0x80955034 + 0x2C) */
static void bkj_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x807D0850: not read further (by use): calls bkj_d08a0, setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e */
static void bkj_d0850(GM_CTX) {
    I2_FN(0x807D0850u);
    BL(0x807D0860u, hle_fn_2_630F0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 3;
        R(4) = 0;
        R(5) = 0;
        R(6) = 4;
        BL(0x807D087Cu, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x807D08A0: not read further (by use): calls fn_800FBFB0, IsCourseClear__6dWmLibFii */
static void bkj_d08a0(GM_CTX) {
    I2_FN(0x807D08A0u);
    R(3) = 0x80430000u;
    NV_R(31, 0);
    R(3) = gm_u32(R(3) - 24120);
    NV_R(30, gm_u8(R(3) + 4620));
    BL(0x807D08C8u, hle_fn_800FBFB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = 37;
        BL(0x807D08DCu, hle_IsCourseClear__6dWmLibFii);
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

/* 0x807D0920: not read further (by use): no calls */
static void bkj_d0920(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u8(D_8042A180);
    R(3) = gm_u32(R(4) + 8);
    R(3) = cntlzw(R(3));
    R(3) = rotl32(R(3), 27) & 0x1u;
    R(3) = (uint32_t)-(int32_t)R(3);
    R(3) = R(0) & R(3);
}

/* 0x807D0950: not read further (by use): calls fn_8019be60__11SndSceneMgrFi */
static void bkj_d0950(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23384);
    fn_8019be60__11SndSceneMgrFi_8019BD20(ctx, base); return;
}

/* 0x807D0960: not read further (by use): calls demoControlAllPlayers__7WLClassFv */
static void bkj_d0960(GM_CTX) {
    I2_FN(0x807D0960u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25452);
    BL(0x807D0978u, hle_demoControlAllPlayers__7WLClassFv);
    R(3) = 0x80430000u;
    R(0) = 1;
    R(4) = gm_u32(ENEMYMNG_P);
    R(3) = 1;
    gm_set_u32(R(4) + 348, R(0));
}

/* 0x807D09A0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 992 */
static void bkj_d09a0(GM_CTX) {
    R(0) = gm_u32(R(3) + 992);
    R(3) = BKJ_RO_629C;
    R(4) = 0;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = ld16(base, (R(3) + R(0)));
    hle_search__7fBase_cF6ActorsP7fBase_c(ctx, base); return;
}

/* 0x807D09C0: daBossKoopaJrDemo_c::execute (vtable 0x80955034 + 0x20) */
static void bkj_execute(GM_CTX) {
    I2_FN(0x807D09C0u);
    BL(0x807D09D0u, onExecute__12daBossDemo_cFv_8001CCB0);
    R(3) = 1;
}

/* 0x807D09F0: daBossKoopaJrDemo_c::doDelete (vtable 0x80955034 + 0x14) */
static void bkj_doDelete(GM_CTX) {
    I2_FN(0x807D09F0u);
    BL(0x807D0A00u, onDelete__12daBossDemo_cFv_8001CD10);
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 25452);
    BL(0x807D0A10u, hle_disableDemoControl__7WLClassFb);
    R(3) = 0x80430000u;
    R(0) = 0;
    R(4) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
    R(3) = 1;
    gm_set_u8(R(4) + 3018, (uint8_t)R(0));
}

/* 0x807D0A40: not read further (by use): calls getPlayer__9daPyMng_cFi, bkj_d0810, fn_80052120, isReadyForDemoControlAction__10daPlBase_cFv, justFaceSpecificDirection__10daPlBase_cFi, setAnimePlayWithAnimID__10daPlBase_cFi ..; fields + 864, + 1148 */
static void bkj_d0a40(GM_CTX) {
    I2_FN(0x807D0A40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + 864);
    NV_R(29, 0x80430000u);
    NV_R(30, gm_u32(DAPYDEMOMNG_C_MSPINSTANCE));
    NV_R(31, R(3));
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            NV_R(25, 1);
            NV_R(26, 0);
            for (;;) {
                R(3) = R(26);
                BL(0x807D0B58u, hle_getPlayer__9daPyMng_cFi);
                NV_R(27, R(3));
                R(3) = R(31);
                R(4) = R(26);
                BL(0x807D0B68u, hle_fn_2_63060);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(27);
                    BL(0x807D0B78u, hle_fn_80052120);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(25, 0);
                    }
                    R(3) = R(27);
                    BL(0x807D0B8Cu, hle_isReadyForDemoControlAction__10daPlBase_cFv);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = gm_u32(R(27) + 4308);
                        R(0) = R(0) & 0x1u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(27);
                            R(4) = 0;
                            BL(0x807D0BACu, hle_justFaceSpecificDirection__10daPlBase_cFi);
                            R(3) = R(27);
                            R(4) = 147;
                            BL(0x807D0BB8u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                        }
                    }
                }
                NV_R(26, R(26) + 1);
                if (CMPS(R(26), 4) >= 0) break;
                GM_LOOP();
            }
            if (CMPS(R(25), 0) == 0) {
                R(11) = sp + 48;
                return;
            }
            R(3) = R(30);
            BL(0x807D0BD4u, hle_fn_8005CDD0);
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 48;
                return;
            }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 48;
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = gm_u32(R(3) + 984);
            BL(0x807D0BF4u, hle_search__7fBase_cFUi);
            R(12) = gm_u32(R(3) + 96);
            R(4) = BKJ_BSS_C508;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 48;
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = gm_u32(R(3) + 984);
            BL(0x807D0C24u, hle_search__7fBase_cFUi);
            R(12) = gm_u32(R(3) + 96);
            NV_R(25, R(3));
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0C38u; ppc_call_indirect(ctx, base, ctx->ctr); }
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0C48u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKJ_BSS_93C4;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0C60u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                R(4) = BKJ_RO_6210;
                LFS(1, R(4) + 24);
                BL(0x807D0C7Cu, hle_fn_2_63CD0);
                R(11) = sp + 48;
                return;
            }
            R(12) = gm_u32(R(25) + 96);
            R(3) = R(25);
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0C94u; ppc_call_indirect(ctx, base, ctx->ctr); }
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0CA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKJ_BSS_9404;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0CBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 48;
                return;
            }
            R(3) = gm_u32(R(29) - 25452);
            R(4) = 1;
            BL(0x807D0CD0u, hle_disableDemoControl__7WLClassFb);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 48;
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = D_803526F0;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0CF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 48;
            return;
        }
        R(11) = sp + 48;
        return;
    }
    NV_R(28, R(3) + 1004);
    NV_R(29, BKJ_RO_6210);
    NV_R(27, 1);
    NV_R(26, 0);
    NV_R(30, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(30) - 25440);
        if (CMPS(R(26), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(26);
        BL(0x807D0AB4u, hle_fn_800601E0);
        BL(0x807D0AB8u, hle_getPlayer__9daPyMng_cFi);
        NV_R(25, R(3));
        R(3) = R(26);
        BL(0x807D0AC4u, hle_fn_800601E0);
        R(4) = R(3);
        R(3) = R(31);
        BL(0x807D0AD0u, hle_fn_2_63060);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(25) + 4308);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(25);
                R(4) = R(28);
                R(5) = R(29) + 8;
                BL(0x807D0AF4u, hle_moveInDirection__10daPlBase_cFPfPf);
            } else {
                NV_R(27, 0);
            }
            NV_R(28, R(28) + 4);
        }
        NV_R(26, R(26) + 1);
    }
    if (CMPS(R(27), 0) == 0) {
        R(11) = sp + 48;
        return;
    }
    R(3) = gm_u32(R(31) + 864);
    R(4) = BKJ_RO_6210;
    LFS(0, R(31) + 1148);
    LFS(2, R(4) + 28);
    R(0) = R(3) + 1;
    LFS(1, R(4) + 32);
    gm_set_u32(R(31) + 864, R(0));
    FS(1, F(2) - F(1));
    FS(0, F(0) + F(1));
    STFS(R(31) + 1124, 0);
    R(11) = sp + 48;
}

/* 0x807D0D10: not read further (by use): no calls; fields + 1960 */
static void bkj_d0d10(GM_CTX) {
    R(3) = gm_u32(R(3) + 1960);
}

/* 0x807D0D20: not read further (by use): calls fn_800601E0, getPlayer__9daPyMng_cFi, bkj_d0810, fn_80052120, isReadyForDemoControlAction__10daPlBase_cFv, justFaceSpecificDirection__10daPlBase_cFi ..; fields + 864, + 1136, + 1148, + 1152 */
static void bkj_d0d20(GM_CTX) {
    I2_FN(0x807D0D20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + 864);
    R(4) = 0x80430000u;
    NV_R(29, gm_u32(DAPYDEMOMNG_C_MSPINSTANCE));
    NV_R(31, R(3));
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            NV_R(25, 1);
            NV_R(26, 0);
            NV_R(30, 0x80430000u);
            for (;;) {
                R(0) = gm_u32(R(30) - 25440);
                if (CMPS(R(26), R(0)) >= 0) break;
                GM_LOOP();
                R(3) = R(26);
                BL(0x807D0E68u, hle_fn_800601E0);
                BL(0x807D0E6Cu, hle_getPlayer__9daPyMng_cFi);
                NV_R(27, R(3));
                R(3) = R(26);
                BL(0x807D0E78u, hle_fn_800601E0);
                R(4) = R(3);
                R(3) = R(31);
                BL(0x807D0E84u, hle_fn_2_63060);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(27);
                    BL(0x807D0E94u, hle_fn_80052120);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(25, 0);
                    }
                    R(3) = R(27);
                    BL(0x807D0EA8u, hle_isReadyForDemoControlAction__10daPlBase_cFv);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = gm_u32(R(27) + 4308);
                        R(0) = R(0) & 0x1u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(27);
                            R(4) = 0;
                            BL(0x807D0EC8u, hle_justFaceSpecificDirection__10daPlBase_cFi);
                            R(3) = R(27);
                            R(4) = 147;
                            BL(0x807D0ED4u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                        }
                    }
                }
                NV_R(26, R(26) + 1);
            }
            if (CMPS(R(25), 0) == 0) {
                R(11) = sp + 48;
                return;
            }
            R(3) = R(29);
            BL(0x807D0EF4u, hle_fn_8005CDD0);
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 48;
                return;
            }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 48;
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = gm_u32(R(3) + 984);
            BL(0x807D0F14u, hle_search__7fBase_cFUi);
            R(12) = gm_u32(R(3) + 96);
            R(4) = BKJ_BSS_C640;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0F2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 48;
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = gm_u32(R(3) + 984);
            BL(0x807D0F44u, hle_search__7fBase_cFUi);
            R(12) = gm_u32(R(3) + 96);
            NV_R(25, R(3));
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0F58u; ppc_call_indirect(ctx, base, ctx->ctr); }
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0F68u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKJ_BSS_9494;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0F80u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                R(4) = BKJ_RO_6210;
                LFS(1, R(4) + 24);
                BL(0x807D0F9Cu, hle_fn_2_63CD0);
            }
            R(12) = gm_u32(R(25) + 96);
            R(3) = R(25);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0FB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0FC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = BKJ_BSS_94D4;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D0FD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 48;
                return;
            }
            R(3) = 0x80430000u;
            R(4) = 1;
            R(3) = gm_u32(R(3) - 25452);
            BL(0x807D0FF0u, hle_disableDemoControl__7WLClassFb);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 48;
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = D_803526F0;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D1018u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 48;
            return;
        }
        R(11) = sp + 48;
        return;
    }
    NV_R(28, R(3) + 1004);
    NV_R(29, BKJ_RO_6210);
    NV_R(27, 1);
    NV_R(26, 0);
    NV_R(30, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(30) - 25440);
        if (CMPS(R(26), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(26);
        BL(0x807D0D94u, hle_fn_800601E0);
        BL(0x807D0D98u, hle_getPlayer__9daPyMng_cFi);
        NV_R(25, R(3));
        R(3) = R(26);
        BL(0x807D0DA4u, hle_fn_800601E0);
        R(4) = R(3);
        R(3) = R(31);
        BL(0x807D0DB0u, hle_fn_2_63060);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(25) + 4308);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(25);
                R(4) = R(28);
                R(5) = R(29) + 8;
                BL(0x807D0DD4u, hle_moveInDirection__10daPlBase_cFPfPf);
            } else {
                NV_R(27, 0);
            }
            NV_R(28, R(28) + 4);
        }
        NV_R(26, R(26) + 1);
    }
    R(4) = gm_u32(R(31) + 1136);
    R(3) = BKJ_RO_6210;
    LFS(2, R(4) + 176);
    LFS(1, R(3) + 28);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 32);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (CR_BIT(ctx, 0)) {
            FS(1, F(1) - F(2));
            LFS(0, R(31) + 1148);
            R(3) = R(31) + 1084;
            FS(1, F(0) - F(1));
            STFS(R(31) + 1152, 1);
            BL(0x807D0E30u, hle_fn_800E80C0);
            LFS(0, R(31) + 1152);
            STFS(R(31) + 1120, 0);
        }
    }
    if (CMPS(R(27), 0) == 0) {
        R(11) = sp + 48;
        return;
    }
    R(3) = gm_u32(R(31) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
    R(11) = sp + 48;
}

/* 0x807D1030: not read further (by use): calls fn_800601E0, getPlayer__9daPyMng_cFi, bkj_d0810, fn_80052120, isReadyForDemoControlAction__10daPlBase_cFv, justFaceSpecificDirection__10daPlBase_cFi ..; fields + 864, + 976, + 984, + 1136, + 1148, + 1152 */
static void bkj_d1030(GM_CTX) {
    I2_FN(0x807D1030u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = gm_u32(R(3) + 976);
    NV_R(31, R(3));
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 976, R(0));
    }
    R(0) = gm_u32(R(3) + 864);
    NV_R(29, 0x80430000u);
    NV_R(28, gm_u32(DAPYDEMOMNG_C_MSPINSTANCE));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_33 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_33 = 1;
        }
        if (!skip_33) {
            if (CMPS(R(0), 2) == 0) {
                NV_R(25, 1);
                NV_R(26, 0);
                NV_R(30, 0x80430000u);
                for (;;) {
                    R(0) = gm_u32(R(30) - 25440);
                    if (CMPS(R(26), R(0)) >= 0) break;
                    GM_LOOP();
                    R(3) = R(26);
                    BL(0x807D126Cu, hle_fn_800601E0);
                    BL(0x807D1270u, hle_getPlayer__9daPyMng_cFi);
                    NV_R(27, R(3));
                    R(3) = R(26);
                    BL(0x807D127Cu, hle_fn_800601E0);
                    R(4) = R(3);
                    R(3) = R(31);
                    BL(0x807D1288u, hle_fn_2_63060);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(27);
                        BL(0x807D1298u, hle_fn_80052120);
                        if (CMPS(R(3), 0) != 0) {
                            NV_R(25, 0);
                        }
                        R(3) = R(27);
                        BL(0x807D12ACu, hle_isReadyForDemoControlAction__10daPlBase_cFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u32(R(27) + 4308);
                            R(0) = R(0) & 0x1u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = R(27);
                                R(4) = 0;
                                BL(0x807D12CCu, hle_justFaceSpecificDirection__10daPlBase_cFi);
                                R(3) = R(27);
                                R(4) = 147;
                                BL(0x807D12D8u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                            }
                        }
                    }
                    NV_R(26, R(26) + 1);
                }
                if (CMPS(R(25), 0) == 0) {
                    R(11) = sp + 48;
                    return;
                }
                R(3) = R(28);
                BL(0x807D12F8u, hle_fn_8005CDD0);
                if (CMPS(R(3), 0) == 0) {
                    R(11) = sp + 48;
                    return;
                }
                BL(0x807D1304u, hle_fn_2_63170);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(31) + 984);
                    BL(0x807D1314u, hle_search__7fBase_cFUi);
                    BL(0x807D1318u, hle_fn_4_326F0);
                }
                R(3) = gm_u32(R(31) + 864);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 864, R(0));
                R(11) = sp + 48;
                return;
            }
            if (CMPS(R(0), 3) == 0) {
                R(3) = gm_u32(R(3) + 984);
                BL(0x807D1330u, hle_search__7fBase_cFUi);
                R(12) = gm_u32(R(3) + 96);
                NV_R(25, R(3));
                R(12) = gm_u32(R(12) + 1008);
                ctx->ctr = R(12);
                { ctx->lr = 0x807D1344u; ppc_call_indirect(ctx, base, ctx->ctr); }
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x807D1354u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = BKJ_BSS_94D4;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x807D136Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(29) - 25452);
                    R(4) = 1;
                    BL(0x807D1380u, hle_disableDemoControl__7WLClassFb);
                    R(3) = gm_u32(R(31) + 864);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(31) + 864, R(0));
                }
                BL(0x807D1390u, hle_fn_2_63170);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(25) + 916);
                    R(3) = R(25) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807D13ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = BKJ_BSS_C8BC;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807D13C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) == 0) {
                        R(11) = sp + 48;
                        return;
                    }
                    R(3) = R(31);
                    R(4) = BKJ_RO_6210;
                    LFS(1, R(4) + 24);
                    BL(0x807D13E0u, hle_fn_2_63CD0);
                    R(11) = sp + 48;
                    return;
                }
                R(12) = gm_u32(R(25) + 916);
                R(3) = R(25) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x807D13F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = BKJ_BSS_C880;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x807D1410u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    R(11) = sp + 48;
                    return;
                }
                R(0) = gm_u32(R(25) + 864);
                if (CMPS(R(0), 4) <= 0) {
                    R(11) = sp + 48;
                    return;
                }
                R(3) = R(31);
                R(4) = BKJ_RO_6210;
                LFS(1, R(4) + 36);
                BL(0x807D1438u, hle_fn_2_63CD0);
                R(11) = sp + 48;
                return;
            }
            if (CMPS(R(0), 4) == 0) {
                R(4) = 0x80430000u;
                R(0) = 1;
                gm_set_u8(D_8042A180, (uint8_t)R(0));
                R(4) = D_803526F0;
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807D1460u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(11) = sp + 48;
                return;
            }
            R(11) = sp + 48;
            return;
        }
    }
    if (!skip_33) {
        R(3) = gm_u32(R(3) + 1136);
        R(4) = 3;
        BL(0x807D10A0u, hle_fn_8004DB40);
        if (CMPS(R(3), 0) != 0) {
            R(11) = sp + 48;
            return;
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = 80;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 48;
        return;
    }
    NV_R(28, R(3) + 1004);
    NV_R(29, BKJ_RO_6210);
    NV_R(27, 1);
    NV_R(26, 0);
    NV_R(30, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(30) - 25440);
        if (CMPS(R(26), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(26);
        BL(0x807D10E4u, hle_fn_800601E0);
        BL(0x807D10E8u, hle_getPlayer__9daPyMng_cFi);
        NV_R(25, R(3));
        R(3) = R(26);
        BL(0x807D10F4u, hle_fn_800601E0);
        R(4) = R(3);
        R(3) = R(31);
        BL(0x807D1100u, hle_fn_2_63060);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(25) + 4308);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            int skip_35 = 0;
            int skip_36 = 0;
            if (!CR_BIT(ctx, 2)) {
                BL(0x807D1118u, hle_fn_2_63170);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = gm_u32(R(31) + 976);
                    if (CMPS(R(0), 0) != 0) {
                        skip_35 = 1;
                    }
                }
                if (!skip_35) {
                    R(3) = R(25);
                    R(4) = R(28);
                    R(5) = R(29) + 8;
                    BL(0x807D113Cu, hle_moveInDirection__10daPlBase_cFPfPf);
                    skip_36 = 1;
                }
            }
            if (!skip_36) {
                NV_R(27, 0);
            }
            NV_R(28, R(28) + 4);
        }
        NV_R(26, R(26) + 1);
    }
    BL(0x807D115Cu, hle_fn_2_63170);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(31) + 1136);
            R(4) = 1;
            R(3) = R(3) + 3748;
            BL(0x807D1180u, unsetPermanentForcedButtons__14dPlayerInput_cFUi_8005E930);
        } else {
            R(3) = gm_u32(R(31) + 1136);
            R(4) = 1;
            R(3) = R(3) + 3748;
            BL(0x807D1194u, setPermanentForcedButtons__14dPlayerInput_cFUi_8005E910);
        }
    }
    BL(0x807D1198u, hle_fn_2_63170);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_34 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + 1136);
        R(3) = BKJ_RO_6210;
        LFS(2, R(4) + 176);
        LFS(1, R(3) + 28);
        cr_fcmp(ctx, 0, F(2), F(1));
        if (!CR_BIT(ctx, 0)) {
            skip_34 = 1;
        }
        if (!skip_34) {
            LFS(0, R(3) + 32);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (!CR_BIT(ctx, 0)) {
                skip_34 = 1;
            }
            if (!skip_34) {
                FS(1, F(1) - F(2));
                LFS(0, R(31) + 1148);
                R(3) = R(31) + 1084;
                FS(1, F(0) - F(1));
                STFS(R(31) + 1152, 1);
                BL(0x807D11E0u, hle_fn_800E80C0);
                LFS(0, R(31) + 1152);
                STFS(R(31) + 1120, 0);
                skip_34 = 1;
            }
        }
    }
    if (!skip_34) {
        R(4) = gm_u32(R(31) + 1136);
        R(3) = BKJ_RO_6210;
        LFS(2, R(4) + 176);
        LFS(1, R(3) + 40);
        cr_fcmp(ctx, 0, F(2), F(1));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(3) + 44);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (CR_BIT(ctx, 0)) {
                FS(1, F(1) - F(2));
                LFS(0, R(31) + 1148);
                R(3) = R(31) + 1084;
                FS(1, F(0) - F(1));
                STFS(R(31) + 1152, 1);
                BL(0x807D122Cu, hle_fn_800E80C0);
                LFS(0, R(31) + 1152);
                STFS(R(31) + 1120, 0);
            }
        }
    }
    if (CMPS(R(27), 0) == 0) {
        R(11) = sp + 48;
        return;
    }
    R(3) = gm_u32(R(31) + 864);
    R(0) = 20;
    gm_set_u32(R(31) + 976, R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
    R(11) = sp + 48;
}

/* 0x807D1480: not read further (by use): calls fn_8015F470, bkp_c98a0, hle_fn_800E7DE0, hle_fn_800E80C0, bkj_d0920, hle_fn_800E7ED0; fields + 992, + 1140, + 1156 */
static void bkj_d1480(GM_CTX) {
    I2_FN(0x807D1480u);
    FU(2) = FU(1);
    R(4) = 0x80930000u;
    LFS(1, F_1_6280);
    NV_R(31, R(3));
    R(3) = R(3) + 1156;
    BL(0x807D14A8u, fn_8015F470);
    LFS(1, R(31) + 1156);
    R(3) = R(31) + 1096;
    R(4) = R(31) + 1100;
    BL(0x807D14B8u, hle_fn_2_5C0F0);
    R(3) = R(31) + 1084;
    BL(0x807D14C0u, hle_fn_800E7DE0);
    LFS(1, R(31) + 1156);
    R(3) = R(31) + 1120;
    R(4) = R(31) + 1124;
    BL(0x807D14D0u, hle_fn_2_5C0F0);
    R(3) = R(31) + 1084;
    BL(0x807D14D8u, hle_fn_800E80C0);
    R(0) = gm_u32(R(31) + 992);
    if (CMPS(R(0), 2) == 0) {
        BL(0x807D14E8u, hle_fn_2_63170);
        if (CMPS(R(3), 0) == 0) {
            R(4) = 0x80930000u;
            LFS(2, R(31) + 1140);
            LFS(0, F_32_6298);
            R(3) = R(31) + 1104;
            LFS(1, R(31) + 1156);
            R(4) = R(31) + 1108;
            FS(0, F(2) - F(0));
            STFS(R(31) + 1108, 0);
            BL(0x807D1514u, hle_fn_2_5C0F0);
            R(3) = R(31) + 1084;
            BL(0x807D151Cu, hle_fn_800E7ED0);
        }
    }
}

/* 0x807D1530: (empty; no StateID or vtable here refers to it) (by use) */
static void bkj_noop_d1530(GM_CTX) {
    return;
}

/* 0x807D1540: (empty; no StateID or vtable here refers to it) (by use) */
static void bkj_noop_d1540(GM_CTX) {
    return;
}

/* 0x807D1550: not read further (by use): no calls; fields + 992 */
static void bkj_d1550(GM_CTX) {
    R(0) = gm_u32(R(3) + 992);
    if (CMPS(R(0), 3) == 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = BKJ_SID_DEMOAFTERJRCBATTLE;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    executeState_Ready__12daBossDemo_cFv_8001CF70(ctx, base); return;
}

/* 0x807D1580: not read further (by use): calls fn_800601E0, getPlayer__9daPyMng_cFi, bkj_d0920, hle_fn_800E80C0, hle_fn_800E7DE0, hle_fn_800E7ED0; fields + 992, + 1144, + 1148, + 1152 */
static void bkj_d1580(GM_CTX) {
    I2_FN(0x807D1580u);
    NV_R(31, BKJ_RO_6210);
    NV_R(30, R(3));
    R(3) = 0;
    BL(0x807D15B0u, hle_fn_800601E0);
    BL(0x807D15B4u, hle_getPlayer__9daPyMng_cFi);
    gm_set_u32(R(30) + 1136, R(3));
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(30) + 992);
    R(3) = gm_u32(R(3) - 25088);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    LFS(0, R(3) + 60);
    STFS(R(30) + 1152, 0);
    STFS(R(30) + 1148, 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x807D15DCu, hle_fn_2_63170);
        if (CMPS(R(3), 0) != 0) {
            LFS(31, R(31) + 152);
        } else {
            LFS(0, R(31) + 160);
            STFS(R(30) + 1144, 0);
            LFS(31, R(31) + 156);
            STFS(R(30) + 1140, 0);
        }
        R(0) = 0;
        gm_set_u32(R(30) + 864, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(30) + 864, R(0));
        LFS(31, R(31) + 152);
    }
    LFS(1, R(30) + 1152);
    R(3) = R(30) + 1084;
    BL(0x807D1620u, hle_fn_800E80C0);
    LFS(0, R(30) + 1148);
    FU(1) = FU(31);
    LFS(2, R(30) + 1152);
    R(3) = R(30) + 1084;
    STFS(R(30) + 1124, 0);
    STFS(R(30) + 1120, 2);
    BL(0x807D163Cu, hle_fn_800E7DE0);
    R(0) = gm_u32(R(30) + 992);
    LFS(0, R(31) + 148);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    STFS(R(30) + 1096, 31);
    STFS(R(30) + 1100, 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x807D1658u, hle_fn_2_63170);
        if (CMPS(R(3), 0) == 0) {
            LFS(1, R(30) + 1144);
            R(3) = R(30) + 1084;
            BL(0x807D166Cu, hle_fn_800E7ED0);
            LFS(0, R(30) + 1144);
            STFS(R(30) + 1104, 0);
        }
    }
}

/* 0x807D16A0: (empty; no StateID or vtable here refers to it) (by use) */
static void bkj_noop_d16a0(GM_CTX) {
    return;
}

/* 0x807D16B0: not read further (by use): calls bkj_d0d20, bkj_d1030, bkj_d0d20; fields + 992 */
static void bkj_d16b0(GM_CTX) {
    R(0) = gm_u32(R(3) + 992);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            hle_fn_2_63570(ctx, base); return;
            hle_fn_2_63880(ctx, base);
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            hle_fn_2_63880(ctx, base);
            return;
        }
        return;
    }
    hle_fn_2_63290(ctx, base); return;
    hle_fn_2_63570(ctx, base); return;
    hle_fn_2_63880(ctx, base); return;
}

/* 0x807D16DC: (empty; no StateID or vtable here refers to it) (by use) */
static void bkj_noop_d16dc(GM_CTX) {
    return;
}

/* 0x807D16E0: not read further (by use): calls beginState_BattleIn__12daBossDemo_cFv */
static void bkj_d16e0(GM_CTX) {
    I2_FN(0x807D16E0u);
    BL(0x807D16F0u, beginState_BattleIn__12daBossDemo_cFv_8001D090);
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24816);
    gm_set_u32(R(3) + 348, R(0));
}

/* 0x807D1710: (empty; no StateID or vtable here refers to it) (by use) */
static void bkj_noop_d1710(GM_CTX) {
    return;
}

/* 0x807D1720: not read further (by use): no calls; fields + 980 */
static void bkj_d1720(GM_CTX) {
    R(0) = gm_u32(R(3) + 980);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = BKJ_SID_BATTLEEDDEMO;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D1744: (empty; no StateID or vtable here refers to it) (by use) */
static void bkj_noop_d1744(GM_CTX) {
    return;
}

/* 0x807D1750: not read further (by use): calls fn_8001CD20, fn_8005CB70, demoControlAllPlayers__7WLClassFv, search__7fBase_cF6ActorsP7fBase_c; fields + 992 */
static void bkj_d1750(GM_CTX) {
    I2_FN(0x807D1750u);
    NV_R(29, R(3));
    BL(0x807D1770u, fn_8001CD20);
    R(3) = 0x80430000u;
    NV_R(30, 1);
    R(4) = gm_u32(STAGETIMER_P);
    R(3) = 0x80430000u;
    NV_R(31, 0x80430000u);
    gm_set_u8(R(4) + 12, (uint8_t)R(30));
    R(3) = gm_u32(R(3) - 24816);
    gm_set_u32(R(3) + 348, R(30));
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    BL(0x807D1798u, hle_fn_8005CB70);
    R(0) = gm_u32(R(29) + 992);
    gm_set_u32(R(29) + 864, R(30));
    if (CMPS(R(0), 1) == 0) {
        R(3) = gm_u32(R(31) - 25452);
        BL(0x807D17B0u, hle_demoControlAllPlayers__7WLClassFv);
        R(3) = 299;
        R(4) = 0;
        BL(0x807D17BCu, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(30, R(3));
        NV_R(31, 0x809A0000u);
        for (;;) {
            if (CMPS(R(30), 0) == 0) break;
            GM_LOOP();
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(4) = R(31) - 26192;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D17E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(30);
            R(3) = 299;
            BL(0x807D17ECu, hle_search__7fBase_cF6ActorsP7fBase_c);
            NV_R(30, R(3));
        }
    }
}

/* 0x807D1820: (empty; no StateID or vtable here refers to it) (by use) */
static void bkj_noop_d1820(GM_CTX) {
    return;
}

/* 0x807D1830: not read further (by use): calls bkj_d0810, getPlayer__9daPyMng_cFi, setFlag__10daPlBase_cFi, fn_8005CC00, fn_80102220, sub_8019C390_8019C250 ..; fields + 864, + 976, + 992, + 1056 */
static void bkj_d1830(GM_CTX) {
    I2_FN(0x807D1830u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = gm_u32(R(3) + 976);
    NV_R(31, R(3));
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 976, R(0));
    }
    NV_R(28, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(28);
        BL(0x807D186Cu, hle_fn_2_63060);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(28);
            BL(0x807D187Cu, hle_getPlayer__9daPyMng_cFi);
            R(4) = 141;
            BL(0x807D1884u, hle_setFlag__10daPlBase_cFi);
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(31) + 864);
    if (CMPU(R(4), 0x15u) > 0) {
        R(11) = sp + 32;
        return;
    }
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = BKJ_DATA_4FA8;
    R(3) = gm_u32(R(3) + R(0));
    ctx->ctr = R(3);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x807D18B4u: {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25452);
        BL(0x807D18C0u, hle_fn_8005CC00);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 32;
            return;
        }
        BL(0x807D18CCu, hle_fn_80102220);
        R(0) = 70;
        gm_set_u32(R(31) + 976, R(0));
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24816);
        R(0) = 1;
        gm_set_u32(R(3) + 348, R(0));
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 32;
        return;
    }
    case 0x807D18F4u: {
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 32;
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 2;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x807D1910u, sub_8019C390_8019C250);
        NV_R(29, R(31));
        NV_R(28, 0);
        for (;;) {
            R(3) = R(28);
            BL(0x807D1920u, hle_getPlayer__9daPyMng_cFi);
            NV_R(30, R(3));
            R(3) = R(31);
            R(4) = R(28);
            BL(0x807D1930u, hle_fn_2_63060);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                R(4) = 2;
                BL(0x807D1944u, hle_setAnimePlayStandardType__10daPlBase_cFi);
                LFS(0, R(30) + 176);
                STFS(R(29) + 1064, 0);
            }
            NV_R(28, R(28) + 1);
            NV_R(29, R(29) + 4);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = 260;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 32;
        return;
    }
    case 0x807D1974u: {
        NV_R(28, 0);
        for (;;) {
            R(3) = R(28);
            BL(0x807D1980u, hle_getPlayer__9daPyMng_cFi);
            NV_R(30, R(3));
            R(3) = R(31);
            R(4) = R(28);
            BL(0x807D1990u, hle_fn_2_63060);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(30) + 3560);
                R(3) = gm_u32(R(3) + 4);
                R(0) = gm_u32(R(3) + 340);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = gm_u32(R(31) + 864);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(31) + 864, R(0));
                    R(11) = sp + 32;
                    return;
                }
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        R(11) = sp + 32;
        return;
    }
    case 0x807D19CCu: {
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 32;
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
        BL(0x807D19FCu, GameMgrBossEndFunc_8001CDB0);
        R(3) = gm_u32(R(31) + 864);
        R(0) = 40;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 32;
        return;
    }
    case 0x807D1A14u: {
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 32;
            return;
        }
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23768);
        R(0) = gm_u32(R(3) + 1092);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 32;
            return;
        }
        R(3) = R(31);
        BL(0x807D1A3Cu, hle_fn_2_630F0);
        R(0) = cntlzw(R(3));
        R(3) = R(31);
        R(4) = rotl32(R(0), 27) & 0x7FFFFFFu;
        BL(0x807D1A4Cu, fn_8001CE60);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(4) = gm_u32(R(31) + 864);
        R(0) = R(0) | R(3);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (v_ >> 31); }
        R(0) = R(4) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(3) = R(3) & 0x3Cu;
        gm_set_u32(R(31) + 976, R(3));
        R(11) = sp + 32;
        return;
    }
    case 0x807D1A70u: {
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 32;
            return;
        }
        R(3) = R(31);
        BL(0x807D1A84u, hle_fn_2_630F0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 30;
            R(0) = 20;
            gm_set_u32(R(31) + 976, R(3));
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 32;
            return;
        }
        R(4) = gm_u32(R(31) + 992);
        if (CMPS(R(4), 2) == 0) {
            NV_R(28, 0);
            for (;;) {
                R(3) = R(28);
                BL(0x807D1AB8u, hle_getPlayer__9daPyMng_cFi);
                if (CMPS(R(3), 0) != 0) {
                    R(4) = 85;
                    BL(0x807D1AC8u, hle_setFlag__10daPlBase_cFi);
                }
                NV_R(28, R(28) + 1);
                if (CMPS(R(28), 4) >= 0) break;
                GM_LOOP();
            }
            R(3) = 0x80430000u;
            R(4) = 8;
            R(3) = gm_u32(R(3) - 24640);
            R(5) = 0;
            BL(0x807D1AE8u, hle_fn_800D0010);
            R(3) = 0x80430000u;
            R(0) = 0;
            gm_set_u32(D_80429010, R(0));
            R(11) = sp + 32;
            return;
        }
        R(3) = gm_u32(R(31) + 1056);
        BL(0x807D1B00u, hle_fn_2_A9870);
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 32;
        return;
    }
    case 0x807D1B10u: {
        NV_R(29, R(31));
        NV_R(27, 0);
        NV_R(30, 1);
        for (;;) {
            R(3) = R(27);
            BL(0x807D1B24u, hle_getPlayer__9daPyMng_cFi);
            NV_R(26, R(3));
            R(3) = R(31);
            R(4) = R(27);
            BL(0x807D1B34u, hle_fn_2_63060);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(26) + 176);
                LFS(0, R(29) + 1064);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    NV_R(28, R(31) + R(27));
                    R(0) = gm_u8(R(28) + 1080);
                    if (CMPS(R(0), 0) == 0) {
                        R(12) = gm_u32(R(26) + 96);
                        R(3) = R(26);
                        R(4) = 66;
                        R(5) = 0;
                        R(12) = gm_u32(R(12) + 1076);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x807D1B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        gm_set_u8(R(28) + 1080, (uint8_t)R(30));
                    }
                }
            }
            NV_R(27, R(27) + 1);
            NV_R(29, R(29) + 4);
            if (CMPS(R(27), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(31) + 1056);
        BL(0x807D1B94u, hle_fn_2_A98D0);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 32;
            return;
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 32;
        return;
    }
    case 0x807D1BACu: {
        R(0) = R(4) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 32;
        return;
    }
    case 0x807D1BB8u: {
        R(3) = 3;
        R(4) = 0;
        R(5) = 0;
        R(6) = 5;
        BL(0x807D1BCCu, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
        R(11) = sp + 32;
        return;
    }
    case 0x807D1BD0u: {
        R(0) = R(4) + 1;
        gm_set_u32(R(31) + 864, R(0));
        R(11) = sp + 32;
        return;
    }
    case 0x807D1BDCu: {
        R(3) = 3;
        R(4) = 0;
        R(5) = 0;
        R(6) = 4;
        BL(0x807D1BF0u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
    }
    case 0x807D1BF0u: {
        R(11) = sp + 32;
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x807D1C10: daBossKoopaJrDemo_c::initializeState_DemoAfterJrCBattle (its StateID's, sinit) */
static void bkj_initializeState_DemoAfterJrCBattle(GM_CTX) {
    I2_FN(0x807D1C10u);
    R(4) = 0x80430000u;
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, 0);
    NV_R(30, 1);
    NV_R(29, R(3));
    R(4) = gm_u32(R(4) - 25272);
    gm_set_u8(R(4) + 3018, (uint8_t)R(30));
    R(4) = 400;
    R(3) = gm_u32(D_8042A328);
    gm_set_u8(R(3) + 1106, (uint8_t)R(31));
    R(3) = gm_u32(STAGETIMER_P);
    BL(0x807D1C5Cu, fn_800E3910);
    R(3) = R(29);
    BL(0x807D1C64u, hle_fn_2_62C10);
    gm_set_u32(R(29) + 976, R(31));
    gm_set_u32(R(29) + 864, R(30));
}

/* 0x807D1C90: daBossKoopaJrDemo_c::finalizeState_DemoAfterJrCBattle (its StateID's, sinit) */
static void bkj_finalizeState_DemoAfterJrCBattle(GM_CTX) {
    return;
}

/* 0x807D1CA0: daBossKoopaJrDemo_c::executeState_DemoAfterJrCBattle (its StateID's, sinit) */
static void bkj_executeState_DemoAfterJrCBattle(GM_CTX) {
    I2_FN(0x807D1CA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 976);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 976, R(0));
    }
    R(3) = 0x80430000u;
    R(4) = 787;
    R(3) = gm_u32(R(3) - 25244);
    R(5) = 0;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D1CF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 864);
    if (CMPU(R(4), 0xCu) > 0) {
        return;
    }
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = BKJ_DATA_5000;
    R(3) = gm_u32(R(3) + R(0));
    ctx->ctr = R(3);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x807D1D18u: {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25452);
        BL(0x807D1D24u, hle_demoControlAllPlayers__7WLClassFv);
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D1D34u: {
        R(3) = gm_u32(R(31) + 1060);
        BL(0x807D1D3Cu, hle_fn_2_1210B0);
        R(4) = 0x80430000u;
        R(3) = gm_u32(R(31) + 1060);
        R(4) = gm_u32(R(4) - 25440);
        R(0) = R(4) - 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(31) + R(0);
        R(4) = gm_u32(R(4) + 1032);
        BL(0x807D1D5Cu, hle_fn_2_121170);
        R(3) = gm_u32(R(31) + 864);
        R(0) = 150;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D1D74u: {
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(4) = 0x80930000u;
        R(3) = R(31);
        LFS(0, F_1_6280);
        STFS(R(31) + 1052, 0);
        BL(0x807D1D94u, hle_fn_2_62CF0);
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D1DA4u: {
        LFS(1, R(31) + 1052);
        R(4) = BKJ_RO_6210;
        R(3) = R(31) + 1048;
        LFS(2, R(4) + 80);
        BL(0x807D1DBCu, fn_8015F470);
        R(3) = 0x80430000u;
        LFS(0, R(31) + 1048);
        R(4) = gm_u32(DBG_C_M_BG_P);
        R(3) = R(31);
        R(4) = R(4) + 0x90000u;
        STFS(R(4) + 272, 0);
        BL(0x807D1DD8u, hle_fn_2_62EE0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(31);
        BL(0x807D1DE8u, hle_fn_2_62F30);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D1E00u: {
        LFS(1, R(31) + 1052);
        R(4) = BKJ_RO_6210;
        R(3) = R(31) + 1048;
        LFS(2, R(4) + 80);
        BL(0x807D1E18u, fn_8015F470);
        R(3) = 0x80430000u;
        LFS(0, R(31) + 1048);
        R(3) = gm_u32(R(3) - 25136);
        NV_R(30, 1);
        NV_R(29, 0);
        R(3) = R(3) + 0x90000u;
        STFS(R(3) + 272, 0);
        for (;;) {
            R(3) = R(29);
            BL(0x807D1E3Cu, hle_getPlayer__9daPyMng_cFi);
            NV_R(28, R(3));
            R(3) = R(31);
            R(4) = R(29);
            BL(0x807D1E4Cu, hle_fn_2_63060);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(28);
                BL(0x807D1E5Cu, hle_isReadyForDemoControlAction__10daPlBase_cFv);
                if (CMPS(R(3), 0) == 0) {
                    NV_R(30, 0);
                }
            }
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), 4) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(30), 0) == 0) {
            return;
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = 30;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D1E94u: {
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(3) = gm_u32(R(31) + 1056);
        R(4) = BKJ_BSS_9BEC;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D1EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 864);
        R(0) = 30;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D1ED4u: {
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        NV_R(28, 0);
        for (;;) {
            R(3) = R(28);
            BL(0x807D1EECu, hle_getPlayer__9daPyMng_cFi);
            NV_R(29, R(3));
            R(3) = R(31);
            R(4) = R(28);
            BL(0x807D1EFCu, hle_fn_2_63060);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(29);
                R(4) = 165;
                BL(0x807D1F10u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                R(0) = gm_u32(R(31) + 1136);
                if (CMPU(R(29), R(0)) == 0) {
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(4) = 67;
                    R(5) = 0;
                    R(12) = gm_u32(R(12) + 1076);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807D1F38u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(31) + 1060);
        R(4) = gm_u32(R(31) + 1056);
        BL(0x807D1F50u, hle_fn_2_121170);
        R(3) = gm_u32(R(31) + 1060);
        R(0) = gm_u32(R(3) + 288);
        R(0) = R(0) & 0xFFFFFFF7u;
        gm_set_u32(R(3) + 288, R(0));
        R(3) = gm_u32(R(31) + 1056);
        R(0) = gm_u32(R(3) + 288);
        R(0) = R(0) | 0x8u;
        gm_set_u32(R(3) + 288, R(0));
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D1F80u: {
        NV_R(28, 0);
        for (;;) {
            R(3) = R(28);
            BL(0x807D1F8Cu, hle_getPlayer__9daPyMng_cFi);
            NV_R(29, R(3));
            R(3) = R(31);
            R(4) = R(28);
            BL(0x807D1F9Cu, hle_fn_2_63060);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(29);
                BL(0x807D1FACu, hle_isReadyForDemoControlAction__10daPlBase_cFv);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(29);
                    R(4) = 166;
                    BL(0x807D1FC0u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                }
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(31) + 1060);
        R(4) = gm_u32(R(31) + 1056);
        R(6) = sp + 8;
        LFS(2, R(3) + 176);
        R(5) = BKJ_RO_6210;
        LFS(3, R(4) + 176);
        LFS(1, R(4) + 172);
        FS(3, F(3) - F(2));
        LFS(0, R(3) + 172);
        LFS(2, R(4) + 180);
        FS(1, F(1) - F(0));
        STFS(sp + 12, 3);
        LFS(0, R(3) + 180);
        STFS(sp + 8, 1);
        FS(1, F(2) - F(0));
        LFS(0, R(5) + 76);
        { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        STFS(sp + 16, 1);
        { double a_ = frsp(F(2) * F(2)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(1) * F(1) + F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1] + ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(F(1) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        BL(0x807D2030u, hle_fn_2_121150);
        R(3) = gm_u32(R(31) + 864);
        R(0) = 20;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D2048u: {
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(3) = R(31);
        BL(0x807D205Cu, hle_fn_2_62E20);
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D206Cu: {
        R(3) = gm_u32(R(31) + 1136);
        BL(0x807D2074u, hle_isReadyForDemoControlAction__10daPlBase_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        NV_R(28, 0);
        for (;;) {
            R(3) = R(28);
            BL(0x807D2088u, hle_getPlayer__9daPyMng_cFi);
            NV_R(29, R(3));
            R(3) = R(31);
            R(4) = R(28);
            BL(0x807D2098u, hle_fn_2_63060);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(29);
                R(4) = 167;
                BL(0x807D20ACu, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(31) + 1136);
        R(4) = 68;
        R(5) = 0;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 1076);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D20D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D20E4u: {
        R(3) = gm_u32(R(31) + 1136);
        R(4) = BKJ_RO_6210;
        R(3) = gm_u32(R(3) + 3560);
        LFS(1, R(4) + 92);
        R(3) = gm_u32(R(3) + 4);
        R(3) = R(3) + 40;
        BL(0x807D2104u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        NV_R(28, 0);
        for (;;) {
            R(3) = R(28);
            BL(0x807D2118u, hle_getPlayer__9daPyMng_cFi);
            NV_R(29, R(3));
            R(3) = R(31);
            R(4) = R(28);
            BL(0x807D2128u, hle_fn_2_63060);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(29);
                R(4) = 168;
                BL(0x807D213Cu, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = 90;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D2160u: {
        R(0) = gm_u32(R(31) + 976);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = R(4) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x807D2178u: {
        R(3) = 3;
        R(4) = 0;
        R(5) = 0;
        R(6) = 5;
        BL(0x807D218Cu, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x807D21B0: (empty; no StateID or vtable here refers to it) (by use) */
static void bkj_noop_d21b0(GM_CTX) {
    return;
}

/* 0x807D21C0: daBossKoopaJrDemo_c::dtor (vtable 0x80955034 + 0x48) */
static void bkj_dtor(GM_CTX) {
    I2_FN(0x807D21C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1084;
        BL(0x807D21F0u, hle_fn_800E7C70);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x807D2204u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807D2214u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807D2230: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bkj_sinit(GM_CTX) {
    I2_FN(0x807D2230u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 240;
    R(4) = BKJ_RO_6210;
    R(3) = 0x80430000u;
    NV_R(28, BKJ_DATA_4F38);
    LFS(2, R(4) + 164);
    R(6) = R(28) + 16;
    LFS(1, R(4) + 168);
    LFS(0, R(4) + 172);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(27, BKJ_BSS_6E00);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_BKJ_D26D0;
    R(5) = R(27) + 0;
    STFS(sp + 188, 2);
    R(3) = 0;
    STFS(sp + 192, 1);
    STFS(sp + 196, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x807D22A4u, __register_global_object_8076D820);
    R(5) = R(28) + 568;
    R(4) = R(28) + 580;
    R(3) = R(28) + 592;
    R(6) = 0x80430000u;
    R(12) = gm_u32(OBJ_INIT_G);
    NV_R(24, R(28) + 748);
    R(11) = gm_u32(R(28) + 568);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 580);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 592);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(27) + 12, R(12));
    gm_set_u32(sp + 152, R(11));
    gm_set_u32(sp + 156, R(10));
    gm_set_u32(sp + 160, R(9));
    gm_set_u32(sp + 164, R(8));
    gm_set_u32(sp + 168, R(7));
    gm_set_u32(sp + 172, R(6));
    gm_set_u32(sp + 176, R(5));
    gm_set_u32(sp + 180, R(4));
    gm_set_u32(sp + 184, R(0));
    BL(0x807D230Cu, hle_fn_2_65030);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(27) + 28;
    BL(0x807D231Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 28;
    NV_R(24, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(11) = gm_u32(sp + 184);
    NV_R(30, BKJ_DATA_52F8);
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    NV_R(31, 0x807D0000u);
    R(8) = gm_u32(sp + 172);
    NV_R(29, BKJ_DATA_532C);
    R(7) = gm_u32(sp + 152);
    R(4) = R(31) + 10064;
    R(6) = gm_u32(sp + 156);
    R(5) = R(27) + 16;
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 28, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807D2390u, __register_global_object_8076D820);
    R(5) = R(28) + 604;
    R(4) = R(28) + 616;
    R(3) = R(28) + 628;
    R(11) = gm_u32(R(28) + 604);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 784);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 616);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 628);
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
    BL(0x807D23ECu, hle_fn_2_65020);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 92;
    BL(0x807D23FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 92;
    NV_R(24, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 10064;
    R(11) = gm_u32(sp + 148);
    R(5) = R(27) + 80;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 92, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807D245Cu, __register_global_object_8076D820);
    R(5) = R(28) + 640;
    R(4) = R(28) + 652;
    R(3) = R(28) + 664;
    R(11) = gm_u32(R(28) + 640);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 828);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 652);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 664);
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
    BL(0x807D24B8u, hle_fn_2_65010);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(27) + 156;
    BL(0x807D24C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 156;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 10064;
    R(11) = gm_u32(sp + 112);
    R(5) = R(27) + 144;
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
    gm_set_u32(R(27) + 156, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x807D2528u, __register_global_object_8076D820);
    R(5) = R(28) + 676;
    R(4) = R(28) + 688;
    R(3) = R(28) + 700;
    R(11) = gm_u32(R(28) + 676);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 868);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 688);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 700);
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
    BL(0x807D2584u, hle_fn_2_65000);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 220;
    BL(0x807D2594u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 220;
    NV_R(26, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 10064;
    R(11) = gm_u32(sp + 76);
    R(5) = R(27) + 208;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 220, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807D25F4u, __register_global_object_8076D820);
    R(3) = R(28) + 712;
    R(6) = R(28) + 724;
    R(5) = R(28) + 736;
    NV_R(26, gm_u32(R(28) + 712));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 912;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 288;
    R(10) = gm_u32(R(28) + 724);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 736);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(26));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x807D2654u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 288;
    NV_R(26, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(4) = D_807D26F0;
    R(10) = gm_u32(sp + 20);
    R(5) = R(27) + 272;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(27) + 288, R(29));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807D26B4u, __register_global_object_8076D820);
    R(11) = sp + 240;
}

/* 0x807D26D0: not read further (by use): calls __destroy_arr */
static void bkj_d26d0(GM_CTX) {
    R(3) = BKJ_DATA_4F48;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x807D27B0: not read further (by use): no calls */
static void bkj_d27b0(GM_CTX) {
    R(3) = D_80352730;
}

/* 0x807D27C0: not read further (by use): no calls */
static void bkj_d27c0(GM_CTX) {
    R(3) = D_803526F0;
}

/* 0x807D27D0: not read further (by use): no calls */
static void bkj_d27d0(GM_CTX) {
    R(3) = D_803526B0;
}

/* 0x807D27E0: not read further (by use): no calls */
static void bkj_d27e0(GM_CTX) {
    R(3) = D_80352670;
}

/* 0x807D2AD0: the profile's build (AC_BOSS_KOOPA_RUBBLE): new daBossKoopaRubble_c, its constructor inlined (the vtable 0x80955438) */
static void kru_build(GM_CTX) {
    I2_FN(0x807D2AD0u);
    R(3) = 1328;
    BL(0x807D2AF0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807D2B00u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = KRU_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807D2B14u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x807D2B24u, hle_fn_8016A2F0);
        NV_R(29, R(30) + 1028);
        R(3) = R(29);
        BL(0x807D2B30u, hle___ct__Q23EGG6EffectFv);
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

/* 0x807D2B80: not read further (by use): no calls */
static void kru_d2b80(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807D2B90: not read further (by use): no calls */
static void kru_d2b90(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807D2BA0: not read further (by use): no calls */
static void kru_d2ba0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807D2BB0: not read further (by use): no calls */
static void kru_d2bb0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807D2BC0: daBossKoopaRubble_c::create (vtable 0x80955438 + 0x8) */
static void kru_create(GM_CTX) {
    I2_FN(0x807D2BC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x807D2BD8u, hle_fn_2_65500);
    R(3) = 0x80930000u;
    LFS(1, R(31) + AC_POS_Z);
    LFS(0, F_1500);
    cr_fcmp(ctx, 0, F(1), F(0));
    int skip_37 = 0;
    if (CR_BIT(ctx, 0)) {
        R(3) = KRU_DATA_53C8;
        LFS(0, R(3) + 40);
        skip_37 = 1;
    }
    if (!skip_37) {
        if (CR_BIT(ctx, 1)) {
            R(3) = KRU_DATA_53C8;
            LFS(0, R(3) + 44);
            skip_37 = 1;
        }
        if (!skip_37) {
            R(3) = 0x80930000u;
            LFS(0, F_1_62E4);
        }
    }
    R(0) = 0;
    STFS(R(31) + AC_SCALE_X, 0);
    R(5) = KRU_DATA_53C8;
    R(3) = R(31) + 916;
    STFS(R(31) + AC_SCALE_Y, 0);
    R(4) = KRU_SID_WAIT;
    STFS(R(31) + AC_SCALE_Z, 0);
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    LFS(2, R(5) + 4);
    STFS(R(31) + 208, 2);
    LFS(1, R(5) + 8);
    STFS(R(31) + 212, 1);
    LFS(0, R(5) + 12);
    STFS(R(31) + 216, 0);
    LFS(0, R(5) + 20);
    LFS(3, R(5) + 16);
    STFS(R(31) + 792, 3);
    STFS(R(31) + 800, 2);
    STFS(R(31) + 804, 1);
    STFS(R(31) + 796, 0);
    R(12) = gm_u32(R(31) + 916);
    STFS(sp + 8, 3);
    R(12) = gm_u32(R(12) + 24);
    STFS(sp + 12, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D2C90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807D2CB0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv; fields + 4 (by use) */
static void kru_createModel_2cb0(GM_CTX) {
    I2_FN(0x807D2CB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, KRU_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807D2CECu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x807D2D04u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + FB_PARAM);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(31) + 48;
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        R(4) = R(31) + 80;
        if (CR_BIT(ctx, 2)) {
            R(4) = R(31) + 64;
        }
    }
    BL(0x807D2D34u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807D2D54u, hle_fn_8016A3A0);
    R(3) = R(30) + 1008;
    BL(0x807D2D5Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x807D2D64u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807D2D80: daBossKoopaRubble_c::execute (vtable 0x80955438 + 0x20) */
static void kru_execute(GM_CTX) {
    I2_FN(0x807D2D80u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807D2DA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807D2DB0u, hle_fn_2_65630);
    R(4) = gm_u32(R(31) + 1024);
    R(3) = 1;
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 1024, R(0));
}

/* 0x807D2DE0: probably the model's matrix (setDrawMatrix / calcWorld); calls setScale__Q23m3d5mdl_cFP7Point3d, Actor_GetVec3WithValuesAdded, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs ..; fields + 256, + 258, + 260 (by use) */
static void kru_calcModel_2de0(GM_CTX) {
    I2_FN(0x807D2DE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807D2E00u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(4) = R(31);
    R(3) = sp + 28;
    BL(0x807D2E0Cu, hle_Actor_GetVec3WithValuesAdded);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = sp + 28;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    R(5) = 1;
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    st16(base, sp + 24, R(0));
    BL(0x807D2E34u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807D2E48u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807D2E5Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807D2E70u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807D2E84u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807D2E90u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
}

/* 0x807D2EB0: daBossKoopaRubble_c::draw (vtable 0x80955438 + 0x2C) */
static void kru_draw(GM_CTX) {
    I2_FN(0x807D2EB0u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D2ECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807D2EE0: daBossKoopaRubble_c::postDraw (vtable 0x80955438 + 0x34) */
static void kru_postDraw(GM_CTX) {
    afterDraw__13dStageActor_cFi_800645E0(ctx, base); return;
}

/* 0x807D2EF0: daBossKoopaRubble_c::doDelete (vtable 0x80955438 + 0x14) */
static void kru_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807D2F00: (empty; no StateID or vtable here refers to it) (by use) */
static void kru_noop_d2f00(GM_CTX) {
    return;
}

/* 0x807D2F10: (empty; no StateID or vtable here refers to it) (by use) */
static void kru_noop_d2f10(GM_CTX) {
    return;
}

/* 0x807D2F20: (empty; no StateID or vtable here refers to it) (by use) */
static void kru_noop_d2f20(GM_CTX) {
    return;
}

/* 0x807D2F30: not read further (by use): calls fn_800B2ED0, fn_800B2F50; fields + 4, + 256, + 258, + 260, + 262, + 264, + 266 */
static void kru_d2f30(GM_CTX) {
    I2_FN(0x807D2F30u);
    gptr sp = gm_frame_sp;
    R(7) = 0x43300000u;
    R(6) = KRU_DATA_53C8;
    NV_R(31, R(3));
    R(3) = 3;
    R(5) = (int16_t)ld16(base, (R(6) + 84));
    R(4) = (int16_t)ld16(base, (R(6) + 86));
    R(0) = (int16_t)ld16(base, (R(6) + 88));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 40, R(7));
    st16(base, sp + 8, R(5));
    st16(base, sp + 10, R(4));
    st16(base, sp + 12, R(0));
    BL(0x807D2F7Cu, fn_800B2ED0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807D2F8Cu, fn_800B2F50);
        R(0) = (int16_t)ld16(base, sp + 8);
        R(3) = 0x80930000u;
        { uint32_t ea_ = (R(3) + 25328); FU(2) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 52);
        st16(base, (R(31) + AC_ANGLE3D_X), R(0));
    }
    if (CMPS(R(30), 1) != 0) {
        BL(0x807D2FC8u, fn_800B2F50);
        R(0) = (int16_t)ld16(base, sp + 10);
        R(3) = 0x80930000u;
        { uint32_t ea_ = (R(3) + 25328); FU(2) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(0));
        { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 52);
        st16(base, (R(31) + AC_ANGLE3D_Y), R(0));
    }
    if (CMPS(R(30), 2) != 0) {
        BL(0x807D3004u, fn_800B2F50);
        R(0) = (int16_t)ld16(base, sp + 12);
        R(3) = 0x80930000u;
        { uint32_t ea_ = (R(3) + 25328); FU(2) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 52);
        st16(base, (R(31) + AC_ANGLE3D_Z), R(0));
    }
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(6) = 0;
    R(5) = 0x80930000u;
    R(3) = 0x80930000u;
    R(4) = rotl32(R(0), 24) & 0xFFu;
    R(0) = rotl32(R(0), 16) & 0xFFu;
    R(4) = (int8_t)R(4);
    LFS(0, F_0_62E8);
    R(0) = (int8_t)R(0);
    R(3) = 0x80950000u;
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(4));
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) + 25328); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 36, R(0));
    R(3) = R(3) + 21448;
    { uint32_t ea_ = sp + 40; FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
    FS(2, F(2) - F(3));
    st16(base, (R(31) + AC_ANGLE_X), R(6));
    FS(1, F(1) - F(3));
    st16(base, (R(31) + AC_ANGLE_Y), R(6));
    st16(base, (R(31) + AC_ANGLE_Z), R(6));
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(31) + AC_SPEED_X, 1);
    STFS(R(31) + AC_SPEED_Y, 2);
    STFS(R(31) + AC_SPEED_Z, 0);
    LFS(0, R(3) + 100);
    LFS(1, R(3) + 96);
    LFS(2, R(3) + 92);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        FU(2) = FU(2) ^ 0x8000000000000000ull;
    }
    STFS(R(31) + AC_SPEED_MAX_X, 2);
    R(3) = KRU_DATA_53C8;
    STFS(R(31) + AC_SPEED_MAX_Y, 1);
    STFS(R(31) + 252, 0);
    LFS(0, R(3) + 104);
    STFS(R(31) + AC_ACCEL_Y, 0);
}

/* 0x807D3100: not read further (by use): calls HandleXSpeed, HandleYSpeed, UpdateObjectPosBasedOnSpeedValues_real, Actor_GetVec3WithValuesAdded, Delete__7fBase_cFv; fields + 4, + 176, + 236, + 256, + 258, + 260, + 262, + 264 */
static void kru_d3100(GM_CTX) {
    I2_FN(0x807D3100u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE3D_X));
    R(6) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(7) = R(4) + R(0);
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE3D_Y));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE3D_Z));
    R(5) = R(6) + R(5);
    st16(base, (R(3) + AC_ANGLE_X), R(7));
    R(0) = R(4) + R(0);
    st16(base, (R(3) + AC_ANGLE_Y), R(5));
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    BL(0x807D3148u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x807D3150u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807D3158u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(3) = KRU_DATA_53C8;
    R(0) = R(0) & 0xFu;
    LFS(1, R(3) + 108);
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(0, R(31) + AC_SPEED_Y);
        if (wm_fge(GM_PASS, 0, 1)) {
            R(4) = R(31);
            R(3) = sp + 8;
            BL(0x807D3190u, hle_Actor_GetVec3WithValuesAdded);
            R(12) = gm_u32(R(31) + 1028);
            R(3) = R(31) + 1028;
            R(6) = sp + 8;
            R(12) = gm_u32(R(12) + 160);
            R(4) = KRU_DATA_53B4;
            R(5) = 0;
            R(7) = 0;
            R(8) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x807D31BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = 0x80930000u;
    R(4) = 0x80430000u;
    LFS(1, R(31) + 796);
    R(4) = gm_u32(R(4) - 25088);
    LFS(0, F_0_5_62F8);
    LFS(3, R(4) + 60);
    FS(2, F(0) * F(1));
    LFS(4, R(4) + 68);
    LFS(1, R(31) + AC_POS_Y);
    FS(0, F(3) - F(4));
    FS(1, F(1) + F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0x80930000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_62E8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(31);
            BL(0x807D320Cu, hle_Delete__7fBase_cFv);
        }
    }
}

/* 0x807D3220: (empty; no StateID or vtable here refers to it) (by use) */
static void kru_noop_d3220(GM_CTX) {
    return;
}

/* 0x807D3230: not read further (by use): calls fn_800B2ED0, fn_800B2F50; fields + 0, + 256, + 258, + 260, + 262, + 264, + 266 */
static void kru_d3230(GM_CTX) {
    I2_FN(0x807D3230u);
    gptr sp = gm_frame_sp;
    R(6) = KRU_DATA_53C8;
    NV_R(31, R(3));
    R(3) = 3;
    R(5) = (int16_t)ld16(base, (R(6) + 24));
    R(4) = (int16_t)ld16(base, (R(6) + 26));
    R(0) = (int16_t)ld16(base, (R(6) + 28));
    st16(base, sp + 8, R(5));
    st16(base, sp + 10, R(4));
    st16(base, sp + 12, R(0));
    BL(0x807D3270u, fn_800B2ED0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807D3280u, fn_800B2F50);
        R(4) = (int16_t)ld16(base, sp + 8);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 16, R(0));
        R(3) = 0x80930000u;
        R(0) = R(4) ^ 0x80000000u;
        { uint32_t ea_ = (R(3) + 25328); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 28);
        st16(base, (R(31) + AC_ANGLE3D_X), R(0));
    }
    if (CMPS(R(30), 1) != 0) {
        BL(0x807D32C4u, fn_800B2F50);
        R(4) = (int16_t)ld16(base, sp + 10);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(3) = 0x80930000u;
        R(0) = R(4) ^ 0x80000000u;
        { uint32_t ea_ = (R(3) + 25328); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 20);
        st16(base, (R(31) + AC_ANGLE3D_Y), R(0));
    }
    if (CMPS(R(30), 2) != 0) {
        BL(0x807D3308u, fn_800B2F50);
        R(4) = (int16_t)ld16(base, sp + 12);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(3) = 0x80930000u;
        R(0) = R(4) ^ 0x80000000u;
        { uint32_t ea_ = (R(3) + 25328); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 20);
        st16(base, (R(31) + AC_ANGLE3D_Z), R(0));
    }
    R(3) = 0x80930000u;
    R(0) = 0;
    LFS(0, F_0_62E8);
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    R(3) = KRU_DATA_53C8;
    R(4) = gm_u32(R(31) + 0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    LFS(1, R(3) + 32);
    STFS(R(31) + AC_SPEED_MAX_Y, 1);
    STFS(R(31) + AC_SPEED_MAX_X, 0);
    STFS(R(31) + 252, 0);
    LFS(0, R(3) + 36);
    STFS(R(31) + AC_ACCEL_Y, 0);
    R(3) = gm_u32(R(3) + 80);
    R(0) = divw((int32_t)R(4), (int32_t)R(3));
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(0) = R(4) - R(0);
    gm_set_u32(R(31) + 1024, R(0));
}

/* 0x807D33C0: not read further (by use): calls HandleYSpeed, UpdateObjectPosBasedOnSpeedValues_real, search__7fBase_cF6ActorsP7fBase_c, bkp_ca030, checkWater__5dBc_cFffUcPf, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c ..; fields + 4, + 172, + 176, + 220, + 256, + 258, + 260, + 262 */
static void kru_d33c0(GM_CTX) {
    I2_FN(0x807D33C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, KRU_RO_62E0);
    NV_R(30, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE3D_X));
    R(6) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(7) = R(4) + R(0);
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE3D_Y));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE3D_Z));
    R(5) = R(6) + R(5);
    st16(base, (R(3) + AC_ANGLE_X), R(7));
    R(0) = R(4) + R(0);
    st16(base, (R(3) + AC_ANGLE_Y), R(5));
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    BL(0x807D3418u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x807D3420u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = gm_u32(R(30) + 1024);
    NV_R(29, KRU_DATA_53C8);
    R(0) = gm_u32(R(29) + 80);
    if (CMPS(R(3), R(0)) >= 0) {
        R(3) = 23;
        R(4) = 0;
        BL(0x807D3444u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(0) = gm_u32(R(30) + FB_PARAM);
        R(4) = 0;
        LFS(4, R(31) + 24);
        R(5) = 0;
        R(0) = R(0) & 0xFu;
        LFS(3, R(31) + 28);
        R(0) = ((int32_t)R(0) * 12);
        LFS(0, R(30) + AC_SCALE_X);
        LFS(1, R(30) + AC_POS_X);
        LFS(2, R(30) + AC_POS_Y);
        R(6) = R(29) + R(0);
        LFS(7, R(6) + 60);
        LFS(8, R(6) + 56);
        LFS(6, R(6) + 64);
        FS(5, F(8) + F(7));
        STFS(sp + 60, 8);
        STFS(sp + 64, 7);
        FS(4, F(4) * F(5));
        STFS(sp + 68, 6);
        FS(3, F(3) * F(4));
        FS(3, F(3) * F(0));
        BL(0x807D349Cu, hle_fn_2_5C880);
        R(0) = 0;
        gm_set_u32(R(30) + 1024, R(0));
    }
    LFS(0, R(31) + 8);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    LFS(1, R(30) + AC_POS_X);
    LFS(2, R(30) + AC_POS_Y);
    R(3) = gm_u8(R(30) + 911);
    BL(0x807D34C0u, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 3) == 0) {
        LFS(0, R(30) + AC_POS_X);
        R(3) = 0x80430000u;
        LFS(2, sp + 8);
        R(4) = sp + 48;
        LFS(1, R(31) + 32);
        R(7) = sp + 36;
        STFS(sp + 48, 0);
        R(6) = -1;
        LFS(0, R(31) + 4);
        STFS(sp + 52, 2);
        R(3) = gm_u32(R(3) - 24856);
        STFS(sp + 56, 1);
        R(0) = gm_u8(R(30) + 911);
        R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
        STFS(sp + 36, 0);
        R(5) = R(0) | 0x4u;
        STFS(sp + 40, 0);
        STFS(sp + 44, 0);
        BL(0x807D3514u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
        R(4) = R(30);
        R(3) = sp + 24;
        BL(0x807D3520u, hle_Actor_GetVec3WithValuesAdded);
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = sp + 24;
        BL(0x807D3534u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(5) = sp + 16;
        R(4) = 1497;
        R(6) = 0;
        BL(0x807D3548u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = R(30);
        BL(0x807D3550u, hle_Delete__7fBase_cFv);
    }
    R(3) = 0x80430000u;
    LFS(1, R(30) + 796);
    R(3) = gm_u32(R(3) - 25088);
    LFS(0, R(31) + 24);
    LFS(3, R(3) + 60);
    FS(2, F(0) * F(1));
    LFS(4, R(3) + 68);
    LFS(1, R(30) + AC_POS_Y);
    FS(0, F(3) - F(4));
    FS(1, F(1) + F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(30);
        BL(0x807D3588u, hle_Delete__7fBase_cFv);
    }
}

/* 0x807D35B0: (empty; no StateID or vtable here refers to it) (by use) */
static void kru_noop_d35b0(GM_CTX) {
    return;
}

/* 0x807D35C0: probably an effect created; calls fn_8006CCB0, fn_800B2ED0, PSMTXMultVec_801C1160, spawnTile__17dEffectBreakMgr_cFP7Point3dUic, Delete__7fBase_cFv; fields + 4, + 124, + 128, + 132, + 136, + 140, + 144, + 148 (by use) */
static void kru_effect_35c0(GM_CTX) {
    I2_FN(0x807D35C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    NV_R(29, R(3));
    NV_R(31, KRU_RO_62E0);
    BL(0x807D3614u, hle_fn_8006CCB0);
    R(4) = gm_u32(R(29) + 124);
    R(3) = 0x80950000u;
    R(0) = gm_u32(R(29) + 128);
    NV_R(26, R(3) + 21448);
    gm_set_u32(sp + 60, R(0));
    NV_R(30, 0);
    gm_set_u32(sp + 56, R(4));
    R(3) = gm_u32(R(29) + 132);
    R(0) = gm_u32(R(29) + 136);
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 64, R(3));
    R(3) = gm_u32(R(29) + 140);
    R(0) = gm_u32(R(29) + 144);
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 72, R(3));
    R(3) = gm_u32(R(29) + 148);
    R(0) = gm_u32(R(29) + 152);
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 80, R(3));
    R(3) = gm_u32(R(29) + 156);
    R(0) = gm_u32(R(29) + 160);
    gm_set_u32(sp + 92, R(0));
    gm_set_u32(sp + 88, R(3));
    R(3) = gm_u32(R(29) + 164);
    R(0) = gm_u32(R(29) + 168);
    gm_set_u32(sp + 100, R(0));
    gm_set_u32(sp + 96, R(3));
    R(0) = gm_u32(R(29) + FB_PARAM);
    R(0) = rotl32(R(0), 2) & 0x3Cu;
    R(3) = R(26) + R(0);
    NV_R(25, gm_u32(R(3) + 48));
    if (CMPS(R(25), 0) > 0) {
        { uint32_t ea_ = (R(31) + 40); FU(29) = ld64(base, ea_); }
        NV_R(27, 0x43300000u);
        LFS(30, R(31) + 24);
        NV_R(28, 0x80430000u);
        LFS(31, R(31) + 28);
        LFS(28, R(31) + 36);
        for (;;) {
            if (CMPS(R(30), R(25)) >= 0) break;
            GM_LOOP();
            R(0) = gm_u32(R(29) + FB_PARAM);
            R(0) = R(0) & 0xFu;
            R(0) = ((int32_t)R(0) * 12);
            R(3) = R(26) + R(0);
            LFS(1, R(3) + 64);
            LFS(2, R(3) + 60);
            FU(0) = fctiw_bits(F(1), 1);
            LFS(3, R(3) + 56);
            STFS(sp + 44, 3);
            { uint32_t ea_ = sp + 104; st64(base, ea_, FU(0)); }
            STFS(sp + 48, 2);
            R(3) = gm_u32(sp + 108);
            STFS(sp + 52, 1);
            BL(0x807D36ECu, fn_800B2ED0);
            gm_set_u32(sp + 116, R(3));
            LFS(1, sp + 52);
            gm_set_u32(sp + 112, R(27));
            LFS(0, sp + 48);
            FS(1, F(30) * F(1));
            { uint32_t ea_ = sp + 112; FU(2) = ld64(base, ea_); }
            FU(0) = fctiw_bits(F(0), 1);
            FS(2, F(2) - F(29));
            { uint32_t ea_ = sp + 120; st64(base, ea_, FU(0)); }
            FS(0, F(2) - F(1));
            R(3) = gm_u32(sp + 124);
            FS(0, F(30) + F(0));
            FS(26, F(31) * F(0));
            BL(0x807D3724u, fn_800B2ED0);
            gm_set_u32(sp + 132, R(3));
            LFS(1, sp + 48);
            gm_set_u32(sp + 128, R(27));
            LFS(0, sp + 44);
            FS(1, F(30) * F(1));
            { uint32_t ea_ = sp + 128; FU(2) = ld64(base, ea_); }
            FU(0) = fctiw_bits(F(0), 1);
            FS(2, F(2) - F(29));
            { uint32_t ea_ = sp + 136; st64(base, ea_, FU(0)); }
            FS(0, F(2) - F(1));
            R(3) = gm_u32(sp + 140);
            FS(0, F(30) + F(0));
            FS(27, F(31) * F(0));
            BL(0x807D375Cu, fn_800B2ED0);
            gm_set_u32(sp + 148, R(3));
            R(3) = sp + 56;
            LFS(0, sp + 44);
            R(4) = sp + 32;
            gm_set_u32(sp + 144, R(27));
            R(5) = sp + 20;
            FS(0, F(30) * F(0));
            { uint32_t ea_ = sp + 144; FU(1) = ld64(base, ea_); }
            STFS(sp + 36, 27);
            FS(1, F(1) - F(29));
            STFS(sp + 40, 26);
            FS(0, F(1) - F(0));
            FS(0, F(30) + F(0));
            FS(0, F(31) * F(0));
            STFS(sp + 32, 0);
            BL(0x807D379Cu, PSMTXMultVec_801C1160);
            LFS(1, sp + 24);
            R(4) = sp + 8;
            LFS(0, sp + 20);
            R(5) = 2050;
            STFS(sp + 8, 0);
            R(6) = -1;
            R(3) = gm_u32(R(28) - 24856);
            STFS(sp + 12, 1);
            STFS(sp + 16, 28);
            BL(0x807D37C4u, spawnTile__17dEffectBreakMgr_cFP7Point3dUic_800925F0);
            NV_R(30, R(30) + 1);
        }
    }
    R(3) = R(29);
    BL(0x807D37D8u, hle_Delete__7fBase_cFv);
    R(11) = sp + 192;
}

/* 0x807D3820: (empty; no StateID or vtable here refers to it) (by use) */
static void kru_noop_d3820(GM_CTX) {
    return;
}

/* 0x807D3830: (empty; no StateID or vtable here refers to it) (by use) */
static void kru_noop_d3830(GM_CTX) {
    return;
}

/* 0x807D3840: daBossKoopaRubble_c::dtor (vtable 0x80955438 + 0x48) */
static void kru_dtor(GM_CTX) {
    I2_FN(0x807D3840u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x404u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x807D3888u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x807D389Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    R(3) = R(29) + 1008;
    R(4) = -1;
    BL(0x807D38A8u, hle_fn_8016A340);
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x807D38B4u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x807D38C0u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807D38D0u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807D38F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kru_sinit(GM_CTX) {
    I2_FN(0x807D38F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(29, KRU_PROFILE);
    R(5) = R(29) + 488;
    R(11) = gm_u32(R(29) + 488);
    R(4) = R(29) + 500;
    R(3) = R(29) + 512;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, KRU_BSS_6F50);
    R(9) = gm_u32(R(5) + 8);
    NV_R(28, KRU_RO_62E0);
    R(8) = gm_u32(R(29) + 500);
    NV_R(24, R(29) + 632);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 512);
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
    BL(0x807D3978u, hle_fn_2_653D0);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(27) + 12;
    BL(0x807D3988u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 12;
    NV_R(24, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(11) = gm_u32(sp + 220);
    NV_R(30, KRU_DATA_5668);
    R(10) = gm_u32(sp + 200);
    NV_R(31, 0x807D0000u);
    R(9) = gm_u32(sp + 204);
    R(4) = R(31) + 15792;
    R(8) = gm_u32(sp + 208);
    R(5) = R(27) + 0;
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
    gm_set_u32(R(27) + 12, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807D39F4u, __register_global_object_8076D820);
    R(5) = R(29) + 524;
    R(4) = R(29) + 536;
    R(3) = R(29) + 548;
    R(11) = gm_u32(R(29) + 524);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 668);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 536);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 548);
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
    BL(0x807D3A50u, hle_fn_2_653E0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 76;
    BL(0x807D3A60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 76;
    NV_R(24, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 15792;
    R(11) = gm_u32(sp + 184);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 76, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807D3AC0u, __register_global_object_8076D820);
    R(5) = R(29) + 560;
    R(4) = R(29) + 572;
    R(3) = R(29) + 584;
    R(11) = gm_u32(R(29) + 560);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 704);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 572);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 584);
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
    BL(0x807D3B1Cu, hle_fn_2_653F0);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(27) + 140;
    BL(0x807D3B2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 140;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 15792;
    R(11) = gm_u32(sp + 148);
    R(5) = R(27) + 128;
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
    gm_set_u32(R(27) + 140, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x807D3B8Cu, __register_global_object_8076D820);
    R(5) = R(29) + 596;
    R(4) = R(29) + 608;
    R(3) = R(29) + 620;
    R(11) = gm_u32(R(29) + 596);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 740);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 608);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 620);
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
    BL(0x807D3BE8u, hle_fn_2_65400);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 204;
    BL(0x807D3BF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 204;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 15792;
    R(11) = gm_u32(sp + 112);
    R(5) = R(27) + 192;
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
    gm_set_u32(R(27) + 204, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x807D3C58u, __register_global_object_8076D820);
    R(0) = gm_u8(R(27) + 256);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(6, R(28) + 8);
        R(5) = R(29) + 104;
        LFS(3, R(28) + 4);
        R(4) = 600;
        R(3) = 1500;
        LFS(5, R(28) + 48);
        LFS(4, R(28) + 52);
        R(0) = 1;
        LFS(2, R(28) + 56);
        LFS(1, R(28) + 60);
        LFS(0, R(28) + 64);
        STFS(sp + 68, 6);
        STFS(sp + 72, 6);
        STFS(sp + 76, 6);
        STFS(R(5) + 4, 6);
        STFS(R(5) + 8, 6);
        STFS(R(5) + 12, 6);
        STFS(sp + 24, 5);
        STFS(sp + 28, 5);
        STFS(R(5) + 16, 5);
        STFS(R(5) + 20, 5);
        st16(base, sp + 16, R(4));
        st16(base, sp + 18, R(4));
        st16(base, sp + 20, R(4));
        st16(base, (R(5) + 24), R(4));
        st16(base, (R(5) + 26), R(4));
        st16(base, (R(5) + 28), R(4));
        STFS(sp + 56, 4);
        STFS(sp + 60, 3);
        STFS(sp + 64, 3);
        STFS(R(5) + 56, 4);
        STFS(R(5) + 60, 3);
        STFS(R(5) + 64, 3);
        STFS(sp + 44, 2);
        STFS(sp + 48, 4);
        STFS(sp + 52, 3);
        STFS(R(5) + 68, 2);
        STFS(R(5) + 72, 4);
        STFS(R(5) + 76, 3);
        st16(base, sp + 8, R(3));
        st16(base, sp + 10, R(3));
        st16(base, sp + 12, R(3));
        st16(base, (R(5) + 84), R(3));
        st16(base, (R(5) + 86), R(3));
        st16(base, (R(5) + 88), R(3));
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        STFS(sp + 40, 6);
        STFS(R(5) + 92, 1);
        STFS(R(5) + 96, 0);
        STFS(R(5) + 100, 6);
        gm_set_u8(R(27) + 256, (uint8_t)R(0));
    }
    R(11) = sp + 256;
}

/* 0x807D40F0: the profile's build (AC_BOSS_KOOPA_SCAFFOLD): new daBossKoopaScaffold_c, its constructor inlined (the vtable 0x80955798) */
static void ksc_build(GM_CTX) {
    I2_FN(0x807D40F0u);
    R(3) = 1320;
    BL(0x807D4108u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807D4118u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = KSC_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807D412Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x807D413Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1072;
        BL(0x807D4144u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x807D4160: not read further (by use): no calls */
static void ksc_d4160(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807D4170: not read further (by use): no calls */
static void ksc_d4170(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x807D4180: daBossKoopaScaffold_c::create (vtable 0x80955798 + 0x8) */
static void ksc_create(GM_CTX) {
    I2_FN(0x807D4180u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x807D4198u, hle_fn_2_66AA0);
    R(4) = 0x80930000u;
    R(3) = 0x80930000u;
    LFS(0, F_1_6328);
    R(6) = 0;
    LFS(1, F_0_632C);
    STFS(R(31) + AC_SCALE_X, 0);
    R(5) = KSC_DATA_5758;
    R(0) = 1;
    STFS(R(31) + AC_SCALE_Y, 0);
    R(3) = R(31) + 916;
    R(4) = KSC_SID_WAIT;
    STFS(R(31) + AC_SCALE_Z, 0);
    st16(base, (R(31) + AC_ANGLE_X), R(6));
    st16(base, (R(31) + AC_ANGLE_Y), R(6));
    st16(base, (R(31) + AC_ANGLE_Z), R(6));
    STFS(R(31) + AC_POS_Z, 1);
    LFS(0, R(5) + 4);
    STFS(R(31) + 208, 0);
    LFS(0, R(5) + 8);
    STFS(R(31) + 212, 0);
    LFS(0, R(5) + 12);
    STFS(R(31) + 216, 0);
    LFS(0, R(5) + 40);
    LFS(2, R(5) + 36);
    STFS(R(31) + 792, 2);
    STFS(R(31) + 800, 1);
    STFS(R(31) + 804, 1);
    STFS(R(31) + 796, 0);
    gm_set_u8(R(31) + 912, (uint8_t)R(0));
    R(12) = gm_u32(R(31) + 916);
    STFS(sp + 8, 2);
    R(12) = gm_u32(R(12) + 24);
    STFS(sp + 12, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D422Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807D4250: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv; fields + 4 (by use) */
static void ksc_createModel_4250(GM_CTX) {
    I2_FN(0x807D4250u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, KSC_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807D428Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 40;
    R(3) = R(3) + 4;
    BL(0x807D42A4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + FB_PARAM);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    int skip_38 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = R(31) + 40;
        skip_38 = 1;
    }
    if (!skip_38) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = R(31) + 60;
            skip_38 = 1;
        }
        if (!skip_38) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            R(4) = R(31) + 100;
            if (CR_BIT(ctx, 2)) {
                R(4) = R(31) + 80;
            }
        }
    }
    BL(0x807D42E4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807D4304u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x807D430Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x807D4314u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807D4330: daBossKoopaScaffold_c::execute (vtable 0x80955798 + 0x20) */
static void ksc_execute(GM_CTX) {
    I2_FN(0x807D4330u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807D4358u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1072;
    BL(0x807D4360u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x807D4368u, hle_fn_2_66BE0);
    R(4) = gm_u32(R(31) + 1304);
    R(3) = 1;
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 1304, R(0));
}

/* 0x807D4390: probably the model's matrix (setDrawMatrix / calcWorld); calls setScale__Q23m3d5mdl_cFfff, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ksc_calcModel_4390(GM_CTX) {
    I2_FN(0x807D4390u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(1, F_1_6328);
    FU(2) = FU(1);
    NV_R(31, R(3));
    FU(3) = FU(1);
    R(3) = R(3) + 1008;
    BL(0x807D43BCu, hle_setScale__Q23m3d5mdl_cFfff);
    LFS(0, R(31) + AC_POS_Z);
    R(5) = KSC_DATA_5758;
    LFS(1, R(31) + AC_POS_Y);
    LFS(2, R(5) + 24);
    R(3) = sp + 28;
    LFS(3, R(5) + 20);
    R(4) = sp + 20;
    LFS(4, R(5) + 16);
    FS(5, F(0) + F(2));
    LFS(0, R(31) + AC_POS_X);
    FS(1, F(1) + F(3));
    STFS(sp + 40, 4);
    R(5) = 1;
    FS(0, F(0) + F(4));
    STFS(sp + 32, 1);
    STFS(sp + 28, 0);
    STFS(sp + 36, 5);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    STFS(sp + 44, 3);
    STFS(sp + 48, 2);
    st16(base, sp + 24, R(0));
    BL(0x807D4428u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807D443Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807D4450u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807D4464u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807D4478u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807D4484u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
}

/* 0x807D44A0: daBossKoopaScaffold_c::draw (vtable 0x80955798 + 0x2C) */
static void ksc_draw(GM_CTX) {
    I2_FN(0x807D44A0u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D44BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807D44D0: daBossKoopaScaffold_c::doDelete (vtable 0x80955798 + 0x14) */
static void ksc_doDelete(GM_CTX) {
    I2_FN(0x807D44D0u);
    R(3) = R(3) + 1072;
    BL(0x807D44E4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x807D4500: not read further (by use): calls set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c, entry__9dBg_ctr_cFv; fields + 911 */
static void ksc_d4500(GM_CTX) {
    I2_FN(0x807D4500u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    R(5) = KSC_DATA_5758;
    LFS(1, F_0_632C);
    R(6) = 0;
    NV_R(31, R(3));
    FU(2) = FU(1);
    R(4) = R(31);
    LFS(0, R(5) + 32);
    R(7) = 0;
    LFS(3, R(5) + 28);
    R(5) = 0;
    R(9) = gm_u8(R(3) + 911);
    FU(4) = FU(0) ^ 0x8000000000000000ull;
    STFS(sp + 8, 3);
    R(8) = 3;
    R(10) = 0;
    R(3) = R(3) + 1072;
    STFS(sp + 12, 0);
    BL(0x807D4560u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(31) + 1072;
    BL(0x807D4568u, hle_entry__9dBg_ctr_cFv);
}

/* 0x807D4580: (empty; no StateID or vtable here refers to it) (by use) */
static void ksc_noop_d4580(GM_CTX) {
    return;
}

/* 0x807D4590: (empty; no StateID or vtable here refers to it) (by use) */
static void ksc_noop_d4590(GM_CTX) {
    return;
}

/* 0x807D45A0: probably an effect created; calls fn_800B2ED0, hle_fn_800E78E0, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 4, + 1300, + 1302 (by use) */
static void ksc_effect_45a0(GM_CTX) {
    I2_FN(0x807D45A0u);
    gptr sp = gm_frame_sp;
    R(4) = KSC_DATA_5758;
    NV_R(31, R(3));
    NV_R(30, KSC_PROFILE);
    NV_R(29, (int16_t)ld16(base, (R(4) + 48)));
    R(3) = (int16_t)ld16(base, (R(4) + 50));
    BL(0x807D45DCu, fn_800B2ED0);
    R(0) = gm_u32(R(31) + FB_PARAM);
    NV_R(28, (int16_t)R(3));
    R(0) = R(0) & 0xFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_39 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = -1;
        skip_39 = 1;
    }
    if (!skip_39) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = 1;
            skip_39 = 1;
        }
        if (!skip_39) {
            R(3) = 2;
            BL(0x807D4610u, fn_800B2ED0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(0) = -1;
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
            }
        }
    }
    R(3) = (int16_t)R(0);
    R(0) = R(29) + R(28);
    R(6) = ((int32_t)R(0) * (int32_t)R(3));
    R(4) = 0;
    R(3) = 0x80930000u;
    st16(base, (R(31) + 1300), R(4));
    LFS(0, F_0_632C);
    st16(base, (R(31) + 1302), R(6));
    R(5) = KSC_DATA_5758;
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(3) = sp + 20;
    STFS(R(31) + AC_SPEED_X, 0);
    R(4) = R(31) + 1008;
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    LFS(1, R(5) + 52);
    STFS(R(31) + AC_SPEED_MAX_Y, 1);
    STFS(R(31) + AC_SPEED_MAX_X, 0);
    STFS(R(31) + 252, 0);
    LFS(0, R(5) + 56);
    STFS(R(31) + AC_ACCEL_Y, 0);
    int skip_40 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = R(30) + 40;
        skip_40 = 1;
    }
    if (!skip_40) {
        if (CMPS(R(0), 1) == 0) {
            R(5) = R(30) + 60;
            skip_40 = 1;
        }
        if (!skip_40) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            R(5) = R(30) + 100;
            if (CR_BIT(ctx, 2)) {
                R(5) = R(30) + 80;
            }
        }
    }
    R(6) = D_80377DC8;
    BL(0x807D46B4u, hle_fn_800E78E0);
    R(4) = 0x80930000u;
    LFS(2, sp + 24);
    LFS(0, F_5500_6330);
    R(3) = R(30) + 104;
    LFS(1, sp + 20);
    R(5) = sp + 8;
    STFS(sp + 8, 1);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x807D46E8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(30) + 120;
    R(5) = sp + 8;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x807D4700u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(0) = 0;
    gm_set_u32(R(31) + 1304, R(0));
    gm_set_u32(R(31) + 1308, R(0));
}

/* 0x807D4730: not read further (by use): calls HandleYSpeed, UpdateObjectPosBasedOnSpeedValues_real, checkZoneBoundaries__13dStageActor_cFUi; fields + 260, + 1300, + 1302, + 1304, + 1308 */
static void ksc_d4730(GM_CTX) {
    I2_FN(0x807D4730u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1308);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(R(3) + 1304);
        R(4) = KSC_DATA_5758;
        R(0) = gm_u32(R(4) + 44);
        if (CMPS(R(5), R(0)) < 0) {
            return;
        }
        R(4) = 0;
        R(0) = 1;
        gm_set_u32(R(3) + 1304, R(4));
        gm_set_u32(R(3) + 1308, R(0));
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(4) = (int16_t)ld16(base, (R(3) + 1300));
        R(0) = (int16_t)ld16(base, (R(3) + 1302));
        R(0) = R(4) + R(0);
        st16(base, (R(3) + 1300), R(0));
        st16(base, (R(3) + 260), R(0));
        BL(0x807D479Cu, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x807D47A4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = R(31);
        R(4) = 0;
        BL(0x807D47B0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
}

/* 0x807D47D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ksc_noop_d47d0(GM_CTX) {
    return;
}

/* 0x807D47E0: daBossKoopaScaffold_c::dtor (vtable 0x80955798 + 0x48) */
static void ksc_dtor(GM_CTX) {
    I2_FN(0x807D47E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1072;
        BL(0x807D4810u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x807D481Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x807D4828u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807D4834u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807D4844u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807D4860: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ksc_sinit(GM_CTX) {
    I2_FN(0x807D4860u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    NV_R(29, KSC_PROFILE);
    R(5) = R(29) + 448;
    R(11) = gm_u32(R(29) + 448);
    R(4) = R(29) + 460;
    R(3) = R(29) + 472;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, KSC_RO_6328);
    R(9) = gm_u32(R(5) + 8);
    NV_R(28, KSC_BSS_7058);
    R(8) = gm_u32(R(29) + 460);
    NV_R(25, R(29) + 520);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 472);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 84, R(11));
    gm_set_u32(sp + 88, R(10));
    gm_set_u32(sp + 92, R(9));
    gm_set_u32(sp + 96, R(8));
    gm_set_u32(sp + 100, R(7));
    gm_set_u32(sp + 104, R(6));
    gm_set_u32(sp + 108, R(5));
    gm_set_u32(sp + 112, R(4));
    gm_set_u32(sp + 116, R(0));
    BL(0x807D48E8u, hle_fn_2_669B0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x807D48F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 108));
    R(12) = gm_u32(sp + 112);
    R(11) = gm_u32(sp + 116);
    NV_R(30, KSC_DATA_5920);
    R(10) = gm_u32(sp + 96);
    NV_R(31, 0x807D0000u);
    R(9) = gm_u32(sp + 100);
    R(4) = R(31) + 19248;
    R(8) = gm_u32(sp + 104);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 84);
    R(6) = gm_u32(sp + 88);
    R(0) = gm_u32(sp + 92);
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
    BL(0x807D4964u, __register_global_object_8076D820);
    R(5) = R(29) + 484;
    R(4) = R(29) + 496;
    R(3) = R(29) + 508;
    R(11) = gm_u32(R(29) + 484);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 556);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 496);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 508);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 48, R(11));
    gm_set_u32(sp + 52, R(10));
    gm_set_u32(sp + 56, R(9));
    gm_set_u32(sp + 60, R(8));
    gm_set_u32(sp + 64, R(7));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(5));
    gm_set_u32(sp + 76, R(4));
    gm_set_u32(sp + 80, R(0));
    BL(0x807D49C0u, hle_fn_2_669C0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(28) + 76;
    BL(0x807D49D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(26, gm_u32(sp + 72));
    R(12) = gm_u32(sp + 76);
    R(4) = R(31) + 19248;
    R(11) = gm_u32(sp + 80);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 60);
    R(9) = gm_u32(sp + 64);
    R(8) = gm_u32(sp + 68);
    R(7) = gm_u32(sp + 48);
    R(6) = gm_u32(sp + 52);
    R(0) = gm_u32(sp + 56);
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
    BL(0x807D4A30u, __register_global_object_8076D820);
    R(0) = gm_u8(R(28) + 128);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(4, R(27) + 12);
        R(3) = R(29) + 136;
        LFS(3, R(27) + 16);
        R(0) = 1;
        LFS(2, R(27) + 4);
        LFS(1, R(27) + 20);
        LFS(0, R(27) + 24);
        STFS(sp + 36, 4);
        STFS(sp + 40, 3);
        STFS(sp + 44, 2);
        STFS(R(3) + 4, 4);
        STFS(R(3) + 8, 3);
        STFS(R(3) + 12, 2);
        STFS(sp + 24, 4);
        STFS(sp + 28, 3);
        STFS(sp + 32, 2);
        STFS(R(3) + 16, 4);
        STFS(R(3) + 20, 3);
        STFS(R(3) + 24, 2);
        STFS(sp + 16, 1);
        STFS(sp + 20, 1);
        STFS(R(3) + 28, 1);
        STFS(R(3) + 32, 1);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(R(3) + 36, 0);
        STFS(R(3) + 40, 0);
        gm_set_u8(R(28) + 128, (uint8_t)R(0));
    }
    R(11) = sp + 160;
}

/* 0x807D4E70: the profile's build (BRANCH): new daBranch_c, its constructor inlined (the vtable 0x80955994) */
static void br_build(GM_CTX) {
    I2_FN(0x807D4E70u);
    R(3) = 920;
    BL(0x807D4E88u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807D4E98u, hle___ct__13dStageActor_cFv);
        R(3) = BR_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807D4EC0: daBranch_c::create (vtable 0x80955994 + 0x8) */
static void br_create(GM_CTX) {
    R(3) = 2;
}

/* 0x807D4ED0: daBranch_c::dtor (vtable 0x80955994 + 0x48) */
static void br_dtor(GM_CTX) {
    I2_FN(0x807D4ED0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807D4EFCu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807D4F0Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807D4F30: the profile's build (BROS_ICEBALL): new daBrosIceball_c, its constructor inlined (the vtable 0x80955A78) */
static void bib_build(GM_CTX) {
    I2_FN(0x807D4F30u);
    R(3) = 1000;
    BL(0x807D4F48u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807D4F58u, __ct__13dActorState_cFv_80066FC0);
        R(0) = 0;
        R(3) = BIB_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        gm_set_u32(R(31) + 988, R(0));
        gm_set_u32(R(31) + 992, R(0));
    }
    R(3) = R(31);
}

/* 0x807D4F90: daBrosIceball_c::create (vtable 0x80955A78 + 0x8) */
static void bib_create(GM_CTX) {
    I2_FN(0x807D4F90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, BIB_RO_6348);
    NV_R(30, R(3));
    LFS(2, R(31) + 88);
    R(5) = gm_u32(R(3) + FB_PARAM);
    LFS(1, R(31) + 92);
    R(0) = R(5) & 0x3u;
    LFS(0, R(31) + 96);
    R(6) = rotl32(R(5), 28) & 0x1u;
    LFS(3, R(31) + 84);
    gm_set_u8(R(3) + 840, (uint8_t)R(6));
    R(5) = 0x80430000u;
    STFS(R(3) + AC_ACCEL_Y, 3);
    STFS(R(3) + AC_SPEED_MAX_Y, 2);
    STFS(R(3) + AC_MAX_FALL_SPEED, 2);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 0);
    STFS(R(3) + 796, 0);
    gm_set_u8(R(3) + 911, (uint8_t)R(0));
    gm_set_u8(R(3) + 488, (uint8_t)R(0));
    gm_set_u8(R(3) + 728, (uint8_t)R(0));
    R(3) = gm_u32(SCSTAGE_P);
    R(4) = gm_u32(CD_P);
    R(0) = gm_u8(R(3) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(4) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(4) = R(30) + AC_POS_X;
    BL(0x807D5030u, hle_fn_8008E770);
    LFS(2, R(30) + AC_POS_X);
    R(0) = 5;
    LFS(1, R(30) + AC_POS_Y);
    R(4) = R(30);
    LFS(0, R(30) + AC_POS_Z);
    R(5) = R(31) + 36;
    gm_set_u8(R(30) + 841, (uint8_t)R(3));
    R(3) = R(30) + 328;
    STFS(R(30) + 976, 2);
    STFS(R(30) + 980, 1);
    STFS(R(30) + 984, 0);
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    BL(0x807D5064u, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u8(R(30) + 911);
    R(3) = R(30) + 328;
    gm_set_u8(R(30) + 488, (uint8_t)R(0));
    BL(0x807D5074u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(31) + 0;
    R(6) = R(31) + 12;
    R(7) = R(31) + 24;
    BL(0x807D508Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x807D50A0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 491;
    R(6) = 0;
    BL(0x807D50B4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = BIB_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x807D50D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807D50F0: daBrosIceball_c::execute (vtable 0x80955A78 + 0x20) */
static void bib_execute(GM_CTX) {
    I2_FN(0x807D50F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 992);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x807D5120u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x807D5128u, hle_Delete__7fBase_cFv);
        NV_R(31, gm_u32(sp + 12));
        R(3) = 1;
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D513Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D5150u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BIB_SID_EATNOW;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D5168u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x807D5180u, hle_fn_2_67BD0);
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x807D518Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807D51B0: daBrosIceball_c::draw (vtable 0x80955A78 + 0x2C) */
static void bib_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x807D51C0: daBrosIceball_c::deleteReady (vtable 0x80955A78 + 0x38) */
static void bib_deleteReady(GM_CTX) {
    return;
}

/* 0x807D51D0: daBrosIceball_c::doDelete (vtable 0x80955A78 + 0x14) */
static void bib_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807D51E0: probably a sound at a position (startSound / holdSound); calls search__7fBase_cFUi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul, bib_d5470; fields + 4, + 161 (by use) */
static void bib_playSound_51e0(GM_CTX) {
    I2_FN(0x807D51E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(28, R(4));
    NV_R(29, gm_u32(R(3) + FB_PARAM));
    NV_R(30, gm_u32(R(4) + 4));
    R(3) = gm_u32(R(29) + 988);
    BL(0x807D5214u, hle_search__7fBase_cFUi);
    if (CMPU(R(3), R(30)) != 0) {
        R(0) = gm_u8(R(30) + 908);
        if (CMPS(R(0), 1) == 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(4) = R(29);
            R(5) = 15;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D5244u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 1;
            gm_set_u32(R(29) + 992, R(0));
            R(3) = R(30);
            R(12) = gm_u32(R(30) + 96);
            R(12) = gm_u32(R(12) + 980);
            ctx->ctr = R(12);
            { ctx->lr = 0x807D5260u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0x80430000u;
                R(3) = sp + 16;
                NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
                R(4) = R(29) + 172;
                BL(0x807D527Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 16;
                R(4) = 625;
                R(6) = 0;
                BL(0x807D5290u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                R(3) = R(29);
                BL(0x807D5298u, hle_fn_2_67CC0);
            }
            R(0) = gm_u8(R(31) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(31) + 161, (uint8_t)R(0));
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(0) = gm_u8(R(28) + 45);
                if (CMPU(R(0), 0xFu) != 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(4) = R(29);
                    R(5) = 15;
                    R(12) = gm_u32(R(12) + 1012);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807D52D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 1;
                    gm_set_u32(R(29) + 992, R(0));
                    R(3) = R(30);
                    R(12) = gm_u32(R(30) + 96);
                    R(12) = gm_u32(R(12) + 980);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807D52F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = 0x80430000u;
                        R(3) = sp + 8;
                        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
                        R(4) = R(29) + 172;
                        BL(0x807D5310u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(30);
                        R(5) = sp + 8;
                        R(4) = 625;
                        R(6) = 0;
                        BL(0x807D5324u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                        R(3) = R(29);
                        BL(0x807D532Cu, hle_fn_2_67CC0);
                    }
                    R(0) = gm_u8(R(31) + 161);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(31) + 161, (uint8_t)R(0));
                }
            } else {
                if (CMPS(R(0), 3) == 0) {
                    R(0) = 1;
                    gm_set_u32(R(29) + 992, R(0));
                    R(0) = gm_u8(R(31) + 161);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(31) + 161, (uint8_t)R(0));
                }
            }
        }
    }
}

/* 0x807D5380: not read further (by use): calls SetIceBallEffect__15EffectManager_cFP7mVec3_c */
static void bib_d5380(GM_CTX) {
    R(3) = R(3) + AC_POS_X;
    SetIceBallEffect__15EffectManager_cFP7mVec3_c_80094560(ctx, base); return;
}

/* 0x807D5390: not read further (by use): calls checkFoot__5dBc_cFv, check__5dRc_cFUlUlUl, checkWall__5dBc_cFPf, checkHead__5dBc_cFUl, checkWater__5dBc_cFffUcPf; fields + 172, + 176, + 628, + 911 */
static void bib_d5390(GM_CTX) {
    I2_FN(0x807D5390u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 492;
    BL(0x807D53ACu, checkFoot__5dBc_cFv_8006DB30);
    R(4) = R(3);
    R(3) = R(31) + 732;
    R(5) = 0;
    R(6) = 0;
    BL(0x807D53C0u, hle_check__5dRc_cFUlUlUl);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) | 0x8000u;
        gm_set_u32(R(31) + 628, R(0));
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807D53E0u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807D53ECu, checkHead__5dBc_cFUl_8006EF40);
    R(3) = 0x3C200000u;
    R(4) = gm_u32(R(31) + 628);
    R(0) = R(3) - 8129;
    R(0) = R(4) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    LFS(1, R(31) + AC_POS_X);
    R(4) = sp + 8;
    LFS(2, R(31) + AC_POS_Y);
    R(3) = gm_u8(R(31) + 911);
    BL(0x807D541Cu, checkWater__5dBc_cFffUcPf_80075270);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_POS_Y);
        LFS(0, sp + 8);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(3) = 2;
            return;
        }
    }
    R(3) = 0;
}

/* 0x807D5460: a tail call to fn_2_67CC0 (no StateID or vtable here refers to it) (by use) */
static void bib_thunk_d5460(GM_CTX) {
    hle_fn_2_67CC0(ctx, base); return;
}

/* 0x807D5470: not read further (by use): calls SetIceBallMissshitEffect__15EffectManager_cFP7mVec3_c; fields + 172, + 176 */
static void bib_d5470(GM_CTX) {
    I2_FN(0x807D5470u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 8, 0);
    LFS(0, F_5500_63AC);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = sp + 8;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x807D54A0u, SetIceBallMissshitEffect__15EffectManager_cFP7mVec3_c_800943B0);
}

/* 0x807D54B0: daBrosIceball_c::setEatTongue (vtable 0x80955A78 + 0x80) */
static void bib_setEatTongue(GM_CTX) {
    I2_FN(0x807D54B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x807D54D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = BIB_SID_EATIN;
    ctx->ctr = R(12);
    { ctx->lr = 0x807D54F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807D5510: daBrosIceball_c::initializeState_EatIn (its StateID's, sinit) */
static void bib_initializeState_EatIn(GM_CTX) {
    return;
}

/* 0x807D5520: daBrosIceball_c::finalizeState_EatIn (its StateID's, sinit) */
static void bib_finalizeState_EatIn(GM_CTX) {
    return;
}

/* 0x807D5530: daBrosIceball_c::executeState_EatIn (its StateID's, sinit) */
static void bib_executeState_EatIn(GM_CTX) {
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 0x2u) != 0) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = BIB_SID_EATNOW;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807D5554: (empty; no StateID or vtable here refers to it) (by use) */
static void bib_noop_d5554(GM_CTX) {
    return;
}

/* 0x807D5560: daBrosIceball_c::initializeState_EatNow (its StateID's, sinit) */
static void bib_initializeState_EatNow(GM_CTX) {
    return;
}

/* 0x807D5570: daBrosIceball_c::finalizeState_EatNow (its StateID's, sinit) */
static void bib_finalizeState_EatNow(GM_CTX) {
    return;
}

/* 0x807D5580: daBrosIceball_c::executeState_EatNow (its StateID's, sinit) */
static void bib_executeState_EatNow(GM_CTX) {
    return;
}

/* 0x807D5590: daBrosIceball_c::initializeState_Move (its StateID's, sinit) */
static void bib_initializeState_Move(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(6) = BIB_RO_6348;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(3, R(6) + 120);
    R(5) = R(6) + 104;
    R(4) = R(6) + 112;
    LFS(4, R(5) + R(0));
    LFS(2, R(6) + 92);
    LFS(1, R(4) + R(0));
    LFS(0, R(6) + 124);
    STFS(R(3) + AC_SPEED_X, 4);
    STFS(R(3) + AC_SPEED_Y, 3);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_SPEED_MAX_X, 1);
    STFS(R(3) + AC_ACCEL_F, 0);
}

/* 0x807D55E0: daBrosIceball_c::finalizeState_Move (its StateID's, sinit) */
static void bib_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x807D55F0: daBrosIceball_c::executeState_Move (its StateID's, sinit) */
static void bib_executeState_Move(GM_CTX) {
    I2_FN(0x807D55F0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x807D560Cu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x807D5614u, hle_fn_8006CE70);
    R(3) = R(30);
    BL(0x807D561Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80930000u;
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, F_0_63A4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(30) + 980);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(30);
            BL(0x807D5648u, hle_fn_2_67BE0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(4) = R(3);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x807D565Cu, hle_fn_2_67CB0);
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
                R(4) = R(30) + AC_POS_X;
                BL(0x807D5670u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 625;
                R(6) = 0;
                BL(0x807D5684u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                R(3) = R(30);
                BL(0x807D568Cu, hle_Delete__7fBase_cFv);
            }
        }
    }
}

/* 0x807D56B0: daBrosIceball_c::dtor (vtable 0x80955A78 + 0x48) */
static void bib_dtor(GM_CTX) {
    I2_FN(0x807D56B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807D56DCu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807D56ECu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807D5710: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bib_sinit(GM_CTX) {
    I2_FN(0x807D5710u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, BIB_PROFILE);
    R(3) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 240));
    R(6) = R(29) + 252;
    R(5) = R(29) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, BIB_BSS_70E0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 348;
    R(10) = gm_u32(R(29) + 252);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 264);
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
    BL(0x807D5794u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, BIB_DATA_5C28);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x807D0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 22928;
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
    BL(0x807D57FCu, __register_global_object_8076D820);
    R(3) = R(29) + 276;
    R(6) = R(29) + 288;
    R(5) = R(29) + 300;
    NV_R(27, gm_u32(R(29) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 380;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 288);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 300);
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
    BL(0x807D585Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 22928;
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
    BL(0x807D58B8u, __register_global_object_8076D820);
    R(3) = R(29) + 312;
    R(6) = R(29) + 324;
    R(5) = R(29) + 336;
    NV_R(27, gm_u32(R(29) + 312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 416;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 324);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 336);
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
    BL(0x807D5918u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 22928;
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
    BL(0x807D5974u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o2_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj02) */
GM_HLE_INT (fn_2_536C0, A(0), B1U_SIZE) { b1u_build(GM_PASS); }
GM_HLE_INT (fn_2_53710, A(0), B1U_SIZE) { b1u_create(GM_PASS); }
GM_HLE_INT (fn_2_537D0, A(0), B1U_SIZE) { b1u_execute(GM_PASS); }
GM_HLE_INT (fn_2_53890, A(0), B1U_SIZE) { b1u_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_538A0, A(0), B1U_SIZE) { b1u_c1050(GM_PASS); }
GM_HLE_INT (fn_2_53900, A(0), B1U_SIZE) { b1u_dtor(GM_PASS); }
GM_HLE_INT (fn_2_53960, A(0), BT_SIZE) { bt_build(GM_PASS); }
GM_HLE_VOID(fn_2_53A40, A(0), BT_SIZE) { bt_playSound_11f0(GM_PASS); }
GM_HLE_VOID(fn_2_53AA0, A(0), BT_SIZE) { bt_playSound_1250(GM_PASS); }
GM_HLE_VOID(fn_2_53B00, A(0), BT_SIZE) { bt_c12b0(GM_PASS); }
GM_HLE_VOID(fn_2_53B30, A(0), BT_SIZE) { bt_c12e0(GM_PASS); }
GM_HLE_VOID(fn_2_53B50, A(0), BT_SIZE) { bt_c1300(GM_PASS); }
GM_HLE_INT (fn_2_53BC0, A(0), BT_SIZE) { bt_c1370(GM_PASS); }
GM_HLE_VOID(fn_2_53C40, A(0), BT_SIZE) { bt_c13f0(GM_PASS); }
GM_HLE_VOID(fn_2_53C68, A(0), BT_SIZE) { bt_noop_c1418(GM_PASS); }
GM_HLE_VOID(fn_2_53C70, A(0), BT_SIZE) { bt_c1420(GM_PASS); }
GM_HLE_VOID(fn_2_53D80, A(0), BT_SIZE) { bt_c1530(GM_PASS); }
GM_HLE_VOID(fn_2_54120, A(0), BT_SIZE) { bt_c18d0(GM_PASS); }
GM_HLE_VOID(fn_2_541E0, A(0), BT_SIZE) { bt_createModel_1990(GM_PASS); }
GM_HLE_VOID(fn_2_542D0, A(0), BT_SIZE) { bt_calcModel_1a80(GM_PASS); }
GM_HLE_INT (fn_2_54460, A(0), BT_SIZE) { bt_c1c10(GM_PASS); }
GM_HLE_VOID(fn_2_544E0, A(0), BT_SIZE) { bt_c1c90(GM_PASS); }
GM_HLE_INT (fn_2_54550, A(0), BT_SIZE) { bt_c1d00(GM_PASS); }
GM_HLE_VOID(fn_2_545E0, A(0), BT_SIZE) { bt_c1d90(GM_PASS); }
GM_HLE_VOID(fn_2_54620, A(0), BT_SIZE) { bt_playSound_1dd0(GM_PASS); }
GM_HLE_VOID(fn_2_54760, A(0), BT_SIZE) { bt_c1f10(GM_PASS); }
GM_HLE_VOID(fn_2_54840, A(0), BT_SIZE) { bt_c1ff0(GM_PASS); }
GM_HLE_VOID(fn_2_54880, A(0), BT_SIZE) { bt_c2030(GM_PASS); }
GM_HLE_INT (fn_2_54930, A(0), BT_SIZE) { bt_c20e0(GM_PASS); }
GM_HLE_VOID(fn_2_54A70, A(0), BT_SIZE) { bt_c2220(GM_PASS); }
GM_HLE_INT (fn_2_54D10, A(0), BT_SIZE) { bt_create(GM_PASS); }
GM_HLE_INT (fn_2_54E40, A(0), BT_SIZE) { o2_selftest(GM_PASS); bt_execute(GM_PASS); }
GM_HLE_INT (fn_2_54F10, A(0), BT_SIZE) { bt_draw(GM_PASS); }
GM_HLE_INT (fn_2_54F40, A(0), BT_SIZE) { bt_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_54F80, A(0), BT_SIZE) { bt_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_54F90, A(0), BT_SIZE) { bt_c2740(GM_PASS); }
GM_HLE_VOID(fn_2_55070, A(0), BT_SIZE) { bt_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_550A0, A(0), BT_SIZE) { bt_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_550B0, A(0), BT_SIZE) { bt_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_55150, A(0), BT_SIZE) { bt_initializeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_551E0, A(0), BT_SIZE) { bt_finalizeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_55240, A(0), BT_SIZE) { bt_executeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_55480, A(0), BT_SIZE) { bt_initializeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_55580, A(0), BT_SIZE) { bt_finalizeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_55590, A(0), BT_SIZE) { bt_executeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_55740, A(0), BT_SIZE) { bt_initializeState_Quit(GM_PASS); }
GM_HLE_VOID(fn_2_55750, A(0), BT_SIZE) { bt_finalizeState_Quit(GM_PASS); }
GM_HLE_VOID(fn_2_55760, A(0), BT_SIZE) { bt_executeState_Quit(GM_PASS); }
GM_HLE_VOID(fn_2_55770, A(0), BT_SIZE) { bt_setSpinLiftUpActor(GM_PASS); }
GM_HLE_INT (fn_2_55780, A(0), BT_SIZE) { bt_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_INT (fn_2_557E0, A(0), BT_SIZE) { bt_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_558B0, A(0), BT_SIZE) { bt_sinit(GM_PASS); }
GM_HLE_INT (fn_2_55E00, A(0), BWT_SIZE) { bwt_build(GM_PASS); }
GM_HLE_INT (fn_2_55E50, A(0), BWT_SIZE) { bwt_create(GM_PASS); }
GM_HLE_INT (fn_2_55F20, A(0), BWT_SIZE) { bwt_execute(GM_PASS); }
GM_HLE_INT (fn_2_55F50, A(0), BWT_SIZE) { bwt_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_55F60, A(0), BWT_SIZE) { bwt_c3710(GM_PASS); }
GM_HLE_INT (fn_2_56090, A(0), BWT_SIZE) { bwt_c3840(GM_PASS); }
GM_HLE_VOID(fn_2_560F0, A(0), BWT_SIZE) { bwt_c38a0(GM_PASS); }
GM_HLE_VOID(fn_2_56140, A(0), BWT_SIZE) { bwt_c38f0(GM_PASS); }
GM_HLE_VOID(fn_2_561F0, A(0), BWT_SIZE) { bwt_c39a0(GM_PASS); }
GM_HLE_VOID(fn_2_56380, A(0), BWT_SIZE) { bwt_c3b30(GM_PASS); }
GM_HLE_INT (fn_2_563E0, A(0), BWT_SIZE) { bwt_c3b90(GM_PASS); }
GM_HLE_VOID(fn_2_56430, A(0), BWT_SIZE) { bwt_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_56440, A(0), BWT_SIZE) { bwt_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_56450, A(0), BWT_SIZE) { bwt_executeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_564D0, A(0), BWT_SIZE) { bwt_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_564E0, A(0), BWT_SIZE) { bwt_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_564F0, A(0), BWT_SIZE) { bwt_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_565A0, A(0), BWT_SIZE) { bwt_initializeState_TimingMove(GM_PASS); }
GM_HLE_VOID(fn_2_565C0, A(0), BWT_SIZE) { bwt_finalizeState_TimingMove(GM_PASS); }
GM_HLE_VOID(fn_2_565D0, A(0), BWT_SIZE) { bwt_executeState_TimingMove(GM_PASS); }
GM_HLE_INT (fn_2_56770, A(0), BWT_SIZE) { bwt_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_567D0, A(0), BWT_SIZE) { bwt_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_56BD0, A(0), BJC_SIZE) { bjc_build(GM_PASS); }
GM_HLE_VOID(fn_2_56C00, A(0), BJC_SIZE) { bjc_c43b0(GM_PASS); }
GM_HLE_VOID(fn_2_56D90, A(0), BJC_SIZE) { bjc_c4540(GM_PASS); }
GM_HLE_INT (fn_2_56E30, A(0), BJC_SIZE) { bjc_c45e0(GM_PASS); }
GM_HLE_VOID(fn_2_56E40, A(0), BJC_SIZE) { bjc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_56F50, A(0), BJC_SIZE) { bjc_stateIf3AA8_dtor(GM_PASS); }
GM_HLE_INT (fn_2_56FC0, A(0), BJC_SIZE) { bjc_stateIf3A84_dtor(GM_PASS); }
GM_HLE_INT (fn_2_57030, A(0), BJC_SIZE) { bjc_c47e0(GM_PASS); }
GM_HLE_INT (fn_2_57080, A(0), BJC_SIZE) { bjc_stateIf3A78_dtor(GM_PASS); }
GM_HLE_INT (fn_2_570E0, A(0), BJC_SIZE) { bjc_c4890(GM_PASS); }
GM_HLE_INT (fn_2_57160, A(0), BJC_SIZE) { bjc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_57270, A(0), BJC_SIZE) { bjc_c4a20(GM_PASS); }
GM_HLE_INT (fn_2_57290, A(0), BJC_SIZE) { bjc_c4a40(GM_PASS); }
GM_HLE_INT (fn_2_57360, A(0), BJC_SIZE) { bjc_create(GM_PASS); }
GM_HLE_VOID(fn_2_573B0, A(0), BJC_SIZE) { bjc_createModel_4b60(GM_PASS); }
GM_HLE_INT (fn_2_574A0, A(0), BJC_SIZE) { bjc_c4c50(GM_PASS); }
GM_HLE_VOID(fn_2_57790, A(0), BJC_SIZE) { bjc_c4f40(GM_PASS); }
GM_HLE_INT (fn_2_577B0, A(0), BJC_SIZE) { bjc_execute(GM_PASS); }
GM_HLE_VOID(fn_2_57810, A(0), BJC_SIZE) { bjc_c4fc0(GM_PASS); }
GM_HLE_INT (fn_2_57990, A(0), BJC_SIZE) { bjc_c5140(GM_PASS); }
GM_HLE_VOID(fn_2_579D0, A(0), BJC_SIZE) { bjc_c5180(GM_PASS); }
GM_HLE_VOID(fn_2_57A10, A(0), BJC_SIZE) { bjc_calcModel_51c0(GM_PASS); }
GM_HLE_VOID(fn_2_57A90, A(0), BJC_SIZE) { bjc_effect_5240(GM_PASS); }
GM_HLE_VOID(fn_2_57AF0, A(0), BJC_SIZE) { bjc_postExecute(GM_PASS); }
GM_HLE_VOID(fn_2_57C00, A(0), BJC_SIZE) { bjc_calcModel_53b0(GM_PASS); }
GM_HLE_INT (fn_2_57CF0, A(0), BJC_SIZE) { bjc_draw(GM_PASS); }
GM_HLE_VOID(fn_2_57D80, A(0), BJC_SIZE) { bjc_playSound_5530(GM_PASS); }
GM_HLE_VOID(fn_2_57EC0, A(0), BJC_SIZE) { bjc_c5670(GM_PASS); }
GM_HLE_INT (fn_2_57EE0, A(0), BJC_SIZE) { bjc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_57EF0, A(0), BJC_SIZE) { bjc_noop_c56a0(GM_PASS); }
GM_HLE_VOID(fn_2_57F00, A(0), BJC_SIZE) { bjc_noop_c56b0(GM_PASS); }
GM_HLE_VOID(fn_2_57F10, A(0), BJC_SIZE) { bjc_c56c0(GM_PASS); }
GM_HLE_VOID(fn_2_57F60, A(0), BJC_SIZE) { bjc_initializeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_2_58010, A(0), BJC_SIZE) { bjc_finalizeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_2_58020, A(0), BJC_SIZE) { bjc_executeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_2_58140, A(0), BJC_SIZE) { bjc_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_58150, A(0), BJC_SIZE) { bjc_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_58160, A(0), BJC_SIZE) { bjc_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_582C0, A(0), BJC_SIZE) { bjc_initializeState_RollOver(GM_PASS); }
GM_HLE_VOID(fn_2_58380, A(0), BJC_SIZE) { bjc_finalizeState_RollOver(GM_PASS); }
GM_HLE_VOID(fn_2_58390, A(0), BJC_SIZE) { bjc_executeState_RollOver(GM_PASS); }
GM_HLE_VOID(fn_2_584F0, A(0), BJC_SIZE) { bjc_initializeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_58560, A(0), BJC_SIZE) { bjc_finalizeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_58570, A(0), BJC_SIZE) { bjc_executeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_58690, A(0), BJC_SIZE) { bjc_initializeState_Explode(GM_PASS); }
GM_HLE_VOID(fn_2_58870, A(0), BJC_SIZE) { bjc_finalizeState_Explode(GM_PASS); }
GM_HLE_VOID(fn_2_58880, A(0), BJC_SIZE) { bjc_executeState_Explode(GM_PASS); }
GM_HLE_VOID(fn_2_58890, A(0), BJC_SIZE) { bjc_noop_c6040(GM_PASS); }
GM_HLE_VOID(fn_2_588A0, A(0), BJC_SIZE) { bjc_c6050(GM_PASS); }
GM_HLE_VOID(fn_2_58940, A(0), BJC_SIZE) { bjc_thunk_c60f0(GM_PASS); }
GM_HLE_VOID(fn_2_58950, A(0), BJC_SIZE) { bjc_thunk_c6100(GM_PASS); }
GM_HLE_INT (fn_2_58960, A(0), BJC_SIZE) { bjc_c6110(GM_PASS); }
GM_HLE_INT (fn_2_58990, A(0), BJC_SIZE) { bjc_c6140(GM_PASS); }
GM_HLE_INT (fn_2_589C0, A(0), BJC_SIZE) { bjc_c6170(GM_PASS); }
GM_HLE_INT (fn_2_589D0, A(0), BJC_SIZE) { bjc_c6180(GM_PASS); }
GM_HLE_INT (fn_2_589E0, A(0), BJC_SIZE) { bjc_c6190(GM_PASS); }
GM_HLE_VOID(fn_2_589F0, A(0), BJC_SIZE) { bjc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_59050, A(0), BJC_SIZE) { bjc_c6800(GM_PASS); }
GM_HLE_INT (fn_2_59340, A(0), BMR_SIZE) { bmr_build(GM_PASS); }
GM_HLE_VOID(fn_2_593D0, A(0), BMR_SIZE) { bmr_c6b80(GM_PASS); }
GM_HLE_VOID(fn_2_59550, A(0), BMR_SIZE) { bmr_createModel_6d00(GM_PASS); }
GM_HLE_INT (fn_2_595E0, A(0), BMR_SIZE) { bmr_draw(GM_PASS); }
GM_HLE_VOID(fn_2_59610, A(0), BMR_SIZE) { bmr_calcModel_6dc0(GM_PASS); }
GM_HLE_VOID(fn_2_59750, A(0), BMR_SIZE) { bmr_c6f00(GM_PASS); }
GM_HLE_INT (fn_2_597A0, A(0), BMR_SIZE) { bmr_c6f50(GM_PASS); }
GM_HLE_VOID(fn_2_59800, A(0), BMR_SIZE) { bmr_c6fb0(GM_PASS); }
GM_HLE_VOID(fn_2_59880, A(0), BMR_SIZE) { bmr_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_598A0, A(0), BMR_SIZE) { bmr_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_598B0, A(0), BMR_SIZE) { bmr_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_599D0, A(0), BMR_SIZE) { bmr_initializeState_Go(GM_PASS); }
GM_HLE_VOID(fn_2_59A30, A(0), BMR_SIZE) { bmr_finalizeState_Go(GM_PASS); }
GM_HLE_VOID(fn_2_59A40, A(0), BMR_SIZE) { bmr_executeState_Go(GM_PASS); }
GM_HLE_VOID(fn_2_59B70, A(0), BMR_SIZE) { bmr_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_59C00, A(0), BMR_SIZE) { bmr_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_59C10, A(0), BMR_SIZE) { bmr_executeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_59D50, A(0), BMR_SIZE) { bmr_initializeState_Return(GM_PASS); }
GM_HLE_VOID(fn_2_59D70, A(0), BMR_SIZE) { bmr_finalizeState_Return(GM_PASS); }
GM_HLE_VOID(fn_2_59D80, A(0), BMR_SIZE) { bmr_executeState_Return(GM_PASS); }
GM_HLE_VOID(fn_2_59F50, A(0), BMR_SIZE) { bmr_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_59FB0, A(0), BMR_SIZE) { bmr_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_59FC0, A(0), BMR_SIZE) { bmr_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_5A070, A(0), BMR_SIZE) { bmr_c7820(GM_PASS); }
GM_HLE_VOID(fn_2_5A0B0, A(0), BMR_SIZE) { bmr_noop_c7860(GM_PASS); }
GM_HLE_VOID(fn_2_5A0C0, A(0), BMR_SIZE) { bmr_noop_c7870(GM_PASS); }
GM_HLE_VOID(fn_2_5A0D0, A(0), BMR_SIZE) { bmr_c7880(GM_PASS); }
GM_HLE_VOID(fn_2_5A130, A(0), BMR_SIZE) { bmr_c78e0(GM_PASS); }
GM_HLE_VOID(fn_2_5A140, A(0), BMR_SIZE) { bmr_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_5A150, A(0), BMR_SIZE) { bmr_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_5A1D0, A(0), BMR_SIZE) { bmr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_5A750, A(0), BKD_SIZE) { bkd_build(GM_PASS); }
GM_HLE_VOID(MakeMarioEnterDemoMode, A(0), BKD_SIZE) { bkd_c7f60(GM_PASS); }
GM_HLE_VOID(fn_2_5A7C0, A(0), BKD_SIZE) { bkd_postExecute(GM_PASS); }
GM_HLE_INT (fn_2_5A7E0, A(0), BKD_SIZE) { bkd_draw(GM_PASS); }
GM_HLE_INT (fn_2_5A810, A(0), BKD_SIZE) { bkd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_5A850, A(0), BKD_SIZE) { bkd_c8000(GM_PASS); }
GM_HLE_VOID(fn_2_5A860, A(0), BKD_SIZE) { bkd_c8010(GM_PASS); }
GM_HLE_VOID(fn_2_5A870, A(0), BKD_SIZE) { bkd_c8020(GM_PASS); }
GM_HLE_VOID(fn_2_5A880, A(0), BKD_SIZE) { bkd_c8030(GM_PASS); }
GM_HLE_VOID(fn_2_5A8A0, A(0), BKD_SIZE) { bkd_c8050(GM_PASS); }
GM_HLE_VOID(fn_2_5AB40, A(0), BKD_SIZE) { bkd_noop_c82f0(GM_PASS); }
GM_HLE_VOID(fn_2_5AB50, A(0), BKD_SIZE) { bkd_c8300(GM_PASS); }
GM_HLE_VOID(fn_2_5ABC0, A(0), BKD_SIZE) { bkd_c8370(GM_PASS); }
GM_HLE_VOID(fn_2_5ADA0, A(0), BKD_SIZE) { bkd_noop_c8550(GM_PASS); }
GM_HLE_INT (fn_2_5ADB0, A(0), BKD_SIZE) { bkd_c8560(GM_PASS); }
GM_HLE_INT (fn_2_5ADC0, A(0), BKD_SIZE) { bkd_c8570(GM_PASS); }
GM_HLE_VOID(fn_2_5ADD0, A(0), BKD_SIZE) { bkd_c8580(GM_PASS); }
GM_HLE_INT (fn_2_5ADE0, A(0), BKD_SIZE) { bkd_c8590(GM_PASS); }
GM_HLE_INT (fn_2_5ADF0, A(0), BKD_SIZE) { bkd_c85a0(GM_PASS); }
GM_HLE_INT (fn_2_5AE00, A(0), BKD_SIZE) { bkd_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_5AE60, A(0), BKD_SIZE) { bkd_sinit(GM_PASS); }
GM_HLE_INT (fn_2_5B100, A(0), BKD_SIZE) { bkd_c88b0(GM_PASS); }
GM_HLE_INT (fn_2_5B110, A(0), BKD_SIZE) { bkd_c88c0(GM_PASS); }
GM_HLE_INT (fn_2_5B400, A(0), KBE_SIZE) { kbe_build(GM_PASS); }
GM_HLE_INT (fn_2_5B470, A(0), KBE_SIZE) { kbe_c8c20(GM_PASS); }
GM_HLE_INT (fn_2_5B480, A(0), KBE_SIZE) { kbe_create(GM_PASS); }
GM_HLE_VOID(fn_2_5B540, A(0), KBE_SIZE) { kbe_createModel_8cf0(GM_PASS); }
GM_HLE_INT (fn_2_5B6B0, A(0), KBE_SIZE) { kbe_execute(GM_PASS); }
GM_HLE_VOID(fn_2_5B700, A(0), KBE_SIZE) { kbe_calcModel_8eb0(GM_PASS); }
GM_HLE_INT (fn_2_5B7A0, A(0), KBE_SIZE) { kbe_draw(GM_PASS); }
GM_HLE_INT (fn_2_5B7D0, A(0), KBE_SIZE) { kbe_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_5B7E0, A(0), KBE_SIZE) { kbe_noop_c8f90(GM_PASS); }
GM_HLE_VOID(fn_2_5B7F0, A(0), KBE_SIZE) { kbe_noop_c8fa0(GM_PASS); }
GM_HLE_VOID(fn_2_5B800, A(0), KBE_SIZE) { kbe_noop_c8fb0(GM_PASS); }
GM_HLE_INT (fn_2_5B810, A(0), KBE_SIZE) { kbe_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_5B890, A(0), KBE_SIZE) { kbe_sinit(GM_PASS); }
GM_HLE_INT (fn_2_5BD60, A(0), BKP_SIZE) { bkp_build(GM_PASS); }
GM_HLE_VOID(fn_2_5BE30, A(0), BKP_SIZE) { bkp_c95e0(GM_PASS); }
GM_HLE_INT (fn_2_5BE90, A(0), BKP_SIZE) { bkp_c9640(GM_PASS); }
GM_HLE_INT (fn_2_5BEA0, A(0), BKP_SIZE) { bkp_c9650(GM_PASS); }
GM_HLE_INT (fn_2_5BEB0, A(0), BKP_SIZE) { bkp_c9660(GM_PASS); }
GM_HLE_INT (fn_2_5BEC0, A(0), BKP_SIZE) { bkp_c9670(GM_PASS); }
GM_HLE_INT (fn_2_5BED0, A(0), BKP_SIZE) { bkp_c9680(GM_PASS); }
GM_HLE_INT (fn_2_5BEE0, A(0), BKP_SIZE) { bkp_c9690(GM_PASS); }
GM_HLE_VOID(fn_2_5BEF0, A(0), BKP_SIZE) { bkp_c96a0(GM_PASS); }
GM_HLE_VOID(fn_2_5BFE0, A(0), BKP_SIZE) { bkp_c9790(GM_PASS); }
GM_HLE_VOID(fn_2_5C0F0, A(0), BKP_SIZE) { bkp_c98a0(GM_PASS); }
GM_HLE_VOID(fn_2_5C140, A(0), BKP_SIZE) { bkp_c98f0(GM_PASS); }
GM_HLE_VOID(fn_2_5C250, A(0), BKP_SIZE) { bkp_c9a00(GM_PASS); }
GM_HLE_VOID(fn_2_5C620, A(0), BKP_SIZE) { bkp_c9dd0(GM_PASS); }
GM_HLE_VOID(fn_2_5C760, A(0), BKP_SIZE) { bkp_execute(GM_PASS); }
GM_HLE_INT (fn_2_5C7C0, A(0), BKP_SIZE) { bkp_draw(GM_PASS); }
GM_HLE_INT (fn_2_5C7F0, A(0), BKP_SIZE) { bkp_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_5C830, A(0), BKP_SIZE) { bkp_c9fe0(GM_PASS); }
GM_HLE_VOID(fn_2_5C840, A(0), BKP_SIZE) { bkp_c9ff0(GM_PASS); }
GM_HLE_VOID(fn_2_5C860, A(0), BKP_SIZE) { bkp_ca010(GM_PASS); }
GM_HLE_VOID(fn_2_5C870, A(0), BKP_SIZE) { bkp_ca020(GM_PASS); }
GM_HLE_INT (fn_2_5C880, A(0), BKP_SIZE) { bkp_ca030(GM_PASS); }
GM_HLE_VOID(fn_2_5CA00, A(0), BKP_SIZE) { bkp_effect_a1b0(GM_PASS); }
GM_HLE_VOID(fn_2_5D8E0, A(0), BKP_SIZE) { bkp_effect_b090(GM_PASS); }
GM_HLE_VOID(fn_2_5DB80, A(0), BKP_SIZE) { bkp_cb330(GM_PASS); }
GM_HLE_VOID(fn_2_5DB90, A(0), BKP_SIZE) { bkp_cb340(GM_PASS); }
GM_HLE_VOID(fn_2_5DBB0, A(0), BKP_SIZE) { bkp_cb360(GM_PASS); }
GM_HLE_VOID(fn_2_5DC30, A(0), BKP_SIZE) { bkp_cb3e0(GM_PASS); }
GM_HLE_VOID(fn_2_5E320, A(0), BKP_SIZE) { bkp_cbad0(GM_PASS); }
GM_HLE_INT (fn_2_5E340, A(0), BKP_SIZE) { bkp_cbaf0(GM_PASS); }
GM_HLE_VOID(fn_2_5E3C0, A(0), BKP_SIZE) { bkp_cbb70(GM_PASS); }
GM_HLE_VOID(fn_2_5E480, A(0), BKP_SIZE) { bkp_noop_cbc30(GM_PASS); }
GM_HLE_VOID(fn_2_5E490, A(0), BKP_SIZE) { bkp_cbc40(GM_PASS); }
GM_HLE_VOID(fn_2_5E550, A(0), BKP_SIZE) { bkp_cbd00(GM_PASS); }
GM_HLE_VOID(fn_2_5E790, A(0), BKP_SIZE) { bkp_noop_cbf40(GM_PASS); }
GM_HLE_VOID(fn_2_5E7A0, A(0), BKP_SIZE) { bkp_cbf50(GM_PASS); }
GM_HLE_VOID(fn_2_5E800, A(0), BKP_SIZE) { bkp_cbfb0(GM_PASS); }
GM_HLE_VOID(fn_2_5EC30, A(0), BKP_SIZE) { bkp_noop_cc3e0(GM_PASS); }
GM_HLE_VOID(fn_2_5EC40, A(0), BKP_SIZE) { bkp_cc3f0(GM_PASS); }
GM_HLE_VOID(fn_2_5EF70, A(0), BKP_SIZE) { bkp_cc720(GM_PASS); }
GM_HLE_VOID(fn_2_5F660, A(0), BKP_SIZE) { bkp_noop_cce10(GM_PASS); }
GM_HLE_VOID(MagicEnd, A(0), BKP_SIZE) { bkp_cce20(GM_PASS); }
GM_HLE_VOID(fn_2_5F7F0, A(0), BKP_SIZE) { bkp_ccfa0(GM_PASS); }
GM_HLE_VOID(fn_2_60090, A(0), BKP_SIZE) { bkp_cd840(GM_PASS); }
GM_HLE_VOID(fn_2_601A0, A(0), BKP_SIZE) { bkp_noop_cd950(GM_PASS); }
GM_HLE_VOID(fn_2_601B0, A(0), BKP_SIZE) { bkp_cd960(GM_PASS); }
GM_HLE_VOID(fn_2_60230, A(0), BKP_SIZE) { bkp_cd9e0(GM_PASS); }
GM_HLE_VOID(fn_2_60CE0, A(0), BKP_SIZE) { bkp_ce490(GM_PASS); }
GM_HLE_VOID(fn_2_60D80, A(0), BKP_SIZE) { bkp_noop_ce530(GM_PASS); }
GM_HLE_VOID(fn_2_60D90, A(0), BKP_SIZE) { bkp_ce540(GM_PASS); }
GM_HLE_VOID(fn_2_60F50, A(0), BKP_SIZE) { bkp_ce700(GM_PASS); }
GM_HLE_VOID(fn_2_61CC0, A(0), BKP_SIZE) { bkp_noop_cf470(GM_PASS); }
GM_HLE_INT (fn_2_61CD0, A(0), BKP_SIZE) { bkp_cf480(GM_PASS); }
GM_HLE_INT (fn_2_61CE0, A(0), BKP_SIZE) { bkp_cf490(GM_PASS); }
GM_HLE_INT (fn_2_61CF0, A(0), BKP_SIZE) { bkp_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_61DC0, A(0), BKP_SIZE) { bkp_sinit(GM_PASS); }
GM_HLE_INT (fn_2_625E0, A(0), BKP_SIZE) { bkp_cfd90(GM_PASS); }
GM_HLE_INT (fn_2_628D0, A(0), BKJ_SIZE) { bkj_build(GM_PASS); }
GM_HLE_VOID(fn_2_62930, A(0), BKJ_SIZE) { bkj_d00e0(GM_PASS); }
GM_HLE_VOID(fn_2_62C10, A(0), BKJ_SIZE) { bkj_d03c0(GM_PASS); }
GM_HLE_VOID(fn_2_62CF0, A(0), BKJ_SIZE) { bkj_d04a0(GM_PASS); }
GM_HLE_VOID(fn_2_62E20, A(0), BKJ_SIZE) { bkj_d05d0(GM_PASS); }
GM_HLE_INT (fn_2_62EE0, A(0), BKJ_SIZE) { bkj_d0690(GM_PASS); }
GM_HLE_VOID(fn_2_62F30, A(0), BKJ_SIZE) { bkj_d06e0(GM_PASS); }
GM_HLE_INT (fn_2_63060, A(0), BKJ_SIZE) { bkj_d0810(GM_PASS); }
GM_HLE_INT (fn_2_63090, A(0), BKJ_SIZE) { bkj_draw(GM_PASS); }
GM_HLE_INT (fn_2_630A0, A(0), BKJ_SIZE) { bkj_d0850(GM_PASS); }
GM_HLE_INT (fn_2_630F0, A(0), BKJ_SIZE) { bkj_d08a0(GM_PASS); }
GM_HLE_INT (fn_2_63170, A(0), BKJ_SIZE) { bkj_d0920(GM_PASS); }
GM_HLE_VOID(fn_2_631A0, A(0), BKJ_SIZE) { bkj_d0950(GM_PASS); }
GM_HLE_VOID(fn_2_631B0, A(0), BKJ_SIZE) { bkj_d0960(GM_PASS); }
GM_HLE_VOID(fn_2_631F0, A(0), BKJ_SIZE) { bkj_d09a0(GM_PASS); }
GM_HLE_INT (fn_2_63210, A(0), BKJ_SIZE) { bkj_execute(GM_PASS); }
GM_HLE_VOID(fn_2_63240, A(0), BKJ_SIZE) { bkj_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_63290, A(0), BKJ_SIZE) { bkj_d0a40(GM_PASS); }
GM_HLE_INT (fn_2_63560, A(0), BKJ_SIZE) { bkj_d0d10(GM_PASS); }
GM_HLE_VOID(fn_2_63570, A(0), BKJ_SIZE) { bkj_d0d20(GM_PASS); }
GM_HLE_VOID(fn_2_63880, A(0), BKJ_SIZE) { bkj_d1030(GM_PASS); }
GM_HLE_VOID(fn_2_63CD0, A(0), BKJ_SIZE) { bkj_d1480(GM_PASS); }
GM_HLE_VOID(fn_2_63D80, A(0), BKJ_SIZE) { bkj_noop_d1530(GM_PASS); }
GM_HLE_VOID(fn_2_63D90, A(0), BKJ_SIZE) { bkj_noop_d1540(GM_PASS); }
GM_HLE_VOID(fn_2_63DA0, A(0), BKJ_SIZE) { bkj_d1550(GM_PASS); }
GM_HLE_VOID(fn_2_63DD0, A(0), BKJ_SIZE) { bkj_d1580(GM_PASS); }
GM_HLE_VOID(fn_2_63EF0, A(0), BKJ_SIZE) { bkj_noop_d16a0(GM_PASS); }
GM_HLE_VOID(fn_2_63F00, A(0), BKJ_SIZE) { bkj_d16b0(GM_PASS); }
GM_HLE_VOID(fn_2_63F2C, A(0), BKJ_SIZE) { bkj_noop_d16dc(GM_PASS); }
GM_HLE_VOID(fn_2_63F30, A(0), BKJ_SIZE) { bkj_d16e0(GM_PASS); }
GM_HLE_VOID(fn_2_63F60, A(0), BKJ_SIZE) { bkj_noop_d1710(GM_PASS); }
GM_HLE_VOID(fn_2_63F70, A(0), BKJ_SIZE) { bkj_d1720(GM_PASS); }
GM_HLE_VOID(fn_2_63F94, A(0), BKJ_SIZE) { bkj_noop_d1744(GM_PASS); }
GM_HLE_VOID(fn_2_63FA0, A(0), BKJ_SIZE) { bkj_d1750(GM_PASS); }
GM_HLE_VOID(fn_2_64070, A(0), BKJ_SIZE) { bkj_noop_d1820(GM_PASS); }
GM_HLE_VOID(fn_2_64080, A(0), BKJ_SIZE) { bkj_d1830(GM_PASS); }
GM_HLE_VOID(fn_2_64460, A(0), BKJ_SIZE) { bkj_initializeState_DemoAfterJrCBattle(GM_PASS); }
GM_HLE_VOID(fn_2_644E0, A(0), BKJ_SIZE) { bkj_finalizeState_DemoAfterJrCBattle(GM_PASS); }
GM_HLE_VOID(fn_2_644F0, A(0), BKJ_SIZE) { bkj_executeState_DemoAfterJrCBattle(GM_PASS); }
GM_HLE_VOID(fn_2_64A00, A(0), BKJ_SIZE) { bkj_noop_d21b0(GM_PASS); }
GM_HLE_INT (fn_2_64A10, A(0), BKJ_SIZE) { bkj_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_64A80, A(0), BKJ_SIZE) { bkj_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_64F20, A(0), BKJ_SIZE) { bkj_d26d0(GM_PASS); }
GM_HLE_INT (fn_2_65000, A(0), BKJ_SIZE) { bkj_d27b0(GM_PASS); }
GM_HLE_INT (fn_2_65010, A(0), BKJ_SIZE) { bkj_d27c0(GM_PASS); }
GM_HLE_INT (fn_2_65020, A(0), BKJ_SIZE) { bkj_d27d0(GM_PASS); }
GM_HLE_INT (fn_2_65030, A(0), BKJ_SIZE) { bkj_d27e0(GM_PASS); }
GM_HLE_INT (fn_2_65320, A(0), KRU_SIZE) { kru_build(GM_PASS); }
GM_HLE_INT (fn_2_653D0, A(0), KRU_SIZE) { kru_d2b80(GM_PASS); }
GM_HLE_INT (fn_2_653E0, A(0), KRU_SIZE) { kru_d2b90(GM_PASS); }
GM_HLE_INT (fn_2_653F0, A(0), KRU_SIZE) { kru_d2ba0(GM_PASS); }
GM_HLE_INT (fn_2_65400, A(0), KRU_SIZE) { kru_d2bb0(GM_PASS); }
GM_HLE_INT (fn_2_65410, A(0), KRU_SIZE) { kru_create(GM_PASS); }
GM_HLE_VOID(fn_2_65500, A(0), KRU_SIZE) { kru_createModel_2cb0(GM_PASS); }
GM_HLE_VOID(fn_2_655D0, A(0), KRU_SIZE) { kru_execute(GM_PASS); }
GM_HLE_VOID(fn_2_65630, A(0), KRU_SIZE) { kru_calcModel_2de0(GM_PASS); }
GM_HLE_INT (fn_2_65700, A(0), KRU_SIZE) { kru_draw(GM_PASS); }
GM_HLE_VOID(fn_2_65730, A(0), KRU_SIZE) { kru_postDraw(GM_PASS); }
GM_HLE_INT (fn_2_65740, A(0), KRU_SIZE) { kru_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_65750, A(0), KRU_SIZE) { kru_noop_d2f00(GM_PASS); }
GM_HLE_VOID(fn_2_65760, A(0), KRU_SIZE) { kru_noop_d2f10(GM_PASS); }
GM_HLE_VOID(fn_2_65770, A(0), KRU_SIZE) { kru_noop_d2f20(GM_PASS); }
GM_HLE_VOID(fn_2_65780, A(0), KRU_SIZE) { kru_d2f30(GM_PASS); }
GM_HLE_VOID(fn_2_65950, A(0), KRU_SIZE) { kru_d3100(GM_PASS); }
GM_HLE_VOID(fn_2_65A70, A(0), KRU_SIZE) { kru_noop_d3220(GM_PASS); }
GM_HLE_VOID(fn_2_65A80, A(0), KRU_SIZE) { kru_d3230(GM_PASS); }
GM_HLE_VOID(fn_2_65C10, A(0), KRU_SIZE) { kru_d33c0(GM_PASS); }
GM_HLE_VOID(fn_2_65E00, A(0), KRU_SIZE) { kru_noop_d35b0(GM_PASS); }
GM_HLE_VOID(fn_2_65E10, A(0), KRU_SIZE) { kru_effect_35c0(GM_PASS); }
GM_HLE_VOID(fn_2_66070, A(0), KRU_SIZE) { kru_noop_d3820(GM_PASS); }
GM_HLE_VOID(fn_2_66080, A(0), KRU_SIZE) { kru_noop_d3830(GM_PASS); }
GM_HLE_INT (fn_2_66090, A(0), KRU_SIZE) { kru_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_66140, A(0), KRU_SIZE) { kru_sinit(GM_PASS); }
GM_HLE_INT (fn_2_66940, A(0), KSC_SIZE) { ksc_build(GM_PASS); }
GM_HLE_INT (fn_2_669B0, A(0), KSC_SIZE) { ksc_d4160(GM_PASS); }
GM_HLE_INT (fn_2_669C0, A(0), KSC_SIZE) { ksc_d4170(GM_PASS); }
GM_HLE_INT (fn_2_669D0, A(0), KSC_SIZE) { ksc_create(GM_PASS); }
GM_HLE_VOID(fn_2_66AA0, A(0), KSC_SIZE) { ksc_createModel_4250(GM_PASS); }
GM_HLE_VOID(fn_2_66B80, A(0), KSC_SIZE) { ksc_execute(GM_PASS); }
GM_HLE_VOID(fn_2_66BE0, A(0), KSC_SIZE) { ksc_calcModel_4390(GM_PASS); }
GM_HLE_INT (fn_2_66CF0, A(0), KSC_SIZE) { ksc_draw(GM_PASS); }
GM_HLE_INT (fn_2_66D20, A(0), KSC_SIZE) { ksc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_66D50, A(0), KSC_SIZE) { ksc_d4500(GM_PASS); }
GM_HLE_VOID(fn_2_66DD0, A(0), KSC_SIZE) { ksc_noop_d4580(GM_PASS); }
GM_HLE_VOID(fn_2_66DE0, A(0), KSC_SIZE) { ksc_noop_d4590(GM_PASS); }
GM_HLE_VOID(fn_2_66DF0, A(0), KSC_SIZE) { ksc_effect_45a0(GM_PASS); }
GM_HLE_VOID(fn_2_66F80, A(0), KSC_SIZE) { ksc_d4730(GM_PASS); }
GM_HLE_VOID(fn_2_67020, A(0), KSC_SIZE) { ksc_noop_d47d0(GM_PASS); }
GM_HLE_INT (fn_2_67030, A(0), KSC_SIZE) { ksc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_670B0, A(0), KSC_SIZE) { ksc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_676C0, A(0), BR_SIZE) { br_build(GM_PASS); }
GM_HLE_INT (fn_2_67710, A(0), BR_SIZE) { br_create(GM_PASS); }
GM_HLE_INT (fn_2_67720, A(0), BR_SIZE) { br_dtor(GM_PASS); }
GM_HLE_INT (fn_2_67780, A(0), BIB_SIZE) { bib_build(GM_PASS); }
GM_HLE_INT (fn_2_677E0, A(0), BIB_SIZE) { bib_create(GM_PASS); }
GM_HLE_INT (fn_2_67940, A(0), BIB_SIZE) { bib_execute(GM_PASS); }
GM_HLE_INT (fn_2_67A00, A(0), BIB_SIZE) { bib_draw(GM_PASS); }
GM_HLE_VOID(fn_2_67A10, A(0), BIB_SIZE) { bib_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_67A20, A(0), BIB_SIZE) { bib_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_67A30, A(0), BIB_SIZE) { bib_playSound_51e0(GM_PASS); }
GM_HLE_VOID(fn_2_67BD0, A(0), BIB_SIZE) { bib_d5380(GM_PASS); }
GM_HLE_INT (fn_2_67BE0, A(0), BIB_SIZE) { bib_d5390(GM_PASS); }
GM_HLE_VOID(fn_2_67CB0, A(0), BIB_SIZE) { bib_thunk_d5460(GM_PASS); }
GM_HLE_VOID(fn_2_67CC0, A(0), BIB_SIZE) { bib_d5470(GM_PASS); }
GM_HLE_VOID(fn_2_67D00, A(0), BIB_SIZE) { bib_setEatTongue(GM_PASS); }
GM_HLE_VOID(fn_2_67D60, A(0), BIB_SIZE) { bib_initializeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_2_67D70, A(0), BIB_SIZE) { bib_finalizeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_2_67D80, A(0), BIB_SIZE) { bib_executeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_2_67DA4, A(0), BIB_SIZE) { bib_noop_d5554(GM_PASS); }
GM_HLE_VOID(fn_2_67DB0, A(0), BIB_SIZE) { bib_initializeState_EatNow(GM_PASS); }
GM_HLE_VOID(fn_2_67DC0, A(0), BIB_SIZE) { bib_finalizeState_EatNow(GM_PASS); }
GM_HLE_VOID(fn_2_67DD0, A(0), BIB_SIZE) { bib_executeState_EatNow(GM_PASS); }
GM_HLE_VOID(fn_2_67DE0, A(0), BIB_SIZE) { bib_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_67E30, A(0), BIB_SIZE) { bib_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_67E40, A(0), BIB_SIZE) { bib_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_67F00, A(0), BIB_SIZE) { bib_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_67F60, A(0), BIB_SIZE) { bib_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj02)
   The functions that work on the object and the pointers in it alone (no calls - tail calls included -, no loops, no stores
   to fixed addresses: the empty ones, most states' initializes and finalizes, the dActor_c virtuals'
   copies and the classes' small getters and setters) over a scratch object
   whose words are small numbers or pointers into the scratch (the low 128 KB, where a small number
   used as a pointer lands, compared and put back too); run once from the barrel's execute (no
   stock input creates one: run with RT_WARP=1,1,0,0, 2-2). Not here: what needs the models, the
   sounds, the background, the players and the state machines. */
#define O2_SCRATCH          0x80380000u
#define O2_SCRATCH_LEN      0x2000
#define O2_S_PTR            (O2_SCRATCH + 0x1FF0)
#define O2_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O2_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O2_LOWMEM_LEN       0x20000
static const gm_test_t o2_tests[] = {
    GM_TEST(fn_2_53890, 0, ""), GM_TEST(fn_2_53B00, 0, "ii"), GM_TEST(fn_2_53B30, 0, "i"), GM_TEST(fn_2_53BC0, 0, "PP"),
    GM_TEST(fn_2_53C68, 0, ""), GM_TEST(fn_2_55070, 0, "P"), GM_TEST(fn_2_55580, 0, ""), GM_TEST(fn_2_55750, 0, ""),
    GM_TEST(fn_2_55760, 0, ""), GM_TEST(fn_2_55F50, 0, ""), GM_TEST(fn_2_560F0, 0, "P"), GM_TEST(fn_2_56430, 0, ""),
    GM_TEST(fn_2_56440, 0, ""), GM_TEST(fn_2_564D0, 0, ""), GM_TEST(fn_2_564E0, 0, ""), GM_TEST(fn_2_565A0, 0, "i"),
    GM_TEST(fn_2_565C0, 0, ""), GM_TEST(fn_2_56E30, 0, ""), GM_TEST(fn_2_57990, 0, "i"), GM_TEST(fn_2_579D0, 0, "Pi"),
    GM_TEST(fn_2_57EC0, 0, "i"), GM_TEST(fn_2_57EE0, 0, ""), GM_TEST(fn_2_57EF0, 0, ""), GM_TEST(fn_2_57F00, 0, ""),
    GM_TEST(fn_2_58010, 0, ""), GM_TEST(fn_2_58140, 0, ""), GM_TEST(fn_2_58150, 0, ""), GM_TEST(fn_2_58380, 0, ""),
    GM_TEST(fn_2_58560, 0, ""), GM_TEST(fn_2_58870, 0, ""), GM_TEST(fn_2_58890, 0, ""), GM_TEST(fn_2_589C0, 0, ""),
    GM_TEST(fn_2_589D0, 0, ""), GM_TEST(fn_2_589E0, 0, ""), GM_TEST(fn_2_59050, 0, ""), GM_TEST(fn_2_59880, 0, "i"),
    GM_TEST(fn_2_598A0, 0, ""), GM_TEST(fn_2_59A30, 0, ""), GM_TEST(fn_2_59C00, 0, ""), GM_TEST(fn_2_59D70, 0, ""),
    GM_TEST(fn_2_59F50, 0, "iP"), GM_TEST(fn_2_59FB0, 0, ""), GM_TEST(fn_2_5A0B0, 0, ""), GM_TEST(fn_2_5A0C0, 0, ""),
    GM_TEST(fn_2_5A880, 0, "i"), GM_TEST(fn_2_5AB40, 0, ""), GM_TEST(fn_2_5ADA0, 0, ""), GM_TEST(fn_2_5ADB0, 0, ""),
    GM_TEST(fn_2_5ADC0, 0, ""), GM_TEST(fn_2_5ADD0, 0, "i"), GM_TEST(fn_2_5ADE0, 0, ""), GM_TEST(fn_2_5ADF0, 0, ""),
    GM_TEST(fn_2_5B100, 0, ""), GM_TEST(fn_2_5B110, 0, ""), GM_TEST(fn_2_5B470, 0, ""), GM_TEST(fn_2_5B7D0, 0, ""),
    GM_TEST(fn_2_5B7E0, 0, ""), GM_TEST(fn_2_5B7F0, 0, ""), GM_TEST(fn_2_5B800, 0, ""), GM_TEST(fn_2_5BE90, 0, ""),
    GM_TEST(fn_2_5BEA0, 0, ""), GM_TEST(fn_2_5BEB0, 0, ""), GM_TEST(fn_2_5BEC0, 0, ""), GM_TEST(fn_2_5BED0, 0, ""),
    GM_TEST(fn_2_5BEE0, 0, ""), GM_TEST(fn_2_5C0F0, 0, "Pi"), GM_TEST(fn_2_5C830, 0, ""), GM_TEST(fn_2_5E320, 0, "Pi"),
    GM_TEST(fn_2_5E3C0, 0, "PP"), GM_TEST(fn_2_5E480, 0, ""), GM_TEST(fn_2_5E790, 0, ""), GM_TEST(fn_2_5EC30, 0, ""),
    GM_TEST(fn_2_5F660, 0, ""), GM_TEST(fn_2_601A0, 0, ""), GM_TEST(fn_2_60CE0, 0, "Pi"), GM_TEST(fn_2_60D80, 0, ""),
    GM_TEST(fn_2_61CC0, 0, ""), GM_TEST(fn_2_61CD0, 0, ""), GM_TEST(fn_2_61CE0, 0, ""), GM_TEST(fn_2_625E0, 0, ""),
    GM_TEST(fn_2_62EE0, 0, "iP"), GM_TEST(fn_2_63060, 0, "ii"), GM_TEST(fn_2_63090, 0, ""), GM_TEST(fn_2_63170, 0, "P"),
    GM_TEST(fn_2_63560, 0, ""), GM_TEST(fn_2_63D80, 0, ""), GM_TEST(fn_2_63D90, 0, ""), GM_TEST(fn_2_63EF0, 0, ""),
    GM_TEST(fn_2_63F2C, 0, ""), GM_TEST(fn_2_63F60, 0, ""), GM_TEST(fn_2_63F94, 0, ""), GM_TEST(fn_2_64070, 0, ""),
    GM_TEST(fn_2_644E0, 0, ""), GM_TEST(fn_2_64A00, 0, ""), GM_TEST(fn_2_65000, 0, ""), GM_TEST(fn_2_65010, 0, ""),
    GM_TEST(fn_2_65020, 0, ""), GM_TEST(fn_2_65030, 0, ""), GM_TEST(fn_2_653D0, 0, ""), GM_TEST(fn_2_653E0, 0, ""),
    GM_TEST(fn_2_653F0, 0, ""), GM_TEST(fn_2_65400, 0, ""), GM_TEST(fn_2_65740, 0, ""), GM_TEST(fn_2_65750, 0, ""),
    GM_TEST(fn_2_65760, 0, ""), GM_TEST(fn_2_65770, 0, ""), GM_TEST(fn_2_65A70, 0, ""), GM_TEST(fn_2_65E00, 0, ""),
    GM_TEST(fn_2_66070, 0, ""), GM_TEST(fn_2_66080, 0, ""), GM_TEST(fn_2_669B0, 0, ""), GM_TEST(fn_2_669C0, 0, ""),
    GM_TEST(fn_2_66DD0, 0, ""), GM_TEST(fn_2_66DE0, 0, ""), GM_TEST(fn_2_67020, 0, ""), GM_TEST(fn_2_67710, 0, ""),
    GM_TEST(fn_2_67A00, 0, ""), GM_TEST(fn_2_67A10, 0, ""), GM_TEST(fn_2_67A20, 0, ""), GM_TEST(fn_2_67D60, 0, ""),
    GM_TEST(fn_2_67D70, 0, ""), GM_TEST(fn_2_67DA4, 0, ""), GM_TEST(fn_2_67DB0, 0, ""), GM_TEST(fn_2_67DC0, 0, ""),
    GM_TEST(fn_2_67DD0, 0, ""), GM_TEST(fn_2_67DE0, 0, "ii"), GM_TEST(fn_2_67E30, 0, ""),
};
static void o2_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O2_SCRATCH_LEN; a += 4)
        gm_set_u32(O2_SCRATCH + a, gm_rand() % 2 ? O2_SCRATCH + (gm_rand() % O2_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o2_arg(char k) {
    if (k == 'P') return O2_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o2_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj02")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O2_SCRATCH, O2_SCRATCH_LEN, O2_LOWMEM, O2_LOWMEM_LEN };
    const gm_selftest_t t = { "obj02", o2_tests, (int)(sizeof o2_tests / sizeof *o2_tests), 300, r, 2, o2_randomize, o2_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

