/* gm_obj_01.c - d_basesNP's stage-object units (linked 0x807B40B0-0x807C0E6F), the profiles built
 * at 0x807B40B0-0x807C0190: the background liquids (AC_BG_WATER, _LAVA, _POISON, _SAND, _CLOUD,
 * _MOYA: one class, daBGpolygon_c, its name from its StateIDs), daAutoScroolSwich_c
 * (AC_AUTOSCROOL_SWICH), dAwa_c (AWA: a water bubble), daBarnarMgr_c (BARNAR_MGR),
 * daBattleGame_c / daBattleKinopio_c / daBattleItem_c (the coin battle's AC_BATTLE_GAME, _KINOPIO,
 * _ITEM), daBeltNeedle_c (BELT_NEEDLE), daBgCenter_c (BG_CENTER),
 * daBgmInterlockingDummyBlock_c and its manager (the music-synced blocks), daBigShell_c
 * (AC_BIGSHELL), daBigHanaMgr_c (BIGHANA_MGR), daCopyRight_c (AC_COPYRIGHT), daBlockCoin_c
 * (AC_BLOCK_COIN), daBlockGroup_c (AC_BLOCK_GROUP) and daBlockLight_c (BLOCK_LIGHT): the game's
 * own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_obj-01.md). Functions that
 * were in gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: NSMBW-Decomp's for dAwa_c (d_awa.cpp, reference only); the other classes' from the
 * StateID names their static inits register, or made from their profiles (daBarnarMgr_c,
 * daBattleKinopio_c, daBgCenter_c, daBlockCoin_c, daBlockGroup_c); the virtuals by
 * their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers); the rest by use (a name whose
 * comment starts "probably" is a reading of its calls and fields, not of every branch). Not here:
 * the StateID template copies (gm_state_ids.c), and five weak copies of dEn_c's inline functions
 * in daAutoScroolSwich_c's unit (isFunsui, beginFunsui, endFunsui, calcBoyonScale, isQuakeDamage:
 * hle_funcs.txt lists by name, and the main program and d_enemiesNP have copies of the same name).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define BG_SIZE             107776      /* daBGpolygon_c */
#define AS_SIZE             1920        /* daAutoScroolSwich_c */
#define AW_SIZE             1088        /* dAwa_c */
#define BNM_SIZE            936         /* daBarnarMgr_c */
#define BTG_SIZE            992         /* daBattleGame_c */
#define BTK_SIZE            1184        /* daBattleKinopio_c */
#define BTI_SIZE            1776        /* daBattleItem_c */
#define BN_SIZE             1048        /* daBeltNeedle_c */
#define BC_SIZE             920         /* daBgCenter_c */
#define IB_SIZE             1552        /* daBgmInterlockingDummyBlock_c */
#define IBM_SIZE            1024        /* daBgmInterlockingDummyBlockMgr_c */
#define BSH_SIZE            1504        /* daBigShell_c */
#define BHM_SIZE            992         /* daBigHanaMgr_c */
#define CR_SIZE             1072        /* daCopyRight_c */
#define BCO_SIZE            920         /* daBlockCoin_c */
#define BGR_SIZE            920         /* daBlockGroup_c */
#define BLT_SIZE            1432        /* daBlockLight_c */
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
#define IBM_STATE           916         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define IBM_STATE_MGR       940         /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define ACTORMNG_P          0x80429D40u /* dActorMng_c::m_instance */
#define AS_BSS_5EA8         0x80995EA8u /* (daAutoScroolSwich_c's bss, by use) */
#define AS_DATA_100C        0x8095100Cu /* (daAutoScroolSwich_c's data, by use) */
#define AS_DATA_1018        0x80951018u /* (daAutoScroolSwich_c's data, by use) */
#define AS_DATA_13EC        0x809513ECu /* (daAutoScroolSwich_c's data, by use) */
#define AS_MEMBER_VT_1328   0x80951328u /* a member's vtable (its destructor, then 3 of this unit's functions) (by use) */
#define AS_PROFILE          0x80951000u /* the profile AC_AUTOSCROOL_SWICH (its build first) and the unit's data after it */
#define AS_RO_5BE8          0x80935BE8u /* (daAutoScroolSwich_c's rodata, by use) */
#define AS_SID_HITWAIT      0x80995EF8u /* daAutoScroolSwich_c StateID_HitWait (sFStateID_c, its static init) */
#define AS_SID_WAIT         0x80995EB8u /* daAutoScroolSwich_c StateID_Wait (sFStateID_c, its static init) */
#define AS_VTABLE           0x8095103Cu /* daAutoScroolSwich_c's vtable */
#define AW_DATA_142C        0x8095142Cu /* (dAwa_c's data, by use) */
#define AW_DATA_1444        0x80951444u /* (dAwa_c's data, by use) */
#define AW_M3D_BANM_VT_1528 0x80951528u /* an m3d::banm_c-derived member's vtable (its destructor, getType, then m3d::banm_c's) */
#define AW_RO_5C28          0x80935C28u /* (dAwa_c's rodata, by use) */
#define AW_VTABLE           0x80951450u /* dAwa_c's vtable */
#define BCO_RO_5E10         0x80935E10u /* (daBlockCoin_c's rodata, by use) */
#define BCO_VTABLE          0x80952D4Cu /* daBlockCoin_c's vtable */
#define BC_VTABLE           0x80951ECCu /* daBgCenter_c's vtable */
#define BGR_VTABLE          0x80952E2Cu /* daBlockGroup_c's vtable */
#define BG_BSS_5C28         0x80995C28u /* (daBGpolygon_c's bss, by use) */
#define BG_DATA_0FC8        0x80950FC8u /* (daBGpolygon_c's data, by use) */
#define BG_M3D_SCNLEAF_VT_0C38 0x80950C38u /* an m3d::scnLeaf_c-derived member's vtable (its destructor, getType, then m3d::scnLeaf_c's) */
#define BG_M3D_SCNLEAF_VT_0C58 0x80950C58u /* an m3d::scnLeaf_c-derived member's vtable (its destructor, getType, then m3d::scnLeaf_c's) */
#define BG_PROFILE          0x80950B10u /* the profile AC_BG_WATER (its build first) and the unit's data after it */
#define BG_RO_5AD8          0x80935AD8u /* (daBGpolygon_c's rodata, by use) */
#define BG_RO_5B28          0x80935B28u /* (daBGpolygon_c's rodata, by use) */
#define BG_RO_5B7C          0x80935B7Cu /* (daBGpolygon_c's rodata, by use) */
#define BG_SID_NONMOVE      0x80995C38u /* daBGpolygon_c StateID_NonMove (sFStateID_c, its static init) */
#define BG_SID_SWITCHAUTOSCRDOWNMOVE 0x80995E78u /* daBGpolygon_c StateID_SwitchAutoScrDownMove (sFStateID_c, its static init) */
#define BG_SID_SWITCHAUTOSCRDOWNWAIT 0x80995D38u /* daBGpolygon_c StateID_SwitchAutoScrDownWait (sFStateID_c, its static init) */
#define BG_SID_SWITCHAUTOSCRRESERVEDOWN 0x80995E38u /* daBGpolygon_c StateID_SwitchAutoScrReserveDown (sFStateID_c, its static init) */
#define BG_SID_SWITCHAUTOSCRRESERVEUP 0x80995D78u /* daBGpolygon_c StateID_SwitchAutoScrReserveUp (sFStateID_c, its static init) */
#define BG_SID_SWITCHAUTOSCRUPMOVE 0x80995DB8u /* daBGpolygon_c StateID_SwitchAutoScrUpMove (sFStateID_c, its static init) */
#define BG_SID_SWITCHAUTOSCRUPWAIT 0x80995DF8u /* daBGpolygon_c StateID_SwitchAutoScrUpWait (sFStateID_c, its static init) */
#define BG_VTABLE           0x80950B58u /* daBGpolygon_c's vtable */
#define BHM_BSS_6358        0x80996358u /* (daBigHanaMgr_c's bss, by use) */
#define BHM_DATA_2A98       0x80952A98u /* (daBigHanaMgr_c's data, by use) */
#define BHM_DATA_2B70       0x80952B70u /* (daBigHanaMgr_c's data, by use) */
#define BHM_PROFILE         0x809529A8u /* the profile BIGHANA_MGR (its build first) and the unit's data after it */
#define BHM_RO_5DE8         0x80935DE8u /* (daBigHanaMgr_c's rodata, by use) */
#define BHM_SID_WAIT        0x80996548u /* daBigHanaMgr_c StateID_Wait (sFStateID_c, its static init) */
#define BHM_SID_WAKI        0x809965C8u /* daBigHanaMgr_c StateID_Waki (sFStateID_c, its static init) */
#define BHM_VTABLE          0x809529B8u /* daBigHanaMgr_c's vtable */
#define BLT_BSS_6638        0x80996638u /* (daBlockLight_c's bss, by use) */
#define BLT_DATA_2F0C       0x80952F0Cu /* (daBlockLight_c's data, by use) */
#define BLT_DATA_3094       0x80953094u /* (daBlockLight_c's data, by use) */
#define BLT_DATA_8784       0x80958784u /* (daBlockLight_c's data, by use) */
#define BLT_PROFILE         0x80952F00u /* the profile BLOCK_LIGHT (its build first) and the unit's data after it */
#define BLT_RO_5E38         0x80935E38u /* (daBlockLight_c's rodata, by use) */
#define BLT_SID_MOVE        0x80996644u /* daBlockLight_c StateID_Move (sFStateID_c, its static init) */
#define BLT_VTABLE          0x80952F30u /* daBlockLight_c's vtable */
#define BNM_VTABLE          0x8095154Cu /* daBarnarMgr_c's vtable */
#define BN_BSS_60A8         0x809960A8u /* (daBeltNeedle_c's bss, by use) */
#define BN_BSS_60E8         0x809960E8u /* (daBeltNeedle_c's bss, by use) */
#define BN_BSS_60F0         0x809960F0u /* (daBeltNeedle_c's bss, by use) */
#define BN_DATA_1E88        0x80951E88u /* (daBeltNeedle_c's data, by use) */
#define BN_PROFILE          0x80951D28u /* the profile BELT_NEEDLE (its build first) and the unit's data after it */
#define BN_RO_5D08          0x80935D08u /* (daBeltNeedle_c's rodata, by use) */
#define BN_RO_5D78          0x80935D78u /* (daBeltNeedle_c's rodata, by use) */
#define BN_RO_5D80          0x80935D80u /* (daBeltNeedle_c's rodata, by use) */
#define BN_SID_MOVEATTACH   0x809960B8u /* daBeltNeedle_c StateID_MoveAttach (sFStateID_c, its static init) */
#define BN_VTABLE           0x80951D60u /* daBeltNeedle_c's vtable */
#define BSH_BSS_6318        0x80996318u /* (daBigShell_c's bss, by use) */
#define BSH_DATA_2970       0x80952970u /* (daBigShell_c's data, by use) */
#define BSH_PROFILE         0x809527D8u /* the profile AC_BIGSHELL (its build first) and the unit's data after it */
#define BSH_RO_5DB8         0x80935DB8u /* (daBigShell_c's rodata, by use) */
#define BSH_SID_WAIT        0x80996328u /* daBigShell_c StateID_Wait (sFStateID_c, its static init) */
#define BSH_VTABLE          0x80952850u /* daBigShell_c's vtable */
#define BTG_BSS_5F28        0x80995F28u /* (daBattleGame_c's bss, by use) */
#define BTG_DATA_1854       0x80951854u /* (daBattleGame_c's data, by use) */
#define BTG_PROFILE         0x80951620u /* the profile AC_BATTLE_GAME (its build first) and the unit's data after it */
#define BTG_SID_DEMOSTART_SOUNDSTARTWAIT 0x80995F78u /* daBattleGame_c StateID_DemoStart_SoundStartWait (sFStateID_c, its static init) */
#define BTG_SID_DEMOSTART_WAIT 0x80995F38u /* daBattleGame_c StateID_DemoStart_Wait (sFStateID_c, its static init) */
#define BTG_VTABLE          0x80951630u /* daBattleGame_c's vtable */
#define BTI_BSS_6028        0x80996028u /* (daBattleItem_c's bss, by use) */
#define BTI_DATA_1B40       0x80951B40u /* (daBattleItem_c's data, by use) */
#define BTI_DATA_1B58       0x80951B58u /* (daBattleItem_c's data, by use) */
#define BTI_DATA_1CF0       0x80951CF0u /* (daBattleItem_c's data, by use) */
#define BTI_PROFILE         0x809519E8u /* the profile AC_BATTLE_ITEM (its build first) and the unit's data after it */
#define BTI_RO_5C98         0x80935C98u /* (daBattleItem_c's rodata, by use) */
#define BTI_SID_UPMOVE      0x80996038u /* daBattleItem_c StateID_UpMove (sFStateID_c, its static init) */
#define BTI_SID_WAIT        0x80996078u /* daBattleItem_c StateID_Wait (sFStateID_c, its static init) */
#define BTI_VTABLE          0x80951B70u /* daBattleItem_c's vtable */
#define BTK_DATA_18DC       0x809518DCu /* (daBattleKinopio_c's data, by use) */
#define BTK_PROFILE         0x80951888u /* the profile AC_BATTLE_KINOPIO (its build first) and the unit's data after it */
#define BTK_VTABLE          0x809518FCu /* daBattleKinopio_c's vtable */
#define CD_P                0x80429E98u /* dCd_c::m_instance */
#define CR_BSS_65F8         0x809965F8u /* (daCopyRight_c's bss, by use) */
#define CR_DATA_2D08        0x80952D08u /* (daCopyRight_c's data, by use) */
#define CR_PROFILE          0x80952BA8u /* the profile AC_COPYRIGHT (its build first) and the unit's data after it */
#define CR_SID_WAIT         0x80996608u /* daCopyRight_c StateID_Wait (sFStateID_c, its static init) */
#define CR_VTABLE           0x80952BE8u /* daCopyRight_c's vtable */
#define DAENBLOCKMAIN_C_OPHYSICSCALLBACK 0x80020BF0u /* daEnBlockMain_c::OPhysicsCallback1 */
#define DAENBLOCKMAIN_C_OPHYSICSCA_0E70 0x80020E70u /* daEnBlockMain_c::OPhysicsCallback2 */
#define DAENBLOCKMAIN_C_OPHYSICSCA_1010 0x80021010u /* daEnBlockMain_c::OPhysicsCallback3 */
#define DAENBLOCKMAIN_C_STATEID_DOWNMOVE 0x80352A74u /* daEnBlockMain_c::StateID_DownMove */
#define DAENBLOCKMAIN_C_STATEID_UPMOVE 0x80352A34u /* daEnBlockMain_c::StateID_UpMove */
#define DAENBLOCKMAIN_C___VT 0x80301EA8u /* daEnBlockMain_c::__vt */
#define DAPYDEMOMNG_C_MSPINSTANCE 0x80429C94u /* daPyDemoMng_c::mspInstance */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DCIRCLELIGHTMASK_C___VT 0x80317860u /* dCircleLightMask_c::__vt */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_802FD328          0x802FD328u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80355CD0          0x80355CD0u /* (by use) */
#define D_80355D0C          0x80355D0Cu /* (by use) */
#define D_80429CF8          0x80429CF8u /* (by use) */
#define D_80429CFA          0x80429CFAu /* (by use) */
#define D_80429D18          0x80429D18u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8076F390          0x8076F390u /* (by use) */
#define D_8076F3D0          0x8076F3D0u /* (by use) */
#define D_807BBB00          0x807BBB00u /* (by use) */
#define D_807BE010          0x807BE010u /* (by use) */
#define D_807BE860          0x807BE860u /* (by use) */
#define D_807BFC70          0x807BFC70u /* (by use) */
#define D_807C0B20          0x807C0B20u /* (by use) */
#define ENEMYMNG_P          0x80429F10u /* dEnemyMng_c::m_instance */
#define FADER_P             0x8042A440u /* mFader_c::mFader */
#define FN_BHM_INITIDLINK   0x807BF5D0u /* bhm_initIdLink (a function pointer) */
#define FN_BN_NOOP_BAE10    0x807BAE10u /* bn_noop_bae10 (a function pointer) */
#define FN_BSH_STATEIF2A98_DTOR 0x807BE9E0u /* bsh_stateIf2A98_dtor (a function pointer) */
#define F_0                 0x80935B9Cu /* 0f */
#define F_0_00390625        0x80935BA0u /* 0.00390625f */
#define F_0_1               0x80935C68u /* 0.1f */
#define F_0_5               0x80935B14u /* 0.5f */
#define F_0_5C18            0x80935C18u /* 0f */
#define F_0_5C64            0x80935C64u /* 0f */
#define F_0_5C90            0x80935C90u /* 0f */
#define F_0_5CC0            0x80935CC0u /* 0f */
#define F_0_5D38            0x80935D38u /* 0f */
#define F_0_5D98            0x80935D98u /* 0f */
#define F_0_5DA0            0x80935DA0u /* 0f */
#define F_0_5DE8            0x80935DE8u /* 0f */
#define F_0_5E38            0x80935E38u /* 0f */
#define F_0_5_5C9C          0x80935C9Cu /* 0.5f */
#define F_1                 0x80935C60u /* 1f */
#define F_112               0x80935B18u /* 112f */
#define F_119               0x80935DA4u /* 119f */
#define F_16                0x80935B68u /* 16f */
#define F_160               0x80935E3Cu /* 160f */
#define F_1_5C78            0x80935C78u /* 1f */
#define F_1_5CA0            0x80935CA0u /* 1f */
#define F_1_5D94            0x80935D94u /* 1f */
#define F_1_5E40            0x80935E40u /* 1f */
#define F_2                 0x80935C6Cu /* 2f */
#define F_2000              0x80935B1Cu /* 2000f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_3                 0x80935B98u /* 3f */
#define F_3600              0x80935DA8u /* 3600f */
#define F_4                 0x80935B04u /* 4f */
#define F_4000              0x80935B20u /* 4000f */
#define F_4_5CC8            0x80935CC8u /* 4f */
#define F_8                 0x80935B0Cu /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_8_5CCC            0x80935CCCu /* 8f */
#define F_8_5E08            0x80935E08u /* 8f */
#define F_M2                0x80935C70u /* -2f */
#define F_M4                0x80935C94u /* -4f */
#define F_M8                0x80935BC8u /* -8f */
#define IBM_BSS_62D0        0x809962D0u /* (daBgmInterlockingDummyBlockMgr_c's bss, by use) */
#define IBM_BSS_6310        0x80996310u /* (daBgmInterlockingDummyBlockMgr_c's bss, by use) */
#define IBM_DATA_27A4       0x809527A4u /* (daBgmInterlockingDummyBlockMgr_c's data, by use) */
#define IBM_PROFILE         0x80952560u /* the profile BGM_INTERLOCKING_DUMMY_BLOCK_MGR (its build first) and the unit's data after it */
#define IBM_SID_WAIT        0x809962E0u /* daBgmInterlockingDummyBlockMgr_c StateID_Wait (sFStateID_c, its static init) */
#define IBM_STATE_FCT_VT    0x809526A0u /* sFStateFct_c<daBgmInterlockingDummyBlockMgr_c>'s vtable */
#define IBM_STATE_MGR_VT_2640 0x80952640u /* dStateMgr_c<daBgmInterlockingDummyBlockMgr_c>'s vtable */
#define IBM_STATE_MGR_VT_2670 0x80952670u /* dStateMgr_c<daBgmInterlockingDummyBlockMgr_c>'s vtable */
#define IBM_STATE_VT        0x809526B8u /* sFState_c<daBgmInterlockingDummyBlockMgr_c>'s vtable */
#define IBM_VTABLE          0x8095256Cu /* daBgmInterlockingDummyBlockMgr_c's vtable */
#define IB_BSS_6110         0x80996110u /* (daBgmInterlockingDummyBlock_c's bss, by use) */
#define IB_BSS_6310         0x80996310u /* (daBgmInterlockingDummyBlock_c's bss, by use) */
#define IB_DATA_1FF8        0x80951FF8u /* (daBgmInterlockingDummyBlock_c's data, by use) */
#define IB_DATA_2528        0x80952528u /* (daBgmInterlockingDummyBlock_c's data, by use) */
#define IB_PROFILE          0x80951FA0u /* the profile BGM_INTERLOCKING_DUMMY_BLOCK (its build first) and the unit's data after it */
#define IB_RO_5D90          0x80935D90u /* (daBgmInterlockingDummyBlock_c's rodata, by use) */
#define IB_SID_MOVELEFTLEADER 0x809961E0u /* daBgmInterlockingDummyBlock_c StateID_MoveLeftLeader (sFStateID_c, its static init) */
#define IB_SID_MOVELEFTNORMAL 0x80996260u /* daBgmInterlockingDummyBlock_c StateID_MoveLeftNormal (sFStateID_c, its static init) */
#define IB_SID_MOVERIGHTLEADER 0x809961A0u /* daBgmInterlockingDummyBlock_c StateID_MoveRightLeader (sFStateID_c, its static init) */
#define IB_SID_MOVERIGHTNORMAL 0x80996220u /* daBgmInterlockingDummyBlock_c StateID_MoveRightNormal (sFStateID_c, its static init) */
#define IB_SID_WAITFORLEADER 0x80996120u /* daBgmInterlockingDummyBlock_c StateID_WaitForLeader (sFStateID_c, its static init) */
#define IB_SID_WAITFORNORMAL 0x80996160u /* daBgmInterlockingDummyBlock_c StateID_WaitForNormal (sFStateID_c, its static init) */
#define IB_SID_WAITREADY    0x809962A0u /* daBgmInterlockingDummyBlock_c StateID_WaitReady (sFStateID_c, its static init) */
#define IB_VTABLE           0x80952010u /* daBgmInterlockingDummyBlock_c's vtable */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */
#define WATERENTRYMNG_P     0x8042A100u /* dWaterEntryMng_c::m_instance */

/* 0x807B40B0: the profile's build (AC_BG_WATER): new daBGpolygon_c, its constructor inlined (the vtable 0x80950B58) */
static void bg_build(GM_CTX) {
    I2_FN(0x807B40B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 0x20000u;
    R(3) = R(3) - 23296;
    BL(0x807B40D0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807B40E0u, __ct__13dActorState_cFv_80066FC0);
        NV_R(27, R(28) + 976);
        R(3) = BG_VTABLE;
        gm_set_u32(R(28) + 96, R(3));
        R(3) = R(27);
        BL(0x807B40F8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(27) + 28, R(29));
        R(3) = R(27) + 32;
        BL(0x807B4108u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 96;
        BL(0x807B4110u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 172;
        NV_R(31, D_803295D8);
        gm_set_u32(R(27) + 160, R(31));
        gm_set_u32(R(27) + 164, R(29));
        gm_set_u32(R(27) + 168, R(29));
        BL(0x807B412Cu, hle___ct__12mAllocator_cFv);
        R(3) = R(27) + 216;
        NV_R(30, D_80329578);
        gm_set_u32(R(27) + 160, R(30));
        gm_set_u32(R(27) + 200, R(29));
        gm_set_u32(R(27) + 204, R(31));
        gm_set_u32(R(27) + 208, R(29));
        gm_set_u32(R(27) + 212, R(29));
        BL(0x807B4150u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 204, R(30));
        NV_R(26, R(28) + 1300);
        R(3) = R(26);
        gm_set_u32(R(27) + 244, R(29));
        BL(0x807B4164u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(26) + 28;
        BL(0x807B416Cu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(26) + 56, R(29));
        NV_R(27, R(26) + 64);
        R(3) = R(27);
        gm_set_u32(R(26) + 60, R(29));
        BL(0x807B4180u, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(31, 0x80770000u);
        R(3) = BG_M3D_SCNLEAF_VT_0C38;
        NV_R(30, 0x80770000u);
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(27) + 72;
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 4400;
        BL(0x807B41ACu, __construct_array_802DC9A0);
        R(3) = R(27) + 0x10000u;
        R(0) = -1;
        gm_set_u32(R(3) - 12664, R(0));
        NV_R(27, R(26) + 0x10000u);
        R(0) = 255;
        gm_set_u32(R(3) - 12660, R(0));
        NV_R(27, R(27) - 12580);
        R(3) = R(27);
        BL(0x807B41D0u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = R(27) + 392;
        R(4) = BG_M3D_SCNLEAF_VT_0C58;
        gm_set_u32(R(27) + 0, R(4));
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 20;
        BL(0x807B41F4u, __construct_array_802DC9A0);
        NV_R(30, 0x807B0000u);
        NV_R(31, 0x807B0000u);
        R(3) = R(27) + 752;
        R(6) = 4;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(7) = 20;
        BL(0x807B4214u, __construct_array_802DC9A0);
        R(3) = R(27) + 832;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(6) = 4;
        R(7) = 20;
        BL(0x807B422Cu, __construct_array_802DC9A0);
        R(3) = R(26) + 0x10000u;
        gm_set_u32(R(3) - 11520, R(29));
        gm_set_u32(R(3) - 11516, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x807B4260: an m3d::scnLeaf_c member's destructor (this, flags; vtable 0x80950C98) (by use) */
static void bg_m3d_scnLeaf_dtor_4260(GM_CTX) {
    I2_FN(0x807B4260u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807B428Cu, hle___dt__Q23m3d9scnLeaf_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807B429Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807B42C0: an m3d::scnLeaf_c member's destructor (this, flags; vtable 0x80950C78) (by use) */
static void bg_m3d_scnLeaf_dtor_42c0(GM_CTX) {
    I2_FN(0x807B42C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807B42F0u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807B4300u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807B4320: a member destroyed and freed (this, flags; operator delete) (by use) */
static void bg_memberDtor(GM_CTX) {
    I2_FN(0x807B4320u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807B4348u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807B4360: an m3d::scnLeaf_c member's destructor (this, flags; vtable 0x80950C38) (by use) */
static void bg_m3d_scnLeaf_dtor_4360(GM_CTX) {
    I2_FN(0x807B4360u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 12;
    R(4) = D_8076F390;
    R(6) = 4400;
    R(3) = R(3) + 72;
    BL(0x807B439Cu, __destroy_arr_802DCA98);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x807B43B4u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807B43C4u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807B43E0: (this): the word at + 0 set to -1 (an id cleared) (by use) */
static void bg_clearId(GM_CTX) {
    R(0) = -1;
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x807B43F0: an m3d::scnLeaf_c member's destructor (this, flags; vtable 0x80950C58) (by use) */
static void bg_m3d_scnLeaf_dtor_43f0(GM_CTX) {
    I2_FN(0x807B43F0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    NV_R(31, 0x807B0000u);
    R(5) = 4;
    R(4) = R(31) + 17184;
    R(6) = 20;
    R(3) = R(3) + 832;
    BL(0x807B4430u, __destroy_arr_802DCA98);
    R(3) = R(29) + 752;
    R(4) = R(31) + 17184;
    R(5) = 4;
    R(6) = 20;
    BL(0x807B4444u, __destroy_arr_802DCA98);
    R(3) = R(29) + 392;
    R(4) = D_8076F390;
    R(5) = 12;
    R(6) = 20;
    BL(0x807B445Cu, __destroy_arr_802DCA98);
    if (CMPS(R(29), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x807B4474u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807B4484u, __dl__FPv_802B9280);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807B44B0: the profile's build (AC_BG_LAVA): new daBGpolygon_c, as 0x807B40B0's (the same code) */
static void bg_build_lava(GM_CTX) {
    I2_FN(0x807B44B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 0x20000u;
    R(3) = R(3) - 23296;
    BL(0x807B44D0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807B44E0u, __ct__13dActorState_cFv_80066FC0);
        NV_R(27, R(28) + 976);
        R(3) = BG_VTABLE;
        gm_set_u32(R(28) + 96, R(3));
        R(3) = R(27);
        BL(0x807B44F8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(27) + 28, R(29));
        R(3) = R(27) + 32;
        BL(0x807B4508u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 96;
        BL(0x807B4510u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 172;
        NV_R(31, D_803295D8);
        gm_set_u32(R(27) + 160, R(31));
        gm_set_u32(R(27) + 164, R(29));
        gm_set_u32(R(27) + 168, R(29));
        BL(0x807B452Cu, hle___ct__12mAllocator_cFv);
        R(3) = R(27) + 216;
        NV_R(30, D_80329578);
        gm_set_u32(R(27) + 160, R(30));
        gm_set_u32(R(27) + 200, R(29));
        gm_set_u32(R(27) + 204, R(31));
        gm_set_u32(R(27) + 208, R(29));
        gm_set_u32(R(27) + 212, R(29));
        BL(0x807B4550u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 204, R(30));
        NV_R(26, R(28) + 1300);
        R(3) = R(26);
        gm_set_u32(R(27) + 244, R(29));
        BL(0x807B4564u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(26) + 28;
        BL(0x807B456Cu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(26) + 56, R(29));
        NV_R(27, R(26) + 64);
        R(3) = R(27);
        gm_set_u32(R(26) + 60, R(29));
        BL(0x807B4580u, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(31, 0x80770000u);
        R(3) = BG_M3D_SCNLEAF_VT_0C38;
        NV_R(30, 0x80770000u);
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(27) + 72;
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 4400;
        BL(0x807B45ACu, __construct_array_802DC9A0);
        R(3) = R(27) + 0x10000u;
        R(0) = -1;
        gm_set_u32(R(3) - 12664, R(0));
        NV_R(27, R(26) + 0x10000u);
        R(0) = 255;
        gm_set_u32(R(3) - 12660, R(0));
        NV_R(27, R(27) - 12580);
        R(3) = R(27);
        BL(0x807B45D0u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = R(27) + 392;
        R(4) = BG_M3D_SCNLEAF_VT_0C58;
        gm_set_u32(R(27) + 0, R(4));
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 20;
        BL(0x807B45F4u, __construct_array_802DC9A0);
        NV_R(30, 0x807B0000u);
        NV_R(31, 0x807B0000u);
        R(3) = R(27) + 752;
        R(6) = 4;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(7) = 20;
        BL(0x807B4614u, __construct_array_802DC9A0);
        R(3) = R(27) + 832;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(6) = 4;
        R(7) = 20;
        BL(0x807B462Cu, __construct_array_802DC9A0);
        R(3) = R(26) + 0x10000u;
        gm_set_u32(R(3) - 11520, R(29));
        gm_set_u32(R(3) - 11516, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x807B4660: the profile's build (AC_BG_POISON): new daBGpolygon_c, as 0x807B40B0's (the same code) */
static void bg_build_poison(GM_CTX) {
    I2_FN(0x807B4660u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 0x20000u;
    R(3) = R(3) - 23296;
    BL(0x807B4680u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807B4690u, __ct__13dActorState_cFv_80066FC0);
        NV_R(27, R(28) + 976);
        R(3) = BG_VTABLE;
        gm_set_u32(R(28) + 96, R(3));
        R(3) = R(27);
        BL(0x807B46A8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(27) + 28, R(29));
        R(3) = R(27) + 32;
        BL(0x807B46B8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 96;
        BL(0x807B46C0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 172;
        NV_R(31, D_803295D8);
        gm_set_u32(R(27) + 160, R(31));
        gm_set_u32(R(27) + 164, R(29));
        gm_set_u32(R(27) + 168, R(29));
        BL(0x807B46DCu, hle___ct__12mAllocator_cFv);
        R(3) = R(27) + 216;
        NV_R(30, D_80329578);
        gm_set_u32(R(27) + 160, R(30));
        gm_set_u32(R(27) + 200, R(29));
        gm_set_u32(R(27) + 204, R(31));
        gm_set_u32(R(27) + 208, R(29));
        gm_set_u32(R(27) + 212, R(29));
        BL(0x807B4700u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 204, R(30));
        NV_R(26, R(28) + 1300);
        R(3) = R(26);
        gm_set_u32(R(27) + 244, R(29));
        BL(0x807B4714u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(26) + 28;
        BL(0x807B471Cu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(26) + 56, R(29));
        NV_R(27, R(26) + 64);
        R(3) = R(27);
        gm_set_u32(R(26) + 60, R(29));
        BL(0x807B4730u, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(31, 0x80770000u);
        R(3) = BG_M3D_SCNLEAF_VT_0C38;
        NV_R(30, 0x80770000u);
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(27) + 72;
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 4400;
        BL(0x807B475Cu, __construct_array_802DC9A0);
        R(3) = R(27) + 0x10000u;
        R(0) = -1;
        gm_set_u32(R(3) - 12664, R(0));
        NV_R(27, R(26) + 0x10000u);
        R(0) = 255;
        gm_set_u32(R(3) - 12660, R(0));
        NV_R(27, R(27) - 12580);
        R(3) = R(27);
        BL(0x807B4780u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = R(27) + 392;
        R(4) = BG_M3D_SCNLEAF_VT_0C58;
        gm_set_u32(R(27) + 0, R(4));
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 20;
        BL(0x807B47A4u, __construct_array_802DC9A0);
        NV_R(30, 0x807B0000u);
        NV_R(31, 0x807B0000u);
        R(3) = R(27) + 752;
        R(6) = 4;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(7) = 20;
        BL(0x807B47C4u, __construct_array_802DC9A0);
        R(3) = R(27) + 832;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(6) = 4;
        R(7) = 20;
        BL(0x807B47DCu, __construct_array_802DC9A0);
        R(3) = R(26) + 0x10000u;
        gm_set_u32(R(3) - 11520, R(29));
        gm_set_u32(R(3) - 11516, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x807B4810: the profile's build (AC_BG_SAND): new daBGpolygon_c, as 0x807B40B0's (the same code) */
static void bg_build_sand(GM_CTX) {
    I2_FN(0x807B4810u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 0x20000u;
    R(3) = R(3) - 23296;
    BL(0x807B4830u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807B4840u, __ct__13dActorState_cFv_80066FC0);
        NV_R(27, R(28) + 976);
        R(3) = BG_VTABLE;
        gm_set_u32(R(28) + 96, R(3));
        R(3) = R(27);
        BL(0x807B4858u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(27) + 28, R(29));
        R(3) = R(27) + 32;
        BL(0x807B4868u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 96;
        BL(0x807B4870u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 172;
        NV_R(31, D_803295D8);
        gm_set_u32(R(27) + 160, R(31));
        gm_set_u32(R(27) + 164, R(29));
        gm_set_u32(R(27) + 168, R(29));
        BL(0x807B488Cu, hle___ct__12mAllocator_cFv);
        R(3) = R(27) + 216;
        NV_R(30, D_80329578);
        gm_set_u32(R(27) + 160, R(30));
        gm_set_u32(R(27) + 200, R(29));
        gm_set_u32(R(27) + 204, R(31));
        gm_set_u32(R(27) + 208, R(29));
        gm_set_u32(R(27) + 212, R(29));
        BL(0x807B48B0u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 204, R(30));
        NV_R(26, R(28) + 1300);
        R(3) = R(26);
        gm_set_u32(R(27) + 244, R(29));
        BL(0x807B48C4u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(26) + 28;
        BL(0x807B48CCu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(26) + 56, R(29));
        NV_R(27, R(26) + 64);
        R(3) = R(27);
        gm_set_u32(R(26) + 60, R(29));
        BL(0x807B48E0u, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(31, 0x80770000u);
        R(3) = BG_M3D_SCNLEAF_VT_0C38;
        NV_R(30, 0x80770000u);
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(27) + 72;
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 4400;
        BL(0x807B490Cu, __construct_array_802DC9A0);
        R(3) = R(27) + 0x10000u;
        R(0) = -1;
        gm_set_u32(R(3) - 12664, R(0));
        NV_R(27, R(26) + 0x10000u);
        R(0) = 255;
        gm_set_u32(R(3) - 12660, R(0));
        NV_R(27, R(27) - 12580);
        R(3) = R(27);
        BL(0x807B4930u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = R(27) + 392;
        R(4) = BG_M3D_SCNLEAF_VT_0C58;
        gm_set_u32(R(27) + 0, R(4));
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 20;
        BL(0x807B4954u, __construct_array_802DC9A0);
        NV_R(30, 0x807B0000u);
        NV_R(31, 0x807B0000u);
        R(3) = R(27) + 752;
        R(6) = 4;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(7) = 20;
        BL(0x807B4974u, __construct_array_802DC9A0);
        R(3) = R(27) + 832;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(6) = 4;
        R(7) = 20;
        BL(0x807B498Cu, __construct_array_802DC9A0);
        R(3) = R(26) + 0x10000u;
        gm_set_u32(R(3) - 11520, R(29));
        gm_set_u32(R(3) - 11516, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x807B49C0: the profile's build (AC_BG_CLOUD): new daBGpolygon_c, as 0x807B40B0's (the same code) */
static void bg_build_cloud(GM_CTX) {
    I2_FN(0x807B49C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 0x20000u;
    R(3) = R(3) - 23296;
    BL(0x807B49E0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807B49F0u, __ct__13dActorState_cFv_80066FC0);
        NV_R(27, R(28) + 976);
        R(3) = BG_VTABLE;
        gm_set_u32(R(28) + 96, R(3));
        R(3) = R(27);
        BL(0x807B4A08u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(27) + 28, R(29));
        R(3) = R(27) + 32;
        BL(0x807B4A18u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 96;
        BL(0x807B4A20u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 172;
        NV_R(31, D_803295D8);
        gm_set_u32(R(27) + 160, R(31));
        gm_set_u32(R(27) + 164, R(29));
        gm_set_u32(R(27) + 168, R(29));
        BL(0x807B4A3Cu, hle___ct__12mAllocator_cFv);
        R(3) = R(27) + 216;
        NV_R(30, D_80329578);
        gm_set_u32(R(27) + 160, R(30));
        gm_set_u32(R(27) + 200, R(29));
        gm_set_u32(R(27) + 204, R(31));
        gm_set_u32(R(27) + 208, R(29));
        gm_set_u32(R(27) + 212, R(29));
        BL(0x807B4A60u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 204, R(30));
        NV_R(26, R(28) + 1300);
        R(3) = R(26);
        gm_set_u32(R(27) + 244, R(29));
        BL(0x807B4A74u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(26) + 28;
        BL(0x807B4A7Cu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(26) + 56, R(29));
        NV_R(27, R(26) + 64);
        R(3) = R(27);
        gm_set_u32(R(26) + 60, R(29));
        BL(0x807B4A90u, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(31, 0x80770000u);
        R(3) = BG_M3D_SCNLEAF_VT_0C38;
        NV_R(30, 0x80770000u);
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(27) + 72;
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 4400;
        BL(0x807B4ABCu, __construct_array_802DC9A0);
        R(3) = R(27) + 0x10000u;
        R(0) = -1;
        gm_set_u32(R(3) - 12664, R(0));
        NV_R(27, R(26) + 0x10000u);
        R(0) = 255;
        gm_set_u32(R(3) - 12660, R(0));
        NV_R(27, R(27) - 12580);
        R(3) = R(27);
        BL(0x807B4AE0u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = R(27) + 392;
        R(4) = BG_M3D_SCNLEAF_VT_0C58;
        gm_set_u32(R(27) + 0, R(4));
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 20;
        BL(0x807B4B04u, __construct_array_802DC9A0);
        NV_R(30, 0x807B0000u);
        NV_R(31, 0x807B0000u);
        R(3) = R(27) + 752;
        R(6) = 4;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(7) = 20;
        BL(0x807B4B24u, __construct_array_802DC9A0);
        R(3) = R(27) + 832;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(6) = 4;
        R(7) = 20;
        BL(0x807B4B3Cu, __construct_array_802DC9A0);
        R(3) = R(26) + 0x10000u;
        gm_set_u32(R(3) - 11520, R(29));
        gm_set_u32(R(3) - 11516, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x807B4B70: the profile's build (AC_BG_MOYA): new daBGpolygon_c, as 0x807B40B0's (the same code) */
static void bg_build_moya(GM_CTX) {
    I2_FN(0x807B4B70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 0x20000u;
    R(3) = R(3) - 23296;
    BL(0x807B4B90u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807B4BA0u, __ct__13dActorState_cFv_80066FC0);
        NV_R(27, R(28) + 976);
        R(3) = BG_VTABLE;
        gm_set_u32(R(28) + 96, R(3));
        R(3) = R(27);
        BL(0x807B4BB8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(27) + 28, R(29));
        R(3) = R(27) + 32;
        BL(0x807B4BC8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 96;
        BL(0x807B4BD0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 172;
        NV_R(31, D_803295D8);
        gm_set_u32(R(27) + 160, R(31));
        gm_set_u32(R(27) + 164, R(29));
        gm_set_u32(R(27) + 168, R(29));
        BL(0x807B4BECu, hle___ct__12mAllocator_cFv);
        R(3) = R(27) + 216;
        NV_R(30, D_80329578);
        gm_set_u32(R(27) + 160, R(30));
        gm_set_u32(R(27) + 200, R(29));
        gm_set_u32(R(27) + 204, R(31));
        gm_set_u32(R(27) + 208, R(29));
        gm_set_u32(R(27) + 212, R(29));
        BL(0x807B4C10u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 204, R(30));
        NV_R(26, R(28) + 1300);
        R(3) = R(26);
        gm_set_u32(R(27) + 244, R(29));
        BL(0x807B4C24u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(26) + 28;
        BL(0x807B4C2Cu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(26) + 56, R(29));
        NV_R(27, R(26) + 64);
        R(3) = R(27);
        gm_set_u32(R(26) + 60, R(29));
        BL(0x807B4C40u, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(31, 0x80770000u);
        R(3) = BG_M3D_SCNLEAF_VT_0C38;
        NV_R(30, 0x80770000u);
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(27) + 72;
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 4400;
        BL(0x807B4C6Cu, __construct_array_802DC9A0);
        R(3) = R(27) + 0x10000u;
        R(0) = -1;
        gm_set_u32(R(3) - 12664, R(0));
        NV_R(27, R(26) + 0x10000u);
        R(0) = 255;
        gm_set_u32(R(3) - 12660, R(0));
        NV_R(27, R(27) - 12580);
        R(3) = R(27);
        BL(0x807B4C90u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = R(27) + 392;
        R(4) = BG_M3D_SCNLEAF_VT_0C58;
        gm_set_u32(R(27) + 0, R(4));
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 20;
        BL(0x807B4CB4u, __construct_array_802DC9A0);
        NV_R(30, 0x807B0000u);
        NV_R(31, 0x807B0000u);
        R(3) = R(27) + 752;
        R(6) = 4;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(7) = 20;
        BL(0x807B4CD4u, __construct_array_802DC9A0);
        R(3) = R(27) + 832;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(6) = 4;
        R(7) = 20;
        BL(0x807B4CECu, __construct_array_802DC9A0);
        R(3) = R(26) + 0x10000u;
        gm_set_u32(R(3) - 11520, R(29));
        gm_set_u32(R(3) - 11516, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x807B4D20: daBGpolygon_c::create (vtable 0x80950B58 + 0x8) */
static void bg_create(GM_CTX) {
    I2_FN(0x807B4D20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(4) = ld16(base, (R(3) + FB_PROF_NAME));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(5) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 596);
    R(6) = R(3) + 0x20000u;
    R(0) = rotl32(R(30), 21) & 0x1u;
    gm_set_u32(R(6) - 23336, R(0));
    NV_R(27, R(3));
    NV_R(31, BG_RO_5AD8);
    gm_set_u8(R(3) + 910, (uint8_t)R(5));
    int skip_2 = 0;
    int skip_3 = 0;
    int skip_4 = 0;
    int skip_5 = 0;
    int skip_6 = 0;
    int skip_7 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 597) == 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            if (CMPS(R(4), 598) == 0) {
                skip_3 = 1;
            }
            if (!skip_3) {
                if (CMPS(R(4), 599) == 0) {
                    skip_4 = 1;
                }
                if (!skip_4) {
                    if (CMPS(R(4), 600) == 0) {
                        skip_5 = 1;
                    }
                    if (!skip_5) {
                        if (CMPS(R(4), 601) == 0) {
                            skip_6 = 1;
                        }
                        if (!skip_6) skip_7 = 1;
                    }
                }
            }
        }
    }
    int skip_8 = 0;
    if (!skip_7) {
        if (!skip_6) {
            if (!skip_5) {
                if (!skip_4) {
                    if (!skip_3) {
                        if (!skip_2) {
                            R(0) = 1;
                            gm_set_u8(R(6) - 23303, (uint8_t)R(5));
                            NV_R(28, 15);
                            gm_set_u8(R(6) - 23302, (uint8_t)R(0));
                            skip_8 = 1;
                        }
                        if (!skip_8) {
                            R(4) = 1;
                            R(0) = 2;
                            gm_set_u8(R(6) - 23303, (uint8_t)R(4));
                            NV_R(28, 255);
                            gm_set_u8(R(6) - 23302, (uint8_t)R(0));
                            skip_8 = 1;
                        }
                    }
                    if (!skip_8) {
                        R(4) = 2;
                        R(0) = 3;
                        gm_set_u8(R(6) - 23303, (uint8_t)R(4));
                        NV_R(28, 255);
                        gm_set_u8(R(6) - 23302, (uint8_t)R(0));
                        skip_8 = 1;
                    }
                }
                if (!skip_8) {
                    R(4) = 4;
                    R(0) = 1;
                    gm_set_u8(R(6) - 23303, (uint8_t)R(4));
                    NV_R(28, 255);
                    gm_set_u8(R(6) - 23302, (uint8_t)R(4));
                    gm_set_u32(R(6) - 23324, R(0));
                    skip_8 = 1;
                }
            }
            if (!skip_8) {
                R(0) = 1;
                R(4) = 5;
                gm_set_u8(R(6) - 23303, (uint8_t)R(5));
                NV_R(28, 50);
                gm_set_u8(R(6) - 23302, (uint8_t)R(4));
                gm_set_u32(R(6) - 23336, R(0));
                gm_set_u32(R(6) - 23324, R(0));
                skip_8 = 1;
            }
        }
        if (!skip_8) {
            R(0) = 1;
            R(4) = 6;
            gm_set_u8(R(6) - 23303, (uint8_t)R(5));
            NV_R(28, 45);
            gm_set_u8(R(6) - 23302, (uint8_t)R(4));
            gm_set_u32(R(6) - 23336, R(0));
            gm_set_u32(R(6) - 23324, R(0));
            skip_8 = 1;
        }
    }
    if (!skip_8) {
        R(0) = 1;
        gm_set_u8(R(6) - 23303, (uint8_t)R(5));
        NV_R(28, 15);
        gm_set_u8(R(6) - 23302, (uint8_t)R(0));
    }
    R(4) = R(30) & 0x7Fu;
    CR0(ctx, R(4));
    R(5) = R(3) + 0x20000u;
    R(0) = rotl32(R(30), 25) & 0x1u;
    st16(base, (R(5) - 23308), R(0));
    int skip_15 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_15 = 1;
    }
    int skip_16 = 0;
    if (!skip_15) {
        R(5) = 0x80430000u;
        R(3) = 0x80430000u;
        NV_R(29, gm_u32(SCSTAGE_P));
        R(3) = gm_u32(R(3) - 24936);
        R(0) = gm_u8(R(29) + 4622);
        R(0) = ((int32_t)R(0) * 944);
        R(3) = R(3) + R(0);
        R(0) = gm_u32(R(3) + 44);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        }
        R(5) = sp + 24;
        BL(0x807B4E8Cu, hle_getRectByID__9dCourse_cFUcP5mRect);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 96;
            return;
        }
        R(3) = R(27) + 0x20000u;
        R(0) = 1;
        gm_set_u32(R(3) - 23344, R(0));
        R(0) = gm_u8(R(29) + 4620);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_1 = 0;
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 4621);
            if (CMPU(R(0), 0x17u) == 0) {
                R(0) = gm_u8(R(29) + 4622);
                if (CMPS(R(0), 0) == 0) skip_1 = 1;
            }
        }
        if (!skip_1) {
            R(0) = gm_u32(R(27) + AC_PROPERTIES);
            R(0) = R(0) | 0x2u;
            gm_set_u32(R(27) + AC_PROPERTIES, R(0));
        }
        R(3) = R(27) + 0x20000u;
        LFS(0, sp + 24);
        R(3) = gm_u8(R(3) - 23302);
        STFS(R(27) + AC_POS_X, 0);
        R(0) = R(3) + 251;
        R(0) = R(0) & 0xFFu;
        LFS(0, sp + 28);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        STFS(R(27) + AC_POS_Y, 0);
        int skip_9 = 0;
        if (!CR_BIT(ctx, 1)) {
            skip_9 = 1;
        }
        int skip_10 = 0;
        int skip_11 = 0;
        int skip_12 = 0;
        int skip_13 = 0;
        if (!skip_9) {
            if (CMPU(R(3), 0x1u) <= 0) {
                skip_11 = 1;
            }
            if (!skip_11) {
                if (CMPU(R(3), 0x2u) != 0) {
                    if (CMPU(R(3), 0x4u) == 0) {
                        skip_10 = 1;
                    }
                    if (!skip_10) {
                        skip_12 = 1;
                    }
                }
                if (!skip_12) {
                    if (!skip_10) {
                        R(0) = gm_u8(R(29) + 4620);
                        if (CMPU(R(0), 0x7u) == 0) {
                            R(0) = gm_u8(R(29) + 4621);
                            if (CMPU(R(0), 0x5u) == 0) {
                                R(0) = gm_u8(R(29) + 4622);
                                if (CMPS(R(0), 0) == 0) {
                                    LFS(0, R(31) + 32);
                                    STFS(R(27) + AC_POS_Z, 0);
                                    skip_13 = 1;
                                }
                            }
                        }
                        if (!skip_13) {
                            LFS(0, R(31) + 36);
                            STFS(R(27) + AC_POS_Z, 0);
                            skip_13 = 1;
                        }
                    }
                }
            }
        }
        if (!skip_13) {
            if (!skip_12) {
                if (!skip_11) {
                    if (!skip_10) {
                        LFS(0, R(31) + 40);
                        STFS(R(27) + AC_POS_Z, 0);
                        skip_13 = 1;
                    }
                    if (!skip_13) {
                        LFS(0, R(31) + 44);
                        STFS(R(27) + AC_POS_Z, 0);
                        skip_13 = 1;
                    }
                }
                if (!skip_13) {
                    R(0) = rotl32(R(30), 22) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, R(31) + 32);
                        STFS(R(27) + AC_POS_Z, 0);
                        skip_13 = 1;
                    }
                    if (!skip_13) {
                        LFS(0, R(31) + 48);
                        STFS(R(27) + AC_POS_Z, 0);
                        skip_13 = 1;
                    }
                }
            }
            if (!skip_13) {
                LFS(0, R(31) + 48);
                STFS(R(27) + AC_POS_Z, 0);
            }
        }
        R(3) = R(27) + 0x20000u;
        LFS(6, sp + 32);
        STFS(R(3) - 23360, 6);
        R(0) = gm_u32(R(3) - 23324);
        LFS(5, sp + 36);
        LFS(4, R(27) + AC_POS_X);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        LFS(3, R(27) + AC_POS_Y);
        LFS(2, R(27) + AC_POS_Z);
        LFS(1, R(27) + AC_POS_Y);
        LFS(0, R(31) + 48);
        STFS(R(3) - 23356, 5);
        STFS(R(3) - 23388, 4);
        STFS(R(3) - 23384, 3);
        STFS(R(3) - 23380, 2);
        STFS(R(3) - 23396, 1);
        STFS(R(3) - 23392, 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            STFS(sp + 40, 4);
            STFS(sp + 44, 3);
            STFS(sp + 48, 2);
            STFS(sp + 52, 6);
            STFS(sp + 56, 5);
            gm_set_u8(sp + 65, (uint8_t)R(0));
            R(3) = gm_u8(R(3) - 23303);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_14 = 0;
            if (CR_BIT(ctx, 2)) {
                gm_set_u8(sp + 64, (uint8_t)R(0));
                skip_14 = 1;
            }
            if (!skip_14) {
                if (CMPU(R(3), 0x1u) == 0) {
                    R(0) = 1;
                    gm_set_u8(sp + 64, (uint8_t)R(0));
                    skip_14 = 1;
                }
                if (!skip_14) {
                    R(0) = 2;
                    gm_set_u8(sp + 64, (uint8_t)R(0));
                }
            }
            R(3) = 0x80430000u;
            R(4) = sp + 40;
            R(3) = gm_u32(R(3) - 24320);
            BL(0x807B503Cu, fn_800EB5C0);
            R(4) = R(27) + 0x20000u;
            gm_set_u32(R(4) - 23340, R(3));
        }
        LFS(0, R(27) + AC_POS_X);
        R(6) = R(27) + 0x20000u;
        STFS(sp + 8, 0);
        LFS(0, R(27) + AC_POS_Y);
        STFS(sp + 12, 0);
        LFS(0, R(27) + AC_POS_Z);
        STFS(sp + 16, 0);
        R(0) = gm_u32(R(6) - 23336);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(6) - 23356);
            R(3) = R(27) + 1300;
            LFS(1, R(31) + 52);
            R(4) = R(27) + AC_POS_X;
            FS(0, F(0) - F(1));
            STFS(R(6) - 23356, 0);
            LFS(0, sp + 12);
            FS(0, F(0) - F(1));
            STFS(sp + 12, 0);
            LFS(1, R(6) - 23360);
            R(5) = gm_u32(R(6) - 23344);
            R(6) = gm_u8(R(6) - 23303);
            BL(0x807B50A0u, fn_800EBBE0);
        }
        R(6) = R(27) + 0x20000u;
        R(5) = R(28);
        LFS(1, R(6) - 23360);
        R(3) = R(27) + 976;
        LFS(2, R(6) - 23356);
        R(4) = sp + 8;
        R(6) = gm_u8(R(6) - 23302);
        BL(0x807B50C0u, fn_800EAA00);
        R(3) = R(27) + 0x20000u;
        R(0) = gm_u8(R(3) - 23303);
        if (CMPU(R(0), 0x1u) == 0) {
            LFS(2, R(3) - 23356);
            LFS(1, R(31) + 60);
            LFS(4, R(3) - 23360);
            FS(0, F(1) * F(2));
            LFS(3, R(31) + 56);
            FS(1, F(1) * F(4));
            STFS(R(27) + 792, 4);
            FS(2, F(3) + F(2));
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(27) + 800, 1);
            STFS(R(27) + 804, 0);
            STFS(R(27) + 796, 2);
            skip_16 = 1;
        }
        if (!skip_16) {
            LFS(3, R(3) - 23356);
            LFS(1, R(31) + 60);
            LFS(2, R(3) - 23360);
            FS(0, F(1) * F(3));
            STFS(R(27) + 792, 2);
            FS(1, F(1) * F(2));
            STFS(R(27) + 796, 3);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(27) + 800, 1);
            STFS(R(27) + 804, 0);
            skip_16 = 1;
        }
    }
    if (!skip_16) {
        LFS(2, R(3) + 172);
        R(0) = 0;
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 180);
        R(3) = R(27);
        STFS(R(5) - 23388, 2);
        STFS(R(5) - 23384, 1);
        STFS(R(5) - 23380, 0);
        gm_set_u32(R(5) - 23344, R(0));
        BL(0x807B5158u, hle_fn_2_47F40);
    }
    R(3) = R(27) + 0x20000u;
    R(0) = gm_u8(R(3) - 23303);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(27);
        R(4) = R(30);
        BL(0x807B5174u, hle_fn_2_48140);
        R(3) = 1;
        R(11) = sp + 96;
        return;
    }
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(27);
        R(4) = R(30);
        BL(0x807B518Cu, hle_fn_2_481E0);
        R(3) = 1;
        R(11) = sp + 96;
        return;
    }
    if (CMPU(R(0), 0x2u) == 0) {
        R(3) = R(27);
        R(4) = R(30);
        BL(0x807B51A4u, hle_fn_2_48290);
        R(3) = 1;
        R(11) = sp + 96;
        return;
    }
    R(12) = gm_u32(R(27) + 916);
    R(3) = R(27) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = BG_SID_NONMOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x807B51C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
    R(11) = sp + 96;
}

/* 0x807B51E0: daBGpolygon_c::preExecute (vtable 0x80950B58 + 0x24) */
static void bg_preExecute(GM_CTX) {
    I2_FN(0x807B51E0u);
    NV_R(31, R(3));
    BL(0x807B51F8u, hle_beforeExecute__13dStageActor_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + 0x20000u;
    R(0) = gm_u32(R(3) - 23344);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31);
        R(4) = 2;
        BL(0x807B5224u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 1) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x807B5250: daBGpolygon_c::execute (vtable 0x80950B58 + 0x20) */
static void bg_execute(GM_CTX) {
    I2_FN(0x807B5250u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u8(D_80429CFA);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B5284u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(5) = R(31) + 0x20000u;
        R(0) = gm_u32(R(5) - 23344);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0x80430000u;
            R(3) = 0x80930000u;
            R(4) = gm_u32(R(4) - 25088);
            LFS(1, R(5) - 23396);
            LFS(2, R(4) + 60);
            LFS(0, F_112);
            FS(1, F(1) - F(2));
            if (wm_fge(GM_PASS, 1, 0)) {
                FS(0, F(2) - F(0));
                STFS(R(5) - 23396, 0);
            }
        }
        R(3) = R(31) + 976;
        BL(0x807B52CCu, fn_800EAA70);
    }
    R(3) = R(31) + 0x20000u;
    R(0) = gm_u32(R(3) - 23336);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 1300;
        BL(0x807B52E4u, fn_800ECAE0);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807B5300: daBGpolygon_c::draw (vtable 0x80950B58 + 0x2C) */
static void bg_draw(GM_CTX) {
    I2_FN(0x807B5300u);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(5) = gm_u32(R(5) - 24120);
    R(4) = gm_u32(R(4) - 25136);
    R(0) = gm_u8(R(5) + 4620);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_18 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(5) + 4621);
        if (CMPU(R(0), 0x17u) == 0) {
            R(0) = gm_u8(R(5) + 4622);
            if (CMPS(R(0), 0) == 0) {
                R(4) = R(4) + 0x90000u;
                R(0) = (int16_t)ld16(base, (R(4) + 2504));
                if (CMPS(R(0), 1) == 0) {
                    R(4) = 0x80930000u;
                    LFS(1, R(3) + 172);
                    LFS(0, F_2000);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        skip_18 = 1;
                    }
                    if (!skip_18) {
                        R(3) = 1;
                        return;
                    }
                }
                if (!skip_18) {
                    if (CMPS(R(0), 2) == 0) {
                        R(4) = 0x80930000u;
                        LFS(1, R(3) + 172);
                        LFS(0, F_2000);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            R(4) = 0x80930000u;
                            LFS(0, F_4000);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (!CR_BIT(ctx, 1)) {
                                skip_18 = 1;
                            }
                        }
                        if (!skip_18) {
                            R(3) = 1;
                            return;
                        }
                    }
                    if (!skip_18) {
                        if (CMPS(R(0), 3) == 0) {
                            R(4) = 0x80930000u;
                            LFS(1, R(3) + 172);
                            LFS(0, F_4000);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 0)) {
                                R(3) = 1;
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
    R(4) = R(3) + 0x20000u;
    R(0) = gm_u32(R(4) - 23336);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(3) + 1300;
        BL(0x807B53E8u, fn_800EDE10);
    }
    R(3) = R(31) + 0x20000u;
    R(0) = gm_u8(R(3) - 23302);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_19 = 0;
    int skip_20 = 0;
    int skip_21 = 0;
    int skip_22 = 0;
    int skip_23 = 0;
    if (CR_BIT(ctx, 1)) {
        if (CMPU(R(0), 0x3u) == 0) {
            skip_19 = 1;
        }
        if (!skip_19) {
            if (CMPU(R(0), 0x2u) == 0) {
                skip_20 = 1;
            }
            if (!skip_20) {
                if (CMPU(R(0), 0x4u) == 0) {
                    skip_21 = 1;
                }
                if (!skip_21) {
                    if (CMPU(R(0), 0x5u) == 0) {
                        skip_22 = 1;
                    }
                    if (!skip_22) {
                        if (CMPU(R(0), 0x6u) == 0) {
                            skip_23 = 1;
                        }
                        if (!skip_23) {
                            R(4) = R(30);
                            R(3) = R(31) + 976;
                            BL(0x807B545Cu, fn_800EAB20);
                            R(3) = 1;
                            return;
                        }
                    }
                }
            }
        }
    }
    if (!skip_23) {
        if (!skip_22) {
            if (!skip_21) {
                if (!skip_20) {
                    if (!skip_19) {
                        NV_R(30, 15);
                        R(4) = R(30);
                        R(3) = R(31) + 976;
                        BL(0x807B545Cu, fn_800EAB20);
                        R(3) = 1;
                        return;
                    }
                    NV_R(30, 255);
                    R(4) = R(30);
                    R(3) = R(31) + 976;
                    BL(0x807B545Cu, fn_800EAB20);
                    R(3) = 1;
                    return;
                }
                NV_R(30, 255);
                R(4) = R(30);
                R(3) = R(31) + 976;
                BL(0x807B545Cu, fn_800EAB20);
                R(3) = 1;
                return;
            }
            NV_R(30, 255);
            R(4) = R(30);
            R(3) = R(31) + 976;
            BL(0x807B545Cu, fn_800EAB20);
            R(3) = 1;
            return;
        }
        NV_R(30, 50);
        R(4) = R(30);
        R(3) = R(31) + 976;
        BL(0x807B545Cu, fn_800EAB20);
        R(3) = 1;
        return;
    }
    NV_R(30, 45);
    R(4) = R(30);
    R(3) = R(31) + 976;
    BL(0x807B545Cu, fn_800EAB20);
    R(3) = 1;
}

/* 0x807B5480: daBGpolygon_c::doDelete (vtable 0x80950B58 + 0x14) */
static void bg_doDelete(GM_CTX) {
    I2_FN(0x807B5480u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + 0x20000u;
    NV_R(31, R(3));
    R(0) = gm_u32(R(4) - 23336);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(3) + 1300;
        BL(0x807B54ACu, fn_800EDEB0);
    }
    R(4) = R(31) + 0x20000u;
    R(0) = gm_u32(R(4) - 23344);
    if (CMPS(R(0), 1) == 0) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(4) - 23340);
        R(3) = gm_u32(R(3) - 24320);
        BL(0x807B54CCu, fn_800EBB30);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807B54F0: probably the course's switch flags read (dFlagMgr_c get8 .. get448) (by use) */
static void bg_flagCheck(GM_CTX) {
    I2_FN(0x807B54F0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, BG_BSS_5C28);
    NV_R(30, R(4));
    NV_R(29, R(3));
    int skip_24 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_24 = 1;
    }
    int skip_25 = 0;
    if (!skip_24) {
        R(0) = rotl32(R(4), 12) & 0xFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(4), 8) & 0xFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                skip_24 = 1;
            }
        }
        if (!skip_24) {
            R(5) = 0x80430000u;
            R(4) = R(3) + 0x20000u;
            R(0) = gm_u8(D_80429D18);
            gm_set_u8(R(4) - 23305, (uint8_t)R(0));
            if (CMPS(R(0), 0) != 0) {
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(4) = R(31) + 272;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807B5560u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_25 = 1;
            }
            if (!skip_25) {
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(4) = R(31) + 208;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807B5578u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_25 = 1;
            }
        }
    }
    if (!skip_25) {
        R(5) = 0x80430000u;
        R(4) = R(5) - 25312;
        R(0) = gm_u32(D_80429D20);
        R(4) = gm_u32(R(4) + 4);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 0x20000u;
            R(4) = D_80429D18;
            NV_R(28, 0x80430000u);
            R(4) = gm_u8(R(4) + 1);
            gm_set_u8(R(3) - 23305, (uint8_t)R(4));
            R(3) = gm_u32(SWITCHFLAGMNG_P);
            BL(0x807B55B4u, get448__10dFlagMgr_cFUc_800E45E0);
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(29) + 0x20000u;
                R(3) = gm_u32(R(28) - 24456);
                R(4) = gm_u8(R(4) - 23305);
                BL(0x807B55CCu, get208__10dFlagMgr_cFUc_800E45B0);
                R(4) = R(29) + 0x20000u;
                gm_set_u8(R(4) - 23306, (uint8_t)R(3));
                R(4) = gm_u8(R(4) - 23305);
                R(3) = gm_u32(R(28) - 24456);
                BL(0x807B55E0u, get248__10dFlagMgr_cFUc_800E45C0);
                R(5) = R(29) + 0x20000u;
                gm_set_u32(R(5) - 23404, R(4));
                R(4) = gm_u8(R(5) - 23305);
                gm_set_u32(R(5) - 23408, R(3));
                R(3) = gm_u32(R(28) - 24456);
                BL(0x807B55F8u, get8__10dFlagMgr_cFUc_800E4590);
                STFS(R(29) + AC_POS_Y, 1);
                R(3) = R(29) + 0x20000u;
                R(4) = gm_u8(R(3) - 23305);
                R(3) = gm_u32(R(28) - 24456);
                BL(0x807B560Cu, get108__10dFlagMgr_cFUc_800E45A0);
                F(0) = frsp(F(1));
                R(4) = R(29) + 0x20000u;
                LFS(2, R(29) + AC_POS_Y);
                R(3) = R(29);
                STFS(R(4) - 23368, 1);
                FS(1, F(2) + F(0));
                STFS(R(4) - 23396, 1);
                BL(0x807B562Cu, hle_fn_2_48350);
            }
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(4) = R(31) + 80;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B5644u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_25 = 1;
        }
        if (!skip_25) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(31) + 144;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B565Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = rotl32(R(30), 1) & 0x1u;
    CR0(ctx, R(0));
    R(0) = rotl32(R(30), 6) & 0x1Cu;
    R(3) = R(29) + 0x20000u;
    R(4) = BG_RO_5B28;
    LFS(0, R(4) + R(0));
    STFS(R(3) - 23372, 0);
    if (!CR_BIT(ctx, 2)) {
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(3) - 23372, 0);
    }
    R(4) = rotl32(R(30), 20) & 0xFFu;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(4));
    R(3) = 0x80930000u;
    { uint32_t ea_ = (R(3) + 23408); FU(2) = ld64(base, ea_); }
    R(3) = 0x80930000u;
    gm_set_u32(sp + 8, R(0));
    R(5) = R(29) + 0x20000u;
    LFS(0, F_16);
    R(4) = 0x80430000u;
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    R(3) = R(4) - 25312;
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(R(5) - 23376, 0);
    R(0) = gm_u32(R(4) - 25312);
    R(3) = gm_u32(R(3) + 4);
    gm_set_u32(R(5) - 23412, R(3));
    gm_set_u32(R(5) - 23416, R(0));
}

/* 0x807B56F0: not read further (by use): calls bg_setBgHeight, fn_800EAA00, fn_800EBBE0; fields + 172, + 176, + 180 */
static void bg_b56f0(GM_CTX) {
    I2_FN(0x807B56F0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(4) = R(3) + 0x20000u;
    NV_R(31, BG_RO_5AD8);
    NV_R(30, R(3));
    R(5) = gm_u32(R(5) - 25136);
    R(6) = gm_u8(R(4) - 23302);
    R(5) = R(5) + 0x90000u;
    LFS(0, R(3) + AC_POS_Y);
    LFS(1, R(5) - 412);
    cr_cmp_u(ctx, 0, R(6), 0x4u);
    STFS(R(3) + AC_POS_X, 1);
    STFS(R(4) - 23396, 0);
    int skip_26 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 44);
        STFS(R(4) - 23392, 0);
        STFS(R(3) + 180, 0);
        skip_26 = 1;
    }
    if (!skip_26) {
        R(0) = R(6) + 251;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x1u) <= 0) {
            LFS(0, R(31) + 40);
            STFS(R(4) - 23392, 0);
            STFS(R(3) + 180, 0);
            skip_26 = 1;
        }
        if (!skip_26) {
            LFS(0, R(31) + 36);
            STFS(R(4) - 23392, 0);
            STFS(R(3) + 180, 0);
        }
    }
    R(4) = R(30) + 0x20000u;
    R(3) = R(30);
    LFS(1, R(4) - 23396);
    BL(0x807B578Cu, hle_fn_2_48320);
    R(5) = 0x80430000u;
    LFS(0, R(30) + AC_POS_Z);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = R(30) + 0x20000u;
    LFS(2, R(30) + AC_POS_Y);
    LFS(1, R(30) + AC_POS_X);
    R(3) = R(3) + 0x90000u;
    STFS(sp + 8, 1);
    LFS(1, R(31) + 144);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    LFS(2, R(3) - 400);
    LFS(0, R(30) + AC_POS_Y);
    FS(1, F(2) - F(1));
    R(0) = gm_u32(R(4) - 23336);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(2, F(0) - F(1));
    STFS(R(4) - 23356, 2);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    LFS(0, R(3) - 412);
    LFS(1, R(3) - 408);
    FS(0, F(1) - F(0));
    STFS(R(4) - 23360, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 52);
        FS(0, F(2) - F(1));
        STFS(R(4) - 23356, 0);
        LFS(0, sp + 12);
        FS(0, F(0) - F(1));
        STFS(sp + 12, 0);
    } else {
        R(0) = gm_u8(R(4) - 23302);
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = 0;
            gm_set_u8(R(4) - 23302, (uint8_t)R(0));
        }
    }
    R(3) = R(30) + 0x20000u;
    R(6) = gm_u8(R(3) - 23302);
    cr_cmp_u(ctx, 0, R(6), 0x1u);
    int skip_27 = 0;
    int skip_28 = 0;
    int skip_29 = 0;
    int skip_30 = 0;
    int skip_31 = 0;
    int skip_32 = 0;
    if (CR_BIT(ctx, 1)) {
        if (CMPU(R(6), 0x3u) == 0) {
            skip_27 = 1;
        }
        if (!skip_27) {
            if (CMPU(R(6), 0x2u) == 0) {
                skip_28 = 1;
            }
            if (!skip_28) {
                if (CMPU(R(6), 0x4u) == 0) {
                    skip_29 = 1;
                }
                if (!skip_29) {
                    if (CMPU(R(6), 0x5u) == 0) {
                        skip_30 = 1;
                    }
                    if (!skip_30) {
                        if (CMPU(R(6), 0x6u) == 0) {
                            skip_31 = 1;
                        }
                        if (!skip_31) {
                            skip_32 = 1;
                        }
                    }
                }
            }
        }
    }
    if (!skip_32) {
        if (!skip_31) {
            if (!skip_30) {
                if (!skip_29) {
                    if (!skip_28) {
                        if (!skip_27) {
                            NV_R(29, 15);
                            skip_32 = 1;
                        }
                        if (!skip_32) {
                            NV_R(29, 255);
                            skip_32 = 1;
                        }
                    }
                    if (!skip_32) {
                        NV_R(29, 255);
                        skip_32 = 1;
                    }
                }
                if (!skip_32) {
                    NV_R(29, 255);
                    skip_32 = 1;
                }
            }
            if (!skip_32) {
                NV_R(29, 50);
                skip_32 = 1;
            }
        }
        if (!skip_32) {
            NV_R(29, 45);
        }
    }
    R(3) = R(30) + 0x20000u;
    R(5) = R(29);
    LFS(1, R(3) - 23360);
    R(4) = sp + 8;
    LFS(2, R(3) - 23356);
    R(3) = R(30) + 976;
    BL(0x807B58A4u, fn_800EAA00);
    R(6) = R(30) + 0x20000u;
    R(0) = gm_u32(R(6) - 23336);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(R(6) - 23344);
        R(3) = R(30) + 1300;
        LFS(1, R(31) + 160);
        R(4) = sp + 8;
        R(6) = gm_u8(R(6) - 23303);
        BL(0x807B58CCu, fn_800EBBE0);
    }
}

/* 0x807B58F0: not read further (by use): calls bg_flagCheck; fields + 96 */
static void bg_b58f0(GM_CTX) {
    I2_FN(0x807B58F0u);
    R(5) = 1;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x807B5914u, hle_fn_2_47D40);
    R(6) = R(30) + 0x20000u;
    R(4) = 0;
    R(0) = gm_u32(R(6) - 23344);
    R(3) = 191;
    LFS(0, R(6) - 23372);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    st16(base, (R(6) - 23320), R(4));
    st16(base, (R(6) - 23316), R(3));
    STFS(R(6) - 23348, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(4) = gm_u32(R(4) - 25136);
        R(0) = rotl32(R(31), 25) & 0x6u;
        R(3) = BG_RO_5B7C;
        R(5) = 1;
        R(4) = R(4) + 0x90000u;
        R(0) = ld16(base, (R(3) + R(0)));
        gm_set_u8(R(4) + 44, (uint8_t)R(5));
        R(3) = R(30);
        gm_set_u32(R(6) - 23332, R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B5978u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B5990: not read further (by use): calls bg_flagCheck, bg_setBgHeight; fields + 96, + 176 */
static void bg_b5990(GM_CTX) {
    I2_FN(0x807B5990u);
    R(5) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x807B59B4u, hle_fn_2_47D40);
    R(4) = R(30) + 0x20000u;
    R(3) = rotl32(R(31), 8) & 0xFu;
    R(0) = gm_u32(R(4) - 23344);
    R(3) = ((int32_t)R(3) * 10);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    st16(base, (R(4) - 23312), R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80930000u;
        LFS(0, R(30) + AC_POS_Y);
        LFS(1, F_3);
        R(3) = R(30);
        STFS(R(4) - 23364, 1);
        FS(1, F(0) - F(1));
        BL(0x807B59ECu, hle_fn_2_48320);
        R(3) = 0x80430000u;
        R(6) = 3;
        R(5) = gm_u32(DBG_C_M_BG_P);
        R(4) = R(30) + 0x20000u;
        R(0) = 31;
        R(3) = R(30);
        R(5) = R(5) + 0x90000u;
        gm_set_u8(R(5) + 44, (uint8_t)R(6));
        gm_set_u32(R(4) - 23332, R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B5A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B5A40: not read further (by use): calls bg_flagCheck, bg_setBgHeight; fields + 96, + 176 */
static void bg_b5a40(GM_CTX) {
    I2_FN(0x807B5A40u);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x807B5A5Cu, hle_fn_2_47D40);
    R(4) = R(31) + 0x20000u;
    R(0) = gm_u32(R(4) - 23344);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80930000u;
        LFS(0, R(31) + AC_POS_Y);
        LFS(1, F_8);
        R(3) = R(31);
        STFS(R(4) - 23364, 1);
        FS(1, F(0) - F(1));
        BL(0x807B5A88u, hle_fn_2_48320);
        R(3) = 0x80430000u;
        R(0) = 4;
        R(4) = gm_u32(DBG_C_M_BG_P);
        R(3) = R(31);
        R(4) = R(4) + 0x90000u;
        gm_set_u8(R(4) + 44, (uint8_t)R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B5AB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B5AD0: (this, f1): when + 0x1A5E4 is 0, f1 into dBg_c's two liquid heights (dBg_c::m_bg_p + 0x8FEC4 / + 0x8FEC8) (by use) */
static void bg_setBgHeight(GM_CTX) {
    R(3) = R(3) + 0x20000u;
    R(0) = gm_u32(R(3) - 23324);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 0x80430000u;
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    STFS(R(3) - 316, 1);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    STFS(R(3) - 312, 1);
}

/* 0x807B5B00: not read further (by use): calls fn_800EBBA0 */
static void bg_b5b00(GM_CTX) {
    I2_FN(0x807B5B00u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + 0x20000u;
    R(5) = BG_RO_5AD8;
    LFS(0, R(5) + 196);
    R(0) = gm_u32(R(4) - 23336);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(3) + 0x10000u;
        LFS(0, R(5) + 52);
        STFS(R(4) - 10364, 1);
    }
    R(6) = R(3) + 0x20000u;
    FS(4, F(1) - F(0));
    LFS(2, R(6) - 23384);
    R(0) = gm_u32(R(6) - 23324);
    FS(0, F(2) - F(0));
    LFS(3, R(6) - 23356);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + 1228, 4);
    FS(0, F(4) - F(0));
    FS(0, F(3) + F(0));
    STFS(R(3) + 1284, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(6) - 23344);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0x80430000u;
            R(3) = gm_u32(DBG_C_M_BG_P);
            R(3) = R(3) + 0x90000u;
            LFS(0, R(3) - 316);
            STFS(R(3) - 312, 0);
            R(3) = gm_u32(DBG_C_M_BG_P);
            R(3) = R(3) + 0x90000u;
            STFS(R(3) - 316, 1);
        } else {
            FS(2, F(1) - F(2));
            LFS(0, R(5) + 144);
            LFS(5, R(3) + 180);
            R(5) = 0x80430000u;
            LFS(4, R(3) + 172);
            R(4) = sp + 8;
            FS(2, F(3) + F(2));
            STFS(sp + 8, 4);
            R(3) = gm_u32(WATERENTRYMNG_P);
            STFS(sp + 12, 1);
            FS(2, F(0) + F(2));
            STFS(sp + 16, 5);
            LFS(1, R(6) - 23360);
            R(5) = gm_u32(R(6) - 23340);
            BL(0x807B5BD0u, fn_800EBBA0);
        }
    }
}

/* 0x807B5BE0: not read further (by use): calls __shl2i */
static void bg_b5be0(GM_CTX) {
    I2_FN(0x807B5BE0u);
    R(3) = R(3) + 0x20000u;
    R(3) = gm_u8(R(3) - 23305);
    if (CMPS(R(3), 0) != 0) {
        R(5) = R(3) - 1;
        R(4) = 1;
        R(3) = 0;
        BL(0x807B5C0Cu, hle___shl2i);
        R(5) = 0x80430000u;
        R(5) = gm_u32(R(5) - 24456);
        R(0) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(0) = R(0) & R(3);
        R(3) = R(5) & R(4);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 2;
            return;
        }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x807B5C50: not read further (by use): no calls */
static void bg_b5c50(GM_CTX) {
    I2_FN(0x807B5C50u);
    gptr sp = gm_frame_sp;
    R(5) = R(3) + 0x20000u;
    R(0) = gm_u8(R(5) - 23306);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(5) - 23368);
        R(3) = 0x80930000u;
        LFS(1, R(5) - 23372);
        LFS(0, F_0);
        FS(1, F(2) - F(1));
        STFS(R(5) - 23368, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(5) - 23368, 0);
            R(3) = 2;
            return;
        }
        if (CMPS(R(4), 0) != 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u8(R(5) - 23303);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0;
            return;
        }
        R(4) = 0x80430000u;
        LFS(1, R(5) - 23396);
        LFS(0, R(5) - 23364);
        R(3) = 0x80430000u;
        R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        R(4) = 774;
        FS(0, F(1) - F(0));
        R(3) = gm_u32(R(3) - 25244);
        LFS(1, R(5) + 76);
        R(6) = 0;
        R(12) = gm_u32(R(3) + 0);
        FS(0, F(1) - F(0));
        R(12) = gm_u32(R(12) + 44);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 12);
        R(5) = (int16_t)R(0);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B5CF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0;
        return;
    }
    LFS(2, R(5) - 23368);
    LFS(1, R(5) - 23372);
    LFS(0, R(5) - 23376);
    FS(1, F(2) + F(1));
    STFS(R(5) - 23368, 1);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(5) - 23368, 0);
        R(3) = 1;
        return;
    }
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u8(R(5) - 23303);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0x80430000u;
            LFS(1, R(5) - 23396);
            LFS(0, R(5) - 23364);
            R(3) = 0x80430000u;
            R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            R(4) = 773;
            FS(0, F(1) - F(0));
            R(3) = gm_u32(R(3) - 25244);
            LFS(1, R(5) + 76);
            R(6) = 0;
            R(12) = gm_u32(R(3) + 0);
            FS(0, F(1) - F(0));
            R(12) = gm_u32(R(12) + 44);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 12);
            R(5) = (int16_t)R(0);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B5D88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = 0;
}

/* 0x807B5DA0: a wave offset (SinFIdx) (by use) */
static void bg_wave(GM_CTX) {
    I2_FN(0x807B5DA0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + 0x20000u;
    R(5) = sp + 8;
    R(3) = (int16_t)ld16(base, (R(4) - 23318));
    R(0) = R(3) + 512;
    st16(base, (R(4) - 23318), R(0));
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80930000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x807B5DD8u, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = 0x80930000u;
    LFS(0, F_4);
    FS(1, F(0) * F(1));
}

/* 0x807B5E00: not read further (by use): no calls; fields + 856, + 860 */
static void bg_b5e00(GM_CTX) {
    R(6) = R(3) + 0x20000u;
    R(5) = 0x80430000u;
    R(0) = gm_u32(R(6) - 23416);
    R(4) = gm_u32(R(6) - 23412);
    R(8) = gm_u32(R(6) - 23408);
    R(9) = gm_u32(R(6) - 23404);
    R(10) = gm_u32(SWITCHFLAGMNG_P);
    for (;;) {
        R(6) = R(9) & R(4);
        R(5) = R(8) & R(0);
        R(5) = R(6) | R(5);
        CR0(ctx, R(5));
        int skip_33 = 0;
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(10) + 0);
            R(6) = gm_u32(R(10) + 4);
            R(5) = R(0) & R(5);
            R(6) = R(4) & R(6);
            R(5) = R(6) | R(5);
            CR0(ctx, R(5));
            if (CR_BIT(ctx, 2)) {
                skip_33 = 1;
            }
            if (!skip_33) {
                R(10) = R(3) + 0x20000u;
                R(6) = gm_u32(R(3) + 856);
                R(8) = gm_u32(R(10) - 23408);
                R(5) = 1;
                R(9) = gm_u32(R(10) - 23404);
                R(6) = rotl32(R(6), 1) & 0xFFFFFFFEu;
                R(8) = R(8) | R(0);
                R(7) = gm_u32(R(3) + 860);
                R(0) = R(9) | R(4);
                gm_set_u32(R(10) - 23404, R(0));
                R(0) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                R(6) = (rotl32(R(7), 1) & 0x1u) | (R(6) & ~0x1u);
                gm_set_u32(R(10) - 23408, R(8));
                gm_set_u32(R(3) + 860, R(0));
                gm_set_u32(R(3) + 856, R(6));
                gm_set_u8(R(10) - 23306, (uint8_t)R(5));
                return;
            }
        }
        if (!skip_33) {
            R(5) = gm_u32(R(10) + 0);
            R(6) = gm_u32(R(10) + 4);
            R(5) = R(0) & R(5);
            R(6) = R(4) & R(6);
            R(5) = R(6) | R(5);
            CR0(ctx, R(5));
            if (CR_BIT(ctx, 2)) {
                R(11) = R(3) + 0x20000u;
                R(7) = gm_u32(R(3) + 856);
                R(9) = gm_u32(R(11) - 23408);
                R(5) = -1;
                R(10) = gm_u32(R(11) - 23404);
                R(6) = rotl32(R(7), 31) & 0x7FFFFFFFu;
                R(9) = R(9) ^R(0);
                R(8) = gm_u32(R(3) + 860);
                R(0) = R(10) ^R(4);
                gm_set_u32(R(11) - 23404, R(0));
                R(0) = rotl32(R(8), 31) & 0xFFFFFFFFu;
                R(0) = (rotl32(R(7), 31) & 0x80000000u) | (R(0) & ~0x80000000u);
                gm_set_u32(R(11) - 23408, R(9));
                gm_set_u32(R(3) + 860, R(0));
                gm_set_u32(R(3) + 856, R(6));
                gm_set_u8(R(11) - 23306, (uint8_t)R(5));
                return;
            }
        }
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(5) = rotl32(R(4), 1) & 0xFFFFFFFEu;
        R(0) = (rotl32(R(4), 1) & 0x1u) | (R(0) & ~0x1u);
        R(4) = R(5) | R(0);
        CR0(ctx, R(4));
        R(4) = R(5);
        if ((CR_BIT(ctx, 2))) return;
        R(7) = gm_u32(R(3) + 860);
        R(6) = gm_u32(R(3) + 856);
        { uint64_t t_ = (uint64_t)(~R(5)) + (R(7)) + 1; R(5) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        { uint64_t t_ = (uint64_t)(~R(0)) + (R(6)) + ctx->xer_ca; R(5) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        { uint64_t t_ = (uint64_t)(~R(7)) + (R(7)) + ctx->xer_ca; R(5) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(5) = (uint32_t)-(int32_t)R(5);
        CR0(ctx, R(5));
        if (!CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
}

/* 0x807B5F20: daBGpolygon_c::initializeState_NonMove (its StateID's, sinit) */
static void bg_initializeState_NonMove(GM_CTX) {
    return;
}

/* 0x807B5F30: daBGpolygon_c::finalizeState_NonMove (its StateID's, sinit) */
static void bg_finalizeState_NonMove(GM_CTX) {
    return;
}

/* 0x807B5F40: daBGpolygon_c::executeState_NonMove (its StateID's, sinit) */
static void bg_executeState_NonMove(GM_CTX) {
    return;
}

/* 0x807B5F50: daBGpolygon_c::initializeState_AutoScroll (its StateID's, sinit) */
static void bg_initializeState_AutoScroll(GM_CTX) {
    return;
}

/* 0x807B5F60: daBGpolygon_c::finalizeState_AutoScroll (its StateID's, sinit) */
static void bg_finalizeState_AutoScroll(GM_CTX) {
    return;
}

/* 0x807B5F70: daBGpolygon_c::executeState_AutoScroll (its StateID's, sinit) */
static void bg_executeState_AutoScroll(GM_CTX) {
    I2_FN(0x807B5F70u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + 0x20000u;
    NV_R(31, R(3));
    NV_R(30, BG_RO_5AD8);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(4) - 23368);
    R(3) = ld16(base, (R(4) - 23312));
    FS(2, F(1) + F(0));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    STFS(R(4) - 23396, 2);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        st16(base, (R(4) - 23312), R(0));
        return;
    }
    R(3) = 0x80430000u;
    NV_R(29, 0);
    R(3) = gm_u32(R(3) - 25136);
    R(3) = R(3) + 0x90000u;
    R(0) = gm_u8(R(3) + 44);
    if (CMPU(R(0), 0x3u) == 0) {
        LFS(1, R(4) - 23372);
        LFS(0, R(30) + 196);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(3) = 0x80430000u;
                LFS(0, R(30) + 52);
                R(3) = gm_u32(R(3) - 25088);
                LFS(1, R(3) + 68);
                LFS(3, R(3) + 60);
                FS(1, F(3) - F(1));
                FS(1, F(1) - F(0));
                cr_fcmp(ctx, 0, F(1), F(2));
                if (CR_BIT(ctx, 1)) {
                    NV_R(29, 1);
                }
            }
        }
    }
    R(4) = R(31) + 0x20000u;
    R(3) = R(31);
    LFS(1, R(4) - 23396);
    LFS(0, R(4) - 23364);
    FS(1, F(1) - F(0));
    BL(0x807B6034u, hle_fn_2_48350);
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(31) + 0x20000u;
        LFS(2, R(30) + 204);
        LFS(1, R(3) - 23372);
        LFS(0, R(3) - 23368);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(3) - 23368, 0);
    } else {
        R(3) = R(31) + 0x20000u;
        LFS(1, R(3) - 23368);
        LFS(0, R(3) - 23372);
        FS(0, F(1) + F(0));
        STFS(R(3) - 23368, 0);
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25136);
    R(3) = R(3) + 0x90000u;
    R(0) = gm_u8(R(3) + 44);
    if (CMPU(R(0), 0x3u) == 0) {
        R(3) = R(31) + 0x20000u;
        LFS(0, R(30) + 196);
        LFS(1, R(3) - 23372);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            LFS(1, R(3) - 23396);
            LFS(0, R(3) - 23364);
            R(3) = 0x80430000u;
            R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            R(4) = 784;
            FS(0, F(1) - F(0));
            R(3) = gm_u32(R(3) - 25244);
            LFS(1, R(5) + 76);
            R(6) = 0;
            R(12) = gm_u32(R(3) + 0);
            FS(0, F(1) - F(0));
            R(12) = gm_u32(R(12) + 44);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 12);
            R(5) = (int16_t)R(0);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B60E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807B6110: daBGpolygon_c::initializeState_Switch (its StateID's, sinit) */
static void bg_initializeState_Switch(GM_CTX) {
    return;
}

/* 0x807B6120: daBGpolygon_c::finalizeState_Switch (its StateID's, sinit) */
static void bg_finalizeState_Switch(GM_CTX) {
    return;
}

/* 0x807B6130: daBGpolygon_c::executeState_Switch (its StateID's, sinit) */
static void bg_executeState_Switch(GM_CTX) {
    I2_FN(0x807B6130u);
    gptr sp = gm_frame_sp;
    R(5) = R(3) + 0x20000u;
    NV_R(31, R(3));
    R(0) = gm_u8(R(5) - 23306);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    int skip_34 = 0;
    if (CR_BIT(ctx, 2)) {
        BL(0x807B6158u, hle_fn_2_48650);
        skip_34 = 1;
    }
    if (!skip_34) {
        if (CMPS(R(0), 1) == 0) {
            LFS(2, R(5) - 23368);
            LFS(1, R(5) - 23372);
            LFS(0, R(5) - 23376);
            FS(1, F(2) + F(1));
            STFS(R(5) - 23368, 1);
            FU(1) = FU(1) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            if (wm_fge(GM_PASS, 1, 0)) {
                R(0) = 0;
                STFS(R(5) - 23368, 0);
                gm_set_u8(R(5) - 23306, (uint8_t)R(0));
            }
            R(3) = R(3) + 0x20000u;
            R(0) = gm_u8(R(3) - 23303);
            if (CMPS(R(0), 0) != 0) {
                skip_34 = 1;
            }
            if (!skip_34) {
                R(4) = 0x80430000u;
                LFS(1, R(3) - 23396);
                LFS(0, R(3) - 23364);
                R(3) = 0x80430000u;
                R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
                R(4) = 773;
                FS(0, F(1) - F(0));
                R(3) = gm_u32(R(3) - 25244);
                LFS(1, R(5) + 76);
                R(6) = 0;
                R(12) = gm_u32(R(3) + 0);
                FS(0, F(1) - F(0));
                R(12) = gm_u32(R(12) + 44);
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
                R(0) = gm_u32(sp + 12);
                R(5) = (int16_t)R(0);
                ctx->ctr = R(12);
                { ctx->lr = 0x807B61F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_34 = 1;
            }
        }
        if (!skip_34) {
            LFS(2, R(5) - 23368);
            R(4) = 0x80930000u;
            LFS(1, R(5) - 23372);
            LFS(0, F_0);
            FS(1, F(2) - F(1));
            STFS(R(5) - 23368, 1);
            if (wm_fle(GM_PASS, 1, 0)) {
                R(0) = 0;
                STFS(R(5) - 23368, 0);
                gm_set_u8(R(5) - 23306, (uint8_t)R(0));
            }
            R(3) = R(3) + 0x20000u;
            R(0) = gm_u8(R(3) - 23303);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 0x80430000u;
                LFS(1, R(3) - 23396);
                LFS(0, R(3) - 23364);
                R(3) = 0x80430000u;
                R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
                R(4) = 774;
                FS(0, F(1) - F(0));
                R(3) = gm_u32(R(3) - 25244);
                LFS(1, R(5) + 76);
                R(6) = 0;
                R(12) = gm_u32(R(3) + 0);
                FS(0, F(1) - F(0));
                R(12) = gm_u32(R(12) + 44);
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
                R(0) = gm_u32(sp + 12);
                R(5) = (int16_t)R(0);
                ctx->ctr = R(12);
                { ctx->lr = 0x807B6284u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = R(31) + 0x20000u;
            R(0) = gm_u8(R(3) - 23306);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x807B629Cu, hle_fn_2_48650);
            }
        }
    }
    R(4) = R(31) + 0x20000u;
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(4) - 23368);
    R(3) = R(31);
    FS(1, F(1) + F(0));
    STFS(R(4) - 23396, 1);
    BL(0x807B62B8u, hle_fn_2_48350);
    R(6) = R(31) + 0x20000u;
    R(3) = 0x80430000u;
    R(0) = gm_u8(R(6) - 23306);
    R(3) = gm_u32(R(3) - 24456);
    R(4) = gm_u8(R(6) - 23305);
    R(5) = (int8_t)R(0);
    LFS(1, R(31) + AC_POS_Y);
    LFS(2, R(6) - 23368);
    R(7) = gm_u32(R(6) - 23408);
    R(8) = gm_u32(R(6) - 23404);
    BL(0x807B62E4u, setSpecial__10dFlagMgr_cFUcffUcUiUl_800E4550);
}

/* 0x807B6300: daBGpolygon_c::initializeState_WaitAutoScroll (its StateID's, sinit) */
static void bg_initializeState_WaitAutoScroll(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = R(3) + 0x20000u;
    R(3) = rotl32(R(0), 8) & 0xFu;
    R(0) = rotl32(R(0), 12) & 0xFu;
    R(3) = ((int32_t)R(3) * 60);
    st16(base, (R(4) - 23312), R(3));
    R(0) = ((int32_t)R(0) * 60);
    st16(base, (R(4) - 23310), R(0));
}

/* 0x807B6330: daBGpolygon_c::finalizeState_WaitAutoScroll (its StateID's, sinit) */
static void bg_finalizeState_WaitAutoScroll(GM_CTX) {
    return;
}

/* 0x807B6340: daBGpolygon_c::executeState_WaitAutoScroll (its StateID's, sinit) */
static void bg_executeState_WaitAutoScroll(GM_CTX) {
    I2_FN(0x807B6340u);
    gptr sp = gm_frame_sp;
    R(8) = R(3) + 0x20000u;
    NV_R(31, BG_RO_5AD8);
    NV_R(30, R(3));
    R(0) = (int16_t)ld16(base, (R(8) - 23320));
    if (CMPS(R(0), 0) == 0) {
        R(6) = ld16(base, (R(8) - 23316));
        R(5) = 0x43300000u;
        R(0) = gm_u8(R(8) - 23306);
        R(4) = R(31) + 208;
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1Fu) != 0; R(7) = (v_ >> 5); }
        gm_set_u32(sp + 16, R(5));
        R(9) = rotl32(R(7), 1) & 0xFFFFFFFEu;
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        R(6) = gm_u8(R(4) + R(9));
        R(4) = R(4) + R(9);
        R(0) = gm_u8(R(4) + 1);
        R(4) = (int8_t)R(6);
        LFS(2, R(8) - 23372);
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(4));
        LFS(1, R(31) + 220);
        R(0) = (int8_t)R(0);
        { uint32_t ea_ = (R(31) + 232); FU(3) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(2, F(2) * F(1));
        gm_set_u32(sp + 28, R(0));
        FS(0, F(0) - F(3));
        LFS(1, R(8) - 23348);
        gm_set_u32(sp + 24, R(5));
        FS(2, F(2) * F(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(3));
        FS(1, F(1) + F(2));
        STFS(R(8) - 23348, 1);
        FS(2, F(1) * F(0));
        if (!CR_BIT(ctx, 2)) {
            FU(2) = FU(2) ^ 0x8000000000000000ull;
        }
        R(0) = R(7) & 0xFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 60);
            FS(2, F(2) * F(0));
        }
        R(4) = R(3) + 0x20000u;
        LFS(0, R(3) + 176);
        LFS(1, R(4) - 23368);
        R(3) = R(30);
        FS(1, F(1) + F(2));
        STFS(R(4) - 23368, 1);
        FS(1, F(0) + F(1));
        STFS(R(4) - 23396, 1);
        BL(0x807B6428u, hle_fn_2_48350);
        R(4) = R(30) + 0x20000u;
        R(3) = ld16(base, (R(4) - 23316));
        R(0) = R(3) - 1;
        st16(base, (R(4) - 23316), R(0));
        R(0) = R(0) & 0xFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 1;
        st16(base, (R(4) - 23320), R(0));
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(4) = 1;
        BL(0x807B645Cu, hle_fn_2_484A0);
        if (CMPS(R(3), 2) == 0) {
            R(4) = R(30) + 0x20000u;
            R(5) = 0;
            R(0) = ld16(base, (R(4) - 23310));
            gm_set_u8(R(4) - 23306, (uint8_t)R(5));
            st16(base, (R(4) - 23314), R(0));
        } else {
            if (CMPS(R(3), 1) == 0) {
                R(4) = R(30) + 0x20000u;
                R(5) = 1;
                R(0) = ld16(base, (R(4) - 23312));
                gm_set_u8(R(4) - 23306, (uint8_t)R(5));
                st16(base, (R(4) - 23314), R(0));
            }
        }
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30) + 0x20000u;
            LFS(0, R(31) + 52);
            R(0) = 2;
            STFS(R(3) - 23352, 0);
            st16(base, (R(3) - 23320), R(0));
        }
        R(4) = R(30) + 0x20000u;
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(4) - 23368);
        R(3) = R(30);
        FS(1, F(1) + F(0));
        STFS(R(4) - 23396, 1);
        BL(0x807B64D0u, hle_fn_2_48350);
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(0) = ld16(base, (R(8) - 23316));
        R(3) = sp + 10;
        R(0) = rotl32(R(0), 9) & 0xFE00u;
        st16(base, sp + 10, R(0));
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 200);
        FS(1, F(0) * F(1));
        BL(0x807B64FCu, hle_SinFIdx__Q24nw4r4mathFf);
        R(4) = R(30) + 0x20000u;
        LFS(2, R(30) + AC_POS_Y);
        LFS(3, R(4) - 23352);
        R(3) = R(30);
        LFS(0, R(4) - 23368);
        FS(1, F(3) * F(1));
        FS(0, F(2) + F(0));
        FS(1, F(1) + F(0));
        STFS(R(4) - 23396, 1);
        BL(0x807B6524u, hle_fn_2_48350);
        R(4) = R(30) + 0x20000u;
        LFS(0, R(31) + 196);
        LFS(1, R(4) - 23368);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            R(3) = ld16(base, (R(4) - 23316));
            R(0) = R(3) - 1;
            R(0) = R(0) & 0x7Fu;
            st16(base, (R(4) - 23316), R(0));
        } else {
            LFS(0, R(4) - 23376);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = ld16(base, (R(4) - 23316));
                R(0) = R(3) + 1;
                R(0) = R(0) & 0x7Fu;
                st16(base, (R(4) - 23316), R(0));
            }
        }
        R(3) = R(30) + 0x20000u;
        LFS(2, R(31) + 224);
        R(0) = ld16(base, (R(3) - 23308));
        if (CMPS(R(0), 0) != 0) {
            LFS(2, R(31) + 228);
        }
        R(3) = R(30) + 0x20000u;
        LFS(0, R(31) + 192);
        LFS(1, R(3) - 23352);
        FS(1, F(1) - F(2));
        STFS(R(3) - 23352, 1);
        if (!wm_fle(GM_PASS, 1, 0)) {
            return;
        }
        R(0) = 3;
        st16(base, (R(3) - 23320), R(0));
        return;
    }
    if (CMPS(R(0), 3) != 0) {
        return;
    }
    R(4) = ld16(base, (R(8) - 23314));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(8) - 23314), R(0));
    } else {
        R(0) = ld16(base, (R(8) - 23316));
        R(0) = R(0) & 0x7Fu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(8) - 23372);
            R(3) = 63;
            R(0) = 0;
            STFS(R(8) - 23348, 0);
            st16(base, (R(8) - 23316), R(3));
            st16(base, (R(8) - 23320), R(0));
            return;
        }
    }
    R(3) = R(3) + 0x20000u;
    R(4) = sp + 8;
    R(0) = ld16(base, (R(3) - 23316));
    R(0) = rotl32(R(0), 9) & 0xFE00u;
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 200);
    FS(1, F(0) * F(1));
    BL(0x807B6618u, hle_SinFIdx__Q24nw4r4mathFf);
    R(4) = R(30) + 0x20000u;
    LFS(3, R(31) + 192);
    LFS(2, R(30) + AC_POS_Y);
    R(3) = R(30);
    LFS(0, R(4) - 23368);
    FS(1, F(3) * F(1));
    FS(0, F(2) + F(0));
    FS(1, F(1) + F(0));
    STFS(R(4) - 23396, 1);
    BL(0x807B6640u, hle_fn_2_48350);
    R(4) = R(30) + 0x20000u;
    LFS(0, R(31) + 196);
    LFS(1, R(4) - 23368);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(3) = ld16(base, (R(4) - 23316));
        R(0) = R(3) - 1;
        R(0) = R(0) & 0x7Fu;
        st16(base, (R(4) - 23316), R(0));
        return;
    }
    LFS(0, R(4) - 23376);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = ld16(base, (R(4) - 23316));
        R(0) = R(3) + 1;
        R(0) = R(0) & 0x7Fu;
        st16(base, (R(4) - 23316), R(0));
    }
}

/* 0x807B66A0: daBGpolygon_c::initializeState_SwitchAutoScrDownWait (its StateID's, sinit) */
static void bg_initializeState_SwitchAutoScrDownWait(GM_CTX) {
    I2_FN(0x807B66A0u);
    R(5) = R(3) + 0x20000u;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = rotl32(R(0), 8) & 0xFu;
    R(0) = rotl32(R(0), 12) & 0xFu;
    R(0) = ((int32_t)R(0) * 60);
    st16(base, (R(5) - 23310), R(0));
    R(4) = ((int32_t)R(4) * 60);
    st16(base, (R(5) - 23314), R(0));
    st16(base, (R(5) - 23312), R(4));
    BL(0x807B66DCu, hle_fn_2_48430);
    R(5) = R(31) + 0x20000u;
    R(4) = 0x80430000u;
    gm_set_u32(R(5) - 23328, R(3));
    R(0) = 0;
    R(3) = gm_u32(ACTORMNG_P);
    gm_set_u32(R(3) + 44, R(0));
}

/* 0x807B6710: daBGpolygon_c::finalizeState_SwitchAutoScrDownWait (its StateID's, sinit) */
static void bg_finalizeState_SwitchAutoScrDownWait(GM_CTX) {
    return;
}

/* 0x807B6720: daBGpolygon_c::executeState_SwitchAutoScrDownWait (its StateID's, sinit) */
static void bg_executeState_SwitchAutoScrDownWait(GM_CTX) {
    I2_FN(0x807B6720u);
    NV_R(31, R(3));
    BL(0x807B6738u, hle_fn_2_485F0);
    R(3) = R(31) + 0x20000u;
    LFS(2, R(31) + AC_POS_Y);
    LFS(0, R(3) - 23368);
    R(3) = R(31);
    FS(0, F(2) + F(0));
    FS(1, F(1) + F(0));
    BL(0x807B6754u, hle_fn_2_48350);
    R(3) = R(31);
    BL(0x807B675Cu, hle_fn_2_48430);
    if (CMPS(R(3), 2) == 0) {
        R(4) = R(31) + 0x20000u;
        R(3) = ld16(base, (R(4) - 23314));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            st16(base, (R(4) - 23314), R(0));
        }
        R(3) = R(31) + 0x20000u;
        R(0) = gm_u32(R(3) - 23328);
        if (CMPS(R(0), 1) != 0) {
            R(0) = ld16(base, (R(3) - 23314));
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = BG_SID_SWITCHAUTOSCRRESERVEUP;
                ctx->ctr = R(12);
                { ctx->lr = 0x807B67B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = BG_SID_SWITCHAUTOSCRRESERVEUP;
            ctx->ctr = R(12);
            { ctx->lr = 0x807B67D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(31);
    BL(0x807B67DCu, hle_fn_2_48430);
    R(4) = R(31) + 0x20000u;
    gm_set_u32(R(4) - 23328, R(3));
}

/* 0x807B6800: daBGpolygon_c::initializeState_SwitchAutoScrReserveUp (its StateID's, sinit) */
static void bg_initializeState_SwitchAutoScrReserveUp(GM_CTX) {
    return;
}

/* 0x807B6810: daBGpolygon_c::finalizeState_SwitchAutoScrReserveUp (its StateID's, sinit) */
static void bg_finalizeState_SwitchAutoScrReserveUp(GM_CTX) {
    return;
}

/* 0x807B6820: daBGpolygon_c::executeState_SwitchAutoScrReserveUp (its StateID's, sinit) */
static void bg_executeState_SwitchAutoScrReserveUp(GM_CTX) {
    I2_FN(0x807B6820u);
    R(4) = 0x80930000u;
    R(5) = R(3) + 0x20000u;
    LFS(2, F_0_5);
    R(4) = 0x80930000u;
    NV_R(31, 0);
    NV_R(30, R(3));
    LFS(0, R(5) - 23372);
    LFS(1, R(5) - 23368);
    FS(2, F(2) * F(0));
    LFS(0, F_M8);
    FS(1, F(1) - F(2));
    STFS(R(5) - 23368, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(5) - 23368, 0);
        NV_R(31, 1);
    }
    R(3) = R(30);
    BL(0x807B687Cu, hle_fn_2_485F0);
    R(3) = R(30) + 0x20000u;
    LFS(2, R(30) + AC_POS_Y);
    LFS(0, R(3) - 23368);
    R(3) = R(30);
    FS(0, F(2) + F(0));
    FS(1, F(1) + F(0));
    BL(0x807B6898u, hle_fn_2_48350);
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BG_SID_SWITCHAUTOSCRUPMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B68BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B68E0: daBGpolygon_c::initializeState_SwitchAutoScrUpMove (its StateID's, sinit) */
static void bg_initializeState_SwitchAutoScrUpMove(GM_CTX) {
    R(3) = R(3) + 0x20000u;
    R(0) = 0;
    gm_set_u8(R(3) - 23306, (uint8_t)R(0));
    R(3) = 0x80430000u;
    R(0) = 1;
    R(3) = gm_u32(R(3) - 25280);
    gm_set_u32(R(3) + 44, R(0));
}

/* 0x807B6900: daBGpolygon_c::finalizeState_SwitchAutoScrUpMove (its StateID's, sinit) */
static void bg_finalizeState_SwitchAutoScrUpMove(GM_CTX) {
    return;
}

/* 0x807B6910: daBGpolygon_c::executeState_SwitchAutoScrUpMove (its StateID's, sinit) */
static void bg_executeState_SwitchAutoScrUpMove(GM_CTX) {
    I2_FN(0x807B6910u);
    R(4) = 1;
    NV_R(30, R(3));
    BL(0x807B6930u, hle_fn_2_484A0);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x807B693Cu, hle_fn_2_485F0);
    R(3) = R(30) + 0x20000u;
    LFS(2, R(30) + AC_POS_Y);
    LFS(0, R(3) - 23368);
    R(3) = R(30);
    FS(0, F(2) + F(0));
    FS(1, F(1) + F(0));
    BL(0x807B6958u, hle_fn_2_48350);
    R(3) = R(30);
    BL(0x807B6960u, hle_fn_2_48430);
    if (CMPS(R(3), 2) == 0) {
        if (CMPS(R(31), 1) != 0) {
            return;
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BG_SID_SWITCHAUTOSCRUPWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B698Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(4) = R(30) + 0x20000u;
    R(3) = 0x80930000u;
    LFS(1, R(4) - 23368);
    LFS(0, F_0);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BG_SID_SWITCHAUTOSCRDOWNMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B69C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B69E0: daBGpolygon_c::initializeState_SwitchAutoScrUpWait (its StateID's, sinit) */
static void bg_initializeState_SwitchAutoScrUpWait(GM_CTX) {
    R(5) = R(3) + 0x20000u;
    R(3) = 0x80430000u;
    R(4) = ld16(base, (R(5) - 23312));
    R(0) = 0;
    st16(base, (R(5) - 23314), R(4));
    R(3) = gm_u32(R(3) - 25280);
    gm_set_u32(R(3) + 44, R(0));
}

/* 0x807B6A00: daBGpolygon_c::finalizeState_SwitchAutoScrUpWait (its StateID's, sinit) */
static void bg_finalizeState_SwitchAutoScrUpWait(GM_CTX) {
    return;
}

/* 0x807B6A10: daBGpolygon_c::executeState_SwitchAutoScrUpWait (its StateID's, sinit) */
static void bg_executeState_SwitchAutoScrUpWait(GM_CTX) {
    I2_FN(0x807B6A10u);
    NV_R(31, R(3));
    BL(0x807B6A28u, hle_fn_2_485F0);
    R(3) = R(31) + 0x20000u;
    LFS(2, R(31) + AC_POS_Y);
    LFS(0, R(3) - 23368);
    R(3) = R(31);
    FS(0, F(2) + F(0));
    FS(1, F(1) + F(0));
    BL(0x807B6A44u, hle_fn_2_48350);
    R(3) = R(31);
    BL(0x807B6A4Cu, hle_fn_2_48430);
    if (CMPS(R(3), 2) == 0) {
        R(4) = R(31) + 0x20000u;
        R(3) = ld16(base, (R(4) - 23314));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            st16(base, (R(4) - 23314), R(0));
        }
        R(3) = R(31) + 0x20000u;
        R(0) = ld16(base, (R(3) - 23314));
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BG_SID_SWITCHAUTOSCRRESERVEDOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B6A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = BG_SID_SWITCHAUTOSCRDOWNMOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x807B6AB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807B6AD0: daBGpolygon_c::initializeState_SwitchAutoScrReserveDown (its StateID's, sinit) */
static void bg_initializeState_SwitchAutoScrReserveDown(GM_CTX) {
    return;
}

/* 0x807B6AE0: daBGpolygon_c::finalizeState_SwitchAutoScrReserveDown (its StateID's, sinit) */
static void bg_finalizeState_SwitchAutoScrReserveDown(GM_CTX) {
    return;
}

/* 0x807B6AF0: daBGpolygon_c::executeState_SwitchAutoScrReserveDown (its StateID's, sinit) */
static void bg_executeState_SwitchAutoScrReserveDown(GM_CTX) {
    I2_FN(0x807B6AF0u);
    R(5) = 0x80930000u;
    R(6) = R(3) + 0x20000u;
    R(4) = 0x80930000u;
    { uint32_t ea_ = (R(5) + 23504); FU(0) = ld64(base, ea_); }
    NV_R(31, 0);
    NV_R(30, R(3));
    LFS(1, R(6) - 23372);
    LFS(3, R(6) - 23368);
    F(2) = F(0) * F(1);
    LFS(1, R(4) + 23308);
    LFS(0, R(6) - 23376);
    FS(0, F(1) + F(0));
    F(1) = F(3) + F(2);
    F(1) = frsp(F(1));
    STFS(R(6) - 23368, 1);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(6) - 23368, 0);
        NV_R(31, 1);
    }
    R(3) = R(30);
    BL(0x807B6B5Cu, hle_fn_2_485F0);
    R(3) = R(30) + 0x20000u;
    LFS(2, R(30) + 176);
    LFS(0, R(3) - 23368);
    R(3) = R(30);
    FS(0, F(2) + F(0));
    FS(1, F(1) + F(0));
    BL(0x807B6B78u, hle_fn_2_48350);
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BG_SID_SWITCHAUTOSCRDOWNMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B6B9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B6BC0: daBGpolygon_c::initializeState_SwitchAutoScrDownMove (its StateID's, sinit) */
static void bg_initializeState_SwitchAutoScrDownMove(GM_CTX) {
    R(3) = R(3) + 0x20000u;
    R(0) = 1;
    gm_set_u8(R(3) - 23306, (uint8_t)R(0));
    R(3) = 0x80430000u;
    R(0) = -1;
    R(3) = gm_u32(R(3) - 25280);
    gm_set_u32(R(3) + 44, R(0));
}

/* 0x807B6BE0: daBGpolygon_c::finalizeState_SwitchAutoScrDownMove (its StateID's, sinit) */
static void bg_finalizeState_SwitchAutoScrDownMove(GM_CTX) {
    return;
}

/* 0x807B6BF0: daBGpolygon_c::executeState_SwitchAutoScrDownMove (its StateID's, sinit) */
static void bg_executeState_SwitchAutoScrDownMove(GM_CTX) {
    I2_FN(0x807B6BF0u);
    R(4) = 1;
    NV_R(30, R(3));
    BL(0x807B6C10u, hle_fn_2_484A0);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x807B6C1Cu, hle_fn_2_485F0);
    R(3) = R(30) + 0x20000u;
    LFS(2, R(30) + AC_POS_Y);
    LFS(0, R(3) - 23368);
    R(3) = R(30);
    FS(0, F(2) + F(0));
    FS(1, F(1) + F(0));
    BL(0x807B6C38u, hle_fn_2_48350);
    if (CMPS(R(31), 2) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BG_SID_SWITCHAUTOSCRDOWNWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B6C5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B6C80: daBGpolygon_c::finalUpdate (vtable 0x80950B58 + 0x5C) */
static void bg_finalUpdate(GM_CTX) {
    return;
}

/* 0x807B6C90: daBGpolygon_c::GetActorType (vtable 0x80950B58 + 0x58) */
static void bg_GetActorType(GM_CTX) {
    R(3) = 8;
}

/* 0x807B6CA0: daBGpolygon_c::funsuiMoveX (vtable 0x80950B58 + 0xB8) */
static void bg_funsuiMoveX(GM_CTX) {
    return;
}

/* 0x807B6CB0: daBGpolygon_c::setCarryFall (vtable 0x80950B58 + 0x7C) */
static void bg_setCarryFall(GM_CTX) {
    return;
}

/* 0x807B6CC0: daBGpolygon_c::isSpinLiftUpEnable (vtable 0x80950B58 + 0x74) */
static void bg_isSpinLiftUpEnable(GM_CTX) {
    R(3) = 1;
}

/* 0x807B6CD0: daBGpolygon_c::getPlrNo (vtable 0x80950B58 + 0x6C) */
static void bg_getPlrNo(GM_CTX) {
    R(3) = R(3) + 909;
}

/* 0x807B6CE0: daBGpolygon_c::vf68 (vtable 0x80950B58 + 0x68) */
static void bg_vf68(GM_CTX) {
    R(3) = 1;
}

/* 0x807B6CF0: daBGpolygon_c::dtor (vtable 0x80950B58 + 0x48) */
static void bg_dtor(GM_CTX) {
    I2_FN(0x807B6CF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 32;
        R(3) = R(27);
        return;
    }
    { uint32_t a_ = R(3); R(30) = a_ + 0x514u; ctx->xer_ca = R(30) < a_; }
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, R(30) + 0x10000u);
        { uint32_t a_ = R(29); R(29) = a_ + 0xFFFFCEDCu; ctx->xer_ca = R(29) < a_; }
        CR0(ctx, R(29));
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, 0x807B0000u);
            R(3) = R(29) + 832;
            R(4) = R(31) + 17184;
            R(5) = 4;
            R(6) = 20;
            BL(0x807B6D40u, __destroy_arr_802DCA98);
            R(3) = R(29) + 752;
            R(4) = R(31) + 17184;
            R(5) = 4;
            R(6) = 20;
            BL(0x807B6D54u, __destroy_arr_802DCA98);
            R(3) = R(29) + 392;
            R(4) = D_8076F390;
            R(5) = 12;
            R(6) = 20;
            BL(0x807B6D6Cu, __destroy_arr_802DCA98);
            if (CMPS(R(29), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    R(4) = 0;
                    BL(0x807B6D84u, hle___dt__Q23m3d9scnLeaf_cFv);
                }
            }
        }
        { uint32_t a_ = R(30); R(31) = a_ + 0x40u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 72;
            R(4) = D_8076F390;
            R(5) = 12;
            R(6) = 4400;
            BL(0x807B6DA4u, __destroy_arr_802DCA98);
            if (CMPS(R(31), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x807B6DBCu, hle___dt__Q23m3d9scnLeaf_cFv);
                }
            }
        }
        R(3) = R(30) + 28;
        R(4) = -1;
        BL(0x807B6DC8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = -1;
        BL(0x807B6DD4u, __dt__16dHeapAllocator_cFv_80069060);
    }
    { uint32_t a_ = R(27); R(29) = a_ + 0x3D0u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 204;
        R(4) = -1;
        BL(0x807B6DE8u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 160;
        R(4) = -1;
        BL(0x807B6DF4u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 96;
        R(4) = -1;
        BL(0x807B6E00u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 32;
        R(4) = -1;
        BL(0x807B6E0Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29);
        R(4) = -1;
        BL(0x807B6E18u, __dt__16dHeapAllocator_cFv_80069060);
    }
    R(3) = R(27);
    R(4) = 0;
    BL(0x807B6E24u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(28), 0) > 0) {
        R(3) = R(27);
        BL(0x807B6E34u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(11) = sp + 32;
    R(3) = R(27);
}

/* 0x807B6E50: the m3d::scnLeaf_c member's getType (vtable 0x80950C98 + 0xC) (by use) */
static void bg_m3d_scnLeaf_getType_6e50(GM_CTX) {
    R(3) = 2;
}

/* 0x807B6E60: a tail call to fn_8000D000 (no StateID or vtable here refers to it) (by use) */
static void bg_thunk_b6e60(GM_CTX) {
    hle_fn_8000D000(ctx, base); return;
}

/* 0x807B6E70: a tail call to fn_8000D000 (no StateID or vtable here refers to it) (by use) */
static void bg_thunk_b6e70(GM_CTX) {
    hle_fn_8000D000(ctx, base); return;
}

/* 0x807B6E80: a tail call to fn_8000AFA0 (no StateID or vtable here refers to it) (by use) */
static void bg_thunk_b6e80(GM_CTX) {
    hle_fn_8000AFA0(ctx, base); return;
}

/* 0x807B6E90: a tail call to fn_8000AFA0 (no StateID or vtable here refers to it) (by use) */
static void bg_thunk_b6e90(GM_CTX) {
    hle_fn_8000AFA0(ctx, base); return;
}

/* 0x807B6EA0: (empty; no StateID or vtable here refers to it) (by use) */
static void bg_noop_b6ea0(GM_CTX) {
    return;
}

/* 0x807B6EB0: (empty; no StateID or vtable here refers to it) (by use) */
static void bg_noop_b6eb0(GM_CTX) {
    return;
}

/* 0x807B6EC0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bg_sinit(GM_CTX) {
    I2_FN(0x807B6EC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 400;
    NV_R(28, BG_PROFILE);
    R(3) = R(28) + 424;
    NV_R(27, gm_u32(R(28) + 424));
    R(6) = R(28) + 436;
    R(5) = R(28) + 448;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, BG_BSS_5C28);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 784;
    R(10) = gm_u32(R(28) + 436);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 448);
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
    BL(0x807B6F44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 356));
    NV_R(30, BG_DATA_0FC8);
    R(12) = gm_u32(sp + 360);
    NV_R(31, 0x807B0000u);
    R(11) = gm_u32(sp + 364);
    R(4) = R(31) + 30304;
    R(10) = gm_u32(sp + 344);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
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
    BL(0x807B6FACu, __register_global_object_8076D820);
    R(3) = R(28) + 460;
    R(6) = R(28) + 472;
    R(5) = R(28) + 484;
    NV_R(27, gm_u32(R(28) + 460));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 816;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 472);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 484);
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
    BL(0x807B700Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 30304;
    R(11) = gm_u32(sp + 328);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x807B7068u, __register_global_object_8076D820);
    R(3) = R(28) + 496;
    R(6) = R(28) + 508;
    R(5) = R(28) + 520;
    NV_R(27, gm_u32(R(28) + 496));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 848;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 508);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 520);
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
    BL(0x807B70C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 30304;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x807B7124u, __register_global_object_8076D820);
    R(3) = R(28) + 532;
    R(6) = R(28) + 544;
    R(5) = R(28) + 556;
    NV_R(27, gm_u32(R(28) + 532));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 884;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 544);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 556);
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
    BL(0x807B7184u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 30304;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x807B71E0u, __register_global_object_8076D820);
    R(3) = R(28) + 568;
    R(6) = R(28) + 580;
    R(5) = R(28) + 592;
    NV_R(27, gm_u32(R(28) + 568));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 924;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 580);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 592);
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
    BL(0x807B7240u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 30304;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x807B729Cu, __register_global_object_8076D820);
    R(3) = R(28) + 604;
    R(6) = R(28) + 616;
    R(5) = R(28) + 628;
    NV_R(27, gm_u32(R(28) + 604));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 972;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 616);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 628);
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
    BL(0x807B72FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 30304;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x807B7358u, __register_global_object_8076D820);
    R(3) = R(28) + 640;
    R(6) = R(28) + 652;
    R(5) = R(28) + 664;
    NV_R(27, gm_u32(R(28) + 640));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1020;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 652);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 664);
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
    BL(0x807B73B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 30304;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x807B7414u, __register_global_object_8076D820);
    R(3) = R(28) + 676;
    R(6) = R(28) + 688;
    R(5) = R(28) + 700;
    NV_R(27, gm_u32(R(28) + 676));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1064;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 688);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 700);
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
    BL(0x807B7474u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 30304;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 448;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x807B74D0u, __register_global_object_8076D820);
    R(3) = R(28) + 712;
    R(6) = R(28) + 724;
    R(5) = R(28) + 736;
    NV_R(27, gm_u32(R(28) + 712));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1112;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 528;
    R(10) = gm_u32(R(28) + 724);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 736);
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
    BL(0x807B7530u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 528;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 30304;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 512;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 528, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807B758Cu, __register_global_object_8076D820);
    R(3) = R(28) + 748;
    R(6) = R(28) + 760;
    R(5) = R(28) + 772;
    NV_R(27, gm_u32(R(28) + 748));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1160;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 592;
    R(10) = gm_u32(R(28) + 760);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 772);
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
    BL(0x807B75ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 592;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 30304;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 576;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 592, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807B7648u, __register_global_object_8076D820);
    R(11) = sp + 400;
}

/* 0x807B77E0: the profile's build (AC_AUTOSCROOL_SWICH): new daAutoScroolSwich_c, its constructor inlined (the vtable 0x8095103C) */
static void as_build(GM_CTX) {
    I2_FN(0x807B77E0u);
    R(3) = 1920;
    BL(0x807B77FCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807B780Cu, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807B7820u, hle___ct__9dBg_ctr_cFv);
        R(3) = AS_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(4) = AS_MEMBER_VT_1328;
        gm_set_u32(R(30) + 1688, R(4));
        R(3) = R(30) + 1696;
        gm_set_u32(R(30) + 1692, R(30));
        BL(0x807B7844u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1724, R(31));
        R(3) = R(30) + 1728;
        BL(0x807B7854u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(30) + 1792, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1796, R(3));
        R(3) = R(30) + 1808;
        gm_set_u32(R(30) + 1800, R(31));
        gm_set_u32(R(30) + 1804, R(31));
        BL(0x807B7874u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1796, R(3));
        gm_set_u32(R(30) + 1836, R(31));
    }
    R(3) = R(30);
}

/* 0x807B78A0: a member (vtable 0x80951340)'s destructor (this, flags; vtable 0x80951340) (by use) */
static void as_mvt1340_dtor(GM_CTX) {
    I2_FN(0x807B78A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807B78C8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807B78E0: a member (vtable 0x80951328)'s destructor (this, flags; vtable 0x80951328) (by use) */
static void as_mvt1328_dtor(GM_CTX) {
    I2_FN(0x807B78E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807B7908u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807B7920: daAutoScroolSwich_c::create (vtable 0x8095103C + 0x8) */
static void as_create(GM_CTX) {
    I2_FN(0x807B7920u);
    gptr sp = gm_frame_sp;
    NV_R(31, AS_RO_5BE8);
    R(4) = R(31) + 16;
    NV_R(30, R(3));
    R(7) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(7), 1) & 0x1Eu;
    R(6) = R(7) & 0xFu;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(5) = rotl32(R(7), 28) & 0xFu;
    R(4) = rotl32(R(7), 24) & 0xFu;
    gm_set_u8(R(3) + 840, (uint8_t)R(6));
    gm_set_u32(R(3) + 1912, R(5));
    gm_set_u32(R(3) + 1916, R(4));
    st16(base, (R(3) + 1880), R(0));
    BL(0x807B7970u, hle_fn_2_4A5B0);
    LFS(0, R(31) + 24);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    LFS(1, R(30) + AC_POS_Y);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x807B798Cu, blockInit__15daEnBlockMain_cFf_80021690);
    LFS(2, R(31) + 24);
    LFS(1, R(31) + 28);
    LFS(0, R(31) + 32);
    R(11) = DAENBLOCKMAIN_C_OPHYSICSCALLBACK;
    R(10) = DAENBLOCKMAIN_C_OPHYSICSCA_0E70;
    R(9) = DAENBLOCKMAIN_C_OPHYSICSCA_1010;
    STFS(R(30) + 1868, 2);
    R(7) = gm_u8(R(30) + 911);
    R(4) = R(30);
    STFS(R(30) + 1872, 2);
    R(3) = R(30) + 1332;
    R(5) = R(30) + 1840;
    R(8) = R(30) + 1868;
    STFS(R(30) + 1876, 2);
    R(6) = 3;
    STFS(R(30) + 1840, 1);
    STFS(R(30) + 1844, 0);
    STFS(R(30) + 1848, 0);
    STFS(R(30) + 1852, 1);
    gm_set_u32(R(30) + 1856, R(11));
    gm_set_u32(R(30) + 1860, R(10));
    gm_set_u32(R(30) + 1864, R(9));
    BL(0x807B79F4u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(30) + 1332;
    BL(0x807B79FCu, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = AS_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807B7A18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807B7A40: daAutoScroolSwich_c::execute (vtable 0x8095103C + 0x20) */
static void as_execute(GM_CTX) {
    I2_FN(0x807B7A40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1892);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1892, R(0));
    }
    R(4) = gm_u32(R(3) + 1904);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1904, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B7A8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807B7A94u, hle_fn_2_4A8C0);
    R(3) = R(31) + 1332;
    BL(0x807B7A9Cu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x807B7AA4u, hle_fn_2_4A4D0);
    R(3) = R(31);
    BL(0x807B7AACu, blockUpdate__15daEnBlockMain_cFv_800217B0);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B7AC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = AS_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B7AD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x807B7AF4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807B7B10: the member at + 124: its virtual + 16 (a forwarder) (by use) */
static void as_memberVcall16(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B7B30: the member at + 124: its virtual + 40 (a forwarder) (by use) */
static void as_memberVcall40(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B7B50: daAutoScroolSwich_c::draw (vtable 0x8095103C + 0x2C) */
static void as_draw(GM_CTX) {
    I2_FN(0x807B7B50u);
    { uint32_t ea_ = R(3) + 1728; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B7B6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807B7B80: daAutoScroolSwich_c::doDelete (vtable 0x8095103C + 0x14) */
static void as_doDelete(GM_CTX) {
    I2_FN(0x807B7B80u);
    R(3) = R(3) + 1332;
    BL(0x807B7B94u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x807B7BB0: a member's virtual (its vtable 0x80951328 + 0xC) (by use) */
static void as_mvt1328_C(GM_CTX) {
    I2_FN(0x807B7BB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x807B7BD4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = AS_DATA_100C;
    BL(0x807B7BF8u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x807B7C0Cu, hle_fn_80241710);
        R(3) = gm_u32(R(30) + FB_PARAM);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80930000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1880));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) + 23568); FU(2) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = (uint32_t)-(int32_t)R(0);
        LFS(0, sp + 16);
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) + F(1));
        STFS(sp + 16, 0);
        BL(0x807B7C5Cu, hle_fn_80241AA0);
    }
}

/* 0x807B7C80: the switch model's matrix (position, rotations, scale; m3d::mdl_c calcWorld) (by use) */
static void as_calcModel(GM_CTX) {
    I2_FN(0x807B7C80u);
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
    BL(0x807B7CD4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807B7CE8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807B7CFCu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807B7D10u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807B7D24u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1728;
    R(4) = R(31) + 124;
    BL(0x807B7D30u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1728;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807B7D3Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1728;
    R(4) = 0;
    BL(0x807B7D48u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x807B7D60: the frame heap, the switch's model and texture-pattern animation (by use) */
static void as_createModel(GM_CTX) {
    I2_FN(0x807B7D60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1696;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807B7D98u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80950000u);
    R(5) = AS_DATA_1018;
    R(4) = R(30) + 4144;
    R(3) = R(3) + 4;
    BL(0x807B7DB8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1724, R(3));
    R(3) = R(29) + 1724;
    R(4) = R(30) + 4144;
    BL(0x807B7DC8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1728;
    R(4) = sp + 16;
    R(5) = R(29) + 1696;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x807B7DECu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1728;
    BL(0x807B7DF4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1728;
    R(4) = R(29) + 1688;
    BL(0x807B7E00u, hle_fn_8016A000);
    R(3) = R(29) + 1724;
    R(4) = R(30) + 4144;
    BL(0x807B7E0Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1792, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1696;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1796;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x807B7E34u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1792);
    R(3) = R(29) + 1796;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1728;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 1;
    BL(0x807B7E54u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1728);
    R(3) = R(29) + 1728;
    R(4) = R(29) + 1796;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B7E6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80930000u;
    R(3) = R(29) + 1796;
    LFS(1, F_0_5C18);
    R(4) = 0;
    BL(0x807B7E80u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(29) + 1696;
    BL(0x807B7E88u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807B7EB0: probably the linked actor found (fBase_c::search on the stored id) (by use) */
static void as_searchLinked(GM_CTX) {
    I2_FN(0x807B7EB0u);
    R(4) = 0x80430000u;
    R(5) = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) - 25280);
    R(4) = gm_u32(R(4) + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int skip_35 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = 1;
        skip_35 = 1;
    }
    if (!skip_35) {
        R(0) = gm_u32(R(3) + 0);
        if (CMPS(R(4), R(0)) != 0) {
            R(3) = R(4);
            BL(0x807B7EF8u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(3) + 1892);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = 0;
                    return;
                }
            }
            R(5) = 1;
            skip_35 = 1;
        }
        if (!skip_35) {
            R(0) = gm_u32(R(3) + 1892);
            if (CMPS(R(0), 0) == 0) {
                R(5) = 1;
            }
        }
    }
    if (CMPS(R(5), 0) != 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(R(31) + 0);
        R(4) = gm_u32(ACTORMNG_P);
        R(3) = 1;
        gm_set_u32(R(4) + 32, R(0));
        return;
    }
    R(3) = 0;
}

/* 0x807B7F70: probably the hit's result (daEnBlockMain_c::blockResult, as_searchLinked) (by use) */
static void as_blockResult(GM_CTX) {
    I2_FN(0x807B7F70u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807B7F98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = AS_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B7FB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x807B7FC8u, blockResult__15daEnBlockMain_cFv_800212C0);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x1u) == 0) {
                R(3) = R(31);
                BL(0x807B7FE0u, hle_fn_2_4A700);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807B8004u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = 2;
                    R(0) = 0;
                    gm_set_u8(R(31) + 1674, (uint8_t)R(3));
                    gm_set_u8(R(31) + 1673, (uint8_t)R(0));
                }
            } else {
                R(3) = R(31);
                BL(0x807B8020u, hle_fn_2_4A700);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = DAENBLOCKMAIN_C_STATEID_DOWNMOVE;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807B8044u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 1;
                    gm_set_u8(R(31) + 1674, (uint8_t)R(0));
                    gm_set_u8(R(31) + 1673, (uint8_t)R(0));
                }
            }
        }
    }
}

/* 0x807B8070: not read further (by use): no calls; fields + 1880, + 1882, + 1884, + 1896, + 1900, + 1904, + 1908, + 1916 */
static void as_b8070(GM_CTX) {
    R(0) = gm_u32(R(3) + 1896);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u32(R(3) + 1900);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 1916);
        R(4) = (int16_t)ld16(base, (R(3) + 1884));
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        R(0) = R(4) + 1024;
        st16(base, (R(3) + 1884), R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = (int16_t)ld16(base, (R(3) + 1880));
            R(0) = R(4) - 1024;
            st16(base, (R(3) + 1880), R(0));
        } else {
            R(4) = (int16_t)ld16(base, (R(3) + 1880));
            R(0) = R(4) + 1024;
            st16(base, (R(3) + 1880), R(0));
        }
        R(0) = (int16_t)ld16(base, (R(3) + 1884));
        if (CMPS(R(0), 16384) < 0) return;
        R(4) = (int16_t)ld16(base, (R(3) + 1882));
        R(0) = 0;
        R(5) = 1;
        gm_set_u32(R(3) + 1900, R(5));
        st16(base, (R(3) + 1880), R(4));
        gm_set_u32(R(3) + 1908, R(0));
        gm_set_u32(R(3) + 1904, R(0));
        return;
    }
    R(0) = gm_u32(R(3) + 1904);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = gm_u32(R(3) + 1908);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1908, R(0));
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u32(R(3) + 1916);
        if (CMPU(R(0), 0x1u) == 0) {
            R(4) = (int16_t)ld16(base, (R(3) + 1880));
            R(0) = R(4) + 1024;
            st16(base, (R(3) + 1880), R(0));
        } else {
            R(4) = (int16_t)ld16(base, (R(3) + 1880));
            R(0) = R(4) - 1024;
            st16(base, (R(3) + 1880), R(0));
        }
        R(0) = 4;
        gm_set_u32(R(3) + 1904, R(0));
        return;
    }
    R(4) = (int16_t)ld16(base, (R(3) + 1882));
    R(0) = 0;
    st16(base, (R(3) + 1880), R(4));
    gm_set_u32(R(3) + 1896, R(0));
}

/* 0x807B8150: the texture pattern's frame set from the state (setFrameForEntry) (by use) */
static void as_setTexFrame(GM_CTX) {
    I2_FN(0x807B8150u);
    R(4) = 0;
    NV_R(31, AS_RO_5BE8);
    NV_R(30, R(3));
    LFS(1, R(31) + 24);
    LFS(0, R(3) + 1584);
    STFS(R(3) + AC_POS_Y, 0);
    STFS(R(3) + AC_SCALE_X, 1);
    STFS(R(3) + AC_SCALE_Y, 1);
    STFS(R(3) + AC_SCALE_Z, 1);
    R(3) = R(3) + 1796;
    BL(0x807B8194u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(5) = 0;
    gm_set_u32(R(30) + 1856, R(5));
    R(3) = 0x80430000u;
    R(4) = gm_u8(R(30) + 840);
    gm_set_u32(R(30) + 1860, R(5));
    R(0) = R(4) + 3;
    gm_set_u32(R(30) + 1864, R(5));
    gm_set_u32(R(30) + 1396, R(5));
    gm_set_u32(R(30) + 1400, R(5));
    gm_set_u32(R(30) + 1404, R(5));
    R(3) = gm_u32(R(3) - 25136);
    R(3) = R(3) + 0x90000u;
    gm_set_u8(R(3) + 196, (uint8_t)R(0));
    R(0) = gm_u32(R(30) + 1912);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u32(R(30) + 1916);
        R(3) = 1;
        gm_set_u32(R(30) + 1896, R(3));
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(30) + 840);
            R(3) = R(31) + 52;
            R(0) = gm_u8(R(3) + R(0));
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
        } else {
            R(0) = gm_u8(R(30) + 840);
            R(3) = R(31) + 56;
            R(0) = gm_u8(R(3) + R(0));
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
        }
        R(4) = gm_u8(R(30) + 840);
        R(0) = 0;
        R(3) = R(31) + 16;
        gm_set_u32(R(30) + 1900, R(0));
        R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
        R(3) = (int16_t)ld16(base, (R(3) + R(4)));
        st16(base, (R(30) + 1882), R(3));
        st16(base, (R(30) + 1884), R(0));
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = AS_SID_HITWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807B8248u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807B8260: when the y (+ 176) is at least + 1584: fn_2_4A9A0 (a tail call) (by use) */
static void as_checkAbove(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    if (!wm_fge(GM_PASS, 1, 0)) return;
    hle_fn_2_4A9A0(ctx, base); return;
}

/* 0x807B8278: (empty; no StateID or vtable here refers to it) (by use) */
static void as_noop_b8278(GM_CTX) {
    return;
}

/* 0x807B8280: when the y (+ 176) is at most + 1584: fn_2_4A9A0 (a tail call) (by use) */
static void as_checkBelow(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    if (!wm_fle(GM_PASS, 1, 0)) return;
    hle_fn_2_4A9A0(ctx, base); return;
}

/* 0x807B8298: (empty; no StateID or vtable here refers to it) (by use) */
static void as_noop_b8298(GM_CTX) {
    return;
}

/* 0x807B82A0: daAutoScroolSwich_c::initializeState_Wait (its StateID's, sinit) */
static void as_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x807B82B0: daAutoScroolSwich_c::finalizeState_Wait (its StateID's, sinit) */
static void as_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807B82C0: daAutoScroolSwich_c::executeState_Wait (its StateID's, sinit) */
static void as_executeState_Wait(GM_CTX) {
    hle_fn_2_4A7C0(ctx, base); return;
}

/* 0x807B82D0: daAutoScroolSwich_c::initializeState_HitWait (its StateID's, sinit) */
static void as_initializeState_HitWait(GM_CTX) {
    R(0) = 60;
    gm_set_u32(R(3) + 1892, R(0));
}

/* 0x807B82E0: daAutoScroolSwich_c::finalizeState_HitWait (its StateID's, sinit) */
static void as_finalizeState_HitWait(GM_CTX) {
    R(6) = DAENBLOCKMAIN_C_OPHYSICSCALLBACK;
    R(5) = DAENBLOCKMAIN_C_OPHYSICSCA_0E70;
    gm_set_u32(R(3) + 1856, R(6));
    R(4) = DAENBLOCKMAIN_C_OPHYSICSCA_1010;
    gm_set_u32(R(3) + 1860, R(5));
    gm_set_u32(R(3) + 1864, R(4));
    gm_set_u32(R(3) + 1396, R(6));
    gm_set_u32(R(3) + 1400, R(5));
    gm_set_u32(R(3) + 1404, R(4));
}

/* 0x807B8320: daAutoScroolSwich_c::executeState_HitWait (its StateID's, sinit) */
static void as_executeState_HitWait(GM_CTX) {
    I2_FN(0x807B8320u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1892);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80930000u;
        R(3) = R(3) + 1796;
        LFS(1, F_0_5C18);
        R(4) = 0;
        BL(0x807B8354u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = AS_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B8370u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B83E0: (empty; no StateID or vtable here refers to it) (by use) */
static void as_noop_b83e0(GM_CTX) {
    return;
}

/* 0x807B83F0: (empty; no StateID or vtable here refers to it) (by use) */
static void as_noop_b83f0(GM_CTX) {
    return;
}

/* 0x807B8400: (empty; no StateID or vtable here refers to it) (by use) */
static void as_noop_b8400(GM_CTX) {
    return;
}

/* 0x807B8410: (empty; no StateID or vtable here refers to it) (by use) */
static void as_noop_b8410(GM_CTX) {
    return;
}

/* 0x807B8420: (empty; no StateID or vtable here refers to it) (by use) */
static void as_noop_b8420(GM_CTX) {
    return;
}

/* 0x807B8430: (empty; no StateID or vtable here refers to it) (by use) */
static void as_noop_b8430(GM_CTX) {
    return;
}

/* 0x807B8440: daAutoScroolSwich_c::dtor (vtable 0x8095103C + 0x48) */
static void as_dtor(GM_CTX) {
    I2_FN(0x807B8440u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1796;
        BL(0x807B8470u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1728;
        R(4) = -1;
        BL(0x807B847Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1696;
        R(4) = -1;
        BL(0x807B8488u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x807B849Cu, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807B84A8u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807B84B8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807B84E0: a member's virtual (its vtable 0x80951328 + 0x14) (by use) */
static void as_mvt1328_14(GM_CTX) {
    return;
}

/* 0x807B84F0: a member's virtual (its vtable 0x80951328 + 0x10) (by use) */
static void as_mvt1328_10(GM_CTX) {
    return;
}

/* 0x807B8500: a member's virtual (its vtable 0x80951340 + 0xC) (by use) */
static void as_mvt1340_C(GM_CTX) {
    return;
}

/* 0x807B8510: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void as_sinit(GM_CTX) {
    I2_FN(0x807B8510u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, AS_PROFILE);
    R(3) = R(29) + 856;
    NV_R(27, gm_u32(R(29) + 856));
    R(6) = R(29) + 868;
    R(5) = R(29) + 880;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, AS_BSS_5EA8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 928;
    R(10) = gm_u32(R(29) + 868);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 880);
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
    BL(0x807B8594u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, AS_DATA_13EC);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x807C0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 31024;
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
    BL(0x807B85FCu, __register_global_object_8076D820);
    R(3) = R(29) + 892;
    R(6) = R(29) + 904;
    R(5) = R(29) + 916;
    NV_R(27, gm_u32(R(29) + 892));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 964;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 904);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 916);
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
    BL(0x807B865Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 31024;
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
    BL(0x807B86B8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x807B8850: the profile's build (AWA): new dAwa_c, its constructor inlined (the vtable 0x80951450) */
static void aw_build(GM_CTX) {
    I2_FN(0x807B8850u);
    R(3) = 1088;
    BL(0x807B886Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807B887Cu, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = AW_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807B8890u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x807B88A0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1012);
        R(3) = R(30);
        BL(0x807B88ACu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = AW_M3D_BANM_VT_1528;
        gm_set_u32(R(30) + 0, R(3));
        R(5) = D_802FD328;
        R(0) = 60;
        R(3) = gm_u32(R(5) + 4);
        R(4) = gm_u32(R(5) + 0);
        gm_set_u32(R(31) + 1068, R(4));
        gm_set_u32(R(31) + 1072, R(3));
        R(3) = gm_u32(R(5) + 8);
        gm_set_u32(R(31) + 1076, R(3));
        gm_set_u32(R(31) + 1080, R(0));
    }
    R(3) = R(31);
}

/* 0x807B8900: an m3d::banm_c member's destructor (this, flags; vtable 0x80951528) (by use) */
static void aw_m3d_banm_dtor(GM_CTX) {
    I2_FN(0x807B8900u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807B892Cu, hle___dt__Q23m3d6fanm_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807B893Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807B8960: dAwa_c::create (vtable 0x80951450 + 0x8) */
static void aw_create(GM_CTX) {
    I2_FN(0x807B8960u);
    NV_R(31, AW_RO_5C28);
    NV_R(30, R(3));
    BL(0x807B8984u, hle_fn_2_4B250);
    R(3) = R(30);
    BL(0x807B898Cu, hle_fn_2_4B4C0);
    R(4) = gm_u32(R(30) + FB_PARAM);
    R(0) = R(31) + 8;
    LFS(1, R(31) + 56);
    R(3) = 1;
    R(4) = R(4) & 0x3u;
    LFS(0, R(31) + 60);
    R(4) = ((int32_t)R(4) * 12);
    STFS(R(30) + AC_SCALE_X, 1);
    STFS(R(30) + AC_SCALE_Y, 1);
    R(6) = R(0) + R(4);
    R(5) = gm_u32(R(4) + R(0));
    R(4) = gm_u32(R(6) + 4);
    R(0) = gm_u32(R(6) + 8);
    STFS(R(30) + AC_SCALE_Z, 1);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 1068, R(5));
    gm_set_u32(R(30) + 1072, R(4));
    gm_set_u32(R(30) + 1076, R(0));
}

/* 0x807B8A00: dAwa_c::createModel (NSMBW-Decomp): the frame heap, waterbubble's model and animation */
static void aw_createModel(GM_CTX) {
    I2_FN(0x807B8A00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = 0x80000u;
    BL(0x807B8A38u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80950000u);
    R(5) = AW_DATA_142C;
    R(4) = R(30) + 5188;
    R(3) = R(3) + 4;
    BL(0x807B8A58u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 944, R(3));
    R(3) = R(29) + 944;
    R(4) = R(30) + 5188;
    BL(0x807B8A68u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 948;
    R(4) = sp + 16;
    R(5) = R(29) + 916;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807B8A8Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 948;
    BL(0x807B8A94u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 944;
    R(4) = R(30) + 5188;
    BL(0x807B8AA0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1012;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 916;
    R(7) = 0;
    BL(0x807B8AC0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 916;
    BL(0x807B8AC8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807B8AF0: dAwa_c::execute (vtable 0x80951450 + 0x20) */
static void aw_execute(GM_CTX) {
    I2_FN(0x807B8AF0u);
    R(0) = gm_u32(R(3) + 1080);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1080, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        LFS(0, R(3) + 176);
        R(4) = gm_u32(R(4) - 25136);
        R(4) = R(4) + 0x90000u;
        LFS(1, R(4) - 316);
        if (!wm_fge(GM_PASS, 0, 1)) {
            BL(0x807B8B38u, hle_fn_2_4B540);
            R(3) = 1;
            return;
        }
    }
    BL(0x807B8B30u, hle_Delete__7fBase_cFv);
    R(3) = 1;
}

/* 0x807B8B50: dAwa_c::draw (vtable 0x80951450 + 0x2C) */
static void aw_draw(GM_CTX) {
    I2_FN(0x807B8B50u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = 1;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(3) = sp + 8;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x807B8B8Cu, hle_fn_80064AF0);
    LFS(3, sp + 16);
    R(3) = R(31) + 124;
    LFS(2, sp + 12);
    LFS(1, sp + 8);
    BL(0x807B8BA0u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 948;
    R(4) = R(31) + 124;
    BL(0x807B8BACu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 948;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807B8BB8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 948;
    R(4) = 0;
    BL(0x807B8BC4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 948);
    R(3) = R(31) + 948;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B8BD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x807B8BF0: dAwa_c::deleteReady (vtable 0x80951450 + 0x38) */
static void aw_deleteReady(GM_CTX) {
    return;
}

/* 0x807B8C00: dAwa_c::doDelete (vtable 0x80951450 + 0x14) */
static void aw_doDelete(GM_CTX) {
    I2_FN(0x807B8C00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x807B8C18u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 936);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1012);
        R(3) = R(31) + 1012;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B8C38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 948);
        R(3) = R(31) + 948;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B8C4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807B8C70: dAwa_c::setAnim (NSMBW-Decomp): the waterbubble animation bound, rate 1 */
static void aw_setAnim(GM_CTX) {
    I2_FN(0x807B8C70u);
    gptr sp = gm_frame_sp;
    R(4) = AW_DATA_1444;
    NV_R(31, R(3));
    R(3) = R(3) + 944;
    BL(0x807B8C94u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1012;
    R(4) = R(31) + 948;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x807B8CACu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80930000u;
    R(3) = R(31) + 948;
    LFS(1, F_0_5C64);
    R(4) = R(31) + 1012;
    BL(0x807B8CC0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80930000u;
    R(3) = R(31) + 1012;
    LFS(1, F_1);
    BL(0x807B8CD0u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x807B8CF0: dAwa_c::calc (NSMBW-Decomp): the model played, the speed function (mCalcSpeedFn), posMove */
static void aw_calc(GM_CTX) {
    I2_FN(0x807B8CF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 948);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 948;
    { ctx->lr = 0x807B8D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(12) = R(31) + 1068;
    BL(0x807B8D24u, __ptmf_scall_802DCBFC);
    R(3) = R(31);
    BL(0x807B8D30u, hle_UpdateObjectPosBasedOnSpeedValues_real);
}

/* 0x807B8D50: dAwa_c::calcSpeedUp (NSMBW-Decomp): speed.y + 0.1, at most 2 */
static void aw_calcSpeedUp(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(1, F_0_1);
    LFS(0, F_2);
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_SPEED_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x807B8D80: dAwa_c::calcSpeedDown (NSMBW-Decomp): speed.y - 0.1, at least -2 */
static void aw_calcSpeedDown(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(1, F_0_1);
    LFS(0, F_M2);
    FS(1, F(2) - F(1));
    STFS(R(3) + AC_SPEED_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 0))) return;
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x807B8DB0: dAwa_c::calcSpeedRight (NSMBW-Decomp): speed.x + 0.1, at most 2 */
static void aw_calcSpeedRight(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(2, R(3) + AC_SPEED_X);
    LFS(1, F_0_1);
    LFS(0, F_2);
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_SPEED_X, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x807B8DE0: dAwa_c::calcSpeedLeft (NSMBW-Decomp): speed.x - 0.1 (the original's comparison kept) */
static void aw_calcSpeedLeft(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(2, R(3) + AC_SPEED_X);
    LFS(1, F_0_1);
    LFS(0, F_M2);
    FS(1, F(2) - F(1));
    STFS(R(3) + AC_SPEED_X, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x807B8E10: dAwa_c::dtor (vtable 0x80951450 + 0x48) */
static void aw_dtor(GM_CTX) {
    I2_FN(0x807B8E10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x3F4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807B8E44u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 948;
        R(4) = -1;
        BL(0x807B8E50u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x807B8E5Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807B8E68u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807B8E78u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807B8EA0: the m3d::banm_c member's getType (vtable 0x80951528 + 0xC) (by use) */
static void aw_m3d_banm_getType_8ea0(GM_CTX) {
    R(3) = 0;
}

/* 0x807B8EB0: the profile's build (BARNAR_MGR): new daBarnarMgr_c, its constructor inlined (the vtable 0x8095154C) */
static void bnm_build(GM_CTX) {
    I2_FN(0x807B8EB0u);
    R(3) = 936;
    BL(0x807B8EC8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807B8ED8u, hle___ct__13dStageActor_cFv);
        R(3) = BNM_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807B8F00: daBarnarMgr_c::create (vtable 0x8095154C + 0x8) */
static void bnm_create(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = 0;
    gm_set_u32(R(3) + 916, R(4));
    R(4) = rotl32(R(0), 28) & 0x7u;
    R(6) = R(0) & 0xFu;
    R(5) = R(4) + 3;
    gm_set_u32(R(3) + 920, R(6));
    R(4) = rotl32(R(0), 24) & 0xFFu;
    R(0) = rotl32(R(0), 16) & 0xFFu;
    gm_set_u32(R(3) + 924, R(5));
    gm_set_u32(R(3) + 928, R(4));
    gm_set_u32(R(3) + 932, R(0));
    R(3) = 1;
}

/* 0x807B8F40: daBarnarMgr_c::execute (vtable 0x8095154C + 0x20) */
static void bnm_execute(GM_CTX) {
    R(4) = gm_u32(R(3) + 916);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 916, R(0));
    R(3) = 1;
}

/* 0x807B8F60: daBarnarMgr_c::draw (vtable 0x8095154C + 0x2C) */
static void bnm_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x807B8F70: daBarnarMgr_c::deleteReady (vtable 0x8095154C + 0x38) */
static void bnm_deleteReady(GM_CTX) {
    return;
}

/* 0x807B8F80: daBarnarMgr_c::doDelete (vtable 0x8095154C + 0x14) */
static void bnm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807B8F90: (this, .., r6): bnm_b9070 when r6 is 0, else bnm_b8fa0 (by use) */
static void bnm_pick(GM_CTX) {
    if (CMPS(R(6), 0) != 0) {
        hle_fn_2_4B8C0(ctx, base); return;
    }
    hle_fn_2_4B7F0(ctx, base); return;
}

/* 0x807B8FA0: not read further (by use): calls bnm_wrap; fields + 928, + 932 */
static void bnm_b8fa0(GM_CTX) {
    I2_FN(0x807B8FA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x807B8FC8u, hle_fn_2_4B980);
    R(4) = gm_u32(R(29) + 928);
    if (CMPU(R(3), R(4)) < 0) {
        gm_set_u32(R(30) + 0, R(3));
        R(5) = 0;
        R(0) = gm_u32(R(29) + 928);
        R(0) = R(0) - R(3);
        gm_set_u32(R(31) + 0, R(0));
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(5);
        return;
    }
    if (!CR_BIT(ctx, 0)) {
        R(0) = R(4) + 10;
        if (CMPU(R(3), R(0)) < 0) {
            R(0) = R(3) - R(4);
            gm_set_u32(R(30) + 0, R(0));
            R(5) = 1;
            R(4) = gm_u32(R(29) + 928);
            R(0) = R(4) + 10;
            R(0) = R(0) - R(3);
            gm_set_u32(R(31) + 0, R(0));
            NV_R(31, gm_u32(sp + 28));
            R(3) = R(5);
            return;
        }
    }
    R(0) = R(4) + 10;
    R(5) = 2;
    R(0) = R(3) - R(0);
    gm_set_u32(R(30) + 0, R(0));
    R(4) = gm_u32(R(29) + 932);
    R(0) = gm_u32(R(29) + 928);
    R(4) = R(0) + R(4);
    R(0) = R(4) + 10;
    R(0) = R(0) - R(3);
    gm_set_u32(R(31) + 0, R(0));
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(5);
}

/* 0x807B9070: not read further (by use): calls bnm_wrap; fields + 928, + 932 */
static void bnm_b9070(GM_CTX) {
    I2_FN(0x807B9070u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x807B9098u, hle_fn_2_4B980);
    R(4) = gm_u32(R(29) + 928);
    R(0) = gm_u32(R(29) + 932);
    R(5) = R(4) + 10;
    cr_cmp_u(ctx, 0, R(3), R(5));
    R(6) = R(0) + R(5);
    if (CR_BIT(ctx, 0)) {
        gm_set_u32(R(30) + 0, R(3));
        R(5) = 2;
        R(4) = gm_u32(R(29) + 928);
        R(0) = R(4) + 10;
        R(0) = R(0) - R(3);
        gm_set_u32(R(31) + 0, R(0));
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(5);
        return;
    }
    if (!CR_BIT(ctx, 0)) {
        R(4) = R(6) - 10;
        if (CMPU(R(3), R(4)) < 0) {
            R(0) = R(3) - R(5);
            gm_set_u32(R(30) + 0, R(0));
            R(0) = R(4) - R(3);
            R(5) = 0;
            gm_set_u32(R(31) + 0, R(0));
            NV_R(31, gm_u32(sp + 28));
            R(3) = R(5);
            return;
        }
    }
    R(4) = R(6) - 10;
    R(0) = R(6) - R(3);
    R(3) = R(3) - R(4);
    gm_set_u32(R(30) + 0, R(3));
    R(5) = 1;
    gm_set_u32(R(31) + 0, R(0));
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(5);
}

/* 0x807B9130: (this): + 916 modulo (+ 928 + + 932 + 10) (by use) */
static void bnm_wrap(GM_CTX) {
    R(4) = gm_u32(R(3) + 932);
    R(0) = gm_u32(R(3) + 928);
    R(5) = gm_u32(R(3) + 916);
    R(3) = R(0) + R(4);
    R(3) = R(3) + 10;
    R(0) = divwu(R(5), R(3));
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(5) - R(0);
}

/* 0x807B9160: daBarnarMgr_c::dtor (vtable 0x8095154C + 0x48) */
static void bnm_dtor(GM_CTX) {
    I2_FN(0x807B9160u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807B918Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807B919Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807B91C0: the profile's build (AC_BATTLE_GAME): new daBattleGame_c, its constructor inlined (the vtable 0x80951630) */
static void btg_build(GM_CTX) {
    I2_FN(0x807B91C0u);
    R(3) = 992;
    BL(0x807B91D8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807B91E8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = BTG_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807B9210: daBattleGame_c::create (vtable 0x80951630 + 0x8) */
static void btg_create(GM_CTX) {
    I2_FN(0x807B9210u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    BL(0x807B9230u, hle_demoControlAllPlayers__7WLClassFv);
    R(5) = 0x80430000u;
    R(0) = gm_u8(D_80429CF8);
    R(3) = R(31) + 916;
    R(4) = BTG_SID_DEMOSTART_WAIT;
    R(0) = R(0) | 0x9u;
    gm_set_u8(D_80429CF8, (uint8_t)R(0));
    R(0) = gm_u8(R(31) + 910);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(31) + 910, (uint8_t)R(0));
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B9268u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = 0x80430000u;
    R(0) = 1;
    R(4) = gm_u32(ACTORMNG_P);
    R(3) = 1;
    gm_set_u32(R(4) + 60, R(0));
    R(4) = gm_u32(ACTORMNG_P);
    gm_set_u32(R(4) + 56, R(0));
}

/* 0x807B92A0: daBattleGame_c::execute (vtable 0x80951630 + 0x20) */
static void btg_execute(GM_CTX) {
    I2_FN(0x807B92A0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B92BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807B92D0: daBattleGame_c::draw (vtable 0x80951630 + 0x2C) */
static void btg_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x807B92E0: daBattleGame_c::doDelete (vtable 0x80951630 + 0x14) */
static void btg_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807B92F0: an actor searched by profile (fBase_c::search) (by use) */
static void btg_searchActor(GM_CTX) {
    I2_FN(0x807B92F0u);
    R(4) = 0;
    NV_R(31, 1);
    for (;;) {
        R(3) = 410;
        BL(0x807B9318u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        gm_set_u32(R(3) + 1576, R(31));
    }
}

/* 0x807B9340: daBattleGame_c::initializeState_DemoStart_Wait (its StateID's, sinit) */
static void btg_initializeState_DemoStart_Wait(GM_CTX) {
    return;
}

/* 0x807B9350: daBattleGame_c::finalizeState_DemoStart_Wait (its StateID's, sinit) */
static void btg_finalizeState_DemoStart_Wait(GM_CTX) {
    return;
}

/* 0x807B9360: daBattleGame_c::executeState_DemoStart_Wait (its StateID's, sinit) */
static void btg_executeState_DemoStart_Wait(GM_CTX) {
    I2_FN(0x807B9360u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B938Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80430000u;
        R(0) = gm_u8(D_80429CF8);
        R(3) = R(31) + 916;
        R(4) = BTG_SID_DEMOSTART_SOUNDSTARTWAIT;
        R(0) = R(0) | 0x9u;
        gm_set_u8(D_80429CF8, (uint8_t)R(0));
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B93C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B93E0: daBattleGame_c::initializeState_DemoStart_SoundStartWait (its StateID's, sinit) */
static void btg_initializeState_DemoStart_SoundStartWait(GM_CTX) {
    R(4) = 135;
    R(0) = 70;
    gm_set_u32(R(3) + 980, R(4));
    gm_set_u32(R(3) + 984, R(0));
}

/* 0x807B9400: daBattleGame_c::finalizeState_DemoStart_SoundStartWait (its StateID's, sinit) */
static void btg_finalizeState_DemoStart_SoundStartWait(GM_CTX) {
    return;
}

/* 0x807B9410: daBattleGame_c::executeState_DemoStart_SoundStartWait (its StateID's, sinit) */
static void btg_executeState_DemoStart_SoundStartWait(GM_CTX) {
    I2_FN(0x807B9410u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 984);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 984, R(0));
    }
    R(0) = gm_u32(R(3) + 984);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31);
        BL(0x807B944Cu, hle_fn_2_4BB40);
    }
    R(3) = gm_u32(R(31) + 980);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 980, R(0));
    }
    R(0) = gm_u32(R(31) + 980);
    if (CMPS(R(0), 1) == 0) {
        R(3) = 0x80430000u;
        R(4) = 0;
        R(3) = gm_u32(R(3) - 25452);
        BL(0x807B947Cu, hle_disableDemoControl__7WLClassFb);
        R(5) = 0x80430000u;
        R(3) = 0x80430000u;
        R(4) = gm_u8(D_80429CF8);
        R(0) = 0;
        R(3) = gm_u32(R(3) - 25280);
        R(4) = R(4) & 0xF6u;
        CR0(ctx, R(4));
        gm_set_u8(D_80429CF8, (uint8_t)R(4));
        gm_set_u32(R(3) + 60, R(0));
    }
}

/* 0x807B94B0: daBattleGame_c::initializeState_DemoStart_SoundEndWait (its StateID's, sinit) */
static void btg_initializeState_DemoStart_SoundEndWait(GM_CTX) {
    return;
}

/* 0x807B94C0: daBattleGame_c::finalizeState_DemoStart_SoundEndWait (its StateID's, sinit) */
static void btg_finalizeState_DemoStart_SoundEndWait(GM_CTX) {
    return;
}

/* 0x807B94D0: daBattleGame_c::executeState_DemoStart_SoundEndWait (its StateID's, sinit) */
static void btg_executeState_DemoStart_SoundEndWait(GM_CTX) {
    return;
}

/* 0x807B94E0: daBattleGame_c::initializeState_DemoStart_End (its StateID's, sinit) */
static void btg_initializeState_DemoStart_End(GM_CTX) {
    return;
}

/* 0x807B94F0: daBattleGame_c::finalizeState_DemoStart_End (its StateID's, sinit) */
static void btg_finalizeState_DemoStart_End(GM_CTX) {
    return;
}

/* 0x807B9500: daBattleGame_c::executeState_DemoStart_End (its StateID's, sinit) */
static void btg_executeState_DemoStart_End(GM_CTX) {
    return;
}

/* 0x807B9510: daBattleGame_c::dtor (vtable 0x80951630 + 0x48) */
static void btg_dtor(GM_CTX) {
    I2_FN(0x807B9510u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807B953Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807B954Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807B9570: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void btg_sinit(GM_CTX) {
    I2_FN(0x807B9570u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, BTG_PROFILE);
    R(3) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 240));
    R(6) = R(29) + 252;
    R(5) = R(29) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, BTG_BSS_5F28);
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
    BL(0x807B95F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, BTG_DATA_1854);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x807C0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 26448;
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
    BL(0x807B965Cu, __register_global_object_8076D820);
    R(3) = R(29) + 276;
    R(6) = R(29) + 288;
    R(5) = R(29) + 300;
    NV_R(27, gm_u32(R(29) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 424;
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
    BL(0x807B96BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 26448;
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
    BL(0x807B9718u, __register_global_object_8076D820);
    R(3) = R(29) + 312;
    R(6) = R(29) + 324;
    R(5) = R(29) + 336;
    NV_R(27, gm_u32(R(29) + 312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 476;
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
    BL(0x807B9778u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 26448;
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
    BL(0x807B97D4u, __register_global_object_8076D820);
    R(3) = R(29) + 348;
    R(6) = R(29) + 360;
    R(5) = R(29) + 372;
    NV_R(27, gm_u32(R(29) + 348));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 524;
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
    BL(0x807B9834u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 26448;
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
    BL(0x807B9890u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x807B9A30: the profile's build (AC_BATTLE_KINOPIO): new daBattleKinopio_c, its constructor inlined (the vtable 0x809518FC) */
static void btk_build(GM_CTX) {
    I2_FN(0x807B9A30u);
    R(3) = 1184;
    BL(0x807B9A50u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807B9A60u, hle___ct__13dStageActor_cFv);
        R(3) = R(30) + 916;
        R(4) = BTK_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807B9A74u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 944, R(31));
        R(3) = R(30) + 948;
        BL(0x807B9A84u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1012;
        BL(0x807B9A8Cu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1076);
        R(3) = R(29);
        BL(0x807B9A98u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = AW_M3D_BANM_VT_1528;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1132, R(3));
        R(3) = R(30) + 1144;
        gm_set_u32(R(30) + 1136, R(31));
        gm_set_u32(R(30) + 1140, R(31));
        BL(0x807B9AC0u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1132, R(3));
        gm_set_u32(R(30) + 1172, R(31));
    }
    R(3) = R(30);
}

/* 0x807B9AF0: the frame heap, the Toad's model, its texture-pattern and character animations (by use) */
static void btk_createModel(GM_CTX) {
    I2_FN(0x807B9AF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0x10000u;
    R(7) = 32;
    NV_R(29, BTK_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = R(6) - 16384;
    R(6) = 0;
    BL(0x807B9B38u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 36;
    R(3) = R(3) + 4;
    BL(0x807B9B50u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 944, R(3));
    R(3) = R(28) + 944;
    R(4) = R(29) + 48;
    BL(0x807B9B60u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 948;
    R(4) = sp + 28;
    R(5) = R(28) + 916;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x807B9B84u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 948;
    BL(0x807B9B8Cu, fn_80064BC0);
    R(3) = R(28) + 944;
    R(4) = R(29) + 60;
    BL(0x807B9B98u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1132;
    R(4) = sp + 24;
    gm_set_u32(sp + 24, R(31));
    R(5) = sp + 20;
    R(6) = R(28) + 916;
    R(7) = 0;
    R(8) = 1;
    BL(0x807B9BC0u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 36, R(30));
    R(3) = R(28) + 1132;
    R(4) = R(28) + 948;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 4;
    BL(0x807B9BDCu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 948);
    R(3) = R(28) + 948;
    R(4) = R(28) + 1132;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B9BF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 944;
    R(4) = R(29) + 72;
    BL(0x807B9C00u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1012;
    R(4) = sp + 16;
    R(5) = R(28) + 916;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x807B9C24u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1012;
    BL(0x807B9C2Cu, fn_80064BC0);
    R(3) = R(28) + 944;
    R(4) = R(29) + 60;
    BL(0x807B9C38u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1076;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(28) + 916;
    R(7) = 0;
    BL(0x807B9C5Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28) + 1076;
    R(4) = R(28) + 1012;
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x807B9C74u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80930000u;
    R(3) = R(28) + 1012;
    LFS(1, F_1_5C78);
    R(4) = R(28) + 1076;
    BL(0x807B9C88u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 916;
    BL(0x807B9C90u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807B9CB0: the Toad's matrix (position, rotation YXZ) and a node's matrix (getMatrixForNode) (by use) */
static void btk_calcModel(GM_CTX) {
    I2_FN(0x807B9CB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 72;
    LFS(1, R(31) + AC_POS_X);
    LFS(2, R(31) + AC_POS_Y);
    LFS(3, R(31) + AC_POS_Z);
    BL(0x807B9CD8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = sp + 72;
    st16(base, sp + 16, R(0));
    R(4) = sp + 8;
    R(5) = sp + 12;
    R(6) = sp + 16;
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 12, R(0));
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    st16(base, sp + 8, R(0));
    BL(0x807B9D04u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 1012;
    R(4) = sp + 72;
    BL(0x807B9D10u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1012;
    R(4) = 0;
    BL(0x807B9D1Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1012;
    BL(0x807B9D24u, hle_fn_80168400);
    gm_set_u32(sp + 20, R(3));
    R(3) = sp + 20;
    R(4) = BTK_DATA_18DC;
    BL(0x807B9D38u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1012;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 24;
    BL(0x807B9D58u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(31) + 948;
    R(4) = sp + 24;
    BL(0x807B9D64u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 948;
    R(4) = 0;
    BL(0x807B9D70u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x807B9D90: a character animation and texture pattern bound (by use) */
static void btk_setAnim(GM_CTX) {
    I2_FN(0x807B9D90u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80930000u;
    { uint32_t ea_ = R(7) + 23680; R(6) = ld32(base, ea_); R(7) = ea_; }
    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
    R(5) = gm_u32(R(7) + 4);
    NV_R(31, sp + 16);
    NV_R(31, R(31) + R(0));
    R(4) = gm_u32(R(7) + 8);
    R(0) = gm_u32(R(7) + 12);
    gm_set_u32(sp + 16, R(6));
    NV_R(30, R(3));
    R(3) = R(3) + 944;
    gm_set_u32(sp + 20, R(5));
    gm_set_u32(sp + 24, R(4));
    gm_set_u32(sp + 28, R(0));
    R(4) = gm_u32(R(31) + 0);
    BL(0x807B9DE4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1076;
    R(6) = gm_u32(R(31) + 4);
    R(4) = R(30) + 1012;
    R(5) = sp + 12;
    BL(0x807B9DFCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80930000u;
    R(3) = R(30) + 1012;
    LFS(1, F_0_5C90);
    R(4) = R(30) + 1076;
    BL(0x807B9E10u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = gm_u32(R(31) + 0);
    R(3) = R(30) + 944;
    BL(0x807B9E1Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1132;
    R(7) = gm_u32(R(31) + 4);
    R(4) = R(30) + 948;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x807B9E38u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(30) + 948);
    R(3) = R(30) + 948;
    R(4) = R(30) + 1132;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B9E50u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807B9E70: daBattleKinopio_c::create (vtable 0x809518FC + 0x8) */
static void btk_create(GM_CTX) {
    I2_FN(0x807B9E70u);
    R(4) = 0;
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    gm_set_u32(R(3) + 896, R(4));
    R(0) = R(0) | 0x8u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
    BL(0x807B9E94u, hle_fn_2_4C340);
    R(3) = 1;
}

/* 0x807B9EB0: daBattleKinopio_c::execute (vtable 0x809518FC + 0x20) */
static void btk_execute(GM_CTX) {
    I2_FN(0x807B9EB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1012);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1012;
    { ctx->lr = 0x807B9ED8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1132);
    R(3) = R(31) + 1132;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B9EECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1176);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_36 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_36 = 1;
        }
        if (!skip_36) {
            R(3) = R(31);
            BL(0x807B9F48u, hle_fn_2_4C500);
            NV_R(31, gm_u32(sp + 12));
            R(3) = 1;
            return;
        }
    }
    if (!skip_36) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x807B9F10u, hle_fn_2_4C5E0);
        R(0) = 1;
        gm_set_u32(R(31) + 1176, R(0));
        R(3) = R(31);
        BL(0x807B9F48u, hle_fn_2_4C500);
        NV_R(31, gm_u32(sp + 12));
        R(3) = 1;
        return;
    }
    R(3) = R(31) + 1076;
    BL(0x807B9F24u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x807B9F38u, hle_fn_2_4C5E0);
        R(0) = 2;
        gm_set_u32(R(31) + 1176, R(0));
    }
    R(3) = R(31);
    BL(0x807B9F48u, hle_fn_2_4C500);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807B9F60: daBattleKinopio_c::draw (vtable 0x809518FC + 0x2C) */
static void btk_draw(GM_CTX) {
    I2_FN(0x807B9F60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1012);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1012;
    { ctx->lr = 0x807B9F88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 948);
    R(3) = R(31) + 948;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B9F9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807B9FC0: daBattleKinopio_c::doDelete (vtable 0x809518FC + 0x14) */
static void btk_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807B9FD0: daBattleKinopio_c::getLookatPos (vtable 0x809518FC + 0x70) */
static void btk_getLookatPos(GM_CTX) {
    I2_FN(0x807B9FD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + 1012;
    BL(0x807B9FF4u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = BTK_DATA_18DC;
    BL(0x807BA008u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1012;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 64;
    BL(0x807BA028u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(1, F_0_5C90);
    R(3) = sp + 16;
    LFS(2, F_M4);
    FU(3) = FU(1);
    BL(0x807BA044u, PSMTXTrans_801C0BD0);
    R(3) = sp + 64;
    R(4) = sp + 16;
    R(5) = R(3);
    BL(0x807BA054u, PSMTXConcat_801C0540);
    LFS(1, sp + 92);
    LFS(0, sp + 76);
    STFS(R(30) + 0, 0);
    STFS(R(30) + FB_PARAM, 1);
}

/* 0x807BA080: daBattleKinopio_c::dtor (vtable 0x809518FC + 0x48) */
static void btk_dtor(GM_CTX) {
    I2_FN(0x807BA080u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1132;
        BL(0x807BA0B0u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x434u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807BA0C0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1012;
        R(4) = -1;
        BL(0x807BA0CCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 948;
        R(4) = -1;
        BL(0x807BA0D8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x807BA0E4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807BA0F0u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807BA100u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807BA120: the profile's build (AC_BATTLE_ITEM): new daBattleItem_c, its constructor inlined (the vtable 0x80951B70) */
static void bti_build(GM_CTX) {
    I2_FN(0x807BA120u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 1776;
    BL(0x807BA13Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807BA14Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = BTI_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x807BA160u, hle_fn_8016A740);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x807BA170u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1072);
        R(3) = R(27);
        BL(0x807BA17Cu, hle___ct__Q23m3d6fanm_cFv);
        R(4) = AW_M3D_BANM_VT_1528;
        gm_set_u32(R(27) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 1128, R(3));
        R(3) = R(29) + 1140;
        gm_set_u32(R(29) + 1132, R(30));
        gm_set_u32(R(29) + 1136, R(30));
        BL(0x807BA1A4u, hle___ct__12mAllocator_cFv);
        NV_R(27, R(29) + 1172);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1128, R(3));
        R(3) = R(27);
        gm_set_u32(R(29) + 1168, R(30));
        BL(0x807BA1C0u, hle___ct__Q23EGG6EffectFv);
        NV_R(28, R(29) + 1468);
        NV_R(31, LEVEL_EFFECT_VT);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x807BA1F0u, hle___ct__Q23EGG6EffectFv);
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

/* 0x807BA230: daBattleItem_c::create (vtable 0x80951B70 + 0x8) */
static void bti_create(GM_CTX) {
    I2_FN(0x807BA230u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = R(0) & 0xFu;
    R(0) = rotl32(R(0), 28) & 0xFu;
    gm_set_u32(R(3) + 1764, R(4));
    gm_set_u32(R(3) + 1768, R(0));
    BL(0x807BA25Cu, hle_fn_2_4CC40);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = BTI_SID_UPMOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x807BA278u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BA290: daBattleItem_c::execute (vtable 0x80951B70 + 0x20) */
static void bti_execute(GM_CTX) {
    I2_FN(0x807BA290u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BA2ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807BA2C0: daBattleItem_c::draw (vtable 0x80951B70 + 0x2C) */
static void bti_draw(GM_CTX) {
    I2_FN(0x807BA2C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1764);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    cr_cmp_u(ctx, 0, R(0), 0x4u);
    LFS(2, R(3) + AC_POS_X);
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80930000u;
        LFS(0, F_0_5_5C9C);
        STFS(sp + 40, 0);
        STFS(sp + 44, 0);
        STFS(sp + 48, 0);
    } else {
        R(4) = 0x80930000u;
        LFS(0, F_1_5CA0);
        STFS(sp + 40, 0);
        STFS(sp + 44, 0);
        STFS(sp + 48, 0);
    }
    LFS(3, sp + 36);
    R(3) = R(3) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807BA350u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807BA364u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807BA378u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807BA38Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807BA398u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = sp + 40;
    BL(0x807BA3A4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x807BA3B0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BA3C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x807BA3E0: daBattleItem_c::doDelete (vtable 0x80951B70 + 0x14) */
static void bti_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807BA3F0: the item's model, character and texture-pattern animations (by use) */
static void bti_createModel(GM_CTX) {
    I2_FN(0x807BA3F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(30, R(3));
    NV_R(31, BTI_RO_5C98);
    NV_R(27, BTI_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    R(3) = R(3) + 976;
    BL(0x807BA438u, hle_fn_8016A7F0);
    R(0) = gm_u32(R(30) + 1764);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    R(3) = R(27) + 84;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(27) + 244;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(0));
    BL(0x807BA460u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1764);
    R(4) = R(27) + 292;
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x807BA47Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(R(30) + 1764);
    R(5) = R(31) + 12;
    NV_R(28, R(3));
    R(4) = sp + 24;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(sp + 24, R(3));
    R(6) = gm_u32(R(5) + R(0));
    R(3) = R(30) + 1008;
    R(5) = R(30) + 976;
    R(7) = 1;
    R(8) = 0;
    BL(0x807BA4ACu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x807BA4B4u, hle_oneSetupType__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1004;
    R(4) = R(27) + 320;
    BL(0x807BA4C0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(29, R(3));
    R(3) = R(30) + 1072;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(28));
    R(5) = sp + 16;
    R(6) = R(30) + 976;
    R(7) = 0;
    BL(0x807BA4E4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(29));
    R(3) = R(30) + 1072;
    R(4) = R(30) + 1008;
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x807BA4FCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 8);
    R(3) = R(30) + 1008;
    R(4) = R(30) + 1072;
    BL(0x807BA50Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(30) + 1764);
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(0), 0x4u) != 0) {
            R(3) = R(30) + 976;
            BL(0x807BA5C0u, hle_fn_8016A8E0);
            R(11) = sp + 64;
            return;
        }
    }
    R(3) = R(30) + 1004;
    R(4) = R(27) + 328;
    BL(0x807BA52Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(29, R(3));
    R(3) = R(30) + 1128;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(28));
    R(5) = sp + 8;
    R(6) = R(30) + 976;
    R(7) = 0;
    R(8) = 1;
    BL(0x807BA554u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(29));
    R(3) = R(30) + 1128;
    R(4) = R(30) + 1008;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x807BA570u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(30) + 1008);
    R(3) = R(30) + 1008;
    R(4) = R(30) + 1128;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BA588u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1764);
    LFS(1, R(31) + 40);
    if (CMPU(R(0), 0x4u) == 0) {
        LFS(1, R(31) + 44);
    }
    R(3) = R(30) + 1128;
    R(4) = 0;
    BL(0x807BA5A8u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) + 40);
    R(3) = R(30) + 1128;
    R(4) = 0;
    BL(0x807BA5B8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30) + 976;
    BL(0x807BA5C0u, hle_fn_8016A8E0);
    R(11) = sp + 64;
}

/* 0x807BA5E0: not read further (by use): no calls; fields + 172, + 176, + 180, + 1468, + 1764 */
static void bti_ba5e0(GM_CTX) {
    I2_FN(0x807BA5E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(0) = gm_u32(R(3) + 1764);
    if (CMPU(R(0), 0x4u) == 0) {
        R(4) = 0x80930000u;
        LFS(0, F_4_5CC8);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    } else {
        R(4) = 0x80930000u;
        LFS(0, F_8_5CCC);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    }
    { uint32_t ea_ = R(3) + 1172; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = BTI_DATA_1B40;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x807BA66Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(31), 0) == 0) {
        R(12) = gm_u32(R(30) + 1468);
        R(3) = R(30) + 1468;
        R(6) = sp + 8;
        R(12) = gm_u32(R(12) + 160);
        R(4) = BTI_DATA_1B58;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x807BA6A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807BA6C0: daBattleItem_c::initializeState_UpMove (its StateID's, sinit) */
static void bti_initializeState_UpMove(GM_CTX) {
    R(0) = gm_u32(R(3) + 1768);
    R(5) = BTI_RO_5C98;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(5) + 40);
    R(4) = R(5) + 76;
    LFS(1, R(5) + 44);
    LFS(0, R(4) + R(0));
    R(4) = R(5) + 56;
    LFS(5, R(4) + R(0));
    FS(4, F(1) * F(0));
    LFS(3, R(5) + 96);
    LFS(1, R(5) + 100);
    LFS(0, R(5) + 104);
    FS(3, F(3) + F(4));
    STFS(R(3) + AC_SPEED_X, 5);
    STFS(R(3) + AC_SPEED_Y, 3);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_ACCEL_Y, 1);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
    STFS(R(3) + 252, 2);
}

/* 0x807BA720: daBattleItem_c::finalizeState_UpMove (its StateID's, sinit) */
static void bti_finalizeState_UpMove(GM_CTX) {
    return;
}

/* 0x807BA730: daBattleItem_c::executeState_UpMove (its StateID's, sinit) */
static void bti_executeState_UpMove(GM_CTX) {
    I2_FN(0x807BA730u);
    NV_R(31, R(3));
    BL(0x807BA748u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807BA750u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80930000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0_5CC0);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BTI_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807BA784u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BA798u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x807BA7A4u, hle_fn_2_4CE30);
}

/* 0x807BA7C0: daBattleItem_c::initializeState_Wait (its StateID's, sinit) */
static void bti_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x807BA7D0: daBattleItem_c::finalizeState_Wait (its StateID's, sinit) */
static void bti_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807BA7E0: daBattleItem_c::executeState_Wait (its StateID's, sinit) */
static void bti_executeState_Wait(GM_CTX) {
    I2_FN(0x807BA7E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1008);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1008;
    { ctx->lr = 0x807BA808u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 1;
    BL(0x807BA814u, hle_fn_2_4CE30);
}

/* 0x807BA830: daBattleItem_c::dtor (vtable 0x80951B70 + 0x48) */
static void bti_dtor(GM_CTX) {
    I2_FN(0x807BA830u);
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
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x807BA874u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x807BA888u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x494u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x807BA8A4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x807BA8B8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1128;
    R(4) = -1;
    BL(0x807BA8C4u, hle___dt__Q23m3d11anmTexPat_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807BA8D4u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1008;
    R(4) = -1;
    BL(0x807BA8E0u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x807BA8ECu, hle_fn_8016A780);
    R(3) = R(29);
    R(4) = 0;
    BL(0x807BA8F8u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x807BA908u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807BA930: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bti_sinit(GM_CTX) {
    I2_FN(0x807BA930u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, BTI_PROFILE);
    R(3) = R(29) + 640;
    NV_R(27, gm_u32(R(29) + 640));
    R(6) = R(29) + 652;
    R(5) = R(29) + 664;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, BTI_BSS_6028);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 712;
    R(10) = gm_u32(R(29) + 652);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 664);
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
    BL(0x807BA9B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, BTI_DATA_1CF0);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x807C0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 21776;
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
    BL(0x807BAA1Cu, __register_global_object_8076D820);
    R(3) = R(29) + 676;
    R(6) = R(29) + 688;
    R(5) = R(29) + 700;
    NV_R(27, gm_u32(R(29) + 676));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 744;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 688);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 700);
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
    BL(0x807BAA7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 21776;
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
    BL(0x807BAAD8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x807BAC70: the profile's build (BELT_NEEDLE): new daBeltNeedle_c, its constructor inlined (the vtable 0x80951D60) */
static void bn_build(GM_CTX) {
    I2_FN(0x807BAC70u);
    R(3) = 1048;
    BL(0x807BAC8Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807BAC9Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = BN_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807BACB0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x807BACC0u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1040, R(31));
    }
    R(3) = R(30);
}

/* 0x807BACE0: daBeltNeedle_c::create (vtable 0x80951D60 + 0x8) */
static void bn_create(GM_CTX) {
    I2_FN(0x807BACE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, BN_RO_5D08);
    NV_R(29, R(3));
    BL(0x807BAD08u, hle_fn_2_4D670);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(4, R(31) + 44);
    R(3) = R(29);
    LFS(3, R(31) + 48);
    R(4) = sp + 8;
    LFS(2, R(31) + 52);
    LFS(1, F_80);
    LFS(0, F_256);
    STFS(R(29) + AC_SCALE_X, 4);
    STFS(R(29) + AC_SCALE_Y, 4);
    STFS(R(29) + AC_SCALE_Z, 4);
    STFS(R(29) + 800, 3);
    STFS(R(29) + 804, 2);
    STFS(R(29) + 792, 3);
    STFS(R(29) + 796, 3);
    STFS(R(29) + 808, 1);
    STFS(R(29) + 812, 0);
    BL(0x807BAD54u, hle_fn_2_4DA50);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(29);
        BL(0x807BAD68u, hle_Delete__7fBase_cFv);
        R(3) = 0;
    } else {
        R(3) = R(29);
        R(4) = sp + 8;
        BL(0x807BAD7Cu, hle_fn_2_4DD40);
        R(3) = R(29);
        R(4) = sp + 8;
        BL(0x807BAD88u, hle_fn_2_4DDD0);
        R(3) = R(29);
        R(5) = R(30);
        R(4) = sp + 8;
        BL(0x807BAD98u, hle_fn_2_4DF40);
        R(0) = gm_u32(sp + 8);
        R(4) = R(29);
        gm_set_u8(R(29) + 840, (uint8_t)R(0));
        R(3) = R(29) + 328;
        LFS(0, R(31) + 56);
        R(5) = R(31) + 8;
        R(0) = gm_u32(sp + 12);
        gm_set_u32(R(29) + 1024, R(0));
        STFS(R(29) + AC_POS_Z, 0);
        BL(0x807BADC0u, hle_ActivePhysics_InitWithStruct);
        R(3) = R(29) + 328;
        BL(0x807BADC8u, hle_ActivePhysics_AddToList);
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BN_SID_MOVEATTACH;
        ctx->ctr = R(12);
        { ctx->lr = 0x807BADE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x807BAE10: (empty; no StateID or vtable here refers to it) (by use) */
static void bn_noop_bae10(GM_CTX) {
    return;
}

/* 0x807BAE20: the frame heap and the needle's model (by use) */
static void bn_createModel(GM_CTX) {
    I2_FN(0x807BAE20u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, BN_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807BAE5Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x807BAE74u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 44;
    BL(0x807BAE84u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807BAEA4u, hle_fn_8016A3A0);
    R(3) = R(30) + 1008;
    BL(0x807BAEACu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x807BAEB4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807BAED0: daBeltNeedle_c::execute (vtable 0x80951D60 + 0x20) */
static void bn_execute(GM_CTX) {
    I2_FN(0x807BAED0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807BAEF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807BAF00u, hle_fn_2_4D8F0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x807BAF0Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BAF30: daBeltNeedle_c::draw (vtable 0x80951D60 + 0x2C) */
static void bn_draw(GM_CTX) {
    I2_FN(0x807BAF30u);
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
    BL(0x807BAF84u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807BAF98u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807BAFACu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807BAFC0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807BAFD4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807BAFE0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807BAFECu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x807BAFF8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BB00Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x807BB030: daBeltNeedle_c::deleteReady (vtable 0x80951D60 + 0x38) */
static void bn_deleteReady(GM_CTX) {
    return;
}

/* 0x807BB040: daBeltNeedle_c::doDelete (vtable 0x80951D60 + 0x14) */
static void bn_doDelete(GM_CTX) {
    I2_FN(0x807BB040u);
    gptr sp = gm_frame_sp;
    R(4) = D_8076F3D0;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1040);
    BL(0x807BB064u, __destroy_new_array_802DCB10);
    BL(0x807BB068u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 996);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1008);
        R(3) = R(31) + 1008;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807BB088u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BB0A0: an offset from the angle (CosFIdx / SinFIdx) (by use) */
static void bn_calcOffset(GM_CTX) {
    I2_FN(0x807BB0A0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 10;
    NV_R(31, BN_RO_5D08);
    NV_R(30, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 60);
    FS(1, F(0) * F(1));
    BL(0x807BB0E4u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = sp + 8;
    st16(base, sp + 8, R(0));
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 60);
    FS(1, F(0) * F(1));
    BL(0x807BB104u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(4, R(31) + 48);
    LFS(0, R(31) + 52);
    FS(3, F(4) * F(31));
    STFS(sp + 20, 0);
    FS(2, F(0) * F(1));
    FS(1, F(4) * F(1));
    STFS(sp + 16, 4);
    FS(0, F(0) * F(31));
    FS(2, F(3) - F(2));
    FS(0, F(1) + F(0));
    STFS(R(30) + 356, 2);
    STFS(R(30) + 360, 0);
}

/* 0x807BB160: a sound at the actor's position (dAudio::cvtSndObjctPos, startSound) (by use) */
static void bn_playSound(GM_CTX) {
    I2_FN(0x807BB160u);
    gptr sp = gm_frame_sp;
    R(6) = gm_u32(R(4) + 4);
    R(5) = gm_u32(R(3) + FB_PARAM);
    R(3) = gm_u8(R(6) + 908);
    R(0) = R(3) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(12) = gm_u32(R(6) + 96);
        R(4) = R(5);
        R(3) = R(6);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x807BB1A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(4) + 45);
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(5) + 172;
        BL(0x807BB1CCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 614;
        R(6) = 0;
        BL(0x807BB1E0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
}

/* 0x807BB200: probably the belt under the needle checked (dBc_c::getUnitKind, bn_checkUnit) (by use) */
static void bn_checkBelt(GM_CTX) {
    I2_FN(0x807BB200u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80990000u;
    R(0) = gm_u8(BN_BSS_60E8);
    NV_R(30, R(3));
    NV_R(31, R(4));
    NV_R(29, BN_RO_5D08);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80990000u;
        LFS(2, R(29) + 48);
        R(3) = R(4) + 24816;
        LFS(1, R(29) + 80);
        LFS(0, R(29) + 84);
        R(0) = 1;
        STFS(BN_BSS_60F0, 2);
        STFS(R(3) + 4, 1);
        STFS(R(3) + 8, 2);
        STFS(R(3) + 12, 0);
        STFS(R(3) + 16, 1);
        STFS(R(3) + 20, 2);
        STFS(R(3) + 24, 0);
        STFS(R(3) + 28, 2);
        gm_set_u8(R(5) + 24808, (uint8_t)R(0));
    }
    NV_R(27, 0);
    NV_R(28, BN_BSS_60F0);
    for (;;) {
        LFS(3, R(30) + AC_POS_X);
        LFS(2, R(28) + 0);
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(28) + 4);
        FS(31, F(3) + F(2));
        R(3) = gm_u8(R(30) + 911);
        FS(30, F(1) + F(0));
        FU(1) = FU(31);
        FU(2) = FU(30);
        BL(0x807BB2B4u, hle_getUnitKind__5dBc_cFffUc);
        R(4) = rotl32(R(3), 16) & 0xFFu;
        R(0) = R(4) - 4;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(6) = rotl32(R(3), 1) & 0x4u;
            R(5) = R(29) + 64;
            R(5) = gm_u32(R(5) + R(6));
            R(0) = rotl32(R(3), 2) & 0x4u;
            R(4) = R(29) + 72;
            gm_set_u32(R(31) + 0, R(5));
            R(0) = gm_u32(R(4) + R(0));
            R(3) = R(30);
            gm_set_u32(R(31) + 4, R(0));
            R(4) = R(31) + 8;
            R(5) = R(31) + 16;
            R(6) = sp + 8;
            STFS(sp + 8, 31);
            STFS(sp + 12, 30);
            BL(0x807BB300u, hle_fn_2_4DBA0);
            R(3) = R(27);
        } else {
            NV_R(27, R(27) + 1);
            NV_R(28, R(28) + 8);
            if (CMPU(R(27), 0x4u) < 0) { GM_LOOP(); continue; }
            R(3) = -1;
        }
        R(11) = sp + 48;
        return;
    }
}

/* 0x807BB350: probably a unit of background read (dBc_c::getUnitKind) (by use) */
static void bn_checkUnit(GM_CTX) {
    I2_FN(0x807BB350u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    LFS(29, R(6) + 0);
    NV_R(31, BN_RO_5D08);
    LFS(30, R(6) + 4);
    LFS(31, R(31) + 88);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    for (;;) {
        FS(29, F(29) - F(31));
        R(3) = gm_u8(R(27) + 911);
        FU(2) = FU(30);
        FU(1) = FU(29);
        BL(0x807BB3B4u, hle_getUnitKind__5dBc_cFffUc);
        R(0) = rotl32(R(3), 16) & 0xFFu;
        if (CMPU(R(0), 0x4u) == 0) { GM_LOOP(); continue; }
        if (CMPU(R(0), 0x5u) == 0) {
            GM_LOOP(); continue;
        }
        LFS(31, R(31) + 88);
        R(0) = 0x43300000u;
        LFS(1, R(31) + 92);
        FS(3, F(31) + F(29));
        gm_set_u32(sp + 24, R(0));
        FS(0, F(30) * F(1));
        { uint32_t ea_ = (R(31) + 104); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 32, R(0));
        FS(1, F(3) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        LFS(30, R(30) + 0);
        LFS(29, R(30) + 4);
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(0) = gm_u32(sp + 20);
        R(3) = gm_u32(sp + 12);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(1, F(1) - F(2));
        FS(0, F(31) * F(0));
        FS(1, F(31) * F(1));
        STFS(R(28) + 4, 0);
        STFS(R(28) + 0, 1);
        for (;;) {
            FS(30, F(30) + F(31));
            R(3) = gm_u8(R(27) + 911);
            FU(2) = FU(29);
            FU(1) = FU(30);
            BL(0x807BB454u, hle_getUnitKind__5dBc_cFffUc);
            R(0) = rotl32(R(3), 16) & 0xFFu;
            if (CMPU(R(0), 0x4u) == 0) { GM_LOOP(); continue; }
            if (CMPU(R(0), 0x5u) == 0) {
                GM_LOOP(); continue;
            }
            LFS(0, R(31) + 92);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 24, R(0));
            FS(2, F(30) * F(0));
            { uint32_t ea_ = (R(31) + 104); FU(3) = ld64(base, ea_); }
            LFS(1, R(31) + 88);
            LFS(0, R(31) + 96);
            FU(2) = fctiw_bits(F(2), 1);
            { uint32_t ea_ = sp + 32; st64(base, ea_, FU(2)); }
            R(0) = gm_u32(sp + 36);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
            FS(2, F(2) - F(3));
            FS(1, F(1) * F(2));
            STFS(R(29) + 0, 1);
            LFS(1, R(28) + 4);
            FS(0, F(1) - F(0));
            STFS(R(29) + 4, 0);
            { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
            { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
            { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
            { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
            { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
            { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
            R(11) = sp + 64;
            return;
        }
        break;
    }
}

/* 0x807BB4F0: not read further (by use): no calls */
static void bn_bb4f0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions, which
                                    leave r1 alone: gm_prologue.c has no entry size for it, so GM_FN(0x807BB4F0) made
                                    none and the locals at sp + 8 .. landed in the caller's frame) */
    gptr sp = gm_frame_sp;
    LFS(3, R(4) + 16);
    LFS(2, R(4) + 8);
    R(5) = BN_RO_5D08;
    LFS(1, R(4) + 20);
    LFS(0, R(4) + 12);
    FS(2, F(3) - F(2));
    R(0) = gm_u32(R(4) + 4);
    FS(0, F(1) - F(0));
    FU(1) = FU(2) & ~0x8000000000000000ull;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(3, R(5) + R(0));
    FU(2) = FU(0) & ~0x8000000000000000ull;
    F(0) = frsp(F(1));
    F(2) = frsp(F(2));
    FS(1, F(0) / F(3));
    FS(0, F(2) / F(3));
    FU(1) = fctiw_bits(F(1), 1);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(5) = gm_u32(sp + 12);
    R(4) = gm_u32(sp + 20);
    R(0) = R(5) - 1;
    gm_set_u32(R(3) + 1028, R(0));
    R(4) = R(4) - 1;
    R(0) = R(0) + R(4);
    gm_set_u32(R(3) + 1032, R(4));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    gm_set_u32(R(3) + 1036, R(0));
}

/* 0x807BB580: an array allocated (new[], __construct_new_array) (by use) */
static void bn_allocArray(GM_CTX) {
    I2_FN(0x807BB580u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    NV_R(29, gm_u32(R(3) + 1036));
    R(3) = rotl32(R(29), 3) & 0xFFFFFFF8u;
    R(3) = R(3) + 16;
    BL(0x807BB5B0u, __nwa__FUl_802B9250);
    R(7) = R(29);
    R(6) = 8;
    R(4) = FN_BN_NOOP_BAE10;
    R(5) = D_8076F3D0;
    BL(0x807BB5CCu, __construct_new_array_802DC7E0);
    R(0) = gm_u32(R(31) + 4);
    R(4) = 0x80930000u;
    gm_set_u32(R(30) + 1040, R(3));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = BN_RO_5D08;
    LFS(3, R(5) + R(0));
    R(5) = 0;
    LFS(2, F_0_5D38);
    for (;;) {
        R(0) = gm_u32(R(30) + 1028);
        if (CMPS(R(5), R(0)) >= 0) break;
        GM_LOOP();
        LFS(0, R(31) + 8);
        R(5) = R(5) + 1;
        LFS(1, R(31) + 12);
        FS(0, F(0) + F(2));
        FS(2, F(2) + F(3));
        STFS(R(3) + 0, 0);
        STFS(R(3) + 4, 1);
        R(3) = R(3) + 8;
    }
    R(4) = 0x80930000u;
    R(5) = 0;
    LFS(2, F_0_5D38);
    for (;;) {
        R(0) = gm_u32(R(30) + 1032);
        if (CMPS(R(5), R(0)) >= 0) break;
        GM_LOOP();
        LFS(0, R(31) + 12);
        R(5) = R(5) + 1;
        LFS(1, R(31) + 16);
        FS(0, F(0) - F(2));
        STFS(R(3) + 0, 1);
        FS(2, F(2) + F(3));
        STFS(R(3) + 4, 0);
        R(3) = R(3) + 8;
    }
    R(4) = 0x80930000u;
    R(5) = 0;
    LFS(2, F_0_5D38);
    for (;;) {
        R(0) = gm_u32(R(30) + 1028);
        if (CMPS(R(5), R(0)) >= 0) break;
        GM_LOOP();
        LFS(0, R(31) + 16);
        R(5) = R(5) + 1;
        LFS(1, R(31) + 20);
        FS(0, F(0) - F(2));
        FS(2, F(2) + F(3));
        STFS(R(3) + 0, 0);
        STFS(R(3) + 4, 1);
        R(3) = R(3) + 8;
    }
    R(4) = 0x80930000u;
    R(5) = 0;
    LFS(2, F_0_5D38);
    for (;;) {
        R(0) = gm_u32(R(30) + 1032);
        if (CMPS(R(5), R(0)) >= 0) break;
        GM_LOOP();
        LFS(0, R(31) + 20);
        R(5) = R(5) + 1;
        LFS(1, R(31) + 8);
        FS(0, F(0) + F(2));
        STFS(R(3) + 0, 1);
        FS(2, F(2) + F(3));
        STFS(R(3) + 4, 0);
        R(3) = R(3) + 8;
    }
}

/* 0x807BB6F0: not read further (by use): no calls; fields + 172, + 176, + 1028, + 1032 */
static void bn_bb6f0(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions, which
                                    leave r1 alone: gm_prologue.c has no entry size for it, so GM_FN(0x807BB6F0) made
                                    none and the locals at sp + 8 .. landed in the caller's frame) */
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = BN_RO_5D08;
    LFS(2, R(6) + R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 2) == 0) {
            LFS(1, R(3) + 176);
            LFS(0, R(4) + 12);
            R(0) = gm_u32(R(3) + 1028);
            FS(0, F(1) - F(0));
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            FS(0, F(0) / F(2));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 12);
            R(0) = R(0) + R(4);
            gm_set_u32(R(3) + 1020, R(0));
            return;
        }
        if (CMPS(R(5), 1) == 0) {
            LFS(0, R(4) + 16);
            LFS(1, R(3) + 172);
            R(4) = gm_u32(R(3) + 1028);
            FS(0, F(1) - F(0));
            R(0) = gm_u32(R(3) + 1032);
            R(0) = R(4) + R(0);
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            FS(0, F(0) / F(2));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 12);
            R(0) = R(0) + R(4);
            gm_set_u32(R(3) + 1020, R(0));
            return;
        }
        if (CMPS(R(5), 3) == 0) {
            LFS(0, R(4) + 20);
            LFS(1, R(3) + 176);
            R(4) = gm_u32(R(3) + 1028);
            FS(0, F(1) - F(0));
            R(0) = gm_u32(R(3) + 1032);
            R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
            R(0) = R(4) + R(0);
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            FS(0, F(0) / F(2));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 12);
            R(0) = R(0) + R(4);
            gm_set_u32(R(3) + 1020, R(0));
            return;
        }
        return;
    }
    LFS(1, R(3) + 172);
    LFS(0, R(4) + 8);
    FS(0, F(1) - F(0));
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(0) = frsp(F(0));
    FS(0, F(0) / F(2));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(3) + 1020, R(0));
}

/* 0x807BB810: (this, i): i brought into 0 .. + 1036 (by one wrap either way) (by use) */
static void bn_wrapIndex(GM_CTX) {
    R(0) = gm_u32(R(3) + 1036);
    if (CMPS(R(4), R(0)) >= 0) {
        R(4) = R(4) - R(0);
        R(3) = R(4);
        return;
    }
    if (CMPS(R(4), 0) < 0) {
        R(4) = R(4) + R(0);
    }
    R(3) = R(4);
}

/* 0x807BB840: daBeltNeedle_c::initializeState_MoveAttach (its StateID's, sinit) */
static void bn_initializeState_MoveAttach(GM_CTX) {
    hle_fn_2_4E0B0(ctx, base); return;
}

/* 0x807BB850: daBeltNeedle_c::finalizeState_MoveAttach (its StateID's, sinit) */
static void bn_finalizeState_MoveAttach(GM_CTX) {
    return;
}

/* 0x807BB860: daBeltNeedle_c::executeState_MoveAttach (its StateID's, sinit) */
static void bn_executeState_MoveAttach(GM_CTX) {
    I2_FN(0x807BB860u);
    gptr sp = gm_frame_sp;
    R(4) = BN_RO_5D78;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(5) = gm_u32(R(3) + 1020);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(4) + R(0));
    R(4) = R(5) + R(0);
    BL(0x807BB89Cu, hle_fn_2_4E060);
    gm_set_u32(R(31) + 1020, R(3));
    R(5) = gm_u32(R(31) + 1040);
    R(4) = rotl32(R(3), 3) & 0xFFFFFFF8u;
    R(0) = gm_u32(R(31) + 1024);
    R(6) = R(3);
    LFS(0, R(5) + R(4));
    R(4) = R(5) + R(4);
    STFS(R(31) + AC_POS_X, 0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    NV_R(29, BN_RO_5D80);
    R(3) = R(31);
    LFS(0, R(4) + 4);
    R(0) = gm_u32(R(29) + R(0));
    STFS(R(31) + AC_POS_Y, 0);
    R(4) = R(6) + R(0);
    BL(0x807BB8E0u, hle_fn_2_4E060);
    R(4) = gm_u32(R(31) + 1024);
    NV_R(30, R(3));
    R(0) = gm_u32(R(31) + 1020);
    R(3) = R(31);
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(29) + R(4));
    R(4) = R(0) - R(4);
    BL(0x807BB900u, hle_fn_2_4E060);
    R(5) = gm_u32(R(31) + 1040);
    R(0) = rotl32(R(3), 3) & 0xFFFFFFF8u;
    R(4) = rotl32(R(30), 3) & 0xFFFFFFF8u;
    R(3) = R(5) + R(4);
    LFS(4, R(5) + R(0));
    R(4) = R(5) + R(0);
    LFS(0, R(3) + 4);
    LFS(3, R(4) + 4);
    LFS(2, R(3) + 0);
    FS(1, F(0) - F(3));
    STFS(sp + 24, 2);
    FS(2, F(2) - F(4));
    STFS(sp + 28, 0);
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    BL(0x807BB948u, hle_fn_801611C0);
    st16(base, (R(31) + AC_ANGLE_Z), R(3));
}

/* 0x807BB970: daBeltNeedle_c::dtor (vtable 0x80951D60 + 0x48) */
static void bn_dtor(GM_CTX) {
    I2_FN(0x807BB970u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1008;
        BL(0x807BB9A0u, hle_fn_8016A340);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x807BB9ACu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807BB9B8u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807BB9C8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807BB9F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bn_sinit(GM_CTX) {
    I2_FN(0x807BB9F0u);
    gptr sp = gm_frame_sp;
    R(7) = BN_PROFILE;
    R(3) = R(7) + 280;
    R(6) = R(7) + 292;
    R(5) = R(7) + 304;
    R(4) = R(7) + 316;
    NV_R(29, 0x80990000u);
    NV_R(30, gm_u32(R(7) + 280));
    R(10) = gm_u32(R(7) + 292);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 24760;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 304);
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
    BL(0x807BBA74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 24760;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, BN_DATA_1E88);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_807BBB00;
    R(9) = gm_u32(sp + 24);
    R(5) = BN_BSS_60A8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 24760, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807BBAE0u, __register_global_object_8076D820);
}

/* 0x807BBC80: the profile's build (BG_CENTER): new daBgCenter_c, its constructor inlined (the vtable 0x80951ECC) */
static void bc_build(GM_CTX) {
    I2_FN(0x807BBC80u);
    R(3) = 920;
    BL(0x807BBC98u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807BBCA8u, hle___ct__13dStageActor_cFv);
        R(3) = BC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807BBCD0: daBgCenter_c::create (vtable 0x80951ECC + 0x8) */
static void bc_create(GM_CTX) {
    I2_FN(0x807BBCD0u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(6) = R(3);
    R(4) = gm_u32(R(4) - 24120);
    R(5) = gm_u32(R(5) - 24936);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(4) = R(5) + R(0);
    R(0) = gm_u32(R(4) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
    }
    NV_R(31, gm_u8(R(3) + 841));
    R(3) = R(4);
    R(4) = R(6) + 172;
    BL(0x807BBD24u, hle_fn_8008E770);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(0), R(31)) == 0) {
        R(3) = 1;
    } else {
        R(3) = 2;
    }
}

/* 0x807BBD50: daBgCenter_c::dtor (vtable 0x80951ECC + 0x48) */
static void bc_dtor(GM_CTX) {
    I2_FN(0x807BBD50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807BBD7Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807BBD8Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807BBDB0: the profile's build (BGM_INTERLOCKING_DUMMY_BLOCK): new daBgmInterlockingDummyBlock_c, its constructor inlined (the vtable 0x80952010) */
static void ib_build(GM_CTX) {
    I2_FN(0x807BBDB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 1552;
    BL(0x807BBDCCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807BBDDCu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = IB_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x807BBDF0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x807BBE00u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1412);
        R(3) = R(27);
        BL(0x807BBE0Cu, hle___ct__Q23m3d6fanm_cFv);
        NV_R(28, R(29) + 1468);
        NV_R(31, AW_M3D_BANM_VT_1528);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        BL(0x807BBE24u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(28) + 0, R(31));
        gm_set_u32(R(29) + 1524, R(30));
        gm_set_u32(R(29) + 1528, R(30));
        gm_set_u32(R(29) + 1540, R(30));
        gm_set_u32(R(29) + 1544, R(30));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x807BBE60: the scale set to 1.5 (rodata), the angle cleared (by use) */
static void ib_initScaleAngle(GM_CTX) {
    R(4) = 0x80930000u;
    R(0) = 0;
    LFS(0, F_1_5D94);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
}

/* 0x807BBE90: daBgmInterlockingDummyBlock_c::create (vtable 0x80952010 + 0x8) */
static void ib_create(GM_CTX) {
    I2_FN(0x807BBE90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x807BBEA8u, hle_fn_2_4E750);
    R(3) = R(31);
    BL(0x807BBEB0u, hle_fn_2_4E6B0);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BBEC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807BBECCu, hle_fn_2_4EA30);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = IB_SID_WAITREADY;
    ctx->ctr = R(12);
    { ctx->lr = 0x807BBEE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BBF00: the frame heap, the block's model and character animation (by use) */
static void ib_createModel(GM_CTX) {
    I2_FN(0x807BBF00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, IB_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807BBF44u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 40;
    R(3) = R(3) + 4;
    BL(0x807BBF5Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(29) + 40;
    BL(0x807BBF6Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 8;
    R(5) = R(28) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807BBF90u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x807BBF98u, hle_sub_80064BD0);
    R(0) = gm_u32(R(28) + FB_PARAM);
    R(3) = R(28) + 1344;
    R(4) = R(29) + 56;
    R(0) = R(0) & 0xFFu;
    gm_set_u32(R(28) + 1536, R(0));
    BL(0x807BBFB0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1528, R(3));
    R(4) = sp + 32;
    R(5) = sp + 28;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 28, R(3));
    R(3) = R(28) + 1468;
    R(7) = 0;
    gm_set_u32(sp + 32, R(30));
    BL(0x807BBFD4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(R(28) + 1536);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_37 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 3) != 0) skip_37 = 1;
    }
    if (!skip_37) {
        R(0) = gm_u32(R(28) + 1528);
        R(3) = R(28) + 1468;
        gm_set_u32(sp + 24, R(0));
        R(4) = R(28) + 1348;
        R(5) = sp + 24;
        R(6) = 1;
        BL(0x807BC004u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        NV_R(31, 0x80930000u);
        R(3) = R(28) + 1348;
        LFS(1, F_0_5D98);
        R(4) = R(28) + 1468;
        BL(0x807BC018u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 23960);
        R(3) = R(28) + 1468;
        BL(0x807BC024u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) + 23960);
        R(3) = R(28) + 1468;
        BL(0x807BC030u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
    R(3) = R(28) + 1344;
    R(4) = R(29) + 72;
    BL(0x807BC03Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1524, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(28) + 1412;
    R(7) = 0;
    gm_set_u32(sp + 20, R(30));
    BL(0x807BC060u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(R(28) + 1536);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 2) != 0) {
            R(3) = R(28) + 1316;
            BL(0x807BC0C4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
            return;
        }
    }
    R(0) = gm_u32(R(28) + 1524);
    R(3) = R(28) + 1412;
    gm_set_u32(sp + 12, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x807BC090u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80930000u);
    R(3) = R(28) + 1348;
    LFS(1, F_0_5D98);
    R(4) = R(28) + 1412;
    BL(0x807BC0A4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 23960);
    R(3) = R(28) + 1412;
    BL(0x807BC0B0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 23960);
    R(3) = R(28) + 1412;
    BL(0x807BC0BCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(28) + 1316;
    BL(0x807BC0C4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807BC0F0: daBgmInterlockingDummyBlock_c::execute (vtable 0x80952010 + 0x20) */
static void ib_execute(GM_CTX) {
    I2_FN(0x807BC0F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807BC118u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BC12Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807BC134u, hle_fn_2_4EA30);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BC150: daBgmInterlockingDummyBlock_c::finalUpdate (vtable 0x80952010 + 0x5C) */
static void ib_finalUpdate(GM_CTX) {
    return;
}

/* 0x807BC160: daBgmInterlockingDummyBlock_c::doDelete (vtable 0x80952010 + 0x14) */
static void ib_doDelete(GM_CTX) {
    I2_FN(0x807BC160u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x807BC178u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1412);
        R(3) = R(31) + 1412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807BC198u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1468);
        R(3) = R(31) + 1468;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807BC1ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807BC1C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BC1E0: the block's matrix (position, rotations, scale; calcWorld) (by use) */
static void ib_calcModel(GM_CTX) {
    I2_FN(0x807BC1E0u);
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
    BL(0x807BC234u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807BC248u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807BC25Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807BC270u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807BC284u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x807BC290u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807BC29Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x807BC2A8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x807BC2C0: daBgmInterlockingDummyBlock_c::draw (vtable 0x80952010 + 0x2C) */
static void ib_draw(GM_CTX) {
    I2_FN(0x807BC2C0u);
    R(4) = 0x80930000u;
    R(0) = gm_u8(IB_RO_5D90);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807BC2ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x807BC300: probably the animation's frame and rate read for the music beat (by use) */
static void ib_animFrame(GM_CTX) {
    I2_FN(0x807BC300u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1536);
    if (CMPS(R(0), 2) == 0) {
        NV_R(31, 0x80990000u);
        R(4) = gm_u32(IB_BSS_6310);
        if (CMPS(R(4), 0) == 0) {
            return;
        }
        R(0) = gm_u8(R(4) + 1012);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 1468;
            BL(0x807BC348u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            R(4) = gm_u32(R(31) + 25360);
            R(3) = R(30) + 1468;
            STFS(R(4) + 996, 1);
            BL(0x807BC358u, hle_getUpdateRate__Q23m3d6banm_cFv);
            R(3) = gm_u32(R(31) + 25360);
            STFS(R(3) + 1004, 1);
            return;
        }
        R(3) = R(3) + 1412;
        BL(0x807BC36Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(4) = gm_u32(R(31) + 25360);
        R(3) = R(30) + 1412;
        STFS(R(4) + 996, 1);
        BL(0x807BC37Cu, hle_getUpdateRate__Q23m3d6banm_cFv);
        R(3) = gm_u32(R(31) + 25360);
        STFS(R(3) + 1004, 1);
        return;
    }
    if (CMPS(R(0), 3) == 0) {
        NV_R(31, 0x80990000u);
        R(4) = gm_u32(IB_BSS_6310);
        R(0) = gm_u8(R(4) + 1013);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 1468;
            BL(0x807BC3ACu, hle_getCurrentFrame__Q23m3d6banm_cFv);
            R(4) = gm_u32(R(31) + 25360);
            R(3) = R(30) + 1468;
            STFS(R(4) + 1000, 1);
            BL(0x807BC3BCu, hle_getUpdateRate__Q23m3d6banm_cFv);
            R(3) = gm_u32(R(31) + 25360);
            STFS(R(3) + 1008, 1);
        } else {
            R(3) = R(3) + 1412;
            BL(0x807BC3D0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            R(4) = gm_u32(R(31) + 25360);
            R(3) = R(30) + 1412;
            STFS(R(4) + 1000, 1);
            BL(0x807BC3E0u, hle_getUpdateRate__Q23m3d6banm_cFv);
            R(3) = gm_u32(R(31) + 25360);
            STFS(R(3) + 1008, 1);
        }
    }
}

/* 0x807BC400: daBgmInterlockingDummyBlock_c::initializeState_WaitForLeader (its StateID's, sinit) */
static void ib_initializeState_WaitForLeader(GM_CTX) {
    I2_FN(0x807BC400u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1536);
    if (CMPS(R(0), 2) != 0) {
        if (CMPS(R(0), 3) == 0) {
            R(0) = gm_u32(R(3) + 1528);
            R(4) = R(3) + 1348;
            gm_set_u32(sp + 8, R(0));
            R(5) = sp + 8;
            R(6) = 1;
            R(3) = R(3) + 1468;
            BL(0x807BC4BCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            NV_R(31, 0x80930000u);
            R(3) = R(30) + 1348;
            LFS(1, F_0_5D98);
            R(4) = R(30) + 1468;
            BL(0x807BC4D0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 23960);
            R(3) = R(30) + 1468;
            BL(0x807BC4DCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(31) + 23960);
            R(3) = R(30) + 1468;
            STFS(R(30) + 1532, 1);
            BL(0x807BC4ECu, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = 0x80990000u;
            R(4) = gm_u32(IB_BSS_6310);
            if (CMPS(R(4), 0) != 0) {
                R(3) = gm_u8(R(4) + 1013);
                R(0) = 1;
                gm_set_u8(R(4) + 1015, (uint8_t)R(3));
                gm_set_u8(R(4) + 1013, (uint8_t)R(0));
            }
            R(3) = R(30);
            BL(0x807BC514u, hle_fn_2_4EB50);
            return;
        }
        R(3) = R(30);
        BL(0x807BC514u, hle_fn_2_4EB50);
        return;
    }
    R(0) = gm_u32(R(3) + 1524);
    R(4) = R(3) + 1348;
    gm_set_u32(sp + 12, R(0));
    R(5) = sp + 12;
    R(6) = 1;
    R(3) = R(3) + 1412;
    BL(0x807BC44Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80930000u);
    R(3) = R(30) + 1348;
    LFS(1, F_0_5D98);
    R(4) = R(30) + 1412;
    BL(0x807BC460u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 23960);
    R(3) = R(30) + 1412;
    BL(0x807BC46Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(31) + 23960);
    R(3) = R(30) + 1412;
    STFS(R(30) + 1532, 1);
    BL(0x807BC47Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = 0x80990000u;
    R(4) = gm_u32(IB_BSS_6310);
    if (CMPS(R(4), 0) == 0) {
        R(3) = R(30);
        BL(0x807BC514u, hle_fn_2_4EB50);
        return;
    }
    R(3) = gm_u8(R(4) + 1012);
    R(0) = 0;
    gm_set_u8(R(4) + 1014, (uint8_t)R(3));
    gm_set_u8(R(4) + 1012, (uint8_t)R(0));
    R(3) = R(30);
    BL(0x807BC514u, hle_fn_2_4EB50);
}

/* 0x807BC530: daBgmInterlockingDummyBlock_c::finalizeState_WaitForLeader (its StateID's, sinit) */
static void ib_finalizeState_WaitForLeader(GM_CTX) {
    return;
}

/* 0x807BC540: daBgmInterlockingDummyBlock_c::executeState_WaitForLeader (its StateID's, sinit) */
static void ib_executeState_WaitForLeader(GM_CTX) {
    I2_FN(0x807BC540u);
    NV_R(30, R(3));
    BL(0x807BC564u, hle_fn_2_4EB50);
    R(0) = gm_u32(R(30) + 1536);
    if (CMPS(R(0), 2) == 0) {
        NV_R(31, 0x80990000u);
        R(3) = gm_u32(IB_BSS_6310);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(0) = gm_u8(R(3) + 988);
        if (CMPS(R(0), 0) == 0) {
            return;
        }
        LFS(31, R(30) + 1452);
        BL(0x807BC594u, hle_fn_2_50490);
        R(4) = 0x80930000u;
        R(3) = R(30) + 1412;
        LFS(0, F_1_5D94);
        FS(0, F(31) - F(0));
        FS(1, F(0) / F(1));
        STFS(R(30) + 1532, 1);
        BL(0x807BC5B0u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = R(30);
        BL(0x807BC5B8u, hle_fn_2_4EB50);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = IB_SID_MOVERIGHTLEADER;
        ctx->ctr = R(12);
        { ctx->lr = 0x807BC5D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x807BC5DCu, hle_fn_2_4EB50);
        R(3) = gm_u32(R(31) + 25360);
        R(0) = 1;
        gm_set_u8(R(3) + 1016, (uint8_t)R(0));
        return;
    }
    if (CMPS(R(0), 3) == 0) {
        NV_R(31, 0x80990000u);
        R(3) = gm_u32(IB_BSS_6310);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(3) + 988);
            if (CMPS(R(0), 0) != 0) {
                LFS(31, R(30) + 1508);
                BL(0x807BC618u, hle_fn_2_50490);
                R(4) = 0x80930000u;
                R(3) = R(30) + 1468;
                LFS(0, F_1_5D94);
                FS(0, F(31) - F(0));
                FS(1, F(0) / F(1));
                STFS(R(30) + 1532, 1);
                BL(0x807BC634u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(3) = R(30);
                BL(0x807BC63Cu, hle_fn_2_4EB50);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = IB_SID_MOVELEFTLEADER;
                ctx->ctr = R(12);
                { ctx->lr = 0x807BC658u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(30);
                BL(0x807BC660u, hle_fn_2_4EB50);
                R(3) = gm_u32(R(31) + 25360);
                R(0) = 1;
                gm_set_u8(R(3) + 1017, (uint8_t)R(0));
            }
        }
    }
}

/* 0x807BC690: daBgmInterlockingDummyBlock_c::initializeState_WaitReady (its StateID's, sinit) */
static void ib_initializeState_WaitReady(GM_CTX) {
    return;
}

/* 0x807BC6A0: daBgmInterlockingDummyBlock_c::finalizeState_WaitReady (its StateID's, sinit) */
static void ib_finalizeState_WaitReady(GM_CTX) {
    return;
}

/* 0x807BC6B0: daBgmInterlockingDummyBlock_c::executeState_WaitReady (its StateID's, sinit) */
static void ib_executeState_WaitReady(GM_CTX) {
    R(4) = 0x80990000u;
    R(0) = gm_u32(IB_BSS_6310);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = gm_u32(R(3) + 1536);
    R(0) = R(4) - 2;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = IB_SID_WAITFORLEADER;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    R(12) = gm_u32(R(3) + 96);
    R(4) = IB_SID_WAITFORNORMAL;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BC700: (empty; no StateID or vtable here refers to it) (by use) */
static void ib_noop_bc700(GM_CTX) {
    return;
}

/* 0x807BC710: daBgmInterlockingDummyBlock_c::initializeState_WaitForNormal (its StateID's, sinit) */
static void ib_initializeState_WaitForNormal(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x807BC720: daBgmInterlockingDummyBlock_c::finalizeState_WaitForNormal (its StateID's, sinit) */
static void ib_finalizeState_WaitForNormal(GM_CTX) {
    return;
}

/* 0x807BC730: daBgmInterlockingDummyBlock_c::executeState_WaitForNormal (its StateID's, sinit) */
static void ib_executeState_WaitForNormal(GM_CTX) {
    I2_FN(0x807BC730u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80990000u;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 864);
    NV_R(31, gm_u32(IB_BSS_6310));
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u32(R(3) + 1536);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u8(R(31) + 1012);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(3) + 1468;
                    BL(0x807BC9A4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                    return;
                }
                R(3) = R(3) + 1412;
                BL(0x807BC9B0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                return;
            }
            if (CMPS(R(0), 1) == 0) {
                R(0) = gm_u8(R(31) + 1013);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(3) + 1468;
                    BL(0x807BC9D0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                } else {
                    R(3) = R(3) + 1412;
                    BL(0x807BC9DCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
                }
            }
            return;
        }
        return;
    }
    if (CMPS(R(31), 0) == 0) {
        return;
    }
    R(0) = gm_u8(R(31) + 1016);
    R(4) = 0;
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 1017);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) == 0) {
        return;
    }
    R(0) = gm_u32(R(3) + 1536);
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(31), 0) == 0) {
            return;
        }
        R(0) = gm_u8(R(31) + 1012);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(3) + 1528);
            R(4) = R(3) + 1348;
            gm_set_u32(sp + 20, R(0));
            R(5) = sp + 20;
            R(6) = 1;
            R(3) = R(3) + 1468;
            BL(0x807BC7D4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            R(4) = 0x80930000u;
            R(3) = R(30) + 1348;
            LFS(1, F_0_5D98);
            R(4) = R(30) + 1468;
            BL(0x807BC7E8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 996);
            R(3) = R(30) + 1468;
            BL(0x807BC7F4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(31) + 1004);
            R(3) = R(30) + 1468;
            STFS(R(30) + 1532, 1);
            BL(0x807BC804u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = IB_SID_MOVELEFTNORMAL;
            ctx->ctr = R(12);
            { ctx->lr = 0x807BC820u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(0) = gm_u32(R(3) + 1524);
        R(4) = R(3) + 1348;
        gm_set_u32(sp + 16, R(0));
        R(5) = sp + 16;
        R(6) = 1;
        R(3) = R(3) + 1412;
        BL(0x807BC840u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80930000u;
        R(3) = R(30) + 1348;
        LFS(1, F_0_5D98);
        R(4) = R(30) + 1412;
        BL(0x807BC854u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 996);
        R(3) = R(30) + 1412;
        BL(0x807BC860u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        LFS(1, R(31) + 1004);
        R(3) = R(30) + 1412;
        STFS(R(30) + 1532, 1);
        BL(0x807BC870u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = IB_SID_MOVERIGHTNORMAL;
        ctx->ctr = R(12);
        { ctx->lr = 0x807BC88Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(0), 1) != 0) {
        return;
    }
    if (CMPS(R(31), 0) == 0) {
        return;
    }
    R(0) = gm_u8(R(31) + 1013);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 1528);
        R(4) = R(3) + 1348;
        gm_set_u32(sp + 12, R(0));
        R(5) = sp + 12;
        R(6) = 1;
        R(3) = R(3) + 1468;
        BL(0x807BC8C8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80930000u;
        R(3) = R(30) + 1348;
        LFS(1, F_0_5D98);
        R(4) = R(30) + 1468;
        BL(0x807BC8DCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 1000);
        R(3) = R(30) + 1468;
        BL(0x807BC8E8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        LFS(1, R(31) + 1008);
        R(3) = R(30) + 1468;
        STFS(R(30) + 1532, 1);
        BL(0x807BC8F8u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = IB_SID_MOVELEFTNORMAL;
        ctx->ctr = R(12);
        { ctx->lr = 0x807BC914u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u32(R(3) + 1524);
    R(4) = R(3) + 1348;
    gm_set_u32(sp + 8, R(0));
    R(5) = sp + 8;
    R(6) = 1;
    R(3) = R(3) + 1412;
    BL(0x807BC934u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80930000u;
    R(3) = R(30) + 1348;
    LFS(1, F_0_5D98);
    R(4) = R(30) + 1412;
    BL(0x807BC948u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 1000);
    R(3) = R(30) + 1412;
    BL(0x807BC954u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(31) + 1008);
    R(3) = R(30) + 1412;
    STFS(R(30) + 1532, 1);
    BL(0x807BC964u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = IB_SID_MOVERIGHTNORMAL;
    ctx->ctr = R(12);
    { ctx->lr = 0x807BC980u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807BCA00: daBgmInterlockingDummyBlock_c::initializeState_MoveRightLeader (its StateID's, sinit) */
static void ib_initializeState_MoveRightLeader(GM_CTX) {
    return;
}

/* 0x807BCA10: daBgmInterlockingDummyBlock_c::finalizeState_MoveRightLeader (its StateID's, sinit) */
static void ib_finalizeState_MoveRightLeader(GM_CTX) {
    return;
}

/* 0x807BCA20: daBgmInterlockingDummyBlock_c::executeState_MoveRightLeader (its StateID's, sinit) */
static void ib_executeState_MoveRightLeader(GM_CTX) {
    I2_FN(0x807BCA20u);
    gptr sp = gm_frame_sp;
    NV_R(30, IB_RO_5D90);
    NV_R(29, R(3));
    BL(0x807BCA50u, hle_fn_2_4EB50);
    NV_R(31, 0x80990000u);
    R(3) = gm_u32(IB_BSS_6310);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = gm_u8(R(3) + 988);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    LFS(31, R(29) + 1452);
    R(3) = R(29) + 1412;
    BL(0x807BCA78u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(2, R(30) + 4);
    LFS(0, R(30) + 12);
    FS(2, F(31) - F(2));
    FS(0, F(2) - F(0));
    if (!wm_fge(GM_PASS, 1, 0)) {
        return;
    }
    R(0) = gm_u32(R(29) + 1528);
    R(3) = R(29) + 1468;
    gm_set_u32(sp + 8, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x807BCAB0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 8);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1468;
    BL(0x807BCAC0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(31, R(29) + 1508);
    R(3) = gm_u32(R(31) + 25360);
    BL(0x807BCACCu, hle_fn_2_50490);
    LFS(0, R(30) + 4);
    R(3) = R(29) + 1468;
    FS(0, F(31) - F(0));
    FS(1, F(0) / F(1));
    STFS(R(29) + 1532, 1);
    BL(0x807BCAE4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(30) + 8);
    R(3) = R(29) + 1468;
    BL(0x807BCAF0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = gm_u32(R(31) + 25360);
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(29) + 1536);
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u8(R(4) + 1012);
            R(0) = 1;
            gm_set_u8(R(4) + 1014, (uint8_t)R(3));
            gm_set_u8(R(4) + 1012, (uint8_t)R(0));
        } else {
            if (CMPS(R(0), 3) == 0) {
                R(3) = gm_u8(R(4) + 1013);
                R(0) = 1;
                gm_set_u8(R(4) + 1015, (uint8_t)R(3));
                gm_set_u8(R(4) + 1013, (uint8_t)R(0));
            }
        }
    }
    R(3) = R(29);
    BL(0x807BCB3Cu, hle_fn_2_4EB50);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = IB_SID_MOVELEFTLEADER;
    ctx->ctr = R(12);
    { ctx->lr = 0x807BCB58u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807BCB80: daBgmInterlockingDummyBlock_c::initializeState_MoveRightNormal (its StateID's, sinit) */
static void ib_initializeState_MoveRightNormal(GM_CTX) {
    return;
}

/* 0x807BCB90: daBgmInterlockingDummyBlock_c::finalizeState_MoveRightNormal (its StateID's, sinit) */
static void ib_finalizeState_MoveRightNormal(GM_CTX) {
    return;
}

/* 0x807BCBA0: daBgmInterlockingDummyBlock_c::executeState_MoveRightNormal (its StateID's, sinit) */
static void ib_executeState_MoveRightNormal(GM_CTX) {
    I2_FN(0x807BCBA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80990000u;
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1536);
    NV_R(30, gm_u32(IB_BSS_6310));
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(30), 0) == 0) {
            return;
        }
        R(0) = gm_u8(R(30) + 1014);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u8(R(30) + 1012);
        if (CMPS(R(0), 0) == 0) {
            return;
        }
        R(0) = gm_u32(R(3) + 1528);
        R(4) = R(3) + 1348;
        gm_set_u32(sp + 12, R(0));
        R(5) = sp + 12;
        R(6) = 1;
        R(3) = R(3) + 1468;
        BL(0x807BCC0Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(30) + 1004);
        R(3) = R(29) + 1468;
        STFS(R(29) + 1532, 1);
        BL(0x807BCC1Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        NV_R(31, 0x80930000u);
        R(3) = R(29) + 1468;
        LFS(1, F_0_5D98);
        BL(0x807BCC2Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        LFS(1, R(31) + 23960);
        R(3) = R(29) + 1348;
        R(4) = R(29) + 1468;
        BL(0x807BCC3Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = IB_SID_MOVELEFTNORMAL;
        ctx->ctr = R(12);
        { ctx->lr = 0x807BCC58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        if (CMPS(R(30), 0) != 0) {
            R(0) = gm_u8(R(30) + 1015);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u8(R(30) + 1013);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u32(R(3) + 1528);
                    R(4) = R(3) + 1348;
                    gm_set_u32(sp + 8, R(0));
                    R(5) = sp + 8;
                    R(6) = 1;
                    R(3) = R(3) + 1468;
                    BL(0x807BCCA0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                    NV_R(31, 0x80930000u);
                    R(3) = R(29) + 1348;
                    LFS(1, F_0_5D98);
                    R(4) = R(29) + 1468;
                    BL(0x807BCCB4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                    LFS(1, R(30) + 1008);
                    R(3) = R(29) + 1468;
                    STFS(R(29) + 1532, 1);
                    BL(0x807BCCC4u, hle_setUpdateRate__Q23m3d6banm_cFf);
                    LFS(1, R(31) + 23960);
                    R(3) = R(29) + 1468;
                    BL(0x807BCCD0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = IB_SID_MOVELEFTNORMAL;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807BCCECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x807BCD10: daBgmInterlockingDummyBlock_c::initializeState_MoveLeftLeader (its StateID's, sinit) */
static void ib_initializeState_MoveLeftLeader(GM_CTX) {
    return;
}

/* 0x807BCD20: daBgmInterlockingDummyBlock_c::finalizeState_MoveLeftLeader (its StateID's, sinit) */
static void ib_finalizeState_MoveLeftLeader(GM_CTX) {
    return;
}

/* 0x807BCD30: daBgmInterlockingDummyBlock_c::executeState_MoveLeftLeader (its StateID's, sinit) */
static void ib_executeState_MoveLeftLeader(GM_CTX) {
    I2_FN(0x807BCD30u);
    gptr sp = gm_frame_sp;
    NV_R(30, IB_RO_5D90);
    NV_R(29, R(3));
    BL(0x807BCD60u, hle_fn_2_4EB50);
    NV_R(31, 0x80990000u);
    R(3) = gm_u32(IB_BSS_6310);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = gm_u8(R(3) + 988);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    LFS(31, R(29) + 1508);
    R(3) = R(29) + 1468;
    BL(0x807BCD88u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(2, R(30) + 4);
    LFS(0, R(30) + 12);
    FS(2, F(31) - F(2));
    FS(0, F(2) - F(0));
    if (!wm_fge(GM_PASS, 1, 0)) {
        return;
    }
    R(0) = gm_u32(R(29) + 1524);
    R(3) = R(29) + 1412;
    gm_set_u32(sp + 8, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x807BCDC0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 8);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1412;
    BL(0x807BCDD0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(31, R(29) + 1452);
    R(3) = gm_u32(R(31) + 25360);
    BL(0x807BCDDCu, hle_fn_2_50490);
    LFS(0, R(30) + 4);
    R(3) = R(29) + 1412;
    FS(0, F(31) - F(0));
    FS(1, F(0) / F(1));
    STFS(R(29) + 1532, 1);
    BL(0x807BCDF4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(30) + 8);
    R(3) = R(29) + 1412;
    BL(0x807BCE00u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = gm_u32(R(31) + 25360);
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(29) + 1536);
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u8(R(4) + 1012);
            R(0) = 0;
            gm_set_u8(R(4) + 1014, (uint8_t)R(3));
            gm_set_u8(R(4) + 1012, (uint8_t)R(0));
        } else {
            if (CMPS(R(0), 3) == 0) {
                R(3) = gm_u8(R(4) + 1013);
                R(0) = 0;
                gm_set_u8(R(4) + 1015, (uint8_t)R(3));
                gm_set_u8(R(4) + 1013, (uint8_t)R(0));
            }
        }
    }
    R(3) = R(29);
    BL(0x807BCE4Cu, hle_fn_2_4EB50);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = IB_SID_MOVERIGHTLEADER;
    ctx->ctr = R(12);
    { ctx->lr = 0x807BCE68u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807BCE90: daBgmInterlockingDummyBlock_c::initializeState_MoveLeftNormal (its StateID's, sinit) */
static void ib_initializeState_MoveLeftNormal(GM_CTX) {
    return;
}

/* 0x807BCEA0: daBgmInterlockingDummyBlock_c::finalizeState_MoveLeftNormal (its StateID's, sinit) */
static void ib_finalizeState_MoveLeftNormal(GM_CTX) {
    return;
}

/* 0x807BCEB0: daBgmInterlockingDummyBlock_c::executeState_MoveLeftNormal (its StateID's, sinit) */
static void ib_executeState_MoveLeftNormal(GM_CTX) {
    I2_FN(0x807BCEB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80990000u;
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1536);
    NV_R(30, gm_u32(IB_BSS_6310));
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(30), 0) == 0) {
            return;
        }
        R(0) = gm_u8(R(30) + 1014);
        if (CMPS(R(0), 0) == 0) {
            return;
        }
        R(0) = gm_u8(R(30) + 1012);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u32(R(3) + 1524);
        R(4) = R(3) + 1348;
        gm_set_u32(sp + 12, R(0));
        R(5) = sp + 12;
        R(6) = 1;
        R(3) = R(3) + 1412;
        BL(0x807BCF1Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(30) + 1004);
        R(3) = R(29) + 1412;
        STFS(R(29) + 1532, 1);
        BL(0x807BCF2Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        NV_R(31, 0x80930000u);
        R(3) = R(29) + 1412;
        LFS(1, F_0_5D98);
        BL(0x807BCF3Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        LFS(1, R(31) + 23960);
        R(3) = R(29) + 1348;
        R(4) = R(29) + 1412;
        BL(0x807BCF4Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = IB_SID_MOVERIGHTNORMAL;
        ctx->ctr = R(12);
        { ctx->lr = 0x807BCF68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        if (CMPS(R(30), 0) != 0) {
            R(0) = gm_u8(R(30) + 1015);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(30) + 1013);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = gm_u32(R(3) + 1524);
                    R(4) = R(3) + 1348;
                    gm_set_u32(sp + 8, R(0));
                    R(5) = sp + 8;
                    R(6) = 1;
                    R(3) = R(3) + 1412;
                    BL(0x807BCFB0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                    NV_R(31, 0x80930000u);
                    R(3) = R(29) + 1348;
                    LFS(1, F_0_5D98);
                    R(4) = R(29) + 1412;
                    BL(0x807BCFC4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                    LFS(1, R(30) + 1008);
                    R(3) = R(29) + 1412;
                    STFS(R(29) + 1532, 1);
                    BL(0x807BCFD4u, hle_setUpdateRate__Q23m3d6banm_cFf);
                    LFS(1, R(31) + 23960);
                    R(3) = R(29) + 1412;
                    BL(0x807BCFE0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = IB_SID_MOVERIGHTNORMAL;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807BCFFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x807BD020: a node's matrix (GetResNode, getMatrixForNode) (by use) */
static void ib_nodeMatrix(GM_CTX) {
    I2_FN(0x807BD020u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + 1348;
    BL(0x807BD044u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = IB_DATA_1FF8;
    BL(0x807BD058u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1348;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 16;
    BL(0x807BD078u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(30);
    R(3) = sp + 16;
    BL(0x807BD084u, hle_fn_8016F130);
}

/* 0x807BD0A0: daBgmInterlockingDummyBlock_c::dtor (vtable 0x80952010 + 0x48) */
static void ib_dtor(GM_CTX) {
    I2_FN(0x807BD0A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x5BCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807BD0D4u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807BD0E4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x807BD0F0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x807BD0FCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807BD108u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807BD118u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807BD140: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ib_sinit(GM_CTX) {
    I2_FN(0x807BD140u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, IB_PROFILE);
    R(3) = R(29) + 776;
    NV_R(27, gm_u32(R(29) + 776));
    R(6) = R(29) + 788;
    R(5) = R(29) + 800;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, IB_BSS_6110);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1028;
    R(10) = gm_u32(R(29) + 788);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 800);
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
    BL(0x807BD1C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, IB_DATA_2528);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x807C0000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) - 10576;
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
    BL(0x807BD22Cu, __register_global_object_8076D820);
    R(3) = R(29) + 812;
    R(6) = R(29) + 824;
    R(5) = R(29) + 836;
    NV_R(27, gm_u32(R(29) + 812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1084;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 836);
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
    BL(0x807BD28Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 10576;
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
    BL(0x807BD2E8u, __register_global_object_8076D820);
    R(3) = R(29) + 848;
    R(6) = R(29) + 860;
    R(5) = R(29) + 872;
    NV_R(27, gm_u32(R(29) + 848));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1140;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 860);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 872);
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
    BL(0x807BD348u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 10576;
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
    BL(0x807BD3A4u, __register_global_object_8076D820);
    R(3) = R(29) + 884;
    R(6) = R(29) + 896;
    R(5) = R(29) + 908;
    NV_R(27, gm_u32(R(29) + 884));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1196;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 896);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 908);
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
    BL(0x807BD404u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 10576;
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
    BL(0x807BD460u, __register_global_object_8076D820);
    R(3) = R(29) + 920;
    R(6) = R(29) + 932;
    R(5) = R(29) + 944;
    NV_R(27, gm_u32(R(29) + 920));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1252;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 932);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 944);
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
    BL(0x807BD4C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 10576;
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
    BL(0x807BD51Cu, __register_global_object_8076D820);
    R(3) = R(29) + 956;
    R(6) = R(29) + 968;
    R(5) = R(29) + 980;
    NV_R(27, gm_u32(R(29) + 956));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1308;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 968);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 980);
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
    BL(0x807BD57Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 10576;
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
    BL(0x807BD5D8u, __register_global_object_8076D820);
    R(3) = R(29) + 992;
    R(6) = R(29) + 1004;
    R(5) = R(29) + 1016;
    NV_R(27, gm_u32(R(29) + 992));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1364;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1004);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1016);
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
    BL(0x807BD638u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 10576;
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
    BL(0x807BD694u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x807BD830: the profile's build (BGM_INTERLOCKING_DUMMY_BLOCK_MGR): new daBgmInterlockingDummyBlockMgr_c, its constructor inlined (the vtable 0x8095256C) */
static void ibm_build(GM_CTX) {
    I2_FN(0x807BD830u);
    R(3) = 1024;
    BL(0x807BD844u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807BD850u, hle_fn_2_500B0);
    }
}

/* 0x807BD860: daBgmInterlockingDummyBlockMgr_c::daBgmInterlockingDummyBlockMgr_c (by use: the build's constructor, the vtable 0x8095256C) */
static void ibm_ctor(GM_CTX) {
    I2_FN(0x807BD860u);
    NV_R(31, R(3));
    BL(0x807BD878u, hle___ct__13dStageActor_cFv);
    R(3) = IBM_VTABLE;
    R(10) = IBM_STATE_MGR_VT_2670;
    R(9) = STATE_ID_CHK_VT;
    R(8) = IBM_STATE_FCT_VT;
    R(7) = IBM_STATE_VT;
    R(0) = 0;
    gm_set_u32(R(31) + FB_VTABLE, R(3));
    R(5) = R(31) + 924;
    R(4) = R(31) + 920;
    R(3) = R(31) + IBM_STATE_MGR;
    gm_set_u32(R(31) + IBM_STATE, R(10));
    R(6) = IBM_SID_WAIT;
    gm_set_u32(R(31) + 920, R(9));
    gm_set_u32(R(31) + 924, R(8));
    gm_set_u32(R(31) + 928, R(7));
    gm_set_u32(R(31) + 932, R(31));
    gm_set_u32(R(31) + 936, R(0));
    BL(0x807BD8D8u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(4) = 0x80990000u;
    R(3) = IBM_STATE_MGR_VT_2640;
    gm_set_u32(R(31) + IBM_STATE, R(3));
    R(3) = R(31);
    gm_set_u32(IBM_BSS_6310, R(31));
}

/* 0x807BD910: dStateMgr_c<daBgmInterlockingDummyBlockMgr_c>'s destructor (this, flags; vtable 0x80952640) (by use) */
static void ibm_stateMgr_dtor_d910(GM_CTX) {
    I2_FN(0x807BD910u);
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
            BL(0x807BD948u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807BD958u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807BD980: dStateMgr_c<daBgmInterlockingDummyBlockMgr_c>'s destructor (this, flags; vtable 0x80952670) (by use) */
static void ibm_stateMgr_dtor_d980(GM_CTX) {
    I2_FN(0x807BD980u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807BD9B4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807BD9C4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807BD9E0: sFStateFct_c<daBgmInterlockingDummyBlockMgr_c>'s destructor (this, flags; vtable 0x809526A0) (by use) */
static void ibm_stateFct_dtor(GM_CTX) {
    I2_FN(0x807BD9E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807BDA08u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807BDA20: sFState_c<daBgmInterlockingDummyBlockMgr_c>'s destructor (this, flags; vtable 0x809526B8) (by use) */
static void ibm_state_dtor(GM_CTX) {
    I2_FN(0x807BDA20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807BDA48u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807BDA60: daBgmInterlockingDummyBlockMgr_c::create (vtable 0x8095256C + 0x8) */
static void ibm_create(GM_CTX) {
    I2_FN(0x807BDA60u);
    R(5) = 2;
    R(7) = 0;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = 376;
    R(4) = R(31);
    R(6) = R(31) + AC_POS_X;
    BL(0x807BDA90u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    R(4) = R(31);
    R(6) = R(31) + AC_POS_X;
    R(3) = 376;
    R(5) = 3;
    R(7) = 0;
    R(8) = 0;
    BL(0x807BDAACu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    R(4) = 0x80930000u;
    R(3) = 0x80930000u;
    LFS(1, F_0_5DA0);
    R(0) = 0;
    LFS(0, F_119);
    R(3) = 1;
    gm_set_u32(R(31) + 992, R(3));
    R(3) = 1;
    STFS(R(31) + 996, 1);
    STFS(R(31) + 1000, 0);
    STFS(R(31) + 1004, 1);
    STFS(R(31) + 1008, 1);
    gm_set_u8(R(31) + 1012, (uint8_t)R(0));
    gm_set_u8(R(31) + 1013, (uint8_t)R(0));
    gm_set_u8(R(31) + 1014, (uint8_t)R(0));
    gm_set_u8(R(31) + 1015, (uint8_t)R(0));
    gm_set_u8(R(31) + 1016, (uint8_t)R(0));
    gm_set_u8(R(31) + 1017, (uint8_t)R(0));
}

/* 0x807BDB10: daBgmInterlockingDummyBlockMgr_c::execute (vtable 0x8095256C + 0x20) */
static void ibm_execute(GM_CTX) {
    I2_FN(0x807BDB10u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 988, (uint8_t)R(0));
    BL(0x807BDB30u, fn_8006A1C0);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 992);
        if (CMPS(R(3), 0) > 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 992, R(0));
        }
        R(0) = gm_u32(R(31) + 992);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(31) + 984);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 984, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 984);
    if (CMPS(R(0), 1) == 0) {
        R(3) = 1;
        R(0) = 0;
        gm_set_u8(R(31) + 988, (uint8_t)R(3));
        gm_set_u32(R(31) + 984, R(0));
    }
    R(3) = R(31);
    R(4) = 2;
    BL(0x807BDB8Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BDBB0: daBgmInterlockingDummyBlockMgr_c::draw (vtable 0x8095256C + 0x2C) */
static void ibm_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x807BDBC0: daBgmInterlockingDummyBlockMgr_c::doDelete (vtable 0x8095256C + 0x14) */
static void ibm_doDelete(GM_CTX) {
    I2_FN(0x807BDBC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80990000u);
    R(0) = gm_u32(IBM_BSS_6310);
    if (CMPS(R(0), 0) != 0) {
        BL(0x807BDBE4u, hle_Delete__7fBase_cFv);
        R(0) = 0;
        gm_set_u32(R(31) + 25360, R(0));
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BDC10: daBgmInterlockingDummyBlockMgr_c::initializeState_Wait (its StateID's, sinit) */
static void ibm_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x807BDC20: daBgmInterlockingDummyBlockMgr_c::executeState_Wait (its StateID's, sinit) */
static void ibm_executeState_Wait(GM_CTX) {
    return;
}

/* 0x807BDC30: daBgmInterlockingDummyBlockMgr_c::finalizeState_Wait (its StateID's, sinit) */
static void ibm_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807BDC40: not read further (by use): calls __CARDGetFontEncode */
static void ibm_bdc40(GM_CTX) {
    I2_FN(0x807BDC40u);
    gptr sp = gm_frame_sp;
    BL(0x807BDC50u, __CARDGetFontEncode_8006A230);
    BL(0x807BDC54u, __CARDGetFontEncode_8006A230);
    R(4) = R(3) & 0xFFFFu;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    R(3) = 0x80930000u;
    { uint32_t ea_ = (R(3) + 23984); FU(2) = ld64(base, ea_); }
    R(3) = 0x80930000u;
    gm_set_u32(sp + 12, R(4));
    LFS(0, F_3600);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(1, F(0) / F(1));
}

/* 0x807BDC90: daBgmInterlockingDummyBlockMgr_c::dtor (vtable 0x8095256C + 0x48) */
static void ibm_dtor(GM_CTX) {
    I2_FN(0x807BDC90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x394u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807BDCD0u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x807BDCDCu, hle___dt__13dStageActor_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807BDCECu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807BDD10: its dStateMgr_c (+ 24): the virtual + 16 (a forwarder; the class's second vtable) (by use) */
static void ibm_mgrVcall16(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDD20: its dStateMgr_c (+ 24): the virtual + 24 (a forwarder; the class's second vtable) (by use) */
static void ibm_mgrVcall24(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDD30: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void ibm_stateFct_build(GM_CTX) {
    I2_FN(0x807BDD30u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BDD60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807BDD90: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void ibm_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807BDDA0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void ibm_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDDC0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void ibm_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDDE0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void ibm_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDE00: its dStateMgr_c (+ 24): the virtual + 12 (a forwarder; the class's second vtable) (by use) */
static void ibm_mgrVcall12(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDE10: its dStateMgr_c (+ 24): the virtual + 20 (a forwarder; the class's second vtable) (by use) */
static void ibm_mgrVcall20(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDE20: its dStateMgr_c (+ 24): the virtual + 28 (a forwarder; the class's second vtable) (by use) */
static void ibm_mgrVcall28(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDE30: its dStateMgr_c (+ 24): the virtual + 32 (a forwarder; the class's second vtable) (by use) */
static void ibm_mgrVcall32(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDE40: its dStateMgr_c (+ 24): the virtual + 36 (a forwarder; the class's second vtable) (by use) */
static void ibm_mgrVcall36(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDE50: its dStateMgr_c (+ 24): the virtual + 40 (a forwarder; the class's second vtable) (by use) */
static void ibm_mgrVcall40(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDE60: its dStateMgr_c (+ 24): the virtual + 44 (a forwarder; the class's second vtable) (by use) */
static void ibm_mgrVcall44(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807BDF00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ibm_sinit(GM_CTX) {
    I2_FN(0x807BDF00u);
    gptr sp = gm_frame_sp;
    R(7) = IBM_PROFILE;
    R(3) = R(7) + 496;
    R(6) = R(7) + 508;
    R(5) = R(7) + 520;
    R(4) = R(7) + 532;
    NV_R(29, 0x80990000u);
    NV_R(30, gm_u32(R(7) + 496));
    R(10) = gm_u32(R(7) + 508);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 25312;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 520);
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
    BL(0x807BDF84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 25312;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, IBM_DATA_27A4);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_807BE010;
    R(9) = gm_u32(sp + 24);
    R(5) = IBM_BSS_62D0;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 25312, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807BDFF0u, __register_global_object_8076D820);
}

/* 0x807BE100: the profile's build (AC_BIGSHELL): new daBigShell_c, its constructor inlined (the vtable 0x80952850) */
static void bsh_build(GM_CTX) {
    I2_FN(0x807BE100u);
    R(3) = 1504;
    BL(0x807BE118u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807BE128u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 980;
        R(4) = BSH_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807BE13Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1008, R(0));
        R(3) = R(31) + 1012;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 5;
        BL(0x807BE164u, __construct_array_802DC9A0);
        R(3) = R(31) + 1332;
        BL(0x807BE16Cu, fn_800DB6F0);
    }
    R(3) = R(31);
}

/* 0x807BE190: a BasicCollider member destroyed (this, flags) (by use) */
static void bsh_colliderDtor(GM_CTX) {
    I2_FN(0x807BE190u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807BE1BCu, __dt__13BasicColliderFv_800DAE00);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807BE1CCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807BE1F0: daBigShell_c::create (vtable 0x80952850 + 0x8) */
static void bsh_create(GM_CTX) {
    I2_FN(0x807BE1F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, BSH_RO_5DB8);
    NV_R(30, R(3));
    LFS(3, R(31) + 24);
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(5, R(3) + AC_POS_X);
    LFS(4, R(3) + AC_POS_Y);
    R(0) = R(0) & 0xFu;
    LFS(2, R(31) + 28);
    LFS(1, R(31) + 32);
    LFS(0, R(31) + 36);
    gm_set_u32(R(3) + 1500, R(0));
    STFS(R(3) + 1448, 5);
    STFS(R(3) + 1452, 4);
    STFS(R(3) + 1468, 5);
    STFS(R(3) + 1472, 4);
    STFS(R(3) + 1488, 5);
    STFS(R(3) + 1492, 4);
    STFS(R(3) + 1496, 3);
    STFS(R(3) + 1456, 2);
    STFS(R(3) + 1476, 1);
    STFS(R(3) + AC_POS_Z, 0);
    BL(0x807BE260u, hle_fn_2_50D40);
    LFS(0, R(31) + 40);
    R(5) = 0;
    R(0) = -16384;
    st16(base, (R(30) + AC_ANGLE_X), R(5));
    R(3) = R(30) + 916;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    R(4) = BSH_SID_WAIT;
    st16(base, (R(30) + AC_ANGLE_Z), R(5));
    st16(base, (R(30) + 1460), R(5));
    st16(base, (R(30) + 1462), R(0));
    st16(base, (R(30) + 1464), R(5));
    st16(base, (R(30) + 1480), R(5));
    st16(base, (R(30) + 1482), R(0));
    st16(base, (R(30) + 1484), R(5));
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BE2B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BE2E0: daBigShell_c::execute (vtable 0x80952850 + 0x20) */
static void bsh_execute(GM_CTX) {
    I2_FN(0x807BE2E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807BE308u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x807BE314u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BE330: daBigShell_c::draw (vtable 0x80952850 + 0x2C) */
static void bsh_draw(GM_CTX) {
    I2_FN(0x807BE330u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + AC_POS_X;
    R(5) = R(3) + AC_ANGLE_X;
    R(6) = 0;
    NV_R(31, R(3));
    BL(0x807BE354u, hle_fn_2_50C20);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    R(5) = R(31) + AC_ANGLE_X;
    R(6) = 3;
    BL(0x807BE368u, hle_fn_2_50C20);
    R(3) = R(31);
    R(4) = R(31) + 1448;
    R(5) = R(31) + 1460;
    R(6) = 1;
    BL(0x807BE37Cu, hle_fn_2_50C20);
    R(3) = R(31);
    R(4) = R(31) + 1488;
    R(5) = R(31) + 1460;
    R(6) = 4;
    BL(0x807BE390u, hle_fn_2_50C20);
    R(3) = R(31);
    R(4) = R(31) + 1468;
    R(5) = R(31) + 1480;
    R(6) = 2;
    BL(0x807BE3A4u, hle_fn_2_50C20);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BE3C0: daBigShell_c::doDelete (vtable 0x80952850 + 0x14) */
static void bsh_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807BE3D0: the shell's matrix (position, rotations, scale; calcWorld) (by use) */
static void bsh_calcModel(GM_CTX) {
    I2_FN(0x807BE3D0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(6));
    NV_R(29, R(3));
    R(3) = R(3) + 124;
    LFS(3, R(4) + 8);
    LFS(2, R(4) + 4);
    LFS(1, R(4) + 0);
    R(6) = (int16_t)ld16(base, (R(5) + 0));
    R(4) = (int16_t)ld16(base, (R(5) + 2));
    R(0) = (int16_t)ld16(base, (R(5) + 4));
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(6));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x807BE428u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 20);
    R(3) = R(29) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807BE43Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 22);
    R(3) = R(29) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807BE450u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(29) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807BE464u, hle_applyRotationZ__4mMtxFPs);
    R(0) = rotl32(R(30), 6) & 0xFFFFFFC0u;
    R(4) = R(29) + 124;
    R(3) = R(29) + R(0);
    NV_R(31, R(3) + 1012);
    R(3) = R(31);
    BL(0x807BE47Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31);
    R(4) = R(29) + AC_SCALE_X;
    BL(0x807BE488u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31);
    R(4) = 0;
    BL(0x807BE494u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(0) = gm_u32(R(29) + 1500);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_38 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(30), 0) != 0) {
            if (CMPS(R(30), 3) != 0) {
                skip_38 = 1;
            }
        }
        if (!skip_38) {
            R(3) = R(31);
            R(4) = 2;
            R(5) = 0;
            BL(0x807BE4C0u, hle_fn_8000D660);
        }
    }
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BE4D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807BE4F0: the frame heap and the shell's model (by use) */
static void bsh_createModel(GM_CTX) {
    I2_FN(0x807BE4F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, BSH_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 980;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807BE52Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x807BE544u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1008, R(3));
    R(3) = R(30) + 1008;
    R(4) = R(31) + 44;
    BL(0x807BE554u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(30) + 1012;
    R(4) = sp + 24;
    R(5) = R(30) + 980;
    R(6) = 96;
    R(7) = 1;
    R(8) = 0;
    BL(0x807BE574u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1012;
    BL(0x807BE57Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1012;
    R(4) = 2;
    R(5) = -1;
    BL(0x807BE58Cu, hle_fn_8016A2A0);
    R(3) = R(30) + 1008;
    R(4) = R(31) + 44;
    BL(0x807BE598u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(30) + 1204;
    R(4) = sp + 20;
    R(5) = R(30) + 980;
    R(6) = 96;
    R(7) = 1;
    R(8) = 0;
    BL(0x807BE5B8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1204;
    BL(0x807BE5C0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1204;
    R(4) = 7;
    R(5) = -1;
    BL(0x807BE5D0u, hle_fn_8016A2A0);
    R(3) = R(30) + 1008;
    R(4) = R(31) + 64;
    BL(0x807BE5DCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(30) + 1076;
    R(4) = sp + 16;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807BE5FCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1076;
    BL(0x807BE604u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1008;
    R(4) = R(31) + 80;
    BL(0x807BE610u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1268;
    R(4) = sp + 12;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807BE630u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1268;
    BL(0x807BE638u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1008;
    R(4) = R(31) + 100;
    BL(0x807BE644u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1140;
    R(4) = sp + 8;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807BE664u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 980;
    BL(0x807BE66Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807BE690: daBigShell_c::initializeState_Wait (its StateID's, sinit) */
static void bsh_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x807BE6A0: daBigShell_c::finalizeState_Wait (its StateID's, sinit) */
static void bsh_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807BE6B0: daBigShell_c::executeState_Wait (its StateID's, sinit) */
static void bsh_executeState_Wait(GM_CTX) {
    return;
}

/* 0x807BE6C0: daBigShell_c::dtor (vtable 0x80952850 + 0x48) */
static void bsh_dtor(GM_CTX) {
    I2_FN(0x807BE6C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x534u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807BE6F4u, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(30) + 1012;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 5;
        BL(0x807BE70Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 980;
        R(4) = -1;
        BL(0x807BE718u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807BE724u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807BE734u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807BE750: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bsh_sinit(GM_CTX) {
    I2_FN(0x807BE750u);
    gptr sp = gm_frame_sp;
    R(7) = BSH_PROFILE;
    R(3) = R(7) + 344;
    R(6) = R(7) + 356;
    R(5) = R(7) + 368;
    R(4) = R(7) + 380;
    NV_R(29, 0x80990000u);
    NV_R(30, gm_u32(R(7) + 344));
    R(10) = gm_u32(R(7) + 356);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 25384;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 368);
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
    BL(0x807BE7D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 25384;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, BSH_DATA_2970);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_807BE860;
    R(9) = gm_u32(sp + 24);
    R(5) = BSH_BSS_6318;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 25384, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807BE840u, __register_global_object_8076D820);
}

/* 0x807BE9E0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80952A98) (by use) */
static void bsh_stateIf2A98_dtor(GM_CTX) {
    I2_FN(0x807BE9E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807BEA08u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807BEA20: the profile's build (BIGHANA_MGR): new daBigHanaMgr_c, its constructor inlined (the vtable 0x809529B8) */
static void bhm_build(GM_CTX) {
    I2_FN(0x807BEA20u);
    R(3) = 992;
    BL(0x807BEA38u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807BEA48u, __ct__13dActorState_cFv_80066FC0);
        R(3) = 0x80930000u;
        R(4) = BHM_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        LFS(0, F_0_5DE8);
        R(0) = 0;
        STFS(R(31) + 980, 0);
        gm_set_u32(R(31) + 984, R(0));
    }
    R(3) = R(31);
}

/* 0x807BEA80: daBigHanaMgr_c::create (vtable 0x809529B8 + 0x8) */
static void bhm_create(GM_CTX) {
    I2_FN(0x807BEA80u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(6) = gm_u32(DBG_C_M_BG_P);
    R(4) = 0x80930000u;
    R(5) = gm_u32(R(5) - 25088);
    R(6) = R(6) + 0x90000u;
    LFS(0, F_0_5DE8);
    LFS(1, R(6) - 344);
    LFS(2, R(5) + 56);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        BL(0x807BEAC0u, hle_Delete__7fBase_cFv);
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(3) + 4);
        R(4) = BHM_SID_WAIT;
        R(0) = R(0) & 0xFu;
        gm_set_u32(R(3) + 976, R(0));
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807BEAECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x807BEB00: daBigHanaMgr_c::execute (vtable 0x809529B8 + 0x20) */
static void bhm_execute(GM_CTX) {
    I2_FN(0x807BEB00u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BEB1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807BEB30: daBigHanaMgr_c::draw (vtable 0x809529B8 + 0x2C) */
static void bhm_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x807BEB40: daBigHanaMgr_c::deleteReady (vtable 0x809529B8 + 0x38) */
static void bhm_deleteReady(GM_CTX) {
    return;
}

/* 0x807BEB50: daBigHanaMgr_c::doDelete (vtable 0x809529B8 + 0x14) */
static void bhm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807BEB60: probably a flower actor created on the rail (GetRail, dStageActor_c::create) (by use) */
static void bhm_createFlower(GM_CTX) {
    I2_FN(0x807BEB60u);
    R(0) = gm_u32(R(5) + 4);
    NV_R(31, R(5));
    R(3) = R(0) & 0xFFu;
    NV_R(30, R(4));
    BL(0x807BEB88u, hle_GetRail);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24120);
    R(6) = R(3);
    R(5) = gm_u32(R(5) - 24936);
    R(3) = 175;
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(7) = R(5) + R(0);
    R(0) = gm_u32(R(7) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(7) = 0;
    }
    R(4) = ld16(base, (R(6) + 2));
    R(5) = R(30);
    R(9) = gm_u32(R(7) + 60);
    R(6) = 0;
    R(0) = gm_u32(R(31) + 8);
    R(8) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    R(7) = 0;
    R(4) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(0) = R(9) + R(8);
    R(4) = R(4) + R(0);
    R(4) = ld16(base, (R(4) + 12));
    BL(0x807BEBF0u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 0);
    } else {
        R(3) = 0;
    }
}

/* 0x807BEC20: the actor whose id is at + 984 (fBase_c::search), 0 when none (by use) */
static void bhm_searchChild(GM_CTX) {
    R(3) = gm_u32(R(3) + 984);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    hle_search__7fBase_cFUi(ctx, base); return;
}

/* 0x807BEC38: (empty; no StateID or vtable here refers to it) (by use) */
static void bhm_noop_bec38(GM_CTX) {
    return;
}

/* 0x807BEC40: not read further (by use): calls bhm_checkGround, bhm_searchChild; fields + 980 */
static void bhm_bec40(GM_CTX) {
    I2_FN(0x807BEC40u);
    NV_R(31, R(3));
    BL(0x807BEC58u, hle_fn_2_51520);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    BL(0x807BEC70u, hle_fn_2_51470);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(4) = 0x80430000u;
    LFS(1, R(3) + 172);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(0, R(31) + 980);
    LFS(2, R(3) + 56);
    LFS(3, R(3) + 64);
    FS(2, F(2) + F(3));
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x807BECD0: probably the ground under a point checked (dBc_c::getUnitType) (by use) */
static void bhm_checkGround(GM_CTX) {
    I2_FN(0x807BECD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    R(7) = 0x80430000u;
    R(5) = gm_u32(R(5) - 24120);
    R(7) = gm_u32(R(7) - 25088);
    R(6) = 0x80430000u;
    R(0) = gm_u8(R(5) + 4622);
    NV_R(26, R(3));
    R(3) = gm_u32(CD_P);
    NV_R(27, R(4));
    R(0) = ((int32_t)R(0) * 944);
    LFS(0, R(7) + 56);
    LFS(1, R(7) + 64);
    NV_R(31, BHM_RO_5DE8);
    R(3) = R(3) + R(0);
    FS(30, F(0) + F(1));
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(26) + 841);
    R(5) = sp + 8;
    BL(0x807BED6Cu, hle_fn_8008E410);
    LFS(0, R(31) + 4);
    NV_R(30, 0);
    LFS(2, sp + 12);
    LFS(1, sp + 20);
    FS(28, F(0) + F(30));
    LFS(31, R(31) + 16);
    FS(29, F(2) - F(1));
    LFS(30, R(31) + 8);
    for (;;) {
        FS(27, F(30) + F(29));
        NV_R(29, -1);
        NV_R(28, 0);
        for (;;) {
            FU(1) = FU(28);
            R(3) = gm_u8(R(26) + 911);
            FU(2) = FU(27);
            BL(0x807BEDA8u, hle_getUnitType__5dBc_cFffUc);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_39 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPU(R(3), 0x2u) != 0) skip_39 = 1;
            }
            int skip_40 = 0;
            if (!skip_39) {
                if (CMPS(R(29), 0) <= 0) {
                    skip_40 = 1;
                }
                if (!skip_40) {
                    { uint32_t a_ = R(29); R(29) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(29) < a_; }
                    CR0(ctx, R(29));
                    if (!CR_BIT(ctx, 2)) {
                        skip_40 = 1;
                    }
                    if (!skip_40) {
                        LFS(0, R(31) + 12);
                        R(3) = 1;
                        STFS(R(27) + 0, 28);
                        FS(0, F(27) - F(0));
                        STFS(R(27) + 4, 0);
                        LFS(0, R(26) + AC_POS_Z);
                        STFS(R(27) + 8, 0);
                        R(11) = sp + 48;
                        return;
                    }
                }
            }
            if (!skip_40) {
                NV_R(29, 3);
            }
            NV_R(28, R(28) + 1);
            FS(27, F(27) + F(31));
            if (CMPS(R(28), 20) >= 0) break;
            GM_LOOP();
        }
        NV_R(30, R(30) + 1);
        FS(28, F(28) + F(31));
        if (CMPS(R(30), 3) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x807BEE50: a player looked up (daPyMng_c::getPlayer) (by use) */
static void bhm_playerCheck(GM_CTX) {
    I2_FN(0x807BEE50u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x807BEE74u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(3) + 172);
            LFS(0, R(30) + AC_POS_X);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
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

/* 0x807BEEC0: probably a rail point read (GetRail) (by use) */
static void bhm_railPoint(GM_CTX) {
    I2_FN(0x807BEEC0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4) + 4);
    NV_R(31, R(3));
    R(3) = R(0) & 0xFFu;
    NV_R(30, R(4));
    BL(0x807BEEE8u, hle_GetRail);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24120);
    R(5) = gm_u32(R(5) - 24936);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(6) = R(5) + R(0);
    R(0) = gm_u32(R(6) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(6) = 0;
    }
    R(5) = ld16(base, (R(3) + 2));
    R(0) = 0x43300000u;
    R(3) = gm_u32(R(30) + 8);
    R(4) = 0x80930000u;
    R(7) = gm_u32(R(6) + 60);
    R(5) = rotl32(R(5), 4) & 0xFFFFFFF0u;
    R(6) = rotl32(R(3), 4) & 0xFFFFFFF0u;
    R(3) = 0x80930000u;
    R(5) = R(7) + R(5);
    gm_set_u32(sp + 8, R(0));
    R(5) = R(6) + R(5);
    { uint32_t ea_ = (R(4) + 24064); FU(2) = ld64(base, ea_); }
    R(0) = ld16(base, (R(5) + 14));
    gm_set_u32(sp + 12, R(0));
    LFS(0, R(3) + 24056);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(R(31) + 980, 0);
}

/* 0x807BEF80: daBigHanaMgr_c::initializeState_Wait (its StateID's, sinit) */
static void bhm_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x807BEF90: daBigHanaMgr_c::finalizeState_Wait (its StateID's, sinit) */
static void bhm_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807BEFA0: daBigHanaMgr_c::executeState_Wait (its StateID's, sinit) */
static void bhm_executeState_Wait(GM_CTX) {
    I2_FN(0x807BEFA0u);
    NV_R(31, R(3));
    BL(0x807BEFB8u, hle_fn_2_516A0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BHM_SID_WAKI;
        ctx->ctr = R(12);
        { ctx->lr = 0x807BEFDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807BEFF0: daBigHanaMgr_c::initializeState_None (its StateID's, sinit) */
static void bhm_initializeState_None(GM_CTX) {
    return;
}

/* 0x807BF000: daBigHanaMgr_c::finalizeState_None (its StateID's, sinit) */
static void bhm_finalizeState_None(GM_CTX) {
    return;
}

/* 0x807BF010: daBigHanaMgr_c::executeState_None (its StateID's, sinit) */
static void bhm_executeState_None(GM_CTX) {
    return;
}

/* 0x807BF020: daBigHanaMgr_c::initializeState_Waki (its StateID's, sinit) */
static void bhm_initializeState_Waki(GM_CTX) {
    I2_FN(0x807BF020u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(ENEMYMNG_P);
    R(0) = gm_u32(R(3) + 360);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80990000u;
        R(0) = 5;
        R(4) = 0;
        gm_set_u32(BHM_BSS_6358, R(4));
        R(4) = R(3) + 25432;
        R(3) = -1;
        ctx->ctr = R(0);
        for (;;) {
            gm_set_u32(R(4) + 8, R(3));
            gm_set_u32(R(4) + 12, R(3));
            gm_set_u32(R(4) + 20, R(3));
            gm_set_u32(R(4) + 24, R(3));
            gm_set_u32(R(4) + 32, R(3));
            gm_set_u32(R(4) + 36, R(3));
            gm_set_u32(R(4) + 44, R(3));
            gm_set_u32(R(4) + 48, R(3));
            gm_set_u32(R(4) + 56, R(3));
            gm_set_u32(R(4) + 60, R(3));
            gm_set_u32(R(4) + 68, R(3));
            gm_set_u32(R(4) + 72, R(3));
            gm_set_u32(R(4) + 80, R(3));
            gm_set_u32(R(4) + 84, R(3));
            gm_set_u32(R(4) + 92, R(3));
            { uint32_t ea_ = R(4) + 96; st32(base, ea_, R(3)); R(4) = ea_; }
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(3) = 0x80430000u;
    R(4) = R(31);
    R(3) = gm_u32(R(3) - 24816);
    BL(0x807BF0B8u, fn_800A7640);
    R(0) = gm_u32(R(31) + 976);
    R(3) = R(0) & 0xFFu;
    BL(0x807BF0C4u, hle_GetRail);
}

/* 0x807BF0E0: daBigHanaMgr_c::finalizeState_Waki (its StateID's, sinit) */
static void bhm_finalizeState_Waki(GM_CTX) {
    return;
}

/* 0x807BF0F0: daBigHanaMgr_c::executeState_Waki (its StateID's, sinit) */
static void bhm_executeState_Waki(GM_CTX) {
    I2_FN(0x807BF0F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, 0x80990000u);
    R(0) = gm_u32(BHM_BSS_6358);
    if (CMPS(R(0), 0) > 0) {
        R(4) = sp + 20;
        BL(0x807BF120u, hle_fn_2_51490);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + 25432);
            R(3) = -1;
            gm_set_u32(sp + 12, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(4) = BHM_DATA_2A98;
            gm_set_u32(sp + 8, R(4));
            gm_set_u32(sp + 16, R(3));
            if (CR_BIT(ctx, 1)) {
                R(5) = R(30) + 25432;
                R(0) = 5;
                R(4) = gm_u32(R(5) + 8);
                R(6) = 0;
                R(3) = gm_u32(R(5) + 12);
                gm_set_u32(sp + 12, R(4));
                gm_set_u32(sp + 16, R(3));
                ctx->ctr = R(0);
                for (;;) {
                    R(0) = gm_u32(R(5) + 20);
                    R(6) = R(6) + 7;
                    gm_set_u32(R(5) + 8, R(0));
                    R(0) = gm_u32(R(5) + 24);
                    gm_set_u32(R(5) + 12, R(0));
                    R(0) = gm_u32(R(5) + 32);
                    gm_set_u32(R(5) + 20, R(0));
                    R(0) = gm_u32(R(5) + 36);
                    gm_set_u32(R(5) + 24, R(0));
                    R(0) = gm_u32(R(5) + 44);
                    gm_set_u32(R(5) + 32, R(0));
                    R(0) = gm_u32(R(5) + 48);
                    gm_set_u32(R(5) + 36, R(0));
                    R(0) = gm_u32(R(5) + 56);
                    gm_set_u32(R(5) + 44, R(0));
                    R(0) = gm_u32(R(5) + 60);
                    gm_set_u32(R(5) + 48, R(0));
                    R(0) = gm_u32(R(5) + 68);
                    gm_set_u32(R(5) + 56, R(0));
                    R(0) = gm_u32(R(5) + 72);
                    gm_set_u32(R(5) + 60, R(0));
                    R(0) = gm_u32(R(5) + 80);
                    gm_set_u32(R(5) + 68, R(0));
                    R(0) = gm_u32(R(5) + 84);
                    gm_set_u32(R(5) + 72, R(0));
                    R(0) = gm_u32(R(5) + 92);
                    gm_set_u32(R(5) + 80, R(0));
                    R(0) = gm_u32(R(5) + 96);
                    { uint32_t ea_ = R(5) + 84; st32(base, ea_, R(0)); R(5) = ea_; }
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
                R(0) = R(6) + 1;
                R(10) = 0x80990000u;
                R(4) = ((int32_t)R(0) * 12);
                R(5) = R(6) + 2;
                R(9) = R(10) + 25432;
                R(3) = R(6) + 3;
                R(8) = ((int32_t)R(6) * 12);
                R(0) = R(6) + 4;
                R(7) = R(9) + R(4);
                R(6) = gm_u32(R(7) + 8);
                R(4) = -1;
                R(8) = R(9) + R(8);
                gm_set_u32(R(8) + 8, R(6));
                R(6) = ((int32_t)R(5) * 12);
                R(5) = gm_u32(R(7) + 12);
                gm_set_u32(R(8) + 12, R(5));
                R(5) = R(9) + R(6);
                R(6) = ((int32_t)R(3) * 12);
                R(3) = gm_u32(R(5) + 8);
                gm_set_u32(R(8) + 20, R(3));
                R(3) = ((int32_t)R(0) * 12);
                R(0) = gm_u32(R(5) + 12);
                R(5) = R(9) + R(6);
                gm_set_u32(R(8) + 24, R(0));
                R(3) = R(9) + R(3);
                R(0) = gm_u32(R(5) + 8);
                gm_set_u32(R(8) + 32, R(0));
                R(0) = gm_u32(R(5) + 12);
                gm_set_u32(R(8) + 36, R(0));
                R(0) = gm_u32(R(3) + 8);
                gm_set_u32(R(8) + 44, R(0));
                R(0) = gm_u32(R(3) + 12);
                gm_set_u32(R(8) + 48, R(0));
                R(3) = gm_u32(BHM_BSS_6358);
                gm_set_u32(R(9) + 476, R(4));
                R(0) = R(3) - 1;
                gm_set_u32(R(9) + 480, R(4));
                gm_set_u32(BHM_BSS_6358, R(0));
            }
            R(3) = R(31);
            R(4) = sp + 20;
            R(5) = sp + 8;
            BL(0x807BF28Cu, hle_fn_2_513B0);
            gm_set_u32(R(31) + 984, R(3));
            R(3) = R(31);
            R(4) = sp + 8;
            BL(0x807BF29Cu, hle_fn_2_51710);
        }
    }
}

/* 0x807BF2C0: daBigHanaMgr_c::dtor (vtable 0x809529B8 + 0x48) */
static void bhm_dtor(GM_CTX) {
    I2_FN(0x807BF2C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807BF2ECu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807BF2FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807BF320: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void bhm_sinit(GM_CTX) {
    I2_FN(0x807BF320u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(28, BHM_BSS_6358);
    R(0) = 0;
    R(3) = R(28) + 0;
    gm_set_u32(R(28) + 0, R(0));
    NV_R(29, BHM_PROFILE);
    R(3) = R(3) + 4;
    R(4) = FN_BHM_INITIDLINK;
    R(5) = FN_BSH_STATEIF2A98_DTOR;
    R(6) = 12;
    R(7) = 40;
    BL(0x807BF370u, __construct_array_802DC9A0);
    R(3) = R(29) + 252;
    R(6) = R(29) + 264;
    R(5) = R(29) + 276;
    NV_R(27, gm_u32(R(29) + 252));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 360;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 496;
    R(10) = gm_u32(R(29) + 264);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 276);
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
    BL(0x807BF3D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 496;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, BHM_DATA_2B70);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x807C0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 2576;
    R(10) = gm_u32(sp + 92);
    R(5) = R(28) + 484;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 496, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807BF438u, __register_global_object_8076D820);
    R(3) = R(29) + 288;
    R(6) = R(29) + 300;
    R(5) = R(29) + 312;
    NV_R(27, gm_u32(R(29) + 288));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 392;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 560;
    R(10) = gm_u32(R(29) + 300);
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
    BL(0x807BF498u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 560;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 2576;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 544;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 560, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807BF4F4u, __register_global_object_8076D820);
    R(3) = R(29) + 324;
    R(6) = R(29) + 336;
    R(5) = R(29) + 348;
    NV_R(27, gm_u32(R(29) + 324));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 624;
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
    BL(0x807BF554u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 624;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 2576;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 608;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 624, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807BF5B0u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x807BF5D0: (p): a small record's vtable (0x809529F8 .. BHM_DATA_2A98) and two words -1 (by use) */
static void bhm_initIdLink(GM_CTX) {
    R(0) = -1;
    R(4) = BHM_DATA_2A98;
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + FB_PARAM, R(0));
    gm_set_u32(R(3) + FB_PROF_NAME, R(0));
}

/* 0x807BF770: the profile's build (AC_COPYRIGHT): new daCopyRight_c, its constructor inlined (the vtable 0x80952BE8) */
static void cr_build(GM_CTX) {
    I2_FN(0x807BF770u);
    R(3) = 1072;
    BL(0x807BF788u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807BF798u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = CR_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807BF7ACu, hle_fn_8016A740);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x807BF7BCu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x807BF7E0: daCopyRight_c::create (vtable 0x80952BE8 + 0x8) */
static void cr_create(GM_CTX) {
    I2_FN(0x807BF7E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x807BF7F8u, hle_fn_2_52220);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CR_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807BF814u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BF830: daCopyRight_c::execute (vtable 0x80952BE8 + 0x20) */
static void cr_execute(GM_CTX) {
    I2_FN(0x807BF830u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807BF858u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807BF860u, hle_fn_2_52110);
    R(3) = R(31);
    BL(0x807BF868u, hle_fn_2_521F0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807BF880: daCopyRight_c::draw (vtable 0x80952BE8 + 0x2C) */
static void cr_draw(GM_CTX) {
    I2_FN(0x807BF880u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807BF89Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807BF8B0: daCopyRight_c::doDelete (vtable 0x80952BE8 + 0x14) */
static void cr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807BF8C0: the model's matrix (position, rotations, scale; calcWorld) (by use) */
static void cr_calcModel(GM_CTX) {
    I2_FN(0x807BF8C0u);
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
    BL(0x807BF914u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x807BF928u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x807BF93Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x807BF950u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x807BF964u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x807BF970u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x807BF97Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x807BF988u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x807BF9A0: deleted (fBase_c::Delete) once its y is at least the screen's (a global + 60) + 8 (by use) */
static void cr_checkDelete(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80930000u;
    R(5) = gm_u32(R(5) - 25088);
    LFS(1, F_8_5E08);
    LFS(2, R(5) + 60);
    LFS(0, R(3) + AC_POS_Y);
    FS(1, F(1) + F(2));
    if (!wm_fge(GM_PASS, 0, 1)) return;
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x807BF9CC: (empty; no StateID or vtable here refers to it) (by use) */
static void cr_noop_bf9cc(GM_CTX) {
    return;
}

/* 0x807BF9D0: the model (RetrieveFileFromArc, setup) (by use) */
static void cr_createModel(GM_CTX) {
    I2_FN(0x807BF9D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, CR_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807BFA10u, hle_fn_8016A7F0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x807BFA28u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 48;
    BL(0x807BFA38u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x807BFA58u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x807BFA60u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x807BFA68u, hle_fn_8016A8E0);
}

/* 0x807BFA80: daCopyRight_c::initializeState_Wait (its StateID's, sinit) */
static void cr_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x807BFA90: daCopyRight_c::finalizeState_Wait (its StateID's, sinit) */
static void cr_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x807BFAA0: daCopyRight_c::executeState_Wait (its StateID's, sinit) */
static void cr_executeState_Wait(GM_CTX) {
    I2_FN(0x807BFAA0u);
    NV_R(31, R(3));
    BL(0x807BFAB8u, hle_GetObjectParent);
    LFS(1, R(3) + 1016);
    LFS(0, R(31) + AC_POS_Y);
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x807BFAE0: daCopyRight_c::dtor (vtable 0x80952BE8 + 0x48) */
static void cr_dtor(GM_CTX) {
    I2_FN(0x807BFAE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1008;
        BL(0x807BFB10u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x807BFB1Cu, hle_fn_8016A780);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807BFB28u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807BFB38u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807BFB60: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void cr_sinit(GM_CTX) {
    I2_FN(0x807BFB60u);
    gptr sp = gm_frame_sp;
    R(7) = CR_PROFILE;
    R(3) = R(7) + 288;
    R(6) = R(7) + 300;
    R(5) = R(7) + 312;
    R(4) = R(7) + 324;
    NV_R(29, 0x80990000u);
    NV_R(30, gm_u32(R(7) + 288));
    R(10) = gm_u32(R(7) + 300);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 26120;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 312);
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
    BL(0x807BFBE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 26120;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, CR_DATA_2D08);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_807BFC70;
    R(9) = gm_u32(sp + 24);
    R(5) = CR_BSS_65F8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 26120, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807BFC50u, __register_global_object_8076D820);
}

/* 0x807BFDF0: the profile's build (AC_BLOCK_COIN): new daBlockCoin_c, its constructor inlined (the vtable 0x80952D4C) */
static void bco_build(GM_CTX) {
    I2_FN(0x807BFDF0u);
    R(3) = 920;
    BL(0x807BFE08u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807BFE18u, hle___ct__13dStageActor_cFv);
        R(3) = BCO_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807BFE40: daBlockCoin_c::create (vtable 0x80952D4C + 0x8) */
static void bco_create(GM_CTX) {
    I2_FN(0x807BFE40u);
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
    BL(0x807BFE94u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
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
        R(5) = BCO_RO_5E10;
        BL(0x807BFECCu, hle_ActivePhysics_InitWithStruct);
        R(0) = gm_u8(R(31) + 911);
        R(3) = R(31) + 328;
        gm_set_u8(R(31) + 488, (uint8_t)R(0));
        BL(0x807BFEDCu, hle_ActivePhysics_AddToList);
        R(0) = -1;
        gm_set_u8(R(31) + 914, (uint8_t)R(0));
        R(3) = 1;
    }
}

/* 0x807BFF00: daBlockCoin_c::execute (vtable 0x80952D4C + 0x20) */
static void bco_execute(GM_CTX) {
    I2_FN(0x807BFF00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 914);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        LFS(0, R(3) + 180);
        R(6) = 0x80430000u;
        LFS(1, R(3) + 176);
        R(4) = sp + 8;
        LFS(2, R(3) + 172);
        R(5) = 1;
        STFS(sp + 8, 2);
        R(3) = gm_u32(ACTORMNG_P);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        R(6) = gm_u8(R(31) + 911);
        BL(0x807BFF54u, fn_80066740);
        LFS(0, R(31) + AC_POS_Y);
        R(3) = 0x80430000u;
        LFS(1, R(31) + AC_POS_X);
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
        BL(0x807BFF90u, hle_CoinGetBitSet__5dBg_cFUsUsi);
        R(3) = R(31);
        R(4) = 1;
        BL(0x807BFF9Cu, hle_Delete__13dStageActor_cFUc);
        R(3) = 1;
    } else {
        R(4) = 0;
        BL(0x807BFFACu, hle_checkZoneBoundaries__13dStageActor_cFUi);
        R(0) = -1;
        gm_set_u8(R(31) + 914, (uint8_t)R(0));
        R(3) = 1;
    }
}

/* 0x807BFFD0: daBlockCoin_c::doDelete (vtable 0x80952D4C + 0x14) */
static void bco_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807BFFE0: a player's flag tested (daPlBase_c::testFlag) (by use) */
static void bco_playerFlag(GM_CTX) {
    I2_FN(0x807BFFE0u);
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(30) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(30);
        R(4) = 43;
        BL(0x807C0014u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x807C0030u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            gm_set_u8(R(31) + 914, (uint8_t)R(0));
        }
    }
}

/* 0x807C0050: daBlockCoin_c::dtor (vtable 0x80952D4C + 0x48) */
static void bco_dtor(GM_CTX) {
    I2_FN(0x807C0050u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807C007Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807C008Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807C00B0: the profile's build (AC_BLOCK_GROUP): new daBlockGroup_c, its constructor inlined (the vtable 0x80952E2C) */
static void bgr_build(GM_CTX) {
    I2_FN(0x807C00B0u);
    R(3) = 920;
    BL(0x807C00C8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807C00D8u, hle___ct__13dStageActor_cFv);
        R(3) = BGR_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807C0100: daBlockGroup_c::create (vtable 0x80952E2C + 0x8) */
static void bgr_create(GM_CTX) {
    R(3) = 1;
}

/* 0x807C0110: daBlockGroup_c::execute (vtable 0x80952E2C + 0x20) */
static void bgr_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x807C0120: daBlockGroup_c::doDelete (vtable 0x80952E2C + 0x14) */
static void bgr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807C0130: daBlockGroup_c::dtor (vtable 0x80952E2C + 0x48) */
static void bgr_dtor(GM_CTX) {
    I2_FN(0x807C0130u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807C015Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807C016Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807C0190: the profile's build (BLOCK_LIGHT): new daBlockLight_c, its constructor inlined (the vtable 0x80952F30) */
static void blt_build(GM_CTX) {
    I2_FN(0x807C0190u);
    R(3) = 1432;
    BL(0x807C01B0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807C01C0u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 1000;
        R(4) = BLT_DATA_8784;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807C01D4u, hle_fn_8016A740);
        R(3) = 0x80930000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(30) + 1028, R(4));
        LFS(0, F_0_5E38);
        STFS(R(30) + 1044, 0);
        NV_R(31, 0);
        R(4) = BLT_VTABLE;
        R(3) = R(30) + 1056;
        gm_set_u32(R(30) + 1048, R(31));
        gm_set_u32(R(30) + 1052, R(31));
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807C020Cu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(30) + 1084, R(31));
        R(3) = R(30) + 1088;
        BL(0x807C0218u, hle_fn_8016A2F0);
        NV_R(29, R(30) + 1100);
        R(3) = R(29);
        BL(0x807C0224u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = AW_M3D_BANM_VT_1528;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1156, R(3));
        R(3) = R(30) + 1168;
        gm_set_u32(R(30) + 1160, R(31));
        gm_set_u32(R(30) + 1164, R(31));
        BL(0x807C024Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1156, R(3));
        R(3) = R(30) + 1200;
        gm_set_u32(R(30) + 1196, R(31));
        BL(0x807C0264u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x807C0290: a destructor (this, flags): dActorState_c's, then FreeFromGameHeap1 (no vtable here refers to it; the class's is blt_dtor) (by use) */
static void blt_stateDtor(GM_CTX) {
    I2_FN(0x807C0290u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1000;
        BL(0x807C02C0u, hle_fn_8016A780);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x807C02D4u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807C02E4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807C0300: the frame heap, the light's model, character and colour animations (by use) */
static void blt_createModel(GM_CTX) {
    I2_FN(0x807C0300u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(28, R(3));
    R(3) = R(3) + 1056;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807C033Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80950000u);
    R(5) = BLT_DATA_2F0C;
    R(4) = R(31) + 12068;
    R(3) = R(3) + 4;
    BL(0x807C035Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1084, R(3));
    R(3) = R(28) + 1084;
    R(4) = R(31) + 12068;
    BL(0x807C036Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 1088;
    R(4) = sp + 24;
    R(5) = R(28) + 1056;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x807C0390u, hle_fn_8016A3A0);
    R(3) = R(28) + 1088;
    BL(0x807C0398u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1084;
    R(4) = R(31) + 12068;
    BL(0x807C03A4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1100;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(29));
    R(5) = sp + 16;
    R(6) = R(28) + 1056;
    R(7) = 0;
    BL(0x807C03C8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(30));
    R(3) = R(28) + 1100;
    R(4) = R(28) + 1088;
    R(5) = sp + 32;
    R(6) = 1;
    BL(0x807C03E0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(12) = gm_u32(R(28) + 1088);
    R(3) = R(28) + 1088;
    R(4) = R(28) + 1100;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C03F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, 0x80930000u);
    R(3) = R(28) + 1100;
    LFS(1, F_0_5E38);
    BL(0x807C0408u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(28) + 1084;
    R(4) = R(31) + 12068;
    BL(0x807C0414u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1156;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(29));
    R(5) = sp + 8;
    R(6) = R(28) + 1056;
    R(7) = 0;
    R(8) = 1;
    BL(0x807C043Cu, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(28) + 1156;
    R(4) = R(28) + 1088;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x807C0458u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(28) + 1088);
    R(3) = R(28) + 1088;
    R(4) = R(28) + 1156;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C0470u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 24120);
    R(3) = R(28) + 1156;
    R(4) = 0;
    BL(0x807C0480u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = R(28) + 1056;
    BL(0x807C0488u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807C04B0: daBlockLight_c::create (vtable 0x80952F30 + 0x8) */
static void blt_create(GM_CTX) {
    I2_FN(0x807C04B0u);
    NV_R(31, BLT_RO_5E38);
    NV_R(30, R(3));
    BL(0x807C04DCu, fn_80061820);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    LFS(0, R(31) + 8);
    R(0) = 0;
    STFS(R(30) + AC_SCALE_X, 0);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 240);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C0518u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    LFS(0, R(31) + 12);
    R(12) = gm_u32(R(12) + 240);
    FS(31, F(0) * F(1));
    ctx->ctr = R(12);
    { ctx->lr = 0x807C0534u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + 12);
    R(3) = R(30) + 1028;
    LFS(0, R(31) + 0);
    R(4) = R(30) + 1000;
    FS(1, F(2) * F(1));
    STFS(R(30) + 800, 0);
    R(5) = 2;
    STFS(R(30) + 804, 0);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 31);
    STFS(R(30) + 208, 0);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 0);
    R(12) = gm_u32(R(30) + 1028);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C0578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x807C0580u, hle_fn_2_52B50);
    LFS(1, R(31) + 16);
    R(4) = R(30);
    LFS(2, R(31) + 20);
    R(3) = R(30) + 1200;
    FU(4) = FU(1);
    R(5) = 0;
    FU(3) = FU(2);
    R(6) = 0;
    R(7) = 0;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    BL(0x807C05B4u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(30);
    BL(0x807C05BCu, fn_80061950);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80355CD0;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C05E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = BLT_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807C0600u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(30) + 994);
    if (CMPS(R(0), 0) != 0) {
        LFS(31, R(31) + 8);
    } else {
        LFS(31, R(31) + 0);
    }
    FU(1) = FU(31);
    R(3) = R(30) + 1100;
    BL(0x807C0624u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    FU(1) = FU(31);
    R(3) = R(30) + 1156;
    R(4) = 0;
    BL(0x807C0634u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = R(30);
    BL(0x807C063Cu, hle_fn_2_76180);
    R(3) = 1;
}

/* 0x807C0660: f1 = 160 (by use) */
static void blt_getRange(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_160);
}

/* 0x807C0670: daBlockLight_c::execute (vtable 0x80952F30 + 0x20) */
static void blt_execute(GM_CTX) {
    I2_FN(0x807C0670u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 976);
    if (CMPS(R(0), 0) != 0) {
        BL(0x807C069Cu, fn_800618F0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            R(4) = 1;
            BL(0x807C06B0u, hle_Delete__13dStageActor_cFUc);
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807C06CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 994);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(31, F_1_5E40);
    } else {
        R(3) = 0x80930000u;
        LFS(31, F_0_5E38);
    }
    FU(1) = FU(31);
    R(3) = R(31) + 1100;
    BL(0x807C06F8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    FU(1) = FU(31);
    R(3) = R(31) + 1156;
    R(4) = 0;
    BL(0x807C0708u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = R(31) + 1200;
    BL(0x807C0710u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x807C0718u, hle_fn_2_76180);
    R(3) = 1;
}

/* 0x807C0740: daBlockLight_c::draw (vtable 0x80952F30 + 0x2C) */
static void blt_draw(GM_CTX) {
    I2_FN(0x807C0740u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 976);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    } else {
        R(4) = R(31);
        R(3) = sp + 12;
        BL(0x807C0774u, hle_Actor_GetVec3WithValuesAdded);
        LFS(1, sp + 12);
        R(3) = R(31) + 124;
        LFS(2, sp + 16);
        LFS(3, sp + 20);
        BL(0x807C0788u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
        R(3) = R(31) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x807C079Cu, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(31) + 1088;
        R(4) = R(31) + 124;
        BL(0x807C07A8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1088;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x807C07B4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(12) = gm_u32(R(31) + 1088);
        R(3) = R(31) + 1088;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807C07C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x807C07D0u, fn_800618B0);
    }
}

/* 0x807C07F0: daBlockLight_c::doDelete (vtable 0x80952F30 + 0x14) */
static void blt_doDelete(GM_CTX) {
    I2_FN(0x807C07F0u);
    R(3) = R(3) + 1200;
    BL(0x807C0804u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x807C0820: the z angle from + 992 when the kind (+ 996) is 2 or 3, else 0; then the collider (+ 1200) entered (dBg_ctr_c::entry) (by use) */
static void blt_setAngle(GM_CTX) {
    R(4) = gm_u8(R(3) + 996);
    R(0) = R(4) - 2;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(0) = (int16_t)ld16(base, (R(3) + 992));
        R(0) = (uint32_t)-(int32_t)R(0);
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(3) + 260), R(0));
    } else {
        R(0) = 0;
        st16(base, (R(3) + 260), R(0));
    }
    R(3) = R(3) + 1200;
    hle_entry__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x807C0860: (empty; no StateID or vtable here refers to it) (by use) */
static void blt_noop_c0860(GM_CTX) {
    return;
}

/* 0x807C0870: fn_800619C0, then the z angle as blt_setAngle (by use) */
static void blt_calcAngle(GM_CTX) {
    I2_FN(0x807C0870u);
    NV_R(31, R(3));
    BL(0x807C0888u, fn_800619C0);
    R(3) = gm_u8(R(31) + 996);
    R(0) = R(3) - 2;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 992));
        R(0) = (uint32_t)-(int32_t)R(0);
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    } else {
        R(0) = 0;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    }
}

/* 0x807C08D0: daBlockLight_c::dtor (vtable 0x80952F30 + 0x48) */
static void blt_dtor(GM_CTX) {
    I2_FN(0x807C08D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 1200;
    BL(0x807C0900u, hle___dt__9dBg_ctr_cFv);
    R(3) = R(30) + 1156;
    R(4) = -1;
    BL(0x807C090Cu, hle___dt__Q23m3d8anmClr_cFv);
    { uint32_t a_ = R(30); R(3) = a_ + 0x44Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807C091Cu, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(30) + 1088;
    R(4) = -1;
    BL(0x807C0928u, hle_fn_8016A340);
    R(3) = R(30) + 1056;
    R(4) = -1;
    BL(0x807C0934u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 1000;
        R(4) = -1;
        BL(0x807C0948u, hle_fn_8016A780);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x807C095Cu, __dt__13dActorState_cFv_800671B0);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807C096Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807C0990: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void blt_sinit(GM_CTX) {
    I2_FN(0x807C0990u);
    gptr sp = gm_frame_sp;
    R(12) = BLT_PROFILE;
    R(5) = R(12) + 336;
    R(4) = R(12) + 348;
    R(3) = R(12) + 360;
    NV_R(30, R(12) + 372);
    R(11) = gm_u32(R(12) + 336);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 348);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 360);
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
    BL(0x807C0A10u, hle_fn_2_533D0);
    NV_R(29, 0x80990000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 26180;
    BL(0x807C0A24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 26180;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = BLT_DATA_3094;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_807C0B20;
    R(8) = gm_u32(sp + 8);
    R(5) = BLT_BSS_6638;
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
    gm_set_u32(R(29) + 26180, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x807C0A94u, __register_global_object_8076D820);
}

/* 0x807C0B80: not read further (by use): no calls */
static void blt_c0b80(GM_CTX) {
    R(3) = D_80355D0C;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o1_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj01) */
GM_HLE_INT (fn_2_46900, A(0), BG_SIZE) { bg_build(GM_PASS); }
GM_HLE_INT (fn_2_46AB0, A(0), BG_SIZE) { bg_m3d_scnLeaf_dtor_4260(GM_PASS); }
GM_HLE_INT (fn_2_46B10, A(0), BG_SIZE) { bg_m3d_scnLeaf_dtor_42c0(GM_PASS); }
GM_HLE_INT (fn_2_46B70, A(0), BG_SIZE) { bg_memberDtor(GM_PASS); }
GM_HLE_INT (fn_2_46BB0, A(0), BG_SIZE) { bg_m3d_scnLeaf_dtor_4360(GM_PASS); }
GM_HLE_VOID(fn_2_46C30, A(0), BG_SIZE) { bg_clearId(GM_PASS); }
GM_HLE_INT (fn_2_46C40, A(0), BG_SIZE) { bg_m3d_scnLeaf_dtor_43f0(GM_PASS); }
GM_HLE_INT (fn_2_46D00, A(0), BG_SIZE) { bg_build_lava(GM_PASS); }
GM_HLE_INT (fn_2_46EB0, A(0), BG_SIZE) { bg_build_poison(GM_PASS); }
GM_HLE_INT (fn_2_47060, A(0), BG_SIZE) { bg_build_sand(GM_PASS); }
GM_HLE_INT (fn_2_47210, A(0), BG_SIZE) { bg_build_cloud(GM_PASS); }
GM_HLE_INT (fn_2_473C0, A(0), BG_SIZE) { bg_build_moya(GM_PASS); }
GM_HLE_VOID(fn_2_47570, A(0), BG_SIZE) { bg_create(GM_PASS); }
GM_HLE_INT (fn_2_47A30, A(0), BG_SIZE) { bg_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_47AA0, A(0), BG_SIZE) { o1_selftest(GM_PASS); bg_execute(GM_PASS); }
GM_HLE_INT (fn_2_47B50, A(0), BG_SIZE) { bg_draw(GM_PASS); }
GM_HLE_INT (fn_2_47CD0, A(0), BG_SIZE) { bg_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_47D40, A(0), BG_SIZE) { bg_flagCheck(GM_PASS); }
GM_HLE_VOID(fn_2_47F40, A(0), BG_SIZE) { bg_b56f0(GM_PASS); }
GM_HLE_VOID(fn_2_48140, A(0), BG_SIZE) { bg_b58f0(GM_PASS); }
GM_HLE_VOID(fn_2_481E0, A(0), BG_SIZE) { bg_b5990(GM_PASS); }
GM_HLE_VOID(fn_2_48290, A(0), BG_SIZE) { bg_b5a40(GM_PASS); }
GM_HLE_VOID(fn_2_48320, A(0), BG_SIZE) { bg_setBgHeight(GM_PASS); }
GM_HLE_VOID(fn_2_48350, A(0), BG_SIZE) { bg_b5b00(GM_PASS); }
GM_HLE_INT (fn_2_48430, A(0), BG_SIZE) { bg_b5be0(GM_PASS); }
GM_HLE_INT (fn_2_484A0, A(0), BG_SIZE) { bg_b5c50(GM_PASS); }
GM_HLE_VOID(fn_2_485F0, A(0), BG_SIZE) { bg_wave(GM_PASS); }
GM_HLE_VOID(fn_2_48650, A(0), BG_SIZE) { bg_b5e00(GM_PASS); }
GM_HLE_VOID(fn_2_48770, A(0), BG_SIZE) { bg_initializeState_NonMove(GM_PASS); }
GM_HLE_VOID(fn_2_48780, A(0), BG_SIZE) { bg_finalizeState_NonMove(GM_PASS); }
GM_HLE_VOID(fn_2_48790, A(0), BG_SIZE) { bg_executeState_NonMove(GM_PASS); }
GM_HLE_VOID(fn_2_487A0, A(0), BG_SIZE) { bg_initializeState_AutoScroll(GM_PASS); }
GM_HLE_VOID(fn_2_487B0, A(0), BG_SIZE) { bg_finalizeState_AutoScroll(GM_PASS); }
GM_HLE_VOID(fn_2_487C0, A(0), BG_SIZE) { bg_executeState_AutoScroll(GM_PASS); }
GM_HLE_VOID(fn_2_48960, A(0), BG_SIZE) { bg_initializeState_Switch(GM_PASS); }
GM_HLE_VOID(fn_2_48970, A(0), BG_SIZE) { bg_finalizeState_Switch(GM_PASS); }
GM_HLE_VOID(fn_2_48980, A(0), BG_SIZE) { bg_executeState_Switch(GM_PASS); }
GM_HLE_VOID(fn_2_48B50, A(0), BG_SIZE) { bg_initializeState_WaitAutoScroll(GM_PASS); }
GM_HLE_VOID(fn_2_48B80, A(0), BG_SIZE) { bg_finalizeState_WaitAutoScroll(GM_PASS); }
GM_HLE_VOID(fn_2_48B90, A(0), BG_SIZE) { bg_executeState_WaitAutoScroll(GM_PASS); }
GM_HLE_VOID(fn_2_48EF0, A(0), BG_SIZE) { bg_initializeState_SwitchAutoScrDownWait(GM_PASS); }
GM_HLE_VOID(fn_2_48F60, A(0), BG_SIZE) { bg_finalizeState_SwitchAutoScrDownWait(GM_PASS); }
GM_HLE_VOID(fn_2_48F70, A(0), BG_SIZE) { bg_executeState_SwitchAutoScrDownWait(GM_PASS); }
GM_HLE_VOID(fn_2_49050, A(0), BG_SIZE) { bg_initializeState_SwitchAutoScrReserveUp(GM_PASS); }
GM_HLE_VOID(fn_2_49060, A(0), BG_SIZE) { bg_finalizeState_SwitchAutoScrReserveUp(GM_PASS); }
GM_HLE_VOID(fn_2_49070, A(0), BG_SIZE) { bg_executeState_SwitchAutoScrReserveUp(GM_PASS); }
GM_HLE_VOID(fn_2_49130, A(0), BG_SIZE) { bg_initializeState_SwitchAutoScrUpMove(GM_PASS); }
GM_HLE_VOID(fn_2_49150, A(0), BG_SIZE) { bg_finalizeState_SwitchAutoScrUpMove(GM_PASS); }
GM_HLE_VOID(fn_2_49160, A(0), BG_SIZE) { bg_executeState_SwitchAutoScrUpMove(GM_PASS); }
GM_HLE_VOID(fn_2_49230, A(0), BG_SIZE) { bg_initializeState_SwitchAutoScrUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_49250, A(0), BG_SIZE) { bg_finalizeState_SwitchAutoScrUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_49260, A(0), BG_SIZE) { bg_executeState_SwitchAutoScrUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_49320, A(0), BG_SIZE) { bg_initializeState_SwitchAutoScrReserveDown(GM_PASS); }
GM_HLE_VOID(fn_2_49330, A(0), BG_SIZE) { bg_finalizeState_SwitchAutoScrReserveDown(GM_PASS); }
GM_HLE_VOID(fn_2_49340, A(0), BG_SIZE) { bg_executeState_SwitchAutoScrReserveDown(GM_PASS); }
GM_HLE_VOID(fn_2_49410, A(0), BG_SIZE) { bg_initializeState_SwitchAutoScrDownMove(GM_PASS); }
GM_HLE_VOID(fn_2_49430, A(0), BG_SIZE) { bg_finalizeState_SwitchAutoScrDownMove(GM_PASS); }
GM_HLE_VOID(fn_2_49440, A(0), BG_SIZE) { bg_executeState_SwitchAutoScrDownMove(GM_PASS); }
GM_HLE_VOID(finalUpdate__12dBaseActor_cFv, A(0), BG_SIZE) { bg_finalUpdate(GM_PASS); }
GM_HLE_INT (GetActorType__12dBaseActor_cFv, A(0), BG_SIZE) { bg_GetActorType(GM_PASS); }
GM_HLE_VOID(funsuiMoveX__8dActor_cFv, A(0), BG_SIZE) { bg_funsuiMoveX(GM_PASS); }
GM_HLE_VOID(setCarryFall__8dActor_cFP8dActor_ci, A(0), BG_SIZE) { bg_setCarryFall(GM_PASS); }
GM_HLE_INT (isSpinLiftUpEnable__8dActor_cFv, A(0), BG_SIZE) { bg_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_INT (getPlrNo__8dActor_cFv, A(0), BG_SIZE) { bg_getPlrNo(GM_PASS); }
GM_HLE_INT (vf68__8dActor_cFP9dBg_ctr_c, A(0), BG_SIZE) { bg_vf68(GM_PASS); }
GM_HLE_INT (fn_2_49540, A(0), BG_SIZE) { bg_dtor(GM_PASS); }
GM_HLE_INT (fn_2_496A0, A(0), BG_SIZE) { bg_m3d_scnLeaf_getType_6e50(GM_PASS); }
GM_HLE_VOID(fn_2_496B0, A(0), BG_SIZE) { bg_thunk_b6e60(GM_PASS); }
GM_HLE_VOID(fn_2_496C0, A(0), BG_SIZE) { bg_thunk_b6e70(GM_PASS); }
GM_HLE_VOID(fn_2_496D0, A(0), BG_SIZE) { bg_thunk_b6e80(GM_PASS); }
GM_HLE_VOID(fn_2_496E0, A(0), BG_SIZE) { bg_thunk_b6e90(GM_PASS); }
GM_HLE_VOID(fn_2_496F0, A(0), BG_SIZE) { bg_noop_b6ea0(GM_PASS); }
GM_HLE_VOID(fn_2_49700, A(0), BG_SIZE) { bg_noop_b6eb0(GM_PASS); }
GM_HLE_VOID(fn_2_49710, A(0), BG_SIZE) { bg_sinit(GM_PASS); }
GM_HLE_INT (fn_2_4A030, A(0), AS_SIZE) { as_build(GM_PASS); }
GM_HLE_INT (fn_2_4A0F0, A(0), AS_SIZE) { as_mvt1340_dtor(GM_PASS); }
GM_HLE_INT (fn_2_4A130, A(0), AS_SIZE) { as_mvt1328_dtor(GM_PASS); }
GM_HLE_INT (fn_2_4A170, A(0), AS_SIZE) { as_create(GM_PASS); }
GM_HLE_INT (fn_2_4A290, A(0), AS_SIZE) { as_execute(GM_PASS); }
GM_HLE_VOID(fn_2_4A360, A(0), AS_SIZE) { as_memberVcall16(GM_PASS); }
GM_HLE_VOID(fn_2_4A380, A(0), AS_SIZE) { as_memberVcall40(GM_PASS); }
GM_HLE_INT (fn_2_4A3A0, A(0), AS_SIZE) { as_draw(GM_PASS); }
GM_HLE_INT (fn_2_4A3D0, A(0), AS_SIZE) { as_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_4A400, A(0), AS_SIZE) { as_mvt1328_C(GM_PASS); }
GM_HLE_VOID(fn_2_4A4D0, A(0), AS_SIZE) { as_calcModel(GM_PASS); }
GM_HLE_VOID(fn_2_4A5B0, A(0), AS_SIZE) { as_createModel(GM_PASS); }
GM_HLE_INT (fn_2_4A700, A(0), AS_SIZE) { as_searchLinked(GM_PASS); }
GM_HLE_VOID(fn_2_4A7C0, A(0), AS_SIZE) { as_blockResult(GM_PASS); }
GM_HLE_VOID(fn_2_4A8C0, A(0), AS_SIZE) { as_b8070(GM_PASS); }
GM_HLE_VOID(fn_2_4A9A0, A(0), AS_SIZE) { as_setTexFrame(GM_PASS); }
GM_HLE_VOID(fn_2_4AAB0, A(0), AS_SIZE) { as_checkAbove(GM_PASS); }
GM_HLE_VOID(fn_2_4AAC8, A(0), AS_SIZE) { as_noop_b8278(GM_PASS); }
GM_HLE_VOID(fn_2_4AAD0, A(0), AS_SIZE) { as_checkBelow(GM_PASS); }
GM_HLE_VOID(fn_2_4AAE8, A(0), AS_SIZE) { as_noop_b8298(GM_PASS); }
GM_HLE_VOID(fn_2_4AAF0, A(0), AS_SIZE) { as_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_4AB00, A(0), AS_SIZE) { as_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_4AB10, A(0), AS_SIZE) { as_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_4AB20, A(0), AS_SIZE) { as_initializeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_2_4AB30, A(0), AS_SIZE) { as_finalizeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_2_4AB70, A(0), AS_SIZE) { as_executeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_2_4AC30, A(0), AS_SIZE) { as_noop_b83e0(GM_PASS); }
GM_HLE_VOID(fn_2_4AC40, A(0), AS_SIZE) { as_noop_b83f0(GM_PASS); }
GM_HLE_VOID(fn_2_4AC50, A(0), AS_SIZE) { as_noop_b8400(GM_PASS); }
GM_HLE_VOID(fn_2_4AC60, A(0), AS_SIZE) { as_noop_b8410(GM_PASS); }
GM_HLE_VOID(fn_2_4AC70, A(0), AS_SIZE) { as_noop_b8420(GM_PASS); }
GM_HLE_VOID(fn_2_4AC80, A(0), AS_SIZE) { as_noop_b8430(GM_PASS); }
GM_HLE_INT (fn_2_4AC90, A(0), AS_SIZE) { as_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_4AD30, A(0), AS_SIZE) { as_mvt1328_14(GM_PASS); }
GM_HLE_VOID(fn_2_4AD40, A(0), AS_SIZE) { as_mvt1328_10(GM_PASS); }
GM_HLE_VOID(fn_2_4AD50, A(0), AS_SIZE) { as_mvt1340_C(GM_PASS); }
GM_HLE_VOID(fn_2_4AD60, A(0), AS_SIZE) { as_sinit(GM_PASS); }
GM_HLE_INT (fn_2_4B0A0, A(0), AW_SIZE) { aw_build(GM_PASS); }
GM_HLE_INT (fn_2_4B150, A(0), AW_SIZE) { aw_m3d_banm_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_4B1B0, A(0), AW_SIZE) { aw_create(GM_PASS); }
GM_HLE_VOID(fn_2_4B250, A(0), AW_SIZE) { aw_createModel(GM_PASS); }
GM_HLE_INT (fn_2_4B340, A(0), AW_SIZE) { aw_execute(GM_PASS); }
GM_HLE_INT (fn_2_4B3A0, A(0), AW_SIZE) { aw_draw(GM_PASS); }
GM_HLE_VOID(fn_2_4B440, A(0), AW_SIZE) { aw_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_4B450, A(0), AW_SIZE) { aw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_4B4C0, A(0), AW_SIZE) { aw_setAnim(GM_PASS); }
GM_HLE_VOID(fn_2_4B540, A(0), AW_SIZE) { aw_calc(GM_PASS); }
GM_HLE_VOID(fn_2_4B5A0, A(0), AW_SIZE) { aw_calcSpeedUp(GM_PASS); }
GM_HLE_VOID(fn_2_4B5D0, A(0), AW_SIZE) { aw_calcSpeedDown(GM_PASS); }
GM_HLE_VOID(fn_2_4B600, A(0), AW_SIZE) { aw_calcSpeedRight(GM_PASS); }
GM_HLE_VOID(fn_2_4B630, A(0), AW_SIZE) { aw_calcSpeedLeft(GM_PASS); }
GM_HLE_INT (fn_2_4B660, A(0), AW_SIZE) { aw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_4B6F0, A(0), AW_SIZE) { aw_m3d_banm_getType_8ea0(GM_PASS); }
GM_HLE_INT (fn_2_4B700, A(0), BNM_SIZE) { bnm_build(GM_PASS); }
GM_HLE_INT (fn_2_4B750, A(0), BNM_SIZE) { bnm_create(GM_PASS); }
GM_HLE_INT (fn_2_4B790, A(0), BNM_SIZE) { bnm_execute(GM_PASS); }
GM_HLE_INT (fn_2_4B7B0, A(0), BNM_SIZE) { bnm_draw(GM_PASS); }
GM_HLE_VOID(fn_2_4B7C0, A(0), BNM_SIZE) { bnm_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_4B7D0, A(0), BNM_SIZE) { bnm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_4B7E0, A(0), BNM_SIZE) { bnm_pick(GM_PASS); }
GM_HLE_INT (fn_2_4B7F0, A(0), BNM_SIZE) { bnm_b8fa0(GM_PASS); }
GM_HLE_INT (fn_2_4B8C0, A(0), BNM_SIZE) { bnm_b9070(GM_PASS); }
GM_HLE_INT (fn_2_4B980, A(0), BNM_SIZE) { bnm_wrap(GM_PASS); }
GM_HLE_INT (fn_2_4B9B0, A(0), BNM_SIZE) { bnm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_4BA10, A(0), BTG_SIZE) { btg_build(GM_PASS); }
GM_HLE_VOID(fn_2_4BA60, A(0), BTG_SIZE) { btg_create(GM_PASS); }
GM_HLE_INT (fn_2_4BAF0, A(0), BTG_SIZE) { btg_execute(GM_PASS); }
GM_HLE_INT (fn_2_4BB20, A(0), BTG_SIZE) { btg_draw(GM_PASS); }
GM_HLE_INT (fn_2_4BB30, A(0), BTG_SIZE) { btg_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_4BB40, A(0), BTG_SIZE) { btg_searchActor(GM_PASS); }
GM_HLE_VOID(fn_2_4BB90, A(0), BTG_SIZE) { btg_initializeState_DemoStart_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_4BBA0, A(0), BTG_SIZE) { btg_finalizeState_DemoStart_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_4BBB0, A(0), BTG_SIZE) { btg_executeState_DemoStart_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_4BC30, A(0), BTG_SIZE) { btg_initializeState_DemoStart_SoundStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_4BC50, A(0), BTG_SIZE) { btg_finalizeState_DemoStart_SoundStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_4BC60, A(0), BTG_SIZE) { btg_executeState_DemoStart_SoundStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_4BD00, A(0), BTG_SIZE) { btg_initializeState_DemoStart_SoundEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_4BD10, A(0), BTG_SIZE) { btg_finalizeState_DemoStart_SoundEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_4BD20, A(0), BTG_SIZE) { btg_executeState_DemoStart_SoundEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_4BD30, A(0), BTG_SIZE) { btg_initializeState_DemoStart_End(GM_PASS); }
GM_HLE_VOID(fn_2_4BD40, A(0), BTG_SIZE) { btg_finalizeState_DemoStart_End(GM_PASS); }
GM_HLE_VOID(fn_2_4BD50, A(0), BTG_SIZE) { btg_executeState_DemoStart_End(GM_PASS); }
GM_HLE_INT (fn_2_4BD60, A(0), BTG_SIZE) { btg_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_4BDC0, A(0), BTG_SIZE) { btg_sinit(GM_PASS); }
GM_HLE_INT (fn_2_4C280, A(0), BTK_SIZE) { btk_build(GM_PASS); }
GM_HLE_VOID(fn_2_4C340, A(0), BTK_SIZE) { btk_createModel(GM_PASS); }
GM_HLE_VOID(fn_2_4C500, A(0), BTK_SIZE) { btk_calcModel(GM_PASS); }
GM_HLE_VOID(fn_2_4C5E0, A(0), BTK_SIZE) { btk_setAnim(GM_PASS); }
GM_HLE_INT (fn_2_4C6C0, A(0), BTK_SIZE) { btk_create(GM_PASS); }
GM_HLE_INT (fn_2_4C700, A(0), BTK_SIZE) { btk_execute(GM_PASS); }
GM_HLE_INT (fn_2_4C7B0, A(0), BTK_SIZE) { btk_draw(GM_PASS); }
GM_HLE_INT (fn_2_4C810, A(0), BTK_SIZE) { btk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_4C820, A(0), BTK_SIZE) { btk_getLookatPos(GM_PASS); }
GM_HLE_INT (fn_2_4C8D0, A(0), BTK_SIZE) { btk_dtor(GM_PASS); }
GM_HLE_INT (fn_2_4C970, A(0), BTI_SIZE) { bti_build(GM_PASS); }
GM_HLE_INT (fn_2_4CA80, A(0), BTI_SIZE) { bti_create(GM_PASS); }
GM_HLE_INT (fn_2_4CAE0, A(0), BTI_SIZE) { bti_execute(GM_PASS); }
GM_HLE_INT (fn_2_4CB10, A(0), BTI_SIZE) { bti_draw(GM_PASS); }
GM_HLE_INT (fn_2_4CC30, A(0), BTI_SIZE) { bti_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_4CC40, A(0), BTI_SIZE) { bti_createModel(GM_PASS); }
GM_HLE_VOID(fn_2_4CE30, A(0), BTI_SIZE) { bti_ba5e0(GM_PASS); }
GM_HLE_VOID(fn_2_4CF10, A(0), BTI_SIZE) { bti_initializeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_2_4CF70, A(0), BTI_SIZE) { bti_finalizeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_2_4CF80, A(0), BTI_SIZE) { bti_executeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_2_4D010, A(0), BTI_SIZE) { bti_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_4D020, A(0), BTI_SIZE) { bti_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_4D030, A(0), BTI_SIZE) { bti_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_4D080, A(0), BTI_SIZE) { bti_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_4D180, A(0), BTI_SIZE) { bti_sinit(GM_PASS); }
GM_HLE_INT (fn_2_4D4C0, A(0), BN_SIZE) { bn_build(GM_PASS); }
GM_HLE_INT (fn_2_4D530, A(0), BN_SIZE) { bn_create(GM_PASS); }
GM_HLE_VOID(fn_2_4D660, A(0), BN_SIZE) { bn_noop_bae10(GM_PASS); }
GM_HLE_VOID(fn_2_4D670, A(0), BN_SIZE) { bn_createModel(GM_PASS); }
GM_HLE_INT (fn_2_4D720, A(0), BN_SIZE) { bn_execute(GM_PASS); }
GM_HLE_INT (fn_2_4D780, A(0), BN_SIZE) { bn_draw(GM_PASS); }
GM_HLE_VOID(fn_2_4D880, A(0), BN_SIZE) { bn_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_4D890, A(0), BN_SIZE) { bn_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_4D8F0, A(0), BN_SIZE) { bn_calcOffset(GM_PASS); }
GM_HLE_VOID(fn_2_4D9B0, A(0), BN_SIZE) { bn_playSound(GM_PASS); }
GM_HLE_VOID(fn_2_4DA50, A(0), BN_SIZE) { bn_checkBelt(GM_PASS); }
GM_HLE_VOID(fn_2_4DBA0, A(0), BN_SIZE) { bn_checkUnit(GM_PASS); }
GM_HLE_VOID(fn_2_4DD40, A(0), BN_SIZE) { bn_bb4f0(GM_PASS); }
GM_HLE_INT (fn_2_4DDD0, A(0), BN_SIZE) { bn_allocArray(GM_PASS); }
GM_HLE_VOID(fn_2_4DF40, A(0), BN_SIZE) { bn_bb6f0(GM_PASS); }
GM_HLE_INT (fn_2_4E060, A(0), BN_SIZE) { bn_wrapIndex(GM_PASS); }
GM_HLE_VOID(fn_2_4E090, A(0), BN_SIZE) { bn_initializeState_MoveAttach(GM_PASS); }
GM_HLE_VOID(fn_2_4E0A0, A(0), BN_SIZE) { bn_finalizeState_MoveAttach(GM_PASS); }
GM_HLE_VOID(fn_2_4E0B0, A(0), BN_SIZE) { bn_executeState_MoveAttach(GM_PASS); }
GM_HLE_INT (fn_2_4E1C0, A(0), BN_SIZE) { bn_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_4E240, A(0), BN_SIZE) { bn_sinit(GM_PASS); }
GM_HLE_INT (fn_2_4E4D0, A(0), BC_SIZE) { bc_build(GM_PASS); }
GM_HLE_INT (fn_2_4E520, A(0), BC_SIZE) { bc_create(GM_PASS); }
GM_HLE_INT (fn_2_4E5A0, A(0), BC_SIZE) { bc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_4E600, A(0), IB_SIZE) { ib_build(GM_PASS); }
GM_HLE_VOID(fn_2_4E6B0, A(0), IB_SIZE) { ib_initScaleAngle(GM_PASS); }
GM_HLE_INT (fn_2_4E6E0, A(0), IB_SIZE) { ib_create(GM_PASS); }
GM_HLE_VOID(fn_2_4E750, A(0), IB_SIZE) { ib_createModel(GM_PASS); }
GM_HLE_INT (fn_2_4E940, A(0), IB_SIZE) { ib_execute(GM_PASS); }
GM_HLE_VOID(fn_2_4E9A0, A(0), IB_SIZE) { ib_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_4E9B0, A(0), IB_SIZE) { ib_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_4EA30, A(0), IB_SIZE) { ib_calcModel(GM_PASS); }
GM_HLE_INT (fn_2_4EB10, A(0), IB_SIZE) { ib_draw(GM_PASS); }
GM_HLE_VOID(fn_2_4EB50, A(0), IB_SIZE) { ib_animFrame(GM_PASS); }
GM_HLE_VOID(fn_2_4EC50, A(0), IB_SIZE) { ib_initializeState_WaitForLeader(GM_PASS); }
GM_HLE_VOID(fn_2_4ED80, A(0), IB_SIZE) { ib_finalizeState_WaitForLeader(GM_PASS); }
GM_HLE_VOID(fn_2_4ED90, A(0), IB_SIZE) { ib_executeState_WaitForLeader(GM_PASS); }
GM_HLE_VOID(fn_2_4EEE0, A(0), IB_SIZE) { ib_initializeState_WaitReady(GM_PASS); }
GM_HLE_VOID(fn_2_4EEF0, A(0), IB_SIZE) { ib_finalizeState_WaitReady(GM_PASS); }
GM_HLE_VOID(fn_2_4EF00, A(0), IB_SIZE) { ib_executeState_WaitReady(GM_PASS); }
GM_HLE_VOID(fn_2_4EF50, A(0), IB_SIZE) { ib_noop_bc700(GM_PASS); }
GM_HLE_VOID(fn_2_4EF60, A(0), IB_SIZE) { ib_initializeState_WaitForNormal(GM_PASS); }
GM_HLE_VOID(fn_2_4EF70, A(0), IB_SIZE) { ib_finalizeState_WaitForNormal(GM_PASS); }
GM_HLE_VOID(fn_2_4EF80, A(0), IB_SIZE) { ib_executeState_WaitForNormal(GM_PASS); }
GM_HLE_VOID(fn_2_4F250, A(0), IB_SIZE) { ib_initializeState_MoveRightLeader(GM_PASS); }
GM_HLE_VOID(fn_2_4F260, A(0), IB_SIZE) { ib_finalizeState_MoveRightLeader(GM_PASS); }
GM_HLE_VOID(fn_2_4F270, A(0), IB_SIZE) { ib_executeState_MoveRightLeader(GM_PASS); }
GM_HLE_VOID(fn_2_4F3D0, A(0), IB_SIZE) { ib_initializeState_MoveRightNormal(GM_PASS); }
GM_HLE_VOID(fn_2_4F3E0, A(0), IB_SIZE) { ib_finalizeState_MoveRightNormal(GM_PASS); }
GM_HLE_VOID(fn_2_4F3F0, A(0), IB_SIZE) { ib_executeState_MoveRightNormal(GM_PASS); }
GM_HLE_VOID(fn_2_4F560, A(0), IB_SIZE) { ib_initializeState_MoveLeftLeader(GM_PASS); }
GM_HLE_VOID(fn_2_4F570, A(0), IB_SIZE) { ib_finalizeState_MoveLeftLeader(GM_PASS); }
GM_HLE_VOID(fn_2_4F580, A(0), IB_SIZE) { ib_executeState_MoveLeftLeader(GM_PASS); }
GM_HLE_VOID(fn_2_4F6E0, A(0), IB_SIZE) { ib_initializeState_MoveLeftNormal(GM_PASS); }
GM_HLE_VOID(fn_2_4F6F0, A(0), IB_SIZE) { ib_finalizeState_MoveLeftNormal(GM_PASS); }
GM_HLE_VOID(fn_2_4F700, A(0), IB_SIZE) { ib_executeState_MoveLeftNormal(GM_PASS); }
GM_HLE_VOID(fn_2_4F870, A(0), IB_SIZE) { ib_nodeMatrix(GM_PASS); }
GM_HLE_INT (fn_2_4F8F0, A(0), IB_SIZE) { ib_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_4F990, A(0), IB_SIZE) { ib_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_50080, A(0), IBM_SIZE) { ibm_build(GM_PASS); }
GM_HLE_VOID(fn_2_500B0, A(0), IBM_SIZE) { ibm_ctor(GM_PASS); }
GM_HLE_INT (fn_2_50160, A(0), IBM_SIZE) { ibm_stateMgr_dtor_d910(GM_PASS); }
GM_HLE_INT (fn_2_501D0, A(0), IBM_SIZE) { ibm_stateMgr_dtor_d980(GM_PASS); }
GM_HLE_INT (fn_2_50230, A(0), IBM_SIZE) { ibm_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_50270, A(0), IBM_SIZE) { ibm_state_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_502B0, A(0), IBM_SIZE) { ibm_create(GM_PASS); }
GM_HLE_INT (fn_2_50360, A(0), IBM_SIZE) { ibm_execute(GM_PASS); }
GM_HLE_INT (fn_2_50400, A(0), IBM_SIZE) { ibm_draw(GM_PASS); }
GM_HLE_INT (fn_2_50410, A(0), IBM_SIZE) { ibm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_50460, A(0), IBM_SIZE) { ibm_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_50470, A(0), IBM_SIZE) { ibm_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_50480, A(0), IBM_SIZE) { ibm_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_50490, A(0), IBM_SIZE) { ibm_bdc40(GM_PASS); }
GM_HLE_INT (fn_2_504E0, A(0), IBM_SIZE) { ibm_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_50560, A(0), IBM_SIZE) { ibm_mgrVcall16(GM_PASS); }
GM_HLE_VOID(fn_2_50570, A(0), IBM_SIZE) { ibm_mgrVcall24(GM_PASS); }
GM_HLE_INT (fn_2_50580, A(0), IBM_SIZE) { ibm_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_505E0, A(0), IBM_SIZE) { ibm_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_505F0, A(0), IBM_SIZE) { ibm_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_50610, A(0), IBM_SIZE) { ibm_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_50630, A(0), IBM_SIZE) { ibm_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_50650, A(0), IBM_SIZE) { ibm_mgrVcall12(GM_PASS); }
GM_HLE_VOID(fn_2_50660, A(0), IBM_SIZE) { ibm_mgrVcall20(GM_PASS); }
GM_HLE_VOID(fn_2_50670, A(0), IBM_SIZE) { ibm_mgrVcall28(GM_PASS); }
GM_HLE_VOID(fn_2_50680, A(0), IBM_SIZE) { ibm_mgrVcall32(GM_PASS); }
GM_HLE_VOID(fn_2_50690, A(0), IBM_SIZE) { ibm_mgrVcall36(GM_PASS); }
GM_HLE_VOID(fn_2_506A0, A(0), IBM_SIZE) { ibm_mgrVcall40(GM_PASS); }
GM_HLE_VOID(fn_2_506B0, A(0), IBM_SIZE) { ibm_mgrVcall44(GM_PASS); }
GM_HLE_VOID(fn_2_50750, A(0), IBM_SIZE) { ibm_sinit(GM_PASS); }
GM_HLE_INT (fn_2_50950, A(0), BSH_SIZE) { bsh_build(GM_PASS); }
GM_HLE_INT (fn_2_509E0, A(0), BSH_SIZE) { bsh_colliderDtor(GM_PASS); }
GM_HLE_INT (fn_2_50A40, A(0), BSH_SIZE) { bsh_create(GM_PASS); }
GM_HLE_INT (fn_2_50B30, A(0), BSH_SIZE) { bsh_execute(GM_PASS); }
GM_HLE_INT (fn_2_50B80, A(0), BSH_SIZE) { bsh_draw(GM_PASS); }
GM_HLE_INT (fn_2_50C10, A(0), BSH_SIZE) { bsh_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_50C20, A(0), BSH_SIZE) { bsh_calcModel(GM_PASS); }
GM_HLE_VOID(fn_2_50D40, A(0), BSH_SIZE) { bsh_createModel(GM_PASS); }
GM_HLE_VOID(fn_2_50EE0, A(0), BSH_SIZE) { bsh_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_50EF0, A(0), BSH_SIZE) { bsh_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_50F00, A(0), BSH_SIZE) { bsh_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_50F10, A(0), BSH_SIZE) { bsh_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_50FA0, A(0), BSH_SIZE) { bsh_sinit(GM_PASS); }
GM_HLE_INT (fn_2_51230, A(0), BSH_SIZE) { bsh_stateIf2A98_dtor(GM_PASS); }
GM_HLE_INT (fn_2_51270, A(0), BHM_SIZE) { bhm_build(GM_PASS); }
GM_HLE_INT (fn_2_512D0, A(0), BHM_SIZE) { bhm_create(GM_PASS); }
GM_HLE_INT (fn_2_51350, A(0), BHM_SIZE) { bhm_execute(GM_PASS); }
GM_HLE_INT (fn_2_51380, A(0), BHM_SIZE) { bhm_draw(GM_PASS); }
GM_HLE_VOID(fn_2_51390, A(0), BHM_SIZE) { bhm_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_513A0, A(0), BHM_SIZE) { bhm_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_513B0, A(0), BHM_SIZE) { bhm_createFlower(GM_PASS); }
GM_HLE_INT (fn_2_51470, A(0), BHM_SIZE) { bhm_searchChild(GM_PASS); }
GM_HLE_VOID(fn_2_51488, A(0), BHM_SIZE) { bhm_noop_bec38(GM_PASS); }
GM_HLE_INT (fn_2_51490, A(0), BHM_SIZE) { bhm_bec40(GM_PASS); }
GM_HLE_VOID(fn_2_51520, A(0), BHM_SIZE) { bhm_checkGround(GM_PASS); }
GM_HLE_INT (fn_2_516A0, A(0), BHM_SIZE) { bhm_playerCheck(GM_PASS); }
GM_HLE_VOID(fn_2_51710, A(0), BHM_SIZE) { bhm_railPoint(GM_PASS); }
GM_HLE_VOID(fn_2_517D0, A(0), BHM_SIZE) { bhm_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_517E0, A(0), BHM_SIZE) { bhm_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_517F0, A(0), BHM_SIZE) { bhm_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_51840, A(0), BHM_SIZE) { bhm_initializeState_None(GM_PASS); }
GM_HLE_VOID(fn_2_51850, A(0), BHM_SIZE) { bhm_finalizeState_None(GM_PASS); }
GM_HLE_VOID(fn_2_51860, A(0), BHM_SIZE) { bhm_executeState_None(GM_PASS); }
GM_HLE_VOID(fn_2_51870, A(0), BHM_SIZE) { bhm_initializeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_51930, A(0), BHM_SIZE) { bhm_finalizeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_51940, A(0), BHM_SIZE) { bhm_executeState_Waki(GM_PASS); }
GM_HLE_INT (fn_2_51B10, A(0), BHM_SIZE) { bhm_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_51B70, A(0), BHM_SIZE) { bhm_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_51E20, A(0), BHM_SIZE) { bhm_initIdLink(GM_PASS); }
GM_HLE_INT (fn_2_51FC0, A(0), CR_SIZE) { cr_build(GM_PASS); }
GM_HLE_INT (fn_2_52030, A(0), CR_SIZE) { cr_create(GM_PASS); }
GM_HLE_INT (fn_2_52080, A(0), CR_SIZE) { cr_execute(GM_PASS); }
GM_HLE_INT (fn_2_520D0, A(0), CR_SIZE) { cr_draw(GM_PASS); }
GM_HLE_INT (fn_2_52100, A(0), CR_SIZE) { cr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_52110, A(0), CR_SIZE) { cr_calcModel(GM_PASS); }
GM_HLE_VOID(fn_2_521F0, A(0), CR_SIZE) { cr_checkDelete(GM_PASS); }
GM_HLE_VOID(fn_2_5221C, A(0), CR_SIZE) { cr_noop_bf9cc(GM_PASS); }
GM_HLE_VOID(fn_2_52220, A(0), CR_SIZE) { cr_createModel(GM_PASS); }
GM_HLE_VOID(fn_2_522D0, A(0), CR_SIZE) { cr_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_522E0, A(0), CR_SIZE) { cr_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_522F0, A(0), CR_SIZE) { cr_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_52330, A(0), CR_SIZE) { cr_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_523B0, A(0), CR_SIZE) { cr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_52640, A(0), BCO_SIZE) { bco_build(GM_PASS); }
GM_HLE_INT (fn_2_52690, A(0), BCO_SIZE) { bco_create(GM_PASS); }
GM_HLE_INT (fn_2_52750, A(0), BCO_SIZE) { bco_execute(GM_PASS); }
GM_HLE_INT (fn_2_52820, A(0), BCO_SIZE) { bco_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_52830, A(0), BCO_SIZE) { bco_playerFlag(GM_PASS); }
GM_HLE_INT (fn_2_528A0, A(0), BCO_SIZE) { bco_dtor(GM_PASS); }
GM_HLE_INT (fn_2_52900, A(0), BGR_SIZE) { bgr_build(GM_PASS); }
GM_HLE_INT (fn_2_52950, A(0), BGR_SIZE) { bgr_create(GM_PASS); }
GM_HLE_INT (fn_2_52960, A(0), BGR_SIZE) { bgr_execute(GM_PASS); }
GM_HLE_INT (fn_2_52970, A(0), BGR_SIZE) { bgr_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_52980, A(0), BGR_SIZE) { bgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_529E0, A(0), BLT_SIZE) { blt_build(GM_PASS); }
GM_HLE_INT (fn_2_52AE0, A(0), BLT_SIZE) { blt_stateDtor(GM_PASS); }
GM_HLE_VOID(fn_2_52B50, A(0), BLT_SIZE) { blt_createModel(GM_PASS); }
GM_HLE_INT (fn_2_52D00, A(0), BLT_SIZE) { blt_create(GM_PASS); }
GM_HLE_VOID(fn_2_52EB0, A(0), BLT_SIZE) { blt_getRange(GM_PASS); }
GM_HLE_INT (fn_2_52EC0, A(0), BLT_SIZE) { blt_execute(GM_PASS); }
GM_HLE_VOID(fn_2_52F90, A(0), BLT_SIZE) { blt_draw(GM_PASS); }
GM_HLE_INT (fn_2_53040, A(0), BLT_SIZE) { blt_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_53070, A(0), BLT_SIZE) { blt_setAngle(GM_PASS); }
GM_HLE_VOID(fn_2_530B0, A(0), BLT_SIZE) { blt_noop_c0860(GM_PASS); }
GM_HLE_VOID(fn_2_530C0, A(0), BLT_SIZE) { blt_calcAngle(GM_PASS); }
GM_HLE_INT (fn_2_53120, A(0), BLT_SIZE) { blt_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_531E0, A(0), BLT_SIZE) { blt_sinit(GM_PASS); }
GM_HLE_INT (fn_2_533D0, A(0), BLT_SIZE) { blt_c0b80(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj01)
   The functions that work on the object and the pointers in it alone (no calls - tail calls included -, no loops, no stores
   to fixed addresses: the empty ones, most states' initializes and finalizes, the dActor_c virtuals'
   copies, the bubble's speed steps, the managers' small draws / deletes) over a scratch object
   whose words are small numbers or pointers into the scratch (the low 128 KB, where a small number
   used as a pointer lands, compared and put back too); run once from the background liquid's
   execute (no stock input creates one: run with RT_WARP=3,0,0,0, 4-1). Not here: what needs the
   models, the sounds, the background, the players and the state machines. */
#define O1_SCRATCH          0x80380000u
#define O1_SCRATCH_LEN      0x2000
#define O1_S_PTR            (O1_SCRATCH + 0x1FF0)
#define O1_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O1_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O1_LOWMEM_LEN       0x20000
static const gm_test_t o1_tests[] = {
    GM_TEST(fn_2_46C30, 0, ""), GM_TEST(fn_2_48320, 0, "i"), GM_TEST(fn_2_48770, 0, ""), GM_TEST(fn_2_48780, 0, ""),
    GM_TEST(fn_2_48790, 0, ""), GM_TEST(fn_2_487A0, 0, ""), GM_TEST(fn_2_487B0, 0, ""), GM_TEST(fn_2_48960, 0, ""),
    GM_TEST(fn_2_48970, 0, ""), GM_TEST(fn_2_48B80, 0, ""), GM_TEST(fn_2_48F60, 0, ""), GM_TEST(fn_2_49050, 0, ""),
    GM_TEST(fn_2_49060, 0, ""), GM_TEST(fn_2_49130, 0, ""), GM_TEST(fn_2_49150, 0, ""), GM_TEST(fn_2_49250, 0, ""),
    GM_TEST(fn_2_49320, 0, ""), GM_TEST(fn_2_49330, 0, ""), GM_TEST(fn_2_49410, 0, ""), GM_TEST(fn_2_49430, 0, ""),
    GM_TEST(finalUpdate__12dBaseActor_cFv, 0, ""), GM_TEST(GetActorType__12dBaseActor_cFv, 0, ""), GM_TEST(funsuiMoveX__8dActor_cFv, 0, ""), GM_TEST(setCarryFall__8dActor_cFP8dActor_ci, 0, ""),
    GM_TEST(isSpinLiftUpEnable__8dActor_cFv, 0, ""), GM_TEST(getPlrNo__8dActor_cFv, 0, ""), GM_TEST(vf68__8dActor_cFP9dBg_ctr_c, 0, ""), GM_TEST(fn_2_496A0, 0, ""),
    GM_TEST(fn_2_496F0, 0, ""), GM_TEST(fn_2_49700, 0, ""), GM_TEST(fn_2_4AAC8, 0, ""), GM_TEST(fn_2_4AAE8, 0, ""),
    GM_TEST(fn_2_4AAF0, 0, ""), GM_TEST(fn_2_4AB00, 0, ""), GM_TEST(fn_2_4AB20, 0, ""), GM_TEST(fn_2_4AB30, 0, "ii"),
    GM_TEST(fn_2_4AC30, 0, ""), GM_TEST(fn_2_4AC40, 0, ""), GM_TEST(fn_2_4AC50, 0, ""), GM_TEST(fn_2_4AC60, 0, ""),
    GM_TEST(fn_2_4AC70, 0, ""), GM_TEST(fn_2_4AC80, 0, ""), GM_TEST(fn_2_4AD30, 0, ""), GM_TEST(fn_2_4AD40, 0, ""),
    GM_TEST(fn_2_4AD50, 0, ""), GM_TEST(fn_2_4B440, 0, ""), GM_TEST(fn_2_4B5A0, 0, "ii"), GM_TEST(fn_2_4B5D0, 0, "ii"),
    GM_TEST(fn_2_4B600, 0, "ii"), GM_TEST(fn_2_4B630, 0, "ii"), GM_TEST(fn_2_4B6F0, 0, ""), GM_TEST(fn_2_4B750, 0, "ii"),
    GM_TEST(fn_2_4B790, 0, "i"), GM_TEST(fn_2_4B7B0, 0, ""), GM_TEST(fn_2_4B7C0, 0, ""), GM_TEST(fn_2_4B7D0, 0, ""),
    GM_TEST(fn_2_4B980, 0, "ii"), GM_TEST(fn_2_4BB20, 0, ""), GM_TEST(fn_2_4BB30, 0, ""), GM_TEST(fn_2_4BB90, 0, ""),
    GM_TEST(fn_2_4BBA0, 0, ""), GM_TEST(fn_2_4BC30, 0, "i"), GM_TEST(fn_2_4BC50, 0, ""), GM_TEST(fn_2_4BD00, 0, ""),
    GM_TEST(fn_2_4BD10, 0, ""), GM_TEST(fn_2_4BD20, 0, ""), GM_TEST(fn_2_4BD30, 0, ""), GM_TEST(fn_2_4BD40, 0, ""),
    GM_TEST(fn_2_4BD50, 0, ""), GM_TEST(fn_2_4C810, 0, ""), GM_TEST(fn_2_4CC30, 0, ""), GM_TEST(fn_2_4CF10, 0, "iP"),
    GM_TEST(fn_2_4CF70, 0, ""), GM_TEST(fn_2_4D010, 0, ""), GM_TEST(fn_2_4D020, 0, ""), GM_TEST(fn_2_4D660, 0, ""),
    GM_TEST(fn_2_4D880, 0, ""), GM_TEST(fn_2_4E060, 0, "i"), GM_TEST(fn_2_4E0A0, 0, ""), GM_TEST(fn_2_4E9A0, 0, ""),
    GM_TEST(fn_2_4ED80, 0, ""), GM_TEST(fn_2_4EEE0, 0, ""), GM_TEST(fn_2_4EEF0, 0, ""), GM_TEST(fn_2_4EF50, 0, ""),
    GM_TEST(fn_2_4EF60, 0, ""), GM_TEST(fn_2_4EF70, 0, ""), GM_TEST(fn_2_4F250, 0, ""), GM_TEST(fn_2_4F260, 0, ""),
    GM_TEST(fn_2_4F3D0, 0, ""), GM_TEST(fn_2_4F3E0, 0, ""), GM_TEST(fn_2_4F560, 0, ""), GM_TEST(fn_2_4F570, 0, ""),
    GM_TEST(fn_2_4F6E0, 0, ""), GM_TEST(fn_2_4F6F0, 0, ""), GM_TEST(fn_2_50400, 0, ""), GM_TEST(fn_2_50460, 0, ""),
    GM_TEST(fn_2_50470, 0, ""), GM_TEST(fn_2_50480, 0, ""), GM_TEST(fn_2_505E0, 0, "i"), GM_TEST(fn_2_50C10, 0, ""),
    GM_TEST(fn_2_50EE0, 0, ""), GM_TEST(fn_2_50EF0, 0, ""), GM_TEST(fn_2_50F00, 0, ""), GM_TEST(fn_2_51380, 0, ""),
    GM_TEST(fn_2_51390, 0, ""), GM_TEST(fn_2_513A0, 0, ""), GM_TEST(fn_2_51488, 0, ""), GM_TEST(fn_2_517D0, 0, ""),
    GM_TEST(fn_2_517E0, 0, ""), GM_TEST(fn_2_51840, 0, ""), GM_TEST(fn_2_51850, 0, ""), GM_TEST(fn_2_51860, 0, ""),
    GM_TEST(fn_2_51930, 0, ""), GM_TEST(fn_2_51E20, 0, "i"), GM_TEST(fn_2_52100, 0, ""), GM_TEST(fn_2_5221C, 0, ""),
    GM_TEST(fn_2_522D0, 0, ""), GM_TEST(fn_2_522E0, 0, ""), GM_TEST(fn_2_52820, 0, ""), GM_TEST(fn_2_52950, 0, ""),
    GM_TEST(fn_2_52960, 0, ""), GM_TEST(fn_2_52970, 0, ""), GM_TEST(fn_2_52EB0, 0, ""), GM_TEST(fn_2_530B0, 0, ""),
    GM_TEST(fn_2_533D0, 0, ""),
};
static void o1_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O1_SCRATCH_LEN; a += 4)
        gm_set_u32(O1_SCRATCH + a, gm_rand() % 2 ? O1_SCRATCH + (gm_rand() % O1_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o1_arg(char k) {
    if (k == 'P') return O1_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o1_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj01")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O1_SCRATCH, O1_SCRATCH_LEN, O1_LOWMEM, O1_LOWMEM_LEN };
    const gm_selftest_t t = { "obj01", o1_tests, (int)(sizeof o1_tests / sizeof *o1_tests), 300, r, 2, o1_randomize, o1_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== directed test (RT_TEST_SPAWN)
   RT_TEST_SPAWN="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]" (inert without the variable -
   obj-01, HANDOFF_obj-01.md): stage objects that no course places (their parents create them) or
   that a run doesn't reach, created beside player 1 once the game has shown <frame> frames - at
   player 1's position plus (dx, dy), layer 0, through dStageActor_c::create as a course's own
   actors are. <arc>: an Object archive the object needs and the course may not load, queued first
   (dResMng_c's QueueArcLoad, as the menus' tests load theirs) and waited for. Run every frame of a
   course from the stage scene's execute (gm_scenes_b.c's st_execute calls obj_test_spawn). A test of
   the code, not a game: an object outside its own course may find no rail, group or partner. */
#include <stdio.h>
#include <string.h>
#define TS_CREATE           0x80064610u /* dStageActor_c::create(profile, param, &pos, &angle, layer) */
#define TS_GET_PLAYER       0x8005F900u /* daPyMng_c::getPlayer(i) */
#define TS_ALLOC            0x801628C0u /* AllocateMemoryBlock(size): the game heap */
#define TS_RES_MNG          0x8042A038u /* (the dResMng_c pointer) */
#define TS_QUEUE_ARC_LOAD   0x800DF840u /* QueueArcLoad(dResMng's list, dir, name, 0) */
#define TS_ARCS_LOADING     0x800DF4E0u /* EnsureAllArcsAreLoaded(dResMng's list + 4): 0 once all are in */
#define TS_MAX              16
#define TS_BUF_LEN          (32 + 16 + 32 * TS_MAX) /* the position and angle, "Object", the archives' names */
#define TS_OBJ_DIR          "Object"
typedef struct { unsigned long long frame; uint32_t prof, param; float dx, dy; char arc[28]; int state; } ts_spawn_t;
static void ts_put_str(GM_CTX, uint32_t at, const char *s) {
    (void)ctx;
    do gm_set_u8(at++, (uint8_t)*s); while (*s++);
}
void obj_test_spawn(GM_CTX) {
    static int n = -1;
    static ts_spawn_t t[TS_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_SPAWN");
        while (e && *e && n < TS_MAX) {
            ts_spawn_t *s = &t[n];
            memset(s, 0, sizeof *s);
            if (sscanf(e, "%llu:%u:%x:%f:%f:%27[^;]", &s->frame, &s->prof, &s->param, &s->dx, &s->dy, s->arc) >= 5) n++;
            e = strchr(e, ';');
            if (e) e++;
        }
    }
    for (int i = 0; i < n; i++) {
        ts_spawn_t *s = &t[i];
        if (s->state == 3 || g_frames_presented < s->frame) continue;
        if (!buf) {
            buf = rt_gcall(ctx, base, TS_ALLOC, 1, TS_BUF_LEN);
            if (!buf) return;
            ts_put_str(GM_PASS, buf + 32, TS_OBJ_DIR);
        }
        if (s->state == 0 && s->arc[0]) {
            const uint32_t name = buf + 48 + 32 * (uint32_t)i;
            ts_put_str(GM_PASS, name, s->arc);
            rt_gcall(ctx, base, TS_QUEUE_ARC_LOAD, 4, gm_u32(TS_RES_MNG), buf + 32, name, 0);
            rt_log("test", "RT_TEST_SPAWN: the archive %s queued", s->arc);
            s->state = 1;
            continue;
        }
        if (s->state == 1 && rt_gcall(ctx, base, TS_ARCS_LOADING, 1, gm_u32(TS_RES_MNG) + 4)) continue;
        const uint32_t pl = rt_gcall(ctx, base, TS_GET_PLAYER, 1, 0);
        if (!pl) continue;
        gm_set_f32(buf + 0, gm_f32(pl + AC_POS_X) + s->dx);
        gm_set_f32(buf + 4, gm_f32(pl + AC_POS_Y) + s->dy);
        gm_set_f32(buf + 8, gm_f32(pl + AC_POS_Z));
        gm_set_u32(buf + 12, 0);
        gm_set_u32(buf + 16, 0);
        const uint32_t a = rt_gcall(ctx, base, TS_CREATE, 5, s->prof, s->param, buf, buf + 12, 0);
        rt_log("test", "RT_TEST_SPAWN: profile %u (param %08X) created at %.1f, %.1f: %08X", s->prof, s->param,
               gm_f32(buf + 0), gm_f32(buf + 4), a);
        s->state = 3;
    }
}
