/* gm_obj_18.c - d_basesNP's stage-object units (linked 0x808BB7B0-0x808C83FF), the profiles built
 * at 0x808BB7B0-0x808C7D20: daWakiTogetekkyu_c (WAKI_TOGETEKKYU), daWakiWoodBox_c
 * (AC_WAKI_WOODBOX), daWallinsectMgr_c (WALLINSECT_MGR), daWarpCannon_c (WARP_CANNON),
 * daWaterBubbleCannon_c (AC_WATER_BUBBLE_CANNON), daWaterBubbleParent_c (AC_WATER_BUBBLE_PARENT),
 * daWaterLift_c (WATER_LIFT), daWaterMove_c (AC_WATER_MOVE, AC_WATER_MOVE_REGULAR),
 * daWaterXinfinitMove_c (AC_WATER_XINFINITE_MOVE), daWaterAllRail_c (AC_WATERALL_RAIL),
 * daWireCircle_c (AC_WIRE_CIRCLE), daWireFoothold_c (AC_WIRE_FOOTHOLD), daWireMove_c
 * (AC_WIRE_MOVE), daWireRemocon_c (AC_WIRE_REMOCON), da2DPlayer_c (WM_2D_PLAYER), daWmAnchor_c
 * (WM_ANCHOR): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_obj-18.md). Functions that were in gm_bs_bases.c (the module's transliteration) or
 * recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daWakiTogetekkyu_c, daWallinsectMgr_c, daWireFoothold_c, daWmAnchor_c); the virtuals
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

#define WT_SIZE             928         /* daWakiTogetekkyu_c */
#define WW_SIZE             1312        /* daWakiWoodBox_c */
#define WM_SIZE             1320        /* daWallinsectMgr_c */
#define WC_SIZE             1704        /* daWarpCannon_c */
#define WBC_SIZE            1320        /* daWaterBubbleCannon_c */
#define WBP_SIZE            992         /* daWaterBubbleParent_c */
#define WL_SIZE             1392        /* daWaterLift_c */
#define WA_SIZE             1216        /* daWaterMove_c */
#define WXM_SIZE            107720      /* daWaterXinfinitMove_c */
#define WR_SIZE             107712      /* daWaterAllRail_c */
#define WI_SIZE             1304        /* daWireCircle_c */
#define WF_SIZE             1240        /* daWireFoothold_c */
#define WIM_SIZE            1384        /* daWireMove_c */
#define WIR_SIZE            1600        /* daWireRemocon_c */
#define W2P_SIZE            900         /* da2DPlayer_c */
#define WMA_SIZE            500         /* daWmAnchor_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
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
#define W2P_STATE           300         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define W2P_STATE_MGR       324         /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define AWMMAP_P            0x8042A18Cu /* daWmMap_c::m_instance */
#define CSSEQMNG_P          0x8042A1ACu /* dCsSeqMng_c::ms_instance */
#define DAPYMNG_C_MNUM      0x80429CA0u /* daPyMng_c::mNum */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DSTAGEACTORMGR_C_INSTANCE 0x80429D48u /* dStageActorMgr_c::instance */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_803073C0          0x803073C0u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80429D18          0x80429D18u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8076F390          0x8076F390u /* (by use) */
#define D_807B8900          0x807B8900u /* (by use) */
#define D_80818F50          0x80818F50u /* (by use) */
#define D_80818F70          0x80818F70u /* (by use) */
#define D_8085D6F0          0x8085D6F0u /* (by use) */
#define D_808BC2C0          0x808BC2C0u /* (by use) */
#define D_808BEDD0          0x808BEDD0u /* (by use) */
#define D_808C2A30          0x808C2A30u /* (by use) */
#define D_808C4F90          0x808C4F90u /* (by use) */
#define FN_WMA_C83E0        0x808C83E0u /* wma_c83e0 (a function pointer) */
#define FORCE_LIST_DTOR     0x80776060u /* dWmLib::ForceInCourseList_t::~ForceInCourseList_t, the COLLECTION_COIN unit's copy (gm_coin_course.c) */
#define F_0                 0x8093BD50u /* 0f */
#define F_0_00390625        0x8093BE50u /* 0.00390625f */
#define F_0_00390625_BEDC   0x8093BEDCu /* 0.00390625f */
#define F_0_00390625_BF50   0x8093BF50u /* 0.00390625f */
#define F_0_0625            0x8093BF30u /* 0.0625f */
#define F_0_125             0x8093BF34u /* 0.125f */
#define F_0_95              0x8093C0F8u /* 0.95f */
#define F_0_BD58            0x8093BD58u /* 0f */
#define F_0_BE10            0x8093BE10u /* 0f */
#define F_0_BE30            0x8093BE30u /* 0f */
#define F_0_BEA0            0x8093BEA0u /* 0f */
#define F_0_BFB0            0x8093BFB0u /* 0f */
#define F_0_C048            0x8093C048u /* 0f */
#define F_0_C0EC            0x8093C0ECu /* 0f */
#define F_0_C210            0x8093C210u /* 0f */
#define F_1                 0x8093BD44u /* 1f */
#define F_100               0x8093C200u /* 100f */
#define F_1_2               0x8093C120u /* 1.2f */
#define F_1_BD90            0x8093BD90u /* 1f */
#define F_1_BEB8            0x8093BEB8u /* 1f */
#define F_1_BF68            0x8093BF68u /* 1f */
#define F_1_BF94            0x8093BF94u /* 1f */
#define F_1_C038            0x8093C038u /* 1f */
#define F_1_C0E8            0x8093C0E8u /* 1f */
#define F_1_C214            0x8093C214u /* 1f */
#define F_2                 0x8093BD94u /* 2f */
#define F_240               0x8093BD40u /* 240f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_2_BE34            0x8093BE34u /* 2f */
#define F_2_BEE0            0x8093BEE0u /* 2f */
#define F_3                 0x8093BF54u /* 3f */
#define F_32                0x8093BD48u /* 32f */
#define F_4_1               0x8093C0F4u /* 4.1f */
#define F_5                 0x8093C068u /* 5f */
#define F_5500              0x8093C058u /* 5500f */
#define F_6000              0x8093BF44u /* 6000f */
#define F_64                0x8093BD4Cu /* 64f */
#define F_64_BE40           0x8093BE40u /* 64f */
#define F_8                 0x8093BD2Cu /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_8_B7A8            0x8042B7A8u /* 8f */
#define F_8_BF24            0x8093BF24u /* 8f */
#define F_8_BF48            0x8093BF48u /* 8f */
#define GAMEKEY_P           0x80429F50u /* dGameKey_c::m_instance */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define OBJ_INIT_G          0x8042CF84u /* (the static init's constant, as gm_py_demo.c names it) */
#define PY_CREATE_ITEM      0x80354E80u /* daPyMng_c::mCreateItem[4] */
#define PY_PLAYER_MODE      0x80354E70u /* daPyMng_c::mPlayerMode[4] */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */
#define VIDEO_P             0x8042A480u /* mVideo::m_video */
#define W2P_BSS_01D8        0x809A01D8u /* (da2DPlayer_c's bss, by use) */
#define W2P_BSS_0498        0x809A0498u /* (da2DPlayer_c's bss, by use) */
#define W2P_BSS_04B8        0x809A04B8u /* (da2DPlayer_c's bss, by use) */
#define W2P_BSS_04C0        0x809A04C0u /* (da2DPlayer_c's bss, by use) */
#define W2P_BSS_04E0        0x809A04E0u /* (da2DPlayer_c's bss, by use) */
#define W2P_DATA_1250       0x80981250u /* (da2DPlayer_c's data, by use) */
#define W2P_DATA_12AC       0x809812ACu /* (da2DPlayer_c's data, by use) */
#define W2P_DATA_12E8       0x809812E8u /* (da2DPlayer_c's data, by use) */
#define W2P_DATA_1350       0x80981350u /* (da2DPlayer_c's data, by use) */
#define W2P_DATA_1380       0x80981380u /* (da2DPlayer_c's data, by use) */
#define W2P_DATA_13B0       0x809813B0u /* (da2DPlayer_c's data, by use) */
#define W2P_DATA_13E0       0x809813E0u /* (da2DPlayer_c's data, by use) */
#define W2P_DATA_18F0       0x809818F0u /* (da2DPlayer_c's data, by use) */
#define W2P_DATA_1998       0x80961998u /* (da2DPlayer_c's data, by use) */
#define W2P_DATA_FDD0       0x8094FDD0u /* (da2DPlayer_c's data, by use) */
#define W2P_RO_C0A0         0x8093C0A0u /* (da2DPlayer_c's rodata, by use) */
#define W2P_RO_C168         0x8093C168u /* (da2DPlayer_c's rodata, by use) */
#define W2P_RO_C180         0x8093C180u /* (da2DPlayer_c's rodata, by use) */
#define W2P_SID_CHANGEFRONT 0x809A02E8u /* da2DPlayer_c StateID_ChangeFront (sFStateID_c, its static init) */
#define W2P_SID_ENDSETUP    0x809A0468u /* da2DPlayer_c StateID_EndSetup (sFStateID_c, its static init) */
#define W2P_SID_INITIALSETUP 0x809A01E8u /* da2DPlayer_c StateID_InitialSetup (sFStateID_c, its static init) */
#define W2P_SID_JUMPDOWN    0x809A0428u /* da2DPlayer_c StateID_JumpDown (sFStateID_c, its static init) */
#define W2P_SID_LANDINGANIMEENDWAIT 0x809A0368u /* da2DPlayer_c StateID_LandingAnimeEndWait (sFStateID_c, its static init) */
#define W2P_SID_TARGETPLACEMOVE 0x809A02A8u /* da2DPlayer_c StateID_TargetPlaceMove (sFStateID_c, its static init) */
#define W2P_STATE_VT        0x809813C8u /* sFState_c<da2DPlayer_c>'s vtable */
#define W2P_VTABLE          0x809812F0u /* da2DPlayer_c's vtable */
#define WA_BSS_FDE8         0x8099FDE8u /* (daWaterMove_c's bss, by use) */
#define WA_DATA_05F8        0x809805F8u /* (daWaterMove_c's data, by use) */
#define WA_PROFILE          0x809803B8u /* the profile AC_WATER_MOVE (its build first) and the unit's data after it */
#define WA_RO_BE58          0x8093BE58u /* (daWaterMove_c's rodata, by use) */
#define WA_RO_BED0          0x8093BED0u /* (daWaterMove_c's rodata, by use) */
#define WA_VTABLE           0x80980450u /* daWaterMove_c's vtable */
#define WBC_BSS_FC68        0x8099FC68u /* (daWaterBubbleCannon_c's bss, by use) */
#define WBC_DATA_0068       0x80980068u /* (daWaterBubbleCannon_c's data, by use) */
#define WBC_PROFILE         0x8097FE90u /* the profile AC_WATER_BUBBLE_CANNON (its build first) and the unit's data after it */
#define WBC_SID_PARENTMOVE  0x8099FCB8u /* daWaterBubbleCannon_c StateID_ParentMove (sFStateID_c, its static init) */
#define WBC_VTABLE          0x8097FEA0u /* daWaterBubbleCannon_c's vtable */
#define WBP_BSS_FD28        0x8099FD28u /* (daWaterBubbleParent_c's bss, by use) */
#define WBP_DATA_01D8       0x809801D8u /* (daWaterBubbleParent_c's data, by use) */
#define WBP_PROFILE         0x809800A0u /* the profile AC_WATER_BUBBLE_PARENT (its build first) and the unit's data after it */
#define WBP_SID_MOVE        0x8099FD38u /* daWaterBubbleParent_c StateID_Move (sFStateID_c, its static init) */
#define WBP_VTABLE          0x809800B0u /* daWaterBubbleParent_c's vtable */
#define WC_BSS_F9D0         0x8099F9D0u /* (daWarpCannon_c's bss, by use) */
#define WC_DATA_1528        0x80951528u /* (daWarpCannon_c's data, by use) */
#define WC_DATA_FA00        0x8097FA00u /* (daWarpCannon_c's data, by use) */
#define WC_DATA_FB50        0x8097FB50u /* (daWarpCannon_c's data, by use) */
#define WC_DATA_FE5C        0x8097FE5Cu /* (daWarpCannon_c's data, by use) */
#define WC_PROFILE          0x8097F9D0u /* the profile WARP_CANNON (its build first) and the unit's data after it */
#define WC_RO_BD58          0x8093BD58u /* (daWarpCannon_c's rodata, by use) */
#define WC_RO_BD68          0x8093BD68u /* (daWarpCannon_c's rodata, by use) */
#define WC_SID_BODYROLL     0x8099FAE0u /* daWarpCannon_c StateID_BodyRoll (sFStateID_c, its static init) */
#define WC_SID_BODYROLLWAIT 0x8099FAA0u /* daWarpCannon_c StateID_BodyRollWait (sFStateID_c, its static init) */
#define WC_SID_CANNONUP     0x8099FA60u /* daWarpCannon_c StateID_CannonUp (sFStateID_c, its static init) */
#define WC_SID_CANSTWAIT    0x8099FA20u /* daWarpCannon_c StateID_CanstWait (sFStateID_c, its static init) */
#define WC_SID_GUNUP        0x8099FB60u /* daWarpCannon_c StateID_GunUp (sFStateID_c, its static init) */
#define WC_SID_GUNUPWAIT    0x8099FB20u /* daWarpCannon_c StateID_GunUpWait (sFStateID_c, its static init) */
#define WC_SID_SCROLL       0x8099FBE0u /* daWarpCannon_c StateID_Scroll (sFStateID_c, its static init) */
#define WC_SID_SHOOT        0x8099FC20u /* daWarpCannon_c StateID_Shoot (sFStateID_c, its static init) */
#define WC_SID_SHOOTWAIT    0x8099FBA0u /* daWarpCannon_c StateID_ShootWait (sFStateID_c, its static init) */
#define WC_SID_WAIT         0x8099F9E0u /* daWarpCannon_c StateID_Wait (sFStateID_c, its static init) */
#define WC_VTABLE           0x8097FA70u /* daWarpCannon_c's vtable */
#define WF_DATA_0CE4        0x80980CE4u /* (daWireFoothold_c's data, by use) */
#define WF_RO_BF78          0x8093BF78u /* (daWireFoothold_c's rodata, by use) */
#define WF_VTABLE           0x80980D10u /* daWireFoothold_c's vtable */
#define WIM_BSS_0068        0x809A0068u /* (daWireMove_c's bss, by use) */
#define WIM_DATA_1010       0x80981010u /* (daWireMove_c's data, by use) */
#define WIM_PROFILE         0x80980DE8u /* the profile AC_WIRE_MOVE (its build first) and the unit's data after it */
#define WIM_RO_BFA0         0x8093BFA0u /* (daWireMove_c's rodata, by use) */
#define WIM_VTABLE          0x80980E68u /* daWireMove_c's vtable */
#define WIR_BSS_0198        0x809A0198u /* (daWireRemocon_c's bss, by use) */
#define WIR_DATA_1054       0x80981054u /* (daWireRemocon_c's data, by use) */
#define WIR_DATA_105C       0x8098105Cu /* (daWireRemocon_c's data, by use) */
#define WIR_DATA_1098       0x80981098u /* (daWireRemocon_c's data, by use) */
#define WIR_DATA_121C       0x8098121Cu /* (daWireRemocon_c's data, by use) */
#define WIR_DATA_1528       0x80951528u /* (daWireRemocon_c's data, by use) */
#define WIR_MEMBER_VT_1190  0x80981190u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define WIR_PROFILE         0x80981048u /* the profile AC_WIRE_REMOCON (its build first) and the unit's data after it */
#define WIR_RO_C018         0x8093C018u /* (daWireRemocon_c's rodata, by use) */
#define WIR_RO_C060         0x8093C060u /* (daWireRemocon_c's rodata, by use) */
#define WIR_RO_C070         0x8093C070u /* (daWireRemocon_c's rodata, by use) */
#define WIR_SID_MOVE        0x809A01A8u /* daWireRemocon_c StateID_Move (sFStateID_c, its static init) */
#define WIR_VTABLE          0x809810A8u /* daWireRemocon_c's vtable */
#define WI_BSS_0028         0x809A0028u /* (daWireCircle_c's bss, by use) */
#define WI_DATA_0B58        0x80980B58u /* (daWireCircle_c's data, by use) */
#define WI_DATA_0CA4        0x80980CA4u /* (daWireCircle_c's data, by use) */
#define WI_PROFILE          0x80980B48u /* the profile AC_WIRE_CIRCLE (its build first) and the unit's data after it */
#define WI_RO_BF58          0x8093BF58u /* (daWireCircle_c's rodata, by use) */
#define WI_RO_BF6C          0x8093BF6Cu /* (daWireCircle_c's rodata, by use) */
#define WI_SID_MOVE         0x809A0038u /* daWireCircle_c StateID_Move (sFStateID_c, its static init) */
#define WI_VTABLE           0x80980B80u /* daWireCircle_c's vtable */
#define WL_BSS_FD68         0x8099FD68u /* (daWaterLift_c's bss, by use) */
#define WL_DATA_0380        0x80980380u /* (daWaterLift_c's data, by use) */
#define WL_PROFILE          0x80980210u /* the profile WATER_LIFT (its build first) and the unit's data after it */
#define WL_RO_BE18          0x8093BE18u /* (daWaterLift_c's rodata, by use) */
#define WL_SID_MOVE         0x8099FDB8u /* daWaterLift_c StateID_Move (sFStateID_c, its static init) */
#define WL_SID_WAKI         0x8099FD78u /* daWaterLift_c StateID_Waki (sFStateID_c, its static init) */
#define WL_VTABLE           0x8098021Cu /* daWaterLift_c's vtable */
#define WMA_BSS_04E8        0x809A04E8u /* (daWmAnchor_c's bss, by use) */
#define WMA_BSS_04F4        0x809A04F4u /* (daWmAnchor_c's bss, by use) */
#define WMA_DATA_1938       0x80981938u /* (daWmAnchor_c's data, by use) */
#define WMA_DATA_194C       0x8098194Cu /* (daWmAnchor_c's data, by use) */
#define WMA_DATA_1980       0x80981980u /* (daWmAnchor_c's data, by use) */
#define WMA_RO_C200         0x8093C200u /* (daWmAnchor_c's rodata, by use) */
#define WMA_RO_C204         0x8093C204u /* (daWmAnchor_c's rodata, by use) */
#define WMA_VTABLE          0x809819A0u /* daWmAnchor_c's vtable */
#define WM_VTABLE           0x8097F750u /* daWallinsectMgr_c's vtable */
#define WR_BSS_FF68         0x8099FF68u /* (daWaterAllRail_c's bss, by use) */
#define WR_DATA_0B10        0x80980B10u /* (daWaterAllRail_c's data, by use) */
#define WR_DATA_0C38        0x80950C38u /* (daWaterAllRail_c's data, by use) */
#define WR_DATA_0C58        0x80950C58u /* (daWaterAllRail_c's data, by use) */
#define WR_PROFILE          0x809808C0u /* the profile AC_WATERALL_RAIL (its build first) and the unit's data after it */
#define WR_RO_BF38          0x8093BF38u /* (daWaterAllRail_c's rodata, by use) */
#define WR_SID_RAILEND      0x8099FFF8u /* daWaterAllRail_c StateID_RailEnd (sFStateID_c, its static init) */
#define WR_SID_RAILMOVE     0x8099FFB8u /* daWaterAllRail_c StateID_RailMove (sFStateID_c, its static init) */
#define WR_SID_SEARCHNICEBOAT 0x8099FF78u /* daWaterAllRail_c StateID_SearchNiceBoat (sFStateID_c, its static init) */
#define WR_VTABLE           0x809808D0u /* daWaterAllRail_c's vtable */
#define WT_RO_BD20          0x8093BD20u /* (daWakiTogetekkyu_c's rodata, by use) */
#define WT_RO_BD30          0x8093BD30u /* (daWakiTogetekkyu_c's rodata, by use) */
#define WT_VTABLE           0x8097F4D4u /* daWakiTogetekkyu_c's vtable */
#define WW_BSS_F970         0x8099F970u /* (daWakiWoodBox_c's bss, by use) */
#define WW_BSS_F9B0         0x8099F9B0u /* (daWakiWoodBox_c's bss, by use) */
#define WW_DATA_F5B4        0x8097F5B4u /* (daWakiWoodBox_c's data, by use) */
#define WW_DATA_F70C        0x8097F70Cu /* (daWakiWoodBox_c's data, by use) */
#define WW_PROFILE          0x8097F5A8u /* the profile AC_WAKI_WOODBOX (its build first) and the unit's data after it */
#define WW_SID_MOVE         0x8099F980u /* daWakiWoodBox_c StateID_Move (sFStateID_c, its static init) */
#define WW_VTABLE           0x8097F5E8u /* daWakiWoodBox_c's vtable */
#define WXM_BSS_FEA8        0x8099FEA8u /* (daWaterXinfinitMove_c's bss, by use) */
#define WXM_DATA_0888       0x80980888u /* (daWaterXinfinitMove_c's data, by use) */
#define WXM_DATA_0C38       0x80950C38u /* (daWaterXinfinitMove_c's data, by use) */
#define WXM_DATA_0C58       0x80950C58u /* (daWaterXinfinitMove_c's data, by use) */
#define WXM_PROFILE         0x80980630u /* the profile AC_WATER_XINFINITE_MOVE (its build first) and the unit's data after it */
#define WXM_RO_BEE8         0x8093BEE8u /* (daWaterXinfinitMove_c's rodata, by use) */
#define WXM_SID_SWITCHMOVE  0x8099FEF8u /* daWaterXinfinitMove_c StateID_SwitchMove (sFStateID_c, its static init) */
#define WXM_SID_SWITCHWAIT  0x8099FEB8u /* daWaterXinfinitMove_c StateID_SwitchWait (sFStateID_c, its static init) */
#define WXM_VTABLE          0x80980640u /* daWaterXinfinitMove_c's vtable */

/* 0x808BB7B0: the profile's build (WAKI_TOGETEKKYU): new daWakiTogetekkyu_c, its constructor inlined (the vtable 0x8097F4D4) */
static void wt_build(GM_CTX) {
    I2_FN(0x808BB7B0u);
    R(3) = 928;
    BL(0x808BB7C8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BB7D8u, hle___ct__13dStageActor_cFv);
        R(0) = 0;
        R(3) = WT_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        gm_set_u32(R(31) + 916, R(0));
    }
    R(3) = R(31);
}

/* 0x808BB810: daWakiTogetekkyu_c::create (vtable 0x8097F4D4 + 0x8) */
static void wt_create(GM_CTX) {
    GM_FN(0x808BB810u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = WT_RO_BD20;
    R(5) = 0x80430000u;
    R(4) = gm_u32(R(3) + FB_PARAM);
    LFS(0, F_80);
    R(5) = 0x80430000u;
    R(0) = rotl32(R(4), 24) & 0xFu;
    CR0(ctx, R(0));
    LFS(1, R(6) + 8);
    LFS(2, F_256);
    R(4) = rotl32(R(4), 4) & 0x1u;
    FS(0, F(1) + F(0));
    LFS(3, R(6) + 0);
    LFS(1, R(6) + 4);
    STFS(R(3) + 800, 3);
    STFS(R(3) + 804, 3);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 1);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(3) + 824, 2);
    STFS(R(3) + 828, 2);
    STFS(R(3) + 832, 0);
    STFS(R(3) + 836, 0);
    gm_set_u32(R(3) + 924, R(4));
    gm_set_u32(R(3) + 920, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 3;
        gm_set_u32(R(3) + 920, R(0));
    }
    R(3) = 1;
}

/* 0x808BB8A0: daWakiTogetekkyu_c::execute (vtable 0x8097F4D4 + 0x20) */
static void wt_execute(GM_CTX) {
    I2_FN(0x808BB8A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808BB8B8u, hle_fn_2_14E160);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808BB8C4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808BB8E0: daWakiTogetekkyu_c::draw (vtable 0x8097F4D4 + 0x2C) */
static void wt_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808BB8F0: daWakiTogetekkyu_c::deleteReady (vtable 0x8097F4D4 + 0x38) */
static void wt_deleteReady(GM_CTX) {
    return;
}

/* 0x808BB900: daWakiTogetekkyu_c::doDelete (vtable 0x8097F4D4 + 0x14) */
static void wt_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808BB910: not read further (by use): calls wt_bb9b0, wt_bbaf0, wt_bb980; fields + 916, + 920 */
static void wt_bb910(GM_CTX) {
    I2_FN(0x808BB910u);
    NV_R(31, R(3));
    BL(0x808BB928u, hle_fn_2_14E200);
    R(4) = gm_u32(R(31) + 920);
    R(0) = R(4) ^R(3);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
    R(0) = R(0) & R(4);
    R(0) = R(3) - R(0);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 916);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 916, R(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(31);
            BL(0x808BB95Cu, hle_fn_2_14E340);
            R(3) = R(31);
            BL(0x808BB964u, hle_fn_2_14E1D0);
        }
    }
}

/* 0x808BB980: not read further (by use): no calls; fields + 4 */
static void wt_bb980(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFFu;
    R(0) = ((int32_t)R(0) * 30);
    gm_set_u32(R(3) + 916, R(0));
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 180;
    gm_set_u32(R(3) + 916, R(0));
}

/* 0x808BB9B0: not read further (by use): calls wt_bba10, wt_bba80; fields + 924 */
static void wt_bb9b0(GM_CTX) {
    I2_FN(0x808BB9B0u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    gm_set_u32(sp + 8, R(0));
    R(0) = gm_u32(R(3) + 924);
    if (CMPS(R(0), 0) == 0) {
        R(4) = sp + 8;
        R(5) = 0;
        BL(0x808BB9DCu, hle_fn_2_14E260);
        R(3) = gm_u32(sp + 8);
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(4) = sp + 8;
        R(5) = 0;
        BL(0x808BB9F4u, hle_fn_2_14E2D0);
    }
    R(3) = gm_u32(sp + 8);
}

/* 0x808BBA10: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, wt_bba10 */
static void wt_bba10(GM_CTX) {
    I2_FN(0x808BBA10u);
    NV_R(31, R(4));
    R(4) = R(5);
    NV_R(30, R(3));
    R(3) = 89;
    BL(0x808BBA38u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(6) = gm_u32(R(31) + 0);
        R(3) = R(30);
        R(4) = R(31);
        R(0) = R(6) + 1;
        gm_set_u32(R(31) + 0, R(0));
        BL(0x808BBA5Cu, hle_fn_2_14E260);
    }
}

/* 0x808BBA80: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, wt_bba80 */
static void wt_bba80(GM_CTX) {
    I2_FN(0x808BBA80u);
    NV_R(31, R(4));
    R(4) = R(5);
    NV_R(30, R(3));
    R(3) = 342;
    BL(0x808BBAA8u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(6) = gm_u32(R(31) + 0);
        R(3) = R(30);
        R(4) = R(31);
        R(0) = R(6) + 1;
        gm_set_u32(R(31) + 0, R(0));
        BL(0x808BBACCu, hle_fn_2_14E2D0);
    }
}

/* 0x808BBAF0: not read further (by use): calls wt_bbb40, wt_bbbb0; fields + 924 */
static void wt_bbaf0(GM_CTX) {
    I2_FN(0x808BBAF0u);
    R(4) = 0;
    R(0) = gm_u32(R(3) + 924);
    if (CMPS(R(0), 0) == 0) {
        BL(0x808BBB10u, hle_fn_2_14E390);
        R(4) = R(3);
        R(3) = R(4);
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        BL(0x808BBB24u, hle_fn_2_14E400);
        R(4) = R(3);
    }
    R(3) = R(4);
}

/* 0x808BBB40: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 4, + 172, + 176, + 180 */
static void wt_bbb40(GM_CTX) {
    I2_FN(0x808BBB40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(7) = 0;
    R(5) = sp + 8;
    LFS(1, F_8);
    LFS(0, R(3) + AC_POS_X);
    R(6) = gm_u32(R(3) + FB_PARAM);
    LFS(3, R(3) + AC_POS_Z);
    FS(0, F(1) + F(0));
    LFS(2, R(3) + AC_POS_Y);
    R(0) = rotl32(R(6), 16) & 0x3u;
    R(0) = R(0) | 0x10000000u;
    STFS(sp + 12, 2);
    R(0) = (rotl32(R(6), 24) & 0x30u) | (R(0) & ~0x30u);
    STFS(sp + 8, 0);
    R(4) = R(0) | 0x1000u;
    R(3) = 89;
    R(6) = 0;
    STFS(sp + 16, 3);
    BL(0x808BBB98u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x808BBBB0: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 4, + 172, + 176, + 180 */
static void wt_bbbb0(GM_CTX) {
    I2_FN(0x808BBBB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(6) = 0;
    R(5) = sp + 8;
    LFS(1, F_8);
    LFS(0, R(3) + AC_POS_X);
    R(4) = WT_RO_BD30;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(7) = 0;
    LFS(3, R(3) + AC_POS_Z);
    FS(0, F(1) + F(0));
    LFS(2, R(3) + AC_POS_Y);
    R(0) = rotl32(R(0), 22) & 0xCu;
    STFS(sp + 12, 2);
    R(3) = 342;
    R(4) = gm_u32(R(4) + R(0));
    STFS(sp + 8, 0);
    STFS(sp + 16, 3);
    BL(0x808BBC08u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x808BBC20: daWakiTogetekkyu_c::dtor (vtable 0x8097F4D4 + 0x48) */
static void wt_dtor(GM_CTX) {
    I2_FN(0x808BBC20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808BBC4Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808BBC5Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808BBC80: the profile's build (AC_WAKI_WOODBOX): new daWakiWoodBox_c, its constructor inlined (the vtable 0x8097F5E8) */
static void ww_build(GM_CTX) {
    I2_FN(0x808BBC80u);
    R(3) = 1312;
    BL(0x808BBC98u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BBCA8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 980;
        R(4) = WW_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808BBCBCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1008, R(0));
        R(3) = R(31) + 1012;
        BL(0x808BBCCCu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1076;
        BL(0x808BBCD4u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x808BBCF0: daWakiWoodBox_c::create (vtable 0x8097F5E8 + 0x8) */
static void ww_create(GM_CTX) {
    I2_FN(0x808BBCF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
    BL(0x808BBD10u, hle_fn_80068CE0);
    STFS(R(31) + 1304, 1);
    R(3) = R(31);
    BL(0x808BBD1Cu, hle_fn_2_14E7B0);
    R(3) = 0x80940000u;
    LFS(0, F_1);
    R(4) = R(31);
    STFS(sp + 8, 0);
    R(3) = R(31) + 1076;
    R(5) = WW_BSS_F9B0;
    R(8) = sp + 8;
    STFS(sp + 12, 0);
    R(6) = 3;
    STFS(sp + 16, 0);
    R(7) = gm_u8(R(31) + 911);
    BL(0x808BBD50u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 3;
    gm_set_u8(R(31) + 1297, (uint8_t)R(0));
    R(3) = R(31) + 1076;
    BL(0x808BBD60u, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = WW_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x808BBD7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808BBDA0: daWakiWoodBox_c::execute (vtable 0x8097F5E8 + 0x20) */
static void ww_execute(GM_CTX) {
    I2_FN(0x808BBDA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808BBDC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808BBDD0u, hle_fn_2_14E6B0);
    R(3) = R(31) + 1076;
    BL(0x808BBDD8u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808BBDE4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808BBE00: daWakiWoodBox_c::draw (vtable 0x8097F5E8 + 0x2C) */
static void ww_draw(GM_CTX) {
    I2_FN(0x808BBE00u);
    { uint32_t ea_ = R(3) + 1012; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BBE1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808BBE30: daWakiWoodBox_c::doDelete (vtable 0x8097F5E8 + 0x14) */
static void ww_doDelete(GM_CTX) {
    I2_FN(0x808BBE30u);
    R(3) = R(3) + 1076;
    BL(0x808BBE44u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x808BBE60: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1304 (by use) */
static void ww_calcModel_be60(GM_CTX) {
    I2_FN(0x808BBE60u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80940000u;
    R(5) = 1;
    R(4) = sp + 20;
    LFS(0, F_32);
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    STFS(sp + 28, 1);
    FS(1, F(1) + F(0));
    STFS(sp + 32, 3);
    FS(0, F(3) + F(0));
    STFS(sp + 36, 2);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    st16(base, sp + 24, R(0));
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    LFS(0, R(3) + 1304);
    R(3) = sp + 28;
    STFS(sp + 36, 0);
    BL(0x808BBED4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x808BBEE8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808BBEFCu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808BBF10u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808BBF24u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1012;
    R(4) = R(31) + 124;
    BL(0x808BBF30u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1012;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808BBF3Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1012;
    R(4) = 0;
    BL(0x808BBF48u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808BBF60: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ww_createModel_bf60(GM_CTX) {
    I2_FN(0x808BBF60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 980;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808BBF94u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = WW_DATA_F5B4;
    R(4) = R(31) - 2608;
    R(3) = R(3) + 4;
    BL(0x808BBFB4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1008, R(3));
    R(3) = R(30) + 1008;
    R(4) = R(31) - 2608;
    BL(0x808BBFC4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1012;
    R(4) = sp + 8;
    R(5) = R(30) + 980;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808BBFE4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1012;
    BL(0x808BBFECu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 980;
    BL(0x808BBFF4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808BC010: not read further (by use): calls rndInt__8dGameComFUl, fn_3_129920_80ACC6F0; fields + 4, + 172, + 176, + 180 */
static void ww_bc010(GM_CTX) {
    I2_FN(0x808BC010u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_64);
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    FS(0, F(2) + F(0));
    STFS(sp + 8, 3);
    R(3) = 4;
    STFS(sp + 16, 1);
    STFS(sp + 12, 0);
    BL(0x808BC050u, hle_rndInt__8dGameComFUl);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(4) = R(3);
    R(3) = sp + 8;
    R(5) = rotl32(R(0), 24) & 0xFu;
    BL(0x808BC064u, hle_fn_3_129920);
}

/* 0x808BC080: daWakiWoodBox_c::initializeState_Move (its StateID's, sinit) */
static void ww_initializeState_Move(GM_CTX) {
    R(0) = 60;
    st16(base, (R(3) + 1308), R(0));
}

/* 0x808BC090: daWakiWoodBox_c::finalizeState_Move (its StateID's, sinit) */
static void ww_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808BC0A0: daWakiWoodBox_c::executeState_Move (its StateID's, sinit) */
static void ww_executeState_Move(GM_CTX) {
    I2_FN(0x808BC0A0u);
    gptr sp = gm_frame_sp;
    R(4) = ld16(base, (R(3) + 1308));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 1308), R(0));
    }
    R(0) = ld16(base, (R(3) + 1308));
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80940000u;
        LFS(0, F_240);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 12);
        st16(base, (R(3) + 1308), R(0));
        BL(0x808BC0E8u, hle_fn_2_14E860);
    }
}

/* 0x808BC100: daWakiWoodBox_c::dtor (vtable 0x8097F5E8 + 0x48) */
static void ww_dtor(GM_CTX) {
    I2_FN(0x808BC100u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1076;
        BL(0x808BC130u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1012;
        R(4) = -1;
        BL(0x808BC13Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 980;
        R(4) = -1;
        BL(0x808BC148u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808BC154u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808BC164u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808BC180: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ww_sinit(GM_CTX) {
    I2_FN(0x808BC180u);
    gptr sp = gm_frame_sp;
    R(7) = WW_PROFILE;
    R(3) = R(7) + 288;
    R(6) = R(7) + 300;
    R(5) = R(7) + 312;
    R(4) = R(7) + 324;
    NV_R(31, WW_BSS_F970);
    NV_R(29, gm_u32(R(7) + 288));
    R(10) = gm_u32(R(7) + 300);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(31) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 312);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 24, R(29));
    gm_set_u32(sp + 28, R(12));
    gm_set_u32(sp + 32, R(11));
    gm_set_u32(sp + 36, R(10));
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(8));
    gm_set_u32(sp + 48, R(7));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(0));
    BL(0x808BC208u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(31) + 16;
    NV_R(30, gm_u32(sp + 48));
    NV_R(29, WW_DATA_F70C);
    R(12) = gm_u32(sp + 52);
    R(11) = gm_u32(sp + 56);
    R(4) = D_808BC2C0;
    R(10) = gm_u32(sp + 36);
    R(5) = R(31) + 0;
    R(9) = gm_u32(sp + 40);
    R(8) = gm_u32(sp + 44);
    R(7) = gm_u32(sp + 24);
    R(6) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 32);
    gm_set_u32(R(31) + 16, R(29));
    gm_set_u32(R(3) + 12, R(30));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808BC270u, __register_global_object_8076D820);
    R(3) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_0);
    R(3) = R(31) + 64;
    LFS(0, F_64);
    STFS(R(31) + 64, 1);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
    STFS(R(3) + 12, 1);
    NV_R(31, gm_u32(sp + 76));
    NV_R(30, gm_u32(sp + 72));
    NV_R(29, gm_u32(sp + 68));
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
}

/* 0x808BC440: the profile's build (WALLINSECT_MGR): new daWallinsectMgr_c, its constructor inlined (the vtable 0x8097F750) */
static void wm_build(GM_CTX) {
    I2_FN(0x808BC440u);
    R(3) = 1320;
    BL(0x808BC458u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BC468u, hle___ct__5dEn_cFv);
        R(3) = WM_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808BC490: daWallinsectMgr_c::create (vtable 0x8097F750 + 0x8) */
static void wm_create(GM_CTX) {
    I2_FN(0x808BC490u);
    BL(0x808BC4A0u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x808BC4C0: daWallinsectMgr_c::execute (vtable 0x8097F750 + 0x20) */
static void wm_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x808BC4D0: daWallinsectMgr_c::draw (vtable 0x8097F750 + 0x2C) */
static void wm_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808BC4E0: daWallinsectMgr_c::deleteReady (vtable 0x8097F750 + 0x38) */
static void wm_deleteReady(GM_CTX) {
    return;
}

/* 0x808BC4F0: daWallinsectMgr_c::doDelete (vtable 0x8097F750 + 0x14) */
static void wm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808BC500: daWallinsectMgr_c::dtor (vtable 0x8097F750 + 0x48) */
static void wm_dtor(GM_CTX) {
    I2_FN(0x808BC500u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808BC530u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808BC540u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808BC560: the profile's build (WARP_CANNON): new daWarpCannon_c, its constructor inlined (the vtable 0x8097FA70) */
static void wc_build(GM_CTX) {
    I2_FN(0x808BC560u);
    R(3) = 1704;
    BL(0x808BC580u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BC590u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = WC_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x808BC5A4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x808BC5B4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1072);
        R(3) = R(29);
        BL(0x808BC5C0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = WC_DATA_1528;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1128, R(3));
        R(3) = R(30) + 1140;
        gm_set_u32(R(30) + 1132, R(31));
        gm_set_u32(R(30) + 1136, R(31));
        BL(0x808BC5E8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1128, R(3));
        R(4) = WC_DATA_FB50;
        gm_set_u32(R(30) + 1168, R(31));
        R(3) = R(30) + 1180;
        gm_set_u32(R(30) + 1172, R(4));
        gm_set_u32(R(30) + 1176, R(30));
        BL(0x808BC610u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(30) + 1408;
        BL(0x808BC618u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x808BC640: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8097FB50) (by use) */
static void wc_stateIfFB50_dtor(GM_CTX) {
    I2_FN(0x808BC640u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808BC668u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808BC680: not read further (by use): calls PSMTXCopy_801C0500, applyRotationY__4mMtxFPs, PSMTXTrans_801C0BD0, PSMTXConcat_801C0540, applyRotationZ__4mMtxFPs; fields + 4 */
static void wc_bc680(GM_CTX) {
    I2_FN(0x808BC680u);
    gptr sp = gm_frame_sp;
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t a_ = sp; R(4) = a_ + 0x70u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x808BC6B4u, PSMTXCopy_801C0500);
        }
        R(5) = gm_u32(R(30) + FB_PARAM);
        R(3) = sp + 112;
        R(4) = sp + 12;
        R(0) = (int16_t)ld16(base, (R(5) + 1696));
        st16(base, sp + 12, R(0));
        BL(0x808BC6CCu, hle_applyRotationY__4mMtxFPs);
        R(3) = 0x80940000u;
        R(4) = gm_u32(R(30) + FB_PARAM);
        LFS(1, F_0_BD58);
        R(3) = sp + 16;
        LFS(2, R(4) + 1692);
        FU(3) = FU(1);
        BL(0x808BC6E8u, PSMTXTrans_801C0BD0);
        R(3) = sp + 112;
        R(4) = sp + 16;
        R(5) = R(3);
        BL(0x808BC6F8u, PSMTXConcat_801C0540);
        R(4) = gm_u32(R(31) + 0);
        R(3) = sp + 112;
        BL(0x808BC704u, PSMTXCopy_801C0500);
        return;
    }
    if (CMPU(R(4), 0x2u) == 0) {
        { uint32_t a_ = sp; R(4) = a_ + 0x40u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x808BC720u, PSMTXCopy_801C0500);
        }
        R(5) = gm_u32(R(30) + FB_PARAM);
        R(3) = sp + 64;
        R(4) = sp + 8;
        R(0) = (int16_t)ld16(base, (R(5) + 1698));
        st16(base, sp + 8, R(0));
        BL(0x808BC738u, hle_applyRotationZ__4mMtxFPs);
        R(4) = gm_u32(R(31) + 0);
        R(3) = sp + 64;
        BL(0x808BC744u, PSMTXCopy_801C0500);
    }
}

/* 0x808BC760: not read further (by use): calls fn_8005E500, wc_bcaa0, fn_8013F9E0, wc_bcbe0; fields + 172, + 176, + 180, + 1656, + 1660, + 1664 */
static void wc_bc760(GM_CTX) {
    I2_FN(0x808BC760u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        NV_R(31, R(4));
        R(3) = R(4) + 3748;
        BL(0x808BC790u, fn_8005E500);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = R(31);
            BL(0x808BC7A4u, hle_fn_2_14F2F0);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(30) + AC_POS_Z);
                R(3) = R(31);
                LFS(0, R(30) + 1664);
                R(4) = sp + 8;
                LFS(3, R(30) + AC_POS_Y);
                R(5) = 2;
                FS(4, F(1) + F(0));
                LFS(2, R(30) + 1660);
                LFS(1, R(30) + AC_POS_X);
                LFS(0, R(30) + 1656);
                FS(2, F(3) + F(2));
                FS(0, F(1) + F(0));
                STFS(sp + 12, 2);
                STFS(sp + 8, 0);
                STFS(sp + 16, 4);
                BL(0x808BC7ECu, hle_fn_8013F9E0);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808BC808u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(3) = R(30);
                    R(4) = (int8_t)R(0);
                    BL(0x808BC818u, hle_fn_2_14F430);
                }
            }
        }
    }
}

/* 0x808BC830: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1008 (by use) */
static void wc_createModel_c830(GM_CTX) {
    I2_FN(0x808BC830u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    FU(31) = FU(2);
    FU(30) = FU(1);
    NV_R(29, WC_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808BC884u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 36;
    R(3) = R(3) + 4;
    BL(0x808BC89Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1004, R(3));
    R(3) = R(28) + 1004;
    R(4) = R(29) + 36;
    BL(0x808BC8ACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1008;
    R(4) = sp + 24;
    R(5) = R(28) + 976;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x808BC8D0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1008;
    BL(0x808BC8D8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1004;
    R(4) = R(29) + 48;
    BL(0x808BC8E4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(28) + 1072;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(30));
    R(6) = R(28) + 976;
    R(7) = 0;
    BL(0x808BC904u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(28) + 1004;
    R(4) = R(29) + 56;
    BL(0x808BC910u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1128;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(28) + 976;
    R(7) = 0;
    R(8) = 2;
    BL(0x808BC938u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28) + 1128;
    R(4) = R(28) + 1008;
    R(5) = sp + 32;
    R(6) = 0;
    R(7) = 1;
    BL(0x808BC954u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(28) + 1004;
    R(4) = R(29) + 68;
    BL(0x808BC960u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    R(3) = R(28) + 1128;
    R(4) = R(28) + 1008;
    R(5) = sp + 28;
    R(6) = 1;
    R(7) = 1;
    BL(0x808BC97Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1008);
    R(3) = R(28) + 1008;
    R(4) = R(28) + 1128;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BC994u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(1) = FU(30);
    R(3) = R(28) + 1128;
    R(4) = 0;
    BL(0x808BC9A4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    FU(1) = FU(31);
    R(3) = R(28) + 1128;
    R(4) = 1;
    BL(0x808BC9B4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 976;
    BL(0x808BC9BCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808BC9F0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180 (by use) */
static void wc_calcModel_c9f0(GM_CTX) {
    I2_FN(0x808BC9F0u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x808BCA18u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x808BCA24u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808BCA30u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808BCA3Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808BCA50: not read further (by use): calls fn_800B45F0 */
static void wc_bca50(GM_CTX) {
    I2_FN(0x808BCA50u);
    BL(0x808BCA60u, hle_fn_800B45F0);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(0), 0xAu) < 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = WC_RO_BD68;
        LFS(1, R(3) + R(0));
    } else {
        R(3) = 0x80940000u;
        LFS(1, F_1_BD90);
    }
}

/* 0x808BCAA0: not read further (by use): no calls; fields + 172, + 916, + 1700 */
static void wc_bcaa0(GM_CTX) {
    I2_FN(0x808BCAA0u);
    NV_R(31, WC_RO_BD58);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808BCADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = WC_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BCAF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(30) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BCB34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(3) + 0);
    R(4) = (int8_t)R(4);
    if (CMPU(R(4), 0x4u) >= 0) {
        R(3) = 0;
        return;
    }
    R(0) = 1;
    R(3) = gm_u8(R(29) + 1700);
    { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(3) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(30) + 4240);
    if (CMPS(R(0), 3) == 0) {
        LFS(4, R(31) + 60);
    } else {
        LFS(4, R(31) + 64);
    }
    LFS(1, R(30) + 172);
    LFS(3, R(29) + AC_POS_X);
    LFS(2, R(31) + 68);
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

/* 0x808BCBE0: not read further (by use): no calls; fields + 1700 */
static void wc_bcbe0(GM_CTX) {
    if (CMPU(R(4), 0x4u) >= 0) return;
    R(0) = 1;
    R(5) = gm_u8(R(3) + 1700);
    { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(0) & 0xFFu;
    R(0) = R(5) | R(0);
    gm_set_u8(R(3) + 1700, (uint8_t)R(0));
}

/* 0x808BCC10: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_8013FAC0; fields + 1700 */
static void wc_bcc10(GM_CTX) {
    I2_FN(0x808BCC10u);
    NV_R(31, 0);
    NV_R(29, 0);
    NV_R(30, gm_u8(R(3) + 1700));
    for (;;) {
        R(0) = R(30) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x808BCC44u, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                BL(0x808BCC50u, hle_fn_8013FAC0);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(31, R(31) + 1);
                }
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, rotl32(R(30), 31) & 0x7FFFFFFFu);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
}

/* 0x808BCC90: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, getPlayer__9daPyMng_cFi, fn_8013FAA0; fields + 1700 (by use) */
static void wc_effect_cc90(GM_CTX) {
    I2_FN(0x808BCC90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(29, WC_BSS_F9D0);
    NV_R(31, R(3));
    R(0) = gm_u8(R(29) + 640);
    NV_R(30, WC_PROFILE);
    NV_R(28, R(3) + 1680);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(29) + 644;
        R(6) = 0;
        R(5) = 8192;
        R(3) = -8192;
        R(0) = 1;
        st16(base, (R(29) + 644), R(6));
        st16(base, (R(4) + 2), R(5));
        st16(base, (R(4) + 4), R(3));
        gm_set_u8(R(29) + 640, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(29) + 650);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        R(0) = 1;
        LFS(0, F_2);
        R(3) = R(29) + 652;
        STFS(R(29) + 652, 0);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 0);
        gm_set_u8(R(29) + 650, (uint8_t)R(0));
    }
    R(5) = R(28);
    R(3) = R(30) + 80;
    R(6) = R(29) + 644;
    R(7) = R(29) + 652;
    R(4) = 0;
    BL(0x808BCD30u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = R(28);
    R(3) = R(30) + 96;
    R(6) = R(29) + 644;
    R(4) = 0;
    R(7) = 0;
    BL(0x808BCD48u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = R(28);
    R(3) = R(30) + 116;
    R(6) = R(29) + 644;
    R(4) = 0;
    R(7) = 0;
    BL(0x808BCD60u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = R(28);
    R(3) = R(30) + 136;
    R(6) = R(29) + 644;
    R(4) = 0;
    R(7) = 0;
    BL(0x808BCD78u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(31) + AC_POS_X;
    BL(0x808BCD8Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 8;
    R(4) = 672;
    R(6) = 0;
    BL(0x808BCDA0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    NV_R(28, gm_u8(R(31) + 1700));
    NV_R(30, 0);
    NV_R(29, 0);
    for (;;) {
        R(0) = R(28) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x808BCDBCu, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(27, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(31) + 1668;
                BL(0x808BCDD0u, hle_fn_8013FAA0);
                R(12) = gm_u32(R(27) + 96);
                R(3) = R(27);
                R(4) = R(29);
                R(5) = 0;
                R(12) = gm_u32(R(12) + 308);
                R(6) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x808BCDF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(28, rotl32(R(28), 31) & 0x7FFFFFFFu);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        NV_R(29, R(29) + 5);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x808BCE20: daWarpCannon_c::create (vtable 0x8097FA70 + 0x8) */
static void wc_create(GM_CTX) {
    I2_FN(0x808BCE20u);
    gptr sp = gm_frame_sp;
    NV_R(30, WC_RO_BD58);
    NV_R(29, R(3));
    LFS(5, R(30) + 56);
    LFS(4, R(30) + 0);
    LFS(3, R(30) + 72);
    LFS(2, R(30) + 76);
    LFS(1, R(30) + 80);
    LFS(0, R(30) + 84);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    STFS(R(3) + AC_SCALE_X, 5);
    STFS(R(3) + AC_SCALE_Y, 5);
    STFS(R(3) + AC_SCALE_Z, 5);
    STFS(R(3) + 800, 4);
    STFS(R(3) + 804, 3);
    STFS(R(3) + 792, 2);
    STFS(R(3) + 796, 1);
    STFS(R(3) + 208, 4);
    STFS(R(3) + 212, 0);
    STFS(R(3) + 216, 4);
    BL(0x808BCE8Cu, hle_fn_2_14F2A0);
    R(3) = R(31) & 0x3u;
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(3));
    { uint32_t ea_ = (R(30) + 136); FU(2) = ld64(base, ea_); }
    R(3) = R(29);
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(2, F(0) - F(2));
    BL(0x808BCEB4u, hle_fn_2_14F080);
    LFS(3, R(29) + AC_POS_X);
    R(0) = 0;
    LFS(1, R(30) + 92);
    R(11) = -16384;
    LFS(0, R(30) + 100);
    NV_R(31, 0x808C0000u);
    FS(8, F(3) + F(1));
    LFS(5, R(29) + AC_POS_Y);
    FS(6, F(3) + F(0));
    LFS(3, R(30) + 96);
    LFS(4, R(30) + 0);
    R(4) = R(29);
    FS(7, F(5) + F(3));
    LFS(9, R(29) + AC_POS_Z);
    LFS(1, R(30) + 104);
    R(3) = R(29) + 1180;
    LFS(2, R(30) + 88);
    R(5) = R(31) - 14496;
    FS(5, F(5) + F(1));
    LFS(0, R(30) + 108);
    STFS(R(29) + 1656, 4);
    R(6) = 0;
    LFS(1, R(30) + 112);
    R(7) = 0;
    STFS(R(29) + 1660, 2);
    R(8) = 3;
    LFS(3, R(30) + 116);
    R(9) = 0;
    STFS(R(29) + 1664, 4);
    R(10) = 0;
    STFS(R(29) + 1676, 9);
    STFS(R(29) + 1668, 8);
    STFS(R(29) + 1672, 7);
    STFS(R(29) + 1688, 9);
    STFS(R(29) + 1680, 6);
    STFS(R(29) + 1684, 5);
    STFS(R(29) + 1692, 0);
    st16(base, (R(29) + 1696), R(11));
    st16(base, (R(29) + 1698), R(0));
    gm_set_u8(R(29) + 1700, (uint8_t)R(0));
    BL(0x808BCF58u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(29) + 1180;
    BL(0x808BCF60u, hle_entry__9dBg_ctr_cFv);
    LFS(1, R(30) + 120);
    R(4) = R(29);
    LFS(2, R(30) + 72);
    R(3) = R(29) + 1408;
    LFS(3, R(30) + 124);
    R(5) = R(31) - 14496;
    LFS(4, R(30) + 128);
    R(6) = 0;
    R(7) = 0;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    BL(0x808BCF94u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(29) + 1408;
    BL(0x808BCF9Cu, hle_entry__9dBg_ctr_cFv);
    R(3) = R(29) + 1008;
    R(4) = R(29) + 1172;
    BL(0x808BCFA8u, hle_fn_8016A000);
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = WC_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x808BCFC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808BCFF0: daWarpCannon_c::execute (vtable 0x8097FA70 + 0x20) */
static void wc_execute(GM_CTX) {
    I2_FN(0x808BCFF0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x808BD00Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808BD030u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1180;
        BL(0x808BD038u, hle_calc__9dBg_ctr_cFv);
        R(3) = R(31) + 1408;
        BL(0x808BD040u, hle_calc__9dBg_ctr_cFv);
        R(3) = 1;
    }
}

/* 0x808BD060: daWarpCannon_c::draw (vtable 0x8097FA70 + 0x2C) */
static void wc_draw(GM_CTX) {
    I2_FN(0x808BD060u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808BD078u, hle_fn_2_14F240);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BD08Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808BD0B0: daWarpCannon_c::doDelete (vtable 0x8097FA70 + 0x14) */
static void wc_doDelete(GM_CTX) {
    I2_FN(0x808BD0B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1180;
    BL(0x808BD0CCu, hle_release__9dBg_ctr_cFv);
    R(3) = R(31) + 1408;
    BL(0x808BD0D4u, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808BD0F0: daWarpCannon_c::initializeState_Wait (its StateID's, sinit) */
static void wc_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x808BD100: daWarpCannon_c::finalizeState_Wait (its StateID's, sinit) */
static void wc_finalizeState_Wait(GM_CTX) {
    R(3) = R(3) + 1180;
    hle_release__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x808BD110: daWarpCannon_c::executeState_Wait (its StateID's, sinit) */
static void wc_executeState_Wait(GM_CTX) {
    I2_FN(0x808BD110u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(DAPYMNG_C_MNUM));
    if (CMPS(R(31), 0) > 0) {
        BL(0x808BD13Cu, hle_fn_2_14F460);
        if (CMPU(R(3), R(31)) >= 0) {
            R(3) = 0x80430000u;
            R(7) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            R(5) = 0x80940000u;
            R(6) = 0x80430000u;
            R(0) = 14;
            LFS(0, R(7) + 56);
            R(3) = R(30) + 916;
            STFS(R(7) + 88, 0);
            R(4) = WC_SID_CANSTWAIT;
            LFS(0, F_0_BD58);
            R(5) = gm_u32(DBG_C_M_BG_P);
            R(5) = R(5) + 0x90000u;
            gm_set_u8(R(5) + 276, (uint8_t)R(0));
            R(5) = gm_u32(DBG_C_M_BG_P);
            R(5) = R(5) + 0x90000u;
            STFS(R(5) + 272, 0);
            R(12) = gm_u32(R(30) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808BD198u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808BD1B0: daWarpCannon_c::initializeState_CanstWait (its StateID's, sinit) */
static void wc_initializeState_CanstWait(GM_CTX) {
    R(0) = 16;
    gm_set_u8(R(3) + 1701, (uint8_t)R(0));
}

/* 0x808BD1C0: daWarpCannon_c::finalizeState_CanstWait (its StateID's, sinit) */
static void wc_finalizeState_CanstWait(GM_CTX) {
    return;
}

/* 0x808BD1D0: daWarpCannon_c::executeState_CanstWait (its StateID's, sinit) */
static void wc_executeState_CanstWait(GM_CTX) {
    R(4) = gm_u8(R(3) + 1701);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 1701, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = WC_SID_CANNONUP;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808BD1FC: (empty; no StateID or vtable here refers to it) (by use) */
static void wc_noop_bd1fc(GM_CTX) {
    return;
}

/* 0x808BD200: daWarpCannon_c::initializeState_CannonUp (its StateID's, sinit) */
static void wc_initializeState_CannonUp(GM_CTX) {
    I2_FN(0x808BD200u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x808BD228u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 669;
    R(6) = 0;
    BL(0x808BD23Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x808BD250: daWarpCannon_c::finalizeState_CannonUp (its StateID's, sinit) */
static void wc_finalizeState_CannonUp(GM_CTX) {
    return;
}

/* 0x808BD260: daWarpCannon_c::executeState_CannonUp (its StateID's, sinit) */
static void wc_executeState_CannonUp(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(2, R(3) + 1692);
    LFS(1, F_1_BD90);
    LFS(0, F_0_BD58);
    FS(1, F(2) + F(1));
    STFS(R(3) + 1692, 1);
    if (!wm_fge(GM_PASS, 1, 0)) return;
    STFS(R(3) + 1692, 0);
    R(4) = WC_SID_BODYROLLWAIT;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808BD2A4: (empty; no StateID or vtable here refers to it) (by use) */
static void wc_noop_bd2a4(GM_CTX) {
    return;
}

/* 0x808BD2B0: daWarpCannon_c::initializeState_BodyRollWait (its StateID's, sinit) */
static void wc_initializeState_BodyRollWait(GM_CTX) {
    I2_FN(0x808BD2B0u);
    gptr sp = gm_frame_sp;
    R(4) = 256;
    R(5) = 4;
    R(0) = 16;
    R(6) = 16;
    R(7) = 512;
    NV_R(31, R(3));
    R(8) = 0;
    R(9) = 256;
    gm_set_u32(sp + 8, R(0));
    R(10) = 16;
    R(3) = R(3) + 1636;
    BL(0x808BD2F0u, fn_800DF860);
    R(0) = 32;
    gm_set_u8(R(31) + 1701, (uint8_t)R(0));
}

/* 0x808BD310: daWarpCannon_c::finalizeState_BodyRollWait (its StateID's, sinit) */
static void wc_finalizeState_BodyRollWait(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1698), R(0));
}

/* 0x808BD320: daWarpCannon_c::executeState_BodyRollWait (its StateID's, sinit) */
static void wc_executeState_BodyRollWait(GM_CTX) {
    I2_FN(0x808BD320u);
    NV_R(31, R(3));
    R(3) = R(3) + 1636;
    BL(0x808BD33Cu, fn_800DF890);
    R(4) = gm_u8(R(31) + 1701);
    st16(base, (R(31) + 1698), R(3));
    R(3) = R(4) - 1;
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    gm_set_u8(R(31) + 1701, (uint8_t)R(3));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WC_SID_BODYROLL;
        ctx->ctr = R(12);
        { ctx->lr = 0x808BD370u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808BD390: daWarpCannon_c::initializeState_BodyRoll (its StateID's, sinit) */
static void wc_initializeState_BodyRoll(GM_CTX) {
    I2_FN(0x808BD390u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x808BD3B8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 670;
    R(6) = 0;
    BL(0x808BD3CCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x808BD3E0: daWarpCannon_c::finalizeState_BodyRoll (its StateID's, sinit) */
static void wc_finalizeState_BodyRoll(GM_CTX) {
    return;
}

/* 0x808BD3F0: daWarpCannon_c::executeState_BodyRoll (its StateID's, sinit) */
static void wc_executeState_BodyRoll(GM_CTX) {
    I2_FN(0x808BD3F0u);
    R(4) = 16384;
    R(5) = 147;
    NV_R(31, R(3));
    R(3) = R(3) + 1698;
    BL(0x808BD414u, hle_SmoothRotation__FPsss);
    R(3) = (int16_t)ld16(base, (R(31) + 1696));
    R(4) = 0;
    R(0) = R(3) + 16384;
    R(3) = R(0) & 0xFFFFu;
    R(3) = R(3) + 512;
    if (CMPU(R(3), 0xE000u) >= 0) {
        R(3) = 0x10000u;
        R(4) = 1;
        R(3) = R(3) - 8192;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(3) - 16384;
    st16(base, (R(31) + 1696), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WC_SID_GUNUPWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808BD468u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808BD480: daWarpCannon_c::initializeState_GunUpWait (its StateID's, sinit) */
static void wc_initializeState_GunUpWait(GM_CTX) {
    I2_FN(0x808BD480u);
    gptr sp = gm_frame_sp;
    R(4) = 512;
    R(5) = 4;
    R(0) = 16;
    R(6) = 32;
    R(7) = 512;
    NV_R(31, R(3));
    R(8) = 0;
    R(9) = 512;
    gm_set_u32(sp + 8, R(0));
    R(10) = 16;
    R(3) = R(3) + 1636;
    BL(0x808BD4C0u, fn_800DF860);
    R(0) = 32;
    gm_set_u8(R(31) + 1701, (uint8_t)R(0));
}

/* 0x808BD4E0: daWarpCannon_c::finalizeState_GunUpWait (its StateID's, sinit) */
static void wc_finalizeState_GunUpWait(GM_CTX) {
    R(0) = -24576;
    st16(base, (R(3) + 1696), R(0));
}

/* 0x808BD4F0: daWarpCannon_c::executeState_GunUpWait (its StateID's, sinit) */
static void wc_executeState_GunUpWait(GM_CTX) {
    I2_FN(0x808BD4F0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1636;
    BL(0x808BD50Cu, fn_800DF890);
    R(4) = gm_u8(R(31) + 1701);
    R(0) = R(3) - 24576;
    st16(base, (R(31) + 1696), R(0));
    R(3) = R(4) - 1;
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    gm_set_u8(R(31) + 1701, (uint8_t)R(3));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WC_SID_GUNUP;
        ctx->ctr = R(12);
        { ctx->lr = 0x808BD544u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808BD560: daWarpCannon_c::initializeState_GunUp (its StateID's, sinit) */
static void wc_initializeState_GunUp(GM_CTX) {
    I2_FN(0x808BD560u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x808BD588u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 671;
    R(6) = 0;
    BL(0x808BD59Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x808BD5B0: daWarpCannon_c::finalizeState_GunUp (its StateID's, sinit) */
static void wc_finalizeState_GunUp(GM_CTX) {
    return;
}

/* 0x808BD5C0: daWarpCannon_c::executeState_GunUp (its StateID's, sinit) */
static void wc_executeState_GunUp(GM_CTX) {
    I2_FN(0x808BD5C0u);
    R(4) = 8192;
    R(5) = 256;
    NV_R(31, R(3));
    R(3) = R(3) + 1698;
    BL(0x808BD5E4u, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WC_SID_SHOOTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808BD608u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808BD620: daWarpCannon_c::initializeState_ShootWait (its StateID's, sinit) */
static void wc_initializeState_ShootWait(GM_CTX) {
    I2_FN(0x808BD620u);
    gptr sp = gm_frame_sp;
    R(4) = 256;
    R(5) = 4;
    R(0) = 16;
    R(6) = 32;
    R(7) = 256;
    NV_R(31, R(3));
    R(8) = 0;
    R(9) = 256;
    gm_set_u32(sp + 8, R(0));
    R(10) = 16;
    R(3) = R(3) + 1636;
    BL(0x808BD660u, fn_800DF860);
    R(0) = 32;
    gm_set_u8(R(31) + 1701, (uint8_t)R(0));
}

/* 0x808BD680: daWarpCannon_c::finalizeState_ShootWait (its StateID's, sinit) */
static void wc_finalizeState_ShootWait(GM_CTX) {
    R(0) = 8192;
    st16(base, (R(3) + 1698), R(0));
}

/* 0x808BD690: daWarpCannon_c::executeState_ShootWait (its StateID's, sinit) */
static void wc_executeState_ShootWait(GM_CTX) {
    I2_FN(0x808BD690u);
    NV_R(31, R(3));
    R(3) = R(3) + 1636;
    BL(0x808BD6ACu, fn_800DF890);
    R(4) = gm_u8(R(31) + 1701);
    R(0) = R(3) + 8192;
    st16(base, (R(31) + 1698), R(0));
    R(3) = R(4) - 1;
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    gm_set_u8(R(31) + 1701, (uint8_t)R(3));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WC_SID_SCROLL;
        ctx->ctr = R(12);
        { ctx->lr = 0x808BD6E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808BD700: daWarpCannon_c::initializeState_Scroll (its StateID's, sinit) */
static void wc_initializeState_Scroll(GM_CTX) {
    R(0) = 64;
    gm_set_u8(R(3) + 1701, (uint8_t)R(0));
}

/* 0x808BD710: daWarpCannon_c::finalizeState_Scroll (its StateID's, sinit) */
static void wc_finalizeState_Scroll(GM_CTX) {
    return;
}

/* 0x808BD720: daWarpCannon_c::executeState_Scroll (its StateID's, sinit) */
static void wc_executeState_Scroll(GM_CTX) {
    I2_FN(0x808BD720u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, WC_RO_BD58);
    LFS(2, R(30) + 148);
    NV_R(28, R(3));
    FU(4) = FU(2);
    LFS(1, R(30) + 144);
    NV_R(29, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    R(3) = sp + 12;
    LFS(3, R(30) + 152);
    LFS(0, R(29) + 88);
    STFS(sp + 12, 0);
    BL(0x808BD770u, hle_fn_8015F140);
    LFS(0, sp + 12);
    NV_R(31, 0x80430000u);
    STFS(R(29) + 88, 0);
    R(3) = sp + 8;
    LFS(1, R(30) + 56);
    R(4) = gm_u32(DBG_C_M_BG_P);
    LFS(2, R(30) + 148);
    R(4) = R(4) + 0x90000u;
    LFS(3, R(30) + 156);
    LFS(0, R(4) + 272);
    STFS(sp + 8, 0);
    LFS(4, R(30) + 160);
    BL(0x808BD7A4u, hle_fn_8015F140);
    R(3) = gm_u32(R(31) - 25136);
    LFS(0, sp + 8);
    R(3) = R(3) + 0x90000u;
    STFS(R(3) + 272, 0);
    R(3) = gm_u8(R(28) + 1701);
    R(0) = R(3) - 1;
    gm_set_u8(R(28) + 1701, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WC_SID_SHOOT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808BD7E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808BD810: daWarpCannon_c::initializeState_Shoot (its StateID's, sinit) */
static void wc_initializeState_Shoot(GM_CTX) {
    I2_FN(0x808BD810u);
    gptr sp = gm_frame_sp;
    R(4) = WC_DATA_FA00;
    NV_R(31, R(3));
    R(3) = R(3) + 1004;
    BL(0x808BD834u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1072;
    R(4) = R(31) + 1008;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x808BD84Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1008;
    LFS(1, F_0_BD58);
    R(4) = R(31) + 1072;
    BL(0x808BD860u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1072;
    LFS(1, F_1_BD90);
    BL(0x808BD870u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31);
    BL(0x808BD878u, hle_fn_2_14F4E0);
}

/* 0x808BD890: daWarpCannon_c::finalizeState_Shoot (its StateID's, sinit) */
static void wc_finalizeState_Shoot(GM_CTX) {
    return;
}

/* 0x808BD8A0: daWarpCannon_c::executeState_Shoot (its StateID's, sinit) */
static void wc_executeState_Shoot(GM_CTX) {
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808BD8B0: daWarpCannon_c::dtor (vtable 0x8097FA70 + 0x48) */
static void wc_dtor(GM_CTX) {
    I2_FN(0x808BD8B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1408;
        BL(0x808BD8E0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1180;
        R(4) = -1;
        BL(0x808BD8ECu, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1128;
        R(4) = -1;
        BL(0x808BD8F8u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808BD908u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x808BD914u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x808BD920u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808BD92Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808BD93Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808BD960: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wc_sinit(GM_CTX) {
    I2_FN(0x808BD960u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 400;
    NV_R(29, WC_PROFILE);
    R(3) = R(29) + 456;
    NV_R(27, gm_u32(R(29) + 456));
    R(6) = R(29) + 468;
    R(5) = R(29) + 480;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, WC_BSS_F9D0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 816;
    R(10) = gm_u32(R(29) + 468);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 480);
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
    BL(0x808BD9E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 356));
    NV_R(30, WC_DATA_FE5C);
    R(12) = gm_u32(sp + 360);
    NV_R(31, 0x808C0000u);
    R(11) = gm_u32(sp + 364);
    R(4) = R(31) - 7936;
    R(10) = gm_u32(sp + 344);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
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
    BL(0x808BDA4Cu, __register_global_object_8076D820);
    R(3) = R(29) + 492;
    R(6) = R(29) + 504;
    R(5) = R(29) + 516;
    NV_R(27, gm_u32(R(29) + 492));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 848;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 504);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 516);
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
    BL(0x808BDAACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 7936;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x808BDB08u, __register_global_object_8076D820);
    R(3) = R(29) + 528;
    R(6) = R(29) + 540;
    R(5) = R(29) + 552;
    NV_R(27, gm_u32(R(29) + 528));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 884;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 540);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 552);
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
    BL(0x808BDB68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 7936;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x808BDBC4u, __register_global_object_8076D820);
    R(3) = R(29) + 564;
    R(6) = R(29) + 576;
    R(5) = R(29) + 588;
    NV_R(27, gm_u32(R(29) + 564));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 920;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 576);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 588);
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
    BL(0x808BDC24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 7936;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x808BDC80u, __register_global_object_8076D820);
    R(3) = R(29) + 600;
    R(6) = R(29) + 612;
    R(5) = R(29) + 624;
    NV_R(27, gm_u32(R(29) + 600));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 960;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 612);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 624);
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
    BL(0x808BDCE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 7936;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x808BDD3Cu, __register_global_object_8076D820);
    R(3) = R(29) + 636;
    R(6) = R(29) + 648;
    R(5) = R(29) + 660;
    NV_R(27, gm_u32(R(29) + 636));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 996;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 648);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 660);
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
    BL(0x808BDD9Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 7936;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x808BDDF8u, __register_global_object_8076D820);
    R(3) = R(29) + 672;
    R(6) = R(29) + 684;
    R(5) = R(29) + 696;
    NV_R(27, gm_u32(R(29) + 672));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1032;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 684);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 696);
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
    BL(0x808BDE58u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 7936;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x808BDEB4u, __register_global_object_8076D820);
    R(3) = R(29) + 708;
    R(6) = R(29) + 720;
    R(5) = R(29) + 732;
    NV_R(27, gm_u32(R(29) + 708));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1064;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 720);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 732);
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
    BL(0x808BDF14u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 7936;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 464, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808BDF70u, __register_global_object_8076D820);
    R(3) = R(29) + 744;
    R(6) = R(29) + 756;
    R(5) = R(29) + 768;
    NV_R(27, gm_u32(R(29) + 744));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1100;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 756);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 768);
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
    BL(0x808BDFD0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 7936;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 528, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808BE02Cu, __register_global_object_8076D820);
    R(3) = R(29) + 780;
    R(6) = R(29) + 792;
    R(5) = R(29) + 804;
    NV_R(27, gm_u32(R(29) + 780));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1132;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 792);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 804);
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
    BL(0x808BE08Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 7936;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 576;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 592, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808BE0E8u, __register_global_object_8076D820);
    R(11) = sp + 400;
}

/* 0x808BE280: the profile's build (AC_WATER_BUBBLE_CANNON): new daWaterBubbleCannon_c, its constructor inlined (the vtable 0x8097FEA0) */
static void wbc_build(GM_CTX) {
    I2_FN(0x808BE280u);
    R(3) = 1320;
    BL(0x808BE298u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BE2A8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = WBC_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808BE2BCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x808BE2CCu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1072;
        BL(0x808BE2D4u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x808BE2F0: daWaterBubbleCannon_c::create (vtable 0x8097FEA0 + 0x8) */
static void wbc_create(GM_CTX) {
    I2_FN(0x808BE2F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, WBC_BSS_FC68);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(4), 4) & 0xFu;
    CR0(ctx, R(0));
    R(4) = R(4) & 0xFu;
    gm_set_u32(R(3) + 1300, R(4));
    gm_set_u32(R(3) + 1304, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 4;
        gm_set_u32(R(3) + 1308, R(0));
        R(4) = R(31) + 144;
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808BE344u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 12));
        R(3) = 1;
        return;
    }
    BL(0x808BE34Cu, hle_fn_2_150D00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 16;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808BE370u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 12));
        R(3) = 1;
        return;
    }
    R(3) = R(30);
    BL(0x808BE37Cu, hle_fn_2_150CF0);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(4) = R(31) + 80;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BE394u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808BE3B0: daWaterBubbleCannon_c::execute (vtable 0x8097FEA0 + 0x20) */
static void wbc_execute(GM_CTX) {
    I2_FN(0x808BE3B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808BE3D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808BE3E0u, hle_fn_2_150C80);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808BE3ECu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808BE410: daWaterBubbleCannon_c::draw (vtable 0x8097FEA0 + 0x2C) */
static void wbc_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808BE420: daWaterBubbleCannon_c::doDelete (vtable 0x8097FEA0 + 0x14) */
static void wbc_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808BE430: (empty; no StateID or vtable here refers to it) (by use) */
static void wbc_noop_be430(GM_CTX) {
    return;
}

/* 0x808BE440: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 4, + 172, + 176, + 180 */
static void wbc_be440(GM_CTX) {
    I2_FN(0x808BE440u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(8) = R(3);
    R(5) = R(8) + 172;
    LFS(0, F_0_BE10);
    R(6) = 0;
    LFS(1, R(3) + AC_POS_Z);
    R(7) = 0;
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_X);
    R(3) = 379;
    STFS(sp + 44, 3);
    R(4) = gm_u32(R(8) + 4);
    STFS(sp + 12, 2);
    STFS(sp + 28, 1);
    STFS(sp + 40, 0);
    BL(0x808BE48Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x808BE4A0: not read further (by use): no calls */
static void wbc_be4a0(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 1312, R(0));
}

/* 0x808BE4B0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 1304 */
static void wbc_be4b0(GM_CTX) {
    I2_FN(0x808BE4B0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 554;
        BL(0x808BE4ECu, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(31) + 1304);
        R(0) = gm_u32(R(3) + 984);
        if (CMPU(R(4), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x808BE510: daWaterBubbleCannon_c::initializeState_SearchID (its StateID's, sinit) */
static void wbc_initializeState_SearchID(GM_CTX) {
    return;
}

/* 0x808BE520: daWaterBubbleCannon_c::finalizeState_SearchID (its StateID's, sinit) */
static void wbc_finalizeState_SearchID(GM_CTX) {
    return;
}

/* 0x808BE530: daWaterBubbleCannon_c::executeState_SearchID (its StateID's, sinit) */
static void wbc_executeState_SearchID(GM_CTX) {
    I2_FN(0x808BE530u);
    NV_R(31, R(3));
    BL(0x808BE548u, hle_fn_2_150D00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x808BE55Cu, hle_fn_2_150CF0);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WBC_SID_PARENTMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x808BE578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808BE590: daWaterBubbleCannon_c::initializeState_ParentMove (its StateID's, sinit) */
static void wbc_initializeState_ParentMove(GM_CTX) {
    return;
}

/* 0x808BE5A0: daWaterBubbleCannon_c::finalizeState_ParentMove (its StateID's, sinit) */
static void wbc_finalizeState_ParentMove(GM_CTX) {
    return;
}

/* 0x808BE5B0: daWaterBubbleCannon_c::executeState_ParentMove (its StateID's, sinit) */
static void wbc_executeState_ParentMove(GM_CTX) {
    I2_FN(0x808BE5B0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1312);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        BL(0x808BE5D8u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(3) + 988);
            if (CMPU(R(0), 0x1u) == 0) {
                R(3) = R(31);
                BL(0x808BE5F4u, hle_fn_2_150C90);
            }
        }
    }
}

/* 0x808BE610: daWaterBubbleCannon_c::initializeState_Move (its StateID's, sinit) */
static void wbc_initializeState_Move(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + 1308, R(0));
}

/* 0x808BE620: daWaterBubbleCannon_c::finalizeState_Move (its StateID's, sinit) */
static void wbc_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808BE630: daWaterBubbleCannon_c::executeState_Move (its StateID's, sinit) */
static void wbc_executeState_Move(GM_CTX) {
    R(4) = gm_u32(R(3) + 1308);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1308, R(0));
    }
    R(0) = gm_u32(R(3) + 1308);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + 4);
    R(4) = rotl32(R(0), 28) & 0xFu;
    R(0) = R(4) + 1;
    R(0) = ((int32_t)R(0) * 60);
    gm_set_u32(R(3) + 1308, R(0));
    hle_fn_2_150C90(ctx, base); return;
}

/* 0x808BE668: (empty; no StateID or vtable here refers to it) (by use) */
static void wbc_noop_be668(GM_CTX) {
    return;
}

/* 0x808BE670: daWaterBubbleCannon_c::dtor (vtable 0x8097FEA0 + 0x48) */
static void wbc_dtor(GM_CTX) {
    I2_FN(0x808BE670u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1072;
        BL(0x808BE6A0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x808BE6ACu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x808BE6B8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808BE6C4u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808BE6D4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808BE6F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wbc_sinit(GM_CTX) {
    I2_FN(0x808BE6F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(28, WBC_PROFILE);
    R(3) = R(28) + 240;
    NV_R(27, gm_u32(R(28) + 240));
    R(6) = R(28) + 252;
    R(5) = R(28) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, WBC_BSS_FC68);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 352;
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
    BL(0x808BE774u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, WBC_DATA_0068);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x808C0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 5776;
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
    BL(0x808BE7DCu, __register_global_object_8076D820);
    R(3) = R(28) + 276;
    R(6) = R(28) + 288;
    R(5) = R(28) + 300;
    NV_R(27, gm_u32(R(28) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 392;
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
    BL(0x808BE83Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 5776;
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
    BL(0x808BE898u, __register_global_object_8076D820);
    R(3) = R(28) + 312;
    R(6) = R(28) + 324;
    R(5) = R(28) + 336;
    NV_R(27, gm_u32(R(28) + 312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 436;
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
    BL(0x808BE8F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 5776;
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
    BL(0x808BE954u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x808BEAF0: the profile's build (AC_WATER_BUBBLE_PARENT): new daWaterBubbleParent_c, its constructor inlined (the vtable 0x809800B0) */
static void wbp_build(GM_CTX) {
    I2_FN(0x808BEAF0u);
    R(3) = 992;
    BL(0x808BEB08u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BEB18u, __ct__13dActorState_cFv_80066FC0);
        R(3) = WBP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808BEB40: daWaterBubbleParent_c::create (vtable 0x809800B0 + 0x8) */
static void wbp_create(GM_CTX) {
    I2_FN(0x808BEB40u);
    R(4) = WBP_SID_MOVE;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(5) = rotl32(R(0), 28) & 0xFu;
    R(0) = rotl32(R(0), 4) & 0xFu;
    R(5) = R(5) + 1;
    gm_set_u32(R(3) + 984, R(0));
    R(0) = ((int32_t)R(5) * 60);
    gm_set_u32(R(3) + 976, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BEB80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808BEBA0: daWaterBubbleParent_c::execute (vtable 0x809800B0 + 0x20) */
static void wbp_execute(GM_CTX) {
    I2_FN(0x808BEBA0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BEBBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808BEBD0: daWaterBubbleParent_c::draw (vtable 0x809800B0 + 0x2C) */
static void wbp_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808BEBE0: daWaterBubbleParent_c::doDelete (vtable 0x809800B0 + 0x14) */
static void wbp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808BEBF0: daWaterBubbleParent_c::initializeState_Move (its StateID's, sinit) */
static void wbp_initializeState_Move(GM_CTX) {
    return;
}

/* 0x808BEC00: daWaterBubbleParent_c::finalizeState_Move (its StateID's, sinit) */
static void wbp_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808BEC10: daWaterBubbleParent_c::executeState_Move (its StateID's, sinit) */
static void wbp_executeState_Move(GM_CTX) {
    R(4) = gm_u32(R(3) + 976);
    if (CMPS(R(4), 0) != 0) {
        R(4) = R(4) - 1;
        R(0) = 0;
        gm_set_u32(R(3) + 976, R(4));
        gm_set_u8(R(3) + 988, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(3) + 976);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = gm_u32(R(3) + 4);
    R(0) = 1;
    gm_set_u8(R(3) + 988, (uint8_t)R(0));
    R(4) = R(4) & 0xFu;
    R(0) = R(4) + 1;
    R(0) = ((int32_t)R(0) * 60);
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x808BEC60: daWaterBubbleParent_c::dtor (vtable 0x809800B0 + 0x48) */
static void wbp_dtor(GM_CTX) {
    I2_FN(0x808BEC60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808BEC8Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808BEC9Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808BECC0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wbp_sinit(GM_CTX) {
    I2_FN(0x808BECC0u);
    gptr sp = gm_frame_sp;
    R(7) = WBP_PROFILE;
    R(3) = R(7) + 240;
    R(6) = R(7) + 252;
    R(5) = R(7) + 264;
    R(4) = R(7) + 276;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 240));
    R(10) = gm_u32(R(7) + 252);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 712;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 264);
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
    BL(0x808BED44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 712;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, WBP_DATA_01D8);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808BEDD0;
    R(9) = gm_u32(sp + 24);
    R(5) = WBP_BSS_FD28;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 712, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808BEDB0u, __register_global_object_8076D820);
}

/* 0x808BEF50: the profile's build (WATER_LIFT): new daWaterLift_c, its constructor inlined (the vtable 0x8098021C) */
static void wl_build(GM_CTX) {
    I2_FN(0x808BEF50u);
    R(3) = 1392;
    BL(0x808BEF70u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BEF80u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        NV_R(29, R(30) + 980);
        R(3) = WL_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x808BEFA0u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 28, R(31));
        R(3) = R(29) + 32;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x808BEFC4u, __construct_array_802DC9A0);
        R(3) = R(30) + 1288;
        BL(0x808BEFCCu, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(30);
}

/* 0x808BEFF0: daWaterLift_c::create (vtable 0x8098021C + 0x8) */
static void wl_create(GM_CTX) {
    I2_FN(0x808BEFF0u);
    gptr sp = gm_frame_sp;
    NV_R(30, WL_RO_BE18);
    NV_R(29, R(3));
    R(3) = R(3) + AC_SCALE_X;
    R(4) = R(29) + AC_POS_Z;
    BL(0x808BF020u, hle_fn_800437D0);
    LFS(0, R(30) + 24);
    R(0) = 0;
    LFS(1, R(30) + 20);
    NV_R(31, 4);
    STFS(sp + 8, 1);
    R(3) = R(29) + 980;
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    gm_set_u32(R(29) + 1280, R(31));
    STFS(R(29) + 1228, 1);
    STFS(R(29) + 1232, 0);
    STFS(R(29) + 1236, 0);
    gm_set_u32(R(29) + 1284, R(0));
    st16(base, (R(29) + 1264), R(0));
    st16(base, (R(29) + 1266), R(0));
    st16(base, (R(29) + 1268), R(0));
    BL(0x808BF064u, fn_800C06C0);
    LFS(0, R(30) + 28);
    R(3) = 0x80430000u;
    LFS(1, R(30) + 24);
    R(4) = R(29);
    LFS(3, F_8_B7A8);
    R(3) = 0x80430000u;
    STFS(R(29) + AC_SCALE_X, 0);
    FU(2) = FU(1);
    LFS(4, R(30) + 32);
    R(5) = 0;
    R(0) = gm_u8(D_80429D28);
    R(3) = R(29) + 1288;
    gm_set_u8(R(29) + 1362, (uint8_t)R(0));
    LFS(5, R(30) + 36);
    R(6) = 1;
    R(7) = 0;
    BL(0x808BF0A8u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    gm_set_u32(R(29) + 1348, R(31));
    R(3) = R(29) + 1288;
    BL(0x808BF0B4u, addToList__13BasicColliderFv_800DAE80);
    LFS(1, R(30) + 40);
    R(3) = R(29) + 980;
    R(4) = R(29) + AC_POS_X;
    BL(0x808BF0C4u, fn_800C0750);
    LFS(2, R(30) + 24);
    LFS(1, R(30) + 40);
    R(3) = R(29) + 916;
    LFS(0, R(30) + 44);
    R(4) = WL_SID_WAKI;
    STFS(R(29) + 800, 2);
    STFS(R(29) + 804, 2);
    STFS(R(29) + 792, 1);
    STFS(R(29) + 796, 0);
    STFS(R(29) + 208, 2);
    STFS(R(29) + 212, 2);
    STFS(R(29) + 216, 2);
    R(12) = gm_u32(R(29) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BF108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x808BF130: daWaterLift_c::execute (vtable 0x8098021C + 0x20) */
static void wl_execute(GM_CTX) {
    I2_FN(0x808BF130u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x808BF14Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808BF170u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1288);
        R(3) = R(31) + 1288;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x808BF184u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80940000u;
        R(3) = R(31) + 980;
        LFS(1, F_64_BE40);
        R(4) = R(31) + AC_POS_X;
        BL(0x808BF198u, fn_800C0750);
        R(3) = 1;
    }
}

/* 0x808BF1B0: daWaterLift_c::draw (vtable 0x8098021C + 0x2C) */
static void wl_draw(GM_CTX) {
    I2_FN(0x808BF1B0u);
    R(3) = R(3) + 980;
    BL(0x808BF1C4u, fn_800C07B0);
    R(3) = 1;
}

/* 0x808BF1E0: daWaterLift_c::doDelete (vtable 0x8098021C + 0x14) */
static void wl_doDelete(GM_CTX) {
    I2_FN(0x808BF1E0u);
    R(3) = R(3) + 1288;
    BL(0x808BF1F4u, fn_800DAED0);
    R(3) = 1;
}

/* 0x808BF210: daWaterLift_c::initializeState_Waki (its StateID's, sinit) */
static void wl_initializeState_Waki(GM_CTX) {
    R(4) = WL_RO_BE18;
    LFS(1, R(4) + 24);
    LFS(2, R(4) + 48);
    LFS(0, R(4) + 52);
    STFS(R(3) + AC_ACCEL_Y, 2);
    STFS(R(3) + AC_SPEED_MAX_X, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
    STFS(R(3) + 252, 1);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
}

/* 0x808BF250: daWaterLift_c::finalizeState_Waki (its StateID's, sinit) */
static void wl_finalizeState_Waki(GM_CTX) {
    return;
}

/* 0x808BF260: daWaterLift_c::executeState_Waki (its StateID's, sinit) */
static void wl_executeState_Waki(GM_CTX) {
    I2_FN(0x808BF260u);
    NV_R(31, R(3));
    BL(0x808BF278u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x808BF280u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80430000u;
    LFS(0, R(31) + AC_POS_Y);
    R(3) = gm_u32(R(3) - 25136);
    R(3) = R(3) + 0x90000u;
    LFS(1, R(3) - 316);
    if (wm_fle(GM_PASS, 0, 1)) {
        STFS(R(31) + AC_POS_Y, 1);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(31) + 916);
        R(4) = WL_SID_MOVE;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808BF2C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808BF2E0: daWaterLift_c::initializeState_Move (its StateID's, sinit) */
static void wl_initializeState_Move(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80940000u;
    R(5) = gm_u32(R(5) - 24320);
    R(0) = 0;
    LFS(0, F_0_BE30);
    LFS(1, R(5) + 2240);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    st16(base, (R(3) + 1384), R(0));
}

/* 0x808BF310: daWaterLift_c::finalizeState_Move (its StateID's, sinit) */
static void wl_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808BF320: daWaterLift_c::executeState_Move (its StateID's, sinit) */
static void wl_executeState_Move(GM_CTX) {
    I2_FN(0x808BF320u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808BF338u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = (int16_t)ld16(base, (R(31) + 1384));
    R(4) = sp + 8;
    R(0) = R(3) + 768;
    st16(base, (R(31) + 1384), R(0));
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x808BF360u, hle_SinFIdx__Q24nw4r4mathFf);
    R(4) = 0x80430000u;
    R(3) = 0x80940000u;
    LFS(0, F_2_BE34);
    R(4) = gm_u32(R(4) - 25136);
    FS(0, F(0) * F(1));
    R(3) = R(4) + 0x90000u;
    LFS(1, R(3) - 316);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x808BF3A0: daWaterLift_c::dtor (vtable 0x8098021C + 0x48) */
static void wl_dtor(GM_CTX) {
    I2_FN(0x808BF3A0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x508u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808BF3D8u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x3D4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 32;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 3;
            BL(0x808BF3F8u, __destroy_arr_802DCA98);
            R(3) = R(31);
            R(4) = -1;
            BL(0x808BF404u, __dt__16dHeapAllocator_cFv_80069060);
        }
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x808BF418u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x808BF428u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808BF450: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wl_sinit(GM_CTX) {
    I2_FN(0x808BF450u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, WL_PROFILE);
    R(3) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 240));
    R(6) = R(29) + 252;
    R(5) = R(29) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, WL_BSS_FD68);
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
    BL(0x808BF4D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, WL_DATA_0380);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x808C0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 2544;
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
    BL(0x808BF53Cu, __register_global_object_8076D820);
    R(3) = R(29) + 276;
    R(6) = R(29) + 288;
    R(5) = R(29) + 300;
    NV_R(27, gm_u32(R(29) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 340;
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
    BL(0x808BF59Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 2544;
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
    BL(0x808BF5F8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x808BF790: the profile's build (AC_WATER_MOVE): new daWaterMove_c, its constructor inlined (the vtable 0x80980450) */
static void wa_build(GM_CTX) {
    I2_FN(0x808BF790u);
    R(3) = 1216;
    BL(0x808BF7ACu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BF7BCu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 980;
        R(4) = WA_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x808BF7D0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1008, R(31));
        R(3) = R(30) + 1012;
        BL(0x808BF7E0u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(30) + 1076, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1080, R(3));
        R(3) = R(30) + 1092;
        gm_set_u32(R(30) + 1084, R(31));
        gm_set_u32(R(30) + 1088, R(31));
        BL(0x808BF800u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1080, R(3));
        gm_set_u32(R(30) + 1120, R(31));
    }
    R(3) = R(30);
}

/* 0x808BF830: the profile's build (AC_WATER_MOVE_REGULAR): new daWaterMove_c, as 0x808BF790's (the same code) */
static void wa_build_regular(GM_CTX) {
    I2_FN(0x808BF830u);
    R(3) = 1216;
    BL(0x808BF84Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BF85Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 980;
        R(4) = WA_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x808BF870u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1008, R(31));
        R(3) = R(30) + 1012;
        BL(0x808BF880u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(30) + 1076, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1080, R(3));
        R(3) = R(30) + 1092;
        gm_set_u32(R(30) + 1084, R(31));
        gm_set_u32(R(30) + 1088, R(31));
        BL(0x808BF8A0u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1080, R(3));
        gm_set_u32(R(30) + 1120, R(31));
    }
    R(3) = R(30);
}

/* 0x808BF8D0: daWaterMove_c::create (vtable 0x80980450 + 0x8) */
static void wa_create(GM_CTX) {
    I2_FN(0x808BF8D0u);
    gptr sp = gm_frame_sp;
    R(7) = 0x43300000u;
    NV_R(31, WA_BSS_FDE8);
    NV_R(30, R(3));
    NV_R(29, WA_RO_BE58);
    LFS(3, R(29) + 68);
    R(8) = gm_u32(R(3) + FB_PARAM);
    LFS(2, R(3) + AC_POS_X);
    R(0) = rotl32(R(8), 20) & 0x3u;
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(29) + 72);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    R(6) = rotl32(R(8), 24) & 0xFu;
    R(5) = R(8) & 0xFu;
    R(4) = rotl32(R(8), 8) & 0xFFu;
    gm_set_u32(sp + 40, R(7));
    NV_R(28, rotl32(R(8), 28) & 0xFu);
    gm_set_u32(sp + 48, R(7));
    STFS(R(3) + AC_POS_Z, 3);
    STFS(R(3) + 1124, 2);
    STFS(R(3) + 1128, 1);
    STFS(R(3) + 1132, 3);
    gm_set_u8(R(3) + 840, (uint8_t)R(6));
    gm_set_u32(R(3) + 1200, R(5));
    gm_set_u32(R(3) + 1196, R(4));
    STFS(R(3) + 1184, 0);
    gm_set_u32(R(3) + 1204, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(3) + 1204, R(0));
    }
    LFS(1, R(29) + 76);
    BL(0x808BF970u, hle_fn_800B2F10);
    STFS(R(30) + 1160, 1);
    LFS(1, R(29) + 76);
    BL(0x808BF97Cu, hle_fn_800B2F10);
    STFS(R(30) + 1164, 1);
    LFS(1, R(29) + 76);
    BL(0x808BF988u, hle_fn_800B2F10);
    STFS(R(30) + 1168, 1);
    LFS(1, R(29) + 76);
    BL(0x808BF994u, hle_fn_800B2F10);
    STFS(R(30) + 1172, 1);
    R(3) = R(30);
    BL(0x808BF9A0u, hle_fn_2_1524C0);
    R(0) = gm_u32(R(30) + 1200);
    if (CMPS(R(0), 0) == 0) {
        gm_set_u32(sp + 44, R(28));
        LFS(2, R(30) + AC_POS_Y);
        gm_set_u32(sp + 52, R(28));
        { uint32_t ea_ = (R(29) + 88); FU(4) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
        FS(1, F(1) - F(4));
        LFS(3, R(29) + 80);
        FS(0, F(0) - F(4));
        STFS(R(30) + 1156, 2);
        FS(1, F(3) * F(1));
        FS(0, F(3) * F(0));
        FS(1, F(2) - F(1));
        FS(0, F(2) + F(0));
        STFS(R(30) + 1152, 1);
        STFS(R(30) + 1148, 0);
    } else {
        gm_set_u32(sp + 44, R(28));
        LFS(2, R(30) + AC_POS_X);
        gm_set_u32(sp + 52, R(28));
        { uint32_t ea_ = (R(29) + 88); FU(4) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
        FS(1, F(1) - F(4));
        LFS(3, R(29) + 80);
        FS(0, F(0) - F(4));
        STFS(R(30) + 1156, 2);
        FS(1, F(3) * F(1));
        FS(0, F(3) * F(0));
        FS(1, F(2) - F(1));
        FS(0, F(2) + F(0));
        STFS(R(30) + 1152, 1);
        STFS(R(30) + 1148, 0);
    }
    LFS(0, R(30) + AC_POS_X);
    R(3) = 0x80430000u;
    STFS(sp + 8, 0);
    R(6) = R(29) + 56;
    R(3) = gm_u32(R(3) - 24320);
    R(5) = 0;
    LFS(0, R(30) + AC_POS_Y);
    R(4) = sp + 8;
    STFS(sp + 12, 0);
    LFS(0, R(30) + AC_POS_Z);
    STFS(sp + 16, 0);
    R(8) = gm_u32(R(30) + 1204);
    R(7) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(0) = R(8) + 3;
    LFS(0, R(6) + R(7));
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    gm_set_u8(sp + 33, (uint8_t)R(5));
    gm_set_u8(sp + 32, (uint8_t)R(0));
    BL(0x808BFA80u, fn_800EB5C0);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    gm_set_u32(R(30) + 1188, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = 2;
        gm_set_u32(R(30) + 1200, R(0));
        R(3) = R(30) + 916;
        R(4) = R(31) + 16;
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808BFAACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 76));
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(30) + 1200);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 80;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808BFAD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 76));
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(4) = R(31) + 144;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BFAF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 76));
    R(3) = 1;
}

/* 0x808BFB20: daWaterMove_c::execute (vtable 0x80980450 + 0x20) */
static void wa_execute(GM_CTX) {
    I2_FN(0x808BFB20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1192);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1192, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BFB58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(5) = gm_u32(R(31) + 1188);
    R(3) = gm_u32(R(3) - 24320);
    R(4) = R(31) + AC_POS_X;
    BL(0x808BFB6Cu, fn_800EBB70);
    R(3) = R(31);
    BL(0x808BFB74u, hle_fn_2_152890);
    R(3) = R(31);
    BL(0x808BFB7Cu, hle_fn_2_152610);
    R(12) = gm_u32(R(31) + 1080);
    R(3) = R(31) + 1080;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BFB90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + AC_POS_Z);
    R(3) = R(31);
    LFS(0, R(31) + 1132);
    LFS(2, R(31) + AC_POS_Y);
    FS(3, F(1) - F(0));
    LFS(0, R(31) + 1128);
    LFS(1, R(31) + AC_POS_X);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + 1124);
    STFS(sp + 16, 3);
    FS(0, F(1) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(R(31) + 1136, 0);
    STFS(R(31) + 1140, 2);
    STFS(R(31) + 1144, 3);
    BL(0x808BFBD4u, hle_fn_2_152A70);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808BFBE0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808BFC00: daWaterMove_c::draw (vtable 0x80980450 + 0x2C) */
static void wa_draw(GM_CTX) {
    I2_FN(0x808BFC00u);
    { uint32_t ea_ = R(3) + 1012; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BFC1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808BFC30: daWaterMove_c::doDelete (vtable 0x80980450 + 0x14) */
static void wa_doDelete(GM_CTX) {
    I2_FN(0x808BFC30u);
    R(4) = R(3);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24320);
    R(4) = gm_u32(R(4) + 1188);
    BL(0x808BFC50u, fn_800EBB30);
    R(3) = 1;
}

/* 0x808BFC70: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1076, + 1204 (by use) */
static void wa_createModel_fc70(GM_CTX) {
    I2_FN(0x808BFC70u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, WA_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 980;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808BFCB0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 108;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 136;
    R(3) = R(3) + 4;
    BL(0x808BFCC8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(29) + 1204);
    R(4) = R(30) + 84;
    gm_set_u32(R(29) + 1008, R(3));
    R(3) = R(29) + 1008;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x808BFCE4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1012;
    R(4) = sp + 16;
    R(5) = R(29) + 980;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x808BFD08u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1012;
    BL(0x808BFD10u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(29) + 1204);
    R(4) = R(30) + 96;
    R(3) = R(29) + 1008;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x808BFD28u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1076, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 980;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1080;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x808BFD50u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1076);
    R(3) = R(29) + 1080;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1012;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x808BFD70u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1012;
    LFS(1, F_1_BEB8);
    R(4) = R(29) + 1080;
    BL(0x808BFD84u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1012;
    R(4) = -1;
    R(5) = 133;
    BL(0x808BFD94u, hle_fn_8016A2A0);
    R(3) = R(29) + 980;
    BL(0x808BFD9Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808BFDC0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, PSMTXScale_801C0C60, PSMTXConcat_801C0540, fn_8015F140, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 220, + 224, + 228, + 256, + 258 (by use) */
static void wa_calcModel_fdc0(GM_CTX) {
    I2_FN(0x808BFDC0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 24;
    NV_R(30, WA_RO_BE58);
    NV_R(29, R(3));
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
    BL(0x808BFE34u, hle_fn_80064AF0);
    LFS(3, sp + 40);
    R(3) = R(29) + 124;
    LFS(2, sp + 36);
    LFS(1, sp + 32);
    BL(0x808BFE48u, PSMTXTrans_801C0BD0);
    LFS(1, R(29) + AC_SCALE_X);
    R(3) = sp + 144;
    LFS(2, R(29) + AC_SCALE_Y);
    LFS(3, R(29) + AC_SCALE_Z);
    BL(0x808BFE5Cu, PSMTXScale_801C0C60);
    R(3) = R(29) + 124;
    R(4) = sp + 144;
    R(5) = R(3);
    BL(0x808BFE6Cu, PSMTXConcat_801C0540);
    R(0) = gm_u32(R(29) + 1192);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(30) + 72);
        R(3) = R(29) + 1184;
        LFS(2, R(30) + 100);
        LFS(3, R(30) + 104);
        LFS(4, R(30) + 108);
        BL(0x808BFE90u, hle_fn_8015F140);
    } else {
        LFS(1, R(30) + 96);
        R(3) = R(29) + 1184;
        LFS(2, R(30) + 112);
        FU(3) = FU(1);
        LFS(4, R(30) + 116);
        BL(0x808BFEACu, hle_fn_8015F140);
    }
    LFS(0, R(29) + 1160);
    NV_R(31, R(30) + 20);
    LFS(30, R(30) + 20);
    R(3) = R(29) + 124;
    FU(0) = fctiw_bits(F(0), 1);
    LFS(31, R(31) + 16);
    R(4) = sp + 20;
    { uint32_t ea_ = sp + 192; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 196);
    st16(base, sp + 20, R(0));
    BL(0x808BFED8u, hle_applyRotationZ__4mMtxFPs);
    FS(2, F(31) - F(30));
    LFS(0, R(29) + 1184);
    LFS(1, R(30) + 96);
    R(3) = sp + 96;
    FS(0, F(0) * F(2));
    FU(3) = FU(1);
    FS(2, F(30) + F(0));
    BL(0x808BFEF8u, PSMTXScale_801C0C60);
    R(3) = R(29) + 124;
    R(4) = sp + 96;
    R(5) = R(3);
    BL(0x808BFF08u, PSMTXConcat_801C0540);
    LFS(0, R(29) + 1160);
    R(3) = R(29) + 124;
    R(4) = sp + 16;
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 200; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 204);
    st16(base, sp + 16, R(0));
    BL(0x808BFF2Cu, hle_applyRotationZ__4mMtxFPs);
    LFS(4, R(31) + 4);
    R(3) = R(29) + 124;
    LFS(1, R(31) + 20);
    R(4) = sp + 12;
    LFS(0, R(29) + 1164);
    FS(3, F(1) - F(4));
    LFS(2, R(29) + 1184);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    LFS(1, R(29) + 1160);
    LFS(31, R(31) + 8);
    FS(2, F(2) * F(3));
    FU(0) = fctiw_bits(F(0), 1);
    LFS(30, R(31) + 24);
    FS(2, F(4) + F(2));
    { uint32_t ea_ = sp + 208; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 212);
    FS(0, F(1) + F(2));
    STFS(R(29) + 1160, 0);
    st16(base, sp + 12, R(0));
    BL(0x808BFF7Cu, hle_applyRotationZ__4mMtxFPs);
    FS(2, F(30) - F(31));
    LFS(0, R(29) + 1184);
    LFS(1, R(30) + 96);
    R(3) = sp + 48;
    FS(0, F(0) * F(2));
    FU(3) = FU(1);
    FS(2, F(31) + F(0));
    BL(0x808BFF9Cu, PSMTXScale_801C0C60);
    R(3) = R(29) + 124;
    R(4) = sp + 48;
    R(5) = R(3);
    BL(0x808BFFACu, PSMTXConcat_801C0540);
    LFS(0, R(29) + 1164);
    R(3) = R(29) + 124;
    R(4) = sp + 8;
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 216; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 220);
    st16(base, sp + 8, R(0));
    BL(0x808BFFCCu, hle_applyRotationZ__4mMtxFPs);
    LFS(3, R(31) + 12);
    R(3) = R(29) + 1012;
    LFS(0, R(31) + 28);
    R(4) = R(29) + 124;
    LFS(1, R(29) + 1184);
    FS(2, F(0) - F(3));
    LFS(0, R(29) + 1164);
    FS(1, F(1) * F(2));
    FS(1, F(3) + F(1));
    FS(0, F(0) + F(1));
    STFS(R(29) + 1164, 0);
    BL(0x808BFFFCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1012;
    R(4) = 0;
    BL(0x808C0008u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808C0040: not read further (by use): calls testFlag__10daPlBase_cFi, fn_800EBAB0, searchByBaseType__7fBase_cFiP7fBase_c; fields + 908, + 1188, + 1208 */
static void wa_c0040(GM_CTX) {
    I2_FN(0x808C0040u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    NV_R(31, WA_RO_BED0);
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(30, 0x80430000u);
    int at_test_1 = 1;                    /* (the loop is entered at its test) */
    for (;;) {
        if (!at_test_1) do {
            if (CMPS(R(3), 0) == 0) break;
            R(0) = gm_u8(R(3) + 908);
            if (CMPU(R(0), 0x1u) != 0) {
                if (CMPU(R(0), 0x2u) != 0) break;   /* (to the loop's test) */
            }
            R(3) = R(28);
            R(4) = 126;
            BL(0x808C0098u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) {
                LFS(0, R(28) + 172);
                R(4) = sp + 16;
                STFS(sp + 16, 0);
                R(5) = sp + 8;
                R(3) = gm_u32(R(30) - 24320);
                LFS(0, R(28) + 176);
                STFS(sp + 20, 0);
                R(6) = gm_u32(R(27) + 1188);
                R(7) = gm_u8(R(28) + 911);
                BL(0x808C00C8u, fn_800EBAB0);
                R(0) = (int8_t)R(3);
                if (CMPS(R(0), -1) != 0) {
                    R(12) = gm_u32(R(28) + 96);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808C00E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    R(0) = gm_u8(R(31) + R(0));
                    R(0) = R(29) | R(0);
                    NV_R(29, R(0) & 0xFFu);
                }
            }
        } while (0);
        at_test_1 = 0;
        R(4) = R(28);
        R(3) = 2;
        BL(0x808C0108u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(28, R(3));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
    R(0) = gm_u8(R(27) + 1208);
    if (CMPU(R(0), R(29)) != 0) {
        R(0) = 3;
        gm_set_u32(R(27) + 1192, R(0));
    }
    gm_set_u8(R(27) + 1208, (uint8_t)R(29));
    R(11) = sp + 48;
}

/* 0x808C0150: not read further (by use): no calls; fields + 840, + 1148, + 1152, + 1156 */
static void wa_c0150(GM_CTX) {
    LFS(0, R(3) + 1156);
    R(4) = WA_RO_BE58;
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(2, R(3) + 1148);
        R(5) = 0;
        LFS(0, R(4) + 124);
        FS(2, F(2) - F(1));
        FS(3, F(2) * F(0));
    } else {
        LFS(2, R(3) + 1152);
        R(5) = 1;
        LFS(0, R(4) + 124);
        FS(2, F(1) - F(2));
        FS(3, F(2) * F(0));
    }
    LFS(2, R(4) + 128);
    LFS(0, R(4) + 112);
    FS(3, F(3) + F(2));
    if (wm_fge(GM_PASS, 3, 0)) {
        FU(3) = FU(0);
    }
    R(0) = gm_u8(R(3) + 840);
    if (CMPU(R(0), 0x1u) == 0) {
        FU(3) = FU(3) ^ 0x8000000000000000ull;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    FS(1, F(1) + F(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(4) = R(3) + R(0);
        LFS(0, R(4) + 1148);
        if (!wm_fge(GM_PASS, 1, 0)) return;
        FU(1) = FU(0);
        R(0) = 1;
        gm_set_u8(R(3) + 840, (uint8_t)R(0));
        return;
    }
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    LFS(0, R(4) + 1148);
    if (!wm_fle(GM_PASS, 1, 0)) return;
    FU(1) = FU(0);
    R(0) = 0;
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x808C0220: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 1210 */
static void wa_c0220(GM_CTX) {
    I2_FN(0x808C0220u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 10;
    NV_R(29, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + 1210));
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(30, 0x80940000u);
    LFS(0, F_0_00390625_BEDC);
    FS(1, F(0) * F(1));
    BL(0x808C025Cu, hle_CosFIdx__Q24nw4r4mathFf);
    NV_R(31, 0x80940000u);
    R(0) = (int16_t)ld16(base, (R(29) + 1210));
    LFS(0, F_2_BEE0);
    R(3) = sp + 8;
    FS(0, F(0) * F(1));
    STFS(R(29) + 1176, 0);
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) - 16676);
    FS(1, F(0) * F(1));
    BL(0x808C0288u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) - 16672);
    R(3) = (int16_t)ld16(base, (R(29) + 1210));
    FS(0, F(0) * F(1));
    R(0) = R(3) + 1024;
    st16(base, (R(29) + 1210), R(0));
    STFS(R(29) + 1180, 0);
}

/* 0x808C02C0: daWaterMove_c::initializeState_Wait (its StateID's, sinit) */
static void wa_initializeState_Wait(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_BEA0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x808C02E0: daWaterMove_c::finalizeState_Wait (its StateID's, sinit) */
static void wa_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808C02F0: daWaterMove_c::executeState_Wait (its StateID's, sinit) */
static void wa_executeState_Wait(GM_CTX) {
    return;
}

/* 0x808C0300: daWaterMove_c::initializeState_Udmove (its StateID's, sinit) */
static void wa_initializeState_Udmove(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_BEA0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x808C0320: daWaterMove_c::finalizeState_Udmove (its StateID's, sinit) */
static void wa_finalizeState_Udmove(GM_CTX) {
    return;
}

/* 0x808C0330: daWaterMove_c::executeState_Udmove (its StateID's, sinit) */
static void wa_executeState_Udmove(GM_CTX) {
    I2_FN(0x808C0330u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    BL(0x808C034Cu, hle_fn_2_1529A0);
    STFS(R(31) + AC_POS_Y, 1);
}

/* 0x808C0370: daWaterMove_c::initializeState_Lrmove (its StateID's, sinit) */
static void wa_initializeState_Lrmove(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_BEA0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x808C0390: daWaterMove_c::finalizeState_Lrmove (its StateID's, sinit) */
static void wa_finalizeState_Lrmove(GM_CTX) {
    return;
}

/* 0x808C03A0: daWaterMove_c::executeState_Lrmove (its StateID's, sinit) */
static void wa_executeState_Lrmove(GM_CTX) {
    I2_FN(0x808C03A0u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    BL(0x808C03BCu, hle_fn_2_1529A0);
    STFS(R(31) + AC_POS_X, 1);
}

/* 0x808C03E0: daWaterMove_c::dtor (vtable 0x80980450 + 0x48) */
static void wa_dtor(GM_CTX) {
    I2_FN(0x808C03E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1080;
        BL(0x808C0410u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1012;
        R(4) = -1;
        BL(0x808C041Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 980;
        R(4) = -1;
        BL(0x808C0428u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808C0434u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808C0444u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808C0460: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wa_sinit(GM_CTX) {
    I2_FN(0x808C0460u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(28, WA_PROFILE);
    R(3) = R(28) + 376;
    NV_R(27, gm_u32(R(28) + 376));
    R(6) = R(28) + 388;
    R(5) = R(28) + 400;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, WA_BSS_FDE8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 484;
    R(10) = gm_u32(R(28) + 388);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 400);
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
    BL(0x808C04E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, WA_DATA_05F8);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x808C0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 1760;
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
    BL(0x808C054Cu, __register_global_object_8076D820);
    R(3) = R(28) + 412;
    R(6) = R(28) + 424;
    R(5) = R(28) + 436;
    NV_R(27, gm_u32(R(28) + 412));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 512;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 424);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 436);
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
    BL(0x808C05ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 1760;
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
    BL(0x808C0608u, __register_global_object_8076D820);
    R(3) = R(28) + 448;
    R(6) = R(28) + 460;
    R(5) = R(28) + 472;
    NV_R(27, gm_u32(R(28) + 448));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 544;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 460);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 472);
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
    BL(0x808C0668u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 1760;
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
    BL(0x808C06C4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x808C0860: the profile's build (AC_WATER_XINFINITE_MOVE): new daWaterXinfinitMove_c, its constructor inlined (the vtable 0x80980640) */
static void wxm_build(GM_CTX) {
    I2_FN(0x808C0860u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 0x20000u;
    R(3) = R(3) - 23352;
    BL(0x808C0880u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808C0890u, __ct__13dActorState_cFv_80066FC0);
        NV_R(27, R(28) + 976);
        R(3) = WXM_VTABLE;
        gm_set_u32(R(28) + 96, R(3));
        R(3) = R(27);
        BL(0x808C08A8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(27) + 28, R(29));
        R(3) = R(27) + 32;
        BL(0x808C08B8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 96;
        BL(0x808C08C0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 172;
        NV_R(31, D_803295D8);
        gm_set_u32(R(27) + 160, R(31));
        gm_set_u32(R(27) + 164, R(29));
        gm_set_u32(R(27) + 168, R(29));
        BL(0x808C08DCu, hle___ct__12mAllocator_cFv);
        R(3) = R(27) + 216;
        NV_R(30, D_80329578);
        gm_set_u32(R(27) + 160, R(30));
        gm_set_u32(R(27) + 200, R(29));
        gm_set_u32(R(27) + 204, R(31));
        gm_set_u32(R(27) + 208, R(29));
        gm_set_u32(R(27) + 212, R(29));
        BL(0x808C0900u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 204, R(30));
        NV_R(26, R(28) + 1300);
        R(3) = R(26);
        gm_set_u32(R(27) + 244, R(29));
        BL(0x808C0914u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(26) + 28;
        BL(0x808C091Cu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(26) + 56, R(29));
        NV_R(27, R(26) + 64);
        R(3) = R(27);
        gm_set_u32(R(26) + 60, R(29));
        BL(0x808C0930u, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(31, 0x80770000u);
        R(3) = WXM_DATA_0C38;
        NV_R(30, 0x80770000u);
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(27) + 72;
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 4400;
        BL(0x808C095Cu, __construct_array_802DC9A0);
        R(3) = R(27) + 0x10000u;
        R(0) = -1;
        gm_set_u32(R(3) - 12664, R(0));
        NV_R(27, R(26) + 0x10000u);
        R(0) = 255;
        gm_set_u32(R(3) - 12660, R(0));
        NV_R(27, R(27) - 12580);
        R(3) = R(27);
        BL(0x808C0980u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = R(27) + 392;
        R(4) = WXM_DATA_0C58;
        gm_set_u32(R(27) + 0, R(4));
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 20;
        BL(0x808C09A4u, __construct_array_802DC9A0);
        NV_R(30, 0x807B0000u);
        NV_R(31, 0x807B0000u);
        R(3) = R(27) + 752;
        R(6) = 4;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(7) = 20;
        BL(0x808C09C4u, __construct_array_802DC9A0);
        R(3) = R(27) + 832;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(6) = 4;
        R(7) = 20;
        BL(0x808C09DCu, __construct_array_802DC9A0);
        R(3) = R(26) + 0x10000u;
        gm_set_u32(R(3) - 11520, R(29));
        gm_set_u32(R(3) - 11516, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x808C0A10: daWaterXinfinitMove_c::create (vtable 0x80980640 + 0x8) */
static void wxm_create(GM_CTX) {
    I2_FN(0x808C0A10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(27, 0x80430000u);
    R(0) = 0x43300000u;
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(3) + FB_PARAM));
    gm_set_u32(sp + 48, R(0));
    NV_R(30, WXM_BSS_FEA8);
    R(3) = gm_u32(DBG_C_M_BG_P);
    NV_R(31, WXM_RO_BEE8);
    gm_set_u32(sp + 56, R(0));
    BL(0x808C0A5Cu, hle_fn_800789A0);
    F(2) = frsp(F(1));
    R(3) = R(28) + 0x20000u;
    LFS(3, R(31) + 48);
    LFS(0, R(28) + AC_POS_Y);
    STFS(R(28) + AC_POS_X, 1);
    STFS(R(28) + AC_POS_Z, 3);
    STFS(R(3) - 23420, 2);
    STFS(R(3) - 23416, 0);
    STFS(R(3) - 23412, 3);
    NV_R(27, gm_u32(R(27) - 25136));
    R(3) = R(27);
    BL(0x808C0A8Cu, hle_fn_800789A0);
    FU(31) = FU(1);
    R(3) = R(27);
    BL(0x808C0A98u, hle_fn_80078B40);
    R(4) = R(29) & 0xFu;
    R(3) = rotl32(R(29), 28) & 0xFu;
    R(0) = R(4) + 1;
    gm_set_u32(sp + 52, R(0));
    R(0) = R(3) + 1;
    FS(5, F(1) - F(31));
    gm_set_u32(sp + 60, R(0));
    R(3) = R(28) + 0x20000u;
    { uint32_t ea_ = (R(31) + 64); FU(4) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
    FS(2, F(1) - F(4));
    LFS(3, R(31) + 56);
    FS(0, F(0) - F(4));
    LFS(1, R(31) + 52);
    STFS(R(3) - 23364, 5);
    FS(2, F(3) * F(2));
    FS(0, F(3) * F(0));
    FS(2, F(1) * F(2));
    FS(1, F(1) * F(0));
    STFS(R(3) - 23360, 2);
    BL(0x808C0AF0u, __cvt_fp2unsigned_802DCC4C);
    R(4) = rotl32(R(29), 24) & 0xFu;
    R(0) = rotl32(R(29), 20) & 0xFu;
    R(8) = ((int32_t)R(0) * 30);
    R(6) = rotl32(R(29), 13) & 0x1u;
    CR0(ctx, R(6));
    R(9) = R(28) + 0x20000u;
    R(7) = rotl32(R(29), 16) & 0x7u;
    gm_set_u32(R(9) - 23392, R(3));
    R(4) = ((int32_t)R(4) * 30);
    gm_set_u32(R(9) - 23408, R(8));
    R(0) = rotl32(R(29), 18) & 0x1Cu;
    gm_set_u32(R(9) - 23404, R(4));
    R(4) = R(31) + 16;
    R(5) = D_80429D18;
    LFS(0, R(4) + R(0));
    gm_set_u32(R(9) - 23396, R(7));
    gm_set_u32(R(9) - 23388, R(6));
    R(0) = gm_u8(R(5) + 1);
    gm_set_u8(R(9) - 23372, (uint8_t)R(0));
    STFS(R(9) - 23376, 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(sp + 52, R(3));
        LFS(0, R(9) - 23416);
        { uint32_t ea_ = (R(31) + 64); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
        STFS(R(9) - 23380, 0);
        FS(1, F(1) - F(2));
        FS(0, F(0) + F(1));
        STFS(R(9) - 23384, 0);
    } else {
        gm_set_u32(sp + 60, R(3));
        LFS(2, R(9) - 23416);
        { uint32_t ea_ = (R(31) + 64); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
        STFS(R(9) - 23384, 2);
        FS(0, F(0) - F(1));
        FS(0, F(2) - F(0));
        STFS(R(9) - 23380, 0);
    }
    LFS(0, R(28) + AC_POS_X);
    R(3) = 0x80430000u;
    STFS(sp + 20, 0);
    R(5) = R(28) + 0x20000u;
    LFS(1, R(31) + 52);
    R(0) = 0;
    LFS(0, R(28) + AC_POS_Y);
    R(4) = sp + 20;
    STFS(sp + 24, 0);
    R(3) = gm_u32(R(3) - 24320);
    LFS(0, R(28) + AC_POS_Z);
    STFS(sp + 28, 0);
    LFS(0, R(5) - 23364);
    STFS(sp + 32, 0);
    LFS(0, R(5) - 23360);
    FS(0, F(1) + F(0));
    gm_set_u8(sp + 45, (uint8_t)R(0));
    STFS(sp + 36, 0);
    gm_set_u8(sp + 44, (uint8_t)R(0));
    BL(0x808C0BD8u, fn_800EB5C0);
    R(7) = R(28) + 0x20000u;
    LFS(0, R(28) + AC_POS_X);
    gm_set_u32(R(7) - 23368, R(3));
    R(3) = R(28) + 1300;
    LFS(1, R(31) + 60);
    R(4) = R(28) + AC_POS_X;
    STFS(sp + 8, 0);
    R(5) = 1;
    R(6) = 0;
    LFS(0, R(28) + AC_POS_Y);
    STFS(sp + 12, 0);
    LFS(0, R(28) + AC_POS_Z);
    STFS(sp + 16, 0);
    LFS(0, R(7) - 23360);
    FS(0, F(0) - F(1));
    STFS(R(7) - 23360, 0);
    LFS(0, sp + 12);
    FS(0, F(0) - F(1));
    STFS(sp + 12, 0);
    LFS(1, R(7) - 23364);
    BL(0x808C0C2Cu, fn_800EBBE0);
    R(5) = R(28) + 0x20000u;
    R(3) = R(28) + 976;
    LFS(1, R(5) - 23364);
    R(4) = sp + 8;
    LFS(2, R(5) - 23360);
    R(5) = 90;
    R(6) = 1;
    BL(0x808C0C4Cu, fn_800EAA00);
    R(3) = R(28) + 0x20000u;
    R(0) = gm_u8(R(3) - 23372);
    if (CMPS(R(0), 0) != 0) {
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
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + 916);
            R(3) = R(28) + 916;
            R(4) = R(30) + 16;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808C0CA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
            R(3) = 1;
            { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
            R(11) = sp + 96;
            return;
        }
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(4) = R(30) + 80;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C0CC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u32(R(3) - 23388);
        R(3) = R(28) + 916;
        gm_set_u8(R(28) + 840, (uint8_t)R(0));
        R(4) = R(30) + 144;
        R(12) = gm_u32(R(28) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C0CE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 96;
}

/* 0x808C0D10: daWaterXinfinitMove_c::execute (vtable 0x80980640 + 0x20) */
static void wxm_execute(GM_CTX) {
    I2_FN(0x808C0D10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808C0D38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80940000u;
    LFS(2, R(31) + AC_POS_Y);
    LFS(0, F_8_BF24);
    R(5) = R(31) + 0x20000u;
    LFS(1, R(31) + AC_POS_Z);
    R(3) = R(31) + 976;
    LFS(3, R(31) + AC_POS_X);
    FS(0, F(2) - F(0));
    STFS(sp + 8, 3);
    R(4) = sp + 8;
    STFS(sp + 16, 1);
    STFS(sp + 12, 0);
    LFS(1, R(5) - 23364);
    LFS(2, R(5) - 23360);
    BL(0x808C0D74u, fn_800EAAC0);
    R(4) = R(31) + 0x10000u;
    LFS(2, R(31) + AC_POS_X);
    LFS(1, R(31) + AC_POS_Y);
    R(3) = R(31) + 1300;
    LFS(0, R(31) + AC_POS_Z);
    STFS(R(4) - 10368, 2);
    STFS(R(4) - 10364, 1);
    STFS(R(4) - 10360, 0);
    BL(0x808C0D98u, fn_800ECAE0);
    R(5) = R(31) + 0x20000u;
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24320);
    R(4) = R(31) + AC_POS_X;
    R(5) = gm_u32(R(5) - 23368);
    BL(0x808C0DB0u, fn_800EBB70);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808C0DD0: daWaterXinfinitMove_c::draw (vtable 0x80980640 + 0x2C) */
static void wxm_draw(GM_CTX) {
    I2_FN(0x808C0DD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1300;
    BL(0x808C0DECu, fn_800EDE10);
    R(3) = R(31) + 976;
    R(4) = 90;
    BL(0x808C0DF8u, fn_800EAB20);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C0E10: daWaterXinfinitMove_c::doDelete (vtable 0x80980640 + 0x14) */
static void wxm_doDelete(GM_CTX) {
    I2_FN(0x808C0E10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1300;
    BL(0x808C0E2Cu, fn_800EDEB0);
    R(4) = R(31) + 0x20000u;
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24320);
    R(4) = gm_u32(R(4) - 23368);
    BL(0x808C0E40u, fn_800EBB30);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C0E60: not read further (by use): no calls; fields + 840 */
static void wxm_c0e60(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    if (CMPS(R(0), 0) == 0) {
        R(5) = R(3) + 0x20000u;
        R(4) = 0x80940000u;
        LFS(2, R(5) - 23384);
        R(6) = 0;
        LFS(0, F_0_0625);
        FS(2, F(2) - F(1));
        FS(3, F(2) * F(0));
    } else {
        R(5) = R(3) + 0x20000u;
        R(4) = 0x80940000u;
        LFS(2, R(5) - 23380);
        R(6) = 1;
        LFS(0, F_0_0625);
        FS(2, F(1) - F(2));
        FS(3, F(2) * F(0));
    }
    R(5) = 0x80940000u;
    R(4) = R(3) + 0x20000u;
    LFS(2, F_0_125);
    LFS(0, R(4) - 23376);
    FS(3, F(3) + F(2));
    if (wm_fge(GM_PASS, 3, 0)) {
        FU(3) = FU(0);
    }
    if (CMPU(R(0), 0x1u) == 0) {
        FU(3) = FU(3) ^ 0x8000000000000000ull;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    FS(1, F(1) + F(3));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(3) + 0x20000u;
        R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + R(0);
        LFS(0, R(4) - 23384);
        if (!wm_fge(GM_PASS, 1, 0)) return;
        R(0) = gm_u32(R(5) - 23408);
        FU(1) = FU(0);
        R(4) = 1;
        gm_set_u8(R(3) + 840, (uint8_t)R(4));
        gm_set_u32(R(5) - 23400, R(0));
        return;
    }
    R(5) = R(3) + 0x20000u;
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = R(5) + R(0);
    LFS(0, R(4) - 23384);
    if (!wm_fle(GM_PASS, 1, 0)) return;
    R(0) = gm_u32(R(5) - 23404);
    FU(1) = FU(0);
    R(4) = 0;
    gm_set_u8(R(3) + 840, (uint8_t)R(4));
    gm_set_u32(R(5) - 23400, R(0));
}

/* 0x808C0F50: daWaterXinfinitMove_c::initializeState_SwitchWait (its StateID's, sinit) */
static void wxm_initializeState_SwitchWait(GM_CTX) {
    return;
}

/* 0x808C0F60: daWaterXinfinitMove_c::finalizeState_SwitchWait (its StateID's, sinit) */
static void wxm_finalizeState_SwitchWait(GM_CTX) {
    return;
}

/* 0x808C0F70: daWaterXinfinitMove_c::executeState_SwitchWait (its StateID's, sinit) */
static void wxm_executeState_SwitchWait(GM_CTX) {
    I2_FN(0x808C0F70u);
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
        R(4) = WXM_SID_SWITCHMOVE;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C0FC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(4) = R(3) + 0x20000u;
    R(5) = 0;
    R(4) = gm_u32(R(4) - 23388);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 840);
        if (CMPS(R(0), 0) == 0) {
            R(5) = 1;
            skip_1 = 1;
        }
    }
    if (!skip_1) {
        if (CMPU(R(4), 0x1u) == 0) {
            R(0) = gm_u8(R(3) + 840);
            if (CMPU(R(0), 0x1u) == 0) {
                R(5) = 1;
            }
        }
    }
    if (CMPS(R(5), 0) == 0) {
        LFS(1, R(31) + AC_POS_Y);
        R(3) = R(31);
        BL(0x808C101Cu, hle_fn_2_1536B0);
        STFS(R(31) + AC_POS_Y, 1);
    }
}

/* 0x808C1040: daWaterXinfinitMove_c::initializeState_SwitchMove (its StateID's, sinit) */
static void wxm_initializeState_SwitchMove(GM_CTX) {
    R(4) = R(3) + 0x20000u;
    R(5) = 0;
    R(0) = gm_u32(R(4) - 23388);
    gm_set_u32(R(4) - 23400, R(5));
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x808C1060: daWaterXinfinitMove_c::finalizeState_SwitchMove (its StateID's, sinit) */
static void wxm_finalizeState_SwitchMove(GM_CTX) {
    return;
}

/* 0x808C1070: daWaterXinfinitMove_c::executeState_SwitchMove (its StateID's, sinit) */
static void wxm_executeState_SwitchMove(GM_CTX) {
    I2_FN(0x808C1070u);
    R(5) = R(3) + 0x20000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(5) - 23400);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(5) - 23400, R(0));
    }
    R(3) = R(3) + 0x20000u;
    R(0) = gm_u32(R(3) - 23400);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(31) + AC_POS_Y);
        R(3) = R(31);
        BL(0x808C10B8u, hle_fn_2_1536B0);
        STFS(R(31) + AC_POS_Y, 1);
    }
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
        R(3) = R(31) + 0x20000u;
        R(0) = gm_u32(R(3) - 23388);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 840, (uint8_t)R(0));
        } else {
            if (CMPU(R(0), 0x1u) == 0) {
                R(0) = 0;
                gm_set_u8(R(31) + 840, (uint8_t)R(0));
            }
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WXM_SID_SWITCHWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808C112Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(31) + 0x20000u;
    R(4) = gm_u32(R(3) - 23388);
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u8(R(31) + 840);
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = 3;
            gm_set_u32(R(3) - 23400, R(0));
            return;
        }
    }
    if (CMPU(R(4), 0x1u) == 0) {
        R(0) = gm_u8(R(31) + 840);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31) + 0x20000u;
            R(0) = 3;
            gm_set_u32(R(3) - 23400, R(0));
        }
    }
}

/* 0x808C1190: daWaterXinfinitMove_c::initializeState_Move (its StateID's, sinit) */
static void wxm_initializeState_Move(GM_CTX) {
    return;
}

/* 0x808C11A0: daWaterXinfinitMove_c::finalizeState_Move (its StateID's, sinit) */
static void wxm_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808C11B0: daWaterXinfinitMove_c::executeState_Move (its StateID's, sinit) */
static void wxm_executeState_Move(GM_CTX) {
    I2_FN(0x808C11B0u);
    R(5) = R(3) + 0x20000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(5) - 23400);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(5) - 23400, R(0));
    }
    R(3) = R(3) + 0x20000u;
    R(0) = gm_u32(R(3) - 23400);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(31) + AC_POS_Y);
        R(3) = R(31);
        BL(0x808C11F8u, hle_fn_2_1536B0);
        STFS(R(31) + AC_POS_Y, 1);
    }
}

/* 0x808C1210: daWaterXinfinitMove_c::dtor (vtable 0x80980640 + 0x48) */
static void wxm_dtor(GM_CTX) {
    I2_FN(0x808C1210u);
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
            BL(0x808C1260u, __destroy_arr_802DCA98);
            R(3) = R(29) + 752;
            R(4) = R(31) + 17184;
            R(5) = 4;
            R(6) = 20;
            BL(0x808C1274u, __destroy_arr_802DCA98);
            R(3) = R(29) + 392;
            R(4) = D_8076F390;
            R(5) = 12;
            R(6) = 20;
            BL(0x808C128Cu, __destroy_arr_802DCA98);
            if (CMPS(R(29), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    R(4) = 0;
                    BL(0x808C12A4u, hle___dt__Q23m3d9scnLeaf_cFv);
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
            BL(0x808C12C4u, __destroy_arr_802DCA98);
            if (CMPS(R(31), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x808C12DCu, hle___dt__Q23m3d9scnLeaf_cFv);
                }
            }
        }
        R(3) = R(30) + 28;
        R(4) = -1;
        BL(0x808C12E8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = -1;
        BL(0x808C12F4u, __dt__16dHeapAllocator_cFv_80069060);
    }
    { uint32_t a_ = R(27); R(29) = a_ + 0x3D0u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 204;
        R(4) = -1;
        BL(0x808C1308u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 160;
        R(4) = -1;
        BL(0x808C1314u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 96;
        R(4) = -1;
        BL(0x808C1320u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 32;
        R(4) = -1;
        BL(0x808C132Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29);
        R(4) = -1;
        BL(0x808C1338u, __dt__16dHeapAllocator_cFv_80069060);
    }
    R(3) = R(27);
    R(4) = 0;
    BL(0x808C1344u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(28), 0) > 0) {
        R(3) = R(27);
        BL(0x808C1354u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(11) = sp + 32;
    R(3) = R(27);
}

/* 0x808C1370: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wxm_sinit(GM_CTX) {
    I2_FN(0x808C1370u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(28, WXM_PROFILE);
    R(3) = R(28) + 368;
    NV_R(27, gm_u32(R(28) + 368));
    R(6) = R(28) + 380;
    R(5) = R(28) + 392;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, WXM_BSS_FEA8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 476;
    R(10) = gm_u32(R(28) + 380);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 392);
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
    BL(0x808C13F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, WXM_DATA_0888);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x808C0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 5616;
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
    BL(0x808C145Cu, __register_global_object_8076D820);
    R(3) = R(28) + 404;
    R(6) = R(28) + 416;
    R(5) = R(28) + 428;
    NV_R(27, gm_u32(R(28) + 404));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 520;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 416);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 428);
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
    BL(0x808C14BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 5616;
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
    BL(0x808C1518u, __register_global_object_8076D820);
    R(3) = R(28) + 440;
    R(6) = R(28) + 452;
    R(5) = R(28) + 464;
    NV_R(27, gm_u32(R(28) + 440));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 564;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 452);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 464);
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
    BL(0x808C1578u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 5616;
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
    BL(0x808C15D4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x808C1770: the profile's build (AC_WATERALL_RAIL): new daWaterAllRail_c, its constructor inlined (the vtable 0x809808D0) */
static void wr_build(GM_CTX) {
    I2_FN(0x808C1770u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 0x20000u;
    R(3) = R(3) - 23360;
    BL(0x808C1790u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808C17A0u, __ct__13dActorState_cFv_80066FC0);
        NV_R(27, R(28) + 976);
        R(3) = WR_VTABLE;
        gm_set_u32(R(28) + 96, R(3));
        R(3) = R(27);
        BL(0x808C17B8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(27) + 28, R(29));
        R(3) = R(27) + 32;
        BL(0x808C17C8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 96;
        BL(0x808C17D0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 172;
        NV_R(31, D_803295D8);
        gm_set_u32(R(27) + 160, R(31));
        gm_set_u32(R(27) + 164, R(29));
        gm_set_u32(R(27) + 168, R(29));
        BL(0x808C17ECu, hle___ct__12mAllocator_cFv);
        R(3) = R(27) + 216;
        NV_R(30, D_80329578);
        gm_set_u32(R(27) + 160, R(30));
        gm_set_u32(R(27) + 200, R(29));
        gm_set_u32(R(27) + 204, R(31));
        gm_set_u32(R(27) + 208, R(29));
        gm_set_u32(R(27) + 212, R(29));
        BL(0x808C1810u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 204, R(30));
        NV_R(26, R(28) + 1300);
        R(3) = R(26);
        gm_set_u32(R(27) + 244, R(29));
        BL(0x808C1824u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(26) + 28;
        BL(0x808C182Cu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(26) + 56, R(29));
        NV_R(27, R(26) + 64);
        R(3) = R(27);
        gm_set_u32(R(26) + 60, R(29));
        BL(0x808C1840u, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(31, 0x80770000u);
        R(3) = WR_DATA_0C38;
        NV_R(30, 0x80770000u);
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(27) + 72;
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 4400;
        BL(0x808C186Cu, __construct_array_802DC9A0);
        R(3) = R(27) + 0x10000u;
        R(0) = -1;
        gm_set_u32(R(3) - 12664, R(0));
        NV_R(27, R(26) + 0x10000u);
        R(0) = 255;
        gm_set_u32(R(3) - 12660, R(0));
        NV_R(27, R(27) - 12580);
        R(3) = R(27);
        BL(0x808C1890u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = R(27) + 392;
        R(4) = WR_DATA_0C58;
        gm_set_u32(R(27) + 0, R(4));
        R(4) = R(31) - 2784;
        R(5) = R(30) - 3184;
        R(6) = 12;
        R(7) = 20;
        BL(0x808C18B4u, __construct_array_802DC9A0);
        NV_R(30, 0x807B0000u);
        NV_R(31, 0x807B0000u);
        R(3) = R(27) + 752;
        R(6) = 4;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(7) = 20;
        BL(0x808C18D4u, __construct_array_802DC9A0);
        R(3) = R(27) + 832;
        R(4) = R(30) + 17376;
        R(5) = R(31) + 17184;
        R(6) = 4;
        R(7) = 20;
        BL(0x808C18ECu, __construct_array_802DC9A0);
        R(3) = R(26) + 0x10000u;
        gm_set_u32(R(3) - 11520, R(29));
        gm_set_u32(R(3) - 11516, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x808C1920: daWaterAllRail_c::create (vtable 0x809808D0 + 0x8) */
static void wr_create(GM_CTX) {
    I2_FN(0x808C1920u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(5) = R(3) + 0x20000u;
    R(0) = 1;
    LFS(2, F_6000);
    R(4) = 0;
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + AC_POS_Y);
    gm_set_u8(R(5) - 23376, (uint8_t)R(4));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    gm_set_u8(R(5) - 23375, (uint8_t)R(0));
    gm_set_u32(R(5) - 23392, R(4));
    STFS(R(3) + AC_POS_Z, 2);
    STFS(R(5) - 23416, 1);
    STFS(R(5) - 23412, 0);
    STFS(R(5) - 23408, 2);
    BL(0x808C1978u, hle_fn_2_154310);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x808C1984u, hle_fn_2_154450);
    R(3) = R(30);
    BL(0x808C198Cu, hle_fn_2_154550);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WR_SID_SEARCHNICEBOAT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808C19B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(30);
        BL(0x808C19C0u, hle_fn_2_154590);
        R(3) = R(30);
        BL(0x808C19C8u, hle_fn_2_1545A0);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WR_SID_RAILMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x808C19E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C1A00: daWaterAllRail_c::execute (vtable 0x809808D0 + 0x20) */
static void wr_execute(GM_CTX) {
    I2_FN(0x808C1A00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808C1A28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 976;
    BL(0x808C1A30u, fn_800EAA70);
    R(3) = R(31) + 1300;
    BL(0x808C1A38u, fn_800ECAE0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C1A50: daWaterAllRail_c::draw (vtable 0x809808D0 + 0x2C) */
static void wr_draw(GM_CTX) {
    I2_FN(0x808C1A50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1300;
    BL(0x808C1A6Cu, fn_800EDE10);
    R(3) = R(31) + 976;
    R(4) = 90;
    BL(0x808C1A78u, fn_800EAB20);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C1A90: daWaterAllRail_c::doDelete (vtable 0x809808D0 + 0x14) */
static void wr_doDelete(GM_CTX) {
    I2_FN(0x808C1A90u);
    R(3) = R(3) + 1300;
    BL(0x808C1AA4u, fn_800EDEB0);
    R(3) = 1;
}

/* 0x808C1AC0: not read further (by use): calls fn_800789A0, wr_c1c30, fn_80078B40, fn_800EAA00, fn_800EBBE0; fields + 172, + 176, + 180 */
static void wr_c1ac0(GM_CTX) {
    I2_FN(0x808C1AC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80430000u);
    NV_R(30, WR_RO_BF38);
    NV_R(29, R(3));
    R(3) = gm_u32(DBG_C_M_BG_P);
    BL(0x808C1AF8u, hle_fn_800789A0);
    LFS(2, R(29) + AC_POS_Y);
    R(4) = R(29) + 0x20000u;
    F(3) = frsp(F(1));
    STFS(R(29) + AC_POS_X, 1);
    LFS(0, R(29) + AC_POS_Z);
    FU(1) = FU(2);
    STFS(R(4) - 23404, 3);
    R(3) = R(29);
    STFS(R(4) - 23400, 2);
    STFS(R(4) - 23396, 0);
    BL(0x808C1B24u, hle_fn_2_154480);
    LFS(0, R(29) + AC_POS_Z);
    R(3) = R(29) + 0x20000u;
    R(4) = gm_u32(R(31) - 25136);
    LFS(1, R(29) + AC_POS_Y);
    LFS(2, R(29) + AC_POS_X);
    R(4) = R(4) + 0x90000u;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    LFS(1, R(4) - 400);
    LFS(0, R(29) + AC_POS_Y);
    FS(0, F(0) - F(1));
    STFS(R(3) - 23384, 0);
    NV_R(31, gm_u32(R(31) - 25136));
    R(3) = R(31);
    BL(0x808C1B64u, hle_fn_800789A0);
    FU(31) = FU(1);
    R(3) = R(31);
    BL(0x808C1B70u, hle_fn_80078B40);
    R(6) = R(29) + 0x20000u;
    FS(1, F(1) - F(31));
    LFS(0, R(6) - 23384);
    R(3) = R(29) + 976;
    LFS(4, R(30) + 16);
    R(4) = sp + 8;
    STFS(R(6) - 23388, 1);
    FS(2, F(0) - F(4));
    LFS(0, R(30) + 12);
    R(5) = 90;
    STFS(R(6) - 23384, 2);
    LFS(3, sp + 12);
    STFS(sp + 16, 0);
    FS(0, F(3) - F(4));
    STFS(sp + 12, 0);
    R(6) = gm_u8(R(6) - 23375);
    BL(0x808C1BB4u, fn_800EAA00);
    R(4) = R(29) + 0x20000u;
    LFS(1, R(30) + 20);
    R(5) = gm_u32(R(4) - 23392);
    R(3) = R(29) + 1300;
    R(6) = gm_u8(R(4) - 23376);
    R(4) = R(29) + AC_POS_X;
    BL(0x808C1BD0u, fn_800EBBE0);
}

/* 0x808C1C00: not read further (by use): no calls; fields + 96 */
static void wr_c1c00(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = 1;
    R(4) = gm_u32(R(4) - 25136);
    R(4) = R(4) + 0x90000u;
    gm_set_u8(R(4) + 44, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C1C30: not read further (by use): no calls */
static void wr_c1c30(GM_CTX) {
    R(4) = 0x80430000u;
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    STFS(R(3) - 316, 1);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    STFS(R(3) - 312, 1);
}

/* 0x808C1C50: not read further (by use): no calls */
static void wr_c1c50(GM_CTX) {
    R(5) = R(3) + 0x20000u;
    R(4) = 0x80940000u;
    LFS(4, F_8_BF48);
    R(6) = R(3) + 0x10000u;
    LFS(2, R(5) - 23412);
    R(4) = 0x80430000u;
    FS(3, F(1) - F(4));
    LFS(0, R(5) - 23384);
    FS(2, F(2) - F(4));
    STFS(R(6) - 10364, 1);
    STFS(R(3) + 1228, 3);
    FS(2, F(3) - F(2));
    FS(0, F(0) + F(2));
    STFS(R(3) + 1284, 0);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    LFS(0, R(3) - 316);
    STFS(R(3) - 312, 0);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    STFS(R(3) - 316, 1);
}

/* 0x808C1CB0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf */
static void wr_c1cb0(GM_CTX) {
    I2_FN(0x808C1CB0u);
    gptr sp = gm_frame_sp;
    R(3) = R(3) + 0x20000u;
    R(4) = sp + 8;
    R(0) = ld16(base, (R(3) - 23368));
    R(0) = rotl32(R(0), 9) & 0xFE00u;
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625_BF50);
    FS(1, F(0) * F(1));
    BL(0x808C1CE4u, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = 0x80940000u;
    LFS(0, F_3);
    FS(1, F(0) * F(1));
}

/* 0x808C1D00: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void wr_c1d00(GM_CTX) {
    I2_FN(0x808C1D00u);
    R(3) = 476;
    R(4) = 0;
    BL(0x808C1D18u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    }
}

/* 0x808C1D40: not read further (by use): no calls */
static void wr_c1d40(GM_CTX) {
    R(3) = R(3) + 0x20000u;
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) - 23420, R(0));
}

/* 0x808C1D50: not read further (by use): calls search__7fBase_cFUi */
static void wr_c1d50(GM_CTX) {
    I2_FN(0x808C1D50u);
    R(4) = R(3) + 0x20000u;
    NV_R(31, R(3));
    R(3) = gm_u32(R(4) - 23420);
    BL(0x808C1D70u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(3) + 176);
        R(3) = R(31) + 0x20000u;
        STFS(R(3) - 23380, 0);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x808C1DB0: daWaterAllRail_c::initializeState_SearchNiceBoat (its StateID's, sinit) */
static void wr_initializeState_SearchNiceBoat(GM_CTX) {
    return;
}

/* 0x808C1DC0: daWaterAllRail_c::finalizeState_SearchNiceBoat (its StateID's, sinit) */
static void wr_finalizeState_SearchNiceBoat(GM_CTX) {
    return;
}

/* 0x808C1DD0: daWaterAllRail_c::executeState_SearchNiceBoat (its StateID's, sinit) */
static void wr_executeState_SearchNiceBoat(GM_CTX) {
    I2_FN(0x808C1DD0u);
    NV_R(31, R(3));
    BL(0x808C1DE8u, hle_fn_2_154550);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x808C1DFCu, hle_fn_2_154590);
        R(3) = R(31);
        BL(0x808C1E04u, hle_fn_2_1545A0);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WR_SID_RAILMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x808C1E20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808C1E40: daWaterAllRail_c::initializeState_RailMove (its StateID's, sinit) */
static void wr_initializeState_RailMove(GM_CTX) {
    return;
}

/* 0x808C1E50: daWaterAllRail_c::finalizeState_RailMove (its StateID's, sinit) */
static void wr_finalizeState_RailMove(GM_CTX) {
    return;
}

/* 0x808C1E60: daWaterAllRail_c::executeState_RailMove (its StateID's, sinit) */
static void wr_executeState_RailMove(GM_CTX) {
    I2_FN(0x808C1E60u);
    NV_R(31, R(3));
    BL(0x808C1E78u, hle_fn_2_1545A0);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WR_SID_RAILEND;
        ctx->ctr = R(12);
        { ctx->lr = 0x808C1E9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x808C1EA4u, hle_fn_2_154500);
    R(4) = R(31) + 0x20000u;
    R(3) = R(31);
    LFS(0, R(4) - 23380);
    FS(1, F(0) + F(1));
    BL(0x808C1EB8u, hle_fn_2_1544A0);
    R(4) = R(31) + 0x20000u;
    R(3) = ld16(base, (R(4) - 23368));
    R(0) = R(3) + 1;
    R(0) = R(0) & 0x7Fu;
    st16(base, (R(4) - 23368), R(0));
}

/* 0x808C1EE0: daWaterAllRail_c::initializeState_RailEnd (its StateID's, sinit) */
static void wr_initializeState_RailEnd(GM_CTX) {
    return;
}

/* 0x808C1EF0: daWaterAllRail_c::finalizeState_RailEnd (its StateID's, sinit) */
static void wr_finalizeState_RailEnd(GM_CTX) {
    return;
}

/* 0x808C1F00: daWaterAllRail_c::executeState_RailEnd (its StateID's, sinit) */
static void wr_executeState_RailEnd(GM_CTX) {
    I2_FN(0x808C1F00u);
    NV_R(31, R(3));
    BL(0x808C1F18u, hle_fn_2_154500);
    R(4) = R(31) + 0x20000u;
    R(3) = R(31);
    LFS(0, R(4) - 23400);
    FS(1, F(0) + F(1));
    BL(0x808C1F2Cu, hle_fn_2_1544A0);
    R(4) = R(31) + 0x20000u;
    R(3) = ld16(base, (R(4) - 23368));
    R(0) = R(3) + 1;
    R(0) = R(0) & 0x7Fu;
    st16(base, (R(4) - 23368), R(0));
}

/* 0x808C1F60: daWaterAllRail_c::dtor (vtable 0x809808D0 + 0x48) */
static void wr_dtor(GM_CTX) {
    I2_FN(0x808C1F60u);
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
            BL(0x808C1FB0u, __destroy_arr_802DCA98);
            R(3) = R(29) + 752;
            R(4) = R(31) + 17184;
            R(5) = 4;
            R(6) = 20;
            BL(0x808C1FC4u, __destroy_arr_802DCA98);
            R(3) = R(29) + 392;
            R(4) = D_8076F390;
            R(5) = 12;
            R(6) = 20;
            BL(0x808C1FDCu, __destroy_arr_802DCA98);
            if (CMPS(R(29), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    R(4) = 0;
                    BL(0x808C1FF4u, hle___dt__Q23m3d9scnLeaf_cFv);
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
            BL(0x808C2014u, __destroy_arr_802DCA98);
            if (CMPS(R(31), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x808C202Cu, hle___dt__Q23m3d9scnLeaf_cFv);
                }
            }
        }
        R(3) = R(30) + 28;
        R(4) = -1;
        BL(0x808C2038u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = -1;
        BL(0x808C2044u, __dt__16dHeapAllocator_cFv_80069060);
    }
    { uint32_t a_ = R(27); R(29) = a_ + 0x3D0u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 204;
        R(4) = -1;
        BL(0x808C2058u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 160;
        R(4) = -1;
        BL(0x808C2064u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 96;
        R(4) = -1;
        BL(0x808C2070u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 32;
        R(4) = -1;
        BL(0x808C207Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29);
        R(4) = -1;
        BL(0x808C2088u, __dt__16dHeapAllocator_cFv_80069060);
    }
    R(3) = R(27);
    R(4) = 0;
    BL(0x808C2094u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(28), 0) > 0) {
        R(3) = R(27);
        BL(0x808C20A4u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(11) = sp + 32;
    R(3) = R(27);
}

/* 0x808C20C0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wr_sinit(GM_CTX) {
    I2_FN(0x808C20C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, WR_PROFILE);
    R(3) = R(29) + 368;
    NV_R(27, gm_u32(R(29) + 368));
    R(6) = R(29) + 380;
    R(5) = R(29) + 392;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, WR_BSS_FF68);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 476;
    R(10) = gm_u32(R(29) + 380);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 392);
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
    BL(0x808C2144u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, WR_DATA_0B10);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x808C0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 9024;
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
    BL(0x808C21ACu, __register_global_object_8076D820);
    R(3) = R(29) + 404;
    R(6) = R(29) + 416;
    R(5) = R(29) + 428;
    NV_R(27, gm_u32(R(29) + 404));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 520;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 416);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 428);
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
    BL(0x808C220Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 9024;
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
    BL(0x808C2268u, __register_global_object_8076D820);
    R(3) = R(29) + 440;
    R(6) = R(29) + 452;
    R(5) = R(29) + 464;
    NV_R(27, gm_u32(R(29) + 440));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 556;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 452);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 464);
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
    BL(0x808C22C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 9024;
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
    BL(0x808C2324u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x808C24C0: the profile's build (AC_WIRE_CIRCLE): new daWireCircle_c, its constructor inlined (the vtable 0x80980B80) */
static void wi_build(GM_CTX) {
    I2_FN(0x808C24C0u);
    R(3) = 1304;
    BL(0x808C24D8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808C24E8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = WI_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808C24FCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x808C250Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1072;
        BL(0x808C2514u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x808C2530: daWireCircle_c::create (vtable 0x80980B80 + 0x8) */
static void wi_create(GM_CTX) {
    I2_FN(0x808C2530u);
    gptr sp = gm_frame_sp;
    NV_R(31, WI_RO_BF58);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = R(0) & 0xFu;
    R(0) = rotl32(R(0), 28) & 0xFu;
    gm_set_u8(R(3) + 840, (uint8_t)R(4));
    gm_set_u32(R(3) + 1300, R(0));
    BL(0x808C2568u, hle_fn_2_154FC0);
    LFS(1, R(31) + 8);
    R(4) = R(30);
    LFS(0, R(31) + 4);
    R(3) = R(30) + 1072;
    FU(2) = FU(1);
    STFS(R(30) + AC_POS_Z, 0);
    LFS(3, R(31) + 12);
    R(5) = 0;
    R(9) = gm_u8(R(30) + 911);
    R(6) = 0;
    R(7) = 0;
    R(8) = 1;
    BL(0x808C259Cu, hle_fn_8007FB80);
    R(3) = 8;
    R(0) = 0xE0000000u;
    gm_set_u32(R(30) + 1276, R(3));
    R(3) = R(30) + 1072;
    gm_set_u32(R(30) + 1280, R(0));
    BL(0x808C25B4u, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = WI_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x808C25D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C25F0: daWireCircle_c::execute (vtable 0x80980B80 + 0x20) */
static void wi_execute(GM_CTX) {
    I2_FN(0x808C25F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808C2618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1072;
    BL(0x808C2620u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808C262Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C2650: daWireCircle_c::draw (vtable 0x80980B80 + 0x2C) */
static void wi_draw(GM_CTX) {
    I2_FN(0x808C2650u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_1_BF68);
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
    BL(0x808C26B0u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808C26C4u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808C26D8u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808C26ECu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x808C26F8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = sp + 28;
    BL(0x808C2704u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808C2710u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C2724u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x808C2740: daWireCircle_c::doDelete (vtable 0x80980B80 + 0x14) */
static void wi_doDelete(GM_CTX) {
    I2_FN(0x808C2740u);
    R(3) = R(3) + 1072;
    BL(0x808C2754u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x808C2770: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void wi_createModel_2770(GM_CTX) {
    I2_FN(0x808C2770u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808C27A4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = WI_DATA_0B58;
    R(4) = R(31) + 2928;
    R(3) = R(3) + 4;
    BL(0x808C27C4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 2928;
    BL(0x808C27D4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808C27F4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x808C27FCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x808C2804u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808C2820: daWireCircle_c::initializeState_Move (its StateID's, sinit) */
static void wi_initializeState_Move(GM_CTX) {
    return;
}

/* 0x808C2830: daWireCircle_c::finalizeState_Move (its StateID's, sinit) */
static void wi_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808C2840: daWireCircle_c::executeState_Move (its StateID's, sinit) */
static void wi_executeState_Move(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 1300);
        R(4) = WI_RO_BF6C;
        R(5) = (int16_t)ld16(base, (R(3) + 260));
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        R(0) = R(5) + R(0);
        st16(base, (R(3) + 260), R(0));
        return;
    }
    R(5) = gm_u32(R(3) + 1300);
    R(4) = WI_RO_BF6C;
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(4) + R(5)));
    R(0) = R(0) - R(4);
    st16(base, (R(3) + 260), R(0));
}

/* 0x808C28A0: daWireCircle_c::dtor (vtable 0x80980B80 + 0x48) */
static void wi_dtor(GM_CTX) {
    I2_FN(0x808C28A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1072;
        BL(0x808C28D0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x808C28DCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x808C28E8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808C28F4u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808C2904u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808C2920: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wi_sinit(GM_CTX) {
    I2_FN(0x808C2920u);
    gptr sp = gm_frame_sp;
    R(7) = WI_PROFILE;
    R(3) = R(7) + 280;
    R(6) = R(7) + 292;
    R(5) = R(7) + 304;
    R(4) = R(7) + 316;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 280));
    R(10) = gm_u32(R(7) + 292);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 56;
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
    BL(0x808C29A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 56;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, WI_DATA_0CA4);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808C2A30;
    R(9) = gm_u32(sp + 24);
    R(5) = WI_BSS_0028;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 56, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808C2A10u, __register_global_object_8076D820);
}

/* 0x808C2BB0: the profile's build (AC_WIRE_FOOTHOLD): new daWireFoothold_c, its constructor inlined (the vtable 0x80980D10) */
static void wf_build(GM_CTX) {
    I2_FN(0x808C2BB0u);
    R(3) = 1240;
    BL(0x808C2BC8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808C2BD8u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = WF_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808C2BECu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x808C2BFCu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1012;
        BL(0x808C2C04u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x808C2C20: daWireFoothold_c::create (vtable 0x80980D10 + 0x8) */
static void wf_create(GM_CTX) {
    I2_FN(0x808C2C20u);
    gptr sp = gm_frame_sp;
    R(9) = WF_RO_BF78;
    LFS(0, R(9) + 8);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(1, R(3) + AC_POS_Y);
    R(10) = rotl32(R(0), 16) & 0x1u;
    FS(0, F(1) - F(0));
    cr_cmp_u(ctx, 0, R(10), 0x1u);
    STFS(R(3) + AC_POS_Y, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(9) + 12);
        STFS(R(3) + 180, 0);
    }
    R(0) = 5;
    R(6) = 0x43300000u;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    LFS(1, R(9) + 20);
    R(0) = 2;
    gm_set_u32(sp + 16, R(6));
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (R(9) + 32); FU(5) = ld64(base, ea_); }
    R(8) = R(9) + 4;
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    R(4) = R(31);
    gm_set_u32(sp + 8, R(6));
    R(5) = 0;
    FS(0, F(0) - F(5));
    LFS(4, R(9) + 16);
    gm_set_u32(sp + 12, R(0));
    R(6) = 0;
    LFS(3, R(9) + 24);
    R(7) = 0;
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    FS(6, F(4) * F(0));
    LFS(0, R(9) + 28);
    R(9) = 0;
    FS(5, F(2) - F(5));
    R(8) = gm_u8(R(8) + R(10));
    FS(2, F(3) * F(6));
    STFS(R(3) + 800, 1);
    R(10) = 0;
    FS(4, F(4) * F(5));
    STFS(R(3) + 804, 1);
    FU(1) = FU(2) ^ 0x8000000000000000ull;
    R(3) = R(3) + 1012;
    FS(3, F(3) * F(4));
    FS(4, F(0) + F(1));
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    BL(0x808C2CF8u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(31) + 1012;
    BL(0x808C2D00u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x808C2D08u, hle_fn_2_155700);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808C2D20: daWireFoothold_c::execute (vtable 0x80980D10 + 0x20) */
static void wf_execute(GM_CTX) {
    I2_FN(0x808C2D20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1012;
    BL(0x808C2D3Cu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x808C2D44u, hle_fn_2_155620);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808C2D50u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C2D70: daWireFoothold_c::draw (vtable 0x80980D10 + 0x2C) */
static void wf_draw(GM_CTX) {
    I2_FN(0x808C2D70u);
    { uint32_t ea_ = R(3) + 948; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C2D8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808C2DA0: daWireFoothold_c::doDelete (vtable 0x80980D10 + 0x14) */
static void wf_doDelete(GM_CTX) {
    I2_FN(0x808C2DA0u);
    R(3) = R(3) + 1012;
    BL(0x808C2DB4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x808C2DD0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void wf_calcModel_2dd0(GM_CTX) {
    I2_FN(0x808C2DD0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_1_BF94);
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
    BL(0x808C2E30u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808C2E44u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808C2E58u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808C2E6Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 948;
    R(4) = R(31) + 124;
    BL(0x808C2E78u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 948;
    R(4) = sp + 28;
    BL(0x808C2E84u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 948;
    R(4) = 0;
    BL(0x808C2E90u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808C2EB0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void wf_createModel_2eb0(GM_CTX) {
    I2_FN(0x808C2EB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808C2EE4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = WF_DATA_0CE4;
    R(4) = R(31) + 3328;
    R(3) = R(3) + 4;
    BL(0x808C2F04u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 944, R(3));
    R(3) = R(30) + 944;
    R(4) = R(31) + 3328;
    BL(0x808C2F14u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 948;
    R(4) = sp + 8;
    R(5) = R(30) + 916;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808C2F34u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 948;
    BL(0x808C2F3Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 916;
    BL(0x808C2F44u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808C2F60: daWireFoothold_c::dtor (vtable 0x80980D10 + 0x48) */
static void wf_dtor(GM_CTX) {
    I2_FN(0x808C2F60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1012;
        BL(0x808C2F90u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 948;
        R(4) = -1;
        BL(0x808C2F9Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x808C2FA8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808C2FB4u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808C2FC4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808C2FE0: the profile's build (AC_WIRE_MOVE): new daWireMove_c, its constructor inlined (the vtable 0x80980E68) */
static void wim_build(GM_CTX) {
    I2_FN(0x808C2FE0u);
    R(3) = 1384;
    BL(0x808C2FF8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808C3008u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = WIM_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808C301Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x808C302Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1072;
        BL(0x808C3034u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x808C3050: daWireMove_c::create (vtable 0x80980E68 + 0x8) */
static void wim_create(GM_CTX) {
    I2_FN(0x808C3050u);
    gptr sp = gm_frame_sp;
    R(7) = 0x43300000u;
    NV_R(31, WIM_RO_BFA0);
    LFS(2, R(31) + 16);
    NV_R(30, WIM_BSS_0068);
    NV_R(28, R(3));
    R(8) = gm_u32(R(3) + FB_PARAM);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + AC_POS_Y);
    R(6) = rotl32(R(8), 24) & 0xFu;
    R(5) = R(8) & 0xFu;
    R(4) = rotl32(R(8), 8) & 0xFFu;
    R(0) = rotl32(R(8), 20) & 0x3u;
    gm_set_u32(sp + 8, R(7));
    NV_R(29, rotl32(R(8), 28) & 0xFu);
    gm_set_u32(sp + 16, R(7));
    STFS(R(3) + AC_POS_Z, 2);
    STFS(R(3) + 1300, 1);
    STFS(R(3) + 1304, 0);
    STFS(R(3) + 1308, 2);
    gm_set_u8(R(3) + 840, (uint8_t)R(6));
    gm_set_u32(R(3) + 1372, R(5));
    gm_set_u32(R(3) + 1368, R(4));
    gm_set_u32(R(3) + 1376, R(0));
    BL(0x808C30D4u, hle_fn_2_155C10);
    R(0) = gm_u32(R(28) + 1372);
    if (CMPS(R(0), 0) == 0) {
        gm_set_u32(sp + 12, R(29));
        LFS(2, R(28) + AC_POS_Y);
        gm_set_u32(sp + 20, R(29));
        { uint32_t ea_ = (R(31) + 32); FU(4) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(1, F(1) - F(4));
        LFS(3, R(31) + 20);
        FS(0, F(0) - F(4));
        STFS(R(28) + 1344, 2);
        FS(1, F(3) * F(1));
        FS(0, F(3) * F(0));
        FS(1, F(2) - F(1));
        FS(0, F(2) + F(0));
        STFS(R(28) + 1340, 1);
        STFS(R(28) + 1336, 0);
    } else {
        gm_set_u32(sp + 12, R(29));
        LFS(2, R(28) + AC_POS_X);
        gm_set_u32(sp + 20, R(29));
        { uint32_t ea_ = (R(31) + 32); FU(4) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(1, F(1) - F(4));
        LFS(3, R(31) + 20);
        FS(0, F(0) - F(4));
        STFS(R(28) + 1344, 2);
        FS(1, F(3) * F(1));
        FS(0, F(3) * F(0));
        FS(1, F(2) - F(1));
        FS(0, F(2) + F(0));
        STFS(R(28) + 1340, 1);
        STFS(R(28) + 1336, 0);
    }
    R(0) = gm_u32(R(28) + 1376);
    LFS(0, R(31) + 24);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(28) + AC_SCALE_X, 0);
    STFS(R(28) + AC_SCALE_Y, 0);
    STFS(R(28) + AC_SCALE_Z, 0);
    STFS(R(28) + 1324, 0);
    STFS(R(28) + 1328, 0);
    STFS(R(28) + 1332, 0);
    int skip_2 = 0;
    if (CR_BIT(ctx, 2)) {
        R(7) = gm_u8(R(28) + 911);
        R(4) = R(28);
        R(3) = R(28) + 1072;
        R(5) = R(30) + 192;
        R(8) = R(28) + 1324;
        R(6) = 3;
        BL(0x808C31A8u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
        skip_2 = 1;
    }
    if (!skip_2) {
        if (CMPU(R(0), 0x1u) == 0) {
            R(7) = gm_u8(R(28) + 911);
            R(4) = R(28);
            R(3) = R(28) + 1072;
            R(5) = R(30) + 220;
            R(8) = R(28) + 1324;
            R(6) = 3;
            BL(0x808C31D0u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
            skip_2 = 1;
        }
        if (!skip_2) {
            if (CMPU(R(0), 0x2u) == 0) {
                R(7) = gm_u8(R(28) + 911);
                R(4) = R(28);
                R(3) = R(28) + 1072;
                R(5) = R(30) + 248;
                R(8) = R(28) + 1324;
                R(6) = 3;
                BL(0x808C31F8u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
                skip_2 = 1;
            }
            if (!skip_2) {
                R(7) = gm_u8(R(28) + 911);
                R(4) = R(28);
                R(3) = R(28) + 1072;
                R(5) = R(30) + 276;
                R(8) = R(28) + 1324;
                R(6) = 3;
                BL(0x808C3218u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
            }
        }
    }
    R(3) = 8;
    R(0) = 0xE0000000u;
    gm_set_u32(R(28) + 1276, R(3));
    R(3) = R(28) + 1072;
    gm_set_u32(R(28) + 1280, R(0));
    BL(0x808C3230u, hle_entry__9dBg_ctr_cFv);
    LFS(0, R(31) + 28);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    STFS(R(28) + 792, 0);
    STFS(R(28) + 796, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 2;
        gm_set_u32(R(28) + 1372, R(0));
        R(3) = R(28) + 916;
        R(4) = R(30) + 16;
        R(12) = gm_u32(R(28) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C3264u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 44));
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(28) + 1372);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(4) = R(30) + 80;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C328Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 44));
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(4) = R(30) + 144;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C32A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x808C32D0: daWireMove_c::execute (vtable 0x80980E68 + 0x20) */
static void wim_execute(GM_CTX) {
    I2_FN(0x808C32D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808C32F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1072;
    BL(0x808C3300u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x808C3308u, hle_fn_2_155CD0);
    LFS(1, R(31) + AC_POS_Z);
    R(3) = 1;
    LFS(0, R(31) + 1308);
    LFS(2, R(31) + AC_POS_Y);
    FS(3, F(1) - F(0));
    LFS(0, R(31) + 1304);
    LFS(1, R(31) + AC_POS_X);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + 1300);
    STFS(R(31) + 1320, 3);
    FS(0, F(1) - F(0));
    STFS(R(31) + 1316, 2);
    STFS(R(31) + 1312, 0);
    NV_R(31, gm_u32(sp + 28));
    STFS(sp + 16, 3);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
}

/* 0x808C3360: daWireMove_c::draw (vtable 0x80980E68 + 0x2C) */
static void wim_draw(GM_CTX) {
    I2_FN(0x808C3360u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C337Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808C3390: daWireMove_c::doDelete (vtable 0x80980E68 + 0x14) */
static void wim_doDelete(GM_CTX) {
    I2_FN(0x808C3390u);
    R(3) = R(3) + 1072;
    BL(0x808C33A4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x808C33C0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv; fields + 1376 (by use) */
static void wim_createModel_33c0(GM_CTX) {
    I2_FN(0x808C33C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, WIM_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808C33FCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 96;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 116;
    R(3) = R(3) + 4;
    BL(0x808C3414u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1376);
    R(4) = R(31) + 80;
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x808C3430u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808C3450u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x808C3458u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x808C3460u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808C3480: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void wim_calcModel_3480(GM_CTX) {
    I2_FN(0x808C3480u);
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
    BL(0x808C34D4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x808C34E8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808C34FCu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808C3510u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808C3524u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x808C3530u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808C353Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808C3548u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808C3560: not read further (by use): no calls; fields + 1352 */
static void wim_c3560(GM_CTX) {
    R(4) = gm_u32(R(3) + 1352);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1352, R(0));
    }
    R(0) = gm_u32(R(3) + 1352);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x808C3590: not read further (by use): no calls; fields + 1356, + 1364 */
static void wim_c3590(GM_CTX) {
    R(5) = gm_u32(R(3) + 1364);
    R(4) = WIM_RO_BFA0;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    LFS(1, R(4) + 16);
    if ((CR_BIT(ctx, 2))) return;
    R(0) = gm_u32(R(3) + 1356);
    if (CMPS(R(0), 0) == 0) {
        R(0) = R(5) - 1;
        R(4) = R(4) + 40;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(4) + R(0));
    } else {
        R(0) = R(5) - 1;
        R(4) = R(4) + 56;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(4) + R(0));
    }
    R(4) = gm_u32(R(3) + 1364);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1364, R(0));
    if (CMPS(R(0), 5) < 0) return;
    R(0) = 0;
    gm_set_u32(R(3) + 1364, R(0));
}

/* 0x808C3600: not read further (by use): no calls; fields + 840, + 1348 */
static void wim_c3600(GM_CTX) {
    LFS(3, R(3) + 1348);
    R(5) = WIM_RO_BFA0;
    LFS(2, R(5) + 72);
    LFS(0, R(5) + 76);
    FS(2, F(3) + F(2));
    STFS(R(3) + 1348, 2);
    if (wm_fge(GM_PASS, 2, 0)) {
        STFS(R(3) + 1348, 0);
    }
    R(6) = gm_u8(R(3) + 840);
    LFS(0, R(3) + 1348);
    if (CMPU(R(6), 0x1u) == 0) {
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = 1;
    } else {
        R(0) = 0;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    FS(1, F(1) + F(0));
    R(8) = 0;
    int skip_3 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(7) = R(3) + R(0);
        { uint32_t ea_ = R(7) + 1336; F(0) = ctx->ps1[0] = ldfs(base, ea_); R(7) = ea_; }
        if (!wm_fge(GM_PASS, 1, 0)) {
            skip_3 = 1;
        }
        if (!skip_3) {
            R(0) = 1;
            gm_set_u32(R(3) + 1356, R(6));
            R(8) = 1;
            gm_set_u8(R(3) + 840, (uint8_t)R(0));
            skip_3 = 1;
        }
    }
    if (!skip_3) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(7) = R(3) + R(0);
        { uint32_t ea_ = R(7) + 1336; F(0) = ctx->ps1[0] = ldfs(base, ea_); R(7) = ea_; }
        if (wm_fle(GM_PASS, 1, 0)) {
            R(0) = 0;
            gm_set_u32(R(3) + 1356, R(6));
            R(8) = 1;
            gm_set_u8(R(3) + 840, (uint8_t)R(0));
        }
    }
    if (CMPS(R(8), 0) == 0) return;
    LFS(0, R(5) + 16);
    R(4) = 1;
    R(0) = 30;
    gm_set_u32(R(3) + 1364, R(4));
    STFS(R(3) + 1348, 0);
    gm_set_u32(R(3) + 1352, R(0));
    LFS(1, R(7) + 0);
}

/* 0x808C36E0: daWireMove_c::initializeState_Wait (its StateID's, sinit) */
static void wim_initializeState_Wait(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_BFB0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x808C3700: daWireMove_c::finalizeState_Wait (its StateID's, sinit) */
static void wim_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808C3710: daWireMove_c::executeState_Wait (its StateID's, sinit) */
static void wim_executeState_Wait(GM_CTX) {
    return;
}

/* 0x808C3720: daWireMove_c::initializeState_Udmove (its StateID's, sinit) */
static void wim_initializeState_Udmove(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_0_BFB0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    STFS(R(3) + 1348, 0);
    gm_set_u32(R(3) + 1364, R(0));
}

/* 0x808C3750: daWireMove_c::finalizeState_Udmove (its StateID's, sinit) */
static void wim_finalizeState_Udmove(GM_CTX) {
    return;
}

/* 0x808C3760: daWireMove_c::executeState_Udmove (its StateID's, sinit) */
static void wim_executeState_Udmove(GM_CTX) {
    I2_FN(0x808C3760u);
    NV_R(31, R(3));
    BL(0x808C3778u, hle_fn_2_155DB0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + AC_POS_Y);
        R(3) = R(31);
        BL(0x808C378Cu, hle_fn_2_155E50);
        STFS(R(31) + AC_POS_Y, 1);
    }
    R(3) = R(31);
    BL(0x808C3798u, hle_fn_2_155DE0);
    LFS(0, R(31) + AC_POS_Y);
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x808C37C0: daWireMove_c::initializeState_Lrmove (its StateID's, sinit) */
static void wim_initializeState_Lrmove(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_BFB0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    STFS(R(3) + 1348, 0);
}

/* 0x808C37E0: daWireMove_c::finalizeState_Lrmove (its StateID's, sinit) */
static void wim_finalizeState_Lrmove(GM_CTX) {
    return;
}

/* 0x808C37F0: daWireMove_c::executeState_Lrmove (its StateID's, sinit) */
static void wim_executeState_Lrmove(GM_CTX) {
    I2_FN(0x808C37F0u);
    NV_R(31, R(3));
    BL(0x808C3808u, hle_fn_2_155DB0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + AC_POS_X);
        R(3) = R(31);
        BL(0x808C381Cu, hle_fn_2_155E50);
        STFS(R(31) + AC_POS_X, 1);
    }
    R(3) = R(31);
    BL(0x808C3828u, hle_fn_2_155DE0);
    LFS(0, R(31) + AC_POS_X);
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_X, 0);
}

/* 0x808C3850: daWireMove_c::dtor (vtable 0x80980E68 + 0x48) */
static void wim_dtor(GM_CTX) {
    I2_FN(0x808C3850u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1072;
        BL(0x808C3880u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x808C388Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x808C3898u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808C38A4u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808C38B4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808C38D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wim_sinit(GM_CTX) {
    I2_FN(0x808C38D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 208;
    NV_R(27, WIM_PROFILE);
    R(3) = R(27) + 352;
    NV_R(26, gm_u32(R(27) + 352));
    R(6) = R(27) + 364;
    R(5) = R(27) + 376;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, WIM_BSS_0068);
    R(11) = gm_u32(R(3) + 8);
    NV_R(29, WIM_RO_BFA0);
    R(10) = gm_u32(R(27) + 364);
    R(4) = R(27) + 460;
    R(9) = gm_u32(R(6) + 4);
    R(3) = R(28) + 16;
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 376);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 144, R(26));
    gm_set_u32(sp + 148, R(12));
    gm_set_u32(sp + 152, R(11));
    gm_set_u32(sp + 156, R(10));
    gm_set_u32(sp + 160, R(9));
    gm_set_u32(sp + 164, R(8));
    gm_set_u32(sp + 168, R(7));
    gm_set_u32(sp + 172, R(6));
    gm_set_u32(sp + 176, R(0));
    BL(0x808C395Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 168));
    NV_R(30, WIM_DATA_1010);
    R(12) = gm_u32(sp + 172);
    NV_R(31, 0x808C0000u);
    R(11) = gm_u32(sp + 176);
    R(4) = R(31) + 15376;
    R(10) = gm_u32(sp + 156);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 160);
    R(8) = gm_u32(sp + 164);
    R(7) = gm_u32(sp + 144);
    R(6) = gm_u32(sp + 148);
    R(0) = gm_u32(sp + 152);
    gm_set_u32(R(28) + 16, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808C39C4u, __register_global_object_8076D820);
    R(3) = R(27) + 388;
    R(6) = R(27) + 400;
    R(5) = R(27) + 412;
    NV_R(26, gm_u32(R(27) + 388));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 488;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(27) + 400);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 412);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 108, R(26));
    gm_set_u32(sp + 112, R(12));
    gm_set_u32(sp + 116, R(11));
    gm_set_u32(sp + 120, R(10));
    gm_set_u32(sp + 124, R(9));
    gm_set_u32(sp + 128, R(8));
    gm_set_u32(sp + 132, R(7));
    gm_set_u32(sp + 136, R(6));
    gm_set_u32(sp + 140, R(0));
    BL(0x808C3A24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 132));
    R(12) = gm_u32(sp + 136);
    R(4) = R(31) + 15376;
    R(11) = gm_u32(sp + 140);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 120);
    R(9) = gm_u32(sp + 124);
    R(8) = gm_u32(sp + 128);
    R(7) = gm_u32(sp + 108);
    R(6) = gm_u32(sp + 112);
    R(0) = gm_u32(sp + 116);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808C3A80u, __register_global_object_8076D820);
    R(3) = R(27) + 424;
    R(6) = R(27) + 436;
    R(5) = R(27) + 448;
    NV_R(26, gm_u32(R(27) + 424));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 520;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(27) + 436);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 448);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 72, R(26));
    gm_set_u32(sp + 76, R(12));
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(0));
    BL(0x808C3AE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 96));
    R(12) = gm_u32(sp + 100);
    R(7) = R(26);
    R(11) = gm_u32(sp + 104);
    R(4) = R(31) + 15376;
    R(10) = gm_u32(sp + 84);
    R(5) = R(28) + 128;
    R(9) = gm_u32(sp + 88);
    R(8) = gm_u32(sp + 92);
    R(6) = gm_u32(sp + 76);
    R(0) = gm_u32(sp + 80);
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
    BL(0x808C3B3Cu, __register_global_object_8076D820);
    LFS(9, R(29) + 80);
    R(6) = R(28) + 192;
    LFS(7, R(29) + 88);
    R(5) = R(28) + 220;
    LFS(8, R(29) + 84);
    R(4) = R(28) + 248;
    LFS(6, R(29) + 92);
    R(3) = R(28) + 276;
    LFS(5, R(29) + 96);
    R(11) = sp + 208;
    LFS(4, R(29) + 100);
    LFS(3, R(29) + 104);
    LFS(2, R(29) + 108);
    LFS(1, R(29) + 112);
    LFS(0, R(29) + 116);
    STFS(R(28) + 192, 9);
    STFS(R(6) + 4, 8);
    STFS(R(6) + 8, 7);
    STFS(R(6) + 12, 6);
    STFS(R(28) + 220, 9);
    STFS(R(5) + 4, 5);
    STFS(R(5) + 8, 7);
    STFS(R(5) + 12, 4);
    STFS(R(28) + 248, 9);
    STFS(R(4) + 4, 3);
    STFS(R(4) + 8, 7);
    STFS(R(4) + 12, 2);
    STFS(R(28) + 276, 1);
    STFS(R(3) + 4, 8);
    STFS(R(3) + 8, 0);
    STFS(R(3) + 12, 6);
    STFS(sp + 64, 9);
    STFS(sp + 68, 8);
    STFS(sp + 56, 7);
    STFS(sp + 60, 6);
    STFS(sp + 48, 9);
    STFS(sp + 52, 5);
    STFS(sp + 40, 7);
    STFS(sp + 44, 4);
    STFS(sp + 32, 9);
    STFS(sp + 36, 3);
    STFS(sp + 24, 7);
    STFS(sp + 28, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 8);
    STFS(sp + 8, 0);
    STFS(sp + 12, 6);
}

/* 0x808C3D90: the profile's build (AC_WIRE_REMOCON): new daWireRemocon_c, its constructor inlined (the vtable 0x809810A8) */
static void wir_build(GM_CTX) {
    I2_FN(0x808C3D90u);
    R(3) = 1600;
    BL(0x808C3DB0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808C3DC0u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = D_803073C0;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x808C3DD4u, __ct__18StandOnTopColliderFv_800DB130);
        R(3) = WIR_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(4) = WIR_MEMBER_VT_1190;
        gm_set_u32(R(30) + 1108, R(4));
        R(3) = R(30) + 1116;
        gm_set_u32(R(30) + 1112, R(30));
        BL(0x808C3DF8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1144, R(31));
        R(3) = R(30) + 1148;
        BL(0x808C3E08u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1212);
        R(3) = R(29);
        BL(0x808C3E14u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = WIR_DATA_1528;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1268, R(31));
        R(3) = R(30) + 1284;
        gm_set_u32(R(30) + 1272, R(4));
        gm_set_u32(R(30) + 1276, R(31));
        gm_set_u32(R(30) + 1280, R(31));
        BL(0x808C3E40u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1272, R(3));
        R(3) = R(30) + 1316;
        gm_set_u32(R(30) + 1312, R(31));
        BL(0x808C3E58u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x808C3E80: a member (vtable 0x80981190)'s destructor (this, flags; vtable 0x80981190) (by use) */
static void wir_mvt1190_dtor(GM_CTX) {
    I2_FN(0x808C3E80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808C3EA8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808C3EC0: daWireRemocon_c::create (vtable 0x809810A8 + 0x8) */
static void wir_create(GM_CTX) {
    I2_FN(0x808C3EC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, WIR_RO_C018);
    LFS(0, R(29) + 28);
    STFS(R(3) + AC_POS_Z, 0);
    BL(0x808C3EF0u, hle_fn_80043CA0);
    R(8) = gm_u32(R(31) + FB_PARAM);
    R(4) = R(29) + 16;
    R(6) = R(29) + 8;
    R(3) = R(31);
    R(0) = rotl32(R(8), 26) & 0x3Cu;
    R(7) = rotl32(R(8), 1) & 0x1Eu;
    R(0) = gm_u32(R(4) + R(0));
    R(5) = rotl32(R(8), 30) & 0x3Cu;
    R(6) = (int16_t)ld16(base, (R(6) + R(7)));
    R(7) = R(8) & 0xFu;
    R(4) = gm_u32(R(4) + R(5));
    R(0) = (uint32_t)-(int32_t)R(0);
    gm_set_u32(R(31) + 1552, R(7));
    st16(base, (R(31) + AC_ANGLE_Z), R(6));
    st16(base, (R(31) + 1556), R(6));
    gm_set_u32(R(31) + 1560, R(4));
    gm_set_u32(R(31) + 1564, R(0));
    BL(0x808C3F38u, hle_fn_2_156B50);
    R(0) = -1;
    gm_set_u8(R(31) + 1597, (uint8_t)R(0));
    LFS(3, R(29) + 32);
    NV_R(30, 0);
    LFS(2, R(29) + 36);
    R(4) = R(31);
    LFS(1, R(29) + 40);
    R(3) = R(31) + 1316;
    LFS(0, R(29) + 44);
    R(5) = sp + 20;
    STFS(sp + 8, 3);
    R(8) = sp + 8;
    R(6) = 1;
    STFS(sp + 12, 3);
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    gm_set_u32(sp + 36, R(30));
    gm_set_u32(sp + 40, R(30));
    gm_set_u32(sp + 44, R(30));
    R(7) = gm_u8(R(31) + 911);
    BL(0x808C3F98u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = 8;
    R(0) = 0xE0000000u;
    gm_set_u32(R(31) + 1520, R(3));
    R(3) = R(31) + 1316;
    gm_set_u32(R(31) + 1524, R(0));
    BL(0x808C3FB0u, hle_entry__9dBg_ctr_cFv);
    LFS(0, R(29) + 48);
    R(0) = 1;
    STFS(R(31) + 1080, 0);
    R(3) = R(31) + 916;
    gm_set_u32(R(31) + 1076, R(30));
    R(4) = WIR_SID_MOVE;
    gm_set_u32(R(31) + 1084, R(0));
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C3FE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x808C4000: daWireRemocon_c::execute (vtable 0x809810A8 + 0x20) */
static void wir_execute(GM_CTX) {
    I2_FN(0x808C4000u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808C4028u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808C4030u, hle_fn_2_156D70);
    R(3) = R(31) + 1316;
    BL(0x808C4038u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808C4044u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C4060: daWireRemocon_c::draw (vtable 0x809810A8 + 0x2C) */
static void wir_draw(GM_CTX) {
    I2_FN(0x808C4060u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_1_C038);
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
    BL(0x808C40C0u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808C40D4u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808C40E8u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808C40FCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1148;
    R(4) = R(31) + 124;
    BL(0x808C4108u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1148;
    R(4) = sp + 28;
    BL(0x808C4114u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1148;
    R(4) = 0;
    BL(0x808C4120u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1148);
    R(3) = R(31) + 1148;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C4134u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x808C4150: daWireRemocon_c::doDelete (vtable 0x809810A8 + 0x14) */
static void wir_doDelete(GM_CTX) {
    I2_FN(0x808C4150u);
    R(3) = R(3) + 1316;
    BL(0x808C4164u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x808C4180: a member's virtual (its vtable 0x80981190 + 0xC) (by use) */
static void wir_mvt1190_C(GM_CTX) {
    I2_FN(0x808C4180u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(29, R(3));
    R(3) = R(6);
    BL(0x808C41B0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = WIR_DATA_1054;
    BL(0x808C41D8u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(7) = gm_u32(R(29) + 4);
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
        { uint32_t ea_ = (R(5) - 16304); FU(1) = ld64(base, ea_); }
        st16(base, sp + 8, R(8));
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        st16(base, sp + 10, R(7));
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        st16(base, sp + 12, R(6));
        FS(31, F(0) - F(1));
        BL(0x808C4238u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 16;
        FS(0, F(0) - F(31));
        STFS(sp + 16, 0);
        BL(0x808C4250u, hle_fn_80241AA0);
    }
    R(0) = gm_u32(R(30) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = WIR_DATA_105C;
    BL(0x808C4274u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = sp + 16;
        BL(0x808C4288u, hle_fn_80241710);
        R(3) = gm_u32(R(29) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 32, R(0));
        R(4) = 0x80940000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1578));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) - 16304); FU(2) = ld64(base, ea_); }
        R(4) = sp + 16;
        R(0) = ((int32_t)R(0) * 90);
        LFS(0, sp + 16);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) + F(1));
        STFS(sp + 16, 0);
        BL(0x808C42D4u, hle_fn_80241AA0);
    }
}

/* 0x808C4300: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 ..; fields + 1148, + 1268 (by use) */
static void wir_createModel_4300(GM_CTX) {
    I2_FN(0x808C4300u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, WIR_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1116;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808C4344u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 28;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 52;
    R(3) = R(3) + 4;
    BL(0x808C435Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1144, R(3));
    R(3) = R(28) + 1144;
    R(4) = R(29) + 52;
    BL(0x808C436Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1148;
    R(4) = sp + 24;
    R(5) = R(28) + 1116;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x808C4390u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1148;
    BL(0x808C4398u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1148;
    R(4) = R(28) + 1108;
    BL(0x808C43A4u, hle_fn_8016A000);
    R(3) = R(28) + 1144;
    R(4) = R(29) + 68;
    BL(0x808C43B0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1212;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1116;
    R(7) = 0;
    BL(0x808C43D4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28) + 1212;
    R(4) = R(28) + 1148;
    R(5) = sp + 32;
    R(6) = 1;
    BL(0x808C43ECu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(28) + 1148;
    LFS(1, F_1_C038);
    R(4) = R(28) + 1212;
    BL(0x808C4400u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1144;
    R(4) = R(29) + 52;
    BL(0x808C440Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1268, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 1116;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1272;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x808C4434u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1268);
    R(3) = R(28) + 1272;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(28) + 1148;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x808C4454u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1148);
    R(3) = R(28) + 1148;
    R(4) = R(28) + 1272;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C446Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80940000u);
    R(3) = R(28) + 1272;
    LFS(1, F_0_C048);
    R(4) = 0;
    BL(0x808C4480u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) - 16312);
    R(3) = R(28) + 1272;
    R(4) = 0;
    BL(0x808C4490u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1116;
    BL(0x808C4498u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808C44C0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176 (by use) */
static void wir_effect_44c0(GM_CTX) {
    I2_FN(0x808C44C0u);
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
    R(3) = WIR_DATA_1098;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x808C4504u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x808C4520: not read further (by use): calls getPlayer__9daPyMng_cFi, wir_effect_44c0, setFrameForEntry__Q23m3d11anmTexPat_cFfi, isAnimationDone__Q23m3d6fanm_cFv; fields + 1148, + 1588, + 1592, + 1597 */
static void wir_c4520(GM_CTX) {
    I2_FN(0x808C4520u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, 0);
    R(0) = gm_u8(R(3) + 1597);
    R(3) = (int8_t)R(0);
    if (CMPS(R(3), -1) != 0) {
        BL(0x808C4550u, hle_getPlayer__9daPyMng_cFi);
        R(3) = gm_u32(R(3) + 5332);
        R(0) = R(3) + 1;
        NV_R(30, (int8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 1592);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), R(30)) != 0) {
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 1264, (uint8_t)R(0));
            R(3) = R(31);
            gm_set_u32(R(31) + 1588, R(0));
            BL(0x808C4588u, hle_fn_2_156D10);
        } else {
            if (CMPS(R(30), 0) == 0) {
                R(3) = 3;
                R(0) = 2;
                gm_set_u8(R(31) + 1264, (uint8_t)R(3));
                R(3) = R(31);
                gm_set_u32(R(31) + 1588, R(0));
                BL(0x808C45ACu, hle_fn_2_156D10);
            }
        }
    }
    R(0) = gm_u32(R(31) + 1588);
    if (CMPS(R(0), 2) != 0) {
        R(3) = R(30) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        R(4) = 0x80940000u;
        { uint32_t ea_ = (R(4) - 16304); FU(1) = ld64(base, ea_); }
        R(3) = R(31) + 1272;
        gm_set_u32(sp + 8, R(0));
        R(4) = 0;
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(1, F(0) - F(1));
        BL(0x808C45E4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(0) = gm_u32(R(31) + 1588);
    gm_set_u8(R(31) + 1592, (uint8_t)R(30));
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 1148);
        R(3) = R(31) + 1148;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C4608u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1212;
        BL(0x808C4610u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1588);
            if (CMPS(R(0), 2) == 0) {
                R(4) = 0x80940000u;
                R(3) = R(31) + 1272;
                LFS(1, F_0_C048);
                R(4) = 0;
                BL(0x808C4638u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
            }
            R(0) = 0;
            gm_set_u32(R(31) + 1588, R(0));
        }
    }
}

/* 0x808C4660: not read further (by use): calls fn_80080490, fn_800440C0 */
static void wir_c4660(GM_CTX) {
    I2_FN(0x808C4660u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(30, 0);
    NV_R(31, WIR_RO_C060);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(27) + 1316;
        R(4) = (int8_t)R(29);
        BL(0x808C4698u, hle_fn_80080490);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(31) + 0);
            R(0) = R(30) | R(0);
            NV_R(30, R(0) & 0xFFu);
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(27);
    R(4) = R(30);
    BL(0x808C46C8u, hle_fn_800440C0);
    gm_set_u8(R(28) + 0, (uint8_t)R(3));
    R(11) = sp + 32;
    R(3) = R(30);
}

/* 0x808C46F0: not read further (by use): calls fn_80043A30, hideFukidashiTemporarily__8dGameComFiii, getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 1584 */
static void wir_c46f0(GM_CTX) {
    I2_FN(0x808C46F0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = ld16(base, (R(3) + 1584));
    if (CMPS(R(0), 0) != 0) {
        R(4) = (int8_t)R(4);
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 0)) {
            BL(0x808C4728u, hle_fn_80043A30);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                st16(base, (R(29) + 1584), R(0));
            }
        }
    }
    R(0) = ld16(base, (R(29) + 1584));
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int8_t)R(30);
        if (CMPS(R(3), -1) != 0) {
            NV_R(31, 0);
            gm_set_u32(R(29) + 1544, R(31));
            R(4) = 14;
            R(5) = 60;
            BL(0x808C4764u, hle_hideFukidashiTemporarily__8dGameComFiii);
            gm_set_u32(R(29) + 1548, R(31));
            R(3) = (int8_t)R(30);
            BL(0x808C4770u, getRemotePlayer__6dAudioFi_80069530);
            R(4) = 0x80430000u;
            NV_R(31, R(3));
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 8;
            R(4) = R(29) + AC_POS_X;
            BL(0x808C4788u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(6) = R(31);
            R(5) = sp + 8;
            R(4) = 679;
            BL(0x808C479Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x808C47D0: probably a sound at a position (startSound / holdSound); calls getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 1597 (by use) */
static void wir_playSound_47d0(GM_CTX) {
    I2_FN(0x808C47D0u);
    gptr sp = gm_frame_sp;
    R(0) = 1;
    NV_R(29, R(3));
    gm_set_u32(R(3) + 1548, R(0));
    R(3) = gm_u8(R(3) + 1597);
    R(3) = (int8_t)R(3);
    BL(0x808C4800u, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x808C4818u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = sp + 8;
    R(4) = 678;
    BL(0x808C482Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x808C4850: not read further (by use): calls fn_800B3980; fields + 1597 */
static void wir_c4850(GM_CTX) {
    R(3) = gm_u8(R(3) + 1597);
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_5);
    LFS(2, F_1_C038);
    R(3) = (int8_t)R(3);
    hle_fn_800B3980(ctx, base); return;
}

/* 0x808C4870: not read further (by use): calls wir_c4850 */
static void wir_c4870(GM_CTX) {
    I2_FN(0x808C4870u);
    BL(0x808C4880u, hle_fn_2_1570A0);
    R(0) = (int16_t)R(3);
    if (CMPS(R(0), 6700) >= 0) {
        R(3) = 6700;
        return;
    }
    if (CMPS(R(0), -6700) <= 0) {
        R(3) = -6700;
    }
}

/* 0x808C48B0: not read further (by use): calls hideFukidashiForLevel__8dGameComFiii; fields + 1544, + 1597 */
static void wir_c48b0(GM_CTX) {
    I2_FN(0x808C48B0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1544);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1544, R(0));
    if (CMPS(R(0), 2) >= 0) {
        R(3) = gm_u8(R(3) + 1597);
        R(4) = 14;
        R(5) = 0;
        R(3) = (int8_t)R(3);
        BL(0x808C48ECu, hle_hideFukidashiForLevel__8dGameComFiii);
        R(3) = 0;
        R(0) = 2;
        gm_set_u32(R(31) + 1548, R(3));
        gm_set_u32(R(31) + 1544, R(0));
    }
}

/* 0x808C4910: not read further (by use): calls showFukidashi__8dGameComFii; fields + 1548, + 1597 */
static void wir_c4910(GM_CTX) {
    R(0) = gm_u8(R(3) + 1597);
    R(6) = 0;
    R(5) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
    int skip_4 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_4 = 1;
    }
    int skip_5 = 0;
    if (!skip_4) {
        R(0) = gm_u32(R(3) + 1548);
        if (CMPS(R(0), 0) == 0) {
            skip_5 = 1;
        }
        if (!skip_5) {
            R(4) = 0x80430000u;
            R(0) = ((int32_t)R(5) * 572);
            R(4) = gm_u32(R(4) - 23776);
            R(4) = R(4) + R(0);
            R(0) = gm_u8(R(4) + 897);
            if (CMPS(R(0), 0) == 0) {
                R(6) = 1;
                skip_5 = 1;
            }
            if (!skip_5) {
                R(0) = gm_u32(R(4) + 872);
                if (CMPS(R(0), 14) != 0) {
                    skip_5 = 1;
                }
                if (!skip_5) {
                    R(6) = 1;
                    skip_5 = 1;
                }
            }
        }
    }
    if (!skip_5) {
        R(0) = 0;
        gm_set_u32(R(3) + 1548, R(0));
    }
    if (CMPS(R(6), 0) == 0) return;
    R(3) = gm_u8(R(3) + 1597);
    R(4) = 14;
    R(3) = (int8_t)R(3);
    hle_showFukidashi__8dGameComFii(ctx, base); return;
}

/* 0x808C4988: (empty; no StateID or vtable here refers to it) (by use) */
static void wir_noop_c4988(GM_CTX) {
    return;
}

/* 0x808C4990: daWireRemocon_c::initializeState_Move (its StateID's, sinit) */
static void wir_initializeState_Move(GM_CTX) {
    return;
}

/* 0x808C49A0: daWireRemocon_c::finalizeState_Move (its StateID's, sinit) */
static void wir_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808C49B0: daWireRemocon_c::executeState_Move (its StateID's, sinit) */
static void wir_executeState_Move(GM_CTX) {
    I2_FN(0x808C49B0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(30, R(3));
    BL(0x808C49D8u, hle_fn_2_156EB0);
    R(5) = R(3) & 0xFFu;
    CR0(ctx, R(5));
    NV_R(31, R(3));
    int skip_7 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 1597);
        R(3) = R(30);
        R(4) = (int8_t)R(0);
        BL(0x808C49F4u, hle_fn_2_156F40);
        if (CMPS(R(3), 0) == 0) {
            skip_7 = 1;
        }
        if (!skip_7) {
            R(0) = 0;
            R(3) = -1;
            gm_set_u8(R(30) + 1597, (uint8_t)R(3));
            st16(base, (R(30) + 1572), R(0));
            st16(base, (R(30) + 1576), R(0));
            skip_7 = 1;
        }
    }
    if (!skip_7) {
        R(0) = gm_u8(R(30) + 1597);
        R(3) = WIR_RO_C060;
        R(4) = (int8_t)R(0);
        R(0) = gm_u8(R(3) + R(4));
        R(0) = R(0) & R(5);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(4), -1) != 0) {
                R(3) = R(30);
                BL(0x808C4A40u, hle_fn_2_156F40);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = -1;
                    gm_set_u8(R(30) + 1597, (uint8_t)R(0));
                }
            }
        }
        R(0) = gm_u8(R(30) + 1597);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u8(sp + 8);
            R(3) = R(30);
            gm_set_u8(R(30) + 1597, (uint8_t)R(0));
            BL(0x808C4A6Cu, hle_fn_2_157020);
            R(0) = 0;
            gm_set_u8(R(30) + 1596, (uint8_t)R(0));
        }
        R(3) = gm_u8(R(30) + 1597);
        R(0) = gm_u8(sp + 8);
        R(3) = (int8_t)R(3);
        R(0) = (int8_t)R(0);
        if (CMPS(R(3), R(0)) == 0) {
            R(0) = 1;
            st16(base, (R(30) + 1584), R(0));
        }
    }
    R(0) = gm_u8(R(30) + 1597);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    int skip_10 = 0;
    if (CR_BIT(ctx, 0)) {
        skip_10 = 1;
    }
    int skip_12 = 0;
    if (!skip_10) {
        R(0) = gm_u8(R(30) + 1596);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            BL(0x808C4AB4u, hle_fn_2_1570C0);
            R(4) = (int16_t)R(3);
            CR0(ctx, R(4));
            st16(base, (R(30) + 1576), R(3));
            R(5) = (int16_t)ld16(base, (R(30) + 1572));
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFu) != 0; R(0) = (v_ >> 10); }
            { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
            R(0) = (int16_t)R(0);
            int skip_8 = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = R(5) + R(0);
                st16(base, (R(30) + 1572), R(0));
                R(0) = (int16_t)R(0);
                if (CMPS(R(0), 384) < 0) {
                    skip_8 = 1;
                }
                if (!skip_8) {
                    R(0) = 384;
                    st16(base, (R(30) + 1572), R(0));
                    skip_8 = 1;
                }
            }
            if (!skip_8) {
                R(0) = R(5) + R(0);
                st16(base, (R(30) + 1572), R(0));
                R(0) = (int16_t)R(0);
                if (CMPS(R(0), -384) <= 0) {
                    R(0) = -384;
                    st16(base, (R(30) + 1572), R(0));
                }
            }
            R(0) = gm_u32(R(30) + 1568);
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            R(3) = (int16_t)ld16(base, (R(30) + 1572));
            R(0) = R(0) + R(3);
            gm_set_u32(R(30) + 1568, R(0));
            int skip_6 = 0;
            if (CR_BIT(ctx, 0)) {
                if (CMPS(R(3), 0) > 0) skip_6 = 1;
            }
            int skip_9 = 0;
            if (!skip_6) {
                if (CMPS(R(5), 0) <= 0) {
                    skip_9 = 1;
                }
                if (!skip_9) {
                    R(0) = (int16_t)ld16(base, (R(30) + 1572));
                    if (CMPS(R(0), 0) >= 0) {
                        skip_9 = 1;
                    }
                }
            }
            if (!skip_9) {
                R(3) = R(30);
                BL(0x808C4B48u, hle_fn_2_157100);
            }
            R(5) = gm_u32(R(30) + 1560);
            R(7) = 0;
            R(0) = gm_u32(R(30) + 1568);
            if (CMPS(R(0), R(5)) >= 0) {
                R(0) = (int16_t)ld16(base, (R(30) + 1572));
                R(4) = 0;
                R(3) = 12;
                gm_set_u32(R(30) + 1568, R(5));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 40);
                gm_set_u8(R(30) + 1580, (uint8_t)R(4));
                gm_set_u8(R(30) + 1581, (uint8_t)R(3));
                gm_set_u8(R(30) + 1582, (uint8_t)R(4));
                if (!CR_BIT(ctx, 0)) {
                    R(7) = 1;
                    gm_set_u8(R(30) + 1596, (uint8_t)R(7));
                }
                R(0) = 0;
                st16(base, (R(30) + 1572), R(0));
            }
            R(6) = gm_u32(R(30) + 1564);
            R(0) = gm_u32(R(30) + 1568);
            if (CMPS(R(0), R(6)) <= 0) {
                R(0) = (int16_t)ld16(base, (R(30) + 1572));
                R(5) = 1;
                R(4) = 12;
                R(3) = 0;
                cr_cmp_s(ctx, 0, (int32_t)R(0), -40);
                gm_set_u32(R(30) + 1568, R(6));
                gm_set_u8(R(30) + 1580, (uint8_t)R(5));
                gm_set_u8(R(30) + 1581, (uint8_t)R(4));
                gm_set_u8(R(30) + 1582, (uint8_t)R(3));
                if (!CR_BIT(ctx, 1)) {
                    R(7) = 1;
                    gm_set_u8(R(30) + 1596, (uint8_t)R(7));
                }
                R(0) = 0;
                st16(base, (R(30) + 1572), R(0));
            }
            if (CMPS(R(7), 0) != 0) {
                R(3) = R(30);
                R(4) = R(31) & 0xFFu;
                BL(0x808C4BECu, hle_fn_800439B0);
                R(4) = 0x80430000u;
                R(3) = sp + 24;
                NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(30) + AC_POS_X;
                BL(0x808C4C00u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 24;
                R(4) = 757;
                R(6) = 0;
                BL(0x808C4C14u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
            R(3) = gm_u32(R(30) + 1568);
            R(0) = (int16_t)ld16(base, (R(30) + 1556));
            R(4) = (int16_t)R(3);
            R(3) = (int16_t)ld16(base, (R(30) + 1572));
            R(0) = R(0) - R(4);
            st16(base, (R(30) + AC_ANGLE_Z), R(0));
            BL(0x808C4C30u, abs_802DE514);
            R(4) = 0x80430000u;
            NV_R(29, (int16_t)R(3));
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 16;
            NV_R(31, gm_u32(R(30) + 0));
            R(4) = R(30) + AC_POS_X;
            BL(0x808C4C4Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = R(31);
            R(7) = R(29);
            R(6) = sp + 16;
            R(4) = 756;
            R(8) = 0;
            BL(0x808C4C68u, fn_801995A0);
            skip_12 = 1;
        }
        if (!skip_12) {
            R(3) = gm_u8(R(30) + 1581);
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(3) - 1;
                gm_set_u8(R(30) + 1581, (uint8_t)R(0));
            }
            R(0) = gm_u8(R(30) + 1580);
            R(6) = gm_u8(R(30) + 1582);
            R(4) = WIR_RO_C070;
            R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(0) = gm_u8(R(30) + 1581);
            R(5) = R(6) + R(3);
            R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
            R(3) = R(6) + 1;
            R(5) = gm_u32(R(4) + R(5));
            R(4) = R(3) & 0x3u;
            R(6) = gm_u32(R(30) + 1568);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(3) = (int16_t)ld16(base, (R(30) + 1556));
            R(0) = R(6) + R(5);
            gm_set_u32(R(30) + 1568, R(0));
            R(0) = (int16_t)R(0);
            R(0) = R(3) - R(0);
            gm_set_u8(R(30) + 1582, (uint8_t)R(4));
            st16(base, (R(30) + AC_ANGLE_Z), R(0));
            if (!CR_BIT(ctx, 2)) {
                skip_12 = 1;
            }
            if (!skip_12) {
                R(0) = 0;
                gm_set_u8(R(30) + 1596, (uint8_t)R(0));
                R(3) = R(30);
                BL(0x808C4CE4u, hle_fn_2_157100);
                skip_12 = 1;
            }
        }
    }
    if (!skip_12) {
        R(3) = gm_u32(R(30) + 1568);
        R(0) = 0;
        gm_set_u8(R(30) + 1596, (uint8_t)R(0));
        if (CMPS(R(3), 0) != 0) {
            int skip_11 = 0;
            if (CR_BIT(ctx, 0)) {
                R(3) = (int16_t)ld16(base, (R(30) + 1572));
                R(0) = R(3) + 256;
                st16(base, (R(30) + 1572), R(0));
                R(0) = (int16_t)R(0);
                if (CMPS(R(0), 1024) < 0) {
                    skip_11 = 1;
                }
                if (!skip_11) {
                    R(0) = 1024;
                    st16(base, (R(30) + 1572), R(0));
                    skip_11 = 1;
                }
            }
            if (!skip_11) {
                R(3) = (int16_t)ld16(base, (R(30) + 1572));
                R(0) = R(3) - 256;
                st16(base, (R(30) + 1572), R(0));
                R(0) = (int16_t)R(0);
                if (CMPS(R(0), -1024) <= 0) {
                    R(0) = -1024;
                    st16(base, (R(30) + 1572), R(0));
                }
            }
            R(3) = gm_u32(R(30) + 1568);
            R(0) = (int16_t)ld16(base, (R(30) + 1572));
            R(3) = R(3) + R(0);
            gm_set_u32(R(30) + 1568, R(3));
            R(0) = R(3) + 128;
            if (CMPU(R(0), 0x100u) <= 0) {
                R(0) = 0;
                gm_set_u32(R(30) + 1568, R(0));
            }
            R(3) = gm_u32(R(30) + 1568);
            R(0) = (int16_t)ld16(base, (R(30) + 1556));
            R(3) = (int16_t)R(3);
            R(0) = R(0) - R(3);
            st16(base, (R(30) + AC_ANGLE_Z), R(0));
        }
    }
    R(0) = gm_u32(R(30) + 1568);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(0) - R(4);
    st16(base, (R(30) + 1578), R(0));
    BL(0x808C4D98u, hle_fn_2_157160);
}

/* 0x808C4DC0: daWireRemocon_c::dtor (vtable 0x809810A8 + 0x48) */
static void wir_dtor(GM_CTX) {
    I2_FN(0x808C4DC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1316;
        BL(0x808C4DF0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1272;
        R(4) = -1;
        BL(0x808C4DFCu, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x4BCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808C4E0Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1148;
        R(4) = -1;
        BL(0x808C4E18u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1116;
        R(4) = -1;
        BL(0x808C4E24u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            { uint32_t a_ = R(30); R(3) = a_ + 0x3D0u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x808C4E3Cu, __dt__13BasicColliderFv_800DAE00);
            }
            R(3) = R(30);
            R(4) = 0;
            BL(0x808C4E48u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808C4E58u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808C4E80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wir_sinit(GM_CTX) {
    I2_FN(0x808C4E80u);
    gptr sp = gm_frame_sp;
    R(7) = WIR_PROFILE;
    R(3) = R(7) + 400;
    R(6) = R(7) + 412;
    R(5) = R(7) + 424;
    R(4) = R(7) + 436;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 400));
    R(10) = gm_u32(R(7) + 412);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 424;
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
    BL(0x808C4F04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 424;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, WIR_DATA_121C);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808C4F90;
    R(9) = gm_u32(sp + 24);
    R(5) = WIR_BSS_0198;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 424, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808C4F70u, __register_global_object_8076D820);
}

/* 0x808C5110: the profile's build (WM_2D_PLAYER): new da2DPlayer_c, its constructor inlined (the vtable 0x809812F0) */
static void w2p_build(GM_CTX) {
    I2_FN(0x808C5110u);
    R(3) = 900;
    BL(0x808C5124u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808C5130u, hle_fn_2_157990);
    }
}

/* 0x808C5140: da2DPlayer_c::da2DPlayer_c (by use: the build's constructor, the vtable 0x809812F0) */
static void w2p_ctor(GM_CTX) {
    I2_FN(0x808C5140u);
    NV_R(31, R(3));
    BL(0x808C5164u, hle___ct__8dActor_cFv);
    R(3) = W2P_VTABLE;
    R(10) = W2P_DATA_1380;
    R(9) = STATE_ID_CHK_VT;
    R(8) = W2P_DATA_13B0;
    R(7) = W2P_STATE_VT;
    NV_R(30, 0);
    gm_set_u32(R(31) + FB_VTABLE, R(3));
    R(5) = R(31) + 308;
    R(4) = R(31) + 304;
    R(3) = R(31) + W2P_STATE_MGR;
    gm_set_u32(R(31) + W2P_STATE, R(10));
    R(6) = W2P_SID_INITIALSETUP;
    gm_set_u32(R(31) + 304, R(9));
    gm_set_u32(R(31) + 308, R(8));
    gm_set_u32(R(31) + 312, R(7));
    gm_set_u32(R(31) + 316, R(31));
    gm_set_u32(R(31) + 320, R(30));
    BL(0x808C51C4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    NV_R(29, R(31) + 360);
    R(3) = W2P_DATA_1350;
    gm_set_u32(R(31) + W2P_STATE, R(3));
    R(3) = 0x80430000u;
    R(4) = 0;
    R(5) = gm_u32(SND_AUDIO_MGR_P);
    R(3) = R(29);
    R(5) = gm_u32(R(5) + 1468);
    BL(0x808C51ECu, __ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer_80197300);
    R(4) = 0x80940000u;
    R(3) = 0x80940000u;
    LFS(1, F_1_C0E8);
    LFS(0, F_0_C0EC);
    R(6) = W2P_DATA_1998;
    gm_set_u32(R(29) + 0, R(6));
    R(3) = R(29) + 116;
    R(4) = D_80818F50;
    R(5) = D_80818F70;
    STFS(R(29) + 100, 1);
    R(6) = 8;
    R(7) = 6;
    gm_set_u32(R(29) + 104, R(30));
    STFS(R(29) + 108, 1);
    STFS(R(29) + 112, 0);
    BL(0x808C5238u, __construct_array_802DC9A0);
    R(3) = R(29);
    R(4) = 0;
    R(5) = 4;
    BL(0x808C5248u, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
    R(6) = 6;
    R(4) = W2P_DATA_13E0;
    NV_R(28, R(31) + 620);
    R(5) = 1;
    R(0) = 5;
    gm_set_u32(R(29) + 84, R(6));
    R(3) = R(28);
    gm_set_u32(R(29) + 88, R(5));
    gm_set_u32(R(29) + 172, R(0));
    gm_set_u32(R(29) + 176, R(6));
    gm_set_u8(R(29) + 180, (uint8_t)R(30));
    gm_set_u32(R(29) + 0, R(4));
    BL(0x808C5280u, hle___ct__Q23EGG6EffectFv);
    gm_set_u8(R(31) + 608, (uint8_t)R(30));
    R(3) = W2P_DATA_FDD0;
    gm_set_u32(R(28) + 0, R(3));
    R(3) = R(31);
}

/* 0x808C52C0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80981420) (by use) */
static void w2p_stateIf1420_dtor(GM_CTX) {
    I2_FN(0x808C52C0u);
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
            R(4) = D_80818F70;
            R(6) = 6;
            R(3) = R(3) + 116;
            BL(0x808C5304u, __destroy_arr_802DCA98);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808C5310u, __dt__15NMSndObjectBaseFv_80197380);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808C5320u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x808C5340: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x809813E0) (by use) */
static void w2p_stateIf13E0_dtor(GM_CTX) {
    I2_FN(0x808C5340u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(5) = 8;
                R(4) = D_80818F70;
                R(6) = 6;
                R(3) = R(3) + 116;
                BL(0x808C5388u, __destroy_arr_802DCA98);
                R(3) = R(30);
                R(4) = 0;
                BL(0x808C5394u, __dt__15NMSndObjectBaseFv_80197380);
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808C53A4u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x808C53C0: sFState_c<da2DPlayer_c>'s destructor (this, flags; vtable 0x809813C8) (by use) */
static void w2p_state_dtor(GM_CTX) {
    I2_FN(0x808C53C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808C53E8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808C5400: da2DPlayer_c::waterSplashEffect (vtable 0x809812F0 + 0xC8) */
static void w2p_waterSplashEffect(GM_CTX) {
    I2_FN(0x808C5400u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808C5428u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808C5440: da2DPlayer_c::removeCc (vtable 0x809812F0 + 0x98) */
static void w2p_removeCc(GM_CTX) {
    I2_FN(0x808C5440u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808C5474u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808C5484u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x808C54A0: da2DPlayer_c::vf68 (vtable 0x809812F0 + 0x68) */
static void w2p_vf68(GM_CTX) {
    I2_FN(0x808C54A0u);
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
            BL(0x808C54D8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808C54E8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x808C5510: da2DPlayer_c::dtor (vtable 0x809812F0 + 0x48) */
static void w2p_dtor(GM_CTX) {
    I2_FN(0x808C5510u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x26Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808C554Cu, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x168u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31) + 116;
                    R(4) = D_80818F70;
                    R(5) = 8;
                    R(6) = 6;
                    BL(0x808C5578u, __destroy_arr_802DCA98);
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x808C5584u, __dt__15NMSndObjectBaseFv_80197380);
                }
            }
        }
    }
    { uint32_t a_ = R(29); R(0) = a_ + 0x12Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x808C55A0u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x808C55ACu, hle___dt__8dActor_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808C55BCu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808C55E0: da2DPlayer_c::create (vtable 0x809812F0 + 0x8) */
static void w2p_create(GM_CTX) {
    I2_FN(0x808C55E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, W2P_RO_C0A0);
    NV_R(30, R(3));
    LFS(0, R(31) + 72);
    LFS(2, R(31) + 76);
    LFS(1, R(31) + 80);
    STFS(R(3) + AC_POS_X, 2);
    STFS(R(3) + AC_POS_Y, 1);
    STFS(R(3) + AC_POS_Z, 2);
    STFS(R(3) + 544, 0);
    STFS(R(3) + 548, 0);
    STFS(R(3) + 552, 0);
    BL(0x808C5628u, hle_fn_2_1581F0);
    LFS(0, R(31) + 76);
    R(4) = 0;
    R(0) = 1;
    gm_set_u8(R(30) + 609, (uint8_t)R(4));
    R(3) = R(30);
    gm_set_u32(R(30) + 576, R(4));
    gm_set_u8(R(30) + 610, (uint8_t)R(4));
    gm_set_u8(R(30) + 611, (uint8_t)R(4));
    gm_set_u8(R(30) + 608, (uint8_t)R(0));
    gm_set_u8(R(30) + 613, (uint8_t)R(4));
    gm_set_u8(R(30) + 614, (uint8_t)R(4));
    gm_set_u8(R(30) + 615, (uint8_t)R(4));
    gm_set_u8(R(30) + 617, (uint8_t)R(4));
    gm_set_u8(R(30) + 618, (uint8_t)R(4));
    STFS(R(30) + 604, 0);
    BL(0x808C5668u, hle_fn_2_157EF0);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = gm_u32(R(30) + 296);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(30) + 584, R(0));
    BL(0x808C567Cu, hle_draw__11dPyMdlMng_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C56A0: not read further (by use): calls calc__11dPyMdlMng_cF7mVec3_c7mAng3_c7mVec3_c, w2p_c6ef0; fields + 172, + 176, + 180, + 220, + 224, + 228, + 256, + 258 */
static void w2p_c56a0(GM_CTX) {
    I2_FN(0x808C56A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(3, F_4_1);
    NV_R(31, R(3));
    LFS(2, R(3) + 544);
    LFS(1, R(3) + 548);
    LFS(0, R(3) + 552);
    FS(2, F(3) * F(2));
    FS(1, F(3) * F(1));
    LFS(5, R(3) + AC_POS_X);
    FS(0, F(3) * F(0));
    R(4) = gm_u32(R(3) + 296);
    STFS(R(3) + AC_SCALE_X, 2);
    LFS(4, R(3) + AC_POS_Y);
    STFS(R(3) + AC_SCALE_Y, 1);
    LFS(3, R(3) + AC_POS_Z);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(4) = gm_u32(R(4) + 4);
    STFS(sp + 52, 5);
    R(4) = gm_u8(R(4) + 337);
    STFS(sp + 56, 4);
    R(0) = R(4) + 254;
    R(0) = R(0) & 0xFFu;
    STFS(sp + 60, 3);
    if (CMPU(R(0), 0x1u) <= 0) {
        R(4) = 0x80940000u;
        LFS(3, F_0_95);
        STFS(sp + 40, 3);
        FS(2, F(2) * F(3));
        FS(1, F(1) * F(3));
        STFS(sp + 44, 3);
        FS(0, F(0) * F(3));
        STFS(sp + 48, 3);
        STFS(R(3) + 220, 2);
        STFS(R(3) + 224, 1);
        STFS(R(3) + 228, 0);
    }
    LFS(3, sp + 60);
    R(4) = sp + 28;
    LFS(0, R(3) + 588);
    R(5) = sp + 8;
    LFS(2, sp + 56);
    R(6) = sp + 16;
    FS(3, F(3) - F(0));
    LFS(1, R(3) + 604);
    LFS(0, R(3) + 600);
    FS(1, F(2) + F(1));
    LFS(2, sp + 52);
    FS(0, F(3) + F(0));
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    LFS(2, R(3) + 228);
    LFS(3, R(3) + 224);
    LFS(4, R(3) + 220);
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, sp + 8, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, sp + 10, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    st16(base, sp + 12, R(0));
    STFS(sp + 56, 1);
    R(3) = gm_u32(R(3) + 296);
    STFS(sp + 60, 0);
    BL(0x808C57BCu, hle_calc__11dPyMdlMng_cF7mVec3_c7mAng3_c7mVec3_c);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808C57C8u, hle_fn_2_159740);
}

/* 0x808C57E0: da2DPlayer_c::preExecute (vtable 0x809812F0 + 0x24) */
static void w2p_preExecute(GM_CTX) {
    I2_FN(0x808C57E0u);
    BL(0x808C57F0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x808C5804u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x808C5820: da2DPlayer_c::execute (vtable 0x809812F0 + 0x20) */
static void w2p_execute(GM_CTX) {
    I2_FN(0x808C5820u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 612);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(3) + 609);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 617);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x808C5870u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = W2P_SID_INITIALSETUP;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x808C5888u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + W2P_STATE);
                R(3) = R(31) + W2P_STATE;
                R(12) = gm_u32(R(12) + 24);
                R(4) = W2P_SID_ENDSETUP;
                ctx->ctr = R(12);
                { ctx->lr = 0x808C58B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(12) = gm_u32(R(31) + W2P_STATE);
        R(3) = R(31) + W2P_STATE;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C58C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 296);
        BL(0x808C58D0u, hle_play__11dPyMdlMng_cFv);
        R(3) = R(31);
        BL(0x808C58D8u, hle_fn_2_157EF0);
    }
    R(3) = 1;
}

/* 0x808C58F0: da2DPlayer_c::funsuiMoveX (vtable 0x809812F0 + 0xB8) */
static void w2p_funsuiMoveX(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C5900: da2DPlayer_c::calcEatScaleRate (vtable 0x809812F0 + 0xA8) */
static void w2p_calcEatScaleRate(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C5910: da2DPlayer_c::setAfterEatScale (vtable 0x809812F0 + 0xA0) */
static void w2p_setAfterEatScale(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C5920: da2DPlayer_c::draw2D (vtable 0x809812F0 + 0x50) */
static void w2p_draw2D(GM_CTX) {
    R(0) = gm_u8(R(3) + 609);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = gm_u32(R(3) + 296);
    hle_draw__11dPyMdlMng_cFv(ctx, base); return;
}

/* 0x808C5934: (empty; no StateID or vtable here refers to it) (by use) */
static void w2p_noop_c5934(GM_CTX) {
    return;
}

/* 0x808C5940: da2DPlayer_c::doDelete (vtable 0x809812F0 + 0x14) */
static void w2p_doDelete(GM_CTX) {
    I2_FN(0x808C5940u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 296);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 1;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C5978u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = 0;
    gm_set_u32(R(31) + 296, R(0));
    R(3) = 1;
}

/* 0x808C59A0: not read further (by use): calls __nw__FUl, __ct__11dPyMdlMng_cFQ211dPyMdlMng_c11ModelType_e, create__11dPyMdlMng_cFUcUcQ211dPyMdlMng_c11SceneType_e; fields + 4, + 296 */
static void w2p_c59a0(GM_CTX) {
    I2_FN(0x808C59A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(3) + FB_PARAM);
    NV_R(31, W2P_RO_C0A0);
    NV_R(28, rotl32(R(0), 2) & 0x3Cu);
    NV_R(30, R(0) & 0xFu);
    R(5) = R(31) + 112;
    R(4) = PY_PLAYER_MODE;
    R(5) = gm_u32(R(5) + R(28));
    NV_R(27, R(3));
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    NV_R(29, gm_u32(R(4) + R(0)));
    gm_set_u32(R(3) + 568, R(29));
    R(3) = 12;
    BL(0x808C59F0u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31) + 96;
        R(4) = gm_u32(R(4) + R(28));
        BL(0x808C5A04u, __ct__11dPyMdlMng_cFQ211dPyMdlMng_c11ModelType_e_800D6CC0);
    }
    gm_set_u32(R(27) + 296, R(3));
    R(4) = R(30);
    R(5) = R(29) & 0xFFu;
    R(6) = 2;
    BL(0x808C5A18u, create__11dPyMdlMng_cFUcUcQ211dPyMdlMng_c11SceneType_e_800D6DF0);
    R(3) = gm_u32(R(27) + 296);
    R(4) = 0;
    LFS(1, R(31) + 128);
    R(3) = gm_u32(R(3) + 4);
    LFS(2, R(31) + 132);
    R(12) = gm_u32(R(3) + 0);
    LFS(3, R(31) + 76);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C5A40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 32;
}

/* 0x808C5A60: probably a sound at a position (startSound / holdSound); calls GetAspectRatio__8dGameComFv, fn_8006A570, startSound__11SndObjctPlyFUlRCQ34nw4r4math4VEC2Ul; fields + 4, + 172, + 176, + 180, + 568 (by use) */
static void w2p_playSound_5a60(GM_CTX) {
    I2_FN(0x808C5A60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(6) = 0x43300000u;
    LFS(0, R(3) + AC_POS_Z);
    NV_R(27, 0x80430000u);
    LFS(1, R(3) + AC_POS_Y);
    NV_R(28, R(3));
    LFS(4, R(3) + AC_POS_X);
    STFS(sp + 24, 4);
    NV_R(26, W2P_RO_C0A0);
    R(3) = gm_u32(VIDEO_P);
    NV_R(29, R(4));
    STFS(sp + 28, 1);
    NV_R(31, R(0) & 0xFu);
    { uint32_t ea_ = (R(26) + 152); FU(3) = ld64(base, ea_); }
    NV_R(30, R(5));
    STFS(sp + 32, 0);
    LFS(1, R(26) + 136);
    R(3) = gm_u32(R(3) + 0);
    gm_set_u32(sp + 40, R(6));
    R(4) = ld16(base, (R(3) + 4));
    gm_set_u32(sp + 44, R(4));
    R(0) = ld16(base, (R(3) + 6));
    { uint32_t ea_ = sp + 40; FU(2) = ld64(base, ea_); }
    LFS(0, R(26) + 140);
    gm_set_u32(sp + 44, R(4));
    FS(5, F(2) - F(3));
    { uint32_t ea_ = sp + 40; FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 48, R(6));
    FS(2, F(2) - F(3));
    gm_set_u32(sp + 52, R(0));
    FS(2, F(2) / F(1));
    { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
    FS(5, F(5) / F(2));
    FS(5, F(5) * F(0));
    FS(31, F(1) - F(3));
    FS(0, F(4) - F(5));
    STFS(sp + 24, 0);
    BL(0x808C5B18u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(27) - 23424);
        { uint32_t ea_ = (R(26) + 152); FU(2) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        LFS(0, R(26) + 144);
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 52, R(0));
        { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        FS(0, F(31) / F(0));
    } else {
        R(3) = gm_u32(R(27) - 23424);
        { uint32_t ea_ = (R(26) + 152); FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        R(0) = ld16(base, (R(3) + 6));
        gm_set_u32(sp + 44, R(0));
        { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(0, F(31) / F(0));
    }
    FS(31, F(31) / F(0));
    LFS(1, R(26) + 140);
    LFS(0, sp + 28);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    FS(31, F(31) * F(1));
    FS(0, F(0) - F(31));
    STFS(sp + 28, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 568);
        if (CMPS(R(0), 3) == 0) {
            NV_R(31, R(31) + 4);
        }
        R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        R(3) = sp + 16;
        NV_R(26, gm_u32(R(29) + R(0)));
        R(4) = sp + 24;
        BL(0x808C5BB0u, fn_8006A570);
        R(4) = R(26);
        R(3) = R(28) + 360;
        R(5) = sp + 16;
        R(6) = 0;
        BL(0x808C5BC4u, startSound__11SndObjctPlyFUlRCQ34nw4r4math4VEC2Ul_8019A490);
    }
    R(3) = sp + 8;
    R(4) = sp + 24;
    BL(0x808C5BD0u, fn_8006A570);
    R(4) = R(30);
    R(3) = R(28) + 360;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x808C5BE4u, startSound__11SndObjctPlyFUlRCQ34nw4r4math4VEC2Ul_8019A490);
    R(11) = sp + 80;
}

/* 0x808C5C10: not read further (by use): no calls; fields + 4, + 296 */
static void w2p_c5c10(GM_CTX) {
    I2_FN(0x808C5C10u);
    R(4) = 0;
    NV_R(31, W2P_RO_C0A0);
    NV_R(30, R(3));
    LFS(0, R(31) + 72);
    R(5) = gm_u32(R(3) + 296);
    STFS(R(3) + 544, 0);
    LFS(1, R(31) + 128);
    STFS(R(3) + 548, 0);
    LFS(2, R(31) + 132);
    STFS(R(3) + 552, 0);
    LFS(3, R(31) + 76);
    R(3) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C5C68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 76);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(4) = PY_PLAYER_MODE;
    STFS(R(30) + 588, 0);
    NV_R(31, rotl32(R(0), 2) & 0x3Cu);
    R(3) = gm_u32(R(30) + 296);
    STFS(R(30) + 600, 0);
    STFS(R(30) + 604, 0);
    R(4) = gm_u32(R(4) + R(31));
    gm_set_u32(R(30) + 568, R(4));
    R(3) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C5CA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = PY_CREATE_ITEM;
    R(0) = gm_u32(R(3) + R(31));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 296);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 64);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C5CD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(30) + 296);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 72);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C5CECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808C5D10: da2DPlayer_c::initializeState_InitialSetup (its StateID's, sinit) */
static void w2p_initializeState_InitialSetup(GM_CTX) {
    return;
}

/* 0x808C5D20: da2DPlayer_c::executeState_InitialSetup (its StateID's, sinit) */
static void w2p_executeState_InitialSetup(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 617, (uint8_t)R(0));
    R(4) = 0x809A0000u;
    { uint32_t ea_ = R(3) + W2P_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 552;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C5D40: da2DPlayer_c::finalizeState_InitialSetup (its StateID's, sinit) */
static void w2p_finalizeState_InitialSetup(GM_CTX) {
    hle_fn_2_158460(ctx, base); return;
}

/* 0x808C5D50: da2DPlayer_c::initializeState_StandbyWait (its StateID's, sinit) */
static void w2p_initializeState_StandbyWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 580, R(0));
}

/* 0x808C5D60: da2DPlayer_c::executeState_StandbyWait (its StateID's, sinit) */
static void w2p_executeState_StandbyWait(GM_CTX) {
    I2_FN(0x808C5D60u);
    NV_R(31, W2P_BSS_01D8);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 613);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 613, (uint8_t)R(0));
        R(4) = R(31) + 144;
        { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C5DA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(3) + 615);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(7) = gm_u32(R(3) + 584);
    R(4) = 0x80430000u;
    R(6) = gm_u32(GAMEKEY_P);
    R(5) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    R(4) = R(6) + R(5);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(4) + 140);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C5DF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(3) + 614);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(7), 0) == 0) {
            return;
        }
    }
    R(0) = gm_u8(R(3) + 618);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(6) + R(5);
        R(4) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) & 0x100u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(31) + 528;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808C5E3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(4) = R(6) + R(5);
    R(4) = gm_u32(R(4) + 4);
    R(4) = gm_u32(R(4) + 20);
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 580);
        if (CMPS(R(0), 1) != 0) {
            R(3) = R(30);
            R(4) = 0;
            R(5) = 142;
            BL(0x808C5E70u, hle_fn_2_1582B0);
        }
        R(0) = 1;
        gm_set_u32(R(30) + 580, R(0));
        R(3) = R(30) + W2P_STATE;
        R(4) = R(31) + 464;
        R(12) = gm_u32(R(30) + W2P_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C5E90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 580);
        if (CMPS(R(0), 2) != 0) {
            R(3) = R(30);
            R(4) = 0;
            R(5) = 142;
            BL(0x808C5EB8u, hle_fn_2_1582B0);
        }
        R(0) = 2;
        gm_set_u32(R(30) + 580, R(0));
        R(3) = R(30) + W2P_STATE;
        R(4) = R(31) + 464;
        R(12) = gm_u32(R(30) + W2P_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C5ED8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808C5EF0: da2DPlayer_c::finalizeState_StandbyWait (its StateID's, sinit) */
static void w2p_finalizeState_StandbyWait(GM_CTX) {
    return;
}

/* 0x808C5F00: da2DPlayer_c::initializeState_MuKiChange (its StateID's, sinit) */
static void w2p_initializeState_MuKiChange(GM_CTX) {
    return;
}

/* 0x808C5F10: da2DPlayer_c::executeState_MuKiChange (its StateID's, sinit) */
static void w2p_executeState_MuKiChange(GM_CTX) {
    I2_FN(0x808C5F10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, W2P_RO_C0A0);
    NV_R(29, 12288);
    R(0) = gm_u32(R(3) + 576);
    if (CMPS(R(0), 1) == 0) {
        R(0) = (uint32_t)-(int32_t)R(29);
        NV_R(29, (int16_t)R(0));
    }
    LFS(1, R(3) + 560);
    LFS(0, R(3) + 176);
    LFS(3, R(3) + 556);
    FS(2, F(1) - F(0));
    LFS(1, R(3) + 172);
    LFS(0, R(30) + 76);
    FS(1, F(3) - F(1));
    STFS(sp + 16, 0);
    STFS(sp + 12, 1);
    STFS(sp + 20, 2);
    BL(0x808C5F8Cu, hle_fn_801611C0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(28, (int16_t)R(3));
    R(0) = R(0) + R(29);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    int skip_13 = 0;
    if (!CR_BIT(ctx, 0)) {
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            skip_13 = 1;
        }
        if (!skip_13) {
            if (CMPS(R(0), R(28)) >= 0) {
                skip_13 = 1;
            }
            if (!skip_13) {
                return;
            }
        }
    }
    if (!skip_13) {
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            if (CMPS(R(0), R(28)) > 0) {
                return;
            }
        }
    }
    R(0) = gm_u32(R(31) + 572);
    st16(base, (R(31) + AC_ANGLE_Y), R(28));
    if (CMPS(R(0), 2) == 0) {
        LFS(0, R(30) + 180);
        STFS(R(31) + 592, 0);
        LFS(30, R(30) + 176);
    }
    R(0) = gm_u32(R(31) + 572);
    if (CMPS(R(0), 3) == 0) {
        LFS(0, R(30) + 180);
        STFS(R(31) + 592, 0);
        LFS(30, R(30) + 176);
    }
    R(3) = gm_u32(R(31) + 296);
    LFS(2, R(30) + 76);
    R(3) = gm_u32(R(3) + 4);
    FU(3) = FU(2);
    LFS(1, R(31) + 592);
    R(12) = gm_u32(R(3) + 0);
    R(4) = gm_u32(R(31) + 572);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C6024u; ppc_call_indirect(ctx, base, ctx->ctr); }
    st16(base, sp + 10, R(28));
    R(3) = sp + 10;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 184);
    FS(1, F(0) * F(1));
    BL(0x808C603Cu, hle_SinFIdx__Q24nw4r4mathFf);
    st16(base, sp + 8, R(28));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 184);
    FS(1, F(0) * F(1));
    BL(0x808C6058u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = gm_u32(R(31) + FB_PARAM);
    FS(3, F(30) * F(1));
    FS(2, F(30) * F(31));
    LFS(1, R(30) + 76);
    R(0) = rotl32(R(0), 2) & 0x3Cu;
    R(3) = R(30) + 160;
    LFS(0, R(3) + R(0));
    R(5) = 0;
    R(0) = 1;
    STFS(R(31) + AC_SPEED_X, 2);
    R(3) = R(31) + W2P_STATE;
    STFS(R(31) + AC_SPEED_Y, 3);
    R(4) = W2P_SID_TARGETPLACEMOVE;
    STFS(R(31) + AC_SPEED_Z, 1);
    gm_set_u8(R(31) + 611, (uint8_t)R(5));
    gm_set_u8(R(31) + 610, (uint8_t)R(0));
    STFS(R(31) + 588, 0);
    R(12) = gm_u32(R(31) + W2P_STATE);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C60B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808C60E0: da2DPlayer_c::finalizeState_MuKiChange (its StateID's, sinit) */
static void w2p_finalizeState_MuKiChange(GM_CTX) {
    return;
}

/* 0x808C60F0: da2DPlayer_c::initializeState_TargetPlaceMove (its StateID's, sinit) */
static void w2p_initializeState_TargetPlaceMove(GM_CTX) {
    return;
}

/* 0x808C6100: da2DPlayer_c::executeState_TargetPlaceMove (its StateID's, sinit) */
static void w2p_executeState_TargetPlaceMove(GM_CTX) {
    I2_FN(0x808C6100u);
    NV_R(31, R(3));
    BL(0x808C6118u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(31) + 576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_14 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 556);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            skip_14 = 1;
        }
        if (!skip_14) {
            return;
        }
    }
    if (!skip_14) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 556);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            return;
        }
    }
    LFS(0, R(31) + 556);
    R(4) = 1;
    R(0) = 0;
    gm_set_u8(R(31) + 611, (uint8_t)R(4));
    R(3) = 0x80940000u;
    R(6) = gm_u32(R(31) + 296);
    LFS(2, F_0_C0EC);
    R(5) = 0x80940000u;
    STFS(R(31) + AC_POS_X, 0);
    R(4) = 0;
    FU(3) = FU(2);
    LFS(1, F_1_2);
    gm_set_u8(R(31) + 610, (uint8_t)R(0));
    R(3) = gm_u32(R(6) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C6190u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + W2P_STATE);
    R(3) = R(31) + W2P_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = W2P_SID_CHANGEFRONT;
    ctx->ctr = R(12);
    { ctx->lr = 0x808C61ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808C61C0: da2DPlayer_c::finalizeState_TargetPlaceMove (its StateID's, sinit) */
static void w2p_finalizeState_TargetPlaceMove(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 615, (uint8_t)R(0));
    gm_set_u8(R(3) + 614, (uint8_t)R(0));
}

/* 0x808C61D0: da2DPlayer_c::initializeState_ChangeFront (its StateID's, sinit) */
static void w2p_initializeState_ChangeFront(GM_CTX) {
    return;
}

/* 0x808C61E0: da2DPlayer_c::executeState_ChangeFront (its StateID's, sinit) */
static void w2p_executeState_ChangeFront(GM_CTX) {
    R(0) = gm_u8(R(3) + 615);
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24752);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = gm_u32(R(3) + 584);
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 0) == 0) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(4) + R(0);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 20);
            R(0) = R(4) & 0x8u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u32(R(3) + 580, R(0));
                R(4) = 0x809A0000u;
                { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(4) = R(4) + 936;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ppc_call_indirect(ctx, base, ctx->ctr); return; }
            }
            R(0) = R(4) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 2;
                gm_set_u32(R(3) + 580, R(0));
                R(4) = 0x809A0000u;
                { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(4) = R(4) + 936;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ppc_call_indirect(ctx, base, ctx->ctr); return; }
            }
        }
    }
    R(0) = gm_u32(R(3) + 576);
    R(4) = 12288;
    if (CMPS(R(0), 2) == 0) {
        R(0) = (uint32_t)-(int32_t)R(4);
        R(4) = (int16_t)R(0);
    }
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(0) + R(4);
    st16(base, (R(3) + 258), R(0));
    int skip_15 = 0;
    if (!CR_BIT(ctx, 0)) {
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            skip_15 = 1;
        }
        if (!skip_15) {
            return;
        }
    }
    if (!skip_15) {
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if ((CR_BIT(ctx, 1))) return;
    }
    R(0) = 0;
    st16(base, (R(3) + 258), R(0));
    R(4) = 0x809A0000u;
    { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 552;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C62C0: (empty; no StateID or vtable here refers to it) (by use) */
static void w2p_noop_c62c0(GM_CTX) {
    return;
}

/* 0x808C62D0: da2DPlayer_c::finalizeState_ChangeFront (its StateID's, sinit) */
static void w2p_finalizeState_ChangeFront(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_0_C0EC);
    gm_set_u8(R(3) + 611, (uint8_t)R(0));
    STFS(R(3) + 588, 0);
}

/* 0x808C62F0: da2DPlayer_c::initializeState_SpinJump (its StateID's, sinit) */
static void w2p_initializeState_SpinJump(GM_CTX) {
    I2_FN(0x808C62F0u);
    R(4) = 71;
    R(6) = W2P_RO_C0A0;
    LFS(2, R(6) + 76);
    NV_R(31, 1);
    LFS(5, R(6) + 188);
    FU(3) = FU(2);
    NV_R(30, R(3));
    LFS(1, R(6) + 192);
    LFS(4, R(3) + AC_POS_Y);
    LFS(0, R(6) + 196);
    STFS(R(3) + AC_ACCEL_Y, 1);
    R(5) = gm_u32(R(3) + 296);
    STFS(R(3) + 596, 4);
    LFS(1, R(6) + 72);
    STFS(R(3) + AC_MAX_FALL_SPEED, 5);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 2);
    STFS(R(3) + 252, 2);
    gm_set_u8(R(3) + 616, (uint8_t)R(31));
    R(3) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C636Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = 0x809A0000u;
    R(0) = gm_u8(W2P_BSS_04B8);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(10) = 0x809A0000u;
        R(11) = 801;
        R(8) = R(10) + 1176;
        R(9) = 873;
        R(7) = 944;
        R(6) = 1014;
        R(5) = 802;
        R(4) = 874;
        R(3) = 945;
        R(0) = 1015;
        gm_set_u32(W2P_BSS_0498, R(11));
        gm_set_u32(R(8) + 4, R(9));
        gm_set_u32(R(8) + 8, R(7));
        gm_set_u32(R(8) + 12, R(6));
        gm_set_u32(R(8) + 16, R(5));
        gm_set_u32(R(8) + 20, R(4));
        gm_set_u32(R(8) + 24, R(3));
        gm_set_u32(R(8) + 28, R(0));
        gm_set_u8(R(12) + 1208, (uint8_t)R(31));
    }
    R(3) = R(30);
    R(4) = W2P_BSS_0498;
    R(5) = 144;
    BL(0x808C63DCu, hle_fn_2_1582B0);
    R(3) = R(30);
    BL(0x808C63E4u, hle_fn_2_159670);
    R(3) = R(30);
    R(4) = 1;
    BL(0x808C63F0u, hle_fn_2_159740);
}

/* 0x808C6410: da2DPlayer_c::executeState_SpinJump (its StateID's, sinit) */
static void w2p_executeState_SpinJump(GM_CTX) {
    I2_FN(0x808C6410u);
    NV_R(31, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = R(4) + 12288;
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    BL(0x808C6434u, fn_8006CC00);
    R(3) = R(31);
    BL(0x808C643Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 596);
    if (!wm_fge(GM_PASS, 1, 0)) {
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31) + W2P_STATE;
        R(12) = gm_u32(R(31) + W2P_STATE);
        R(4) = W2P_SID_LANDINGANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C6470u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808C6490: da2DPlayer_c::finalizeState_SpinJump (its StateID's, sinit) */
static void w2p_finalizeState_SpinJump(GM_CTX) {
    I2_FN(0x808C6490u);
    R(5) = 0x80940000u;
    R(6) = 0x80940000u;
    LFS(2, F_0_C0EC);
    NV_R(31, R(3));
    FU(3) = FU(2);
    LFS(1, F_1_C0E8);
    R(4) = gm_u32(R(3) + 296);
    R(3) = gm_u32(R(4) + 4);
    R(4) = 72;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C64D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808C64DCu, hle_fn_2_159900);
}

/* 0x808C64F0: da2DPlayer_c::initializeState_LandingAnimeEndWait (its StateID's, sinit) */
static void w2p_initializeState_LandingAnimeEndWait(GM_CTX) {
    hle_fn_2_159670(ctx, base); return;
}

/* 0x808C6500: da2DPlayer_c::executeState_LandingAnimeEndWait (its StateID's, sinit) */
static void w2p_executeState_LandingAnimeEndWait(GM_CTX) {
    I2_FN(0x808C6500u);
    NV_R(31, W2P_BSS_01D8);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 616);
    if (CMPS(R(0), 0) != 0) {
        R(4) = (int16_t)ld16(base, (R(3) + 258));
        if (CMPS(R(4), 0) != 0) {
            if (CR_BIT(ctx, 0)) {
                R(0) = R(4) + 12288;
                st16(base, (R(3) + 258), R(0));
                R(0) = (int16_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 0)) {
                    return;
                }
                R(0) = 0;
                st16(base, (R(3) + 258), R(0));
                return;
            }
            R(0) = R(4) + 12288;
            st16(base, (R(3) + 258), R(0));
            return;
        }
    }
    R(0) = gm_u8(R(3) + 613);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(3) + 296);
        R(3) = gm_u32(R(3) + 4);
        R(3) = R(3) + 40;
        BL(0x808C6588u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(0) = 0;
        gm_set_u8(R(30) + 613, (uint8_t)R(0));
        R(3) = R(30) + W2P_STATE;
        R(4) = R(31) + 144;
        R(12) = gm_u32(R(30) + W2P_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C65B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(5) = gm_u32(R(3) + 584);
    R(4) = 0x80430000u;
    NV_R(28, gm_u32(GAMEKEY_P));
    NV_R(29, rotl32(R(5), 2) & 0xFFFFFFFCu);
    R(4) = R(28) + R(29);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(4) + 140);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C65ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(3) + 614);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(5), 0) == 0) {
            R(0) = (int16_t)ld16(base, (R(3) + 258));
            if (CMPS(R(0), 0) != 0) {
                R(4) = gm_u32(R(3) + 580);
                R(0) = 0;
                gm_set_u32(R(3) + 576, R(4));
                R(4) = R(31) + 272;
                gm_set_u32(R(3) + 580, R(0));
                { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x808C6634u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(4) = R(31) + 80;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x808C664Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(0) = gm_u8(R(30) + 618);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(28) + R(29);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 28);
        R(0) = R(0) & 0x100u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + W2P_STATE);
            R(3) = R(30) + W2P_STATE;
            R(4) = R(31) + 528;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808C6684u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = R(28) + R(29);
    R(3) = gm_u32(R(3) + 4);
    R(3) = gm_u32(R(3) + 20);
    R(0) = R(3) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 580);
        if (CMPS(R(0), 1) != 0) {
            R(3) = R(30);
            R(4) = 0;
            R(5) = 142;
            BL(0x808C66B8u, hle_fn_2_1582B0);
        }
        R(0) = 1;
        gm_set_u32(R(30) + 580, R(0));
        R(3) = R(30) + W2P_STATE;
        R(4) = R(31) + 464;
        R(12) = gm_u32(R(30) + W2P_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C66D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 580);
        if (CMPS(R(0), 2) != 0) {
            R(3) = R(30);
            R(4) = 0;
            R(5) = 142;
            BL(0x808C6700u, hle_fn_2_1582B0);
        }
        R(0) = 2;
        gm_set_u32(R(30) + 580, R(0));
        R(3) = R(30) + W2P_STATE;
        R(4) = R(31) + 464;
        R(12) = gm_u32(R(30) + W2P_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C6720u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(30) + 296);
    R(3) = gm_u32(R(3) + 4);
    R(3) = R(3) + 40;
    BL(0x808C6734u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        if (CMPS(R(0), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 580, R(0));
            R(3) = R(30) + W2P_STATE;
            R(4) = R(31) + 464;
            R(12) = gm_u32(R(30) + W2P_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808C6768u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(30) + W2P_STATE);
            R(3) = R(30) + W2P_STATE;
            R(4) = R(31) + 80;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808C6784u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808C67B0: da2DPlayer_c::finalizeState_LandingAnimeEndWait (its StateID's, sinit) */
static void w2p_finalizeState_LandingAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 616, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 296);
    R(3) = 0x80940000u;
    LFS(2, F_0_C0EC);
    R(5) = 0x80940000u;
    R(3) = gm_u32(R(4) + 4);
    R(4) = 0;
    FU(3) = FU(2);
    LFS(1, F_1_2);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C67F0: da2DPlayer_c::initializeState_MuKiChangeAnime (its StateID's, sinit) */
static void w2p_initializeState_MuKiChangeAnime(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = W2P_RO_C168;
    R(0) = rotl32(R(0), 2) & 0x3Cu;
    LFS(0, R(4) + R(0));
    STFS(R(3) + 588, 0);
}

/* 0x808C6810: da2DPlayer_c::executeState_MuKiChangeAnime (its StateID's, sinit) */
static void w2p_executeState_MuKiChangeAnime(GM_CTX) {
    I2_FN(0x808C6810u);
    R(4) = 0x80430000u;
    NV_R(31, W2P_BSS_01D8);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 613);
    R(4) = gm_u32(R(4) - 24752);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(5) = gm_u32(R(3) + 584);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(3) + 613, (uint8_t)R(0));
        R(4) = R(31) + 144;
        { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C6864u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(4) + 140);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C6894u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(3) + 614);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(5), 0) == 0) {
            R(0) = (int16_t)ld16(base, (R(3) + 258));
            if (CMPS(R(0), 0) != 0) {
                R(4) = gm_u32(R(3) + 580);
                R(0) = 0;
                gm_set_u32(R(3) + 576, R(4));
                R(4) = R(31) + 272;
                gm_set_u32(R(3) + 580, R(0));
                { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x808C68DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
    }
    R(0) = gm_u8(R(3) + 618);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) & 0x100u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(31) + 528;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808C690Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(4) = gm_u32(R(4) + 20);
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    int skip_16 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 580);
        if (CMPS(R(0), 1) != 0) {
            R(3) = R(30);
            R(4) = 0;
            R(5) = 142;
            BL(0x808C6938u, hle_fn_2_1582B0);
        }
        R(0) = 1;
        gm_set_u32(R(30) + 580, R(0));
        skip_16 = 1;
    }
    if (!skip_16) {
        R(0) = R(4) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 580);
            if (CMPS(R(0), 2) != 0) {
                R(3) = R(30);
                R(4) = 0;
                R(5) = 142;
                BL(0x808C6968u, hle_fn_2_1582B0);
            }
            R(0) = 2;
            gm_set_u32(R(30) + 580, R(0));
            skip_16 = 1;
        }
        if (!skip_16) {
            R(0) = 0;
            gm_set_u32(R(3) + 580, R(0));
        }
    }
    R(0) = gm_u32(R(30) + 580);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
            if (CMPS(R(3), -32767) < 0) {
                R(0) = R(3) + 1000;
                st16(base, (R(30) + AC_ANGLE_Y), R(0));
                R(0) = (int16_t)R(0);
                if (CMPS(R(0), -32767) <= 0) {
                    return;
                }
                R(0) = -32767;
                st16(base, (R(30) + AC_ANGLE_Y), R(0));
                return;
            }
            R(0) = R(3) - 1000;
            st16(base, (R(30) + AC_ANGLE_Y), R(0));
            R(0) = (int16_t)R(0);
            if (CMPS(R(0), -32767) >= 0) {
                return;
            }
            R(0) = -32767;
            st16(base, (R(30) + AC_ANGLE_Y), R(0));
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
            if (CMPS(R(3), 32767) > 0) {
                R(0) = R(3) - 1000;
                st16(base, (R(30) + AC_ANGLE_Y), R(0));
                R(0) = (int16_t)R(0);
                if (CMPS(R(0), 32767) >= 0) {
                    return;
                }
                R(0) = 32767;
                st16(base, (R(30) + AC_ANGLE_Y), R(0));
                return;
            }
            R(0) = R(3) + 1000;
            st16(base, (R(30) + AC_ANGLE_Y), R(0));
            R(0) = (int16_t)R(0);
            if (CMPS(R(0), 32767) > 0) {
                R(0) = 32767;
                st16(base, (R(30) + AC_ANGLE_Y), R(0));
            }
            return;
        }
        return;
    }
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1000;
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(0) = 0;
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
        return;
    }
    if (CR_BIT(ctx, 0)) {
        R(0) = R(3) + 1000;
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 1)) {
            return;
        }
        R(0) = 0;
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
        return;
    }
    R(12) = gm_u32(R(30) + W2P_STATE);
    R(3) = R(30) + W2P_STATE;
    R(4) = R(31) + 80;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C69FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808C6AB0: da2DPlayer_c::finalizeState_MuKiChangeAnime (its StateID's, sinit) */
static void w2p_finalizeState_MuKiChangeAnime(GM_CTX) {
    return;
}

/* 0x808C6AC0: da2DPlayer_c::initializeState_JumpUp (its StateID's, sinit) */
static void w2p_initializeState_JumpUp(GM_CTX) {
    I2_FN(0x808C6AC0u);
    R(4) = 0;
    NV_R(31, R(3));
    NV_R(30, W2P_RO_C0A0);
    LFS(0, R(3) + AC_POS_Y);
    STFS(R(3) + 596, 0);
    LFS(0, R(30) + 76);
    LFS(3, R(30) + 216);
    LFS(2, R(30) + 188);
    LFS(1, R(30) + 220);
    STFS(R(3) + AC_ACCEL_Y, 3);
    R(5) = gm_u32(R(3) + 296);
    STFS(R(3) + AC_MAX_FALL_SPEED, 2);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_MAX_X, 0);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
    STFS(R(3) + 252, 0);
    R(3) = gm_u32(R(5) + 4);
    BL(0x808C6B20u, hle_setJumpAnmRand__12dPyMdlBase_cFQ212dPyMdlBase_c9RndType_e);
    R(3) = gm_u32(R(31) + 296);
    R(4) = 5;
    LFS(2, R(30) + 76);
    R(3) = gm_u32(R(3) + 4);
    FU(3) = FU(2);
    LFS(1, R(30) + 72);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C6B48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, 0x809A0000u);
    R(0) = gm_u8(W2P_BSS_04E0);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(11) = 0x809A0000u;
        R(12) = 799;
        R(9) = R(11) + 1216;
        R(10) = 871;
        R(8) = 942;
        R(7) = 1012;
        R(6) = 800;
        R(5) = 872;
        R(4) = 943;
        R(3) = 1013;
        R(0) = 1;
        gm_set_u32(W2P_BSS_04C0, R(12));
        gm_set_u32(R(9) + 4, R(10));
        gm_set_u32(R(9) + 8, R(8));
        gm_set_u32(R(9) + 12, R(7));
        gm_set_u32(R(9) + 16, R(6));
        gm_set_u32(R(9) + 20, R(5));
        gm_set_u32(R(9) + 24, R(4));
        gm_set_u32(R(9) + 28, R(3));
        gm_set_u8(R(30) + 1248, (uint8_t)R(0));
    }
    R(3) = R(31);
    R(4) = W2P_BSS_04C0;
    R(5) = 143;
    BL(0x808C6BBCu, hle_fn_2_1582B0);
    R(3) = R(31);
    BL(0x808C6BC4u, hle_fn_2_159670);
}

/* 0x808C6BE0: da2DPlayer_c::executeState_JumpUp (its StateID's, sinit) */
static void w2p_executeState_JumpUp(GM_CTX) {
    I2_FN(0x808C6BE0u);
    NV_R(31, R(3));
    BL(0x808C6BF8u, fn_8006CC00);
    R(3) = R(31);
    BL(0x808C6C00u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 596);
    if (!wm_fge(GM_PASS, 1, 0)) {
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31) + W2P_STATE;
        R(12) = gm_u32(R(31) + W2P_STATE);
        R(4) = W2P_SID_JUMPDOWN;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C6C34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808C6C50: da2DPlayer_c::finalizeState_JumpUp (its StateID's, sinit) */
static void w2p_finalizeState_JumpUp(GM_CTX) {
    return;
}

/* 0x808C6C60: da2DPlayer_c::initializeState_JumpDown (its StateID's, sinit) */
static void w2p_initializeState_JumpDown(GM_CTX) {
    R(4) = gm_u32(R(3) + 296);
    R(3) = 0x80940000u;
    LFS(2, F_0_C0EC);
    R(5) = 0x80940000u;
    R(3) = gm_u32(R(4) + 4);
    R(4) = 6;
    FU(3) = FU(2);
    LFS(1, F_1_C0E8);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C6C90: da2DPlayer_c::executeState_JumpDown (its StateID's, sinit) */
static void w2p_executeState_JumpDown(GM_CTX) {
    I2_FN(0x808C6C90u);
    NV_R(31, R(3));
    BL(0x808C6CA8u, fn_8006CC00);
    R(3) = R(31);
    BL(0x808C6CB0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 596);
    if (!wm_fge(GM_PASS, 1, 0)) {
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31) + W2P_STATE;
        R(12) = gm_u32(R(31) + W2P_STATE);
        R(4) = W2P_SID_LANDINGANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C6CE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808C6D00: da2DPlayer_c::finalizeState_JumpDown (its StateID's, sinit) */
static void w2p_finalizeState_JumpDown(GM_CTX) {
    R(4) = gm_u32(R(3) + 296);
    R(3) = 0x80940000u;
    LFS(2, F_0_C0EC);
    R(5) = 0x80940000u;
    R(3) = gm_u32(R(4) + 4);
    R(4) = 7;
    FU(3) = FU(2);
    LFS(1, F_1_C0E8);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C6D30: da2DPlayer_c::initializeState_EndSetup (its StateID's, sinit) */
static void w2p_initializeState_EndSetup(GM_CTX) {
    return;
}

/* 0x808C6D40: da2DPlayer_c::executeState_EndSetup (its StateID's, sinit) */
static void w2p_executeState_EndSetup(GM_CTX) {
    I2_FN(0x808C6D40u);
    R(4) = 0;
    R(6) = W2P_RO_C0A0;
    LFS(2, R(6) + 76);
    R(0) = 0;
    NV_R(31, R(3));
    LFS(0, R(6) + 80);
    FU(3) = FU(2);
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    R(5) = gm_u32(R(3) + 296);
    STFS(R(3) + AC_POS_Y, 0);
    LFS(1, R(6) + 128);
    gm_set_u8(R(3) + 609, (uint8_t)R(0));
    gm_set_u8(R(3) + 611, (uint8_t)R(0));
    gm_set_u8(R(3) + 610, (uint8_t)R(0));
    gm_set_u8(R(3) + 616, (uint8_t)R(0));
    gm_set_u8(R(3) + 617, (uint8_t)R(0));
    gm_set_u8(R(3) + 614, (uint8_t)R(0));
    gm_set_u8(R(3) + 615, (uint8_t)R(0));
    gm_set_u32(R(3) + 576, R(0));
    gm_set_u32(R(3) + 580, R(0));
    R(3) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C6DB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + W2P_STATE);
    R(3) = R(31) + W2P_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = W2P_SID_INITIALSETUP;
    ctx->ctr = R(12);
    { ctx->lr = 0x808C6DD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808C6DF0: da2DPlayer_c::finalizeState_EndSetup (its StateID's, sinit) */
static void w2p_finalizeState_EndSetup(GM_CTX) {
    return;
}

/* 0x808C6E00: not read further (by use): no calls; fields + 296 */
static void w2p_c6e00(GM_CTX) {
    gm_set_u32(R(3) + 568, R(4));
    R(3) = gm_u32(R(3) + 296);
    R(3) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C6E20: probably an effect created; calls createPlayerEffect__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 4, + 172, + 176, + 180, + 220, + 224, + 228, + 568 (by use) */
static void w2p_effect_6e20(GM_CTX) {
    I2_FN(0x808C6E20u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 568);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    int skip_17 = 0;
    int skip_18 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 0) == 0) {
            skip_17 = 1;
        }
        if (!skip_17) skip_18 = 1;
    }
    int skip_19 = 0;
    if (!skip_18) {
        if (!skip_17) {
            R(0) = 0;
            skip_19 = 1;
        }
        if (!skip_19) {
            R(0) = 1;
            skip_19 = 1;
        }
    }
    if (!skip_19) {
        R(0) = 2;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(3) + 228);
    R(5) = W2P_RO_C180;
    LFS(1, R(3) + 224);
    LFS(3, R(5) + R(0));
    R(4) = W2P_DATA_12AC;
    LFS(0, R(3) + 220);
    R(6) = sp + 8;
    FS(2, F(2) * F(3));
    R(8) = sp + 20;
    FS(1, F(1) * F(3));
    R(5) = 0;
    FS(0, F(0) * F(3));
    STFS(sp + 28, 2);
    STFS(sp + 20, 0);
    R(7) = 0;
    STFS(sp + 24, 1);
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    LFS(0, R(3) + 604);
    FS(0, F(1) + F(0));
    STFS(sp + 12, 0);
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(0) & 0xFu;
    BL(0x808C6ED4u, hle_createPlayerEffect__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x808C6EF0: probably an effect created; calls getJointPos__12dPyMdlBase_cFP7mVec3_ci, createPlayerEffect__3dEfFiPQ23dEf14followEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 4, + 172, + 180, + 220, + 224, + 228, + 296, + 568 (by use) */
static void w2p_effect_6ef0(GM_CTX) {
    I2_FN(0x808C6EF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, W2P_RO_C0A0);
    NV_R(28, R(4));
    R(0) = gm_u32(R(3) + 568);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    int skip_21 = 0;
    int skip_22 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 0) == 0) {
            skip_21 = 1;
        }
        if (!skip_21) skip_22 = 1;
    }
    int skip_23 = 0;
    if (!skip_22) {
        if (!skip_21) {
            NV_R(29, 0);
            skip_23 = 1;
        }
        if (!skip_23) {
            NV_R(29, 1);
            skip_23 = 1;
        }
    }
    if (!skip_23) {
        NV_R(29, 2);
    }
    R(3) = gm_u32(R(3) + 296);
    R(4) = sp + 44;
    R(5) = 11;
    R(3) = gm_u32(R(3) + 4);
    BL(0x808C6F5Cu, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    R(3) = gm_u32(R(31) + 296);
    R(4) = sp + 32;
    R(5) = 14;
    R(3) = gm_u32(R(3) + 4);
    BL(0x808C6F70u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    LFS(2, sp + 48);
    R(4) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    LFS(0, sp + 36);
    R(3) = R(30) + 236;
    LFS(1, R(30) + 140);
    FS(2, F(2) + F(0));
    LFS(0, R(3) + R(4));
    LFS(4, R(31) + AC_POS_Z);
    LFS(3, R(31) + AC_POS_X);
    FS(1, F(2) * F(1));
    STFS(sp + 20, 3);
    STFS(sp + 28, 4);
    FS(0, F(1) + F(0));
    STFS(sp + 24, 0);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    int skip_20 = 0;
    if (!CR_BIT(ctx, 0)) {
        if (CMPS(R(0), 3) <= 0) {
            R(3) = R(30) + 260;
            LFS(3, R(3) + R(4));
            skip_20 = 1;
        }
    }
    if (!skip_20) {
        R(3) = R(30) + 248;
        LFS(3, R(3) + R(4));
    }
    LFS(0, R(31) + AC_SCALE_Z);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 1);
    LFS(1, R(31) + AC_SCALE_Y);
    LFS(2, R(31) + AC_SCALE_X);
    FS(0, F(0) * F(3));
    FS(1, F(1) * F(3));
    FS(2, F(2) * F(3));
    STFS(sp + 16, 0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 568);
        R(4) = 0;
        if (CMPS(R(0), 5) == 0) {
            R(4) = 1;
        }
        R(3) = gm_u32(R(31) + FB_PARAM);
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = R(31) + 620;
        R(5) = W2P_DATA_12E8;
        R(3) = R(3) & 0xFu;
        R(5) = gm_u32(R(5) + R(0));
        R(7) = sp + 20;
        R(9) = sp + 8;
        R(6) = 0;
        R(8) = 0;
        BL(0x808C7044u, hle_createPlayerEffect__3dEfFiPQ23dEf14followEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(0) = 1;
        gm_set_u32(R(31) + 896, R(0));
        return;
    }
    R(0) = gm_u32(R(31) + 896);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 620);
        R(3) = R(31) + 620;
        R(4) = sp + 20;
        R(6) = sp + 8;
        R(12) = gm_u32(R(12) + 176);
        R(5) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x808C707Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 896, R(0));
        }
    }
}

/* 0x808C70B0: not read further (by use): no calls; fields + 896 */
static void w2p_c70b0(GM_CTX) {
    R(0) = gm_u32(R(3) + 896);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u32(R(3) + 896, R(0));
    { uint32_t ea_ = R(3) + 620; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C70D4: (empty; no StateID or vtable here refers to it) (by use) */
static void w2p_noop_c70d4(GM_CTX) {
    return;
}

/* 0x808C70E0: da2DPlayer_c::GetActorType (vtable 0x809812F0 + 0x58) */
static void w2p_GetActorType(GM_CTX) {
    R(3) = 7;
}

/* 0x808C70F0: a tail call to holdSound__11SndObjctPlyFUlUl (no StateID or vtable here refers to it) (by use) */
static void w2p_thunk_c70f0(GM_CTX) {
    holdSound__11SndObjctPlyFUlUl_8019A0A0(ctx, base); return;
}

/* 0x808C7100: probably a sound at a position (startSound / holdSound); calls holdSound__11SndObjctPlyFUlsUl (by use) */
static void w2p_playSound_7100(GM_CTX) {
    R(5) = (int16_t)R(5);
    holdSound__11SndObjctPlyFUlsUl_8019A310(ctx, base); return;
}

/* 0x808C7110: a tail call to startSound__11SndObjctPlyFUlUl (no StateID or vtable here refers to it) (by use) */
static void w2p_thunk_c7110(GM_CTX) {
    startSound__11SndObjctPlyFUlUl_80199FB0(ctx, base); return;
}

/* 0x808C7120: probably a sound at a position (startSound / holdSound); calls startSound__11SndObjctPlyFUlsUl (by use) */
static void w2p_playSound_7120(GM_CTX) {
    R(5) = (int16_t)R(5);
    startSound__11SndObjctPlyFUlsUl_8019A1F0(ctx, base); return;
}

/* 0x808C7130: da2DPlayer_c::yoganSplashEffect (vtable 0x809812F0 + 0xCC) */
static void w2p_yoganSplashEffect(GM_CTX) {
    I2_FN(0x808C7130u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C7160u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + FB_PARAM;
    } else {
        R(3) = 0;
    }
}

/* 0x808C7190: da2DPlayer_c::poisonSplashEffect (vtable 0x809812F0 + 0xD0) */
static void w2p_poisonSplashEffect(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x808C71A0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void w2p_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C71C0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void w2p_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C71E0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void w2p_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C7200: da2DPlayer_c::reviveCc (vtable 0x809812F0 + 0x9C) */
static void w2p_reviveCc(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C7210: da2DPlayer_c::calcSpitOutPos (vtable 0x809812F0 + 0xA4) */
static void w2p_calcSpitOutPos(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C7220: da2DPlayer_c::calcEatInScale (vtable 0x809812F0 + 0xAC) */
static void w2p_calcEatInScale(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C7230: da2DPlayer_c::allEnemyDeathEffSet (vtable 0x809812F0 + 0xB0) */
static void w2p_allEnemyDeathEffSet(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C7240: da2DPlayer_c::vfb4 (vtable 0x809812F0 + 0xB4) */
static void w2p_vfb4(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C7250: da2DPlayer_c::cancelFunsuiActUpper (vtable 0x809812F0 + 0xBC) */
static void w2p_cancelFunsuiActUpper(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C72F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void w2p_sinit(GM_CTX) {
    I2_FN(0x808C72F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 432;
    NV_R(29, W2P_BSS_01D8);
    R(0) = gm_u8(R(29) + 777);
    NV_R(28, W2P_DATA_1250);
    R(8) = W2P_RO_C0A0;
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(30, R(8) + 0);
        R(7) = R(28) + 0;
        LFS(31, R(8) + 4);
        R(6) = 12288;
        LFS(13, R(8) + 8);
        R(5) = 32767;
        LFS(12, R(8) + 12);
        R(4) = 1000;
        LFS(11, R(8) + 16);
        R(3) = 8192;
        LFS(10, R(8) + 20);
        R(0) = 1;
        LFS(9, R(8) + 24);
        LFS(8, R(8) + 28);
        LFS(7, R(8) + 32);
        LFS(6, R(8) + 36);
        LFS(5, R(8) + 40);
        LFS(4, R(8) + 44);
        LFS(3, R(8) + 48);
        LFS(2, R(8) + 52);
        LFS(1, R(8) + 56);
        LFS(0, R(8) + 60);
        STFS(R(28) + 0, 30);
        STFS(R(7) + 4, 31);
        STFS(R(7) + 8, 13);
        STFS(R(7) + 12, 12);
        STFS(R(7) + 16, 11);
        STFS(R(7) + 20, 10);
        STFS(R(7) + 24, 9);
        STFS(R(7) + 32, 8);
        STFS(R(7) + 36, 7);
        STFS(R(7) + 40, 6);
        STFS(R(7) + 44, 5);
        STFS(R(7) + 48, 4);
        STFS(R(7) + 52, 3);
        STFS(R(7) + 56, 2);
        STFS(R(7) + 60, 1);
        STFS(R(7) + 64, 0);
        st16(base, (R(7) + 68), R(6));
        st16(base, (R(7) + 70), R(5));
        st16(base, (R(7) + 72), R(4));
        st16(base, (R(7) + 74), R(3));
        gm_set_u8(R(29) + 777, (uint8_t)R(0));
    }
    R(3) = R(28) + 904;
    R(6) = R(28) + 916;
    R(5) = R(28) + 928;
    NV_R(27, gm_u32(R(28) + 904));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1300;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 16;
    R(10) = gm_u32(R(28) + 916);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 928);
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
    BL(0x808C7444u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 392));
    NV_R(30, W2P_DATA_18F0);
    R(12) = gm_u32(sp + 396);
    NV_R(31, 0x808C0000u);
    R(11) = gm_u32(sp + 400);
    R(4) = R(31) + 31792;
    R(10) = gm_u32(sp + 380);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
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
    BL(0x808C74ACu, __register_global_object_8076D820);
    R(3) = R(28) + 940;
    R(6) = R(28) + 952;
    R(5) = R(28) + 964;
    NV_R(27, gm_u32(R(28) + 940));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1336;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 952);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 964);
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
    BL(0x808C750Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) + 31792;
    R(11) = gm_u32(sp + 364);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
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
    BL(0x808C7568u, __register_global_object_8076D820);
    R(3) = R(28) + 976;
    R(6) = R(28) + 988;
    R(5) = R(28) + 1000;
    NV_R(27, gm_u32(R(28) + 976));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1372;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 988);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1000);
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
    BL(0x808C75C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 31792;
    R(11) = gm_u32(sp + 328);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x808C7624u, __register_global_object_8076D820);
    R(3) = R(28) + 1012;
    R(6) = R(28) + 1024;
    R(5) = R(28) + 1036;
    NV_R(27, gm_u32(R(28) + 1012));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1408;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 1024);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1036);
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
    BL(0x808C7684u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 31792;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x808C76E0u, __register_global_object_8076D820);
    R(3) = R(28) + 1048;
    R(6) = R(28) + 1060;
    R(5) = R(28) + 1072;
    NV_R(27, gm_u32(R(28) + 1048));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1448;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 1060);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1072);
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
    BL(0x808C7740u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 31792;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x808C779Cu, __register_global_object_8076D820);
    R(3) = R(28) + 1084;
    R(6) = R(28) + 1096;
    R(5) = R(28) + 1108;
    NV_R(27, gm_u32(R(28) + 1084));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1484;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 1096);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1108);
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
    BL(0x808C77FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 31792;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x808C7858u, __register_global_object_8076D820);
    R(3) = R(28) + 1120;
    R(6) = R(28) + 1132;
    R(5) = R(28) + 1144;
    NV_R(27, gm_u32(R(28) + 1120));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1516;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 1132);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1144);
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
    BL(0x808C78B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 31792;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x808C7914u, __register_global_object_8076D820);
    R(3) = R(28) + 1156;
    R(6) = R(28) + 1168;
    R(5) = R(28) + 1180;
    NV_R(27, gm_u32(R(28) + 1156));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1560;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 1168);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1180);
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
    BL(0x808C7974u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 31792;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 448;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x808C79D0u, __register_global_object_8076D820);
    R(3) = R(28) + 1192;
    R(6) = R(28) + 1204;
    R(5) = R(28) + 1216;
    NV_R(27, gm_u32(R(28) + 1192));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1600;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 528;
    R(10) = gm_u32(R(28) + 1204);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1216);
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
    BL(0x808C7A30u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 528;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 31792;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 512;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x808C7A8Cu, __register_global_object_8076D820);
    R(3) = R(28) + 1228;
    R(6) = R(28) + 1240;
    R(5) = R(28) + 1252;
    NV_R(27, gm_u32(R(28) + 1228));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1632;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 592;
    R(10) = gm_u32(R(28) + 1240);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1252);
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
    BL(0x808C7AECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 592;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 31792;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 576;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 592, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808C7B48u, __register_global_object_8076D820);
    R(3) = R(28) + 1264;
    R(6) = R(28) + 1276;
    R(5) = R(28) + 1288;
    NV_R(27, gm_u32(R(28) + 1264));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1664;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 656;
    R(10) = gm_u32(R(28) + 1276);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1288);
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
    BL(0x808C7BA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 656;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 31792;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 640;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 656, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808C7C04u, __register_global_object_8076D820);
    R(11) = sp + 432;
}

/* 0x808C7D20: the profile's build (WM_ANCHOR): new daWmAnchor_c, its constructor inlined (the vtable 0x809819A0) */
static void wma_build(GM_CTX) {
    I2_FN(0x808C7D20u);
    R(3) = 500;
    BL(0x808C7D34u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808C7D40u, hle_fn_2_15A5A0);
    }
}

/* 0x808C7D50: daWmAnchor_c::daWmAnchor_c (by use: the build's constructor, the vtable 0x809819A0) */
static void wma_ctor(GM_CTX) {
    I2_FN(0x808C7D50u);
    NV_R(31, R(3));
    BL(0x808C7D68u, hle_fn_800F5FD0);
    R(0) = -1;
    R(4) = WMA_VTABLE;
    gm_set_u32(R(31) + 388, R(0));
    R(3) = R(31) + 392;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x808C7D84u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 420, R(0));
    R(3) = R(31) + 424;
    BL(0x808C7D94u, hle_fn_8016A2F0);
    R(3) = R(31) + 436;
    R(6) = 56;
    R(4) = D_8085D6F0;
    R(5) = D_807B8900;
    R(7) = 1;
    BL(0x808C7DB4u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808C7DD0: daWmAnchor_c::dtor (vtable 0x809819A0 + 0x48) */
static void wma_dtor(GM_CTX) {
    I2_FN(0x808C7DD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 56;
    R(4) = D_807B8900;
    R(6) = 1;
    R(3) = R(3) + 436;
    BL(0x808C7E0Cu, __destroy_arr_802DCA98);
    R(3) = R(30) + 424;
    R(4) = -1;
    BL(0x808C7E18u, hle_fn_8016A340);
    R(3) = R(30) + 392;
    R(4) = -1;
    BL(0x808C7E24u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = -1;
            BL(0x808C7E3Cu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = -1;
            BL(0x808C7E48u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808C7E54u, hle_fn_800F2770);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808C7E64u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808C7E80: daWmAnchor_c::create (vtable 0x809819A0 + 0x8) */
static void wma_create(GM_CTX) {
    I2_FN(0x808C7E80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808C7E98u, hle_fn_2_15A880);
    R(4) = 0x80940000u;
    LFS(3, R(31) + AC_POS_X);
    LFS(2, R(31) + AC_POS_Y);
    R(3) = R(31);
    LFS(1, R(31) + AC_POS_Z);
    LFS(0, F_100);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808C7EC4u, hle_fn_2_15A930);
    R(3) = R(31);
    BL(0x808C7ECCu, hle_fn_2_15A9E0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C7EF0: daWmAnchor_c::execute (vtable 0x809819A0 + 0x20) */
static void wma_execute(GM_CTX) {
    I2_FN(0x808C7EF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(CSSEQMNG_P));
    R(3) = R(31);
    BL(0x808C7F18u, hle_FUN_80915600__11dCsSeqMng_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808C7F28u, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C7F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u32(R(30) + 496);
        R(4) = WMA_RO_C204;
        R(3) = R(30);
        R(0) = ((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x808C7F64u, __ptmf_scall_802DCBFC);
    }
    R(4) = 0x80430000u;
    R(3) = 0x80980000u;
    NV_R(31, gm_u32(AWMMAP_P));
    R(5) = 0;
    R(4) = gm_u32(WMA_DATA_1938);
    R(3) = R(31);
    BL(0x808C7F84u, hle_fn_80100530);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 8);
        R(3) = R(31);
        if (CMPS(R(4), 0) != 0) {
            R(4) = R(0) + R(4);
        } else {
            R(4) = 0;
        }
        R(5) = R(30) + AC_POS_X;
        BL(0x808C7FB4u, hle_fn_801006E0);
    }
    R(12) = gm_u32(R(30) + 424);
    R(3) = R(30) + 424;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C7FC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808C7FD0u, hle_fn_2_15A930);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808C7FF0: daWmAnchor_c::draw (vtable 0x809819A0 + 0x2C) */
static void wma_draw(GM_CTX) {
    I2_FN(0x808C7FF0u);
    { uint32_t ea_ = R(3) + 424; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C800Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808C8020: daWmAnchor_c::doDelete (vtable 0x809819A0 + 0x14) */
static void wma_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808C8030: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, fn_800F2A20, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void wma_createModel_8030(GM_CTX) {
    I2_FN(0x808C8030u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 392;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808C8064u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = WMA_DATA_1980;
    R(4) = R(31) + 6544;
    R(3) = R(3) + 4;
    BL(0x808C8084u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 420, R(3));
    R(3) = R(30) + 420;
    R(4) = R(31) + 6544;
    BL(0x808C8094u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 424;
    R(4) = sp + 8;
    R(5) = R(30) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808C80B4u, hle_fn_8016A3A0);
    R(3) = R(30) + 424;
    BL(0x808C80BCu, hle_fn_800F2A20);
    R(3) = R(30) + 392;
    BL(0x808C80C4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808C80E0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationYXZ__4mMtxFPsPsPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void wma_calcModel_80e0(GM_CTX) {
    I2_FN(0x808C80E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x808C812Cu, PSMTXTrans_801C0BD0);
    R(6) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    R(7) = ld16(base, sp + 22);
    R(4) = sp + 8;
    R(0) = ld16(base, sp + 20);
    R(5) = sp + 12;
    st16(base, sp + 16, R(6));
    R(6) = sp + 16;
    st16(base, sp + 12, R(7));
    st16(base, sp + 8, R(0));
    BL(0x808C8158u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 424;
    R(4) = R(31) + 124;
    BL(0x808C8164u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 424;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808C8170u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 424;
    R(4) = 0;
    BL(0x808C817Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808C8190: not read further (by use): calls fn_80100530, fn_801006E0, fn_800F17B0, wma_c8270 */
static void wma_c8190(GM_CTX) {
    I2_FN(0x808C8190u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(4) = 0x80980000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(AWMMAP_P));
    R(5) = 0;
    R(4) = gm_u32(R(4) + 6456);
    R(3) = R(31);
    BL(0x808C81C4u, hle_fn_80100530);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 8);
        R(3) = R(31);
        if (CMPS(R(4), 0) != 0) {
            R(4) = R(0) + R(4);
        } else {
            R(4) = 0;
        }
        R(5) = R(30) + AC_POS_X;
        BL(0x808C81F4u, hle_fn_801006E0);
    } else {
        R(3) = 0x80940000u;
        LFS(0, F_0_C210);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(R(30) + AC_POS_X, 0);
        STFS(R(30) + AC_POS_Y, 0);
        STFS(R(30) + AC_POS_Z, 0);
    }
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 24180);
    R(0) = gm_u32(R(3) + 13196);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 416;
    BL(0x808C8238u, fn_800F17B0);
    R(4) = 0x80940000u;
    R(3) = R(30);
    LFS(0, F_1_C214);
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x808C8254u, hle_fn_2_15AAC0);
}

/* 0x808C8270: not read further (by use): no calls */
static void wma_c8270(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 496, R(0));
}

/* 0x808C8280: (empty; no StateID or vtable here refers to it) (by use) */
static void wma_noop_c8280(GM_CTX) {
    return;
}

/* 0x808C8290: daWmAnchor_c::ActorDrawCullCheck (vtable 0x809819A0 + 0x60) */
static void wma_ActorDrawCullCheck(GM_CTX) {
    I2_FN(0x808C8290u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808C82B0u, hle_fn_800F60E0);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 313, (uint8_t)R(0));
        }
    }
}

/* 0x808C82E0: daWmAnchor_c::vf68 (vtable 0x809819A0 + 0x68) */
static void wma_vf68(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 313, (uint8_t)R(0));
}

/* 0x808C82F0: daWmAnchor_c::getPlrNo (vtable 0x809819A0 + 0x6C) */
static void wma_getPlrNo(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 313, (uint8_t)R(0));
}

/* 0x808C8300: daWmAnchor_c::block_hit_init (vtable 0x809819A0 + 0x64) */
static void wma_block_hit_init(GM_CTX) {
    R(3) = gm_u8(R(3) + 313);
}

/* 0x808C8310: daWmAnchor_c::isSpinLiftUpEnable (vtable 0x809819A0 + 0x74) */
static void wma_isSpinLiftUpEnable(GM_CTX) {
    R(3) = 0;
}

/* 0x808C8320: daWmAnchor_c::getLookatPos (vtable 0x809819A0 + 0x70) */
static void wma_getLookatPos(GM_CTX) {
    return;
}

/* 0x808C8330: daWmAnchor_c::GetActorType (vtable 0x809819A0 + 0x58) */
static void wma_GetActorType(GM_CTX) {
    R(3) = 2;
}

/* 0x808C8340: not read further (by use): no calls */
static void wma_c8340(GM_CTX) {
    R(3) = 1;
}

/* 0x808C8350: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wma_sinit(GM_CTX) {
    I2_FN(0x808C8350u);
    gptr sp = gm_frame_sp;
    R(5) = WMA_RO_C200;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 24);
    R(6) = WMA_DATA_194C;
    LFS(1, R(5) + 28);
    LFS(0, R(5) + 32);
    R(0) = gm_u32(OBJ_INIT_12);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_WMA_C83E0;
    R(5) = WMA_BSS_04E8;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808C83B4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(OBJ_INIT_G);
    gm_set_u32(WMA_BSS_04F4, R(0));
}

/* 0x808C83E0: not read further (by use): calls __destroy_arr */
static void wma_c83e0(GM_CTX) {
    R(3) = WMA_DATA_194C;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o18_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj18) */
GM_HLE_INT (fn_2_14E000, A(0), WT_SIZE) { wt_build(GM_PASS); }
GM_HLE_INT (fn_2_14E060, A(0), WT_SIZE) { wt_create(GM_PASS); }
GM_HLE_INT (fn_2_14E0F0, A(0), WT_SIZE) { wt_execute(GM_PASS); }
GM_HLE_INT (fn_2_14E130, A(0), WT_SIZE) { wt_draw(GM_PASS); }
GM_HLE_VOID(fn_2_14E140, A(0), WT_SIZE) { wt_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_14E150, A(0), WT_SIZE) { wt_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_14E160, A(0), WT_SIZE) { wt_bb910(GM_PASS); }
GM_HLE_VOID(fn_2_14E1D0, A(0), WT_SIZE) { wt_bb980(GM_PASS); }
GM_HLE_INT (fn_2_14E200, A(0), WT_SIZE) { wt_bb9b0(GM_PASS); }
GM_HLE_VOID(fn_2_14E260, A(0), WT_SIZE) { wt_bba10(GM_PASS); }
GM_HLE_VOID(fn_2_14E2D0, A(0), WT_SIZE) { wt_bba80(GM_PASS); }
GM_HLE_INT (fn_2_14E340, A(0), WT_SIZE) { wt_bbaf0(GM_PASS); }
GM_HLE_VOID(fn_2_14E390, A(0), WT_SIZE) { wt_bbb40(GM_PASS); }
GM_HLE_VOID(fn_2_14E400, A(0), WT_SIZE) { wt_bbbb0(GM_PASS); }
GM_HLE_INT (fn_2_14E470, A(0), WT_SIZE) { wt_dtor(GM_PASS); }
GM_HLE_INT (fn_2_14E4D0, A(0), WW_SIZE) { ww_build(GM_PASS); }
GM_HLE_INT (fn_2_14E540, A(0), WW_SIZE) { ww_create(GM_PASS); }
GM_HLE_INT (fn_2_14E5F0, A(0), WW_SIZE) { ww_execute(GM_PASS); }
GM_HLE_INT (fn_2_14E650, A(0), WW_SIZE) { ww_draw(GM_PASS); }
GM_HLE_INT (fn_2_14E680, A(0), WW_SIZE) { ww_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_14E6B0, A(0), WW_SIZE) { ww_calcModel_be60(GM_PASS); }
GM_HLE_VOID(fn_2_14E7B0, A(0), WW_SIZE) { ww_createModel_bf60(GM_PASS); }
GM_HLE_VOID(fn_2_14E860, A(0), WW_SIZE) { ww_bc010(GM_PASS); }
GM_HLE_VOID(fn_2_14E8D0, A(0), WW_SIZE) { ww_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_14E8E0, A(0), WW_SIZE) { ww_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_14E8F0, A(0), WW_SIZE) { ww_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_14E950, A(0), WW_SIZE) { ww_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_14E9D0, A(0), WW_SIZE) { ww_sinit(GM_PASS); }
GM_HLE_INT (fn_2_14EC90, A(0), WM_SIZE) { wm_build(GM_PASS); }
GM_HLE_INT (fn_2_14ECE0, A(0), WM_SIZE) { wm_create(GM_PASS); }
GM_HLE_INT (fn_2_14ED10, A(0), WM_SIZE) { wm_execute(GM_PASS); }
GM_HLE_INT (fn_2_14ED20, A(0), WM_SIZE) { wm_draw(GM_PASS); }
GM_HLE_VOID(fn_2_14ED30, A(0), WM_SIZE) { wm_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_14ED40, A(0), WM_SIZE) { wm_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_14ED50, A(0), WM_SIZE) { wm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_14EDB0, A(0), WC_SIZE) { wc_build(GM_PASS); }
GM_HLE_INT (fn_2_14EE90, A(0), WC_SIZE) { wc_stateIfFB50_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_14EED0, A(0), WC_SIZE) { wc_bc680(GM_PASS); }
GM_HLE_VOID(fn_2_14EFB0, A(0), WC_SIZE) { wc_bc760(GM_PASS); }
GM_HLE_VOID(fn_2_14F080, A(0), WC_SIZE) { wc_createModel_c830(GM_PASS); }
GM_HLE_VOID(fn_2_14F240, A(0), WC_SIZE) { wc_calcModel_c9f0(GM_PASS); }
GM_HLE_VOID(fn_2_14F2A0, A(0), WC_SIZE) { wc_bca50(GM_PASS); }
GM_HLE_INT (fn_2_14F2F0, A(0), WC_SIZE) { wc_bcaa0(GM_PASS); }
GM_HLE_VOID(fn_2_14F430, A(0), WC_SIZE) { wc_bcbe0(GM_PASS); }
GM_HLE_INT (fn_2_14F460, A(0), WC_SIZE) { wc_bcc10(GM_PASS); }
GM_HLE_VOID(fn_2_14F4E0, A(0), WC_SIZE) { wc_effect_cc90(GM_PASS); }
GM_HLE_INT (fn_2_14F670, A(0), WC_SIZE) { wc_create(GM_PASS); }
GM_HLE_INT (fn_2_14F840, A(0), WC_SIZE) { wc_execute(GM_PASS); }
GM_HLE_INT (fn_2_14F8B0, A(0), WC_SIZE) { wc_draw(GM_PASS); }
GM_HLE_INT (fn_2_14F900, A(0), WC_SIZE) { wc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_14F940, A(0), WC_SIZE) { wc_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_14F950, A(0), WC_SIZE) { wc_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_14F960, A(0), WC_SIZE) { wc_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_14FA00, A(0), WC_SIZE) { wc_initializeState_CanstWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FA10, A(0), WC_SIZE) { wc_finalizeState_CanstWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FA20, A(0), WC_SIZE) { wc_executeState_CanstWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FA4C, A(0), WC_SIZE) { wc_noop_bd1fc(GM_PASS); }
GM_HLE_VOID(fn_2_14FA50, A(0), WC_SIZE) { wc_initializeState_CannonUp(GM_PASS); }
GM_HLE_VOID(fn_2_14FAA0, A(0), WC_SIZE) { wc_finalizeState_CannonUp(GM_PASS); }
GM_HLE_VOID(fn_2_14FAB0, A(0), WC_SIZE) { wc_executeState_CannonUp(GM_PASS); }
GM_HLE_VOID(fn_2_14FAF4, A(0), WC_SIZE) { wc_noop_bd2a4(GM_PASS); }
GM_HLE_VOID(fn_2_14FB00, A(0), WC_SIZE) { wc_initializeState_BodyRollWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FB60, A(0), WC_SIZE) { wc_finalizeState_BodyRollWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FB70, A(0), WC_SIZE) { wc_executeState_BodyRollWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FBE0, A(0), WC_SIZE) { wc_initializeState_BodyRoll(GM_PASS); }
GM_HLE_VOID(fn_2_14FC30, A(0), WC_SIZE) { wc_finalizeState_BodyRoll(GM_PASS); }
GM_HLE_VOID(fn_2_14FC40, A(0), WC_SIZE) { wc_executeState_BodyRoll(GM_PASS); }
GM_HLE_VOID(fn_2_14FCD0, A(0), WC_SIZE) { wc_initializeState_GunUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FD30, A(0), WC_SIZE) { wc_finalizeState_GunUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FD40, A(0), WC_SIZE) { wc_executeState_GunUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FDB0, A(0), WC_SIZE) { wc_initializeState_GunUp(GM_PASS); }
GM_HLE_VOID(fn_2_14FE00, A(0), WC_SIZE) { wc_finalizeState_GunUp(GM_PASS); }
GM_HLE_VOID(fn_2_14FE10, A(0), WC_SIZE) { wc_executeState_GunUp(GM_PASS); }
GM_HLE_VOID(fn_2_14FE70, A(0), WC_SIZE) { wc_initializeState_ShootWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FED0, A(0), WC_SIZE) { wc_finalizeState_ShootWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FEE0, A(0), WC_SIZE) { wc_executeState_ShootWait(GM_PASS); }
GM_HLE_VOID(fn_2_14FF50, A(0), WC_SIZE) { wc_initializeState_Scroll(GM_PASS); }
GM_HLE_VOID(fn_2_14FF60, A(0), WC_SIZE) { wc_finalizeState_Scroll(GM_PASS); }
GM_HLE_VOID(fn_2_14FF70, A(0), WC_SIZE) { wc_executeState_Scroll(GM_PASS); }
GM_HLE_VOID(fn_2_150060, A(0), WC_SIZE) { wc_initializeState_Shoot(GM_PASS); }
GM_HLE_VOID(fn_2_1500E0, A(0), WC_SIZE) { wc_finalizeState_Shoot(GM_PASS); }
GM_HLE_VOID(fn_2_1500F0, A(0), WC_SIZE) { wc_executeState_Shoot(GM_PASS); }
GM_HLE_INT (fn_2_150100, A(0), WC_SIZE) { wc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1501B0, A(0), WC_SIZE) { wc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_150AD0, A(0), WBC_SIZE) { wbc_build(GM_PASS); }
GM_HLE_INT (fn_2_150B40, A(0), WBC_SIZE) { wbc_create(GM_PASS); }
GM_HLE_INT (fn_2_150C00, A(0), WBC_SIZE) { wbc_execute(GM_PASS); }
GM_HLE_INT (fn_2_150C60, A(0), WBC_SIZE) { wbc_draw(GM_PASS); }
GM_HLE_INT (fn_2_150C70, A(0), WBC_SIZE) { wbc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_150C80, A(0), WBC_SIZE) { wbc_noop_be430(GM_PASS); }
GM_HLE_VOID(fn_2_150C90, A(0), WBC_SIZE) { wbc_be440(GM_PASS); }
GM_HLE_VOID(fn_2_150CF0, A(0), WBC_SIZE) { wbc_be4a0(GM_PASS); }
GM_HLE_INT (fn_2_150D00, A(0), WBC_SIZE) { wbc_be4b0(GM_PASS); }
GM_HLE_VOID(fn_2_150D60, A(0), WBC_SIZE) { wbc_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_150D70, A(0), WBC_SIZE) { wbc_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_150D80, A(0), WBC_SIZE) { wbc_executeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_150DE0, A(0), WBC_SIZE) { wbc_initializeState_ParentMove(GM_PASS); }
GM_HLE_VOID(fn_2_150DF0, A(0), WBC_SIZE) { wbc_finalizeState_ParentMove(GM_PASS); }
GM_HLE_VOID(fn_2_150E00, A(0), WBC_SIZE) { wbc_executeState_ParentMove(GM_PASS); }
GM_HLE_VOID(fn_2_150E60, A(0), WBC_SIZE) { wbc_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_150E70, A(0), WBC_SIZE) { wbc_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_150E80, A(0), WBC_SIZE) { wbc_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_150EB8, A(0), WBC_SIZE) { wbc_noop_be668(GM_PASS); }
GM_HLE_INT (fn_2_150EC0, A(0), WBC_SIZE) { wbc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_150F40, A(0), WBC_SIZE) { wbc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_151340, A(0), WBP_SIZE) { wbp_build(GM_PASS); }
GM_HLE_INT (fn_2_151390, A(0), WBP_SIZE) { wbp_create(GM_PASS); }
GM_HLE_INT (fn_2_1513F0, A(0), WBP_SIZE) { wbp_execute(GM_PASS); }
GM_HLE_INT (fn_2_151420, A(0), WBP_SIZE) { wbp_draw(GM_PASS); }
GM_HLE_INT (fn_2_151430, A(0), WBP_SIZE) { wbp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_151440, A(0), WBP_SIZE) { wbp_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_151450, A(0), WBP_SIZE) { wbp_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_151460, A(0), WBP_SIZE) { wbp_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_1514B0, A(0), WBP_SIZE) { wbp_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_151510, A(0), WBP_SIZE) { wbp_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1517A0, A(0), WL_SIZE) { wl_build(GM_PASS); }
GM_HLE_INT (fn_2_151840, A(0), WL_SIZE) { wl_create(GM_PASS); }
GM_HLE_INT (fn_2_151980, A(0), WL_SIZE) { wl_execute(GM_PASS); }
GM_HLE_INT (fn_2_151A00, A(0), WL_SIZE) { wl_draw(GM_PASS); }
GM_HLE_INT (fn_2_151A30, A(0), WL_SIZE) { wl_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_151A60, A(0), WL_SIZE) { wl_initializeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_151AA0, A(0), WL_SIZE) { wl_finalizeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_151AB0, A(0), WL_SIZE) { wl_executeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_151B30, A(0), WL_SIZE) { wl_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_151B60, A(0), WL_SIZE) { wl_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_151B70, A(0), WL_SIZE) { wl_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_151BF0, A(0), WL_SIZE) { wl_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_151CA0, A(0), WL_SIZE) { wl_sinit(GM_PASS); }
GM_HLE_INT (fn_2_151FE0, A(0), WA_SIZE) { wa_build(GM_PASS); }
GM_HLE_INT (fn_2_152080, A(0), WA_SIZE) { wa_build_regular(GM_PASS); }
GM_HLE_INT (fn_2_152120, A(0), WA_SIZE) { wa_create(GM_PASS); }
GM_HLE_INT (fn_2_152370, A(0), WA_SIZE) { wa_execute(GM_PASS); }
GM_HLE_INT (fn_2_152450, A(0), WA_SIZE) { wa_draw(GM_PASS); }
GM_HLE_INT (fn_2_152480, A(0), WA_SIZE) { wa_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1524C0, A(0), WA_SIZE) { wa_createModel_fc70(GM_PASS); }
GM_HLE_VOID(fn_2_152610, A(0), WA_SIZE) { wa_calcModel_fdc0(GM_PASS); }
GM_HLE_VOID(fn_2_152890, A(0), WA_SIZE) { wa_c0040(GM_PASS); }
GM_HLE_VOID(fn_2_1529A0, A(0), WA_SIZE) { wa_c0150(GM_PASS); }
GM_HLE_VOID(fn_2_152A70, A(0), WA_SIZE) { wa_c0220(GM_PASS); }
GM_HLE_VOID(fn_2_152B10, A(0), WA_SIZE) { wa_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_152B30, A(0), WA_SIZE) { wa_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_152B40, A(0), WA_SIZE) { wa_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_152B50, A(0), WA_SIZE) { wa_initializeState_Udmove(GM_PASS); }
GM_HLE_VOID(fn_2_152B70, A(0), WA_SIZE) { wa_finalizeState_Udmove(GM_PASS); }
GM_HLE_VOID(fn_2_152B80, A(0), WA_SIZE) { wa_executeState_Udmove(GM_PASS); }
GM_HLE_VOID(fn_2_152BC0, A(0), WA_SIZE) { wa_initializeState_Lrmove(GM_PASS); }
GM_HLE_VOID(fn_2_152BE0, A(0), WA_SIZE) { wa_finalizeState_Lrmove(GM_PASS); }
GM_HLE_VOID(fn_2_152BF0, A(0), WA_SIZE) { wa_executeState_Lrmove(GM_PASS); }
GM_HLE_INT (fn_2_152C30, A(0), WA_SIZE) { wa_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_152CB0, A(0), WA_SIZE) { wa_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1530B0, A(0), WXM_SIZE) { wxm_build(GM_PASS); }
GM_HLE_VOID(fn_2_153260, A(0), WXM_SIZE) { wxm_create(GM_PASS); }
GM_HLE_INT (fn_2_153560, A(0), WXM_SIZE) { wxm_execute(GM_PASS); }
GM_HLE_INT (fn_2_153620, A(0), WXM_SIZE) { wxm_draw(GM_PASS); }
GM_HLE_INT (fn_2_153660, A(0), WXM_SIZE) { wxm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1536B0, A(0), WXM_SIZE) { wxm_c0e60(GM_PASS); }
GM_HLE_VOID(fn_2_1537A0, A(0), WXM_SIZE) { wxm_initializeState_SwitchWait(GM_PASS); }
GM_HLE_VOID(fn_2_1537B0, A(0), WXM_SIZE) { wxm_finalizeState_SwitchWait(GM_PASS); }
GM_HLE_VOID(fn_2_1537C0, A(0), WXM_SIZE) { wxm_executeState_SwitchWait(GM_PASS); }
GM_HLE_VOID(fn_2_153890, A(0), WXM_SIZE) { wxm_initializeState_SwitchMove(GM_PASS); }
GM_HLE_VOID(fn_2_1538B0, A(0), WXM_SIZE) { wxm_finalizeState_SwitchMove(GM_PASS); }
GM_HLE_VOID(fn_2_1538C0, A(0), WXM_SIZE) { wxm_executeState_SwitchMove(GM_PASS); }
GM_HLE_VOID(fn_2_1539E0, A(0), WXM_SIZE) { wxm_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_1539F0, A(0), WXM_SIZE) { wxm_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_153A00, A(0), WXM_SIZE) { wxm_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_153A60, A(0), WXM_SIZE) { wxm_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_153BC0, A(0), WXM_SIZE) { wxm_sinit(GM_PASS); }
GM_HLE_INT (fn_2_153FC0, A(0), WR_SIZE) { wr_build(GM_PASS); }
GM_HLE_INT (fn_2_154170, A(0), WR_SIZE) { wr_create(GM_PASS); }
GM_HLE_INT (fn_2_154250, A(0), WR_SIZE) { wr_execute(GM_PASS); }
GM_HLE_INT (fn_2_1542A0, A(0), WR_SIZE) { wr_draw(GM_PASS); }
GM_HLE_INT (fn_2_1542E0, A(0), WR_SIZE) { wr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_154310, A(0), WR_SIZE) { wr_c1ac0(GM_PASS); }
GM_HLE_VOID(fn_2_154450, A(0), WR_SIZE) { wr_c1c00(GM_PASS); }
GM_HLE_VOID(fn_2_154480, A(0), WR_SIZE) { wr_c1c30(GM_PASS); }
GM_HLE_VOID(fn_2_1544A0, A(0), WR_SIZE) { wr_c1c50(GM_PASS); }
GM_HLE_VOID(fn_2_154500, A(0), WR_SIZE) { wr_c1cb0(GM_PASS); }
GM_HLE_INT (fn_2_154550, A(0), WR_SIZE) { wr_c1d00(GM_PASS); }
GM_HLE_VOID(fn_2_154590, A(0), WR_SIZE) { wr_c1d40(GM_PASS); }
GM_HLE_INT (fn_2_1545A0, A(0), WR_SIZE) { wr_c1d50(GM_PASS); }
GM_HLE_VOID(fn_2_154600, A(0), WR_SIZE) { wr_initializeState_SearchNiceBoat(GM_PASS); }
GM_HLE_VOID(fn_2_154610, A(0), WR_SIZE) { wr_finalizeState_SearchNiceBoat(GM_PASS); }
GM_HLE_VOID(fn_2_154620, A(0), WR_SIZE) { wr_executeState_SearchNiceBoat(GM_PASS); }
GM_HLE_VOID(fn_2_154690, A(0), WR_SIZE) { wr_initializeState_RailMove(GM_PASS); }
GM_HLE_VOID(fn_2_1546A0, A(0), WR_SIZE) { wr_finalizeState_RailMove(GM_PASS); }
GM_HLE_VOID(fn_2_1546B0, A(0), WR_SIZE) { wr_executeState_RailMove(GM_PASS); }
GM_HLE_VOID(fn_2_154730, A(0), WR_SIZE) { wr_initializeState_RailEnd(GM_PASS); }
GM_HLE_VOID(fn_2_154740, A(0), WR_SIZE) { wr_finalizeState_RailEnd(GM_PASS); }
GM_HLE_VOID(fn_2_154750, A(0), WR_SIZE) { wr_executeState_RailEnd(GM_PASS); }
GM_HLE_INT (fn_2_1547B0, A(0), WR_SIZE) { wr_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_154910, A(0), WR_SIZE) { wr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_154D10, A(0), WI_SIZE) { wi_build(GM_PASS); }
GM_HLE_INT (fn_2_154D80, A(0), WI_SIZE) { wi_create(GM_PASS); }
GM_HLE_INT (fn_2_154E40, A(0), WI_SIZE) { wi_execute(GM_PASS); }
GM_HLE_INT (fn_2_154EA0, A(0), WI_SIZE) { wi_draw(GM_PASS); }
GM_HLE_INT (fn_2_154F90, A(0), WI_SIZE) { wi_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_154FC0, A(0), WI_SIZE) { wi_createModel_2770(GM_PASS); }
GM_HLE_VOID(fn_2_155070, A(0), WI_SIZE) { wi_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_155080, A(0), WI_SIZE) { wi_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_155090, A(0), WI_SIZE) { wi_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_1550F0, A(0), WI_SIZE) { wi_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_155170, A(0), WI_SIZE) { wi_sinit(GM_PASS); }
GM_HLE_INT (fn_2_155400, A(0), WF_SIZE) { wf_build(GM_PASS); }
GM_HLE_INT (fn_2_155470, A(0), WF_SIZE) { wf_create(GM_PASS); }
GM_HLE_INT (fn_2_155570, A(0), WF_SIZE) { wf_execute(GM_PASS); }
GM_HLE_INT (fn_2_1555C0, A(0), WF_SIZE) { wf_draw(GM_PASS); }
GM_HLE_INT (fn_2_1555F0, A(0), WF_SIZE) { wf_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_155620, A(0), WF_SIZE) { wf_calcModel_2dd0(GM_PASS); }
GM_HLE_VOID(fn_2_155700, A(0), WF_SIZE) { wf_createModel_2eb0(GM_PASS); }
GM_HLE_INT (fn_2_1557B0, A(0), WF_SIZE) { wf_dtor(GM_PASS); }
GM_HLE_INT (fn_2_155830, A(0), WIM_SIZE) { wim_build(GM_PASS); }
GM_HLE_INT (fn_2_1558A0, A(0), WIM_SIZE) { wim_create(GM_PASS); }
GM_HLE_VOID(fn_2_155B20, A(0), WIM_SIZE) { wim_execute(GM_PASS); }
GM_HLE_INT (fn_2_155BB0, A(0), WIM_SIZE) { wim_draw(GM_PASS); }
GM_HLE_INT (fn_2_155BE0, A(0), WIM_SIZE) { wim_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_155C10, A(0), WIM_SIZE) { wim_createModel_33c0(GM_PASS); }
GM_HLE_VOID(fn_2_155CD0, A(0), WIM_SIZE) { wim_calcModel_3480(GM_PASS); }
GM_HLE_INT (fn_2_155DB0, A(0), WIM_SIZE) { wim_c3560(GM_PASS); }
GM_HLE_VOID(fn_2_155DE0, A(0), WIM_SIZE) { wim_c3590(GM_PASS); }
GM_HLE_VOID(fn_2_155E50, A(0), WIM_SIZE) { wim_c3600(GM_PASS); }
GM_HLE_VOID(fn_2_155F30, A(0), WIM_SIZE) { wim_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_155F50, A(0), WIM_SIZE) { wim_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_155F60, A(0), WIM_SIZE) { wim_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_155F70, A(0), WIM_SIZE) { wim_initializeState_Udmove(GM_PASS); }
GM_HLE_VOID(fn_2_155FA0, A(0), WIM_SIZE) { wim_finalizeState_Udmove(GM_PASS); }
GM_HLE_VOID(fn_2_155FB0, A(0), WIM_SIZE) { wim_executeState_Udmove(GM_PASS); }
GM_HLE_VOID(fn_2_156010, A(0), WIM_SIZE) { wim_initializeState_Lrmove(GM_PASS); }
GM_HLE_VOID(fn_2_156030, A(0), WIM_SIZE) { wim_finalizeState_Lrmove(GM_PASS); }
GM_HLE_VOID(fn_2_156040, A(0), WIM_SIZE) { wim_executeState_Lrmove(GM_PASS); }
GM_HLE_INT (fn_2_1560A0, A(0), WIM_SIZE) { wim_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_156120, A(0), WIM_SIZE) { wim_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1565E0, A(0), WIR_SIZE) { wir_build(GM_PASS); }
GM_HLE_INT (fn_2_1566D0, A(0), WIR_SIZE) { wir_mvt1190_dtor(GM_PASS); }
GM_HLE_INT (fn_2_156710, A(0), WIR_SIZE) { wir_create(GM_PASS); }
GM_HLE_INT (fn_2_156850, A(0), WIR_SIZE) { wir_execute(GM_PASS); }
GM_HLE_INT (fn_2_1568B0, A(0), WIR_SIZE) { wir_draw(GM_PASS); }
GM_HLE_INT (fn_2_1569A0, A(0), WIR_SIZE) { wir_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1569D0, A(0), WIR_SIZE) { wir_mvt1190_C(GM_PASS); }
GM_HLE_VOID(fn_2_156B50, A(0), WIR_SIZE) { wir_createModel_4300(GM_PASS); }
GM_HLE_VOID(fn_2_156D10, A(0), WIR_SIZE) { wir_effect_44c0(GM_PASS); }
GM_HLE_VOID(fn_2_156D70, A(0), WIR_SIZE) { wir_c4520(GM_PASS); }
GM_HLE_INT (fn_2_156EB0, A(0), WIR_SIZE) { wir_c4660(GM_PASS); }
GM_HLE_INT (fn_2_156F40, A(0), WIR_SIZE) { wir_c46f0(GM_PASS); }
GM_HLE_VOID(fn_2_157020, A(0), WIR_SIZE) { wir_playSound_47d0(GM_PASS); }
GM_HLE_VOID(fn_2_1570A0, A(0), WIR_SIZE) { wir_c4850(GM_PASS); }
GM_HLE_INT (fn_2_1570C0, A(0), WIR_SIZE) { wir_c4870(GM_PASS); }
GM_HLE_VOID(fn_2_157100, A(0), WIR_SIZE) { wir_c48b0(GM_PASS); }
GM_HLE_VOID(fn_2_157160, A(0), WIR_SIZE) { wir_c4910(GM_PASS); }
GM_HLE_VOID(fn_2_1571D8, A(0), WIR_SIZE) { wir_noop_c4988(GM_PASS); }
GM_HLE_VOID(fn_2_1571E0, A(0), WIR_SIZE) { wir_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_1571F0, A(0), WIR_SIZE) { wir_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_157200, A(0), WIR_SIZE) { wir_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_157610, A(0), WIR_SIZE) { wir_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1576D0, A(0), WIR_SIZE) { wir_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_157960, A(0), W2P_SIZE) { w2p_build(GM_PASS); }
GM_HLE_INT (fn_2_157990, A(0), W2P_SIZE) { w2p_ctor(GM_PASS); }
GM_HLE_INT (fn_2_157B10, A(0), W2P_SIZE) { w2p_stateIf1420_dtor(GM_PASS); }
GM_HLE_INT (fn_2_157B90, A(0), W2P_SIZE) { w2p_stateIf13E0_dtor(GM_PASS); }
GM_HLE_INT (fn_2_157C10, A(0), W2P_SIZE) { w2p_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_157C50, A(0), W2P_SIZE) { w2p_waterSplashEffect(GM_PASS); }
GM_HLE_INT (fn_2_157C90, A(0), W2P_SIZE) { w2p_removeCc(GM_PASS); }
GM_HLE_INT (fn_2_157CF0, A(0), W2P_SIZE) { w2p_vf68(GM_PASS); }
GM_HLE_INT (RealWm2dPlayerDtor, A(0), W2P_SIZE) { w2p_dtor(GM_PASS); }
GM_HLE_INT (fn_2_157E30, A(0), W2P_SIZE) { w2p_create(GM_PASS); }
GM_HLE_VOID(fn_2_157EF0, A(0), W2P_SIZE) { w2p_c56a0(GM_PASS); }
GM_HLE_INT (fn_2_158030, A(0), W2P_SIZE) { w2p_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_158070, A(0), W2P_SIZE) { o18_selftest(GM_PASS); w2p_execute(GM_PASS); }
GM_HLE_VOID(fn_2_158140, A(0), W2P_SIZE) { w2p_funsuiMoveX(GM_PASS); }
GM_HLE_VOID(fn_2_158150, A(0), W2P_SIZE) { w2p_calcEatScaleRate(GM_PASS); }
GM_HLE_VOID(fn_2_158160, A(0), W2P_SIZE) { w2p_setAfterEatScale(GM_PASS); }
GM_HLE_VOID(fn_2_158170, A(0), W2P_SIZE) { w2p_draw2D(GM_PASS); }
GM_HLE_VOID(fn_2_158184, A(0), W2P_SIZE) { w2p_noop_c5934(GM_PASS); }
GM_HLE_INT (fn_2_158190, A(0), W2P_SIZE) { w2p_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1581F0, A(0), W2P_SIZE) { w2p_c59a0(GM_PASS); }
GM_HLE_VOID(fn_2_1582B0, A(0), W2P_SIZE) { w2p_playSound_5a60(GM_PASS); }
GM_HLE_VOID(fn_2_158460, A(0), W2P_SIZE) { w2p_c5c10(GM_PASS); }
GM_HLE_VOID(fn_2_158560, A(0), W2P_SIZE) { w2p_initializeState_InitialSetup(GM_PASS); }
GM_HLE_VOID(fn_2_158570, A(0), W2P_SIZE) { w2p_executeState_InitialSetup(GM_PASS); }
GM_HLE_VOID(fn_2_158590, A(0), W2P_SIZE) { w2p_finalizeState_InitialSetup(GM_PASS); }
GM_HLE_VOID(fn_2_1585A0, A(0), W2P_SIZE) { w2p_initializeState_StandbyWait(GM_PASS); }
GM_HLE_VOID(fn_2_1585B0, A(0), W2P_SIZE) { w2p_executeState_StandbyWait(GM_PASS); }
GM_HLE_VOID(fn_2_158740, A(0), W2P_SIZE) { w2p_finalizeState_StandbyWait(GM_PASS); }
GM_HLE_VOID(fn_2_158750, A(0), W2P_SIZE) { w2p_initializeState_MuKiChange(GM_PASS); }
GM_HLE_VOID(fn_2_158760, A(0), W2P_SIZE) { w2p_executeState_MuKiChange(GM_PASS); }
GM_HLE_VOID(fn_2_158930, A(0), W2P_SIZE) { w2p_finalizeState_MuKiChange(GM_PASS); }
GM_HLE_VOID(fn_2_158940, A(0), W2P_SIZE) { w2p_initializeState_TargetPlaceMove(GM_PASS); }
GM_HLE_VOID(fn_2_158950, A(0), W2P_SIZE) { w2p_executeState_TargetPlaceMove(GM_PASS); }
GM_HLE_VOID(fn_2_158A10, A(0), W2P_SIZE) { w2p_finalizeState_TargetPlaceMove(GM_PASS); }
GM_HLE_VOID(fn_2_158A20, A(0), W2P_SIZE) { w2p_initializeState_ChangeFront(GM_PASS); }
GM_HLE_VOID(fn_2_158A30, A(0), W2P_SIZE) { w2p_executeState_ChangeFront(GM_PASS); }
GM_HLE_VOID(fn_2_158B10, A(0), W2P_SIZE) { w2p_noop_c62c0(GM_PASS); }
GM_HLE_VOID(fn_2_158B20, A(0), W2P_SIZE) { w2p_finalizeState_ChangeFront(GM_PASS); }
GM_HLE_VOID(fn_2_158B40, A(0), W2P_SIZE) { w2p_initializeState_SpinJump(GM_PASS); }
GM_HLE_VOID(fn_2_158C60, A(0), W2P_SIZE) { w2p_executeState_SpinJump(GM_PASS); }
GM_HLE_VOID(fn_2_158CE0, A(0), W2P_SIZE) { w2p_finalizeState_SpinJump(GM_PASS); }
GM_HLE_VOID(fn_2_158D40, A(0), W2P_SIZE) { w2p_initializeState_LandingAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_158D50, A(0), W2P_SIZE) { w2p_executeState_LandingAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_159000, A(0), W2P_SIZE) { w2p_finalizeState_LandingAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_159040, A(0), W2P_SIZE) { w2p_initializeState_MuKiChangeAnime(GM_PASS); }
GM_HLE_VOID(fn_2_159060, A(0), W2P_SIZE) { w2p_executeState_MuKiChangeAnime(GM_PASS); }
GM_HLE_VOID(fn_2_159300, A(0), W2P_SIZE) { w2p_finalizeState_MuKiChangeAnime(GM_PASS); }
GM_HLE_VOID(fn_2_159310, A(0), W2P_SIZE) { w2p_initializeState_JumpUp(GM_PASS); }
GM_HLE_VOID(fn_2_159430, A(0), W2P_SIZE) { w2p_executeState_JumpUp(GM_PASS); }
GM_HLE_VOID(fn_2_1594A0, A(0), W2P_SIZE) { w2p_finalizeState_JumpUp(GM_PASS); }
GM_HLE_VOID(fn_2_1594B0, A(0), W2P_SIZE) { w2p_initializeState_JumpDown(GM_PASS); }
GM_HLE_VOID(fn_2_1594E0, A(0), W2P_SIZE) { w2p_executeState_JumpDown(GM_PASS); }
GM_HLE_VOID(fn_2_159550, A(0), W2P_SIZE) { w2p_finalizeState_JumpDown(GM_PASS); }
GM_HLE_VOID(fn_2_159580, A(0), W2P_SIZE) { w2p_initializeState_EndSetup(GM_PASS); }
GM_HLE_VOID(fn_2_159590, A(0), W2P_SIZE) { w2p_executeState_EndSetup(GM_PASS); }
GM_HLE_VOID(fn_2_159640, A(0), W2P_SIZE) { w2p_finalizeState_EndSetup(GM_PASS); }
GM_HLE_VOID(fn_2_159650, A(0), W2P_SIZE) { w2p_c6e00(GM_PASS); }
GM_HLE_VOID(fn_2_159670, A(0), W2P_SIZE) { w2p_effect_6e20(GM_PASS); }
GM_HLE_VOID(fn_2_159740, A(0), W2P_SIZE) { w2p_effect_6ef0(GM_PASS); }
GM_HLE_VOID(fn_2_159900, A(0), W2P_SIZE) { w2p_c70b0(GM_PASS); }
GM_HLE_VOID(fn_2_159924, A(0), W2P_SIZE) { w2p_noop_c70d4(GM_PASS); }
GM_HLE_INT (fn_2_159930, A(0), W2P_SIZE) { w2p_GetActorType(GM_PASS); }
GM_HLE_VOID(fn_2_159940, A(0), W2P_SIZE) { w2p_thunk_c70f0(GM_PASS); }
GM_HLE_VOID(fn_2_159950, A(0), W2P_SIZE) { w2p_playSound_7100(GM_PASS); }
GM_HLE_VOID(fn_2_159960, A(0), W2P_SIZE) { w2p_thunk_c7110(GM_PASS); }
GM_HLE_VOID(fn_2_159970, A(0), W2P_SIZE) { w2p_playSound_7120(GM_PASS); }
GM_HLE_INT (fn_2_159980, A(0), W2P_SIZE) { w2p_yoganSplashEffect(GM_PASS); }
GM_HLE_VOID(fn_2_1599E0, A(0), W2P_SIZE) { w2p_poisonSplashEffect(GM_PASS); }
GM_HLE_VOID(fn_2_1599F0, A(0), W2P_SIZE) { w2p_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_159A10, A(0), W2P_SIZE) { w2p_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_159A30, A(0), W2P_SIZE) { w2p_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_159A50, A(0), W2P_SIZE) { w2p_reviveCc(GM_PASS); }
GM_HLE_VOID(fn_2_159A60, A(0), W2P_SIZE) { w2p_calcSpitOutPos(GM_PASS); }
GM_HLE_VOID(fn_2_159A70, A(0), W2P_SIZE) { w2p_calcEatInScale(GM_PASS); }
GM_HLE_VOID(fn_2_159A80, A(0), W2P_SIZE) { w2p_allEnemyDeathEffSet(GM_PASS); }
GM_HLE_VOID(fn_2_159A90, A(0), W2P_SIZE) { w2p_vfb4(GM_PASS); }
GM_HLE_VOID(fn_2_159AA0, A(0), W2P_SIZE) { w2p_cancelFunsuiActUpper(GM_PASS); }
GM_HLE_VOID(fn_2_159B40, A(0), W2P_SIZE) { w2p_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_15A570, A(0), WMA_SIZE) { wma_build(GM_PASS); }
GM_HLE_INT (fn_2_15A5A0, A(0), WMA_SIZE) { wma_ctor(GM_PASS); }
GM_HLE_INT (fn_2_15A620, A(0), WMA_SIZE) { wma_dtor(GM_PASS); }
GM_HLE_INT (fn_2_15A6D0, A(0), WMA_SIZE) { wma_create(GM_PASS); }
GM_HLE_INT (fn_2_15A740, A(0), WMA_SIZE) { wma_execute(GM_PASS); }
GM_HLE_INT (fn_2_15A840, A(0), WMA_SIZE) { wma_draw(GM_PASS); }
GM_HLE_INT (doDelete__14dWmDemoActor_cFv, A(0), WMA_SIZE) { wma_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_15A880, A(0), WMA_SIZE) { wma_createModel_8030(GM_PASS); }
GM_HLE_VOID(fn_2_15A930, A(0), WMA_SIZE) { wma_calcModel_80e0(GM_PASS); }
GM_HLE_VOID(fn_2_15A9E0, A(0), WMA_SIZE) { wma_c8190(GM_PASS); }
GM_HLE_VOID(fn_2_15AAC0, A(0), WMA_SIZE) { wma_c8270(GM_PASS); }
GM_HLE_VOID(fn_2_15AAD0, A(0), WMA_SIZE) { wma_noop_c8280(GM_PASS); }
GM_HLE_VOID(fn_2_15AAE0, A(0), WMA_SIZE) { wma_ActorDrawCullCheck(GM_PASS); }
GM_HLE_VOID(setCutEnd__14dWmDemoActor_cFv, A(0), WMA_SIZE) { wma_vf68(GM_PASS); }
GM_HLE_VOID(clearCutEnd__14dWmDemoActor_cFv, A(0), WMA_SIZE) { wma_getPlrNo(GM_PASS); }
GM_HLE_INT (checkCutEnd__14dWmDemoActor_cFv, A(0), WMA_SIZE) { wma_block_hit_init(GM_PASS); }
GM_HLE_INT (vf78__13dWmObjActor_cFv, A(0), WMA_SIZE) { wma_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_VOID(vf74__13dWmObjActor_cFv, A(0), WMA_SIZE) { wma_getLookatPos(GM_PASS); }
GM_HLE_INT (GetActorType__13dWmObjActor_cFv, A(0), WMA_SIZE) { wma_GetActorType(GM_PASS); }
GM_HLE_INT (fn_2_15AB90, A(0), WMA_SIZE) { wma_c8340(GM_PASS); }
GM_HLE_VOID(fn_2_15ABA0, A(0), WMA_SIZE) { wma_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_15AC30, A(0), WMA_SIZE) { wma_c83e0(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj18)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-18.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O18_SCRATCH          0x80380000u
#define O18_SCRATCH_LEN      0x2000
#define O18_S_PTR            (O18_SCRATCH + 0x1FF0)
#define O18_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O18_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O18_LOWMEM_LEN       0x20000
static const gm_test_t o18_tests[] = {
    GM_TEST(fn_2_14E130, 0, ""), GM_TEST(fn_2_14E140, 0, ""), GM_TEST(fn_2_14E150, 0, ""), GM_TEST(fn_2_14E1D0, 0, ""),
    GM_TEST(fn_2_14E8E0, 0, ""), GM_TEST(fn_2_14ED10, 0, ""), GM_TEST(fn_2_14ED20, 0, ""), GM_TEST(fn_2_14ED30, 0, ""),
    GM_TEST(fn_2_14ED40, 0, ""), GM_TEST(fn_2_14F430, 0, "ii"), GM_TEST(fn_2_14F940, 0, ""), GM_TEST(fn_2_14FA00, 0, ""),
    GM_TEST(fn_2_14FA10, 0, ""), GM_TEST(fn_2_14FA4C, 0, ""), GM_TEST(fn_2_14FAA0, 0, ""), GM_TEST(fn_2_14FAF4, 0, ""),
    GM_TEST(fn_2_14FC30, 0, ""), GM_TEST(fn_2_14FE00, 0, ""), GM_TEST(fn_2_14FF50, 0, ""), GM_TEST(fn_2_14FF60, 0, ""),
    GM_TEST(fn_2_1500E0, 0, ""), GM_TEST(fn_2_150C60, 0, ""), GM_TEST(fn_2_150C70, 0, ""), GM_TEST(fn_2_150C80, 0, ""),
    GM_TEST(fn_2_150CF0, 0, "P"), GM_TEST(fn_2_150D60, 0, ""), GM_TEST(fn_2_150D70, 0, ""), GM_TEST(fn_2_150DE0, 0, ""),
    GM_TEST(fn_2_150DF0, 0, ""), GM_TEST(fn_2_150E60, 0, ""), GM_TEST(fn_2_150E70, 0, ""), GM_TEST(fn_2_150EB8, 0, ""),
    GM_TEST(fn_2_151420, 0, ""), GM_TEST(fn_2_151430, 0, ""), GM_TEST(fn_2_151440, 0, ""), GM_TEST(fn_2_151450, 0, ""),
    GM_TEST(fn_2_151460, 0, "i"), GM_TEST(fn_2_151A60, 0, "P"), GM_TEST(fn_2_151AA0, 0, ""), GM_TEST(fn_2_151B60, 0, ""),
    GM_TEST(fn_2_1529A0, 0, "Pi"), GM_TEST(fn_2_152B10, 0, "i"), GM_TEST(fn_2_152B30, 0, ""), GM_TEST(fn_2_152B40, 0, ""),
    GM_TEST(fn_2_152B50, 0, "i"), GM_TEST(fn_2_152B70, 0, ""), GM_TEST(fn_2_152BC0, 0, "i"), GM_TEST(fn_2_152BE0, 0, ""),
    GM_TEST(fn_2_1536B0, 0, "ii"), GM_TEST(fn_2_1537A0, 0, ""), GM_TEST(fn_2_1537B0, 0, ""), GM_TEST(fn_2_153890, 0, "ii"),
    GM_TEST(fn_2_1538B0, 0, ""), GM_TEST(fn_2_1539E0, 0, ""), GM_TEST(fn_2_1539F0, 0, ""), GM_TEST(fn_2_154480, 0, "i"),
    GM_TEST(fn_2_1544A0, 0, "ii"), GM_TEST(fn_2_154590, 0, "P"), GM_TEST(fn_2_154600, 0, ""), GM_TEST(fn_2_154610, 0, ""),
    GM_TEST(fn_2_154690, 0, ""), GM_TEST(fn_2_1546A0, 0, ""), GM_TEST(fn_2_154730, 0, ""), GM_TEST(fn_2_154740, 0, ""),
    GM_TEST(fn_2_155070, 0, ""), GM_TEST(fn_2_155080, 0, ""), GM_TEST(fn_2_155DB0, 0, "i"), GM_TEST(fn_2_155DE0, 0, "Pi"),
    GM_TEST(fn_2_155E50, 0, "iP"), GM_TEST(fn_2_155F30, 0, "i"), GM_TEST(fn_2_155F50, 0, ""), GM_TEST(fn_2_155F60, 0, ""),
    GM_TEST(fn_2_155F70, 0, "i"), GM_TEST(fn_2_155FA0, 0, ""), GM_TEST(fn_2_156010, 0, "i"), GM_TEST(fn_2_156030, 0, ""),
    GM_TEST(fn_2_1571D8, 0, ""), GM_TEST(fn_2_1571E0, 0, ""), GM_TEST(fn_2_1571F0, 0, ""), GM_TEST(fn_2_158184, 0, ""),
    GM_TEST(fn_2_158560, 0, ""), GM_TEST(fn_2_1585A0, 0, ""), GM_TEST(fn_2_158740, 0, ""), GM_TEST(fn_2_158750, 0, ""),
    GM_TEST(fn_2_158930, 0, ""), GM_TEST(fn_2_158940, 0, ""), GM_TEST(fn_2_158A10, 0, ""), GM_TEST(fn_2_158A20, 0, ""),
    GM_TEST(fn_2_158B10, 0, ""), GM_TEST(fn_2_158B20, 0, "i"), GM_TEST(fn_2_159040, 0, "i"), GM_TEST(fn_2_159300, 0, ""),
    GM_TEST(fn_2_1594A0, 0, ""), GM_TEST(fn_2_159580, 0, ""), GM_TEST(fn_2_159640, 0, ""), GM_TEST(fn_2_159924, 0, ""),
    GM_TEST(fn_2_159930, 0, ""), GM_TEST(fn_2_1599E0, 0, "i"), GM_TEST(doDelete__14dWmDemoActor_cFv, 0, ""), GM_TEST(fn_2_15AAC0, 0, ""),
    GM_TEST(fn_2_15AAD0, 0, ""), GM_TEST(setCutEnd__14dWmDemoActor_cFv, 0, ""), GM_TEST(clearCutEnd__14dWmDemoActor_cFv, 0, ""), GM_TEST(checkCutEnd__14dWmDemoActor_cFv, 0, ""),
    GM_TEST(vf78__13dWmObjActor_cFv, 0, ""), GM_TEST(vf74__13dWmObjActor_cFv, 0, ""), GM_TEST(GetActorType__13dWmObjActor_cFv, 0, ""), GM_TEST(fn_2_15AB90, 0, ""),
};
static void o18_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O18_SCRATCH_LEN; a += 4)
        gm_set_u32(O18_SCRATCH + a, gm_rand() % 2 ? O18_SCRATCH + (gm_rand() % O18_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o18_arg(char k) {
    if (k == 'P') return O18_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o18_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj18")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O18_SCRATCH, O18_SCRATCH_LEN, O18_LOWMEM, O18_LOWMEM_LEN };
    const gm_selftest_t t = { "obj18", o18_tests, (int)(sizeof o18_tests / sizeof *o18_tests), 300, r, 2, o18_randomize, o18_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
