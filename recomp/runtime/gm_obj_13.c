/* gm_obj_13.c - d_basesNP's stage-object units (linked 0x8086C900-0x8087C8FF), the profiles built
 * at 0x8086C900-0x80878730: daMistIntermittent_c (MIST_INTERMITTENT), daMouseHole_c (MOUSE_HOLE),
 * daMtHanachan_c (MT_HANACHAN), daNeedleForKoopaJrB_c (NEEDLE_FOR_KOOPA_JR_B), daNextGotoBlock_c
 * (AC_NEXTGOTO_BLOCK), daNiceBoat_c (NICE_BOAT), daNiceCoin_c (AC_NICE_COIN,
 * AC_NICE_COIN_REGULAR), daNoboribouObake_c (NOBORIBOU_OBAKE), daNut_c (NUT), daObjCenter_c
 * (OBJ_CENTER), daObjCenter2_c (OBJ_CENTER2), daObjClearBlock_c (AC_OBJ_CLEAR_BLOCK),
 * daObjFruittree_c (OBJ_FRUITTREE), daObjGrass_c (OBJ_GRASS), daObjIggySled_c (OBJ_IGGY_SLED),
 * daObjIggyWanwan_c (OBJ_IGGY_WANWAN): the game's own code (track B, gm.h, docs/DECOMP.md;
 * STOCK.md stage 6; HANDOFF_obj-13.md). Functions that were in gm_bs_bases.c (the module's
 * transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daMistIntermittent_c, daMouseHole_c, daMtHanachan_c, daNoboribouObake_c,
 * daObjCenter_c, daObjFruittree_c, daObjGrass_c); the virtuals by their vtable slots (fBase_c ..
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

#define MI_SIZE             936         /* daMistIntermittent_c */
#define MH_SIZE             1192        /* daMouseHole_c */
#define MT_SIZE             976         /* daMtHanachan_c */
#define NFKJB_SIZE          14736       /* daNeedleForKoopaJrB_c */
#define NB_SIZE             1048        /* daNextGotoBlock_c */
#define NI_SIZE             3608        /* daNiceBoat_c */
#define NC_SIZE             1008        /* daNiceCoin_c */
#define NO_SIZE             1032        /* daNoboribouObake_c */
#define NU_SIZE             1224        /* daNut_c */
#define OC_SIZE             928         /* daObjCenter_c */
#define OB_SIZE             1000        /* daObjCenter2_c */
#define OCB_SIZE            1008        /* daObjClearBlock_c */
#define OF_SIZE             1472        /* daObjFruittree_c */
#define OG_SIZE             9344        /* daObjGrass_c */
#define OIS_SIZE            2088        /* daObjIggySled_c */
#define OIW_SIZE            2840        /* daObjIggyWanwan_c */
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
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define DAPYMNG_C_MNUM      0x80429CA0u /* daPyMng_c::mNum */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DCIRCLELIGHTMASK_C___VT 0x80317860u /* dCircleLightMask_c::__vt */
#define DINFO_C_M_STARTGAMEINFO 0x80315B90u /* dInfo_c::m_startGameInfo */
#define DSCSTAGE_C_M_EXEFRAME 0x8042A200u /* dScStage_c::m_exeFrame */
#define DSCSTAGE_C_M_MINIGAME 0x8042A220u /* dScStage_c::m_miniGame */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_802F8FF0          0x802F8FF0u /* (by use) */
#define D_803073C0          0x803073C0u /* (by use) */
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_80318D78          0x80318D78u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80358CD8          0x80358CD8u /* (by use) */
#define D_80358D18          0x80358D18u /* (by use) */
#define D_80429CFA          0x80429CFAu /* (by use) */
#define D_80429D18          0x80429D18u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_80429DF0          0x80429DF0u /* (by use) */
#define D_80429E70          0x80429E70u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C2DC          0x8042C2DCu /* (by use) */
#define D_8076F390          0x8076F390u /* (by use) */
#define D_8076F3D0          0x8076F3D0u /* (by use) */
#define D_8076F520          0x8076F520u /* (by use) */
#define D_807F5EB0          0x807F5EB0u /* (by use) */
#define D_80801F80          0x80801F80u /* (by use) */
#define D_8086E340          0x8086E340u /* (by use) */
#define D_8086ED30          0x8086ED30u /* (by use) */
#define D_80875960          0x80875960u /* (by use) */
#define FN_NI_6F090         0x8086F090u /* ni_6f090 (a function pointer) */
#define FN_NI_6F120         0x8086F120u /* ni_6f120 (a function pointer) */
#define FN_NI_6F1A0         0x8086F1A0u /* ni_6f1a0 (a function pointer) */
#define FN_NI_6F200         0x8086F200u /* ni_6f200 (a function pointer) */
#define FN_NU_732A0         0x808732A0u /* nu_732a0 (a function pointer) */
#define FN_NU_732B0         0x808732B0u /* nu_732b0 (a function pointer) */
#define F_0                 0x80939B08u /* 0f */
#define F_0_00390625        0x80939C78u /* 0.00390625f */
#define F_0_00390625_9DA8   0x80939DA8u /* 0.00390625f */
#define F_0_1               0x80939BD8u /* 0.1f */
#define F_0_2               0x80939D74u /* 0.2f */
#define F_0_5               0x80939C18u /* 0.5f */
#define F_0_5_9D4C          0x80939D4Cu /* 0.5f */
#define F_0_75              0x80939BD4u /* 0.75f */
#define F_0_9B6C            0x80939B6Cu /* 0f */
#define F_0_9BC0            0x80939BC0u /* 0f */
#define F_0_9CA8            0x80939CA8u /* 0f */
#define F_0_9D54            0x80939D54u /* 0f */
#define F_0_9D98            0x80939D98u /* 0f */
#define F_0_9DF4            0x80939DF4u /* 0f */
#define F_0_9E2C            0x80939E2Cu /* 0f */
#define F_0_9F90            0x80939F90u /* 0f */
#define F_1                 0x80939CACu /* 1f */
#define F_105               0x80939C5Cu /* 105f */
#define F_13_5              0x8093A0A0u /* 13.5f */
#define F_1500              0x80939F48u /* 1500f */
#define F_16                0x80939B0Cu /* 16f */
#define F_16_9CB0           0x80939CB0u /* 16f */
#define F_1756              0x80939F64u /* 1756f */
#define F_1_9DC4            0x80939DC4u /* 1f */
#define F_1_9E10            0x80939E10u /* 1f */
#define F_1_9E30            0x80939E30u /* 1f */
#define F_1_A038            0x8093A038u /* 1f */
#define F_2                 0x80939DF8u /* 2f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_42                0x80939C74u /* 42f */
#define F_49152             0x80939DACu /* 49152f */
#define F_5500              0x80939F60u /* 5500f */
#define F_64                0x80939BB8u /* 64f */
#define F_8                 0x80939E08u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_M0_5              0x80939C14u /* -0.5f */
#define F_M1                0x80939D78u /* -1f */
#define F_M200              0x80939E20u /* -200f */
#define F_M3700             0x80939E24u /* -3700f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define MH_DATA_0EB4        0x80970EB4u /* (daMouseHole_c's data, by use) */
#define MH_RO_9B10          0x80939B10u /* (daMouseHole_c's rodata, by use) */
#define MH_VTABLE           0x80970ED8u /* daMouseHole_c's vtable */
#define MI_VTABLE           0x80970DD4u /* daMistIntermittent_c's vtable */
#define MT_VTABLE           0x80970FC0u /* daMtHanachan_c's vtable */
#define NB_BSS_D0A8         0x8099D0A8u /* (daNextGotoBlock_c's bss, by use) */
#define NB_DATA_16C0        0x809716C0u /* (daNextGotoBlock_c's data, by use) */
#define NB_PROFILE          0x80971588u /* the profile AC_NEXTGOTO_BLOCK (its build first) and the unit's data after it */
#define NB_RO_9B80          0x80939B80u /* (daNextGotoBlock_c's rodata, by use) */
#define NB_SID_MOVE         0x8099D0B8u /* daNextGotoBlock_c StateID_Move (sFStateID_c, its static init) */
#define NB_VTABLE           0x80971598u /* daNextGotoBlock_c's vtable */
#define NC_BSS_D1F8         0x8099D1F8u /* (daNiceCoin_c's bss, by use) */
#define NC_DATA_1B88        0x80971B88u /* (daNiceCoin_c's data, by use) */
#define NC_PROFILE          0x80971A08u /* the profile AC_NICE_COIN (its build first) and the unit's data after it */
#define NC_SID_ENDWAIT      0x8099D248u /* daNiceCoin_c StateID_EndWait (sFStateID_c, its static init) */
#define NC_SID_SEARCH       0x8099D208u /* daNiceCoin_c StateID_Search (sFStateID_c, its static init) */
#define NC_VTABLE           0x80971A20u /* daNiceCoin_c's vtable */
#define NFKJB_BSS_9594      0x80999594u /* (daNeedleForKoopaJrB_c's bss, by use) */
#define NFKJB_BSS_98AC      0x809998ACu /* (daNeedleForKoopaJrB_c's bss, by use) */
#define NFKJB_BSS_98EC      0x809998ECu /* (daNeedleForKoopaJrB_c's bss, by use) */
#define NFKJB_BSS_9930      0x80999930u /* (daNeedleForKoopaJrB_c's bss, by use) */
#define NFKJB_BSS_CFA8      0x8099CFA8u /* (daNeedleForKoopaJrB_c's bss, by use) */
#define NFKJB_DATA_10AC     0x809710ACu /* (daNeedleForKoopaJrB_c's data, by use) */
#define NFKJB_DATA_10D0     0x809710D0u /* (daNeedleForKoopaJrB_c's data, by use) */
#define NFKJB_DATA_10EC     0x809710ECu /* (daNeedleForKoopaJrB_c's data, by use) */
#define NFKJB_DATA_151C     0x8097151Cu /* (daNeedleForKoopaJrB_c's data, by use) */
#define NFKJB_DATA_1550     0x80971550u /* (daNeedleForKoopaJrB_c's data, by use) */
#define NFKJB_PROFILE       0x809710A0u /* the profile NEEDLE_FOR_KOOPA_JR_B (its build first) and the unit's data after it */
#define NFKJB_RO_9B30       0x80939B30u /* (daNeedleForKoopaJrB_c's rodata, by use) */
#define NFKJB_SID_DEMOWAIT  0x8099CFB4u /* daNeedleForKoopaJrB_c StateID_DemoWait (sFStateID_c, its static init) */
#define NFKJB_SID_IDLE      0x8099D038u /* daNeedleForKoopaJrB_c StateID_Idle (sFStateID_c, its static init) */
#define NFKJB_VTABLE        0x80971150u /* daNeedleForKoopaJrB_c's vtable */
#define NI_BSS_D0E8         0x8099D0E8u /* (daNiceBoat_c's bss, by use) */
#define NI_BSS_D0EC         0x8099D0ECu /* (daNiceBoat_c's bss, by use) */
#define NI_DATA_1788        0x80971788u /* (daNiceBoat_c's data, by use) */
#define NI_DATA_1888        0x80971888u /* (daNiceBoat_c's data, by use) */
#define NI_DATA_19D4        0x809719D4u /* (daNiceBoat_c's data, by use) */
#define NI_PROFILE          0x809716F8u /* the profile NICE_BOAT (its build first) and the unit's data after it */
#define NI_RO_9BC0          0x80939BC0u /* (daNiceBoat_c's rodata, by use) */
#define NI_RO_9C0C          0x80939C0Cu /* (daNiceBoat_c's rodata, by use) */
#define NI_RO_9C18          0x80939C18u /* (daNiceBoat_c's rodata, by use) */
#define NI_RO_9C90          0x80939C90u /* (daNiceBoat_c's rodata, by use) */
#define NI_SID_MOVE         0x8099D148u /* daNiceBoat_c StateID_Move (sFStateID_c, its static init) */
#define NI_SID_RAIL         0x8099D1C8u /* daNiceBoat_c StateID_Rail (sFStateID_c, its static init) */
#define NI_SID_RAILWAIT     0x8099D188u /* daNiceBoat_c StateID_RailWait (sFStateID_c, its static init) */
#define NI_SID_WAIT         0x8099D108u /* daNiceBoat_c StateID_Wait (sFStateID_c, its static init) */
#define NI_VTABLE           0x809717A4u /* daNiceBoat_c's vtable */
#define NO_DATA_1BCC        0x80971BCCu /* (daNoboribouObake_c's data, by use) */
#define NO_DATA_1CD0        0x80971CD0u /* (daNoboribouObake_c's data, by use) */
#define NO_RO_9CA8          0x80939CA8u /* (daNoboribouObake_c's rodata, by use) */
#define NO_VTABLE           0x80971BF8u /* daNoboribouObake_c's vtable */
#define NU_BSS_D278         0x8099D278u /* (daNut_c's bss, by use) */
#define NU_DATA_1CF4        0x80971CF4u /* (daNut_c's data, by use) */
#define NU_DATA_1E68        0x80971E68u /* (daNut_c's data, by use) */
#define NU_PROFILE          0x80971CE8u /* the profile NUT (its build first) and the unit's data after it */
#define NU_RO_9CD8          0x80939CD8u /* (daNut_c's rodata, by use) */
#define NU_SID_MOVE         0x8099D2C8u /* daNut_c StateID_Move (sFStateID_c, its static init) */
#define NU_SID_WAIT         0x8099D288u /* daNut_c StateID_Wait (sFStateID_c, its static init) */
#define NU_VTABLE           0x80971D10u /* daNut_c's vtable */
#define OB_BSS_D2F8         0x8099D2F8u /* (daObjCenter2_c's bss, by use) */
#define OB_DATA_2140        0x80972140u /* (daObjCenter2_c's data, by use) */
#define OB_PROFILE          0x80971F80u /* the profile OBJ_CENTER2 (its build first) and the unit's data after it */
#define OB_RO_9DB0          0x80939DB0u /* (daObjCenter2_c's rodata, by use) */
#define OB_SID_GOAIM        0x8099D348u /* daObjCenter2_c StateID_GoAim (sFStateID_c, its static init) */
#define OB_SID_RETURNHOME   0x8099D308u /* daObjCenter2_c StateID_ReturnHome (sFStateID_c, its static init) */
#define OB_VTABLE           0x80971F90u /* daObjCenter2_c's vtable */
#define OCB_BSS_D3B8        0x8099D3B8u /* (daObjClearBlock_c's bss, by use) */
#define OCB_DATA_22B0       0x809722B0u /* (daObjClearBlock_c's data, by use) */
#define OCB_PROFILE         0x80972178u /* the profile AC_OBJ_CLEAR_BLOCK (its build first) and the unit's data after it */
#define OCB_RO_9DD0         0x80939DD0u /* (daObjClearBlock_c's rodata, by use) */
#define OCB_SID_WAIT        0x8099D3C8u /* daObjClearBlock_c StateID_Wait (sFStateID_c, its static init) */
#define OCB_VTABLE          0x80972188u /* daObjClearBlock_c's vtable */
#define OC_VTABLE           0x80971EACu /* daObjCenter_c's vtable */
#define OF_DATA_1528        0x80951528u /* (daObjFruittree_c's data, by use) */
#define OF_PROFILE          0x809722E8u /* the profile OBJ_FRUITTREE (its build first) and the unit's data after it */
#define OF_VTABLE           0x809723D8u /* daObjFruittree_c's vtable */
#define OG_DATA_27D0        0x809727D0u /* (daObjGrass_c's data, by use) */
#define OG_PROFILE          0x80972670u /* the profile OBJ_GRASS (its build first) and the unit's data after it */
#define OG_RO_9E28          0x80939E28u /* (daObjGrass_c's rodata, by use) */
#define OG_VTABLE           0x80972770u /* daObjGrass_c's vtable */
#define OIS_BSS_D3F8        0x8099D3F8u /* (daObjIggySled_c's bss, by use) */
#define OIS_DATA_1528       0x80951528u /* (daObjIggySled_c's data, by use) */
#define OIS_DATA_2890       0x80972890u /* (daObjIggySled_c's data, by use) */
#define OIS_DATA_2CAC       0x80972CACu /* (daObjIggySled_c's data, by use) */
#define OIS_DATA_FDD0       0x8094FDD0u /* (daObjIggySled_c's data, by use) */
#define OIS_MEMBER_VT_2B20  0x80972B20u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define OIS_PROFILE         0x80972830u /* the profile OBJ_IGGY_SLED (its build first) and the unit's data after it */
#define OIS_RO_9EC8         0x80939EC8u /* (daObjIggySled_c's rodata, by use) */
#define OIS_RO_9F00         0x80939F00u /* (daObjIggySled_c's rodata, by use) */
#define OIS_SID_MOVE        0x8099D410u /* daObjIggySled_c StateID_Move (sFStateID_c, its static init) */
#define OIS_VTABLE          0x809728A0u /* daObjIggySled_c's vtable */
#define OIW_BSS_D480        0x8099D480u /* (daObjIggyWanwan_c's bss, by use) */
#define OIW_DATA_1528       0x80951528u /* (daObjIggyWanwan_c's data, by use) */
#define OIW_DATA_2CEC       0x80972CECu /* (daObjIggyWanwan_c's data, by use) */
#define OIW_DATA_2D40       0x80972D40u /* (daObjIggyWanwan_c's data, by use) */
#define OIW_DATA_2D48       0x80972D48u /* (daObjIggyWanwan_c's data, by use) */
#define OIW_DATA_2D68       0x80972D68u /* (daObjIggyWanwan_c's data, by use) */
#define OIW_DATA_2D74       0x80972D74u /* (daObjIggyWanwan_c's data, by use) */
#define OIW_DATA_2D88       0x80972D88u /* (daObjIggyWanwan_c's data, by use) */
#define OIW_DATA_3394       0x80973394u /* (daObjIggyWanwan_c's data, by use) */
#define OIW_PROFILE         0x80972CE0u /* the profile OBJ_IGGY_WANWAN (its build first) and the unit's data after it */
#define OIW_RO_9F90         0x80939F90u /* (daObjIggyWanwan_c's rodata, by use) */
#define OIW_RO_9FA8         0x80939FA8u /* (daObjIggyWanwan_c's rodata, by use) */
#define OIW_SID_ATTACK      0x8099D558u /* daObjIggyWanwan_c StateID_Attack (sFStateID_c, its static init) */
#define OIW_SID_ATTACKEND   0x8099D598u /* daObjIggyWanwan_c StateID_AttackEnd (sFStateID_c, its static init) */
#define OIW_SID_ATTACKREADY 0x8099D518u /* daObjIggyWanwan_c StateID_AttackReady (sFStateID_c, its static init) */
#define OIW_SID_CHANGEDIRECTION 0x8099D5D8u /* daObjIggyWanwan_c StateID_ChangeDirection (sFStateID_c, its static init) */
#define OIW_SID_DEMOWAIT    0x8099D498u /* daObjIggyWanwan_c StateID_DemoWait (sFStateID_c, its static init) */
#define OIW_SID_WAIT        0x8099D4D8u /* daObjIggyWanwan_c StateID_Wait (sFStateID_c, its static init) */
#define OIW_STATE_FCT_VT    0x80973080u /* sFStateFct_c<daObjIggyWanwan_c>'s vtable */
#define OIW_STATE_MGR_VT_3020 0x80973020u /* dStateMgr_c<daObjIggyWanwan_c>'s vtable */
#define OIW_STATE_MGR_VT_3050 0x80973050u /* dStateMgr_c<daObjIggyWanwan_c>'s vtable */
#define OIW_STATE_VT        0x80973098u /* sFState_c<daObjIggyWanwan_c>'s vtable */
#define OIW_VTABLE          0x80972DA0u /* daObjIggyWanwan_c's vtable */
#define RIDEABLEACTORCOLLIDER___CT 0x800DB450u /* RideableActorCollider::__ct */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */

/* 0x8086C900: the profile's build (MIST_INTERMITTENT): new daMistIntermittent_c, its constructor inlined (the vtable 0x80970DD4) */
static void mi_build(GM_CTX) {
    I2_FN(0x8086C900u);
    R(3) = 936;
    BL(0x8086C918u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8086C928u, hle___ct__13dStageActor_cFv);
        R(3) = MI_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x8086C950: daMistIntermittent_c::create (vtable 0x80970DD4 + 0x8) */
static void mi_create(GM_CTX) {
    R(4) = 0x80940000u;
    R(7) = 0x80940000u;
    LFS(3, F_0);
    R(6) = 0x80430000u;
    R(4) = 0;
    R(5) = 0x80430000u;
    LFS(2, F_16);
    R(0) = 180;
    LFS(1, F_80);
    LFS(0, F_256);
    STFS(R(3) + 800, 3);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 3);
    STFS(R(3) + 796, 3);
    STFS(R(3) + 808, 1);
    STFS(R(3) + 812, 0);
    gm_set_u32(R(3) + 924, R(4));
    gm_set_u32(R(3) + 916, R(0));
    gm_set_u32(R(3) + 920, R(4));
    R(3) = 1;
}

/* 0x8086C9B0: daMistIntermittent_c::execute (vtable 0x80970DD4 + 0x20) */
static void mi_execute(GM_CTX) {
    I2_FN(0x8086C9B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8086C9C8u, hle_fn_2_FF270);
    R(3) = R(31);
    R(4) = 0;
    BL(0x8086C9D4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8086C9F0: daMistIntermittent_c::draw (vtable 0x80970DD4 + 0x2C) */
static void mi_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8086CA00: daMistIntermittent_c::deleteReady (vtable 0x80970DD4 + 0x38) */
static void mi_deleteReady(GM_CTX) {
    return;
}

/* 0x8086CA10: daMistIntermittent_c::doDelete (vtable 0x80970DD4 + 0x14) */
static void mi_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8086CA20: not read further (by use): no calls; fields + 916, + 920, + 924 */
static void mi_6ca20(GM_CTX) {
    R(0) = gm_u32(R(3) + 924);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = gm_u32(R(3) + 920);
            { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 920, R(0));
            if ((CR_BIT(ctx, 1))) return;
            R(4) = 120;
            R(0) = 0;
            gm_set_u32(R(3) + 916, R(4));
            gm_set_u32(R(3) + 924, R(0));
            return;
        }
        return;
    }
    R(4) = gm_u32(R(3) + 916);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 916, R(0));
    if ((CR_BIT(ctx, 1))) return;
    R(4) = 120;
    R(0) = 1;
    gm_set_u32(R(3) + 920, R(4));
    gm_set_u32(R(3) + 924, R(0));
}

/* 0x8086CA80: daMistIntermittent_c::dtor (vtable 0x80970DD4 + 0x48) */
static void mi_dtor(GM_CTX) {
    I2_FN(0x8086CA80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8086CAACu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8086CABCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8086CAE0: the profile's build (MOUSE_HOLE): new daMouseHole_c, its constructor inlined (the vtable 0x80970ED8) */
static void mh_build(GM_CTX) {
    I2_FN(0x8086CAE0u);
    R(3) = 1192;
    BL(0x8086CAF8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8086CB08u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = MH_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8086CB1Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x8086CB2Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 960;
        BL(0x8086CB34u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x8086CB50: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void mh_createModel_cb50(GM_CTX) {
    I2_FN(0x8086CB50u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8086CB84u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = MH_DATA_0EB4;
    R(4) = R(31) + 3788;
    R(3) = R(3) + 4;
    BL(0x8086CBA4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 944, R(3));
    R(3) = R(30) + 944;
    R(4) = R(31) + 3788;
    BL(0x8086CBB4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 948;
    R(4) = sp + 8;
    R(5) = R(30) + 916;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8086CBD4u, hle_fn_8016A3A0);
    R(3) = R(30) + 948;
    BL(0x8086CBDCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 916;
    BL(0x8086CBE4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8086CC00: daMouseHole_c::create (vtable 0x80970ED8 + 0x8) */
static void mh_create(GM_CTX) {
    I2_FN(0x8086CC00u);
    gptr sp = gm_frame_sp;
    NV_R(31, MH_RO_9B10);
    NV_R(30, R(3));
    LFS(3, R(31) + 0);
    LFS(2, R(31) + 4);
    LFS(1, R(31) + 8);
    LFS(0, R(31) + 12);
    STFS(R(3) + AC_SCALE_X, 3);
    STFS(R(3) + AC_SCALE_Y, 3);
    STFS(R(3) + AC_SCALE_Z, 3);
    STFS(R(3) + 800, 2);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 0);
    BL(0x8086CC50u, hle_fn_2_FF3A0);
    LFS(1, R(31) + 16);
    R(4) = R(30);
    LFS(2, R(31) + 20);
    R(3) = R(30) + 960;
    LFS(3, R(31) + 24);
    R(5) = 0;
    LFS(4, R(31) + 28);
    R(6) = 0;
    R(7) = 0;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    BL(0x8086CC84u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = 4;
    gm_set_u32(R(30) + 1164, R(0));
    R(3) = R(30) + 960;
    BL(0x8086CC94u, hle_entry__9dBg_ctr_cFv);
    LFS(1, R(30) + AC_POS_X);
    R(3) = R(30) + 124;
    LFS(2, R(30) + AC_POS_Y);
    LFS(3, R(30) + AC_POS_Z);
    BL(0x8086CCA8u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 948;
    R(4) = R(30) + 124;
    BL(0x8086CCB4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 948;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x8086CCC0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 948;
    R(4) = 0;
    BL(0x8086CCCCu, hle_calcWorld__Q23m3d5mdl_cFb);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8086CCF0: daMouseHole_c::execute (vtable 0x80970ED8 + 0x20) */
static void mh_execute(GM_CTX) {
    I2_FN(0x8086CCF0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8086CD0Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(3) = R(31) + 960;
        BL(0x8086CD24u, hle_calc__9dBg_ctr_cFv);
        R(3) = 1;
    }
}

/* 0x8086CD40: daMouseHole_c::draw (vtable 0x80970ED8 + 0x2C) */
static void mh_draw(GM_CTX) {
    I2_FN(0x8086CD40u);
    gptr sp = gm_frame_sp;
    R(4) = 2;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + 948;
    BL(0x8086CD64u, hle_fn_8016A0F0);
    R(12) = gm_u32(R(31) + 948);
    R(3) = R(31) + 948;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086CD78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8086CD90: daMouseHole_c::doDelete (vtable 0x80970ED8 + 0x14) */
static void mh_doDelete(GM_CTX) {
    I2_FN(0x8086CD90u);
    R(3) = R(3) + 960;
    BL(0x8086CDA4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x8086CDC0: daMouseHole_c::dtor (vtable 0x80970ED8 + 0x48) */
static void mh_dtor(GM_CTX) {
    I2_FN(0x8086CDC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 960;
        BL(0x8086CDF0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 948;
        R(4) = -1;
        BL(0x8086CDFCu, hle_fn_8016A340);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x8086CE08u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8086CE14u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8086CE24u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8086CE40: the profile's build (MT_HANACHAN): new daMtHanachan_c, its constructor inlined (the vtable 0x80970FC0) */
static void mt_build(GM_CTX) {
    I2_FN(0x8086CE40u);
    R(3) = 976;
    BL(0x8086CE58u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8086CE68u, __ct__13dActorState_cFv_80066FC0);
        R(3) = MT_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x8086CE90: daMtHanachan_c::create (vtable 0x80970FC0 + 0x8) */
static void mt_create(GM_CTX) {
    I2_FN(0x8086CE90u);
    BL(0x8086CEA0u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x8086CEC0: daMtHanachan_c::execute (vtable 0x80970FC0 + 0x20) */
static void mt_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x8086CED0: daMtHanachan_c::draw (vtable 0x80970FC0 + 0x2C) */
static void mt_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8086CEE0: daMtHanachan_c::deleteReady (vtable 0x80970FC0 + 0x38) */
static void mt_deleteReady(GM_CTX) {
    return;
}

/* 0x8086CEF0: daMtHanachan_c::doDelete (vtable 0x80970FC0 + 0x14) */
static void mt_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8086CF00: daMtHanachan_c::dtor (vtable 0x80970FC0 + 0x48) */
static void mt_dtor(GM_CTX) {
    I2_FN(0x8086CF00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8086CF2Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8086CF3Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8086CF60: the profile's build (NEEDLE_FOR_KOOPA_JR_B): new daNeedleForKoopaJrB_c, its constructor inlined (the vtable 0x80971150) */
static void nfkjb_build(GM_CTX) {
    I2_FN(0x8086CF60u);
    R(3) = 14736;
    BL(0x8086CF74u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8086CF80u, hle_fn_2_FFA30);
    }
}

/* 0x8086CF90: not read further (by use): no calls */
static void nfkjb_6cf90(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8086CFA0: not read further (by use): calls testFlag__10daPlBase_cFi, fn_2_A3450_80810C00, fn_2_9A820_80807FD0; fields + 4 */
static void nfkjb_6cfa0(GM_CTX) {
    I2_FN(0x8086CFA0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(30) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(30);
        R(4) = 79;
        BL(0x8086CFDCu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = gm_u32(R(29) + FB_PARAM);
        R(5) = 9;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086D000u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = ld16(base, (R(30) + 8));
    if (CMPU(R(0), 0x12Bu) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086D024u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = NFKJB_BSS_9930;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086D03Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8086D058u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = NFKJB_BSS_98AC;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8086D070u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x8086D0F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = NFKJB_BSS_98EC;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x8086D108u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    return;
                }
                R(3) = gm_u32(R(30) + 1848);
                R(5) = 9;
                R(4) = gm_u32(R(29) + FB_PARAM);
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 1012);
                ctx->ctr = R(12);
                { ctx->lr = 0x8086D12Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    return;
                }
                R(4) = gm_u8(R(31) + 840);
                R(3) = R(30);
                BL(0x8086D140u, hle_fn_2_A3450);
                return;
            }
        }
        R(3) = R(31);
        NV_R(31, gm_u8(R(31) + 840));
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 640);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086D090u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0x43300000u;
        R(5) = D_8042C1A0;
        R(4) = 0x80940000u;
        R(5) = gm_u8(R(5) + R(31));
        gm_set_u32(sp + 8, R(0));
        R(0) = (int8_t)R(5);
        R(12) = gm_u32(R(30) + 96);
        R(0) = ((int32_t)R(0) * (int32_t)R(3));
        { uint32_t ea_ = (R(4) - 25784); FU(1) = ld64(base, ea_); }
        R(12) = gm_u32(R(12) + 756);
        R(3) = R(30);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(1, F(0) - F(1));
        ctx->ctr = R(12);
        { ctx->lr = 0x8086D0D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPU(R(0), 0x129u) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086D160u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = NFKJB_BSS_9594;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086D178u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u8(R(31) + 840);
            R(3) = R(30);
            BL(0x8086D18Cu, hle_fn_2_9A820);
        }
    }
}

/* 0x8086D1B0: not read further (by use): no calls */
static void nfkjb_6d1b0(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(3) = NFKJB_RO_9B30;
    LFS(0, R(3) + 4);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
}

/* 0x8086D1E0: daNeedleForKoopaJrB_c::daNeedleForKoopaJrB_c (by use: the build's constructor, the vtable 0x80971150) */
static void nfkjb_ctor(GM_CTX) {
    I2_FN(0x8086D1E0u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    BL(0x8086D204u, hle___ct__5dEn_cFv);
    R(3) = R(28) + 1316;
    R(4) = NFKJB_VTABLE;
    gm_set_u32(R(28) + FB_VTABLE, R(4));
    BL(0x8086D218u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(29, 0);
    gm_set_u32(R(28) + 1344, R(29));
    R(3) = R(28) + 1348;
    R(4) = D_80169CD0;
    R(5) = D_80169D20;
    R(6) = 64;
    R(7) = 14;
    BL(0x8086D240u, __construct_array_802DC9A0);
    gm_set_u32(R(28) + 2248, R(29));
    R(3) = D_803295D8;
    gm_set_u32(R(28) + 2244, R(3));
    R(3) = R(28) + 2256;
    gm_set_u32(R(28) + 2252, R(29));
    BL(0x8086D25Cu, hle___ct__12mAllocator_cFv);
    NV_R(30, 0x807D0000u);
    R(3) = D_80329518;
    NV_R(31, 0x807C0000u);
    gm_set_u32(R(28) + 2244, R(3));
    R(3) = R(28) + 2300;
    R(4) = R(30) - 27168;
    R(5) = R(31) + 18576;
    gm_set_u32(R(28) + 2284, R(29));
    R(6) = 296;
    R(7) = 14;
    BL(0x8086D28Cu, __construct_array_802DC9A0);
    R(3) = R(28) + 6444;
    R(4) = R(30) - 27168;
    R(5) = R(31) + 18576;
    R(6) = 296;
    R(7) = 14;
    BL(0x8086D2A4u, __construct_array_802DC9A0);
    R(3) = R(28) + 10588;
    R(4) = R(30) - 27168;
    R(5) = R(31) + 18576;
    R(6) = 296;
    R(7) = 14;
    BL(0x8086D2BCu, __construct_array_802DC9A0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x8086D2E0: daNeedleForKoopaJrB_c::dtor (vtable 0x80971150 + 0x48) */
static void nfkjb_dtor(GM_CTX) {
    I2_FN(0x8086D2E0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x807C0000u);
        R(5) = 296;
        R(4) = R(31) + 18576;
        R(6) = 14;
        R(3) = R(3) + 10588;
        BL(0x8086D320u, __destroy_arr_802DCA98);
        R(3) = R(29) + 6444;
        R(4) = R(31) + 18576;
        R(5) = 296;
        R(6) = 14;
        BL(0x8086D334u, __destroy_arr_802DCA98);
        R(3) = R(29) + 2300;
        R(4) = R(31) + 18576;
        R(5) = 296;
        R(6) = 14;
        BL(0x8086D348u, __destroy_arr_802DCA98);
        R(3) = R(29) + 2244;
        R(4) = -1;
        BL(0x8086D354u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + 1348;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 14;
        BL(0x8086D36Cu, __destroy_arr_802DCA98);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x8086D378u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x8086D384u, hle___dt__5dEn_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x8086D394u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8086D3C0: daNeedleForKoopaJrB_c::create (vtable 0x80971150 + 0x8) */
static void nfkjb_create(GM_CTX) {
    I2_FN(0x8086D3C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 656);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086D3E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 660);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086D3F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = NFKJB_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8086D414u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086D428u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8086D440: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void nfkjb_createModel_d440(GM_CTX) {
    I2_FN(0x8086D440u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8086D47Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = NFKJB_DATA_10D0;
    R(4) = R(31) + 4332;
    R(3) = R(3) + 4;
    BL(0x8086D49Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(31) + 4332;
    BL(0x8086D4ACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, R(3));
    NV_R(30, R(28) + 1348);
    NV_R(29, 0);
    for (;;) {
        gm_set_u32(sp + 16, R(31));
        R(3) = R(30);
        R(4) = sp + 16;
        R(5) = R(28) + 1316;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x8086D4D8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(30);
        BL(0x8086D4E0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 64);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(28) + 1344;
    R(4) = NFKJB_DATA_10EC;
    BL(0x8086D500u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 2244;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x8086D524u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(3) = R(28) + 1316;
    BL(0x8086D52Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8086D550: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 4, + 96, + 172, + 176, + 180, + 260, + 840, + 911 */
static void nfkjb_6d550(GM_CTX) {
    I2_FN(0x8086D550u);
    gptr sp = gm_frame_sp;
    R(5) = NFKJB_DATA_10AC;
    NV_R(31, NFKJB_RO_9B30);
    NV_R(30, R(3));
    LFS(2, R(31) + 32);
    R(4) = R(30);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    STFS(R(3) + 2288, 1);
    LFS(1, R(31) + 36);
    STFS(R(3) + 2292, 0);
    LFS(0, R(31) + 40);
    STFS(R(3) + 2296, 3);
    STFS(R(3) + AC_SCALE_X, 2);
    STFS(R(3) + AC_SCALE_Y, 2);
    STFS(R(3) + AC_SCALE_Z, 2);
    R(3) = R(3) + 328;
    STFS(R(5) + 8, 1);
    STFS(R(5) + 12, 0);
    BL(0x8086D5BCu, hle_ActivePhysics_InitWithStruct);
    R(3) = gm_u8(R(30) + 911);
    R(0) = 0;
    gm_set_u8(R(30) + 488, (uint8_t)R(3));
    R(3) = R(30) + 328;
    gm_set_u8(R(30) + 486, (uint8_t)R(0));
    BL(0x8086D5D4u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(6) = -16384;
    R(0) = R(0) & 0x1u;
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
    if (CMPU(R(0), 0x1u) == 0) {
        R(6) = 16384;
    }
    R(4) = gm_u8(R(30) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(5) = gm_u8(R(3) + R(4));
    R(4) = 0x809A0000u;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(30);
    R(0) = (int8_t)R(5);
    { uint32_t ea_ = (R(31) + 24); FU(3) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFS(2, R(31) + 44);
    R(4) = R(4) - 12364;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(1, R(31) + 36);
    FS(3, F(0) - F(3));
    LFS(0, R(30) + AC_POS_X);
    st16(base, (R(30) + AC_ANGLE_Z), R(6));
    FS(2, F(2) * F(3));
    FS(1, F(1) * F(2));
    FS(0, F(0) - F(1));
    STFS(R(30) + AC_POS_X, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086D65Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8086D680: daNeedleForKoopaJrB_c::execute (vtable 0x80971150 + 0x20) */
static void nfkjb_execute(GM_CTX) {
    I2_FN(0x8086D680u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8086D6A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086D6BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8086D6E0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void nfkjb_calcModel_d6e0(GM_CTX) {
    I2_FN(0x8086D6E0u);
    gptr sp = gm_frame_sp;
    R(5) = NFKJB_RO_9B30;
    R(0) = 3;
    LFS(2, R(5) + 52);
    R(4) = R(0) ^ 0x80000000u;
    R(0) = 0x43300000u;
    { uint32_t ea_ = (R(5) + 24); FU(1) = ld64(base, ea_); }
    NV_R(28, R(3));
    LFS(3, R(3) + 176);
    gm_set_u32(sp + 36, R(4));
    FS(3, F(3) - F(2));
    LFS(2, R(5) + 48);
    gm_set_u32(sp + 32, R(0));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(30, F(2) + F(3));
    FS(0, F(0) - F(1));
    LFS(1, R(5) + 32);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    LFS(0, R(5) + 56);
    NV_R(30, R(3) + 1348);
    { uint32_t ea_ = (R(5) + 24); FU(31) = ld64(base, ea_); }
    NV_R(29, 0);
    FS(29, F(0) / F(1));
    NV_R(31, 0x43300000u);
    for (;;) {
        R(0) = R(29) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        LFS(1, R(28) + 172);
        R(3) = R(28) + 124;
        gm_set_u32(sp + 32, R(31));
        LFS(3, R(28) + 180);
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        STFS(sp + 20, 1);
        FS(0, F(0) - F(31));
        STFS(sp + 28, 3);
        FS(0, F(29) * F(0));
        FS(2, F(30) + F(0));
        STFS(sp + 24, 2);
        BL(0x8086D7B4u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, (R(28) + 258));
        R(3) = R(28) + 124;
        st16(base, sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x8086D7C8u, hle_applyRotationY__4mMtxFPs);
        R(0) = ld16(base, (R(28) + 256));
        R(3) = R(28) + 124;
        st16(base, sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x8086D7DCu, hle_applyRotationX__4mMtxFPs);
        R(0) = ld16(base, (R(28) + 260));
        R(3) = R(28) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x8086D7F0u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(30);
        R(4) = R(28) + 124;
        BL(0x8086D7FCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(30);
        R(4) = R(28) + 220;
        BL(0x8086D808u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 64);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8086D850: daNeedleForKoopaJrB_c::draw (vtable 0x80971150 + 0x2C) */
static void nfkjb_draw(GM_CTX) {
    I2_FN(0x8086D850u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1348);
    NV_R(30, 0);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086D880u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 64);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8086D8B0: daNeedleForKoopaJrB_c::doDelete (vtable 0x80971150 + 0x14) */
static void nfkjb_doDelete(GM_CTX) {
    I2_FN(0x8086D8B0u);
    R(0) = gm_u8(R(3) + 490);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 328;
        BL(0x8086D8D0u, hle_removeFromList__13ActivePhysicsFv);
    }
    R(3) = 1;
}

/* 0x8086D8F0: not read further (by use): calls removeFromList__13ActivePhysicsFv; fields + 490 */
static void nfkjb_6d8f0(GM_CTX) {
    R(0) = gm_u8(R(3) + 490);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x8086D904: (empty; no StateID or vtable here refers to it) (by use) */
static void nfkjb_noop_6d904(GM_CTX) {
    return;
}

/* 0x8086D910: (empty; no StateID or vtable here refers to it) (by use) */
static void nfkjb_noop_6d910(GM_CTX) {
    return;
}

/* 0x8086D920: (empty; no StateID or vtable here refers to it) (by use) */
static void nfkjb_noop_6d920(GM_CTX) {
    return;
}

/* 0x8086D930: (empty; no StateID or vtable here refers to it) (by use) */
static void nfkjb_noop_6d930(GM_CTX) {
    return;
}

/* 0x8086D940: daNeedleForKoopaJrB_c::initializeState_DemoAwake (its StateID's, sinit) */
static void nfkjb_initializeState_DemoAwake(GM_CTX) {
    GM_FN(0x8086D940u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(6) = 0x80940000u;
    R(5) = gm_u8(R(3) + 840);
    R(4) = D_8042C1A0;
    gm_set_u32(sp + 8, R(0));
    R(7) = gm_u8(R(4) + R(5));
    R(4) = 0x80940000u;
    LFS(0, F_0_9B6C);
    R(5) = 0x80940000u;
    R(7) = (int8_t)R(7);
    { uint32_t ea_ = (R(6) - 25784); FU(3) = ld64(base, ea_); }
    R(4) = R(7) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    R(5) = R(5) - 25808;
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    STFS(R(3) + 236, 0);
    FS(0, F(2) - F(3));
    LFS(1, R(5) + 8);
    FS(0, F(0) * F(1));
    STFS(R(3) + 232, 0);
}

/* 0x8086D9A0: daNeedleForKoopaJrB_c::finalizeState_DemoAwake (its StateID's, sinit) */
static void nfkjb_finalizeState_DemoAwake(GM_CTX) {
    return;
}

/* 0x8086D9B0: daNeedleForKoopaJrB_c::executeState_DemoAwake (its StateID's, sinit) */
static void nfkjb_executeState_DemoAwake(GM_CTX) {
    I2_FN(0x8086D9B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8086D9C8u, hle_doSpriteMovement);
    R(4) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(5) = gm_u8(R(3) + R(4));
    R(4) = 0x80940000u;
    gm_set_u32(sp + 8, R(0));
    R(3) = 0x80940000u;
    R(0) = (int8_t)R(5);
    { uint32_t ea_ = (R(4) - 25784); FU(3) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFS(1, R(31) + AC_POS_X);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(2, R(31) + 2288);
    FS(3, F(0) - F(3));
    LFS(0, R(3) - 25748);
    FS(1, F(1) - F(2));
    FS(1, F(3) * F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + AC_POS_X, 2);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = NFKJB_SID_IDLE;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086DA3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8086DA50: daNeedleForKoopaJrB_c::initializeState_Idle (its StateID's, sinit) */
static void nfkjb_initializeState_Idle(GM_CTX) {
    I2_FN(0x8086DA50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(0) = 3;
    R(4) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(4));
    R(5) = NFKJB_RO_9B30;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 32, R(0));
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, R(5) + 52);
    { uint32_t ea_ = (R(5) + 24); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(3, F(3) - F(2));
    LFS(2, R(5) + 48);
    FS(0, F(0) - F(1));
    LFS(1, R(5) + 32);
    FS(29, F(2) + F(3));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    LFS(0, R(5) + 56);
    R(3) = R(5) + 0;
    NV_R(27, 0x80430000u);
    { uint32_t ea_ = (R(5) + 24); FU(30) = ld64(base, ea_); }
    FS(28, F(0) / F(1));
    LFS(31, R(3) + 12);
    NV_R(27, R(27) - 15968);
    NV_R(25, 0);
    NV_R(29, 32767);
    NV_R(26, 0x43300000u);
    NV_R(28, 0);
    NV_R(30, 0x80970000u);
    for (;;) {
        R(0) = R(25) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        LFS(2, R(31) + AC_POS_X);
        gm_set_u32(sp + 32, R(26));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        STFS(sp + 20, 2);
        FS(0, F(0) - F(30));
        LFS(1, R(31) + AC_POS_Y);
        STFS(sp + 24, 1);
        FS(0, F(28) * F(0));
        LFS(1, R(31) + AC_POS_Z);
        STFS(sp + 28, 1);
        FS(0, F(29) + F(0));
        gm_set_u32(sp + 40, R(26));
        STFS(sp + 24, 0);
        R(3) = gm_u8(R(31) + 840);
        R(0) = gm_u8(R(27) + R(3));
        cr_cmp_u(ctx, 0, R(3), 0x1u);
        st16(base, sp + 12, R(28));
        R(0) = (int8_t)R(0);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(0));
        { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
        st16(base, sp + 14, R(28));
        FS(0, F(0) - F(30));
        st16(base, sp + 16, R(28));
        FS(0, F(0) * F(31));
        FS(0, F(2) + F(0));
        STFS(sp + 20, 0);
        if (CR_BIT(ctx, 2)) {
            st16(base, sp + 16, R(29));
        }
        R(3) = R(30) + 4352;
        R(5) = sp + 20;
        R(6) = sp + 12;
        R(4) = 0;
        R(7) = 0;
        BL(0x8086DB98u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        NV_R(25, R(25) + 1);
        if (CMPS(R(25), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(31) + 1344;
    R(4) = NFKJB_DATA_10EC;
    BL(0x8086DBB4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, R(3));
    NV_R(26, R(31) + 1348);
    NV_R(25, 0);
    for (;;) {
        gm_set_u32(sp + 8, R(30));
        R(4) = R(26);
        R(3) = R(31) + 2244;
        R(5) = sp + 8;
        R(6) = 0;
        R(7) = 0;
        BL(0x8086DBDCu, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
        R(12) = gm_u32(R(26) + 0);
        R(3) = R(26);
        R(4) = R(31) + 2244;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086DBF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(25, R(25) + 1);
        NV_R(26, R(26) + 64);
        if (CMPS(R(25), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 80;
}

/* 0x8086DC40: daNeedleForKoopaJrB_c::finalizeState_Idle (its StateID's, sinit) */
static void nfkjb_finalizeState_Idle(GM_CTX) {
    return;
}

/* 0x8086DC50: daNeedleForKoopaJrB_c::executeState_Idle (its StateID's, sinit) */
static void nfkjb_executeState_Idle(GM_CTX) {
    I2_FN(0x8086DC50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(12) = gm_u32(R(3) + 2244);
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 20);
    NV_R(28, NFKJB_PROFILE);
    NV_R(29, NFKJB_RO_9B30);
    ctx->ctr = R(12);
    R(3) = R(3) + 2244;
    { ctx->lr = 0x8086DCB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(31) + 0));
    NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(31) + AC_POS_X;
    BL(0x8086DCCCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(27);
    R(5) = R(30);
    R(6) = sp + 8;
    R(4) = 1459;
    R(7) = 0;
    BL(0x8086DCE4u, fn_80199390);
    R(3) = 3;
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(3));
    LFS(3, R(31) + AC_POS_Y);
    gm_set_u32(sp + 32, R(0));
    LFS(2, R(29) + 52);
    { uint32_t ea_ = (R(29) + 24); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(3, F(3) - F(2));
    LFS(2, R(29) + 48);
    FS(0, F(0) - F(1));
    LFS(1, R(29) + 32);
    FS(31, F(2) + F(3));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    LFS(0, R(29) + 56);
    R(3) = R(29) + 0;
    NV_R(30, 0x80430000u);
    { uint32_t ea_ = (R(29) + 24); FU(27) = ld64(base, ea_); }
    FS(30, F(0) / F(1));
    LFS(29, R(29) + 64);
    LFS(28, R(3) + 12);
    NV_R(27, R(31) + 2300);
    NV_R(26, R(31) + 6444);
    NV_R(25, R(31) + 10588);
    NV_R(30, R(30) - 15968);
    NV_R(24, 0);
    NV_R(29, 0x43300000u);
    for (;;) {
        R(0) = R(24) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        LFS(2, R(31) + AC_POS_X);
        R(3) = R(27);
        gm_set_u32(sp + 32, R(29));
        R(4) = R(28) + 116;
        R(6) = sp + 16;
        R(5) = 0;
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        R(7) = 0;
        STFS(sp + 16, 2);
        R(8) = 0;
        FS(0, F(0) - F(27));
        LFS(1, R(31) + AC_POS_Y);
        STFS(sp + 20, 1);
        FS(0, F(30) * F(0));
        LFS(1, R(31) + AC_POS_Z);
        STFS(sp + 24, 1);
        FS(0, F(31) + F(0));
        gm_set_u32(sp + 40, R(29));
        STFS(sp + 20, 0);
        R(0) = gm_u8(R(31) + 840);
        R(0) = gm_u8(R(30) + R(0));
        R(0) = (int8_t)R(0);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(0));
        { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(27));
        FS(0, F(0) * F(28));
        FS(0, F(2) + F(0));
        STFS(sp + 16, 0);
        R(12) = gm_u32(R(27) + 0);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086DDE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(26) + 0);
        R(3) = R(26);
        R(4) = R(28) + 136;
        R(6) = sp + 16;
        R(12) = gm_u32(R(12) + 160);
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x8086DE10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(24), 0) > 0) {
            FS(1, F(30) * F(29));
            LFS(0, sp + 20);
            R(3) = R(25);
            R(4) = R(28) + 156;
            R(6) = sp + 16;
            R(5) = 0;
            FS(0, F(0) - F(1));
            R(7) = 0;
            R(8) = 0;
            STFS(sp + 20, 0);
            R(12) = gm_u32(R(25) + 0);
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x8086DE50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(24, R(24) + 1);
        NV_R(26, R(26) + 296);
        cr_cmp_s(ctx, 0, (int32_t)R(24), 4);
        NV_R(25, R(25) + 296);
        NV_R(27, R(27) + 296);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 80;
}

/* 0x8086DEB0: daNeedleForKoopaJrB_c::initializeState_Die (its StateID's, sinit) */
static void nfkjb_initializeState_Die(GM_CTX) {
    I2_FN(0x8086DEB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    R(3) = R(3) + 328;
    BL(0x8086DED0u, hle_removeFromList__13ActivePhysicsFv);
    NV_R(31, R(27) + 2300);
    NV_R(30, R(27) + 6444);
    NV_R(29, R(27) + 10588);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(27) + 2244;
        R(4) = 0;
        BL(0x8086DEECu, fn_80166110);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086DF00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086DF14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(28), 0) > 0) {
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8086DF30u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 296);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(29, R(29) + 296);
        NV_R(31, R(31) + 296);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x8086DF60: daNeedleForKoopaJrB_c::finalizeState_Die (its StateID's, sinit) */
static void nfkjb_finalizeState_Die(GM_CTX) {
    return;
}

/* 0x8086DF70: daNeedleForKoopaJrB_c::executeState_Die (its StateID's, sinit) */
static void nfkjb_executeState_Die(GM_CTX) {
    return;
}

/* 0x8086DF80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void nfkjb_sinit(GM_CTX) {
    I2_FN(0x8086DF80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, NFKJB_PROFILE);
    R(5) = R(29) + 844;
    R(11) = gm_u32(R(29) + 844);
    R(4) = R(29) + 856;
    R(3) = R(29) + 868;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, NFKJB_BSS_CFA8);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 992);
    R(8) = gm_u32(R(29) + 856);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 868);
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
    BL(0x8086E000u, hle_fn_2_FF7E0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x8086E010u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(31, gm_u32(sp + 140));
    NV_R(27, gm_u32(sp + 144));
    R(12) = gm_u32(sp + 148);
    R(6) = NFKJB_DATA_151C;
    R(11) = gm_u32(sp + 128);
    R(10) = gm_u32(sp + 132);
    R(9) = gm_u32(sp + 136);
    NV_R(30, NFKJB_DATA_1550);
    R(8) = gm_u32(sp + 116);
    R(4) = D_8086E340;
    R(7) = gm_u32(sp + 120);
    R(5) = R(28) + 0;
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(27));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 12, R(6));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8086E084u, __register_global_object_8076D820);
    R(3) = R(29) + 880;
    R(6) = R(29) + 892;
    R(5) = R(29) + 904;
    NV_R(27, gm_u32(R(29) + 880));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1032;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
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
    BL(0x8086E0E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80870000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 7456;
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
    BL(0x8086E144u, __register_global_object_8076D820);
    R(3) = R(29) + 916;
    R(6) = R(29) + 928;
    R(5) = R(29) + 940;
    NV_R(27, gm_u32(R(29) + 916));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1076;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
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
    BL(0x8086E1A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 7456;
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
    BL(0x8086E200u, __register_global_object_8076D820);
    R(3) = R(29) + 952;
    R(6) = R(29) + 964;
    R(5) = R(29) + 976;
    NV_R(27, gm_u32(R(29) + 952));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1112;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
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
    BL(0x8086E260u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 7456;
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
    BL(0x8086E2BCu, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x8086E680: the profile's build (AC_NEXTGOTO_BLOCK): new daNextGotoBlock_c, its constructor inlined (the vtable 0x80971598) */
static void nb_build(GM_CTX) {
    I2_FN(0x8086E680u);
    R(3) = 1048;
    BL(0x8086E698u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8086E6A8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = NB_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x8086E6D0: daNextGotoBlock_c::create (vtable 0x80971598 + 0x8) */
static void nb_create(GM_CTX) {
    I2_FN(0x8086E6D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x43300000u;
    NV_R(31, NB_RO_9B80);
    NV_R(30, R(3));
    { uint32_t ea_ = (R(31) + 48); FU(2) = ld64(base, ea_); }
    R(11) = gm_u32(R(3) + 4);
    gm_set_u32(sp + 32, R(4));
    R(6) = rotl32(R(11), 28) & 0xFu;
    R(5) = rotl32(R(11), 24) & 0xFu;
    R(6) = R(6) + 1;
    gm_set_u32(sp + 24, R(4));
    R(0) = rotl32(R(6), 4) & 0xFFFF0u;
    R(7) = R(5) + 1;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(0));
    R(0) = rotl32(R(7), 4) & 0xFFFF0u;
    R(5) = R(11) & 0xFu;
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    R(5) = (rotl32(R(11), 16) & 0xF0u) | (R(5) & ~0xF0u);
    FS(0, F(0) - F(2));
    LFS(1, R(31) + 36);
    R(10) = rotl32(R(11), 16) & 0x3u;
    R(9) = rotl32(R(11), 4) & 0xFu;
    R(8) = rotl32(R(11), 8) & 0x3u;
    R(0) = rotl32(R(11), 6) & 0x1u;
    FS(31, F(1) * F(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    gm_set_u8(R(3) + 1042, (uint8_t)R(5));
    R(4) = R(30);
    FS(2, F(0) - F(2));
    R(5) = R(31) + 0;
    FU(0) = FU(31) ^ 0x8000000000000000ull;
    st16(base, (R(3) + 1016), R(10));
    FS(30, F(1) * F(2));
    gm_set_u32(R(3) + 1008, R(9));
    st16(base, (R(3) + 1028), R(8));
    gm_set_u8(R(3) + 1043, (uint8_t)R(0));
    st16(base, (R(3) + 1012), R(7));
    st16(base, (R(3) + 1014), R(6));
    STFS(R(3) + 976, 30);
    STFS(R(3) + 980, 0);
    STFS(R(3) + 984, 30);
    STFS(R(3) + 988, 31);
    R(3) = R(3) + 328;
    BL(0x8086E7B0u, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(30) + 976);
    R(3) = R(30) + 328;
    LFS(2, R(30) + 980);
    LFS(1, R(30) + 984);
    LFS(0, R(30) + 988);
    STFS(R(30) + 356, 3);
    STFS(R(30) + 360, 2);
    STFS(R(30) + 364, 1);
    STFS(R(30) + 368, 0);
    BL(0x8086E7D8u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = NB_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x8086E7F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    LFS(4, R(31) + 40);
    FU(5) = FU(31) ^ 0x8000000000000000ull;
    LFS(2, R(31) + 44);
    R(3) = 1;
    LFS(1, F_256);
    FS(3, F(4) * F(30));
    LFS(0, F_80);
    FS(1, F(2) + F(1));
    STFS(R(30) + 800, 30);
    FS(0, F(2) + F(0));
    FS(2, F(4) * F(31));
    STFS(R(30) + 804, 5);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 2);
    STFS(R(30) + 824, 1);
    STFS(R(30) + 828, 1);
    STFS(R(30) + 832, 0);
    STFS(R(30) + 836, 0);
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[30].u = ld64(base, ea_); }
    NV_R(31, gm_u32(sp + 44));
    NV_R(30, gm_u32(sp + 40));
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
}

/* 0x8086E880: daNextGotoBlock_c::execute (vtable 0x80971598 + 0x20) */
static void nb_execute(GM_CTX) {
    I2_FN(0x8086E880u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8086E8A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x8086E8B4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8086E8D0: daNextGotoBlock_c::draw (vtable 0x80971598 + 0x2C) */
static void nb_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8086E8E0: not read further (by use): calls testFlag__10daPlBase_cFi, fn_8004DD00; fields + 4 */
static void nb_6e8e0(GM_CTX) {
    I2_FN(0x8086E8E0u);
    NV_R(29, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(29) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086E92Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(28, gm_u8(R(3) + 0));
    NV_R(28, (int8_t)R(28));
    NV_R(31, R(30) + R(28));
    R(0) = gm_u8(R(31) + 1038);
    if (CMPS(R(0), 0) == 0) {
        R(0) = ld16(base, (R(30) + 1016));
        if (CMPU(R(0), 0x1u) == 0) {
            R(3) = R(29);
            R(4) = 51;
            BL(0x8086E95Cu, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
        }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 224);
        ctx->ctr = R(12);
        { ctx->lr = 0x8086E978u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(29);
            BL(0x8086E988u, hle_fn_8004DD00);
            if (CMPS(R(3), 0) == 0) {
                R(3) = rotl32(R(28), 1) & 0xFFFFFFFEu;
                R(4) = 1;
                R(5) = R(30) + R(3);
                R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
                R(3) = 10;
                st16(base, (R(5) + 1018), R(3));
                R(3) = R(30) + R(0);
                st16(base, (R(5) + 1030), R(4));
                gm_set_u8(R(31) + 1038, (uint8_t)R(4));
                gm_set_u32(R(3) + 992, R(29));
            }
        }
    }
}

/* 0x8086E9E0: daNextGotoBlock_c::initializeState_Move (its StateID's, sinit) */
static void nb_initializeState_Move(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_MINIGAME);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = 0x80430000u;
    R(0) = -1;
    R(3) = gm_u32(R(3) - 25452);
    gm_set_u32(R(3) + 128, R(0));
}

/* 0x8086EA10: daNextGotoBlock_c::finalizeState_Move (its StateID's, sinit) */
static void nb_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x8086EA20: daNextGotoBlock_c::executeState_Move (its StateID's, sinit) */
static void nb_executeState_Move(GM_CTX) {
    I2_FN(0x8086EA20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) - 25452);
    R(0) = gm_u32(R(4) + 88);
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 64;
        return;
    }
    R(0) = ld16(base, (R(3) + 852));
    R(6) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(0) = gm_u32(R(3) + 856);
        R(5) = gm_u32(SWITCHFLAGMNG_P);
        R(3) = gm_u32(R(3) + 860);
        R(4) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(0) = R(4) & R(0);
        R(3) = R(5) & R(3);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            skip_1 = 1;
        }
        if (!skip_1) {
            R(6) = 1;
            skip_1 = 1;
        }
    }
    if (!skip_1) {
        R(6) = 1;
    }
    if (CMPS(R(6), 0) != 0) {
        R(3) = 0x80940000u;
        NV_R(25, R(31));
        LFS(31, F_64);
        NV_R(23, 0);
        NV_R(26, 0x80430000u);
        NV_R(27, 0x80430000u);
        NV_R(28, 0x80970000u);
        NV_R(29, 1);
        NV_R(30, 0);
        for (;;) {
            NV_R(24, R(31) + R(23));
            R(0) = gm_u8(R(24) + 1038);
            if (CMPU(R(0), 0x1u) == 0) {
                R(0) = gm_u8(R(31) + 1043);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(R(26) - 24640);
                    R(0) = gm_u8(R(3) + 24);
                    if (CMPS(R(0), 0) != 0) break;
                    R(3) = R(23);
                    BL(0x8086EAF8u, hle_getPlayer__9daPyMng_cFi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    NV_R(22, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        BL(0x8086EB08u, hle_fn_80051E70);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = gm_u32(R(27) - 25452);
                            R(0) = gm_u32(R(3) + 128);
                            if (CMPS(R(0), 0) < 0) {
                                gm_set_u32(R(3) + 128, R(23));
                                R(3) = 3;
                                R(4) = 0;
                                R(5) = 2;
                                R(6) = 5;
                                BL(0x8086EB38u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
                            }
                            LFS(0, R(31) + AC_POS_X);
                            R(3) = R(22);
                            R(4) = sp + 8;
                            R(5) = R(28) + 5524;
                            FS(0, F(0) - F(31));
                            STFS(sp + 8, 0);
                            BL(0x8086EB54u, hle_moveInDirection__10daPlBase_cFPfPf);
                            R(3) = gm_u32(R(27) - 25452);
                            gm_set_u32(R(3) + 92, R(29));
                            gm_set_u8(R(24) + 1038, (uint8_t)R(30));
                        }
                    }
                } else {
                    R(0) = gm_u32(R(25) + 992);
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = R(23);
                        BL(0x8086EB78u, hle_getCtrlPlayer__9daPyMng_cFi);
                        if (CMPS(R(3), 0) != 0) {
                            R(4) = gm_u8(R(31) + 1042);
                            R(5) = 10;
                            R(6) = gm_u32(R(31) + 1008);
                            BL(0x8086EB90u, hle_fn_80052EF0);
                        }
                    }
                }
            }
            NV_R(23, R(23) + 1);
            NV_R(25, R(25) + 4);
            if (CMPS(R(23), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 64;
}

/* 0x8086EBC0: daNextGotoBlock_c::dtor (vtable 0x80971598 + 0x48) */
static void nb_dtor(GM_CTX) {
    I2_FN(0x8086EBC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8086EBECu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8086EBFCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8086EC20: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void nb_sinit(GM_CTX) {
    I2_FN(0x8086EC20u);
    gptr sp = gm_frame_sp;
    R(7) = NB_PROFILE;
    R(3) = R(7) + 240;
    R(6) = R(7) + 252;
    R(5) = R(7) + 264;
    R(4) = R(7) + 280;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 240));
    R(10) = gm_u32(R(7) + 252);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 12104;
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
    BL(0x8086ECA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 12104;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, NB_DATA_16C0);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_8086ED30;
    R(9) = gm_u32(sp + 24);
    R(5) = NB_BSS_D0A8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 12104, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8086ED10u, __register_global_object_8076D820);
}

/* 0x8086EEB0: the profile's build (NICE_BOAT): new daNiceBoat_c, its constructor inlined (the vtable 0x809717A4) */
static void ni_build(GM_CTX) {
    I2_FN(0x8086EEB0u);
    gptr sp = gm_frame_sp;
    R(3) = 3608;
    BL(0x8086EED0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8086EEE0u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = D_803073C0;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x8086EEF4u, __ct__18StandOnTopColliderFv_800DB130);
        R(3) = R(29) + 1112;
        R(4) = NI_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x8086EF08u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1140, R(30));
        R(3) = R(29) + 1144;
        BL(0x8086EF18u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1220;
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1208, R(31));
        gm_set_u32(R(29) + 1212, R(30));
        gm_set_u32(R(29) + 1216, R(30));
        BL(0x8086EF34u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1208, R(3));
        R(3) = R(29) + 1264;
        gm_set_u32(R(29) + 1248, R(30));
        gm_set_u32(R(29) + 1252, R(31));
        gm_set_u32(R(29) + 1256, R(30));
        gm_set_u32(R(29) + 1260, R(30));
        BL(0x8086EF58u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1252, R(3));
        R(3) = R(29) + 1308;
        gm_set_u32(R(29) + 1292, R(30));
        gm_set_u32(R(29) + 1296, R(31));
        gm_set_u32(R(29) + 1300, R(30));
        gm_set_u32(R(29) + 1304, R(30));
        BL(0x8086EF7Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1296, R(3));
        R(3) = R(29) + 1340;
        gm_set_u32(R(29) + 1336, R(30));
        BL(0x8086EF94u, hle_fn_8016A740);
        R(3) = 0x80940000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(29) + 1368, R(4));
        LFS(0, F_0_9BC0);
        STFS(R(29) + 1384, 0);
        R(3) = R(29) + 1396;
        R(4) = FN_NI_6F090;
        gm_set_u32(R(29) + 1388, R(30));
        R(5) = FN_NI_6F120;
        R(6) = 232;
        R(7) = 2;
        gm_set_u32(R(29) + 1392, R(30));
        BL(0x8086EFD4u, __construct_array_802DC9A0);
        R(3) = R(29) + 1860;
        R(6) = 144;
        R(4) = FN_NI_6F1A0;
        R(5) = FN_NI_6F200;
        R(7) = 5;
        BL(0x8086EFF4u, __construct_array_802DC9A0);
        NV_R(31, R(29) + 2652);
        R(3) = R(31);
        BL(0x8086F000u, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(3));
        R(4) = RIDEABLEACTORCOLLIDER___CT;
        gm_set_u32(R(31) + 276, R(30));
        R(3) = R(29) + 2948;
        R(5) = D_80801F80;
        R(6) = 92;
        gm_set_u32(R(31) + 280, R(30));
        R(7) = 6;
        gm_set_u8(R(31) + 284, (uint8_t)R(30));
        gm_set_u8(R(31) + 285, (uint8_t)R(30));
        gm_set_u32(R(31) + 288, R(30));
        gm_set_u32(R(31) + 292, R(30));
        BL(0x8086F044u, __construct_array_802DC9A0);
        R(4) = NI_DATA_1888;
        gm_set_u32(R(29) + 3508, R(4));
        R(3) = D_80318D78;
        gm_set_u32(R(29) + 3512, R(29));
        gm_set_u32(R(29) + 3516, R(3));
        gm_set_u32(R(29) + 3520, R(30));
        gm_set_u8(R(29) + 3564, (uint8_t)R(30));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8086F090: not read further (by use): calls fn_8016A740, fn_800CCD90, __ct__Q23m3d5mdl_cFv, __ct__12mAllocator_cFv */
static void ni_6f090(GM_CTX) {
    I2_FN(0x8086F090u);
    NV_R(30, R(3));
    BL(0x8086F0ACu, hle_fn_8016A740);
    R(3) = R(30) + 28;
    BL(0x8086F0B4u, fn_800CCD90);
    R(3) = R(30) + 84;
    BL(0x8086F0BCu, hle_fn_8016A740);
    NV_R(31, 0);
    gm_set_u32(R(30) + 112, R(31));
    R(3) = R(30) + 116;
    BL(0x8086F0CCu, hle___ct__Q23m3d5mdl_cFv);
    gm_set_u32(R(30) + AC_LAST_POS_X, R(31));
    R(3) = D_803295D8;
    gm_set_u32(R(30) + AC_POS_Z, R(3));
    R(3) = R(30) + 192;
    gm_set_u32(R(30) + AC_LAST_POS_Y, R(31));
    BL(0x8086F0E8u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(30) + AC_SCALE_X, R(31));
    R(3) = D_80329578;
    gm_set_u32(R(30) + AC_POS_Z, R(3));
    R(3) = R(30);
}

/* 0x8086F120: not read further (by use): calls __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d5mdl_cFv, fn_8016A780, __dl__FPv */
static void ni_6f120(GM_CTX) {
    I2_FN(0x8086F120u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 180;
        BL(0x8086F150u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 116;
        R(4) = -1;
        BL(0x8086F15Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 84;
        R(4) = -1;
        BL(0x8086F168u, hle_fn_8016A780);
        R(3) = R(30);
        R(4) = -1;
        BL(0x8086F174u, hle_fn_8016A780);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8086F184u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8086F1A0: not read further (by use): calls fn_8016A740 */
static void ni_6f1a0(GM_CTX) {
    I2_FN(0x8086F1A0u);
    NV_R(31, R(3));
    R(3) = R(3) + 88;
    BL(0x8086F1BCu, hle_fn_8016A740);
    R(3) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_0_9BC0);
    R(3) = DCIRCLELIGHTMASK_C___VT;
    gm_set_u32(R(31) + 116, R(3));
    R(3) = R(31);
    STFS(R(31) + 132, 0);
    gm_set_u32(R(31) + 136, R(0));
    gm_set_u32(R(31) + 140, R(0));
}

/* 0x8086F200: not read further (by use): calls fn_8016A780, __dl__FPv */
static void ni_6f200(GM_CTX) {
    I2_FN(0x8086F200u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 88;
        BL(0x8086F230u, hle_fn_8016A780);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8086F240u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8086F260: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80971888) (by use) */
static void ni_stateIf1888_dtor(GM_CTX) {
    I2_FN(0x8086F260u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8086F288u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8086F2A0: not read further (by use): calls fn_80088DD0; fields + 116 */
static void ni_6f2a0(GM_CTX) {
    I2_FN(0x8086F2A0u);
    NV_R(31, R(3));
    BL(0x8086F2B8u, fn_80088DD0);
    R(12) = gm_u32(R(31) + 116);
    R(3) = R(31) + 116;
    R(4) = R(31) + 88;
    R(5) = 2;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086F2D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8086F2F0: not read further (by use): no calls */
static void ni_6f2f0(GM_CTX) {
    LFS(3, R(4) + 0);
    LFS(2, R(4) + 4);
    LFS(0, R(4) + 8);
    STFS(R(3) + 120, 3);
    STFS(R(3) + 124, 2);
    STFS(R(3) + 128, 0);
    STFS(R(3) + 132, 1);
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8086F320: not read further (by use): no calls */
static void ni_6f320(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_0_75);
    R(0) = 1;
    LFS(0, F_0_1);
    STFS(R(3) + 0, 1);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 1);
    STFS(R(3) + 12, 0);
    gm_set_u8(R(3) + 16, (uint8_t)R(0));
    gm_set_u8(R(3) + 17, (uint8_t)R(0));
    gm_set_u8(R(3) + 18, (uint8_t)R(0));
}

/* 0x8086F360: not read further (by use): no calls */
static void ni_6f360(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0;
    LFS(0, F_0_75);
    R(0) = -1;
    STFS(R(3) + 0, 0);
    STFS(R(3) + FB_PARAM, 0);
    STFS(R(3) + FB_PROF_NAME, 0);
    gm_set_u8(R(3) + 16, (uint8_t)R(4));
    gm_set_u8(R(3) + 17, (uint8_t)R(4));
    gm_set_u8(R(3) + 18, (uint8_t)R(4));
    gm_set_u8(R(3) + 19, (uint8_t)R(4));
    gm_set_u8(R(3) + 20, (uint8_t)R(0));
    gm_set_u8(R(3) + 21, (uint8_t)R(0));
}

/* 0x8086F3A0: not read further (by use): calls ni_6f320; fields + 0, + 12, + 16, + 20 */
static void ni_6f3a0(GM_CTX) {
    I2_FN(0x8086F3A0u);
    cr_cmp_u(ctx, 0, R(4), 0x4u);
    NV_R(31, NI_RO_9BC0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 20);
    R(0) = (int8_t)R(0);
    gm_set_u8(R(3) + 21, (uint8_t)R(0));
    gm_set_u8(R(3) + 20, (uint8_t)R(4));
    int skip_2 = 0;
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(0), 0x4u) >= 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            LFS(0, R(31) + 20);
            R(0) = 1;
            R(4) = 0;
            STFS(R(3) + 0, 0);
            STFS(R(3) + 4, 0);
            STFS(R(3) + 8, 0);
            gm_set_u8(R(3) + 16, (uint8_t)R(4));
            gm_set_u8(R(3) + 17, (uint8_t)R(0));
            gm_set_u8(R(3) + 19, (uint8_t)R(0));
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        if (CMPU(R(0), 0x4u) >= 0) {
            BL(0x8086F414u, hle_fn_2_101B70);
            skip_2 = 1;
        }
        if (!skip_2) {
            if (CMPS(R(4), R(0)) != 0) {
                R(0) = 1;
                gm_set_u8(R(3) + 18, (uint8_t)R(0));
                gm_set_u8(R(3) + 19, (uint8_t)R(0));
            }
        }
    }
    R(0) = gm_u8(R(30) + 16);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    LFS(2, R(30) + 12);
    LFS(1, R(31) + 28);
    LFS(0, R(31) + 0);
    FS(2, F(2) + F(1));
    LFS(1, R(30) + 0);
    STFS(R(30) + 12, 2);
    cr_fcmp(ctx, 0, F(2), F(0));
    FS(1, F(1) + F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 32);
        if (wm_fle(GM_PASS, 1, 0)) {
            FU(1) = FU(0);
            R(0) = 0;
            gm_set_u8(R(30) + 16, (uint8_t)R(0));
        }
    }
    STFS(R(30) + 0, 1);
    STFS(R(30) + FB_PARAM, 1);
    STFS(R(30) + FB_PROF_NAME, 1);
}

/* 0x8086F4A0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c (by use) */
static void ni_effect_f4a0(GM_CTX) {
    I2_FN(0x8086F4A0u);
    R(5) = R(4);
    R(6) = 0x80970000u;
    R(4) = 0;
    R(7) = 0;
    NV_R(31, R(3));
    R(3) = R(6) + 5892;
    R(6) = 0;
    BL(0x8086F4D0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(0) = 0;
    gm_set_u8(R(31) + 17, (uint8_t)R(0));
}

/* 0x8086F4F0: probably a sound at a position (startSound / holdSound); calls getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 20 (by use) */
static void ni_playSound_f4f0(GM_CTX) {
    I2_FN(0x8086F4F0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = gm_u8(R(3) + 20);
    R(3) = (int8_t)R(3);
    BL(0x8086F520u, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(29);
    R(3) = sp + 8;
    BL(0x8086F538u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = sp + 8;
    R(4) = 678;
    BL(0x8086F54Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(0) = 0;
    gm_set_u8(R(28) + 18, (uint8_t)R(0));
}

/* 0x8086F580: probably a sound at a position (startSound / holdSound); calls getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 21 (by use) */
static void ni_playSound_f580(GM_CTX) {
    I2_FN(0x8086F580u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = gm_u8(R(3) + 21);
    R(3) = (int8_t)R(3);
    BL(0x8086F5B0u, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(29);
    R(3) = sp + 8;
    BL(0x8086F5C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = sp + 8;
    R(4) = 679;
    BL(0x8086F5DCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(0) = 0;
    gm_set_u8(R(28) + 19, (uint8_t)R(0));
}

/* 0x8086F610: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls fn_8016A7F0, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A2A0 ..; fields + 116 (by use) */
static void ni_createModel_f610(GM_CTX) {
    I2_FN(0x8086F610u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, NI_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 84;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8086F654u, hle_fn_8016A7F0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 28;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 56;
    R(3) = R(3) + 4;
    BL(0x8086F66Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 112, R(3));
    R(3) = R(29) + 112;
    R(4) = R(31) + 72;
    BL(0x8086F67Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 116;
    R(4) = sp + 16;
    R(5) = R(29) + 84;
    R(6) = 804;
    R(7) = 1;
    R(8) = 0;
    BL(0x8086F6A0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 116;
    BL(0x8086F6A8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 116;
    R(4) = 127;
    R(5) = 134;
    BL(0x8086F6B8u, hle_fn_8016A2A0);
    R(3) = R(29) + 112;
    R(4) = R(31) + 72;
    BL(0x8086F6C4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + AC_POS_Z;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 84;
    R(7) = 0;
    R(8) = 1;
    BL(0x8086F6ECu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + AC_POS_Z;
    R(4) = R(29) + 116;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x8086F708u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(29) + 116);
    R(3) = R(29) + 116;
    R(4) = R(29) + AC_POS_Z;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086F720u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 84;
    BL(0x8086F728u, hle_fn_8016A8E0);
}

/* 0x8086F750: not read further (by use): calls ni_createModel_f610; fields + 28 */
static void ni_6f750(GM_CTX) {
    I2_FN(0x8086F750u);
    R(5) = 7;
    NV_R(31, R(3));
    R(4) = R(31);
    R(12) = gm_u32(R(3) + 28);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    R(3) = R(3) + 28;
    { ctx->lr = 0x8086F780u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8086F788u, hle_fn_2_101E60);
}

/* 0x8086F7A0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, PSMTXConcat_801C0540, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, fn_8000D500 ..; fields + 56, + 58, + 180, + 224, + 228 (by use) */
static void ni_calcModel_f7a0(GM_CTX) {
    I2_FN(0x8086F7A0u);
    gptr sp = gm_frame_sp;
    LFS(3, R(4) + 0);
    R(0) = 0;
    LFS(2, R(4) + 4);
    NV_R(31, NI_RO_9BC0);
    LFS(1, R(4) + 8);
    NV_R(30, R(5));
    LFS(4, R(31) + 0);
    NV_R(29, R(4));
    LFS(0, R(31) + 32);
    NV_R(28, R(3));
    LFS(5, R(3) + AC_SCALE_Y);
    STFS(R(3) + 32, 3);
    STFS(R(3) + 36, 2);
    STFS(R(3) + 40, 1);
    STFS(R(3) + 44, 5);
    STFS(R(3) + 48, 4);
    STFS(R(3) + 52, 4);
    st16(base, (R(3) + 56), R(0));
    st16(base, (R(3) + 58), R(5));
    STFS(R(3) + 60, 0);
    STFS(R(3) + 64, 0);
    { uint32_t ea_ = R(3) + 28; R(12) = ld32(base, ea_); R(3) = ea_; }
    STFS(sp + 20, 5);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 24, 4);
    STFS(sp + 28, 4);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086F830u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + AC_POS_Z);
    R(3) = R(28) + AC_POS_Z;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086F844u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = 0x809A0000u;
    R(0) = gm_u8(NI_BSS_D0E8);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x809A0000u;
        LFS(1, R(31) + 60);
        R(3) = R(4) - 12052;
        LFS(0, R(31) + 32);
        R(0) = 1;
        STFS(NI_BSS_D0EC, 1);
        STFS(R(3) + 4, 1);
        STFS(R(3) + 8, 0);
        gm_set_u8(R(5) - 12056, (uint8_t)R(0));
    }
    LFS(2, R(29) + 4);
    R(3) = sp + 128;
    LFS(1, R(29) + 0);
    LFS(3, R(31) + 64);
    BL(0x8086F88Cu, PSMTXTrans_801C0BD0);
    R(0) = (uint32_t)-(int32_t)R(30);
    st16(base, sp + 8, R(0));
    R(3) = sp + 128;
    R(4) = sp + 8;
    BL(0x8086F8A0u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, sp + 20);
    R(3) = sp + 80;
    LFS(2, sp + 24);
    LFS(3, sp + 28);
    BL(0x8086F8B4u, PSMTXTrans_801C0BD0);
    R(3) = sp + 128;
    R(4) = sp + 80;
    R(5) = R(3);
    BL(0x8086F8C4u, PSMTXConcat_801C0540);
    LFS(2, R(31) + 0);
    R(3) = sp + 32;
    LFS(1, R(31) + 68);
    FU(3) = FU(2);
    BL(0x8086F8D8u, PSMTXTrans_801C0BD0);
    R(3) = sp + 128;
    R(4) = sp + 32;
    R(5) = R(3);
    BL(0x8086F8E8u, PSMTXConcat_801C0540);
    R(3) = R(28) + 116;
    R(4) = sp + 128;
    BL(0x8086F8F4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(28) + 116;
    R(4) = NI_BSS_D0EC;
    BL(0x8086F904u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = sp + 16;
    R(4) = R(28) + 116;
    R(5) = 0;
    R(6) = 2;
    BL(0x8086F918u, fn_8000D500);
    R(0) = gm_u8(R(28) + AC_SCALE_Z);
    R(3) = R(28) + 116;
    gm_set_u8(sp + 19, (uint8_t)R(0));
    R(6) = sp + 12;
    R(4) = 0;
    R(5) = 2;
    R(0) = gm_u32(sp + 16);
    R(7) = 0;
    gm_set_u32(sp + 12, R(0));
    BL(0x8086F940u, hle_fn_801685E0);
}

/* 0x8086F960: not read further (by use): no calls; fields + 28, + 116 */
static void ni_6f960(GM_CTX) {
    I2_FN(0x8086F960u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 28);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 28;
    { ctx->lr = 0x8086F988u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 116);
    R(3) = R(31) + 116;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086F99Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8086F9B0: not read further (by use): no calls */
static void ni_6f9b0(GM_CTX) {
    R(0) = 255;
    gm_set_u8(R(3) + 0, (uint8_t)R(0));
    gm_set_u8(R(3) + 1, (uint8_t)R(0));
}

/* 0x8086F9C0: not read further (by use): no calls */
static void ni_6f9c0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 0, (uint8_t)R(4));
    gm_set_u8(R(3) + 1, (uint8_t)R(4));
    gm_set_u8(R(3) + 2, (uint8_t)R(0));
}

/* 0x8086F9E0: not read further (by use): no calls; fields + 0 */
static void ni_6f9e0(GM_CTX) {
    R(0) = gm_u8(R(3) + 0);
    if (CMPU(R(0), 0x5u) < 0) {
        R(3) = 1;
        return;
    }
    R(3) = gm_u8(R(3) + 1);
    R(0) = R(3) - 5;
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8086FA10: not read further (by use): calls ni_6f9e0, fn_800D81D0; fields + 0, + 1, + 2 */
static void ni_6fa10(GM_CTX) {
    I2_FN(0x8086FA10u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x8086FA30u, hle_fn_2_102230);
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
        R(0) = ((int32_t)R(3) * 144);
        R(3) = 0x80940000u;
        LFS(1, F_M0_5);
        R(3) = R(30) + R(0);
        BL(0x8086FA68u, hle_fn_800D81D0);
    } else {
        if (CMPU(R(3), 0x5u) < 0) {
            R(0) = ((int32_t)R(3) * 144);
            R(3) = 0x80940000u;
            LFS(1, F_M0_5);
            R(3) = R(30) + R(0);
            BL(0x8086FA88u, hle_fn_800D81D0);
        }
        R(0) = gm_u8(R(31) + 1);
        if (CMPU(R(0), 0x5u) < 0) {
            R(0) = ((int32_t)R(0) * 144);
            R(3) = 0x80940000u;
            LFS(1, F_M0_5);
            R(3) = R(30) + R(0);
            BL(0x8086FAA8u, hle_fn_800D81D0);
        }
    }
    R(3) = gm_u8(R(31) + 0);
    if (CMPU(R(3), 0x5u) < 0) {
        R(0) = R(3) + 1;
        gm_set_u8(R(31) + 0, (uint8_t)R(0));
    }
    R(3) = gm_u8(R(31) + 1);
    if (CMPU(R(3), 0x5u) < 0) {
        R(0) = R(3) - 1;
        gm_set_u8(R(31) + 1, (uint8_t)R(0));
    }
    R(0) = 4;
    gm_set_u8(R(31) + 2, (uint8_t)R(0));
    R(3) = gm_u8(R(31) + 2);
    R(0) = R(3) - 1;
    gm_set_u8(R(31) + 2, (uint8_t)R(0));
}

/* 0x8086FB00: not read further (by use): calls showFukidashi__8dGameComFii; fields + 0 */
static void ni_6fb00(GM_CTX) {
    I2_FN(0x8086FB00u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(4);
        R(4) = 21;
        BL(0x8086FB2Cu, showFukidashi__8dGameComFii_800B3600);
        R(0) = 1;
        gm_set_u8(R(31) + 0, (uint8_t)R(0));
    }
}

/* 0x8086FB50: not read further (by use): calls hideFukidashiTemporarily__8dGameComFiii; fields + 0 */
static void ni_6fb50(GM_CTX) {
    I2_FN(0x8086FB50u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(4);
        R(4) = 21;
        R(5) = 0;
        BL(0x8086FB80u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
        R(0) = 0;
        gm_set_u8(R(31) + 0, (uint8_t)R(0));
    }
}

/* 0x8086FBA0: not read further (by use): no calls */
static void ni_6fba0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 0, (uint8_t)R(0));
    gm_set_u8(R(3) + 1, (uint8_t)R(0));
}

/* 0x8086FBB0: not read further (by use): calls hideFukidashiForLevel__8dGameComFiii, ni_6fb00, ni_6fb50; fields + 1 */
static void ni_6fbb0(GM_CTX) {
    I2_FN(0x8086FBB0u);
    NV_R(31, R(3));
    R(8) = gm_u8(R(3) + 1);
    if (CMPU(R(8), 0x2u) >= 0) {
        return;
    }
    if (CMPS(R(4), R(5)) == 0) {
        if (CMPS(R(7), 0) != 0) {
            R(0) = R(8) + 1;
            gm_set_u8(R(3) + 1, (uint8_t)R(0));
            if (CMPU(R(0), 0x2u) >= 0) {
                R(3) = R(4);
                R(4) = 21;
                R(5) = 0;
                BL(0x8086FC00u, hideFukidashiForLevel__8dGameComFiii_800B3720);
                R(0) = 0;
                gm_set_u8(R(31) + 0, (uint8_t)R(0));
                return;
            }
        }
    }
    if (CMPS(R(6), 0) != 0) {
        if (CMPS(R(4), R(5)) == 0) {
            R(3) = R(31);
            BL(0x8086FC28u, hle_fn_2_102350);
            return;
        }
    }
    R(3) = R(31);
    BL(0x8086FC34u, hle_fn_2_1023A0);
}

/* 0x8086FC50: not read further (by use): calls PSMTXCopy_801C0500, PSMTXTrans_801C0BD0, PSMTXConcat_801C0540, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, PSMTXScale_801C0C60; fields + 4 */
static void ni_6fc50(GM_CTX) {
    I2_FN(0x8086FC50u);
    gptr sp = gm_frame_sp;
    R(6) = NI_RO_9C0C;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(7) = gm_u32(R(3) + FB_PARAM);
    R(3) = R(6) + 5;
    NV_R(31, R(7) + 1860);
    for (;;) {
        R(0) = gm_u8(R(6) + 0);
        if (CMPU(R(4), R(0)) == 0) {
            { uint32_t a_ = sp; R(4) = a_ + 0xD8u; ctx->xer_ca = R(4) < a_; }
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(5) + 0);
                BL(0x8086FCA4u, PSMTXCopy_801C0500);
            }
            R(3) = 0x80940000u;
            LFS(2, R(31) + 44);
            LFS(1, F_0_9BC0);
            R(3) = sp + 72;
            FU(3) = FU(1);
            BL(0x8086FCBCu, PSMTXTrans_801C0BD0);
            R(3) = sp + 216;
            R(4) = sp + 72;
            R(5) = R(3);
            BL(0x8086FCCCu, PSMTXConcat_801C0540);
            R(0) = (int16_t)ld16(base, (R(31) + 26));
            R(3) = sp + 216;
            st16(base, sp + 16, R(0));
            R(4) = sp + 16;
            BL(0x8086FCE0u, hle_applyRotationX__4mMtxFPs);
            R(0) = (int16_t)ld16(base, (R(31) + 52));
            R(3) = sp + 216;
            st16(base, sp + 12, R(0));
            R(4) = sp + 12;
            BL(0x8086FCF4u, hle_applyRotationZ__4mMtxFPs);
            R(4) = gm_u32(R(30) + 0);
            R(3) = sp + 216;
            BL(0x8086FD00u, PSMTXCopy_801C0500);
            return;
        }
        R(6) = R(6) + 1;
        NV_R(31, R(31) + 144);
        if (CMPU(R(6), R(3)) >= 0) break;
        GM_LOOP();
    }
    if (CMPU(R(4), 0x3u) == 0) {
        R(0) = gm_u8(R(7) + 3592);
        if (CMPS(R(0), 0) == 0) {
            return;
        }
        R(0) = (int16_t)ld16(base, (R(7) + 3588));
        { uint32_t a_ = sp; R(4) = a_ + 0xA8u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        R(3) = (int16_t)ld16(base, (R(7) + 1912));
        R(6) = (uint32_t)-(int32_t)R(0);
        R(0) = (int16_t)ld16(base, (R(7) + 260));
        NV_R(31, (int16_t)R(6));
        NV_R(31, R(31) - R(3));
        NV_R(31, R(31) - R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x8086FD54u, PSMTXCopy_801C0500);
        }
        st16(base, sp + 8, R(31));
        R(3) = sp + 168;
        R(4) = sp + 8;
        BL(0x8086FD64u, hle_applyRotationZ__4mMtxFPs);
        R(4) = gm_u32(R(30) + 0);
        R(3) = sp + 168;
        BL(0x8086FD70u, PSMTXCopy_801C0500);
        return;
    }
    if (CMPU(R(4), 0x2u) == 0) {
        { uint32_t a_ = sp; R(4) = a_ + 0x78u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x8086FD8Cu, PSMTXCopy_801C0500);
        }
        R(4) = gm_u32(R(29) + FB_PARAM);
        R(3) = sp + 24;
        LFS(1, R(4) + 2580);
        LFS(2, R(4) + 2584);
        LFS(3, R(4) + 2588);
        BL(0x8086FDA4u, PSMTXScale_801C0C60);
        R(3) = sp + 120;
        R(4) = sp + 24;
        R(5) = R(3);
        BL(0x8086FDB4u, PSMTXConcat_801C0540);
        R(4) = gm_u32(R(30) + 0);
        R(3) = sp + 120;
        BL(0x8086FDC0u, PSMTXCopy_801C0500);
    }
}

/* 0x8086FDE0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1144 (by use) */
static void ni_createModel_fde0(GM_CTX) {
    I2_FN(0x8086FDE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, NI_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1112;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8086FE24u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 84;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 112;
    R(3) = R(3) + 4;
    BL(0x8086FE3Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1140, R(3));
    R(3) = R(28) + 1140;
    R(4) = R(31) + 112;
    BL(0x8086FE4Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 1144;
    R(4) = sp + 32;
    R(5) = R(28) + 1112;
    R(6) = 815;
    R(7) = 1;
    R(8) = 0;
    BL(0x8086FE70u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1144;
    BL(0x8086FE78u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1140;
    R(4) = R(31) + 112;
    BL(0x8086FE84u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1208;
    R(4) = sp + 28;
    gm_set_u32(sp + 28, R(29));
    R(5) = sp + 24;
    R(6) = R(28) + 1112;
    R(7) = 0;
    R(8) = 1;
    BL(0x8086FEACu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 44, R(30));
    R(3) = R(28) + 1208;
    R(4) = R(28) + 1144;
    R(5) = sp + 44;
    R(6) = 0;
    R(7) = 1;
    BL(0x8086FEC8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1144);
    R(3) = R(28) + 1144;
    R(4) = R(28) + 1208;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086FEE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1140;
    R(4) = R(31) + 128;
    BL(0x8086FEECu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1252;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(29));
    R(5) = sp + 16;
    R(6) = R(28) + 1112;
    R(7) = 0;
    R(8) = 1;
    BL(0x8086FF14u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 40, R(30));
    R(3) = R(28) + 1252;
    R(4) = R(28) + 1144;
    R(5) = sp + 40;
    R(6) = 0;
    R(7) = 1;
    BL(0x8086FF30u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(28) + 1144);
    R(3) = R(28) + 1144;
    R(4) = R(28) + 1252;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086FF48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, 0x80940000u);
    R(3) = R(28) + 1252;
    LFS(1, F_0_9BC0);
    R(4) = 0;
    BL(0x8086FF5Cu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(28) + 1140;
    R(4) = R(31) + 128;
    BL(0x8086FF68u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1296;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(29));
    R(5) = sp + 8;
    R(6) = R(28) + 1112;
    R(7) = 0;
    R(8) = 1;
    BL(0x8086FF90u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(sp + 36, R(31));
    R(3) = R(28) + 1296;
    R(4) = R(28) + 1144;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 1;
    BL(0x8086FFACu, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(28) + 1144);
    R(3) = R(28) + 1144;
    R(4) = R(28) + 1296;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8086FFC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) - 25664);
    R(3) = R(28) + 1296;
    R(4) = 0;
    BL(0x8086FFD4u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = R(28) + 1112;
    BL(0x8086FFDCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80870000: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ni_calcModel_0(GM_CTX) {
    I2_FN(0x80870000u);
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
    BL(0x80870054u, hle_fn_80064AF0);
    LFS(1, sp + 20);
    R(3) = R(31) + 124;
    LFS(2, sp + 24);
    LFS(3, sp + 28);
    BL(0x80870068u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 16);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8087007Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1144;
    R(4) = R(31) + 124;
    BL(0x80870088u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1144;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80870094u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1144;
    R(4) = 0;
    BL(0x808700A0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808700C0: not read further (by use): no calls; fields + 172, + 176, + 180 */
static void ni_700c0(GM_CTX) {
    I2_FN(0x808700C0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = NI_DATA_1788;
    LFS(0, F_105);
    R(6) = sp + 8;
    LFS(3, R(3) + AC_POS_X);
    R(5) = 0;
    LFS(1, R(3) + AC_POS_Z);
    R(7) = 0;
    LFS(2, R(3) + AC_POS_Y);
    FS(0, F(3) + F(0));
    STFS(sp + 12, 2);
    R(8) = 0;
    STFS(sp + 16, 1);
    STFS(sp + 8, 0);
    { uint32_t ea_ = R(3) + 2652; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80870118u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80870130: not read further (by use): calls ni_6f2a0 */
static void ni_70130(GM_CTX) {
    I2_FN(0x80870130u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3) + 1860);
    R(4) = NI_RO_9C18;
    NV_R(24, R(3) + 2580);
    LFS(31, R(4) + 16);
    NV_R(26, 128);
    LFS(30, R(4) + 20);
    NV_R(27, 768);
    LFS(29, R(4) + 24);
    NV_R(28, 64);
    LFS(28, R(4) + 28);
    NV_R(29, 32);
    LFS(27, R(4) + 32);
    NV_R(30, 2);
    LFS(26, R(4) + 36);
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
        BL(0x808701F0u, hle_fn_2_101AF0);
        NV_R(25, R(25) + 144);
        if (CMPU(R(25), R(24)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80870250: not read further (by use): calls fn_80088E80 */
static void ni_70250(GM_CTX) {
    I2_FN(0x80870250u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3) + 1860);
    R(4) = NI_RO_9C18;
    NV_R(24, R(3) + 2580);
    LFS(31, R(4) + 16);
    NV_R(26, 128);
    LFS(30, R(4) + 20);
    NV_R(27, 768);
    LFS(29, R(4) + 24);
    NV_R(28, 64);
    LFS(28, R(4) + 28);
    NV_R(29, 32);
    LFS(27, R(4) + 32);
    NV_R(30, 2);
    LFS(26, R(4) + 36);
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
        BL(0x80870310u, fn_80088E80);
        NV_R(25, R(25) + 144);
        if (CMPU(R(25), R(24)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80870370: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, ni_6f2f0 */
static void ni_70370(GM_CTX) {
    I2_FN(0x80870370u);
    gptr sp = gm_frame_sp;
    R(4) = NI_RO_9C18;
    LFS(31, R(4) + 40);
    NV_R(31, NI_RO_9C0C);
    NV_R(30, R(31) + 5);
    NV_R(29, R(3) + 1860);
    NV_R(28, R(3));
    for (;;) {
        R(4) = gm_u8(R(31) + 0);
        R(3) = R(28) + 1144;
        R(5) = sp + 24;
        BL(0x808703C4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = sp + 24;
        R(4) = sp + 8;
        BL(0x808703D0u, hle_fn_8016F130);
        FU(1) = FU(31);
        R(3) = R(29);
        R(4) = sp + 8;
        BL(0x808703E0u, hle_fn_2_101B40);
        NV_R(31, R(31) + 1);
        NV_R(29, R(29) + 144);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80870420: not read further (by use): no calls */
static void ni_70420(GM_CTX) {
    I2_FN(0x80870420u);
    NV_R(31, R(3) + 1860);
    NV_R(30, R(3) + 2580);
    for (;;) {
        R(12) = gm_u32(R(31) + 116);
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80870450u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 144);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80870480: not read further (by use): calls ni_6f9b0 */
static void ni_70480(GM_CTX) {
    I2_FN(0x80870480u);
    NV_R(31, R(3) + 2604);
    NV_R(30, R(3) + 2652);
    for (;;) {
        R(3) = R(31);
        BL(0x808704A4u, hle_fn_2_102200);
        NV_R(31, R(31) + 3);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808704D0: not read further (by use): calls ni_6fa10 */
static void ni_704d0(GM_CTX) {
    I2_FN(0x808704D0u);
    NV_R(31, R(3) + 2604);
    NV_R(30, R(3) + 2652);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(31);
        R(4) = R(29) + 1860;
        BL(0x80870500u, hle_fn_2_102260);
        NV_R(31, R(31) + 3);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80870530: probably a sound at a position (startSound / holdSound); calls ni_6f9e0, ni_6f9c0, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ni_playSound_530(GM_CTX) {
    I2_FN(0x80870530u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 2604);
    NV_R(30, R(3) + 2652);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x80870564u, hle_fn_2_102230);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            R(4) = R(29);
            BL(0x80870578u, hle_fn_2_102210);
        } else {
            NV_R(31, R(31) + 3);
            if (CMPU(R(31), R(30)) < 0) { GM_LOOP(); continue; }
        }
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(28) + AC_POS_X;
        BL(0x8087059Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 682;
        R(6) = 0;
        BL(0x808705B0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        return;
    }
}

/* 0x808705D0: not read further (by use): calls init__21RideableActorColliderFP13dStageActor_cffff */
static void ni_705d0(GM_CTX) {
    I2_FN(0x808705D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(24, R(3));
    NV_R(26, R(3) + 2948);
    NV_R(25, R(3) + 3500);
    NV_R(30, 10);
    NV_R(31, 4);
    NV_R(27, 0x80430000u);
    NV_R(28, 3);
    NV_R(29, 0x80940000u);
    for (;;) {
        LFS(1, R(29) - 25664);
        R(3) = R(26);
        R(0) = gm_u8(R(27) - 25304);
        R(4) = R(24);
        gm_set_u8(R(26) + 74, (uint8_t)R(0));
        FU(2) = FU(1);
        FU(3) = FU(1);
        FU(4) = FU(1);
        gm_set_u8(R(26) + 69, (uint8_t)R(28));
        BL(0x8087062Cu, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
        gm_set_u8(R(26) + 71, (uint8_t)R(30));
        gm_set_u32(R(26) + 60, R(31));
        NV_R(26, R(26) + 92);
        if (CMPU(R(26), R(25)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80870660: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, setPosition__21RideableActorColliderFP7Point2dP7Point2d; fields + 172, + 176, + 180 */
static void ni_70660(GM_CTX) {
    I2_FN(0x80870660u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 240;
    LFS(0, R(3) + AC_POS_Y);
    NV_R(31, NI_RO_9BC0);
    LFS(3, R(3) + AC_POS_Z);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    LFS(1, R(31) + 160);
    LFS(0, R(3) + AC_POS_X);
    FU(3) = FU(3) ^ 0x8000000000000000ull;
    NV_R(27, R(3));
    NV_R(30, R(31) + 76);
    FS(1, F(1) + F(2));
    STFS(sp + 80, 3);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(5) = sp + 160;
    STFS(sp + 76, 1);
    R(4) = 1;
    STFS(sp + 72, 0);
    R(3) = R(3) + 1144;
    BL(0x808706D8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 160;
    R(4) = sp + 96;
    BL(0x808706E4u, hle_fn_8016F130);
    LFS(1, sp + 96);
    R(3) = R(27) + 2948;
    LFS(0, sp + 72);
    R(4) = sp + 48;
    LFS(2, sp + 100);
    R(5) = sp + 40;
    FS(4, F(1) + F(0));
    LFS(1, sp + 76);
    LFS(0, R(31) + 164);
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
    BL(0x8087074Cu, setPosition__21RideableActorColliderFP7Point2dP7Point2d_800DB590);
    LFS(1, sp + 56);
    NV_R(28, R(30) + 5);
    LFS(0, sp + 60);
    NV_R(29, R(27) + 3040);
    STFS(sp + 64, 1);
    NV_R(30, R(30) + 1);
    LFS(29, sp + 72);
    STFS(sp + 68, 0);
    LFS(30, sp + 76);
    LFS(31, sp + 80);
    for (;;) {
        R(4) = gm_u8(R(30) + 0);
        R(3) = R(27) + 1144;
        R(5) = sp + 112;
        BL(0x80870784u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = sp + 112;
        R(4) = sp + 84;
        BL(0x80870790u, hle_fn_8016F130);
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
        BL(0x808707E4u, setPosition__21RideableActorColliderFP7Point2dP7Point2d_800DB590);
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
    LFS(0, R(31) + 164);
    R(4) = sp + 16;
    STFS(sp + 16, 3);
    R(5) = sp + 8;
    FS(0, F(1) + F(0));
    STFS(sp + 20, 2);
    STFS(sp + 56, 0);
    STFS(sp + 8, 0);
    STFS(sp + 12, 2);
    BL(0x80870834u, setPosition__21RideableActorColliderFP7Point2dP7Point2d_800DB590);
    R(11) = sp + 240;
}

/* 0x80870870: not read further (by use): calls addToList__13BasicColliderFv */
static void ni_70870(GM_CTX) {
    I2_FN(0x80870870u);
    NV_R(31, R(3) + 2948);
    NV_R(30, R(3) + 3500);
    for (;;) {
        R(3) = R(31);
        BL(0x80870894u, addToList__13BasicColliderFv_800DAE80);
        NV_R(31, R(31) + 92);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808708C0: not read further (by use): no calls */
static void ni_708c0(GM_CTX) {
    I2_FN(0x808708C0u);
    NV_R(31, R(3) + 2948);
    NV_R(30, R(3) + 3500);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x808708F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 92);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80870920: not read further (by use): calls fn_800DAED0 */
static void ni_70920(GM_CTX) {
    I2_FN(0x80870920u);
    NV_R(31, R(3) + 2948);
    NV_R(30, R(3) + 3500);
    for (;;) {
        R(3) = R(31);
        BL(0x80870944u, fn_800DAED0);
        NV_R(31, R(31) + 92);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80870970: not read further (by use): calls getPlayer__9daPyMng_cFi, setFrameForEntry__Q23m3d11anmTexPat_cFfi, ni_6f3a0; fields + 1072 */
static void ni_70970(GM_CTX) {
    I2_FN(0x80870970u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(31, F_0_9BC0);
    NV_R(30, R(3));
    NV_R(31, gm_u8(R(3) + 1072));
    NV_R(31, (int8_t)R(31));
    if (CMPU(R(31), 0x4u) < 0) {
        R(3) = R(31);
        BL(0x808709B0u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(3) + 5332);
            if (CMPU(R(3), 0x4u) < 0) {
                R(4) = R(3) + 1;
                R(0) = 0x43300000u;
                R(3) = 0x80940000u;
                gm_set_u32(sp + 12, R(4));
                { uint32_t ea_ = (R(3) - 25496); FU(1) = ld64(base, ea_); }
                gm_set_u32(sp + 8, R(0));
                { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                FS(31, F(0) - F(1));
            }
        }
    }
    FU(1) = FU(31);
    R(3) = R(30) + 1208;
    R(4) = 0;
    BL(0x808709F4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = R(31);
    R(3) = R(30) + 2580;
    BL(0x80870A00u, hle_fn_2_101BF0);
}

/* 0x80870A20: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, ni_effect_f4a0, ni_playSound_f4f0, ni_playSound_f580; fields + 2597, + 2598, + 2599 */
static void ni_70a20(GM_CTX) {
    I2_FN(0x80870A20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2597);
    if (CMPS(R(0), 0) != 0) {
        R(5) = sp + 144;
        R(4) = 2;
        R(3) = R(3) + 1144;
        BL(0x80870A50u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = sp + 144;
        R(4) = sp + 32;
        BL(0x80870A5Cu, hle_fn_8016F130);
        R(3) = R(31) + 2580;
        R(4) = sp + 32;
        BL(0x80870A68u, hle_fn_2_101CF0);
    }
    R(0) = gm_u8(R(31) + 2598);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 1144;
        R(5) = sp + 96;
        R(4) = 3;
        BL(0x80870A84u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = sp + 96;
        R(4) = sp + 20;
        BL(0x80870A90u, hle_fn_8016F130);
        R(3) = R(31) + 2580;
        R(4) = sp + 20;
        BL(0x80870A9Cu, hle_fn_2_101D40);
    }
    R(0) = gm_u8(R(31) + 2599);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 1144;
        R(5) = sp + 48;
        R(4) = 3;
        BL(0x80870AB8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = sp + 48;
        R(4) = sp + 8;
        BL(0x80870AC4u, hle_fn_8016F130);
        R(3) = R(31) + 2580;
        R(4) = sp + 8;
        BL(0x80870AD0u, hle_fn_2_101DD0);
    }
}

/* 0x80870AF0: probably an animation bound (bind / bindAnim); calls GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1144, + 3592 (by use) */
static void ni_setAnim_af0(GM_CTX) {
    I2_FN(0x80870AF0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 3592);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
    } else {
        NV_R(31, 0x80970000u);
        R(3) = R(3) + 1140;
        R(4) = R(31) + 6008;
        BL(0x80870B2Cu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(30) + 1252;
        R(4) = R(30) + 1144;
        R(5) = sp + 12;
        R(6) = 0;
        R(7) = 1;
        BL(0x80870B48u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        R(12) = gm_u32(R(30) + 1144);
        R(3) = R(30) + 1144;
        R(4) = R(30) + 1252;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80870B60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + 1140;
        R(4) = R(31) + 6008;
        BL(0x80870B6Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1296;
        R(4) = R(30) + 1144;
        R(5) = sp + 8;
        R(6) = 0;
        R(7) = 1;
        BL(0x80870B88u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
        R(12) = gm_u32(R(30) + 1144);
        R(3) = R(30) + 1144;
        R(4) = R(30) + 1296;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80870BA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        R(0) = 0;
        gm_set_u8(R(30) + 3592, (uint8_t)R(3));
        R(3) = 1;
        gm_set_u8(R(30) + 3593, (uint8_t)R(0));
    }
}

/* 0x80870BD0: probably an animation bound (bind / bindAnim); calls GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii, setFrameForEntry__Q23m3d11anmTexSrt_cFfi, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii, setFrameForEntry__Q23m3d8anmClrFfi; fields + 1144, + 3592 (by use) */
static void ni_setAnim_bd0(GM_CTX) {
    I2_FN(0x80870BD0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 3592);
    if (CMPS(R(0), 0) != 0) {
        NV_R(30, 0x80970000u);
        R(3) = R(3) + 1140;
        R(4) = R(30) + 6008;
        BL(0x80870C08u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(29) + 1252;
        R(4) = R(29) + 1144;
        R(5) = sp + 12;
        R(6) = 0;
        R(7) = 1;
        BL(0x80870C24u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        R(12) = gm_u32(R(29) + 1144);
        R(3) = R(29) + 1144;
        R(4) = R(29) + 1252;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80870C3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, 0x80940000u);
        R(3) = R(29) + 1252;
        LFS(1, F_0_9BC0);
        R(4) = 0;
        BL(0x80870C50u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
        R(3) = R(29) + 1140;
        R(4) = R(30) + 6008;
        BL(0x80870C5Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1296;
        R(4) = R(29) + 1144;
        R(5) = sp + 8;
        R(6) = 0;
        R(7) = 1;
        BL(0x80870C78u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
        R(12) = gm_u32(R(29) + 1144);
        R(3) = R(29) + 1144;
        R(4) = R(29) + 1296;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80870C90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) - 25664);
        R(3) = R(29) + 1296;
        R(4) = 0;
        BL(0x80870CA0u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(3) = 0;
        R(0) = -1;
        gm_set_u8(R(29) + 3592, (uint8_t)R(3));
        gm_set_u8(R(29) + 1072, (uint8_t)R(0));
    }
}

/* 0x80870CD0: probably an animation bound (bind / bindAnim); calls isEntryAnimationDone__Q23m3d11anmTexSrt_cFi, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1144, + 1296, + 3592, + 3593 (by use) */
static void ni_setAnim_cd0(GM_CTX) {
    I2_FN(0x80870CD0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 3592);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 1252; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80870D04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1296);
        R(3) = R(30) + 1296;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80870D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(30) + 3593);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30) + 1252;
            R(4) = 0;
            BL(0x80870D30u, hle_isEntryAnimationDone__Q23m3d11anmTexSrt_cFi);
            if (CMPS(R(3), 0) != 0) {
                NV_R(31, 0x80970000u);
                R(3) = R(30) + 1140;
                R(4) = R(31) + 6036;
                BL(0x80870D48u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 12, R(3));
                R(3) = R(30) + 1252;
                R(4) = R(30) + 1144;
                R(5) = sp + 12;
                R(6) = 0;
                R(7) = 0;
                BL(0x80870D64u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
                R(12) = gm_u32(R(30) + 1144);
                R(3) = R(30) + 1144;
                R(4) = R(30) + 1252;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80870D7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(30) + 1140;
                R(4) = R(31) + 6036;
                BL(0x80870D88u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 8, R(3));
                R(3) = R(30) + 1296;
                R(4) = R(30) + 1144;
                R(5) = sp + 8;
                R(6) = 0;
                R(7) = 0;
                BL(0x80870DA4u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
                R(12) = gm_u32(R(30) + 1144);
                R(3) = R(30) + 1144;
                R(4) = R(30) + 1296;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80870DBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 1;
                gm_set_u8(R(30) + 3593, (uint8_t)R(0));
            }
        }
    }
}

/* 0x80870DE0: not read further (by use): calls ni_setAnim_af0, ni_6f750 */
static void ni_70de0(GM_CTX) {
    I2_FN(0x80870DE0u);
    R(5) = -1;
    R(0) = R(4) - 1;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    NV_R(29, R(3));
    gm_set_u8(R(3) + 3598, (uint8_t)R(4));
    gm_set_u8(R(3) + 1072, (uint8_t)R(5));
    int skip_3 = 0;
    if (!CR_BIT(ctx, 1)) {
        R(4) = D_80429D18;
        R(0) = gm_u8(R(4) + 1);
        if (CMPS(R(0), 0) == 0) {
            skip_3 = 1;
        }
        if (!skip_3) {
            R(4) = 0x80430000u;
            R(5) = 0x80430000u;
            R(6) = gm_u32(SWITCHFLAGMNG_P);
            R(4) = R(5) - 25312;
            R(0) = gm_u32(D_80429D20);
            R(5) = gm_u32(R(6) + 0);
            R(6) = gm_u32(R(6) + 4);
            R(4) = gm_u32(R(4) + 4);
            R(0) = R(5) & R(0);
            R(4) = R(6) & R(4);
            R(0) = R(4) | R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                skip_3 = 1;
            }
            if (!skip_3) {
                BL(0x80870E64u, hle_fn_2_103340);
                skip_3 = 1;
            }
        }
    }
    if (!skip_3) {
        BL(0x80870E6Cu, hle_fn_2_103340);
    }
    NV_R(30, R(29) + 1396);
    R(3) = NI_RO_9C18;
    NV_R(29, R(29) + 1860);
    LFS(31, R(3) + 12);
    NV_R(31, 40);
    for (;;) {
        STFS(R(30) + 224, 31);
        R(3) = R(30);
        gm_set_u8(R(30) + 228, (uint8_t)R(31));
        BL(0x80870E94u, hle_fn_2_101FA0);
        NV_R(30, R(30) + 232);
        if (CMPU(R(30), R(29)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80870ED0: not read further (by use): calls ni_setAnim_cd0, ni_setAnim_af0, ni_setAnim_bd0; fields + 856, + 860, + 3598 */
static void ni_70ed0(GM_CTX) {
    I2_FN(0x80870ED0u);
    NV_R(31, -1);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 3598);
    if (CMPU(R(0), 0x1u) == 0) {
        NV_R(29, 0x80430000u);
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
            R(3) = R(30);
            BL(0x80870FB0u, hle_fn_2_103520);
            R(3) = R(31);
            return;
        }
        BL(0x80870F28u, hle_fn_2_103340);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            BL(0x80870FB0u, hle_fn_2_103520);
            R(3) = R(31);
            return;
        }
        R(3) = gm_u32(R(29) - 24456);
        R(0) = gm_u8(R(3) + 1736);
        R(0) = (int8_t)R(0);
        if (CMPU(R(0), 0x4u) >= 0) {
            R(3) = R(30);
            BL(0x80870FB0u, hle_fn_2_103520);
            R(3) = R(31);
            return;
        }
        NV_R(31, R(0));
        R(3) = R(30);
        BL(0x80870FB0u, hle_fn_2_103520);
        R(3) = R(31);
        return;
    }
    if (CMPU(R(0), 0x2u) == 0) {
        NV_R(29, 0x80430000u);
        R(0) = gm_u32(R(3) + 856);
        R(6) = gm_u32(SWITCHFLAGMNG_P);
        R(4) = gm_u32(R(3) + 860);
        R(5) = gm_u32(R(6) + 0);
        R(6) = gm_u32(R(6) + 4);
        R(0) = R(5) & R(0);
        R(4) = R(6) & R(4);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80870F80u, hle_fn_2_103340);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(29) - 24456);
                R(0) = gm_u8(R(3) + 1736);
                R(0) = (int8_t)R(0);
                if (CMPU(R(0), 0x4u) < 0) {
                    NV_R(31, R(0));
                }
            }
        } else {
            BL(0x80870FA8u, hle_fn_2_103420);
        }
    }
    R(3) = R(30);
    BL(0x80870FB0u, hle_fn_2_103520);
    R(3) = R(31);
}

/* 0x80870FD0: not read further (by use): calls fn_80043F10, testFlag__10daPlBase_cFi, setFlag__10daPlBase_cFi, fn_800440C0 */
static void ni_70fd0(GM_CTX) {
    I2_FN(0x80870FD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    cr_cmp_u(ctx, 0, R(5), 0x4u);
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(29, 0);
    if (CR_BIT(ctx, 0)) {
        R(0) = 1;
        R(4) = R(5) & 0xFFu;
        { uint32_t s_ = R(5) & 63; R(29) = s_ > 31 ? 0 : R(0) << s_; }
        BL(0x80871008u, fn_80043F10);
    }
    NV_R(28, R(24) + 2948);
    NV_R(27, R(24) + 3500);
    NV_R(31, 1);
    for (;;) {
        NV_R(26, gm_u32(R(28) + 16));
        for (;;) {
            if (CMPS(R(26), 0) == 0) break;
            GM_LOOP();
            NV_R(30, gm_u32(R(26) + 4));
            R(0) = gm_u8(R(30) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            int skip_4 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPU(R(0), 0x2u) != 0) skip_4 = 1;
            }
            if (!skip_4) {
                R(3) = R(30);
                R(4) = 69;
                BL(0x80871040u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(30);
                    R(4) = 92;
                    BL(0x80871054u, hle_setFlag__10daPlBase_cFi);
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80871068u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    if (CMPU(R(0), 0x4u) < 0) {
                        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                        NV_R(29, R(29) | R(0));
                    }
                }
            }
            NV_R(26, gm_u32(R(26) + 12));
        }
        NV_R(28, R(28) + 92);
        if (CMPU(R(28), R(27)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(24);
    R(4) = R(29) & 0xFFu;
    BL(0x808710A4u, fn_800440C0);
    R(0) = (int8_t)R(3);
    gm_set_u32(R(25) + 0, R(0));
    R(11) = sp + 48;
    R(3) = R(29);
}

/* 0x808710D0: not read further (by use): calls ni_70ed0, getEntryNum__9daPyMng_cFv, ni_70fd0, getAccVerticalAngleX__14dGameKeyCore_cFv, SmoothRotation__FPsss, fn_8015F200; fields + 1072, + 3592, + 3599 */
static void ni_710d0(GM_CTX) {
    I2_FN(0x808710D0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x808710ECu, hle_fn_2_103720);
    NV_R(31, R(3));
    BL(0x808710F4u, hle_getEntryNum__9daPyMng_cFv);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    int skip_5 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(31), 0x4u) >= 0) {
            skip_5 = 1;
        }
        if (!skip_5) {
            gm_set_u8(R(30) + 1072, (uint8_t)R(31));
            skip_5 = 1;
        }
    }
    if (!skip_5) {
        if (CMPU(R(31), 0x4u) < 0) {
            R(0) = 16;
            gm_set_u8(R(30) + 3599, (uint8_t)R(0));
        }
        R(3) = R(30);
        R(5) = R(31);
        R(4) = sp + 8;
        BL(0x80871134u, hle_fn_2_103820);
        R(0) = gm_u8(R(30) + 3592);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(sp + 8);
            gm_set_u8(R(30) + 1072, (uint8_t)R(0));
        }
        R(3) = gm_u8(R(30) + 3599);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u8(R(30) + 3599, (uint8_t)R(0));
        }
    }
    R(0) = gm_u8(R(30) + 1072);
    R(0) = (int8_t)R(0);
    if (CMPU(R(0), 0x4u) < 0) {
        R(3) = 0x80430000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(3) - 24752);
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
        BL(0x80871184u, getAccVerticalAngleX__14dGameKeyCore_cFv_800B5C50);
        R(0) = rotl32(R(3), 16) & 0xFFFFu;
        R(3) = R(30) + 3588;
        R(4) = (int16_t)R(0);
        R(5) = 2048;
        BL(0x80871198u, hle_SmoothRotation__FPsss);
    } else {
        R(3) = R(30) + 3588;
        R(4) = 0;
        R(5) = 8;
        R(6) = 2048;
        R(7) = 8;
        BL(0x808711B4u, hle_fn_8015F200);
    }
}

/* 0x808711D0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, ni_calcModel_f7a0; fields + 3588 */
static void ni_711d0(GM_CTX) {
    I2_FN(0x808711D0u);
    gptr sp = gm_frame_sp;
    R(4) = 3;
    R(5) = sp + 24;
    NV_R(28, R(3));
    R(3) = R(3) + 1144;
    BL(0x80871208u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80871214u, hle_fn_8016F130);
    NV_R(30, (int16_t)ld16(base, (R(28) + 3588)));
    R(3) = NI_RO_9C18;
    NV_R(29, R(28) + 1396);
    LFS(31, R(3) + 12);
    NV_R(28, R(28) + 1860);
    NV_R(31, 40);
    for (;;) {
        STFS(R(29) + 224, 31);
        R(3) = R(29);
        R(4) = sp + 8;
        R(5) = (int16_t)R(30);
        gm_set_u8(R(29) + 228, (uint8_t)R(31));
        BL(0x80871248u, hle_fn_2_101FF0);
        NV_R(29, R(29) + 232);
        NV_R(30, R(30) + 0x10000u);
        cr_cmp_u(ctx, 0, R(29), R(28));
        NV_R(30, R(30) - 32768);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80871290: not read further (by use): calls ni_6f960 */
static void ni_71290(GM_CTX) {
    I2_FN(0x80871290u);
    NV_R(31, R(3) + 1396);
    NV_R(30, R(3) + 1860);
    for (;;) {
        R(3) = R(31);
        BL(0x808712B4u, hle_fn_2_1021B0);
        NV_R(31, R(31) + 232);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808712E0: not read further (by use): calls ni_6fba0 */
static void ni_712e0(GM_CTX) {
    I2_FN(0x808712E0u);
    NV_R(31, R(3) + 3500);
    NV_R(30, R(3) + 3508);
    for (;;) {
        R(3) = R(31);
        BL(0x80871304u, hle_fn_2_1023F0);
        NV_R(31, R(31) + 2);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80871330: not read further (by use): calls ni_6fbb0; fields + 1072, + 3588, + 3590, + 3600, + 3601 */
static void ni_71330(GM_CTX) {
    I2_FN(0x80871330u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = (int16_t)ld16(base, (R(3) + 3588));
    NV_R(26, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + 3590));
    NV_R(29, 0);
    NV_R(30, gm_u8(R(3) + 3601));
    R(4) = R(4) - R(0);
    R(0) = (int16_t)R(4);
    if (CMPS(R(0), -256) <= 0) {
        R(0) = gm_u8(R(3) + 3600);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) {
            NV_R(29, 1);
        }
        R(0) = -1;
        gm_set_u8(R(3) + 3600, (uint8_t)R(0));
    } else {
        if (CMPS(R(0), 256) >= 0) {
            R(0) = gm_u8(R(3) + 3600);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(29, 1);
            }
            R(0) = 1;
            gm_set_u8(R(3) + 3600, (uint8_t)R(0));
        }
    }
    NV_R(28, gm_u8(R(3) + 1072));
    NV_R(31, R(3) + 3500);
    NV_R(27, 0);
    NV_R(28, (int8_t)R(28));
    for (;;) {
        R(3) = R(31);
        R(4) = R(27);
        R(5) = R(28);
        R(7) = R(29);
        R(6) = R(30) & 0x1u;
        BL(0x808713CCu, hle_fn_2_102400);
        NV_R(27, R(27) + 1);
        NV_R(30, rotl32(R(30), 31) & 0x7FFFFFFFu);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        NV_R(31, R(31) + 2);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = (int16_t)ld16(base, (R(26) + 3588));
    R(11) = sp + 32;
    st16(base, (R(26) + 3590), R(0));
}

/* 0x80871400: not read further (by use): calls ni_6fb50 */
static void ni_71400(GM_CTX) {
    I2_FN(0x80871400u);
    NV_R(31, R(3) + 3500);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(30);
        BL(0x80871428u, hle_fn_2_1023A0);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 2);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80871450: not read further (by use): calls fn_80160AD0, fn_8012DBE0, testFlag__10daPlBase_cFi, ni_playSound_530; fields + 172 */
static void ni_71450(GM_CTX) {
    I2_FN(0x80871450u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(22, R(3));
    R(4) = R(3) + 3594;
    R(5) = R(3) + 3598;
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
    R(5) = 5;
    BL(0x808714A8u, hle_fn_80160AD0);
    R(3) = 0x80940000u;
    NV_R(27, R(22) + 2948);
    LFS(31, F_42);
    NV_R(26, R(22) + 3500);
    NV_R(31, sp + 8);
    NV_R(28, 0);
    NV_R(29, 1);
    NV_R(30, 0x80940000u);
    NV_R(21, 4);
    for (;;) {
        NV_R(25, gm_u32(R(27) + 16));
        for (;;) {
            if (CMPS(R(25), 0) == 0) break;
            GM_LOOP();
            NV_R(20, gm_u32(R(25) + 4));
            NV_R(24, 0);
            R(0) = gm_u8(R(20) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            int skip_6 = 0;
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(20) + 96);
                R(3) = R(20);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x808714FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(0) = (int8_t)R(0);
                if (CMPU(R(0), 0x4u) >= 0) {
                    skip_6 = 1;
                }
                if (!skip_6) {
                    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
                    NV_R(24, R(20));
                    R(3) = R(20);
                    NV_R(28, R(28) | R(0));
                    BL(0x80871520u, hle_fn_8012DBE0);
                    if (CMPS(R(3), 0) == 0) {
                        skip_6 = 1;
                    }
                    if (!skip_6) {
                        R(12) = gm_u32(R(3) + 96);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80871538u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 0);
                        R(0) = (int8_t)R(0);
                        if (CMPU(R(0), 0x4u) >= 0) {
                            skip_6 = 1;
                        }
                        if (!skip_6) {
                            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
                            NV_R(28, R(28) | R(0));
                            skip_6 = 1;
                        }
                    }
                }
            }
            if (!skip_6) {
                if (CMPU(R(0), 0x2u) == 0) {
                    R(12) = gm_u32(R(20) + 96);
                    R(3) = R(20);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80871570u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    if (CMPU(R(0), 0x4u) < 0) {
                        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
                        NV_R(24, R(20));
                        NV_R(28, R(28) | R(0));
                    }
                }
            }
            if (CMPS(R(24), 0) != 0) {
                LFS(1, R(24) + 172);
                NV_R(23, 0);
                LFS(0, R(22) + AC_POS_X);
                LFS(2, R(30) - 25488);
                FS(0, F(1) - F(0));
                for (;;) {
                    FS(2, F(2) + F(31));
                    cr_fcmp(ctx, 0, F(0), F(2));
                    R(0) = ctx->cr;
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u8(R(31) + R(23));
                        R(0) = R(3) + 1;
                        gm_set_u8(R(31) + R(23), (uint8_t)R(0));
                    } else {
                        NV_R(23, R(23) + 1);
                        if (CMPU(R(23), 0x4u) < 0) { GM_LOOP(); continue; }
                    }
                    break;
                }
                if (CMPU(R(23), 0x4u) == 0) {
                    R(3) = gm_u8(R(31) + R(23));
                    R(0) = R(3) + 1;
                    gm_set_u8(R(31) + R(23), (uint8_t)R(0));
                }
                R(0) = gm_u8(R(24) + 908);
                if (CMPU(R(0), 0x1u) == 0) {
                    R(12) = gm_u32(R(24) + 96);
                    R(3) = R(24);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8087160Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    if (CMPU(R(0), 0x4u) < 0) {
                        NV_R(20, R(22) + R(0));
                        R(0) = gm_u8(R(20) + 3594);
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = R(24);
                            R(4) = 28;
                            BL(0x80871638u, hle_testFlag__10daPlBase_cFi);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = R(22);
                                R(4) = R(23);
                                BL(0x8087164Cu, hle_fn_2_102D80);
                                gm_set_u8(R(20) + 3594, (uint8_t)R(21));
                            }
                        }
                    }
                }
            }
            NV_R(25, gm_u32(R(25) + 12));
        }
        NV_R(27, R(27) + 92);
        if (CMPU(R(27), R(26)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(22) + 1860;
    R(4) = sp + 8;
    R(5) = sp + 13;
    for (;;) {
        R(0) = gm_u8(R(4) + 0);
        R(4) = R(4) + 1;
        cr_cmp_u(ctx, 0, R(4), R(5));
        gm_set_u8(R(3) + 58, (uint8_t)R(0));
        R(3) = R(3) + 144;
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    gm_set_u8(R(22) + 3601, (uint8_t)R(28));
    R(3) = 0;
    R(4) = 0;
    for (;;) {
        R(4) = R(4) + 1;
        R(0) = R(28) & 0x1u;
        cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
        NV_R(28, rotl32(R(28), 31) & 0x7FFFFFFFu);
        R(3) = R(3) + R(0);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x808716E0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 3580, + 3584 */
static void ni_716e0(GM_CTX) {
    I2_FN(0x808716E0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(5) = (int16_t)ld16(base, (R(3) + 3584));
    R(5) = R(5) - 256;
    st16(base, (R(3) + 3584), R(5));
    st16(base, sp + 8, R(5));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x8087171Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 3580);
    R(3) = NI_RO_9C18;
    LFS(2, R(3) + 4);
    FS(1, F(1) * F(2));
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80871750: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 260, + 3586 */
static void ni_71750(GM_CTX) {
    I2_FN(0x80871750u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(5) = (int16_t)ld16(base, (R(3) + 3586));
    R(5) = R(5) + 512;
    st16(base, (R(3) + 3586), R(5));
    st16(base, sp + 8, R(5));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x8087178Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = NI_RO_9C18;
    LFS(0, R(3) + 8);
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x808717C0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 1368 */
static void ni_717c0(GM_CTX) {
    I2_FN(0x808717C0u);
    gptr sp = gm_frame_sp;
    R(4) = 3;
    R(5) = sp + 24;
    NV_R(31, R(3));
    R(3) = R(3) + 1144;
    BL(0x808717E4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x808717F0u, hle_fn_8016F130);
    LFS(0, sp + 8);
    STFS(R(31) + 1372, 0);
    R(3) = NI_RO_9C18;
    LFS(1, R(3) + 44);
    R(3) = R(31) + 1368;
    LFS(0, sp + 12);
    STFS(R(31) + 1376, 0);
    LFS(0, sp + 16);
    STFS(R(31) + 1380, 0);
    STFS(R(31) + 1384, 1);
    R(12) = gm_u32(R(31) + 1368);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087182Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80871840: daNiceBoat_c::create (vtable 0x809717A4 + 0x8) */
static void ni_create(GM_CTX) {
    I2_FN(0x80871840u);
    R(4) = NI_RO_9BC0;
    LFS(4, R(4) + 0);
    LFS(3, R(4) + 32);
    LFS(0, R(4) + 200);
    NV_R(29, R(3));
    LFS(5, R(4) + 188);
    LFS(2, R(4) + 192);
    LFS(1, R(4) + 196);
    STFS(R(3) + AC_POS_Z, 5);
    STFS(R(3) + AC_SPEED_X, 4);
    STFS(R(3) + AC_SPEED_Y, 4);
    STFS(R(3) + AC_SPEED_Z, 4);
    STFS(R(3) + AC_SCALE_X, 3);
    STFS(R(3) + AC_SCALE_Y, 3);
    STFS(R(3) + AC_SCALE_Z, 3);
    STFS(R(3) + 800, 2);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 0);
    STFS(R(3) + 796, 0);
    BL(0x808718ACu, fn_80043CA0);
    R(3) = R(29);
    BL(0x808718B4u, hle_fn_2_102630);
    R(12) = gm_u32(R(29) + 1368);
    R(3) = R(29) + 1368;
    R(4) = R(29) + 1340;
    R(5) = 2;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x808718D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(R(29) + FB_PARAM));
    NV_R(30, R(31) & 0x1u);
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(29) + AC_POS_X);
        R(3) = R(29) + 3516;
        LFS(1, R(29) + AC_POS_Y);
        R(4) = rotl32(R(31), 12) & 0xFu;
        LFS(0, R(29) + AC_POS_Z);
        R(5) = R(29) + 3568;
        STFS(R(29) + 3568, 2);
        R(6) = R(29) + AC_SPEED_X;
        R(7) = R(29) + AC_SPEED_F;
        R(8) = rotl32(R(31), 8) & 0xFFu;
        STFS(R(29) + 3572, 1);
        R(9) = rotl32(R(31), 16) & 0x1u;
        STFS(R(29) + 3576, 0);
        BL(0x80871914u, fn_800D9130);
        LFS(2, R(29) + 3568);
        LFS(1, R(29) + 3572);
        LFS(0, R(29) + 3576);
        STFS(R(29) + AC_POS_X, 2);
        STFS(R(29) + AC_POS_Y, 1);
        STFS(R(29) + AC_POS_Z, 0);
    }
    R(3) = R(29) + 2580;
    BL(0x80871934u, hle_fn_2_101BB0);
    LFS(0, R(29) + AC_POS_Y);
    R(3) = 0x10000u;
    STFS(R(29) + 3580, 0);
    BL(0x80871944u, rndInt__8dGameComFUl_800B2EE0);
    st16(base, (R(29) + 3584), R(3));
    R(3) = 0x10000u;
    BL(0x80871950u, rndInt__8dGameComFUl_800B2EE0);
    st16(base, (R(29) + 3586), R(3));
    R(3) = R(29);
    BL(0x8087195Cu, hle_fn_2_102980);
    R(3) = R(29);
    BL(0x80871964u, hle_fn_2_102CD0);
    R(3) = R(29);
    R(4) = rotl32(R(31), 20) & 0x3u;
    BL(0x80871970u, hle_fn_2_103630);
    R(3) = R(29);
    BL(0x80871978u, hle_fn_2_103B30);
    R(3) = R(29) + 1144;
    R(4) = R(29) + 3508;
    BL(0x80871984u, hle_fn_8016A000);
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = NI_SID_RAILWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808719A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = NI_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808719C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    BL(0x808719D0u, hle_fn_2_102850);
    R(3) = R(29);
    BL(0x808719D8u, hle_fn_2_102E20);
    R(3) = R(29);
    BL(0x808719E0u, hle_fn_2_102EB0);
    R(3) = R(29);
    BL(0x808719E8u, hle_fn_2_1030C0);
    R(3) = R(29);
    BL(0x808719F0u, hle_fn_2_102BC0);
    R(4) = 0x80430000u;
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(5) = gm_u32(SCSTAGE_P);
    R(0) = gm_u32(R(3) + 8);
    R(4) = rotl32(R(31), 28) & 0x1u;
    R(3) = gm_u8(R(5) + 4620);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    R(0) = gm_u8(R(5) + 4621);
    if (CR_BIT(ctx, 2)) {
        if (CMPU(R(3), 0x5u) == 0) {
            if (CMPU(R(0), 0x5u) == 0) {
                if (CMPS(R(4), 0) != 0) {
                    R(3) = 1;
                    return;
                }
                R(3) = 2;
                return;
            }
        }
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    R(0) = gm_u32(R(3) + 2804);
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = R(0) ^ 0x1u;
    if (CMPS(R(4), R(0)) != 0) {
        R(3) = 2;
        return;
    }
    R(3) = 1;
}

/* 0x80871A80: daNiceBoat_c::execute (vtable 0x809717A4 + 0x20) */
static void ni_execute(GM_CTX) {
    I2_FN(0x80871A80u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80871AA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = NI_SID_RAILWAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80871AC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80871AE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = NI_SID_RAIL;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80871AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80871B18u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80871B3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80871B44u, hle_fn_2_103F30);
    R(3) = R(31);
    BL(0x80871B4Cu, hle_fn_2_103FA0);
    R(3) = R(31);
    BL(0x80871B54u, hle_fn_2_102D20);
    R(3) = R(31);
    BL(0x80871B5Cu, hle_fn_2_102AA0);
    R(3) = R(31);
    BL(0x80871B64u, hle_fn_2_103920);
    R(3) = R(31);
    BL(0x80871B6Cu, hle_fn_2_1031C0);
    R(3) = R(31);
    BL(0x80871B74u, hle_fn_2_103B80);
    R(3) = R(31);
    BL(0x80871B7Cu, hle_fn_2_102850);
    R(3) = R(31);
    BL(0x80871B84u, hle_fn_2_104010);
    R(3) = R(31);
    BL(0x80871B8Cu, hle_fn_2_102EB0);
    R(3) = R(31);
    BL(0x80871B94u, hle_fn_2_103110);
    R(3) = R(31);
    BL(0x80871B9Cu, hle_fn_2_102BC0);
    R(3) = R(31);
    BL(0x80871BA4u, hle_fn_2_103A20);
    R(3) = R(31);
    BL(0x80871BACu, hle_fn_2_103270);
    R(3) = 1;
}

/* 0x80871BD0: daNiceBoat_c::draw (vtable 0x809717A4 + 0x2C) */
static void ni_draw(GM_CTX) {
    I2_FN(0x80871BD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1144);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1144;
    { ctx->lr = 0x80871BF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1368);
    R(3) = R(31) + 1368;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80871C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80871C14u, hle_fn_2_102C70);
    R(0) = gm_u8(R(31) + 3592);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80871C28u, hle_fn_2_103AE0);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80871C40: daNiceBoat_c::doDelete (vtable 0x809717A4 + 0x14) */
static void ni_doDelete(GM_CTX) {
    I2_FN(0x80871C40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80871C58u, hle_fn_2_103C50);
    R(3) = R(31);
    BL(0x80871C60u, hle_fn_2_103170);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80871C80: not read further (by use): calls fn_80043A30; fields + 3599 */
static void ni_71c80(GM_CTX) {
    R(0) = gm_u8(R(3) + 3599);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    R(4) = (int8_t)R(4);
    fn_80043A30(ctx, base); return;
}

/* 0x80871C9C: (empty; no StateID or vtable here refers to it) (by use) */
static void ni_noop_71c9c(GM_CTX) {
    return;
}

/* 0x80871CA0: daNiceBoat_c::initializeState_Wait (its StateID's, sinit) */
static void ni_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80871CB0: daNiceBoat_c::finalizeState_Wait (its StateID's, sinit) */
static void ni_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80871CC0: daNiceBoat_c::executeState_Wait (its StateID's, sinit) */
static void ni_executeState_Wait(GM_CTX) {
    I2_FN(0x80871CC0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(DAPYMNG_C_MNUM));
    BL(0x80871CE4u, hle_fn_2_103CA0);
    if (CMPS(R(3), R(31)) >= 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = NI_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80871D08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80871D20: daNiceBoat_c::initializeState_Move (its StateID's, sinit) */
static void ni_initializeState_Move(GM_CTX) {
    return;
}

/* 0x80871D30: daNiceBoat_c::finalizeState_Move (its StateID's, sinit) */
static void ni_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80871D40: daNiceBoat_c::executeState_Move (its StateID's, sinit) */
static void ni_executeState_Move(GM_CTX) {
    I2_FN(0x80871D40u);
    NV_R(31, R(3));
    BL(0x80871D58u, hle_fn_2_103CA0);
    R(4) = 0x80940000u;
    R(3) = R(31);
    LFS(0, F_0_5);
    STFS(R(31) + AC_SPEED_X, 0);
    BL(0x80871D6Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
}

/* 0x80871D80: daNiceBoat_c::initializeState_RailWait (its StateID's, sinit) */
static void ni_initializeState_RailWait(GM_CTX) {
    return;
}

/* 0x80871D90: daNiceBoat_c::finalizeState_RailWait (its StateID's, sinit) */
static void ni_finalizeState_RailWait(GM_CTX) {
    return;
}

/* 0x80871DA0: daNiceBoat_c::executeState_RailWait (its StateID's, sinit) */
static void ni_executeState_RailWait(GM_CTX) {
    I2_FN(0x80871DA0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(DAPYMNG_C_MNUM));
    BL(0x80871DC4u, hle_fn_2_103CA0);
    if (CMPS(R(3), R(31)) >= 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = NI_SID_RAIL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80871DE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80871E00: daNiceBoat_c::initializeState_Rail (its StateID's, sinit) */
static void ni_initializeState_Rail(GM_CTX) {
    return;
}

/* 0x80871E10: daNiceBoat_c::finalizeState_Rail (its StateID's, sinit) */
static void ni_finalizeState_Rail(GM_CTX) {
    return;
}

/* 0x80871E20: daNiceBoat_c::executeState_Rail (its StateID's, sinit) */
static void ni_executeState_Rail(GM_CTX) {
    I2_FN(0x80871E20u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80871E3Cu, hle_fn_2_103CA0);
    R(3) = R(30) + 3516;
    BL(0x80871E44u, fn_800D9560);
    LFS(3, R(30) + 3568);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    LFS(2, R(30) + 3572);
    LFS(1, R(30) + 3576);
    LFS(0, R(30) + 3572);
    STFS(R(30) + AC_POS_X, 3);
    STFS(R(30) + AC_POS_Y, 2);
    STFS(R(30) + AC_POS_Z, 1);
    STFS(R(30) + 3580, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = (int16_t)ld16(base, (R(30) + 3546));
        R(4) = NI_RO_9C90;
        R(5) = R(4) + 8;
        for (;;) {
            R(0) = gm_u8(R(4) + 0);
            if (CMPS(R(3), R(0)) == 0) {
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(30) + AC_POS_X;
                BL(0x80871EA0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 682;
                R(6) = 0;
                BL(0x80871EB4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                break;
            }
            R(4) = R(4) + 1;
            if (CMPU(R(4), R(5)) >= 0) break;
            GM_LOOP();
        }
    }
    R(0) = ld16(base, (R(30) + 3554));
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80871ED8u, hle_fn_2_102910);
    }
}

/* 0x80871EF0: daNiceBoat_c::dtor (vtable 0x809717A4 + 0x48) */
static void ni_dtor(GM_CTX) {
    I2_FN(0x80871EF0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    R(5) = 92;
    R(4) = D_80801F80;
    R(6) = 6;
    R(3) = R(3) + 2948;
    BL(0x80871F30u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0xA5Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80871F4Cu, hle_cleanup__Q23mEf13levelEffect_cFv);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80871F60u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1860;
    R(4) = FN_NI_6F200;
    R(5) = 144;
    R(6) = 5;
    BL(0x80871F78u, __destroy_arr_802DCA98);
    R(3) = R(29) + 1396;
    R(4) = FN_NI_6F120;
    R(5) = 232;
    R(6) = 2;
    BL(0x80871F90u, __destroy_arr_802DCA98);
    R(3) = R(29) + 1340;
    R(4) = -1;
    BL(0x80871F9Cu, hle_fn_8016A780);
    R(3) = R(29) + 1296;
    R(4) = -1;
    BL(0x80871FA8u, hle___dt__Q23m3d8anmClr_cFv);
    R(3) = R(29) + 1252;
    R(4) = -1;
    BL(0x80871FB4u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1208;
    R(4) = -1;
    BL(0x80871FC0u, hle___dt__Q23m3d11anmTexPat_cFv);
    R(3) = R(29) + 1144;
    R(4) = -1;
    BL(0x80871FCCu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1112;
    R(4) = -1;
    BL(0x80871FD8u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(29), 0) != 0) {
        { uint32_t a_ = R(29); R(3) = a_ + 0x3D0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80871FF0u, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(29);
        R(4) = 0;
        BL(0x80871FFCu, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8087200Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80872030: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ni_sinit(GM_CTX) {
    I2_FN(0x80872030u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, NI_PROFILE);
    R(3) = R(29) + 472;
    NV_R(27, gm_u32(R(29) + 472));
    R(6) = R(29) + 484;
    R(5) = R(29) + 496;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, NI_BSS_D0E8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 616;
    R(10) = gm_u32(R(29) + 484);
    R(3) = R(28) + 32;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 496);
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
    BL(0x808720B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 32;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, NI_DATA_19D4);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80870000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 9072;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 16;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x8087211Cu, __register_global_object_8076D820);
    R(3) = R(29) + 508;
    R(6) = R(29) + 520;
    R(5) = R(29) + 532;
    NV_R(27, gm_u32(R(29) + 508));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 644;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 96;
    R(10) = gm_u32(R(29) + 520);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 532);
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
    BL(0x8087217Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 96;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 9072;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 80;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 96, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808721D8u, __register_global_object_8076D820);
    R(3) = R(29) + 544;
    R(6) = R(29) + 556;
    R(5) = R(29) + 568;
    NV_R(27, gm_u32(R(29) + 544));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 672;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 160;
    R(10) = gm_u32(R(29) + 556);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 568);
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
    BL(0x80872238u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 160;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 9072;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 144;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 160, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80872294u, __register_global_object_8076D820);
    R(3) = R(29) + 580;
    R(6) = R(29) + 592;
    R(5) = R(29) + 604;
    NV_R(27, gm_u32(R(29) + 580));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 704;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 224;
    R(10) = gm_u32(R(29) + 592);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 604);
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
    BL(0x808722F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 224;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 9072;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 208;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 224, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80872350u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x808724F0: the profile's build (AC_NICE_COIN): new daNiceCoin_c, its constructor inlined (the vtable 0x80971A20) */
static void nc_build(GM_CTX) {
    I2_FN(0x808724F0u);
    R(3) = 1008;
    BL(0x80872508u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80872518u, __ct__13dActorState_cFv_80066FC0);
        R(3) = NC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80872540: the profile's build (AC_NICE_COIN_REGULAR): new daNiceCoin_c, as 0x808724F0's (the same code) */
static void nc_build_regular(GM_CTX) {
    I2_FN(0x80872540u);
    R(3) = 1008;
    BL(0x80872558u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80872568u, __ct__13dActorState_cFv_80066FC0);
        R(3) = NC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80872590: daNiceCoin_c::create (vtable 0x80971A20 + 0x8) */
static void nc_create(GM_CTX) {
    I2_FN(0x80872590u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    R(0) = ld16(base, (R(3) + FB_PROF_NAME));
    gm_set_u32(R(3) + 984, R(4));
    if (CMPU(R(0), 0x251u) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 984, R(0));
    }
    LFS(0, R(31) + AC_POS_Y);
    R(4) = 0x80430000u;
    LFS(1, R(31) + AC_POS_X);
    R(3) = 0x80430000u;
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
    BL(0x80872600u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 2;
        return;
    }
    R(5) = gm_u32(R(31) + FB_PARAM);
    R(0) = 0;
    gm_set_u32(R(31) + 980, R(0));
    R(3) = rotl32(R(5), 24) & 0xFFu;
    CR0(ctx, R(3));
    R(4) = R(5) & 0xFu;
    R(0) = rotl32(R(5), 16) & 0xFFu;
    gm_set_u32(R(31) + 976, R(4));
    gm_set_u32(R(31) + 988, R(3));
    gm_set_u32(R(31) + 992, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 0) != 0) {
            R(0) = 2;
            gm_set_u32(R(31) + 980, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 988);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(31) + 992);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 1;
            gm_set_u32(R(31) + 980, R(0));
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = NC_SID_SEARCH;
    ctx->ctr = R(12);
    { ctx->lr = 0x80872684u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808726A0: daNiceCoin_c::execute (vtable 0x80971A20 + 0x20) */
static void nc_execute(GM_CTX) {
    I2_FN(0x808726A0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808726BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808726D0: daNiceCoin_c::draw (vtable 0x80971A20 + 0x2C) */
static void nc_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808726E0: daNiceCoin_c::doDelete (vtable 0x80971A20 + 0x14) */
static void nc_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808726F0: daNiceCoin_c::initializeState_Search (its StateID's, sinit) */
static void nc_initializeState_Search(GM_CTX) {
    return;
}

/* 0x80872700: daNiceCoin_c::finalizeState_Search (its StateID's, sinit) */
static void nc_finalizeState_Search(GM_CTX) {
    return;
}

/* 0x80872710: daNiceCoin_c::executeState_Search (its StateID's, sinit) */
static void nc_executeState_Search(GM_CTX) {
    I2_FN(0x80872710u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 980);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    int skip_7 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 2) != 0) skip_7 = 1;
    }
    if (!skip_7) {
        R(4) = gm_u32(R(3) + 996);
        R(0) = gm_u32(R(3) + 988);
        if (CMPS(R(4), R(0)) < 0) {
            R(6) = 1;
        }
    }
    if (CMPS(R(6), 0) == 0) {
        R(0) = R(5) - 1;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(4) = gm_u32(R(3) + 1000);
            R(0) = gm_u32(R(3) + 992);
            if (CMPS(R(4), R(0)) < 0) {
                R(6) = 1;
            }
        }
    }
    if (CMPS(R(6), 0) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24656);
        BL(0x8087278Cu, OneofManySoundPlayers_800CE8C0);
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
        BL(0x808727C8u, hle_CoinGetBitSet__5dBg_cFUsUsi);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = NC_SID_ENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808727E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80872800: daNiceCoin_c::initializeState_EndWait (its StateID's, sinit) */
static void nc_initializeState_EndWait(GM_CTX) {
    return;
}

/* 0x80872810: daNiceCoin_c::finalizeState_EndWait (its StateID's, sinit) */
static void nc_finalizeState_EndWait(GM_CTX) {
    return;
}

/* 0x80872820: daNiceCoin_c::executeState_EndWait (its StateID's, sinit) */
static void nc_executeState_EndWait(GM_CTX) {
    return;
}

/* 0x80872830: daNiceCoin_c::dtor (vtable 0x80971A20 + 0x48) */
static void nc_dtor(GM_CTX) {
    I2_FN(0x80872830u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8087285Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8087286Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80872890: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void nc_sinit(GM_CTX) {
    I2_FN(0x80872890u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, NC_PROFILE);
    R(3) = R(29) + 248;
    NV_R(27, gm_u32(R(29) + 248));
    R(6) = R(29) + 260;
    R(5) = R(29) + 272;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, NC_BSS_D1F8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 320;
    R(10) = gm_u32(R(29) + 260);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 272);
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
    BL(0x80872914u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, NC_DATA_1B88);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80870000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 10832;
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
    BL(0x8087297Cu, __register_global_object_8076D820);
    R(3) = R(29) + 284;
    R(6) = R(29) + 296;
    R(5) = R(29) + 308;
    NV_R(27, gm_u32(R(29) + 284));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 352;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 296);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 308);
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
    BL(0x808729DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 10832;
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
    BL(0x80872A38u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x80872BD0: the profile's build (NOBORIBOU_OBAKE): new daNoboribouObake_c, its constructor inlined (the vtable 0x80971BF8) */
static void no_build(GM_CTX) {
    I2_FN(0x80872BD0u);
    R(3) = 1032;
    BL(0x80872BE8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80872BF8u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = NO_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80872C0Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x80872C1Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = NO_DATA_1CD0;
        gm_set_u32(R(31) + 1012, R(3));
        gm_set_u32(R(31) + 1016, R(31));
    }
    R(3) = R(31);
}

/* 0x80872C50: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80971CD0) (by use) */
static void no_stateIf1CD0_dtor(GM_CTX) {
    I2_FN(0x80872C50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80872C78u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80872C90: not read further (by use): calls PSMTXCopy_801C0500, PSMTXTrans_801C0BD0, PSMTXConcat_801C0540, PSMTXScale_801C0C60; fields + 4 */
static void no_72c90(GM_CTX) {
    I2_FN(0x80872C90u);
    gptr sp = gm_frame_sp;
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t a_ = sp; R(4) = a_ + 0xC8u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x80872CC4u, PSMTXCopy_801C0500);
        }
        R(3) = 0x80940000u;
        R(4) = gm_u32(R(30) + FB_PARAM);
        LFS(1, F_0_9CA8);
        R(3) = sp + 104;
        LFS(2, R(4) + 1020);
        FU(3) = FU(1);
        BL(0x80872CE0u, PSMTXTrans_801C0BD0);
        R(3) = sp + 200;
        R(4) = sp + 104;
        R(5) = R(3);
        BL(0x80872CF0u, PSMTXConcat_801C0540);
        R(3) = 0x80940000u;
        R(4) = gm_u32(R(30) + FB_PARAM);
        LFS(1, F_1);
        R(3) = sp + 56;
        LFS(2, R(4) + 1028);
        FU(3) = FU(1);
        BL(0x80872D0Cu, PSMTXScale_801C0C60);
        R(3) = sp + 200;
        R(4) = sp + 56;
        R(5) = R(3);
        BL(0x80872D1Cu, PSMTXConcat_801C0540);
        R(4) = gm_u32(R(31) + 0);
        R(3) = sp + 200;
        BL(0x80872D28u, PSMTXCopy_801C0500);
        return;
    }
    if (CMPU(R(4), 0x2u) == 0) {
        { uint32_t a_ = sp; R(4) = a_ + 0x98u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x80872D44u, PSMTXCopy_801C0500);
        }
        R(3) = 0x80940000u;
        R(4) = gm_u32(R(30) + FB_PARAM);
        LFS(1, F_0_9CA8);
        R(3) = sp + 8;
        LFS(2, R(4) + 1024);
        FU(3) = FU(1);
        BL(0x80872D60u, PSMTXTrans_801C0BD0);
        R(3) = sp + 152;
        R(4) = sp + 8;
        R(5) = R(3);
        BL(0x80872D70u, PSMTXConcat_801C0540);
        R(4) = gm_u32(R(31) + 0);
        R(3) = sp + 152;
        BL(0x80872D7Cu, PSMTXCopy_801C0500);
    }
}

/* 0x80872DA0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void no_createModel_2da0(GM_CTX) {
    I2_FN(0x80872DA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80872DD4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = NO_DATA_1BCC;
    R(4) = R(31) + 7144;
    R(3) = R(3) + 4;
    BL(0x80872DF4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 944, R(3));
    R(3) = R(30) + 944;
    R(4) = R(31) + 7144;
    BL(0x80872E04u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 948;
    R(4) = sp + 8;
    R(5) = R(30) + 916;
    R(6) = 37;
    R(7) = 1;
    R(8) = 0;
    BL(0x80872E24u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 948;
    BL(0x80872E2Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 916;
    BL(0x80872E34u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80872E50: not read further (by use): calls __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl, fn_8025C470, PSMTXScale_801C0C60, fn_8023CFA0; fields + 952 */
static void no_72e50(GM_CTX) {
    I2_FN(0x80872E50u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(31, gm_u32(R(3) + 952));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80872EA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(3) = sp + 64;
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31);
    } else {
        R(4) = 0;
    }
    R(5) = 0;
    BL(0x80872ECCu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 64;
    R(4) = 0;
    BL(0x80872ED8u, hle_fn_8025C470);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    LFS(3, R(29) + 8);
    LFS(2, R(29) + 4);
    LFS(1, R(29) + 0);
    BL(0x80872EF0u, PSMTXScale_801C0C60);
    R(3) = sp + 12;
    R(5) = sp + 16;
    R(4) = 0;
    BL(0x80872F00u, hle_fn_8023CFA0);
}

/* 0x80872F20: not read further (by use): calls placeTile__8BgGmBaseFUsUsii; fields + 172, + 176 */
static void no_72f20(GM_CTX) {
    I2_FN(0x80872F20u);
    gptr sp = gm_frame_sp;
    LFS(0, R(3) + AC_POS_X);
    R(5) = 0x80940000u;
    FU(0) = fctiw_bits(F(0), 1);
    LFS(31, F_16_9CB0);
    LFS(30, R(3) + AC_POS_Y);
    NV_R(31, 0x80430000u);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    NV_R(29, R(4));
    NV_R(30, gm_u32(sp + 12));
    for (;;) {
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(3) = gm_u32(R(31) - 25136);
        R(4) = R(30) & 0xFFFFu;
        R(6) = 0;
        R(7) = 146;
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 12);
        R(5) = R(5) & 0xFFFFu;
        BL(0x80872F94u, hle_placeTile__8BgGmBaseFUsUsii);
        FS(30, F(30) - F(31));
        { uint32_t a_ = R(29); R(29) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(29) < a_; }
        CR0(ctx, R(29));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
}

/* 0x80872FD0: daNoboribouObake_c::create (vtable 0x80971BF8 + 0x8) */
static void no_create(GM_CTX) {
    I2_FN(0x80872FD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, NO_RO_9CA8);
    LFS(4, R(31) + 4);
    NV_R(29, R(3));
    LFS(5, R(31) + 12);
    LFS(3, R(31) + 0);
    LFS(2, R(31) + 16);
    LFS(1, R(31) + 8);
    LFS(0, R(31) + 20);
    STFS(R(3) + AC_POS_Z, 5);
    STFS(R(3) + AC_SCALE_X, 4);
    STFS(R(3) + AC_SCALE_Y, 4);
    STFS(R(3) + AC_SCALE_Z, 4);
    STFS(R(3) + 800, 3);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 0);
    BL(0x80873030u, hle_fn_2_1055F0);
    R(4) = gm_u32(R(29) + FB_PARAM);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 24, R(0));
    R(3) = R(29);
    NV_R(30, R(4) & 0xFu);
    { uint32_t ea_ = (R(31) + 40); FU(3) = ld64(base, ea_); }
    R(0) = R(30) + 1;
    gm_set_u32(sp + 28, R(0));
    LFS(0, R(31) + 24);
    R(4) = sp + 8;
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    LFS(2, R(31) + 32);
    FS(5, F(1) - F(3));
    LFS(3, R(31) + 28);
    LFS(1, R(31) + 8);
    STFS(R(29) + 1028, 5);
    FS(4, F(0) * F(5));
    LFS(0, R(31) + 4);
    FS(2, F(2) * F(5));
    FS(3, F(4) - F(3));
    FS(1, F(2) - F(1));
    STFS(R(29) + 1020, 3);
    STFS(R(29) + 1024, 1);
    STFS(sp + 8, 0);
    STFS(sp + 12, 5);
    STFS(sp + 16, 0);
    BL(0x8087309Cu, hle_fn_2_1056A0);
    R(3) = R(29);
    R(4) = R(30) + 3;
    BL(0x808730A8u, hle_fn_2_105770);
    R(3) = R(29) + 948;
    R(4) = R(29) + 1012;
    BL(0x808730B4u, hle_fn_8016A000);
    LFS(1, R(29) + AC_POS_X);
    R(3) = R(29) + 124;
    LFS(2, R(29) + AC_POS_Y);
    LFS(3, R(29) + AC_POS_Z);
    BL(0x808730C8u, PSMTXTrans_801C0BD0);
    R(3) = R(29) + 948;
    R(4) = R(29) + 124;
    BL(0x808730D4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 948;
    R(4) = R(29) + AC_SCALE_X;
    BL(0x808730E0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 948;
    R(4) = 0;
    BL(0x808730ECu, hle_calcWorld__Q23m3d5mdl_cFb);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80873110: daNoboribouObake_c::execute (vtable 0x80971BF8 + 0x20) */
static void no_execute(GM_CTX) {
    I2_FN(0x80873110u);
    R(4) = 0;
    BL(0x80873124u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80873140: daNoboribouObake_c::draw (vtable 0x80971BF8 + 0x2C) */
static void no_draw(GM_CTX) {
    I2_FN(0x80873140u);
    gptr sp = gm_frame_sp;
    R(4) = 2;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + 948;
    BL(0x80873164u, hle_fn_8016A0F0);
    R(12) = gm_u32(R(31) + 948);
    R(3) = R(31) + 948;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80873178u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80873190: daNoboribouObake_c::dtor (vtable 0x80971BF8 + 0x48) */
static void no_dtor(GM_CTX) {
    I2_FN(0x80873190u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 948;
        BL(0x808731C0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x808731CCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808731D8u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808731E8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80873210: the profile's build (NUT): new daNut_c, its constructor inlined (the vtable 0x80971D10) */
static void nu_build(GM_CTX) {
    I2_FN(0x80873210u);
    R(3) = 1224;
    BL(0x80873228u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80873238u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = NU_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8087324Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x8087325Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1080;
        R(6) = 12;
        R(4) = FN_NU_732A0;
        R(5) = FN_NU_732B0;
        R(7) = 12;
        BL(0x8087327Cu, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x808732A0: not read further (by use): no calls */
static void nu_732a0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x808732B0: not read further (by use): calls __dl__FPv */
static void nu_732b0(GM_CTX) {
    I2_FN(0x808732B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808732D8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808732F0: daNut_c::create (vtable 0x80971D10 + 0x8) */
static void nu_create(GM_CTX) {
    I2_FN(0x808732F0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, NU_RO_9CD8);
    NV_R(30, R(3));
    gm_set_u32(sp + 24, R(0));
    gm_set_u32(sp + 32, R(0));
    BL(0x80873320u, hle_fn_2_105E90);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = 0x80430000u;
    LFS(3, F_256);
    R(6) = 0x80430000u;
    R(5) = R(0) & 0x7u;
    LFS(9, R(31) + 112);
    R(4) = rotl32(R(0), 28) & 0x1u;
    { uint32_t ea_ = (R(31) + 136); FU(2) = ld64(base, ea_); }
    R(0) = R(5) + 4;
    gm_set_u32(sp + 28, R(0));
    R(0) = R(4) + 1;
    LFS(4, R(31) + 108);
    gm_set_u32(sp + 36, R(0));
    R(4) = R(30);
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    R(3) = R(30) + 328;
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    R(5) = R(31) + 0;
    FS(5, F(1) - F(2));
    STFS(R(30) + AC_SCALE_X, 9);
    FS(1, F(0) - F(2));
    LFS(0, R(31) + 124);
    LFS(2, R(31) + 116);
    FS(11, F(4) * F(5));
    FS(10, F(4) * F(1));
    LFS(4, R(30) + AC_POS_Z);
    LFS(1, R(30) + AC_POS_X);
    FS(8, F(2) * F(11));
    LFS(5, R(30) + AC_POS_Y);
    FS(6, F(2) * F(10));
    LFS(2, R(31) + 120);
    FS(7, F(1) + F(8));
    LFS(1, R(6) - 17656);
    FS(5, F(5) - F(6));
    STFS(R(30) + 1028, 11);
    FS(1, F(2) + F(1));
    STFS(R(30) + 1032, 10);
    STFS(R(30) + AC_SCALE_Y, 9);
    STFS(R(30) + AC_SCALE_Z, 9);
    STFS(R(30) + AC_POS_X, 7);
    STFS(R(30) + AC_POS_Y, 5);
    STFS(R(30) + 1040, 7);
    STFS(R(30) + 1044, 5);
    STFS(R(30) + 1048, 4);
    STFS(sp + 8, 3);
    STFS(sp + 12, 3);
    STFS(sp + 16, 1);
    STFS(sp + 20, 1);
    STFS(R(30) + 824, 3);
    STFS(R(30) + 828, 3);
    STFS(R(30) + 832, 1);
    STFS(R(30) + 836, 1);
    STFS(R(30) + 800, 0);
    STFS(R(30) + 804, 0);
    STFS(R(30) + 792, 8);
    STFS(R(30) + 796, 6);
    BL(0x80873404u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x8087340Cu, hle_ActivePhysics_AddToList);
    LFS(1, R(31) + 128);
    LFS(0, R(30) + AC_SCALE_Y);
    LFS(2, R(31) + 116);
    FS(4, F(1) * F(0));
    LFS(1, R(30) + 1028);
    R(0) = gm_u32(R(30) + FB_PARAM);
    FS(1, F(2) * F(1));
    LFS(3, R(31) + 124);
    LFS(0, R(31) + 132);
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    STFS(R(30) + 356, 3);
    STFS(R(30) + 360, 4);
    STFS(R(30) + 364, 1);
    STFS(R(30) + 368, 0);
    int skip_8 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = 0x30000u;
        R(8) = 0;
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = (R(31) + 144); FU(2) = ld64(base, ea_); }
        R(4) = R(30);
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        R(3) = R(30) + 492;
        LFS(0, R(30) + AC_SCALE_X);
        R(7) = R(30) + 1052;
        FS(1, F(1) - F(2));
        gm_set_u32(R(30) + 1052, R(8));
        R(5) = 0;
        R(6) = 0;
        gm_set_u32(R(30) + 1060, R(8));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 44);
        gm_set_u32(R(30) + 1056, R(0));
        BL(0x8087349Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        skip_8 = 1;
    }
    if (!skip_8) {
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = 0x30000u;
            R(4) = 0x10000u;
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(0));
            R(5) = R(4) - 16384;
            R(3) = 0xFFFF0000u;
            { uint32_t ea_ = (R(31) + 144); FU(2) = ld64(base, ea_); }
            R(0) = R(3) + 16384;
            { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
            R(3) = 1;
            gm_set_u32(R(30) + 1064, R(3));
            R(4) = R(30);
            FS(1, F(1) - F(2));
            LFS(0, R(30) + AC_SCALE_X);
            gm_set_u32(R(30) + 1068, R(5));
            R(3) = R(30) + 492;
            R(7) = R(30) + 1064;
            R(5) = 0;
            FS(0, F(1) * F(0));
            gm_set_u32(R(30) + 1072, R(0));
            R(6) = 0;
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 44);
            gm_set_u32(R(30) + 1076, R(0));
            BL(0x80873510u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
            skip_8 = 1;
        }
        if (!skip_8) {
            if (CMPU(R(0), 0x2u) == 0) {
                R(0) = 0x30000u;
                R(4) = 0x10000u;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 28, R(0));
                R(5) = R(4) + 16384;
                R(3) = 0xFFFF0000u;
                { uint32_t ea_ = (R(31) + 144); FU(2) = ld64(base, ea_); }
                R(0) = R(3) - 16384;
                { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
                R(3) = 1;
                gm_set_u32(R(30) + 1064, R(3));
                R(4) = R(30);
                FS(1, F(1) - F(2));
                LFS(0, R(30) + AC_SCALE_X);
                gm_set_u32(R(30) + 1068, R(5));
                R(3) = R(30) + 492;
                R(7) = R(30) + 1064;
                R(5) = 0;
                FS(0, F(1) * F(0));
                gm_set_u32(R(30) + 1072, R(0));
                R(6) = 0;
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
                R(0) = gm_u32(sp + 44);
                gm_set_u32(R(30) + 1076, R(0));
                BL(0x80873584u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
                skip_8 = 1;
            }
            if (!skip_8) {
                if (CMPU(R(0), 0x3u) == 0) {
                    R(0) = 0x30000u;
                    R(4) = 0x20000u;
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 36, R(0));
                    R(5) = R(4) - 32768;
                    R(3) = 0xFFFF0000u;
                    { uint32_t ea_ = (R(31) + 144); FU(2) = ld64(base, ea_); }
                    R(0) = R(3) - 32768;
                    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
                    R(3) = 1;
                    gm_set_u32(R(30) + 1064, R(3));
                    R(4) = R(30);
                    FS(1, F(1) - F(2));
                    LFS(0, R(30) + AC_SCALE_X);
                    gm_set_u32(R(30) + 1068, R(5));
                    R(3) = R(30) + 492;
                    R(7) = R(30) + 1064;
                    R(5) = 0;
                    FS(0, F(1) * F(0));
                    gm_set_u32(R(30) + 1072, R(0));
                    R(6) = 0;
                    FU(0) = fctiw_bits(F(0), 1);
                    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
                    R(0) = gm_u32(sp + 44);
                    gm_set_u32(R(30) + 1076, R(0));
                    BL(0x808735F8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
                }
            }
        }
    }
    R(3) = R(30);
    BL(0x80873600u, hle_fn_2_1060D0);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = NU_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8087361Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x80873640: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void nu_createModel_3640(GM_CTX) {
    I2_FN(0x80873640u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80873674u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = NU_DATA_1CF4;
    R(4) = R(31) + 7432;
    R(3) = R(3) + 4;
    BL(0x80873694u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 7432;
    BL(0x808736A4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808736C4u, hle_fn_8016A3A0);
    R(3) = R(30) + 1008;
    BL(0x808736CCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x808736D4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808736F0: daNut_c::execute (vtable 0x80971D10 + 0x20) */
static void nu_execute(GM_CTX) {
    I2_FN(0x808736F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80873718u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80873720u, hle_fn_2_106320);
    R(3) = R(31);
    BL(0x80873728u, hle_fn_2_105FF0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80873734u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80873750: daNut_c::draw (vtable 0x80971D10 + 0x2C) */
static void nu_draw(GM_CTX) {
    I2_FN(0x80873750u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087376Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80873780: daNut_c::deleteReady (vtable 0x80971D10 + 0x38) */
static void nu_deleteReady(GM_CTX) {
    return;
}

/* 0x80873790: daNut_c::doDelete (vtable 0x80971D10 + 0x14) */
static void nu_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808737A0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void nu_calcModel_37a0(GM_CTX) {
    I2_FN(0x808737A0u);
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
    BL(0x808737F4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80873808u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8087381Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80873830u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80873844u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80873850u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8087385Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x80873868u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80873880: not read further (by use): no calls; fields + 0 */
static void nu_73880(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    gm_set_u32(R(3) + 1084, R(0));
    gm_set_u32(R(3) + 1096, R(0));
    gm_set_u32(R(3) + 1108, R(0));
    gm_set_u32(R(3) + 1120, R(0));
    gm_set_u32(R(3) + 1132, R(0));
    gm_set_u32(R(3) + 1144, R(0));
    gm_set_u32(R(3) + 1156, R(0));
    gm_set_u32(R(3) + 1168, R(0));
    gm_set_u32(R(3) + 1180, R(0));
    gm_set_u32(R(3) + 1192, R(0));
    gm_set_u32(R(3) + 1204, R(0));
    gm_set_u32(R(3) + 1216, R(0));
}

/* 0x808738C0: not read further (by use): no calls; fields + 1020 */
static void nu_738c0(GM_CTX) {
    GM_FN(0x808738C0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(6) = 0x80940000u;
    R(5) = 0x80940000u;
    R(4) = (int16_t)ld16(base, (R(3) + 1020));
    gm_set_u32(sp + 8, R(0));
    R(4) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(6) - 25240); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(4));
    R(4) = 0x80940000u;
    LFS(0, F_0_9D54);
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    LFS(1, R(5) - 25232);
    FS(2, F(2) - F(3));
    STFS(R(3) + 236, 0);
    STFS(R(3) + 240, 0);
    FS(0, F(1) * F(2));
    STFS(R(3) + 232, 0);
}

/* 0x80873910: not read further (by use): calls nu_739f0, nu_73aa0; fields + 4 */
static void nu_73910(GM_CTX) {
    I2_FN(0x80873910u);
    gptr sp = gm_frame_sp;
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(3) = gm_u8(R(31) + 908);
    R(0) = R(3) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        LFS(3, R(30) + 172);
        R(3) = 0x80940000u;
        LFS(6, R(31) + 172);
        LFS(1, R(30) + 180);
        FS(0, F(6) - F(3));
        LFS(2, R(30) + 176);
        LFS(4, R(31) + 180);
        LFS(5, R(31) + 176);
        FU(8) = FU(0) & ~0x8000000000000000ull;
        LFS(7, R(30) + 1028);
        LFS(0, F_0_5_9D4C);
        STFS(sp + 20, 3);
        F(3) = frsp(F(8));
        FS(0, F(0) * F(7));
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        cr_fcmp(ctx, 0, F(3), F(0));
        STFS(sp + 8, 6);
        STFS(sp + 12, 5);
        STFS(sp + 16, 4);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80940000u;
            LFS(1, R(30) + 1032);
            LFS(0, F_0_2);
            FS(0, F(0) * F(1));
            FS(0, F(2) + F(0));
            if (wm_fge(GM_PASS, 5, 0)) {
                R(3) = R(30);
                R(4) = R(31);
                BL(0x808739C4u, hle_fn_2_106240);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(30);
                    R(4) = R(31);
                    BL(0x808739D8u, hle_fn_2_1062F0);
                }
            }
        }
    }
}

/* 0x808739F0: not read further (by use): no calls */
static void nu_739f0(GM_CTX) {
    R(0) = 2;
    R(5) = R(3) + 1080;
    R(3) = gm_u32(R(4) + 0);
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + 0);
        if (CMPS(R(3), R(0)) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(5) + 12);
        if (CMPS(R(3), R(0)) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(5) + 24);
        if (CMPS(R(3), R(0)) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(5) + 36);
        if (CMPS(R(3), R(0)) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(5) + 48);
        if (CMPS(R(3), R(0)) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(5) + 60);
        if (CMPS(R(3), R(0)) == 0) {
            R(3) = 0;
            return;
        }
        R(5) = R(5) + 72;
        R(4) = R(4) + 5;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = 1;
}

/* 0x80873AA0: not read further (by use): calls nu_73e80 */
static void nu_73aa0(GM_CTX) {
    R(0) = 12;
    R(3) = R(3) + 1080;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(3) + 0);
        if (CMPS(R(0), 0) == 0) {
            hle_fn_2_1066D0(ctx, base); return;
        }
        R(3) = R(3) + 12;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x80873AD0: not read further (by use): calls nu_73ee0; fields + 1020, + 1024 */
static void nu_73ad0(GM_CTX) {
    I2_FN(0x80873AD0u);
    NV_R(31, R(3) + 1080);
    NV_R(30, 0);
    NV_R(29, R(3));
    R(3) = 0;
    for (;;) {
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x80873B0Cu, hle_fn_2_106730);
            R(3) = 1;
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 12);
        if (CMPS(R(30), 12) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1536;
        R(0) = 0;
        st16(base, (R(29) + 1020), R(3));
        st16(base, (R(29) + 1024), R(0));
    } else {
        R(0) = 48;
        st16(base, (R(29) + 1024), R(0));
    }
}

/* 0x80873B60: daNut_c::initializeState_Wait (its StateID's, sinit) */
static void nu_initializeState_Wait(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0;
    LFS(0, F_0_9D54);
    R(0) = 60;
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    st16(base, (R(3) + 1020), R(4));
    st16(base, (R(3) + 1022), R(4));
    st16(base, (R(3) + 1024), R(4));
    gm_set_u32(R(3) + 1036, R(0));
}

/* 0x80873B90: daNut_c::finalizeState_Wait (its StateID's, sinit) */
static void nu_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80873BA0: daNut_c::executeState_Wait (its StateID's, sinit) */
static void nu_executeState_Wait(GM_CTX) {
    I2_FN(0x80873BA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + 1020));
    if (CMPS(R(4), 0) > 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = NU_SID_MOVE;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80873BE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u32(R(3) + 1036);
    if (CMPS(R(0), 0) > 0) {
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(3) + 1036, R(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = -512;
        st16(base, (R(3) + 1022), R(0));
        return;
    }
    R(0) = (int16_t)ld16(base, (R(3) + 1024));
    R(5) = (int16_t)ld16(base, (R(3) + 1022));
    R(0) = R(4) - R(0);
    st16(base, (R(3) + 1020), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), R(5)) < 0) {
        st16(base, (R(3) + 1020), R(5));
    }
    R(3) = R(31);
    BL(0x80873C34u, hle_fn_2_106110);
    R(3) = R(31);
    BL(0x80873C3Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = (int16_t)ld16(base, (R(31) + 1020));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(0) + R(3);
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80873C58u, abs_802DE514);
        R(4) = 0x80430000u;
        NV_R(28, (int16_t)R(3));
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 16;
        NV_R(30, gm_u32(R(31) + 0));
        R(4) = R(31) + AC_POS_X;
        BL(0x80873C74u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(5) = R(30);
        R(7) = R(28);
        R(6) = sp + 16;
        R(4) = 759;
        R(8) = 0;
        BL(0x80873C90u, fn_801995A0);
    }
    R(4) = 0x80940000u;
    R(3) = R(31) + 492;
    LFS(0, F_M1);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    BL(0x80873CA8u, checkWall__5dBc_cFPf_8006FA40);
    R(0) = gm_u32(R(31) + 628);
    R(0) = R(0) & 0x2Au;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        R(0) = 0;
        LFS(1, F_0_9D54);
        LFS(0, R(31) + AC_LAST_POS_X);
        st16(base, (R(31) + 1022), R(0));
        st16(base, (R(31) + 1020), R(0));
        STFS(R(31) + AC_SPEED_X, 1);
        STFS(R(31) + AC_POS_X, 0);
    }
}

/* 0x80873D00: daNut_c::initializeState_Move (its StateID's, sinit) */
static void nu_initializeState_Move(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1022), R(0));
}

/* 0x80873D10: daNut_c::finalizeState_Move (its StateID's, sinit) */
static void nu_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80873D20: daNut_c::executeState_Move (its StateID's, sinit) */
static void nu_executeState_Move(GM_CTX) {
    I2_FN(0x80873D20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + 1024));
    R(0) = (int16_t)ld16(base, (R(3) + 1020));
    R(5) = (int16_t)ld16(base, (R(3) + 1022));
    R(0) = R(0) - R(4);
    st16(base, (R(3) + 1020), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), R(5)) < 0) {
        st16(base, (R(3) + 1020), R(5));
    }
    R(3) = R(31);
    BL(0x80873D6Cu, hle_fn_2_106110);
    R(3) = R(31);
    BL(0x80873D74u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(5) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 492;
    R(0) = (int16_t)ld16(base, (R(31) + 1020));
    R(4) = 0;
    R(0) = R(5) + R(0);
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    BL(0x80873D90u, checkWall__5dBc_cFPf_8006FA40);
    R(0) = gm_u32(R(31) + 628);
    R(0) = R(0) & 0x15u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(1, R(31) + AC_LAST_POS_X);
        LFS(0, F_0_9D54);
        STFS(R(31) + AC_POS_X, 1);
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(3) = (int16_t)ld16(base, (R(31) + 1020));
    BL(0x80873DB8u, abs_802DE514);
    R(4) = 0x80430000u;
    NV_R(28, (int16_t)R(3));
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    NV_R(30, gm_u32(R(31) + 0));
    R(4) = R(31) + AC_POS_X;
    BL(0x80873DD4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = R(30);
    R(7) = R(28);
    R(6) = sp + 8;
    R(4) = 758;
    R(8) = 0;
    BL(0x80873DF0u, fn_801995A0);
    R(0) = gm_u32(R(31) + 628);
    R(0) = R(0) & 0x2Au;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + AC_LAST_POS_X);
        STFS(R(31) + AC_POS_X, 0);
        R(3) = R(31) + 916;
        R(4) = NU_SID_WAIT;
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80873E20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = (int16_t)ld16(base, (R(31) + 1020));
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + AC_LAST_POS_X);
        STFS(R(31) + AC_POS_X, 0);
        R(3) = R(31) + 916;
        R(4) = NU_SID_WAIT;
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80873E54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80873E80: not read further (by use): calls search__7fBase_cFUi, nu_73ee0; fields + 4, + 8 */
static void nu_73e80(GM_CTX) {
    I2_FN(0x80873E80u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + FB_PARAM);
    BL(0x80873EA4u, hle_search__7fBase_cFUi);
    R(0) = gm_u32(R(31) + 0);
    gm_set_u32(R(30) + 0, R(0));
    R(0) = ld16(base, (R(3) + 256));
    R(3) = R(30);
    st16(base, (R(30) + FB_PROF_NAME), R(0));
    BL(0x80873EBCu, hle_fn_2_106730);
}

/* 0x80873EE0: not read further (by use): calls search__7fBase_cFUi, CosFIdx__Q24nw4r4mathFf, fn_80057D30; fields + 0, + 4, + 8 */
static void nu_73ee0(GM_CTX) {
    I2_FN(0x80873EE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + FB_PARAM);
    NV_R(30, NU_RO_9CD8);
    BL(0x80873F10u, hle_search__7fBase_cFUi);
    R(4) = 0x10000u;
    R(6) = ld16(base, (R(3) + 256));
    R(5) = ld16(base, (R(31) + FB_PROF_NAME));
    R(0) = R(4) - 1;
    NV_R(29, R(3));
    R(0) = R(0) - R(5);
    cr_cmp_u(ctx, 0, R(6), R(5));
    R(0) = R(6) + R(0);
    R(4) = R(0) & 0xFFFFu;
    if (!CR_BIT(ctx, 0)) {
        R(0) = R(6) - R(5);
        R(4) = R(0) & 0xFFFFu;
    }
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(30) + 168;
    R(0) = rotl32(R(0), 30) & 0x4u;
    R(0) = gm_u32(R(3) + R(0));
    { uint32_t s_ = R(0) & 63; int32_t v_ = (int32_t)R(4); uint32_t res_ = s_ > 31 ? (v_ >> 31) : (v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
    R(0) = R(0) & 0xFFFFu;
    NV_R(27, R(4) - R(0));
    R(0) = R(27) & 0xFFFFu;
    if (CMPU(R(0), 0x7C00u) > 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 0, R(0));
        R(11) = sp + 48;
        return;
    }
    R(3) = gm_u32(R(31) + 0);
    BL(0x80873F7Cu, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 908);
        if (CMPU(R(0), 0x1u) != 0) {
            if (CMPU(R(0), 0x2u) != 0) {
                R(11) = sp + 48;
                return;
            }
        }
        LFS(1, R(3) + 236);
        LFS(0, R(30) + 124);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = 0;
            gm_set_u32(R(31) + 0, R(0));
        } else {
            LFS(1, R(29) + 1032);
            R(3) = sp + 8;
            LFS(0, R(30) + 116);
            st16(base, sp + 8, R(27));
            FS(31, F(0) * F(1));
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, R(30) + 176);
            FS(1, F(0) * F(1));
            BL(0x80873FDCu, hle_CosFIdx__Q24nw4r4mathFf);
            FS(1, F(31) * F(1));
            LFS(0, R(29) + 176);
            R(3) = R(28);
            FS(1, F(0) + F(1));
            BL(0x80873FF0u, hle_fn_80057D30);
        }
    }
    R(11) = sp + 48;
}

/* 0x80874010: daNut_c::dtor (vtable 0x80971D10 + 0x48) */
static void nu_dtor(GM_CTX) {
    I2_FN(0x80874010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 12;
        R(4) = FN_NU_732B0;
        R(6) = 12;
        R(3) = R(3) + 1080;
        BL(0x8087404Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x80874058u, hle_fn_8016A340);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x80874064u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80874070u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80874080u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808740A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void nu_sinit(GM_CTX) {
    I2_FN(0x808740A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, NU_PROFILE);
    R(3) = R(29) + 264;
    NV_R(27, gm_u32(R(29) + 264));
    R(6) = R(29) + 276;
    R(5) = R(29) + 288;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, NU_BSS_D278);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 336;
    R(10) = gm_u32(R(29) + 276);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 288);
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
    BL(0x80874124u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, NU_DATA_1E68);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80870000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 16992;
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
    BL(0x8087418Cu, __register_global_object_8076D820);
    R(3) = R(29) + 300;
    R(6) = R(29) + 312;
    R(5) = R(29) + 324;
    NV_R(27, gm_u32(R(29) + 300));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 360;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 312);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 324);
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
    BL(0x808741ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 16992;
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
    BL(0x80874248u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x808743E0: the profile's build (OBJ_CENTER): new daObjCenter_c, its constructor inlined (the vtable 0x80971EAC) */
static void oc_build(GM_CTX) {
    I2_FN(0x808743E0u);
    R(3) = 928;
    BL(0x808743F8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80874408u, hle___ct__13dStageActor_cFv);
        R(3) = OC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80874430: daObjCenter_c::create (vtable 0x80971EAC + 0x8) */
static void oc_create(GM_CTX) {
    GM_FN(0x80874430u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_0_9D98);
    R(4) = 0;
    R(7) = gm_u32(R(3) + FB_PARAM);
    STFS(R(3) + 208, 0);
    R(0) = rotl32(R(7), 20) & 0x1u;
    CR0(ctx, R(0));
    R(6) = rotl32(R(7), 15) & 0x7800u;
    R(5) = rotl32(R(7), 17) & 0x1E0u;
    STFS(R(3) + 212, 0);
    STFS(R(3) + 216, 0);
    gm_set_u8(R(3) + 924, (uint8_t)R(7));
    st16(base, (R(3) + 920), R(6));
    st16(base, (R(3) + 918), R(5));
    gm_set_u8(R(3) + 923, (uint8_t)R(4));
    gm_set_u8(R(3) + 922, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = (int16_t)R(5);
        R(0) = 0x43300000u;
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(4));
        R(5) = 0x80940000u;
        gm_set_u32(sp + 8, R(0));
        R(4) = 0x80940000u;
        { uint32_t ea_ = (R(5) - 25184); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        LFS(0, R(4) - 25188);
        FS(1, F(1) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 20);
        st16(base, (R(3) + 918), R(0));
    }
    R(4) = 0;
    R(0) = -16384;
    st16(base, (R(3) + 914), R(4));
    st16(base, (R(3) + 916), R(4));
    st16(base, (R(3) + 260), R(0));
    R(3) = 1;
}

/* 0x808744E0: daObjCenter_c::execute (vtable 0x80971EAC + 0x20) */
static void oc_execute(GM_CTX) {
    I2_FN(0x808744E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 923);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u8(R(3) + 923, (uint8_t)R(0));
        R(3) = 1;
        return;
    }
    R(0) = (int16_t)ld16(base, (R(3) + 916));
    R(4) = sp + 8;
    st16(base, (R(3) + 914), R(0));
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625_9DA8);
    FS(1, F(0) * F(1));
    BL(0x80874534u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = (int16_t)ld16(base, (R(31) + 920));
    R(4) = 0x43300000u;
    R(5) = 0x80940000u;
    R(3) = 0x80940000u;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    LFS(0, F_49152);
    gm_set_u32(sp + 16, R(4));
    { uint32_t ea_ = (R(5) - 25184); FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    R(0) = gm_u8(R(31) + 922);
    FS(2, F(2) - F(3));
    R(3) = (int16_t)ld16(base, (R(31) + 916));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = (int16_t)ld16(base, (R(31) + 918));
    FS(1, F(2) * F(1));
    R(3) = R(3) + R(0);
    st16(base, (R(31) + 916), R(3));
    FS(0, F(0) + F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = (int16_t)ld16(base, (R(31) + 914));
        R(3) = R(3) & 0xC000u;
        R(0) = R(0) & 0xC000u;
        if (CMPS(R(0), R(3)) == 0) {
            R(3) = 1;
            return;
        }
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) + 0x0u;
            if (CMPU(R(0), 0x8000u) != 0) {
                R(3) = 1;
                return;
            }
        }
        R(0) = gm_u32(R(31) + FB_PARAM);
        R(0) = rotl32(R(0), 20) & 0xF0u;
        gm_set_u8(R(31) + 923, (uint8_t)R(0));
        R(3) = 1;
        return;
    }
    R(0) = (int16_t)ld16(base, (R(31) + 914));
    R(3) = R(3) & 0xC000u;
    R(0) = R(0) & 0xC000u;
    if (CMPS(R(0), R(3)) != 0) {
        if (CMPS(R(3), 16384) != 0) {
            R(0) = R(3) + 0x0u;
            if (CMPU(R(0), 0xC000u) != 0) {
                R(3) = 1;
                return;
            }
        }
        R(0) = gm_u32(R(31) + FB_PARAM);
        R(0) = rotl32(R(0), 20) & 0xF0u;
        gm_set_u8(R(31) + 923, (uint8_t)R(0));
    }
    R(3) = 1;
}

/* 0x80874620: daObjCenter_c::dtor (vtable 0x80971EAC + 0x48) */
static void oc_dtor(GM_CTX) {
    I2_FN(0x80874620u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8087464Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8087465Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80874680: the profile's build (OBJ_CENTER2): new daObjCenter2_c, its constructor inlined (the vtable 0x80971F90) */
static void ob_build(GM_CTX) {
    I2_FN(0x80874680u);
    R(3) = 1000;
    BL(0x80874698u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808746A8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = OB_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808746D0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 4 (by use) */
static void ob_playSound_46d0(GM_CTX) {
    I2_FN(0x808746D0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 23) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(5) + 172;
        BL(0x80874704u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 571;
        R(6) = 0;
        BL(0x80874718u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
}

/* 0x80874730: daObjCenter2_c::create (vtable 0x80971F90 + 0x8) */
static void ob_create(GM_CTX) {
    I2_FN(0x80874730u);
    R(4) = 0;
    R(7) = 0x80430000u;
    NV_R(31, OB_BSS_D2F8);
    NV_R(30, R(3));
    R(6) = R(30) + 986;
    R(8) = gm_u32(R(3) + FB_PARAM);
    gm_set_u8(R(3) + 910, (uint8_t)R(4));
    R(4) = R(30) + AC_POS_X;
    R(0) = rotl32(R(8), 20) & 0x1u;
    R(5) = R(8) & 0xFFu;
    gm_set_u8(R(3) + 993, (uint8_t)R(0));
    gm_set_u8(R(3) + 994, (uint8_t)R(8));
    R(3) = gm_u32(D_80429E70);
    BL(0x80874780u, fn_8008DD50);
    if (CMPS(R(3), 0) == 0) {
        R(4) = gm_u8(R(30) + 993);
        R(3) = D_8042C1A0;
        R(0) = gm_u32(R(30) + FB_PARAM);
        R(3) = gm_u8(R(3) + R(4));
        R(0) = rotl32(R(0), 16) & 0xF000u;
        R(3) = (int8_t)R(3);
        R(3) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(3) + 0x10000u;
        R(0) = R(3) - 16384;
        st16(base, (R(30) + 986), R(0));
    }
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(4) = rotl32(R(0), 12) & 0x7u;
    if (CMPU(R(4), 0x7u) >= 0) {
        R(4) = 0;
    }
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(5) = (int16_t)ld16(base, (R(30) + 986));
    R(3) = OB_RO_9DB0;
    R(6) = rotl32(R(0), 16) & 0x3u;
    R(3) = (int16_t)ld16(base, (R(3) + R(4)));
    R(0) = rotl32(R(0), 22) & 0x3u;
    st16(base, (R(30) + 984), R(3));
    R(4) = 0x80430000u;
    gm_set_u8(R(30) + 992, (uint8_t)R(6));
    R(3) = D_80429D18;
    st16(base, (R(30) + AC_ANGLE_Z), R(5));
    gm_set_u8(R(30) + 995, (uint8_t)R(0));
    R(4) = gm_u32(R(4) - 25136);
    R(4) = R(4) + 0x90000u;
    gm_set_u8(R(4) + 277, (uint8_t)R(0));
    R(0) = gm_u8(R(3) + 1);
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
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 992);
            if (CMPS(R(0), 0) == 0) {
                R(4) = gm_u8(R(30) + 993);
                R(3) = D_8042C1A0;
                R(0) = gm_u32(R(30) + FB_PARAM);
                R(4) = gm_u8(R(3) + R(4));
                R(3) = R(30) + 916;
                R(0) = rotl32(R(0), 20) & 0xF000u;
                R(6) = (int16_t)ld16(base, (R(30) + 986));
                R(5) = (int8_t)R(4);
                R(4) = R(31) + 80;
                R(0) = ((int32_t)R(5) * (int32_t)R(0));
                R(0) = R(6) + R(0);
                st16(base, (R(30) + AC_ANGLE_Z), R(0));
                R(12) = gm_u32(R(30) + 916);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8087489Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 1;
                return;
            }
            if (CMPU(R(0), 0x1u) == 0) {
                R(0) = gm_u8(R(30) + 993);
                R(0) = R(0) ^ 0x1u;
                gm_set_u8(R(30) + 993, (uint8_t)R(0));
            }
        }
    }
    R(0) = gm_u8(R(30) + 992);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 16;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808748DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 144;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80874900u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(4) = R(31) + 80;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087491Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80874940: daObjCenter2_c::execute (vtable 0x80971F90 + 0x20) */
static void ob_execute(GM_CTX) {
    I2_FN(0x80874940u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u8(D_80429CFA);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(3) + 990, (uint8_t)R(0));
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087497Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(31) + 995);
    if (CMPS(R(0), 0) != 0) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = 0x43300000u;
        R(5) = 0x80940000u;
        R(4) = 0x80940000u;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(3));
        R(3) = 0x80940000u;
        { uint32_t ea_ = (R(5) - 25144); FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 24, R(0));
        LFS(1, R(4) - 25152);
        { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
        LFS(0, R(3) - 25148);
        FS(2, F(2) - F(3));
        FS(1, F(2) / F(1));
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        if (wm_fge(GM_PASS, 1, 0)) {
            FS(0, F(1) - F(0));
        } else {
            FS(0, F(0) - F(1));
        }
        R(3) = 0x80940000u;
        R(4) = 0x80430000u;
        LFS(1, F_1_9DC4);
        R(0) = 3;
        R(3) = gm_u32(DBG_C_M_BG_P);
        FS(2, F(1) - F(0));
        R(3) = R(3) + 0x90000u;
        gm_set_u8(R(3) + 276, (uint8_t)R(0));
        FS(0, F(2) * F(2));
        R(3) = gm_u32(DBG_C_M_BG_P);
        FS(0, F(2) * F(0));
        R(3) = R(3) + 0x90000u;
        FS(0, F(1) - F(0));
        STFS(R(3) + 272, 0);
        R(3) = gm_u32(DBG_C_M_BG_P);
        LFS(0, R(31) + AC_POS_Z);
        LFS(1, R(31) + AC_POS_Y);
        R(3) = R(3) + 0x90000u;
        LFS(2, R(31) + AC_POS_X);
        STFS(R(3) + 260, 2);
        STFS(R(3) + 264, 1);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        STFS(R(3) + 268, 0);
    }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80874A60: not read further (by use): no calls; fields + 4, + 993 */
static void ob_74a60(GM_CTX) {
    R(5) = gm_u8(R(3) + 993);
    R(4) = D_8042C1A0;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(3) = gm_u8(R(4) + R(5));
    R(0) = rotl32(R(0), 16) & 0xF000u;
    R(3) = (int8_t)R(3);
    R(3) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(3) + 0x10000u;
    R(0) = R(3) - 16384;
    R(3) = (int16_t)R(0);
}

/* 0x80874A90: not read further (by use): calls ob_playSound_46d0; fields + 990, + 991 */
static void ob_74a90(GM_CTX) {
    I2_FN(0x80874A90u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 990);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 991);
        if (CMPS(R(0), 0) == 0) {
            BL(0x80874AC0u, hle_fn_2_106F20);
            R(0) = 1;
            gm_set_u8(R(31) + 991, (uint8_t)R(0));
        }
    }
}

/* 0x80874AE0: daObjCenter2_c::initializeState_ReturnHome (its StateID's, sinit) */
static void ob_initializeState_ReturnHome(GM_CTX) {
    R(5) = gm_u32(R(3) + FB_PARAM);
    R(0) = (int16_t)ld16(base, (R(3) + 986));
    R(8) = 1;
    R(5) = rotl32(R(5), 20) & 0x1u;
    R(7) = 0;
    R(6) = R(5) ^ 0x1u;
    R(4) = D_8042C1A0;
    R(4) = gm_u8(R(4) + R(6));
    R(5) = (int16_t)ld16(base, (R(3) + 984));
    R(4) = (int8_t)R(4);
    gm_set_u8(R(3) + 990, (uint8_t)R(8));
    R(4) = ((int32_t)R(5) * (int32_t)R(4));
    gm_set_u8(R(3) + 991, (uint8_t)R(7));
    gm_set_u8(R(3) + 993, (uint8_t)R(6));
    gm_set_u32(R(3) + 976, R(4));
    st16(base, (R(3) + 988), R(0));
}

/* 0x80874B30: daObjCenter2_c::finalizeState_ReturnHome (its StateID's, sinit) */
static void ob_finalizeState_ReturnHome(GM_CTX) {
    return;
}

/* 0x80874B40: daObjCenter2_c::executeState_ReturnHome (its StateID's, sinit) */
static void ob_executeState_ReturnHome(GM_CTX) {
    I2_FN(0x80874B40u);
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
        R(4) = OB_SID_GOAIM;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80874B9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = (int16_t)ld16(base, (R(3) + 988));
    R(5) = (int16_t)ld16(base, (R(3) + 260));
    if (CMPS(R(0), R(5)) != 0) {
        R(4) = gm_u32(R(3) + 976);
        R(0) = (int16_t)R(4);
        R(0) = R(5) + R(0);
        st16(base, (R(3) + 260), R(0));
        R(3) = R(4);
        BL(0x80874BC8u, labs_802DE524);
        NV_R(29, (int16_t)ld16(base, (R(31) + 988)));
        NV_R(30, R(3));
        R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(3) = R(0) - R(29);
        BL(0x80874BDCu, abs_802DE514);
        if (CMPS(R(3), R(30)) < 0) {
            R(0) = gm_u32(R(31) + FB_PARAM);
            st16(base, (R(31) + AC_ANGLE_Z), R(29));
            R(0) = rotl32(R(0), 24) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(4) = 0;
                R(3) = gm_u32(R(3) - 24568);
                R(5) = 3;
                R(6) = 0;
                R(7) = 0;
                BL(0x80874C10u, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
            }
        }
    }
}

/* 0x80874C30: daObjCenter2_c::initializeState_GoAim (its StateID's, sinit) */
static void ob_initializeState_GoAim(GM_CTX) {
    R(8) = gm_u32(R(3) + FB_PARAM);
    R(0) = gm_u8(R(3) + 992);
    R(10) = 1;
    R(7) = rotl32(R(8), 20) & 0x1u;
    R(4) = D_8042C1A0;
    R(4) = gm_u8(R(4) + R(7));
    R(9) = 0;
    R(6) = (int16_t)ld16(base, (R(3) + 984));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(5) = (int8_t)R(4);
    gm_set_u8(R(3) + 990, (uint8_t)R(10));
    R(0) = ((int32_t)R(6) * (int32_t)R(5));
    gm_set_u8(R(3) + 991, (uint8_t)R(9));
    gm_set_u8(R(3) + 993, (uint8_t)R(7));
    gm_set_u32(R(3) + 976, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(8), 20) & 0xF000u;
        R(4) = (int16_t)ld16(base, (R(3) + 986));
        R(0) = ((int32_t)R(5) * (int32_t)R(0));
        R(0) = R(4) + R(0);
        st16(base, (R(3) + 988), R(0));
        return;
    }
    R(0) = (int16_t)ld16(base, (R(3) + 986));
    st16(base, (R(3) + 988), R(0));
}

/* 0x80874CA0: daObjCenter2_c::finalizeState_GoAim (its StateID's, sinit) */
static void ob_finalizeState_GoAim(GM_CTX) {
    return;
}

/* 0x80874CB0: daObjCenter2_c::executeState_GoAim (its StateID's, sinit) */
static void ob_executeState_GoAim(GM_CTX) {
    I2_FN(0x80874CB0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 992);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_9 = 0;
    if (CR_BIT(ctx, 2)) {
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
        if (!CR_BIT(ctx, 2)) {
            skip_9 = 1;
        }
        if (!skip_9) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = OB_SID_RETURNHOME;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80874D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    if (!skip_9) {
        R(4) = (int16_t)ld16(base, (R(3) + 988));
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        if (CMPS(R(4), R(0)) == 0) {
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
            if (!CR_BIT(ctx, 2)) {
                R(5) = gm_u8(R(3) + 993);
                R(4) = D_8042C1A0;
                R(0) = gm_u32(R(3) + 4);
                R(5) = gm_u8(R(4) + R(5));
                R(0) = rotl32(R(0), 20) & 0xF000u;
                R(6) = (int16_t)ld16(base, (R(3) + 986));
                R(5) = (int8_t)R(5);
                R(4) = OB_SID_GOAIM;
                R(0) = ((int32_t)R(5) * (int32_t)R(0));
                R(0) = (int16_t)R(0);
                R(0) = R(6) + R(0);
                st16(base, (R(3) + 986), R(0));
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80874D9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
    }
    R(0) = (int16_t)ld16(base, (R(3) + 988));
    R(5) = (int16_t)ld16(base, (R(3) + 260));
    if (CMPS(R(0), R(5)) != 0) {
        R(4) = gm_u32(R(3) + 976);
        R(0) = (int16_t)R(4);
        R(0) = R(5) + R(0);
        st16(base, (R(3) + 260), R(0));
        R(3) = R(4);
        BL(0x80874DC8u, labs_802DE524);
        NV_R(29, (int16_t)ld16(base, (R(31) + 988)));
        NV_R(30, R(3));
        R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(3) = R(0) - R(29);
        BL(0x80874DDCu, abs_802DE514);
        if (CMPS(R(3), R(30)) < 0) {
            st16(base, (R(31) + AC_ANGLE_Z), R(29));
            R(3) = 0x80430000u;
            R(5) = gm_u8(R(31) + 994);
            R(4) = R(31) + AC_POS_X;
            R(3) = gm_u32(R(3) - 24976);
            R(6) = (int16_t)ld16(base, (R(31) + 988));
            BL(0x80874E00u, fn_8008DDB0);
            R(0) = gm_u32(R(31) + FB_PARAM);
            R(0) = rotl32(R(0), 24) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(4) = 0;
                R(3) = gm_u32(R(3) - 24568);
                R(5) = 3;
                R(6) = 0;
                R(7) = 0;
                BL(0x80874E28u, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
            }
        }
    }
}

/* 0x80874E50: daObjCenter2_c::initializeState_Move (its StateID's, sinit) */
static void ob_initializeState_Move(GM_CTX) {
    R(0) = gm_u8(R(3) + 993);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(3) + 984));
        R(0) = (uint32_t)-(int32_t)R(0);
        R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
        gm_set_u32(R(3) + 976, R(0));
        return;
    }
    R(0) = (int16_t)ld16(base, (R(3) + 984));
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x80874E80: daObjCenter2_c::finalizeState_Move (its StateID's, sinit) */
static void ob_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80874E90: daObjCenter2_c::executeState_Move (its StateID's, sinit) */
static void ob_executeState_Move(GM_CTX) {
    I2_FN(0x80874E90u);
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
        R(0) = (int16_t)ld16(base, (R(3) + 984));
        R(0) = (uint32_t)-(int32_t)R(0);
        NV_R(30, rotl32(R(0), 12) & 0xFFFFF000u);
    } else {
        R(0) = (int16_t)ld16(base, (R(3) + 984));
        NV_R(30, rotl32(R(0), 12) & 0xFFFFF000u);
    }
    R(0) = gm_u8(R(3) + 993);
    if (CMPS(R(0), 0) != 0) {
        NV_R(30, (uint32_t)-(int32_t)R(30));
    }
    { int32_t v_ = (int32_t)R(30); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(3) = (v_ >> 7); }
    BL(0x80874F00u, labs_802DE524);
    R(0) = gm_u32(R(31) + 976);
    if (CMPS(R(0), R(30)) != 0) {
        if (CMPS(R(30), 0) < 0) {
            R(0) = R(0) - R(3);
            gm_set_u32(R(31) + 976, R(0));
            if (CMPS(R(0), R(30)) < 0) {
                gm_set_u32(R(31) + 976, R(30));
            }
        } else {
            R(0) = R(0) + R(3);
            gm_set_u32(R(31) + 976, R(0));
            if (CMPS(R(0), R(30)) > 0) {
                gm_set_u32(R(31) + 976, R(30));
            }
        }
    }
    R(0) = gm_u32(R(31) + 976);
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFu) != 0; R(0) = (v_ >> 12); }
    R(0) = (int16_t)R(0);
    R(0) = R(3) + R(0);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x80874F70: daObjCenter2_c::dtor (vtable 0x80971F90 + 0x48) */
static void ob_dtor(GM_CTX) {
    I2_FN(0x80874F70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80874F9Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80874FACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80874FD0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ob_sinit(GM_CTX) {
    I2_FN(0x80874FD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(28, OB_PROFILE);
    R(3) = R(28) + 240;
    NV_R(27, gm_u32(R(28) + 240));
    R(6) = R(28) + 252;
    R(5) = R(28) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, OB_BSS_D2F8);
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
    BL(0x80875054u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, OB_DATA_2140);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80870000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 21072;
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
    BL(0x808750BCu, __register_global_object_8076D820);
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
    BL(0x8087511Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 21072;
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
    BL(0x80875178u, __register_global_object_8076D820);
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
    BL(0x808751D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 21072;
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
    BL(0x80875234u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x808753D0: the profile's build (AC_OBJ_CLEAR_BLOCK): new daObjClearBlock_c, its constructor inlined (the vtable 0x80972188) */
static void ocb_build(GM_CTX) {
    I2_FN(0x808753D0u);
    R(3) = 1008;
    BL(0x808753E8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808753F8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = OCB_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80875420: daObjClearBlock_c::create (vtable 0x80972188 + 0x8) */
static void ocb_create(GM_CTX) {
    I2_FN(0x80875420u);
    gptr sp = gm_frame_sp;
    R(5) = OCB_RO_9DD0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = R(0) & 0xFu;
    R(8) = rotl32(R(0), 28) & 0xFu;
    R(7) = rotl32(R(0), 24) & 0xFu;
    R(6) = rotl32(R(0), 20) & 0xFu;
    R(0) = rotl32(R(0), 16) & 0xFu;
    gm_set_u32(R(3) + 976, R(4));
    R(4) = R(31);
    gm_set_u32(R(3) + 988, R(8));
    gm_set_u32(R(3) + 992, R(7));
    gm_set_u32(R(3) + 980, R(6));
    gm_set_u32(R(3) + 984, R(0));
    R(3) = R(3) + 328;
    BL(0x80875474u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x8087547Cu, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = OCB_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80875498u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808754B0: daObjClearBlock_c::execute (vtable 0x80972188 + 0x20) */
static void ocb_execute(GM_CTX) {
    I2_FN(0x808754B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808754D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x808754E4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(0) = 0;
    st16(base, (R(31) + 996), R(0));
    R(3) = 1;
}

/* 0x80875510: not read further (by use): no calls; fields + 4 */
static void ocb_75510(GM_CTX) {
    GM_FN(0x80875510u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = gm_u32(R(4) + 4);
    R(4) = 0x80940000u;
    LFS(0, F_0_9DF4);
    LFS(2, R(5) + 236);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(4) = gm_u32(R(3) + 4);
            R(0) = gm_u8(R(4) + 1000);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80940000u;
                R(0) = 1;
                LFS(0, F_2);
                st16(base, (R(4) + 996), R(0));
                FS(0, F(0) * F(1));
                LFS(2, R(5) + 176);
                LFS(1, R(5) + 180);
                LFS(3, R(5) + 172);
                FS(0, F(2) - F(0));
                STFS(sp + 8, 3);
                STFS(R(5) + 176, 0);
                STFS(sp + 16, 1);
                STFS(sp + 12, 0);
                STFS(R(5) + 180, 1);
            }
        }
    }
}

/* 0x80875590: not read further (by use): calls ocb_75510, ocb_75510; fields + 112, + 120 */
static void ocb_75590(GM_CTX) {
    R(5) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(1, R(3) + 112);
        R(5) = 0;
        hle_fn_2_107D60(ctx, base); return;
    }
    if (CMPU(R(0), 0x2u) != 0) return;
    LFS(1, R(3) + 120);
    R(5) = 1;
    hle_fn_2_107D60(ctx, base); return;
}

/* 0x808755C0: (empty; no StateID or vtable here refers to it) (by use) */
static void ocb_noop_755c0(GM_CTX) {
    return;
}

/* 0x808755D0: not read further (by use): calls getUnitType__5dBc_cFffUc; fields + 980, + 988 */
static void ocb_755d0(GM_CTX) {
    I2_FN(0x808755D0u);
    gptr sp = gm_frame_sp;
    R(4) = gm_u32(R(3) + 980);
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u32(R(3) + 988);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 1;
            return;
        }
    }
    LFS(2, R(3) + 172);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    LFS(0, R(3) + 176);
    STFS(sp + 8, 2);
    STFS(sp + 12, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 20, R(4));
        R(5) = 0x80940000u;
        R(4) = 0x80940000u;
        gm_set_u32(sp + 16, R(0));
        { uint32_t ea_ = (R(5) - 25088); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        R(0) = gm_u32(R(3) + 984);
        FS(1, F(0) - F(1));
        LFS(0, R(4) - 25092);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        FS(0, F(0) * F(1));
        if (CR_BIT(ctx, 2)) {
            FS(0, F(2) - F(0));
            STFS(sp + 8, 0);
        } else {
            FS(0, F(2) + F(0));
            STFS(sp + 8, 0);
        }
    }
    R(4) = gm_u32(R(3) + 988);
    if (CMPS(R(4), 0) != 0) {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 20, R(4));
        R(5) = 0x80940000u;
        R(4) = 0x80940000u;
        gm_set_u32(sp + 16, R(0));
        { uint32_t ea_ = (R(5) - 25088); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        R(0) = gm_u32(R(3) + 992);
        FS(1, F(0) - F(1));
        LFS(0, R(4) - 25092);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        FS(1, F(0) * F(1));
        if (CR_BIT(ctx, 2)) {
            LFS(0, sp + 12);
            FS(0, F(0) + F(1));
            STFS(sp + 12, 0);
        } else {
            LFS(0, sp + 12);
            FS(0, F(0) - F(1));
            STFS(sp + 12, 0);
        }
    }
    LFS(1, R(3) + 172);
    LFS(2, R(3) + 176);
    R(3) = 0;
    BL(0x808756C8u, hle_getUnitType__5dBc_cFffUc);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x808756E0: daObjClearBlock_c::initializeState_Wait (its StateID's, sinit) */
static void ocb_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x808756F0: daObjClearBlock_c::finalizeState_Wait (its StateID's, sinit) */
static void ocb_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80875700: daObjClearBlock_c::executeState_Wait (its StateID's, sinit) */
static void ocb_executeState_Wait(GM_CTX) {
    I2_FN(0x80875700u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 998));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 998), R(0));
    }
    R(0) = 0;
    gm_set_u8(R(3) + 1000, (uint8_t)R(0));
    R(3) = R(31);
    BL(0x80875738u, hle_fn_2_107E20);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 1000, (uint8_t)R(0));
    }
    LFS(1, R(31) + AC_POS_X);
    R(3) = 0;
    LFS(2, R(31) + AC_POS_Y);
    BL(0x80875758u, hle_getUnitType__5dBc_cFffUc);
    if (CMPS(R(3), 0) == 0) {
        R(0) = ld16(base, (R(31) + 998));
        if (CMPS(R(0), 0) == 0) {
            R(0) = ld16(base, (R(31) + 996));
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(31) + 1000);
                if (CMPS(R(0), 0) == 0) {
                    R(4) = 0x80940000u;
                    R(3) = 0x80430000u;
                    LFS(1, F_8);
                    R(6) = 2;
                    LFS(0, R(31) + AC_POS_X);
                    R(5) = 0;
                    R(3) = gm_u32(R(3) - 25064);
                    R(0) = 1;
                    FS(0, F(0) - F(1));
                    R(4) = sp + 8;
                    STFS(sp + 8, 0);
                    LFS(0, R(31) + AC_POS_Y);
                    FS(0, F(1) + F(0));
                    gm_set_u32(sp + 16, R(6));
                    STFS(sp + 12, 0);
                    gm_set_u32(sp + 20, R(5));
                    gm_set_u8(sp + 24, (uint8_t)R(6));
                    gm_set_u8(sp + 25, (uint8_t)R(5));
                    gm_set_u8(sp + 26, (uint8_t)R(0));
                    BL(0x808757D4u, fn_800882E0);
                    R(0) = 16;
                    st16(base, (R(31) + 998), R(0));
                }
            }
        }
    }
}

/* 0x808757F0: daObjClearBlock_c::dtor (vtable 0x80972188 + 0x48) */
static void ocb_dtor(GM_CTX) {
    I2_FN(0x808757F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8087581Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8087582Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80875850: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ocb_sinit(GM_CTX) {
    I2_FN(0x80875850u);
    gptr sp = gm_frame_sp;
    R(7) = OCB_PROFILE;
    R(3) = R(7) + 240;
    R(6) = R(7) + 252;
    R(5) = R(7) + 264;
    R(4) = R(7) + 280;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 240));
    R(10) = gm_u32(R(7) + 252);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 11320;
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
    BL(0x808758D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 11320;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, OCB_DATA_22B0);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_80875960;
    R(9) = gm_u32(sp + 24);
    R(5) = OCB_BSS_D3B8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 11320, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80875940u, __register_global_object_8076D820);
}

/* 0x80875AE0: the profile's build (OBJ_FRUITTREE): new daObjFruittree_c, its constructor inlined (the vtable 0x809723D8) */
static void of_build(GM_CTX) {
    I2_FN(0x80875AE0u);
    R(3) = 1472;
    BL(0x80875AFCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80875B0Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = OF_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80875B20u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80875B30u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x80875B3Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = OF_DATA_1528;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x80875B70: daObjFruittree_c::create (vtable 0x809723D8 + 0x8) */
static void of_create(GM_CTX) {
    I2_FN(0x80875B70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(31, R(3));
    NV_R(27, gm_u32(R(3) + FB_PARAM));
    NV_R(28, OF_PROFILE);
    NV_R(30, 0);
    NV_R(29, 0);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1316;
    BL(0x80875BB8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    NV_R(26, rotl32(R(27), 28) & 0xFu);
    CR0(ctx, R(26));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(5) = R(28) + 12;
        R(3) = gm_u32(R(3) - 24520);
        R(4) = R(28) + 36;
        R(3) = R(3) + 4;
        BL(0x80875BD8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    } else {
        R(3) = 0x80430000u;
        R(5) = R(28) + 48;
        R(3) = gm_u32(R(3) - 24520);
        R(4) = R(28) + 76;
        R(3) = R(3) + 4;
        BL(0x80875BF4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
    gm_set_u32(R(31) + 1344, R(3));
    int skip_13 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_13 = 1;
    }
    int skip_17 = 0;
    if (!skip_13) {
        NV_R(27, R(27) & 0xFu);
        CR0(ctx, R(27));
        int skip_10 = 0;
        int skip_11 = 0;
        int skip_12 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(27), 0x1u) == 0) {
                skip_10 = 1;
            }
            if (!skip_10) {
                if (CMPU(R(27), 0x2u) == 0) {
                    skip_11 = 1;
                }
                if (!skip_11) {
                    if (CMPU(R(27), 0x3u) == 0) {
                        skip_12 = 1;
                    }
                    if (!skip_12) {
                        skip_17 = 1;
                    }
                }
            }
        }
        if (!skip_17) {
            if (!skip_12) {
                if (!skip_11) {
                    if (!skip_10) {
                        R(3) = R(31) + 1344;
                        R(4) = R(28) + 96;
                        BL(0x80875C30u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
                        NV_R(30, R(3));
                        skip_17 = 1;
                    }
                    if (!skip_17) {
                        R(3) = R(31) + 1344;
                        R(4) = R(28) + 112;
                        BL(0x80875C44u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
                        NV_R(30, R(3));
                        skip_17 = 1;
                    }
                }
                if (!skip_17) {
                    R(3) = R(31) + 1344;
                    R(4) = R(28) + 128;
                    BL(0x80875C58u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
                    NV_R(30, R(3));
                    skip_17 = 1;
                }
            }
            if (!skip_17) {
                R(3) = R(31) + 1344;
                R(4) = R(28) + 144;
                BL(0x80875C6Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
                NV_R(30, R(3));
                skip_17 = 1;
            }
        }
    }
    if (!skip_17) {
        NV_R(27, R(27) & 0xFu);
        CR0(ctx, R(27));
        int skip_14 = 0;
        int skip_15 = 0;
        int skip_16 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(27), 0x1u) == 0) {
                skip_14 = 1;
            }
            if (!skip_14) {
                if (CMPU(R(27), 0x2u) == 0) {
                    skip_15 = 1;
                }
                if (!skip_15) {
                    if (CMPU(R(27), 0x3u) == 0) {
                        skip_16 = 1;
                    }
                    if (!skip_16) {
                        skip_17 = 1;
                    }
                }
            }
        }
        if (!skip_17) {
            if (!skip_16) {
                if (!skip_15) {
                    if (!skip_14) {
                        R(3) = R(31) + 1344;
                        R(4) = R(28) + 160;
                        BL(0x80875CA4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
                        NV_R(30, R(3));
                        skip_17 = 1;
                    }
                    if (!skip_17) {
                        R(3) = R(31) + 1344;
                        R(4) = R(28) + 180;
                        BL(0x80875CB8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
                        NV_R(30, R(3));
                        skip_17 = 1;
                    }
                }
                if (!skip_17) {
                    R(3) = R(31) + 1344;
                    R(4) = R(28) + 200;
                    BL(0x80875CCCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
                    NV_R(30, R(3));
                    skip_17 = 1;
                }
            }
            if (!skip_17) {
                R(3) = R(31) + 1344;
                R(4) = R(28) + 220;
                BL(0x80875CE0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
                NV_R(30, R(3));
            }
        }
    }
    gm_set_u32(sp + 16, R(30));
    R(3) = R(31) + 1348;
    R(4) = sp + 16;
    R(5) = R(31) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80875D04u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(31) + 1348;
    BL(0x80875D0Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
    int skip_21 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_21 = 1;
    }
    int skip_25 = 0;
    if (!skip_21) {
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        int skip_18 = 0;
        int skip_19 = 0;
        int skip_20 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(27), 0x1u) == 0) {
                skip_18 = 1;
            }
            if (!skip_18) {
                if (CMPU(R(27), 0x2u) == 0) {
                    skip_19 = 1;
                }
                if (!skip_19) {
                    if (CMPU(R(27), 0x3u) == 0) {
                        skip_20 = 1;
                    }
                    if (!skip_20) {
                        skip_25 = 1;
                    }
                }
            }
        }
        if (!skip_25) {
            if (!skip_20) {
                if (!skip_19) {
                    if (!skip_18) {
                        R(3) = R(31) + 1344;
                        R(4) = R(28) + 96;
                        BL(0x80875D44u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                        NV_R(29, R(3));
                        skip_25 = 1;
                    }
                    if (!skip_25) {
                        R(3) = R(31) + 1344;
                        R(4) = R(28) + 112;
                        BL(0x80875D58u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                        NV_R(29, R(3));
                        skip_25 = 1;
                    }
                }
                if (!skip_25) {
                    R(3) = R(31) + 1344;
                    R(4) = R(28) + 128;
                    BL(0x80875D6Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                    NV_R(29, R(3));
                    skip_25 = 1;
                }
            }
            if (!skip_25) {
                R(3) = R(31) + 1344;
                R(4) = R(28) + 144;
                BL(0x80875D80u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                NV_R(29, R(3));
                skip_25 = 1;
            }
        }
    }
    if (!skip_25) {
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        int skip_22 = 0;
        int skip_23 = 0;
        int skip_24 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(27), 0x1u) == 0) {
                skip_22 = 1;
            }
            if (!skip_22) {
                if (CMPU(R(27), 0x2u) == 0) {
                    skip_23 = 1;
                }
                if (!skip_23) {
                    if (CMPU(R(27), 0x3u) == 0) {
                        skip_24 = 1;
                    }
                    if (!skip_24) {
                        skip_25 = 1;
                    }
                }
            }
        }
        if (!skip_25) {
            if (!skip_24) {
                if (!skip_23) {
                    if (!skip_22) {
                        R(3) = R(31) + 1344;
                        R(4) = R(28) + 160;
                        BL(0x80875DB8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                        NV_R(29, R(3));
                        skip_25 = 1;
                    }
                    if (!skip_25) {
                        R(3) = R(31) + 1344;
                        R(4) = R(28) + 180;
                        BL(0x80875DCCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                        NV_R(29, R(3));
                        skip_25 = 1;
                    }
                }
                if (!skip_25) {
                    R(3) = R(31) + 1344;
                    R(4) = R(28) + 200;
                    BL(0x80875DE0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                    NV_R(29, R(3));
                    skip_25 = 1;
                }
            }
            if (!skip_25) {
                R(3) = R(31) + 1344;
                R(4) = R(28) + 220;
                BL(0x80875DF4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                NV_R(29, R(3));
            }
        }
    }
    gm_set_u32(sp + 8, R(29));
    R(3) = R(31) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(30));
    R(6) = R(31) + 1316;
    R(7) = 0;
    BL(0x80875E18u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(29));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x80875E30u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1348;
    LFS(1, F_1_9E10);
    R(4) = R(31) + 1412;
    BL(0x80875E44u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 1452);
    BL(0x80875E4Cu, __cvt_fp2unsigned_802DCC4C);
    R(4) = 0x80430000u;
    R(0) = 0x43300000u;
    R(5) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
    R(4) = 0x80940000u;
    gm_set_u32(sp + 24, R(0));
    R(0) = divwu(R(5), R(3));
    { uint32_t ea_ = (R(4) - 25064); FU(1) = ld64(base, ea_); }
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(31) + 1412;
    R(0) = R(5) - R(0);
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80875E84u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(31) + 1316;
    BL(0x80875E8Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80875EA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 64;
    R(3) = 1;
}

/* 0x80875EC0: daObjFruittree_c::execute (vtable 0x809723D8 + 0x20) */
static void of_execute(GM_CTX) {
    I2_FN(0x80875EC0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80875EDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80875EF0: daObjFruittree_c::draw (vtable 0x809723D8 + 0x2C) */
static void of_draw(GM_CTX) {
    I2_FN(0x80875EF0u);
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
    BL(0x80875F44u, hle_fn_80064AF0);
    R(0) = gm_u8(R(31) + 911);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80940000u;
        LFS(0, F_M200);
        STFS(sp + 36, 0);
    } else {
        R(3) = 0x80940000u;
        LFS(0, F_M3700);
        STFS(sp + 36, 0);
    }
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80875F80u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80875F94u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80875FA8u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80875FBCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80875FC8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80875FD4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80875FE0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80875FF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80876010: daObjFruittree_c::doDelete (vtable 0x809723D8 + 0x14) */
static void of_doDelete(GM_CTX) {
    I2_FN(0x80876010u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80876028u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80876048u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80876060: daObjFruittree_c::dtor (vtable 0x809723D8 + 0x48) */
static void of_dtor(GM_CTX) {
    I2_FN(0x80876060u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80876094u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x808760A0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x808760ACu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808760B8u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808760C8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808760F0: the profile's build (OBJ_GRASS): new daObjGrass_c, its constructor inlined (the vtable 0x80972770) */
static void og_build(GM_CTX) {
    I2_FN(0x808760F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 9344;
    BL(0x8087610Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8087611Cu, hle___ct__8dActor_cFv);
        R(3) = R(26) + 296;
        R(4) = OG_VTABLE;
        gm_set_u32(R(26) + 96, R(4));
        BL(0x80876130u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(25, R(26) + 324);
        R(3) = R(25);
        BL(0x8087613Cu, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(28, 0x807C0000u);
        NV_R(27, OG_DATA_27D0);
        NV_R(29, 0x80770000u);
        gm_set_u32(R(25) + 0, R(27));
        R(3) = R(25) + 172;
        R(4) = R(28) - 20976;
        R(5) = R(29) - 3120;
        R(6) = 8;
        R(7) = 100;
        BL(0x80876168u, __construct_array_802DC9A0);
        NV_R(30, 0x80770000u);
        NV_R(31, 0x80770000u);
        R(3) = R(25) + 2972;
        R(6) = 12;
        R(4) = R(30) - 2784;
        R(5) = R(31) - 3184;
        R(7) = 100;
        BL(0x80876188u, __construct_array_802DC9A0);
        NV_R(25, R(26) + 4796);
        R(3) = R(25);
        BL(0x80876194u, hle___ct__Q23m3d9scnLeaf_cFv);
        gm_set_u32(R(25) + 0, R(27));
        R(3) = R(25) + 172;
        R(4) = R(28) - 20976;
        R(5) = R(29) - 3120;
        R(6) = 8;
        R(7) = 100;
        BL(0x808761B0u, __construct_array_802DC9A0);
        R(3) = R(25) + 2972;
        R(4) = R(30) - 2784;
        R(5) = R(31) - 3184;
        R(6) = 12;
        R(7) = 100;
        BL(0x808761C8u, __construct_array_802DC9A0);
        R(0) = 0;
        gm_set_u32(R(26) + 9268, R(0));
    }
    R(11) = sp + 48;
    R(3) = R(26);
}

/* 0x808761F0: daObjGrass_c::vf68 (vtable 0x80972770 + 0x68) */
static void og_vf68(GM_CTX) {
    I2_FN(0x808761F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 12;
    R(4) = D_8076F390;
    R(6) = 100;
    R(3) = R(3) + 2972;
    BL(0x8087622Cu, __destroy_arr_802DCA98);
    R(3) = R(30) + AC_POS_X;
    R(4) = D_8076F3D0;
    R(5) = 8;
    R(6) = 100;
    BL(0x80876244u, __destroy_arr_802DCA98);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x8087625Cu, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8087626Cu, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80876290: daObjGrass_c::create (vtable 0x80972770 + 0x8) */
static void og_create(GM_CTX) {
    I2_FN(0x80876290u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, OG_PROFILE);
    NV_R(30, R(3));
    NV_R(28, 0);
    R(4) = gm_u32(R(4) - 24120);
    NV_R(29, gm_u32(R(3) + FB_PARAM));
    R(3) = gm_u32(D_80429DF0);
    R(5) = 1;
    R(4) = gm_u8(R(4) + 4622);
    BL(0x808762DCu, hle_GetTilesetName__FPvii);
    R(0) = gm_u8(R(3) + 0);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31) + 12;
        BL(0x808762F0u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            NV_R(28, 1);
        }
    }
    R(3) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_0_9E2C);
    R(4) = R(29) & 0xFFu;
    CR0(ctx, R(4));
    gm_set_u8(R(30) + 9334, (uint8_t)R(0));
    STFS(R(30) + 9336, 0);
    st16(base, (R(30) + 9340), R(0));
    int skip_26 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_26 = 1;
    }
    int skip_27 = 0;
    if (!skip_26) {
        R(0) = rotl32(R(29), 24) & 0xFFu;
        if (CMPU(R(0), 0x2u) == 0) {
            R(0) = 7;
            gm_set_u8(R(30) + 9292, (uint8_t)R(0));
            skip_27 = 1;
        }
        if (!skip_27) {
            if (CMPU(R(0), 0x1u) != 0) {
                skip_27 = 1;
            }
            if (!skip_27) {
                R(0) = 6;
                gm_set_u8(R(30) + 9292, (uint8_t)R(0));
                skip_27 = 1;
            }
        }
    }
    if (!skip_27) {
        gm_set_u8(R(30) + 9292, (uint8_t)R(4));
    }
    R(0) = gm_u8(R(30) + 9292);
    cr_cmp_u(ctx, 1, R(0), 0x6u);
    if (CR_BIT(ctx, 4)) {
        R(4) = 0x80370000u;
        R(3) = R(30) + 296;
        R(5) = gm_u32(MHEAP_GAMEHEAPS);
        R(4) = -1;
        R(6) = 0;
        R(7) = 32;
        BL(0x80876374u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
        if (CMPS(R(28), 0) == 0) {
            R(3) = 0x80430000u;
            R(5) = R(31) + 28;
            R(3) = gm_u32(R(3) - 24520);
            R(4) = R(31) + 48;
            R(3) = R(3) + 4;
            BL(0x80876394u, hle__Z19RetrieveFileFromArcPvPcS0_);
            NV_R(31, gm_u32(sp + 92));
            R(3) = 1;
            return;
        }
        R(3) = 0x80430000u;
        R(5) = R(31) + 60;
        R(3) = gm_u32(R(3) - 24520);
        R(4) = R(31) + 92;
        R(3) = R(3) + 4;
        BL(0x808763B0u, hle__Z19RetrieveFileFromArcPvPcS0_);
        NV_R(31, gm_u32(sp + 92));
        R(3) = 1;
        return;
    }
    if (CMPU(R(0), 0x7u) == 0) {
        R(4) = 0x80370000u;
        R(3) = R(30) + 296;
        R(5) = gm_u32(MHEAP_GAMEHEAPS);
        R(4) = -1;
        R(6) = 0;
        R(7) = 32;
        BL(0x808763D8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
        if (CMPS(R(28), 0) == 0) {
            R(3) = 0x80430000u;
            R(5) = R(31) + 28;
            R(3) = gm_u32(R(3) - 24520);
            R(4) = R(31) + 48;
            R(3) = R(3) + 4;
            BL(0x808763F8u, hle__Z19RetrieveFileFromArcPvPcS0_);
        } else {
            R(3) = 0x80430000u;
            R(5) = R(31) + 60;
            R(3) = gm_u32(R(3) - 24520);
            R(4) = R(31) + 92;
            R(3) = R(3) + 4;
            BL(0x80876414u, hle__Z19RetrieveFileFromArcPvPcS0_);
        }
        gm_set_u32(R(30) + 9268, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 112;
        BL(0x80876424u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 56, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 124;
        BL(0x80876434u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 60, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 136;
        BL(0x80876444u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 64, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 112;
        BL(0x80876454u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 68, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 124;
        BL(0x80876464u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 72, R(3));
        R(0) = R(30) + 296;
        R(3) = R(30) + 324;
        R(4) = sp + 72;
        gm_set_u32(sp + 8, R(0));
        R(5) = sp + 68;
        R(6) = sp + 64;
        R(7) = sp + 60;
        R(8) = sp + 56;
        R(9) = -1;
        R(10) = 5;
        BL(0x80876494u, fn_8000A0C0);
        R(3) = R(30) + 9268;
        R(4) = R(31) + 148;
        BL(0x808764A0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 36, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 148;
        BL(0x808764B0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 40, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 148;
        BL(0x808764C0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 44, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 148;
        BL(0x808764D0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 48, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 148;
        BL(0x808764E0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 52, R(3));
        R(0) = R(30) + 296;
        R(3) = R(30) + 4796;
        R(4) = sp + 52;
        gm_set_u32(sp + 8, R(0));
        R(5) = sp + 48;
        R(6) = sp + 44;
        R(7) = sp + 40;
        R(8) = sp + 36;
        R(9) = -1;
        R(10) = 5;
        BL(0x80876510u, fn_8000A0C0);
        R(3) = 2;
        R(0) = 1;
        gm_set_u8(R(30) + 492, (uint8_t)R(3));
        R(3) = R(30) + 296;
        gm_set_u8(R(30) + 4964, (uint8_t)R(0));
        BL(0x80876528u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
        R(3) = 0x80940000u;
        R(0) = 0;
        LFS(0, F_1_9E30);
        R(3) = R(30);
        STFS(R(30) + 9272, 0);
        st16(base, (R(30) + 9308), R(0));
        STFS(R(30) + 9312, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x80876554u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 92));
        R(3) = 1;
        return;
    }
    if (CR_BIT(ctx, 6)) {
        R(4) = 0x80370000u;
        R(3) = R(30) + 296;
        R(5) = gm_u32(MHEAP_GAMEHEAPS);
        R(4) = -1;
        R(6) = 0;
        R(7) = 32;
        BL(0x80876578u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
        R(3) = 0x80430000u;
        R(5) = R(31) + 164;
        R(3) = gm_u32(R(3) - 24520);
        R(4) = R(31) + 184;
        R(3) = R(3) + 4;
        BL(0x80876590u, hle__Z19RetrieveFileFromArcPvPcS0_);
        gm_set_u32(R(30) + 9268, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 196;
        BL(0x808765A0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 208;
        BL(0x808765B0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 20, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 220;
        BL(0x808765C0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 24, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 232;
        BL(0x808765D0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 28, R(3));
        R(3) = R(30) + 9268;
        R(4) = R(31) + 244;
        BL(0x808765E0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 32, R(3));
        R(0) = R(30) + 296;
        R(3) = R(30) + 324;
        R(4) = sp + 32;
        gm_set_u32(sp + 8, R(0));
        R(5) = sp + 28;
        R(6) = sp + 24;
        R(7) = sp + 20;
        R(8) = sp + 16;
        R(9) = -1;
        R(10) = 5;
        BL(0x80876610u, fn_8000A0C0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 492, (uint8_t)R(31));
        R(3) = R(30) + 296;
        BL(0x80876620u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
        R(4) = 0x80940000u;
        R(3) = 0x80940000u;
        LFS(0, F_0_9E2C);
        R(3) = R(30);
        LFS(1, F_1_9E30);
        STFS(R(30) + 9272, 1);
        st16(base, (R(30) + 9308), R(31));
        STFS(R(30) + 9312, 1);
        STFS(R(30) + 9316, 0);
        STFS(R(30) + 9320, 0);
        STFS(R(30) + 9324, 0);
        STFS(R(30) + 9328, 0);
        st16(base, (R(30) + 9332), R(31));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x80876664u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 92));
    R(3) = 1;
}

/* 0x80876690: daObjGrass_c::execute (vtable 0x80972770 + 0x20) */
static void og_execute(GM_CTX) {
    I2_FN(0x80876690u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 352;
    R(4) = 0x80430000u;
    NV_R(15, gm_u32(DBG_C_M_BG_P));
    NV_R(31, R(3));
    NV_R(25, OG_RO_9E28);
    R(3) = 0;
    BL(0x80876750u, hle_getPlayer__9daPyMng_cFi);
    R(3) = 0x80430000u;
    LFS(0, R(25) + 4);
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(3) = R(15) + 0x90000u;
    LFS(3, R(25) + 16);
    LFS(1, R(4) + 56);
    LFS(2, R(4) + 64);
    LFS(4, R(4) + 60);
    FS(31, F(1) - F(3));
    LFS(5, R(4) + 68);
    FS(2, F(1) + F(2));
    FS(29, F(3) + F(4));
    FS(1, F(4) - F(5));
    STFS(sp + 56, 0);
    FS(30, F(3) + F(2));
    STFS(sp + 60, 0);
    FS(28, F(1) - F(3));
    STFS(sp + 64, 0);
    R(0) = gm_u8(R(3) + 280);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u8(D_80429CFA);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            R(11) = sp + 352;
            return;
        }
    }
    R(3) = -1;
    BL(0x808767C4u, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        R(11) = sp + 352;
        return;
    }
    NV_R(15, R(31) + 9316);
    NV_R(16, 0);
    for (;;) {
        R(3) = R(16);
        BL(0x808767E4u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(3) + 172);
            R(4) = 43;
            STFS(sp + 56, 0);
            LFS(0, sp + 76);
            LFS(1, R(3) + 176);
            STFS(sp + 60, 1);
            STFS(sp + 64, 0);
            BL(0x8087680Cu, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(25) + 20);
                R(3) = R(15);
                LFS(2, R(25) + 24);
                LFS(3, R(25) + 28);
                LFS(4, R(25) + 8);
                BL(0x8087682Cu, hle_fn_8015F140);
            } else {
                LFS(1, R(25) + 4);
                R(3) = R(15);
                LFS(2, R(25) + 32);
                LFS(3, R(25) + 36);
                LFS(4, R(25) + 40);
                BL(0x80876848u, hle_fn_8015F140);
            }
        }
        NV_R(16, R(16) + 1);
        NV_R(15, R(15) + 4);
        if (CMPS(R(16), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = ld16(base, (R(31) + 9332));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 180, R(3));
    R(3) = gm_u8(R(31) + 9292);
    gm_set_u32(sp + 176, R(0));
    { uint32_t ea_ = (R(25) + 152); FU(2) = ld64(base, ea_); }
    cr_cmp_u(ctx, 0, R(3), 0x7u);
    { uint32_t ea_ = sp + 176; FU(1) = ld64(base, ea_); }
    LFS(0, R(25) + 44);
    FS(1, F(1) - F(2));
    FS(0, F(1) + F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 184; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 188);
    st16(base, (R(31) + 9332), R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        BL(0x808768A0u, fn_8006A1D0);
        NV_R(15, R(3) & 0xFFu);
        R(3) = 1;
        BL(0x808768ACu, isBgmAccentSign__6dAudioFUc_8006A200);
        if (CMPS(R(15), 0) != 0) {
            R(0) = gm_u8(R(31) + 9334);
            if (CMPS(R(0), 0) != 0) {
                R(0) = 0;
                gm_set_u8(R(31) + 9334, (uint8_t)R(0));
            } else {
                R(0) = 1;
                gm_set_u8(R(31) + 9334, (uint8_t)R(0));
            }
        }
        R(0) = gm_u8(R(31) + 9334);
        if (CMPS(R(0), 0) == 0) {
            LFS(1, R(25) + 8);
            R(3) = R(31) + 9336;
            LFS(2, R(25) + 24);
            LFS(3, R(25) + 48);
            LFS(4, R(25) + 52);
            BL(0x808768F8u, hle_fn_8015F140);
        } else {
            LFS(1, R(25) + 56);
            R(3) = R(31) + 9336;
            LFS(2, R(25) + 24);
            LFS(3, R(25) + 48);
            LFS(4, R(25) + 52);
            BL(0x80876914u, hle_fn_8015F140);
        }
        R(0) = 0;
        st16(base, (R(31) + 9340), R(0));
        R(3) = 1;
        BL(0x80876924u, isBgmAccentSign__6dAudioFUc_8006A200);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            st16(base, (R(31) + 9340), R(0));
        }
        LFS(0, R(25) + 36);
        NV_R(22, R(31));
        { uint32_t ea_ = sp + 240; st64(base, ea_, FU(0)); }
        NV_R(23, R(31));
        { uint32_t ea_ = (R(25) + 112); FU(0) = ld64(base, ea_); }
        NV_R(20, R(31));
        { uint32_t ea_ = sp + 256; st64(base, ea_, FU(0)); }
        NV_R(19, R(31));
        LFS(0, R(25) + 16);
        NV_R(18, R(31) + 3296);
        { uint32_t ea_ = sp + 200; st64(base, ea_, FU(0)); }
        NV_R(24, sp + 12);
        LFS(0, R(25) + 80);
        NV_R(16, 0);
        { uint32_t ea_ = sp + 208; st64(base, ea_, FU(0)); }
        NV_R(21, 0);
        LFS(0, R(25) + 84);
        NV_R(30, 0x80430000u);
        { uint32_t ea_ = sp + 216; st64(base, ea_, FU(0)); }
        NV_R(28, 1);
        LFS(0, R(25) + 88);
        NV_R(29, 0);
        { uint32_t ea_ = sp + 224; st64(base, ea_, FU(0)); }
        NV_R(26, 0x80430000u);
        LFS(0, R(25) + 96);
        { uint32_t ea_ = sp + 232; st64(base, ea_, FU(0)); }
        LFS(0, R(25) + 56);
        { uint32_t ea_ = sp + 248; st64(base, ea_, FU(0)); }
        LFS(0, R(25) + 124);
        LFS(24, R(25) + 4);
        LFS(21, R(25) + 100);
        LFS(20, R(25) + 24);
        LFS(19, R(25) + 104);
        LFS(18, R(25) + 32);
        LFS(17, R(25) + 68);
        LFS(16, R(25) + 8);
        LFS(15, R(25) + 76);
        LFS(25, R(25) + 60);
        LFS(23, R(25) + 28);
        LFS(22, R(25) + 72);
        { uint32_t ea_ = sp + 264; st64(base, ea_, FU(0)); }
        for (;;) {
            R(3) = gm_u32(R(26) - 25136);
            R(0) = R(3) + 0x90000u;
            NV_R(27, R(0) + R(21));
            R(0) = gm_u8(R(27) - 1736);
            cr_cmp_u(ctx, 0, R(0), 0xFFu);
            int skip_35 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(22) + 1296);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                int skip_30 = 0;
                int skip_34 = 0;
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(0), 1) == 0) {
                        skip_30 = 1;
                    }
                    if (!skip_30) skip_34 = 1;
                }
                if (!skip_34) {
                    if (!skip_30) {
                        LFS(1, R(25) + 64);
                        BL(0x80876A10u, fn_800B2F10);
                        FS(14, F(25) + F(1));
                        LFS(1, R(25) + 32);
                        BL(0x80876A1Cu, fn_800B2F10);
                        FS(26, F(17) + F(1));
                        LFS(1, R(25) + 24);
                        BL(0x80876A28u, fn_800B2F10);
                        FS(27, F(20) + F(1));
                        FS(0, F(23) * F(26));
                        STFS(R(22) + 1696, 27);
                        STFS(R(22) + 2096, 14);
                        STFS(R(22) + 2496, 24);
                        STFS(R(22) + 2896, 24);
                        STFS(R(23) + 496, 0);
                        STFS(R(23) + 500, 0);
                        LFS(1, R(27) - 1744);
                        BL(0x80876A50u, hle_getLoopPosX__10dScStage_cFf);
                        STFS(R(27) - 1744, 1);
                        FS(2, F(22) * F(26));
                        F(1) = frsp(F(1));
                        R(3) = 0x10000u;
                        LFS(0, R(27) - 1740);
                        STFS(R(20) + 3296, 1);
                        FS(0, F(0) + F(2));
                        STFS(R(20) + 3300, 0);
                        STFS(R(20) + 3304, 16);
                        R(4) = gm_u32(R(22) + 1296);
                        R(0) = R(4) + 1;
                        gm_set_u32(R(22) + 1296, R(0));
                        BL(0x80876A84u, rndInt__8dGameComFUl_800B2EE0);
                        st16(base, (R(19) + 4496), R(3));
                        FS(1, F(15) * F(26));
                        { uint32_t ea_ = sp + 200; FU(0) = ld64(base, ea_); }
                        STFS(R(22) + 6168, 27);
                        FS(0, F(0) * F(26));
                        STFS(R(22) + 6568, 14);
                        STFS(R(22) + 6968, 24);
                        STFS(R(22) + 7368, 16);
                        STFS(R(23) + 4968, 1);
                        STFS(R(23) + 4972, 0);
                        LFS(1, R(27) - 1740);
                        LFS(0, R(27) - 1744);
                        STFS(R(20) + 7768, 0);
                        STFS(R(20) + 7772, 1);
                        STFS(R(20) + 7776, 16);
                    }
                    LFS(0, R(18) + 0);
                    R(3) = R(31) + R(16);
                    STFS(sp + 68, 0);
                    LFS(0, R(18) + 4);
                    STFS(sp + 72, 0);
                    LFS(0, R(18) + 8);
                    STFS(sp + 76, 0);
                    gm_set_u8(R(3) + 4696, (uint8_t)R(28));
                    gm_set_u8(R(3) + 9168, (uint8_t)R(28));
                    LFS(0, sp + 68);
                    cr_fcmp(ctx, 0, F(0), F(31));
                    int skip_28 = 0;
                    if (!CR_BIT(ctx, 0)) {
                        cr_fcmp(ctx, 0, F(0), F(30));
                        if (!CR_BIT(ctx, 1)) {
                            LFS(0, sp + 72);
                            cr_fcmp(ctx, 0, F(0), F(29));
                            if (!CR_BIT(ctx, 1)) {
                                cr_fcmp(ctx, 0, F(0), F(28));
                                if (!CR_BIT(ctx, 0)) skip_28 = 1;
                            }
                        }
                    }
                    if (!skip_28) {
                        gm_set_u8(R(3) + 4696, (uint8_t)R(29));
                        gm_set_u8(R(3) + 9168, (uint8_t)R(29));
                        skip_35 = 1;
                    }
                    if (!skip_35) {
                        LFS(0, R(31) + 9336);
                        R(3) = sp + 128;
                        LFS(1, R(22) + 2496);
                        FS(2, F(0) * F(16));
                        { uint32_t ea_ = sp + 216; FU(0) = ld64(base, ea_); }
                        LFS(3, R(22) + 1696);
                        FS(0, F(0) * F(1));
                        LFS(1, R(25) + 4);
                        FS(5, F(2) * F(3));
                        R(5) = (int16_t)ld16(base, (R(19) + 4496));
                        FU(3) = FU(1);
                        FU(4) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 208; FU(0) = ld64(base, ea_); }
                        { uint32_t ea_ = sp + 176; st64(base, ea_, FU(4)); }
                        FS(0, F(0) * F(5));
                        LFS(2, R(25) + 28);
                        R(0) = gm_u32(sp + 180);
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 184; st64(base, ea_, FU(0)); }
                        R(4) = gm_u32(sp + 188);
                        R(5) = R(5) + R(4);
                        R(5) = R(5) + R(0);
                        st16(base, (R(19) + 4496), R(5));
                        BL(0x80876B78u, PSMTXTrans_801C0BD0);
                        LFS(1, R(31) + 9336);
                        R(3) = sp + 128;
                        { uint32_t ea_ = sp + 224; FU(0) = ld64(base, ea_); }
                        R(4) = sp + 16;
                        LFS(2, R(22) + 1696);
                        FS(0, F(0) * F(1));
                        FS(0, F(0) * F(2));
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 192; st64(base, ea_, FU(0)); }
                        R(0) = gm_u32(sp + 196);
                        st16(base, sp + 16, R(0));
                        BL(0x80876BA8u, hle_applyRotationZ__4mMtxFPs);
                        LFS(1, R(25) + 4);
                        R(3) = sp + 80;
                        LFS(2, R(25) + 92);
                        FU(3) = FU(1);
                        BL(0x80876BBCu, PSMTXTrans_801C0BD0);
                        R(3) = sp + 128;
                        R(4) = sp + 80;
                        R(5) = R(3);
                        BL(0x80876BCCu, PSMTXConcat_801C0540);
                        R(3) = sp + 128;
                        R(4) = sp + 44;
                        BL(0x80876BD8u, hle_fn_8016F130);
                        LFS(2, R(27) - 1744);
                        NV_R(17, R(31));
                        LFS(1, sp + 44);
                        NV_R(15, 0);
                        LFS(0, sp + 48);
                        FS(2, F(2) + F(1));
                        LFS(3, sp + 76);
                        LFS(14, R(25) + 4);
                        STFS(sp + 68, 2);
                        LFS(1, R(27) - 1740);
                        FS(0, F(1) + F(0));
                        STFS(sp + 72, 0);
                        STFS(R(20) + 3296, 2);
                        STFS(R(20) + 3300, 0);
                        STFS(R(20) + 3304, 3);
                        LFS(0, R(22) + 6968);
                        STFS(sp + 24, 0);
                        { uint32_t ea_ = sp + 232; FU(0) = ld64(base, ea_); }
                        LFS(1, R(31) + 9336);
                        LFS(2, R(22) + 1696);
                        FS(0, F(0) * F(1));
                        FS(0, F(0) * F(2));
                        STFS(sp + 24, 0);
                        STFS(R(22) + 6968, 0);
                        for (;;) {
                            R(3) = R(15);
                            BL(0x80876C40u, hle_getPlayer__9daPyMng_cFi);
                            if (CMPS(R(3), 0) != 0) {
                                LFS(0, R(3) + 172);
                                STFS(sp + 56, 0);
                                LFS(0, sp + 72);
                                LFS(2, R(3) + 176);
                                LFS(1, sp + 76);
                                cr_fcmp(ctx, 0, F(2), F(0));
                                STFS(sp + 60, 2);
                                STFS(sp + 64, 1);
                                if (!CR_BIT(ctx, 0)) {
                                    FS(0, F(2) - F(0));
                                    R(3) = sp + 56;
                                    R(4) = sp + 68;
                                    FS(0, F(21) * F(0));
                                    FS(0, F(2) + F(0));
                                    STFS(sp + 60, 0);
                                    BL(0x80876C88u, fn_801C1650);
                                    BL(0x80876C8Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                    LFS(0, R(17) + 9316);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    if (CR_BIT(ctx, 0)) {
                                        LFS(0, sp + 72);
                                        R(3) = sp + 56;
                                        STFS(sp + 60, 0);
                                        R(4) = sp + 68;
                                        BL(0x80876CACu, fn_801C1650);
                                        BL(0x80876CB0u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                        LFS(0, R(17) + 9316);
                                        R(0) = (int16_t)ld16(base, (R(31) + 9332));
                                        FS(0, F(1) / F(0));
                                        st16(base, sp + 12, R(0));
                                        FS(14, F(20) * F(0));
                                        FS(14, F(14) + F(20));
                                        { uint32_t ea_ = (R(24) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                                        FS(1, F(19) * F(0));
                                        BL(0x80876CD4u, hle_SinFIdx__Q24nw4r4mathFf);
                                        FS(3, F(18) * F(1));
                                        LFS(1, sp + 56);
                                        LFS(0, sp + 68);
                                        FS(2, F(16) - F(14));
                                        FS(3, F(17) + F(3));
                                        cr_fcmp(ctx, 0, F(1), F(0));
                                        FS(14, F(2) * F(3));
                                        if (CR_BIT(ctx, 1)) {
                                            FU(14) = FU(14) ^ 0x8000000000000000ull;
                                        }
                                    }
                                }
                            }
                            NV_R(15, R(15) + 1);
                            NV_R(17, R(17) + 4);
                            if (CMPS(R(15), 4) >= 0) break;
                            GM_LOOP();
                        }
                        LFS(0, R(22) + 2496);
                        cr_fcmp(ctx, 0, F(24), F(14));
                        STFS(sp + 24, 0);
                        int skip_32 = 0;
                        if (CR_BIT(ctx, 2)) {
                            skip_32 = 1;
                        }
                        int skip_33 = 0;
                        if (!skip_32) {
                            cr_fcmp(ctx, 0, F(0), F(24));
                            int skip_31 = 0;
                            if (CR_BIT(ctx, 1)) {
                                cr_fcmp(ctx, 0, F(14), F(24));
                                if (!CR_BIT(ctx, 0)) {
                                    skip_31 = 1;
                                }
                                if (!skip_31) {
                                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                                    STFS(sp + 24, 0);
                                    skip_31 = 1;
                                }
                            }
                            if (!skip_31) {
                                cr_fcmp(ctx, 0, F(14), F(24));
                                if (CR_BIT(ctx, 1)) {
                                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                                    STFS(sp + 24, 0);
                                }
                            }
                            { uint32_t ea_ = sp + 240; FU(0) = ld64(base, ea_); }
                            R(3) = sp + 24;
                            LFS(2, R(25) + 24);
                            FS(1, F(0) * F(14));
                            LFS(3, R(25) + 28);
                            LFS(4, R(25) + 64);
                            BL(0x80876D60u, hle_fn_8015F140);
                            LFS(0, R(22) + 2896);
                            cr_fcmp(ctx, 0, F(24), F(0));
                            if (!CR_BIT(ctx, 2)) {
                                skip_33 = 1;
                            }
                            if (!skip_33) {
                                LFS(1, sp + 24);
                                cr_fcmp(ctx, 0, F(1), F(16));
                                if (!CR_BIT(ctx, 1)) {
                                    { uint32_t ea_ = sp + 248; FU(0) = ld64(base, ea_); }
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    if (!CR_BIT(ctx, 0)) {
                                        skip_33 = 1;
                                    }
                                }
                                if (!skip_33) {
                                    LFS(0, sp + 68);
                                    LFS(3, sp + 76);
                                    FS(2, F(0) + F(15));
                                    LFS(1, sp + 24);
                                    { uint32_t ea_ = sp + 256; FU(0) = ld64(base, ea_); }
                                    LFS(4, sp + 72);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    STFS(sp + 36, 4);
                                    STFS(sp + 40, 3);
                                    STFS(sp + 32, 2);
                                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(30) - 25280);
                                        R(4) = sp + 32;
                                        R(5) = 0;
                                        R(6) = 1;
                                        R(7) = 0;
                                        BL(0x80876DCCu, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
                                    } else {
                                        R(3) = gm_u32(R(30) - 25280);
                                        R(4) = sp + 32;
                                        R(5) = 1;
                                        R(6) = 1;
                                        R(7) = 0;
                                        BL(0x80876DE8u, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
                                    }
                                    STFS(R(22) + 2896, 16);
                                    skip_33 = 1;
                                }
                            }
                        }
                        if (!skip_33) {
                            LFS(2, R(25) + 120);
                            FU(1) = FU(24);
                            LFS(4, R(25) + 52);
                            R(3) = sp + 24;
                            FU(3) = FU(2);
                            BL(0x80876E08u, hle_fn_8015F140);
                        }
                        LFS(0, sp + 24);
                        STFS(R(22) + 2496, 0);
                    }
                }
                if (!skip_35) {
                    R(0) = (int16_t)ld16(base, (R(31) + 9340));
                    if (CMPS(R(0), 0) != 0) {
                        { uint32_t ea_ = sp + 264; FU(0) = ld64(base, ea_); }
                        STFS(R(23) + 496, 0);
                    } else {
                        LFS(0, R(23) + 496);
                        R(3) = sp + 20;
                        LFS(2, R(25) + 64);
                        STFS(sp + 20, 0);
                        FU(4) = FU(2);
                        LFS(3, R(25) + 8);
                        LFS(1, R(23) + 500);
                        BL(0x80876E48u, hle_fn_8015F140);
                        LFS(0, sp + 20);
                        STFS(R(23) + 496, 0);
                    }
                }
            }
            NV_R(16, R(16) + 1);
            NV_R(22, R(22) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(16), 100);
            NV_R(23, R(23) + 8);
            NV_R(20, R(20) + 12);
            NV_R(19, R(19) + 2);
            NV_R(18, R(18) + 12);
            NV_R(21, R(21) + 12);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        LFS(1, R(25) + 4);
        R(3) = R(31) + 124;
        R(4) = (int16_t)ld16(base, (R(31) + 9308));
        FU(2) = FU(1);
        LFS(3, R(31) + AC_POS_Z);
        R(0) = R(4) + 200;
        st16(base, (R(31) + 9308), R(0));
        BL(0x80876E94u, PSMTXTrans_801C0BD0);
        R(3) = R(31) + 324;
        R(4) = R(31) + 124;
        BL(0x80876EA0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        LFS(2, R(31) + AC_POS_Z);
        R(3) = R(31) + 124;
        LFS(0, R(25) + 128);
        LFS(1, R(25) + 4);
        FS(3, F(2) - F(0));
        FU(2) = FU(1);
        BL(0x80876EBCu, PSMTXTrans_801C0BD0);
        R(3) = R(31) + 4796;
        R(4) = R(31) + 124;
        BL(0x80876EC8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    } else {
        if (CMPU(R(3), 0x6u) == 0) {
            LFS(15, R(25) + 8);
            NV_R(28, R(31));
            STFS(R(31) + 9312, 15);
            NV_R(29, R(31));
            LFS(19, R(25) + 24);
            NV_R(23, R(31));
            LFS(20, R(25) + 104);
            NV_R(22, R(31));
            LFS(21, R(25) + 32);
            NV_R(21, R(31) + 3296);
            LFS(22, R(25) + 68);
            NV_R(24, sp + 10);
            LFS(27, R(25) + 148);
            NV_R(26, sp + 8);
            LFS(16, R(25) + 4);
            NV_R(15, 0);
            LFS(17, R(25) + 132);
            NV_R(27, 0);
            LFS(18, R(25) + 16);
            NV_R(17, 1);
            LFS(23, R(25) + 140);
            NV_R(16, 0);
            LFS(24, R(25) + 144);
            NV_R(30, 0x80430000u);
            LFS(25, R(25) + 100);
            LFS(26, R(25) + 28);
            for (;;) {
                R(3) = gm_u32(R(30) - 25136);
                R(0) = R(3) + 0x90000u;
                NV_R(18, R(0) + R(27));
                R(0) = gm_u8(R(18) - 2936);
                cr_cmp_u(ctx, 0, R(0), 0xFFu);
                int skip_38 = 0;
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(28) + 1296);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    int skip_36 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPS(R(0), 1) == 0) {
                            skip_36 = 1;
                        }
                        if (!skip_36) {
                            skip_38 = 1;
                        }
                    }
                    if (!skip_38) {
                        if (!skip_36) {
                            LFS(1, R(25) + 24);
                            BL(0x80876F74u, fn_800B2F10);
                            STFS(R(28) + 1696, 15);
                            FS(0, F(19) + F(1));
                            R(3) = 0x10000u;
                            STFS(R(28) + 2096, 0);
                            STFS(R(28) + 2496, 16);
                            STFS(R(28) + 2896, 15);
                            STFS(R(29) + 496, 17);
                            STFS(R(29) + 500, 18);
                            LFS(1, R(18) - 2940);
                            LFS(0, R(18) - 2944);
                            STFS(R(23) + 3296, 0);
                            STFS(R(23) + 3300, 1);
                            STFS(R(23) + 3304, 15);
                            R(4) = gm_u32(R(28) + 1296);
                            R(0) = R(4) + 1;
                            gm_set_u32(R(28) + 1296, R(0));
                            BL(0x80876FB8u, rndInt__8dGameComFUl_800B2EE0);
                            st16(base, (R(22) + 4496), R(3));
                            STFS(R(31) + 9312, 15);
                        }
                        LFS(0, R(21) + 0);
                        R(3) = R(31) + R(15);
                        STFS(sp + 68, 0);
                        LFS(0, R(21) + 4);
                        STFS(sp + 72, 0);
                        LFS(0, R(21) + 8);
                        STFS(sp + 76, 0);
                        gm_set_u8(R(3) + 4696, (uint8_t)R(17));
                        LFS(0, sp + 68);
                        cr_fcmp(ctx, 0, F(0), F(31));
                        int skip_29 = 0;
                        if (!CR_BIT(ctx, 0)) {
                            cr_fcmp(ctx, 0, F(0), F(30));
                            if (!CR_BIT(ctx, 1)) {
                                LFS(0, sp + 72);
                                cr_fcmp(ctx, 0, F(0), F(29));
                                if (!CR_BIT(ctx, 1)) {
                                    cr_fcmp(ctx, 0, F(0), F(28));
                                    if (!CR_BIT(ctx, 0)) skip_29 = 1;
                                }
                            }
                        }
                        if (!skip_29) {
                            gm_set_u8(R(3) + 4696, (uint8_t)R(16));
                        } else {
                            STFS(R(31) + 9312, 15);
                            NV_R(18, R(31));
                            LFS(14, R(25) + 4);
                            NV_R(19, 0);
                            for (;;) {
                                R(3) = R(19);
                                BL(0x80877028u, hle_getPlayer__9daPyMng_cFi);
                                if (CMPS(R(3), 0) != 0) {
                                    LFS(0, R(3) + 172);
                                    STFS(sp + 56, 0);
                                    LFS(0, sp + 72);
                                    LFS(2, R(3) + 176);
                                    LFS(1, sp + 76);
                                    cr_fcmp(ctx, 0, F(2), F(0));
                                    STFS(sp + 60, 2);
                                    STFS(sp + 64, 1);
                                    if (!CR_BIT(ctx, 0)) {
                                        R(3) = sp + 56;
                                        R(4) = sp + 68;
                                        BL(0x80877060u, fn_801C1650);
                                        BL(0x80877064u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                        LFS(0, R(18) + 9316);
                                        cr_fcmp(ctx, 0, F(1), F(0));
                                        if (CR_BIT(ctx, 0)) {
                                            R(3) = sp + 56;
                                            R(4) = sp + 68;
                                            BL(0x8087707Cu, fn_801C1650);
                                            BL(0x80877080u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                            LFS(2, R(18) + 9316);
                                            LFS(0, R(31) + 9312);
                                            FS(1, F(1) / F(2));
                                            FS(14, F(19) * F(1));
                                            FS(14, F(14) + F(19));
                                            cr_fcmp(ctx, 0, F(14), F(0));
                                            if (CR_BIT(ctx, 0)) {
                                                FU(1) = FU(14);
                                                STFS(R(31) + 9312, 14);
                                                FU(2) = FU(19);
                                                LFS(3, R(25) + 136);
                                                LFS(4, R(25) + 40);
                                                R(3) = R(31) + 9312;
                                                BL(0x808770B8u, hle_fn_8015F140);
                                            }
                                            R(0) = (int16_t)ld16(base, (R(31) + 9332));
                                            st16(base, sp + 10, R(0));
                                            { uint32_t ea_ = (R(24) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                                            FS(1, F(20) * F(0));
                                            BL(0x808770CCu, hle_SinFIdx__Q24nw4r4mathFf);
                                            FS(3, F(21) * F(1));
                                            LFS(1, sp + 56);
                                            LFS(0, sp + 68);
                                            FS(2, F(15) - F(14));
                                            FS(3, F(22) + F(3));
                                            cr_fcmp(ctx, 0, F(1), F(0));
                                            FS(14, F(2) * F(3));
                                            if (CR_BIT(ctx, 1)) {
                                                FU(14) = FU(14) ^ 0x8000000000000000ull;
                                            }
                                        }
                                    }
                                }
                                NV_R(19, R(19) + 1);
                                NV_R(18, R(18) + 4);
                                if (CMPS(R(19), 4) >= 0) break;
                                GM_LOOP();
                            }
                            LFS(0, R(31) + 9312);
                            STFS(R(28) + 2896, 0);
                            NV_R(18, (int16_t)ld16(base, (R(22) + 4496)));
                            st16(base, sp + 8, R(18));
                            { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                            FS(1, F(20) * F(0));
                            BL(0x8087711Cu, hle_SinFIdx__Q24nw4r4mathFf);
                            LFS(2, R(28) + 2096);
                            FS(0, F(24) * F(14));
                            LFS(3, R(28) + 1696);
                            cr_fcmp(ctx, 0, F(16), F(14));
                            FS(2, F(23) * F(2));
                            LFS(4, R(25) + 8);
                            FS(1, F(1) * F(3));
                            FS(4, F(4) + F(25));
                            FU(2) = fctiw_bits(F(2), 1);
                            FS(1, F(1) + F(0));
                            { uint32_t ea_ = sp + 192; st64(base, ea_, FU(2)); }
                            R(0) = gm_u32(sp + 196);
                            R(0) = R(18) + R(0);
                            st16(base, (R(22) + 4496), R(0));
                            LFS(0, R(28) + 2496);
                            STFS(sp + 28, 0);
                            int skip_37 = 0;
                            if (!CR_BIT(ctx, 2)) {
                                FU(2) = FU(1) & ~0x8000000000000000ull;
                                FU(3) = FU(0) & ~0x8000000000000000ull;
                                F(0) = frsp(F(2));
                                F(2) = frsp(F(3));
                                FS(0, F(26) + F(0));
                                cr_fcmp(ctx, 0, F(2), F(0));
                                if (!CR_BIT(ctx, 0)) {
                                    skip_37 = 1;
                                }
                                if (!skip_37) {
                                    FS(0, F(1) * F(4));
                                    LFS(2, R(25) + 136);
                                    FU(3) = FU(25);
                                    LFS(4, R(25) + 24);
                                    R(3) = sp + 28;
                                    FS(1, F(27) * F(0));
                                    BL(0x80877198u, hle_fn_8015F140);
                                    skip_37 = 1;
                                }
                            }
                            if (!skip_37) {
                                LFS(2, R(25) + 136);
                                R(3) = sp + 28;
                                LFS(3, R(25) + 8);
                                LFS(4, R(25) + 40);
                                BL(0x808771B0u, hle_fn_8015F140);
                                LFS(2, R(25) + 64);
                                R(3) = R(31) + 9312;
                                LFS(1, R(25) + 8);
                                FU(3) = FU(2);
                                LFS(4, R(25) + 40);
                                BL(0x808771C8u, hle_fn_8015F140);
                            }
                            LFS(0, sp + 28);
                            STFS(R(28) + 2496, 0);
                        }
                    }
                }
                NV_R(15, R(15) + 1);
                NV_R(28, R(28) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(15), 100);
                NV_R(29, R(29) + 8);
                NV_R(23, R(23) + 12);
                NV_R(22, R(22) + 2);
                NV_R(21, R(21) + 12);
                NV_R(27, R(27) + 12);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            LFS(1, R(25) + 4);
            R(3) = R(31) + 124;
            R(4) = (int16_t)ld16(base, (R(31) + 9308));
            FU(2) = FU(1);
            LFS(3, R(31) + AC_POS_Z);
            R(0) = R(4) + 200;
            st16(base, (R(31) + 9308), R(0));
            BL(0x80877214u, PSMTXTrans_801C0BD0);
            R(3) = R(31) + 324;
            R(4) = R(31) + 124;
            BL(0x80877220u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        }
    }
    R(3) = 1;
    R(11) = sp + 352;
}

/* 0x808772D0: daObjGrass_c::draw (vtable 0x80972770 + 0x2C) */
static void og_draw(GM_CTX) {
    I2_FN(0x808772D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 9292);
    if (CMPU(R(0), 0x7u) == 0) {
        { uint32_t ea_ = R(3) + 324; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80877300u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 4796);
        R(3) = R(31) + 4796;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80877314u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 12));
        R(3) = 1;
        return;
    }
    if (CMPU(R(0), 0x6u) == 0) {
        { uint32_t ea_ = R(3) + 324; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80877330u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80877350: daObjGrass_c::doDelete (vtable 0x80972770 + 0x14) */
static void og_doDelete(GM_CTX) {
    I2_FN(0x80877350u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 9292);
    if (CMPU(R(0), 0x7u) == 0) {
        BL(0x80877374u, hle_fn_8016A5D0);
        R(0) = gm_u32(R(31) + 316);
        if (CMPU(R(0), R(3)) == 0) {
            NV_R(31, gm_u32(sp + 12));
            R(3) = 1;
            return;
        }
        R(12) = gm_u32(R(31) + 4796);
        R(3) = R(31) + 4796;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80877394u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 324);
        R(3) = R(31) + 324;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808773A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 12));
        R(3) = 1;
        return;
    }
    if (CMPU(R(0), 0x6u) == 0) {
        BL(0x808773B8u, hle_fn_8016A5D0);
        R(0) = gm_u32(R(31) + 316);
        if (CMPU(R(0), R(3)) != 0) {
            R(12) = gm_u32(R(31) + 324);
            R(3) = R(31) + 324;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x808773D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808773F0: daObjGrass_c::setCarryFall (vtable 0x80972770 + 0x7C) */
static void og_setCarryFall(GM_CTX) {
    fn_8000A3D0(ctx, base); return;
}

/* 0x80877400: daObjGrass_c::setSpinLiftUpActor (vtable 0x80972770 + 0x78) */
static void og_setSpinLiftUpActor(GM_CTX) {
    fn_8000A3D0(ctx, base); return;
}

/* 0x80877410: daObjGrass_c::dtor (vtable 0x80972770 + 0x48) */
static void og_dtor(GM_CTX) {
    I2_FN(0x80877410u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x12BCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 2972;
        R(4) = D_8076F390;
        R(5) = 12;
        R(6) = 100;
        BL(0x80877458u, __destroy_arr_802DCA98);
        R(3) = R(31) + 172;
        R(4) = D_8076F3D0;
        R(5) = 8;
        R(6) = 100;
        BL(0x80877470u, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80877488u, hle___dt__Q23m3d9scnLeaf_cFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x144u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 2972;
        R(4) = D_8076F390;
        R(5) = 12;
        R(6) = 100;
        BL(0x808774A8u, __destroy_arr_802DCA98);
        R(3) = R(31) + 172;
        R(4) = D_8076F3D0;
        R(5) = 8;
        R(6) = 100;
        BL(0x808774C0u, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x808774D8u, hle___dt__Q23m3d9scnLeaf_cFv);
            }
        }
    }
    R(3) = R(29) + 296;
    R(4) = -1;
    BL(0x808774E4u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x808774F0u, hle___dt__8dActor_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80877500u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80877520: the profile's build (OBJ_IGGY_SLED): new daObjIggySled_c, its constructor inlined (the vtable 0x809728A0) */
static void ois_build(GM_CTX) {
    I2_FN(0x80877520u);
    R(3) = 2088;
    BL(0x80877534u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80877540u, hle_fn_2_109DA0);
    }
}

/* 0x80877550: daObjIggySled_c::daObjIggySled_c (by use: the build's constructor, the vtable 0x809728A0) */
static void ois_ctor(GM_CTX) {
    I2_FN(0x80877550u);
    NV_R(29, R(3));
    BL(0x80877570u, hle___ct__5dEn_cFv);
    R(3) = R(29) + 1316;
    R(4) = OIS_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x80877584u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(29) + 1344, R(31));
    R(3) = R(29) + 1348;
    BL(0x80877594u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(30, R(29) + 1412);
    R(3) = R(30);
    BL(0x808775A0u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(29) + 1468;
    R(4) = OIS_DATA_1528;
    gm_set_u32(R(30) + 0, R(4));
    BL(0x808775B4u, hle___ct__9dBg_ctr_cFv);
    R(3) = R(29) + 1708;
    BL(0x808775BCu, fn_800E3280);
    NV_R(30, R(29) + 1804);
    R(3) = OIS_MEMBER_VT_2B20;
    gm_set_u32(R(29) + 1796, R(3));
    R(3) = R(30);
    gm_set_u32(R(29) + 1800, R(29));
    BL(0x808775D8u, hle___ct__Q23EGG6EffectFv);
    st16(base, (R(29) + 2080), R(31));
    R(3) = OIS_DATA_FDD0;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(29);
}

/* 0x80877610: a member (vtable 0x80972B20)'s destructor (this, flags; vtable 0x80972B20) (by use) */
static void ois_mvt2B20_dtor(GM_CTX) {
    I2_FN(0x80877610u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80877638u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80877650: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ois_createModel_7650(GM_CTX) {
    I2_FN(0x80877650u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, OIS_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80877690u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 40;
    R(3) = R(3) + 4;
    BL(0x808776A8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 40;
    BL(0x808776B8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 8;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808776DCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x808776E4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 56;
    BL(0x808776F0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80877710u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x80877718u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80877740: daObjIggySled_c::create (vtable 0x809728A0 + 0x8) */
static void ois_create(GM_CTX) {
    I2_FN(0x80877740u);
    gptr sp = gm_frame_sp;
    R(5) = 0x809A0000u;
    R(4) = R(5) - 11272;
    NV_R(30, OIS_RO_9EC8);
    NV_R(29, R(3));
    LFS(5, R(3) + AC_POS_X);
    LFS(4, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    STFS(R(3) + 1696, 5);
    STFS(R(3) + 1700, 4);
    STFS(R(3) + 1704, 3);
    LFS(2, R(4) + 8);
    LFS(1, R(4) + 4);
    LFS(0, OIS_BSS_D3F8);
    FS(2, F(3) + F(2));
    FS(1, F(4) + F(1));
    FS(0, F(5) + F(0));
    STFS(sp + 16, 2);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(R(3) + AC_POS_X, 0);
    STFS(R(3) + AC_POS_Y, 1);
    STFS(R(3) + AC_POS_Z, 2);
    BL(0x808777B8u, hle_fn_2_109EA0);
    LFS(7, R(30) + 96);
    NV_R(31, 0);
    LFS(6, R(30) + 100);
    R(4) = R(29);
    LFS(5, R(30) + 104);
    R(3) = R(29) + 1468;
    LFS(4, R(30) + 108);
    R(5) = sp + 32;
    STFS(R(29) + AC_SCALE_X, 7);
    R(8) = sp + 20;
    LFS(3, R(30) + 112);
    R(6) = 3;
    STFS(R(29) + AC_SCALE_Y, 7);
    LFS(2, R(30) + 116);
    STFS(R(29) + AC_SCALE_Z, 7);
    LFS(1, R(30) + 120);
    STFS(R(29) + 800, 6);
    LFS(0, R(30) + 124);
    STFS(R(29) + 804, 6);
    STFS(R(29) + 792, 5);
    STFS(R(29) + 796, 4);
    STFS(sp + 20, 7);
    STFS(sp + 24, 7);
    STFS(sp + 28, 7);
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    gm_set_u32(sp + 48, R(31));
    gm_set_u32(sp + 52, R(31));
    gm_set_u32(sp + 56, R(31));
    R(7) = gm_u8(R(29) + 911);
    BL(0x8087783Cu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    st16(base, (R(29) + 1786), R(31));
    R(3) = R(29) + 1468;
    gm_set_u32(R(29) + 1532, R(31));
    gm_set_u32(R(29) + 1536, R(31));
    gm_set_u32(R(29) + 1540, R(31));
    BL(0x80877854u, hle_entry__9dBg_ctr_cFv);
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(30) + 16;
    R(6) = R(30) + 0;
    R(7) = R(30) + 40;
    BL(0x8087786Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(3) = R(29);
    BL(0x80877874u, hle_fn_2_10A390);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = OIS_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x80877890u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 76));
    R(3) = 1;
}

/* 0x808778B0: daObjIggySled_c::execute (vtable 0x809728A0 + 0x20) */
static void ois_execute(GM_CTX) {
    I2_FN(0x808778B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 2080));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 2080), R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808778E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1468;
    R(4) = R(31) + 1786;
    BL(0x808778F4u, hle_setPtrToRotation__7PhysicsFPs);
    R(3) = R(31) + 1468;
    BL(0x808778FCu, hle_calc__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80877920: daObjIggySled_c::preExecute (vtable 0x809728A0 + 0x24) */
static void ois_preExecute(GM_CTX) {
    I2_FN(0x80877920u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x8087793Cu, beforeExecute__5dEn_cFv_80095240);
    R(12) = gm_u32(R(30) + 916);
    NV_R(31, R(3));
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80877954u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = OIS_SID_MOVE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087796Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(30) + 1764);
        LFS(1, R(30) + 1768);
        LFS(0, R(30) + 1772);
        STFS(R(30) + AC_POS_X, 2);
        STFS(R(30) + AC_POS_Y, 1);
        STFS(R(30) + AC_POS_Z, 0);
    }
    LFS(2, R(30) + AC_POS_Y);
    R(4) = 0x80940000u;
    LFS(1, R(30) + AC_POS_X);
    R(3) = R(31);
    R(5) = gm_u32(R(30) + 1752);
    LFS(0, F_1500);
    STFS(R(5) + 1580, 1);
    STFS(R(5) + 1584, 2);
    STFS(R(5) + 1588, 0);
    NV_R(31, gm_u32(sp + 28));
    NV_R(30, gm_u32(sp + 24));
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
}

/* 0x808779E0: daObjIggySled_c::postExecute (vtable 0x809728A0 + 0x28) */
static void ois_postExecute(GM_CTX) {
    I2_FN(0x808779E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        BL(0x80877A08u, hle_fn_2_10A290);
        R(3) = R(30);
        BL(0x80877A10u, hle_fn_2_10A560);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80877A1Cu, hle_afterExecute__5dEn_cFi);
}

/* 0x80877A40: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ois_calcModel_7a40(GM_CTX) {
    I2_FN(0x80877A40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80877A68u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80877A7Cu, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80877A90u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80877AA4u, hle_applyRotationX__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80877AB0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80877ABCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80877AC8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80877AE0: daObjIggySled_c::draw (vtable 0x809728A0 + 0x2C) */
static void ois_draw(GM_CTX) {
    I2_FN(0x80877AE0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80877AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80877B10: daObjIggySled_c::doDelete (vtable 0x809728A0 + 0x14) */
static void ois_doDelete(GM_CTX) {
    I2_FN(0x80877B10u);
    R(3) = R(3) + 1468;
    BL(0x80877B24u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80877B40: not read further (by use): no calls; fields + 1696, + 1700, + 1732, + 1786 */
static void ois_77b40(GM_CTX) {
    I2_FN(0x80877B40u);
    NV_R(31, 0);
    NV_R(30, OIS_RO_9EC8);
    NV_R(29, R(3));
    LFS(3, R(30) + 100);
    gm_set_u32(R(3) + 1752, R(31));
    LFS(2, R(30) + 132);
    LFS(0, R(3) + 1696);
    STFS(R(3) + 1772, 3);
    LFS(4, R(3) + 1700);
    FS(1, F(2) + F(0));
    STFS(R(3) + 1768, 3);
    STFS(R(3) + 1764, 3);
    FS(3, F(0) - F(2));
    LFS(2, R(30) + 136);
    { uint32_t ea_ = R(3) + 1708; R(12) = ld32(base, ea_); R(3) = ea_; }
    LFS(0, R(30) + 140);
    FS(2, F(4) - F(2));
    R(12) = gm_u32(R(12) + 12);
    FS(4, F(0) + F(4));
    ctx->ctr = R(12);
    { ctx->lr = 0x80877BB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 100);
    R(0) = 2;
    LFS(1, R(29) + 1732);
    STFS(R(29) + 1756, 1);
    STFS(R(29) + 1760, 0);
    gm_set_u32(R(29) + 1776, R(0));
    gm_set_u32(R(29) + 1780, R(31));
    gm_set_u8(R(29) + 1788, (uint8_t)R(31));
    gm_set_u8(R(29) + 1784, (uint8_t)R(31));
    st16(base, (R(29) + 1786), R(31));
    STFS(R(29) + 1792, 0);
}

/* 0x80877C00: probably an animation bound (bind / bindAnim); calls ois_77d70, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, ois_77ca0 (by use) */
static void ois_setAnim_7c00(GM_CTX) {
    I2_FN(0x80877C00u);
    gptr sp = gm_frame_sp;
    NV_R(31, OIS_RO_9EC8);
    R(4) = R(31) + 144;
    NV_R(30, R(3));
    R(5) = gm_u32(R(31) + 144);
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(sp + 16, R(5));
    gm_set_u32(sp + 20, R(0));
    BL(0x80877C38u, hle_fn_2_10A5C0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = sp + 16;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(30) + 1344;
    BL(0x80877C4Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80877C64u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 100);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80877C74u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1412;
    BL(0x80877C80u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30);
    BL(0x80877C88u, hle_fn_2_10A4F0);
}

/* 0x80877CA0: not read further (by use): calls fn_80168230; fields + 1804 */
static void ois_77ca0(GM_CTX) {
    I2_FN(0x80877CA0u);
    gptr sp = gm_frame_sp;
    R(4) = 1;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80877CC4u, hle_fn_80168230);
    R(3) = 0x80940000u;
    LFS(0, F_5500);
    R(3) = R(31) + 1804;
    STFS(sp + 16, 0);
    R(4) = OIS_DATA_2890;
    R(6) = sp + 8;
    R(5) = 0;
    R(12) = gm_u32(R(31) + 1804);
    R(7) = 0;
    R(8) = 0;
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80877CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80877D10: not read further (by use): calls fn_80168230; fields + 1804 */
static void ois_77d10(GM_CTX) {
    I2_FN(0x80877D10u);
    gptr sp = gm_frame_sp;
    R(4) = 1;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80877D34u, hle_fn_80168230);
    R(12) = gm_u32(R(31) + 1804);
    R(3) = R(31) + 1804;
    R(4) = sp + 8;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80877D54u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80877D70: not read further (by use): no calls; fields + 1752 */
static void ois_77d70(GM_CTX) {
    R(4) = gm_u32(R(3) + 1752);
    R(3) = gm_u32(R(4) + 1756);
    R(4) = gm_u32(R(4) + 1760);
    if (CMPS(R(3), 0) == 0) {
        R(0) = R(4) - 1;
        if (CMPU(R(0), 0x2u) <= 0) {
            R(3) = 1;
            return;
        }
    }
    if (CMPS(R(3), 1) == 0) {
        R(0) = R(4) - 2;
        if (CMPU(R(0), 0x2u) <= 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80877DC0: not read further (by use): no calls */
static void ois_77dc0(GM_CTX) {
    gm_set_u32(R(3) + 1752, R(4));
}

/* 0x80877DD0: daObjIggySled_c::initializeState_Move (its StateID's, sinit) */
static void ois_initializeState_Move(GM_CTX) {
    I2_FN(0x80877DD0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    LFS(2, F_1756);
    NV_R(31, R(3));
    R(4) = R(31) + 1708;
    R(3) = sp + 8;
    R(12) = gm_u32(R(31) + 1708);
    LFS(1, R(31) + 1756);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80877E08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 8);
    STFS(R(31) + 1764, 0);
    LFS(0, sp + 12);
    STFS(R(31) + 1768, 0);
    LFS(0, sp + 16);
    STFS(R(31) + 1772, 0);
}

/* 0x80877E40: daObjIggySled_c::finalizeState_Move (its StateID's, sinit) */
static void ois_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80877E50: daObjIggySled_c::executeState_Move (its StateID's, sinit) */
static void ois_executeState_Move(GM_CTX) {
    I2_FN(0x80877E50u);
    gptr sp = gm_frame_sp;
    NV_R(30, OIS_RO_9EC8);
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80877E8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(6) = gm_u32(R(28) + 1752);
    NV_R(31, gm_u8(R(6) + 1936));
    if (CMPS(R(31), 0) == 0) {
        gm_set_u8(R(28) + 1788, (uint8_t)R(31));
        return;
    }
    R(5) = gm_u32(R(6) + 1756);
    R(3) = 0x2AAB0000u;
    R(0) = R(3) - 21845;
    LFS(3, R(28) + 1728);
    R(4) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(3) = gm_u32(R(6) + 1760);
    { uint32_t a_ = R(4); R(4) = 0xFFFFFFFBu - a_; ctx->xer_ca = 0xFFFFFFFBu >= a_; }
    LFS(4, R(28) + 1732);
    R(4) = R(3) - R(4);
    LFS(5, R(28) + 1736);
    R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(4)) >> 32);
    LFS(6, R(28) + 1740);
    FS(1, F(3) + F(4));
    LFS(2, R(30) + 160);
    FS(0, F(5) + F(6));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(0) = rotl32(R(3), 1) & 0x1u;
    FS(1, F(1) * F(2));
    R(0) = R(3) + R(0);
    FS(0, F(0) * F(2));
    R(0) = ((int32_t)R(0) * 6);
    STFS(sp + 48, 3);
    NV_R(29, 0);
    STFS(sp + 52, 1);
    R(4) = R(4) - R(0);
    STFS(sp + 56, 4);
    STFS(sp + 60, 5);
    STFS(sp + 64, 0);
    STFS(sp + 68, 6);
    int skip_39 = 0;
    int skip_40 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(28) + 1776);
        R(0) = R(3) + 1;
        if (CMPS(R(4), R(0)) != 0) {
            R(0) = R(3) - 5;
            if (CMPS(R(4), R(0)) != 0) {
                skip_39 = 1;
            }
        }
        if (!skip_39) {
            R(0) = 0;
            gm_set_u32(R(28) + 1776, R(4));
            NV_R(29, 1);
            gm_set_u32(R(28) + 1780, R(0));
            skip_40 = 1;
        }
    }
    if (!skip_40) {
        if (CMPS(R(5), 1) == 0) {
            R(3) = gm_u32(R(28) + 1776);
            R(0) = R(3) - 1;
            if (CMPS(R(4), R(0)) != 0) {
                R(0) = R(3) + 5;
                if (CMPS(R(4), R(0)) != 0) {
                    skip_40 = 1;
                }
            }
            if (!skip_40) {
                R(0) = 1;
                gm_set_u32(R(28) + 1776, R(4));
                NV_R(29, 1);
                gm_set_u32(R(28) + 1780, R(0));
            }
        }
    }
    R(12) = gm_u32(R(28) + 1708);
    R(5) = sp + 48;
    R(0) = gm_u32(R(28) + 1776);
    R(4) = R(28) + 1708;
    R(12) = gm_u32(R(12) + 24);
    R(3) = sp + 32;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(28) + AC_POS_Z);
    LFS(1, R(5) + R(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x80877FACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, sp + 40);
    R(3) = sp + 20;
    LFS(0, R(28) + AC_POS_Z);
    LFS(3, sp + 36);
    FS(4, F(1) - F(0));
    LFS(2, R(28) + AC_POS_Y);
    LFS(0, R(28) + AC_POS_X);
    LFS(1, sp + 32);
    FS(2, F(3) - F(2));
    STFS(sp + 28, 4);
    FS(0, F(1) - F(0));
    STFS(sp + 24, 2);
    STFS(sp + 20, 0);
    BL(0x80877FE4u, PSVECMag_801C14C0);
    LFS(2, R(30) + 164);
    R(3) = R(30) + 56;
    LFS(0, R(3) + 4);
    FS(1, F(1) / F(2));
    LFS(2, R(3) + 12);
    FS(4, F(1) * F(0));
    cr_fcmp(ctx, 0, F(4), F(2));
    if (CR_BIT(ctx, 1)) {
        FU(4) = FU(2);
    }
    R(4) = gm_u32(R(28) + 1780);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 72, R(0));
    R(3) = R(28) + 1708;
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(30) + 184); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 76, R(0));
    LFS(2, R(30) + 176);
    { uint32_t ea_ = sp + 72; FU(0) = ld64(base, ea_); }
    { uint32_t ea_ = (R(30) + 168); FU(1) = ld64(base, ea_); }
    FS(3, F(0) - F(3));
    LFS(0, R(28) + 1756);
    FS(2, F(2) * F(3));
    F(1) = F(1) - F(2);
    F(1) = F(4) * F(1);
    F(1) = frsp(F(1));
    STFS(R(28) + 1760, 1);
    FS(1, F(0) + F(1));
    STFS(R(28) + 1756, 1);
    R(12) = gm_u32(R(28) + 1708);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80878064u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(28) + 1756, 1);
    F(1) = frsp(F(1));
    R(4) = R(28) + 1708;
    R(3) = sp + 8;
    R(12) = gm_u32(R(28) + 1708);
    LFS(2, R(30) + 156);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80878088u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 8);
    R(3) = 0;
    STFS(R(28) + 1764, 0);
    R(0) = gm_u8(R(28) + 1788);
    LFS(0, sp + 12);
    STFS(R(28) + 1768, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, sp + 16);
    STFS(R(28) + 1772, 0);
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(31), 0) != 0) {
            if (CMPS(R(29), 0) != 0) {
                R(3) = 1;
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u8(R(28) + 1784, (uint8_t)R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        BL(0x808780D8u, hle_fn_2_10A450);
    }
    LFS(0, R(28) + 1760);
    R(3) = R(30) + 56;
    LFS(3, R(3) + 28);
    FU(1) = FU(0) ^ 0x8000000000000000ull;
    LFS(0, R(3) + 24);
    FU(2) = FU(3) ^ 0x8000000000000000ull;
    gm_set_u8(R(28) + 1788, (uint8_t)R(31));
    FS(1, F(1) * F(0));
    cr_fcmp(ctx, 0, F(1), F(2));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(2);
        LFS(0, R(28) + 1792);
        FS(0, F(0) + F(1));
        STFS(R(28) + 1792, 0);
        return;
    }
    cr_fcmp(ctx, 0, F(1), F(3));
    if (CR_BIT(ctx, 1)) {
        FU(1) = FU(3);
    }
    LFS(0, R(28) + 1792);
    FS(0, F(0) + F(1));
    STFS(R(28) + 1792, 0);
}

/* 0x80878140: not read further (by use): calls release__9dBg_ctr_cFv */
static void ois_78140(GM_CTX) {
    I2_FN(0x80878140u);
    NV_R(31, OIS_RO_9EC8);
    NV_R(30, R(3));
    R(3) = R(3) + 1468;
    BL(0x80878168u, hle_release__9dBg_ctr_cFv);
    R(3) = R(31) + 56;
    LFS(1, R(31) + 100);
    LFS(2, R(31) + 192);
    LFS(3, R(3) + 32);
    LFS(0, R(31) + 124);
    STFS(R(30) + AC_ACCEL_Y, 2);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
}

/* 0x808781B0: a tail call to dieFumi_End__5dEn_cFv (no StateID or vtable here refers to it) (by use) */
static void ois_thunk_781b0(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x808781C0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkZoneBoundaries__13dStageActor_cFUi; fields + 260, + 840, + 1113 */
static void ois_781c0(GM_CTX) {
    I2_FN(0x808781C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808781D8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x808781E0u, hle_doSpriteMovement);
    R(3) = gm_u8(R(31) + 840);
    R(0) = gm_u8(R(31) + 1113);
    if (CMPU(R(3), R(0)) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = 0x43300000u;
        R(4) = 0x80940000u;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(3));
        R(5) = OIS_RO_9F00;
        { uint32_t ea_ = (R(4) - 24704); FU(1) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(2, R(5) + 36);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(0, F(0) + F(2));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 20);
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    } else {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = 0x43300000u;
        R(4) = 0x80940000u;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(3));
        R(5) = OIS_RO_9F00;
        { uint32_t ea_ = (R(4) - 24704); FU(1) = ld64(base, ea_); }
        gm_set_u32(sp + 16, R(0));
        LFS(2, R(5) + 36);
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(0, F(0) - F(2));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 12);
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    }
    R(0) = 0;
    gm_set_u32(R(31) + 628, R(0));
    R(3) = R(31);
    R(4) = 0;
    BL(0x80878290u, hle_checkZoneBoundaries__13dStageActor_cFUi);
}

/* 0x808782B0: a member's virtual (its vtable 0x80972B20 + 0xC) (by use) */
static void ois_mvt2B20_C(GM_CTX) {
    I2_FN(0x808782B0u);
    gptr sp = gm_frame_sp;
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x808782E0u, hle_fn_80241710);
        R(5) = gm_u32(R(30) + 4);
        R(3) = R(31);
        R(4) = sp + 8;
        LFS(0, R(5) + 1792);
        STFS(sp + 16, 0);
        BL(0x808782F8u, hle_fn_80241AA0);
    }
}

/* 0x80878310: daObjIggySled_c::dtor (vtable 0x809728A0 + 0x48) */
static void ois_dtor(GM_CTX) {
    I2_FN(0x80878310u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x70Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80878348u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(30) + 1468;
    R(4) = -1;
    BL(0x80878354u, hle___dt__9dBg_ctr_cFv);
    { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80878364u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(30) + 1348;
    R(4) = -1;
    BL(0x80878370u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    R(4) = -1;
    BL(0x8087837Cu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80878388u, hle___dt__5dEn_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80878398u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808783C0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ois_sinit(GM_CTX) {
    I2_FN(0x808783C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, OIS_PROFILE);
    R(3) = OIS_RO_9EC8;
    NV_R(28, OIS_BSS_D3F8);
    R(7) = R(29) + 1008;
    R(6) = R(29) + 1020;
    R(5) = R(29) + 1032;
    LFS(2, R(3) + 196);
    NV_R(27, gm_u32(R(29) + 1008));
    NV_R(30, R(28) + 0);
    LFS(1, R(3) + 108);
    R(4) = R(29) + 1080;
    LFS(0, R(3) + 156);
    R(3) = R(28) + 24;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 1020);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1032);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(28) + 0, 2);
    STFS(R(30) + 4, 1);
    STFS(R(30) + 8, 0);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80878468u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 24;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, OIS_DATA_2CAC);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80880000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 31312;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 12;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x808784D0u, __register_global_object_8076D820);
    R(3) = R(29) + 1044;
    R(6) = R(29) + 1056;
    R(5) = R(29) + 1068;
    NV_R(27, gm_u32(R(29) + 1044));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1112;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 88;
    R(10) = gm_u32(R(29) + 1056);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1068);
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
    BL(0x80878530u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 88;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 31312;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 72;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 88, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8087858Cu, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x80878730: the profile's build (OBJ_IGGY_WANWAN): new daObjIggyWanwan_c, its constructor inlined (the vtable 0x80972DA0) */
static void oiw_build(GM_CTX) {
    I2_FN(0x80878730u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 2840;
    BL(0x8087874Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8087875Cu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = OIW_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80878770u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80878780u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1412);
        R(3) = R(27);
        BL(0x8087878Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = OIW_DATA_1528;
        gm_set_u32(R(27) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(30));
        R(3) = R(29) + 1484;
        gm_set_u32(R(29) + 1472, R(31));
        gm_set_u32(R(29) + 1476, R(30));
        gm_set_u32(R(29) + 1480, R(30));
        BL(0x808787B8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1472, R(3));
        R(3) = R(29) + 1532;
        gm_set_u32(R(29) + 1512, R(30));
        gm_set_u32(R(29) + 1516, R(30));
        gm_set_u32(R(29) + 1520, R(31));
        gm_set_u32(R(29) + 1524, R(30));
        gm_set_u32(R(29) + 1528, R(30));
        BL(0x808787E0u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80940000u;
        R(4) = D_80329578;
        gm_set_u32(R(29) + 1520, R(4));
        LFS(0, F_0_9F90);
        NV_R(27, R(29) + 1652);
        gm_set_u32(R(29) + 1560, R(30));
        R(3) = R(27);
        gm_set_u32(R(29) + 1568, R(30));
        gm_set_u32(R(29) + 1572, R(30));
        STFS(R(29) + 1592, 0);
        STFS(R(29) + 1596, 0);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(R(29) + 1600, 0);
        BL(0x80878824u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(27) + 28, R(30));
        gm_set_u32(R(27) + 32, R(30));
        R(9) = OIW_STATE_MGR_VT_3050;
        gm_set_u32(R(27) + 36, R(29));
        R(3) = STATE_ID_CHK_VT;
        R(8) = OIW_STATE_FCT_VT;
        R(7) = OIW_STATE_VT;
        gm_set_u32(R(27) + 40, R(9));
        R(4) = R(27) + 44;
        R(5) = R(27) + 48;
        R(6) = DSTATEBASE_C_MNOSTATE;
        gm_set_u32(R(27) + 44, R(3));
        R(3) = R(27) + 64;
        gm_set_u32(R(27) + 48, R(8));
        gm_set_u32(R(27) + 52, R(7));
        gm_set_u32(R(27) + 56, R(27));
        gm_set_u32(R(27) + 60, R(30));
        BL(0x80878880u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(3) = OIW_STATE_MGR_VT_3020;
        gm_set_u32(R(27) + 40, R(3));
        R(3) = R(29) + 1784;
        R(4) = D_8076F520;
        R(5) = D_8076F390;
        R(6) = 12;
        R(7) = 12;
        BL(0x808788ACu, __construct_array_802DC9A0);
        NV_R(28, R(29) + 1944);
        R(3) = R(28);
        BL(0x808788B8u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 276, R(30));
        NV_R(27, R(29) + 2240);
        gm_set_u32(R(28) + 280, R(30));
        NV_R(31, D_80310ED8);
        R(3) = R(27);
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(28) + 0, R(31));
        BL(0x808788E8u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 276, R(30));
        NV_R(28, R(29) + 2536);
        R(3) = R(28);
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(27) + 0, R(31));
        BL(0x80878910u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(28) + 0, R(31));
    }
    R(11) = sp + 48;
    R(3) = R(29);
}

/* 0x80878950: sFState_c<daObjIggyWanwan_c>'s destructor (this, flags; vtable 0x80973098) (by use) */
static void oiw_state_dtor(GM_CTX) {
    I2_FN(0x80878950u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80878978u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80878990: sFStateFct_c<daObjIggyWanwan_c>'s destructor (this, flags; vtable 0x80973080) (by use) */
static void oiw_stateFct_dtor(GM_CTX) {
    I2_FN(0x80878990u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808789B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808789D0: dStateMgr_c<daObjIggyWanwan_c>'s destructor (this, flags; vtable 0x80973050) (by use) */
static void oiw_stateMgr_dtor_89d0(GM_CTX) {
    I2_FN(0x808789D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80878A04u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80878A14u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80878A30: dStateMgr_c<daObjIggyWanwan_c>'s destructor (this, flags; vtable 0x80973020) (by use) */
static void oiw_stateMgr_dtor_8a30(GM_CTX) {
    I2_FN(0x80878A30u);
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
            BL(0x80878A68u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80878A78u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80878AA0: daObjIggyWanwan_c::create (vtable 0x80972DA0 + 0x8) */
static void oiw_create(GM_CTX) {
    I2_FN(0x80878AA0u);
    NV_R(31, 0);
    NV_R(30, OIW_RO_9F90);
    NV_R(29, R(3));
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1640, 2);
    STFS(R(3) + 1644, 1);
    STFS(R(3) + 1648, 0);
    st16(base, (R(3) + 1940), R(31));
    BL(0x80878AE8u, hle_fn_2_10B6D0);
    R(3) = R(29);
    R(4) = R(29) + AC_POS_X;
    BL(0x80878AF4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(5) = R(30) + 8;
    LFS(5, R(30) + 168);
    LFS(4, R(30) + 0);
    R(4) = OIW_SID_DEMOWAIT;
    LFS(3, R(30) + 172);
    LFS(2, R(29) + AC_POS_X);
    LFS(1, R(29) + AC_POS_Y);
    LFS(0, R(29) + AC_POS_Z);
    R(0) = (int16_t)ld16(base, (R(5) + R(0)));
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(3) = R(29);
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    gm_set_u32(R(29) + 1576, R(31));
    STFS(R(29) + AC_SCALE_X, 5);
    STFS(R(29) + AC_SCALE_Y, 5);
    STFS(R(29) + AC_SCALE_Z, 5);
    STFS(R(29) + 800, 4);
    STFS(R(29) + 804, 4);
    STFS(R(29) + 792, 3);
    STFS(R(29) + 796, 3);
    STFS(R(29) + 1628, 2);
    STFS(R(29) + 1632, 1);
    STFS(R(29) + 1636, 0);
    STFS(R(29) + 1580, 2);
    STFS(R(29) + 1584, 1);
    STFS(R(29) + 1588, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80878B74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80878B88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80878B90u, hle_fn_2_10BBC0);
    R(3) = R(29);
    BL(0x80878B98u, hle_fn_2_10BCC0);
    LFS(2, R(29) + 1592);
    R(3) = R(29);
    LFS(1, R(29) + 1596);
    LFS(0, R(29) + 1600);
    STFS(R(29) + 1604, 2);
    STFS(R(29) + 1608, 1);
    STFS(R(29) + 1612, 0);
    BL(0x80878BB8u, hle_fn_2_10B430);
    R(0) = 1;
    gm_set_u32(R(29) + 1568, R(0));
    R(3) = 1;
}

/* 0x80878BE0: not read further (by use): calls fn_800B9050, ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 1640, + 1644, + 1780 */
static void oiw_78be0(GM_CTX) {
    I2_FN(0x80878BE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, OIW_RO_9F90);
    NV_R(30, R(3));
    LFS(1, R(31) + 188);
    LFS(5, R(3) + 1640);
    LFS(4, R(31) + 204);
    FS(2, F(5) - F(1));
    LFS(3, R(31) + 184);
    FS(1, F(1) + F(5));
    LFS(0, R(31) + 192);
    LFS(10, R(3) + 1644);
    FS(11, F(3) + F(2));
    FS(12, F(1) - F(3));
    LFS(6, R(31) + 180);
    LFS(9, R(31) + 176);
    FS(13, F(5) - F(0));
    FS(7, F(6) + F(10));
    FS(2, F(11) + F(12));
    FS(9, F(10) - F(9));
    LFS(1, R(31) + 208);
    FS(31, F(3) + F(7));
    LFS(8, R(31) + 196);
    FS(10, F(0) + F(5));
    LFS(6, R(31) + 200);
    STFS(R(3) + 1776, 7);
    FS(7, F(8) + F(13));
    FS(5, F(6) + F(31));
    FS(0, F(6) + F(10));
    STFS(R(3) + 1780, 9);
    FS(9, F(3) + F(9));
    FS(1, F(2) * F(1));
    STFS(sp + 140, 7);
    STFS(sp + 144, 5);
    FS(3, F(6) + F(1));
    STFS(sp + 148, 4);
    STFS(R(3) + 1784, 7);
    STFS(R(3) + 1788, 5);
    STFS(R(3) + 1792, 4);
    STFS(sp + 128, 3);
    STFS(sp + 132, 31);
    STFS(sp + 136, 4);
    STFS(R(3) + 1796, 3);
    STFS(R(3) + 1800, 31);
    STFS(R(3) + 1804, 4);
    STFS(sp + 116, 0);
    STFS(sp + 120, 31);
    STFS(sp + 124, 4);
    STFS(R(3) + 1808, 0);
    STFS(R(3) + 1812, 31);
    STFS(R(3) + 1816, 4);
    STFS(sp + 104, 12);
    STFS(sp + 108, 9);
    STFS(sp + 112, 4);
    STFS(R(3) + 1820, 12);
    STFS(R(3) + 1824, 9);
    STFS(R(3) + 1828, 4);
    STFS(sp + 92, 3);
    STFS(sp + 96, 9);
    STFS(sp + 100, 4);
    STFS(R(3) + 1832, 3);
    STFS(R(3) + 1836, 9);
    STFS(R(3) + 1840, 4);
    STFS(sp + 80, 11);
    STFS(sp + 84, 9);
    FS(2, F(13) - F(6));
    STFS(sp + 88, 4);
    FS(1, F(1) - F(6));
    R(4) = 48;
    FS(0, F(10) - F(8));
    STFS(R(3) + 1844, 11);
    STFS(R(3) + 1848, 9);
    STFS(R(3) + 1852, 4);
    STFS(sp + 68, 2);
    STFS(sp + 72, 31);
    STFS(sp + 76, 4);
    STFS(R(3) + 1856, 2);
    STFS(R(3) + 1860, 31);
    STFS(R(3) + 1864, 4);
    STFS(sp + 56, 1);
    STFS(sp + 60, 31);
    STFS(sp + 64, 4);
    STFS(R(3) + 1868, 1);
    STFS(R(3) + 1872, 31);
    STFS(R(3) + 1876, 4);
    STFS(sp + 44, 0);
    STFS(sp + 48, 5);
    STFS(sp + 52, 4);
    STFS(R(3) + 1880, 0);
    STFS(R(3) + 1884, 5);
    STFS(R(3) + 1888, 4);
    STFS(sp + 32, 12);
    STFS(sp + 36, 9);
    STFS(sp + 40, 4);
    STFS(R(3) + 1892, 12);
    STFS(R(3) + 1896, 9);
    STFS(R(3) + 1900, 4);
    STFS(sp + 20, 3);
    STFS(sp + 24, 9);
    STFS(sp + 28, 4);
    STFS(R(3) + 1904, 3);
    STFS(R(3) + 1908, 9);
    STFS(R(3) + 1912, 4);
    STFS(sp + 8, 11);
    STFS(sp + 12, 9);
    STFS(sp + 16, 4);
    STFS(R(3) + 1916, 11);
    STFS(R(3) + 1920, 9);
    STFS(R(3) + 1924, 4);
    R(3) = R(3) + 1652;
    BL(0x80878DB4u, fn_800B9050);
    R(8) = 0;
    R(7) = 3;
    R(3) = ((int32_t)R(8) * 72);
    gm_set_u32(R(30) + 1756, R(8));
    R(4) = R(30);
    LFS(0, R(31) + 212);
    R(5) = OIW_DATA_2CEC;
    R(6) = R(30) + R(3);
    gm_set_u32(R(30) + 1760, R(7));
    R(0) = ((int32_t)R(7) * 12);
    LFS(2, R(30) + 1780);
    LFS(1, R(31) + 0);
    R(3) = R(30) + 328;
    R(6) = R(6) + R(0);
    LFS(3, R(6) + 1784);
    STFS(R(30) + AC_POS_X, 3);
    FS(3, F(3) - F(0));
    LFS(0, R(31) + 216);
    LFS(4, R(6) + 1788);
    STFS(R(30) + AC_POS_Y, 4);
    LFS(4, R(6) + 1792);
    STFS(R(30) + AC_POS_Z, 4);
    STFS(R(30) + AC_POS_X, 3);
    STFS(R(30) + 1928, 2);
    STFS(R(30) + 1932, 2);
    STFS(R(30) + 1764, 1);
    STFS(R(30) + 1768, 1);
    gm_set_u32(R(30) + 2832, R(8));
    gm_set_u8(R(30) + 1772, (uint8_t)R(8));
    gm_set_u8(R(30) + 1773, (uint8_t)R(8));
    gm_set_u8(R(30) + 1936, (uint8_t)R(8));
    gm_set_u8(R(30) + 1937, (uint8_t)R(8));
    gm_set_u8(R(30) + 1938, (uint8_t)R(8));
    gm_set_u8(R(30) + 1564, (uint8_t)R(8));
    STFS(R(5) + 8, 0);
    STFS(R(5) + 12, 0);
    BL(0x80878E4Cu, hle_ActivePhysics_InitWithStruct);
    R(0) = 1;
    gm_set_u8(R(30) + 486, (uint8_t)R(0));
    R(3) = R(30) + 328;
    BL(0x80878E5Cu, hle_ActivePhysics_AddToList);
}

/* 0x80878E80: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BD0, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348, + 1468, + 1516 (by use) */
static void oiw_createModel_8e80(GM_CTX) {
    I2_FN(0x80878E80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, OIW_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80878EC0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 48;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 76;
    R(3) = R(3) + 4;
    BL(0x80878ED8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 76;
    BL(0x80878EE8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 40;
    R(5) = R(29) + 1316;
    R(6) = 291;
    R(7) = 1;
    R(8) = 0;
    BL(0x80878F0Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80878F14u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 96;
    BL(0x80878F20u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 36;
    R(5) = sp + 32;
    gm_set_u32(sp + 36, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80878F40u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 96;
    BL(0x80878F4Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1468, R(3));
    R(4) = sp + 28;
    R(5) = sp + 24;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 24, R(3));
    R(3) = R(29) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 28, R(31));
    BL(0x80878F74u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1468);
    R(3) = R(29) + 1472;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x80878F94u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80878FACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1344;
    R(4) = R(30) + 104;
    BL(0x80878FB8u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1516, R(3));
    R(4) = sp + 16;
    R(5) = sp + 12;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1520;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 16, R(31));
    BL(0x80878FE0u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1516);
    R(3) = R(29) + 1520;
    gm_set_u32(sp + 8, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80879000u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1520;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80879018u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1316;
    BL(0x80879020u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80879040: daObjIggyWanwan_c::execute (vtable 0x80972DA0 + 0x20) */
static void oiw_execute(GM_CTX) {
    I2_FN(0x80879040u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 1940));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 1940), R(0));
    }
    LFS(1, R(3) + 1768);
    R(4) = OIW_RO_9FA8;
    LFS(0, R(4) + 60);
    FS(0, F(1) * F(0));
    STFS(R(3) + 1768, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80879090u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x808790A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808790BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x808790D4u, hle_fn_2_10BD40);
    }
    R(3) = R(31);
    BL(0x808790DCu, hle_fn_2_10C600);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80879100: daObjIggyWanwan_c::preDraw (vtable 0x80972DA0 + 0x30) */
static void oiw_preDraw(GM_CTX) {
    I2_FN(0x80879100u);
    NV_R(31, R(3));
    BL(0x80879118u, hle_fn_8006C9F0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 908);
        R(4) = 0x80430000u;
        R(3) = 1;
        R(4) = gm_u8(R(4) - 25349);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(0) & 0xFFu;
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80879160: daObjIggyWanwan_c::draw (vtable 0x80972DA0 + 0x2C) */
static void oiw_draw(GM_CTX) {
    I2_FN(0x80879160u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = R(3) + 1652;
    BL(0x80879180u, fn_800B91D0);
    R(0) = gm_u8(R(30) + 876);
    if (CMPU(R(0), 0x2u) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808791A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, 0);
    for (;;) {
        R(5) = R(31);
        R(3) = sp + 20;
        R(4) = R(30) + 1348;
        R(6) = 3;
        BL(0x808791B8u, fn_8000D5B0);
        R(0) = gm_u8(R(30) + 1938);
        R(4) = R(31);
        gm_set_u8(sp + 20, (uint8_t)R(0));
        R(3) = R(30) + 1348;
        R(6) = sp + 12;
        R(5) = 3;
        R(0) = gm_u32(sp + 20);
        R(7) = 0;
        gm_set_u32(sp + 12, R(0));
        BL(0x808791E0u, hle_fn_80168880);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 2) >= 0) break;
        GM_LOOP();
    }
    R(3) = sp + 16;
    R(4) = R(30) + 1348;
    R(5) = 0;
    R(6) = 2;
    BL(0x80879200u, fn_8000D5B0);
    R(0) = gm_u8(R(30) + 1564);
    R(3) = R(30) + 1348;
    gm_set_u8(sp + 19, (uint8_t)R(0));
    R(6) = sp + 8;
    R(4) = 0;
    R(5) = 2;
    R(0) = gm_u32(sp + 16);
    R(7) = 0;
    gm_set_u32(sp + 8, R(0));
    BL(0x80879228u, hle_fn_80168880);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80879250: daObjIggyWanwan_c::deleteReady (vtable 0x80972DA0 + 0x38) */
static void oiw_deleteReady(GM_CTX) {
    return;
}

/* 0x80879260: daObjIggyWanwan_c::doDelete (vtable 0x80972DA0 + 0x14) */
static void oiw_doDelete(GM_CTX) {
    I2_FN(0x80879260u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80879278u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1472);
        R(3) = R(31) + 1472;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80879298u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1520);
        R(3) = R(31) + 1520;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808792ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1412);
        R(3) = R(31) + 1412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808792C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808792D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808792F0: daObjIggyWanwan_c::postExecute (vtable 0x80972DA0 + 0x28) */
static void oiw_postExecute(GM_CTX) {
    I2_FN(0x808792F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        BL(0x80879318u, hle_fn_2_10BBC0);
        LFS(2, R(30) + 1592);
        R(3) = R(30);
        LFS(1, R(30) + 1596);
        LFS(0, R(30) + 1600);
        STFS(R(30) + 1604, 2);
        STFS(R(30) + 1608, 1);
        STFS(R(30) + 1612, 0);
        BL(0x80879338u, hle_fn_2_10BCC0);
        R(3) = R(30) + 1652;
        BL(0x80879340u, fn_800B9120);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8087934Cu, hle_afterExecute__5dEn_cFi);
}

/* 0x80879370: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 220, + 256, + 258, + 260, + 1768 (by use) */
static void oiw_calcModel_9370(GM_CTX) {
    I2_FN(0x80879370u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 40;
    st16(base, sp + 24, R(0));
    BL(0x808793C4u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x808793D8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808793ECu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80879400u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80879414u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80879420u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(1, R(31) + AC_SCALE_X);
    R(3) = R(31) + 1348;
    LFS(0, R(31) + 1768);
    R(4) = sp + 28;
    FS(0, F(1) + F(0));
    STFS(sp + 28, 0);
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    BL(0x80879444u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80879450u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80879470: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, PSMTXMultVec_801C1160 */
static void oiw_79470(GM_CTX) {
    I2_FN(0x80879470u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x8087948Cu, hle_fn_80168400);
    R(3) = R(31) + 1348;
    R(5) = sp + 24;
    R(4) = 0;
    BL(0x8087949Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = R(31) + 1616;
    BL(0x808794A8u, hle_fn_8016F130);
    R(3) = 0x80940000u;
    R(4) = OIW_RO_9FA8;
    LFS(0, F_0_9F90);
    LFS(1, R(4) + 28);
    R(3) = sp + 24;
    STFS(sp + 12, 0);
    R(4) = sp + 8;
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    R(5) = R(31) + 1592;
    STFS(sp + 16, 0);
    STFS(sp + 8, 1);
    BL(0x808794DCu, PSMTXMultVec_801C1160);
}

/* 0x808794F0: not read further (by use): calls oiw_79540; fields + 1568 */
static void oiw_794f0(GM_CTX) {
    I2_FN(0x808794F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1568);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80879514u, hle_fn_2_10BD90);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 1568, R(0));
        }
    }
}

/* 0x80879540: not read further (by use): calls abs_802DE514; fields + 180, + 258, + 840 */
static void oiw_79540(GM_CTX) {
    I2_FN(0x80879540u);
    NV_R(30, OIW_RO_9F90);
    R(4) = R(30) + 4;
    LFS(0, R(30) + 220);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(1, R(3) + AC_POS_Z);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    FS(0, F(1) + F(0));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(0) = R(5) + R(0);
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    STFS(R(3) + AC_POS_Z, 0);
    R(3) = (int16_t)R(0);
    BL(0x8087959Cu, abs_802DE514);
    R(0) = gm_u8(R(28) + 840);
    NV_R(31, R(30) + 8);
    NV_R(29, (int16_t)R(3));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = (int16_t)ld16(base, (R(31) + R(0)));
    BL(0x808795B4u, abs_802DE514);
    R(0) = (int16_t)R(3);
    if (CMPS(R(29), R(0)) >= 0) {
        R(0) = gm_u8(R(28) + 840);
        R(3) = 1;
        LFS(0, R(30) + 204);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        STFS(R(28) + AC_POS_Z, 0);
        R(0) = (int16_t)ld16(base, (R(31) + R(0)));
        st16(base, (R(28) + AC_ANGLE_Y), R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x80879610: daObjIggyWanwan_c::hitCallback_YoshiHipAttk (vtable 0x80972DA0 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80879610u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(12) + 600);
    ctx->ctr = R(12);
    { ctx->lr = 0x80879630u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80879650: daObjIggyWanwan_c::hitCallback_Star (vtable 0x80972DA0 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_hitCallback_Star(GM_CTX) {
    I2_FN(0x80879650u);
    R(4) = R(3);
    R(3) = gm_u32(R(5) + 4);
    R(5) = 3;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 1016);
    ctx->ctr = R(12);
    { ctx->lr = 0x80879678u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80879690: daObjIggyWanwan_c::Normal_VsYoshiHitCheck (vtable 0x80972DA0 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80879690u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x808796BCu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x808796D4u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    }
}

/* 0x808796F0: daObjIggyWanwan_c::setIceAnm (vtable 0x80972DA0 + 0x230; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_setIceAnm(GM_CTX) {
    I2_FN(0x808796F0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80970000u);
    R(4) = R(30) + 11584;
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x8087971Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80879734u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(29) + 1348;
    LFS(1, F_0_9F90);
    R(4) = R(29) + 1412;
    BL(0x80879748u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 24688);
    R(3) = R(29) + 1412;
    BL(0x80879754u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 11584;
    BL(0x80879760u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1468, R(3));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(7) = 0;
    BL(0x80879780u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80879798u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) - 24688);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x808797A8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x808797D0: daObjIggyWanwan_c::createIceActor (vtable 0x80972DA0 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_createIceActor(GM_CTX) {
    I2_FN(0x808797D0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(6) = OIW_RO_9F90;
    LFS(2, R(6) + 228);
    R(0) = 0;
    R(4) = sp + 32;
    LFS(0, R(6) + 224);
    LFS(5, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    STFS(sp + 20, 3);
    FS(4, F(1) - F(0));
    LFS(1, R(6) + 232);
    gm_set_u32(sp + 36, R(0));
    LFS(0, R(6) + 0);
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
    STFS(sp + 24, 4);
    STFS(sp + 28, 5);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 4);
    STFS(sp + 44, 5);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 48, 2);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x808798A8u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_807F5EB0;
    R(6) = 1;
    BL(0x808798C4u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x808798E0: daObjIggyWanwan_c::returnState_Ice (vtable 0x80972DA0 + 0x238; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_returnState_Ice(GM_CTX) {
    return;
}

/* 0x808798F0: not read further (by use): no calls; fields + 96, + 840 */
static void oiw_798f0(GM_CTX) {
    I2_FN(0x808798F0u);
    gptr sp = gm_frame_sp;
    R(4) = 1;
    NV_R(31, 0x80940000u);
    { uint32_t ea_ = R(31) - 24448; R(12) = ld32(base, ea_); R(31) = ea_; }
    gm_set_u32(sp + 8, R(12));
    R(11) = gm_u32(R(31) + 4);
    R(10) = gm_u32(R(31) + 8);
    R(8) = gm_u32(R(31) + 16);
    R(7) = gm_u32(R(31) + 20);
    R(6) = gm_u32(R(31) + 24);
    R(9) = gm_u32(R(31) + 12);
    R(0) = gm_u32(R(31) + 28);
    gm_set_u32(sp + 36, R(0));
    R(5) = gm_u8(R(3) + 840);
    gm_set_u32(sp + 12, R(11));
    R(0) = gm_u8(sp + 37);
    gm_set_u32(sp + 16, R(10));
    LFS(3, sp + 8);
    gm_set_u32(sp + 20, R(9));
    LFS(2, sp + 12);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    gm_set_u8(R(3) + 1074, (uint8_t)R(4));
    STFS(R(3) + 1044, 3);
    STFS(R(3) + 1048, 2);
    STFS(R(3) + 1052, 1);
    STFS(R(3) + 1056, 0);
    gm_set_u32(R(3) + 1060, R(8));
    gm_set_u32(R(3) + 1064, R(7));
    gm_set_u32(R(3) + 1068, R(6));
    gm_set_u8(R(3) + 1072, (uint8_t)R(5));
    gm_set_u8(R(3) + 1073, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + 96);
    gm_set_u32(sp + 24, R(8));
    R(12) = gm_u32(R(12) + 152);
    gm_set_u32(sp + 28, R(7));
    gm_set_u32(sp + 32, R(6));
    gm_set_u8(sp + 36, (uint8_t)R(5));
    ctx->ctr = R(12);
    { ctx->lr = 0x8087999Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808799B0: not read further (by use): no calls; fields + 220 */
static void oiw_799b0(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, R(3) + AC_SCALE_X);
    LFS(1, F_13_5);
    FS(1, F(1) * F(0));
}

/* 0x808799D0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 220, + 1928 (by use) */
static void oiw_effect_99d0(GM_CTX) {
    I2_FN(0x808799D0u);
    gptr sp = gm_frame_sp;
    R(6) = OIW_RO_9F90;
    LFS(2, R(6) + 272);
    LFS(3, R(3) + AC_SCALE_X);
    LFS(1, R(3) + AC_POS_Y);
    FS(4, F(2) * F(3));
    LFS(0, R(3) + 1928);
    FS(1, F(1) - F(4));
    if (wm_fle(GM_PASS, 1, 0)) {
        LFS(1, R(6) + 280);
        FS(2, F(0) + F(4));
        R(4) = R(6) + 24;
        LFS(0, R(6) + 168);
        FS(6, F(3) / F(1));
        LFS(1, R(4) + 116);
        LFS(5, R(4) + 120);
        STFS(R(3) + 176, 2);
        R(4) = 0x80970000u;
        LFS(3, R(3) + 172);
        FS(0, F(0) - F(6));
        R(3) = R(4) + 11608;
        FS(4, F(2) - F(4));
        LFS(2, R(6) + 276);
        FS(1, F(1) * F(6));
        STFS(sp + 20, 3);
        FS(0, F(5) * F(0));
        STFS(sp + 24, 4);
        R(5) = sp + 20;
        R(7) = sp + 8;
        STFS(sp + 28, 2);
        R(4) = 0;
        FS(0, F(1) + F(0));
        R(6) = 0;
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        BL(0x80879A78u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80879AA0: not read further (by use): calls oiw_calcModel_9370, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_80170980; fields + 2240 */
static void oiw_79aa0(GM_CTX) {
    I2_FN(0x80879AA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(27, R(3));
    BL(0x80879ABCu, hle_fn_2_10BBC0);
    R(3) = R(27) + 1348;
    R(5) = sp + 32;
    R(4) = 0;
    BL(0x80879ACCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    NV_R(31, sp + 32);
    NV_R(28, 0);
    NV_R(30, R(31));
    NV_R(29, R(31));
    for (;;) {
        LFS(0, R(31) + 0);
        R(3) = sp + 20;
        LFS(1, R(31) + 16);
        LFS(2, R(31) + 32);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        STFS(sp + 20, 0);
        STFS(sp + 24, 1);
        STFS(sp + 28, 2);
        BL(0x80879B08u, hle_fn_80170980);
        LFS(0, sp + 20);
        NV_R(28, R(28) + 1);
        STFS(R(30) + 0, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 3);
        LFS(0, sp + 24);
        NV_R(31, R(31) + 4);
        STFS(R(29) + 16, 0);
        NV_R(30, R(30) + 4);
        LFS(0, sp + 28);
        STFS(R(29) + 32, 0);
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(27) + 2240);
    R(3) = R(27) + 2240;
    R(6) = sp + 32;
    R(12) = gm_u32(R(12) + 164);
    R(4) = OIW_DATA_2D68;
    R(5) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80879B5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 112;
}

/* 0x80879B80: probably a sound at a position (startSound / holdSound); calls querySomething__Q23m3d6fanm_cFv, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void oiw_playSound_9b80(GM_CTX) {
    I2_FN(0x80879B80u);
    gptr sp = gm_frame_sp;
    NV_R(31, OIW_RO_9F90);
    NV_R(30, R(3));
    LFS(1, R(31) + 284);
    R(3) = R(3) + 1412;
    BL(0x80879BACu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(31) + 288);
        R(3) = R(30) + 1412;
        BL(0x80879BC0u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            LFS(1, R(31) + 292);
            R(3) = R(30) + 1412;
            BL(0x80879BD4u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
        }
    }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x80879BF0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1380;
    R(6) = 0;
    BL(0x80879C04u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80879C20: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80198870; fields + 0 */
static void oiw_79c20(GM_CTX) {
    I2_FN(0x80879C20u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(6) = R(3);
    NV_R(29, R(4));
    R(4) = R(6) + 172;
    NV_R(31, gm_u32(R(3) + 0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    BL(0x80879C58u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(7) = (int16_t)R(29);
    R(4) = 1381;
    R(8) = 0;
    BL(0x80879C74u, fn_80198870);
}

/* 0x80879C90: not read further (by use): no calls; fields + 172, + 176, + 2536 */
static void oiw_79c90(GM_CTX) {
    I2_FN(0x80879C90u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = OIW_DATA_2D74;
    R(6) = sp + 20;
    R(7) = 0;
    NV_R(31, OIW_RO_9F90);
    R(8) = 0;
    NV_R(30, R(3));
    LFS(0, R(31) + 276);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    { uint32_t ea_ = R(3) + 2536; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80879CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 184);
    R(3) = R(30) + 2536;
    LFS(0, R(31) + 168);
    R(4) = sp + 8;
    STFS(sp + 8, 1);
    R(5) = 0;
    R(6) = 3;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(30) + 2536);
    R(12) = gm_u32(R(12) + 116);
    ctx->ctr = R(12);
    { ctx->lr = 0x80879D24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 2536);
    R(5) = R(31) + 24;
    R(3) = R(30) + 2536;
    R(4) = 3;
    R(12) = gm_u32(R(12) + 44);
    LFS(1, R(5) + 124);
    ctx->ctr = R(12);
    { ctx->lr = 0x80879D44u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80879D60: not read further (by use): calls oiw_79c20; fields + 1773, + 1937, + 1938 */
static void oiw_79d60(GM_CTX) {
    R(0) = gm_u8(R(3) + 1937);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 1773);
        R(5) = 0;
        if (CMPS(R(0), 0) != 0) {
            R(5) = 128;
        }
        R(4) = gm_u8(R(3) + 1938);
        R(0) = R(5) + 3;
        if (CMPS(R(4), R(0)) > 0) {
            R(0) = R(4) - 3;
            gm_set_u8(R(3) + 1938, (uint8_t)R(0));
            return;
        }
        gm_set_u8(R(3) + 1938, (uint8_t)R(5));
        return;
    }
    R(4) = 1;
    hle_fn_2_10C470(ctx, base); return;
}

/* 0x80879DAC: (empty; no StateID or vtable here refers to it) (by use) */
static void oiw_noop_79dac(GM_CTX) {
    return;
}

/* 0x80879DB0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_80170980 */
static void oiw_79db0(GM_CTX) {
    I2_FN(0x80879DB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 32;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80879DD4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(0, sp + 32);
    R(3) = sp + 20;
    LFS(1, sp + 48);
    LFS(2, sp + 64);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    BL(0x80879E00u, hle_fn_80170980);
    LFS(0, sp + 20);
    R(3) = OIW_RO_9FA8;
    LFS(1, R(3) + 128);
    FS(0, F(0) * F(1));
    STFS(R(31) + 356, 0);
}

/* 0x80879E30: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 1348 (by use) */
static void oiw_setAnim_9e30(GM_CTX) {
    I2_FN(0x80879E30u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80970000u);
    R(4) = R(30) + 11584;
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x80879E5Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80879E74u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1348;
    LFS(1, F_0_9F90);
    R(4) = R(29) + 1412;
    BL(0x80879E88u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80940000u);
    R(3) = R(29) + 1412;
    LFS(1, F_1_A038);
    BL(0x80879E98u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 11584;
    BL(0x80879EA4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1468, R(3));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(7) = 0;
    BL(0x80879EC4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80879EDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) - 24520);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x80879EECu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80879F10: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 1348 (by use) */
static void oiw_setAnim_9f10(GM_CTX) {
    I2_FN(0x80879F10u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80970000u);
    R(4) = R(31) + 11584;
    NV_R(30, OIW_RO_9F90);
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x80879F44u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80879F5Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 0);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1412;
    BL(0x80879F6Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = R(30) + 24;
    R(3) = R(29) + 1412;
    LFS(1, R(4) + 84);
    BL(0x80879F7Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 11584;
    BL(0x80879F88u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1468, R(3));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(7) = 0;
    BL(0x80879FA8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80879FC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 0);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x80879FD0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(30) + 168);
    R(3) = R(29) + 1472;
    BL(0x80879FDCu, hle_setCurrentFrame__Q23m3d6banm_cFf);
}

/* 0x8087A000: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 1348 (by use) */
static void oiw_setAnim_a000(GM_CTX) {
    I2_FN(0x8087A000u);
    gptr sp = gm_frame_sp;
    NV_R(30, OIW_DATA_2D40);
    NV_R(29, R(3));
    R(4) = R(30);
    R(3) = R(3) + 1344;
    BL(0x8087A030u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x8087A048u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(29) + 1348;
    LFS(1, F_0_9F90);
    R(4) = R(29) + 1412;
    BL(0x8087A05Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 24688);
    R(3) = R(29) + 1412;
    BL(0x8087A068u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = R(30);
    R(3) = R(29) + 1344;
    BL(0x8087A074u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1468, R(3));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(7) = 1;
    BL(0x8087A094u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087A0ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) - 24688);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x8087A0BCu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1472;
    LFS(1, F_1_A038);
    BL(0x8087A0CCu, hle_setCurrentFrame__Q23m3d6banm_cFf);
}

/* 0x8087A0F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 1348 (by use) */
static void oiw_setAnim_a0f0(GM_CTX) {
    I2_FN(0x8087A0F0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80970000u);
    R(4) = R(29) + 11584;
    NV_R(28, R(3));
    R(3) = R(3) + 1344;
    BL(0x8087A120u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x8087A138u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80940000u);
    R(3) = R(28) + 1348;
    LFS(1, F_0_9F90);
    R(4) = R(28) + 1412;
    BL(0x8087A14Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80940000u);
    R(3) = R(28) + 1412;
    LFS(1, F_1_A038);
    BL(0x8087A15Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1344;
    R(4) = R(29) + 11584;
    BL(0x8087A168u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1468, R(3));
    R(4) = R(28) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1472;
    R(7) = 0;
    BL(0x8087A188u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087A1A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) - 24688);
    R(3) = R(28) + 1472;
    R(4) = 0;
    BL(0x8087A1B0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) - 24520);
    R(3) = R(28) + 1472;
    BL(0x8087A1BCu, hle_setCurrentFrame__Q23m3d6banm_cFf);
}

/* 0x8087A1E0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 1348 (by use) */
static void oiw_setAnim_a1e0(GM_CTX) {
    I2_FN(0x8087A1E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80970000u);
    R(4) = R(30) + 11584;
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x8087A20Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x8087A224u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(29) + 1348;
    LFS(1, F_0_9F90);
    R(4) = R(29) + 1412;
    BL(0x8087A238u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 24688);
    R(3) = R(29) + 1412;
    BL(0x8087A244u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 11584;
    BL(0x8087A250u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1468, R(3));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(7) = 0;
    BL(0x8087A270u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087A288u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) - 24688);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x8087A298u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1472;
    LFS(1, F_1_A038);
    BL(0x8087A2A8u, hle_setCurrentFrame__Q23m3d6banm_cFf);
}

/* 0x8087A2D0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 1348 (by use) */
static void oiw_setAnim_a2d0(GM_CTX) {
    I2_FN(0x8087A2D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80970000u);
    R(4) = R(31) + 11584;
    NV_R(30, OIW_RO_9F90);
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x8087A304u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x8087A31Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 0);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1412;
    BL(0x8087A32Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = R(30) + 24;
    R(3) = R(29) + 1412;
    LFS(1, R(4) + 68);
    BL(0x8087A33Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 11584;
    BL(0x8087A348u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1468, R(3));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(7) = 0;
    BL(0x8087A368u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087A380u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 0);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x8087A390u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(30) + 168);
    R(3) = R(29) + 1472;
    BL(0x8087A39Cu, hle_setCurrentFrame__Q23m3d6banm_cFf);
}

/* 0x8087A3C0: not read further (by use): no calls; fields + 1756, + 1760, + 1776, + 1780 */
static void oiw_7a3c0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1760);
    if (CMPU(R(0), 0x2u) <= 0) {
        LFS(0, R(3) + 1776);
        STFS(R(3) + 1928, 0);
    } else {
        LFS(0, R(3) + 1780);
        STFS(R(3) + 1928, 0);
    }
    R(0) = gm_u32(R(3) + 1756);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(3) + 1760);
        if (CMPS(R(4), 1) == 0) {
            LFS(0, R(3) + 1776);
            STFS(R(3) + 1932, 0);
            return;
        }
        if (CMPS(R(4), 2) == 0) {
            LFS(0, R(3) + 1776);
            STFS(R(3) + 1932, 0);
            return;
        }
    }
    if (CMPS(R(0), 1) != 0) {
        LFS(0, R(3) + 1780);
        STFS(R(3) + 1932, 0);
        return;
    }
    R(0) = gm_u32(R(3) + 1760);
    if (CMPU(R(0), 0x1u) > 0) {
        LFS(0, R(3) + 1780);
        STFS(R(3) + 1932, 0);
        return;
    }
    LFS(0, R(3) + 1776);
    STFS(R(3) + 1932, 0);
}

/* 0x8087A430: daObjIggyWanwan_c::initializeState_DemoWait (its StateID's, sinit) */
static void oiw_initializeState_DemoWait(GM_CTX) {
    I2_FN(0x8087A430u);
    gptr sp = gm_frame_sp;
    R(4) = OIW_DATA_2D40;
    NV_R(31, OIW_RO_9F90);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x8087A460u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x8087A478u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 0);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x8087A488u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 168);
    R(3) = R(30) + 1412;
    BL(0x8087A494u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30) + 1344;
    R(4) = OIW_DATA_2D48;
    BL(0x8087A4A4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1516, R(3));
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1520;
    R(7) = 0;
    BL(0x8087A4C4u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1520;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087A4DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 168);
    R(3) = R(30) + 1520;
    R(4) = 0;
    BL(0x8087A4ECu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(31) + 24;
    LFS(1, R(31) + 0);
    LFS(0, R(3) + 80);
    R(0) = 0;
    STFS(R(30) + AC_SPEED_X, 1);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + AC_ACCEL_F, 1);
    STFS(R(30) + AC_ACCEL_Y, 0);
    gm_set_u32(R(30) + 1576, R(0));
}

/* 0x8087A530: daObjIggyWanwan_c::finalizeState_DemoWait (its StateID's, sinit) */
static void oiw_finalizeState_DemoWait(GM_CTX) {
    return;
}

/* 0x8087A540: daObjIggyWanwan_c::executeState_DemoWait (its StateID's, sinit) */
static void oiw_executeState_DemoWait(GM_CTX) {
    I2_FN(0x8087A540u);
    NV_R(31, OIW_RO_9F90);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8087A574u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1472);
    R(3) = R(30) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087A588u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1520);
    R(3) = R(30) + 1520;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087A59Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8087A5A4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8087A5ACu, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + 1576);
    R(4) = R(31) + 16;
    R(3) = R(30) + AC_ANGLE_Z;
    R(5) = 512;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x8087A5C8u, hle_SmoothRotation__FPsss);
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(30);
        BL(0x8087A5E0u, hle_fn_2_10C220);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + 1576);
            LFS(0, R(31) + 228);
            R(0) = R(0) ^ 0x1u;
            gm_set_u32(R(30) + 1576, R(0));
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
}

/* 0x8087A620: daObjIggyWanwan_c::initializeState_Wait (its StateID's, sinit) */
static void oiw_initializeState_Wait(GM_CTX) {
    I2_FN(0x8087A620u);
    NV_R(31, R(3));
    BL(0x8087A638u, hle_fn_2_10C680);
    R(4) = 0x80940000u;
    R(3) = OIW_RO_9FA8;
    LFS(1, F_0_9F90);
    LFS(0, R(3) + 80);
    R(0) = 0;
    STFS(R(31) + AC_SPEED_X, 1);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(31) + AC_SPEED_Y, 1);
    STFS(R(31) + AC_SPEED_Z, 1);
    STFS(R(31) + AC_ACCEL_F, 1);
    STFS(R(31) + AC_ACCEL_Y, 0);
    gm_set_u32(R(31) + 1576, R(0));
}

/* 0x8087A680: daObjIggyWanwan_c::finalizeState_Wait (its StateID's, sinit) */
static void oiw_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8087A690: daObjIggyWanwan_c::executeState_Wait (its StateID's, sinit) */
static void oiw_executeState_Wait(GM_CTX) {
    I2_FN(0x8087A690u);
    NV_R(31, OIW_RO_9F90);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8087A6C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1472);
    R(3) = R(30) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087A6D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8087A6E0u, hle_fn_2_10C2F0);
    R(3) = R(30);
    BL(0x8087A6E8u, hle_fn_2_10C3D0);
    R(3) = R(30);
    BL(0x8087A6F0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8087A6F8u, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + 1576);
    R(4) = R(31) + 16;
    R(3) = R(30) + AC_ANGLE_Z;
    R(5) = 512;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x8087A714u, hle_SmoothRotation__FPsss);
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(30);
        BL(0x8087A72Cu, hle_fn_2_10C220);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + 1576);
            LFS(0, R(31) + 228);
            R(0) = R(0) ^ 0x1u;
            gm_set_u32(R(30) + 1576, R(0));
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
}

/* 0x8087A760: daObjIggyWanwan_c::initializeState_AttackReady (its StateID's, sinit) */
static void oiw_initializeState_AttackReady(GM_CTX) {
    I2_FN(0x8087A760u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8087A778u, hle_fn_2_10C760);
    R(0) = gm_u8(R(31) + 1773);
    if (CMPS(R(0), 0) != 0) {
        R(3) = OIW_RO_9FA8;
        LFS(1, R(3) + 32);
        LFS(2, R(3) + 12);
        LFS(0, R(3) + 80);
        FS(1, F(1) / F(2));
        FU(1) = fctiw_bits(F(1), 1);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        FS(0, F(0) * F(2));
        R(0) = gm_u32(sp + 12);
        st16(base, (R(31) + 1940), R(0));
        STFS(R(31) + AC_ACCEL_Y, 0);
    } else {
        R(3) = OIW_RO_9FA8;
        LFS(1, R(3) + 32);
        LFS(0, R(3) + 80);
        FU(1) = fctiw_bits(F(1), 1);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(0) = gm_u32(sp + 12);
        st16(base, (R(31) + 1940), R(0));
        STFS(R(31) + AC_ACCEL_Y, 0);
    }
    R(3) = R(31);
    BL(0x8087A7ECu, hle_fn_2_10CC10);
    R(4) = gm_u8(R(31) + 1937);
    R(3) = 0x80940000u;
    LFS(0, F_0_9F90);
    R(0) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    STFS(R(31) + AC_ACCEL_F, 0);
    gm_set_u32(R(31) + 1576, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        R(3) = OIW_RO_9FA8;
        gm_set_u8(R(31) + 1937, (uint8_t)R(0));
        LFS(1, R(3) + 100);
        LFS(0, R(3) + 32);
        LFS(2, R(3) + 80);
        FS(0, F(0) / F(1));
        FU(0) = fctiw_bits(F(0), 1);
        FU(2) = FU(2) ^ 0x8000000000000000ull;
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        FS(0, F(2) * F(1));
        R(0) = gm_u32(sp + 12);
        st16(base, (R(31) + 1940), R(0));
        STFS(R(31) + AC_ACCEL_Y, 0);
    }
}

/* 0x8087A870: daObjIggyWanwan_c::finalizeState_AttackReady (its StateID's, sinit) */
static void oiw_finalizeState_AttackReady(GM_CTX) {
    return;
}

/* 0x8087A880: daObjIggyWanwan_c::executeState_AttackReady (its StateID's, sinit) */
static void oiw_executeState_AttackReady(GM_CTX) {
    I2_FN(0x8087A880u);
    gptr sp = gm_frame_sp;
    NV_R(31, OIW_RO_9F90);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8087A8BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1472);
    R(3) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087A8D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x8087A8D8u, hle_fn_2_10C2F0);
    R(3) = R(29);
    BL(0x8087A8E0u, hle_fn_2_10C3D0);
    R(3) = R(29);
    BL(0x8087A8E8u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x8087A8F0u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x8087A8F8u, hle_fn_2_10C5B0);
    R(0) = gm_u32(R(29) + 1576);
    R(4) = R(31) + 16;
    R(3) = R(29) + AC_ANGLE_Z;
    R(5) = 512;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x8087A914u, hle_SmoothRotation__FPsss);
    LFS(1, R(29) + AC_SPEED_Y);
    LFS(0, R(31) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(29);
        BL(0x8087A92Cu, hle_fn_2_10C220);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(29) + 1576);
            LFS(0, R(31) + 228);
            R(0) = R(0) ^ 0x1u;
            gm_set_u32(R(29) + 1576, R(0));
            STFS(R(29) + AC_SPEED_Y, 0);
        }
    }
    R(0) = gm_u8(R(29) + 1773);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1024;
        R(0) = 0x43300000u;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(3));
        R(3) = R(31) + 24;
        { uint32_t ea_ = (R(31) + 304); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(3) + 12);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        NV_R(30, gm_u32(sp + 20));
    } else {
        NV_R(30, 1024);
    }
    R(0) = gm_u8(R(29) + 1937);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1024;
        R(0) = 0x43300000u;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(3));
        R(3) = R(31) + 24;
        { uint32_t ea_ = (R(31) + 304); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 24, R(0));
        LFS(0, R(3) + 100);
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        NV_R(30, gm_u32(sp + 36));
    }
    R(0) = gm_u32(R(29) + 1760);
    R(3) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_41 = 0;
    int skip_42 = 0;
    int skip_43 = 0;
    int skip_44 = 0;
    int skip_45 = 0;
    int skip_46 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_41 = 1;
        }
        if (!skip_41) {
            if (CMPS(R(0), 2) == 0) {
                skip_42 = 1;
            }
            if (!skip_42) {
                if (CMPS(R(0), 3) == 0) {
                    skip_43 = 1;
                }
                if (!skip_43) {
                    if (CMPS(R(0), 4) == 0) {
                        skip_44 = 1;
                    }
                    if (!skip_44) {
                        if (CMPS(R(0), 5) == 0) {
                            skip_45 = 1;
                        }
                        if (!skip_45) {
                            skip_46 = 1;
                        }
                    }
                }
            }
        }
    }
    if (!skip_46) {
        if (!skip_45) {
            if (!skip_44) {
                if (!skip_43) {
                    if (!skip_42) {
                        if (!skip_41) {
                            R(0) = gm_u32(R(29) + 1756);
                            if (CMPS(R(0), 0) == 0) {
                                R(3) = R(29) + AC_ANGLE_X;
                                R(5) = (int16_t)R(30);
                                R(4) = 0;
                                BL(0x8087AA30u, hle_SmoothRotation__FPsss);
                                R(0) = gm_u32(R(29) + 1756);
                                NV_R(28, R(3));
                                R(4) = R(31) + 8;
                                R(3) = R(29) + AC_ANGLE_Y;
                                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                                R(5) = (int16_t)R(30);
                                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                                BL(0x8087AA50u, hle_SmoothRotation__FPsss);
                                R(3) = R(28) & R(3);
                                skip_46 = 1;
                            }
                            if (!skip_46) {
                                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                                R(3) = R(31) + 12;
                                R(4) = (int16_t)ld16(base, (R(3) + R(0)));
                                R(3) = R(29) + AC_ANGLE_X;
                                R(5) = (int16_t)R(30);
                                BL(0x8087AA70u, hle_SmoothRotation__FPsss);
                                R(0) = gm_u32(R(29) + 1756);
                                NV_R(28, R(3));
                                R(4) = R(31) + 8;
                                R(3) = R(29) + AC_ANGLE_Y;
                                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                                R(5) = (int16_t)R(30);
                                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                                BL(0x8087AA90u, hle_SmoothRotation__FPsss);
                                R(3) = R(28) & R(3);
                                skip_46 = 1;
                            }
                        }
                        if (!skip_46) {
                            R(3) = 1;
                            skip_46 = 1;
                        }
                    }
                    if (!skip_46) {
                        R(0) = gm_u32(R(29) + 1756);
                        if (CMPS(R(0), 0) == 0) {
                            { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                            R(4) = R(31) + 12;
                            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                            R(3) = R(29) + AC_ANGLE_X;
                            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                            R(5) = (int16_t)R(30);
                            BL(0x8087AAC8u, hle_SmoothRotation__FPsss);
                            R(0) = gm_u32(R(29) + 1756);
                            NV_R(28, R(3));
                            R(4) = R(31) + 8;
                            R(3) = R(29) + AC_ANGLE_Y;
                            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                            R(5) = (int16_t)R(30);
                            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                            BL(0x8087AAE8u, hle_SmoothRotation__FPsss);
                            R(3) = R(28) & R(3);
                            skip_46 = 1;
                        }
                        if (!skip_46) {
                            R(3) = R(29) + AC_ANGLE_X;
                            R(5) = (int16_t)R(30);
                            R(4) = 0;
                            BL(0x8087AB00u, hle_SmoothRotation__FPsss);
                            R(5) = gm_u32(R(29) + 1756);
                            NV_R(28, R(3));
                            R(4) = R(31) + 8;
                            R(0) = (uint32_t)-(int32_t)R(30);
                            R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
                            R(3) = R(29) + AC_ANGLE_Y;
                            R(4) = (int16_t)ld16(base, (R(4) + R(5)));
                            R(5) = (int16_t)R(0);
                            BL(0x8087AB24u, hle_fn_8015F560);
                            R(3) = R(28) & R(3);
                            skip_46 = 1;
                        }
                    }
                }
                if (!skip_46) {
                    R(0) = gm_u32(R(29) + 1756);
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = R(29) + AC_ANGLE_X;
                        R(5) = (int16_t)R(30);
                        R(4) = 0;
                        BL(0x8087AB48u, hle_SmoothRotation__FPsss);
                        R(5) = gm_u32(R(29) + 1756);
                        NV_R(28, R(3));
                        R(4) = R(31) + 8;
                        R(0) = (uint32_t)-(int32_t)R(30);
                        { uint32_t a_ = R(5); R(5) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                        R(3) = R(29) + AC_ANGLE_Y;
                        R(6) = rotl32(R(5), 1) & 0xFFFFFFFEu;
                        R(4) = (int16_t)ld16(base, (R(4) + R(6)));
                        R(5) = (int16_t)R(0);
                        BL(0x8087AB70u, hle_fn_8015F560);
                        R(3) = R(28) & R(3);
                        skip_46 = 1;
                    }
                    if (!skip_46) {
                        { uint32_t a_ = R(0); R(3) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                        R(0) = (uint32_t)-(int32_t)R(30);
                        R(4) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                        R(3) = R(31) + 12;
                        R(5) = (int16_t)R(0);
                        R(4) = (int16_t)ld16(base, (R(3) + R(4)));
                        R(3) = R(29) + AC_ANGLE_X;
                        BL(0x8087AB98u, hle_fn_8015F560);
                        R(0) = gm_u32(R(29) + 1756);
                        NV_R(28, R(3));
                        R(4) = R(31) + 8;
                        R(3) = R(29) + AC_ANGLE_Y;
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(5) = (int16_t)R(30);
                        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                        BL(0x8087ABB8u, hle_SmoothRotation__FPsss);
                        R(3) = R(28) & R(3);
                        skip_46 = 1;
                    }
                }
            }
            if (!skip_46) {
                R(3) = 1;
                skip_46 = 1;
            }
        }
        if (!skip_46) {
            R(0) = gm_u32(R(29) + 1756);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = R(31) + 12;
                R(4) = (int16_t)ld16(base, (R(3) + R(0)));
                R(3) = R(29) + AC_ANGLE_X;
                R(5) = (int16_t)R(30);
                BL(0x8087ABECu, hle_SmoothRotation__FPsss);
                R(0) = gm_u32(R(29) + 1756);
                NV_R(28, R(3));
                R(4) = R(31) + 8;
                R(3) = R(29) + AC_ANGLE_Y;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(5) = (int16_t)R(30);
                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                BL(0x8087AC0Cu, hle_SmoothRotation__FPsss);
                R(3) = R(28) & R(3);
                skip_46 = 1;
            }
            if (!skip_46) {
                R(3) = R(29) + AC_ANGLE_X;
                R(5) = (int16_t)R(30);
                R(4) = 0;
                BL(0x8087AC24u, hle_SmoothRotation__FPsss);
                R(0) = gm_u32(R(29) + 1756);
                NV_R(28, R(3));
                R(4) = R(31) + 8;
                R(3) = R(29) + AC_ANGLE_Y;
                { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                R(5) = (int16_t)R(30);
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                BL(0x8087AC48u, hle_SmoothRotation__FPsss);
                R(3) = R(28) & R(3);
            }
        }
    }
    R(0) = gm_u8(R(29) + 1772);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OIW_SID_CHANGEDIRECTION;
        ctx->ctr = R(12);
        { ctx->lr = 0x8087AC74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = ld16(base, (R(29) + 1940));
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(29) + 1756);
            if (CMPS(R(0), 0) == 0) {
                R(4) = gm_u32(R(29) + 1760);
                R(3) = 0x2AAB0000u;
                R(0) = R(3) - 21845;
                R(4) = R(4) + 1;
                R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(4)) >> 32);
                R(0) = rotl32(R(3), 1) & 0x1u;
                R(0) = R(3) + R(0);
                R(0) = ((int32_t)R(0) * 6);
                R(0) = R(4) - R(0);
                gm_set_u32(R(29) + 1760, R(0));
            } else {
                R(4) = gm_u32(R(29) + 1760);
                R(3) = 0x2AAB0000u;
                R(0) = R(3) - 21845;
                R(4) = R(4) + 5;
                R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(4)) >> 32);
                R(0) = rotl32(R(3), 1) & 0x1u;
                R(0) = R(3) + R(0);
                R(0) = ((int32_t)R(0) * 6);
                R(0) = R(4) - R(0);
                gm_set_u32(R(29) + 1760, R(0));
            }
            R(0) = 512;
            st16(base, (R(29) + AC_ANGLE_Z), R(0));
            R(3) = R(29);
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = OIW_SID_ATTACK;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x8087AD10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8087AD30: daObjIggyWanwan_c::initializeState_Attack (its StateID's, sinit) */
static void oiw_initializeState_Attack(GM_CTX) {
    I2_FN(0x8087AD30u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x8087AD4Cu, hle_fn_2_10C850);
    R(0) = gm_u8(R(30) + 1937);
    R(5) = 0;
    R(4) = 0x80940000u;
    R(3) = 8;
    LFS(0, F_0_9F90);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(30) + 1576, R(5));
    STFS(R(30) + AC_ACCEL_Y, 0);
    STFS(R(30) + AC_ACCEL_F, 0);
    STFS(R(30) + 1764, 0);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    STFS(R(30) + AC_SPEED_MAX_X, 0);
    gm_set_u8(R(30) + 1936, (uint8_t)R(5));
    st16(base, (R(30) + 1940), R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 1773);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(4) = R(30) + AC_POS_X;
            BL(0x8087ADB0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 1378;
            R(6) = 0;
            BL(0x8087ADC4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            return;
        }
    }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x8087ADDCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1379;
    R(6) = 0;
    BL(0x8087ADF0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x8087AE10: daObjIggyWanwan_c::finalizeState_Attack (its StateID's, sinit) */
static void oiw_finalizeState_Attack(GM_CTX) {
    return;
}

/* 0x8087AE20: daObjIggyWanwan_c::executeState_Attack (its StateID's, sinit) */
static void oiw_executeState_Attack(GM_CTX) {
    I2_FN(0x8087AE20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8087AE48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087AE5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8087AE64u, hle_fn_2_10C5B0);
    R(0) = ld16(base, (R(31) + 1940));
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 1936, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 1773);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(31) + 1764);
        R(3) = OIW_RO_9FA8;
        LFS(2, R(3) + 20);
        LFS(1, R(3) + 12);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(31) + 1764, 0);
    } else {
        LFS(1, R(31) + 1764);
        R(3) = OIW_RO_9FA8;
        LFS(0, R(3) + 20);
        FS(0, F(1) + F(0));
        STFS(R(31) + 1764, 0);
    }
    LFS(0, R(31) + 1764);
    R(3) = OIW_RO_9FA8;
    LFS(1, R(3) + 16);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 1)) {
        FU(0) = FU(1);
    }
    R(4) = gm_u32(R(31) + 1756);
    R(3) = R(31) + AC_SPEED_X;
    R(0) = gm_u32(R(31) + 1760);
    R(4) = ((int32_t)R(4) * 72);
    STFS(R(31) + 1764, 0);
    LFS(4, R(31) + AC_POS_Z);
    LFS(2, R(31) + AC_POS_Y);
    R(0) = ((int32_t)R(0) * 12);
    LFS(0, R(31) + AC_POS_X);
    R(4) = R(31) + R(4);
    R(4) = R(4) + R(0);
    LFS(5, R(4) + 1792);
    LFS(3, R(4) + 1788);
    LFS(1, R(4) + 1784);
    FS(4, F(5) - F(4));
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(sp + 40, 4);
    STFS(sp + 32, 0);
    STFS(sp + 36, 2);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 2);
    STFS(R(31) + AC_SPEED_Z, 4);
    BL(0x8087AF3Cu, hle_fn_80170980);
    LFS(3, R(31) + 1764);
    R(3) = sp + 8;
    LFS(2, R(31) + AC_SPEED_Z);
    LFS(1, R(31) + AC_SPEED_Y);
    FS(6, F(2) * F(3));
    R(4) = gm_u32(R(31) + 1756);
    FS(7, F(1) * F(3));
    LFS(0, R(31) + AC_SPEED_X);
    LFS(1, R(31) + AC_POS_Y);
    R(4) = ((int32_t)R(4) * 72);
    FS(3, F(0) * F(3));
    LFS(2, R(31) + AC_POS_X);
    R(0) = gm_u32(R(31) + 1760);
    FS(4, F(1) + F(7));
    LFS(0, R(31) + AC_POS_Z);
    R(4) = R(31) + R(4);
    FS(5, F(2) + F(3));
    STFS(sp + 20, 3);
    FS(3, F(0) + F(6));
    R(0) = ((int32_t)R(0) * 12);
    STFS(R(31) + AC_POS_X, 5);
    STFS(R(31) + AC_POS_Y, 4);
    R(4) = R(4) + R(0);
    STFS(R(31) + AC_POS_Z, 3);
    LFS(2, R(4) + 1792);
    LFS(1, R(4) + 1788);
    LFS(0, R(4) + 1784);
    FS(2, F(2) - F(3));
    FS(1, F(1) - F(4));
    STFS(sp + 24, 7);
    FS(0, F(0) - F(5));
    STFS(sp + 28, 6);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    BL(0x8087AFCCu, PSVECMag_801C14C0);
    R(3) = OIW_RO_9FA8;
    LFS(0, R(3) + 16);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(5) = gm_u32(R(31) + 1756);
        R(0) = gm_u32(R(31) + 1760);
        R(3) = R(31);
        R(5) = ((int32_t)R(5) * 72);
        R(4) = OIW_SID_ATTACKEND;
        R(0) = ((int32_t)R(0) * 12);
        R(5) = R(31) + R(5);
        R(5) = R(5) + R(0);
        LFS(0, R(5) + 1784);
        STFS(R(31) + AC_POS_X, 0);
        LFS(0, R(5) + 1788);
        STFS(R(31) + AC_POS_Y, 0);
        LFS(0, R(5) + 1792);
        STFS(R(31) + AC_POS_Z, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087B02Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + 1768);
    R(3) = OIW_RO_9FA8;
    LFS(0, R(3) + 56);
    LFS(2, R(3) + 52);
    FS(0, F(1) + F(0));
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 1)) {
        FU(0) = FU(2);
    }
    STFS(R(31) + 1768, 0);
}

/* 0x8087B070: daObjIggyWanwan_c::initializeState_AttackEnd (its StateID's, sinit) */
static void oiw_initializeState_AttackEnd(GM_CTX) {
    I2_FN(0x8087B070u);
    NV_R(31, R(3));
    BL(0x8087B088u, hle_fn_2_10CA30);
    R(4) = 0x80940000u;
    R(3) = R(31);
    LFS(0, F_0_9F90);
    STFS(R(31) + 1764, 0);
    BL(0x8087B09Cu, hle_fn_2_10CC10);
    R(3) = 0;
    R(0) = 1;
    st16(base, (R(31) + 1940), R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x8087B0C0: daObjIggyWanwan_c::finalizeState_AttackEnd (its StateID's, sinit) */
static void oiw_finalizeState_AttackEnd(GM_CTX) {
    return;
}

/* 0x8087B0D0: daObjIggyWanwan_c::executeState_AttackEnd (its StateID's, sinit) */
static void oiw_executeState_AttackEnd(GM_CTX) {
    I2_FN(0x8087B0D0u);
    NV_R(31, OIW_RO_9F90);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8087B104u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1472);
    R(3) = R(30) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087B118u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8087B120u, hle_fn_2_10C2F0);
    R(3) = R(30);
    BL(0x8087B128u, hle_fn_2_10C3D0);
    R(3) = R(30);
    BL(0x8087B130u, hle_fn_2_10C5B0);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(30) + 1940));
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            LFS(2, R(30) + 1592);
            LFS(1, R(30) + AC_POS_X);
            LFS(0, R(31) + 0);
            FS(1, F(2) - F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(2, R(31) + 168);
            } else {
                LFS(2, R(31) + 312);
            }
            R(3) = R(31) + 24;
            R(0) = 3;
            LFS(1, R(3) + 88);
            LFS(0, R(3) + 96);
            FS(2, F(1) * F(2));
            LFS(1, R(3) + 92);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(30) + AC_SPEED_Y, 1);
            STFS(R(30) + AC_SPEED_X, 2);
            STFS(R(30) + AC_ACCEL_Y, 0);
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(30);
            BL(0x8087B1E0u, hle_HandleYSpeed);
            R(3) = R(30);
            BL(0x8087B1E8u, hle_doSpriteMovement);
            R(3) = R(30);
            BL(0x8087B1F0u, hle_fn_2_10C220);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(30) + 1772);
                if (CMPS(R(0), 0) != 0) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = OIW_SID_CHANGEDIRECTION;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8087B220u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = OIW_SID_ATTACKREADY;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8087B240u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(0) = ld16(base, (R(30) + 1940));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(3) = R(30);
    BL(0x8087B164u, hle_fn_2_10CB20);
    R(3) = 0;
    R(0) = 2;
    st16(base, (R(30) + 1940), R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x8087B260: daObjIggyWanwan_c::initializeState_ChangeDirection (its StateID's, sinit) */
static void oiw_initializeState_ChangeDirection(GM_CTX) {
    I2_FN(0x8087B260u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8087B278u, hle_fn_2_10C940);
    R(3) = 0x80940000u;
    R(4) = OIW_RO_9FA8;
    LFS(2, F_0_9F90);
    LFS(0, R(4) + 44);
    R(3) = 0;
    LFS(1, R(4) + 80);
    R(0) = 3;
    FU(3) = fctiw_bits(F(0), 1);
    LFS(0, R(4) + 100);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    STFS(R(31) + AC_SPEED_X, 2);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(3)); }
    FS(0, F(1) * F(0));
    R(4) = gm_u32(sp + 12);
    st16(base, (R(31) + 1940), R(4));
    STFS(R(31) + AC_SPEED_Y, 2);
    STFS(R(31) + AC_SPEED_Z, 2);
    STFS(R(31) + AC_ACCEL_F, 2);
    STFS(R(31) + AC_ACCEL_Y, 0);
    gm_set_u32(R(31) + 1576, R(3));
    gm_set_u8(R(31) + 1937, (uint8_t)R(0));
}

/* 0x8087B2F0: daObjIggyWanwan_c::finalizeState_ChangeDirection (its StateID's, sinit) */
static void oiw_finalizeState_ChangeDirection(GM_CTX) {
    return;
}

/* 0x8087B300: daObjIggyWanwan_c::executeState_ChangeDirection (its StateID's, sinit) */
static void oiw_executeState_ChangeDirection(GM_CTX) {
    I2_FN(0x8087B300u);
    NV_R(31, OIW_RO_9F90);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8087B334u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1472);
    R(3) = R(30) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087B348u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8087B350u, hle_fn_2_10C2F0);
    R(3) = R(30);
    BL(0x8087B358u, hle_fn_2_10C3D0);
    R(3) = R(30);
    BL(0x8087B360u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8087B368u, hle_doSpriteMovement);
    R(3) = gm_u8(R(30) + 1938);
    if (CMPS(R(3), 253) < 0) {
        R(0) = R(3) + 2;
        gm_set_u8(R(30) + 1938, (uint8_t)R(0));
        R(3) = R(30);
        R(4) = 0;
        BL(0x8087B388u, hle_fn_2_10C470);
    } else {
        R(0) = 255;
        gm_set_u8(R(30) + 1938, (uint8_t)R(0));
        R(3) = R(30);
        R(4) = 1;
        BL(0x8087B3A0u, hle_fn_2_10C470);
    }
    R(0) = gm_u32(R(30) + 1576);
    R(4) = R(31) + 16;
    R(3) = R(30) + AC_ANGLE_Z;
    R(5) = 512;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x8087B3BCu, hle_SmoothRotation__FPsss);
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(30);
        BL(0x8087B3D4u, hle_fn_2_10C220);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + 1576);
            LFS(0, R(31) + 228);
            R(0) = R(0) ^ 0x1u;
            gm_set_u32(R(30) + 1576, R(0));
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(0) = gm_u32(R(30) + 1760);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_47 = 0;
    int skip_48 = 0;
    int skip_49 = 0;
    int skip_50 = 0;
    int skip_51 = 0;
    int skip_52 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_47 = 1;
        }
        if (!skip_47) {
            if (CMPS(R(0), 2) == 0) {
                skip_48 = 1;
            }
            if (!skip_48) {
                if (CMPS(R(0), 3) == 0) {
                    skip_49 = 1;
                }
                if (!skip_49) {
                    if (CMPS(R(0), 4) == 0) {
                        skip_50 = 1;
                    }
                    if (!skip_50) {
                        if (CMPS(R(0), 5) == 0) {
                            skip_51 = 1;
                        }
                        if (!skip_51) {
                            skip_52 = 1;
                        }
                    }
                }
            }
        }
    }
    if (!skip_52) {
        if (!skip_51) {
            if (!skip_50) {
                if (!skip_49) {
                    if (!skip_48) {
                        if (!skip_47) {
                            R(0) = gm_u32(R(30) + 1756);
                            if (CMPS(R(0), 0) == 0) {
                                { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                                R(4) = R(31) + 12;
                                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                                R(3) = R(30) + AC_ANGLE_X;
                                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                                R(5) = 200;
                                BL(0x8087B450u, hle_fn_8015F560);
                                R(0) = gm_u32(R(30) + 1756);
                                R(4) = R(31) + 8;
                                R(3) = R(30) + AC_ANGLE_Y;
                                R(5) = -200;
                                { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                                BL(0x8087B470u, hle_fn_8015F560);
                                skip_52 = 1;
                            }
                            if (!skip_52) {
                                R(3) = R(30) + AC_ANGLE_X;
                                R(4) = 0;
                                R(5) = 200;
                                BL(0x8087B484u, hle_SmoothRotation__FPsss);
                                R(0) = gm_u32(R(30) + 1756);
                                R(4) = R(31) + 8;
                                R(3) = R(30) + AC_ANGLE_Y;
                                R(5) = 200;
                                { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                                BL(0x8087B4A4u, hle_SmoothRotation__FPsss);
                                skip_52 = 1;
                            }
                        }
                        if (!skip_52) {
                            R(0) = gm_u32(R(30) + 1756);
                            if (CMPS(R(0), 0) == 0) {
                                R(3) = R(30) + AC_ANGLE_X;
                                R(4) = 0;
                                R(5) = 200;
                                BL(0x8087B4C4u, hle_SmoothRotation__FPsss);
                                R(0) = gm_u32(R(30) + 1756);
                                R(4) = R(31) + 8;
                                R(3) = R(30) + AC_ANGLE_Y;
                                R(5) = -200;
                                { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                                BL(0x8087B4E4u, hle_fn_8015F560);
                                skip_52 = 1;
                            }
                            if (!skip_52) {
                                R(3) = R(30) + AC_ANGLE_X;
                                R(4) = 0;
                                R(5) = 200;
                                BL(0x8087B4F8u, hle_SmoothRotation__FPsss);
                                R(0) = gm_u32(R(30) + 1756);
                                R(4) = R(31) + 8;
                                R(3) = R(30) + AC_ANGLE_Y;
                                R(5) = 200;
                                { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                                BL(0x8087B518u, hle_SmoothRotation__FPsss);
                                skip_52 = 1;
                            }
                        }
                    }
                    if (!skip_52) {
                        R(0) = gm_u32(R(30) + 1756);
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = R(30) + AC_ANGLE_X;
                            R(4) = 0;
                            R(5) = 200;
                            BL(0x8087B538u, hle_SmoothRotation__FPsss);
                            R(0) = gm_u32(R(30) + 1756);
                            R(4) = R(31) + 8;
                            R(3) = R(30) + AC_ANGLE_Y;
                            R(5) = -200;
                            { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                            BL(0x8087B558u, hle_fn_8015F560);
                            skip_52 = 1;
                        }
                        if (!skip_52) {
                            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                            R(3) = R(31) + 12;
                            R(4) = (int16_t)ld16(base, (R(3) + R(0)));
                            R(3) = R(30) + AC_ANGLE_X;
                            R(5) = 200;
                            BL(0x8087B574u, hle_fn_8015F560);
                            R(0) = gm_u32(R(30) + 1756);
                            R(4) = R(31) + 8;
                            R(3) = R(30) + AC_ANGLE_Y;
                            R(5) = -200;
                            { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                            BL(0x8087B594u, hle_fn_8015F560);
                            skip_52 = 1;
                        }
                    }
                }
                if (!skip_52) {
                    R(0) = gm_u32(R(30) + 1756);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(3) = R(31) + 12;
                        R(4) = (int16_t)ld16(base, (R(3) + R(0)));
                        R(3) = R(30) + AC_ANGLE_X;
                        R(5) = -200;
                        BL(0x8087B5BCu, hle_fn_8015F560);
                        R(0) = gm_u32(R(30) + 1756);
                        R(4) = R(31) + 8;
                        R(3) = R(30) + AC_ANGLE_Y;
                        R(5) = -200;
                        { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                        BL(0x8087B5DCu, hle_fn_8015F560);
                        skip_52 = 1;
                    }
                    if (!skip_52) {
                        R(3) = R(30) + AC_ANGLE_X;
                        R(4) = 0;
                        R(5) = 200;
                        BL(0x8087B5F0u, hle_SmoothRotation__FPsss);
                        R(0) = gm_u32(R(30) + 1756);
                        R(4) = R(31) + 8;
                        R(3) = R(30) + AC_ANGLE_Y;
                        R(5) = 200;
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                        BL(0x8087B60Cu, hle_SmoothRotation__FPsss);
                        skip_52 = 1;
                    }
                }
            }
            if (!skip_52) {
                R(0) = gm_u32(R(30) + 1756);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(30) + AC_ANGLE_X;
                    R(4) = 0;
                    R(5) = 200;
                    BL(0x8087B62Cu, hle_SmoothRotation__FPsss);
                    R(0) = gm_u32(R(30) + 1756);
                    R(4) = R(31) + 8;
                    R(3) = R(30) + AC_ANGLE_Y;
                    R(5) = 200;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                    BL(0x8087B648u, hle_SmoothRotation__FPsss);
                    skip_52 = 1;
                }
                if (!skip_52) {
                    R(3) = R(30) + AC_ANGLE_X;
                    R(4) = 0;
                    R(5) = 200;
                    BL(0x8087B65Cu, hle_SmoothRotation__FPsss);
                    R(0) = gm_u32(R(30) + 1756);
                    R(4) = R(31) + 8;
                    R(3) = R(30) + AC_ANGLE_Y;
                    R(5) = -200;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                    BL(0x8087B678u, hle_fn_8015F560);
                    skip_52 = 1;
                }
            }
        }
        if (!skip_52) {
            R(0) = gm_u32(R(30) + 1756);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(30) + AC_ANGLE_X;
                R(4) = 0;
                R(5) = 200;
                BL(0x8087B698u, hle_SmoothRotation__FPsss);
                R(0) = gm_u32(R(30) + 1756);
                R(4) = R(31) + 8;
                R(3) = R(30) + AC_ANGLE_Y;
                R(5) = 200;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                BL(0x8087B6B4u, hle_SmoothRotation__FPsss);
                skip_52 = 1;
            }
            if (!skip_52) {
                { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                R(4) = R(31) + 12;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = R(30) + AC_ANGLE_X;
                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                R(5) = -200;
                BL(0x8087B6D4u, hle_fn_8015F560);
                R(0) = gm_u32(R(30) + 1756);
                R(4) = R(31) + 8;
                R(3) = R(30) + AC_ANGLE_Y;
                R(5) = -200;
                { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(4) = (int16_t)ld16(base, (R(4) + R(0)));
                BL(0x8087B6F4u, hle_fn_8015F560);
            }
        }
    }
    R(0) = ld16(base, (R(30) + 1940));
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(30) + 1756);
        R(3) = 0;
        gm_set_u8(R(30) + 1772, (uint8_t)R(3));
        R(0) = 512;
        R(3) = R(4) ^ 0x1u;
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(30) + 1756, R(3));
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(30) + 1760);
            R(3) = 0x2AAB0000u;
            R(0) = R(3) - 21845;
            R(4) = R(4) + 1;
            R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(4)) >> 32);
            R(0) = rotl32(R(3), 1) & 0x1u;
            R(0) = R(3) + R(0);
            R(0) = ((int32_t)R(0) * 6);
            R(0) = R(4) - R(0);
            gm_set_u32(R(30) + 1760, R(0));
        } else {
            R(4) = gm_u32(R(30) + 1760);
            R(3) = 0x2AAB0000u;
            R(0) = R(3) - 21845;
            R(4) = R(4) + 5;
            R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(4)) >> 32);
            R(0) = rotl32(R(3), 1) & 0x1u;
            R(0) = R(3) + R(0);
            R(0) = ((int32_t)R(0) * 6);
            R(0) = R(4) - R(0);
            gm_set_u32(R(30) + 1760, R(0));
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OIW_SID_ATTACK;
        ctx->ctr = R(12);
        { ctx->lr = 0x8087B794u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8087B7B0: daObjIggyWanwan_c::initializeState_Grow (its StateID's, sinit) */
static void oiw_initializeState_Grow(GM_CTX) {
    I2_FN(0x8087B7B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = OIW_RO_9FA8;
    LFS(0, R(4) + 80);
    R(0) = 0;
    R(4) = R(3) + AC_POS_X;
    LFS(1, F_0_9F90);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SPEED_X, 1);
    R(5) = 0x80430000u;
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + AC_ACCEL_F, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
    gm_set_u32(R(3) + 1576, R(0));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    BL(0x8087B808u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1390;
    R(6) = 0;
    BL(0x8087B81Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x8087B830: daObjIggyWanwan_c::finalizeState_Grow (its StateID's, sinit) */
static void oiw_finalizeState_Grow(GM_CTX) {
    return;
}

/* 0x8087B840: daObjIggyWanwan_c::executeState_Grow (its StateID's, sinit) */
static void oiw_executeState_Grow(GM_CTX) {
    I2_FN(0x8087B840u);
    gptr sp = gm_frame_sp;
    NV_R(30, OIW_RO_9F90);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8087B878u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1472);
    R(3) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087B88Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1520);
    R(3) = R(29) + 1520;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087B8A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x8087B8A8u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x8087B8B0u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x8087B8B8u, hle_fn_2_10C4E0);
    R(4) = R(30) + 24;
    LFS(0, R(29) + AC_SCALE_X);
    STFS(sp + 8, 0);
    R(3) = sp + 8;
    LFS(1, R(30) + 280);
    LFS(2, R(4) + 112);
    BL(0x8087B8D4u, hle_fn_8015F470);
    LFS(0, sp + 8);
    STFS(R(29) + AC_SCALE_X, 0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    LFS(2, R(30) + 272);
    STFS(R(29) + AC_SCALE_Y, 0);
    R(5) = OIW_DATA_2CEC;
    R(4) = R(29);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    STFS(R(29) + AC_SCALE_Z, 0);
    R(3) = R(29) + 328;
    LFS(0, R(30) + 316);
    LFS(1, sp + 8);
    FS(1, F(2) * F(1));
    FS(0, F(0) * F(1));
    STFS(R(5) + 8, 0);
    STFS(R(5) + 12, 0);
    BL(0x8087B920u, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u32(R(29) + 1576);
    R(4) = R(30) + 16;
    R(3) = R(29) + AC_ANGLE_Z;
    R(5) = 512;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x8087B93Cu, hle_SmoothRotation__FPsss);
    LFS(1, R(29) + AC_SPEED_Y);
    LFS(0, R(30) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(29);
        BL(0x8087B954u, hle_fn_2_10C220);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(29) + 1576);
            LFS(0, R(30) + 228);
            R(0) = R(0) ^ 0x1u;
            gm_set_u32(R(29) + 1576, R(0));
            STFS(R(29) + AC_SPEED_Y, 0);
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = R(29) + 1348;
        R(4) = 0;
        BL(0x8087B984u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(3) = R(29) + 1348;
        R(5) = sp + 16;
        R(4) = 0;
        BL(0x8087B994u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(12) = gm_u32(R(29) + 1944);
        R(3) = R(29) + 1944;
        R(6) = sp + 16;
        R(12) = gm_u32(R(12) + 164);
        R(4) = OIW_DATA_2D88;
        R(5) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x8087B9B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OIW_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8087B9DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8087BA00: daObjIggyWanwan_c::initializeState_DieFall (vtable 0x80972DA0 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_initializeState_DieFall(GM_CTX) {
    I2_FN(0x8087BA00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_0_9F90);
    NV_R(30, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    STFS(R(3) + AC_ACCEL_F, 0);
    R(3) = R(3) + 328;
    BL(0x8087BA38u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x8087BA54u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1391;
    R(6) = 0;
    BL(0x8087BA68u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x8087BA80: daObjIggyWanwan_c::finalizeState_DieFall (vtable 0x80972DA0 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x8087BA90: daObjIggyWanwan_c::executeState_DieFall (vtable 0x80972DA0 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_executeState_DieFall(GM_CTX) {
    I2_FN(0x8087BA90u);
    gptr sp = gm_frame_sp;
    NV_R(31, OIW_RO_9F90);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8087BAC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1472);
    R(3) = R(30) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087BADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(30) + 1940));
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            NV_R(29, 0x80970000u);
            R(3) = R(30) + 1344;
            R(4) = R(29) + 11672;
            BL(0x8087BB6Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 12, R(3));
            R(3) = R(30) + 1412;
            R(4) = R(30) + 1348;
            R(5) = sp + 12;
            R(6) = 0;
            BL(0x8087BB84u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 0);
            R(3) = R(30) + 1348;
            R(4) = R(30) + 1412;
            BL(0x8087BB94u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 168);
            R(3) = R(30) + 1412;
            BL(0x8087BBA0u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = R(30) + 1344;
            R(4) = R(29) + 11672;
            BL(0x8087BBACu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(R(30) + 1468, R(3));
            R(4) = R(30) + 1348;
            R(5) = sp + 8;
            R(6) = 0;
            gm_set_u32(sp + 8, R(3));
            R(3) = R(30) + 1472;
            R(7) = 0;
            BL(0x8087BBCCu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = R(30) + 1472;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8087BBE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(1, R(31) + 168);
            R(3) = R(30) + 1472;
            R(4) = 0;
            BL(0x8087BBF4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
            R(3) = R(30);
            BL(0x8087BBFCu, hle_dieFall_Begin__5dEn_cFv);
            R(12) = gm_u32(R(30) + 1692);
            R(3) = R(30) + 1692;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_80358CD8;
            ctx->ctr = R(12);
            { ctx->lr = 0x8087BC18u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = 0x80430000u;
            R(3) = sp + 24;
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(4) = R(30) + AC_POS_X;
            BL(0x8087BC2Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = sp + 24;
            R(4) = 1392;
            R(6) = 0;
            BL(0x8087BC40u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            R(3) = R(31) + 24;
            R(0) = gm_u8(R(30) + 840);
            LFS(0, R(3) + 80);
            R(4) = 0;
            LFS(1, R(31) + 324);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            FU(2) = FU(0) ^ 0x8000000000000000ull;
            R(3) = R(31) + 8;
            R(0) = (int16_t)ld16(base, (R(3) + R(0)));
            LFS(0, R(31) + 328);
            gm_set_u32(R(30) + 1568, R(4));
            R(3) = gm_u32(R(30) + 2832);
            st16(base, (R(30) + AC_ANGLE_Y), R(0));
            STFS(R(30) + AC_ACCEL_Y, 2);
            STFS(R(30) + AC_SPEED_Y, 1);
            STFS(R(30) + AC_SPEED_MAX_Y, 0);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x8087BC90u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(30) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(0) = gm_u32(R(30) + 1576);
            R(4) = R(31) + 16;
            R(3) = R(30) + AC_ANGLE_Z;
            R(5) = 512;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
            BL(0x8087BCBCu, hle_SmoothRotation__FPsss);
            R(3) = gm_u8(R(30) + 840);
            R(0) = gm_u8(R(30) + 1113);
            if (CMPU(R(3), R(0)) == 0) {
                R(4) = 0x80430000u;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = R(31) + 320;
                R(5) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
                R(4) = (int16_t)ld16(base, (R(4) - 15652));
                R(3) = (int16_t)ld16(base, (R(3) + R(0)));
                R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
                R(4) = R(5) + R(4);
                st16(base, (R(30) + AC_ANGLE_X), R(4));
                R(0) = R(0) - R(3);
                st16(base, (R(30) + AC_ANGLE_Y), R(0));
            } else {
                R(4) = 0x80430000u;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = R(31) + 320;
                R(6) = (int16_t)ld16(base, (D_8042C2DC));
                R(5) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
                R(0) = (int16_t)ld16(base, (R(3) + R(0)));
                R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
                R(3) = R(5) - R(6);
                st16(base, (R(30) + AC_ANGLE_X), R(3));
                R(0) = R(4) + R(0);
                st16(base, (R(30) + AC_ANGLE_Y), R(0));
            }
            R(3) = R(30);
            BL(0x8087BD30u, hle_HandleYSpeed);
            R(3) = R(30);
            BL(0x8087BD38u, hle_doSpriteMovement);
            LFS(1, R(31) + 168);
            R(3) = R(30);
            R(4) = R(30) + AC_POS_X;
            BL(0x8087BD48u, hle_DoStuffAndMarkDead);
            R(12) = gm_u32(R(30) + 1692);
            R(3) = R(30) + 1692;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8087BD5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358D18;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8087BD74u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x8087BD88u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            }
            return;
        }
        return;
    }
    R(4) = R(31) + 24;
    LFS(0, R(30) + AC_SCALE_X);
    STFS(sp + 16, 0);
    R(3) = sp + 16;
    LFS(1, R(31) + 168);
    LFS(2, R(4) + 112);
    BL(0x8087BB18u, hle_fn_8015F470);
    R(0) = (uint32_t)-(int32_t)R(3);
    LFS(0, sp + 16);
    R(0) = R(0) | R(3);
    STFS(R(30) + AC_SCALE_X, 0);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = gm_u32(R(30) + 864);
    R(0) = 30;
    st16(base, (R(30) + 1940), R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x8087BDB0: not read further (by use): no calls */
static void oiw_7bdb0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087BDC0: not read further (by use): no calls */
static void oiw_7bdc0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087BDD0: daObjIggyWanwan_c::hitCallback_Ice (vtable 0x80972DA0 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_hitCallback_Ice(GM_CTX) {
    I2_FN(0x8087BDD0u);
    BL(0x8087BDE0u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x8087BE00: daObjIggyWanwan_c::hitCallback_Fire (vtable 0x80972DA0 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_hitCallback_Fire(GM_CTX) {
    I2_FN(0x8087BE00u);
    BL(0x8087BE10u, fn_80097E50);
    R(3) = 1;
}

/* 0x8087BE30: daObjIggyWanwan_c::hitCallback_Slip (vtable 0x80972DA0 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x8087BE40: daObjIggyWanwan_c::hitCallback_Spin (vtable 0x80972DA0 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x8087BE50: daObjIggyWanwan_c::hitCallback_HipAttk (vtable 0x80972DA0 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void oiw_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x8087BE60: daObjIggyWanwan_c::dtor (vtable 0x80972DA0 + 0x48) */
static void oiw_dtor(GM_CTX) {
    I2_FN(0x8087BE60u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x9E8u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x8087BEA8u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8087BEBCu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x8C0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x8087BEDCu, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8087BEF0u, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x798u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x8087BF10u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8087BF24u, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    R(3) = R(29) + 1784;
    R(4) = D_8076F390;
    R(5) = 12;
    R(6) = 12;
    BL(0x8087BF3Cu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x674u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8087BF4Cu, fn_800B9230);
        { uint32_t a_ = R(31); R(0) = a_ + 0x28u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x8087BF68u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        R(3) = R(31);
        R(4) = -1;
        BL(0x8087BF74u, __dt__16dHeapAllocator_cFv_80069060);
    }
    R(3) = R(29) + 1520;
    R(4) = -1;
    BL(0x8087BF80u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1472;
    R(4) = -1;
    BL(0x8087BF8Cu, hle___dt__Q23m3d11anmTexPat_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8087BF9Cu, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x8087BFA8u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x8087BFB4u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x8087BFC0u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8087BFD0u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8087BFF0: not read further (by use): no calls */
static void oiw_7bff0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087C000: not read further (by use): no calls */
static void oiw_7c000(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087C010: not read further (by use): no calls */
static void oiw_7c010(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087C020: not read further (by use): no calls */
static void oiw_7c020(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087C030: not read further (by use): no calls */
static void oiw_7c030(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087C040: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void oiw_stateFct_build(GM_CTX) {
    I2_FN(0x8087C040u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087C070u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8087C0A0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void oiw_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8087C0B0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void oiw_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087C0D0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void oiw_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087C0F0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void oiw_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087C110: not read further (by use): no calls */
static void oiw_7c110(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087C120: not read further (by use): no calls */
static void oiw_7c120(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087C130: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void oiw_sinit(GM_CTX) {
    I2_FN(0x8087C130u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(29, OIW_PROFILE);
    R(3) = OIW_RO_9F90;
    NV_R(28, OIW_BSS_D480);
    R(7) = R(29) + 1128;
    R(6) = R(29) + 1140;
    R(5) = R(29) + 1152;
    LFS(2, R(3) + 332);
    NV_R(27, gm_u32(R(29) + 1128));
    NV_R(30, R(28) + 0);
    LFS(1, R(3) + 336);
    R(4) = R(29) + 1416;
    LFS(0, R(3) + 204);
    R(3) = R(28) + 24;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 1140);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1152);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(28) + 0, 2);
    STFS(R(30) + 4, 1);
    STFS(R(30) + 8, 0);
    gm_set_u32(sp + 260, R(27));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x8087C1D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 24;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, OIW_DATA_3394);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x80880000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) - 14464;
    R(10) = gm_u32(sp + 272);
    R(5) = R(28) + 12;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x8087C240u, __register_global_object_8076D820);
    R(3) = R(29) + 1164;
    R(6) = R(29) + 1176;
    R(5) = R(29) + 1188;
    NV_R(27, gm_u32(R(29) + 1164));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1456;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 88;
    R(10) = gm_u32(R(29) + 1176);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1188);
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
    BL(0x8087C2A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 88;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 14464;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 72;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x8087C2FCu, __register_global_object_8076D820);
    R(3) = R(29) + 1200;
    R(6) = R(29) + 1212;
    R(5) = R(29) + 1224;
    NV_R(27, gm_u32(R(29) + 1200));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1488;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 152;
    R(10) = gm_u32(R(29) + 1212);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1224);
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
    BL(0x8087C35Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 152;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 14464;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 136;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x8087C3B8u, __register_global_object_8076D820);
    R(3) = R(29) + 1236;
    R(6) = R(29) + 1248;
    R(5) = R(29) + 1260;
    NV_R(27, gm_u32(R(29) + 1236));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1528;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 216;
    R(10) = gm_u32(R(29) + 1248);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1260);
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
    BL(0x8087C418u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 216;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 14464;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 200;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 216, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8087C474u, __register_global_object_8076D820);
    R(3) = R(29) + 1272;
    R(6) = R(29) + 1284;
    R(5) = R(29) + 1296;
    NV_R(27, gm_u32(R(29) + 1272));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1564;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 280;
    R(10) = gm_u32(R(29) + 1284);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1296);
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
    BL(0x8087C4D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 280;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 14464;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 264;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 280, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8087C530u, __register_global_object_8076D820);
    R(3) = R(29) + 1308;
    R(6) = R(29) + 1320;
    R(5) = R(29) + 1332;
    NV_R(27, gm_u32(R(29) + 1308));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1604;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 344;
    R(10) = gm_u32(R(29) + 1320);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1332);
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
    BL(0x8087C590u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 344;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 14464;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 328;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 344, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8087C5ECu, __register_global_object_8076D820);
    R(3) = R(29) + 1344;
    R(6) = R(29) + 1356;
    R(5) = R(29) + 1368;
    NV_R(27, gm_u32(R(29) + 1344));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1648;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 408;
    R(10) = gm_u32(R(29) + 1356);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1368);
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
    BL(0x8087C64Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 408;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 14464;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 392;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 408, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8087C6A8u, __register_global_object_8076D820);
    R(3) = R(29) + 1380;
    R(6) = R(29) + 1392;
    R(5) = R(29) + 1404;
    NV_R(27, gm_u32(R(29) + 1380));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1680;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 472;
    R(10) = gm_u32(R(29) + 1392);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1404);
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
    BL(0x8087C708u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 472;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 14464;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 456;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 472, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8087C764u, __register_global_object_8076D820);
    R(11) = sp + 320;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o13_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj13) */
GM_HLE_INT (fn_2_FF150, A(0), MI_SIZE) { mi_build(GM_PASS); }
GM_HLE_INT (fn_2_FF1A0, A(0), MI_SIZE) { mi_create(GM_PASS); }
GM_HLE_INT (fn_2_FF200, A(0), MI_SIZE) { mi_execute(GM_PASS); }
GM_HLE_INT (fn_2_FF240, A(0), MI_SIZE) { mi_draw(GM_PASS); }
GM_HLE_VOID(fn_2_FF250, A(0), MI_SIZE) { mi_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_FF260, A(0), MI_SIZE) { mi_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_FF270, A(0), MI_SIZE) { mi_6ca20(GM_PASS); }
GM_HLE_INT (fn_2_FF2D0, A(0), MI_SIZE) { mi_dtor(GM_PASS); }
GM_HLE_INT (fn_2_FF330, A(0), MH_SIZE) { mh_build(GM_PASS); }
GM_HLE_VOID(fn_2_FF3A0, A(0), MH_SIZE) { mh_createModel_cb50(GM_PASS); }
GM_HLE_INT (fn_2_FF450, A(0), MH_SIZE) { mh_create(GM_PASS); }
GM_HLE_INT (fn_2_FF540, A(0), MH_SIZE) { mh_execute(GM_PASS); }
GM_HLE_INT (fn_2_FF590, A(0), MH_SIZE) { mh_draw(GM_PASS); }
GM_HLE_INT (fn_2_FF5E0, A(0), MH_SIZE) { mh_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_FF610, A(0), MH_SIZE) { mh_dtor(GM_PASS); }
GM_HLE_INT (fn_2_FF690, A(0), MT_SIZE) { mt_build(GM_PASS); }
GM_HLE_INT (fn_2_FF6E0, A(0), MT_SIZE) { mt_create(GM_PASS); }
GM_HLE_INT (fn_2_FF710, A(0), MT_SIZE) { mt_execute(GM_PASS); }
GM_HLE_INT (fn_2_FF720, A(0), MT_SIZE) { mt_draw(GM_PASS); }
GM_HLE_VOID(fn_2_FF730, A(0), MT_SIZE) { mt_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_FF740, A(0), MT_SIZE) { mt_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_FF750, A(0), MT_SIZE) { mt_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_FF7B0, A(0), NFKJB_SIZE) { nfkjb_build(GM_PASS); }
GM_HLE_INT (fn_2_FF7E0, A(0), NFKJB_SIZE) { nfkjb_6cf90(GM_PASS); }
GM_HLE_VOID(fn_2_FF7F0, A(0), NFKJB_SIZE) { nfkjb_6cfa0(GM_PASS); }
GM_HLE_INT (fn_2_FFA00, A(0), NFKJB_SIZE) { nfkjb_6d1b0(GM_PASS); }
GM_HLE_INT (fn_2_FFA30, A(0), NFKJB_SIZE) { nfkjb_ctor(GM_PASS); }
GM_HLE_INT (fn_2_FFB30, A(0), NFKJB_SIZE) { nfkjb_dtor(GM_PASS); }
GM_HLE_INT (fn_2_FFC10, A(0), NFKJB_SIZE) { nfkjb_create(GM_PASS); }
GM_HLE_VOID(fn_2_FFC90, A(0), NFKJB_SIZE) { nfkjb_createModel_d440(GM_PASS); }
GM_HLE_INT (fn_2_FFDA0, A(0), NFKJB_SIZE) { nfkjb_6d550(GM_PASS); }
GM_HLE_INT (fn_2_FFED0, A(0), NFKJB_SIZE) { nfkjb_execute(GM_PASS); }
GM_HLE_VOID(fn_2_FFF30, A(0), NFKJB_SIZE) { nfkjb_calcModel_d6e0(GM_PASS); }
GM_HLE_INT (fn_2_1000A0, A(0), NFKJB_SIZE) { nfkjb_draw(GM_PASS); }
GM_HLE_INT (fn_2_100100, A(0), NFKJB_SIZE) { nfkjb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_100140, A(0), NFKJB_SIZE) { nfkjb_6d8f0(GM_PASS); }
GM_HLE_VOID(fn_2_100154, A(0), NFKJB_SIZE) { nfkjb_noop_6d904(GM_PASS); }
GM_HLE_VOID(fn_2_100160, A(0), NFKJB_SIZE) { nfkjb_noop_6d910(GM_PASS); }
GM_HLE_VOID(fn_2_100170, A(0), NFKJB_SIZE) { nfkjb_noop_6d920(GM_PASS); }
GM_HLE_VOID(fn_2_100180, A(0), NFKJB_SIZE) { nfkjb_noop_6d930(GM_PASS); }
GM_HLE_VOID(fn_2_100190, A(0), NFKJB_SIZE) { nfkjb_initializeState_DemoAwake(GM_PASS); }
GM_HLE_VOID(fn_2_1001F0, A(0), NFKJB_SIZE) { nfkjb_finalizeState_DemoAwake(GM_PASS); }
GM_HLE_VOID(fn_2_100200, A(0), NFKJB_SIZE) { nfkjb_executeState_DemoAwake(GM_PASS); }
GM_HLE_VOID(fn_2_1002A0, A(0), NFKJB_SIZE) { nfkjb_initializeState_Idle(GM_PASS); }
GM_HLE_VOID(fn_2_100490, A(0), NFKJB_SIZE) { nfkjb_finalizeState_Idle(GM_PASS); }
GM_HLE_VOID(fn_2_1004A0, A(0), NFKJB_SIZE) { nfkjb_executeState_Idle(GM_PASS); }
GM_HLE_VOID(fn_2_100700, A(0), NFKJB_SIZE) { nfkjb_initializeState_Die(GM_PASS); }
GM_HLE_VOID(fn_2_1007B0, A(0), NFKJB_SIZE) { nfkjb_finalizeState_Die(GM_PASS); }
GM_HLE_VOID(fn_2_1007C0, A(0), NFKJB_SIZE) { nfkjb_executeState_Die(GM_PASS); }
GM_HLE_VOID(fn_2_1007D0, A(0), NFKJB_SIZE) { nfkjb_sinit(GM_PASS); }
GM_HLE_INT (fn_2_100ED0, A(0), NB_SIZE) { nb_build(GM_PASS); }
GM_HLE_VOID(fn_2_100F20, A(0), NB_SIZE) { nb_create(GM_PASS); }
GM_HLE_INT (fn_2_1010D0, A(0), NB_SIZE) { nb_execute(GM_PASS); }
GM_HLE_INT (fn_2_101120, A(0), NB_SIZE) { nb_draw(GM_PASS); }
GM_HLE_VOID(fn_2_101130, A(0), NB_SIZE) { nb_6e8e0(GM_PASS); }
GM_HLE_VOID(fn_2_101230, A(0), NB_SIZE) { nb_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_101260, A(0), NB_SIZE) { nb_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_101270, A(0), NB_SIZE) { nb_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_101410, A(0), NB_SIZE) { nb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_101470, A(0), NB_SIZE) { nb_sinit(GM_PASS); }
GM_HLE_INT (fn_2_101700, A(0), NI_SIZE) { ni_build(GM_PASS); }
GM_HLE_INT (fn_2_1018E0, A(0), NI_SIZE) { ni_6f090(GM_PASS); }
GM_HLE_INT (fn_2_101970, A(0), NI_SIZE) { ni_6f120(GM_PASS); }
GM_HLE_VOID(fn_2_1019F0, A(0), NI_SIZE) { ni_6f1a0(GM_PASS); }
GM_HLE_INT (fn_2_101A50, A(0), NI_SIZE) { ni_6f200(GM_PASS); }
GM_HLE_INT (fn_2_101AB0, A(0), NI_SIZE) { ni_stateIf1888_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_101AF0, A(0), NI_SIZE) { ni_6f2a0(GM_PASS); }
GM_HLE_VOID(fn_2_101B40, A(0), NI_SIZE) { ni_6f2f0(GM_PASS); }
GM_HLE_VOID(fn_2_101B70, A(0), NI_SIZE) { ni_6f320(GM_PASS); }
GM_HLE_VOID(fn_2_101BB0, A(0), NI_SIZE) { ni_6f360(GM_PASS); }
GM_HLE_VOID(fn_2_101BF0, A(0), NI_SIZE) { ni_6f3a0(GM_PASS); }
GM_HLE_VOID(fn_2_101CF0, A(0), NI_SIZE) { ni_effect_f4a0(GM_PASS); }
GM_HLE_VOID(fn_2_101D40, A(0), NI_SIZE) { ni_playSound_f4f0(GM_PASS); }
GM_HLE_VOID(fn_2_101DD0, A(0), NI_SIZE) { ni_playSound_f580(GM_PASS); }
GM_HLE_VOID(fn_2_101E60, A(0), NI_SIZE) { ni_createModel_f610(GM_PASS); }
GM_HLE_VOID(fn_2_101FA0, A(0), NI_SIZE) { ni_6f750(GM_PASS); }
GM_HLE_VOID(fn_2_101FF0, A(0), NI_SIZE) { ni_calcModel_f7a0(GM_PASS); }
GM_HLE_VOID(fn_2_1021B0, A(0), NI_SIZE) { ni_6f960(GM_PASS); }
GM_HLE_VOID(fn_2_102200, A(0), NI_SIZE) { ni_6f9b0(GM_PASS); }
GM_HLE_VOID(fn_2_102210, A(0), NI_SIZE) { ni_6f9c0(GM_PASS); }
GM_HLE_INT (fn_2_102230, A(0), NI_SIZE) { ni_6f9e0(GM_PASS); }
GM_HLE_VOID(fn_2_102260, A(0), NI_SIZE) { ni_6fa10(GM_PASS); }
GM_HLE_VOID(fn_2_102350, A(0), NI_SIZE) { ni_6fb00(GM_PASS); }
GM_HLE_VOID(fn_2_1023A0, A(0), NI_SIZE) { ni_6fb50(GM_PASS); }
GM_HLE_VOID(fn_2_1023F0, A(0), NI_SIZE) { ni_6fba0(GM_PASS); }
GM_HLE_VOID(fn_2_102400, A(0), NI_SIZE) { ni_6fbb0(GM_PASS); }
GM_HLE_VOID(fn_2_1024A0, A(0), NI_SIZE) { ni_6fc50(GM_PASS); }
GM_HLE_VOID(fn_2_102630, A(0), NI_SIZE) { ni_createModel_fde0(GM_PASS); }
GM_HLE_VOID(fn_2_102850, A(0), NI_SIZE) { ni_calcModel_0(GM_PASS); }
GM_HLE_VOID(fn_2_102910, A(0), NI_SIZE) { ni_700c0(GM_PASS); }
GM_HLE_VOID(fn_2_102980, A(0), NI_SIZE) { ni_70130(GM_PASS); }
GM_HLE_VOID(fn_2_102AA0, A(0), NI_SIZE) { ni_70250(GM_PASS); }
GM_HLE_VOID(fn_2_102BC0, A(0), NI_SIZE) { ni_70370(GM_PASS); }
GM_HLE_VOID(fn_2_102C70, A(0), NI_SIZE) { ni_70420(GM_PASS); }
GM_HLE_VOID(fn_2_102CD0, A(0), NI_SIZE) { ni_70480(GM_PASS); }
GM_HLE_VOID(fn_2_102D20, A(0), NI_SIZE) { ni_704d0(GM_PASS); }
GM_HLE_VOID(fn_2_102D80, A(0), NI_SIZE) { ni_playSound_530(GM_PASS); }
GM_HLE_VOID(fn_2_102E20, A(0), NI_SIZE) { ni_705d0(GM_PASS); }
GM_HLE_VOID(fn_2_102EB0, A(0), NI_SIZE) { ni_70660(GM_PASS); }
GM_HLE_VOID(fn_2_1030C0, A(0), NI_SIZE) { ni_70870(GM_PASS); }
GM_HLE_VOID(fn_2_103110, A(0), NI_SIZE) { ni_708c0(GM_PASS); }
GM_HLE_VOID(fn_2_103170, A(0), NI_SIZE) { ni_70920(GM_PASS); }
GM_HLE_VOID(fn_2_1031C0, A(0), NI_SIZE) { ni_70970(GM_PASS); }
GM_HLE_VOID(fn_2_103270, A(0), NI_SIZE) { ni_70a20(GM_PASS); }
GM_HLE_VOID(fn_2_103340, A(0), NI_SIZE) { ni_setAnim_af0(GM_PASS); }
GM_HLE_VOID(fn_2_103420, A(0), NI_SIZE) { ni_setAnim_bd0(GM_PASS); }
GM_HLE_VOID(fn_2_103520, A(0), NI_SIZE) { ni_setAnim_cd0(GM_PASS); }
GM_HLE_VOID(fn_2_103630, A(0), NI_SIZE) { ni_70de0(GM_PASS); }
GM_HLE_INT (fn_2_103720, A(0), NI_SIZE) { ni_70ed0(GM_PASS); }
GM_HLE_INT (fn_2_103820, A(0), NI_SIZE) { ni_70fd0(GM_PASS); }
GM_HLE_VOID(fn_2_103920, A(0), NI_SIZE) { ni_710d0(GM_PASS); }
GM_HLE_VOID(fn_2_103A20, A(0), NI_SIZE) { ni_711d0(GM_PASS); }
GM_HLE_VOID(fn_2_103AE0, A(0), NI_SIZE) { ni_71290(GM_PASS); }
GM_HLE_VOID(fn_2_103B30, A(0), NI_SIZE) { ni_712e0(GM_PASS); }
GM_HLE_VOID(fn_2_103B80, A(0), NI_SIZE) { ni_71330(GM_PASS); }
GM_HLE_VOID(fn_2_103C50, A(0), NI_SIZE) { ni_71400(GM_PASS); }
GM_HLE_VOID(fn_2_103CA0, A(0), NI_SIZE) { ni_71450(GM_PASS); }
GM_HLE_VOID(fn_2_103F30, A(0), NI_SIZE) { ni_716e0(GM_PASS); }
GM_HLE_VOID(fn_2_103FA0, A(0), NI_SIZE) { ni_71750(GM_PASS); }
GM_HLE_VOID(fn_2_104010, A(0), NI_SIZE) { ni_717c0(GM_PASS); }
GM_HLE_INT (fn_2_104090, A(0), NI_SIZE) { ni_create(GM_PASS); }
GM_HLE_INT (fn_2_1042D0, A(0), NI_SIZE) { ni_execute(GM_PASS); }
GM_HLE_INT (fn_2_104420, A(0), NI_SIZE) { ni_draw(GM_PASS); }
GM_HLE_INT (fn_2_104490, A(0), NI_SIZE) { ni_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1044D0, A(0), NI_SIZE) { ni_71c80(GM_PASS); }
GM_HLE_VOID(fn_2_1044EC, A(0), NI_SIZE) { ni_noop_71c9c(GM_PASS); }
GM_HLE_VOID(fn_2_1044F0, A(0), NI_SIZE) { ni_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_104500, A(0), NI_SIZE) { ni_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_104510, A(0), NI_SIZE) { ni_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_104570, A(0), NI_SIZE) { ni_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_104580, A(0), NI_SIZE) { ni_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_104590, A(0), NI_SIZE) { ni_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_1045D0, A(0), NI_SIZE) { ni_initializeState_RailWait(GM_PASS); }
GM_HLE_VOID(fn_2_1045E0, A(0), NI_SIZE) { ni_finalizeState_RailWait(GM_PASS); }
GM_HLE_VOID(fn_2_1045F0, A(0), NI_SIZE) { ni_executeState_RailWait(GM_PASS); }
GM_HLE_VOID(fn_2_104650, A(0), NI_SIZE) { ni_initializeState_Rail(GM_PASS); }
GM_HLE_VOID(fn_2_104660, A(0), NI_SIZE) { ni_finalizeState_Rail(GM_PASS); }
GM_HLE_VOID(fn_2_104670, A(0), NI_SIZE) { ni_executeState_Rail(GM_PASS); }
GM_HLE_INT (fn_2_104740, A(0), NI_SIZE) { ni_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_104880, A(0), NI_SIZE) { ni_sinit(GM_PASS); }
GM_HLE_INT (fn_2_104D40, A(0), NC_SIZE) { nc_build(GM_PASS); }
GM_HLE_INT (fn_2_104D90, A(0), NC_SIZE) { nc_build_regular(GM_PASS); }
GM_HLE_INT (fn_2_104DE0, A(0), NC_SIZE) { nc_create(GM_PASS); }
GM_HLE_INT (fn_2_104EF0, A(0), NC_SIZE) { nc_execute(GM_PASS); }
GM_HLE_INT (fn_2_104F20, A(0), NC_SIZE) { nc_draw(GM_PASS); }
GM_HLE_INT (fn_2_104F30, A(0), NC_SIZE) { nc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_104F40, A(0), NC_SIZE) { nc_initializeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_104F50, A(0), NC_SIZE) { nc_finalizeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_104F60, A(0), NC_SIZE) { nc_executeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_105050, A(0), NC_SIZE) { nc_initializeState_EndWait(GM_PASS); }
GM_HLE_VOID(fn_2_105060, A(0), NC_SIZE) { nc_finalizeState_EndWait(GM_PASS); }
GM_HLE_VOID(fn_2_105070, A(0), NC_SIZE) { nc_executeState_EndWait(GM_PASS); }
GM_HLE_INT (fn_2_105080, A(0), NC_SIZE) { nc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1050E0, A(0), NC_SIZE) { nc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_105420, A(0), NO_SIZE) { no_build(GM_PASS); }
GM_HLE_INT (fn_2_1054A0, A(0), NO_SIZE) { no_stateIf1CD0_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1054E0, A(0), NO_SIZE) { no_72c90(GM_PASS); }
GM_HLE_VOID(fn_2_1055F0, A(0), NO_SIZE) { no_createModel_2da0(GM_PASS); }
GM_HLE_VOID(fn_2_1056A0, A(0), NO_SIZE) { no_72e50(GM_PASS); }
GM_HLE_VOID(fn_2_105770, A(0), NO_SIZE) { no_72f20(GM_PASS); }
GM_HLE_INT (fn_2_105820, A(0), NO_SIZE) { no_create(GM_PASS); }
GM_HLE_INT (fn_2_105960, A(0), NO_SIZE) { no_execute(GM_PASS); }
GM_HLE_INT (fn_2_105990, A(0), NO_SIZE) { no_draw(GM_PASS); }
GM_HLE_INT (fn_2_1059E0, A(0), NO_SIZE) { no_dtor(GM_PASS); }
GM_HLE_INT (fn_2_105A60, A(0), NU_SIZE) { nu_build(GM_PASS); }
GM_HLE_VOID(fn_2_105AF0, A(0), NU_SIZE) { nu_732a0(GM_PASS); }
GM_HLE_INT (fn_2_105B00, A(0), NU_SIZE) { nu_732b0(GM_PASS); }
GM_HLE_INT (fn_2_105B40, A(0), NU_SIZE) { nu_create(GM_PASS); }
GM_HLE_VOID(fn_2_105E90, A(0), NU_SIZE) { nu_createModel_3640(GM_PASS); }
GM_HLE_INT (fn_2_105F40, A(0), NU_SIZE) { nu_execute(GM_PASS); }
GM_HLE_INT (fn_2_105FA0, A(0), NU_SIZE) { nu_draw(GM_PASS); }
GM_HLE_VOID(fn_2_105FD0, A(0), NU_SIZE) { nu_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_105FE0, A(0), NU_SIZE) { nu_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_105FF0, A(0), NU_SIZE) { nu_calcModel_37a0(GM_PASS); }
GM_HLE_VOID(fn_2_1060D0, A(0), NU_SIZE) { nu_73880(GM_PASS); }
GM_HLE_VOID(fn_2_106110, A(0), NU_SIZE) { nu_738c0(GM_PASS); }
GM_HLE_VOID(fn_2_106160, A(0), NU_SIZE) { nu_73910(GM_PASS); }
GM_HLE_INT (fn_2_106240, A(0), NU_SIZE) { nu_739f0(GM_PASS); }
GM_HLE_VOID(fn_2_1062F0, A(0), NU_SIZE) { nu_73aa0(GM_PASS); }
GM_HLE_VOID(fn_2_106320, A(0), NU_SIZE) { nu_73ad0(GM_PASS); }
GM_HLE_VOID(fn_2_1063B0, A(0), NU_SIZE) { nu_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_1063E0, A(0), NU_SIZE) { nu_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_1063F0, A(0), NU_SIZE) { nu_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_106550, A(0), NU_SIZE) { nu_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_106560, A(0), NU_SIZE) { nu_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_106570, A(0), NU_SIZE) { nu_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_1066D0, A(0), NU_SIZE) { nu_73e80(GM_PASS); }
GM_HLE_VOID(fn_2_106730, A(0), NU_SIZE) { nu_73ee0(GM_PASS); }
GM_HLE_INT (fn_2_106860, A(0), NU_SIZE) { nu_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1068F0, A(0), NU_SIZE) { nu_sinit(GM_PASS); }
GM_HLE_INT (fn_2_106C30, A(0), OC_SIZE) { oc_build(GM_PASS); }
GM_HLE_INT (fn_2_106C80, A(0), OC_SIZE) { oc_create(GM_PASS); }
GM_HLE_INT (fn_2_106D30, A(0), OC_SIZE) { oc_execute(GM_PASS); }
GM_HLE_INT (fn_2_106E70, A(0), OC_SIZE) { oc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_106ED0, A(0), OB_SIZE) { ob_build(GM_PASS); }
GM_HLE_VOID(fn_2_106F20, A(0), OB_SIZE) { ob_playSound_46d0(GM_PASS); }
GM_HLE_INT (fn_2_106F80, A(0), OB_SIZE) { ob_create(GM_PASS); }
GM_HLE_INT (fn_2_107190, A(0), OB_SIZE) { ob_execute(GM_PASS); }
GM_HLE_INT (fn_2_1072B0, A(0), OB_SIZE) { ob_74a60(GM_PASS); }
GM_HLE_VOID(fn_2_1072E0, A(0), OB_SIZE) { ob_74a90(GM_PASS); }
GM_HLE_VOID(fn_2_107330, A(0), OB_SIZE) { ob_initializeState_ReturnHome(GM_PASS); }
GM_HLE_VOID(fn_2_107380, A(0), OB_SIZE) { ob_finalizeState_ReturnHome(GM_PASS); }
GM_HLE_VOID(fn_2_107390, A(0), OB_SIZE) { ob_executeState_ReturnHome(GM_PASS); }
GM_HLE_VOID(fn_2_107480, A(0), OB_SIZE) { ob_initializeState_GoAim(GM_PASS); }
GM_HLE_VOID(fn_2_1074F0, A(0), OB_SIZE) { ob_finalizeState_GoAim(GM_PASS); }
GM_HLE_VOID(fn_2_107500, A(0), OB_SIZE) { ob_executeState_GoAim(GM_PASS); }
GM_HLE_VOID(fn_2_1076A0, A(0), OB_SIZE) { ob_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_1076D0, A(0), OB_SIZE) { ob_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_1076E0, A(0), OB_SIZE) { ob_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_1077C0, A(0), OB_SIZE) { ob_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_107820, A(0), OB_SIZE) { ob_sinit(GM_PASS); }
GM_HLE_INT (fn_2_107C20, A(0), OCB_SIZE) { ocb_build(GM_PASS); }
GM_HLE_INT (fn_2_107C70, A(0), OCB_SIZE) { ocb_create(GM_PASS); }
GM_HLE_INT (fn_2_107D00, A(0), OCB_SIZE) { ocb_execute(GM_PASS); }
GM_HLE_VOID(fn_2_107D60, A(0), OCB_SIZE) { ocb_75510(GM_PASS); }
GM_HLE_VOID(fn_2_107DE0, A(0), OCB_SIZE) { ocb_75590(GM_PASS); }
GM_HLE_VOID(fn_2_107E10, A(0), OCB_SIZE) { ocb_noop_755c0(GM_PASS); }
GM_HLE_INT (fn_2_107E20, A(0), OCB_SIZE) { ocb_755d0(GM_PASS); }
GM_HLE_VOID(fn_2_107F30, A(0), OCB_SIZE) { ocb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_107F40, A(0), OCB_SIZE) { ocb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_107F50, A(0), OCB_SIZE) { ocb_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_108040, A(0), OCB_SIZE) { ocb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1080A0, A(0), OCB_SIZE) { ocb_sinit(GM_PASS); }
GM_HLE_INT (fn_2_108330, A(0), OF_SIZE) { of_build(GM_PASS); }
GM_HLE_INT (fn_2_1083C0, A(0), OF_SIZE) { of_create(GM_PASS); }
GM_HLE_INT (fn_2_108710, A(0), OF_SIZE) { of_execute(GM_PASS); }
GM_HLE_INT (fn_2_108740, A(0), OF_SIZE) { of_draw(GM_PASS); }
GM_HLE_INT (fn_2_108860, A(0), OF_SIZE) { of_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1088B0, A(0), OF_SIZE) { of_dtor(GM_PASS); }
GM_HLE_INT (fn_2_108940, A(0), OG_SIZE) { og_build(GM_PASS); }
GM_HLE_INT (fn_2_108A40, A(0), OG_SIZE) { og_vf68(GM_PASS); }
GM_HLE_INT (fn_2_108AE0, A(0), OG_SIZE) { og_create(GM_PASS); }
GM_HLE_VOID(fn_2_108EE0, A(0), OG_SIZE) { o13_selftest(GM_PASS); og_execute(GM_PASS); }
GM_HLE_INT (fn_2_109B20, A(0), OG_SIZE) { og_draw(GM_PASS); }
GM_HLE_INT (fn_2_109BA0, A(0), OG_SIZE) { og_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_109C40, A(0), OG_SIZE) { og_setCarryFall(GM_PASS); }
GM_HLE_VOID(fn_2_109C50, A(0), OG_SIZE) { og_setSpinLiftUpActor(GM_PASS); }
GM_HLE_INT (fn_2_109C60, A(0), OG_SIZE) { og_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_109D70, A(0), OIS_SIZE) { ois_build(GM_PASS); }
GM_HLE_INT (fn_2_109DA0, A(0), OIS_SIZE) { ois_ctor(GM_PASS); }
GM_HLE_INT (fn_2_109E60, A(0), OIS_SIZE) { ois_mvt2B20_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_109EA0, A(0), OIS_SIZE) { ois_createModel_7650(GM_PASS); }
GM_HLE_INT (fn_2_109F90, A(0), OIS_SIZE) { ois_create(GM_PASS); }
GM_HLE_INT (fn_2_10A100, A(0), OIS_SIZE) { ois_execute(GM_PASS); }
GM_HLE_VOID(fn_2_10A170, A(0), OIS_SIZE) { ois_preExecute(GM_PASS); }
GM_HLE_VOID(fn_2_10A230, A(0), OIS_SIZE) { ois_postExecute(GM_PASS); }
GM_HLE_VOID(fn_2_10A290, A(0), OIS_SIZE) { ois_calcModel_7a40(GM_PASS); }
GM_HLE_INT (fn_2_10A330, A(0), OIS_SIZE) { ois_draw(GM_PASS); }
GM_HLE_INT (fn_2_10A360, A(0), OIS_SIZE) { ois_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_10A390, A(0), OIS_SIZE) { ois_77b40(GM_PASS); }
GM_HLE_VOID(fn_2_10A450, A(0), OIS_SIZE) { ois_setAnim_7c00(GM_PASS); }
GM_HLE_VOID(fn_2_10A4F0, A(0), OIS_SIZE) { ois_77ca0(GM_PASS); }
GM_HLE_VOID(fn_2_10A560, A(0), OIS_SIZE) { ois_77d10(GM_PASS); }
GM_HLE_INT (fn_2_10A5C0, A(0), OIS_SIZE) { ois_77d70(GM_PASS); }
GM_HLE_VOID(fn_2_10A610, A(0), OIS_SIZE) { ois_77dc0(GM_PASS); }
GM_HLE_VOID(fn_2_10A620, A(0), OIS_SIZE) { ois_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_10A690, A(0), OIS_SIZE) { ois_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_10A6A0, A(0), OIS_SIZE) { ois_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_10A990, A(0), OIS_SIZE) { ois_78140(GM_PASS); }
GM_HLE_VOID(fn_2_10AA00, A(0), OIS_SIZE) { ois_thunk_781b0(GM_PASS); }
GM_HLE_VOID(fn_2_10AA10, A(0), OIS_SIZE) { ois_781c0(GM_PASS); }
GM_HLE_VOID(fn_2_10AB00, A(0), OIS_SIZE) { ois_mvt2B20_C(GM_PASS); }
GM_HLE_INT (fn_2_10AB60, A(0), OIS_SIZE) { ois_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_10AC10, A(0), OIS_SIZE) { ois_sinit(GM_PASS); }
GM_HLE_INT (fn_2_10AF80, A(0), OIW_SIZE) { oiw_build(GM_PASS); }
GM_HLE_INT (fn_2_10B1A0, A(0), OIW_SIZE) { oiw_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_10B1E0, A(0), OIW_SIZE) { oiw_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_10B220, A(0), OIW_SIZE) { oiw_stateMgr_dtor_89d0(GM_PASS); }
GM_HLE_INT (fn_2_10B280, A(0), OIW_SIZE) { oiw_stateMgr_dtor_8a30(GM_PASS); }
GM_HLE_INT (fn_2_10B2F0, A(0), OIW_SIZE) { oiw_create(GM_PASS); }
GM_HLE_VOID(fn_2_10B430, A(0), OIW_SIZE) { oiw_78be0(GM_PASS); }
GM_HLE_VOID(fn_2_10B6D0, A(0), OIW_SIZE) { oiw_createModel_8e80(GM_PASS); }
GM_HLE_INT (fn_2_10B890, A(0), OIW_SIZE) { oiw_execute(GM_PASS); }
GM_HLE_INT (fn_2_10B950, A(0), OIW_SIZE) { oiw_preDraw(GM_PASS); }
GM_HLE_INT (fn_2_10B9B0, A(0), OIW_SIZE) { oiw_draw(GM_PASS); }
GM_HLE_VOID(fn_2_10BAA0, A(0), OIW_SIZE) { oiw_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_10BAB0, A(0), OIW_SIZE) { oiw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_10BB40, A(0), OIW_SIZE) { oiw_postExecute(GM_PASS); }
GM_HLE_VOID(fn_2_10BBC0, A(0), OIW_SIZE) { oiw_calcModel_9370(GM_PASS); }
GM_HLE_VOID(fn_2_10BCC0, A(0), OIW_SIZE) { oiw_79470(GM_PASS); }
GM_HLE_VOID(fn_2_10BD40, A(0), OIW_SIZE) { oiw_794f0(GM_PASS); }
GM_HLE_INT (fn_2_10BD90, A(0), OIW_SIZE) { oiw_79540(GM_PASS); }
GM_HLE_INT (fn_2_10BE60, A(0), OIW_SIZE) { oiw_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_2_10BEA0, A(0), OIW_SIZE) { oiw_hitCallback_Star(GM_PASS); }
GM_HLE_VOID(fn_2_10BEE0, A(0), OIW_SIZE) { oiw_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_2_10BF40, A(0), OIW_SIZE) { oiw_setIceAnm(GM_PASS); }
GM_HLE_INT (fn_2_10C020, A(0), OIW_SIZE) { oiw_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_2_10C130, A(0), OIW_SIZE) { oiw_returnState_Ice(GM_PASS); }
GM_HLE_VOID(fn_2_10C140, A(0), OIW_SIZE) { oiw_798f0(GM_PASS); }
GM_HLE_VOID(fn_2_10C200, A(0), OIW_SIZE) { oiw_799b0(GM_PASS); }
GM_HLE_INT (fn_2_10C220, A(0), OIW_SIZE) { oiw_effect_99d0(GM_PASS); }
GM_HLE_VOID(fn_2_10C2F0, A(0), OIW_SIZE) { oiw_79aa0(GM_PASS); }
GM_HLE_VOID(fn_2_10C3D0, A(0), OIW_SIZE) { oiw_playSound_9b80(GM_PASS); }
GM_HLE_VOID(fn_2_10C470, A(0), OIW_SIZE) { oiw_79c20(GM_PASS); }
GM_HLE_VOID(fn_2_10C4E0, A(0), OIW_SIZE) { oiw_79c90(GM_PASS); }
GM_HLE_VOID(fn_2_10C5B0, A(0), OIW_SIZE) { oiw_79d60(GM_PASS); }
GM_HLE_VOID(fn_2_10C5FC, A(0), OIW_SIZE) { oiw_noop_79dac(GM_PASS); }
GM_HLE_VOID(fn_2_10C600, A(0), OIW_SIZE) { oiw_79db0(GM_PASS); }
GM_HLE_VOID(fn_2_10C680, A(0), OIW_SIZE) { oiw_setAnim_9e30(GM_PASS); }
GM_HLE_VOID(fn_2_10C760, A(0), OIW_SIZE) { oiw_setAnim_9f10(GM_PASS); }
GM_HLE_VOID(fn_2_10C850, A(0), OIW_SIZE) { oiw_setAnim_a000(GM_PASS); }
GM_HLE_VOID(fn_2_10C940, A(0), OIW_SIZE) { oiw_setAnim_a0f0(GM_PASS); }
GM_HLE_VOID(fn_2_10CA30, A(0), OIW_SIZE) { oiw_setAnim_a1e0(GM_PASS); }
GM_HLE_VOID(fn_2_10CB20, A(0), OIW_SIZE) { oiw_setAnim_a2d0(GM_PASS); }
GM_HLE_VOID(fn_2_10CC10, A(0), OIW_SIZE) { oiw_7a3c0(GM_PASS); }
GM_HLE_VOID(fn_2_10CC80, A(0), OIW_SIZE) { oiw_initializeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_10CD80, A(0), OIW_SIZE) { oiw_finalizeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_10CD90, A(0), OIW_SIZE) { oiw_executeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_10CE70, A(0), OIW_SIZE) { oiw_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_10CED0, A(0), OIW_SIZE) { oiw_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_10CEE0, A(0), OIW_SIZE) { oiw_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_10CFB0, A(0), OIW_SIZE) { oiw_initializeState_AttackReady(GM_PASS); }
GM_HLE_VOID(fn_2_10D0C0, A(0), OIW_SIZE) { oiw_finalizeState_AttackReady(GM_PASS); }
GM_HLE_VOID(fn_2_10D0D0, A(0), OIW_SIZE) { oiw_executeState_AttackReady(GM_PASS); }
GM_HLE_VOID(fn_2_10D580, A(0), OIW_SIZE) { oiw_initializeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_2_10D660, A(0), OIW_SIZE) { oiw_finalizeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_2_10D670, A(0), OIW_SIZE) { oiw_executeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_2_10D8C0, A(0), OIW_SIZE) { oiw_initializeState_AttackEnd(GM_PASS); }
GM_HLE_VOID(fn_2_10D910, A(0), OIW_SIZE) { oiw_finalizeState_AttackEnd(GM_PASS); }
GM_HLE_VOID(fn_2_10D920, A(0), OIW_SIZE) { oiw_executeState_AttackEnd(GM_PASS); }
GM_HLE_VOID(fn_2_10DAB0, A(0), OIW_SIZE) { oiw_initializeState_ChangeDirection(GM_PASS); }
GM_HLE_VOID(fn_2_10DB40, A(0), OIW_SIZE) { oiw_finalizeState_ChangeDirection(GM_PASS); }
GM_HLE_VOID(fn_2_10DB50, A(0), OIW_SIZE) { oiw_executeState_ChangeDirection(GM_PASS); }
GM_HLE_VOID(fn_2_10E000, A(0), OIW_SIZE) { oiw_initializeState_Grow(GM_PASS); }
GM_HLE_VOID(fn_2_10E080, A(0), OIW_SIZE) { oiw_finalizeState_Grow(GM_PASS); }
GM_HLE_VOID(fn_2_10E090, A(0), OIW_SIZE) { oiw_executeState_Grow(GM_PASS); }
GM_HLE_VOID(fn_2_10E250, A(0), OIW_SIZE) { oiw_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_2_10E2D0, A(0), OIW_SIZE) { oiw_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_2_10E2E0, A(0), OIW_SIZE) { oiw_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_2_10E600, A(0), OIW_SIZE) { oiw_7bdb0(GM_PASS); }
GM_HLE_VOID(fn_2_10E610, A(0), OIW_SIZE) { oiw_7bdc0(GM_PASS); }
GM_HLE_INT (fn_2_10E620, A(0), OIW_SIZE) { oiw_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_2_10E650, A(0), OIW_SIZE) { oiw_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_2_10E680, A(0), OIW_SIZE) { oiw_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_2_10E690, A(0), OIW_SIZE) { oiw_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_2_10E6A0, A(0), OIW_SIZE) { oiw_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_2_10E6B0, A(0), OIW_SIZE) { oiw_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_10E840, A(0), OIW_SIZE) { oiw_7bff0(GM_PASS); }
GM_HLE_VOID(fn_2_10E850, A(0), OIW_SIZE) { oiw_7c000(GM_PASS); }
GM_HLE_VOID(fn_2_10E860, A(0), OIW_SIZE) { oiw_7c010(GM_PASS); }
GM_HLE_VOID(fn_2_10E870, A(0), OIW_SIZE) { oiw_7c020(GM_PASS); }
GM_HLE_VOID(fn_2_10E880, A(0), OIW_SIZE) { oiw_7c030(GM_PASS); }
GM_HLE_INT (fn_2_10E890, A(0), OIW_SIZE) { oiw_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_10E8F0, A(0), OIW_SIZE) { oiw_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_10E900, A(0), OIW_SIZE) { oiw_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_10E920, A(0), OIW_SIZE) { oiw_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_10E940, A(0), OIW_SIZE) { oiw_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_10E960, A(0), OIW_SIZE) { oiw_7c110(GM_PASS); }
GM_HLE_VOID(fn_2_10E970, A(0), OIW_SIZE) { oiw_7c120(GM_PASS); }
GM_HLE_VOID(fn_2_10E980, A(0), OIW_SIZE) { oiw_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj13)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-13.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O13_SCRATCH          0x80380000u
#define O13_SCRATCH_LEN      0x2000
#define O13_S_PTR            (O13_SCRATCH + 0x1FF0)
#define O13_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O13_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O13_LOWMEM_LEN       0x20000
static const gm_test_t o13_tests[] = {
    GM_TEST(fn_2_FF1A0, 0, "ii"), GM_TEST(fn_2_FF240, 0, ""), GM_TEST(fn_2_FF250, 0, ""), GM_TEST(fn_2_FF260, 0, ""),
    GM_TEST(fn_2_FF270, 0, "i"), GM_TEST(fn_2_FF710, 0, ""), GM_TEST(fn_2_FF720, 0, ""), GM_TEST(fn_2_FF730, 0, ""),
    GM_TEST(fn_2_FF740, 0, ""), GM_TEST(fn_2_FF7E0, 0, ""), GM_TEST(fn_2_100154, 0, ""), GM_TEST(fn_2_100160, 0, ""),
    GM_TEST(fn_2_100170, 0, ""), GM_TEST(fn_2_100180, 0, ""), GM_TEST(fn_2_1001F0, 0, ""), GM_TEST(fn_2_100490, 0, ""),
    GM_TEST(fn_2_1007B0, 0, ""), GM_TEST(fn_2_1007C0, 0, ""), GM_TEST(fn_2_101120, 0, ""), GM_TEST(fn_2_101230, 0, ""),
    GM_TEST(fn_2_101260, 0, ""), GM_TEST(fn_2_101B70, 0, "ii"), GM_TEST(fn_2_101BB0, 0, "ii"), GM_TEST(fn_2_102200, 0, ""),
    GM_TEST(fn_2_102210, 0, "i"), GM_TEST(fn_2_102230, 0, ""), GM_TEST(fn_2_1023F0, 0, ""), GM_TEST(fn_2_1044EC, 0, ""),
    GM_TEST(fn_2_1044F0, 0, ""), GM_TEST(fn_2_104500, 0, ""), GM_TEST(fn_2_104570, 0, ""), GM_TEST(fn_2_104580, 0, ""),
    GM_TEST(fn_2_1045D0, 0, ""), GM_TEST(fn_2_1045E0, 0, ""), GM_TEST(fn_2_104650, 0, ""), GM_TEST(fn_2_104660, 0, ""),
    GM_TEST(fn_2_104F20, 0, ""), GM_TEST(fn_2_104F30, 0, ""), GM_TEST(fn_2_104F40, 0, ""), GM_TEST(fn_2_104F50, 0, ""),
    GM_TEST(fn_2_105050, 0, ""), GM_TEST(fn_2_105060, 0, ""), GM_TEST(fn_2_105070, 0, ""), GM_TEST(fn_2_105AF0, 0, ""),
    GM_TEST(fn_2_105FD0, 0, ""), GM_TEST(fn_2_105FE0, 0, ""), GM_TEST(fn_2_1060D0, 0, ""), GM_TEST(fn_2_1063E0, 0, ""),
    GM_TEST(fn_2_106560, 0, ""), GM_TEST(fn_2_1072B0, 0, "ii"), GM_TEST(fn_2_107380, 0, ""), GM_TEST(fn_2_1074F0, 0, ""),
    GM_TEST(fn_2_1076A0, 0, ""), GM_TEST(fn_2_1076D0, 0, ""), GM_TEST(fn_2_107E10, 0, ""), GM_TEST(fn_2_107F30, 0, ""),
    GM_TEST(fn_2_107F40, 0, ""), GM_TEST(fn_2_10A5C0, 0, "P"), GM_TEST(fn_2_10A610, 0, "i"), GM_TEST(fn_2_10A690, 0, ""),
    GM_TEST(fn_2_10BAA0, 0, ""), GM_TEST(fn_2_10C130, 0, ""), GM_TEST(fn_2_10C200, 0, "i"), GM_TEST(fn_2_10C5FC, 0, ""),
    GM_TEST(fn_2_10CC10, 0, "i"), GM_TEST(fn_2_10CD80, 0, ""), GM_TEST(fn_2_10CED0, 0, ""), GM_TEST(fn_2_10D0C0, 0, ""),
    GM_TEST(fn_2_10D660, 0, ""), GM_TEST(fn_2_10D910, 0, ""), GM_TEST(fn_2_10DB40, 0, ""), GM_TEST(fn_2_10E080, 0, ""),
    GM_TEST(fn_2_10E680, 0, ""), GM_TEST(fn_2_10E690, 0, ""), GM_TEST(fn_2_10E6A0, 0, ""), GM_TEST(fn_2_10E8F0, 0, "i"),
};
static void o13_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O13_SCRATCH_LEN; a += 4)
        gm_set_u32(O13_SCRATCH + a, gm_rand() % 2 ? O13_SCRATCH + (gm_rand() % O13_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o13_arg(char k) {
    if (k == 'P') return O13_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o13_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj13")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O13_SCRATCH, O13_SCRATCH_LEN, O13_LOWMEM, O13_LOWMEM_LEN };
    const gm_selftest_t t = { "obj13", o13_tests, (int)(sizeof o13_tests / sizeof *o13_tests), 300, r, 2, o13_randomize, o13_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
