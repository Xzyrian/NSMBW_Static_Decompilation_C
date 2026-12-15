/* gm_obj_08.c - d_basesNP's stage-object units (linked 0x8081FDC0-0x8082ED6F), the profiles built
 * at 0x8081FDC0-0x8082E200: daKeronpaFire_c (KERONPA_FIRE), daKinokoLift_c (KINOKO_LIFT),
 * daKinokoLiftParent_c (KINOKO_LIFT_PARENT), daKokoopaBall_c (KOKOOPA_BALL), daKokoopaRing_c
 * (KOKOOPA_RING), daKokoopaSearchFire_c (KOKOOPA_SEARCH_FIRE), daKokoopaThreewayBlitz_c
 * (KOKOOPA_THREEWAY_BLITZ), daKoopaFire_c (KOOPA_FIRE), daKoopaJrForCastleDemo_c
 * (KOOPA_JR_FOR_CASTLE_DEMO), daKoopaShipForAirshipDemo_c (KOOPA_SHIP_FOR_AIRSHIP_DEMO),
 * daKoopaShipForCastleDemo_c (KOOPA_SHIP_FOR_CASTLE_DEMO), daLadder_c (LADDER): the game's own
 * code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_obj-08.md). Functions that were
 * in gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daKinokoLiftParent_c, daLadder_c); the virtuals by their vtable slots (fBase_c ..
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

#define KF_SIZE             1296        /* daKeronpaFire_c */
#define KL_SIZE             4960        /* daKinokoLift_c */
#define KLP_SIZE            920         /* daKinokoLiftParent_c */
#define KB_SIZE             1784        /* daKokoopaBall_c */
#define KR_SIZE             5936        /* daKokoopaRing_c */
#define KSF_SIZE            1752        /* daKokoopaSearchFire_c */
#define KTB_SIZE            984         /* daKokoopaThreewayBlitz_c */
#define KO_SIZE             1816        /* daKoopaFire_c */
#define KJFCD_SIZE          3152        /* daKoopaJrForCastleDemo_c */
#define KSFAD_SIZE          1584        /* daKoopaShipForAirshipDemo_c */
#define KSFCD_SIZE          2376        /* daKoopaShipForCastleDemo_c */
#define LA_SIZE             1320        /* daLadder_c */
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
#define AC_ANGLE_X          256         /* dBaseActor_c: mAng3_c mAngle (s16 x, y + 2, z + 4) (NSMBW-Decomp's member order) */
#define AC_ANGLE_Y          258         /* dBaseActor_c: mAngle.y (NSMBW-Decomp's member order) */
#define AC_ANGLE_Z          260         /* dBaseActor_c: mAngle.z (NSMBW-Decomp's member order) */
#define AC_SPEED_F          268         /* dBaseActor_c: float mSpeedF (NSMBW-Decomp's member order) */
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
#define KSFAD_STATE         980         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
/* the constants (r2), addresses and fields the bodies use */
#define ACTIVEPHYSICS___CT  0x8008C200u /* ActivePhysics::__ct */
#define ACTIVEPHYSICS___DT  0x8008C260u /* ActivePhysics::__dt */
#define DAPYMNG_C_MACTPLAYERINFO 0x80429CA8u /* daPyMng_c::mActPlayerInfo */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_802F04C0          0x802F04C0u /* (by use) */
#define D_8030EBB8          0x8030EBB8u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80350068          0x80350068u /* (by use) */
#define D_80357874          0x80357874u /* (by use) */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8076F3D0          0x8076F3D0u /* (by use) */
#define D_807AF4A0          0x807AF4A0u /* (by use) */
#define D_807AF4E0          0x807AF4E0u /* (by use) */
#define D_807BAE10          0x807BAE10u /* (by use) */
#define D_807C47E0          0x807C47E0u /* (by use) */
#define D_807C4830          0x807C4830u /* (by use) */
#define D_807C4890          0x807C4890u /* (by use) */
#define D_807C95E0          0x807C95E0u /* (by use) */
#define D_807D6860          0x807D6860u /* (by use) */
#define D_807E01B0          0x807E01B0u /* (by use) */
#define D_807E0220          0x807E0220u /* (by use) */
#define D_807E0270          0x807E0270u /* (by use) */
#define D_807F31E0          0x807F31E0u /* (by use) */
#define D_807F3230          0x807F3230u /* (by use) */
#define D_80827EB0          0x80827EB0u /* (by use) */
#define D_8082BE70          0x8082BE70u /* (by use) */
#define D_8082CB40          0x8082CB40u /* (by use) */
#define FN_KB_220A0         0x808220A0u /* kb_220a0 (a function pointer) */
#define FN_KB_221B0         0x808221B0u /* kb_221b0 (a function pointer) */
#define FN_KB_22230         0x80822230u /* kb_22230 (a function pointer) */
#define FN_KB_240B0         0x808240B0u /* kb_240b0 (a function pointer) */
#define FN_KL_20BC0         0x80820BC0u /* kl_20bc0 (a function pointer) */
#define F_0                 0x80938088u /* 0f */
#define F_0_00390625        0x809380C4u /* 0.00390625f */
#define F_0_00390625_82E0   0x809382E0u /* 0.00390625f */
#define F_0_00390625_835C   0x8093835Cu /* 0.00390625f */
#define F_0_1               0x809381E8u /* 0.1f */
#define F_0_125             0x80938080u /* 0.125f */
#define F_0_5               0x80938624u /* 0.5f */
#define F_0_6               0x80938358u /* 0.6f */
#define F_0_7               0x80938468u /* 0.7f */
#define F_0_80F4            0x809380F4u /* 0f */
#define F_0_81D8            0x809381D8u /* 0f */
#define F_0_82C4            0x809382C4u /* 0f */
#define F_0_8340            0x80938340u /* 0f */
#define F_0_8404            0x80938404u /* 0f */
#define F_0_9               0x80938100u /* 0.9f */
#define F_1                 0x80938084u /* 1f */
#define F_10                0x809384DCu /* 10f */
#define F_12                0x80938138u /* 12f */
#define F_16                0x809381E0u /* 16f */
#define F_1_4               0x80938464u /* 1.4f */
#define F_1_80F8            0x809380F8u /* 1f */
#define F_1_82C0            0x809382C0u /* 1f */
#define F_1_8344            0x80938344u /* 1f */
#define F_1_8410            0x80938410u /* 1f */
#define F_1_84BC            0x809384BCu /* 1f */
#define F_1_853C            0x8093853Cu /* 1f */
#define F_3                 0x80938414u /* 3f */
#define F_368               0x80938544u /* 368f */
#define F_4096              0x8093813Cu /* 4096f */
#define F_5500              0x809381B8u /* 5500f */
#define F_5500_81EC         0x809381ECu /* 5500f */
#define F_5500_8360         0x80938360u /* 5500f */
#define F_M0_5              0x80938620u /* -0.5f */
#define KB_BSS_A230         0x8099A230u /* (daKokoopaBall_c's bss, by use) */
#define KB_BSS_A23C         0x8099A23Cu /* (daKokoopaBall_c's bss, by use) */
#define KB_BSS_A268         0x8099A268u /* (daKokoopaBall_c's bss, by use) */
#define KB_DATA_1528        0x80951528u /* (daKokoopaBall_c's data, by use) */
#define KB_DATA_2EB4        0x80962EB4u /* (daKokoopaBall_c's data, by use) */
#define KB_DATA_2EC8        0x80962EC8u /* (daKokoopaBall_c's data, by use) */
#define KB_DATA_2ED4        0x80962ED4u /* (daKokoopaBall_c's data, by use) */
#define KB_DATA_3398        0x80963398u /* (daKokoopaBall_c's data, by use) */
#define KB_DATA_7C40        0x80957C40u /* (daKokoopaBall_c's data, by use) */
#define KB_PROFILE          0x80962EA8u /* the profile KOKOOPA_BALL (its build first) and the unit's data after it */
#define KB_RO_80F0          0x809380F0u /* (daKokoopaBall_c's rodata, by use) */
#define KB_RO_8100          0x80938100u /* (daKokoopaBall_c's rodata, by use) */
#define KB_SID_DOWN         0x8099A424u /* daKokoopaBall_c StateID_Down (sFStateID_c, its static init) */
#define KB_SID_MOVE         0x8099A3A4u /* daKokoopaBall_c StateID_Move (sFStateID_c, its static init) */
#define KB_VTABLE           0x80962F10u /* daKokoopaBall_c's vtable */
#define KF_BSS_A0B0         0x8099A0B0u /* (daKeronpaFire_c's bss, by use) */
#define KF_DATA_291C        0x8096291Cu /* (daKeronpaFire_c's data, by use) */
#define KF_DATA_2930        0x80962930u /* (daKeronpaFire_c's data, by use) */
#define KF_DATA_2AF8        0x80962AF8u /* (daKeronpaFire_c's data, by use) */
#define KF_PROFILE          0x80962910u /* the profile KERONPA_FIRE (its build first) and the unit's data after it */
#define KF_RO_8010          0x80938010u /* (daKeronpaFire_c's rodata, by use) */
#define KF_SID_EATIN        0x8099A140u /* daKeronpaFire_c StateID_EatIn (sFStateID_c, its static init) */
#define KF_SID_FOLLOW       0x8099A0C0u /* daKeronpaFire_c StateID_Follow (sFStateID_c, its static init) */
#define KF_SID_MOVE         0x8099A100u /* daKeronpaFire_c StateID_Move (sFStateID_c, its static init) */
#define KF_VTABLE           0x80962948u /* daKeronpaFire_c's vtable */
#define KJFCD_BSS_A7A0      0x8099A7A0u /* (daKoopaJrForCastleDemo_c's bss, by use) */
#define KJFCD_DATA_4044     0x80964044u /* (daKoopaJrForCastleDemo_c's data, by use) */
#define KJFCD_DATA_404C     0x8096404Cu /* (daKoopaJrForCastleDemo_c's data, by use) */
#define KJFCD_DATA_4058     0x80964058u /* (daKoopaJrForCastleDemo_c's data, by use) */
#define KJFCD_DATA_4060     0x80964060u /* (daKoopaJrForCastleDemo_c's data, by use) */
#define KJFCD_DATA_4080     0x80964080u /* (daKoopaJrForCastleDemo_c's data, by use) */
#define KJFCD_DATA_4088     0x80964088u /* (daKoopaJrForCastleDemo_c's data, by use) */
#define KJFCD_DATA_470C     0x8096470Cu /* (daKoopaJrForCastleDemo_c's data, by use) */
#define KJFCD_DATA_4740     0x80964740u /* (daKoopaJrForCastleDemo_c's data, by use) */
#define KJFCD_PROFILE       0x80964038u /* the profile KOOPA_JR_FOR_CASTLE_DEMO (its build first) and the unit's data after it */
#define KJFCD_RO_8388       0x80938388u /* (daKoopaJrForCastleDemo_c's rodata, by use) */
#define KJFCD_SID_ANGRY     0x8099A8F0u /* daKoopaJrForCastleDemo_c StateID_Angry (sFStateID_c, its static init) */
#define KJFCD_SID_FALLDOWN  0x8099A930u /* daKoopaJrForCastleDemo_c StateID_FallDown (sFStateID_c, its static init) */
#define KJFCD_SID_JUMPONSHIP 0x8099A830u /* daKoopaJrForCastleDemo_c StateID_JumpOnShip (sFStateID_c, its static init) */
#define KJFCD_SID_PROVOCATEONSHIP 0x8099A870u /* daKoopaJrForCastleDemo_c StateID_ProvocateOnShip (sFStateID_c, its static init) */
#define KJFCD_VTABLE        0x80964090u /* daKoopaJrForCastleDemo_c's vtable */
#define KLP_VTABLE          0x80962DD4u /* daKinokoLiftParent_c's vtable */
#define KL_BSS_A170         0x8099A170u /* (daKinokoLift_c's bss, by use) */
#define KL_DATA_2C20        0x80962C20u /* (daKinokoLift_c's data, by use) */
#define KL_DATA_2C40        0x80962C40u /* (daKinokoLift_c's data, by use) */
#define KL_DATA_2C60        0x80962C60u /* (daKinokoLift_c's data, by use) */
#define KL_DATA_2D94        0x80962D94u /* (daKinokoLift_c's data, by use) */
#define KL_PROFILE          0x80962B30u /* the profile KINOKO_LIFT (its build first) and the unit's data after it */
#define KL_RO_80A8          0x809380A8u /* (daKinokoLift_c's rodata, by use) */
#define KL_SID_MOVE         0x8099A180u /* daKinokoLift_c StateID_Move (sFStateID_c, its static init) */
#define KL_SID_SEARCHID     0x8099A1C0u /* daKinokoLift_c StateID_SearchID (sFStateID_c, its static init) */
#define KL_VTABLE           0x80962B40u /* daKinokoLift_c's vtable */
#define KO_BSS_A698         0x8099A698u /* (daKoopaFire_c's bss, by use) */
#define KO_BSS_AA2C         0x8099AA2Cu /* (daKoopaFire_c's bss, by use) */
#define KO_BSS_AA6C         0x8099AA6Cu /* (daKoopaFire_c's bss, by use) */
#define KO_DATA_3C60        0x80963C60u /* (daKoopaFire_c's data, by use) */
#define KO_DATA_3CB0        0x80963CB0u /* (daKoopaFire_c's data, by use) */
#define KO_DATA_3CC0        0x80963CC0u /* (daKoopaFire_c's data, by use) */
#define KO_DATA_3D08        0x80963D08u /* (daKoopaFire_c's data, by use) */
#define KO_DATA_3FD0        0x80963FD0u /* (daKoopaFire_c's data, by use) */
#define KO_DATA_5418        0x80965418u /* (daKoopaFire_c's data, by use) */
#define KO_PROFILE          0x80963C30u /* the profile KOOPA_FIRE (its build first) and the unit's data after it */
#define KO_RO_8340          0x80938340u /* (daKoopaFire_c's rodata, by use) */
#define KO_SID_HIT          0x8099A764u /* daKoopaFire_c StateID_Hit (sFStateID_c, its static init) */
#define KO_SID_MOVE         0x8099A6E4u /* daKoopaFire_c StateID_Move (sFStateID_c, its static init) */
#define KO_SID_WAIT         0x8099A6A4u /* daKoopaFire_c StateID_Wait (sFStateID_c, its static init) */
#define KO_VTABLE           0x80963D58u /* daKoopaFire_c's vtable */
#define KR_BSS_A498         0x8099A498u /* (daKokoopaRing_c's bss, by use) */
#define KR_DATA_34B0        0x809634B0u /* (daKokoopaRing_c's data, by use) */
#define KR_DATA_3778        0x80963778u /* (daKokoopaRing_c's data, by use) */
#define KR_PROFILE          0x80963418u /* the profile KOKOOPA_RING (its build first) and the unit's data after it */
#define KR_RO_81D8          0x809381D8u /* (daKokoopaRing_c's rodata, by use) */
#define KR_RO_820C          0x8093820Cu /* (daKokoopaRing_c's rodata, by use) */
#define KR_SID_MOVE         0x8099A4E8u /* daKokoopaRing_c StateID_Move (sFStateID_c, its static init) */
#define KR_SID_WAIT         0x8099A4A8u /* daKokoopaRing_c StateID_Wait (sFStateID_c, its static init) */
#define KR_VTABLE           0x80963510u /* daKokoopaRing_c's vtable */
#define KSFAD_BSS_A960      0x8099A960u /* (daKoopaShipForAirshipDemo_c's bss, by use) */
#define KSFAD_DATA_3A84     0x80953A84u /* (daKoopaShipForAirshipDemo_c's data, by use) */
#define KSFAD_DATA_4784     0x80964784u /* (daKoopaShipForAirshipDemo_c's data, by use) */
#define KSFAD_DATA_4AB8     0x80964AB8u /* (daKoopaShipForAirshipDemo_c's data, by use) */
#define KSFAD_DATA_B628     0x8095B628u /* (daKoopaShipForAirshipDemo_c's data, by use) */
#define KSFAD_DATA_B638     0x8095B638u /* (daKoopaShipForAirshipDemo_c's data, by use) */
#define KSFAD_DATA_B678     0x8095B678u /* (daKoopaShipForAirshipDemo_c's data, by use) */
#define KSFAD_DATA_B6B8     0x8095B6B8u /* (daKoopaShipForAirshipDemo_c's data, by use) */
#define KSFAD_DATA_B6E8     0x8095B6E8u /* (daKoopaShipForAirshipDemo_c's data, by use) */
#define KSFAD_DATA_B718     0x8095B718u /* (daKoopaShipForAirshipDemo_c's data, by use) */
#define KSFAD_DATA_B730     0x8095B730u /* (daKoopaShipForAirshipDemo_c's data, by use) */
#define KSFAD_PROFILE       0x80964778u /* the profile KOOPA_SHIP_FOR_AIRSHIP_DEMO (its build first) and the unit's data after it */
#define KSFAD_RO_84B8       0x809384B8u /* (daKoopaShipForAirshipDemo_c's rodata, by use) */
#define KSFAD_SID_DEMOWAIT  0x8099A970u /* daKoopaShipForAirshipDemo_c StateID_DemoWait (sFStateID_c, its static init) */
#define KSFAD_VTABLE        0x809647ACu /* daKoopaShipForAirshipDemo_c's vtable */
#define KSFCD_BSS_A9A0      0x8099A9A0u /* (daKoopaShipForCastleDemo_c's bss, by use) */
#define KSFCD_DATA_1528     0x80951528u /* (daKoopaShipForCastleDemo_c's data, by use) */
#define KSFCD_DATA_3A84     0x80953A84u /* (daKoopaShipForCastleDemo_c's data, by use) */
#define KSFCD_DATA_4AFC     0x80964AFCu /* (daKoopaShipForCastleDemo_c's data, by use) */
#define KSFCD_DATA_4B10     0x80964B10u /* (daKoopaShipForCastleDemo_c's data, by use) */
#define KSFCD_DATA_4B1C     0x80964B1Cu /* (daKoopaShipForCastleDemo_c's data, by use) */
#define KSFCD_DATA_4B2C     0x80964B2Cu /* (daKoopaShipForCastleDemo_c's data, by use) */
#define KSFCD_DATA_4ED4     0x80964ED4u /* (daKoopaShipForCastleDemo_c's data, by use) */
#define KSFCD_DATA_B628     0x8095B628u /* (daKoopaShipForCastleDemo_c's data, by use) */
#define KSFCD_PROFILE       0x80964AF0u /* the profile KOOPA_SHIP_FOR_CASTLE_DEMO (its build first) and the unit's data after it */
#define KSFCD_RO_84E8       0x809384E8u /* (daKoopaShipForCastleDemo_c's rodata, by use) */
#define KSFCD_SID_DEMOESCAPE 0x8099A9ECu /* daKoopaShipForCastleDemo_c StateID_DemoEscape (sFStateID_c, its static init) */
#define KSFCD_SID_DEMOWAIT  0x8099A9ACu /* daKoopaShipForCastleDemo_c StateID_DemoWait (sFStateID_c, its static init) */
#define KSFCD_VTABLE        0x80964B38u /* daKoopaShipForCastleDemo_c's vtable */
#define KSF_BSS_A558        0x8099A558u /* (daKokoopaSearchFire_c's bss, by use) */
#define KSF_DATA_37E8       0x809637E8u /* (daKokoopaSearchFire_c's data, by use) */
#define KSF_DATA_37F8       0x809637F8u /* (daKokoopaSearchFire_c's data, by use) */
#define KSF_DATA_3808       0x80963808u /* (daKokoopaSearchFire_c's data, by use) */
#define KSF_DATA_3824       0x80963824u /* (daKokoopaSearchFire_c's data, by use) */
#define KSF_DATA_3838       0x80963838u /* (daKokoopaSearchFire_c's data, by use) */
#define KSF_DATA_384C       0x8096384Cu /* (daKokoopaSearchFire_c's data, by use) */
#define KSF_DATA_3864       0x80963864u /* (daKokoopaSearchFire_c's data, by use) */
#define KSF_DATA_3A8C       0x80963A8Cu /* (daKokoopaSearchFire_c's data, by use) */
#define KSF_PROFILE         0x809637B0u /* the profile KOKOOPA_SEARCH_FIRE (its build first) and the unit's data after it */
#define KSF_RO_8278         0x80938278u /* (daKokoopaSearchFire_c's rodata, by use) */
#define KSF_SID_HIT         0x8099A5E8u /* daKokoopaSearchFire_c StateID_Hit (sFStateID_c, its static init) */
#define KSF_SID_MOVE        0x8099A5A8u /* daKokoopaSearchFire_c StateID_Move (sFStateID_c, its static init) */
#define KSF_SID_VANISH      0x8099A628u /* daKokoopaSearchFire_c StateID_Vanish (sFStateID_c, its static init) */
#define KSF_SID_WAIT        0x8099A568u /* daKokoopaSearchFire_c StateID_Wait (sFStateID_c, its static init) */
#define KSF_VTABLE          0x80963880u /* daKokoopaSearchFire_c's vtable */
#define KTB_BSS_A658        0x8099A658u /* (daKokoopaThreewayBlitz_c's bss, by use) */
#define KTB_DATA_3BFC       0x80963BFCu /* (daKokoopaThreewayBlitz_c's data, by use) */
#define KTB_PROFILE         0x80963AC0u /* the profile KOKOOPA_THREEWAY_BLITZ (its build first) and the unit's data after it */
#define KTB_RO_82F8         0x809382F8u /* (daKokoopaThreewayBlitz_c's rodata, by use) */
#define KTB_SID_MOVE        0x8099A668u /* daKokoopaThreewayBlitz_c StateID_Move (sFStateID_c, its static init) */
#define KTB_VTABLE          0x80963AD0u /* daKokoopaThreewayBlitz_c's vtable */
#define LA_DATA_4FF0        0x80964FF0u /* (daLadder_c's data, by use) */
#define LA_DATA_5008        0x80965008u /* (daLadder_c's data, by use) */
#define LA_DATA_50E8        0x809650E8u /* (daLadder_c's data, by use) */
#define LA_MEMBER_VT_5100   0x80965100u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define LA_MEMBER_VT_5110   0x80965110u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define LA_RO_8550          0x80938550u /* (daLadder_c's rodata, by use) */
#define LA_RO_8598          0x80938598u /* (daLadder_c's rodata, by use) */
#define LA_RO_85EC          0x809385ECu /* (daLadder_c's rodata, by use) */
#define LA_VTABLE           0x80965010u /* daLadder_c's vtable */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define STANDONTOPCOLLIDER___CT 0x800DB130u /* StandOnTopCollider::__ct */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */

/* 0x8081FDC0: the profile's build (KERONPA_FIRE): new daKeronpaFire_c, its constructor inlined (the vtable 0x80962948) */
static void kf_build(GM_CTX) {
    I2_FN(0x8081FDC0u);
    R(3) = 1296;
    BL(0x8081FDDCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8081FDECu, __ct__13dActorState_cFv_80066FC0);
        NV_R(30, R(31) + 988);
        R(3) = KF_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(3) = R(30);
        BL(0x8081FE04u, hle___ct__Q23EGG6EffectFv);
        R(0) = 0;
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(30) + 0, R(3));
        gm_set_u32(R(30) + 276, R(0));
        gm_set_u32(R(30) + 280, R(0));
        gm_set_u8(R(30) + 284, (uint8_t)R(0));
        gm_set_u8(R(30) + 285, (uint8_t)R(0));
        gm_set_u32(R(30) + 288, R(0));
        gm_set_u32(R(30) + 292, R(0));
        gm_set_u8(R(31) + 1291, (uint8_t)R(0));
    }
    R(3) = R(31);
}

/* 0x8081FE50: not read further (by use): calls fn_80096300, kf_1ffc0; fields + 4 */
static void kf_1fe50(GM_CTX) {
    I2_FN(0x8081FE50u);
    NV_R(29, R(4));
    NV_R(31, gm_u32(R(4) + 4));
    R(4) = gm_u8(R(31) + 908);
    R(0) = R(4) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        NV_R(30, gm_u32(R(3) + 4));
        LFS(1, R(30) + 176);
        BL(0x8081FE90u, hle_fn_80096300);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x8081FEACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(30) + 1291);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(30);
                    R(4) = R(30) + 172;
                    BL(0x8081FECCu, hle_fn_2_B2810);
                }
            } else {
                R(0) = gm_u8(R(29) + 44);
                if (CMPU(R(0), 0x1u) != 0) {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(4) = R(30);
                    R(5) = 0;
                    R(12) = gm_u32(R(12) + 1012);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8081FEF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x8081FF20: not read further (by use): calls screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc, outOfZone__13dStageActor_cF7Point3dPfUc; fields + 841 */
static void kf_1ff20(GM_CTX) {
    I2_FN(0x8081FF20u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 8;
    NV_R(31, KF_RO_8010);
    NV_R(30, R(3));
    LFS(1, R(31) + 104);
    R(4) = R(31) + 88;
    LFS(0, R(31) + 108);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(3) + 841);
    R(3) = R(3) + AC_POS_X;
    BL(0x8081FF6Cu, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
    if (CMPS(R(3), 0) == 0) {
        R(6) = gm_u8(R(30) + 841);
        R(3) = R(30);
        R(4) = R(30) + AC_POS_X;
        R(5) = R(31) + 88;
        BL(0x8081FF88u, hle_outOfZone__13dStageActor_cF7Point3dPfUc);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x8081FFC0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, Delete__7fBase_cFv (by use) */
static void kf_playSound_ffc0(GM_CTX) {
    I2_FN(0x8081FFC0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x8081FFF0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 616;
    R(6) = 0;
    BL(0x80820004u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(5) = R(30);
    R(3) = KF_DATA_291C;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80820020u, createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0);
    R(3) = R(29);
    BL(0x80820028u, hle_Delete__7fBase_cFv);
}

/* 0x80820050: not read further (by use): no calls; fields + 268 */
static void kf_20050(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(2, R(3) + AC_SPEED_F);
    LFS(1, F_0_125);
    LFS(0, F_1);
    FS(1, F(2) - F(1));
    STFS(R(3) + AC_SPEED_F, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 0))) return;
    STFS(R(3) + AC_SPEED_F, 0);
}

/* 0x80820080: daKeronpaFire_c::setEatTongue (vtable 0x80962948 + 0x80) */
static void kf_setEatTongue(GM_CTX) {
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = KF_SID_EATIN;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808200A0: daKeronpaFire_c::create (vtable 0x80962948 + 0x8) */
static void kf_create(GM_CTX) {
    I2_FN(0x808200A0u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = 0;
    NV_R(31, KF_RO_8010);
    NV_R(30, R(3));
    LFS(0, R(31) + 116);
    R(4) = R(30);
    STFS(R(3) + AC_SCALE_X, 0);
    R(5) = R(31) + 36;
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(3) = R(3) + 492;
    BL(0x808200E8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 0;
    BL(0x808200F8u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80820100u, hle_ActivePhysics_AddToList);
    R(0) = 0;
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(30) + 916);
    R(4) = KF_SID_FOLLOW;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80820124u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80820140: daKeronpaFire_c::execute (vtable 0x80962948 + 0x20) */
static void kf_execute(GM_CTX) {
    I2_FN(0x80820140u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80820168u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082017Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KF_SID_MOVE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80820194u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x808201ACu, hle_fn_2_B2770);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x808201BCu, hle_Delete__7fBase_cFv);
        }
    }
    R(0) = gm_u8(R(31) + 11);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + 988);
        R(3) = R(31) + 988;
        R(6) = R(31) + AC_POS_X;
        R(12) = gm_u32(R(12) + 160);
        R(4) = KF_DATA_2930;
        R(8) = R(31) + AC_SCALE_X;
        R(5) = 0;
        R(7) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x808201F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80820210: daKeronpaFire_c::initializeState_Follow (its StateID's, sinit) */
static void kf_initializeState_Follow(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80820230: daKeronpaFire_c::finalizeState_Follow (its StateID's, sinit) */
static void kf_finalizeState_Follow(GM_CTX) {
    return;
}

/* 0x80820240: daKeronpaFire_c::executeState_Follow (its StateID's, sinit) */
static void kf_executeState_Follow(GM_CTX) {
    I2_FN(0x80820240u);
    gptr sp = gm_frame_sp;
    NV_R(31, KF_RO_8010);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1288);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082027Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0;
        R(0) = 1;
        gm_set_u8(R(30) + 1288, (uint8_t)R(3));
        gm_set_u8(R(30) + 1290, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(30) + 1290);
    if (CMPS(R(0), 0) != 0) {
        LFS(2, R(30) + AC_SCALE_X);
        LFS(1, R(31) + 124);
        LFS(0, R(31) + 120);
        FS(2, F(2) + F(1));
        if (wm_fle(GM_PASS, 2, 0)) {
            FU(2) = FU(0);
            R(0) = 0;
            gm_set_u8(R(30) + 1290, (uint8_t)R(0));
        }
        STFS(R(30) + AC_SCALE_X, 2);
        STFS(R(30) + AC_SCALE_Y, 2);
        STFS(R(30) + AC_SCALE_Z, 2);
    }
    R(3) = (int16_t)ld16(base, (R(30) + 1286));
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(3) + 2048;
        R(0) = (int16_t)R(3);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(31) + 116);
            R(3) = 0;
            STFS(R(30) + AC_SCALE_X, 0);
            STFS(R(30) + AC_SCALE_Y, 0);
            STFS(R(30) + AC_SCALE_Z, 0);
        }
        st16(base, (R(30) + 1286), R(3));
    }
    R(0) = gm_u8(R(30) + 1289);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        R(3) = 2048;
        gm_set_u8(R(30) + 1289, (uint8_t)R(0));
        st16(base, (R(30) + 1286), R(3));
    }
    R(0) = (int16_t)R(3);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        st16(base, sp + 8, R(3));
        R(3) = sp + 8;
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 128);
        FS(1, F(0) * F(1));
        BL(0x80820338u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(2, R(31) + 132);
        LFS(0, R(31) + 116);
        FS(1, F(1) * F(2));
        FS(1, F(1) + F(0));
        STFS(R(30) + AC_SCALE_X, 1);
        STFS(R(30) + AC_SCALE_Y, 1);
        STFS(R(30) + AC_SCALE_Z, 1);
    }
    R(0) = gm_u8(R(30) + 1291);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KF_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8082037Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808203A0: daKeronpaFire_c::initializeState_Move (its StateID's, sinit) */
static void kf_initializeState_Move(GM_CTX) {
    I2_FN(0x808203A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, KF_RO_8010);
    LFS(1, R(31) + 120);
    NV_R(29, R(3));
    LFS(0, R(31) + 136);
    STFS(R(3) + AC_SCALE_X, 1);
    STFS(R(3) + AC_SCALE_Y, 1);
    STFS(R(3) + AC_SCALE_Z, 1);
    STFS(R(3) + 984, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 156);
    ctx->ctr = R(12);
    { ctx->lr = 0x808203ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + AC_PROPERTIES);
    R(3) = sp + 10;
    NV_R(30, (int16_t)ld16(base, (R(29) + 1284)));
    R(0) = R(0) | 0x80u;
    gm_set_u32(R(29) + AC_PROPERTIES, R(0));
    st16(base, sp + 10, R(30));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 128);
    FS(1, F(0) * F(1));
    BL(0x80820414u, hle_SinFIdx__Q24nw4r4mathFf);
    STFS(R(29) + 980, 1);
    R(3) = sp + 8;
    st16(base, sp + 8, R(30));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 128);
    FS(1, F(0) * F(1));
    BL(0x80820430u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 140);
    R(3) = 1;
    R(0) = 4;
    STFS(R(29) + 976, 1);
    STFS(R(29) + AC_SPEED_F, 0);
    gm_set_u8(R(29) + 1292, (uint8_t)R(3));
    gm_set_u8(R(29) + 877, (uint8_t)R(0));
}

/* 0x80820470: daKeronpaFire_c::finalizeState_Move (its StateID's, sinit) */
static void kf_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80820480: daKeronpaFire_c::executeState_Move (its StateID's, sinit) */
static void kf_executeState_Move(GM_CTX) {
    I2_FN(0x80820480u);
    gptr sp = gm_frame_sp;
    NV_R(31, KF_RO_8010);
    NV_R(30, R(3));
    BL(0x808204A4u, hle_fn_2_B28A0);
    LFS(4, R(30) + AC_SPEED_F);
    LFS(1, R(30) + 976);
    LFS(0, R(30) + 980);
    FS(3, F(4) * F(1));
    LFS(2, R(30) + AC_POS_X);
    FS(1, F(4) * F(0));
    LFS(0, R(30) + AC_POS_Y);
    R(0) = gm_u8(R(30) + 1292);
    FS(2, F(2) + F(3));
    FS(0, F(0) + F(1));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(30) + AC_POS_X, 2);
    STFS(R(30) + AC_POS_Y, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(30) + 984);
        LFS(1, R(31) + 144);
        LFS(0, R(31) + 120);
        FS(2, F(2) + F(1));
        LFS(1, R(30) + AC_SCALE_X);
        STFS(R(30) + 984, 2);
        cr_fcmp(ctx, 0, F(2), F(0));
        FS(1, F(1) + F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 116);
            if (wm_fle(GM_PASS, 1, 0)) {
                FU(1) = FU(0);
                R(0) = 0;
                gm_set_u8(R(30) + 1292, (uint8_t)R(0));
            }
        }
        STFS(R(30) + AC_SCALE_X, 1);
        STFS(R(30) + AC_SCALE_Y, 1);
        STFS(R(30) + AC_SCALE_Z, 1);
    }
    LFS(0, R(30) + AC_POS_Z);
    R(3) = R(30) + 492;
    LFS(1, R(30) + AC_POS_Y);
    LFS(2, R(30) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x8082054Cu, checkFoot__5dBc_cFv_8006DB30);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x80820560u, hle_fn_2_B2810);
    }
}

/* 0x80820580: daKeronpaFire_c::initializeState_EatIn (its StateID's, sinit) */
static void kf_initializeState_EatIn(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80820590: daKeronpaFire_c::finalizeState_EatIn (its StateID's, sinit) */
static void kf_finalizeState_EatIn(GM_CTX) {
    return;
}

/* 0x808205A0: daKeronpaFire_c::executeState_EatIn (its StateID's, sinit) */
static void kf_executeState_EatIn(GM_CTX) {
    return;
}

/* 0x808205B0: daKeronpaFire_c::dtor (vtable 0x80962948 + 0x48) */
static void kf_dtor(GM_CTX) {
    I2_FN(0x808205B0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x3DCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x808205F4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80820608u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x80820614u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80820624u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80820650: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kf_sinit(GM_CTX) {
    I2_FN(0x80820650u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, KF_PROFILE);
    R(3) = R(29) + 280;
    NV_R(27, gm_u32(R(29) + 280));
    R(6) = R(29) + 292;
    R(5) = R(29) + 304;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, KF_BSS_A0B0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 392;
    R(10) = gm_u32(R(29) + 292);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 304);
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
    BL(0x808206D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, KF_DATA_2AF8);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80820000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 2256;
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
    BL(0x8082073Cu, __register_global_object_8076D820);
    R(3) = R(29) + 316;
    R(6) = R(29) + 328;
    R(5) = R(29) + 340;
    NV_R(27, gm_u32(R(29) + 316));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 328);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 340);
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
    BL(0x8082079Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 2256;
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
    BL(0x808207F8u, __register_global_object_8076D820);
    R(3) = R(29) + 352;
    R(6) = R(29) + 364;
    R(5) = R(29) + 376;
    NV_R(27, gm_u32(R(29) + 352));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 456;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 364);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 376);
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
    BL(0x80820858u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 2256;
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
    BL(0x808208B4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80820A50: the profile's build (KINOKO_LIFT): new daKinokoLift_c, its constructor inlined (the vtable 0x80962B40) */
static void kl_build(GM_CTX) {
    I2_FN(0x80820A50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 4960;
    BL(0x80820A6Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80820A7Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(27) + 980;
        R(4) = KL_VTABLE;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x80820A90u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(27) + 1008;
        R(6) = 96;
        R(4) = STANDONTOPCOLLIDER___CT;
        R(5) = D_807D6860;
        R(7) = 3;
        BL(0x80820AB0u, __construct_array_802DC9A0);
        NV_R(26, R(27) + 1320);
        NV_R(30, 0);
        gm_set_u32(R(27) + 1316, R(30));
        R(3) = R(26);
        BL(0x80820AC4u, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(28, 0x80820000u);
        R(3) = KL_DATA_2C60;
        gm_set_u32(R(26) + 0, R(3));
        R(0) = -1;
        NV_R(29, 0x80820000u);
        gm_set_u32(R(26) + 40, R(0));
        R(0) = 255;
        R(3) = R(26) + 48;
        R(4) = R(28) + 2992;
        gm_set_u32(R(26) + 44, R(0));
        R(5) = R(29) + 3008;
        R(6) = 12;
        R(7) = 256;
        BL(0x80820B00u, __construct_array_802DC9A0);
        st16(base, (R(26) + 3124), R(30));
        R(3) = KL_DATA_2C40;
        NV_R(30, 0x807C0000u);
        NV_R(31, 0x80770000u);
        gm_set_u32(R(26) + 0, R(3));
        R(3) = R(26) + 3128;
        R(4) = R(30) - 20976;
        R(5) = R(31) - 3120;
        R(6) = 8;
        R(7) = 9;
        BL(0x80820B30u, __construct_array_802DC9A0);
        R(3) = R(26) + 3232;
        R(4) = KL_DATA_2C20;
        gm_set_u32(R(26) + 0, R(4));
        R(4) = R(28) + 2992;
        R(5) = R(29) + 3008;
        R(6) = 12;
        R(7) = 9;
        BL(0x80820B54u, __construct_array_802DC9A0);
        R(3) = R(26) + 3340;
        R(4) = R(30) - 20976;
        R(5) = R(31) - 3120;
        R(6) = 8;
        R(7) = 3;
        BL(0x80820B6Cu, __construct_array_802DC9A0);
        R(3) = R(27) + 4692;
        R(6) = 64;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(7) = 3;
        BL(0x80820B8Cu, __construct_array_802DC9A0);
    }
    R(11) = sp + 32;
    R(3) = R(27);
}

/* 0x80820BB0: (empty; no StateID or vtable here refers to it) (by use) */
static void kl_noop_20bb0(GM_CTX) {
    return;
}

/* 0x80820BC0: not read further (by use): calls __dl__FPv */
static void kl_20bc0(GM_CTX) {
    I2_FN(0x80820BC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80820BE8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80820C00: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80962C60) (by use) */
static void kl_stateIf2C60_dtor(GM_CTX) {
    I2_FN(0x80820C00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 12;
    R(4) = FN_KL_20BC0;
    R(6) = 256;
    R(3) = R(3) + 48;
    BL(0x80820C3Cu, __destroy_arr_802DCA98);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80820C54u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80820C64u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80820C80: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80962C40) (by use) */
static void kl_stateIf2C40_dtor(GM_CTX) {
    I2_FN(0x80820C80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 8;
    R(4) = D_8076F3D0;
    R(6) = 9;
    R(3) = R(3) + 3128;
    BL(0x80820CBCu, __destroy_arr_802DCA98);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 48;
        R(4) = FN_KL_20BC0;
        R(5) = 12;
        R(6) = 256;
        BL(0x80820CDCu, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x80820CF4u, hle___dt__Q23m3d9scnLeaf_cFv);
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80820D04u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80820D20: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80962C20) (by use) */
static void kl_stateIf2C20_dtor(GM_CTX) {
    I2_FN(0x80820D20u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    NV_R(30, 0x80770000u);
    R(5) = 8;
    R(4) = R(30) - 3120;
    R(6) = 3;
    R(3) = R(3) + 3340;
    BL(0x80820D64u, __destroy_arr_802DCA98);
    NV_R(31, 0x80820000u);
    R(3) = R(28) + 3232;
    R(4) = R(31) + 3008;
    R(5) = 12;
    R(6) = 9;
    BL(0x80820D7Cu, __destroy_arr_802DCA98);
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(28) + 3128;
        R(4) = R(30) - 3120;
        R(5) = 8;
        R(6) = 9;
        BL(0x80820D98u, __destroy_arr_802DCA98);
        if (CMPS(R(28), 0) != 0) {
            R(3) = R(28) + 48;
            R(4) = R(31) + 3008;
            R(5) = 12;
            R(6) = 256;
            BL(0x80820DB4u, __destroy_arr_802DCA98);
            if (CMPS(R(28), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(28);
                    R(4) = 0;
                    BL(0x80820DCCu, hle___dt__Q23m3d9scnLeaf_cFv);
                }
            }
        }
    }
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x80820DDCu, __dl__FPv_802B9280);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80820E00: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 1072, + 1168, + 1264, + 4940, + 4944 */
static void kl_20e00(GM_CTX) {
    I2_FN(0x80820E00u);
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 0);
    R(6) = sp + 10;
    LFS(0, R(4) + 4);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    LFS(30, R(3) + 4940);
    STFS(R(3) + 1092, 30);
    STFS(R(3) + 1084, 1);
    STFS(R(3) + 1088, 0);
    st16(base, (R(3) + 1072), R(5));
    st16(base, sp + 10, R(5));
    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80940000u);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80820E70u, hle_CosFIdx__Q24nw4r4mathFf);
    st16(base, sp + 8, R(30));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 32572);
    FS(1, F(0) * F(1));
    BL(0x80820E8Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(28) + 4944);
    R(3) = R(30) - 8192;
    R(0) = R(30) + 8192;
    FS(9, F(30) * F(1));
    FU(8) = FU(0) ^ 0x8000000000000000ull;
    LFS(5, R(29) + 0);
    FS(6, F(0) * F(31));
    LFS(3, R(29) + 4);
    FS(4, F(0) * F(1));
    FS(2, F(8) * F(31));
    FS(0, F(8) * F(1));
    st16(base, (R(28) + 1168), R(3));
    FS(7, F(30) * F(31));
    FS(8, F(6) - F(9));
    st16(base, (R(28) + 1264), R(0));
    FS(1, F(2) - F(9));
    FS(6, F(4) + F(7));
    FS(4, F(8) + F(5));
    FS(1, F(1) + F(5));
    FS(2, F(6) + F(3));
    STFS(R(28) + 1180, 4);
    FS(0, F(0) + F(7));
    STFS(R(28) + 1184, 2);
    FS(0, F(0) + F(3));
    STFS(R(28) + 1276, 1);
    STFS(R(28) + 1280, 0);
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[30].u = ld64(base, ea_); }
    NV_R(31, gm_u32(sp + 44));
    NV_R(30, gm_u32(sp + 40));
    NV_R(29, gm_u32(sp + 36));
    NV_R(28, gm_u32(sp + 32));
    STFS(sp + 24, 4);
    STFS(sp + 28, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
}

/* 0x80820F40: not read further (by use): calls addToList__13BasicColliderFv */
static void kl_20f40(GM_CTX) {
    I2_FN(0x80820F40u);
    NV_R(31, R(3) + 1008);
    NV_R(30, R(3) + 1296);
    for (;;) {
        R(3) = R(31);
        BL(0x80820F64u, hle_addToList__13BasicColliderFv);
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80820F90: not read further (by use): no calls */
static void kl_20f90(GM_CTX) {
    I2_FN(0x80820F90u);
    NV_R(31, R(3) + 1008);
    NV_R(30, R(3) + 1296);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80820FC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80820FF0: not read further (by use): calls hle_fn_800DAED0 */
static void kl_20ff0(GM_CTX) {
    I2_FN(0x80820FF0u);
    NV_R(31, R(3) + 1008);
    NV_R(30, R(3) + 1296);
    for (;;) {
        R(3) = R(31);
        BL(0x80821014u, hle_fn_800DAED0);
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80821040: not read further (by use): calls fn_8012DBE0 */
static void kl_21040(GM_CTX) {
    I2_FN(0x80821040u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(28, R(3) + 1008);
    NV_R(27, R(3) + 1296);
    NV_R(29, 0);
    NV_R(31, 1);
    for (;;) {
        NV_R(26, gm_u32(R(28) + 16));
        for (;;) {
            if (CMPS(R(26), 0) == 0) break;
            GM_LOOP();
            NV_R(30, gm_u32(R(26) + 4));
            R(0) = gm_u8(R(30) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            int skip_1 = 0;
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80821090u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(0) = (int8_t)R(0);
                if (CMPU(R(0), 0x4u) >= 0) {
                    skip_1 = 1;
                }
                if (!skip_1) {
                    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                    R(3) = R(30);
                    NV_R(29, R(29) | R(0));
                    BL(0x808210B0u, hle_fn_8012DBE0);
                    if (CMPS(R(3), 0) == 0) {
                        skip_1 = 1;
                    }
                    if (!skip_1) {
                        R(12) = gm_u32(R(3) + 96);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808210C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 0);
                        R(0) = (int8_t)R(0);
                        if (CMPU(R(0), 0x4u) >= 0) {
                            skip_1 = 1;
                        }
                        if (!skip_1) {
                            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                            NV_R(29, R(29) | R(0));
                            skip_1 = 1;
                        }
                    }
                }
            }
            if (!skip_1) {
                if (CMPU(R(0), 0x2u) == 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80821100u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        NV_R(28, R(28) + 96);
        if (CMPU(R(28), R(27)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x80821150: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, fn_800BC950, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void kl_createModel_1150(GM_CTX) {
    I2_FN(0x80821150u);
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    FU(31) = FU(2);
    FU(30) = FU(1);
    NV_R(31, R(4));
    R(4) = -1;
    NV_R(30, R(3));
    R(3) = R(3) + 980;
    R(5) = gm_u32(R(5) + 31816);
    BL(0x80821198u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    FU(1) = FU(30);
    R(5) = R(31);
    FU(2) = FU(31);
    R(3) = R(30) + 1316;
    R(4) = R(30) + 980;
    BL(0x808211B0u, fn_800BC950);
    R(3) = R(30) + 980;
    BL(0x808211B8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808211E0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void kl_211e0(GM_CTX) {
    I2_FN(0x808211E0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 570;
        BL(0x80821218u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 918);
        if (CMPU(R(31), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x80821240: not read further (by use): no calls; fields + 4950 */
static void kl_21240(GM_CTX) {
    R(6) = gm_u32(R(4) + 0);
    R(5) = 0x809A0000u;
    R(0) = ld16(base, (R(4) + 916));
    R(4) = R(5) - 24064;
    gm_set_u32(R(3) + 4904, R(6));
    st16(base, (R(3) + 4950), R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80821270: not read further (by use): calls kl_211e0, kl_21240; fields + 4956 */
static void kl_21270(GM_CTX) {
    I2_FN(0x80821270u);
    NV_R(30, R(3));
    R(3) = gm_u8(R(3) + 4956);
    BL(0x80821290u, hle_fn_2_B3A30);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x808212A8u, hle_fn_2_B3A90);
    }
    R(3) = R(31);
}

/* 0x808212D0: daKinokoLift_c::create (vtable 0x80962B40 + 0x8) */
static void kl_create(GM_CTX) {
    I2_FN(0x808212D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(5) = 0x43300000u;
    R(8) = 0;
    R(4) = rotl32(R(30), 20) & 0xFu;
    R(0) = rotl32(R(30), 16) & 0x3u;
    R(4) = R(4) + 1;
    gm_set_u32(sp + 44, R(4));
    NV_R(31, KL_RO_80A8);
    R(6) = rotl32(R(30), 3) & 0x3800u;
    gm_set_u32(sp + 40, R(5));
    R(4) = rotl32(R(30), 26) & 0xFC000000u;
    { uint32_t ea_ = (R(31) + 64); FU(3) = ld64(base, ea_); }
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFFu) != 0; R(7) = (v_ >> 20); }
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    R(4) = R(31) + 32;
    gm_set_u32(sp + 52, R(0));
    R(0) = rotl32(R(30), 16) & 0x4u;
    FS(2, F(0) - F(3));
    LFS(1, R(31) + 40);
    gm_set_u32(sp + 48, R(5));
    R(9) = R(30) & 0x200000u;
    CR0(ctx, R(9));
    LFS(4, R(4) + R(0));
    NV_R(29, R(3));
    { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
    FS(31, F(1) * F(2));
    gm_set_u32(sp + 36, R(6));
    FS(1, F(0) - F(3));
    LFS(0, R(31) + 44);
    gm_set_u32(sp + 32, R(5));
    FS(30, F(0) * F(1));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    gm_set_u32(R(3) + 4904, R(8));
    FS(0, F(0) - F(3));
    st16(base, (R(3) + 4948), R(7));
    STFS(R(3) + 4928, 0);
    STFS(R(3) + 4924, 4);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 48);
        LFS(0, R(3) + 176);
        FS(1, F(1) * F(30));
        FS(0, F(0) - F(4));
        FS(30, F(30) + F(4));
        STFS(R(3) + 4920, 1);
        STFS(R(3) + 4936, 0);
    } else {
        LFS(0, R(31) + 56);
        LFS(1, R(31) + 52);
        FS(30, F(30) + F(0));
        LFS(0, R(3) + 176);
        STFS(R(3) + 4920, 1);
        FS(0, F(0) - F(30));
        STFS(R(3) + 4936, 0);
    }
    LFS(2, R(3) + 172);
    cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
    LFS(1, R(3) + 176);
    LFS(0, R(3) + 180);
    STFS(R(3) + 4908, 2);
    STFS(R(3) + 4912, 1);
    STFS(R(3) + 4916, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = ld16(base, (R(3) + 4950));
        R(4) = sp + 18;
        LFS(29, R(3) + 4920);
        R(3) = rotl32(R(0), 1) & 0xFFFEu;
        R(3) = R(3) + 0x10000u;
        R(0) = R(3) - 32768;
        st16(base, sp + 18, R(0));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 28);
        FS(1, F(0) * F(1));
        BL(0x8082141Cu, hle_CosFIdx__Q24nw4r4mathFf);
        FS(30, F(29) * F(1));
        LFS(0, R(29) + 4924);
        FS(30, F(30) + F(29));
        FS(30, F(30) + F(0));
    }
    LFS(1, R(31) + 48);
    NV_R(27, 128);
    LFS(0, R(29) + 4936);
    R(3) = R(29) + 1296;
    FS(1, F(1) * F(30));
    R(4) = 64;
    R(5) = 32;
    R(6) = 2;
    R(7) = 2048;
    R(8) = 0;
    FS(0, F(0) + F(1));
    R(9) = 0;
    R(10) = 8;
    STFS(R(29) + 4912, 0);
    gm_set_u32(sp + 8, R(27));
    BL(0x8082146Cu, hle_fn_800DF860);
    LFS(1, R(31) + 48);
    NV_R(26, R(29) + 1008);
    LFS(0, R(31) + 44);
    R(3) = R(26);
    FS(2, F(1) * F(30));
    LFS(5, R(29) + 4912);
    LFS(3, R(29) + 176);
    FS(4, F(31) + F(0));
    LFS(0, R(31) + 40);
    R(4) = R(29);
    FS(5, F(5) - F(3));
    LFS(1, R(31) + 52);
    FS(4, F(4) - F(0));
    STFS(sp + 24, 1);
    FS(3, F(0) + F(2));
    R(6) = 1;
    STFS(sp + 28, 5);
    FU(5) = FU(4) ^ 0x8000000000000000ull;
    R(7) = 0;
    STFS(R(29) + 4940, 3);
    R(5) = (int16_t)ld16(base, (R(29) + 4952));
    STFS(R(29) + 4944, 4);
    LFS(2, sp + 28);
    BL(0x808214CCu, hle_init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d);
    R(0) = 384;
    NV_R(28, 10);
    R(3) = R(0) | 0xC00u;
    gm_set_u8(R(26) + 71, (uint8_t)R(28));
    R(0) = 8192;
    R(4) = sp + 16;
    gm_set_u32(R(26) + 60, R(3));
    st16(base, sp + 16, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 28);
    FS(1, F(0) * F(1));
    BL(0x808214FCu, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 60);
    R(4) = R(29);
    R(3) = R(26) + 96;
    R(5) = 0;
    FS(29, F(0) / F(1));
    LFS(1, R(31) + 52);
    R(6) = 1;
    R(7) = 0;
    FU(2) = FU(1);
    FU(3) = FU(1);
    FU(4) = FU(29);
    FU(5) = FU(1);
    BL(0x80821530u, hle_init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d);
    LFS(1, R(31) + 52);
    R(0) = 256;
    R(0) = R(0) | 0x800u;
    FU(5) = FU(29) ^ 0x8000000000000000ull;
    FU(2) = FU(1);
    gm_set_u8(R(26) + 167, (uint8_t)R(28));
    FU(3) = FU(1);
    R(4) = R(29);
    FU(4) = FU(1);
    gm_set_u32(R(26) + 156, R(0));
    R(3) = R(26) + 192;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    BL(0x8082156Cu, hle_init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d);
    R(0) = R(27) | 0x400u;
    gm_set_u8(R(26) + 263, (uint8_t)R(28));
    R(5) = (int16_t)ld16(base, (R(29) + 4952));
    R(3) = R(29);
    gm_set_u32(R(26) + 252, R(0));
    R(4) = sp + 24;
    BL(0x80821588u, hle_fn_2_B3650);
    R(3) = R(29);
    BL(0x80821590u, hle_fn_2_B3790);
    FU(1) = FU(31);
    STFS(R(29) + 4932, 30);
    FU(2) = FU(30);
    R(4) = ld16(base, (R(29) + 4952));
    R(3) = R(29);
    BL(0x808215A8u, hle_fn_2_B39A0);
    R(0) = rotl32(R(30), 4) & 0xFu;
    CR0(ctx, R(0));
    gm_set_u8(R(29) + 4956, (uint8_t)R(0));
    int skip_2 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x808215BCu, hle_fn_2_B3AC0);
        if (CMPS(R(3), 0) != 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = KL_SID_SEARCHID;
            ctx->ctr = R(12);
            { ctx->lr = 0x808215E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KL_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80821600u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    { uint32_t ea_ = (uint32_t)sp + 120; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 112; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[29].u = ld64(base, ea_); }
    R(11) = sp + 80;
}

/* 0x80821640: daKinokoLift_c::execute (vtable 0x80962B40 + 0x20) */
static void kl_execute(GM_CTX) {
    I2_FN(0x80821640u);
    gptr sp = gm_frame_sp;
    NV_R(31, KL_RO_80A8);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 4956);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
        BL(0x80821680u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(5) = 16;
    R(3) = 128;
    R(4) = 1;
    R(0) = 32;
    st16(base, (R(30) + 1310), R(3));
    R(3) = R(30) + 916;
    st16(base, (R(30) + 1300), R(5));
    st16(base, (R(30) + 1302), R(4));
    st16(base, (R(30) + 1306), R(0));
    st16(base, (R(30) + 1308), R(5));
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808216C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 4954);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30);
        R(4) = 1;
        BL(0x808216E0u, hle_Delete__13dStageActor_cFUc);
        R(3) = 1;
        return;
    }
    R(3) = R(30);
    BL(0x808216F0u, hle_fn_2_B3890);
    R(0) = gm_u8(R(30) + 4955);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 256;
        R(0) = 0;
        st16(base, (R(30) + 1296), R(4));
        gm_set_u8(R(30) + 4955, (uint8_t)R(0));
    } else {
        R(0) = gm_u8(R(30) + 4957);
        if (CMPU(R(3), R(0)) != 0) {
            R(0) = (int16_t)ld16(base, (R(30) + 1310));
            st16(base, (R(30) + 1296), R(0));
        }
    }
    gm_set_u8(R(30) + 4957, (uint8_t)R(3));
    R(3) = R(30) + 1296;
    BL(0x80821730u, hle_fn_800DF890);
    R(0) = gm_u32(R(30) + FB_PARAM);
    NV_R(29, ld16(base, (R(30) + 4950)));
    R(0) = R(0) & 0x200000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = rotl32(R(29), 1) & 0xFFFEu;
        LFS(31, R(30) + 4920);
        R(3) = R(3) + 0x10000u;
        R(4) = sp + 10;
        R(0) = R(3) - 32768;
        st16(base, sp + 10, R(0));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 28);
        FS(1, F(0) * F(1));
        BL(0x80821768u, hle_CosFIdx__Q24nw4r4mathFf);
        FS(4, F(31) * F(1));
        LFS(3, R(30) + 4924);
        LFS(2, R(31) + 48);
        LFS(1, R(30) + 4936);
        FS(4, F(4) + F(31));
        LFS(0, R(31) + 40);
        FS(4, F(4) + F(3));
        STFS(R(30) + 4932, 4);
        FS(2, F(2) * F(4));
        FS(1, F(1) + F(2));
        FS(0, F(0) + F(2));
        STFS(R(30) + 4912, 1);
        STFS(R(30) + 4940, 0);
    }
    st16(base, sp + 8, R(29));
    R(3) = sp + 8;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 28);
    FS(1, F(0) * F(1));
    BL(0x808217B4u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + 4928);
    R(3) = R(30);
    LFS(2, R(30) + 4912);
    R(4) = sp + 16;
    FS(3, F(0) * F(1));
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(31) + 52);
    FS(2, F(2) - F(1));
    FU(1) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 28);
    st16(base, (R(30) + 4952), R(0));
    R(5) = (int16_t)R(0);
    STFS(sp + 16, 0);
    STFS(sp + 20, 2);
    BL(0x808217F4u, hle_fn_2_B3650);
    R(3) = R(30);
    BL(0x808217FCu, hle_fn_2_B37E0);
    LFS(1, R(30) + 4932);
    R(3) = R(30) + 1316;
    R(4) = ld16(base, (R(30) + 4952));
    BL(0x8082180Cu, fn_800BCA40);
    R(3) = 1;
}

/* 0x80821840: daKinokoLift_c::draw (vtable 0x80962B40 + 0x2C) */
static void kl_draw(GM_CTX) {
    I2_FN(0x80821840u);
    R(4) = R(3) + 4908;
    R(5) = R(3) + 124;
    R(6) = (int16_t)ld16(base, (R(3) + 1298));
    R(3) = R(3) + 1316;
    BL(0x80821860u, fn_800BCA60);
    R(3) = 1;
}

/* 0x80821880: daKinokoLift_c::doDelete (vtable 0x80962B40 + 0x14) */
static void kl_doDelete(GM_CTX) {
    I2_FN(0x80821880u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80821898u, hle_fn_2_B3840);
    BL(0x8082189Cu, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1000);
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = R(31) + 1316;
        BL(0x808218B0u, fn_800BCB70);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808218D0: daKinokoLift_c::initializeState_Move (its StateID's, sinit) */
static void kl_initializeState_Move(GM_CTX) {
    return;
}

/* 0x808218E0: daKinokoLift_c::finalizeState_Move (its StateID's, sinit) */
static void kl_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808218F0: daKinokoLift_c::executeState_Move (its StateID's, sinit) */
static void kl_executeState_Move(GM_CTX) {
    R(4) = ld16(base, (R(3) + 4950));
    R(0) = ld16(base, (R(3) + 4948));
    R(0) = R(4) + R(0);
    st16(base, (R(3) + 4950), R(0));
}

/* 0x80821910: daKinokoLift_c::initializeState_SearchID (its StateID's, sinit) */
static void kl_initializeState_SearchID(GM_CTX) {
    return;
}

/* 0x80821920: daKinokoLift_c::finalizeState_SearchID (its StateID's, sinit) */
static void kl_finalizeState_SearchID(GM_CTX) {
    return;
}

/* 0x80821930: daKinokoLift_c::executeState_SearchID (its StateID's, sinit) */
static void kl_executeState_SearchID(GM_CTX) {
    hle_fn_2_B3AC0(ctx, base); return;
}

/* 0x80821940: daKinokoLift_c::initializeState_MoveChild (its StateID's, sinit) */
static void kl_initializeState_MoveChild(GM_CTX) {
    return;
}

/* 0x80821950: daKinokoLift_c::finalizeState_MoveChild (its StateID's, sinit) */
static void kl_finalizeState_MoveChild(GM_CTX) {
    return;
}

/* 0x80821960: daKinokoLift_c::executeState_MoveChild (its StateID's, sinit) */
static void kl_executeState_MoveChild(GM_CTX) {
    I2_FN(0x80821960u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 4904);
    BL(0x8082197Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = ld16(base, (R(3) + 916));
        st16(base, (R(31) + 4950), R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 4954, (uint8_t)R(0));
    }
}

/* 0x808219B0: a tail call to fn_8000D930 (no StateID or vtable here refers to it) (by use) */
static void kl_thunk_219b0(GM_CTX) {
    fn_8000D930(ctx, base); return;
}

/* 0x808219C0: a tail call to fn_8000D930 (no StateID or vtable here refers to it) (by use) */
static void kl_thunk_219c0(GM_CTX) {
    fn_8000D930(ctx, base); return;
}

/* 0x808219D0: daKinokoLift_c::dtor (vtable 0x80962B40 + 0x48) */
static void kl_dtor(GM_CTX) {
    I2_FN(0x808219D0u);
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
    { uint32_t a_ = R(3); R(30) = a_ + 0x524u; ctx->xer_ca = R(30) < a_; }
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(30); R(3) = a_ + 0xD30u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = 64;
            R(4) = D_80169D20;
            R(6) = 3;
            BL(0x80821A18u, __destroy_arr_802DCA98);
        }
        { uint32_t a_ = R(30); R(29) = a_ + 0x4u; ctx->xer_ca = R(29) < a_; }
        CR0(ctx, R(29));
        if (!CR_BIT(ctx, 2)) {
            NV_R(30, 0x80770000u);
            R(3) = R(29) + 3340;
            R(4) = R(30) - 3120;
            R(5) = 8;
            R(6) = 3;
            BL(0x80821A38u, __destroy_arr_802DCA98);
            NV_R(31, 0x80820000u);
            R(3) = R(29) + 3232;
            R(4) = R(31) + 3008;
            R(5) = 12;
            R(6) = 9;
            BL(0x80821A50u, __destroy_arr_802DCA98);
            if (CMPS(R(29), 0) != 0) {
                R(3) = R(29) + 3128;
                R(4) = R(30) - 3120;
                R(5) = 8;
                R(6) = 9;
                BL(0x80821A6Cu, __destroy_arr_802DCA98);
                if (CMPS(R(29), 0) != 0) {
                    R(3) = R(29) + 48;
                    R(4) = R(31) + 3008;
                    R(5) = 12;
                    R(6) = 256;
                    BL(0x80821A88u, __destroy_arr_802DCA98);
                    if (CMPS(R(29), 0) != 0) {
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(29);
                            R(4) = 0;
                            BL(0x80821AA0u, hle___dt__Q23m3d9scnLeaf_cFv);
                        }
                    }
                }
            }
        }
    }
    R(3) = R(27) + 1008;
    R(4) = D_807D6860;
    R(5) = 96;
    R(6) = 3;
    BL(0x80821AB8u, __destroy_arr_802DCA98);
    R(3) = R(27) + 980;
    R(4) = -1;
    BL(0x80821AC4u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(27);
    R(4) = 0;
    BL(0x80821AD0u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(28), 0) > 0) {
        R(3) = R(27);
        BL(0x80821AE0u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(11) = sp + 32;
    R(3) = R(27);
}

/* 0x80821B00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kl_sinit(GM_CTX) {
    I2_FN(0x80821B00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, KL_PROFILE);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(R(29) + 400));
    R(6) = R(29) + 412;
    R(5) = R(29) + 424;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, KL_BSS_A170);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 508;
    R(10) = gm_u32(R(29) + 412);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 424);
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
    BL(0x80821B84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, KL_DATA_2D94);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80820000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 7552;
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
    BL(0x80821BECu, __register_global_object_8076D820);
    R(3) = R(29) + 436;
    R(6) = R(29) + 448;
    R(5) = R(29) + 460;
    NV_R(27, gm_u32(R(29) + 436));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 540;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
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
    BL(0x80821C4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 7552;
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
    BL(0x80821CA8u, __register_global_object_8076D820);
    R(3) = R(29) + 472;
    R(6) = R(29) + 484;
    R(5) = R(29) + 496;
    NV_R(27, gm_u32(R(29) + 472));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 576;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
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
    BL(0x80821D08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 7552;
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
    BL(0x80821D64u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80821F00: the profile's build (KINOKO_LIFT_PARENT): new daKinokoLiftParent_c, its constructor inlined (the vtable 0x80962DD4) */
static void klp_build(GM_CTX) {
    I2_FN(0x80821F00u);
    R(3) = 920;
    BL(0x80821F18u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80821F28u, hle___ct__13dStageActor_cFv);
        R(3) = KLP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80821F50: daKinokoLiftParent_c::create (vtable 0x80962DD4 + 0x8) */
static void klp_create(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = rotl32(R(0), 26) & 0xFC000000u;
    R(0) = rotl32(R(0), 4) & 0xFu;
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFFu) != 0; R(4) = (v_ >> 20); }
    st16(base, (R(3) + 914), R(4));
    gm_set_u8(R(3) + 918, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x80821F70: daKinokoLiftParent_c::execute (vtable 0x80962DD4 + 0x20) */
static void klp_execute(GM_CTX) {
    R(4) = ld16(base, (R(3) + 916));
    R(0) = ld16(base, (R(3) + 914));
    R(0) = R(4) + R(0);
    st16(base, (R(3) + 916), R(0));
    R(3) = 1;
}

/* 0x80821F90: daKinokoLiftParent_c::dtor (vtable 0x80962DD4 + 0x48) */
static void klp_dtor(GM_CTX) {
    I2_FN(0x80821F90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80821FBCu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80821FCCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80821FF0: the profile's build (KOKOOPA_BALL): new daKokoopaBall_c, its constructor inlined (the vtable 0x80962F10) */
static void kb_build(GM_CTX) {
    I2_FN(0x80821FF0u);
    R(3) = 1784;
    BL(0x80822010u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80822020u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = KB_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80822034u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80822044u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80822050u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(30) + 1504;
        R(4) = KB_DATA_1528;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80822064u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(30) + 1740, R(31));
        R(3) = R(30) + 1756;
        gm_set_u32(R(30) + 1744, R(31));
        BL(0x80822074u, hle_fn_800E8130);
    }
    R(3) = R(30);
}

/* 0x808220A0: not read further (by use): calls kb_22560, kb_225d0, kb_22550; fields + 96 */
static void kb_220a0(GM_CTX) {
    I2_FN(0x808220A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        NV_R(31, R(3));
        R(4) = 1;
        BL(0x808220D0u, hle_fn_2_B4DB0);
        R(0) = gm_u32(R(30) + 4240);
        LFS(0, R(30) + 240);
        LFS(1, R(30) + 236);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        LFS(2, R(30) + 232);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 668);
            ctx->ctr = R(12);
            { ctx->lr = 0x80822108u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 664);
            ctx->ctr = R(12);
            { ctx->lr = 0x80822120u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        STFS(sp + 12, 1);
        R(3) = R(31);
        BL(0x8082212Cu, hle_fn_2_B4E20);
        R(12) = gm_u32(R(30) + 96);
        R(5) = R(3);
        R(3) = R(30);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 1020);
        R(6) = 0;
        LFS(1, sp + 12);
        LFS(2, sp + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80822154u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 696);
        ctx->ctr = R(12);
        { ctx->lr = 0x80822168u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80822170u, hle_fn_2_B4DA0);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KB_SID_DOWN;
            ctx->ctr = R(12);
            { ctx->lr = 0x80822194u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808221B0: not read further (by use): calls kb_22560, kb_22230; fields + 172 */
static void kb_221b0(GM_CTX) {
    I2_FN(0x808221B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = 1;
        BL(0x808221E0u, hle_fn_2_B4DB0);
        LFS(2, R(30) + AC_POS_X);
        R(4) = 0x80940000u;
        LFS(1, R(31) + 172);
        R(3) = R(30);
        LFS(0, F_0_80F4);
        R(4) = R(31);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        R(0) = cntlzw(R(0));
        R(5) = rotl32(R(0), 27) & 0xFFu;
        BL(0x80822214u, hle_fn_2_B4A80);
    }
}

/* 0x80822230: not read further (by use): calls kb_22560, fn_80170980, kb_225d0; fields + 96, + 172, + 176, + 1732 */
static void kb_22230(GM_CTX) {
    I2_FN(0x80822230u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = 0;
        BL(0x80822268u, hle_fn_2_B4DB0);
        LFS(2, R(31) + 176);
        R(3) = 0x80940000u;
        LFS(0, R(30) + AC_POS_Y);
        LFS(1, R(31) + 172);
        FS(2, F(2) - F(0));
        LFS(0, R(30) + AC_POS_X);
        LFS(3, F_0_80F4);
        FS(0, F(1) - F(0));
        STFS(sp + 36, 2);
        cr_fcmp(ctx, 0, F(3), F(2));
        STFS(sp + 32, 0);
        STFS(sp + 40, 3);
        if (CR_BIT(ctx, 0)) {
            FU(3) = FU(2);
        }
        STFS(sp + 36, 3);
        R(3) = sp + 32;
        BL(0x808222ACu, hle_fn_80170980);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        LFS(31, R(30) + 1732);
        R(12) = gm_u32(R(12) + 672);
        ctx->ctr = R(12);
        { ctx->lr = 0x808222C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, R(31) + 176);
        R(3) = R(30);
        LFS(0, sp + 36);
        FS(2, F(2) - F(31));
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(sp + 36, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 660);
        ctx->ctr = R(12);
        { ctx->lr = 0x808222F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(3, sp + 32);
        R(3) = 0x80940000u;
        LFS(0, sp + 40);
        FS(4, F(3) * F(1));
        LFS(2, sp + 36);
        FS(0, F(0) * F(1));
        FS(3, F(2) * F(1));
        STFS(sp + 32, 4);
        LFS(2, F_1_80F8);
        STFS(sp + 36, 3);
        STFS(sp + 40, 0);
        LFS(5, R(31) + 172);
        LFS(3, R(31) + 180);
        LFS(1, R(31) + 176);
        FS(0, F(5) + F(4));
        R(0) = gm_u32(R(31) + 4240);
        FS(1, F(1) + F(2));
        STFS(sp + 20, 5);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        STFS(sp + 28, 3);
        STFS(sp + 24, 1);
        STFS(sp + 12, 1);
        STFS(sp + 16, 3);
        STFS(sp + 8, 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 668);
            ctx->ctr = R(12);
            { ctx->lr = 0x80822368u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 664);
            ctx->ctr = R(12);
            { ctx->lr = 0x80822380u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        LFS(0, sp + 36);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 1)) {
            FU(0) = FU(1);
        }
        STFS(sp + 36, 0);
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 696);
        ctx->ctr = R(12);
        { ctx->lr = 0x808223A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x808223B0u, hle_fn_2_B4E20);
        R(12) = gm_u32(R(31) + 96);
        R(5) = R(3);
        R(3) = R(31);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 1020);
        R(6) = 0;
        LFS(1, sp + 36);
        LFS(2, sp + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x808223D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80822400: not read further (by use): no calls */
static void kb_22400(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80822410: not read further (by use): no calls */
static void kb_22410(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80822420: not read further (by use): no calls */
static void kb_22420(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80822430: not read further (by use): no calls */
static void kb_22430(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80822440: not read further (by use): no calls */
static void kb_22440(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80822450: not read further (by use): no calls; fields + 96 */
static void kb_22450(GM_CTX) {
    I2_FN(0x80822450u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082246Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80940000u;
    LFS(0, F_12);
    FS(1, F(0) * F(1));
}

/* 0x80822490: not read further (by use): no calls; fields + 1736 */
static void kb_22490(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1736);
    LFS(0, F_0_9);
    FS(1, F(1) * F(0));
}

/* 0x808224B0: not read further (by use): calls entry__9dBg_ctr_cFv; fields + 96 */
static void kb_224b0(GM_CTX) {
    I2_FN(0x808224B0u);
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 1740, R(0));
    gm_set_u32(R(3) + 1744, R(0));
    R(3) = R(3) + 1504;
    BL(0x808224D8u, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 692);
    ctx->ctr = R(12);
    { ctx->lr = 0x808224ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80822500: not read further (by use): no calls */
static void kb_22500(GM_CTX) {
    R(3) = KB_RO_8100;
    LFS(1, R(3) + 12);
}

/* 0x80822510: not read further (by use): no calls */
static void kb_22510(GM_CTX) {
    R(3) = KB_RO_8100;
    LFS(1, R(3) + 16);
}

/* 0x80822520: not read further (by use): no calls */
static void kb_22520(GM_CTX) {
    R(3) = KB_RO_8100;
    LFS(1, R(3) + 28);
}

/* 0x80822530: not read further (by use): no calls */
static void kb_22530(GM_CTX) {
    R(3) = KB_RO_8100;
    LFS(1, R(3) + 32);
}

/* 0x80822540: not read further (by use): no calls */
static void kb_22540(GM_CTX) {
    R(3) = KB_RO_8100;
    LFS(1, R(3) + 36);
}

/* 0x80822550: not read further (by use): no calls */
static void kb_22550(GM_CTX) {
    R(3) = 0;
}

/* 0x80822560: not read further (by use): calls hle_fn_800E81C0; fields + 1750, + 1772 */
static void kb_22560(GM_CTX) {
    I2_FN(0x80822560u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1772);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80940000u;
        R(5) = 0x80940000u;
        LFS(0, F_0_80F4);
        R(4) = 0;
        { uint32_t ea_ = R(3) + 1756; stfs(base, ea_, F(0)); R(3) = ea_; }
        LFS(1, R(5) - 32520);
        BL(0x808225A4u, hle_fn_800E81C0);
        st16(base, (R(30) + 1750), R(31));
    }
}

/* 0x808225C0: not read further (by use): no calls */
static void kb_225c0(GM_CTX) {
    R(3) = KB_RO_8100;
    LFS(1, R(3) + 40);
}

/* 0x808225D0: not read further (by use): no calls */
static void kb_225d0(GM_CTX) {
    R(3) = 2;
}

/* 0x808225E0: not read further (by use): no calls; fields + 232 */
static void kb_225e0(GM_CTX) {
    GM_FN(0x808225E0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(1, F_4096);
    LFS(0, R(3) + AC_SPEED_X);
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(3) = (int16_t)R(0);
}

/* 0x80822610: not read further (by use): no calls */
static void kb_22610(GM_CTX) {
    R(3) = KB_RO_8100;
    LFS(1, R(3) + 20);
}

/* 0x80822620: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 96, + 172, + 176, + 180, + 1732 (by use) */
static void kb_effect_2620(GM_CTX) {
    I2_FN(0x80822620u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    LFS(0, R(3) + 1732);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822674u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(30) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082268Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ctx->lr = 0x808226A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(sp + 8, 1);
    R(3) = KB_DATA_2EB4;
    R(5) = sp + 20;
    STFS(sp + 12, 31);
    R(7) = sp + 8;
    R(4) = 0;
    R(6) = 0;
    STFS(sp + 16, 30);
    BL(0x808226CCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x808226F0: not read further (by use): no calls */
static void kb_226f0(GM_CTX) {
    R(3) = 0x80940000u;
    LFS(1, F_1_80F8);
}

/* 0x80822700: probably an effect created; calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, fn_80168230, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 96 (by use) */
static void kb_effect_2700(GM_CTX) {
    I2_FN(0x80822700u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x80822728u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = KB_DATA_2EC8;
    BL(0x8082273Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    NV_R(31, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 760);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822754u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(3) = R(30) + 1348;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 24;
    BL(0x80822774u, hle_fn_80168230);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822788u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(30) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x808227A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x808227B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(sp + 12, 1);
    R(3) = KB_DATA_2ED4;
    R(5) = sp + 24;
    STFS(sp + 16, 31);
    R(7) = sp + 12;
    R(4) = 0;
    R(6) = 0;
    STFS(sp + 20, 30);
    BL(0x808227E0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80822800: not read further (by use): no calls */
static void kb_22800(GM_CTX) {
    R(3) = 0x80940000u;
    LFS(1, F_1_80F8);
}

/* 0x80822810: daKokoopaBall_c::create (vtable 0x80962F10 + 0x8) */
static void kb_create(GM_CTX) {
    I2_FN(0x80822810u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    NV_R(25, R(3));
    R(12) = gm_u32(R(12) + 768);
    NV_R(28, KB_BSS_A230);
    NV_R(29, KB_RO_80F0);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822850u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(29) + 8);
    R(0) = 0;
    LFS(0, R(29) + 4);
    R(3) = R(25);
    STFS(R(25) + 1736, 1);
    STFS(R(25) + 1732, 0);
    gm_set_u32(R(25) + 1740, R(0));
    gm_set_u32(R(25) + 1744, R(0));
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822880u; ppc_call_indirect(ctx, base, ctx->ctr); }
    st16(base, (R(25) + 1748), R(3));
    R(3) = R(25);
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822898u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(25) + AC_SCALE_X, 1);
    R(3) = R(25);
    STFS(R(25) + AC_SCALE_Y, 1);
    STFS(R(25) + AC_SCALE_Z, 1);
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x808228B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(3) = R(25);
    LFS(0, R(29) + 80);
    R(12) = gm_u32(R(12) + 648);
    FS(31, F(0) * F(1));
    ctx->ctr = R(12);
    { ctx->lr = 0x808228D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(29) + 80);
    R(3) = R(25);
    LFS(0, R(29) + 4);
    FS(1, F(2) * F(1));
    STFS(R(25) + 800, 0);
    STFS(R(25) + 804, 0);
    STFS(R(25) + 792, 1);
    STFS(R(25) + 796, 31);
    BL(0x808228F8u, hle_fn_2_B52D0);
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(3) = R(25);
    R(12) = gm_u32(R(12) + 772);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082290Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(13, R(29) + 4);
    NV_R(30, R(28) + 12);
    STFS(R(25) + AC_POS_Z, 13);
    R(0) = gm_u32(R(30) + 24);
    if (CMPS(R(0), 0) == 0) {
        NV_R(27, R(28) + 56);
        LFS(7, R(29) + 8);
        LFS(4, R(29) + 108);
        NV_R(31, R(30) + 12);
        LFS(12, R(29) + 80);
        NV_R(26, 0);
        LFS(11, R(29) + 84);
        LFS(10, R(29) + 88);
        LFS(9, R(29) + 92);
        LFS(8, R(29) + 96);
        LFS(6, R(29) + 100);
        LFS(5, R(29) + 104);
        LFS(3, R(29) + 112);
        LFS(2, R(29) + 116);
        LFS(1, R(29) + 120);
        LFS(0, R(29) + 124);
        STFS(R(27) + 36, 13);
        STFS(R(27) + 76, 12);
        STFS(R(27) + 116, 11);
        STFS(R(27) + 156, 10);
        STFS(R(27) + 196, 9);
        STFS(R(27) + 236, 8);
        STFS(R(27) + 12, 7);
        STFS(R(27) + 16, 7);
        STFS(R(27) + 20, 7);
        STFS(R(27) + 52, 6);
        STFS(R(27) + 56, 5);
        STFS(R(27) + 60, 7);
        STFS(R(27) + 92, 4);
        STFS(R(27) + 96, 3);
        STFS(R(27) + 100, 7);
        STFS(R(27) + 132, 2);
        STFS(R(27) + 136, 1);
        STFS(R(27) + 140, 7);
        STFS(R(27) + 172, 4);
        STFS(R(27) + 176, 0);
        STFS(R(27) + 180, 7);
        STFS(R(27) + 212, 7);
        STFS(R(27) + 216, 7);
        STFS(R(27) + 220, 7);
        for (;;) {
            R(3) = R(31);
            R(4) = R(27);
            BL(0x808229D0u, fn_802BE800);
            R(3) = gm_u32(R(30) + 24);
            NV_R(26, R(26) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 6);
            NV_R(27, R(27) + 40);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 24, R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    LFS(1, R(29) + 4);
    R(3) = R(25) + 1756;
    LFS(2, R(29) + 96);
    BL(0x808229FCu, hle_fn_800E81A0);
    R(3) = R(25);
    BL(0x80822A04u, hle_fn_2_B5960);
    R(0) = 1;
    st16(base, (R(25) + 1750), R(0));
    R(3) = R(25);
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 652);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    STFS(R(25) + 1752, 1);
    R(3) = R(25);
    R(4) = R(28) + 308;
    st16(base, (R(25) + 1780), R(0));
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822A44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(3) = R(25);
    R(12) = gm_u32(R(12) + 760);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822A58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x80822A80: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 96 */
static void kb_22a80(GM_CTX) {
    I2_FN(0x80822A80u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 1468, R(31));
    gm_set_u32(R(3) + 1472, R(31));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(30) + 1480, R(31));
    R(3) = R(30);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(30) + 1484, R(31));
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(30) + 1476, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822AE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(30) + 1492, R(31));
    R(3) = R(30);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(30) + 1488, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(30) + 1500, R(31));
    R(4) = R(30);
    R(3) = R(30) + 492;
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(5) = R(30) + 1480;
    R(0) = gm_u32(sp + 28);
    R(6) = R(30) + 1468;
    R(7) = R(30) + 1492;
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(30) + 1496, R(0));
    BL(0x80822B44u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
}

/* 0x80822B60: not read further (by use): calls fn_8007FB80; fields + 96, + 911 */
static void kb_22b60(GM_CTX) {
    I2_FN(0x80822B60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822B84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80940000u;
    FU(3) = FU(1);
    LFS(1, F_0_80F4);
    FU(2) = FU(1);
    R(9) = gm_u8(R(31) + 911);
    R(4) = R(31);
    R(3) = R(31) + 1504;
    R(5) = FN_KB_220A0;
    R(6) = FN_KB_221B0;
    R(7) = FN_KB_22230;
    R(8) = 1;
    BL(0x80822BC0u, hle_fn_8007FB80);
}

/* 0x80822BE0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void kb_createModel_2be0(GM_CTX) {
    I2_FN(0x80822BE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, KB_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80822C1Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 64;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 80;
    R(3) = R(3) + 4;
    BL(0x80822C34u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) + 32;
    BL(0x80822C44u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80822C64u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x80822C6Cu, fn_80064C00);
    R(3) = R(30) + 1316;
    BL(0x80822C74u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80822C90: daKokoopaBall_c::execute (vtable 0x80962F10 + 0x20) */
static void kb_execute(GM_CTX) {
    I2_FN(0x80822C90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80822CB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1504;
    BL(0x80822CC0u, hle_calc__9dBg_ctr_cFv);
    R(3) = (int16_t)ld16(base, (R(31) + 1780));
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        st16(base, (R(31) + 1780), R(0));
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80822CE0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80822D00: daKokoopaBall_c::postExecute (vtable 0x80962F10 + 0x28) */
static void kb_postExecute(GM_CTX) {
    I2_FN(0x80822D00u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 760);
        ctx->ctr = R(12);
        { ctx->lr = 0x80822D34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80822D40u, hle_afterExecute__5dEn_cFi);
}

/* 0x80822D60: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, PSMTXScale_801C0C60, PSMTXConcat_801C0540, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs ..; fields + 96, + 172, + 176, + 180, + 220, + 224, + 228, + 256 (by use) */
static void kb_calcModel_2d60(GM_CTX) {
    I2_FN(0x80822D60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 764);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822D84u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
    BL(0x80822DC4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80822DD8u, PSMTXTrans_801C0BD0);
    LFS(1, R(31) + AC_SCALE_X);
    R(3) = sp + 40;
    LFS(2, R(31) + AC_SCALE_Y);
    LFS(3, R(31) + AC_SCALE_Z);
    BL(0x80822DECu, PSMTXScale_801C0C60);
    R(3) = R(31) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80822DFCu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80822E10u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80822E24u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80822E38u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80822E44u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80822E50u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80822E70: not read further (by use): calls hle_fn_800E81E0, fn_800E8770; fields + 96, + 1750, + 1756 */
static void kb_22e70(GM_CTX) {
    I2_FN(0x80822E70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1756;
    BL(0x80822E8Cu, hle_fn_800E81E0);
    LFS(1, R(31) + 1756);
    R(3) = sp + 8;
    R(4) = KB_BSS_A23C;
    BL(0x80822EA0u, fn_800E8770);
    R(0) = (int16_t)ld16(base, (R(31) + 1750));
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x80822EC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 8);
        R(3) = R(31);
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_X, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x80822EE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 12);
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_Y, 0);
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x80822F04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 12);
        R(3) = R(31);
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_X, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x80822F24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 8);
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_SCALE_Y, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 16);
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_SCALE_Z, 0);
}

/* 0x80822F70: daKokoopaBall_c::draw (vtable 0x80962F10 + 0x2C) */
static void kb_draw(GM_CTX) {
    I2_FN(0x80822F70u);
    R(0) = gm_u32(R(3) + 1744);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80822F98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80822FB0: daKokoopaBall_c::doDelete (vtable 0x80962F10 + 0x14) */
static void kb_doDelete(GM_CTX) {
    I2_FN(0x80822FB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1504;
    BL(0x80822FCCu, hle_release__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80822FE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    BL(0x80822FE4u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80823004u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1412);
        R(3) = R(31) + 1412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80823018u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80823030: not read further (by use): no calls */
static void kb_23030(GM_CTX) {
    I2_FN(0x80823030u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(11) = -1;
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(4) + 96);
        R(3) = R(4);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80823064u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = gm_u8(R(3) + 0);
    }
    R(10) = 0x80940000u;
    { uint32_t ea_ = R(10) - 32400; R(9) = ld32(base, ea_); R(10) = ea_; }
    R(0) = 1;
    gm_set_u8(R(31) + 1074, (uint8_t)R(0));
    R(8) = gm_u32(R(10) + 4);
    R(7) = gm_u32(R(10) + 8);
    R(6) = gm_u32(R(10) + 12);
    R(5) = gm_u32(R(10) + 16);
    R(4) = gm_u32(R(10) + 20);
    R(3) = gm_u32(R(10) + 24);
    R(0) = gm_u32(R(10) + 28);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 8, R(9));
    R(0) = gm_u8(sp + 36);
    gm_set_u32(sp + 12, R(8));
    LFS(3, sp + 8);
    gm_set_u32(sp + 16, R(7));
    LFS(2, sp + 12);
    gm_set_u32(sp + 20, R(6));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(5));
    gm_set_u32(R(31) + 1064, R(4));
    gm_set_u32(R(31) + 1068, R(3));
    gm_set_u8(R(31) + 1072, (uint8_t)R(0));
    gm_set_u8(R(31) + 1073, (uint8_t)R(11));
    NV_R(31, gm_u32(sp + 44));
    gm_set_u32(sp + 24, R(5));
    gm_set_u32(sp + 28, R(4));
    gm_set_u32(sp + 32, R(3));
    gm_set_u8(sp + 37, (uint8_t)R(11));
}

/* 0x80823110: not read further (by use): calls GetObjectParent; fields + 256, + 258, + 260, + 840 */
static void kb_23110(GM_CTX) {
    I2_FN(0x80823110u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    gm_set_u32(sp + 8, R(0));
    gm_set_u32(sp + 16, R(0));
    BL(0x80823134u, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 840);
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        R(4) = D_8042C1A0;
        R(0) = gm_u8(R(4) + R(0));
        R(5) = 0x80940000u;
        R(6) = (int16_t)ld16(base, (R(3) + 256));
        R(4) = 0x80940000u;
        R(0) = (int8_t)R(0);
        st16(base, (R(31) + AC_ANGLE_X), R(6));
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = (R(5) - 32368); FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 20, R(0));
        R(4) = R(4) - 32512;
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        FS(1, F(0) - F(3));
        LFS(0, R(4) + 44);
        { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
        FS(2, F(2) - F(3));
        FS(0, F(1) * F(0));
        FS(0, F(2) + F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 28);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    } else {
        R(6) = gm_u8(R(31) + 840);
        R(3) = D_8042C1A0;
        R(0) = gm_u8(R(3) + R(6));
        R(4) = 0x80940000u;
        R(3) = 0x80940000u;
        R(7) = 0;
        R(0) = (int8_t)R(0);
        R(6) = rotl32(R(6), 1) & 0xFFFFFFFEu;
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        R(5) = D_8042C1A4;
        { uint32_t ea_ = (R(4) - 32368); FU(3) = ld64(base, ea_); }
        R(0) = (int16_t)ld16(base, (R(5) + R(6)));
        R(3) = R(3) - 32512;
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        FS(1, F(0) - F(3));
        LFS(0, R(3) + 44);
        { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
        st16(base, (R(31) + AC_ANGLE_X), R(7));
        FS(2, F(2) - F(3));
        FS(0, F(1) * F(0));
        FS(0, F(2) + F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 28);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    }
    R(0) = 0;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x80823250: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 1780 (by use) */
static void kb_playSound_3250(GM_CTX) {
    I2_FN(0x80823250u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + 1780));
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x80823288u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 1337;
        R(6) = 0;
        BL(0x8082329Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(0) = 8;
        st16(base, (R(30) + 1780), R(0));
    }
}

/* 0x808232C0: not read further (by use): calls release__9dBg_ctr_cFv */
static void kb_232c0(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_80F4);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    R(3) = R(3) + 1504;
    hle_release__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x808232E0: (empty; no StateID or vtable here refers to it) (by use) */
static void kb_noop_232e0(GM_CTX) {
    return;
}

/* 0x808232F0: not read further (by use): calls GetObjectParent, kb_23030; fields + 96, + 1740 */
static void kb_232f0(GM_CTX) {
    I2_FN(0x808232F0u);
    NV_R(31, R(3));
    BL(0x80823308u, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 1740);
            R(3) = gm_u8(R(3) + 840);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            gm_set_u8(R(31) + 840, (uint8_t)R(3));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = KB_SID_MOVE;
                ctx->ctr = R(12);
                { ctx->lr = 0x8082335Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80823328u, hle_fn_2_B5880);
}

/* 0x80823370: probably a sound at a position (startSound / holdSound); calls kb_23110, entry__9dBg_ctr_cFv, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul; fields + 96, + 840, + 1748 (by use) */
static void kb_playSound_3370(GM_CTX) {
    I2_FN(0x80823370u);
    gptr sp = gm_frame_sp;
    R(4) = D_8042C1A0;
    NV_R(31, KB_RO_80F0);
    NV_R(30, R(3));
    { uint32_t ea_ = (R(31) + 160); FU(3) = ld64(base, ea_); }
    R(0) = gm_u8(R(3) + 840);
    R(5) = gm_u8(R(4) + R(0));
    R(4) = R(31) + 16;
    R(0) = 0x43300000u;
    LFS(0, R(4) + 24);
    R(5) = (int8_t)R(5);
    LFS(1, R(4) + 8);
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(5));
    FU(4) = FU(0) ^ 0x8000000000000000ull;
    LFS(2, R(4) + 4);
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    STFS(R(3) + 236, 1);
    FS(3, F(0) - F(3));
    LFS(0, R(31) + 168);
    STFS(R(3) + 276, 4);
    FS(1, F(3) * F(2));
    STFS(R(3) + 248, 0);
    STFS(R(3) + 232, 1);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x808233FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    st16(base, (R(30) + 1748), R(3));
    R(0) = 1;
    R(3) = R(30);
    gm_set_u32(R(30) + 864, R(0));
    BL(0x80823410u, hle_fn_2_B5960);
    LFS(0, R(31) + 4);
    R(3) = R(30);
    STFS(R(30) + 1736, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 652);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082342Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(30) + 1752, 1);
    R(3) = R(30) + 1504;
    BL(0x80823438u, hle_entry__9dBg_ctr_cFv);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x8082344Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1334;
    R(6) = 0;
    BL(0x80823460u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80823480: (empty; no StateID or vtable here refers to it) (by use) */
static void kb_noop_23480(GM_CTX) {
    return;
}

/* 0x80823490: not read further (by use): calls fn_8015F470, checkWall__5dBc_cFPf, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, doSpriteMovement, fn_8015F340 ..; fields + 96, + 172, + 176, + 180, + 224, + 236, + 260, + 864 */
static void kb_23490(GM_CTX) {
    I2_FN(0x80823490u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1736;
    NV_R(30, KB_RO_80F0);
    LFS(1, R(30) + 8);
    LFS(2, R(30) + 172);
    BL(0x808234C8u, fn_8015F470);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x808234D4u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(31) + AC_POS_X;
        BL(0x808234F0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 16;
        R(4) = 1336;
        R(6) = 0;
        BL(0x80823504u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KB_SID_DOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x80823520u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31);
            BL(0x808236ECu, hle_doSpriteMovement);
            R(3) = (int16_t)ld16(base, (R(31) + 1748));
            R(0) = 0x43300000u;
            gm_set_u32(sp + 48, R(0));
            R(0) = R(3) ^ 0x80000000u;
            { uint32_t ea_ = (R(30) + 160); FU(2) = ld64(base, ea_); }
            gm_set_u32(sp + 52, R(0));
            LFS(0, R(30) + 4);
            { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(30) + 8);
            } else {
                LFS(0, R(30) + 176);
            }
            FU(1) = FU(0) ^ 0x8000000000000000ull;
            LFS(0, R(30) + 180);
            R(3) = R(31) + 1748;
            R(4) = 0;
            FS(0, F(0) * F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
            R(5) = gm_u32(sp + 44);
            R(5) = (int16_t)R(5);
            BL(0x8082374Cu, hle_fn_8015F340);
            R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
            R(3) = R(31);
            R(0) = (int16_t)ld16(base, (R(31) + 1748));
            R(0) = R(4) + R(0);
            st16(base, (R(31) + AC_ANGLE_Z), R(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 644);
            ctx->ctr = R(12);
            { ctx->lr = 0x80823770u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            FU(31) = FU(1);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 648);
            ctx->ctr = R(12);
            { ctx->lr = 0x80823788u; ppc_call_indirect(ctx, base, ctx->ctr); }
            FS(2, F(1) / F(31));
            LFS(1, R(31) + AC_SCALE_Y);
            LFS(0, R(31) + 1732);
            R(3) = KB_BSS_A268;
            LFS(3, R(31) + 1756);
            FS(1, F(1) * F(2));
            FS(0, F(0) + F(1));
            STFS(R(31) + AC_POS_Y, 0);
            LFS(0, R(3) + 76);
            if (wm_fge(GM_PASS, 3, 0)) {
                LFS(0, R(31) + 1752);
                R(0) = 1;
                STFS(R(31) + AC_SPEED_Y, 0);
                R(3) = R(31);
                gm_set_u32(R(31) + 864, R(0));
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 656);
                ctx->ctr = R(12);
                { ctx->lr = 0x808237E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                LFS(0, R(31) + 1752);
                FS(0, F(0) * F(1));
                STFS(R(31) + 1752, 0);
            }
            return;
        }
        return;
    }
    R(3) = R(31);
    BL(0x80823544u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8082354Cu, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x80823560u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int16_t)ld16(base, (R(31) + 1748));
    R(0) = 0x43300000u;
    R(3) = (int16_t)R(3);
    gm_set_u32(sp + 40, R(0));
    R(0) = R(3) - R(4);
    { uint32_t ea_ = (R(30) + 160); FU(2) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    LFS(0, R(30) + 4);
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(31, R(30) + 8);
    } else {
        LFS(31, R(30) + 176);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x808235B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 180);
    R(0) = R(3);
    R(3) = R(31) + 1748;
    FS(0, F(0) * F(31));
    R(4) = (int16_t)R(0);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    R(5) = gm_u32(sp + 52);
    R(5) = (int16_t)R(5);
    BL(0x808235DCu, hle_fn_8015F340);
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 492;
    R(0) = (int16_t)ld16(base, (R(31) + 1748));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    BL(0x808235F4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, R(30) + 4);
    if (!wm_fle(GM_PASS, 1, 0)) {
        return;
    }
    LFS(0, R(31) + AC_POS_Z);
    R(3) = R(31);
    LFS(1, R(31) + AC_POS_Y);
    LFS(2, R(31) + AC_POS_X);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082363Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 28);
    R(3) = sp + 24;
    R(4) = R(31) + 1732;
    R(6) = 1;
    FS(0, F(0) - F(1));
    R(7) = -1;
    STFS(sp + 28, 0);
    R(5) = gm_u8(R(31) + 911);
    BL(0x80823660u, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc_800757B0);
    R(3) = R(31);
    R(4) = 1;
    BL(0x8082366Cu, hle_fn_2_B4DB0);
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(31) + AC_POS_X;
    BL(0x80823688u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 1335;
    R(6) = 0;
    BL(0x8082369Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(31);
    BL(0x808236A4u, hle_fn_2_B4E70);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 680);
    ctx->ctr = R(12);
    { ctx->lr = 0x808236B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 1752);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = KB_SID_DOWN;
    ctx->ctr = R(12);
    { ctx->lr = 0x808236E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80823810: not read further (by use): calls release__9dBg_ctr_cFv; fields + 96 */
static void kb_23810(GM_CTX) {
    I2_FN(0x80823810u);
    NV_R(31, R(3));
    R(3) = R(3) + 1504;
    BL(0x8082382Cu, hle_release__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80823840u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80823860: (empty; no StateID or vtable here refers to it) (by use) */
static void kb_noop_23860(GM_CTX) {
    return;
}

/* 0x80823870: not read further (by use): calls fn_8015F470, HandleYSpeed, doSpriteMovement, fn_8015F340, checkWall__5dBc_cFPf, checkFootEnm__5dBc_cFv ..; fields + 96, + 236, + 260, + 864, + 1748 */
static void kb_23870(GM_CTX) {
    I2_FN(0x80823870u);
    gptr sp = gm_frame_sp;
    NV_R(31, KB_RO_80F0);
    NV_R(30, R(3));
    LFS(1, R(31) + 8);
    R(3) = R(3) + 1736;
    LFS(2, R(31) + 172);
    BL(0x808238A8u, fn_8015F470);
    R(3) = R(30);
    BL(0x808238B0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x808238B8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x808238CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int16_t)ld16(base, (R(30) + 1748));
    R(0) = 0x43300000u;
    R(3) = (int16_t)R(3);
    gm_set_u32(sp + 8, R(0));
    R(0) = R(3) - R(4);
    { uint32_t ea_ = (R(31) + 160); FU(2) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFS(0, R(31) + 4);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(31, R(31) + 8);
    } else {
        LFS(31, R(31) + 176);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x80823920u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 180);
    R(0) = R(3);
    R(3) = R(30) + 1748;
    FS(0, F(0) * F(31));
    R(4) = (int16_t)R(0);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(5) = gm_u32(sp + 20);
    R(5) = (int16_t)R(5);
    BL(0x80823948u, hle_fn_8015F340);
    R(0) = gm_u32(R(30) + 864);
    R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = (int16_t)ld16(base, (R(30) + 1748));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(0) = R(4) + R(3);
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 492;
        R(4) = 0;
        BL(0x80823970u, checkWall__5dBc_cFPf_8006FA40);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KB_SID_DOWN;
            ctx->ctr = R(12);
            { ctx->lr = 0x80823994u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(3) = R(30) + 492;
            BL(0x808239A0u, checkFootEnm__5dBc_cFv_80072BC0);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(30) + AC_SPEED_Y);
                LFS(0, R(31) + 4);
                if (wm_fle(GM_PASS, 1, 0)) {
                    R(3) = R(30);
                    BL(0x808239C4u, hle_fn_2_B4E70);
                    LFS(1, R(30) + AC_SPEED_Y);
                    LFS(0, R(31) + 4);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        FU(1) = FU(1) ^ 0x8000000000000000ull;
                    }
                    LFS(0, R(31) + 104);
                    R(5) = gm_u32(R(30) + 864);
                    R(3) = R(30);
                    FS(1, F(0) * F(1));
                    LFS(0, R(31) + 4);
                    R(0) = R(5) + 1;
                    STFS(R(30) + AC_SPEED_X, 0);
                    R(4) = KB_SID_DOWN;
                    STFS(R(30) + AC_SPEED_Y, 1);
                    gm_set_u32(R(30) + 864, R(0));
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80823A18u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x80823A40: not read further (by use): calls kb_22560; fields + 96, + 840, + 1748 */
static void kb_23a40(GM_CTX) {
    I2_FN(0x80823A40u);
    R(6) = KB_RO_80F0;
    R(4) = R(6) + 184;
    LFS(2, R(6) + 192);
    NV_R(31, R(3));
    LFS(0, R(6) + 196);
    R(0) = gm_u8(R(3) + 840);
    STFS(R(3) + AC_ACCEL_Y, 2);
    R(5) = R(0) ^ 0x1u;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    gm_set_u8(R(3) + 840, (uint8_t)R(5));
    LFS(1, R(4) + R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x80823A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    st16(base, (R(31) + 1748), R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x80823AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + AC_SCALE_X, 1);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x80823ACCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + AC_SCALE_Y, 1);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80823ADCu, hle_fn_2_B4DB0);
}

/* 0x80823AF0: (empty; no StateID or vtable here refers to it) (by use) */
static void kb_noop_23af0(GM_CTX) {
    return;
}

/* 0x80823B00: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkZoneBoundaries__13dStageActor_cFUi; fields + 260, + 1748 */
static void kb_23b00(GM_CTX) {
    I2_FN(0x80823B00u);
    NV_R(31, R(3));
    BL(0x80823B18u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80823B20u, hle_doSpriteMovement);
    R(6) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(0) = 0;
    R(5) = (int16_t)ld16(base, (R(31) + 1748));
    R(3) = R(31);
    gm_set_u32(R(31) + 628, R(0));
    R(4) = 0;
    R(0) = R(6) + R(5);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    BL(0x80823B44u, hle_checkZoneBoundaries__13dStageActor_cFUi);
}

/* 0x80823B60: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, Delete__7fBase_cFv; fields + 172, + 176 (by use) */
static void kb_effect_3b60(GM_CTX) {
    I2_FN(0x80823B60u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80960000u;
    R(6) = 0;
    LFS(0, F_5500);
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(7) = 0;
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(4) + 12032;
    STFS(sp + 8, 1);
    R(4) = 0;
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x80823BACu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(31);
    BL(0x80823BB4u, hle_Delete__7fBase_cFv);
}

/* 0x80823BD0: (empty; no StateID or vtable here refers to it) (by use) */
static void kb_noop_23bd0(GM_CTX) {
    return;
}

/* 0x80823BE0: (empty; no StateID or vtable here refers to it) (by use) */
static void kb_noop_23be0(GM_CTX) {
    return;
}

/* 0x80823BF0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kb_sinit(GM_CTX) {
    I2_FN(0x80823BF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, KB_BSS_A230);
    R(3) = R(29) + 12;
    R(7) = 0;
    R(5) = D_80350068;
    R(6) = KB_DATA_7C40;
    R(0) = R(3) + 12;
    gm_set_u32(R(3) + 12, R(5));
    NV_R(28, KB_PROFILE);
    R(5) = R(29) + 0;
    gm_set_u32(R(3) + 8, R(0));
    R(4) = D_807E01B0;
    gm_set_u32(R(3) + 4, R(7));
    gm_set_u32(R(3) + 16, R(3));
    gm_set_u32(R(3) + 20, R(7));
    gm_set_u32(R(3) + 24, R(7));
    gm_set_u32(R(29) + 12, R(6));
    BL(0x80823C5Cu, __register_global_object_8076D820);
    R(3) = R(29) + 56;
    R(6) = 40;
    R(4) = D_807E0220;
    R(5) = D_807E0270;
    R(7) = 6;
    BL(0x80823C7Cu, __construct_array_802DC9A0);
    R(5) = R(29) + 40;
    R(4) = FN_KB_240B0;
    R(3) = 0;
    BL(0x80823C90u, __register_global_object_8076D820);
    R(5) = R(28) + 916;
    R(4) = R(28) + 928;
    R(3) = R(28) + 940;
    R(11) = gm_u32(R(28) + 916);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(28) + 1096);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 928);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 940);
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
    BL(0x80823CECu, hle_fn_2_B4C50);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(29) + 308;
    BL(0x80823CFCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 308;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(11) = gm_u32(sp + 184);
    NV_R(30, KB_DATA_3398);
    R(10) = gm_u32(sp + 164);
    NV_R(31, 0x80820000u);
    R(9) = gm_u32(sp + 168);
    R(4) = R(31) + 16688;
    R(8) = gm_u32(sp + 172);
    R(5) = R(29) + 296;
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
    gm_set_u32(R(29) + 308, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80823D68u, __register_global_object_8076D820);
    R(5) = R(28) + 952;
    R(4) = R(28) + 964;
    R(3) = R(28) + 976;
    R(11) = gm_u32(R(28) + 952);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1128);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 964);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 976);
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
    BL(0x80823DC4u, hle_fn_2_B4C60);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 372;
    BL(0x80823DD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 372;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 16688;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 360;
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
    gm_set_u32(R(29) + 372, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80823E34u, __register_global_object_8076D820);
    R(5) = R(28) + 988;
    R(4) = R(28) + 1000;
    R(3) = R(28) + 1012;
    R(11) = gm_u32(R(28) + 988);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1160);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1000);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1012);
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
    BL(0x80823E90u, hle_fn_2_B4C70);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(29) + 436;
    BL(0x80823EA0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 436;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 16688;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 424;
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
    gm_set_u32(R(29) + 436, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80823F00u, __register_global_object_8076D820);
    R(5) = R(28) + 1024;
    R(4) = R(28) + 1036;
    R(3) = R(28) + 1048;
    R(11) = gm_u32(R(28) + 1024);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1200);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1036);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1048);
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
    BL(0x80823F5Cu, hle_fn_2_B4C80);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 500;
    BL(0x80823F6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 500;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 16688;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 488;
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
    gm_set_u32(R(29) + 500, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80823FCCu, __register_global_object_8076D820);
    R(5) = R(28) + 1060;
    R(4) = R(28) + 1072;
    R(3) = R(28) + 1084;
    R(11) = gm_u32(R(28) + 1060);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1232);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1072);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1084);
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
    BL(0x80824028u, hle_fn_2_B4C90);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = R(29) + 564;
    BL(0x80824038u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 564;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 16688;
    R(11) = gm_u32(sp + 40);
    R(5) = R(29) + 552;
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
    gm_set_u32(R(29) + 564, R(30));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x80824098u, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* 0x808240B0: not read further (by use): calls __destroy_arr */
static void kb_240b0(GM_CTX) {
    R(3) = KB_BSS_A268;
    R(5) = 40;
    R(4) = D_807E0270;
    R(6) = 6;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80824470: the profile's build (KOKOOPA_RING): new daKokoopaRing_c, its constructor inlined (the vtable 0x80963510) */
static void kr_build(GM_CTX) {
    I2_FN(0x80824470u);
    gptr sp = gm_frame_sp;
    R(3) = 5936;
    BL(0x80824494u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808244A4u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(28) + 976;
        R(4) = KR_VTABLE;
        gm_set_u32(R(28) + 96, R(4));
        BL(0x808244B8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1004, R(29));
        R(3) = R(28) + 1008;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 5;
        BL(0x808244E0u, __construct_array_802DC9A0);
        NV_R(30, 0x80770000u);
        NV_R(31, 0x80770000u);
        gm_set_u32(R(28) + 1328, R(29));
        R(3) = R(28) + 1344;
        R(4) = R(30) - 2784;
        R(5) = R(31) - 3184;
        R(6) = 12;
        R(7) = 120;
        BL(0x80824504u, __construct_array_802DC9A0);
        R(3) = R(28) + 3284;
        R(6) = 164;
        R(4) = ACTIVEPHYSICS___CT;
        R(5) = ACTIVEPHYSICS___DT;
        R(7) = 5;
        BL(0x80824524u, __construct_array_802DC9A0);
        R(3) = R(28) + 4172;
        R(6) = 276;
        R(4) = D_807AF4A0;
        R(5) = D_807AF4E0;
        R(7) = 4;
        BL(0x80824544u, __construct_array_802DC9A0);
        R(3) = R(28) + 5292;
        R(4) = R(30) - 2784;
        R(5) = R(31) - 3184;
        R(6) = 12;
        R(7) = 4;
        BL(0x8082455Cu, __construct_array_802DC9A0);
        R(3) = R(28) + 5340;
        R(6) = 296;
        R(4) = D_807C95E0;
        R(5) = D_807C4890;
        R(7) = 2;
        BL(0x8082457Cu, __construct_array_802DC9A0);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x808245A0: daKokoopaRing_c::create (vtable 0x80963510 + 0x8) */
static void kr_create(GM_CTX) {
    I2_FN(0x808245A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, KR_RO_81D8);
    NV_R(29, R(3));
    BL(0x808245C8u, hle_fn_2_B76E0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    NV_R(31, KR_RO_820C);
    R(3) = R(29);
    R(4) = R(31) + R(0);
    R(0) = gm_u32(R(4) + 48);
    gm_set_u32(R(29) + 1340, R(0));
    BL(0x808245E8u, hle_fn_2_B7050);
    R(3) = gm_u32(R(29) + AC_PROPERTIES);
    R(4) = 0x80430000u;
    LFS(4, R(31) + 8);
    R(0) = 15;
    LFS(3, R(30) + 0);
    R(5) = R(3) | 0x80u;
    LFS(2, R(30) + 4);
    R(6) = R(29);
    LFS(0, R(30) + 8);
    R(7) = R(29);
    STFS(R(29) + AC_SCALE_X, 4);
    R(3) = 0;
    LFS(1, R(30) + 12);
    STFS(R(29) + AC_SCALE_Y, 4);
    STFS(R(29) + AC_SCALE_Z, 4);
    STFS(R(29) + 800, 3);
    STFS(R(29) + 804, 3);
    STFS(R(29) + 792, 2);
    STFS(R(29) + 796, 2);
    STFS(R(29) + 808, 0);
    STFS(R(29) + 812, 0);
    gm_set_u32(R(29) + AC_PROPERTIES, R(5));
    R(4) = gm_u32(R(4) - 24064);
    gm_set_u32(R(29) + 1332, R(4));
    gm_set_u32(R(29) + 3264, R(3));
    gm_set_u32(R(29) + 3268, R(3));
    gm_set_u32(R(29) + 3272, R(3));
    gm_set_u32(R(29) + 3276, R(3));
    gm_set_u32(R(29) + 3280, R(3));
    ctx->ctr = R(0);
    for (;;) {
        LFS(0, R(29) + AC_POS_X);
        STFS(R(6) + 1344, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(6) + 1348, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(6) + 1352, 0);
        STFS(R(7) + 2784, 1);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(6) + 1356, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(6) + 1360, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(6) + 1364, 0);
        STFS(R(7) + 2788, 1);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(6) + 1368, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(6) + 1372, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(6) + 1376, 0);
        STFS(R(7) + 2792, 1);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(6) + 1380, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(6) + 1384, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(6) + 1388, 0);
        STFS(R(7) + 2796, 1);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(6) + 1392, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(6) + 1396, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(6) + 1400, 0);
        STFS(R(7) + 2800, 1);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(6) + 1404, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(6) + 1408, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(6) + 1412, 0);
        STFS(R(7) + 2804, 1);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(6) + 1416, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(6) + 1420, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(6) + 1424, 0);
        STFS(R(7) + 2808, 1);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(6) + 1428, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(6) + 1432, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(6) + 1436, 0);
        R(6) = R(6) + 96;
        STFS(R(7) + 2812, 1);
        R(7) = R(7) + 32;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = R(29);
    BL(0x80824754u, hle_fn_2_B76B0);
    gm_set_u32(R(29) + 4168, R(3));
    R(3) = R(29);
    BL(0x80824760u, hle_fn_2_B7220);
    R(3) = R(29);
    BL(0x80824768u, hle_fn_2_B7710);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KR_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8082478Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    R(3) = R(29);
    BL(0x80824798u, hle_fn_2_B7710);
    if (CMPS(R(3), 1) == 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KR_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808247BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = KR_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x808247DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80824800: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv; fields + 1340 (by use) */
static void kr_createModel_4800(GM_CTX) {
    I2_FN(0x80824800u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, KR_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80824844u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 96;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 112;
    R(3) = R(3) + 4;
    BL(0x8082485Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1004, R(3));
    NV_R(30, R(28) + 1008);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + 1340);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(28) + 1004;
        R(4) = R(31) + 120;
        BL(0x80824878u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = R(28) + 976;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x80824898u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(30);
        BL(0x808248A0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(30, R(30) + 64);
        NV_R(29, R(29) + 1);
    }
    R(3) = R(28) + 976;
    BL(0x808248BCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808248E0: daKokoopaRing_c::execute (vtable 0x80963510 + 0x20) */
static void kr_execute(GM_CTX) {
    I2_FN(0x808248E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80824908u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80824910u, hle_fn_2_B7220);
    R(3) = R(31);
    BL(0x80824918u, hle_fn_2_B7770);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80824924u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(4) = gm_u32(R(31) + 4164);
    R(3) = 1;
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 4164, R(0));
}

/* 0x80824950: daKokoopaRing_c::postExecute (vtable 0x80963510 + 0x28) */
static void kr_postExecute(GM_CTX) {
    I2_FN(0x80824950u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, R(3) + 3284);
        NV_R(30, 0);
        for (;;) {
            R(0) = gm_u32(R(28) + 1340);
            if (CMPS(R(30), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = R(31);
            BL(0x80824990u, hle_clear__13ActivePhysicsFv);
            NV_R(31, R(31) + 164);
            NV_R(30, R(30) + 1);
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    BL(0x808249B0u, hle_afterExecute__13dStageActor_cFi);
}

/* 0x808249D0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 256, + 258, + 260, + 1340 (by use) */
static void kr_calcModel_49d0(GM_CTX) {
    I2_FN(0x808249D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80940000u;
    NV_R(27, R(3));
    LFS(31, F_0_1);
    NV_R(31, R(27));
    NV_R(30, R(3) + 1008);
    NV_R(29, KR_RO_820C);
    NV_R(28, 0);
    for (;;) {
        R(0) = gm_u32(R(27) + 1340);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(31) + 3264);
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = R(27) + R(0);
        LFS(0, R(3) + 2784);
        if (!wm_fle(GM_PASS, 0, 31)) {
            R(0) = ((int32_t)R(4) * 12);
            R(3) = sp + 28;
            R(4) = sp + 20;
            R(5) = 1;
            R(6) = R(27) + R(0);
            LFS(0, R(6) + 1352);
            LFS(1, R(6) + 1348);
            LFS(2, R(6) + 1344);
            STFS(sp + 28, 2);
            STFS(sp + 32, 1);
            STFS(sp + 36, 0);
            R(0) = (int16_t)ld16(base, (R(27) + AC_ANGLE_X));
            st16(base, sp + 20, R(0));
            R(0) = (int16_t)ld16(base, (R(27) + AC_ANGLE_Y));
            st16(base, sp + 22, R(0));
            R(0) = (int16_t)ld16(base, (R(27) + AC_ANGLE_Z));
            st16(base, sp + 24, R(0));
            BL(0x80824A74u, hle_fn_80064AF0);
            LFS(3, sp + 36);
            R(3) = R(27) + 124;
            LFS(2, sp + 32);
            LFS(1, sp + 28);
            BL(0x80824A88u, PSMTXTrans_801C0BD0);
            R(0) = ld16(base, sp + 22);
            R(3) = R(27) + 124;
            st16(base, sp + 16, R(0));
            R(4) = sp + 16;
            BL(0x80824A9Cu, hle_applyRotationY__4mMtxFPs);
            R(0) = ld16(base, sp + 20);
            R(3) = R(27) + 124;
            st16(base, sp + 12, R(0));
            R(4) = sp + 12;
            BL(0x80824AB0u, hle_applyRotationX__4mMtxFPs);
            R(0) = ld16(base, sp + 24);
            R(3) = R(27) + 124;
            st16(base, sp + 8, R(0));
            R(4) = sp + 8;
            BL(0x80824AC4u, hle_applyRotationZ__4mMtxFPs);
            R(3) = R(30);
            R(4) = R(27) + 124;
            BL(0x80824AD0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(0) = gm_u32(R(31) + 3264);
            R(3) = R(30);
            LFS(0, R(29) + 8);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(27) + R(0);
            LFS(1, R(4) + 2784);
            FS(1, F(1) * F(0));
            FU(2) = FU(1);
            FU(3) = FU(1);
            BL(0x80824AF8u, hle_setScale__Q23m3d5mdl_cFfff);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80824B04u, hle_calcWorld__Q23m3d5mdl_cFb);
        }
        NV_R(31, R(31) + 4);
        NV_R(30, R(30) + 64);
        NV_R(29, R(29) + 4);
        NV_R(28, R(28) + 1);
    }
    R(11) = sp + 64;
}

/* 0x80824B40: daKokoopaRing_c::draw (vtable 0x80963510 + 0x2C) */
static void kr_draw(GM_CTX) {
    I2_FN(0x80824B40u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80824B70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KR_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80824B88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, R(29) + 1008);
        NV_R(30, 0);
        for (;;) {
            R(0) = gm_u32(R(29) + 1340);
            if (CMPS(R(30), R(0)) >= 0) break;
            GM_LOOP();
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80824BB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(31, R(31) + 64);
            NV_R(30, R(30) + 1);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80824BF0: daKokoopaRing_c::doDelete (vtable 0x80963510 + 0x14) */
static void kr_doDelete(GM_CTX) {
    I2_FN(0x80824BF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 3284);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 1340);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80824C20u, hle_removeFromList__13ActivePhysicsFv);
        NV_R(31, R(31) + 164);
        NV_R(30, R(30) + 1);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80824C60: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 4, + 161 (by use) */
static void kr_playSound_4c60(GM_CTX) {
    I2_FN(0x80824C60u);
    gptr sp = gm_frame_sp;
    R(6) = gm_u32(R(4) + 4);
    R(5) = gm_u32(R(3) + FB_PARAM);
    R(7) = gm_u8(R(6) + 908);
    R(0) = R(7) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(0) = gm_u8(R(3) + 161);
        R(4) = R(5);
        R(5) = 0;
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(3) + 161, (uint8_t)R(0));
        R(3) = R(6);
        R(12) = gm_u32(R(6) + 96);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80824CB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPU(R(7), 0x3u) != 0) {
        R(0) = gm_u8(R(4) + 45);
        if (CMPU(R(0), 0x2u) == 0) {
            R(0) = ld16(base, (R(6) + 8));
            if (CMPU(R(0), 0x68u) == 0) {
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(5) + 172;
                BL(0x80824CECu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 617;
                R(6) = 0;
                BL(0x80824D00u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
        }
    }
}

/* 0x80824D20: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, Actor_GetVec3WithValuesAdded, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer_80198FC0, kr_24ec0, Delete__13dStageActor_cFUc ..; fields + 1340, + 4160, + 5000 (by use) */
static void kr_effect_4d20(GM_CTX) {
    I2_FN(0x80824D20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(4) = 0x80940000u;
    NV_R(27, R(3));
    LFS(31, F_5500_81EC);
    NV_R(30, R(27));
    NV_R(28, 0);
    NV_R(29, KR_RO_820C);
    NV_R(31, 0x80960000u);
    for (;;) {
        R(0) = gm_u32(R(27) + 1340);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(30) + 3264);
        R(3) = R(31) + 13472;
        LFS(2, R(29) + 8);
        R(5) = sp + 40;
        R(0) = ((int32_t)R(0) * 12);
        R(7) = sp + 28;
        R(4) = 0;
        R(6) = 0;
        R(8) = R(27) + R(0);
        LFS(1, R(8) + 1348);
        LFS(0, R(8) + 1344);
        STFS(sp + 40, 0);
        STFS(sp + 44, 1);
        STFS(sp + 48, 31);
        STFS(sp + 28, 2);
        STFS(sp + 32, 2);
        STFS(sp + 36, 2);
        BL(0x80824DA8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        NV_R(30, R(30) + 4);
        NV_R(29, R(29) + 4);
        NV_R(28, R(28) + 1);
    }
    R(12) = gm_u32(R(27) + 5000);
    R(3) = R(27) + 5000;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80824DD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(27);
    R(3) = sp + 16;
    BL(0x80824DE0u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80430000u;
    NV_R(30, gm_u8(R(27) + 4160));
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80824DF8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(6) = (int16_t)R(30);
    R(4) = 1359;
    R(7) = 0;
    BL(0x80824E10u, YetAnotherSoundPlayer_80198FC0);
    R(3) = R(27);
    BL(0x80824E18u, hle_fn_2_B7710);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(27);
        R(4) = 0;
        BL(0x80824E2Cu, hle_Delete__13dStageActor_cFUc);
    } else {
        R(3) = R(27);
        BL(0x80824E38u, hle_Delete__7fBase_cFv);
    }
    R(11) = sp + 80;
}

/* 0x80824E60: not read further (by use): no calls; fields + 4 */
static void kr_24e60(GM_CTX) {
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(0) = 8;
    R(3) = 0;
    R(4) = R(4) & 0xFu;
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(4)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    R(0) = rotl32(R(4), 1) & 0x1u;
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(3)) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    R(3) = R(4) & R(0);
}

/* 0x80824E90: not read further (by use): no calls; fields + 4 */
static void kr_24e90(GM_CTX) {
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(0) = 2;
    R(3) = 0;
    R(4) = rotl32(R(4), 28) & 0xFu;
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(4)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    R(0) = rotl32(R(4), 1) & 0x1u;
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(3)) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    R(3) = R(4) & R(0);
}

/* 0x80824EC0: not read further (by use): no calls; fields + 4 */
static void kr_24ec0(GM_CTX) {
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(0) = 2;
    R(3) = 0;
    R(4) = rotl32(R(4), 24) & 0xFu;
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(4)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    R(0) = rotl32(R(4), 1) & 0x1u;
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(3)) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    R(3) = R(4) & R(0);
}

/* 0x80824EF0: not read further (by use): no calls; fields + 4 */
static void kr_24ef0(GM_CTX) {
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(0) = 2;
    R(3) = 0;
    R(4) = rotl32(R(4), 20) & 0xFu;
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(4)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    R(0) = rotl32(R(4), 1) & 0x1u;
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(3)) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    R(3) = R(4) & R(0);
}

/* 0x80824F20: not read further (by use): calls checkWater__5dBc_cFffUcPf, hle_fn_800E78E0; fields + 911 */
static void kr_24f20(GM_CTX) {
    I2_FN(0x80824F20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    NV_R(24, R(3));
    LFS(30, F_0_81D8);
    LFS(31, F_16);
    NV_R(29, R(24));
    NV_R(28, R(3) + 5292);
    NV_R(27, R(3) + 4172);
    NV_R(26, 0);
    NV_R(30, 0x80960000u);
    NV_R(31, 0x80370000u);
    for (;;) {
        if (CMPU(R(26), 0x1u) <= 0) {
            LFS(29, R(29) + 5296);
            NV_R(25, 0);
            for (;;) {
                STFS(sp + 8, 30);
                FU(2) = FU(29);
                R(4) = sp + 8;
                LFS(1, R(29) + 5292);
                R(3) = gm_u8(R(24) + 911);
                BL(0x80824FA0u, checkWater__5dBc_cFffUcPf_80075270);
                if (CMPS(R(3), 0) != 0) {
                    LFS(0, sp + 8);
                    STFS(R(29) + 5296, 0);
                } else {
                    NV_R(25, R(25) + 1);
                    FS(29, F(29) - F(31));
                    if (CMPS(R(25), 3) < 0) { GM_LOOP(); continue; }
                }
                break;
            }
            R(12) = gm_u32(R(27) + 0);
            R(3) = R(27);
            R(4) = R(28);
            R(5) = 0;
            R(12) = gm_u32(R(12) + 176);
            R(6) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80824FE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = R(26) - 2;
            if (CMPU(R(0), 0x1u) <= 0) {
                R(3) = sp + 12;
                R(4) = R(24) + 1008;
                R(5) = R(30) + 13456;
                R(6) = R(31) + 32200;
                BL(0x80825008u, hle_fn_800E78E0);
                R(12) = gm_u32(R(27) + 0);
                R(3) = R(27);
                R(4) = sp + 12;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 176);
                R(6) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x80825028u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(28, R(28) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
        NV_R(27, R(27) + 276);
        NV_R(29, R(29) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x80825070: not read further (by use): no calls; fields + 172, + 176, + 180 */
static void kr_25070(GM_CTX) {
    I2_FN(0x80825070u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = KR_DATA_34B0;
    R(6) = sp + 8;
    R(7) = 0;
    LFS(0, R(3) + AC_POS_Z);
    R(8) = 0;
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 5340; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x808250BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808250D0: daKokoopaRing_c::initializeState_Wait (its StateID's, sinit) */
static void kr_initializeState_Wait(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_81D8);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x808250F0: daKokoopaRing_c::executeState_Wait (its StateID's, sinit) */
static void kr_executeState_Wait(GM_CTX) {
    I2_FN(0x808250F0u);
    NV_R(31, R(3));
    BL(0x80825108u, hle_fn_2_B78C0);
    R(0) = gm_u32(R(31) + 1328);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KR_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80825130u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80825150: daKokoopaRing_c::finalizeState_Wait (its StateID's, sinit) */
static void kr_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80825160: daKokoopaRing_c::initializeState_Vanish (its StateID's, sinit) */
static void kr_initializeState_Vanish(GM_CTX) {
    I2_FN(0x80825160u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80825184u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80825198u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KR_SID_MOVE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808251B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808251C0u, hle_fn_2_B7570);
    } else {
        R(3) = R(31);
        BL(0x808251CCu, hle_Delete__7fBase_cFv);
    }
}

/* 0x808251E0: daKokoopaRing_c::executeState_Vanish (its StateID's, sinit) */
static void kr_executeState_Vanish(GM_CTX) {
    return;
}

/* 0x808251F0: daKokoopaRing_c::finalizeState_Vanish (its StateID's, sinit) */
static void kr_finalizeState_Vanish(GM_CTX) {
    return;
}

/* 0x80825200: not read further (by use): calls checkGround__5dBc_cFPC7mVec3_cPfUcUcSc, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c, setWaterInWave__5dBg_cFffUc, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer_80198FC0; fields + 172, + 911, + 4160 */
static void kr_25200(GM_CTX) {
    I2_FN(0x80825200u);
    gptr sp = gm_frame_sp;
    R(6) = 1;
    R(7) = -1;
    R(4) = sp + 8;
    FU(31) = FU(1);
    NV_R(31, KR_RO_81D8);
    NV_R(30, 0);
    LFS(0, R(31) + 24);
    NV_R(29, R(3));
    LFS(2, R(3) + AC_POS_X);
    R(3) = sp + 36;
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    STFS(sp + 8, 1);
    R(5) = gm_u8(R(29) + 911);
    BL(0x80825264u, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc_800757B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, sp + 8);
        LFS(0, R(31) + 28);
        FS(1, F(31) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            NV_R(30, 1);
        }
    }
    R(0) = gm_u8(R(29) + 4160);
    R(4) = 0;
    R(5) = gm_u8(R(29) + 911);
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(30), 0) != 0) {
            R(4) = 1;
        }
    }
    LFS(0, R(31) + 12);
    R(0) = (uint32_t)-(int32_t)R(4);
    R(3) = 0x80430000u;
    STFS(sp + 24, 0);
    R(0) = R(0) | R(4);
    R(5) = rotl32(R(5), 16) & 0xFFFF0000u;
    STFS(sp + 28, 0);
    R(4) = sp + 36;
    R(3) = gm_u32(R(3) - 24856);
    R(5) = (rotl32(R(0), 1) & 0x1u) | (R(5) & ~0x1u);
    STFS(sp + 32, 0);
    R(7) = sp + 24;
    R(6) = -1;
    BL(0x808252DCu, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
    R(0) = gm_u8(R(29) + 4160);
    R(3) = 0x80430000u;
    FU(2) = FU(31);
    R(3) = gm_u32(R(3) - 25136);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(1, R(29) + AC_POS_X);
    R(4) = 7;
    if (!CR_BIT(ctx, 2)) {
        R(4) = 6;
    }
    BL(0x80825304u, hle_setWaterInWave__5dBg_cFffUc);
    R(3) = 0x80430000u;
    NV_R(30, gm_u8(R(29) + 4160));
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 16;
    R(4) = sp + 36;
    BL(0x8082531Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 16;
    R(6) = (int16_t)R(30);
    R(4) = 642;
    R(7) = 0;
    BL(0x80825334u, YetAnotherSoundPlayer_80198FC0);
}

/* 0x80825360: daKokoopaRing_c::initializeState_Move (its StateID's, sinit) */
static void kr_initializeState_Move(GM_CTX) {
    I2_FN(0x80825360u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 40, R(0));
    NV_R(29, R(3));
    NV_R(30, KR_PROFILE);
    gm_set_u32(sp + 48, R(0));
    NV_R(31, KR_RO_81D8);
    BL(0x808253A8u, hle_fn_2_B7710);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_4 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 12);
        STFS(R(29) + 4108, 0);
        skip_4 = 1;
    }
    if (!skip_4) {
        R(3) = R(29);
        BL(0x808253C4u, hle_fn_2_B7710);
        if (CMPS(R(3), 1) == 0) {
            R(3) = KR_RO_820C;
            LFS(0, R(3) + 88);
            STFS(R(29) + 4108, 0);
            skip_4 = 1;
        }
        if (!skip_4) {
            LFS(0, R(31) + 12);
            STFS(R(29) + 4108, 0);
        }
    }
    R(3) = 0x88890000u;
    R(5) = KR_RO_820C;
    R(10) = 15;
    R(0) = gm_u32(R(5) + 28);
    R(6) = R(3) - 30583;
    R(3) = gm_u32(R(5) + 32);
    R(8) = R(29);
    { uint32_t a_ = R(0); R(7) = 0x78u - a_; ctx->xer_ca = 0x78u >= a_; }
    R(0) = gm_u32(R(5) + 36);
    R(4) = (((int64_t)(int32_t)R(6) * (int32_t)R(7)) >> 32);
    R(12) = gm_u32(R(5) + 40);
    R(11) = gm_u32(R(5) + 44);
    R(9) = R(29);
    R(4) = R(4) + R(7);
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(5) = (v_ >> 6); }
    { uint32_t a_ = R(3); R(4) = 0x78u - a_; ctx->xer_ca = 0x78u >= a_; }
    R(3) = (((int64_t)(int32_t)R(6) * (int32_t)R(4)) >> 32);
    NV_R(26, rotl32(R(5), 1) & 0x1u);
    R(5) = R(5) + R(26);
    R(3) = R(3) + R(4);
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(3) = (v_ >> 6); }
    { uint32_t a_ = R(0); R(0) = 0x78u - a_; ctx->xer_ca = 0x78u >= a_; }
    NV_R(26, (((int64_t)(int32_t)R(6) * (int32_t)R(0)) >> 32));
    NV_R(27, rotl32(R(3), 1) & 0x1u);
    R(3) = R(3) + R(27);
    NV_R(27, R(26) + R(0));
    { int32_t v_ = (int32_t)R(27); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(28) = (v_ >> 6); }
    { uint32_t a_ = R(12); R(27) = 0x78u - a_; ctx->xer_ca = 0x78u >= a_; }
    R(12) = (((int64_t)(int32_t)R(6) * (int32_t)R(27)) >> 32);
    NV_R(26, rotl32(R(28), 1) & 0x1u);
    NV_R(26, R(28) + R(26));
    R(12) = R(12) + R(27);
    { int32_t v_ = (int32_t)R(12); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(28) = (v_ >> 6); }
    { uint32_t a_ = R(11); R(12) = 0x78u - a_; ctx->xer_ca = 0x78u >= a_; }
    R(6) = (((int64_t)(int32_t)R(6) * (int32_t)R(12)) >> 32);
    R(11) = rotl32(R(28), 1) & 0x1u;
    NV_R(28, R(28) + R(11));
    R(5) = ((int32_t)R(5) * 120);
    R(6) = R(6) + R(12);
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(6) = (v_ >> 6); }
    R(3) = ((int32_t)R(3) * 120);
    R(5) = R(7) - R(5);
    gm_set_u32(R(29) + 3264, R(5));
    R(11) = rotl32(R(6), 1) & 0x1u;
    R(5) = ((int32_t)R(26) * 120);
    R(6) = R(6) + R(11);
    R(3) = R(4) - R(3);
    gm_set_u32(R(29) + 3268, R(3));
    R(3) = ((int32_t)R(28) * 120);
    R(0) = R(0) - R(5);
    gm_set_u32(R(29) + 3272, R(0));
    R(0) = ((int32_t)R(6) * 120);
    R(3) = R(27) - R(3);
    gm_set_u32(R(29) + 3276, R(3));
    R(0) = R(12) - R(0);
    gm_set_u32(R(29) + 3280, R(0));
    ctx->ctr = R(10);
    for (;;) {
        LFS(0, R(29) + AC_POS_X);
        STFS(R(8) + 1344, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(8) + 1348, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(8) + 1352, 0);
        LFS(0, R(29) + 4108);
        STFS(R(9) + 2784, 0);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(8) + 1356, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(8) + 1360, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(8) + 1364, 0);
        LFS(0, R(29) + 4108);
        STFS(R(9) + 2788, 0);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(8) + 1368, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(8) + 1372, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(8) + 1376, 0);
        LFS(0, R(29) + 4108);
        STFS(R(9) + 2792, 0);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(8) + 1380, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(8) + 1384, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(8) + 1388, 0);
        LFS(0, R(29) + 4108);
        STFS(R(9) + 2796, 0);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(8) + 1392, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(8) + 1396, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(8) + 1400, 0);
        LFS(0, R(29) + 4108);
        STFS(R(9) + 2800, 0);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(8) + 1404, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(8) + 1408, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(8) + 1412, 0);
        LFS(0, R(29) + 4108);
        STFS(R(9) + 2804, 0);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(8) + 1416, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(8) + 1420, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(8) + 1424, 0);
        LFS(0, R(29) + 4108);
        STFS(R(9) + 2808, 0);
        LFS(0, R(29) + AC_POS_X);
        STFS(R(8) + 1428, 0);
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(8) + 1432, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(8) + 1436, 0);
        R(8) = R(8) + 96;
        LFS(0, R(29) + 4108);
        STFS(R(9) + 2812, 0);
        R(9) = R(9) + 32;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = R(29);
    BL(0x808255E4u, hle_fn_2_B76E0);
    R(0) = gm_u32(R(29) + 4168);
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = sp + 10;
    R(0) = rotl32(R(0), 13) & 0xFFFFE000u;
    st16(base, sp + 10, R(0));
    R(4) = KR_RO_820C;
    NV_R(25, (int16_t)R(0));
    LFS(30, R(4) + R(3));
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 32);
    FS(1, F(0) * F(1));
    BL(0x80825618u, hle_CosFIdx__Q24nw4r4mathFf);
    st16(base, sp + 8, R(25));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 32);
    FS(1, F(0) * F(1));
    BL(0x80825634u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = R(25) - 16384;
    FS(2, F(30) * F(1));
    FS(1, F(30) * F(31));
    R(0) = R(0) & 0xFFFFu;
    LFS(0, R(31) + 0);
    cr_cmp_u(ctx, 0, R(0), 0x7FFFu);
    STFS(R(29) + AC_SPEED_X, 1);
    R(0) = 1;
    STFS(R(29) + AC_SPEED_Y, 2);
    STFS(R(29) + AC_SPEED_Z, 0);
    if (!CR_BIT(ctx, 1)) {
        R(0) = 0;
    }
    R(0) = cntlzw(R(0));
    NV_R(27, KR_RO_820C);
    NV_R(28, R(29));
    R(0) = rotl32(R(0), 27) & 0xFFu;
    gm_set_u8(R(29) + 840, (uint8_t)R(0));
    LFS(31, R(27) + 80);
    NV_R(25, R(29));
    NV_R(26, R(29) + 3284);
    NV_R(24, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + 1340);
        if (CMPS(R(24), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(26);
        R(4) = R(29);
        R(5) = R(30) + 12;
        BL(0x808256A0u, hle_ActivePhysics_InitWithStruct);
        R(0) = gm_u32(R(28) + 3264);
        R(3) = R(26);
        LFS(0, R(27) + 8);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(29) + R(0);
        FS(1, F(31) * F(0));
        LFS(0, R(4) + 2784);
        FS(0, F(0) * F(1));
        STFS(R(25) + 3320, 0);
        STFS(R(25) + 3324, 0);
        BL(0x808256CCu, hle_ActivePhysics_AddToList);
        NV_R(26, R(26) + 164);
        NV_R(27, R(27) + 4);
        NV_R(28, R(28) + 4);
        NV_R(25, R(25) + 164);
        NV_R(24, R(24) + 1);
    }
    R(0) = gm_u32(R(30) + 48);
    gm_set_u32(R(29) + 4112, R(0));
    R(4) = R(30) + 48;
    R(5) = KR_RO_820C;
    { uint32_t ea_ = (R(31) + 40); FU(1) = ld64(base, ea_); }
    R(0) = gm_u32(R(4) + 4);
    R(3) = R(30) + 64;
    LFS(0, R(31) + 36);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    LFS(2, R(5) + 8);
    { uint32_t ea_ = sp + 40; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(1));
    FS(3, F(3) / F(0));
    FS(3, F(3) * F(2));
    FS(3, F(0) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 60);
    gm_set_u32(R(29) + 4116, R(0));
    R(0) = gm_u32(R(4) + 8);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 52, R(0));
    { uint32_t ea_ = sp + 48; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(1));
    FS(3, F(3) / F(0));
    FS(3, F(3) * F(2));
    FS(3, F(0) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 64; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 68);
    gm_set_u32(R(29) + 4120, R(0));
    R(0) = gm_u32(R(4) + 12);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    { uint32_t ea_ = sp + 40; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(1));
    FS(3, F(3) / F(0));
    FS(3, F(3) * F(2));
    FS(3, F(0) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 72; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 76);
    gm_set_u32(R(29) + 4124, R(0));
    R(0) = gm_u32(R(30) + 64);
    gm_set_u32(R(29) + 4128, R(0));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 52, R(0));
    { uint32_t ea_ = sp + 48; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(1));
    FS(3, F(3) / F(0));
    FS(3, F(3) * F(2));
    FS(3, F(0) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 80; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 84);
    gm_set_u32(R(29) + 4132, R(0));
    R(0) = gm_u32(R(3) + 8);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    { uint32_t ea_ = sp + 40; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(1));
    FS(3, F(3) / F(0));
    FS(3, F(3) * F(2));
    FS(3, F(0) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 88; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 92);
    gm_set_u32(R(29) + 4136, R(0));
    R(0) = gm_u32(R(3) + 12);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 52, R(0));
    { uint32_t ea_ = sp + 48; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(1));
    FS(3, F(3) / F(0));
    FS(3, F(3) * F(2));
    FS(3, F(0) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 96; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 100);
    gm_set_u32(R(29) + 4140, R(0));
    R(0) = gm_u32(R(30) + 80);
    R(8) = R(30) + 80;
    gm_set_u32(R(29) + 4144, R(0));
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(29) + 4128;
    R(0) = gm_u32(R(8) + 4);
    R(6) = R(29) + 4112;
    R(7) = R(29) + 4144;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    { uint32_t ea_ = sp + 40; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(1));
    FS(3, F(3) / F(0));
    FS(3, F(3) * F(2));
    FS(3, F(0) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 104; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 108);
    gm_set_u32(R(29) + 4148, R(0));
    R(0) = gm_u32(R(8) + 8);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 52, R(0));
    { uint32_t ea_ = sp + 48; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(1));
    FS(3, F(3) / F(0));
    FS(3, F(3) * F(2));
    FS(3, F(0) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 112; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 116);
    gm_set_u32(R(29) + 4152, R(0));
    R(0) = gm_u32(R(8) + 12);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    { uint32_t ea_ = sp + 40; FU(3) = ld64(base, ea_); }
    FS(1, F(3) - F(1));
    FS(1, F(1) / F(0));
    FS(1, F(1) * F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 120; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 4156, R(0));
    BL(0x808258ECu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(1, R(29) + AC_POS_X);
    R(4) = 0;
    LFS(2, R(29) + AC_POS_Y);
    R(3) = gm_u8(R(29) + 911);
    BL(0x80825900u, checkWater__5dBc_cFffUcPf_80075270);
    R(0) = R(3) - 1;
    R(3) = R(29);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    gm_set_u8(R(29) + 4160, (uint8_t)R(0));
    BL(0x80825918u, hle_fn_2_B7220);
    R(3) = sp + 24;
    R(4) = R(29) + 1008;
    R(5) = R(30) + 120;
    R(6) = D_80377DC8;
    BL(0x80825930u, hle_fn_800E78E0);
    LFS(0, R(29) + AC_SCALE_Z);
    R(3) = R(29) + 4724;
    LFS(1, R(29) + AC_SCALE_Y);
    R(4) = R(30) + 176;
    LFS(2, R(29) + AC_SCALE_X);
    R(6) = sp + 24;
    STFS(sp + 12, 2);
    R(8) = sp + 12;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    R(12) = gm_u32(R(29) + 4724);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80825970u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 5000);
    R(3) = R(29) + 5000;
    R(4) = R(30) + 196;
    R(6) = sp + 24;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80825998u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x808259A4u, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_3 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29) + 492;
        R(4) = 0;
        BL(0x808259B8u, checkHead__5dBc_cFUl_8006EF40);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(29) + 492;
            BL(0x808259C8u, checkFoot__5dBc_cFv_8006DB30);
            if (CMPS(R(3), 0) == 0) skip_3 = 1;
        }
    }
    if (!skip_3) {
        R(3) = R(29);
        BL(0x808259D8u, hle_fn_2_B7570);
    }
    R(0) = 0;
    gm_set_u32(R(29) + 4164, R(0));
    { uint32_t ea_ = (uint32_t)sp + 184; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 176; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 168; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 160; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 160;
}

/* 0x80825A10: daKokoopaRing_c::executeState_Move (its StateID's, sinit) */
static void kr_executeState_Move(GM_CTX) {
    I2_FN(0x80825A10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    NV_R(30, KR_RO_81D8);
    NV_R(27, R(3));
    LFS(0, R(30) + 0);
    NV_R(29, KR_PROFILE);
    STFS(sp + 16, 0);
    R(4) = sp + 16;
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    R(3) = gm_u8(R(3) + 911);
    BL(0x80825A5Cu, checkWater__5dBc_cFffUcPf_80075270);
    LFS(0, R(27) + AC_SPEED_Z);
    R(4) = KR_RO_820C;
    LFS(1, R(27) + AC_SPEED_Y);
    LFS(2, R(27) + AC_SPEED_X);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    STFS(sp + 112, 2);
    NV_R(31, R(3));
    LFS(3, R(4) + 84);
    STFS(sp + 116, 1);
    STFS(sp + 120, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(30) + 12);
    }
    LFS(2, R(27) + AC_SPEED_X);
    R(3) = R(27);
    LFS(1, R(27) + AC_SPEED_Y);
    LFS(0, R(27) + AC_SPEED_Z);
    FS(2, F(2) * F(3));
    FS(1, F(1) * F(3));
    FS(0, F(0) * F(3));
    STFS(R(27) + AC_SPEED_X, 2);
    STFS(R(27) + AC_SPEED_Y, 1);
    STFS(R(27) + AC_SPEED_Z, 0);
    BL(0x80825AC0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(30) + 12);
    LFS(0, R(27) + 4108);
    R(3) = KR_RO_820C;
    LFS(4, sp + 112);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    FS(1, F(1) - F(0));
    LFS(0, R(3) + 72);
    LFS(3, sp + 116);
    LFS(2, sp + 120);
    STFS(R(27) + AC_SPEED_X, 4);
    FS(1, F(1) * F(0));
    STFS(R(27) + AC_SPEED_Y, 3);
    STFS(R(27) + AC_SPEED_Z, 2);
    STFS(sp + 12, 1);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 84);
        FS(0, F(1) * F(0));
        STFS(sp + 12, 0);
    }
    R(4) = 0x80940000u;
    R(3) = R(27) + 4104;
    NV_R(28, R(4) - 32244);
    LFS(1, R(28) + 64);
    R(4) = sp + 12;
    BL(0x80825B24u, hle_fn_2_5C0F0);
    F(0) = frsp(F(1));
    LFS(2, R(27) + 4108);
    STFS(R(27) + 4104, 1);
    R(3) = R(27) + 4108;
    LFS(1, R(28) + 68);
    R(4) = sp + 8;
    FS(0, F(2) + F(0));
    STFS(sp + 8, 0);
    BL(0x80825B48u, hle_fn_2_5C0F0);
    R(5) = gm_u32(R(27) + 3264);
    R(4) = 0x88890000u;
    R(3) = gm_u32(R(27) + 3268);
    R(4) = R(4) - 30583;
    R(5) = R(5) + 1;
    R(6) = gm_u32(R(27) + 3272);
    R(3) = R(3) + 1;
    R(8) = gm_u32(R(27) + 3276);
    R(9) = (((int64_t)(int32_t)R(4) * (int32_t)R(5)) >> 32);
    R(0) = R(6) + 1;
    R(7) = gm_u32(R(27) + 3280);
    R(11) = R(8) + 1;
    STFS(R(27) + 4108, 1);
    R(6) = R(27);
    R(8) = R(7) + 1;
    R(7) = R(9) + R(5);
    R(9) = (((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32);
    LFS(0, R(27) + AC_POS_X);
    { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(12) = (v_ >> 6); }
    LFS(2, R(28) + 80);
    R(10) = (((int64_t)(int32_t)R(4) * (int32_t)R(3)) >> 32);
    R(9) = R(9) + R(0);
    R(7) = R(10) + R(3);
    { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(26) = (v_ >> 6); }
    R(10) = rotl32(R(12), 1) & 0x1u;
    R(7) = (((int64_t)(int32_t)R(4) * (int32_t)R(11)) >> 32);
    NV_R(25, R(12) + R(10));
    { int32_t v_ = (int32_t)R(9); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(10) = (v_ >> 6); }
    R(9) = rotl32(R(26), 1) & 0x1u;
    R(12) = rotl32(R(10), 1) & 0x1u;
    NV_R(26, R(26) + R(9));
    R(7) = R(7) + R(11);
    R(12) = R(10) + R(12);
    { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(9) = (v_ >> 6); }
    R(4) = (((int64_t)(int32_t)R(4) * (int32_t)R(8)) >> 32);
    R(10) = rotl32(R(9), 1) & 0x1u;
    R(9) = R(9) + R(10);
    R(7) = R(4) + R(8);
    R(10) = ((int32_t)R(25) * 120);
    R(4) = R(27);
    { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(7) = (v_ >> 6); }
    NV_R(25, R(5) - R(10));
    R(5) = rotl32(R(7), 1) & 0x1u;
    NV_R(26, ((int32_t)R(26) * 120));
    gm_set_u32(R(27) + 3264, R(25));
    R(7) = R(7) + R(5);
    R(5) = 0;
    R(10) = ((int32_t)R(12) * 120);
    R(3) = R(3) - R(26);
    gm_set_u32(R(27) + 3268, R(3));
    R(3) = ((int32_t)R(7) * 120);
    R(0) = R(0) - R(10);
    gm_set_u32(R(27) + 3272, R(0));
    R(9) = ((int32_t)R(9) * 120);
    R(3) = R(8) - R(3);
    gm_set_u32(R(27) + 3280, R(3));
    R(0) = R(11) - R(9);
    gm_set_u32(R(27) + 3276, R(0));
    R(0) = ((int32_t)R(25) * 12);
    R(3) = R(27) + R(0);
    STFS(R(3) + 1344, 0);
    LFS(0, R(27) + AC_POS_Y);
    STFS(R(3) + 1348, 0);
    LFS(0, R(27) + AC_POS_Z);
    STFS(R(3) + 1352, 0);
    R(0) = gm_u32(R(27) + 3264);
    LFS(0, R(27) + 4108);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(27) + R(0);
    STFS(R(3) + 2784, 0);
    for (;;) {
        R(0) = gm_u32(R(27) + 1340);
        if (CMPS(R(5), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(6) + 3264);
        R(5) = R(5) + 1;
        LFS(0, R(28) + 8);
        NV_R(28, R(28) + 4);
        R(0) = ((int32_t)R(0) * 12);
        LFS(3, R(27) + AC_POS_X);
        FS(1, F(2) * F(0));
        LFS(5, R(27) + AC_POS_Z);
        LFS(4, R(27) + AC_POS_Y);
        R(3) = R(27) + R(0);
        LFS(0, R(3) + 1344);
        LFS(6, R(3) + 1352);
        FS(7, F(0) - F(3));
        LFS(0, R(3) + 1348);
        FS(3, F(6) - F(5));
        FS(0, F(0) - F(4));
        STFS(R(4) + 3312, 7);
        STFS(R(4) + 3316, 0);
        R(0) = gm_u32(R(6) + 3264);
        R(6) = R(6) + 4;
        STFS(sp + 104, 0);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(27) + R(0);
        STFS(sp + 100, 7);
        LFS(0, R(3) + 2784);
        STFS(sp + 108, 3);
        FS(0, F(0) * F(1));
        STFS(R(4) + 3320, 0);
        STFS(R(4) + 3324, 0);
        R(4) = R(4) + 164;
    }
    R(3) = 0x80430000u;
    LFS(1, R(27) + AC_SPEED_Y);
    LFS(0, R(30) + 0);
    R(3) = gm_u32(R(3) - 25088);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(31, R(3) + 60);
    int skip_6 = 0;
    if (CR_BIT(ctx, 1)) {
        R(3) = R(27) + 492;
        R(4) = 0;
        BL(0x80825D10u, checkHead__5dBc_cFUl_8006EF40);
        if (CMPS(R(3), 0) != 0) {
            skip_6 = 1;
        }
    }
    int skip_7 = 0;
    if (!skip_6) {
        LFS(1, R(27) + AC_SPEED_Y);
        LFS(0, R(30) + 0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(30) + 4);
            LFS(1, R(27) + AC_POS_Y);
            FS(0, F(31) - F(0));
            if (wm_fge(GM_PASS, 1, 0)) {
                skip_6 = 1;
            }
        }
        if (!skip_6) {
            LFS(1, R(27) + AC_SPEED_Y);
            LFS(0, R(30) + 0);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                skip_7 = 1;
            }
            if (!skip_7) {
                R(3) = R(27) + 492;
                BL(0x80825D58u, checkFoot__5dBc_cFv_8006DB30);
                if (CMPS(R(3), 0) == 0) {
                    skip_7 = 1;
                }
            }
        }
    }
    if (!skip_7) {
        LFS(0, R(27) + AC_SPEED_Y);
        R(3) = KR_RO_820C;
        LFS(2, R(27) + 4104);
        FU(3) = FU(0) ^ 0x8000000000000000ull;
        LFS(1, R(3) + 60);
        LFS(0, R(30) + 0);
        FS(2, F(2) + F(1));
        STFS(R(27) + AC_SPEED_Y, 3);
        F(1) = frsp(F(3));
        STFS(R(27) + 4104, 2);
        LFS(2, R(27) + 3320);
        if (wm_fge(GM_PASS, 1, 0)) {
            FU(2) = FU(2) ^ 0x8000000000000000ull;
        }
        LFS(0, R(27) + AC_POS_Y);
        R(3) = R(29) + 212;
        LFS(1, R(27) + AC_POS_X);
        R(5) = sp + 88;
        FS(2, F(2) + F(0));
        LFS(0, R(30) + 20);
        STFS(sp + 88, 1);
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 92, 2);
        STFS(sp + 96, 0);
        BL(0x80825DD4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(4) = R(27);
        R(3) = sp + 52;
        BL(0x80825DE0u, hle_Actor_GetVec3WithValuesAdded);
        R(3) = 0x80430000u;
        NV_R(26, gm_u8(R(27) + 4160));
        NV_R(25, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 32;
        R(4) = sp + 52;
        BL(0x80825DF8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(25);
        R(5) = sp + 32;
        R(6) = (int16_t)R(26);
        R(4) = 1358;
        R(7) = 0;
        BL(0x80825E10u, YetAnotherSoundPlayer_80198FC0);
    }
    R(3) = R(27) + 492;
    R(4) = 0;
    BL(0x80825E1Cu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(27) + AC_SPEED_X);
        R(3) = KR_RO_820C;
        R(0) = gm_u8(R(27) + 840);
        FU(4) = FU(0) ^ 0x8000000000000000ull;
        LFS(3, R(27) + 4104);
        LFS(2, R(3) + 60);
        R(0) = R(0) ^ 0x1u;
        LFS(0, R(30) + 0);
        F(1) = frsp(F(4));
        FS(2, F(3) + F(2));
        gm_set_u8(R(27) + 840, (uint8_t)R(0));
        LFS(3, R(27) + 3320);
        cr_fcmp(ctx, 0, F(1), F(0));
        STFS(R(27) + AC_SPEED_X, 4);
        STFS(R(27) + 4104, 2);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            FU(3) = FU(3) ^ 0x8000000000000000ull;
        }
        LFS(0, R(27) + AC_POS_X);
        R(3) = R(29) + 212;
        LFS(2, R(27) + AC_POS_Y);
        R(5) = sp + 76;
        FS(1, F(3) + F(0));
        LFS(0, R(30) + 20);
        STFS(sp + 80, 2);
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 76, 1);
        STFS(sp + 84, 0);
        BL(0x80825EA4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(4) = R(27);
        R(3) = sp + 40;
        BL(0x80825EB0u, hle_Actor_GetVec3WithValuesAdded);
        R(3) = 0x80430000u;
        NV_R(26, gm_u8(R(27) + 4160));
        NV_R(25, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 24;
        R(4) = sp + 40;
        BL(0x80825EC8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(25);
        R(5) = sp + 24;
        R(6) = (int16_t)R(26);
        R(4) = 1358;
        R(7) = 0;
        BL(0x80825EE0u, YetAnotherSoundPlayer_80198FC0);
    }
    R(0) = gm_u8(R(27) + 4160);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_5 = 0;
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(31), 1) == 0) {
            R(0) = 1;
            gm_set_u8(R(27) + 4160, (uint8_t)R(0));
            R(3) = R(27);
            LFS(1, sp + 16);
            BL(0x80825F08u, hle_fn_2_B7A50);
            skip_5 = 1;
        }
    }
    if (!skip_5) {
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(31), 0) == 0) {
                R(0) = 0;
                gm_set_u8(R(27) + 4160, (uint8_t)R(0));
                R(3) = 0x80430000u;
                LFS(1, R(27) + AC_POS_X);
                R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
                R(4) = sp + 16;
                R(3) = gm_u8(R(27) + 911);
                LFS(0, R(5) + 68);
                FS(2, F(31) - F(0));
                BL(0x80825F44u, checkWater__5dBc_cFffUcPf_80075270);
                if (CMPS(R(3), 1) == 0) {
                    LFS(1, sp + 16);
                    R(3) = R(27);
                    BL(0x80825F58u, hle_fn_2_B7A50);
                }
            }
        }
    }
    R(3) = sp + 64;
    R(4) = R(27) + 1008;
    R(5) = R(29) + 120;
    R(6) = D_80377DC8;
    BL(0x80825F70u, hle_fn_800E78E0);
    R(12) = gm_u32(R(27) + 5636);
    R(3) = R(27) + 5636;
    R(4) = R(29) + 228;
    R(6) = sp + 64;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80825F98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(27) + AC_POS_X);
    LFS(0, R(30) + 48);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        R(3) = R(27);
        BL(0x80825FB0u, hle_fn_2_B7740);
        if (CMPS(R(3), 0) != 0) {
            R(11) = sp + 160;
            return;
        }
        R(0) = gm_u32(R(27) + 4164);
        if (CMPS(R(0), 1000) < 0) {
            R(11) = sp + 160;
            return;
        }
    }
    R(3) = R(27);
    BL(0x80825FCCu, hle_fn_2_B7570);
    R(11) = sp + 160;
}

/* 0x80825FF0: daKokoopaRing_c::finalizeState_Move (its StateID's, sinit) */
static void kr_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80826000: daKokoopaRing_c::dtor (vtable 0x80963510 + 0x48) */
static void kr_dtor(GM_CTX) {
    I2_FN(0x80826000u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 296;
        R(4) = D_807C4890;
        R(6) = 2;
        R(3) = R(3) + 5340;
        BL(0x80826040u, __destroy_arr_802DCA98);
        NV_R(31, 0x80770000u);
        R(3) = R(29) + 5292;
        R(4) = R(31) - 3184;
        R(5) = 12;
        R(6) = 4;
        BL(0x80826058u, __destroy_arr_802DCA98);
        R(3) = R(29) + 4172;
        R(4) = D_807AF4E0;
        R(5) = 276;
        R(6) = 4;
        BL(0x80826070u, __destroy_arr_802DCA98);
        R(3) = R(29) + 3284;
        R(4) = ACTIVEPHYSICS___DT;
        R(5) = 164;
        R(6) = 5;
        BL(0x80826088u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1344;
        R(4) = R(31) - 3184;
        R(5) = 12;
        R(6) = 120;
        BL(0x8082609Cu, __destroy_arr_802DCA98);
        R(3) = R(29) + 1008;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 5;
        BL(0x808260B4u, __destroy_arr_802DCA98);
        R(3) = R(29) + 976;
        R(4) = -1;
        BL(0x808260C0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x808260CCu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x808260DCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80826100: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kr_sinit(GM_CTX) {
    I2_FN(0x80826100u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, KR_PROFILE);
    R(3) = R(29) + 656;
    NV_R(27, gm_u32(R(29) + 656));
    R(6) = R(29) + 668;
    R(5) = R(29) + 680;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, KR_BSS_A498);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 764;
    R(10) = gm_u32(R(29) + 668);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 680);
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
    BL(0x80826184u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, KR_DATA_3778);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80820000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 25472;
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
    BL(0x808261ECu, __register_global_object_8076D820);
    R(3) = R(29) + 692;
    R(6) = R(29) + 704;
    R(5) = R(29) + 716;
    NV_R(27, gm_u32(R(29) + 692));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 796;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 704);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 716);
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
    BL(0x8082624Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 25472;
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
    BL(0x808262A8u, __register_global_object_8076D820);
    R(3) = R(29) + 728;
    R(6) = R(29) + 740;
    R(5) = R(29) + 752;
    NV_R(27, gm_u32(R(29) + 728));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 832;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 740);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 752);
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
    BL(0x80826308u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 25472;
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
    BL(0x80826364u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80826500: the profile's build (KOKOOPA_SEARCH_FIRE): new daKokoopaSearchFire_c, its constructor inlined (the vtable 0x80963880) */
static void ksf_build(GM_CTX) {
    I2_FN(0x80826500u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 1752;
    BL(0x8082651Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8082652Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = KSF_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80826540u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x80826550u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1072, R(30));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(29) + 1088;
        gm_set_u32(R(29) + 1080, R(30));
        gm_set_u32(R(29) + 1084, R(30));
        BL(0x80826570u, hle___ct__12mAllocator_cFv);
        NV_R(27, R(29) + 1160);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(27);
        gm_set_u32(R(29) + 1116, R(30));
        gm_set_u32(R(29) + 1120, R(30));
        BL(0x80826590u, hle___ct__Q23EGG6EffectFv);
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
        BL(0x808265C0u, hle___ct__Q23EGG6EffectFv);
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

/* 0x80826600: daKokoopaSearchFire_c::create (vtable 0x80963880 + 0x8) */
static void ksf_create(GM_CTX) {
    I2_FN(0x80826600u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, KSF_RO_8278);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 1140, R(0));
    BL(0x8082662Cu, hle_fn_2_B8F20);
    LFS(0, R(31) + 72);
    R(4) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    R(3) = R(30) + 492;
    R(5) = R(31) + 48;
    R(6) = R(31) + 36;
    STFS(R(30) + AC_SCALE_Y, 0);
    R(7) = R(31) + 60;
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80826654u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 0;
    BL(0x80826664u, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u32(R(30) + AC_PROPERTIES);
    LFS(2, R(31) + 76);
    R(3) = R(30) + 916;
    LFS(1, R(31) + 80);
    R(0) = R(0) | 0x80u;
    LFS(0, R(31) + 84);
    R(4) = KSF_SID_WAIT;
    gm_set_u32(R(30) + AC_PROPERTIES, R(0));
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 1);
    STFS(R(30) + 808, 0);
    STFS(R(30) + 812, 0);
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808266B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808266D0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064BE0, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1072 (by use) */
static void ksf_createModel_66d0(GM_CTX) {
    I2_FN(0x808266D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, KSF_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80826710u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 40;
    R(3) = R(3) + 4;
    BL(0x80826728u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) + 56;
    BL(0x80826738u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x8082675Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x80826764u, hle_fn_80064BE0);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 56;
    BL(0x80826770u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1072, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x80826798u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1072);
    R(3) = R(29) + 1076;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1008;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x808267B8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(29) + 1076;
    R(4) = 0;
    R(5) = 0;
    BL(0x808267C8u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1008;
    LFS(1, F_1_82C0);
    R(4) = R(29) + 1076;
    BL(0x808267DCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 976;
    BL(0x808267E4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80826800: daKokoopaSearchFire_c::execute (vtable 0x80963880 + 0x20) */
static void ksf_execute(GM_CTX) {
    I2_FN(0x80826800u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80826818u, hle_GetObjectParent);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_8 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1528);
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) > 0) skip_8 = 1;
    }
    if (!skip_8) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KSF_SID_VANISH;
        ctx->ctr = R(12);
        { ctx->lr = 0x8082684Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80826860u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80826880: daKokoopaSearchFire_c::preDraw (vtable 0x80963880 + 0x30) */
static void ksf_preDraw(GM_CTX) {
    I2_FN(0x80826880u);
    NV_R(31, R(3));
    BL(0x80826898u, hle_AlwaysDrawFlag);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808268BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = KSF_SID_WAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808268D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80826900: daKokoopaSearchFire_c::draw (vtable 0x80963880 + 0x2C) */
static void ksf_draw(GM_CTX) {
    I2_FN(0x80826900u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082691Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80826930: daKokoopaSearchFire_c::deleteReady (vtable 0x80963880 + 0x38) */
static void ksf_deleteReady(GM_CTX) {
    return;
}

/* 0x80826940: daKokoopaSearchFire_c::doDelete (vtable 0x80963880 + 0x14) */
static void ksf_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80826950: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1150 (by use) */
static void ksf_calcModel_6950(GM_CTX) {
    I2_FN(0x80826950u);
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
    st16(base, sp + 24, R(0));
    R(6) = (int16_t)ld16(base, (R(3) + 1150));
    R(3) = sp + 28;
    R(0) = R(6) - 16384;
    st16(base, sp + 24, R(0));
    BL(0x808269B0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x808269C4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808269D8u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808269ECu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80826A00u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80826A0Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80826A18u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x80826A24u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x80826A2Cu, hle_fn_2_B9290);
}

/* 0x80826A40: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ksf_26a40(GM_CTX) {
    I2_FN(0x80826A40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x80826A5Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = KSF_DATA_37E8;
    BL(0x80826A70u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1008;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 16;
    BL(0x80826A90u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 16;
    R(4) = R(31) + 1124;
    BL(0x80826A9Cu, hle_fn_8016F130);
}

/* 0x80826AB0: not read further (by use): calls ksf_26c10; fields + 4, + 161 */
static void ksf_26ab0(GM_CTX) {
    I2_FN(0x80826AB0u);
    NV_R(30, R(3));
    R(5) = gm_u32(R(4) + 4);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(5) + 96);
        R(3) = R(5);
        R(4) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80826AF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KSF_SID_HIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80826B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(30) + 161);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(30) + 161, (uint8_t)R(0));
        return;
    }
    if (CMPU(R(0), 0x3u) != 0) {
        R(0) = gm_u8(R(4) + 45);
        if (CMPU(R(0), 0x2u) == 0) {
            R(0) = gm_u8(R(3) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(3) + 161, (uint8_t)R(0));
            R(3) = R(31);
            BL(0x80826B4Cu, hle_fn_2_B9460);
        }
    }
}

/* 0x80826B70: not read further (by use): calls checkFoot__5dBc_cFv, ksf_26cb0, checkHead__5dBc_cFUl, checkWall__5dBc_cFPf */
static void ksf_26b70(GM_CTX) {
    I2_FN(0x80826B70u);
    NV_R(31, R(3));
    R(3) = R(3) + 492;
    BL(0x80826B8Cu, checkFoot__5dBc_cFv_8006DB30);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80826BA0u, hle_fn_2_B9500);
        R(3) = 1;
        return;
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80826BB4u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x80826BC8u, hle_fn_2_B9500);
        R(3) = 1;
        return;
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80826BDCu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 2;
        BL(0x80826BF0u, hle_fn_2_B9500);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80826C10: probably a sound at a position (startSound / holdSound); calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, Delete__7fBase_cFv (by use) */
static void ksf_playSound_6c10(GM_CTX) {
    I2_FN(0x80826C10u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(6) = 0;
    NV_R(30, R(3));
    R(3) = KSF_DATA_37F8;
    R(5) = R(30) + AC_POS_X;
    R(7) = R(30) + AC_SCALE_X;
    BL(0x80826C44u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = R(30) + AC_POS_X;
    R(3) = KSF_DATA_3808;
    R(7) = R(30) + AC_SCALE_X;
    R(4) = 0;
    R(6) = 0;
    BL(0x80826C60u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x80826C74u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1311;
    R(6) = 0;
    BL(0x80826C88u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(30);
    BL(0x80826C90u, hle_Delete__7fBase_cFv);
}

/* 0x80826CB0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180, + 232 (by use) */
static void ksf_effect_6cb0(GM_CTX) {
    I2_FN(0x80826CB0u);
    gptr sp = gm_frame_sp;
    if (CMPU(R(4), 0x2u) > 0) {
        return;
    }
    LFS(0, R(3) + 172);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    STFS(sp + 16, 0);
    R(0) = 0;
    LFS(0, R(3) + 176);
    STFS(sp + 20, 0);
    LFS(0, R(3) + 180);
    STFS(sp + 24, 0);
    st16(base, sp + 8, R(0));
    st16(base, sp + 10, R(0));
    st16(base, sp + 12, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80940000u;
        LFS(1, R(3) + 232);
        LFS(0, F_0_82C4);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 16384;
            st16(base, sp + 12, R(0));
        } else {
            R(0) = -16384;
            st16(base, sp + 12, R(0));
        }
    }
    R(5) = sp + 16;
    R(3) = KSF_DATA_3824;
    R(6) = sp + 8;
    R(4) = 0;
    R(7) = 0;
    BL(0x80826D3Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80826D50: not read further (by use): no calls; fields + 1456 */
static void ksf_26d50(GM_CTX) {
    R(12) = gm_u32(R(3) + 1456);
    R(4) = KSF_DATA_3838;
    R(6) = R(3) + 1124;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1456;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80826D80: not read further (by use): no calls; fields + 1160 */
static void ksf_26d80(GM_CTX) {
    R(12) = gm_u32(R(3) + 1160);
    R(4) = KSF_DATA_384C;
    R(6) = R(3) + AC_POS_X;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1160;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80826DB0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c (by use) */
static void ksf_effect_6db0(GM_CTX) {
    R(5) = R(3);
    R(3) = KSF_DATA_3864;
    R(4) = 0;
    R(5) = R(5) + 172;
    R(6) = 0;
    R(7) = 0;
    hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ctx, base); return;
}

/* 0x80826DD0: not read further (by use): calls getPlayer__9daPyMng_cFi, rndInt__8dGameComFUl */
static void ksf_26dd0(GM_CTX) {
    I2_FN(0x80826DD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(6) = 0x80940000u;
    { uint32_t ea_ = R(6) - 32048; R(5) = ld32(base, ea_); R(6) = ea_; }
    gm_set_u32(sp + 8, R(5));
    NV_R(29, sp + 8);
    R(4) = gm_u32(R(6) + 4);
    NV_R(28, 0);
    R(3) = gm_u32(R(6) + 8);
    NV_R(27, 0);
    R(0) = gm_u32(R(6) + 12);
    NV_R(30, 0x80430000u);
    gm_set_u32(sp + 12, R(4));
    NV_R(31, 1);
    gm_set_u32(sp + 16, R(3));
    gm_set_u32(sp + 20, R(0));
    for (;;) {
        R(3) = R(27);
        BL(0x80826E24u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(27) & 0xFFu;
            R(3) = gm_u8(R(30) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(29) + 0, R(27));
                NV_R(29, R(29) + 4);
                NV_R(28, R(28) + 1);
            }
        }
        NV_R(27, R(27) + 1);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(28);
    BL(0x80826E60u, rndInt__8dGameComFUl_800B2EE0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = sp + 8;
    R(11) = sp + 48;
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x80826E90: not read further (by use): calls getPlayer__9daPyMng_cFi, Actor_GetVec3WithValuesAdded, fn_801611C0; fields + 172, + 176, + 1156 */
static void ksf_26e90(GM_CTX) {
    I2_FN(0x80826E90u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1156);
    BL(0x80826EB8u, hle_getPlayer__9daPyMng_cFi);
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(4) = R(31);
    BL(0x80826EC8u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 20);
    R(4) = R(31);
    LFS(0, R(30) + AC_POS_X);
    R(3) = sp + 8;
    FS(31, F(1) - F(0));
    BL(0x80826EE0u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 12);
    FU(2) = FU(31);
    LFS(0, R(30) + AC_POS_Y);
    FS(1, F(1) - F(0));
    BL(0x80826EF4u, hle_fn_801611C0);
}

/* 0x80826F20: daKokoopaSearchFire_c::initializeState_Wait (its StateID's, sinit) */
static void ksf_initializeState_Wait(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_82C4);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80826F40: daKokoopaSearchFire_c::finalizeState_Wait (its StateID's, sinit) */
static void ksf_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80826F50: daKokoopaSearchFire_c::executeState_Wait (its StateID's, sinit) */
static void ksf_executeState_Wait(GM_CTX) {
    I2_FN(0x80826F50u);
    NV_R(31, R(3));
    BL(0x80826F68u, hle_fn_2_B95D0);
    R(0) = gm_u32(R(31) + 1120);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KSF_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80826F90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80826F98u, hle_fn_2_B91A0);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80826FACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80826FC0: daKokoopaSearchFire_c::initializeState_Move (its StateID's, sinit) */
static void ksf_initializeState_Move(GM_CTX) {
    I2_FN(0x80826FC0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80826FDCu, hle_GetObjectParent);
    NV_R(31, R(3));
    R(3) = R(30) + 328;
    BL(0x80826FE8u, hle_ActivePhysics_AddToList);
    R(3) = R(31);
    BL(0x80826FF0u, hle_fn_4_3DEB0);
    R(0) = 16;
    STFS(R(30) + AC_SPEED_F, 1);
    R(3) = R(30);
    gm_set_u32(R(30) + 1136, R(0));
    BL(0x80827004u, hle_fn_2_B9620);
    gm_set_u32(R(30) + 1156, R(3));
    R(3) = R(30);
    BL(0x80827010u, hle_fn_2_B96E0);
    st16(base, (R(30) + 1148), R(3));
    st16(base, (R(30) + 1150), R(3));
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_9 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = (int16_t)R(3);
        R(0) = R(3) - 12288;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x1000u) > 0) {
            skip_9 = 1;
        }
        if (!skip_9) {
            R(0) = 12288;
            st16(base, (R(30) + 1150), R(0));
            skip_9 = 1;
        }
    }
    if (!skip_9) {
        R(3) = (int16_t)R(3);
        R(0) = R(3) - 16384;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x1000u) <= 0) {
            R(0) = 20480;
            st16(base, (R(30) + 1150), R(0));
        }
    }
    R(3) = R(31);
    BL(0x80827068u, hle_fn_4_3DEE0);
    gm_set_u32(R(30) + 1152, R(3));
    R(5) = 0x80430000u;
    R(3) = sp + 8;
    R(4) = R(30) + AC_POS_X;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x80827080u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1309;
    R(6) = 0;
    BL(0x80827094u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x808270B0: daKokoopaSearchFire_c::finalizeState_Move (its StateID's, sinit) */
static void ksf_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808270C0: daKokoopaSearchFire_c::executeState_Move (its StateID's, sinit) */
static void ksf_executeState_Move(GM_CTX) {
    I2_FN(0x808270C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808270E0u, hle_GetObjectParent);
    R(12) = gm_u32(R(31) + 1076);
    NV_R(29, R(3));
    R(3) = R(31) + 1076;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808270F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80827100u, hle_fn_4_3DED0);
    R(0) = R(3);
    R(4) = (int16_t)ld16(base, (R(31) + 1148));
    R(3) = R(31) + 1150;
    R(5) = (int16_t)R(0);
    BL(0x80827114u, hle_SmoothRotation__FPsss);
    R(0) = (int16_t)ld16(base, (R(31) + 1150));
    R(3) = sp + 10;
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(30, 0x80940000u);
    LFS(0, F_0_00390625_82E0);
    FS(1, F(0) * F(1));
    BL(0x80827134u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + AC_SPEED_F);
    R(3) = sp + 8;
    R(0) = (int16_t)ld16(base, (R(31) + 1150));
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_SPEED_X, 0);
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) - 32032);
    FS(1, F(0) * F(1));
    BL(0x8082715Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + AC_SPEED_F);
    R(3) = R(31);
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_SPEED_Y, 0);
    BL(0x80827170u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = gm_u32(R(31) + 1136);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 1136, R(0));
        R(3) = R(31);
        BL(0x8082718Cu, hle_fn_2_B95D0);
    }
    R(3) = R(31);
    BL(0x80827194u, hle_fn_2_B95A0);
    R(3) = R(31);
    BL(0x8082719Cu, hle_fn_2_B93C0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 224);
        ctx->ctr = R(12);
        { ctx->lr = 0x808271B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x808271C0u, hle_Delete__7fBase_cFv);
        return;
    }
    R(3) = gm_u32(R(31) + 1152);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1152, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 228);
        ctx->ctr = R(12);
        { ctx->lr = 0x808271E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KSF_SID_VANISH;
        ctx->ctr = R(12);
        { ctx->lr = 0x80827204u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80827280u, hle_fn_2_B91A0);
        return;
    }
    R(3) = R(29);
    BL(0x80827210u, hle_fn_4_3DEC0);
    R(4) = gm_u32(R(31) + 1152);
    R(0) = divw((int32_t)R(4), (int32_t)R(3));
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(0) = R(4) - R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80827280u, hle_fn_2_B91A0);
        return;
    }
    R(3) = gm_u32(R(31) + 1156);
    BL(0x8082722Cu, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_10 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1156);
        R(3) = 0x80430000u;
        R(4) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
        R(3) = 1;
        R(0) = R(0) & 0xFFu;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) skip_10 = 1;
    }
    if (!skip_10) {
        R(3) = R(31);
        BL(0x8082725Cu, hle_fn_2_B9620);
        gm_set_u32(R(31) + 1156, R(3));
    }
    R(0) = gm_u32(R(31) + 1156);
    if (CMPU(R(0), 0x3u) <= 0) {
        R(3) = R(31);
        BL(0x80827274u, hle_fn_2_B96E0);
        st16(base, (R(31) + 1148), R(3));
    }
    R(3) = R(31);
    BL(0x80827280u, hle_fn_2_B91A0);
}

/* 0x808272A0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ksf_playSound_72a0(GM_CTX) {
    I2_FN(0x808272A0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x808272C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1310;
    R(6) = 0;
    BL(0x808272DCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x808272F0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ksf_playSound_72f0(GM_CTX) {
    I2_FN(0x808272F0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x80827318u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1407;
    R(6) = 0;
    BL(0x8082732Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80827340: daKokoopaSearchFire_c::initializeState_Hit (its StateID's, sinit) */
static void ksf_initializeState_Hit(GM_CTX) {
    I2_FN(0x80827340u);
    NV_R(31, R(3));
    BL(0x80827358u, hle_fn_2_B9600);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082736Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80827374u, hle_Delete__7fBase_cFv);
}

/* 0x80827390: daKokoopaSearchFire_c::finalizeState_Hit (its StateID's, sinit) */
static void ksf_finalizeState_Hit(GM_CTX) {
    return;
}

/* 0x808273A0: daKokoopaSearchFire_c::executeState_Hit (its StateID's, sinit) */
static void ksf_executeState_Hit(GM_CTX) {
    return;
}

/* 0x808273B0: daKokoopaSearchFire_c::initializeState_Vanish (its StateID's, sinit) */
static void ksf_initializeState_Vanish(GM_CTX) {
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x808273C0: daKokoopaSearchFire_c::finalizeState_Vanish (its StateID's, sinit) */
static void ksf_finalizeState_Vanish(GM_CTX) {
    return;
}

/* 0x808273D0: daKokoopaSearchFire_c::executeState_Vanish (its StateID's, sinit) */
static void ksf_executeState_Vanish(GM_CTX) {
    return;
}

/* 0x808273E0: daKokoopaSearchFire_c::dtor (vtable 0x80963880 + 0x48) */
static void ksf_dtor(GM_CTX) {
    I2_FN(0x808273E0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x5B0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80827424u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80827438u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x488u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80827454u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80827468u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1076;
    R(4) = -1;
    BL(0x80827474u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1008;
    R(4) = -1;
    BL(0x80827480u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x8082748Cu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80827498u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808274A8u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808274D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ksf_sinit(GM_CTX) {
    I2_FN(0x808274D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, KSF_PROFILE);
    R(3) = R(29) + 440;
    NV_R(27, gm_u32(R(29) + 440));
    R(6) = R(29) + 452;
    R(5) = R(29) + 464;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, KSF_BSS_A558);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 584;
    R(10) = gm_u32(R(29) + 452);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 464);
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
    BL(0x80827554u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, KSF_DATA_3A8C);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80820000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 30736;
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
    BL(0x808275BCu, __register_global_object_8076D820);
    R(3) = R(29) + 476;
    R(6) = R(29) + 488;
    R(5) = R(29) + 500;
    NV_R(27, gm_u32(R(29) + 476));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 620;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 488);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 500);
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
    BL(0x8082761Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 30736;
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
    BL(0x80827678u, __register_global_object_8076D820);
    R(3) = R(29) + 512;
    R(6) = R(29) + 524;
    R(5) = R(29) + 536;
    NV_R(27, gm_u32(R(29) + 512));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 656;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 524);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 536);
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
    BL(0x808276D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 30736;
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
    BL(0x80827734u, __register_global_object_8076D820);
    R(3) = R(29) + 548;
    R(6) = R(29) + 560;
    R(5) = R(29) + 572;
    NV_R(27, gm_u32(R(29) + 548));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 692;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 560);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 572);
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
    BL(0x80827794u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 30736;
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
    BL(0x808277F0u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x80827990: the profile's build (KOKOOPA_THREEWAY_BLITZ): new daKokoopaThreewayBlitz_c, its constructor inlined (the vtable 0x80963AD0) */
static void ktb_build(GM_CTX) {
    I2_FN(0x80827990u);
    R(3) = 984;
    BL(0x808279A8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808279B8u, __ct__13dActorState_cFv_80066FC0);
        R(0) = 0;
        R(3) = KTB_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        gm_set_u32(R(31) + 976, R(0));
    }
    R(3) = R(31);
}

/* 0x808279F0: daKokoopaThreewayBlitz_c::create (vtable 0x80963AD0 + 0x8) */
static void ktb_create(GM_CTX) {
    I2_FN(0x808279F0u);
    gptr sp = gm_frame_sp;
    R(5) = KTB_RO_82F8;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = rotl32(R(0), 28) & 0x1u;
    R(0) = R(0) & 0x3u;
    gm_set_u8(R(3) + 840, (uint8_t)R(4));
    R(4) = R(31);
    gm_set_u32(R(3) + 980, R(0));
    R(3) = R(3) + 328;
    BL(0x80827A2Cu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80827A34u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = KTB_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x80827A50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80827A70: daKokoopaThreewayBlitz_c::execute (vtable 0x80963AD0 + 0x20) */
static void ktb_execute(GM_CTX) {
    I2_FN(0x80827A70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80827A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80827AA4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80827AC0: daKokoopaThreewayBlitz_c::draw (vtable 0x80963AD0 + 0x2C) */
static void ktb_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80827AD0: daKokoopaThreewayBlitz_c::deleteReady (vtable 0x80963AD0 + 0x38) */
static void ktb_deleteReady(GM_CTX) {
    return;
}

/* 0x80827AE0: daKokoopaThreewayBlitz_c::doDelete (vtable 0x80963AD0 + 0x14) */
static void ktb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80827AF0: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 840, + 980 */
static void ktb_27af0(GM_CTX) {
    I2_FN(0x80827AF0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 10;
    NV_R(30, KTB_RO_82F8);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 980);
    R(3) = R(30) + 40;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    NV_R(31, (int16_t)ld16(base, (R(3) + R(0))));
    st16(base, sp + 10, R(31));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 56);
    FS(1, F(0) * F(1));
    BL(0x80827B44u, hle_CosFIdx__Q24nw4r4mathFf);
    R(4) = gm_u8(R(29) + 840);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(3) = R(30) + 48;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(30) + 64); FU(2) = ld64(base, ea_); }
    R(0) = gm_u32(R(3) + R(0));
    R(3) = sp + 8;
    st16(base, sp + 8, R(31));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(31, F(0) * F(1));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 56);
    FS(1, F(0) * F(1));
    BL(0x80827B8Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + 60);
    STFS(R(29) + AC_SPEED_X, 31);
    STFS(R(29) + AC_SPEED_Y, 1);
    STFS(R(29) + AC_SPEED_Z, 0);
}

/* 0x80827BC0: not read further (by use): calls ktb_27c30; fields + 4 */
static void ktb_27bc0(GM_CTX) {
    I2_FN(0x80827BC0u);
    R(5) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u8(R(4) + 45);
        NV_R(31, gm_u32(R(3) + 4));
        if (CMPU(R(0), 0xBu) != 0) {
            R(12) = gm_u32(R(5) + 96);
            R(3) = R(5);
            R(4) = R(31);
            R(5) = 0;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x80827C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x80827C14u, hle_fn_2_BA480);
        }
    }
}

/* 0x80827C30: not read further (by use): calls GetObjectParent */
static void ktb_27c30(GM_CTX) {
    I2_FN(0x80827C30u);
    BL(0x80827C40u, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u32(R(3) + 1920, R(0));
        }
    }
}

/* 0x80827C70: not read further (by use): calls getUnitType__5dBc_cFffUc; fields + 172, + 176 */
static void ktb_27c70(GM_CTX) {
    I2_FN(0x80827C70u);
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    R(3) = 0;
    BL(0x80827C8Cu, hle_getUnitType__5dBc_cFffUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) & 0x8000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80827CC0: not read further (by use): calls fn_800944F0 */
static void ktb_27cc0(GM_CTX) {
    R(3) = R(3) + AC_POS_X;
    fn_800944F0(ctx, base); return;
}

/* 0x80827CD0: daKokoopaThreewayBlitz_c::initializeState_Move (its StateID's, sinit) */
static void ktb_initializeState_Move(GM_CTX) {
    hle_fn_2_BA340(ctx, base); return;
}

/* 0x80827CE0: daKokoopaThreewayBlitz_c::finalizeState_Move (its StateID's, sinit) */
static void ktb_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80827CF0: daKokoopaThreewayBlitz_c::executeState_Move (its StateID's, sinit) */
static void ktb_executeState_Move(GM_CTX) {
    I2_FN(0x80827CF0u);
    NV_R(31, R(3));
    BL(0x80827D08u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80827D10u, hle_fn_2_BA510);
    R(3) = R(31);
    BL(0x80827D18u, hle_fn_2_BA4C0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80827D28u, hle_Delete__7fBase_cFv);
    }
}

/* 0x80827D40: daKokoopaThreewayBlitz_c::dtor (vtable 0x80963AD0 + 0x48) */
static void ktb_dtor(GM_CTX) {
    I2_FN(0x80827D40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80827D6Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80827D7Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80827DA0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ktb_sinit(GM_CTX) {
    I2_FN(0x80827DA0u);
    gptr sp = gm_frame_sp;
    R(7) = KTB_PROFILE;
    R(3) = R(7) + 240;
    R(6) = R(7) + 252;
    R(5) = R(7) + 264;
    R(4) = R(7) + 276;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 240));
    R(10) = gm_u32(R(7) + 252);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 22936;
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
    BL(0x80827E24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 22936;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, KTB_DATA_3BFC);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_80827EB0;
    R(9) = gm_u32(sp + 24);
    R(5) = KTB_BSS_A658;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 22936, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80827E90u, __register_global_object_8076D820);
}

/* 0x80828030: the profile's build (KOOPA_FIRE): new daKoopaFire_c, its constructor inlined (the vtable 0x80963D58) */
static void ko_build(GM_CTX) {
    I2_FN(0x80828030u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 1816;
    BL(0x8082804Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8082805Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = KO_DATA_5418;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80828070u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x80828080u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1072, R(30));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(29) + 1088;
        gm_set_u32(R(29) + 1080, R(30));
        gm_set_u32(R(29) + 1084, R(30));
        BL(0x808280A0u, hle___ct__12mAllocator_cFv);
        NV_R(28, R(29) + 1160);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(28);
        gm_set_u32(R(29) + 1116, R(30));
        gm_set_u32(R(29) + 1120, R(30));
        BL(0x808280C0u, hle___ct__Q23EGG6EffectFv);
        NV_R(27, R(29) + 1456);
        NV_R(31, LEVEL_EFFECT_VT);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x808280F0u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = KO_VTABLE;
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(29) + 96, R(3));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x80828140: not read further (by use): no calls */
static void ko_28140(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80828150: not read further (by use): no calls */
static void ko_28150(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80828160: daKoopaFire_c::create (vtable 0x80963D58 + 0x8) */
static void ko_create(GM_CTX) {
    I2_FN(0x80828160u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 304);
    ctx->ctr = R(12);
    { ctx->lr = 0x80828188u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(4) = R(30);
    NV_R(31, KO_DATA_3D08);
    R(0) = rotl32(R(0), 2) & 0x3Cu;
    R(6) = R(31) + R(0);
    R(3) = R(30) + 328;
    LFS(0, R(6) + 16);
    R(5) = KO_DATA_3C60;
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x808281C0u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30);
    BL(0x808281C8u, hle_fn_2_BADB0);
    LFS(3, R(31) + 40);
    R(4) = 0x80940000u;
    LFS(1, R(30) + AC_SCALE_Y);
    R(3) = R(30);
    LFS(2, R(31) + 36);
    FS(3, F(3) * F(1));
    LFS(1, R(30) + AC_SCALE_X);
    LFS(0, F_0_8340);
    FS(1, F(2) * F(1));
    STFS(R(30) + 800, 0);
    STFS(R(30) + 804, 0);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 3);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 308);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082820Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = -1;
    gm_set_u32(R(30) + 1760, R(0));
    R(3) = R(30) + 916;
    gm_set_u32(R(30) + 1808, R(0));
    R(4) = KO_SID_WAIT;
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80828234u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80828250: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064BE0, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1072 (by use) */
static void ko_createModel_8250(GM_CTX) {
    I2_FN(0x80828250u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, KO_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80828290u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 84;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 112;
    R(3) = R(3) + 4;
    BL(0x808282A8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) + 128;
    BL(0x808282B8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x808282DCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x808282E4u, hle_fn_80064BE0);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 128;
    BL(0x808282F0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1072, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x80828318u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1072);
    R(3) = R(29) + 1076;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1008;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x80828338u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(29) + 1076;
    R(4) = 0;
    R(5) = 0;
    BL(0x80828348u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1008;
    LFS(1, F_1_8344);
    R(4) = R(29) + 1076;
    BL(0x8082835Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 976;
    BL(0x80828364u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80828380: daKoopaFire_c::execute (vtable 0x80963D58 + 0x20) */
static void ko_execute(GM_CTX) {
    I2_FN(0x80828380u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808283A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 4;
    BL(0x808283B4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(5) = gm_u32(R(31) + 1760);
    R(3) = 1;
    R(4) = gm_u32(R(31) + 1808);
    R(0) = R(5) + 1;
    gm_set_u32(R(31) + 1760, R(0));
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 1808, R(0));
}

/* 0x808283F0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ko_calcModel_83f0(GM_CTX) {
    I2_FN(0x808283F0u);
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
    BL(0x80828444u, hle_fn_80064AF0);
    LFS(1, sp + 28);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    BL(0x80828458u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8082846Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80828480u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80828494u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x808284A0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808284ACu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808284B8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808284D0: daKoopaFire_c::draw (vtable 0x80963D58 + 0x2C) */
static void ko_draw(GM_CTX) {
    I2_FN(0x808284D0u);
    R(4) = KO_DATA_3D08;
    R(0) = gm_u8(R(4) + 72);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80828500u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80828520: daKoopaFire_c::deleteReady (vtable 0x80963D58 + 0x38) */
static void ko_deleteReady(GM_CTX) {
    hle_fn_2_C1A90(ctx, base); return;
}

/* 0x80828530: daKoopaFire_c::doDelete (vtable 0x80963D58 + 0x14) */
static void ko_doDelete(GM_CTX) {
    hle_fn_2_C1AA0(ctx, base); return;
}

/* 0x80828540: not read further (by use): no calls; fields + 1756 */
static void ko_28540(GM_CTX) {
    st16(base, (R(3) + 1756), R(4));
    R(4) = KO_SID_MOVE;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80828560: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 220, + 224 */
static void ko_28560(GM_CTX) {
    I2_FN(0x80828560u);
    gptr sp = gm_frame_sp;
    R(7) = 0x43300000u;
    R(11) = KO_PROFILE;
    R(6) = 0x80940000u;
    R(0) = gm_u32(R(11) + 24);
    R(5) = 0x80940000u;
    gm_set_u32(R(3) + 1764, R(0));
    R(10) = R(11) + 24;
    { uint32_t ea_ = (R(6) - 31920); FU(2) = ld64(base, ea_); }
    R(9) = R(11) + 12;
    R(0) = gm_u32(R(10) + 4);
    R(8) = R(11) + 36;
    LFS(1, R(5) - 31928);
    R(4) = R(3);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 8, R(7));
    LFS(0, R(3) + 220);
    R(5) = R(3) + 1764;
    gm_set_u32(sp + 12, R(0));
    R(6) = R(3) + 1776;
    LFS(4, R(3) + 224);
    { uint32_t ea_ = sp + 8; FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(7));
    R(7) = R(3) + 1788;
    FS(3, F(3) - F(2));
    FS(3, F(3) / F(1));
    FS(3, F(3) * F(0));
    FS(3, F(1) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 28);
    gm_set_u32(R(3) + 1768, R(0));
    R(0) = gm_u32(R(10) + 8);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(2));
    FS(3, F(3) / F(1));
    FS(3, F(3) * F(4));
    FS(3, F(1) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 36);
    gm_set_u32(R(3) + 1772, R(0));
    R(0) = gm_u32(R(11) + 12);
    gm_set_u32(R(3) + 1776, R(0));
    R(0) = gm_u32(R(9) + 4);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(2));
    FS(3, F(3) / F(1));
    FS(3, F(3) * F(0));
    FS(3, F(1) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 44);
    gm_set_u32(R(3) + 1780, R(0));
    R(0) = gm_u32(R(9) + 8);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(2));
    FS(3, F(3) / F(1));
    FS(3, F(3) * F(4));
    FS(3, F(1) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 1784, R(0));
    R(0) = gm_u32(R(11) + 36);
    gm_set_u32(R(3) + 1788, R(0));
    R(0) = gm_u32(R(8) + 4);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(3) = ld64(base, ea_); }
    FS(3, F(3) - F(2));
    FS(3, F(3) / F(1));
    FS(3, F(3) * F(4));
    FS(3, F(1) * F(3));
    FU(3) = fctiw_bits(F(3), 1);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 60);
    gm_set_u32(R(3) + 1792, R(0));
    R(0) = gm_u32(R(8) + 8);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
    FS(2, F(3) - F(2));
    FS(2, F(2) / F(1));
    FS(0, F(2) * F(0));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 64; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 68);
    gm_set_u32(R(3) + 1796, R(0));
    R(3) = R(3) + 492;
    BL(0x808286F4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
}

/* 0x80828710: probably a sound at a position (startSound / holdSound); calls fn_2_C2020_8082F7D0, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 4, + 161 (by use) */
static void ko_playSound_8710(GM_CTX) {
    I2_FN(0x80828710u);
    gptr sp = gm_frame_sp;
    NV_R(29, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(5) = gm_u8(R(29) + 908);
    R(0) = R(5) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) > 0) {
        R(0) = gm_u8(R(4) + 45);
        if (CMPU(R(0), 0x2u) == 0) {
            R(0) = gm_u32(R(31) + 4);
            R(0) = R(0) & 0xFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 161);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(3) + 161, (uint8_t)R(0));
                R(3) = R(31);
                BL(0x8082888Cu, hle_fn_2_C2020);
            }
        }
        return;
    }
    R(0) = gm_u8(R(3) + 161);
    R(0) = R(0) | 0x2u;
    gm_set_u8(R(3) + 161, (uint8_t)R(0));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + 96);
    R(12) = gm_u32(R(12) + 980);
    ctx->ctr = R(12);
    { ctx->lr = 0x80828764u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_11 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80828780u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            skip_11 = 1;
        }
        if (!skip_11) {
            R(0) = gm_u32(R(31) + 4);
            R(0) = R(0) & 0xFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                skip_11 = 1;
            }
        }
    }
    if (!skip_11) {
        R(0) = gm_u32(R(31) + 4);
        R(0) = R(0) & 0xFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(31) + 172;
            BL(0x808287B4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 16;
            R(4) = 1484;
            R(6) = 0;
            BL(0x808287C8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            skip_11 = 1;
        }
        if (!skip_11) {
            if (CMPS(R(0), 1) == 0) {
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(31) + 172;
                BL(0x808287E8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 8;
                R(4) = 1485;
                R(6) = 0;
                BL(0x808287FCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
        }
    }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(4) = R(31);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x80828818u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 980);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082882Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 4);
        R(0) = R(0) & 0xFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = KO_SID_HIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8082885Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808288B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ko_noop_288b0(GM_CTX) {
    return;
}

/* 0x808288C0: not read further (by use): calls hle_fn_800E78E0; fields + 220, + 224, + 228, + 256, + 258, + 260, + 1456 */
static void ko_288c0(GM_CTX) {
    I2_FN(0x808288C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, KO_DATA_3D08);
    NV_R(30, R(3));
    R(0) = gm_u8(R(31) + 73);
    if (CMPS(R(0), 0) != 0) {
        R(3) = sp + 28;
        R(4) = R(30) + 1008;
        R(5) = KO_DATA_3CB0;
        R(6) = D_80377DC8;
        BL(0x80828908u, hle_fn_800E78E0);
        LFS(1, sp + 36);
        LFS(0, R(31) + 76);
        R(3) = R(30) + 1456;
        R(4) = KO_DATA_3CC0;
        R(6) = sp + 28;
        FS(0, F(1) + F(0));
        R(7) = sp + 8;
        R(8) = sp + 16;
        R(5) = 0;
        STFS(sp + 36, 0);
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
        st16(base, sp + 8, R(0));
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        st16(base, sp + 10, R(0));
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        st16(base, sp + 12, R(0));
        LFS(0, R(30) + AC_SCALE_Z);
        LFS(1, R(30) + AC_SCALE_Y);
        LFS(2, R(30) + AC_SCALE_X);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        R(12) = gm_u32(R(30) + 1456);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80828974u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80828990: daKoopaFire_c::allEnemyDeathEffSet (vtable 0x80963D58 + 0xB0) */
static void ko_allEnemyDeathEffSet(GM_CTX) {
    I2_FN(0x80828990u);
    gptr sp = gm_frame_sp;
    NV_R(31, KO_PROFILE);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = sp + 44;
        R(4) = R(30) + 1008;
        R(5) = R(31) + 128;
        R(6) = D_80377DC8;
        BL(0x808289D4u, hle_fn_800E78E0);
        LFS(0, R(30) + AC_SCALE_Z);
        R(3) = R(31) + 164;
        LFS(1, R(30) + AC_SCALE_Y);
        R(5) = sp + 44;
        LFS(2, R(30) + AC_SCALE_X);
        R(7) = sp + 32;
        STFS(sp + 32, 2);
        R(4) = 0;
        R(6) = 0;
        STFS(sp + 36, 1);
        STFS(sp + 40, 0);
        BL(0x80828A04u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(3) = sp + 20;
        R(4) = R(30) + 1008;
        R(5) = R(31) + 128;
        R(6) = D_80377DC8;
        BL(0x80828A28u, hle_fn_800E78E0);
        R(3) = 0x80940000u;
        LFS(3, R(30) + AC_SCALE_Z);
        LFS(2, F_0_6);
        R(3) = R(31) + 184;
        LFS(1, R(30) + AC_SCALE_Y);
        R(5) = sp + 20;
        LFS(0, R(30) + AC_SCALE_X);
        FS(3, F(3) * F(2));
        FS(1, F(1) * F(2));
        R(7) = sp + 8;
        FS(0, F(0) * F(2));
        STFS(sp + 16, 3);
        R(4) = 0;
        STFS(sp + 8, 0);
        R(6) = 0;
        STFS(sp + 12, 1);
        BL(0x80828A6Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80828A90: not read further (by use): no calls */
static void ko_28a90(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_8340);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80828AB0: not read further (by use): calls ko_noop_288b0; fields + 96 */
static void ko_28ab0(GM_CTX) {
    I2_FN(0x80828AB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 308);
    ctx->ctr = R(12);
    { ctx->lr = 0x80828AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80828ADCu, hle_fn_2_BB100);
}

/* 0x80828AF0: (empty; no StateID or vtable here refers to it) (by use) */
static void ko_noop_28af0(GM_CTX) {
    return;
}

/* 0x80828B00: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, ActivePhysics_AddToList, ko_28560; fields + 4, + 256, + 258, + 260, + 1756 */
static void ko_28b00(GM_CTX) {
    I2_FN(0x80828B00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, KO_DATA_3D08);
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(0) = (int16_t)ld16(base, (R(3) + 1756));
    st16(base, sp + 10, R(0));
    R(0) = rotl32(R(4), 2) & 0x3Cu;
    R(4) = sp + 10;
    LFS(30, R(30) + R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(29, 0x80940000u);
    LFS(0, F_0_00390625_835C);
    FS(1, F(0) * F(1));
    BL(0x80828B60u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (int16_t)ld16(base, (R(31) + 1756));
    R(3) = sp + 8;
    st16(base, sp + 8, R(0));
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(29) - 31908);
    FS(1, F(0) * F(1));
    BL(0x80828B80u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(2, F(30) * F(1));
    R(3) = gm_u32(R(31) + FB_PARAM);
    FS(1, F(30) * F(31));
    R(4) = (int16_t)ld16(base, (R(31) + 1756));
    NV_R(29, 0);
    R(5) = 0x80940000u;
    LFS(0, F_0_8340);
    R(0) = rotl32(R(3), 2) & 0x3Cu;
    R(6) = R(4) - 16384;
    R(3) = rotl32(R(3), 3) & 0x78u;
    R(4) = R(30) + R(3);
    R(5) = R(30) + R(0);
    STFS(R(31) + AC_SPEED_X, 1);
    NV_R(30, 1);
    R(3) = R(31) + 328;
    STFS(R(31) + AC_SPEED_Y, 2);
    STFS(R(31) + AC_SPEED_Z, 0);
    st16(base, (R(31) + AC_ANGLE_X), R(29));
    st16(base, (R(31) + AC_ANGLE_Y), R(29));
    st16(base, (R(31) + AC_ANGLE_Z), R(6));
    LFS(2, R(5) + 16);
    STFS(R(31) + AC_SCALE_X, 2);
    STFS(R(31) + AC_SCALE_Y, 2);
    STFS(R(31) + AC_SCALE_Z, 2);
    LFS(1, R(4) + 48);
    LFS(0, R(4) + 44);
    FS(1, F(2) * F(1));
    FS(0, F(2) * F(0));
    gm_set_u8(R(31) + 486, (uint8_t)R(30));
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 1);
    BL(0x80828C00u, hle_ActivePhysics_AddToList);
    R(3) = R(31);
    BL(0x80828C08u, hle_fn_2_BADB0);
    R(0) = -1;
    gm_set_u8(R(31) + 1800, (uint8_t)R(30));
    gm_set_u32(R(31) + 1804, R(29));
    gm_set_u32(R(31) + 1808, R(0));
    gm_set_u32(R(31) + 1760, R(29));
}

/* 0x80828C50: not read further (by use): calls UpdateObjectPosBasedOnSpeedValues_real, ko_noop_288b0, ko_288c0, Actor_GetVec3WithValuesAdded, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80199390 ..; fields + 0, + 4, + 96, + 172, + 176, + 220, + 792, + 796 */
static void ko_28c50(GM_CTX) {
    I2_FN(0x80828C50u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1076);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1076;
    { ctx->lr = 0x80828C80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80828C88u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 308);
    ctx->ctr = R(12);
    { ctx->lr = 0x80828C9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(30) + 1760);
    R(3) = KO_DATA_3D08;
    R(0) = gm_u32(R(3) + 12);
    if (CMPS(R(4), R(0)) < 0) {
        R(3) = R(30);
        BL(0x80828CBCu, hle_fn_2_BB100);
    }
    R(3) = R(30);
    BL(0x80828CC4u, hle_fn_2_BB110);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(30);
        R(3) = sp + 68;
        BL(0x80828CDCu, hle_Actor_GetVec3WithValuesAdded);
        R(3) = 0x80430000u;
        NV_R(31, gm_u32(R(30) + 0));
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 32;
        R(4) = sp + 68;
        BL(0x80828CF4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(5) = R(31);
        R(6) = sp + 32;
        R(4) = 1482;
        R(7) = 0;
        BL(0x80828D0Cu, fn_80199390);
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(4) = R(30);
            R(3) = sp + 56;
            BL(0x80828D24u, hle_Actor_GetVec3WithValuesAdded);
            R(3) = 0x80430000u;
            NV_R(29, gm_u32(R(30) + 0));
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 24;
            R(4) = sp + 56;
            BL(0x80828D3Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = R(29);
            R(6) = sp + 24;
            R(4) = 1483;
            R(7) = 0;
            BL(0x80828D54u, fn_80199390);
        }
    }
    R(3) = 23;
    R(4) = 0;
    BL(0x80828D60u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(0) = gm_u32(R(30) + FB_PARAM);
    NV_R(31, R(3));
    NV_R(29, 0);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    int skip_12 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_12 = 1;
    }
    int skip_13 = 0;
    if (!skip_12) {
        R(3) = R(30) + 492;
        NV_R(29, 0);
        BL(0x80828D80u, checkFoot__5dBc_cFv_8006DB30);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30) + 492;
            R(4) = 0;
            BL(0x80828D94u, checkHead__5dBc_cFUl_8006EF40);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(30) + 492;
                R(4) = 0;
                BL(0x80828DA8u, checkWall__5dBc_cFPf_8006FA40);
                if (CMPS(R(3), 0) == 0) {
                    skip_13 = 1;
                }
            }
        }
        if (!skip_13) {
            NV_R(29, 1);
            skip_13 = 1;
        }
    }
    if (!skip_13) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = gm_u32(R(30) + 1804);
            R(5) = KO_DATA_3D08;
            R(3) = 0;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            R(5) = gm_u32(R(5) + 64);
            if (CR_BIT(ctx, 1)) {
                R(0) = gm_u32(R(30) + 1808);
                if (CMPS(R(0), R(5)) >= 0) {
                    R(4) = R(4) - 1;
                    R(0) = -1;
                    gm_set_u32(R(30) + 1804, R(4));
                    gm_set_u32(R(30) + 1808, R(0));
                }
            }
            R(5) = gm_u32(R(30) + 1804);
            R(4) = KO_DATA_3D08;
            R(0) = gm_u32(R(4) + 60);
            if (CMPS(R(5), R(0)) < 0) {
                LFS(2, R(4) + 24);
                R(3) = R(31);
                LFS(0, R(30) + AC_SCALE_X);
                R(4) = 0;
                LFS(1, R(30) + AC_POS_X);
                R(5) = 0;
                FS(3, F(2) * F(0));
                LFS(2, R(30) + AC_POS_Y);
                BL(0x80828E34u, hle_fn_2_5C880);
                R(0) = gm_u32(R(30) + 1804);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                R(0) = R(0) + R(3);
                gm_set_u32(R(30) + 1804, R(0));
                if (CR_BIT(ctx, 1)) {
                    R(0) = -1;
                    gm_set_u32(R(30) + 1808, R(0));
                }
            }
            if (CMPS(R(3), 0) <= 0) {
                R(3) = R(30) + 492;
                NV_R(29, 0);
                BL(0x80828E64u, checkFoot__5dBc_cFv_8006DB30);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(30) + 492;
                    R(4) = 0;
                    BL(0x80828E78u, checkHead__5dBc_cFUl_8006EF40);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(30) + 492;
                        R(4) = 0;
                        BL(0x80828E8Cu, checkWall__5dBc_cFPf_8006FA40);
                        if (CMPS(R(3), 0) == 0) {
                            skip_13 = 1;
                        }
                    }
                }
                if (!skip_13) {
                    NV_R(29, 1);
                }
            }
        }
    }
    LFS(1, R(30) + AC_POS_X);
    R(4) = 0;
    LFS(2, R(30) + AC_POS_Y);
    R(3) = gm_u8(R(30) + 911);
    BL(0x80828EACu, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(29), 0) == 0) {
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(30) + FB_PARAM);
            R(0) = rotl32(R(0), 28) & 0xFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x80829048u, hle_checkZoneBoundaries__13dStageActor_cFUi);
                return;
            }
            if (CMPS(R(0), 1) == 0) {
                NV_R(29, gm_u8(R(30) + 1800));
                R(3) = R(30);
                R(4) = 2;
                BL(0x80829064u, hle_checkZoneBoundaries__13dStageActor_cFUi);
                R(0) = (uint32_t)-(int32_t)R(3);
                cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                gm_set_u8(R(30) + 1800, (uint8_t)R(0));
                if (!CR_BIT(ctx, 2)) {
                    return;
                }
                if (CMPS(R(0), 0) == 0) {
                    return;
                }
                R(3) = R(30);
                BL(0x8082908Cu, hle_Delete__7fBase_cFv);
                return;
            }
            if (CMPS(R(0), 2) == 0) {
                return;
            }
            if (CMPS(R(0), 3) != 0) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x80829184u, hle_checkZoneBoundaries__13dStageActor_cFUi);
                return;
            }
            R(4) = (int16_t)ld16(base, (R(30) + 1756));
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25088);
            R(0) = R(4) + 16383;
            R(0) = R(0) & 0xFFFFu;
            LFS(0, R(3) + 60);
            LFS(1, R(3) + 56);
            cr_cmp_u(ctx, 0, R(0), 0x7FFEu);
            LFS(2, R(3) + 68);
            LFS(3, R(3) + 64);
            STFS(sp + 48, 1);
            STFS(sp + 52, 0);
            STFS(sp + 40, 3);
            STFS(sp + 44, 2);
            if (!CR_BIT(ctx, 1)) {
                FS(0, F(1) + F(3));
                LFS(2, R(30) + 792);
                LFS(1, R(30) + AC_POS_X);
                FS(1, F(1) - F(2));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    R(3) = R(30);
                    BL(0x80829174u, hle_Delete__7fBase_cFv);
                    return;
                }
            }
            if (CMPS(R(4), 1) >= 0) {
                LFS(2, R(30) + 796);
                LFS(1, R(30) + AC_POS_Y);
                LFS(0, sp + 52);
                FS(1, F(1) - F(2));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    R(3) = R(30);
                    BL(0x80829174u, hle_Delete__7fBase_cFv);
                    return;
                }
            }
            R(0) = R(4) + 16384;
            R(0) = R(0) & 0xFFFFu;
            if (CMPU(R(0), 0x8000u) > 0) {
                LFS(2, R(30) + 792);
                LFS(1, R(30) + AC_POS_X);
                LFS(0, sp + 48);
                FS(1, F(1) + F(2));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(30);
                    BL(0x80829174u, hle_Delete__7fBase_cFv);
                    return;
                }
            }
            R(0) = R(4) + 32767;
            R(0) = R(0) & 0xFFFFu;
            if (CMPU(R(0), 0x7FFEu) > 0) {
                return;
            }
            LFS(3, R(30) + 796);
            LFS(2, R(30) + AC_POS_Y);
            LFS(1, sp + 52);
            LFS(0, sp + 44);
            FS(2, F(2) + F(3));
            FS(0, F(1) - F(0));
            cr_fcmp(ctx, 0, F(2), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
            R(3) = R(30);
            BL(0x80829174u, hle_Delete__7fBase_cFv);
            return;
        }
    }
    R(0) = gm_u32(R(30) + FB_PARAM);
    NV_R(29, 0);
    R(0) = R(0) & 0xFu;
    if (CMPS(R(0), 1) == 0) {
        LFS(0, R(30) + AC_SCALE_X);
        R(3) = KO_DATA_3D08;
        LFS(1, R(30) + AC_POS_X);
        LFS(3, R(3) + 28);
        R(3) = R(31);
        LFS(2, R(30) + AC_POS_Y);
        R(4) = 0;
        FS(3, F(3) * F(0));
        R(5) = 0;
        BL(0x80828EFCu, hle_fn_2_5C880);
        NV_R(29, R(3));
    }
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25088);
    R(3) = KO_DATA_3D08;
    LFS(2, R(3) + 68);
    LFS(0, R(4) + 60);
    LFS(1, R(30) + AC_POS_Y);
    FS(0, F(0) + F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    NV_R(31, ctx->cr);
    R(0) = gm_u32(R(30) + FB_PARAM);
    NV_R(31, rotl32(R(31), 2) & 0x1u);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = 7;
        R(3) = gm_u32(R(3) - 24568);
        R(5) = 1;
        R(6) = 0;
        R(7) = 0;
        BL(0x80828F54u, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
    } else {
        if (CMPS(R(0), 1) == 0) {
            if (CMPS(R(29), 0) <= 0) {
                R(3) = 0x80430000u;
                R(4) = 6;
                R(3) = gm_u32(R(3) - 24568);
                R(5) = 1;
                R(6) = 0;
                R(7) = 0;
                BL(0x80828F84u, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
            }
        }
    }
    if (CMPS(R(29), 0) <= 0) {
        R(3) = R(30);
        R(4) = 2;
        BL(0x80828F98u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(30) + FB_PARAM);
            R(0) = R(0) & 0xFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(4) = 0x80430000u;
                R(3) = sp + 16;
                NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(30) + AC_POS_X;
                BL(0x80828FC0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(29);
                R(5) = sp + 16;
                R(4) = 1484;
                R(6) = 0;
                BL(0x80828FD4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            } else {
                if (CMPS(R(0), 1) == 0) {
                    if (CMPS(R(31), 0) == 0) {
                        R(4) = 0x80430000u;
                        R(3) = sp + 8;
                        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                        R(4) = R(30) + AC_POS_X;
                        BL(0x80828FFCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(29);
                        R(5) = sp + 8;
                        R(4) = 1485;
                        R(6) = 0;
                        BL(0x80829010u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    }
                }
            }
        }
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = KO_SID_HIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8082902Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808291A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ko_noop_291a0(GM_CTX) {
    return;
}

/* 0x808291B0: not read further (by use): calls search__7fBase_cFUi, Actor_GetVec3WithValuesAdded, fn_801611C0; fields + 96, + 172, + 176, + 1752, + 1756 */
static void ko_291b0(GM_CTX) {
    I2_FN(0x808291B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1752);
    BL(0x808291CCu, hle_search__7fBase_cFUi);
    R(4) = R(3);
    R(3) = sp + 8;
    BL(0x808291D8u, hle_Actor_GetVec3WithValuesAdded);
    LFS(3, sp + 12);
    LFS(1, R(31) + AC_POS_Y);
    LFS(2, sp + 8);
    LFS(0, R(31) + AC_POS_X);
    FS(1, F(3) - F(1));
    FS(2, F(2) - F(0));
    BL(0x808291F4u, hle_fn_801611C0);
    st16(base, (R(31) + 1756), R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 236);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082920Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80829220: not read further (by use): calls search__7fBase_cFUi, Actor_GetVec3WithValuesAdded, fn_801611C0, SmoothRotation__FPsss, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 4, + 96, + 172, + 176, + 256, + 258, + 260, + 1752 */
static void ko_29220(GM_CTX) {
    I2_FN(0x80829220u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1752);
    BL(0x80829250u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(3);
        R(3) = sp + 16;
        BL(0x80829264u, hle_Actor_GetVec3WithValuesAdded);
        LFS(3, sp + 20);
        LFS(1, R(30) + AC_POS_Y);
        LFS(2, sp + 16);
        LFS(0, R(30) + AC_POS_X);
        FS(1, F(3) - F(1));
        FS(2, F(2) - F(0));
        BL(0x80829280u, hle_fn_801611C0);
        R(5) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        NV_R(31, KO_DATA_3D08);
        R(4) = (int16_t)R(3);
        R(0) = R(5) + 16384;
        st16(base, sp + 12, R(0));
        R(5) = (int16_t)ld16(base, (R(31) + 34));
        R(3) = sp + 12;
        BL(0x808292A4u, hle_SmoothRotation__FPsss);
        R(3) = gm_u32(R(30) + FB_PARAM);
        R(4) = sp + 10;
        R(0) = (int16_t)ld16(base, sp + 12);
        st16(base, sp + 10, R(0));
        R(0) = rotl32(R(3), 2) & 0x3Cu;
        LFS(30, R(31) + R(0));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        NV_R(31, 0x80940000u);
        LFS(0, F_0_00390625_835C);
        FS(1, F(0) * F(1));
        BL(0x808292D0u, hle_CosFIdx__Q24nw4r4mathFf);
        R(0) = (int16_t)ld16(base, sp + 12);
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        FU(31) = FU(1);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) - 31908);
        FS(1, F(0) * F(1));
        BL(0x808292F0u, hle_SinFIdx__Q24nw4r4mathFf);
        FS(2, F(30) * F(1));
        R(3) = 0x80940000u;
        FS(1, F(30) * F(31));
        LFS(0, F_0_8340);
        STFS(R(30) + AC_SPEED_Y, 2);
        R(0) = 0;
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_SPEED_Z, 0);
        R(3) = (int16_t)ld16(base, sp + 12);
        R(3) = R(3) - 16384;
        st16(base, (R(30) + AC_ANGLE_X), R(0));
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
        st16(base, (R(30) + AC_ANGLE_Z), R(3));
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 240);
    ctx->ctr = R(12);
    { ctx->lr = 0x80829338u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80829360: (empty; no StateID or vtable here refers to it) (by use) */
static void ko_noop_29360(GM_CTX) {
    return;
}

/* 0x80829370: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, Delete__7fBase_cFv; fields + 172, + 176, + 220, + 224, + 228 (by use) */
static void ko_effect_9370(GM_CTX) {
    I2_FN(0x80829370u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(8) = 0x80960000u;
    R(5) = sp + 20;
    LFS(0, F_5500_8360);
    R(7) = sp + 8;
    NV_R(31, R(3));
    R(4) = 0;
    R(6) = 0;
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 0);
    LFS(0, R(3) + AC_SCALE_Z);
    LFS(1, R(3) + AC_SCALE_Y);
    LFS(2, R(3) + AC_SCALE_X);
    R(3) = R(8) + 15608;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x808293D4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(31);
    BL(0x808293DCu, hle_Delete__7fBase_cFv);
}

/* 0x808293F0: (empty; no StateID or vtable here refers to it) (by use) */
static void ko_noop_293f0(GM_CTX) {
    return;
}

/* 0x80829400: (empty; no StateID or vtable here refers to it) (by use) */
static void ko_noop_29400(GM_CTX) {
    return;
}

/* 0x80829410: daKoopaFire_c::dtor (vtable 0x80963D58 + 0x48) */
static void ko_dtor(GM_CTX) {
    I2_FN(0x80829410u);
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
        { uint32_t a_ = R(3); R(31) = a_ + 0x5B0u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80829458u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8082946Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x488u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80829488u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8082949Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1076;
        R(4) = -1;
        BL(0x808294A8u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 1008;
        R(4) = -1;
        BL(0x808294B4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 976;
        R(4) = -1;
        BL(0x808294C0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x808294CCu, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808294DCu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80829500: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ko_sinit(GM_CTX) {
    I2_FN(0x80829500u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 208;
    NV_R(29, KO_PROFILE);
    R(5) = R(29) + 668;
    R(11) = gm_u32(R(29) + 668);
    R(4) = R(29) + 680;
    R(3) = R(29) + 692;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, KO_RO_8340);
    R(9) = gm_u32(R(5) + 8);
    NV_R(28, KO_BSS_A698);
    R(8) = gm_u32(R(29) + 680);
    NV_R(24, R(29) + 812);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 692);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 140, R(11));
    gm_set_u32(sp + 144, R(10));
    gm_set_u32(sp + 148, R(9));
    gm_set_u32(sp + 152, R(8));
    gm_set_u32(sp + 156, R(7));
    gm_set_u32(sp + 160, R(6));
    gm_set_u32(sp + 164, R(5));
    gm_set_u32(sp + 168, R(4));
    gm_set_u32(sp + 172, R(0));
    BL(0x80829588u, hle_fn_2_BC200);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(28) + 12;
    BL(0x80829598u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(24, gm_u32(sp + 164));
    R(12) = gm_u32(sp + 168);
    R(11) = gm_u32(sp + 172);
    NV_R(30, KO_DATA_3FD0);
    R(10) = gm_u32(sp + 152);
    NV_R(31, 0x80830000u);
    R(9) = gm_u32(sp + 156);
    R(4) = R(31) - 26304;
    R(8) = gm_u32(sp + 160);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 140);
    R(6) = gm_u32(sp + 144);
    R(0) = gm_u32(sp + 148);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80829604u, __register_global_object_8076D820);
    R(5) = R(29) + 704;
    R(4) = R(29) + 716;
    R(3) = R(29) + 728;
    R(11) = gm_u32(R(29) + 704);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 840);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 716);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 728);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 104, R(11));
    gm_set_u32(sp + 108, R(10));
    gm_set_u32(sp + 112, R(9));
    gm_set_u32(sp + 116, R(8));
    gm_set_u32(sp + 120, R(7));
    gm_set_u32(sp + 124, R(6));
    gm_set_u32(sp + 128, R(5));
    gm_set_u32(sp + 132, R(4));
    gm_set_u32(sp + 136, R(0));
    BL(0x80829660u, hle_fn_2_BC1F0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(28) + 76;
    BL(0x80829670u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(24, gm_u32(sp + 128));
    R(12) = gm_u32(sp + 132);
    R(4) = R(31) - 26304;
    R(11) = gm_u32(sp + 136);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 116);
    R(9) = gm_u32(sp + 120);
    R(8) = gm_u32(sp + 124);
    R(7) = gm_u32(sp + 104);
    R(6) = gm_u32(sp + 108);
    R(0) = gm_u32(sp + 112);
    gm_set_u32(R(3) + 12, R(24));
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
    BL(0x808296D0u, __register_global_object_8076D820);
    R(5) = R(29) + 740;
    R(4) = R(29) + 752;
    R(3) = R(29) + 764;
    R(11) = gm_u32(R(29) + 740);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 868);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 752);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 764);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 68, R(11));
    gm_set_u32(sp + 72, R(10));
    gm_set_u32(sp + 76, R(9));
    gm_set_u32(sp + 80, R(8));
    gm_set_u32(sp + 84, R(7));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 92, R(5));
    gm_set_u32(sp + 96, R(4));
    gm_set_u32(sp + 100, R(0));
    BL(0x8082972Cu, hle_fn_2_BA990);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(28) + 140;
    BL(0x8082973Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(sp + 92));
    R(12) = gm_u32(sp + 96);
    R(4) = R(31) - 26304;
    R(11) = gm_u32(sp + 100);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 80);
    R(9) = gm_u32(sp + 84);
    R(8) = gm_u32(sp + 88);
    R(7) = gm_u32(sp + 68);
    R(6) = gm_u32(sp + 72);
    R(0) = gm_u32(sp + 76);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x8082979Cu, __register_global_object_8076D820);
    R(5) = R(29) + 776;
    R(4) = R(29) + 788;
    R(3) = R(29) + 800;
    R(11) = gm_u32(R(29) + 776);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 900);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 788);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 800);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 32, R(11));
    gm_set_u32(sp + 36, R(10));
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(8));
    gm_set_u32(sp + 48, R(7));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(5));
    gm_set_u32(sp + 60, R(4));
    gm_set_u32(sp + 64, R(0));
    BL(0x808297F8u, hle_fn_2_BA9A0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(28) + 204;
    BL(0x80829808u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(26, gm_u32(sp + 56));
    R(12) = gm_u32(sp + 60);
    R(4) = R(31) - 26304;
    R(11) = gm_u32(sp + 64);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 44);
    R(9) = gm_u32(sp + 48);
    R(8) = gm_u32(sp + 52);
    R(7) = gm_u32(sp + 32);
    R(6) = gm_u32(sp + 36);
    R(0) = gm_u32(sp + 40);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80829868u, __register_global_object_8076D820);
    R(0) = gm_u8(R(28) + 256);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(27) + 36);
        R(3) = R(29) + 216;
        LFS(1, R(27) + 40);
        R(0) = 1;
        LFS(0, R(27) + 44);
        STFS(sp + 24, 2);
        STFS(sp + 28, 2);
        STFS(R(3) + 36, 2);
        STFS(R(3) + 40, 2);
        STFS(sp + 16, 1);
        STFS(sp + 20, 1);
        STFS(R(3) + 44, 1);
        STFS(R(3) + 48, 1);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(R(3) + 52, 0);
        STFS(R(3) + 56, 0);
        gm_set_u8(R(28) + 256, (uint8_t)R(0));
    }
    R(11) = sp + 208;
}

/* 0x808299A0: not read further (by use): no calls */
static void ko_299a0(GM_CTX) {
    R(3) = KO_BSS_AA6C;
}

/* 0x808299B0: not read further (by use): no calls */
static void ko_299b0(GM_CTX) {
    R(3) = KO_BSS_AA2C;
}

/* 0x80829CA0: the profile's build (KOOPA_JR_FOR_CASTLE_DEMO): new daKoopaJrForCastleDemo_c, its constructor inlined (the vtable 0x80964090) */
static void kjfcd_build(GM_CTX) {
    I2_FN(0x80829CA0u);
    R(3) = 3152;
    BL(0x80829CB4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80829CC0u, hle_fn_2_BC520);
    }
}

/* 0x80829CD0: daKoopaJrForCastleDemo_c::daKoopaJrForCastleDemo_c (by use: the build's constructor, the vtable 0x80964090) */
static void kjfcd_ctor(GM_CTX) {
    I2_FN(0x80829CD0u);
    NV_R(31, R(3));
    BL(0x80829CE8u, fn_8009AD30);
    R(3) = R(31);
    R(4) = KJFCD_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
}

/* 0x80829D10: daKoopaJrForCastleDemo_c::dtor (vtable 0x80964090 + 0x48) */
static void kjfcd_dtor(GM_CTX) {
    I2_FN(0x80829D10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80829D3Cu, fn_8009AF40);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80829D4Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80829D70: not read further (by use): calls fn_8009B400, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, fn_8000D660 ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 840 */
static void kjfcd_29d70(GM_CTX) {
    I2_FN(0x80829D70u);
    NV_R(31, KJFCD_RO_8388);
    NV_R(30, R(3));
    BL(0x80829D94u, fn_8009B400);
    LFS(0, R(31) + 120);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80829DB0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 48;
    BL(0x80829DC4u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80829DCCu, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(31) + 16;
    R(6) = R(31) + 0;
    R(7) = R(31) + 32;
    BL(0x80829DE4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(3) = R(30) + 1540;
    R(4) = 3;
    R(5) = 0;
    BL(0x80829DF4u, fn_8000D660);
    R(0) = gm_u8(R(30) + 840);
    R(5) = 0;
    R(4) = 2;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    gm_set_u32(R(30) + 3132, R(5));
    R(3) = D_8042C1A4;
    LFS(1, R(30) + AC_POS_X);
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    R(3) = R(30) + 124;
    gm_set_u32(R(30) + 3136, R(5));
    LFS(2, R(30) + AC_POS_Y);
    gm_set_u32(R(30) + 3140, R(5));
    LFS(3, R(30) + AC_POS_Z);
    gm_set_u32(R(30) + 3144, R(5));
    gm_set_u32(R(30) + 896, R(4));
    st16(base, (R(30) + AC_ANGLE_X), R(5));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    st16(base, (R(30) + AC_ANGLE_Z), R(5));
    BL(0x80829E44u, PSMTXTrans_801C0BD0);
    LFS(0, R(31) + 124);
    R(3) = 1;
    STFS(R(30) + 1940, 0);
    STFS(R(30) + 1944, 0);
    STFS(R(30) + 1948, 0);
}

/* 0x80829E70: daKoopaJrForCastleDemo_c::execute (vtable 0x80964090 + 0x20) */
static void kjfcd_execute(GM_CTX) {
    I2_FN(0x80829E70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80829E98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 3132);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80829EACu, hle_fn_2_BC8F0);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80829ED0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80170980, applyRotationY__4mMtxFPs, PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, PSMTXConcat_801C0540, applyRotationX__4mMtxFPs ..; fields + 124, + 128, + 132, + 140, + 144, + 148, + 156, + 160 (by use) */
static void kjfcd_calcModel_9ed0(GM_CTX) {
    I2_FN(0x80829ED0u);
    gptr sp = gm_frame_sp;
    NV_R(31, KJFCD_RO_8388);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 3132);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(3) + 124);
        STFS(sp + 48, 0);
        LFS(0, R(3) + 140);
        STFS(sp + 52, 0);
        LFS(0, R(3) + 156);
        STFS(sp + 56, 0);
        LFS(0, R(3) + 128);
        STFS(sp + 36, 0);
        LFS(0, R(3) + 144);
        STFS(sp + 40, 0);
        LFS(0, R(3) + 160);
        STFS(sp + 44, 0);
        LFS(0, R(3) + 132);
        STFS(sp + 24, 0);
        LFS(0, R(3) + 148);
        STFS(sp + 28, 0);
        LFS(0, R(3) + 164);
        R(3) = sp + 48;
        STFS(sp + 32, 0);
        BL(0x80829F4Cu, hle_fn_80170980);
        R(3) = sp + 36;
        BL(0x80829F54u, hle_fn_80170980);
        R(3) = sp + 24;
        BL(0x80829F5Cu, hle_fn_80170980);
        LFS(0, sp + 48);
        R(3) = R(30) + 124;
        STFS(R(30) + 124, 0);
        R(4) = sp + 20;
        R(0) = ld16(base, (R(30) + AC_ANGLE_Y));
        LFS(0, sp + 52);
        STFS(R(30) + 140, 0);
        LFS(0, sp + 56);
        STFS(R(30) + 156, 0);
        LFS(0, sp + 36);
        STFS(R(30) + 128, 0);
        LFS(0, sp + 40);
        STFS(R(30) + 144, 0);
        LFS(0, sp + 44);
        STFS(R(30) + 160, 0);
        LFS(0, sp + 24);
        STFS(R(30) + 132, 0);
        LFS(0, sp + 28);
        STFS(R(30) + 148, 0);
        LFS(0, sp + 32);
        STFS(R(30) + 164, 0);
        st16(base, sp + 20, R(0));
        BL(0x80829FB8u, hle_applyRotationY__4mMtxFPs);
    } else {
        LFS(1, R(3) + 172);
        LFS(2, R(3) + 176);
        LFS(3, R(3) + 180);
        R(3) = R(3) + 124;
        BL(0x80829FD0u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, (R(30) + AC_ANGLE_Z));
        R(3) = R(30) + 124;
        st16(base, sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x80829FE4u, hle_applyRotationZ__4mMtxFPs);
        LFS(1, R(31) + 124);
        R(3) = sp + 112;
        LFS(2, R(31) + 128);
        FU(3) = FU(1);
        BL(0x80829FF8u, PSMTXTrans_801C0BD0);
        R(3) = R(30) + 124;
        R(4) = sp + 112;
        R(5) = R(3);
        BL(0x8082A008u, PSMTXConcat_801C0540);
        R(0) = ld16(base, (R(30) + AC_ANGLE_X));
        R(3) = R(30) + 124;
        st16(base, sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x8082A01Cu, hle_applyRotationX__4mMtxFPs);
        LFS(1, R(31) + 124);
        R(3) = sp + 64;
        LFS(2, R(31) + 132);
        FU(3) = FU(1);
        BL(0x8082A030u, PSMTXTrans_801C0BD0);
        R(3) = R(30) + 124;
        R(4) = sp + 64;
        R(5) = R(3);
        BL(0x8082A040u, PSMTXConcat_801C0540);
        R(0) = ld16(base, (R(30) + AC_ANGLE_Y));
        R(3) = R(30) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x8082A054u, hle_applyRotationY__4mMtxFPs);
    }
    R(3) = R(30) + 1540;
    R(4) = R(30) + 124;
    BL(0x8082A060u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1540;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x8082A06Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1540;
    R(4) = 0;
    BL(0x8082A078u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30);
    BL(0x8082A080u, fn_8009BEB0);
}

/* 0x8082A0A0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, ksfcd_2d4f0, fn_8016F130 */
static void kjfcd_2a0a0(GM_CTX) {
    I2_FN(0x8082A0A0u);
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 27;
    BL(0x8082A0C4u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8082A0D4u, hle_fn_2_BFD40);
        LFS(0, R(31) + 2320);
        R(3) = R(30) + 124;
        STFS(R(30) + 124, 0);
        R(4) = R(30) + AC_POS_X;
        LFS(0, R(31) + 2324);
        STFS(R(30) + 128, 0);
        LFS(0, R(31) + 2328);
        STFS(R(30) + 132, 0);
        LFS(0, R(31) + 2332);
        STFS(R(30) + 136, 0);
        LFS(0, R(31) + 2336);
        STFS(R(30) + 140, 0);
        LFS(0, R(31) + 2340);
        STFS(R(30) + 144, 0);
        LFS(0, R(31) + 2344);
        STFS(R(30) + 148, 0);
        LFS(0, R(31) + 2348);
        STFS(R(30) + 152, 0);
        LFS(0, R(31) + 2352);
        STFS(R(30) + 156, 0);
        LFS(0, R(31) + 2356);
        STFS(R(30) + 160, 0);
        LFS(0, R(31) + 2360);
        STFS(R(30) + 164, 0);
        LFS(0, R(31) + 2364);
        STFS(R(30) + 168, 0);
        BL(0x8082A140u, hle_fn_8016F130);
    }
}

/* 0x8082A160: daKoopaJrForCastleDemo_c::doDelete (vtable 0x80964090 + 0x14) */
static void kjfcd_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8082A170: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3 (by use) */
static void kjfcd_setAnim_a170(GM_CTX) {
    I2_FN(0x8082A170u);
    gptr sp = gm_frame_sp;
    R(4) = KJFCD_DATA_4044;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x8082A194u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x8082A1ACu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1540;
    LFS(1, F_0_8404);
    R(4) = R(31) + 1604;
    BL(0x8082A1C0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_8410);
    BL(0x8082A1D0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x8082A1DCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
}

/* 0x8082A200: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2a200(GM_CTX) {
    return;
}

/* 0x8082A210: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_8009B980; fields + 96, + 1540 */
static void kjfcd_2a210(GM_CTX) {
    I2_FN(0x8082A210u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x8082A238u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8082A240u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8082A248u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x8082A250u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_8404);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1036);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082A278u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x8082A288u, fn_8009B980);
}

/* 0x8082A2A0: not read further (by use): no calls */
static void kjfcd_2a2a0(GM_CTX) {
    R(3) = 2048;
}

/* 0x8082A2B0: daKoopaJrForCastleDemo_c::initializeState_ProvocateOnFloor (its StateID's, sinit) */
static void kjfcd_initializeState_ProvocateOnFloor(GM_CTX) {
    I2_FN(0x8082A2B0u);
    gptr sp = gm_frame_sp;
    R(4) = KJFCD_DATA_404C;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x8082A2D4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x8082A2ECu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1540;
    LFS(1, F_3);
    R(4) = R(31) + 1604;
    BL(0x8082A300u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_8410);
    BL(0x8082A310u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x8082A31Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(3) = R(31) + 1348;
    R(4) = 1251;
    R(5) = 0;
    R(12) = gm_u32(R(31) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082A33Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x8082A370: daKoopaJrForCastleDemo_c::finalizeState_ProvocateOnFloor (its StateID's, sinit) */
static void kjfcd_finalizeState_ProvocateOnFloor(GM_CTX) {
    return;
}

/* 0x8082A380: daKoopaJrForCastleDemo_c::executeState_ProvocateOnFloor (its StateID's, sinit) */
static void kjfcd_executeState_ProvocateOnFloor(GM_CTX) {
    I2_FN(0x8082A380u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x8082A3A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8082A3B0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8082A3B8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x8082A3C0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_8404);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1036);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082A3E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x8082A3F8u, fn_8009B980);
    R(3) = R(31) + 1604;
    BL(0x8082A400u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KJFCD_SID_JUMPONSHIP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8082A424u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8082A440: daKoopaJrForCastleDemo_c::initializeState_JumpOnShip (its StateID's, sinit) */
static void kjfcd_initializeState_JumpOnShip(GM_CTX) {
    I2_FN(0x8082A440u);
    gptr sp = gm_frame_sp;
    R(4) = KJFCD_DATA_4044;
    NV_R(31, KJFCD_RO_8388);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x8082A470u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x8082A488u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 140);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x8082A498u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 136);
    R(3) = R(30) + 1604;
    BL(0x8082A4A4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u8(R(30) + 840);
    R(0) = 1;
    LFS(0, R(31) + 144);
    R(3) = R(3) ^ 0x1u;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    gm_set_u32(R(30) + 864, R(0));
    STFS(R(30) + AC_ACCEL_Y, 0);
}

/* 0x8082A4E0: daKoopaJrForCastleDemo_c::finalizeState_JumpOnShip (its StateID's, sinit) */
static void kjfcd_finalizeState_JumpOnShip(GM_CTX) {
    return;
}

/* 0x8082A4F0: daKoopaJrForCastleDemo_c::executeState_JumpOnShip (its StateID's, sinit) */
static void kjfcd_executeState_JumpOnShip(GM_CTX) {
    I2_FN(0x8082A4F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, KJFCD_RO_8388);
    NV_R(29, KJFCD_PROFILE);
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x8082A534u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8082A53Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8082A544u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x8082A54Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + 124);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31) + 1536;
            R(4) = R(29) + 32;
            BL(0x8082A5B8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 16, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 16;
            R(6) = 1;
            BL(0x8082A5D0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(30) + 124);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x8082A5E0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(30) + 136);
            R(3) = R(31) + 1604;
            BL(0x8082A5ECu, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(31) + 1604;
            BL(0x8082A604u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31) + 1536;
            R(4) = R(29) + 40;
            BL(0x8082A618u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 12, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 12;
            R(6) = 1;
            BL(0x8082A630u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(30) + 124);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x8082A640u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(30) + 136);
            R(3) = R(31) + 1604;
            BL(0x8082A64Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(4) = R(30) + 88;
            R(3) = 27;
            LFS(0, R(4) + 4);
            R(4) = 0;
            STFS(R(31) + AC_SPEED_Y, 0);
            BL(0x8082A664u, hle_search__7fBase_cF6ActorsP7fBase_c);
            NV_R(29, R(3));
            BL(0x8082A66Cu, hle_fn_2_BFD40);
            LFS(0, R(29) + 2320);
            R(3) = R(31) + 124;
            STFS(R(31) + 124, 0);
            R(4) = sp + 32;
            LFS(0, R(29) + 2324);
            STFS(R(31) + 128, 0);
            LFS(0, R(29) + 2328);
            STFS(R(31) + 132, 0);
            LFS(0, R(29) + 2332);
            STFS(R(31) + 136, 0);
            LFS(0, R(29) + 2336);
            STFS(R(31) + 140, 0);
            LFS(0, R(29) + 2340);
            STFS(R(31) + 144, 0);
            LFS(0, R(29) + 2344);
            STFS(R(31) + 148, 0);
            LFS(0, R(29) + 2348);
            STFS(R(31) + 152, 0);
            LFS(0, R(29) + 2352);
            STFS(R(31) + 156, 0);
            LFS(0, R(29) + 2356);
            STFS(R(31) + 160, 0);
            LFS(0, R(29) + 2360);
            STFS(R(31) + 164, 0);
            LFS(0, R(29) + 2364);
            STFS(R(31) + 168, 0);
            BL(0x8082A6D8u, hle_fn_8016F130);
            LFS(3, R(31) + AC_SPEED_Y);
            R(3) = 0;
            LFS(4, R(31) + AC_POS_Y);
            LFS(0, sp + 36);
            LFS(1, R(30) + 124);
            for (;;) {
                LFS(2, R(31) + AC_ACCEL_Y);
                FS(3, F(3) + F(2));
                cr_fcmp(ctx, 0, F(3), F(1));
                FS(4, F(4) + F(3));
                R(0) = ctx->cr;
                R(3) = R(3) + 1;
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if ((CR_BIT(ctx, 2))) { GM_LOOP(); continue; }
                cr_fcmp(ctx, 0, F(4), F(0));
                if (CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            R(0) = R(3) + 2;
            R(3) = 0x43300000u;
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 52, R(0));
            LFS(3, sp + 32);
            R(0) = 35;
            gm_set_u32(sp + 48, R(3));
            R(3) = R(31) + 1348;
            LFS(2, R(31) + AC_POS_X);
            R(4) = 1438;
            { uint32_t ea_ = (R(30) + 152); FU(1) = ld64(base, ea_); }
            R(5) = 0;
            { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
            FS(2, F(3) - F(2));
            gm_set_u32(R(31) + 3144, R(0));
            FS(0, F(0) - F(1));
            FS(0, F(2) / F(0));
            STFS(R(31) + AC_SPEED_X, 0);
            R(12) = gm_u32(R(31) + 1348);
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x8082A770u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(4) = 1253;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x8082A78Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x8082A794u, fn_8009C810);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = R(31);
            BL(0x8082A7ACu, fn_8009C860);
            R(3) = 27;
            R(4) = 0;
            BL(0x8082A7B8u, hle_search__7fBase_cF6ActorsP7fBase_c);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(28, R(3));
            if (!CR_BIT(ctx, 2)) {
                BL(0x8082A7C8u, hle_fn_2_BFD40);
                LFS(0, R(28) + 2320);
                R(3) = R(31) + 124;
                STFS(R(31) + 124, 0);
                R(4) = sp + 20;
                LFS(0, R(28) + 2324);
                STFS(R(31) + 128, 0);
                LFS(0, R(28) + 2328);
                STFS(R(31) + 132, 0);
                LFS(0, R(28) + 2332);
                STFS(R(31) + 136, 0);
                LFS(0, R(28) + 2336);
                STFS(R(31) + 140, 0);
                LFS(0, R(28) + 2340);
                STFS(R(31) + 144, 0);
                LFS(0, R(28) + 2344);
                STFS(R(31) + 148, 0);
                LFS(0, R(28) + 2348);
                STFS(R(31) + 152, 0);
                LFS(0, R(28) + 2352);
                STFS(R(31) + 156, 0);
                LFS(0, R(28) + 2356);
                STFS(R(31) + 160, 0);
                LFS(0, R(28) + 2360);
                STFS(R(31) + 164, 0);
                LFS(0, R(28) + 2364);
                STFS(R(31) + 168, 0);
                BL(0x8082A834u, hle_fn_8016F130);
                R(0) = gm_u32(R(31) + 3144);
                { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(31) + 3144, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u32(R(31) + 3140, R(0));
                }
                LFS(0, R(31) + AC_POS_X);
                LFS(1, sp + 20);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 1)) {
                    LFS(0, R(30) + 124);
                    STFS(R(31) + AC_POS_X, 1);
                    STFS(R(31) + AC_SPEED_X, 0);
                }
                LFS(2, R(30) + 124);
                LFS(0, R(31) + AC_SPEED_X);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(31) + AC_POS_Y);
                    LFS(0, sp + 24);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        STFS(R(31) + AC_POS_Y, 0);
                        R(3) = R(31) + 1536;
                        R(4) = R(29) + 48;
                        STFS(R(31) + AC_SPEED_Y, 2);
                        BL(0x8082A89Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                        gm_set_u32(sp + 8, R(3));
                        R(3) = R(31) + 1604;
                        R(4) = R(31) + 1540;
                        R(5) = sp + 8;
                        R(6) = 1;
                        BL(0x8082A8B4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                        LFS(1, R(30) + 124);
                        R(3) = R(31) + 1540;
                        R(4) = R(31) + 1604;
                        BL(0x8082A8C4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                        LFS(1, R(30) + 136);
                        R(3) = R(31) + 1604;
                        BL(0x8082A8D0u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(3) = R(31);
                        BL(0x8082A8D8u, fn_8009C810);
                        R(12) = gm_u32(R(31) + 1348);
                        R(3) = R(31) + 1348;
                        R(4) = 1444;
                        R(5) = 0;
                        R(12) = gm_u32(R(12) + 36);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8082A8F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = KJFCD_SID_PROVOCATEONSHIP;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8082A910u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
            return;
        }
        return;
    }
    R(3) = R(31) + AC_ANGLE_Y;
    R(4) = 22016;
    R(5) = 2816;
    BL(0x8082A594u, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = gm_u32(R(31) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x8082A930: daKoopaJrForCastleDemo_c::initializeState_ProvocateOnShip (its StateID's, sinit) */
static void kjfcd_initializeState_ProvocateOnShip(GM_CTX) {
    I2_FN(0x8082A930u);
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    BL(0x8082A94Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = 1;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    gm_set_u32(R(31) + 3132, R(0));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x8082A970: daKoopaJrForCastleDemo_c::finalizeState_ProvocateOnShip (its StateID's, sinit) */
static void kjfcd_finalizeState_ProvocateOnShip(GM_CTX) {
    return;
}

/* 0x8082A980: daKoopaJrForCastleDemo_c::executeState_ProvocateOnShip (its StateID's, sinit) */
static void kjfcd_executeState_ProvocateOnShip(GM_CTX) {
    I2_FN(0x8082A980u);
    gptr sp = gm_frame_sp;
    NV_R(31, KJFCD_RO_8388);
    NV_R(30, KJFCD_PROFILE);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x8082A9C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u8(R(29) + 840);
            R(4) = D_8042C1A4;
            R(3) = R(29) + AC_ANGLE_Y;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(5) = 2560;
            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
            BL(0x8082AA68u, fn_8015F560);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = gm_u32(R(29) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(29) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(29) + 1536;
            R(4) = R(30) + 56;
            BL(0x8082AA8Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 12, R(3));
            R(3) = R(29) + 1604;
            R(4) = R(29) + 1540;
            R(5) = sp + 12;
            R(6) = 1;
            BL(0x8082AAA4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 124);
            R(3) = R(29) + 1540;
            R(4) = R(29) + 1604;
            BL(0x8082AAB4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 136);
            R(3) = R(29) + 1604;
            BL(0x8082AAC0u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(29) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(29) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            LFS(1, R(31) + 160);
            R(3) = R(29) + 1604;
            BL(0x8082AADCu, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(29) + 1348);
                R(3) = R(29) + 1348;
                R(4) = 1254;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x8082AB00u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = R(29) + 1604;
            BL(0x8082AB08u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(29) + 1536;
                R(4) = R(30) + 64;
                BL(0x8082AB1Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 8, R(3));
                R(3) = R(29) + 1604;
                R(4) = R(29) + 1540;
                R(5) = sp + 8;
                R(6) = 0;
                BL(0x8082AB34u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                LFS(1, R(31) + 124);
                R(3) = R(29) + 1540;
                R(4) = R(29) + 1604;
                BL(0x8082AB44u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                LFS(1, R(31) + 136);
                R(3) = R(29) + 1604;
                BL(0x8082AB50u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(3) = 27;
                R(4) = 0;
                BL(0x8082AB5Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
                R(12) = gm_u32(R(3) + 96);
                R(4) = KSFCD_SID_DEMOESCAPE;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x8082AB74u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = gm_u32(R(29) + 864);
                R(0) = R(3) + 1;
                gm_set_u32(R(29) + 864, R(0));
            }
            return;
        }
        return;
    }
    R(3) = R(29) + 1604;
    BL(0x8082A9F0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(29) + 1536;
    R(4) = R(30) + 12;
    BL(0x8082AA04u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 16;
    R(6) = 0;
    BL(0x8082AA1Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 124);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x8082AA2Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 136);
    R(3) = R(29) + 1604;
    BL(0x8082AA38u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(29) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x8082ABA0: daKoopaJrForCastleDemo_c::initializeState_ProvocateOnFloorLong (its StateID's, sinit) */
static void kjfcd_initializeState_ProvocateOnFloorLong(GM_CTX) {
    I2_FN(0x8082ABA0u);
    gptr sp = gm_frame_sp;
    R(4) = KJFCD_DATA_404C;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x8082ABC4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x8082ABDCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1540;
    LFS(1, F_3);
    R(4) = R(31) + 1604;
    BL(0x8082ABF0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_8410);
    BL(0x8082AC00u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x8082AC0Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(3) = R(31) + 1348;
    R(4) = 1251;
    R(5) = 0;
    R(12) = gm_u32(R(31) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082AC2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 27;
    R(4) = 0;
    BL(0x8082AC38u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(12) = gm_u32(R(3) + 96);
    R(4) = KSFCD_SID_DEMOESCAPE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082AC50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(31) + 840);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
    R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(3) = D_8042C1A4;
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x8082AC90: daKoopaJrForCastleDemo_c::finalizeState_ProvocateOnFloorLong (its StateID's, sinit) */
static void kjfcd_finalizeState_ProvocateOnFloorLong(GM_CTX) {
    return;
}

/* 0x8082ACA0: daKoopaJrForCastleDemo_c::executeState_ProvocateOnFloorLong (its StateID's, sinit) */
static void kjfcd_executeState_ProvocateOnFloorLong(GM_CTX) {
    I2_FN(0x8082ACA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, KJFCD_RO_8388);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x8082ACD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8082ACDCu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8082ACE4u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x8082ACECu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 124);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1036);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082AD10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x8082AD20u, fn_8009B980);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(1, R(31) + 164);
            R(3) = R(30) + 1604;
            BL(0x8082ADC4u, hle_querySomething__Q23m3d6fanm_cFv);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_14 = 0;
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(31) + 168);
                R(3) = R(30) + 1604;
                BL(0x8082ADD8u, hle_querySomething__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) == 0) {
                    LFS(1, R(31) + 172);
                    R(3) = R(30) + 1604;
                    BL(0x8082ADECu, hle_querySomething__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) == 0) {
                        LFS(1, R(31) + 176);
                        R(3) = R(30) + 1604;
                        BL(0x8082AE00u, hle_querySomething__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) == 0) skip_14 = 1;
                    }
                }
            }
            if (!skip_14) {
                R(12) = gm_u32(R(30) + 1348);
                R(3) = R(30) + 1348;
                R(4) = 1444;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x8082AE24u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = R(30) + 1604;
            BL(0x8082AE2Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = KJFCD_SID_ANGRY;
                ctx->ctr = R(12);
                { ctx->lr = 0x8082AE50u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x8082AD40u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30) + 1536;
    R(4) = KJFCD_DATA_4080;
    BL(0x8082AD58u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x8082AD70u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 140);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x8082AD80u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 136);
    R(3) = R(30) + 1604;
    BL(0x8082AD8Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1252;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082ADA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x8082AE70: daKoopaJrForCastleDemo_c::initializeState_Angry (its StateID's, sinit) */
static void kjfcd_initializeState_Angry(GM_CTX) {
    I2_FN(0x8082AE70u);
    gptr sp = gm_frame_sp;
    R(4) = KJFCD_DATA_4044;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x8082AE94u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x8082AEACu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1540;
    LFS(1, F_3);
    R(4) = R(31) + 1604;
    BL(0x8082AEC0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_8410);
    BL(0x8082AED0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u8(R(31) + 840);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
    R(0) = R(3) ^ 0x1u;
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
}

/* 0x8082AF00: daKoopaJrForCastleDemo_c::finalizeState_Angry (its StateID's, sinit) */
static void kjfcd_finalizeState_Angry(GM_CTX) {
    return;
}

/* 0x8082AF10: daKoopaJrForCastleDemo_c::executeState_Angry (its StateID's, sinit) */
static void kjfcd_executeState_Angry(GM_CTX) {
    I2_FN(0x8082AF10u);
    gptr sp = gm_frame_sp;
    NV_R(31, KJFCD_RO_8388);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x8082AF44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8082AF4Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8082AF54u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x8082AF5Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 124);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_16 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_16 = 1;
        }
        if (!skip_16) {
            return;
        }
    }
    if (!skip_16) {
        R(3) = R(30) + AC_ANGLE_Y;
        R(4) = 22016;
        R(5) = 2816;
        BL(0x8082AF94u, hle_SmoothRotation__FPsss);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(30) + 1536;
        R(4) = KJFCD_DATA_4088;
        BL(0x8082AFACu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1604;
        R(4) = R(30) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x8082AFC4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 140);
        R(3) = R(30) + 1540;
        R(4) = R(30) + 1604;
        BL(0x8082AFD4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 136);
        R(3) = R(30) + 1604;
        BL(0x8082AFE0u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = gm_u32(R(30) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(30) + 864, R(0));
        return;
    }
    LFS(1, R(31) + 180);
    R(3) = R(30) + 1604;
    BL(0x8082AFFCu, hle_querySomething__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_17 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1256;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082B020u; ppc_call_indirect(ctx, base, ctx->ctr); }
        skip_17 = 1;
    }
    if (!skip_17) {
        LFS(1, R(31) + 184);
        R(3) = R(30) + 1604;
        BL(0x8082B030u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1255;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x8082B054u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_17 = 1;
        }
        if (!skip_17) {
            LFS(1, R(31) + 188);
            R(3) = R(30) + 1604;
            BL(0x8082B064u, hle_querySomething__Q23m3d6fanm_cFv);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_15 = 0;
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(31) + 192);
                R(3) = R(30) + 1604;
                BL(0x8082B078u, hle_querySomething__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) == 0) {
                    LFS(1, R(31) + 196);
                    R(3) = R(30) + 1604;
                    BL(0x8082B08Cu, hle_querySomething__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) == 0) skip_15 = 1;
                }
            }
            if (!skip_15) {
                R(12) = gm_u32(R(30) + 1348);
                R(3) = R(30) + 1348;
                R(4) = 1437;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x8082B0B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_17 = 1;
            }
            if (!skip_17) {
                LFS(1, R(31) + 200);
                R(3) = R(30) + 1604;
                BL(0x8082B0C0u, hle_querySomething__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) == 0) {
                    LFS(1, R(31) + 204);
                    R(3) = R(30) + 1604;
                    BL(0x8082B0D4u, hle_querySomething__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) == 0) {
                        LFS(1, R(31) + 208);
                        R(3) = R(30) + 1604;
                        BL(0x8082B0E8u, hle_querySomething__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) == 0) {
                            skip_17 = 1;
                        }
                    }
                }
                if (!skip_17) {
                    R(12) = gm_u32(R(30) + 1348);
                    R(3) = R(30) + 1348;
                    R(4) = 1444;
                    R(5) = 0;
                    R(12) = gm_u32(R(12) + 36);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8082B10Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    R(3) = R(30) + 1604;
    BL(0x8082B114u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KJFCD_SID_FALLDOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x8082B138u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8082B150: daKoopaJrForCastleDemo_c::initializeState_FallDown (its StateID's, sinit) */
static void kjfcd_initializeState_FallDown(GM_CTX) {
    I2_FN(0x8082B150u);
    gptr sp = gm_frame_sp;
    R(4) = KJFCD_DATA_4058;
    NV_R(31, KJFCD_RO_8388);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x8082B180u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x8082B198u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 212);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x8082B1A8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 136);
    R(3) = R(30) + 1604;
    BL(0x8082B1B4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31) + 88;
    R(0) = 1;
    LFS(0, R(3) + 16);
    gm_set_u32(R(30) + 864, R(0));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(30) + AC_ACCEL_Y, 0);
}

/* 0x8082B1F0: daKoopaJrForCastleDemo_c::finalizeState_FallDown (its StateID's, sinit) */
static void kjfcd_finalizeState_FallDown(GM_CTX) {
    return;
}

/* 0x8082B200: daKoopaJrForCastleDemo_c::executeState_FallDown (its StateID's, sinit) */
static void kjfcd_executeState_FallDown(GM_CTX) {
    I2_FN(0x8082B200u);
    gptr sp = gm_frame_sp;
    NV_R(31, KJFCD_RO_8388);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x8082B234u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8082B23Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8082B244u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x8082B24Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 124);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A4;
    R(3) = R(30) + AC_ANGLE_Y;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 2560;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x8082B27Cu, hle_SmoothRotation__FPsss);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(3, R(30) + 1920);
            LFS(2, R(31) + 216);
            LFS(1, R(30) + AC_SPEED_Y);
            LFS(0, R(31) + 124);
            FS(2, F(3) - F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(0, R(30) + AC_POS_Y);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (CR_BIT(ctx, 0)) {
                    R(0) = 1;
                    gm_set_u32(R(30) + 3136, R(0));
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x8082B29Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30) + 1536;
    R(4) = KJFCD_DATA_4060;
    BL(0x8082B2B4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x8082B2CCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 140);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x8082B2DCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 136);
    R(3) = R(30) + 1604;
    BL(0x8082B2E8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = R(31) + 88;
    R(3) = R(30);
    LFS(1, R(4) + 8);
    LFS(0, R(4) + 12);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 0);
    BL(0x8082B304u, fn_8009C810);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1438;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082B320u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1253;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082B33Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x8082B3A0: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b3a0(GM_CTX) {
    return;
}

/* 0x8082B3B0: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b3b0(GM_CTX) {
    return;
}

/* 0x8082B3C0: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b3c0(GM_CTX) {
    return;
}

/* 0x8082B3D0: not read further (by use): no calls; fields + 1348, + 1520 */
static void kjfcd_2b3d0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1306;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082B3F0: not read further (by use): no calls; fields + 1348, + 1520 */
static void kjfcd_2b3f0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1305;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082B410: not read further (by use): no calls; fields + 1348, + 1520 */
static void kjfcd_2b410(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1304;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082B430: not read further (by use): no calls; fields + 1348, + 1520, + 1528 */
static void kjfcd_2b430(GM_CTX) {
    I2_FN(0x8082B430u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082B458u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(5) = (int16_t)ld16(base, (R(31) + 1520));
        R(4) = 1303;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x8082B480u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(5) = (int16_t)ld16(base, (R(31) + 1520));
        R(4) = 1302;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x8082B4A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8082B4C0: not read further (by use): no calls; fields + 1348, + 1520 */
static void kjfcd_2b4c0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1308;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082B4E0: not read further (by use): no calls; fields + 1348, + 1520 */
static void kjfcd_2b4e0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1307;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082B500: not read further (by use): no calls; fields + 1348, + 1520 */
static void kjfcd_2b500(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1306;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082B520: not read further (by use): no calls; fields + 1348, + 1520 */
static void kjfcd_2b520(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1305;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082B540: not read further (by use): no calls; fields + 1348, + 1520 */
static void kjfcd_2b540(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1300;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082B560: not read further (by use): no calls; fields + 1348, + 1520 */
static void kjfcd_2b560(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1299;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082B580: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b580(GM_CTX) {
    return;
}

/* 0x8082B590: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b590(GM_CTX) {
    return;
}

/* 0x8082B5A0: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b5a0(GM_CTX) {
    return;
}

/* 0x8082B5B0: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b5b0(GM_CTX) {
    return;
}

/* 0x8082B5C0: not read further (by use): no calls */
static void kjfcd_2b5c0(GM_CTX) {
    R(3) = 0;
}

/* 0x8082B5D0: not read further (by use): no calls */
static void kjfcd_2b5d0(GM_CTX) {
    R(3) = 0;
}

/* 0x8082B5E0: not read further (by use): no calls */
static void kjfcd_2b5e0(GM_CTX) {
    R(3) = 1;
}

/* 0x8082B5F0: not read further (by use): no calls */
static void kjfcd_2b5f0(GM_CTX) {
    R(3) = 0;
}

/* 0x8082B600: not read further (by use): no calls */
static void kjfcd_2b600(GM_CTX) {
    R(3) = 0;
}

/* 0x8082B610: not read further (by use): no calls */
static void kjfcd_2b610(GM_CTX) {
    R(3) = 0;
}

/* 0x8082B620: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b620(GM_CTX) {
    return;
}

/* 0x8082B630: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b630(GM_CTX) {
    return;
}

/* 0x8082B640: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b640(GM_CTX) {
    return;
}

/* 0x8082B650: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b650(GM_CTX) {
    return;
}

/* 0x8082B660: not read further (by use): no calls; fields + 96 */
static void kjfcd_2b660(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 760);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082B670: not read further (by use): no calls; fields + 96 */
static void kjfcd_2b670(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 756);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8082B680: not read further (by use): no calls */
static void kjfcd_2b680(GM_CTX) {
    R(3) = 40;
}

/* 0x8082B690: not read further (by use): no calls */
static void kjfcd_2b690(GM_CTX) {
    R(3) = 40;
}

/* 0x8082B6A0: not read further (by use): no calls */
static void kjfcd_2b6a0(GM_CTX) {
    R(3) = 40;
}

/* 0x8082B6B0: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b6b0(GM_CTX) {
    return;
}

/* 0x8082B6C0: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b6c0(GM_CTX) {
    return;
}

/* 0x8082B6D0: not read further (by use): no calls */
static void kjfcd_2b6d0(GM_CTX) {
    R(3) = 0;
}

/* 0x8082B6E0: not read further (by use): no calls */
static void kjfcd_2b6e0(GM_CTX) {
    R(3) = 0;
}

/* 0x8082B6F0: not read further (by use): calls fn_80097EA0 */
static void kjfcd_2b6f0(GM_CTX) {
    I2_FN(0x8082B6F0u);
    BL(0x8082B700u, hle_fn_80097EA0);
    R(3) = 0;
}

/* 0x8082B720: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b720(GM_CTX) {
    return;
}

/* 0x8082B730: not read further (by use): no calls */
static void kjfcd_2b730(GM_CTX) {
    R(3) = D_802F04C0;
    R(3) = (int16_t)ld16(base, (R(3) + 2));
}

/* 0x8082B740: not read further (by use): no calls */
static void kjfcd_2b740(GM_CTX) {
    R(3) = 30;
}

/* 0x8082B750: not read further (by use): no calls */
static void kjfcd_2b750(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_1_4);
    LFS(0, F_0_7);
    STFS(R(3) + 0, 1);
    STFS(R(3) + FB_PARAM, 0);
    STFS(R(3) + FB_PROF_NAME, 1);
}

/* 0x8082B770: not read further (by use): no calls */
static void kjfcd_2b770(GM_CTX) {
    R(3) = 0x80940000u;
    LFS(1, F_1_8410);
}

/* 0x8082B780: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b780(GM_CTX) {
    return;
}

/* 0x8082B790: not read further (by use): no calls */
static void kjfcd_2b790(GM_CTX) {
    R(3) = 0;
}

/* 0x8082B7A0: not read further (by use): calls setFrameForEntry__Q23m3d8anmClrFfi; fields + 1700 */
static void kjfcd_2b7a0(GM_CTX) {
    R(4) = gm_u32(R(3) + 1700);
    R(0) = gm_u32(R(4) + 4);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = 0x80940000u;
    R(3) = R(3) + 1660;
    LFS(1, F_0_8404);
    R(4) = 0;
    hle_setFrameForEntry__Q23m3d8anmClrFfi(ctx, base); return;
}

/* 0x8082B7C4: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b7c4(GM_CTX) {
    return;
}

/* 0x8082B7D0: not read further (by use): calls fn_80166280; fields + 1700 */
static void kjfcd_2b7d0(GM_CTX) {
    R(4) = gm_u32(R(3) + 1700);
    R(0) = gm_u32(R(4) + 4);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = 0;
    R(3) = R(3) + 1660;
    hle_fn_80166280(ctx, base); return;
}

/* 0x8082B7EC: (empty; no StateID or vtable here refers to it) (by use) */
static void kjfcd_noop_2b7ec(GM_CTX) {
    return;
}

/* 0x8082B7F0: not read further (by use): no calls; fields + 96, + 840 */
static void kjfcd_2b7f0(GM_CTX) {
    I2_FN(0x8082B7F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1028);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082B814u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    NV_R(31, gm_u32(sp + 12));
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = (int16_t)R(0);
}

/* 0x8082B850: not read further (by use): no calls */
static void kjfcd_2b850(GM_CTX) {
    R(3) = 8192;
}

/* 0x8082B860: not read further (by use): no calls */
static void kjfcd_2b860(GM_CTX) {
    R(3) = 0;
}

/* 0x8082B870: not read further (by use): no calls; fields + 1960 */
static void kjfcd_2b870(GM_CTX) {
    R(3) = gm_u32(R(3) + 1960);
}

/* 0x8082B880: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kjfcd_sinit(GM_CTX) {
    I2_FN(0x8082B880u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, KJFCD_PROFILE);
    R(5) = R(29) + 1156;
    R(11) = gm_u32(R(29) + 1156);
    R(4) = R(29) + 1168;
    R(3) = R(29) + 1180;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, KJFCD_BSS_A7A0);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 1408);
    R(8) = gm_u32(R(29) + 1168);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1180);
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
    BL(0x8082B900u, hle_fn_2_BE720);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x8082B910u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(31, gm_u32(sp + 248));
    NV_R(27, gm_u32(sp + 252));
    R(12) = gm_u32(sp + 256);
    R(6) = KJFCD_DATA_470C;
    R(11) = gm_u32(sp + 236);
    R(10) = gm_u32(sp + 240);
    R(9) = gm_u32(sp + 244);
    NV_R(30, KJFCD_DATA_4740);
    R(8) = gm_u32(sp + 224);
    R(4) = D_8082BE70;
    R(7) = gm_u32(sp + 228);
    R(5) = R(28) + 0;
    R(0) = gm_u32(sp + 232);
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
    BL(0x8082B984u, __register_global_object_8076D820);
    R(3) = R(29) + 1192;
    R(6) = R(29) + 1204;
    R(5) = R(29) + 1216;
    NV_R(27, gm_u32(R(29) + 1192));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1452;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1204);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1216);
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
    BL(0x8082B9E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80830000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) - 16880;
    R(10) = gm_u32(sp + 200);
    R(5) = R(28) + 64;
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
    BL(0x8082BA44u, __register_global_object_8076D820);
    R(3) = R(29) + 1228;
    R(6) = R(29) + 1240;
    R(5) = R(29) + 1252;
    NV_R(27, gm_u32(R(29) + 1228));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1504;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1240);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1252);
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
    BL(0x8082BAA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 16880;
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
    BL(0x8082BB00u, __register_global_object_8076D820);
    R(3) = R(29) + 1264;
    R(6) = R(29) + 1276;
    R(5) = R(29) + 1288;
    NV_R(27, gm_u32(R(29) + 1264));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1552;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1276);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1288);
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
    BL(0x8082BB60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 16880;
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
    BL(0x8082BBBCu, __register_global_object_8076D820);
    R(3) = R(29) + 1300;
    R(6) = R(29) + 1312;
    R(5) = R(29) + 1324;
    NV_R(27, gm_u32(R(29) + 1300));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1604;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1312);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1324);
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
    BL(0x8082BC1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 16880;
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
    BL(0x8082BC78u, __register_global_object_8076D820);
    R(3) = R(29) + 1336;
    R(6) = R(29) + 1348;
    R(5) = R(29) + 1360;
    NV_R(27, gm_u32(R(29) + 1336));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1664;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1348);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1360);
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
    BL(0x8082BCD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 16880;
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
    BL(0x8082BD34u, __register_global_object_8076D820);
    R(3) = R(29) + 1372;
    R(6) = R(29) + 1384;
    R(5) = R(29) + 1396;
    NV_R(27, gm_u32(R(29) + 1372));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1704;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1384);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1396);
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
    BL(0x8082BD94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 16880;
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
    BL(0x8082BDF0u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x8082BED0: not read further (by use): no calls */
static void kjfcd_2bed0(GM_CTX) {
    R(3) = D_80357874;
}

/* 0x8082C1C0: the profile's build (KOOPA_SHIP_FOR_AIRSHIP_DEMO): new daKoopaShipForAirshipDemo_c, its constructor inlined (the vtable 0x809647AC) */
static void ksfad_build(GM_CTX) {
    I2_FN(0x8082C1C0u);
    R(3) = 1584;
    BL(0x8082C1D4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8082C1E0u, hle_fn_2_BEA40);
    }
}

/* 0x8082C1F0: daKoopaShipForAirshipDemo_c::daKoopaShipForAirshipDemo_c (by use: the build's constructor, the vtable 0x809647AC) */
static void ksfad_ctor(GM_CTX) {
    I2_FN(0x8082C1F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, R(3));
    BL(0x8082C20Cu, hle___ct__13dStageActor_cFv);
    NV_R(22, R(31) + 920);
    R(6) = D_8030EBB8;
    R(3) = KSFAD_DATA_B678;
    NV_R(24, KSFAD_DATA_B6E8);
    NV_R(25, STATE_ID_CHK_VT);
    NV_R(26, KSFAD_DATA_B718);
    NV_R(27, KSFAD_DATA_B730);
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
    BL(0x8082C27Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    NV_R(23, R(31) + 980);
    NV_R(30, KSFAD_DATA_B6B8);
    gm_set_u32(R(31) + KSFAD_STATE, R(24));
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
    BL(0x8082C2B8u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(0) = R(22);
    gm_set_u32(R(23) + 0, R(30));
    R(5) = KSFAD_DATA_B638;
    R(4) = KSFAD_VTABLE;
    gm_set_u32(R(31) + 1040, R(0));
    R(3) = R(31) + 1044;
    gm_set_u32(R(31) + 916, R(5));
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x8082C2E4u, hle_fn_8016A740);
    gm_set_u32(R(31) + 1072, R(28));
    R(3) = R(31) + 1076;
    BL(0x8082C2F0u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31) + 1152;
    BL(0x8082C2F8u, hle___ct__9dBg_ctr_cFv);
    R(9) = R(31) + 1380;
    NV_R(30, D_80350068);
    R(0) = R(9) + 12;
    R(8) = KSFAD_DATA_B628;
    gm_set_u32(R(31) + 1392, R(30));
    R(3) = R(31) + 1408;
    R(4) = D_807F31E0;
    R(5) = D_807F3230;
    gm_set_u32(R(31) + 1388, R(0));
    R(6) = 24;
    R(7) = 2;
    gm_set_u32(R(31) + 1384, R(28));
    gm_set_u32(R(9) + 16, R(9));
    gm_set_u32(R(31) + 1400, R(28));
    gm_set_u32(R(31) + 1404, R(28));
    gm_set_u32(R(31) + 1380, R(8));
    BL(0x8082C34Cu, __construct_array_802DC9A0);
    R(3) = R(31) + 1456;
    BL(0x8082C354u, hle_fn_800E8130);
    R(9) = R(31) + 1480;
    R(0) = R(9) + 12;
    R(8) = KSFAD_DATA_3A84;
    gm_set_u32(R(31) + 1492, R(30));
    R(3) = R(31) + 1508;
    R(4) = D_807C47E0;
    R(5) = D_807C4830;
    gm_set_u32(R(31) + 1488, R(0));
    R(6) = 24;
    R(7) = 2;
    gm_set_u32(R(31) + 1484, R(28));
    gm_set_u32(R(9) + 16, R(9));
    gm_set_u32(R(31) + 1500, R(28));
    gm_set_u32(R(31) + 1504, R(28));
    gm_set_u32(R(31) + 1480, R(8));
    BL(0x8082C3A0u, __construct_array_802DC9A0);
    R(3) = R(31) + 1556;
    BL(0x8082C3A8u, hle_fn_800E8130);
    R(11) = sp + 48;
    R(3) = R(31);
}

/* 0x8082C3D0: daKoopaShipForAirshipDemo_c::dtor (vtable 0x809647AC + 0x48) */
static void ksfad_dtor(GM_CTX) {
    I2_FN(0x8082C3D0u);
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
    R(3) = R(3) + 1556;
    BL(0x8082C404u, hle_fn_800E8160);
    R(3) = R(29) + 1508;
    R(4) = D_807C4830;
    R(5) = 24;
    R(6) = 2;
    BL(0x8082C41Cu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x5C8u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x8082C434u, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x8082C440u, fn_802BE7C0);
        }
    }
    R(3) = R(29) + 1456;
    R(4) = -1;
    BL(0x8082C44Cu, hle_fn_800E8160);
    R(3) = R(29) + 1408;
    R(4) = D_807F3230;
    R(5) = 24;
    R(6) = 2;
    BL(0x8082C464u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x564u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x8082C47Cu, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x8082C488u, fn_802BE7C0);
        }
    }
    R(3) = R(29) + 1152;
    R(4) = -1;
    BL(0x8082C494u, hle___dt__9dBg_ctr_cFv);
    R(3) = R(29) + 1076;
    R(4) = -1;
    BL(0x8082C4A0u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1044;
    R(4) = -1;
    BL(0x8082C4ACu, hle_fn_8016A780);
    R(3) = R(29);
    R(4) = 0;
    BL(0x8082C4B8u, fn_80067270);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8082C4C8u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8082C4F0: daKoopaShipForAirshipDemo_c::execute (vtable 0x809647AC + 0x20) */
static void ksfad_execute(GM_CTX) {
    I2_FN(0x8082C4F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8082C518u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8082C520u, hle_fn_2_BEE10);
    R(3) = R(31) + 1152;
    BL(0x8082C528u, hle_calc__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8082C540: daKoopaShipForAirshipDemo_c::create (vtable 0x809647AC + 0x8) */
static void ksfad_create(GM_CTX) {
    I2_FN(0x8082C540u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 228);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082C564u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 232);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082C578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = KSFAD_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8082C594u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082C5A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8082C5C0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ksfad_calcModel_c5c0(GM_CTX) {
    I2_FN(0x8082C5C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x8082C5E8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8082C5FCu, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8082C610u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8082C624u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 1076;
    R(4) = R(31) + 124;
    BL(0x8082C630u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1076;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8082C63Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1076;
    R(4) = 0;
    BL(0x8082C648u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8082C660: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls fn_8016A7F0, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A8E0 (by use) */
static void ksfad_createModel_c660(GM_CTX) {
    I2_FN(0x8082C660u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    NV_R(30, R(3));
    R(3) = R(3) + 1044;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8082C698u, hle_fn_8016A7F0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80960000u);
    R(5) = KSFAD_DATA_4784;
    R(4) = R(31) + 18332;
    R(3) = R(3) + 4;
    BL(0x8082C6B8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1072, R(3));
    R(3) = R(30) + 1072;
    R(4) = R(31) + 18332;
    BL(0x8082C6C8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1076;
    R(4) = sp + 8;
    R(5) = R(30) + 1044;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x8082C6E8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1076;
    BL(0x8082C6F0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1044;
    BL(0x8082C6F8u, hle_fn_8016A8E0);
}

/* 0x8082C710: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv, ksfad_2c850; fields + 172, + 176, + 180, + 911 */
static void ksfad_2c710(GM_CTX) {
    I2_FN(0x8082C710u);
    gptr sp = gm_frame_sp;
    R(6) = KSFAD_RO_84B8;
    LFS(0, R(6) + 8);
    R(0) = 0;
    NV_R(31, R(3));
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    LFS(1, R(6) + 16);
    LFS(5, R(6) + 4);
    R(4) = R(31);
    FS(0, F(0) * F(1));
    LFS(8, R(3) + AC_POS_X);
    FS(4, F(2) * F(1));
    LFS(3, R(6) + 12);
    LFS(7, R(3) + AC_POS_Y);
    R(5) = sp + 20;
    FS(1, F(3) * F(0));
    LFS(6, R(3) + AC_POS_Z);
    STFS(R(3) + 1140, 8);
    FS(3, F(3) * F(4));
    LFS(2, R(6) + 20);
    R(8) = sp + 8;
    LFS(0, R(6) + 24);
    R(6) = 3;
    STFS(R(3) + 1144, 7);
    STFS(R(3) + 1148, 6);
    STFS(R(3) + AC_SCALE_X, 5);
    STFS(R(3) + AC_SCALE_Y, 5);
    STFS(R(3) + AC_SCALE_Z, 5);
    STFS(sp + 8, 5);
    STFS(sp + 12, 5);
    STFS(sp + 16, 5);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 40, R(0));
    gm_set_u32(sp + 44, R(0));
    R(7) = gm_u8(R(3) + 911);
    R(3) = R(3) + 1152;
    BL(0x8082C7C4u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(31) + 1152;
    BL(0x8082C7CCu, hle_entry__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x8082C7D4u, hle_fn_2_BF0A0);
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x8082C7F0: daKoopaShipForAirshipDemo_c::doDelete (vtable 0x809647AC + 0x14) */
static void ksfad_doDelete(GM_CTX) {
    I2_FN(0x8082C7F0u);
    R(3) = R(3) + 1152;
    BL(0x8082C804u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x8082C820: daKoopaShipForAirshipDemo_c::draw (vtable 0x809647AC + 0x2C) */
static void ksfad_draw(GM_CTX) {
    I2_FN(0x8082C820u);
    { uint32_t ea_ = R(3) + 1076; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082C83Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8082C850: not read further (by use): calls fn_802BE800, hle_fn_800E81A0; fields + 1404, + 1428, + 1452, + 1504, + 1528, + 1552 */
static void ksfad_2c850(GM_CTX) {
    I2_FN(0x8082C850u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3) + 1392);
    NV_R(30, KSFAD_RO_84B8);
    NV_R(27, R(3));
    LFS(2, R(30) + 20);
    NV_R(29, R(3) + 1408);
    LFS(1, R(30) + 28);
    NV_R(28, 0);
    LFS(0, R(30) + 32);
    STFS(R(3) + 1428, 2);
    STFS(R(3) + 1452, 1);
    STFS(R(3) + 1420, 2);
    STFS(R(3) + 1444, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x8082C8A4u, fn_802BE800);
        R(3) = gm_u32(R(27) + 1404);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 2);
        NV_R(29, R(29) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(27) + 1404, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(27) + 1428);
    R(3) = R(27) + 1456;
    LFS(2, R(27) + 1452);
    BL(0x8082C8D0u, hle_fn_800E81A0);
    LFS(1, R(30) + 20);
    R(3) = 96;
    LFS(0, R(30) + 28);
    R(0) = -96;
    STFS(R(27) + 1528, 1);
    NV_R(31, R(27) + 1492);
    NV_R(30, R(27) + 1508);
    NV_R(28, 0);
    STFS(R(27) + 1552, 0);
    gm_set_u32(R(27) + 1520, R(3));
    gm_set_u32(R(27) + 1544, R(0));
    for (;;) {
        R(3) = R(31);
        R(4) = R(30);
        BL(0x8082C908u, fn_802BE800);
        R(3) = gm_u32(R(27) + 1504);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 2);
        NV_R(30, R(30) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(27) + 1504, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(27) + 1528);
    R(3) = R(27) + 1556;
    LFS(2, R(27) + 1552);
    BL(0x8082C934u, hle_fn_800E81A0);
    R(11) = sp + 32;
}

/* 0x8082C950: daKoopaShipForAirshipDemo_c::initializeState_DemoWait (its StateID's, sinit) */
static void ksfad_initializeState_DemoWait(GM_CTX) {
    I2_FN(0x8082C950u);
    R(4) = 2;
    R(0) = 0;
    NV_R(31, 0x80940000u);
    LFS(1, F_1_84BC);
    NV_R(30, R(3));
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    R(3) = R(3) + 1456;
    BL(0x8082C984u, hle_fn_800E81C0);
    LFS(1, R(31) - 31556);
    R(3) = R(30) + 1556;
    R(4) = 2;
    BL(0x8082C994u, hle_fn_800E81C0);
    R(3) = 0x80940000u;
    LFS(0, F_10);
    STFS(R(30) + 1556, 0);
}

/* 0x8082C9C0: daKoopaShipForAirshipDemo_c::finalizeState_DemoWait (its StateID's, sinit) */
static void ksfad_finalizeState_DemoWait(GM_CTX) {
    return;
}

/* 0x8082C9D0: daKoopaShipForAirshipDemo_c::executeState_DemoWait (its StateID's, sinit) */
static void ksfad_executeState_DemoWait(GM_CTX) {
    I2_FN(0x8082C9D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1076);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1076;
    { ctx->lr = 0x8082C9F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1456;
    BL(0x8082CA00u, hle_fn_800E81E0);
    LFS(1, R(31) + 1456);
    R(3) = R(31) + 1380;
    BL(0x8082CA0Cu, fn_800E85A0);
    LFS(0, R(31) + 1144);
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x8082CA30: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ksfad_sinit(GM_CTX) {
    I2_FN(0x8082CA30u);
    gptr sp = gm_frame_sp;
    R(7) = KSFAD_PROFILE;
    R(3) = R(7) + 748;
    R(6) = R(7) + 760;
    R(5) = R(7) + 772;
    R(4) = R(7) + 784;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 748));
    R(10) = gm_u32(R(7) + 760);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 22160;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 772);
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
    BL(0x8082CAB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 22160;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, KSFAD_DATA_4AB8);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_8082CB40;
    R(9) = gm_u32(sp + 24);
    R(5) = KSFAD_BSS_A960;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 22160, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8082CB20u, __register_global_object_8076D820);
}

/* 0x8082CCC0: the profile's build (KOOPA_SHIP_FOR_CASTLE_DEMO): new daKoopaShipForCastleDemo_c, its constructor inlined (the vtable 0x80964B38) */
static void ksfcd_build(GM_CTX) {
    I2_FN(0x8082CCC0u);
    R(3) = 2376;
    BL(0x8082CCD4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8082CCE0u, hle_fn_2_BF560);
    }
}

/* 0x8082CCF0: not read further (by use): no calls */
static void ksfcd_2ccf0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8082CD00: not read further (by use): no calls */
static void ksfcd_2cd00(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8082CD10: daKoopaShipForCastleDemo_c::daKoopaShipForCastleDemo_c (by use: the build's constructor, the vtable 0x80964B38) */
static void ksfcd_ctor(GM_CTX) {
    I2_FN(0x8082CD10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, R(3));
    BL(0x8082CD2Cu, hle___ct__5dEn_cFv);
    R(3) = R(31) + 1316;
    R(4) = KSFCD_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x8082CD40u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(23, 0);
    gm_set_u32(R(31) + 1344, R(23));
    R(3) = R(31) + 1348;
    BL(0x8082CD50u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(28, R(31) + 1412);
    R(3) = R(28);
    BL(0x8082CD5Cu, hle___ct__Q23m3d6fanm_cFv);
    R(8) = R(31) + 1468;
    R(3) = KSFCD_DATA_1528;
    R(0) = R(8) + 12;
    NV_R(24, D_80350068);
    NV_R(25, KSFCD_DATA_B628);
    NV_R(26, 0x807F0000u);
    NV_R(27, 0x807F0000u);
    gm_set_u32(R(28) + 0, R(3));
    R(3) = R(31) + 1496;
    R(4) = R(26) + 12768;
    R(5) = R(27) + 12848;
    gm_set_u32(R(31) + 1480, R(24));
    R(6) = 24;
    R(7) = 2;
    gm_set_u32(R(31) + 1476, R(0));
    gm_set_u32(R(31) + 1472, R(23));
    gm_set_u32(R(8) + 16, R(8));
    gm_set_u32(R(31) + 1488, R(23));
    gm_set_u32(R(31) + 1492, R(23));
    gm_set_u32(R(31) + 1468, R(25));
    BL(0x8082CDBCu, __construct_array_802DC9A0);
    R(3) = R(31) + 1544;
    BL(0x8082CDC4u, hle_fn_800E8130);
    R(8) = R(31) + 1568;
    R(0) = R(8) + 12;
    NV_R(29, 0x807C0000u);
    NV_R(28, KSFCD_DATA_3A84);
    NV_R(30, 0x807C0000u);
    gm_set_u32(R(31) + 1580, R(24));
    R(3) = R(31) + 1596;
    R(4) = R(29) + 18400;
    R(5) = R(30) + 18480;
    gm_set_u32(R(31) + 1576, R(0));
    R(6) = 24;
    R(7) = 2;
    gm_set_u32(R(31) + 1572, R(23));
    gm_set_u32(R(8) + 16, R(8));
    gm_set_u32(R(31) + 1588, R(23));
    gm_set_u32(R(31) + 1592, R(23));
    gm_set_u32(R(31) + 1568, R(28));
    BL(0x8082CE10u, __construct_array_802DC9A0);
    R(3) = R(31) + 1644;
    BL(0x8082CE18u, hle_fn_800E8130);
    R(8) = R(31) + 1668;
    gm_set_u32(R(8) + 16, R(8));
    R(0) = R(8) + 12;
    R(3) = R(31) + 1696;
    gm_set_u32(R(31) + 1680, R(24));
    R(4) = R(26) + 12768;
    R(5) = R(27) + 12848;
    R(6) = 24;
    gm_set_u32(R(31) + 1676, R(0));
    R(7) = 4;
    gm_set_u32(R(31) + 1672, R(23));
    gm_set_u32(R(31) + 1688, R(23));
    gm_set_u32(R(31) + 1692, R(23));
    gm_set_u32(R(31) + 1668, R(25));
    BL(0x8082CE54u, __construct_array_802DC9A0);
    R(3) = R(31) + 1792;
    BL(0x8082CE5Cu, hle_fn_800E8130);
    R(8) = R(31) + 1816;
    gm_set_u32(R(8) + 16, R(8));
    R(0) = R(8) + 12;
    R(3) = R(31) + 1844;
    gm_set_u32(R(31) + 1828, R(24));
    R(4) = R(26) + 12768;
    R(5) = R(27) + 12848;
    R(6) = 24;
    gm_set_u32(R(31) + 1824, R(0));
    R(7) = 4;
    gm_set_u32(R(31) + 1820, R(23));
    gm_set_u32(R(31) + 1836, R(23));
    gm_set_u32(R(31) + 1840, R(23));
    gm_set_u32(R(31) + 1816, R(25));
    BL(0x8082CE98u, __construct_array_802DC9A0);
    R(3) = R(31) + 1940;
    BL(0x8082CEA0u, hle_fn_800E8130);
    R(8) = R(31) + 1964;
    gm_set_u32(R(8) + 16, R(8));
    R(0) = R(8) + 12;
    R(3) = R(31) + 1992;
    gm_set_u32(R(31) + 1976, R(24));
    R(4) = R(29) + 18400;
    R(5) = R(30) + 18480;
    R(6) = 24;
    gm_set_u32(R(31) + 1972, R(0));
    R(7) = 4;
    gm_set_u32(R(31) + 1968, R(23));
    gm_set_u32(R(31) + 1984, R(23));
    gm_set_u32(R(31) + 1988, R(23));
    gm_set_u32(R(31) + 1964, R(28));
    BL(0x8082CEDCu, __construct_array_802DC9A0);
    R(3) = R(31) + 2088;
    BL(0x8082CEE4u, hle_fn_800E8130);
    R(8) = R(31) + 2112;
    gm_set_u32(R(8) + 16, R(8));
    R(0) = R(8) + 12;
    R(3) = R(31) + 2140;
    gm_set_u32(R(31) + 2124, R(24));
    R(4) = R(29) + 18400;
    R(5) = R(30) + 18480;
    R(6) = 24;
    gm_set_u32(R(31) + 2120, R(0));
    R(7) = 4;
    gm_set_u32(R(31) + 2116, R(23));
    gm_set_u32(R(31) + 2132, R(23));
    gm_set_u32(R(31) + 2136, R(23));
    gm_set_u32(R(31) + 2112, R(28));
    BL(0x8082CF20u, __construct_array_802DC9A0);
    R(3) = R(31) + 2236;
    BL(0x8082CF28u, hle_fn_800E8130);
    R(11) = sp + 48;
    R(3) = R(31);
}

/* 0x8082CF50: daKoopaShipForCastleDemo_c::dtor (vtable 0x80964B38 + 0x48) */
static void ksfcd_dtor(GM_CTX) {
    I2_FN(0x8082CF50u);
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
    R(3) = R(3) + 2236;
    BL(0x8082CF84u, hle_fn_800E8160);
    R(3) = R(29) + 2140;
    R(4) = D_807C4830;
    R(5) = 24;
    R(6) = 4;
    BL(0x8082CF9Cu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x840u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x8082CFB4u, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x8082CFC0u, fn_802BE7C0);
        }
    }
    R(3) = R(29) + 2088;
    R(4) = -1;
    BL(0x8082CFCCu, hle_fn_800E8160);
    R(3) = R(29) + 1992;
    R(4) = D_807C4830;
    R(5) = 24;
    R(6) = 4;
    BL(0x8082CFE4u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x7ACu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x8082CFFCu, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x8082D008u, fn_802BE7C0);
        }
    }
    R(3) = R(29) + 1940;
    R(4) = -1;
    BL(0x8082D014u, hle_fn_800E8160);
    R(3) = R(29) + 1844;
    R(4) = D_807F3230;
    R(5) = 24;
    R(6) = 4;
    BL(0x8082D02Cu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x718u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x8082D044u, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x8082D050u, fn_802BE7C0);
        }
    }
    R(3) = R(29) + 1792;
    R(4) = -1;
    BL(0x8082D05Cu, hle_fn_800E8160);
    R(3) = R(29) + 1696;
    R(4) = D_807F3230;
    R(5) = 24;
    R(6) = 4;
    BL(0x8082D074u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x684u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x8082D08Cu, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x8082D098u, fn_802BE7C0);
        }
    }
    R(3) = R(29) + 1644;
    R(4) = -1;
    BL(0x8082D0A4u, hle_fn_800E8160);
    R(3) = R(29) + 1596;
    R(4) = D_807C4830;
    R(5) = 24;
    R(6) = 2;
    BL(0x8082D0BCu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x620u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x8082D0D4u, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x8082D0E0u, fn_802BE7C0);
        }
    }
    R(3) = R(29) + 1544;
    R(4) = -1;
    BL(0x8082D0ECu, hle_fn_800E8160);
    R(3) = R(29) + 1496;
    R(4) = D_807F3230;
    R(5) = 24;
    R(6) = 2;
    BL(0x8082D104u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x5BCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x8082D11Cu, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x8082D128u, fn_802BE7C0);
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8082D138u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x8082D144u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x8082D150u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x8082D15Cu, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8082D16Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8082D190: daKoopaShipForCastleDemo_c::create (vtable 0x80964B38 + 0x8) */
static void ksfcd_create(GM_CTX) {
    I2_FN(0x8082D190u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082D1B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082D1C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = KSFCD_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8082D1E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082D1F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8082D210: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ksfcd_createModel_d210(GM_CTX) {
    I2_FN(0x8082D210u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8082D248u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80960000u);
    R(5) = KSFCD_DATA_4AFC;
    R(4) = R(30) + 19216;
    R(3) = R(3) + 4;
    BL(0x8082D268u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 19216;
    BL(0x8082D278u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x8082D29Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x8082D2A4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 19216;
    BL(0x8082D2B0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x8082D2D0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x8082D2D8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8082D300: not read further (by use): calls fn_802BE540, ksfcd_2d590, ksfcd_2d6a0; fields + 172, + 176, + 180 */
static void ksfcd_2d300(GM_CTX) {
    I2_FN(0x8082D300u);
    gptr sp = gm_frame_sp;
    R(4) = KSFCD_RO_84E8;
    LFS(3, R(4) + 4);
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 2260, 2);
    STFS(R(3) + 2264, 1);
    STFS(R(3) + 2268, 0);
    STFS(R(3) + AC_SCALE_X, 3);
    STFS(R(3) + AC_SCALE_Y, 3);
    STFS(R(3) + AC_SCALE_Z, 3);
    R(3) = R(3) + 2272;
    BL(0x8082D34Cu, hle_fn_802BE540);
    R(3) = R(31) + 2320;
    BL(0x8082D354u, hle_fn_802BE540);
    R(0) = 0;
    gm_set_u32(R(31) + 2368, R(0));
    R(3) = R(31);
    BL(0x8082D364u, hle_fn_2_BFDE0);
    R(3) = R(31);
    BL(0x8082D36Cu, hle_fn_2_BFEF0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8082D390: daKoopaShipForCastleDemo_c::execute (vtable 0x80964B38 + 0x20) */
static void ksfcd_execute(GM_CTX) {
    I2_FN(0x8082D390u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8082D3B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8082D3C0u, hle_fn_2_BFC30);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8082D3E0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ksfcd_calcModel_d3e0(GM_CTX) {
    I2_FN(0x8082D3E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x8082D408u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8082D41Cu, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8082D430u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8082D444u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8082D450u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8082D45Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x8082D468u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8082D480: not read further (by use): calls ksfcd_calcModel_d3e0, fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f */
static void ksfcd_2d480(GM_CTX) {
    I2_FN(0x8082D480u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8082D498u, hle_fn_2_BFC30);
    R(3) = R(31) + 1348;
    BL(0x8082D4A0u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = KSFCD_DATA_4B1C;
    BL(0x8082D4B4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1348;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = R(31) + 2272;
    BL(0x8082D4D4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
}

/* 0x8082D4F0: not read further (by use): calls ksfcd_calcModel_d3e0, fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f */
static void ksfcd_2d4f0(GM_CTX) {
    I2_FN(0x8082D4F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8082D508u, hle_fn_2_BFC30);
    R(3) = R(31) + 1348;
    BL(0x8082D510u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = KSFCD_DATA_4B2C;
    BL(0x8082D524u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1348;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = R(31) + 2320;
    BL(0x8082D544u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
}

/* 0x8082D560: daKoopaShipForCastleDemo_c::draw (vtable 0x80964B38 + 0x2C) */
static void ksfcd_draw(GM_CTX) {
    I2_FN(0x8082D560u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082D57Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8082D590: not read further (by use): calls fn_802BE800, hle_fn_800E81A0; fields + 258, + 1492, + 1516, + 1540, + 1592, + 1616, + 1640 */
static void ksfcd_2d590(GM_CTX) {
    I2_FN(0x8082D590u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = 2304;
    NV_R(30, KSFCD_RO_84E8);
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    LFS(2, R(30) + 48);
    NV_R(31, R(3) + 1480);
    LFS(1, R(30) + 52);
    NV_R(27, R(3));
    LFS(0, R(30) + 56);
    NV_R(29, R(3) + 1496);
    STFS(R(3) + 1516, 2);
    NV_R(28, 0);
    STFS(R(3) + 1540, 1);
    STFS(R(3) + 1508, 2);
    STFS(R(3) + 1532, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x8082D5ECu, fn_802BE800);
        R(3) = gm_u32(R(27) + 1492);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 2);
        NV_R(29, R(29) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(27) + 1492, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(27) + 1516);
    R(3) = R(27) + 1544;
    LFS(2, R(27) + 1540);
    BL(0x8082D618u, hle_fn_800E81A0);
    LFS(1, R(30) + 48);
    R(3) = 96;
    LFS(0, R(30) + 52);
    R(0) = -96;
    STFS(R(27) + 1616, 1);
    NV_R(31, R(27) + 1580);
    NV_R(30, R(27) + 1596);
    NV_R(28, 0);
    STFS(R(27) + 1640, 0);
    gm_set_u32(R(27) + 1608, R(3));
    gm_set_u32(R(27) + 1632, R(0));
    for (;;) {
        R(3) = R(31);
        R(4) = R(30);
        BL(0x8082D650u, fn_802BE800);
        R(3) = gm_u32(R(27) + 1592);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 2);
        NV_R(30, R(30) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(27) + 1592, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(27) + 1616);
    R(3) = R(27) + 1644;
    LFS(2, R(27) + 1640);
    BL(0x8082D67Cu, hle_fn_800E81A0);
    R(11) = sp + 32;
}

/* 0x8082D6A0: not read further (by use): calls fn_802BE800, hle_fn_800E81A0; fields + 1692, + 1716, + 1788, + 1840, + 1864, + 1936, + 1988, + 2012 */
static void ksfcd_2d6a0(GM_CTX) {
    I2_FN(0x8082D6A0u);
    R(7) = 0;
    R(8) = KSFCD_RO_84E8;
    LFS(8, R(8) + 48);
    R(6) = -2400;
    R(5) = -3200;
    LFS(5, R(8) + 68);
    R(4) = 2304;
    R(0) = 12288;
    LFS(7, R(8) + 60);
    NV_R(30, R(3) + 1680);
    NV_R(31, R(3));
    LFS(6, R(8) + 64);
    NV_R(29, R(3) + 1696);
    NV_R(28, 0);
    LFS(4, R(8) + 72);
    LFS(3, R(8) + 76);
    LFS(2, R(8) + 80);
    LFS(1, R(8) + 84);
    LFS(0, R(8) + 88);
    STFS(R(3) + 1716, 8);
    STFS(R(3) + 1708, 8);
    STFS(R(3) + 1740, 7);
    STFS(R(3) + 1732, 8);
    STFS(R(3) + 1764, 6);
    STFS(R(3) + 1756, 5);
    STFS(R(3) + 1788, 4);
    STFS(R(3) + 1780, 3);
    STFS(R(3) + 1864, 8);
    STFS(R(3) + 1856, 8);
    STFS(R(3) + 1888, 8);
    STFS(R(3) + 1880, 8);
    STFS(R(3) + 1912, 8);
    STFS(R(3) + 1904, 8);
    STFS(R(3) + 1936, 5);
    STFS(R(3) + 1928, 5);
    STFS(R(3) + 2012, 8);
    gm_set_u32(R(3) + 2004, R(7));
    STFS(R(3) + 2036, 8);
    gm_set_u32(R(3) + 2028, R(7));
    STFS(R(3) + 2060, 7);
    gm_set_u32(R(3) + 2052, R(6));
    STFS(R(3) + 2084, 2);
    gm_set_u32(R(3) + 2076, R(5));
    STFS(R(3) + 2160, 8);
    gm_set_u32(R(3) + 2152, R(4));
    STFS(R(3) + 2184, 1);
    gm_set_u32(R(3) + 2176, R(7));
    STFS(R(3) + 2208, 0);
    gm_set_u32(R(3) + 2200, R(7));
    STFS(R(3) + 2232, 5);
    gm_set_u32(R(3) + 2224, R(0));
    for (;;) {
        R(3) = R(30);
        R(4) = R(29);
        BL(0x8082D798u, fn_802BE800);
        R(3) = gm_u32(R(31) + 1692);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(29, R(29) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 1692, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(31) + 1716);
    R(3) = R(31) + 1792;
    LFS(2, R(31) + 1788);
    BL(0x8082D7C4u, hle_fn_800E81A0);
    NV_R(30, R(31) + 1828);
    NV_R(29, R(31) + 1844);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(30);
        R(4) = R(29);
        BL(0x8082D7DCu, fn_802BE800);
        R(3) = gm_u32(R(31) + 1840);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(29, R(29) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 1840, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(31) + 1864);
    R(3) = R(31) + 1940;
    LFS(2, R(31) + 1936);
    BL(0x8082D808u, hle_fn_800E81A0);
    NV_R(30, R(31) + 1976);
    NV_R(29, R(31) + 1992);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(30);
        R(4) = R(29);
        BL(0x8082D820u, fn_802BE800);
        R(3) = gm_u32(R(31) + 1988);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(29, R(29) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 1988, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(31) + 2012);
    R(3) = R(31) + 2088;
    LFS(2, R(31) + 2084);
    BL(0x8082D84Cu, hle_fn_800E81A0);
    NV_R(30, R(31) + 2124);
    NV_R(29, R(31) + 2140);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(30);
        R(4) = R(29);
        BL(0x8082D864u, fn_802BE800);
        R(3) = gm_u32(R(31) + 2136);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(29, R(29) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 2136, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(31) + 2160);
    R(3) = R(31) + 2236;
    LFS(2, R(31) + 2232);
    BL(0x8082D890u, hle_fn_800E81A0);
}

/* 0x8082D8B0: daKoopaShipForCastleDemo_c::doDelete (vtable 0x80964B38 + 0x14) */
static void ksfcd_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8082D8C0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, hle_fn_800E81C0 (by use) */
static void ksfcd_setAnim_d8c0(GM_CTX) {
    I2_FN(0x8082D8C0u);
    gptr sp = gm_frame_sp;
    R(4) = KSFCD_DATA_4B10;
    NV_R(31, KSFCD_RO_84E8);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x8082D8F0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x8082D908u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 48);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x8082D918u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 84);
    R(3) = R(30) + 1412;
    BL(0x8082D924u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 84);
    R(3) = R(30) + 1544;
    R(4) = 2;
    BL(0x8082D934u, hle_fn_800E81C0);
    LFS(1, R(31) + 84);
    R(3) = R(30) + 1644;
    R(4) = 2;
    BL(0x8082D944u, hle_fn_800E81C0);
    R(3) = R(31) + 0;
    LFS(0, R(3) + 20);
    STFS(R(30) + 1644, 0);
}

/* 0x8082D970: (empty; no StateID or vtable here refers to it) (by use) */
static void ksfcd_noop_2d970(GM_CTX) {
    return;
}

/* 0x8082D980: not read further (by use): calls hle_fn_800E81E0, fn_800E85A0, fn_800E8370, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80199390; fields + 0, + 256, + 1348, + 1544, + 1644, + 2264 */
static void ksfcd_2d980(GM_CTX) {
    I2_FN(0x8082D980u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8082D9B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1544;
    BL(0x8082D9B8u, hle_fn_800E81E0);
    LFS(1, R(29) + 1544);
    R(3) = R(29) + 1468;
    BL(0x8082D9C4u, fn_800E85A0);
    LFS(0, R(29) + 2264);
    R(3) = R(29) + 1644;
    FS(0, F(0) + F(1));
    STFS(R(29) + AC_POS_Y, 0);
    BL(0x8082D9D8u, hle_fn_800E81E0);
    LFS(1, R(29) + 1644);
    R(3) = R(29) + 1568;
    BL(0x8082D9E4u, fn_800E8370);
    st16(base, (R(29) + AC_ANGLE_X), R(3));
    R(4) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(29) + AC_POS_X;
    BL(0x8082DA00u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 1475;
    R(7) = 0;
    BL(0x8082DA18u, fn_80199390);
}

/* 0x8082DA40: not read further (by use): calls hle_fn_800E81A0, hle_fn_800E81C0; fields + 1716, + 1788, + 1864, + 1936, + 2012, + 2084, + 2160, + 2232 */
static void ksfcd_2da40(GM_CTX) {
    I2_FN(0x8082DA40u);
    NV_R(30, R(3));
    LFS(1, R(3) + 1716);
    LFS(2, R(3) + 1788);
    R(3) = R(3) + 1792;
    BL(0x8082DA68u, hle_fn_800E81A0);
    LFS(1, R(30) + 1864);
    R(3) = R(30) + 1940;
    LFS(2, R(30) + 1936);
    BL(0x8082DA78u, hle_fn_800E81A0);
    LFS(1, R(30) + 2012);
    R(3) = R(30) + 2088;
    LFS(2, R(30) + 2084);
    BL(0x8082DA88u, hle_fn_800E81A0);
    LFS(1, R(30) + 2160);
    R(3) = R(30) + 2236;
    LFS(2, R(30) + 2232);
    BL(0x8082DA98u, hle_fn_800E81A0);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 1792;
    LFS(1, F_1_853C);
    R(4) = 0;
    BL(0x8082DAACu, hle_fn_800E81C0);
    LFS(1, R(31) - 31428);
    R(3) = R(30) + 1940;
    R(4) = 0;
    BL(0x8082DABCu, hle_fn_800E81C0);
    LFS(1, R(31) - 31428);
    R(3) = R(30) + 2088;
    R(4) = 0;
    BL(0x8082DACCu, hle_fn_800E81C0);
    LFS(1, R(31) - 31428);
    R(3) = R(30) + 2236;
    R(4) = 0;
    BL(0x8082DADCu, hle_fn_800E81C0);
}

/* 0x8082DB00: (empty; no StateID or vtable here refers to it) (by use) */
static void ksfcd_noop_2db00(GM_CTX) {
    return;
}

/* 0x8082DB10: not read further (by use): calls hle_fn_800E81E0, fn_800E85A0, fn_800E8370, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_801995A0; fields + 0, + 176, + 256, + 258, + 1348, + 1544, + 1792, + 1940 */
static void ksfcd_2db10(GM_CTX) {
    I2_FN(0x8082DB10u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8082DB50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1544;
    BL(0x8082DB58u, hle_fn_800E81E0);
    R(3) = R(29) + 1644;
    BL(0x8082DB60u, hle_fn_800E81E0);
    R(3) = R(29) + 1792;
    BL(0x8082DB68u, hle_fn_800E81E0);
    R(3) = R(29) + 1940;
    BL(0x8082DB70u, hle_fn_800E81E0);
    R(3) = R(29) + 2088;
    BL(0x8082DB78u, hle_fn_800E81E0);
    R(3) = R(29) + 2236;
    BL(0x8082DB80u, hle_fn_800E81E0);
    LFS(1, R(29) + 1792);
    R(3) = R(29) + 1668;
    BL(0x8082DB8Cu, fn_800E85A0);
    LFS(0, R(29) + 2260);
    R(3) = R(29) + 1816;
    LFS(2, R(29) + 1940);
    FS(0, F(0) + F(1));
    LFS(30, R(29) + 1544);
    FU(1) = FU(2);
    STFS(R(29) + AC_POS_X, 0);
    BL(0x8082DBACu, fn_800E85A0);
    FU(31) = FU(1);
    R(3) = R(29) + 1468;
    FU(1) = FU(30);
    BL(0x8082DBBCu, fn_800E85A0);
    LFS(0, R(29) + 2264);
    R(3) = R(29) + 1964;
    LFS(2, R(29) + 2088);
    FS(0, F(0) + F(1));
    FU(1) = FU(2);
    FS(0, F(0) + F(31));
    STFS(R(29) + AC_POS_Y, 0);
    BL(0x8082DBDCu, fn_800E8370);
    st16(base, (R(29) + AC_ANGLE_X), R(3));
    R(3) = R(29) + 2112;
    LFS(1, R(29) + 2236);
    BL(0x8082DBECu, fn_800E8370);
    R(4) = 0x80940000u;
    R(0) = R(3) + 2304;
    LFS(1, F_368);
    LFS(0, R(29) + 2264);
    LFS(2, R(29) + AC_POS_Y);
    FS(0, F(1) + F(0));
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = 1;
        gm_set_u32(R(29) + 2368, R(0));
    }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x8082DC30u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 1475;
    R(7) = 1;
    R(8) = 0;
    BL(0x8082DC4Cu, fn_801995A0);
}

/* 0x8082DC80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ksfcd_sinit(GM_CTX) {
    I2_FN(0x8082DC80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, KSFCD_PROFILE);
    R(5) = R(29) + 828;
    R(11) = gm_u32(R(29) + 828);
    R(4) = R(29) + 840;
    R(3) = R(29) + 852;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, KSFCD_BSS_A9A0);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 900);
    R(8) = gm_u32(R(29) + 840);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 852);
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
    BL(0x8082DD00u, hle_fn_2_BF540);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x8082DD10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, KSFCD_DATA_4ED4);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80830000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 8512;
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
    BL(0x8082DD7Cu, __register_global_object_8076D820);
    R(5) = R(29) + 864;
    R(4) = R(29) + 876;
    R(3) = R(29) + 888;
    R(11) = gm_u32(R(29) + 864);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 948);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 876);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 888);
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
    BL(0x8082DDD8u, hle_fn_2_BF550);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x8082DDE8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 8512;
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
    BL(0x8082DE48u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x8082E200: the profile's build (LADDER): new daLadder_c, its constructor inlined (the vtable 0x80965010) */
static void la_build(GM_CTX) {
    I2_FN(0x8082E200u);
    R(3) = 1320;
    BL(0x8082E21Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8082E22Cu, hle___ct__13dStageActor_cFv);
        R(3) = LA_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(4) = LA_DATA_50E8;
        gm_set_u32(R(31) + 916, R(4));
        R(3) = R(31) + 924;
        gm_set_u32(R(31) + 920, R(31));
        BL(0x8082E250u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 952, R(0));
        R(3) = R(31) + 956;
        BL(0x8082E260u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1020);
        R(3) = LA_MEMBER_VT_5110;
        gm_set_u32(R(31) + 1020, R(3));
        R(3) = R(30);
        BL(0x8082E278u, fn_800D2390);
        R(3) = LA_MEMBER_VT_5100;
        gm_set_u32(R(30) + 0, R(3));
        R(3) = R(31) + 1084;
        R(4) = D_807BAE10;
        R(5) = D_8076F3D0;
        R(6) = 8;
        R(7) = 17;
        BL(0x8082E2A4u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x8082E2C0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x809650E8) (by use) */
static void la_stateIf50E8_dtor(GM_CTX) {
    I2_FN(0x8082E2C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8082E2E8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8082E300: a member (vtable 0x80965110)'s destructor (this, flags; vtable 0x80965110) (by use) */
static void la_mvt5110_dtor(GM_CTX) {
    I2_FN(0x8082E300u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = LA_MEMBER_VT_5110;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x8082E334u, hle_fn_800D2400);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8082E344u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8082E360: a member (vtable 0x80965100)'s destructor (this, flags; vtable 0x80965100) (by use) */
static void la_mvt5100_dtor(GM_CTX) {
    I2_FN(0x8082E360u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = LA_MEMBER_VT_5110;
            gm_set_u32(R(3) + 0, R(4));
            BL(0x8082E398u, hle_fn_800D2400);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8082E3A8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8082E3D0: not read further (by use): calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, PSMTXCopy_801C0500, applyRotationZ__4mMtxFPs; fields + 4 */
static void la_2e3d0(GM_CTX) {
    I2_FN(0x8082E3D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(25, R(3));
    NV_R(24, R(5));
    R(3) = R(6);
    BL(0x8082E3F4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(4) = gm_u32(R(25) + 4);
    NV_R(29, LA_RO_8598);
    NV_R(30, gm_u32(R(3) + 8));
    NV_R(31, R(3));
    NV_R(27, R(4) + 1220);
    NV_R(28, R(29) + 64);
    R(0) = 0;
    for (;;) {
        NV_R(26, (int16_t)ld16(base, (R(27) + 0)));
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        NV_R(25, R(26) - R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + R(30);
        } else {
            R(3) = 0;
        }
        R(4) = gm_u32(R(29) + 0);
        BL(0x8082E438u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            { uint32_t a_ = sp; R(4) = a_ + 0x10u; ctx->xer_ca = R(4) < a_; }
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(24) + 0);
                BL(0x8082E450u, PSMTXCopy_801C0500);
            }
            st16(base, sp + 8, R(25));
            R(3) = sp + 16;
            R(4) = sp + 8;
            BL(0x8082E460u, hle_applyRotationZ__4mMtxFPs);
            R(4) = gm_u32(R(24) + 0);
            R(3) = sp + 16;
            BL(0x8082E46Cu, PSMTXCopy_801C0500);
        } else {
            NV_R(29, R(29) + 4);
            R(0) = R(26);
            cr_cmp_u(ctx, 0, R(29), R(28));
            NV_R(27, R(27) + 2);
            if ((CR_BIT(ctx, 0))) { GM_LOOP(); continue; }
        }
        R(11) = sp + 96;
        return;
    }
}

/* 0x8082E4A0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void la_createModel_e4a0(GM_CTX) {
    I2_FN(0x8082E4A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(4));
    R(4) = -1;
    NV_R(30, R(3));
    R(3) = R(3) + 924;
    R(5) = gm_u32(R(5) + 31816);
    BL(0x8082E4D8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = LA_DATA_4FF0;
    R(4) = LA_DATA_5008;
    R(3) = R(3) + 4;
    BL(0x8082E4F8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 952, R(3));
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = R(30) + 952;
    R(4) = LA_RO_85EC;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8082E514u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 956;
    R(4) = sp + 8;
    R(5) = R(30) + 924;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8082E534u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 956;
    BL(0x8082E53Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 924;
    BL(0x8082E544u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8082E560: not read further (by use): no calls; fields + 1036 */
static void la_2e560(GM_CTX) {
    R(4) = gm_u32(R(3) + 1036);
    R(3) = 0;
    for (;;) {
        if (CMPS(R(4), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(4) + 8);
        R(3) = R(3) + 1;
    }
}

/* 0x8082E590: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, SinFIdx__Q24nw4r4mathFf; fields + 260, + 1316 */
static void la_2e590(GM_CTX) {
    I2_FN(0x8082E590u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, LA_RO_8550);
    NV_R(30, R(3));
    LFS(31, R(31) + 168);
    R(3) = 121;
    BL(0x8082E5D0u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) != 0) {
        LFS(31, R(3) + 916);
    }
    LFS(0, R(31) + 172);
    FS(0, F(0) * F(31));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 20);
    R(3) = (int16_t)R(4);
    CR0(ctx, R(3));
    R(0) = R(4) + 1024;
    R(0) = (int16_t)R(0);
    if (CR_BIT(ctx, 0)) {
        R(0) = R(4) - 1024;
        R(0) = (int16_t)R(0);
    }
    LFS(0, R(31) + 176);
    R(3) = (int16_t)ld16(base, (R(30) + 1316));
    FS(30, F(0) * F(31));
    LFS(0, R(31) + 168);
    R(3) = R(3) + R(0);
    st16(base, (R(30) + 1316), R(3));
    cr_fcmp(ctx, 0, F(30), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(31) + 180);
        FS(30, F(30) - F(0));
    } else {
        LFS(0, R(31) + 180);
        FS(30, F(30) + F(0));
    }
    st16(base, sp + 8, R(3));
    R(3) = sp + 8;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 184);
    FS(1, F(0) * F(1));
    BL(0x8082E654u, hle_SinFIdx__Q24nw4r4mathFf);
    FU(2) = FU(1);
    LFS(0, R(31) + 188);
    FU(1) = FU(31);
    FS(0, F(0) * F(31));
    FS(30, F(30) * F(2));
    FS(0, F(0) + F(30));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
}

/* 0x8082E6B0: not read further (by use): no calls */
static void la_2e6b0(GM_CTX) {
    R(5) = R(3) + 1252;
    R(0) = R(3) + 1316;
    for (;;) {
        st16(base, (R(5) + 0), R(4));
        R(5) = R(5) + 2;
        if (CMPU(R(5), R(0)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8082E6D0: not read further (by use): no calls; fields + 1318, + 1319 */
static void la_2e6d0(GM_CTX) {
    I2_FN(0x8082E6D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(8) = gm_u8(R(3) + 1319);
    R(11) = R(3) + 1220;
    R(12) = 0;
    R(8) = R(8) + 1;
    R(8) = R(8) & 0x1Fu;
    gm_set_u8(R(3) + 1319, (uint8_t)R(8));
    R(0) = rotl32(R(8), 1) & 0xFFFFFFFEu;
    R(5) = R(3) + R(0);
    st16(base, (R(5) + 1252), R(4));
    R(9) = gm_u8(R(3) + 1318);
    R(10) = ((int32_t)R(9) * (int32_t)R(9));
    if (CMPS(R(9), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(9), 0x8u);
            R(4) = R(9) - 8;
            if (CR_BIT(ctx, 1)) {
                R(0) = R(4) + 7;
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                ctx->ctr = R(0);
                if (CMPU(R(4), 0x0u) > 0) {
                    for (;;) {
                        R(0) = R(9) - R(12);
                        R(4) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                        R(0) = ((int32_t)R(0) * (int32_t)R(0));
                        R(6) = R(12) + 2;
                        R(4) = R(3) + R(4);
                        NV_R(30, R(9) - R(6));
                        R(4) = (int16_t)ld16(base, (R(4) + 1252));
                        R(5) = R(12) + 1;
                        R(0) = R(10) - R(0);
                        R(5) = R(9) - R(5);
                        R(0) = ((int32_t)R(4) * (int32_t)R(0));
                        R(8) = R(8) - 2;
                        R(7) = R(12) + 3;
                        R(8) = R(8) & 0x1Fu;
                        R(4) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                        R(6) = divw((int32_t)R(0), (int32_t)R(10));
                        R(0) = R(9) - R(7);
                        R(8) = R(8) - 2;
                        R(4) = R(3) + R(4);
                        R(8) = R(8) & 0x1Fu;
                        R(7) = R(12) + 4;
                        R(5) = ((int32_t)R(5) * (int32_t)R(5));
                        st16(base, (R(11) + 0), R(6));
                        NV_R(29, rotl32(R(8), 1) & 0xFFFFFFFEu);
                        R(6) = (int16_t)ld16(base, (R(4) + 1252));
                        R(8) = R(8) - 2;
                        R(4) = R(9) - R(7);
                        R(5) = R(10) - R(5);
                        R(8) = R(8) & 0x1Fu;
                        R(6) = ((int32_t)R(6) * (int32_t)R(5));
                        R(7) = R(12) + 7;
                        NV_R(27, rotl32(R(8), 1) & 0xFFFFFFFEu);
                        R(8) = R(8) - 2;
                        R(5) = R(12) + 5;
                        R(8) = R(8) & 0x1Fu;
                        NV_R(26, divw((int32_t)R(6), (int32_t)R(10)));
                        NV_R(28, rotl32(R(8), 1) & 0xFFFFFFFEu);
                        R(6) = R(12) + 6;
                        R(8) = R(8) - 2;
                        NV_R(29, R(3) + R(29));
                        NV_R(27, R(3) + R(27));
                        NV_R(30, ((int32_t)R(30) * (int32_t)R(30)));
                        st16(base, (R(11) + 2), R(26));
                        NV_R(28, R(3) + R(28));
                        NV_R(26, (int16_t)ld16(base, (R(29) + 1252)));
                        R(8) = R(8) & 0x1Fu;
                        R(5) = R(9) - R(5);
                        NV_R(30, R(10) - R(30));
                        NV_R(29, rotl32(R(8), 1) & 0xFFFFFFFEu);
                        NV_R(31, ((int32_t)R(26) * (int32_t)R(30)));
                        R(8) = R(8) - 2;
                        NV_R(29, R(3) + R(29));
                        R(8) = R(8) & 0x1Fu;
                        R(6) = R(9) - R(6);
                        NV_R(30, rotl32(R(8), 1) & 0xFFFFFFFEu);
                        NV_R(26, divw((int32_t)R(31), (int32_t)R(10)));
                        R(8) = R(8) - 2;
                        NV_R(30, R(3) + R(30));
                        R(8) = R(8) & 0x1Fu;
                        R(7) = R(9) - R(7);
                        NV_R(31, rotl32(R(8), 1) & 0xFFFFFFFEu);
                        R(0) = ((int32_t)R(0) * (int32_t)R(0));
                        st16(base, (R(11) + 4), R(26));
                        R(8) = R(8) - 2;
                        NV_R(27, (int16_t)ld16(base, (R(27) + 1252)));
                        NV_R(31, R(3) + R(31));
                        R(8) = R(8) & 0x1Fu;
                        R(0) = R(10) - R(0);
                        R(12) = R(12) + 8;
                        R(0) = ((int32_t)R(27) * (int32_t)R(0));
                        R(0) = divw((int32_t)R(0), (int32_t)R(10));
                        st16(base, (R(11) + 6), R(0));
                        R(0) = ((int32_t)R(4) * (int32_t)R(4));
                        R(4) = (int16_t)ld16(base, (R(28) + 1252));
                        R(0) = R(10) - R(0);
                        R(0) = ((int32_t)R(4) * (int32_t)R(0));
                        R(0) = divw((int32_t)R(0), (int32_t)R(10));
                        st16(base, (R(11) + 8), R(0));
                        R(0) = ((int32_t)R(5) * (int32_t)R(5));
                        R(4) = (int16_t)ld16(base, (R(29) + 1252));
                        R(0) = R(10) - R(0);
                        R(0) = ((int32_t)R(4) * (int32_t)R(0));
                        R(0) = divw((int32_t)R(0), (int32_t)R(10));
                        st16(base, (R(11) + 10), R(0));
                        R(0) = ((int32_t)R(6) * (int32_t)R(6));
                        R(4) = (int16_t)ld16(base, (R(30) + 1252));
                        R(0) = R(10) - R(0);
                        R(0) = ((int32_t)R(4) * (int32_t)R(0));
                        R(0) = divw((int32_t)R(0), (int32_t)R(10));
                        st16(base, (R(11) + 12), R(0));
                        R(0) = ((int32_t)R(7) * (int32_t)R(7));
                        R(4) = (int16_t)ld16(base, (R(31) + 1252));
                        R(0) = R(10) - R(0);
                        R(0) = ((int32_t)R(4) * (int32_t)R(0));
                        R(0) = divw((int32_t)R(0), (int32_t)R(10));
                        st16(base, (R(11) + 14), R(0));
                        R(11) = R(11) + 16;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
            R(0) = R(9) - R(12);
            ctx->ctr = R(0);
            if (CMPU(R(12), R(9)) < 0) {
                for (;;) {
                    R(0) = R(9) - R(12);
                    R(4) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                    R(0) = ((int32_t)R(0) * (int32_t)R(0));
                    R(8) = R(8) - 2;
                    R(4) = R(3) + R(4);
                    R(4) = (int16_t)ld16(base, (R(4) + 1252));
                    R(8) = R(8) & 0x1Fu;
                    R(12) = R(12) + 1;
                    R(0) = R(10) - R(0);
                    R(0) = ((int32_t)R(4) * (int32_t)R(0));
                    R(0) = divw((int32_t)R(0), (int32_t)R(10));
                    st16(base, (R(11) + 0), R(0));
                    R(11) = R(11) + 2;
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
    }
    R(3) = R(3) + 1220;
    R(0) = rotl32(R(9), 1) & 0xFFFFFFFEu;
    R(4) = R(3) + R(0);
    R(5) = 0;
    for (;;) {
        R(6) = (int16_t)ld16(base, (R(3) + 0));
        R(0) = R(6) - R(5);
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), 3072) > 0) {
            R(6) = R(5) + 3072;
        } else {
            if (CMPS(R(0), -3072) < 0) {
                R(6) = R(5) - 3072;
            }
        }
        st16(base, (R(3) + 0), R(6));
        R(3) = R(3) + 2;
        cr_cmp_u(ctx, 0, R(3), R(4));
        R(5) = R(6);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x8082E980: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 1036 */
static void la_2e980(GM_CTX) {
    I2_FN(0x8082E980u);
    NV_R(31, 0x80940000u);
    NV_R(30, gm_u32(R(3) + 1036));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(30) + 4);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x8082E9B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u8(R(3) + 0);
        R(3) = (int8_t)R(3);
        if (CMPU(R(3), 0x4u) < 0) {
            BL(0x8082E9CCu, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(29, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 96);
                R(4) = 1;
                LFS(1, R(31) - 31240);
                R(5) = 2;
                R(12) = gm_u32(R(12) + 1024);
                R(6) = 0;
                FU(2) = FU(1);
                ctx->ctr = R(12);
                { ctx->lr = 0x8082E9FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(29) + 96);
                R(3) = R(29);
                R(4) = 30;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 1076);
                ctx->ctr = R(12);
                { ctx->lr = 0x8082EA18u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        NV_R(30, gm_u32(R(30) + 8));
    }
}

/* 0x8082EA40: daLadder_c::create (vtable 0x80965010 + 0x8) */
static void la_create(GM_CTX) {
    I2_FN(0x8082EA40u);
    gptr sp = gm_frame_sp;
    NV_R(31, LA_RO_8550);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    NV_R(30, R(0) & 0x3u);
    if (CMPU(R(30), 0x3u) >= 0) {
        NV_R(30, 2);
    }
    R(3) = R(29);
    R(4) = R(30);
    BL(0x8082EA84u, hle_fn_2_C0CF0);
    LFS(0, R(31) + 196);
    R(3) = R(29);
    STFS(R(29) + AC_SCALE_X, 0);
    STFS(R(29) + AC_SCALE_Y, 0);
    STFS(R(29) + AC_SCALE_Z, 0);
    BL(0x8082EA9Cu, hle_fn_2_C0DE0);
    R(4) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Z));
    R(3) = R(29);
    BL(0x8082EAA8u, hle_fn_2_C0F00);
    R(3) = R(31) + 192;
    LFS(3, R(31) + 168);
    R(5) = gm_u8(R(3) + R(30));
    R(0) = 0;
    LFS(2, R(31) + 200);
    R(4) = R(29);
    LFS(1, R(31) + 180);
    R(3) = R(29) + 1020;
    LFS(0, R(31) + 204);
    R(6) = R(29) + 1084;
    STFS(R(29) + 800, 3);
    R(7) = R(31) + 8;
    R(8) = R(29) + 1220;
    R(9) = 2;
    STFS(R(29) + 804, 2);
    R(10) = 1;
    STFS(R(29) + 792, 1);
    STFS(R(29) + 796, 0);
    gm_set_u8(R(29) + 1318, (uint8_t)R(5));
    gm_set_u32(sp + 8, R(0));
    BL(0x8082EAFCu, fn_800D2610);
    R(3) = R(29) + 956;
    R(4) = R(29) + 916;
    BL(0x8082EB08u, hle_fn_8016A000);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8082EB30: daLadder_c::execute (vtable 0x80965010 + 0x20) */
static void la_execute(GM_CTX) {
    I2_FN(0x8082EB30u);
    NV_R(30, R(3));
    BL(0x8082EB54u, hle_fn_2_C0DB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x8082EB6Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = R(30);
    BL(0x8082EB84u, hle_fn_2_C0DE0);
    FU(31) = FU(1);
    R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = R(30);
    BL(0x8082EB94u, hle_fn_2_C0F20);
    R(3) = 0x80940000u;
    LFS(0, F_M0_5);
    cr_fcmp(ctx, 0, F(31), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_18 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(0, F_0_5);
        if (wm_fle(GM_PASS, 31, 0)) {
            R(0) = 1;
            skip_18 = 1;
        }
    }
    if (!skip_18) {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 1020;
        BL(0x8082EBD8u, hle_fn_800D23B0);
        R(3) = R(30) + 1020;
        BL(0x8082EC00u, hle_fn_800D2690);
        R(3) = 1;
        return;
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(30);
        BL(0x8082EBECu, hle_fn_2_C11D0);
        R(3) = R(30) + 1020;
        BL(0x8082EC00u, hle_fn_800D2690);
        R(3) = 1;
        return;
    }
    R(3) = R(30) + 1020;
    BL(0x8082EBF8u, hle_fn_800D2400);
    R(3) = R(30) + 1020;
    BL(0x8082EC00u, hle_fn_800D2690);
    R(3) = 1;
}

/* 0x8082EC30: daLadder_c::draw (vtable 0x80965010 + 0x2C) */
static void la_draw(GM_CTX) {
    I2_FN(0x8082EC30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x8082EC58u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 956;
    R(4) = R(31) + 124;
    BL(0x8082EC64u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 956;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8082EC70u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 956);
    R(3) = R(31) + 956;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8082EC84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8082ECA0: a member's virtual (its vtable 0x80965100 + 0xC) (by use) */
static void la_mvt5100_C(GM_CTX) {
    R(3) = gm_u32(R(3) + 48);
    R(3) = (int16_t)ld16(base, (R(3) + 0));
}

/* 0x8082ECB0: a member's virtual (its vtable 0x80965110 + 0xC) (by use) */
static void la_mvt5110_C(GM_CTX) {
    R(3) = 0;
}

/* 0x8082ECC0: daLadder_c::dtor (vtable 0x80965010 + 0x48) */
static void la_dtor(GM_CTX) {
    I2_FN(0x8082ECC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 8;
    R(4) = D_8076F3D0;
    R(6) = 17;
    R(3) = R(3) + 1084;
    BL(0x8082ECFCu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(30); R(3) = a_ + 0x3FCu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = LA_MEMBER_VT_5110;
            gm_set_u32(R(3) + 0, R(4));
            BL(0x8082ED18u, hle_fn_800D2400);
        }
    }
    R(3) = R(30) + 956;
    R(4) = -1;
    BL(0x8082ED24u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(30) + 924;
    R(4) = -1;
    BL(0x8082ED30u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8082ED3Cu, hle___dt__13dStageActor_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8082ED4Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o8_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj08) */
GM_HLE_INT (fn_2_B2610, A(0), KF_SIZE) { kf_build(GM_PASS); }
GM_HLE_VOID(fn_2_B26A0, A(0), KF_SIZE) { kf_1fe50(GM_PASS); }
GM_HLE_INT (fn_2_B2770, A(0), KF_SIZE) { kf_1ff20(GM_PASS); }
GM_HLE_VOID(fn_2_B2810, A(0), KF_SIZE) { kf_playSound_ffc0(GM_PASS); }
GM_HLE_VOID(fn_2_B28A0, A(0), KF_SIZE) { kf_20050(GM_PASS); }
GM_HLE_VOID(fn_2_B28D0, A(0), KF_SIZE) { kf_setEatTongue(GM_PASS); }
GM_HLE_INT (fn_2_B28F0, A(0), KF_SIZE) { kf_create(GM_PASS); }
GM_HLE_INT (fn_2_B2990, A(0), KF_SIZE) { kf_execute(GM_PASS); }
GM_HLE_VOID(fn_2_B2A60, A(0), KF_SIZE) { kf_initializeState_Follow(GM_PASS); }
GM_HLE_VOID(fn_2_B2A80, A(0), KF_SIZE) { kf_finalizeState_Follow(GM_PASS); }
GM_HLE_VOID(fn_2_B2A90, A(0), KF_SIZE) { kf_executeState_Follow(GM_PASS); }
GM_HLE_VOID(fn_2_B2BF0, A(0), KF_SIZE) { kf_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_B2CC0, A(0), KF_SIZE) { kf_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_B2CD0, A(0), KF_SIZE) { kf_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_B2DD0, A(0), KF_SIZE) { kf_initializeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_2_B2DE0, A(0), KF_SIZE) { kf_finalizeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_2_B2DF0, A(0), KF_SIZE) { kf_executeState_EatIn(GM_PASS); }
GM_HLE_INT (fn_2_B2E00, A(0), KF_SIZE) { kf_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_B2EA0, A(0), KF_SIZE) { kf_sinit(GM_PASS); }
GM_HLE_INT (fn_2_B32A0, A(0), KL_SIZE) { kl_build(GM_PASS); }
GM_HLE_VOID(fn_2_B3400, A(0), KL_SIZE) { kl_noop_20bb0(GM_PASS); }
GM_HLE_INT (fn_2_B3410, A(0), KL_SIZE) { kl_20bc0(GM_PASS); }
GM_HLE_INT (fn_2_B3450, A(0), KL_SIZE) { kl_stateIf2C60_dtor(GM_PASS); }
GM_HLE_INT (fn_2_B34D0, A(0), KL_SIZE) { kl_stateIf2C40_dtor(GM_PASS); }
GM_HLE_INT (fn_2_B3570, A(0), KL_SIZE) { kl_stateIf2C20_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_B3650, A(0), KL_SIZE) { kl_20e00(GM_PASS); }
GM_HLE_VOID(fn_2_B3790, A(0), KL_SIZE) { kl_20f40(GM_PASS); }
GM_HLE_VOID(fn_2_B37E0, A(0), KL_SIZE) { kl_20f90(GM_PASS); }
GM_HLE_VOID(fn_2_B3840, A(0), KL_SIZE) { kl_20ff0(GM_PASS); }
GM_HLE_INT (fn_2_B3890, A(0), KL_SIZE) { kl_21040(GM_PASS); }
GM_HLE_VOID(fn_2_B39A0, A(0), KL_SIZE) { kl_createModel_1150(GM_PASS); }
GM_HLE_INT (fn_2_B3A30, A(0), KL_SIZE) { kl_211e0(GM_PASS); }
GM_HLE_VOID(fn_2_B3A90, A(0), KL_SIZE) { kl_21240(GM_PASS); }
GM_HLE_INT (fn_2_B3AC0, A(0), KL_SIZE) { kl_21270(GM_PASS); }
GM_HLE_VOID(fn_2_B3B20, A(0), KL_SIZE) { kl_create(GM_PASS); }
GM_HLE_INT (fn_2_B3E90, A(0), KL_SIZE) { kl_execute(GM_PASS); }
GM_HLE_INT (fn_2_B4090, A(0), KL_SIZE) { kl_draw(GM_PASS); }
GM_HLE_INT (fn_2_B40D0, A(0), KL_SIZE) { kl_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_B4120, A(0), KL_SIZE) { kl_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_B4130, A(0), KL_SIZE) { kl_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_B4140, A(0), KL_SIZE) { kl_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_B4160, A(0), KL_SIZE) { kl_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_B4170, A(0), KL_SIZE) { kl_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_B4180, A(0), KL_SIZE) { kl_executeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_2_B4190, A(0), KL_SIZE) { kl_initializeState_MoveChild(GM_PASS); }
GM_HLE_VOID(fn_2_B41A0, A(0), KL_SIZE) { kl_finalizeState_MoveChild(GM_PASS); }
GM_HLE_VOID(fn_2_B41B0, A(0), KL_SIZE) { kl_executeState_MoveChild(GM_PASS); }
GM_HLE_VOID(fn_2_B4200, A(0), KL_SIZE) { kl_thunk_219b0(GM_PASS); }
GM_HLE_VOID(fn_2_B4210, A(0), KL_SIZE) { kl_thunk_219c0(GM_PASS); }
GM_HLE_INT (fn_2_B4220, A(0), KL_SIZE) { kl_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_B4350, A(0), KL_SIZE) { kl_sinit(GM_PASS); }
GM_HLE_INT (fn_2_B4750, A(0), KLP_SIZE) { klp_build(GM_PASS); }
GM_HLE_INT (fn_2_B47A0, A(0), KLP_SIZE) { klp_create(GM_PASS); }
GM_HLE_INT (fn_2_B47C0, A(0), KLP_SIZE) { klp_execute(GM_PASS); }
GM_HLE_INT (fn_2_B47E0, A(0), KLP_SIZE) { klp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_B4840, A(0), KB_SIZE) { kb_build(GM_PASS); }
GM_HLE_VOID(fn_2_B48F0, A(0), KB_SIZE) { kb_220a0(GM_PASS); }
GM_HLE_VOID(fn_2_B4A00, A(0), KB_SIZE) { kb_221b0(GM_PASS); }
GM_HLE_VOID(fn_2_B4A80, A(0), KB_SIZE) { kb_22230(GM_PASS); }
GM_HLE_INT (fn_2_B4C50, A(0), KB_SIZE) { kb_22400(GM_PASS); }
GM_HLE_INT (fn_2_B4C60, A(0), KB_SIZE) { kb_22410(GM_PASS); }
GM_HLE_INT (fn_2_B4C70, A(0), KB_SIZE) { kb_22420(GM_PASS); }
GM_HLE_INT (fn_2_B4C80, A(0), KB_SIZE) { kb_22430(GM_PASS); }
GM_HLE_INT (fn_2_B4C90, A(0), KB_SIZE) { kb_22440(GM_PASS); }
GM_HLE_VOID(fn_2_B4CA0, A(0), KB_SIZE) { kb_22450(GM_PASS); }
GM_HLE_VOID(fn_2_B4CE0, A(0), KB_SIZE) { kb_22490(GM_PASS); }
GM_HLE_VOID(fn_2_B4D00, A(0), KB_SIZE) { kb_224b0(GM_PASS); }
GM_HLE_VOID(fn_2_B4D50, A(0), KB_SIZE) { kb_22500(GM_PASS); }
GM_HLE_VOID(fn_2_B4D60, A(0), KB_SIZE) { kb_22510(GM_PASS); }
GM_HLE_VOID(fn_2_B4D70, A(0), KB_SIZE) { kb_22520(GM_PASS); }
GM_HLE_VOID(fn_2_B4D80, A(0), KB_SIZE) { kb_22530(GM_PASS); }
GM_HLE_VOID(fn_2_B4D90, A(0), KB_SIZE) { kb_22540(GM_PASS); }
GM_HLE_INT (fn_2_B4DA0, A(0), KB_SIZE) { kb_22550(GM_PASS); }
GM_HLE_VOID(fn_2_B4DB0, A(0), KB_SIZE) { kb_22560(GM_PASS); }
GM_HLE_VOID(fn_2_B4E10, A(0), KB_SIZE) { kb_225c0(GM_PASS); }
GM_HLE_INT (fn_2_B4E20, A(0), KB_SIZE) { kb_225d0(GM_PASS); }
GM_HLE_INT (fn_2_B4E30, A(0), KB_SIZE) { kb_225e0(GM_PASS); }
GM_HLE_VOID(fn_2_B4E60, A(0), KB_SIZE) { kb_22610(GM_PASS); }
GM_HLE_VOID(fn_2_B4E70, A(0), KB_SIZE) { kb_effect_2620(GM_PASS); }
GM_HLE_VOID(fn_2_B4F40, A(0), KB_SIZE) { kb_226f0(GM_PASS); }
GM_HLE_VOID(fn_2_B4F50, A(0), KB_SIZE) { kb_effect_2700(GM_PASS); }
GM_HLE_VOID(fn_2_B5050, A(0), KB_SIZE) { kb_22800(GM_PASS); }
GM_HLE_VOID(fn_2_B5060, A(0), KB_SIZE) { kb_create(GM_PASS); }
GM_HLE_VOID(fn_2_B52D0, A(0), KB_SIZE) { kb_22a80(GM_PASS); }
GM_HLE_VOID(fn_2_B53B0, A(0), KB_SIZE) { kb_22b60(GM_PASS); }
GM_HLE_VOID(fn_2_B5430, A(0), KB_SIZE) { kb_createModel_2be0(GM_PASS); }
GM_HLE_INT (fn_2_B54E0, A(0), KB_SIZE) { kb_execute(GM_PASS); }
GM_HLE_VOID(fn_2_B5550, A(0), KB_SIZE) { kb_postExecute(GM_PASS); }
GM_HLE_VOID(fn_2_B55B0, A(0), KB_SIZE) { kb_calcModel_2d60(GM_PASS); }
GM_HLE_VOID(fn_2_B56C0, A(0), KB_SIZE) { kb_22e70(GM_PASS); }
GM_HLE_INT (fn_2_B57C0, A(0), KB_SIZE) { kb_draw(GM_PASS); }
GM_HLE_INT (fn_2_B5800, A(0), KB_SIZE) { kb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_B5880, A(0), KB_SIZE) { kb_23030(GM_PASS); }
GM_HLE_VOID(fn_2_B5960, A(0), KB_SIZE) { kb_23110(GM_PASS); }
GM_HLE_VOID(fn_2_B5AA0, A(0), KB_SIZE) { kb_playSound_3250(GM_PASS); }
GM_HLE_VOID(fn_2_B5B10, A(0), KB_SIZE) { kb_232c0(GM_PASS); }
GM_HLE_VOID(fn_2_B5B30, A(0), KB_SIZE) { kb_noop_232e0(GM_PASS); }
GM_HLE_VOID(fn_2_B5B40, A(0), KB_SIZE) { kb_232f0(GM_PASS); }
GM_HLE_VOID(fn_2_B5BC0, A(0), KB_SIZE) { kb_playSound_3370(GM_PASS); }
GM_HLE_VOID(fn_2_B5CD0, A(0), KB_SIZE) { kb_noop_23480(GM_PASS); }
GM_HLE_VOID(fn_2_B5CE0, A(0), KB_SIZE) { kb_23490(GM_PASS); }
GM_HLE_VOID(fn_2_B6060, A(0), KB_SIZE) { kb_23810(GM_PASS); }
GM_HLE_VOID(fn_2_B60B0, A(0), KB_SIZE) { kb_noop_23860(GM_PASS); }
GM_HLE_VOID(fn_2_B60C0, A(0), KB_SIZE) { kb_23870(GM_PASS); }
GM_HLE_VOID(fn_2_B6290, A(0), KB_SIZE) { kb_23a40(GM_PASS); }
GM_HLE_VOID(fn_2_B6340, A(0), KB_SIZE) { kb_noop_23af0(GM_PASS); }
GM_HLE_VOID(fn_2_B6350, A(0), KB_SIZE) { kb_23b00(GM_PASS); }
GM_HLE_VOID(fn_2_B63B0, A(0), KB_SIZE) { kb_effect_3b60(GM_PASS); }
GM_HLE_VOID(fn_2_B6420, A(0), KB_SIZE) { kb_noop_23bd0(GM_PASS); }
GM_HLE_VOID(fn_2_B6430, A(0), KB_SIZE) { kb_noop_23be0(GM_PASS); }
GM_HLE_VOID(fn_2_B6440, A(0), KB_SIZE) { kb_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_B6900, A(0), KB_SIZE) { kb_240b0(GM_PASS); }
GM_HLE_INT (fn_2_B6CC0, A(0), KR_SIZE) { kr_build(GM_PASS); }
GM_HLE_INT (fn_2_B6DF0, A(0), KR_SIZE) { kr_create(GM_PASS); }
GM_HLE_VOID(fn_2_B7050, A(0), KR_SIZE) { kr_createModel_4800(GM_PASS); }
GM_HLE_VOID(fn_2_B7130, A(0), KR_SIZE) { kr_execute(GM_PASS); }
GM_HLE_VOID(fn_2_B71A0, A(0), KR_SIZE) { kr_postExecute(GM_PASS); }
GM_HLE_VOID(fn_2_B7220, A(0), KR_SIZE) { kr_calcModel_49d0(GM_PASS); }
GM_HLE_INT (fn_2_B7390, A(0), KR_SIZE) { kr_draw(GM_PASS); }
GM_HLE_INT (fn_2_B7440, A(0), KR_SIZE) { kr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_B74B0, A(0), KR_SIZE) { kr_playSound_4c60(GM_PASS); }
GM_HLE_VOID(fn_2_B7570, A(0), KR_SIZE) { kr_effect_4d20(GM_PASS); }
GM_HLE_INT (fn_2_B76B0, A(0), KR_SIZE) { kr_24e60(GM_PASS); }
GM_HLE_INT (fn_2_B76E0, A(0), KR_SIZE) { kr_24e90(GM_PASS); }
GM_HLE_INT (fn_2_B7710, A(0), KR_SIZE) { kr_24ec0(GM_PASS); }
GM_HLE_INT (fn_2_B7740, A(0), KR_SIZE) { kr_24ef0(GM_PASS); }
GM_HLE_VOID(fn_2_B7770, A(0), KR_SIZE) { kr_24f20(GM_PASS); }
GM_HLE_VOID(fn_2_B78C0, A(0), KR_SIZE) { kr_25070(GM_PASS); }
GM_HLE_VOID(fn_2_B7920, A(0), KR_SIZE) { kr_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_B7940, A(0), KR_SIZE) { kr_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_B79A0, A(0), KR_SIZE) { kr_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_B79B0, A(0), KR_SIZE) { kr_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_B7A30, A(0), KR_SIZE) { kr_executeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_B7A40, A(0), KR_SIZE) { kr_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_B7A50, A(0), KR_SIZE) { kr_25200(GM_PASS); }
GM_HLE_VOID(fn_2_B7BB0, A(0), KR_SIZE) { kr_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_B8260, A(0), KR_SIZE) { kr_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_B8840, A(0), KR_SIZE) { kr_finalizeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_B8850, A(0), KR_SIZE) { kr_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_B8950, A(0), KR_SIZE) { kr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_B8D50, A(0), KSF_SIZE) { ksf_build(GM_PASS); }
GM_HLE_INT (fn_2_B8E50, A(0), KSF_SIZE) { ksf_create(GM_PASS); }
GM_HLE_VOID(fn_2_B8F20, A(0), KSF_SIZE) { ksf_createModel_66d0(GM_PASS); }
GM_HLE_INT (fn_2_B9050, A(0), KSF_SIZE) { o8_selftest(GM_PASS); ksf_execute(GM_PASS); }
GM_HLE_INT (fn_2_B90D0, A(0), KSF_SIZE) { ksf_preDraw(GM_PASS); }
GM_HLE_INT (fn_2_B9150, A(0), KSF_SIZE) { ksf_draw(GM_PASS); }
GM_HLE_VOID(fn_2_B9180, A(0), KSF_SIZE) { ksf_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_B9190, A(0), KSF_SIZE) { ksf_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_B91A0, A(0), KSF_SIZE) { ksf_calcModel_6950(GM_PASS); }
GM_HLE_VOID(fn_2_B9290, A(0), KSF_SIZE) { ksf_26a40(GM_PASS); }
GM_HLE_VOID(fn_2_B9300, A(0), KSF_SIZE) { ksf_26ab0(GM_PASS); }
GM_HLE_INT (fn_2_B93C0, A(0), KSF_SIZE) { ksf_26b70(GM_PASS); }
GM_HLE_VOID(fn_2_B9460, A(0), KSF_SIZE) { ksf_playSound_6c10(GM_PASS); }
GM_HLE_VOID(fn_2_B9500, A(0), KSF_SIZE) { ksf_effect_6cb0(GM_PASS); }
GM_HLE_VOID(fn_2_B95A0, A(0), KSF_SIZE) { ksf_26d50(GM_PASS); }
GM_HLE_VOID(fn_2_B95D0, A(0), KSF_SIZE) { ksf_26d80(GM_PASS); }
GM_HLE_VOID(fn_2_B9600, A(0), KSF_SIZE) { ksf_effect_6db0(GM_PASS); }
GM_HLE_INT (fn_2_B9620, A(0), KSF_SIZE) { ksf_26dd0(GM_PASS); }
GM_HLE_VOID(fn_2_B96E0, A(0), KSF_SIZE) { ksf_26e90(GM_PASS); }
GM_HLE_VOID(fn_2_B9770, A(0), KSF_SIZE) { ksf_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_B9790, A(0), KSF_SIZE) { ksf_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_B97A0, A(0), KSF_SIZE) { ksf_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_B9810, A(0), KSF_SIZE) { ksf_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_B9900, A(0), KSF_SIZE) { ksf_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_B9910, A(0), KSF_SIZE) { ksf_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_B9AF0, A(0), KSF_SIZE) { ksf_playSound_72a0(GM_PASS); }
GM_HLE_VOID(fn_2_B9B40, A(0), KSF_SIZE) { ksf_playSound_72f0(GM_PASS); }
GM_HLE_VOID(fn_2_B9B90, A(0), KSF_SIZE) { ksf_initializeState_Hit(GM_PASS); }
GM_HLE_VOID(fn_2_B9BE0, A(0), KSF_SIZE) { ksf_finalizeState_Hit(GM_PASS); }
GM_HLE_VOID(fn_2_B9BF0, A(0), KSF_SIZE) { ksf_executeState_Hit(GM_PASS); }
GM_HLE_VOID(fn_2_B9C00, A(0), KSF_SIZE) { ksf_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_B9C10, A(0), KSF_SIZE) { ksf_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_B9C20, A(0), KSF_SIZE) { ksf_executeState_Vanish(GM_PASS); }
GM_HLE_INT (fn_2_B9C30, A(0), KSF_SIZE) { ksf_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_B9D20, A(0), KSF_SIZE) { ksf_sinit(GM_PASS); }
GM_HLE_INT (fn_2_BA1E0, A(0), KTB_SIZE) { ktb_build(GM_PASS); }
GM_HLE_INT (fn_2_BA240, A(0), KTB_SIZE) { ktb_create(GM_PASS); }
GM_HLE_INT (fn_2_BA2C0, A(0), KTB_SIZE) { ktb_execute(GM_PASS); }
GM_HLE_INT (fn_2_BA310, A(0), KTB_SIZE) { ktb_draw(GM_PASS); }
GM_HLE_VOID(fn_2_BA320, A(0), KTB_SIZE) { ktb_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_BA330, A(0), KTB_SIZE) { ktb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_BA340, A(0), KTB_SIZE) { ktb_27af0(GM_PASS); }
GM_HLE_VOID(fn_2_BA410, A(0), KTB_SIZE) { ktb_27bc0(GM_PASS); }
GM_HLE_VOID(fn_2_BA480, A(0), KTB_SIZE) { ktb_27c30(GM_PASS); }
GM_HLE_INT (fn_2_BA4C0, A(0), KTB_SIZE) { ktb_27c70(GM_PASS); }
GM_HLE_VOID(fn_2_BA510, A(0), KTB_SIZE) { ktb_27cc0(GM_PASS); }
GM_HLE_VOID(fn_2_BA520, A(0), KTB_SIZE) { ktb_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_BA530, A(0), KTB_SIZE) { ktb_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_BA540, A(0), KTB_SIZE) { ktb_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_BA590, A(0), KTB_SIZE) { ktb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_BA5F0, A(0), KTB_SIZE) { ktb_sinit(GM_PASS); }
GM_HLE_INT (fn_2_BA880, A(0), KO_SIZE) { ko_build(GM_PASS); }
GM_HLE_INT (fn_2_BA990, A(0), KO_SIZE) { ko_28140(GM_PASS); }
GM_HLE_INT (fn_2_BA9A0, A(0), KO_SIZE) { ko_28150(GM_PASS); }
GM_HLE_INT (fn_2_BA9B0, A(0), KO_SIZE) { ko_create(GM_PASS); }
GM_HLE_VOID(fn_2_BAAA0, A(0), KO_SIZE) { ko_createModel_8250(GM_PASS); }
GM_HLE_VOID(fn_2_BABD0, A(0), KO_SIZE) { ko_execute(GM_PASS); }
GM_HLE_VOID(fn_2_BAC40, A(0), KO_SIZE) { ko_calcModel_83f0(GM_PASS); }
GM_HLE_INT (fn_2_BAD20, A(0), KO_SIZE) { ko_draw(GM_PASS); }
GM_HLE_VOID(fn_2_BAD70, A(0), KO_SIZE) { ko_deleteReady(GM_PASS); }
GM_HLE_VOID(fn_2_BAD80, A(0), KO_SIZE) { ko_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_BAD90, A(0), KO_SIZE) { ko_28540(GM_PASS); }
GM_HLE_VOID(fn_2_BADB0, A(0), KO_SIZE) { ko_28560(GM_PASS); }
GM_HLE_VOID(fn_2_BAF60, A(0), KO_SIZE) { ko_playSound_8710(GM_PASS); }
GM_HLE_VOID(fn_2_BB100, A(0), KO_SIZE) { ko_noop_288b0(GM_PASS); }
GM_HLE_VOID(fn_2_BB110, A(0), KO_SIZE) { ko_288c0(GM_PASS); }
GM_HLE_VOID(fn_2_BB1E0, A(0), KO_SIZE) { ko_allEnemyDeathEffSet(GM_PASS); }
GM_HLE_VOID(fn_2_BB2E0, A(0), KO_SIZE) { ko_28a90(GM_PASS); }
GM_HLE_VOID(fn_2_BB300, A(0), KO_SIZE) { ko_28ab0(GM_PASS); }
GM_HLE_VOID(fn_2_BB340, A(0), KO_SIZE) { ko_noop_28af0(GM_PASS); }
GM_HLE_VOID(fn_2_BB350, A(0), KO_SIZE) { ko_28b00(GM_PASS); }
GM_HLE_VOID(fn_2_BB4A0, A(0), KO_SIZE) { ko_28c50(GM_PASS); }
GM_HLE_VOID(fn_2_BB9F0, A(0), KO_SIZE) { ko_noop_291a0(GM_PASS); }
GM_HLE_VOID(fn_2_BBA00, A(0), KO_SIZE) { ko_291b0(GM_PASS); }
GM_HLE_VOID(fn_2_BBA70, A(0), KO_SIZE) { ko_29220(GM_PASS); }
GM_HLE_VOID(fn_2_BBBB0, A(0), KO_SIZE) { ko_noop_29360(GM_PASS); }
GM_HLE_VOID(fn_2_BBBC0, A(0), KO_SIZE) { ko_effect_9370(GM_PASS); }
GM_HLE_VOID(fn_2_BBC40, A(0), KO_SIZE) { ko_noop_293f0(GM_PASS); }
GM_HLE_VOID(fn_2_BBC50, A(0), KO_SIZE) { ko_noop_29400(GM_PASS); }
GM_HLE_INT (fn_2_BBC60, A(0), KO_SIZE) { ko_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_BBD50, A(0), KO_SIZE) { ko_sinit(GM_PASS); }
GM_HLE_INT (fn_2_BC1F0, A(0), KO_SIZE) { ko_299a0(GM_PASS); }
GM_HLE_INT (fn_2_BC200, A(0), KO_SIZE) { ko_299b0(GM_PASS); }
GM_HLE_VOID(fn_2_BC4F0, A(0), KJFCD_SIZE) { kjfcd_build(GM_PASS); }
GM_HLE_VOID(fn_2_BC520, A(0), KJFCD_SIZE) { kjfcd_ctor(GM_PASS); }
GM_HLE_INT (fn_2_BC560, A(0), KJFCD_SIZE) { kjfcd_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_BC5C0, A(0), KJFCD_SIZE) { kjfcd_29d70(GM_PASS); }
GM_HLE_INT (fn_2_BC6C0, A(0), KJFCD_SIZE) { kjfcd_execute(GM_PASS); }
GM_HLE_VOID(fn_2_BC720, A(0), KJFCD_SIZE) { kjfcd_calcModel_9ed0(GM_PASS); }
GM_HLE_VOID(fn_2_BC8F0, A(0), KJFCD_SIZE) { kjfcd_2a0a0(GM_PASS); }
GM_HLE_INT (fn_2_BC9B0, A(0), KJFCD_SIZE) { kjfcd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_BC9C0, A(0), KJFCD_SIZE) { kjfcd_setAnim_a170(GM_PASS); }
GM_HLE_VOID(fn_2_BCA50, A(0), KJFCD_SIZE) { kjfcd_noop_2a200(GM_PASS); }
GM_HLE_VOID(fn_2_BCA60, A(0), KJFCD_SIZE) { kjfcd_2a210(GM_PASS); }
GM_HLE_INT (fn_2_BCAF0, A(0), KJFCD_SIZE) { kjfcd_2a2a0(GM_PASS); }
GM_HLE_VOID(fn_2_BCB00, A(0), KJFCD_SIZE) { kjfcd_initializeState_ProvocateOnFloor(GM_PASS); }
GM_HLE_VOID(fn_2_BCBC0, A(0), KJFCD_SIZE) { kjfcd_finalizeState_ProvocateOnFloor(GM_PASS); }
GM_HLE_VOID(fn_2_BCBD0, A(0), KJFCD_SIZE) { kjfcd_executeState_ProvocateOnFloor(GM_PASS); }
GM_HLE_VOID(fn_2_BCC90, A(0), KJFCD_SIZE) { kjfcd_initializeState_JumpOnShip(GM_PASS); }
GM_HLE_VOID(fn_2_BCD30, A(0), KJFCD_SIZE) { kjfcd_finalizeState_JumpOnShip(GM_PASS); }
GM_HLE_VOID(fn_2_BCD40, A(0), KJFCD_SIZE) { kjfcd_executeState_JumpOnShip(GM_PASS); }
GM_HLE_VOID(fn_2_BD180, A(0), KJFCD_SIZE) { kjfcd_initializeState_ProvocateOnShip(GM_PASS); }
GM_HLE_VOID(fn_2_BD1C0, A(0), KJFCD_SIZE) { kjfcd_finalizeState_ProvocateOnShip(GM_PASS); }
GM_HLE_VOID(fn_2_BD1D0, A(0), KJFCD_SIZE) { kjfcd_executeState_ProvocateOnShip(GM_PASS); }
GM_HLE_VOID(fn_2_BD3F0, A(0), KJFCD_SIZE) { kjfcd_initializeState_ProvocateOnFloorLong(GM_PASS); }
GM_HLE_VOID(fn_2_BD4E0, A(0), KJFCD_SIZE) { kjfcd_finalizeState_ProvocateOnFloorLong(GM_PASS); }
GM_HLE_VOID(fn_2_BD4F0, A(0), KJFCD_SIZE) { kjfcd_executeState_ProvocateOnFloorLong(GM_PASS); }
GM_HLE_VOID(fn_2_BD6C0, A(0), KJFCD_SIZE) { kjfcd_initializeState_Angry(GM_PASS); }
GM_HLE_VOID(fn_2_BD750, A(0), KJFCD_SIZE) { kjfcd_finalizeState_Angry(GM_PASS); }
GM_HLE_VOID(fn_2_BD760, A(0), KJFCD_SIZE) { kjfcd_executeState_Angry(GM_PASS); }
GM_HLE_VOID(fn_2_BD9A0, A(0), KJFCD_SIZE) { kjfcd_initializeState_FallDown(GM_PASS); }
GM_HLE_VOID(fn_2_BDA40, A(0), KJFCD_SIZE) { kjfcd_finalizeState_FallDown(GM_PASS); }
GM_HLE_VOID(fn_2_BDA50, A(0), KJFCD_SIZE) { kjfcd_executeState_FallDown(GM_PASS); }
GM_HLE_VOID(fn_2_BDBF0, A(0), KJFCD_SIZE) { kjfcd_noop_2b3a0(GM_PASS); }
GM_HLE_VOID(fn_2_BDC00, A(0), KJFCD_SIZE) { kjfcd_noop_2b3b0(GM_PASS); }
GM_HLE_VOID(fn_2_BDC10, A(0), KJFCD_SIZE) { kjfcd_noop_2b3c0(GM_PASS); }
GM_HLE_VOID(fn_2_BDC20, A(0), KJFCD_SIZE) { kjfcd_2b3d0(GM_PASS); }
GM_HLE_VOID(fn_2_BDC40, A(0), KJFCD_SIZE) { kjfcd_2b3f0(GM_PASS); }
GM_HLE_VOID(fn_2_BDC60, A(0), KJFCD_SIZE) { kjfcd_2b410(GM_PASS); }
GM_HLE_VOID(fn_2_BDC80, A(0), KJFCD_SIZE) { kjfcd_2b430(GM_PASS); }
GM_HLE_VOID(fn_2_BDD10, A(0), KJFCD_SIZE) { kjfcd_2b4c0(GM_PASS); }
GM_HLE_VOID(fn_2_BDD30, A(0), KJFCD_SIZE) { kjfcd_2b4e0(GM_PASS); }
GM_HLE_VOID(fn_2_BDD50, A(0), KJFCD_SIZE) { kjfcd_2b500(GM_PASS); }
GM_HLE_VOID(fn_2_BDD70, A(0), KJFCD_SIZE) { kjfcd_2b520(GM_PASS); }
GM_HLE_VOID(fn_2_BDD90, A(0), KJFCD_SIZE) { kjfcd_2b540(GM_PASS); }
GM_HLE_VOID(fn_2_BDDB0, A(0), KJFCD_SIZE) { kjfcd_2b560(GM_PASS); }
GM_HLE_VOID(fn_2_BDDD0, A(0), KJFCD_SIZE) { kjfcd_noop_2b580(GM_PASS); }
GM_HLE_VOID(fn_2_BDDE0, A(0), KJFCD_SIZE) { kjfcd_noop_2b590(GM_PASS); }
GM_HLE_VOID(fn_2_BDDF0, A(0), KJFCD_SIZE) { kjfcd_noop_2b5a0(GM_PASS); }
GM_HLE_VOID(fn_2_BDE00, A(0), KJFCD_SIZE) { kjfcd_noop_2b5b0(GM_PASS); }
GM_HLE_INT (fn_2_BDE10, A(0), KJFCD_SIZE) { kjfcd_2b5c0(GM_PASS); }
GM_HLE_INT (fn_2_BDE20, A(0), KJFCD_SIZE) { kjfcd_2b5d0(GM_PASS); }
GM_HLE_INT (fn_2_BDE30, A(0), KJFCD_SIZE) { kjfcd_2b5e0(GM_PASS); }
GM_HLE_INT (fn_2_BDE40, A(0), KJFCD_SIZE) { kjfcd_2b5f0(GM_PASS); }
GM_HLE_INT (fn_2_BDE50, A(0), KJFCD_SIZE) { kjfcd_2b600(GM_PASS); }
GM_HLE_INT (fn_2_BDE60, A(0), KJFCD_SIZE) { kjfcd_2b610(GM_PASS); }
GM_HLE_VOID(fn_2_BDE70, A(0), KJFCD_SIZE) { kjfcd_noop_2b620(GM_PASS); }
GM_HLE_VOID(fn_2_BDE80, A(0), KJFCD_SIZE) { kjfcd_noop_2b630(GM_PASS); }
GM_HLE_VOID(fn_2_BDE90, A(0), KJFCD_SIZE) { kjfcd_noop_2b640(GM_PASS); }
GM_HLE_VOID(fn_2_BDEA0, A(0), KJFCD_SIZE) { kjfcd_noop_2b650(GM_PASS); }
GM_HLE_VOID(fn_2_BDEB0, A(0), KJFCD_SIZE) { kjfcd_2b660(GM_PASS); }
GM_HLE_VOID(fn_2_BDEC0, A(0), KJFCD_SIZE) { kjfcd_2b670(GM_PASS); }
GM_HLE_INT (fn_2_BDED0, A(0), KJFCD_SIZE) { kjfcd_2b680(GM_PASS); }
GM_HLE_INT (fn_2_BDEE0, A(0), KJFCD_SIZE) { kjfcd_2b690(GM_PASS); }
GM_HLE_INT (fn_2_BDEF0, A(0), KJFCD_SIZE) { kjfcd_2b6a0(GM_PASS); }
GM_HLE_VOID(fn_2_BDF00, A(0), KJFCD_SIZE) { kjfcd_noop_2b6b0(GM_PASS); }
GM_HLE_VOID(fn_2_BDF10, A(0), KJFCD_SIZE) { kjfcd_noop_2b6c0(GM_PASS); }
GM_HLE_INT (fn_2_BDF20, A(0), KJFCD_SIZE) { kjfcd_2b6d0(GM_PASS); }
GM_HLE_INT (fn_2_BDF30, A(0), KJFCD_SIZE) { kjfcd_2b6e0(GM_PASS); }
GM_HLE_INT (fn_2_BDF40, A(0), KJFCD_SIZE) { kjfcd_2b6f0(GM_PASS); }
GM_HLE_VOID(fn_2_BDF70, A(0), KJFCD_SIZE) { kjfcd_noop_2b720(GM_PASS); }
GM_HLE_INT (fn_2_BDF80, A(0), KJFCD_SIZE) { kjfcd_2b730(GM_PASS); }
GM_HLE_INT (fn_2_BDF90, A(0), KJFCD_SIZE) { kjfcd_2b740(GM_PASS); }
GM_HLE_VOID(fn_2_BDFA0, A(0), KJFCD_SIZE) { kjfcd_2b750(GM_PASS); }
GM_HLE_VOID(fn_2_BDFC0, A(0), KJFCD_SIZE) { kjfcd_2b770(GM_PASS); }
GM_HLE_VOID(fn_2_BDFD0, A(0), KJFCD_SIZE) { kjfcd_noop_2b780(GM_PASS); }
GM_HLE_INT (fn_2_BDFE0, A(0), KJFCD_SIZE) { kjfcd_2b790(GM_PASS); }
GM_HLE_VOID(fn_2_BDFF0, A(0), KJFCD_SIZE) { kjfcd_2b7a0(GM_PASS); }
GM_HLE_VOID(fn_2_BE014, A(0), KJFCD_SIZE) { kjfcd_noop_2b7c4(GM_PASS); }
GM_HLE_VOID(fn_2_BE020, A(0), KJFCD_SIZE) { kjfcd_2b7d0(GM_PASS); }
GM_HLE_VOID(fn_2_BE03C, A(0), KJFCD_SIZE) { kjfcd_noop_2b7ec(GM_PASS); }
GM_HLE_INT (fn_2_BE040, A(0), KJFCD_SIZE) { kjfcd_2b7f0(GM_PASS); }
GM_HLE_INT (fn_2_BE0A0, A(0), KJFCD_SIZE) { kjfcd_2b850(GM_PASS); }
GM_HLE_INT (fn_2_BE0B0, A(0), KJFCD_SIZE) { kjfcd_2b860(GM_PASS); }
GM_HLE_INT (fn_2_BE0C0, A(0), KJFCD_SIZE) { kjfcd_2b870(GM_PASS); }
GM_HLE_VOID(fn_2_BE0D0, A(0), KJFCD_SIZE) { kjfcd_sinit(GM_PASS); }
GM_HLE_INT (fn_2_BE720, A(0), KJFCD_SIZE) { kjfcd_2bed0(GM_PASS); }
GM_HLE_VOID(fn_2_BEA10, A(0), KSFAD_SIZE) { ksfad_build(GM_PASS); }
GM_HLE_INT (fn_2_BEA40, A(0), KSFAD_SIZE) { ksfad_ctor(GM_PASS); }
GM_HLE_INT (fn_2_BEC20, A(0), KSFAD_SIZE) { ksfad_dtor(GM_PASS); }
GM_HLE_INT (fn_2_BED40, A(0), KSFAD_SIZE) { ksfad_execute(GM_PASS); }
GM_HLE_INT (fn_2_BED90, A(0), KSFAD_SIZE) { ksfad_create(GM_PASS); }
GM_HLE_VOID(fn_2_BEE10, A(0), KSFAD_SIZE) { ksfad_calcModel_c5c0(GM_PASS); }
GM_HLE_VOID(fn_2_BEEB0, A(0), KSFAD_SIZE) { ksfad_createModel_c660(GM_PASS); }
GM_HLE_INT (fn_2_BEF60, A(0), KSFAD_SIZE) { ksfad_2c710(GM_PASS); }
GM_HLE_INT (fn_2_BF040, A(0), KSFAD_SIZE) { ksfad_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_BF070, A(0), KSFAD_SIZE) { ksfad_draw(GM_PASS); }
GM_HLE_VOID(fn_2_BF0A0, A(0), KSFAD_SIZE) { ksfad_2c850(GM_PASS); }
GM_HLE_VOID(fn_2_BF1A0, A(0), KSFAD_SIZE) { ksfad_initializeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_BF210, A(0), KSFAD_SIZE) { ksfad_finalizeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_BF220, A(0), KSFAD_SIZE) { ksfad_executeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_BF280, A(0), KSFAD_SIZE) { ksfad_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_BF510, A(0), KSFCD_SIZE) { ksfcd_build(GM_PASS); }
GM_HLE_INT (fn_2_BF540, A(0), KSFCD_SIZE) { ksfcd_2ccf0(GM_PASS); }
GM_HLE_INT (fn_2_BF550, A(0), KSFCD_SIZE) { ksfcd_2cd00(GM_PASS); }
GM_HLE_INT (fn_2_BF560, A(0), KSFCD_SIZE) { ksfcd_ctor(GM_PASS); }
GM_HLE_INT (fn_2_BF7A0, A(0), KSFCD_SIZE) { ksfcd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_BF9E0, A(0), KSFCD_SIZE) { ksfcd_create(GM_PASS); }
GM_HLE_VOID(fn_2_BFA60, A(0), KSFCD_SIZE) { ksfcd_createModel_d210(GM_PASS); }
GM_HLE_INT (fn_2_BFB50, A(0), KSFCD_SIZE) { ksfcd_2d300(GM_PASS); }
GM_HLE_INT (fn_2_BFBE0, A(0), KSFCD_SIZE) { ksfcd_execute(GM_PASS); }
GM_HLE_VOID(fn_2_BFC30, A(0), KSFCD_SIZE) { ksfcd_calcModel_d3e0(GM_PASS); }
GM_HLE_VOID(fn_2_BFCD0, A(0), KSFCD_SIZE) { ksfcd_2d480(GM_PASS); }
GM_HLE_VOID(fn_2_BFD40, A(0), KSFCD_SIZE) { ksfcd_2d4f0(GM_PASS); }
GM_HLE_INT (fn_2_BFDB0, A(0), KSFCD_SIZE) { ksfcd_draw(GM_PASS); }
GM_HLE_VOID(fn_2_BFDE0, A(0), KSFCD_SIZE) { ksfcd_2d590(GM_PASS); }
GM_HLE_VOID(fn_2_BFEF0, A(0), KSFCD_SIZE) { ksfcd_2d6a0(GM_PASS); }
GM_HLE_INT (fn_2_C0100, A(0), KSFCD_SIZE) { ksfcd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_C0110, A(0), KSFCD_SIZE) { ksfcd_setAnim_d8c0(GM_PASS); }
GM_HLE_VOID(fn_2_C01C0, A(0), KSFCD_SIZE) { ksfcd_noop_2d970(GM_PASS); }
GM_HLE_VOID(fn_2_C01D0, A(0), KSFCD_SIZE) { ksfcd_2d980(GM_PASS); }
GM_HLE_VOID(fn_2_C0290, A(0), KSFCD_SIZE) { ksfcd_2da40(GM_PASS); }
GM_HLE_VOID(fn_2_C0350, A(0), KSFCD_SIZE) { ksfcd_noop_2db00(GM_PASS); }
GM_HLE_VOID(fn_2_C0360, A(0), KSFCD_SIZE) { ksfcd_2db10(GM_PASS); }
GM_HLE_VOID(fn_2_C04D0, A(0), KSFCD_SIZE) { ksfcd_sinit(GM_PASS); }
GM_HLE_INT (fn_2_C0A50, A(0), LA_SIZE) { la_build(GM_PASS); }
GM_HLE_INT (fn_2_C0B10, A(0), LA_SIZE) { la_stateIf50E8_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C0B50, A(0), LA_SIZE) { la_mvt5110_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C0BB0, A(0), LA_SIZE) { la_mvt5100_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_C0C20, A(0), LA_SIZE) { la_2e3d0(GM_PASS); }
GM_HLE_VOID(fn_2_C0CF0, A(0), LA_SIZE) { la_createModel_e4a0(GM_PASS); }
GM_HLE_INT (fn_2_C0DB0, A(0), LA_SIZE) { la_2e560(GM_PASS); }
GM_HLE_VOID(fn_2_C0DE0, A(0), LA_SIZE) { la_2e590(GM_PASS); }
GM_HLE_VOID(fn_2_C0F00, A(0), LA_SIZE) { la_2e6b0(GM_PASS); }
GM_HLE_VOID(fn_2_C0F20, A(0), LA_SIZE) { la_2e6d0(GM_PASS); }
GM_HLE_VOID(fn_2_C11D0, A(0), LA_SIZE) { la_2e980(GM_PASS); }
GM_HLE_INT (fn_2_C1290, A(0), LA_SIZE) { la_create(GM_PASS); }
GM_HLE_INT (fn_2_C1380, A(0), LA_SIZE) { la_execute(GM_PASS); }
GM_HLE_INT (fn_2_C1480, A(0), LA_SIZE) { la_draw(GM_PASS); }
GM_HLE_INT (fn_2_C14F0, A(0), LA_SIZE) { la_mvt5100_C(GM_PASS); }
GM_HLE_INT (fn_2_C1500, A(0), LA_SIZE) { la_mvt5110_C(GM_PASS); }
GM_HLE_INT (fn_2_C1510, A(0), LA_SIZE) { la_dtor(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj08)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-08.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O8_SCRATCH          0x80380000u
#define O8_SCRATCH_LEN      0x2000
#define O8_S_PTR            (O8_SCRATCH + 0x1FF0)
#define O8_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O8_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O8_LOWMEM_LEN       0x20000
static const gm_test_t o8_tests[] = {
    GM_TEST(fn_2_B28A0, 0, "ii"), GM_TEST(fn_2_B2A60, 0, "i"), GM_TEST(fn_2_B2A80, 0, ""), GM_TEST(fn_2_B2CC0, 0, ""),
    GM_TEST(fn_2_B2DE0, 0, ""), GM_TEST(fn_2_B2DF0, 0, ""), GM_TEST(fn_2_B3400, 0, ""), GM_TEST(fn_2_B4120, 0, ""),
    GM_TEST(fn_2_B4130, 0, ""), GM_TEST(fn_2_B4160, 0, ""), GM_TEST(fn_2_B4170, 0, ""), GM_TEST(fn_2_B4190, 0, ""),
    GM_TEST(fn_2_B41A0, 0, ""), GM_TEST(fn_2_B4C50, 0, ""), GM_TEST(fn_2_B4C60, 0, ""), GM_TEST(fn_2_B4C70, 0, ""),
    GM_TEST(fn_2_B4C80, 0, ""), GM_TEST(fn_2_B4C90, 0, ""), GM_TEST(fn_2_B4CE0, 0, "i"), GM_TEST(fn_2_B4D50, 0, ""),
    GM_TEST(fn_2_B4D60, 0, ""), GM_TEST(fn_2_B4D70, 0, ""), GM_TEST(fn_2_B4D80, 0, ""), GM_TEST(fn_2_B4D90, 0, ""),
    GM_TEST(fn_2_B4DA0, 0, ""), GM_TEST(fn_2_B4E10, 0, ""), GM_TEST(fn_2_B4E20, 0, ""), GM_TEST(fn_2_B4E60, 0, ""),
    GM_TEST(fn_2_B4F40, 0, ""), GM_TEST(fn_2_B5050, 0, ""), GM_TEST(fn_2_B5B30, 0, ""), GM_TEST(fn_2_B5CD0, 0, ""),
    GM_TEST(fn_2_B60B0, 0, ""), GM_TEST(fn_2_B6340, 0, ""), GM_TEST(fn_2_B6420, 0, ""), GM_TEST(fn_2_B6430, 0, ""),
    GM_TEST(fn_2_B76B0, 0, "i"), GM_TEST(fn_2_B76E0, 0, "i"), GM_TEST(fn_2_B7710, 0, "i"), GM_TEST(fn_2_B7740, 0, "i"),
    GM_TEST(fn_2_B7920, 0, "i"), GM_TEST(fn_2_B79A0, 0, ""), GM_TEST(fn_2_B7A30, 0, ""), GM_TEST(fn_2_B7A40, 0, ""),
    GM_TEST(fn_2_B8840, 0, ""), GM_TEST(fn_2_B9180, 0, ""), GM_TEST(fn_2_B9190, 0, ""), GM_TEST(fn_2_B9770, 0, "i"),
    GM_TEST(fn_2_B9790, 0, ""), GM_TEST(fn_2_B9900, 0, ""), GM_TEST(fn_2_B9BE0, 0, ""), GM_TEST(fn_2_B9BF0, 0, ""),
    GM_TEST(fn_2_B9C10, 0, ""), GM_TEST(fn_2_B9C20, 0, ""), GM_TEST(fn_2_BA310, 0, ""), GM_TEST(fn_2_BA320, 0, ""),
    GM_TEST(fn_2_BA330, 0, ""), GM_TEST(fn_2_BA530, 0, ""), GM_TEST(fn_2_BA990, 0, ""), GM_TEST(fn_2_BA9A0, 0, ""),
    GM_TEST(fn_2_BB100, 0, ""), GM_TEST(fn_2_BB2E0, 0, "i"), GM_TEST(fn_2_BB340, 0, ""), GM_TEST(fn_2_BB9F0, 0, ""),
    GM_TEST(fn_2_BBBB0, 0, ""), GM_TEST(fn_2_BBC40, 0, ""), GM_TEST(fn_2_BBC50, 0, ""), GM_TEST(fn_2_BC1F0, 0, ""),
    GM_TEST(fn_2_BC200, 0, ""), GM_TEST(fn_2_BC9B0, 0, ""), GM_TEST(fn_2_BCA50, 0, ""), GM_TEST(fn_2_BCAF0, 0, ""),
    GM_TEST(fn_2_BCBC0, 0, ""), GM_TEST(fn_2_BCD30, 0, ""), GM_TEST(fn_2_BD1C0, 0, ""), GM_TEST(fn_2_BD4E0, 0, ""),
    GM_TEST(fn_2_BD750, 0, ""), GM_TEST(fn_2_BDA40, 0, ""), GM_TEST(fn_2_BDBF0, 0, ""), GM_TEST(fn_2_BDC00, 0, ""),
    GM_TEST(fn_2_BDC10, 0, ""), GM_TEST(fn_2_BDDD0, 0, ""), GM_TEST(fn_2_BDDE0, 0, ""), GM_TEST(fn_2_BDDF0, 0, ""),
    GM_TEST(fn_2_BDE00, 0, ""), GM_TEST(fn_2_BDE10, 0, ""), GM_TEST(fn_2_BDE20, 0, ""), GM_TEST(fn_2_BDE30, 0, ""),
    GM_TEST(fn_2_BDE40, 0, ""), GM_TEST(fn_2_BDE50, 0, ""), GM_TEST(fn_2_BDE60, 0, ""), GM_TEST(fn_2_BDE70, 0, ""),
    GM_TEST(fn_2_BDE80, 0, ""), GM_TEST(fn_2_BDE90, 0, ""), GM_TEST(fn_2_BDEA0, 0, ""), GM_TEST(fn_2_BDED0, 0, ""),
    GM_TEST(fn_2_BDEE0, 0, ""), GM_TEST(fn_2_BDEF0, 0, ""), GM_TEST(fn_2_BDF00, 0, ""), GM_TEST(fn_2_BDF10, 0, ""),
    GM_TEST(fn_2_BDF20, 0, ""), GM_TEST(fn_2_BDF30, 0, ""), GM_TEST(fn_2_BDF70, 0, ""), GM_TEST(fn_2_BDF80, 0, ""),
    GM_TEST(fn_2_BDF90, 0, ""), GM_TEST(fn_2_BDFA0, 0, "ii"), GM_TEST(fn_2_BDFC0, 0, ""), GM_TEST(fn_2_BDFD0, 0, ""),
    GM_TEST(fn_2_BDFE0, 0, ""), GM_TEST(fn_2_BE014, 0, ""), GM_TEST(fn_2_BE03C, 0, ""), GM_TEST(fn_2_BE0A0, 0, ""),
    GM_TEST(fn_2_BE0B0, 0, ""), GM_TEST(fn_2_BE0C0, 0, ""), GM_TEST(fn_2_BE720, 0, ""), GM_TEST(fn_2_BF210, 0, ""),
    GM_TEST(fn_2_BF540, 0, ""), GM_TEST(fn_2_BF550, 0, ""), GM_TEST(fn_2_C0100, 0, ""), GM_TEST(fn_2_C01C0, 0, ""),
    GM_TEST(fn_2_C0350, 0, ""), GM_TEST(fn_2_C14F0, 0, ""), GM_TEST(fn_2_C1500, 0, ""),
};
static void o8_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O8_SCRATCH_LEN; a += 4)
        gm_set_u32(O8_SCRATCH + a, gm_rand() % 2 ? O8_SCRATCH + (gm_rand() % O8_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o8_arg(char k) {
    if (k == 'P') return O8_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o8_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj08")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O8_SCRATCH, O8_SCRATCH_LEN, O8_LOWMEM, O8_LOWMEM_LEN };
    const gm_selftest_t t = { "obj08", o8_tests, (int)(sizeof o8_tests / sizeof *o8_tests), 300, r, 2, o8_randomize, o8_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
