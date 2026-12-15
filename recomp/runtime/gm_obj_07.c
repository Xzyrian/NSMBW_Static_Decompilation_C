/* gm_obj_07.c - d_basesNP's stage-object units (linked 0x8080EC50-0x8081FDBF), the profiles built
 * at 0x8080EC50-0x8081EB90: daJrClownForJrCDemo_c (JR_CLOWN_FOR_JR_C_DEMO), daJrClownForPlayer_c
 * (JR_CLOWN_FOR_PLAYER), daJrFire_c (JR_FIRE), daJrFloorFireMgr_c (JR_FLOOR_FIRE_MGR),
 * daJrFloorFire_c (JR_FLOOR_FIRE), daKameckForAirshipDemo_c (KAMECK_FOR_AIRSHIP_DEMO),
 * daKameckForCastleDemo_c (KAMECK_FOR_CASTLE_DEMO), daKameckMagic_c (KAMECK_MAGIC),
 * daKanbanArrow_c (AC_KANBAN_ARROW), daKatamukiyuka_c (KATAMUKIYUKA), daKawanagare_c (KAWANAGARE),
 * daKazanMgr_c (KAZAN_MGR), daKazanRock_c (KAZAN_ROCK): the game's own code (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_obj-07.md). Functions that were in gm_bs_bases.c (the
 * module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daJrFloorFireMgr_c, daJrFloorFire_c, daKawanagare_c); the virtuals by their vtable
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

#define JCFJCD_SIZE         3560        /* daJrClownForJrCDemo_c */
#define JCFP_SIZE           4048        /* daJrClownForPlayer_c */
#define JF_SIZE             1848        /* daJrFire_c */
#define JFFM_SIZE           1520        /* daJrFloorFireMgr_c */
#define JFF_SIZE            1936        /* daJrFloorFire_c */
#define KFAD_SIZE           2144        /* daKameckForAirshipDemo_c */
#define KFCD_SIZE           2408        /* daKameckForCastleDemo_c */
#define KM_SIZE             1760        /* daKameckMagic_c */
#define KA_SIZE             1136        /* daKanbanArrow_c */
#define KAT_SIZE            1176        /* daKatamukiyuka_c */
#define KAW_SIZE            920         /* daKawanagare_c */
#define KAM_SIZE            1008        /* daKazanMgr_c */
#define KR_SIZE             1152        /* daKazanRock_c */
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
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
#define AC_VISIBLE          292         /* dBaseActor_c: bool mVisible (NSMBW-Decomp's member order) */
#define JFFM_STATE          980         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
/* the constants (r2), addresses and fields the bodies use */
#define ACTORMNG_P          0x80429D40u /* dActorMng_c::m_instance */
#define CD_P                0x80429E98u /* dCd_c::m_instance */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_802F8FF0          0x802F8FF0u /* (by use) */
#define D_8030EBB8          0x8030EBB8u /* (by use) */
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80350068          0x80350068u /* (by use) */
#define D_80357DDC          0x80357DDCu /* (by use) */
#define D_80357E5C          0x80357E5Cu /* (by use) */
#define D_80357E9C          0x80357E9Cu /* (by use) */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_80424594          0x80424594u /* (by use) */
#define D_804245AC          0x804245ACu /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042AE10          0x8042AE10u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8076F390          0x8076F390u /* (by use) */
#define D_8076F520          0x8076F520u /* (by use) */
#define D_807F31E0          0x807F31E0u /* (by use) */
#define D_807F3230          0x807F3230u /* (by use) */
#define D_8080F5D0          0x8080F5D0u /* (by use) */
#define D_80815840          0x80815840u /* (by use) */
#define D_808158A0          0x808158A0u /* (by use) */
#define D_80816A60          0x80816A60u /* (by use) */
#define D_8081CDD0          0x8081CDD0u /* (by use) */
#define EFFACTORMNG_P       0x80429EE8u /* dEffActorMng_c::m_instance */
#define FN_JCFJCD_F550      0x8080F550u /* jcfjcd_f550 (a function pointer) */
#define FN_JCFP_10330       0x80810330u /* jcfp_10330 (a function pointer) */
#define FN_JFF_16220        0x80816220u /* jff_16220 (a function pointer) */
#define FN_JF_13AE0         0x80813AE0u /* jf_13ae0 (a function pointer) */
#define FN_KFCD_18F50       0x80818F50u /* kfcd_18f50 (a function pointer) */
#define FN_KFCD_18F70       0x80818F70u /* kfcd_18f70 (a function pointer) */
#define FORCE_LIST_DTOR     0x80776060u /* dWmLib::ForceInCourseList_t::~ForceInCourseList_t, the COLLECTION_COIN unit's copy (gm_coin_course.c) */
#define F_0                 0x80937A20u /* 0f */
#define F_0_00390625        0x80937AECu /* 0.00390625f */
#define F_0_00390625_7CAC   0x80937CACu /* 0.00390625f */
#define F_0_15              0x80937A80u /* 0.15f */
#define F_0_3               0x80937B6Cu /* 0.3f */
#define F_0_5               0x80937920u /* 0.5f */
#define F_0_5_7A6C          0x80937A6Cu /* 0.5f */
#define F_0_5_7AF0          0x80937AF0u /* 0.5f */
#define F_0_5_7B60          0x80937B60u /* 0.5f */
#define F_0_7AE4            0x80937AE4u /* 0f */
#define F_0_7B70            0x80937B70u /* 0f */
#define F_0_7BA4            0x80937BA4u /* 0f */
#define F_0_7C30            0x80937C30u /* 0f */
#define F_0_7CB0            0x80937CB0u /* 0f */
#define F_0_7FDC            0x80937FDCu /* 0f */
#define F_1                 0x80937A28u /* 1f */
#define F_14                0x80937A50u /* 14f */
#define F_14_7A48           0x80937A48u /* 14f */
#define F_16                0x80937BB4u /* 16f */
#define F_16_7F58           0x80937F58u /* 16f */
#define F_1_7AE8            0x80937AE8u /* 1f */
#define F_1_7BBC            0x80937BBCu /* 1f */
#define F_1_7C2C            0x80937C2Cu /* 1f */
#define F_1_7CA8            0x80937CA8u /* 1f */
#define F_1_7CB8            0x80937CB8u /* 1f */
#define F_1_7CCC            0x80937CCCu /* 1f */
#define F_2                 0x80937A0Cu /* 2f */
#define F_224               0x80937B64u /* 224f */
#define F_24                0x80937C38u /* 24f */
#define F_25                0x80937AD8u /* 25f */
#define F_285               0x80937C34u /* 285f */
#define F_32                0x80937F60u /* 32f */
#define F_32_7FD8           0x80937FD8u /* 32f */
#define F_4                 0x80937A4Cu /* 4f */
#define F_448               0x80937B50u /* 448f */
#define F_5                 0x80937A10u /* 5f */
#define F_6                 0x80937A24u /* 6f */
#define F_M0_4              0x80937A88u /* -0.4f */
#define F_M1                0x80937A2Cu /* -1f */
#define F_M8                0x80937FC0u /* -8f */
#define GAMEKEY_P           0x80429F50u /* dGameKey_c::m_instance */
#define JCFJCD_BSS_9454     0x80999454u /* (daJrClownForJrCDemo_c's bss, by use) */
#define JCFJCD_BSS_9850     0x80999850u /* (daJrClownForJrCDemo_c's bss, by use) */
#define JCFJCD_DATA_F900    0x8095F900u /* (daJrClownForJrCDemo_c's data, by use) */
#define JCFJCD_DATA_F910    0x8095F910u /* (daJrClownForJrCDemo_c's data, by use) */
#define JCFJCD_DATA_F940    0x8095F940u /* (daJrClownForJrCDemo_c's data, by use) */
#define JCFJCD_DATA_F958    0x8095F958u /* (daJrClownForJrCDemo_c's data, by use) */
#define JCFJCD_DATA_FD78    0x8095FD78u /* (daJrClownForJrCDemo_c's data, by use) */
#define JCFJCD_RO_7910      0x80937910u /* (daJrClownForJrCDemo_c's rodata, by use) */
#define JCFJCD_SID_DEMOWAIT 0x8099986Cu /* daJrClownForJrCDemo_c StateID_DemoWait (sFStateID_c, its static init) */
#define JCFJCD_VTABLE       0x8095F970u /* daJrClownForJrCDemo_c's vtable */
#define JCFP_BSS_98A0       0x809998A0u /* (daJrClownForPlayer_c's bss, by use) */
#define JCFP_DATA_050C      0x8096050Cu /* (daJrClownForPlayer_c's data, by use) */
#define JCFP_DATA_0540      0x80960540u /* (daJrClownForPlayer_c's data, by use) */
#define JCFP_DATA_FDD0      0x8094FDD0u /* (daJrClownForPlayer_c's data, by use) */
#define JCFP_DATA_FDEC      0x8095FDECu /* (daJrClownForPlayer_c's data, by use) */
#define JCFP_DATA_FE78      0x8095FE78u /* (daJrClownForPlayer_c's data, by use) */
#define JCFP_DATA_FECC      0x8095FECCu /* (daJrClownForPlayer_c's data, by use) */
#define JCFP_DATA_FEE4      0x8095FEE4u /* (daJrClownForPlayer_c's data, by use) */
#define JCFP_DATA_FEF8      0x8095FEF8u /* (daJrClownForPlayer_c's data, by use) */
#define JCFP_MEMBER_VT_02B0 0x809602B0u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define JCFP_PROFILE        0x8095FDE0u /* the profile JR_CLOWN_FOR_PLAYER (its build first) and the unit's data after it */
#define JCFP_RO_7968        0x80937968u /* (daJrClownForPlayer_c's rodata, by use) */
#define JCFP_SID_DEMOWAIT   0x809998ACu /* daJrClownForPlayer_c StateID_DemoWait (sFStateID_c, its static init) */
#define JCFP_SID_DRONE      0x80999930u /* daJrClownForPlayer_c StateID_Drone (sFStateID_c, its static init) */
#define JCFP_SID_ENDDEMO    0x809999B0u /* daJrClownForPlayer_c StateID_EndDemo (sFStateID_c, its static init) */
#define JCFP_SID_MOVE       0x809998ECu /* daJrClownForPlayer_c StateID_Move (sFStateID_c, its static init) */
#define JFFM_PROFILE        0x809608A8u /* the profile JR_FLOOR_FIRE_MGR (its build first) and the unit's data after it */
#define JFFM_VTABLE         0x80960B98u /* daJrFloorFireMgr_c's vtable */
#define JFF_BSS_9A60        0x80999A60u /* (daJrFloorFire_c's bss, by use) */
#define JFF_DATA_08D0       0x809608D0u /* (daJrFloorFire_c's data, by use) */
#define JFF_DATA_08F0       0x809608F0u /* (daJrFloorFire_c's data, by use) */
#define JFF_DATA_0900       0x80960900u /* (daJrFloorFire_c's data, by use) */
#define JFF_DATA_0EE0       0x80960EE0u /* (daJrFloorFire_c's data, by use) */
#define JFF_DATA_0F14       0x80960F14u /* (daJrFloorFire_c's data, by use) */
#define JFF_DATA_B638       0x8095B638u /* (daJrFloorFire_c's data, by use) */
#define JFF_DATA_B678       0x8095B678u /* (daJrFloorFire_c's data, by use) */
#define JFF_DATA_B6B8       0x8095B6B8u /* (daJrFloorFire_c's data, by use) */
#define JFF_DATA_B6E8       0x8095B6E8u /* (daJrFloorFire_c's data, by use) */
#define JFF_DATA_B718       0x8095B718u /* (daJrFloorFire_c's data, by use) */
#define JFF_DATA_B730       0x8095B730u /* (daJrFloorFire_c's data, by use) */
#define JFF_RO_7B00         0x80937B00u /* (daJrFloorFire_c's rodata, by use) */
#define JFF_RO_7B28         0x80937B28u /* (daJrFloorFire_c's rodata, by use) */
#define JFF_SID_BURN        0x80999AB0u /* daJrFloorFire_c StateID_Burn (sFStateID_c, its static init) */
#define JFF_SID_IDLE        0x80999A70u /* daJrFloorFire_c StateID_Idle (sFStateID_c, its static init) */
#define JFF_SID_VANISH      0x80999AF0u /* daJrFloorFire_c StateID_Vanish (sFStateID_c, its static init) */
#define JFF_VTABLE          0x80960918u /* daJrFloorFire_c's vtable */
#define JF_BSS_99E0         0x809999E0u /* (daJrFire_c's bss, by use) */
#define JF_BSS_AA6C         0x8099AA6Cu /* (daJrFire_c's bss, by use) */
#define JF_BSS_AAEC         0x8099AAECu /* (daJrFire_c's bss, by use) */
#define JF_DATA_05B0        0x809605B0u /* (daJrFire_c's data, by use) */
#define JF_DATA_05C0        0x809605C0u /* (daJrFire_c's data, by use) */
#define JF_DATA_05D4        0x809605D4u /* (daJrFire_c's data, by use) */
#define JF_DATA_083C        0x8096083Cu /* (daJrFire_c's data, by use) */
#define JF_DATA_0870        0x80960870u /* (daJrFire_c's data, by use) */
#define JF_DATA_5418        0x80965418u /* (daJrFire_c's data, by use) */
#define JF_DATA_B7D4        0x8095B7D4u /* (daJrFire_c's data, by use) */
#define JF_MEMBER_VT_0758   0x80960758u /* a member's vtable (its destructor, then 7 of this unit's functions) (by use) */
#define JF_MEMBER_VT_0780   0x80960780u /* a member's vtable (its destructor, then 4 of this unit's functions) (by use) */
#define JF_PROFILE          0x80960578u /* the profile JR_FIRE (its build first) and the unit's data after it */
#define JF_RO_7AD8          0x80937AD8u /* (daJrFire_c's rodata, by use) */
#define JF_SID_BURNFLOOR    0x809999F0u /* daJrFire_c StateID_BurnFloor (sFStateID_c, its static init) */
#define JF_VTABLE           0x809605E8u /* daJrFire_c's vtable */
#define KAM_BSS_9E20        0x80999E20u /* (daKazanMgr_c's bss, by use) */
#define KAM_DATA_26B0       0x809626B0u /* (daKazanMgr_c's data, by use) */
#define KAM_PROFILE         0x809623E8u /* the profile KAZAN_MGR (its build first) and the unit's data after it */
#define KAM_RO_7CF8         0x80937CF8u /* (daKazanMgr_c's rodata, by use) */
#define KAM_RO_7D28         0x80937D28u /* (daKazanMgr_c's rodata, by use) */
#define KAM_RO_7E90         0x80937E90u /* (daKazanMgr_c's rodata, by use) */
#define KAM_SID_MAKE        0x80999F30u /* daKazanMgr_c StateID_Make (sFStateID_c, its static init) */
#define KAM_SID_READY       0x80999E30u /* daKazanMgr_c StateID_Ready (sFStateID_c, its static init) */
#define KAM_SID_USUALMAKE   0x80999FB0u /* daKazanMgr_c StateID_UsualMake (sFStateID_c, its static init) */
#define KAM_SID_USUALWAIT   0x80999F70u /* daKazanMgr_c StateID_UsualWait (sFStateID_c, its static init) */
#define KAM_SID_VOLCANO     0x80999EB0u /* daKazanMgr_c StateID_Volcano (sFStateID_c, its static init) */
#define KAM_SID_VOLCANOED   0x80999EF0u /* daKazanMgr_c StateID_VolcanoEd (sFStateID_c, its static init) */
#define KAM_SID_WAIT        0x80999E70u /* daKazanMgr_c StateID_Wait (sFStateID_c, its static init) */
#define KAM_VTABLE          0x809623F8u /* daKazanMgr_c's vtable */
#define KAT_BSS_9DA0        0x80999DA0u /* (daKatamukiyuka_c's bss, by use) */
#define KAT_DATA_2134       0x80962134u /* (daKatamukiyuka_c's data, by use) */
#define KAT_DATA_2150       0x80962150u /* (daKatamukiyuka_c's data, by use) */
#define KAT_DATA_22D4       0x809622D4u /* (daKatamukiyuka_c's data, by use) */
#define KAT_PROFILE         0x80962100u /* the profile KATAMUKIYUKA (its build first) and the unit's data after it */
#define KAT_RO_7CD8         0x80937CD8u /* (daKatamukiyuka_c's rodata, by use) */
#define KAT_SID_MOVE        0x80999DF0u /* daKatamukiyuka_c StateID_Move (sFStateID_c, its static init) */
#define KAT_SID_SEARCH      0x80999DB0u /* daKatamukiyuka_c StateID_Search (sFStateID_c, its static init) */
#define KAT_VTABLE          0x80962168u /* daKatamukiyuka_c's vtable */
#define KAW_VTABLE          0x80962314u /* daKawanagare_c's vtable */
#define KA_BSS_9D60         0x80999D60u /* (daKanbanArrow_c's bss, by use) */
#define KA_DATA_1528        0x80951528u /* (daKanbanArrow_c's data, by use) */
#define KA_DATA_1F5C        0x80961F5Cu /* (daKanbanArrow_c's data, by use) */
#define KA_DATA_20CC        0x809620CCu /* (daKanbanArrow_c's data, by use) */
#define KA_PROFILE          0x80961F50u /* the profile AC_KANBAN_ARROW (its build first) and the unit's data after it */
#define KA_RO_7CC0          0x80937CC0u /* (daKanbanArrow_c's rodata, by use) */
#define KA_SID_WAIT         0x80999D70u /* daKanbanArrow_c StateID_Wait (sFStateID_c, its static init) */
#define KA_VTABLE           0x80961F90u /* daKanbanArrow_c's vtable */
#define KFAD_BSS_9B20       0x80999B20u /* (daKameckForAirshipDemo_c's bss, by use) */
#define KFAD_DATA_0F70      0x80960F70u /* (daKameckForAirshipDemo_c's data, by use) */
#define KFAD_DATA_0F90      0x80960F90u /* (daKameckForAirshipDemo_c's data, by use) */
#define KFAD_DATA_0FD8      0x80960FD8u /* (daKameckForAirshipDemo_c's data, by use) */
#define KFAD_DATA_1000      0x80961000u /* (daKameckForAirshipDemo_c's data, by use) */
#define KFAD_DATA_102C      0x8096102Cu /* (daKameckForAirshipDemo_c's data, by use) */
#define KFAD_DATA_1048      0x80961048u /* (daKameckForAirshipDemo_c's data, by use) */
#define KFAD_DATA_104C      0x8096104Cu /* (daKameckForAirshipDemo_c's data, by use) */
#define KFAD_DATA_1528      0x80951528u /* (daKameckForAirshipDemo_c's data, by use) */
#define KFAD_DATA_1560      0x80961560u /* (daKameckForAirshipDemo_c's data, by use) */
#define KFAD_DATA_B628      0x8095B628u /* (daKameckForAirshipDemo_c's data, by use) */
#define KFAD_DATA_FDD0      0x8094FDD0u /* (daKameckForAirshipDemo_c's data, by use) */
#define KFAD_PROFILE        0x80960F48u /* the profile KAMECK_FOR_AIRSHIP_DEMO (its build first) and the unit's data after it */
#define KFAD_RO_7B78        0x80937B78u /* (daKameckForAirshipDemo_c's rodata, by use) */
#define KFAD_SID_DEMO1BEGIN 0x80999B6Cu /* daKameckForAirshipDemo_c StateID_Demo1Begin (sFStateID_c, its static init) */
#define KFAD_SID_DEMO1MAGIC 0x80999BACu /* daKameckForAirshipDemo_c StateID_Demo1Magic (sFStateID_c, its static init) */
#define KFAD_SID_DEMO2BEGIN 0x80999BECu /* daKameckForAirshipDemo_c StateID_Demo2Begin (sFStateID_c, its static init) */
#define KFAD_SID_DEMOWAIT   0x80999B2Cu /* daKameckForAirshipDemo_c StateID_DemoWait (sFStateID_c, its static init) */
#define KFAD_VTABLE         0x80961058u /* daKameckForAirshipDemo_c's vtable */
#define KFCD_BSS_9C20       0x80999C20u /* (daKameckForCastleDemo_c's bss, by use) */
#define KFCD_DATA_1528      0x80951528u /* (daKameckForCastleDemo_c's data, by use) */
#define KFCD_DATA_15F0      0x809615F0u /* (daKameckForCastleDemo_c's data, by use) */
#define KFCD_DATA_1610      0x80961610u /* (daKameckForCastleDemo_c's data, by use) */
#define KFCD_DATA_1620      0x80961620u /* (daKameckForCastleDemo_c's data, by use) */
#define KFCD_DATA_1630      0x80961630u /* (daKameckForCastleDemo_c's data, by use) */
#define KFCD_DATA_1668      0x80961668u /* (daKameckForCastleDemo_c's data, by use) */
#define KFCD_DATA_1958      0x80961958u /* (daKameckForCastleDemo_c's data, by use) */
#define KFCD_DATA_1998      0x80961998u /* (daKameckForCastleDemo_c's data, by use) */
#define KFCD_DATA_1BA4      0x80961BA4u /* (daKameckForCastleDemo_c's data, by use) */
#define KFCD_DATA_B628      0x8095B628u /* (daKameckForCastleDemo_c's data, by use) */
#define KFCD_DATA_FDD0      0x8094FDD0u /* (daKameckForCastleDemo_c's data, by use) */
#define KFCD_PROFILE        0x809615C8u /* the profile KAMECK_FOR_CASTLE_DEMO (its build first) and the unit's data after it */
#define KFCD_RO_7C18        0x80937C18u /* (daKameckForCastleDemo_c's rodata, by use) */
#define KFCD_SID_DEMOST2    0x80999CACu /* daKameckForCastleDemo_c StateID_DemoSt2 (sFStateID_c, its static init) */
#define KFCD_SID_DEMOWAIT   0x80999C2Cu /* daKameckForCastleDemo_c StateID_DemoWait (sFStateID_c, its static init) */
#define KFCD_VTABLE         0x80961680u /* daKameckForCastleDemo_c's vtable */
#define KM_BSS_9CE0         0x80999CE0u /* (daKameckMagic_c's bss, by use) */
#define KM_BSS_AA2C         0x8099AA2Cu /* (daKameckMagic_c's bss, by use) */
#define KM_BSS_AA6C         0x8099AA6Cu /* (daKameckMagic_c's bss, by use) */
#define KM_DATA_1C90        0x80961C90u /* (daKameckMagic_c's data, by use) */
#define KM_DATA_1CA0        0x80961CA0u /* (daKameckMagic_c's data, by use) */
#define KM_DATA_1CB4        0x80961CB4u /* (daKameckMagic_c's data, by use) */
#define KM_DATA_1CC8        0x80961CC8u /* (daKameckMagic_c's data, by use) */
#define KM_DATA_1CE0        0x80961CE0u /* (daKameckMagic_c's data, by use) */
#define KM_DATA_1EE8        0x80961EE8u /* (daKameckMagic_c's data, by use) */
#define KM_DATA_5418        0x80965418u /* (daKameckMagic_c's data, by use) */
#define KM_PROFILE          0x80961C10u /* the profile KAMECK_MAGIC (its build first) and the unit's data after it */
#define KM_SID_MOVE         0x80999D2Cu /* daKameckMagic_c StateID_Move (sFStateID_c, its static init) */
#define KM_SID_WAIT         0x80999CECu /* daKameckMagic_c StateID_Wait (sFStateID_c, its static init) */
#define KM_VTABLE           0x80961CF8u /* daKameckMagic_c's vtable */
#define KR_BSS_9FE0         0x80999FE0u /* (daKazanRock_c's bss, by use) */
#define KR_BSS_A060         0x8099A060u /* (daKazanRock_c's bss, by use) */
#define KR_BSS_A068         0x8099A068u /* (daKazanRock_c's bss, by use) */
#define KR_DATA_271C        0x8096271Cu /* (daKazanRock_c's data, by use) */
#define KR_DATA_2760        0x80962760u /* (daKazanRock_c's data, by use) */
#define KR_DATA_28DC        0x809628DCu /* (daKazanRock_c's data, by use) */
#define KR_PROFILE          0x809626E8u /* the profile KAZAN_ROCK (its build first) and the unit's data after it */
#define KR_RO_7F68          0x80937F68u /* (daKazanRock_c's rodata, by use) */
#define KR_RO_7FC0          0x80937FC0u /* (daKazanRock_c's rodata, by use) */
#define KR_SID_BIGFALL      0x8099A030u /* daKazanRock_c StateID_BigFall (sFStateID_c, its static init) */
#define KR_SID_FALL         0x80999FF0u /* daKazanRock_c StateID_Fall (sFStateID_c, its static init) */
#define KR_VTABLE           0x80962778u /* daKazanRock_c's vtable */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define OBJ_INIT_G          0x8042CF84u /* (the static init's constant, as gm_py_demo.c names it) */
#define PAD_CORES           0x80377C88u /* mPad::g_core[4] */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */

/* 0x8080EC50: the profile's build (JR_CLOWN_FOR_JR_C_DEMO): new daJrClownForJrCDemo_c, its constructor inlined (the vtable 0x8095F970) */
static void jcfjcd_build(GM_CTX) {
    I2_FN(0x8080EC50u);
    R(3) = 3560;
    BL(0x8080EC64u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8080EC70u, hle_fn_2_A14D0);
    }
}

/* 0x8080EC80: daJrClownForJrCDemo_c::daJrClownForJrCDemo_c (by use: the build's constructor, the vtable 0x8095F970) */
static void jcfjcd_ctor(GM_CTX) {
    I2_FN(0x8080EC80u);
    NV_R(31, R(3));
    BL(0x8080EC98u, hle_fn_2_991C0);
    R(3) = R(31);
    R(4) = JCFJCD_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
}

/* 0x8080ECC0: daJrClownForJrCDemo_c::dtor (vtable 0x8095F970 + 0x48) */
static void jcfjcd_dtor(GM_CTX) {
    I2_FN(0x8080ECC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8080ECECu, hle_fn_2_99200);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8080ECFCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8080ED20: (empty; no StateID or vtable here refers to it) (by use) */
static void jcfjcd_noop_ed20(GM_CTX) {
    return;
}

/* 0x8080ED30: not read further (by use): calls fn_2_99260_80806A10, IsCourseClear__6dWmLibFii, fn_8016A000, release__9dBg_ctr_cFv; fields + 96, + 3553 */
static void jcfjcd_ed30(GM_CTX) {
    I2_FN(0x8080ED30u);
    NV_R(30, R(3));
    BL(0x8080ED4Cu, hle_fn_2_99260);
    R(0) = 0;
    gm_set_u8(R(30) + 3553, (uint8_t)R(0));
    NV_R(31, R(3));
    R(3) = 3;
    R(4) = 37;
    BL(0x8080ED64u, hle_IsCourseClear__6dWmLibFii);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u8(R(30) + 3553);
        R(0) = R(3) + 1;
    } else {
        R(0) = gm_u8(R(30) + 3553);
    }
    gm_set_u8(R(30) + 3553, (uint8_t)R(0));
    R(3) = 5;
    R(4) = 37;
    BL(0x8080ED8Cu, hle_IsCourseClear__6dWmLibFii);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u8(R(30) + 3553);
        R(0) = R(3) + 1;
    } else {
        R(0) = gm_u8(R(30) + 3553);
    }
    gm_set_u8(R(30) + 3553, (uint8_t)R(0));
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 2;
        gm_set_u8(R(30) + 3553, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(30) + 3553);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_1 = 0;
    int skip_2 = 0;
    int skip_3 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            if (CMPS(R(0), 2) == 0) {
                skip_2 = 1;
            }
            if (!skip_2) {
                skip_3 = 1;
            }
        }
    }
    if (!skip_3) {
        if (!skip_2) {
            if (!skip_1) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = 0;
                R(12) = gm_u32(R(12) + 864);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080EDF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = 0;
                R(12) = gm_u32(R(12) + 868);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080EE10u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_3 = 1;
            }
            if (!skip_3) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = 1;
                R(12) = gm_u32(R(12) + 864);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080EE2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = 0;
                R(12) = gm_u32(R(12) + 868);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080EE44u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_3 = 1;
            }
        }
        if (!skip_3) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 864);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080EE60u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 868);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080EE78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x8080EE84u, hle_fn_8016A000);
    R(3) = R(30) + 1620;
    BL(0x8080EE8Cu, hle_release__9dBg_ctr_cFv);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = JCFJCD_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8080EEA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
}

/* 0x8080EED0: daJrClownForJrCDemo_c::doDelete (vtable 0x8095F970 + 0x14) */
static void jcfjcd_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8080EEE0: probably an effect created; calls checkGround__5dBc_cFPC7mVec3_cPfUcUcSc, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180, + 911 (by use) */
static void jcfjcd_effect_eee0(GM_CTX) {
    I2_FN(0x8080EEE0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80930000u;
    R(6) = 1;
    R(4) = sp + 24;
    LFS(0, F_0_5);
    R(7) = -1;
    LFS(1, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_X);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    R(5) = gm_u8(R(3) + 911);
    R(3) = R(3) + AC_POS_X;
    BL(0x8080EF30u, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc_800757B0);
    R(5) = sp + 20;
    R(3) = JCFJCD_DATA_F940;
    R(7) = sp + 8;
    R(4) = 0;
    R(6) = 0;
    BL(0x8080EF4Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8080EF60: probably an animation bound (bind / bindAnim); calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 96, + 258, + 1348 (by use) */
static void jcfjcd_setAnim_ef60(GM_CTX) {
    I2_FN(0x8080EF60u);
    gptr sp = gm_frame_sp;
    R(4) = 0xFFFF0000u;
    R(5) = R(3) + 3424;
    R(0) = R(4) + 12288;
    R(6) = R(3) + 3412;
    R(7) = R(3) + 3436;
    NV_R(30, 0);
    NV_R(29, JCFJCD_RO_7910);
    NV_R(28, R(3));
    R(4) = R(28);
    gm_set_u32(R(3) + 3424, R(30));
    gm_set_u32(R(3) + 3428, R(30));
    gm_set_u32(R(3) + 3432, R(0));
    R(3) = R(3) + 492;
    BL(0x8080EFB8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    NV_R(31, 0x80960000u);
    R(3) = R(28) + 1344;
    R(4) = R(31) - 1712;
    BL(0x8080EFC8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x8080EFE0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 20);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1412;
    BL(0x8080EFF0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(29) + 24);
    R(3) = R(28) + 1412;
    BL(0x8080EFFCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1344;
    R(4) = R(31) - 1712;
    BL(0x8080F008u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1468;
    R(4) = R(28) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x8080F024u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080F03Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(29) + 24);
    R(3) = R(28) + 1468;
    R(4) = 0;
    BL(0x8080F04Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    LFS(0, R(29) + 28);
    R(3) = R(28);
    STFS(R(28) + AC_ACCEL_Y, 0);
    R(4) = 2;
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 888);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080F06Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    st16(base, (R(28) + AC_ANGLE_Y), R(30));
    gm_set_u32(R(28) + 864, R(0));
}

/* 0x8080F0A0: a tail call to fn_2_9AC00_808083B0 (no StateID or vtable here refers to it) (by use) */
static void jcfjcd_thunk_f0a0(GM_CTX) {
    hle_fn_2_9AC00(ctx, base); return;
}

/* 0x8080F0B0: not read further (by use): calls fn_80166280, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul ..; fields + 96, + 172, + 176, + 180, + 236, + 260, + 864, + 1348 */
static void jcfjcd_f0b0(GM_CTX) {
    I2_FN(0x8080F0B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, JCFJCD_RO_7910);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8080F0E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1468;
    R(4) = 0;
    BL(0x8080F0F4u, hle_fn_80166280);
    R(3) = R(29);
    BL(0x8080F0FCu, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x8080F104u, hle_doSpriteMovement);
    R(0) = gm_u32(R(29) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_4 = 0;
    int skip_5 = 0;
    int skip_6 = 0;
    int skip_7 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_4 = 1;
        }
        if (!skip_4) {
            if (CMPS(R(0), 3) == 0) {
                skip_5 = 1;
            }
            if (!skip_5) {
                if (CMPS(R(0), 4) == 0) {
                    skip_6 = 1;
                }
                if (!skip_6) {
                    skip_7 = 1;
                }
            }
        }
    }
    if (!skip_7) {
        if (!skip_6) {
            if (!skip_5) {
                if (!skip_4) {
                    R(3) = R(29) + 492;
                    BL(0x8080F134u, checkFootEnm__5dBc_cFv_80072BC0);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(1, R(29) + AC_SPEED_Y);
                        LFS(0, R(31) + 20);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            STFS(R(29) + AC_SPEED_Y, 0);
                        }
                    }
                    LFS(1, R(29) + AC_SPEED_Y);
                    LFS(0, R(31) + 20);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        skip_7 = 1;
                    }
                    if (!skip_7) {
                        R(3) = gm_u32(R(29) + 864);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(29) + 864, R(0));
                        skip_7 = 1;
                    }
                }
                if (!skip_7) {
                    R(4) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Z));
                    R(3) = R(29) + 492;
                    R(0) = R(4) + 768;
                    st16(base, (R(29) + AC_ANGLE_Z), R(0));
                    BL(0x8080F184u, checkFootEnm__5dBc_cFv_80072BC0);
                    if (CMPS(R(3), 0) == 0) {
                        skip_7 = 1;
                    }
                    if (!skip_7) {
                        R(4) = 0x80430000u;
                        R(3) = sp + 16;
                        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
                        R(4) = R(29) + AC_POS_X;
                        BL(0x8080F1A0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(30);
                        R(5) = sp + 16;
                        R(4) = 1445;
                        R(6) = 0;
                        BL(0x8080F1B4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                        R(3) = R(29);
                        BL(0x8080F1BCu, hle_fn_2_A1730);
                        LFS(1, R(29) + AC_SPEED_Y);
                        LFS(0, R(31) + 20);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            skip_7 = 1;
                        }
                        if (!skip_7) {
                            FU(2) = FU(1) ^ 0x8000000000000000ull;
                            LFS(1, R(31) + 32);
                            LFS(0, R(31) + 36);
                            FS(1, F(1) * F(2));
                            STFS(R(29) + AC_SPEED_Y, 1);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (!CR_BIT(ctx, 0)) {
                                skip_7 = 1;
                            }
                            if (!skip_7) {
                                R(3) = gm_u32(R(29) + 864);
                                R(0) = R(3) + 1;
                                gm_set_u32(R(29) + 864, R(0));
                                skip_7 = 1;
                            }
                        }
                    }
                }
            }
            if (!skip_7) {
                R(3) = R(29) + AC_ANGLE_Z;
                R(4) = 0;
                R(5) = 256;
                BL(0x8080F208u, fn_8015F560);
                R(3) = R(29) + 492;
                BL(0x8080F210u, checkFootEnm__5dBc_cFv_80072BC0);
                if (CMPS(R(3), 0) == 0) {
                    skip_7 = 1;
                }
                if (!skip_7) {
                    LFS(1, R(29) + AC_SPEED_Y);
                    LFS(0, R(31) + 20);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        skip_7 = 1;
                    }
                    if (!skip_7) {
                        R(4) = 0x80430000u;
                        R(3) = sp + 8;
                        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
                        R(4) = R(29) + AC_POS_X;
                        BL(0x8080F23Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(30);
                        R(5) = sp + 8;
                        R(4) = 1446;
                        R(6) = 0;
                        BL(0x8080F250u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                        R(3) = R(29);
                        BL(0x8080F258u, hle_fn_2_A1730);
                        R(3) = gm_u32(R(29) + 864);
                        LFS(0, R(31) + 20);
                        R(0) = R(3) + 1;
                        STFS(R(29) + AC_SPEED_Y, 0);
                        gm_set_u32(R(29) + 864, R(0));
                        skip_7 = 1;
                    }
                }
            }
        }
        if (!skip_7) {
            R(3) = R(29) + 492;
            BL(0x8080F278u, checkFootEnm__5dBc_cFv_80072BC0);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(29) + AC_SPEED_Y);
                LFS(0, R(31) + 20);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    STFS(R(29) + AC_SPEED_Y, 0);
                }
            }
        }
    }
    R(0) = gm_u8(R(29) + 3553);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(29) + 1348;
        R(5) = sp + 72;
        R(4) = 0;
        BL(0x8080F2B0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        LFS(0, sp + 76);
        R(3) = sp + 60;
        LFS(1, sp + 92);
        LFS(2, sp + 108);
        STFS(sp + 36, 0);
        STFS(sp + 40, 1);
        STFS(sp + 44, 2);
        STFS(sp + 60, 0);
        STFS(sp + 64, 1);
        STFS(sp + 68, 2);
        BL(0x8080F2DCu, hle_fn_80170980);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080F2F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(31) + 16);
        LFS(4, sp + 68);
        R(3) = R(29) + 3048;
        FS(5, F(0) * F(1));
        LFS(0, sp + 64);
        LFS(3, sp + 60);
        R(4) = JCFJCD_DATA_F958;
        LFS(2, R(29) + AC_POS_Z);
        R(6) = sp + 48;
        FS(4, F(4) * F(5));
        LFS(1, R(29) + AC_POS_Y);
        FS(6, F(0) * F(5));
        LFS(0, R(29) + AC_POS_X);
        FS(3, F(3) * F(5));
        STFS(sp + 32, 4);
        FS(2, F(2) - F(4));
        STFS(sp + 24, 3);
        FS(1, F(1) - F(6));
        R(5) = 0;
        FS(0, F(0) - F(3));
        STFS(sp + 56, 2);
        STFS(sp + 48, 0);
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 52, 1);
        R(12) = gm_u32(R(29) + 3048);
        STFS(sp + 28, 6);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080F36Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 3048);
        R(3) = R(29) + 3048;
        LFS(1, R(31) + 40);
        R(4) = 3;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080F388u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8080F3B0: not read further (by use): no calls */
static void jcfjcd_f3b0(GM_CTX) {
    R(3) = JCFJCD_RO_7910;
    LFS(1, R(3) + 8);
}

/* 0x8080F3C0: not read further (by use): no calls */
static void jcfjcd_f3c0(GM_CTX) {
    R(3) = 4;
}

/* 0x8080F3D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void jcfjcd_sinit(GM_CTX) {
    I2_FN(0x8080F3D0u);
    gptr sp = gm_frame_sp;
    R(3) = 0x80430000u;
    R(4) = JCFJCD_RO_7910;
    LFS(2, R(4) + 56);
    LFS(1, R(4) + 60);
    NV_R(31, JCFJCD_BSS_9850);
    R(5) = R(31) + 0;
    LFS(0, R(4) + 64);
    R(4) = FN_JCFJCD_F550;
    R(0) = gm_u32(OBJ_INIT_12);
    R(3) = 0;
    NV_R(28, JCFJCD_DATA_F900);
    R(6) = R(28) + 16;
    STFS(sp + 44, 2);
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x8080F44Cu, __register_global_object_8076D820);
    R(5) = R(28) + 1064;
    R(4) = R(28) + 1076;
    R(3) = R(28) + 1088;
    R(6) = 0x80430000u;
    R(12) = gm_u32(OBJ_INIT_G);
    NV_R(29, R(28) + 1104);
    R(11) = gm_u32(R(28) + 1064);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1076);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1088);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(31) + 12, R(12));
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x8080F4B4u, hle_fn_2_A1E80);
    NV_R(28, R(3));
    R(4) = R(29);
    R(3) = R(31) + 28;
    BL(0x8080F4C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(31) + 28;
    NV_R(29, gm_u32(sp + 32));
    NV_R(30, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = JCFJCD_DATA_FD78;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_8080F5D0;
    R(9) = gm_u32(sp + 28);
    R(5) = R(31) + 16;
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
    gm_set_u32(R(31) + 28, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x8080F530u, __register_global_object_8076D820);
}

/* 0x8080F550: not read further (by use): calls __destroy_arr */
static void jcfjcd_f550(GM_CTX) {
    R(3) = JCFJCD_DATA_F910;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x8080F630: not read further (by use): no calls */
static void jcfjcd_f630(GM_CTX) {
    R(3) = JCFJCD_BSS_9454;
}

/* 0x8080F920: the profile's build (JR_CLOWN_FOR_PLAYER): new daJrClownForPlayer_c, its constructor inlined */
static void jcfp_build(GM_CTX) {
    I2_FN(0x8080F920u);
    R(3) = 4048;
    BL(0x8080F934u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8080F940u, hle___ct__20daJrClownForPlayer_cFv);
    }
}

/* 0x8080F950: not read further (by use): no calls */
static void jcfp_f950(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(0, F_2);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80930000u;
    LFS(0, F_5);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 1;
        return;
    }
    R(3) = 2;
}

/* 0x8080F990: probably a sound at a position (startSound / holdSound); calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void jcfp_playSound_f990(GM_CTX) {
    I2_FN(0x8080F990u);
    gptr sp = gm_frame_sp;
    R(9) = 1463;
    R(8) = 1464;
    R(0) = 1465;
    R(5) = 0x80930000u;
    R(7) = 0;
    NV_R(31, R(3));
    R(3) = sp + 28;
    NV_R(30, rotl32(R(4), 2) & 0xFFFFFFFCu);
    { uint32_t ea_ = R(5) + 31252; R(4) = ld32(base, ea_); R(5) = ea_; }
    gm_set_u32(sp + 28, R(4));
    R(4) = 0;
    R(6) = gm_u32(R(5) + 4);
    R(10) = gm_u32(R(5) + 8);
    R(5) = R(31);
    gm_set_u32(sp + 32, R(6));
    R(6) = 0;
    gm_set_u32(sp + 36, R(10));
    gm_set_u32(sp + 16, R(9));
    R(3) = gm_u32(R(3) + R(30));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(0));
    BL(0x8080F9FCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = 0x80430000u;
    R(4) = R(31);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    BL(0x8080FA10u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(4) = sp + 16;
    R(3) = R(31);
    R(4) = gm_u32(R(4) + R(30));
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x8080FA28u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x8080FA40: not read further (by use): no calls; fields + 96, + 172, + 176, + 180, + 232 */
static void jcfp_fa40(GM_CTX) {
    I2_FN(0x8080FA40u);
    gptr sp = gm_frame_sp;
    NV_R(31, JCFP_RO_7968);
    NV_R(30, R(3));
    LFS(2, R(3) + AC_POS_X);
    LFS(0, R(4) + 172);
    LFS(1, R(3) + AC_SPEED_X);
    FS(31, F(2) - F(0));
    LFS(0, R(31) + 184);
    FS(1, F(31) * F(1));
    if (wm_fle(GM_PASS, 1, 0)) {
        cr_fcmp(ctx, 0, F(31), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(30) = FU(31);
        } else {
            FU(30) = FU(31) ^ 0x8000000000000000ull;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        LFS(29, R(4) + 364);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080FAC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        FS(1, F(1) + F(29));
        LFS(0, R(31) + 188);
        FS(3, F(1) - F(30));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(3) = FU(0);
        }
        LFS(0, R(31) + 184);
        LFS(2, R(30) + AC_POS_X);
        LFS(1, R(30) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(31), F(0));
        LFS(0, R(30) + AC_POS_Z);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(31) + 192);
        } else {
            LFS(0, R(31) + 196);
        }
        FS(3, F(3) * F(0));
        LFS(1, sp + 8);
        LFS(0, R(31) + 184);
        LFS(2, sp + 12);
        FS(3, F(1) + F(3));
        LFS(1, sp + 16);
        cr_fcmp(ctx, 0, F(31), F(0));
        STFS(R(30) + AC_POS_Y, 2);
        STFS(sp + 8, 3);
        STFS(R(30) + AC_POS_X, 3);
        STFS(R(30) + AC_POS_Z, 1);
        LFS(0, R(31) + 184);
        STFS(R(30) + AC_SPEED_X, 0);
    }
}

/* 0x8080FB80: not read further (by use): calls sqrt__Q23EGG7Math_f_Ff, jcfp_f950, normalise__Q23EGG8Vector2fFv, jcfp_playSound_f990, fn_2_9A7F0_80807FA0; fields + 96, + 172, + 176, + 180, + 232, + 236, + 3724 */
static void jcfp_fb80(GM_CTX) {
    I2_FN(0x8080FB80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    LFS(2, R(4) + 172);
    R(0) = 0x43300000u;
    LFS(0, R(3) + AC_POS_X);
    LFS(1, R(4) + 176);
    NV_R(29, JCFP_RO_7968);
    FS(3, F(2) - F(0));
    LFS(0, R(3) + AC_POS_Y);
    R(5) = R(29) + 0;
    LFS(7, R(29) + 200);
    FS(2, F(1) - F(0));
    LFS(6, R(29) + 192);
    FS(1, F(3) * F(3));
    LFS(5, R(29) + 204);
    FS(0, F(2) * F(2));
    LFS(4, R(29) + 164);
    LFS(8, R(5) + 8);
    NV_R(27, R(3));
    FS(1, F(1) + F(0));
    LFS(0, R(5) + 4);
    gm_set_u32(sp + 96, R(0));
    NV_R(28, R(4));
    gm_set_u32(sp + 104, R(0));
    STFS(sp + 72, 7);
    STFS(sp + 76, 6);
    STFS(sp + 80, 5);
    STFS(sp + 84, 4);
    STFS(sp + 88, 0);
    STFS(sp + 92, 8);
    STFS(sp + 24, 3);
    STFS(sp + 28, 2);
    BL(0x8080FC24u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    LFS(0, R(29) + 192);
    FU(31) = FU(1);
    LFS(4, sp + 24);
    FS(5, F(0) / F(1));
    LFS(3, sp + 28);
    LFS(2, R(27) + AC_SPEED_X);
    LFS(1, R(27) + AC_SPEED_Y);
    LFS(0, R(29) + 184);
    FS(4, F(4) * F(5));
    FS(3, F(3) * F(5));
    STFS(sp + 24, 4);
    FS(2, F(4) * F(2));
    FS(1, F(3) * F(1));
    STFS(sp + 28, 3);
    FS(30, F(2) + F(1));
    cr_fcmp(ctx, 0, F(30), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(30) = FU(30) ^ 0x8000000000000000ull;
    }
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 796);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080FC84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + 208);
        FS(30, F(30) * F(0));
    }
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080FCA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        NV_R(30, 2);
    } else {
        FU(1) = FU(30);
        BL(0x8080FCC0u, hle_fn_2_A21A0);
        NV_R(30, R(3));
    }
    LFS(0, R(27) + AC_SPEED_X);
    R(3) = sp + 16;
    STFS(sp + 16, 0);
    LFS(0, R(27) + AC_SPEED_Y);
    STFS(sp + 20, 0);
    BL(0x8080FCDCu, hle_normalise__Q23EGG8Vector2fFv);
    LFS(3, sp + 16);
    R(3) = sp + 16;
    LFS(2, sp + 24);
    LFS(1, sp + 20);
    LFS(0, sp + 28);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(sp + 16, 2);
    STFS(sp + 20, 0);
    BL(0x8080FD04u, hle_normalise__Q23EGG8Vector2fFv);
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080FD18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, sp + 16);
        LFS(0, R(29) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(29) + 192);
        } else {
            LFS(0, R(29) + 196);
        }
        STFS(sp + 16, 0);
    }
    R(0) = rotl32(R(30), 3) & 0xFFFFFFF8u;
    R(4) = sp + 72;
    R(3) = sp + 76;
    LFS(3, sp + 16);
    LFS(2, R(4) + R(0));
    LFS(1, sp + 20);
    LFS(0, R(3) + R(0));
    FS(2, F(3) * F(2));
    LFS(4, sp + 24);
    FS(0, F(1) * F(0));
    STFS(sp + 56, 2);
    LFS(2, sp + 28);
    STFS(sp + 60, 0);
    LFS(0, R(29) + 184);
    LFS(3, R(28) + 232);
    LFS(1, R(28) + 236);
    FS(3, F(4) * F(3));
    FS(1, F(2) * F(1));
    FS(30, F(3) + F(1));
    cr_fcmp(ctx, 0, F(30), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(30) = FU(30) ^ 0x8000000000000000ull;
    }
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 796);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080FDB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + 208);
        FS(30, F(30) * F(0));
    }
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080FDD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, 2);
    } else {
        FU(1) = FU(30);
        BL(0x8080FDECu, hle_fn_2_A21A0);
        NV_R(31, R(3));
    }
    LFS(0, R(28) + 232);
    R(3) = sp + 16;
    STFS(sp + 16, 0);
    LFS(0, R(28) + 236);
    STFS(sp + 20, 0);
    BL(0x8080FE08u, hle_normalise__Q23EGG8Vector2fFv);
    LFS(1, sp + 28);
    R(3) = sp + 16;
    LFS(0, sp + 24);
    FU(2) = FU(1) ^ 0x8000000000000000ull;
    LFS(3, sp + 16);
    FU(4) = FU(0) ^ 0x8000000000000000ull;
    LFS(1, sp + 20);
    STFS(sp + 12, 2);
    F(0) = frsp(F(2));
    F(2) = frsp(F(4));
    STFS(sp + 8, 4);
    FS(0, F(1) + F(0));
    FS(1, F(3) + F(2));
    STFS(sp + 20, 0);
    STFS(sp + 16, 1);
    BL(0x8080FE48u, hle_normalise__Q23EGG8Vector2fFv);
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080FE5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, sp + 16);
        LFS(0, R(29) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(29) + 192);
        } else {
            LFS(0, R(29) + 196);
        }
        STFS(sp + 16, 0);
    }
    R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
    R(3) = sp + 72;
    R(4) = sp + 76;
    LFS(2, R(3) + R(0));
    LFS(3, sp + 16);
    R(3) = R(28);
    LFS(1, sp + 20);
    LFS(0, R(4) + R(0));
    FS(2, F(3) * F(2));
    FS(0, F(1) * F(0));
    STFS(sp + 64, 2);
    STFS(sp + 68, 0);
    R(12) = gm_u32(R(28) + 96);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080FEC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        LFS(2, sp + 56);
        LFS(1, R(28) + 232);
        LFS(0, R(29) + 184);
        FS(1, F(2) * F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(28) + 284, 0);
        }
        LFS(2, sp + 60);
        LFS(1, R(28) + 236);
        LFS(0, R(29) + 184);
        FS(1, F(2) * F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(28) + 276, 0);
        }
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        R(4) = sp + 56;
        R(12) = gm_u32(R(12) + 752);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080FF1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080FF30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        LFS(2, sp + 64);
        LFS(1, R(27) + AC_SPEED_X);
        LFS(0, R(29) + 184);
        FS(1, F(2) * F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(28) + 284, 0);
        }
        LFS(2, sp + 68);
        LFS(1, R(27) + AC_SPEED_Y);
        LFS(0, R(29) + 184);
        FS(1, F(2) * F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(28) + 276, 0);
        }
        R(12) = gm_u32(R(27) + FB_VTABLE);
        R(3) = R(27);
        R(4) = sp + 64;
        R(12) = gm_u32(R(12) + 752);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080FF88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080FF9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(27) + FB_VTABLE);
    FU(30) = FU(1);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080FFB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FS(1, F(1) + F(30));
    R(12) = gm_u32(R(28) + 96);
    LFS(0, R(29) + 164);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 724);
    FS(30, F(1) - F(31));
    FS(30, F(30) + F(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x8080FFD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_8 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(29) + 164);
        LFS(7, R(29) + 184);
        FS(4, F(0) * F(30));
        skip_8 = 1;
    }
    if (!skip_8) {
        R(12) = gm_u32(R(27) + FB_VTABLE);
        R(3) = R(27);
        R(12) = gm_u32(R(12) + 724);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810004u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(29) + 164);
            LFS(4, R(29) + 184);
            FS(7, F(0) * F(30));
            skip_8 = 1;
        }
        if (!skip_8) {
            FU(4) = FU(30);
            FU(7) = FU(30);
        }
    }
    LFS(3, sp + 24);
    R(3) = R(30) ^ 0x80000000u;
    LFS(1, sp + 28);
    R(0) = R(31) ^ 0x80000000u;
    FS(2, F(4) * F(3));
    LFS(6, R(27) + AC_POS_X);
    FS(0, F(4) * F(1));
    LFS(5, R(27) + AC_POS_Y);
    FS(4, F(7) * F(3));
    gm_set_u32(sp + 100, R(3));
    FS(2, F(6) - F(2));
    gm_set_u32(sp + 108, R(0));
    FS(5, F(5) - F(0));
    STFS(R(27) + AC_POS_X, 2);
    FS(3, F(7) * F(1));
    { uint32_t ea_ = (R(29) + 216); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 96; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 104; FU(0) = ld64(base, ea_); }
    STFS(R(27) + AC_POS_Y, 5);
    FS(1, F(1) - F(2));
    FS(0, F(0) - F(2));
    LFS(5, R(28) + 180);
    STFS(sp + 52, 5);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(1, R(28) + 172);
    LFS(0, R(28) + 176);
    FS(1, F(1) + F(4));
    STFS(R(28) + 180, 5);
    FS(0, F(0) + F(3));
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    STFS(R(28) + 172, 1);
    STFS(R(28) + 176, 0);
    if (CR_BIT(ctx, 1)) {
        gm_set_u32(sp + 100, R(3));
        { uint32_t ea_ = sp + 96; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
    } else {
        gm_set_u32(sp + 108, R(0));
        { uint32_t ea_ = sp + 104; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
    }
    LFS(1, R(27) + AC_POS_Z);
    FU(0) = fctiw_bits(F(0), 1);
    LFS(2, R(27) + AC_POS_Y);
    R(3) = R(27);
    LFS(3, R(27) + AC_POS_X);
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    R(12) = gm_u32(R(27) + FB_VTABLE);
    { uint32_t ea_ = sp + 112; st64(base, ea_, FU(0)); }
    R(12) = gm_u32(R(12) + 788);
    NV_R(29, gm_u32(sp + 116));
    ctx->ctr = R(12);
    { ctx->lr = 0x80810100u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, sp + 24);
    R(3) = R(27);
    LFS(0, sp + 32);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(sp + 32, 0);
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80810128u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, sp + 28);
    LFS(0, sp + 36);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(sp + 36, 0);
    R(0) = gm_u8(R(27) + 3724);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(29);
        R(3) = sp + 32;
        BL(0x80810154u, hle_fn_2_A21E0);
    }
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 800);
    ctx->ctr = R(12);
    { ctx->lr = 0x80810168u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 1) == 0) {
        if (CMPS(R(29), 2) == 0) {
            R(12) = gm_u32(R(28) + 96);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 948);
            ctx->ctr = R(12);
            { ctx->lr = 0x8081018Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(3) + 1528);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x808101A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(28);
                BL(0x808101B0u, hle_fn_2_9A7F0);
            }
        }
    }
    R(11) = sp + 144;
}

/* 0x808101E0: not read further (by use): calls testFlag__10daPlBase_cFi, jcfp_fa40, jcfp_fb80, fn_2_9ABB0_80808360, fn_3_84AB0, fn_80040EC0 ..; fields + 4 */
static void jcfp_101e0(GM_CTX) {
    I2_FN(0x808101E0u);
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(30) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(30);
        R(4) = 79;
        BL(0x80810214u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        R(3) = gm_u32(R(30) + 4308);
        R(0) = R(3) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = R(3) & 0x20u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = R(3) & 0x40u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        R(4) = R(30);
        BL(0x80810244u, hle_fn_2_A2290);
        return;
    }
    R(3) = ld16(base, (R(30) + 8));
    if (CMPU(R(3), 0x12Bu) == 0) {
        R(3) = gm_u32(R(31) + 0);
        R(0) = gm_u32(R(30) + 0);
        if (CMPS(R(3), R(0)) <= 0) {
            return;
        }
        R(3) = R(31);
        R(4) = R(30);
        BL(0x80810270u, hle_fn_2_A23D0);
        return;
    }
    if (CMPU(R(3), 0x129u) == 0) {
        R(3) = R(31);
        R(4) = R(30);
        BL(0x80810288u, hle_fn_2_A23D0);
        R(3) = gm_u32(R(31) + 1848);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x808102A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(30);
        R(4) = (int8_t)R(0);
        BL(0x808102B4u, hle_fn_2_9ABB0);
        return;
    }
    R(0) = gm_u8(R(4) + 44);
    if (CMPU(R(0), 0x5u) == 0) {
        R(4) = gm_u32(R(31) + 1848);
        if (CMPS(R(4), 0) == 0) {
            return;
        }
        R(3) = R(30) + 328;
        R(4) = R(4) + 328;
        BL(0x808102DCu, hle_fn_3_84AB0);
        return;
    }
    if (CMPU(R(3), 0x69u) == 0) {
        R(3) = R(30);
        BL(0x808102F0u, fn_80040EC0);
        return;
    }
    if (CMPU(R(3), 0x68u) == 0) {
        R(3) = R(30);
        BL(0x80810304u, fn_80123A00);
        R(0) = 1;
        gm_set_u32(R(30) + 980, R(0));
    }
}

/* 0x80810330: not read further (by use): calls testFlag__10daPlBase_cFi, jcfp_10d90, jcfp_10ff0; fields + 96, + 1848 */
static void jcfp_10330(GM_CTX) {
    I2_FN(0x80810330u);
    NV_R(30, R(3));
    NV_R(28, R(4));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        return;
    }
    NV_R(29, 0);
    R(3) = R(28);
    NV_R(31, 0);
    R(4) = 68;
    BL(0x80810374u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_9 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = 69;
        BL(0x80810388u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(28);
            R(4) = 70;
            BL(0x8081039Cu, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) skip_9 = 1;
        }
    }
    if (!skip_9) {
        NV_R(31, 1);
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = R(30);
        R(4) = R(28);
        BL(0x808103BCu, hle_fn_2_A35E0);
        NV_R(29, R(3));
    }
    if (CMPS(R(29), 0) != 0) {
        return;
    }
    R(3) = R(28);
    R(4) = 28;
    BL(0x808103D4u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 724);
        ctx->ctr = R(12);
        { ctx->lr = 0x808103F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(30) + 1848);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(12) = gm_u32(R(3) + 96);
            R(4) = R(28);
            R(5) = 4;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x8081041Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(30);
            R(4) = R(28);
            BL(0x80810430u, hle_fn_2_A3840);
            return;
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(12) = gm_u32(R(28) + 96);
        R(5) = 0x80930000u;
        LFS(1, F_4);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 1020);
        R(4) = 1;
        R(5) = 0;
        R(6) = 0;
        LFS(2, R(28) + 232);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810468u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80810490: __ct__20daJrClownForPlayer_cFv (the symbol's name) */
static void jcfp___ct__20daJrClownForPlayer_cFv(GM_CTX) {
    I2_FN(0x80810490u);
    NV_R(30, R(3));
    BL(0x808104ACu, fn_800A2D20);
    R(3) = R(30) + 3448;
    R(4) = JCFP_DATA_FEF8;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x808104C0u, hle___ct__9dBg_ctr_cFv);
    NV_R(31, R(30) + 3756);
    R(3) = R(31);
    BL(0x808104CCu, hle___ct__Q23EGG6EffectFv);
    R(3) = JCFP_DATA_FDD0;
    gm_set_u32(R(31) + 0, R(3));
    R(4) = JCFP_MEMBER_VT_02B0;
    gm_set_u32(R(30) + 4032, R(4));
    R(3) = R(30);
    gm_set_u32(R(30) + 4036, R(30));
}

/* 0x80810510: a member (vtable 0x809602B0)'s destructor (this, flags; vtable 0x809602B0) (by use) */
static void jcfp_mvt02B0_dtor(GM_CTX) {
    I2_FN(0x80810510u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80810538u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80810550: __dt__20daJrClownForPlayer_cFv (the symbol's name) */
static void jcfp___dt__20daJrClownForPlayer_cFv(GM_CTX) {
    I2_FN(0x80810550u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0xEACu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80810588u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(30) + 3448;
    R(4) = -1;
    BL(0x80810594u, hle___dt__9dBg_ctr_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x808105A0u, fn_800A2F40);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808105B0u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808105D0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 ..; fields + 1348, + 1512 (by use) */
static void jcfp_createModel_5d0(GM_CTX) {
    I2_FN(0x808105D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, JCFP_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80810614u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 104;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 132;
    R(3) = R(3) + 4;
    BL(0x8081062Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(29) + 132;
    BL(0x8081063Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 16;
    R(5) = R(28) + 1316;
    R(6) = 363;
    R(7) = 1;
    R(8) = 0;
    BL(0x80810660u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80810668u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 4032;
    BL(0x80810674u, hle_fn_8016A000);
    R(3) = R(28) + 1344;
    R(4) = R(29) + 152;
    BL(0x80810680u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x808106A4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 32;
    R(6) = 1;
    BL(0x808106BCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80930000u);
    R(3) = R(28) + 1348;
    LFS(1, F_0);
    R(4) = R(28) + 1412;
    BL(0x808106D0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 31264);
    R(3) = R(28) + 1412;
    BL(0x808106DCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1344;
    R(4) = R(29) + 160;
    BL(0x808106E8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1512, R(3));
    R(4) = sp + 28;
    R(5) = sp + 24;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 24, R(3));
    R(3) = R(28) + 1516;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 28, R(30));
    BL(0x80810710u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1512);
    R(3) = R(28) + 1516;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 1;
    BL(0x80810730u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1516;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80810748u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 31264);
    R(3) = R(28) + 1516;
    R(4) = 0;
    BL(0x80810758u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) + 31264);
    R(3) = R(28) + 1516;
    R(4) = 0;
    BL(0x80810768u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1316;
    BL(0x80810770u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80810790: not read further (by use): calls fn_800A3430, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, fn_8007FB80, entry__9dBg_ctr_cFv, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 96, + 172, + 176, + 180, + 258, + 911, + 3402, + 3404 */
static void jcfp_10790(GM_CTX) {
    I2_FN(0x80810790u);
    gptr sp = gm_frame_sp;
    NV_R(29, JCFP_RO_7968);
    NV_R(28, R(3));
    BL(0x808107BCu, fn_800A3430);
    NV_R(31, R(29) + 0);
    LFS(2, R(28) + AC_POS_X);
    LFS(3, R(31) + 12);
    R(3) = R(28);
    LFS(1, R(28) + AC_POS_Y);
    LFS(0, R(28) + AC_POS_Z);
    STFS(R(28) + 1872, 2);
    STFS(R(28) + 1876, 1);
    STFS(R(28) + 1880, 0);
    STFS(R(28) + AC_SCALE_X, 3);
    STFS(R(28) + AC_SCALE_Y, 3);
    STFS(R(28) + AC_SCALE_Z, 3);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x808107FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    NV_R(30, JCFP_DATA_FDEC);
    STFS(R(30) + 8, 1);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081081Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(30) + 12, 1);
    R(4) = R(28);
    R(5) = R(30);
    R(3) = R(28) + 328;
    BL(0x80810830u, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u8(R(28) + 911);
    NV_R(30, 1);
    gm_set_u8(R(28) + 486, (uint8_t)R(30));
    R(3) = R(28) + 328;
    gm_set_u8(R(28) + 488, (uint8_t)R(0));
    BL(0x80810848u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081085Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 152);
    R(9) = gm_u8(R(28) + 911);
    R(4) = R(28);
    FS(3, F(1) * F(0));
    LFS(1, R(29) + 184);
    R(3) = R(28) + 3448;
    R(5) = FN_JCFP_10330;
    FU(2) = FU(1);
    R(6) = 0;
    R(7) = 0;
    R(8) = 1;
    BL(0x80810890u, hle_fn_8007FB80);
    R(3) = R(28) + 3448;
    BL(0x80810898u, hle_entry__9dBg_ctr_cFv);
    NV_R(31, 0);
    R(0) = -16;
    gm_set_u32(R(28) + 3412, R(31));
    R(3) = R(28);
    gm_set_u32(R(28) + 3416, R(0));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x808108BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(28) + 3424, R(31));
    R(3) = R(28);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(28) + 3428, R(31));
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(28) + 3420, R(0));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x808108ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(29) + 164);
    R(3) = R(28);
    gm_set_u32(R(28) + 3436, R(31));
    FS(0, F(0) + F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(4) = rotl32(R(0), 12) & 0xFFFFF000u;
    R(0) = R(4) + 4096;
    gm_set_u32(R(28) + 3432, R(0));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80810928u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(28) + 3444, R(31));
    R(4) = R(28);
    R(3) = R(28) + 492;
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(5) = R(28) + 3424;
    R(0) = gm_u32(sp + 28);
    R(6) = R(28) + 3412;
    R(7) = R(28) + 3436;
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(28) + 3440, R(0));
    BL(0x80810958u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, R(28) + AC_POS_Y);
    R(3) = R(28);
    gm_set_u8(R(28) + 3401, (uint8_t)R(30));
    st16(base, (R(28) + 3402), R(31));
    st16(base, (R(28) + 3404), R(31));
    gm_set_u8(R(28) + 3732, (uint8_t)R(30));
    gm_set_u8(R(28) + 3724, (uint8_t)R(31));
    gm_set_u8(R(28) + 3733, (uint8_t)R(31));
    gm_set_u32(R(28) + 3736, R(31));
    gm_set_u8(R(28) + 3740, (uint8_t)R(31));
    gm_set_u32(R(28) + 3744, R(31));
    STFS(R(28) + 3748, 0);
    gm_set_u8(R(28) + 3752, (uint8_t)R(30));
    st16(base, (R(28) + AC_ANGLE_Y), R(31));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 816);
    ctx->ctr = R(12);
    { ctx->lr = 0x808109A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(28) + AC_POS_X;
    gm_set_u32(R(28) + 512, R(0));
    R(3) = 1;
}

/* 0x808109D0: not read further (by use): calls jcfp_11460, hideFukidashiForLevel__8dGameComFiii, calc__9dBg_ctr_cFv; fields + 176, + 1848, + 3733, + 3736, + 3748, + 3752 */
static void jcfp_109d0(GM_CTX) {
    I2_FN(0x808109D0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 3733);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 3736);
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 3736, R(0));
    }
    R(3) = R(31);
    BL(0x80810A04u, hle_fn_2_A3CB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 1848);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(4) = 2;
        R(5) = 60;
        R(3) = (int8_t)R(0);
        BL(0x80810A34u, hideFukidashiForLevel__8dGameComFiii_800B3720);
    }
    R(0) = gm_u8(R(31) + 3752);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(31) + AC_POS_Y);
        LFS(0, R(31) + 3748);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(31) + AC_POS_Y, 0);
        }
    }
    R(3) = R(31) + 3448;
    BL(0x80810A5Cu, hle_calc__9dBg_ctr_cFv);
}

/* 0x80810A70: probably a sound at a position (startSound / holdSound); calls getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, afterExecute__5dEn_cFi; fields + 0, + 96, + 1848 (by use) */
static void jcfp_playSound_a70(GM_CTX) {
    I2_FN(0x80810A70u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810AACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = JCFP_SID_ENDDEMO;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810AC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(28) + 1848);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 96);
                R(4) = R(28);
                R(12) = gm_u32(R(12) + 948);
                ctx->ctr = R(12);
                { ctx->lr = 0x80810AECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(28) + 1848);
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80810B08u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(3) = (int8_t)R(0);
                    BL(0x80810B14u, getRemotePlayer__6dAudioFi_80069530);
                    R(4) = 0x80430000u;
                    NV_R(31, R(3));
                    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(3) = sp + 8;
                    R(4) = R(28) + AC_POS_X;
                    BL(0x80810B2Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(30);
                    R(6) = R(31);
                    R(5) = sp + 8;
                    R(4) = 679;
                    BL(0x80810B40u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = JCFP_SID_DRONE;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80810B5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    BL(0x80810B68u, hle_afterExecute__5dEn_cFi);
}

/* 0x80810B90: a tail call to fn_800A3710 (no StateID or vtable here refers to it) (by use) */
static void jcfp_thunk_10b90(GM_CTX) {
    fn_800A3710(ctx, base); return;
}

/* 0x80810BA0: not read further (by use): calls fn_800A3D00 */
static void jcfp_10ba0(GM_CTX) {
    I2_FN(0x80810BA0u);
    BL(0x80810BB0u, fn_800A3D00);
    R(3) = 1;
}

/* 0x80810BD0: not read further (by use): calls release__9dBg_ctr_cFv */
static void jcfp_10bd0(GM_CTX) {
    I2_FN(0x80810BD0u);
    R(3) = R(3) + 3448;
    BL(0x80810BE4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80810C00: not read further (by use): no calls; fields + 96, + 3404 */
static void jcfp_10c00(GM_CTX) {
    I2_FN(0x80810C00u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80350000u;
    NV_R(31, R(4));
    R(4) = R(5) + 32412;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80810C34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0x43300000u;
    R(3) = D_8042C1A0;
    R(4) = 0x80930000u;
    R(5) = gm_u8(R(3) + R(31));
    R(3) = JCFP_RO_7968;
    gm_set_u32(sp + 8, R(0));
    R(5) = (int8_t)R(5);
    { uint32_t ea_ = (R(4) + 31296); FU(2) = ld64(base, ea_); }
    R(0) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    R(0) = rotl32(R(5), 13) & 0xFFFFE000u;
    LFS(0, R(3) + 36);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    st16(base, (R(30) + 3404), R(0));
    FS(1, F(1) - F(2));
    FS(0, F(1) * F(0));
    STFS(R(30) + AC_SPEED_X, 0);
}

/* 0x80810CA0: not read further (by use): no calls */
static void jcfp_10ca0(GM_CTX) {
    R(3) = 0x80930000u;
    R(4) = JCFP_RO_7968;
    LFS(1, F_14);
    LFS(0, R(4) + 12);
    FS(1, F(1) * F(0));
}

/* 0x80810CC0: not read further (by use): no calls; fields + 916 */
static void jcfp_10cc0(GM_CTX) {
    I2_FN(0x80810CC0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80810CE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = JCFP_SID_DEMOWAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80810D00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810D1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = JCFP_SID_DRONE;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810D34u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(3) = JCFP_RO_7968;
            LFS(1, R(3) + 56);
            return;
        }
    }
    R(3) = JCFP_RO_7968;
    LFS(1, R(3) + 60);
}

/* 0x80810D70: not read further (by use): no calls; fields + 3724 */
static void jcfp_10d70(GM_CTX) {
    R(0) = gm_u8(R(3) + 3724);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(4) + 0);
        STFS(R(3) + 232, 0);
        LFS(0, R(4) + 4);
        STFS(R(3) + 236, 0);
    }
    fn_800A4150(ctx, base); return;
}

/* 0x80810D90: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c ..; fields + 96, + 172, + 176, + 1848, + 3402, + 3732 (by use) */
static void jcfp_setAnim_d90(GM_CTX) {
    I2_FN(0x80810D90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(0) = gm_u8(R(3) + 3732);
    NV_R(31, R(3));
    NV_R(27, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(30, JCFP_RO_7968);
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(3) + 1848, R(4));
        R(3) = R(27);
        R(4) = R(31);
        R(12) = gm_u32(R(27) + 96);
        R(12) = gm_u32(R(12) + 944);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810DDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(5) = gm_u32(R(31) + 1848);
        R(3) = R(31);
        R(0) = (int16_t)ld16(base, (R(5) + 258));
        R(4) = D_80357E5C;
        st16(base, (R(31) + 3402), R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810E04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = gm_u32(R(27) + 5332);
        R(12) = gm_u32(R(12) + 948);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810E1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(29, 0);
        gm_set_u8(R(31) + 3732, (uint8_t)R(29));
        R(3) = R(31) + 1344;
        R(4) = JCFP_DATA_FE78;
        BL(0x80810E34u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1412;
        R(4) = R(31) + 1348;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80810E4Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(30) + 184);
        R(3) = R(31) + 1348;
        R(4) = R(31) + 1412;
        BL(0x80810E5Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(30) + 192);
        R(3) = R(31) + 1412;
        BL(0x80810E68u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) + AC_POS_Y);
        R(8) = R(30) + 240;
        LFS(2, R(31) + AC_POS_X);
        R(3) = sp + 56;
        LFS(0, R(30) + 256);
        R(5) = sp + 40;
        STFS(sp + 40, 2);
        R(4) = 0;
        R(11) = gm_u32(R(30) + 240);
        R(6) = 0;
        R(10) = gm_u32(R(8) + 4);
        R(7) = 0;
        R(9) = gm_u32(R(8) + 8);
        R(8) = gm_u32(R(8) + 12);
        STFS(sp + 44, 1);
        STFS(sp + 48, 0);
        R(0) = gm_u32(R(27) + 5332);
        gm_set_u32(sp + 56, R(11));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(sp + 60, R(10));
        gm_set_u32(sp + 64, R(9));
        gm_set_u32(sp + 68, R(8));
        R(3) = gm_u32(R(3) + R(0));
        BL(0x80810EC8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(4) = 0x80430000u;
        R(3) = sp + 32;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(31) + AC_POS_X;
        BL(0x80810EDCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 32;
        R(4) = 1439;
        R(6) = 0;
        BL(0x80810EF0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(3) = gm_u32(R(31) + 1848);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810F04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = (int8_t)R(0);
        BL(0x80810F10u, getRemotePlayer__6dAudioFi_80069530);
        NV_R(30, 0x80430000u);
        NV_R(28, R(3));
        NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 24;
        R(4) = R(31) + AC_POS_X;
        BL(0x80810F28u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(27);
        R(6) = R(28);
        R(5) = sp + 24;
        R(4) = 678;
        BL(0x80810F3Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        NV_R(27, gm_u32(R(30) - 25248));
        R(3) = sp + 16;
        R(4) = R(31) + AC_POS_X;
        BL(0x80810F4Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(27);
        R(5) = sp + 16;
        R(4) = 1460;
        R(6) = 0;
        BL(0x80810F60u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        gm_set_u8(R(31) + 3733, (uint8_t)R(29));
        R(3) = gm_u32(R(31) + 1848);
        gm_set_u32(R(31) + 3736, R(29));
        gm_set_u8(R(31) + 3740, (uint8_t)R(29));
        gm_set_u32(R(31) + 3744, R(29));
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(4) = 2;
        R(3) = (int8_t)R(0);
        BL(0x80810F94u, showFukidashi__8dGameComFii_800B3600);
        R(3) = gm_u32(R(31) + 1848);
        R(4) = 0x80430000u;
        NV_R(27, gm_u32(QUAKE_P));
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80810FB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(27);
        R(5) = 7;
        R(6) = 0;
        R(4) = (int8_t)R(0);
        R(7) = 0;
        BL(0x80810FCCu, shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib_800D8BB0);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
    R(11) = sp + 96;
}

/* 0x80810FF0: not read further (by use): calls hideFukidashiTemporarily__8dGameComFiii, getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, jcfp_setAnim_d90; fields + 1848 */
static void jcfp_10ff0(GM_CTX) {
    I2_FN(0x80810FF0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80930000u;
    LFS(0, F_0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    STFS(R(3) + AC_ACCEL_F, 0);
    STFS(R(3) + AC_ACCEL_Y, 0);
    R(3) = gm_u32(R(3) + 1848);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811038u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(4) = 2;
    R(5) = 60;
    R(3) = (int8_t)R(0);
    BL(0x8081104Cu, hideFukidashiTemporarily__8dGameComFiii_800B3750);
    R(3) = gm_u32(R(28) + 1848);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811060u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = (int8_t)R(0);
    BL(0x8081106Cu, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(28) + AC_POS_X;
    BL(0x80811084u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = sp + 8;
    R(4) = 679;
    BL(0x80811098u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = 0;
    R(0) = 1;
    gm_set_u32(R(28) + 1848, R(3));
    R(3) = R(28);
    R(4) = R(29);
    gm_set_u8(R(28) + 3732, (uint8_t)R(0));
    BL(0x808110B4u, hle_fn_2_A35E0);
}

/* 0x808110E0: not read further (by use): calls fn_800A42B0, fn_80170980; fields + 1848 */
static void jcfp_110e0(GM_CTX) {
    I2_FN(0x808110E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80420000u;
    NV_R(31, R(3));
    R(3) = R(4) + 17836;
    LFS(2, D_804245AC);
    R(4) = R(31);
    LFS(0, R(3) + 8);
    LFS(1, R(3) + 4);
    R(3) = sp + 80;
    STFS(sp + 68, 2);
    STFS(sp + 72, 1);
    STFS(sp + 76, 0);
    BL(0x80811120u, fn_800A42B0);
    LFS(0, sp + 84);
    R(3) = sp + 56;
    LFS(1, sp + 100);
    LFS(2, sp + 116);
    STFS(sp + 32, 0);
    STFS(sp + 36, 1);
    STFS(sp + 40, 2);
    STFS(sp + 56, 0);
    STFS(sp + 60, 1);
    STFS(sp + 64, 2);
    BL(0x8081114Cu, hle_fn_80170980);
    R(5) = 0x80420000u;
    R(3) = 0x80930000u;
    R(4) = R(5) + 17812;
    LFS(2, F_0_5_7A6C);
    LFS(0, R(4) + 8);
    R(3) = sp + 56;
    LFS(1, R(4) + 4);
    FS(3, F(0) * F(2));
    LFS(0, D_80424594);
    FS(4, F(1) * F(2));
    LFS(1, sp + 60);
    FS(5, F(0) * F(2));
    LFS(2, sp + 56);
    LFS(0, sp + 64);
    FS(1, F(1) + F(4));
    FS(2, F(2) + F(5));
    STFS(sp + 20, 5);
    FS(0, F(0) + F(3));
    STFS(sp + 24, 4);
    STFS(sp + 28, 3);
    STFS(sp + 8, 5);
    STFS(sp + 12, 4);
    STFS(sp + 16, 3);
    STFS(sp + 56, 2);
    STFS(sp + 60, 1);
    STFS(sp + 64, 0);
    BL(0x808111B8u, hle_fn_80170980);
    LFS(4, sp + 56);
    R(4) = R(31) + 3676;
    LFS(0, sp + 72);
    LFS(2, sp + 64);
    LFS(3, sp + 68);
    FS(8, F(4) * F(0));
    LFS(7, sp + 60);
    FS(0, F(2) * F(0));
    LFS(1, sp + 76);
    FS(5, F(2) * F(3));
    FS(6, F(7) * F(3));
    FS(4, F(4) * F(1));
    LFS(2, sp + 68);
    FS(3, F(7) * F(1));
    LFS(1, sp + 72);
    FS(6, F(8) - F(6));
    FS(4, F(5) - F(4));
    FS(5, F(3) - F(0));
    STFS(R(31) + 3708, 6);
    LFS(0, sp + 76);
    STFS(R(31) + 3676, 5);
    R(3) = gm_u32(R(31) + 1848);
    STFS(R(31) + 3692, 4);
    LFS(3, sp + 56);
    STFS(R(31) + 3680, 3);
    LFS(3, sp + 60);
    STFS(R(31) + 3696, 3);
    LFS(3, sp + 64);
    STFS(R(31) + 3712, 3);
    STFS(R(31) + 3684, 2);
    STFS(R(31) + 3700, 1);
    STFS(R(31) + 3716, 0);
    R(12) = gm_u32(R(3) + 96);
    STFS(sp + 44, 5);
    R(12) = gm_u32(R(12) + 952);
    STFS(sp + 48, 4);
    STFS(sp + 52, 6);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811254u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80811270: not read further (by use): no calls; fields + 96, + 172, + 1872 */
static void jcfp_11270(GM_CTX) {
    I2_FN(0x80811270u);
    gptr sp = gm_frame_sp;
    NV_R(31, JCFP_RO_7968);
    NV_R(30, R(3));
    LFS(2, R(31) + 264);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    LFS(0, R(3) + 1872);
    R(12) = gm_u32(R(12) + 788);
    FS(1, F(2) + F(0));
    FS(0, F(0) - F(2));
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x808112B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, sp + 12);
    LFS(0, R(30) + AC_POS_X);
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x808112E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, sp + 12);
        LFS(0, R(31) + 260);
        FS(1, F(2) + F(1));
        STFS(R(30) + AC_SPEED_X, 0);
        STFS(R(30) + AC_POS_X, 1);
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081130Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, sp + 8);
    LFS(0, R(30) + AC_POS_X);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x80811334u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, sp + 8);
        LFS(0, R(31) + 268);
        FS(1, F(2) - F(1));
        STFS(R(30) + AC_SPEED_X, 0);
        STFS(R(30) + AC_POS_X, 1);
    }
}

/* 0x80811360: not read further (by use): calls hideFukidashiTemporarily__8dGameComFiii; fields + 1848 */
static void jcfp_11360(GM_CTX) {
    I2_FN(0x80811360u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1848);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0x80930000u;
        R(12) = gm_u32(R(3) + 96);
        R(6) = 0x80930000u;
        LFS(1, F_6);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 1020);
        R(5) = 2;
        LFS(2, F_0);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x808113B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 1848);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x808113C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(4) = 2;
        R(5) = 60;
        R(3) = (int8_t)R(0);
        BL(0x808113D8u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
    }
}

/* 0x808113F0: not read further (by use): no calls; fields + 96, + 1848, + 3733, + 3736 */
static void jcfp_113f0(GM_CTX) {
    I2_FN(0x808113F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1848);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 724);
        ctx->ctr = R(12);
        { ctx->lr = 0x80811420u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u8(R(31) + 3733);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(31) + 3736);
                if (CMPS(R(0), 90) > 0) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x80811460: not read further (by use): no calls; fields + 1848, + 3744 */
static void jcfp_11460(GM_CTX) {
    R(0) = gm_u32(R(3) + 1848);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 3744);
        if (CMPS(R(0), 2) >= 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80811490: not read further (by use): no calls; fields + 1848 */
static void jcfp_11490(GM_CTX) {
    I2_FN(0x80811490u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1848);
    NV_R(31, gm_u32(GAMEKEY_P));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x808114C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = gm_u32(R(30) + 1848);
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(31) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(4) + 140);
    gm_set_u8(R(30) + 3376, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x808114F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = gm_u32(R(30) + 1848);
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(31) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(4) + 20);
    R(0) = rotl32(R(0), 29) & 0x1u;
    gm_set_u8(R(30) + 3377, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811528u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = gm_u32(R(30) + 1848);
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(31) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(4) + 20);
    R(0) = rotl32(R(0), 30) & 0x1u;
    gm_set_u8(R(30) + 3378, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081155Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = gm_u32(R(30) + 1848);
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(31) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(4) + 20);
    R(0) = rotl32(R(0), 31) & 0x1u;
    gm_set_u8(R(30) + 3379, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811590u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 20);
    R(0) = R(0) & 0x1u;
    gm_set_u8(R(30) + 3380, (uint8_t)R(0));
}

/* 0x808115D0: not read further (by use): no calls; fields + 1848 */
static void jcfp_115d0(GM_CTX) {
    I2_FN(0x808115D0u);
    NV_R(31, gm_u32(R(3) + 1848));
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0x80930000u;
        LFS(1, F_0);
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = -1;
    R(12) = gm_u32(R(12) + 232);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811610u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            R(0) = gm_u32(R(31) + 5332);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(0), 1) != 0) {
                    R(3) = JCFP_RO_7968;
                    LFS(1, R(3) + 76);
                    return;
                }
            }
            R(3) = JCFP_RO_7968;
            LFS(1, R(3) + 68);
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u32(R(31) + 5332);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(0), 1) != 0) {
                    R(3) = JCFP_RO_7968;
                    LFS(1, R(3) + 80);
                    return;
                }
            }
            R(3) = JCFP_RO_7968;
            LFS(1, R(3) + 72);
            return;
        }
        R(3) = 0x80930000u;
        LFS(1, F_0);
        return;
    }
    R(3) = JCFP_RO_7968;
    LFS(1, R(3) + 64);
}

/* 0x808116C0: not read further (by use): calls GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, setFrameForEntry__Q23m3d11anmTexPat_cFfi, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi */
static void jcfp_116c0(GM_CTX) {
    I2_FN(0x808116C0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80960000u;
    NV_R(31, JCFP_RO_7968);
    NV_R(30, R(4));
    R(4) = R(5) - 384;
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x808116F8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1512, R(3));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1516;
    R(7) = 1;
    BL(0x80811718u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    LFS(1, R(31) + 184);
    int skip_10 = 0;
    int skip_11 = 0;
    int skip_12 = 0;
    int skip_13 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(30), 1) == 0) {
            skip_10 = 1;
        }
        if (!skip_10) {
            if (CMPS(R(30), 2) == 0) {
                skip_11 = 1;
            }
            if (!skip_11) {
                if (CMPS(R(30), 3) == 0) {
                    skip_12 = 1;
                }
                if (!skip_12) {
                    skip_13 = 1;
                }
            }
        }
    }
    if (!skip_13) {
        if (!skip_12) {
            if (!skip_11) {
                if (!skip_10) {
                    LFS(1, R(31) + 192);
                    skip_13 = 1;
                }
                if (!skip_13) {
                    LFS(1, R(31) + 164);
                    skip_13 = 1;
                }
            }
            if (!skip_13) {
                LFS(1, R(31) + 228);
                skip_13 = 1;
            }
        }
        if (!skip_13) {
            LFS(1, R(31) + 204);
        }
    }
    R(3) = R(29) + 1516;
    R(4) = 0;
    BL(0x80811768u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) + 184);
    R(3) = R(29) + 1516;
    R(4) = 0;
    BL(0x80811778u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x808117A0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, jcfp_11950; fields + 1848 */
static void jcfp_117a0(GM_CTX) {
    I2_FN(0x808117A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 299;
    BL(0x808117C4u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        if (CMPU(R(31), R(30)) != 0) {
            LFS(0, R(31) + 180);
            R(3) = R(31);
            LFS(1, R(31) + 176);
            LFS(2, R(31) + 172);
            STFS(sp + 32, 2);
            STFS(sp + 36, 1);
            STFS(sp + 40, 0);
            R(12) = gm_u32(R(31) + 96);
            R(12) = gm_u32(R(12) + 788);
            ctx->ctr = R(12);
            { ctx->lr = 0x80811800u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, sp + 36);
            R(3) = R(30);
            R(4) = sp + 32;
            R(5) = R(31) + 232;
            FS(0, F(0) - F(1));
            STFS(sp + 36, 0);
            BL(0x8081181Cu, hle_fn_2_A41A0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                return;
            }
        }
        R(4) = R(31);
        R(3) = 299;
        BL(0x80811838u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(31, R(3));
    }
    R(3) = 297;
    R(4) = 0;
    BL(0x80811850u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 180);
        LFS(1, R(3) + 176);
        LFS(2, R(3) + 172);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x80811884u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 24);
        R(3) = R(30);
        R(4) = sp + 20;
        R(5) = R(31) + 232;
        FS(0, F(0) - F(1));
        STFS(sp + 24, 0);
        BL(0x808118A0u, hle_fn_2_A41A0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 13;
    R(4) = 0;
    BL(0x808118BCu, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        if (CMPS(R(31), 0) != 0) {
            R(0) = gm_u32(R(30) + 1848);
            if (CMPU(R(31), R(0)) != 0) {
                LFS(0, R(31) + 180);
                R(3) = R(30);
                LFS(1, R(31) + 176);
                R(4) = sp + 8;
                LFS(2, R(31) + 172);
                R(5) = R(31) + 232;
                STFS(sp + 8, 2);
                STFS(sp + 12, 1);
                STFS(sp + 16, 0);
                BL(0x80811900u, hle_fn_2_A41A0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 1;
                    return;
                }
            }
        }
        R(4) = R(31);
        R(3) = 13;
        BL(0x8081191Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(31, R(3));
    }
    R(3) = 0;
}

/* 0x80811950: not read further (by use): no calls; fields + 172, + 176, + 232, + 236, + 240 */
static void jcfp_11950(GM_CTX) {
    GM_FN(0x80811950u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(7) = JCFP_RO_7968;
    LFS(0, R(5) + 4);
    LFS(1, R(3) + AC_SPEED_Y);
    R(6) = R(7) + 0;
    LFS(4, R(3) + AC_SPEED_Z);
    FS(5, F(1) - F(0));
    LFS(0, R(6) + 112);
    LFS(3, R(5) + 8);
    LFS(2, R(3) + AC_SPEED_X);
    LFS(1, R(5) + 0);
    FS(6, F(5) * F(0));
    LFS(0, R(7) + 184);
    FS(3, F(4) - F(3));
    FS(1, F(2) - F(1));
    STFS(sp + 12, 5);
    cr_fcmp(ctx, 0, F(6), F(0));
    STFS(sp + 8, 1);
    STFS(sp + 16, 3);
    if (CR_BIT(ctx, 1)) {
        FU(6) = FU(0);
    }
    R(5) = R(7) + 0;
    LFS(3, R(3) + 176);
    LFS(2, R(5) + 104);
    LFS(1, sp + 12);
    LFS(0, R(5) + 112);
    FS(2, F(3) + F(2));
    LFS(4, R(7) + 184);
    FS(0, F(1) * F(0));
    FS(6, F(2) + F(6));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(0);
    }
    R(5) = R(7) + 0;
    LFS(3, R(3) + 176);
    LFS(0, R(5) + 100);
    LFS(2, sp + 8);
    FS(3, F(3) + F(0));
    LFS(1, R(5) + 112);
    LFS(0, R(7) + 184);
    FS(5, F(2) * F(1));
    FS(7, F(3) + F(4));
    cr_fcmp(ctx, 0, F(5), F(0));
    if (CR_BIT(ctx, 1)) {
        FU(5) = FU(0);
    }
    R(5) = R(7) + 0;
    LFS(0, R(7) + 260);
    LFS(1, R(5) + 108);
    LFS(2, R(3) + 172);
    FS(3, F(1) * F(0));
    LFS(1, sp + 8);
    LFS(0, R(5) + 112);
    LFS(4, R(7) + 184);
    FS(2, F(2) - F(3));
    FS(0, F(1) * F(0));
    FS(5, F(2) + F(5));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(0);
    }
    R(5) = R(7) + 0;
    LFS(0, R(4) + 4);
    LFS(3, R(5) + 108);
    LFS(2, R(7) + 260);
    cr_fcmp(ctx, 0, F(6), F(0));
    LFS(1, R(3) + 172);
    FS(2, F(3) * F(2));
    FS(1, F(1) + F(2));
    FS(1, F(1) + F(4));
    if (CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(0), F(7));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(4) + 0);
            cr_fcmp(ctx, 0, F(5), F(0));
            if (CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 0)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x80811AA0: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv; fields + 1848 */
static void jcfp_11aa0(GM_CTX) {
    I2_FN(0x80811AA0u);
    NV_R(31, gm_u32(R(3) + 1848));
    R(3) = gm_u32(R(31) + 3560);
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 340);
    if (CMPS(R(0), 159) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = 21;
        R(12) = gm_u32(R(12) + 956);
        ctx->ctr = R(12);
        { ctx->lr = 0x80811AE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(0), 21) == 0) {
        R(3) = R(3) + 40;
        BL(0x80811AF4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = 20;
            R(12) = gm_u32(R(12) + 956);
            ctx->ctr = R(12);
            { ctx->lr = 0x80811B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80811B30: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv; fields + 1848 */
static void jcfp_11b30(GM_CTX) {
    I2_FN(0x80811B30u);
    NV_R(31, gm_u32(R(3) + 1848));
    NV_R(30, gm_u32(R(31) + 3560));
    R(3) = gm_u32(R(30) + 4);
    R(0) = gm_u32(R(3) + 340);
    if (CMPS(R(0), 20) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = 21;
        R(12) = gm_u32(R(12) + 956);
        ctx->ctr = R(12);
        { ctx->lr = 0x80811B74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(30) + 4);
        R(4) = 0x80930000u;
        R(5) = gm_u32(R(30) + 4);
        R(12) = gm_u32(R(3) + 0);
        LFS(1, R(5) + 80);
        LFS(0, F_1);
        R(12) = gm_u32(R(12) + 132);
        FS(1, F(1) - F(0));
        ctx->ctr = R(12);
        { ctx->lr = 0x80811B9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(30) + 4);
        R(4) = 0x80930000u;
        LFS(1, F_M1);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 140);
        ctx->ctr = R(12);
        { ctx->lr = 0x80811BB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(0), 21) == 0) {
        R(3) = R(3) + 40;
        BL(0x80811BCCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = 159;
            R(12) = gm_u32(R(12) + 956);
            ctx->ctr = R(12);
            { ctx->lr = 0x80811BECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80811C10: not read further (by use): calls fn_800A55C0; fields + 3726 */
static void jcfp_11c10(GM_CTX) {
    I2_FN(0x80811C10u);
    NV_R(31, R(3));
    BL(0x80811C28u, fn_800A55C0);
    R(0) = 0;
    st16(base, (R(31) + 3726), R(0));
}

/* 0x80811C50: a tail call to fn_800A5610 (no StateID or vtable here refers to it) (by use) */
static void jcfp_thunk_11c50(GM_CTX) {
    fn_800A5610(ctx, base); return;
}

/* 0x80811C60: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, fn_8015F470, checkFoot__5dBc_cFv, jcfp_11270; fields + 96, + 232, + 236, + 1348, + 1856, + 1860 */
static void jcfp_11c60(GM_CTX) {
    I2_FN(0x80811C60u);
    gptr sp = gm_frame_sp;
    NV_R(31, JCFP_RO_7968);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80811C9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811CB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811CC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80811CCCu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80811CD4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80811CDCu, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811D08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(30) + AC_ACCEL_Y;
    BL(0x80811D14u, fn_8015F470);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 856);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811D28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 852);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811D40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(30) + AC_ACCEL_F;
    BL(0x80811D4Cu, fn_8015F470);
    R(3) = R(30) + 492;
    BL(0x80811D54u, checkFoot__5dBc_cFv_8006DB30);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
        R(3) = (int16_t)ld16(base, (R(30) + 1860));
        R(0) = 0x43300000u;
        gm_set_u32(sp + 8, R(0));
        R(4) = R(31) + 0;
        R(0) = R(3) ^ 0x80000000u;
        { uint32_t ea_ = (R(31) + 216); FU(1) = ld64(base, ea_); }
        gm_set_u32(sp + 12, R(0));
        LFS(5, R(4) + 160);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        LFS(4, R(30) + 1856);
        FS(0, F(0) - F(1));
        LFS(3, R(31) + 272);
        LFS(2, R(30) + AC_SPEED_X);
        LFS(1, R(4) + 156);
        FS(3, F(4) * F(3));
        FS(0, F(0) * F(5));
        FS(1, F(2) * F(1));
        STFS(R(30) + 1856, 3);
        FU(0) = fctiw_bits(F(0), 1);
        STFS(R(30) + AC_SPEED_X, 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 20);
        st16(base, (R(30) + 1860), R(0));
    }
    R(3) = R(30);
    BL(0x80811DD4u, hle_fn_2_A3AC0);
}

/* 0x80811E00: not read further (by use): no calls */
static void jcfp_11e00(GM_CTX) {
    R(3) = JCFP_RO_7968;
    LFS(0, R(3) + 16);
    FU(1) = FU(0) ^ 0x8000000000000000ull;
}

/* 0x80811E20: not read further (by use): no calls */
static void jcfp_11e20(GM_CTX) {
    R(3) = JCFP_RO_7968;
    LFS(1, R(3) + 20);
}

/* 0x80811E30: not read further (by use): no calls; fields + 96 */
static void jcfp_11e30(GM_CTX) {
    R(4) = 0x80930000u;
    R(0) = 0;
    LFS(0, F_0);
    R(4) = 0x80930000u;
    STFS(R(3) + AC_ACCEL_F, 0);
    LFS(1, F_0_15);
    STFS(R(3) + AC_ACCEL_Y, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    gm_set_u32(R(3) + 3728, R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 736);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80811E70: (empty; no StateID or vtable here refers to it) (by use) */
static void jcfp_noop_11e70(GM_CTX) {
    return;
}

/* 0x80811E80: not read further (by use): calls fn_800A4E90, startPatternRumble__Q23EGG14CoreControllerFPCcib, setFlag__10daPlBase_cFi, clearFlag__10daPlBase_cFi, isAnimationDone__Q23m3d6fanm_cFv, HandleXSpeed ..; fields + 96, + 236, + 258, + 1348, + 1848, + 1928, + 3369, + 3379 */
static void jcfp_11e80(GM_CTX) {
    I2_FN(0x80811E80u);
    gptr sp = gm_frame_sp;
    NV_R(31, JCFP_RO_7968);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80811EC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 932);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80811EDCu, fn_800A4E90);
    R(0) = gm_u8(R(30) + 3379);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_14 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 3380);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(30) + 3369);
            if (CMPS(R(0), 0) == 0) skip_14 = 1;
        }
    }
    if (!skip_14) {
        R(0) = 1;
        gm_set_u8(R(30) + 3733, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(30) + 3369);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(30) + 3744);
        R(0) = 1;
        gm_set_u8(R(30) + 3740, (uint8_t)R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(30) + 3744, R(0));
    }
    R(0) = gm_u8(R(30) + 3369);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(30) + 1848);
        NV_R(29, JCFP_DATA_FECC);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80811F50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24536);
        R(0) = (int8_t)R(0);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u8(R(3) + 85);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(3) + 4);
            R(3) = PAD_CORES;
            R(4) = R(29);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = 0;
            R(3) = gm_u32(R(3) + R(0));
            R(6) = 0;
            BL(0x80811F9Cu, startPatternRumble__Q23EGG14CoreControllerFPCcib_802BC980);
        }
    }
    R(0) = gm_u32(R(30) + 1928);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(30) + 1848);
        R(4) = 148;
        BL(0x80811FB4u, hle_setFlag__10daPlBase_cFi);
    } else {
        R(3) = gm_u32(R(30) + 1848);
        R(4) = 148;
        BL(0x80811FC4u, hle_clearFlag__10daPlBase_cFi);
    }
    R(3) = R(30) + 1412;
    BL(0x80811FCCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 284);
        STFS(R(30) + AC_POS_Z, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80811FF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812004u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8081200Cu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80812014u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8081201Cu, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812030u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812048u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(30) + AC_ACCEL_Y;
    BL(0x80812054u, fn_8015F470);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 856);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812068u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 852);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812080u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(30) + AC_ACCEL_F;
    BL(0x8081208Cu, fn_8015F470);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x808120A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x808120B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x808120C4u, fn_800A4480);
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x808120D0u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(30) + 492;
    BL(0x808120F4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(30);
    BL(0x80812118u, hle_fn_2_A3AC0);
    R(4) = R(30);
    R(3) = sp + 16;
    BL(0x80812124u, fn_800A42B0);
    LFS(0, sp + 16);
    STFS(R(30) + 3676, 0);
    LFS(0, sp + 20);
    STFS(R(30) + 3680, 0);
    LFS(0, sp + 24);
    STFS(R(30) + 3684, 0);
    LFS(0, sp + 28);
    STFS(R(30) + 3688, 0);
    LFS(0, sp + 32);
    STFS(R(30) + 3692, 0);
    LFS(0, sp + 36);
    STFS(R(30) + 3696, 0);
    LFS(0, sp + 40);
    STFS(R(30) + 3700, 0);
    LFS(0, sp + 44);
    STFS(R(30) + 3704, 0);
    LFS(0, sp + 48);
    STFS(R(30) + 3708, 0);
    LFS(0, sp + 52);
    STFS(R(30) + 3712, 0);
    LFS(0, sp + 56);
    STFS(R(30) + 3716, 0);
    LFS(0, sp + 60);
    STFS(R(30) + 3720, 0);
    R(0) = gm_u32(R(30) + 1928);
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        R(0) = 0x43300000u;
        gm_set_u32(sp + 64, R(0));
        R(4) = R(31) + 0;
        R(0) = R(3) ^ 0x80000000u;
        { uint32_t ea_ = (R(31) + 216); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 68, R(0));
        R(3) = R(30) + 3402;
        LFS(0, R(4) + 52);
        R(5) = 768;
        { uint32_t ea_ = sp + 64; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 72; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 76);
        R(4) = (int16_t)R(4);
        BL(0x808121D8u, hle_fn_8015F340);
    } else {
        R(3) = R(30) + 3402;
        R(4) = 0;
        R(5) = 768;
        BL(0x808121ECu, hle_fn_8015F340);
    }
    R(0) = ld16(base, (R(30) + 3402));
    R(3) = R(30) + 3676;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80812200u, hle_applyRotationY__4mMtxFPs);
    R(3) = gm_u32(R(30) + 1848);
    R(4) = R(30) + 3676;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 952);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80812220u, hle_fn_2_A3FF0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x80812230u, hle_fn_2_A42F0);
        R(0) = 20;
        gm_set_u32(R(30) + 3728, R(0));
    } else {
        R(3) = gm_u32(R(30) + 3728);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(30) + 3728, R(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(30);
            BL(0x80812254u, hle_fn_2_A4380);
        }
    }
    R(3) = gm_u32(R(30) + 1848);
    R(4) = 4;
    BL(0x80812260u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = JCFP_SID_DRONE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80812284u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808122B0: daJrClownForPlayer_c::initializeState_Drone (its StateID's, sinit) */
static void jcfp_initializeState_Drone(GM_CTX) {
    I2_FN(0x808122B0u);
    R(4) = 0x80930000u;
    LFS(0, F_0);
    NV_R(31, R(3));
    STFS(R(3) + AC_ACCEL_F, 0);
    STFS(R(3) + AC_ACCEL_Y, 0);
    R(3) = gm_u32(R(3) + 1848);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x808122E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(4) = 2;
    R(5) = 60;
    R(3) = (int8_t)R(0);
    BL(0x808122FCu, hideFukidashiTemporarily__8dGameComFiii_800B3750);
    R(3) = 0;
    R(0) = 1;
    gm_set_u32(R(31) + 1848, R(3));
    gm_set_u8(R(31) + 3732, (uint8_t)R(0));
}

/* 0x80812320: daJrClownForPlayer_c::finalizeState_Drone (its StateID's, sinit) */
static void jcfp_finalizeState_Drone(GM_CTX) {
    return;
}

/* 0x80812330: daJrClownForPlayer_c::executeState_Drone (its StateID's, sinit) */
static void jcfp_executeState_Drone(GM_CTX) {
    I2_FN(0x80812330u);
    NV_R(31, JCFP_RO_7968);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8081236Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80812378u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(30) + 492;
    BL(0x8081239Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 840);
            ctx->ctr = R(12);
            { ctx->lr = 0x808123C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(1, R(30) + 1856);
            R(0) = 0;
            LFS(0, R(31) + 272);
            st16(base, (R(30) + 1860), R(0));
            R(3) = R(30);
            FS(0, F(1) * F(0));
            R(4) = JCFP_SID_DEMOWAIT;
            STFS(R(30) + 1856, 0);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x808123FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30);
    BL(0x80812404u, hle_fn_2_A3AC0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812418u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081242Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80812434u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x8081243Cu, hle_HandleYSpeed);
    R(3) = R(31) + 0;
    LFS(0, R(30) + AC_SPEED_Y);
    LFS(1, R(3) + 32);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 1)) {
        FU(0) = FU(1);
    }
    STFS(R(30) + AC_SPEED_Y, 0);
    R(3) = R(30);
    BL(0x80812460u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812474u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081248Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(30) + AC_ACCEL_Y;
    BL(0x80812498u, fn_8015F470);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 856);
    ctx->ctr = R(12);
    { ctx->lr = 0x808124ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 852);
    ctx->ctr = R(12);
    { ctx->lr = 0x808124C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(30) + AC_ACCEL_F;
    BL(0x808124D0u, fn_8015F470);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x808124E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x808124F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80812508u, fn_800A4480);
}

/* 0x80812530: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul; fields + 840, + 1848, + 1860 (by use) */
static void jcfp_playSound_2530(GM_CTX) {
    I2_FN(0x80812530u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    R(8) = 0;
    R(7) = 60;
    LFS(0, F_0);
    R(5) = 0x80430000u;
    NV_R(30, R(3));
    R(4) = R(30) + AC_POS_X;
    R(0) = gm_u8(R(3) + 840);
    STFS(R(3) + AC_ACCEL_F, 0);
    R(6) = R(0) ^ 0x1u;
    R(0) = 1;
    STFS(R(3) + AC_ACCEL_Y, 0);
    st16(base, (R(3) + 1860), R(8));
    STFS(R(3) + AC_SPEED_Y, 0);
    gm_set_u32(R(3) + 3408, R(7));
    gm_set_u8(R(3) + 840, (uint8_t)R(6));
    gm_set_u32(R(3) + 864, R(0));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    BL(0x80812594u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 316;
    R(6) = 0;
    BL(0x808125A8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = gm_u32(R(30) + 1848);
    R(4) = 48;
    R(5) = 0;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 1076);
    ctx->ctr = R(12);
    { ctx->lr = 0x808125C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808125E0: not read further (by use): no calls */
static void jcfp_125e0(GM_CTX) {
    { uint32_t ea_ = R(3) + 3756; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808125F0: not read further (by use): calls testFlag__10daPlBase_cFi, doSpriteMovement, checkHead__5dBc_cFUl, checkFootEnm__5dBc_cFv, jcfp_11270, fn_800A42B0 ..; fields + 96, + 232, + 258, + 864, + 1848, + 3402, + 3404, + 3408 */
static void jcfp_125f0(GM_CTX) {
    I2_FN(0x808125F0u);
    gptr sp = gm_frame_sp;
    R(4) = 80;
    R(0) = 0x43300000u;
    NV_R(31, JCFP_RO_7968);
    NV_R(30, R(3));
    gm_set_u32(sp + 64, R(0));
    R(3) = gm_u32(R(3) + 1848);
    gm_set_u32(sp + 72, R(0));
    BL(0x80812630u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = ld16(base, (R(30) + 3404));
        R(3) = R(30);
        R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        R(0) = (int16_t)R(0);
        R(0) = R(4) + R(0);
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 828);
        ctx->ctr = R(12);
        { ctx->lr = 0x80812660u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 832);
        ctx->ctr = R(12);
        { ctx->lr = 0x80812674u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x8081267Cu, hle_doSpriteMovement);
        R(3) = R(30) + 492;
        R(4) = 0;
        BL(0x80812688u, checkHead__5dBc_cFUl_8006EF40);
        R(3) = R(30) + 492;
        BL(0x80812690u, checkFootEnm__5dBc_cFv_80072BC0);
        R(3) = R(30);
        BL(0x80812698u, hle_fn_2_A3AC0);
        R(4) = R(30);
        R(3) = sp + 16;
        BL(0x808126A4u, fn_800A42B0);
        LFS(0, sp + 16);
        R(3) = R(30) + 3676;
        STFS(R(30) + 3676, 0);
        R(4) = sp + 8;
        LFS(0, sp + 20);
        STFS(R(30) + 3680, 0);
        LFS(0, sp + 24);
        STFS(R(30) + 3684, 0);
        LFS(0, sp + 28);
        STFS(R(30) + 3688, 0);
        LFS(0, sp + 32);
        STFS(R(30) + 3692, 0);
        LFS(0, sp + 36);
        STFS(R(30) + 3696, 0);
        LFS(0, sp + 40);
        STFS(R(30) + 3700, 0);
        LFS(0, sp + 44);
        STFS(R(30) + 3704, 0);
        LFS(0, sp + 48);
        STFS(R(30) + 3708, 0);
        LFS(0, sp + 52);
        STFS(R(30) + 3712, 0);
        LFS(0, sp + 56);
        STFS(R(30) + 3716, 0);
        LFS(0, sp + 60);
        STFS(R(30) + 3720, 0);
        R(0) = ld16(base, (R(30) + 3404));
        R(5) = (int16_t)ld16(base, (R(30) + 3402));
        R(0) = (int16_t)R(0);
        R(0) = R(5) + R(0);
        st16(base, (R(30) + 3402), R(0));
        st16(base, sp + 8, R(0));
        BL(0x80812728u, hle_applyRotationY__4mMtxFPs);
        R(3) = gm_u32(R(30) + 1848);
        R(4) = R(30) + 3676;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 952);
        ctx->ctr = R(12);
        { ctx->lr = 0x80812740u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(30);
        BL(0x8081274Cu, hle_fn_2_A3930);
    }
    R(4) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    int skip_15 = 0;
    int skip_16 = 0;
    int skip_17 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 2) == 0) {
            skip_15 = 1;
        }
        if (!skip_15) {
            if (CMPS(R(4), 3) == 0) {
                skip_16 = 1;
            }
            if (!skip_16) {
                skip_17 = 1;
            }
        }
    }
    if (!skip_17) {
        if (!skip_16) {
            if (!skip_15) {
                R(3) = gm_u32(R(30) + 1848);
                R(4) = 80;
                BL(0x80812778u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) != 0) {
                    skip_17 = 1;
                }
                if (!skip_17) {
                    R(3) = gm_u32(R(30) + 1848);
                    R(4) = 159;
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 956);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80812798u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(30) + 3756);
                    R(3) = R(30) + 3756;
                    R(6) = R(30) + AC_POS_X;
                    R(12) = gm_u32(R(12) + 160);
                    R(4) = JCFP_DATA_FEE4;
                    R(5) = 0;
                    R(7) = 0;
                    R(8) = 0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808127C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = gm_u32(R(30) + 864);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 864, R(0));
                    skip_17 = 1;
                }
            }
            if (!skip_17) {
                R(3) = gm_u32(R(30) + 3408);
                { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(30) + 3408, R(0));
                if (!CR_BIT(ctx, 0)) {
                    skip_17 = 1;
                }
                if (!skip_17) {
                    R(0) = R(4) + 1;
                    gm_set_u32(R(30) + 864, R(0));
                    skip_17 = 1;
                }
            }
        }
        if (!skip_17) {
            R(0) = (int16_t)ld16(base, (R(30) + 3404));
            R(3) = R(31) + 0;
            { uint32_t ea_ = (R(31) + 216); FU(2) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 68, R(0));
            LFS(3, R(3) + 44);
            { uint32_t ea_ = sp + 64; FU(1) = ld64(base, ea_); }
            LFS(0, R(31) + 184);
            FS(1, F(1) - F(2));
            FS(1, F(1) * F(3));
            FU(1) = fctiw_bits(F(1), 1);
            { uint32_t ea_ = sp + 80; st64(base, ea_, FU(1)); }
            R(0) = gm_u32(sp + 84);
            st16(base, (R(30) + 3404), R(0));
            R(0) = (int16_t)R(0);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 76, R(0));
            { uint32_t ea_ = sp + 72; FU(1) = ld64(base, ea_); }
            FS(31, F(1) - F(2));
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 1)) {
                FU(31) = FU(31) ^ 0x8000000000000000ull;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 884);
            ctx->ctr = R(12);
            { ctx->lr = 0x80812860u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (int16_t)R(3);
            { uint32_t ea_ = (R(31) + 216); FU(1) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 68, R(0));
            { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
            FS(3, F(0) - F(1));
            cr_fcmp(ctx, 0, F(3), F(31));
            if (CR_BIT(ctx, 0)) {
                FU(3) = FU(31);
            }
            R(0) = (int16_t)ld16(base, (R(30) + 3404));
            { uint32_t ea_ = (R(31) + 216); FU(2) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 76, R(0));
            LFS(0, R(31) + 184);
            { uint32_t ea_ = sp + 72; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(31) + 192);
            } else {
                LFS(0, R(31) + 196);
            }
            FS(2, F(0) * F(3));
            R(4) = R(31) + 0;
            LFS(1, R(30) + AC_SPEED_X);
            R(3) = R(30);
            LFS(0, R(4) + 44);
            FU(2) = fctiw_bits(F(2), 1);
            FS(0, F(1) * F(0));
            { uint32_t ea_ = sp + 80; st64(base, ea_, FU(2)); }
            R(0) = gm_u32(sp + 84);
            st16(base, (R(30) + 3404), R(0));
            STFS(R(30) + AC_SPEED_X, 0);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 880);
            ctx->ctr = R(12);
            { ctx->lr = 0x808128F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(1, R(30) + AC_SPEED_X);
            R(0) = 2816;
            LFS(0, R(31) + 184);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (v_ >> 31); }
            R(5) = (int16_t)ld16(base, (R(30) + 3404));
            cr_fcmp(ctx, 0, F(1), F(0));
            R(3) = rotl32(R(5), 1) & 0x1u;
            { uint64_t t_ = (uint64_t)(~R(5)) + (R(0)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
            { uint64_t t_ = (uint64_t)(R(4)) + (R(3)) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
            if (!CR_BIT(ctx, 1)) {
                FU(1) = FU(1) ^ 0x8000000000000000ull;
            }
            R(3) = R(31) + 0;
            LFS(0, R(3) + 48);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                if (CMPS(R(0), 0) != 0) {
                    LFS(0, R(31) + 184);
                    R(4) = 4;
                    STFS(R(30) + AC_SPEED_X, 0);
                    R(3) = gm_u32(R(30) + 1848);
                    BL(0x8081294Cu, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) != 0) {
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = JCFP_SID_DRONE;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80812970u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = JCFP_SID_MOVE;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80812990u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
    R(12) = gm_u32(R(30) + 3756);
    R(3) = R(30) + 3756;
    R(4) = R(30) + AC_POS_X;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x808129B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808129D0: daJrClownForPlayer_c::initializeState_EndDemo (its StateID's, sinit) */
static void jcfp_initializeState_EndDemo(GM_CTX) {
    I2_FN(0x808129D0u);
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(1, F_0);
    NV_R(31, 1);
    LFS(0, F_M0_4);
    NV_R(30, R(3));
    STFS(R(3) + AC_ACCEL_F, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
    gm_set_u8(R(3) + 3724, (uint8_t)R(31));
    R(3) = R(3) + 3448;
    BL(0x80812A10u, hle_release__9dBg_ctr_cFv);
    R(3) = gm_u32(R(30) + 1848);
    R(0) = 0;
    gm_set_u8(R(30) + 3732, (uint8_t)R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(30) + 864, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 148;
        BL(0x80812A30u, hle_clearFlag__10daPlBase_cFi);
    }
    R(3) = 0;
    R(0) = 120;
    gm_set_u8(R(30) + 3752, (uint8_t)R(3));
    st16(base, (R(30) + 1280), R(0));
}

/* 0x80812A60: daJrClownForPlayer_c::finalizeState_EndDemo (its StateID's, sinit) */
static void jcfp_finalizeState_EndDemo(GM_CTX) {
    return;
}

/* 0x80812A70: daJrClownForPlayer_c::executeState_EndDemo (its StateID's, sinit) */
static void jcfp_executeState_EndDemo(GM_CTX) {
    I2_FN(0x80812A70u);
    gptr sp = gm_frame_sp;
    NV_R(31, JCFP_RO_7968);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80812AB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x80812ABCu, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, R(31) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(29) + AC_SPEED_Y, 0);
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812AECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812B00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80812B08u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x80812B10u, hle_HandleYSpeed);
    R(3) = R(31) + 0;
    LFS(0, R(29) + AC_SPEED_Y);
    LFS(1, R(3) + 32);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 1)) {
        FU(0) = FU(1);
    }
    STFS(R(29) + AC_SPEED_Y, 0);
    R(3) = R(29);
    BL(0x80812B34u, hle_doSpriteMovement);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812B48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812B60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(29) + AC_ACCEL_Y;
    BL(0x80812B6Cu, fn_8015F470);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 856);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812B80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 852);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812B98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(29) + AC_ACCEL_F;
    BL(0x80812BA4u, fn_8015F470);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x80812BB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 1848);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(29) + AC_ANGLE_Y;
        R(4) = 0;
        R(5) = 1536;
        BL(0x80812BD4u, hle_SmoothRotation__FPsss);
    }
    R(0) = gm_u32(R(29) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_19 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_19 = 1;
        }
        if (!skip_19) {
            return;
        }
    }
    if (!skip_19) {
        R(0) = gm_u32(R(29) + 1848);
        if (CMPS(R(0), 0) != 0) {
            R(4) = R(29);
            R(3) = sp + 16;
            BL(0x80812C04u, fn_800A42B0);
            LFS(0, sp + 16);
            R(3) = R(29) + 3676;
            STFS(R(29) + 3676, 0);
            R(4) = sp + 8;
            LFS(0, sp + 20);
            STFS(R(29) + 3680, 0);
            LFS(0, sp + 24);
            STFS(R(29) + 3684, 0);
            LFS(0, sp + 28);
            STFS(R(29) + 3688, 0);
            LFS(0, sp + 32);
            STFS(R(29) + 3692, 0);
            LFS(0, sp + 36);
            STFS(R(29) + 3696, 0);
            LFS(0, sp + 40);
            STFS(R(29) + 3700, 0);
            LFS(0, sp + 44);
            STFS(R(29) + 3704, 0);
            LFS(0, sp + 48);
            STFS(R(29) + 3708, 0);
            LFS(0, sp + 52);
            STFS(R(29) + 3712, 0);
            LFS(0, sp + 56);
            STFS(R(29) + 3716, 0);
            LFS(0, sp + 60);
            STFS(R(29) + 3720, 0);
            R(0) = ld16(base, (R(29) + 3402));
            st16(base, sp + 8, R(0));
            BL(0x80812C78u, hle_applyRotationY__4mMtxFPs);
            R(3) = gm_u32(R(29) + 1848);
            R(4) = R(29) + 3676;
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 952);
            ctx->ctr = R(12);
            { ctx->lr = 0x80812C90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(29) + 492;
        BL(0x80812C98u, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_18 = 0;
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(29) + AC_SPEED_Y);
            LFS(4, R(31) + 184);
            cr_fcmp(ctx, 0, F(0), F(4));
            if (!CR_BIT(ctx, 0)) {
                skip_18 = 1;
            }
            if (!skip_18) {
                LFS(3, R(29) + AC_SPEED_X);
                R(0) = 0;
                LFS(2, R(31) + 292);
                R(3) = R(29);
                LFS(1, R(29) + 1856);
                LFS(0, R(31) + 272);
                FS(2, F(3) * F(2));
                STFS(R(29) + AC_SPEED_Y, 4);
                FS(0, F(1) * F(0));
                STFS(R(29) + AC_SPEED_X, 2);
                st16(base, (R(29) + 1860), R(0));
                STFS(R(29) + 1856, 0);
                BL(0x80812CE4u, hle_fn_2_A3BB0);
                R(3) = gm_u32(R(29) + 864);
                R(0) = R(3) + 1;
                gm_set_u32(R(29) + 864, R(0));
                skip_18 = 1;
            }
        }
        if (!skip_18) {
            R(0) = gm_u32(R(29) + 1848);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(29) + AC_ANGLE_Y;
                R(4) = 0;
                R(5) = 256;
                BL(0x80812D10u, hle_SmoothRotation__FPsss);
            }
        }
        R(0) = ld16(base, (R(29) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(29);
            BL(0x80812D24u, hle_fn_2_A3BB0);
            R(3) = gm_u32(R(29) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(29) + 864, R(0));
        }
        R(3) = R(29);
        BL(0x80812D38u, hle_fn_2_A3AC0);
        return;
    }
    NV_R(30, gm_u32(R(29) + 1848));
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    int skip_20 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x80812D5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, R(30) + 176);
        LFS(0, R(29) + AC_POS_Y);
        FS(0, F(2) - F(0));
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 1)) {
            skip_20 = 1;
        }
        if (!skip_20) {
            LFS(0, R(31) + 296);
            R(0) = 0;
            STFS(R(29) + AC_POS_Z, 0);
            R(3) = R(29);
            gm_set_u32(R(29) + 1848, R(0));
            R(4) = JCFP_SID_DEMOWAIT;
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80812D9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_20 = 1;
        }
    }
    if (!skip_20) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = JCFP_SID_DEMOWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80812DBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29) + 492;
    BL(0x80812DC4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + AC_SPEED_Y);
        LFS(2, R(31) + 184);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (CR_BIT(ctx, 0)) {
            LFS(1, R(29) + AC_SPEED_X);
            LFS(0, R(31) + 292);
            STFS(R(29) + AC_SPEED_Y, 2);
            FS(0, F(1) * F(0));
            STFS(R(29) + AC_SPEED_X, 0);
        }
        LFS(1, R(29) + 1856);
        R(0) = 0;
        LFS(0, R(31) + 272);
        st16(base, (R(29) + 1860), R(0));
        FS(0, F(1) * F(0));
        STFS(R(29) + 1856, 0);
    }
    R(3) = R(29);
    BL(0x80812E10u, hle_fn_2_A3AC0);
}

/* 0x80812E40: a member's virtual (its vtable 0x809602B0 + 0xC) (by use) */
static void jcfp_mvt02B0_C(GM_CTX) {
    I2_FN(0x80812E40u);
    gptr sp = gm_frame_sp;
    cr_cmp_u(ctx, 0, R(4), 0x3u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x80812E70u, hle_fn_80241710);
        R(5) = gm_u32(R(30) + 4);
        R(3) = R(31);
        R(4) = sp + 8;
        LFS(0, R(5) + 1852);
        STFS(sp + 8, 0);
        BL(0x80812E88u, hle_fn_80241AA0);
    }
}

/* 0x80812EA0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void jcfp_playSound_2ea0(GM_CTX) {
    I2_FN(0x80812EA0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x80812EC8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1461;
    R(6) = 0;
    BL(0x80812EDCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80812EF0: not read further (by use): no calls */
static void jcfp_12ef0(GM_CTX) {
    R(3) = JCFP_RO_7968;
    LFS(1, R(3) + 128);
}

/* 0x80812F00: not read further (by use): no calls */
static void jcfp_12f00(GM_CTX) {
    R(3) = JCFP_RO_7968;
    LFS(1, R(3) + 124);
}

/* 0x80812F10: not read further (by use): no calls */
static void jcfp_12f10(GM_CTX) {
    R(3) = 2;
}

/* 0x80812F20: (empty; no StateID or vtable here refers to it) (by use) */
static void jcfp_noop_12f20(GM_CTX) {
    return;
}

/* 0x80812F30: (empty; no StateID or vtable here refers to it) (by use) */
static void jcfp_noop_12f30(GM_CTX) {
    return;
}

/* 0x80812F40: not read further (by use): no calls */
static void jcfp_12f40(GM_CTX) {
    R(3) = 3;
}

/* 0x80812F50: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void jcfp_sinit(GM_CTX) {
    I2_FN(0x80812F50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    R(6) = 0x80930000u;
    NV_R(27, JCFP_PROFILE);
    R(5) = R(27) + 1464;
    R(11) = gm_u32(R(27) + 1464);
    R(4) = R(27) + 1476;
    R(3) = R(27) + 1488;
    R(10) = gm_u32(R(5) + 4);
    R(12) = R(27) + 12;
    LFS(0, F_14_7A48);
    NV_R(26, JCFP_BSS_98A0);
    R(9) = gm_u32(R(5) + 8);
    NV_R(24, R(27) + 1644);
    R(8) = gm_u32(R(27) + 1476);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1488);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    STFS(R(12) + 8, 0);
    STFS(R(12) + 12, 0);
    gm_set_u32(sp + 152, R(11));
    gm_set_u32(sp + 156, R(10));
    gm_set_u32(sp + 160, R(9));
    gm_set_u32(sp + 164, R(8));
    gm_set_u32(sp + 168, R(7));
    gm_set_u32(sp + 172, R(6));
    gm_set_u32(sp + 176, R(5));
    gm_set_u32(sp + 180, R(4));
    gm_set_u32(sp + 184, R(0));
    BL(0x80812FE4u, hle_fn_2_A5CD0);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(26) + 12;
    BL(0x80812FF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 12;
    NV_R(24, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(11) = gm_u32(sp + 184);
    NV_R(29, JCFP_DATA_050C);
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    NV_R(30, 0x80810000u);
    R(8) = gm_u32(sp + 172);
    NV_R(28, JCFP_DATA_0540);
    R(7) = gm_u32(sp + 152);
    R(4) = R(30) + 13312;
    R(6) = gm_u32(sp + 156);
    R(5) = R(26) + 0;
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
    gm_set_u32(R(26) + 12, R(29));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80813068u, __register_global_object_8076D820);
    R(5) = R(27) + 1500;
    R(4) = R(27) + 1512;
    R(3) = R(27) + 1524;
    R(11) = gm_u32(R(27) + 1500);
    R(10) = gm_u32(R(5) + 4);
    NV_R(31, R(27) + 1684);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1512);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1524);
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
    BL(0x808130C4u, hle_fn_2_A5CC0);
    NV_R(25, R(3));
    R(4) = R(31);
    R(3) = R(26) + 76;
    BL(0x808130D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 76;
    NV_R(24, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) + 13312;
    R(11) = gm_u32(sp + 148);
    R(5) = R(26) + 64;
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
    gm_set_u32(R(26) + 76, R(29));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80813134u, __register_global_object_8076D820);
    R(3) = R(27) + 1536;
    R(6) = R(27) + 1548;
    R(5) = R(27) + 1560;
    NV_R(24, gm_u32(R(27) + 1536));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1720;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 144;
    R(10) = gm_u32(R(27) + 1548);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1560);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(24));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80813194u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 144;
    NV_R(24, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80810000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 13216;
    R(10) = gm_u32(sp + 92);
    R(5) = R(26) + 128;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x808131F4u, __register_global_object_8076D820);
    R(5) = R(27) + 1572;
    R(4) = R(27) + 1584;
    R(3) = R(27) + 1596;
    R(11) = gm_u32(R(27) + 1572);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 1756);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1584);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1596);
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
    BL(0x80813250u, hle_fn_2_A5CB0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 204;
    BL(0x80813260u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 204;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(30) + 13312;
    R(11) = gm_u32(sp + 76);
    R(5) = R(26) + 192;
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
    gm_set_u32(R(26) + 204, R(29));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x808132C0u, __register_global_object_8076D820);
    R(3) = R(27) + 1608;
    R(6) = R(27) + 1620;
    R(5) = R(27) + 1632;
    NV_R(25, gm_u32(R(27) + 1608));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1796;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 272;
    R(10) = gm_u32(R(27) + 1620);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1632);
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
    BL(0x80813320u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 272;
    NV_R(25, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 13216;
    R(11) = gm_u32(sp + 40);
    R(5) = R(26) + 256;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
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
    BL(0x8081337Cu, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* 0x80813460: not read further (by use): no calls */
static void jcfp_13460(GM_CTX) {
    R(3) = D_80357E9C;
}

/* 0x80813470: not read further (by use): no calls */
static void jcfp_13470(GM_CTX) {
    R(3) = D_80357E5C;
}

/* 0x80813480: not read further (by use): no calls */
static void jcfp_13480(GM_CTX) {
    R(3) = D_80357DDC;
}

/* 0x80813770: the profile's build (JR_FIRE): new daJrFire_c, its constructor inlined (the vtable 0x809605E8) */
static void jf_build(GM_CTX) {
    I2_FN(0x80813770u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 1848;
    BL(0x8081378Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8081379Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = JF_DATA_5418;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x808137B0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x808137C0u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1072, R(30));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(29) + 1088;
        gm_set_u32(R(29) + 1080, R(30));
        gm_set_u32(R(29) + 1084, R(30));
        BL(0x808137E0u, hle___ct__12mAllocator_cFv);
        NV_R(28, R(29) + 1160);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(28);
        gm_set_u32(R(29) + 1116, R(30));
        gm_set_u32(R(29) + 1120, R(30));
        BL(0x80813800u, hle___ct__Q23EGG6EffectFv);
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
        BL(0x80813830u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        gm_set_u32(R(27) + 276, R(30));
        R(8) = JF_VTABLE;
        R(3) = R(29) + 1760;
        R(4) = D_8076F520;
        gm_set_u32(R(27) + 280, R(30));
        R(5) = D_8076F390;
        R(6) = 12;
        R(7) = 2;
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(29) + 96, R(8));
        BL(0x80813878u, __construct_array_802DC9A0);
        gm_set_u32(R(29) + 1820, R(30));
        gm_set_u32(R(29) + 1824, R(30));
        R(4) = JF_MEMBER_VT_0758;
        R(3) = JF_DATA_B7D4;
        gm_set_u32(R(29) + 1816, R(4));
        gm_set_u32(R(29) + 1828, R(3));
        gm_set_u32(R(29) + 1832, R(30));
        gm_set_u32(R(29) + 1836, R(30));
        gm_set_u32(R(29) + 1840, R(30));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x808138C0: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv, __dt__13dActorState_cFv .. */
static void jf_138c0(GM_CTX) {
    I2_FN(0x808138C0u);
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
        BL(0x80813904u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80813918u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x488u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80813934u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80813948u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1076;
    R(4) = -1;
    BL(0x80813954u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1008;
    R(4) = -1;
    BL(0x80813960u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x8081396Cu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80813978u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80813988u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808139B0: a member (vtable 0x80960780)'s destructor (this, flags; vtable 0x80960780) (by use) */
static void jf_mvt0780_dtor(GM_CTX) {
    I2_FN(0x808139B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 8);
        R(4) = JF_MEMBER_VT_0780;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(0);
            BL(0x808139F4u, hle___dla__FPv);
            R(0) = 0;
            gm_set_u32(R(30) + 8, R(0));
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80813A0Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80813A30: a member (vtable 0x80960758)'s destructor (this, flags; vtable 0x80960758) (by use) */
static void jf_mvt0758_dtor(GM_CTX) {
    I2_FN(0x80813A30u);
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
        R(4) = JF_DATA_B7D4;
        gm_set_u32(R(3) + 12, R(4));
        if (CMPS(R(5), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(5) - 16;
                BL(0x80813A80u, hle___dla__FPv);
            }
            R(0) = 0;
            gm_set_u32(R(30) + 20, R(0));
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = gm_u32(R(30) + 8);
        R(4) = JF_MEMBER_VT_0780;
        gm_set_u32(R(30) + 0, R(4));
        if (CMPS(R(3), 0) != 0) {
            BL(0x80813AACu, hle___dla__FPv);
            R(0) = 0;
            gm_set_u32(R(30) + 8, R(0));
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80813AC4u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80813AE0: not read further (by use): calls fn_2_C2020_8082F7D0; fields + 4 */
static void jf_13ae0(GM_CTX) {
    I2_FN(0x80813AE0u);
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
        { ctx->lr = 0x80813B20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80813B34u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = JF_SID_BURNFLOOR;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80813B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 336);
            ctx->ctr = R(12);
            { ctx->lr = 0x80813B68u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 300);
            ctx->ctr = R(12);
            { ctx->lr = 0x80813B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 336);
        ctx->ctr = R(12);
        { ctx->lr = 0x80813B94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(4) + 45);
    if (CMPU(R(0), 0x2u) == 0) {
        R(0) = gm_u8(R(3) + 161);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(3) + 161, (uint8_t)R(0));
        R(3) = R(31);
        BL(0x80813BB8u, hle_fn_2_C2020);
    }
}

/* 0x80813BD0: not read further (by use): no calls */
static void jf_13bd0(GM_CTX) {
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = JF_BSS_AAEC;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80813BF0: daJrFire_c::create (vtable 0x809605E8 + 0x8) */
static void jf_create(GM_CTX) {
    I2_FN(0x80813BF0u);
    NV_R(31, R(3));
    BL(0x80813C08u, hle_fn_2_C1700);
    R(3) = R(31);
    R(4) = FN_JF_13AE0;
    gm_set_u32(R(31) + 388, R(4));
    BL(0x80813C1Cu, hle_GetObjectParent);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x80813C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(31) + 576, R(3));
    R(3) = R(31) + 1816;
    R(4) = 32;
    R(5) = 0;
    R(12) = gm_u32(R(31) + 1816);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80813C4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80930000u;
    R(4) = 0;
    LFS(0, F_0_7AE4);
    R(0) = 1200;
    gm_set_u32(R(31) + 1752, R(4));
    R(3) = 1;
    gm_set_u32(R(31) + 1756, R(4));
    STFS(R(31) + 1768, 0);
    STFS(R(31) + 1764, 0);
    STFS(R(31) + 1760, 0);
    STFS(R(31) + 1780, 0);
    STFS(R(31) + 1776, 0);
    STFS(R(31) + 1772, 0);
    gm_set_u32(R(31) + 1784, R(4));
    gm_set_u32(R(31) + 1788, R(4));
    STFS(R(31) + 1792, 0);
    st16(base, (R(31) + 1796), R(4));
    st16(base, (R(31) + 1798), R(4));
    st16(base, (R(31) + 1800), R(4));
    st16(base, (R(31) + 1802), R(4));
    st16(base, (R(31) + 1804), R(4));
    STFS(R(31) + 1808, 0);
    st16(base, (R(31) + 1812), R(0));
}

/* 0x80813CC0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064BE0, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1072 (by use) */
static void jf_createModel_3cc0(GM_CTX) {
    I2_FN(0x80813CC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, JF_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80813D00u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 40;
    R(3) = R(3) + 4;
    BL(0x80813D18u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) + 56;
    BL(0x80813D28u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x80813D4Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x80813D54u, hle_fn_80064BE0);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 56;
    BL(0x80813D60u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1072, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x80813D88u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1072);
    R(3) = R(29) + 1076;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1008;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x80813DA8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(29) + 1076;
    R(4) = 0;
    R(5) = 0;
    BL(0x80813DB8u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    R(4) = 0x80930000u;
    R(3) = R(29) + 1008;
    LFS(1, F_1_7AE8);
    R(4) = R(29) + 1076;
    BL(0x80813DCCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 976;
    BL(0x80813DD4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80813DF0: daJrFire_c::doDelete (vtable 0x809605E8 + 0x14) */
static void jf_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80813E00: daJrFire_c::execute (vtable 0x809605E8 + 0x20) */
static void jf_execute(GM_CTX) {
    R(4) = gm_u32(R(3) + 1752);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1752, R(0));
    }
    R(4) = gm_u32(R(3) + 1756);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1756, R(0));
    }
    R(4) = gm_u32(R(3) + 1784);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1784, R(0));
    hle_fn_2_C1980(ctx, base); return;
}

/* 0x80813E40: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 96, + 172, + 176, + 180, + 256, + 258, + 260, + 1802 (by use) */
static void jf_calcModel_3e40(GM_CTX) {
    I2_FN(0x80813E40u);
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
    R(6) = (int16_t)ld16(base, (R(3) + 1802));
    R(3) = sp + 28;
    R(0) = R(6) - 16384;
    st16(base, sp + 24, R(0));
    BL(0x80813EA0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80813EB4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80813EC8u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80813EDCu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80813EF0u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80813EFCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80813F08u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x80813F14u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80813F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80813F40: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void jf_13f40(GM_CTX) {
    I2_FN(0x80813F40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x80813F5Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = JF_DATA_05B0;
    BL(0x80813F70u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1008;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 16;
    BL(0x80813F90u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 16;
    R(4) = R(31) + 1140;
    BL(0x80813F9Cu, hle_fn_8016F130);
}

/* 0x80813FB0: not read further (by use): no calls; fields + 1456 */
static void jf_13fb0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1456);
    R(4) = JF_DATA_05C0;
    R(6) = R(3) + 1140;
    R(12) = gm_u32(R(12) + 160);
    R(8) = R(3) + AC_SCALE_X;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1456;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80813FE0: (empty; no StateID or vtable here refers to it) (by use) */
static void jf_noop_13fe0(GM_CTX) {
    return;
}

/* 0x80813FF0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c (by use) */
static void jf_effect_3ff0(GM_CTX) {
    R(5) = R(3);
    R(3) = JF_DATA_05D4;
    R(4) = 0;
    R(5) = R(5) + 172;
    R(6) = 0;
    R(7) = 0;
    hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ctx, base); return;
}

/* 0x80814010: daJrFire_c::allEnemyDeathEffSet (vtable 0x809605E8 + 0xB0) */
static void jf_allEnemyDeathEffSet(GM_CTX) {
    I2_FN(0x80814010u);
    gptr sp = gm_frame_sp;
    R(4) = 1;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x80814034u, hle_fn_8016A110);
    R(0) = gm_u32(sp + 8);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80814048u, killedByLevelClear__13dStageActor_cFv_80065660);
    }
}

/* 0x80814060: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180, + 232 (by use) */
static void jf_effect_4060(GM_CTX) {
    I2_FN(0x80814060u);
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
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80930000u;
        LFS(1, R(3) + 232);
        LFS(0, F_0_7AE4);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 16384;
            st16(base, sp + 12, R(0));
        } else {
            R(0) = -16384;
            st16(base, sp + 12, R(0));
        }
    }
    R(5) = sp + 16;
    R(3) = JF_DATA_05D4;
    R(6) = sp + 8;
    R(4) = 0;
    R(7) = 0;
    BL(0x808140ECu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80814100: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void jf_14100(GM_CTX) {
    R(3) = 310;
    R(4) = 0;
    hle_search__7fBase_cF6ActorsP7fBase_c(ctx, base); return;
}

/* 0x80814110: not read further (by use): calls fn_801611C0; fields + 172, + 176, + 1788 */
static void jf_14110(GM_CTX) {
    R(4) = gm_u32(R(3) + 1788);
    LFS(2, R(3) + AC_POS_X);
    LFS(3, R(4) + 0);
    LFS(1, R(4) + 4);
    LFS(0, R(3) + AC_POS_Y);
    FS(2, F(3) - F(2));
    FS(1, F(1) - F(0));
    hle_fn_801611C0(ctx, base); return;
}

/* 0x80814130: not read further (by use): calls jf_14100, jff_16010; fields + 1812, + 1816 */
static void jf_14130(GM_CTX) {
    I2_FN(0x80814130u);
    NV_R(31, R(3));
    NV_R(29, R(4));
    BL(0x80814154u, hle_fn_2_A6950);
    R(12) = gm_u32(R(31) + 1816);
    NV_R(30, R(3));
    R(3) = R(31) + 1816;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081416Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = (int16_t)ld16(base, (R(31) + 1812));
    NV_R(31, R(3));
    R(3) = R(30);
    R(4) = R(29);
    BL(0x80814180u, hle_fn_2_A8860);
    gm_set_u32(R(31) + 0, R(3));
}

/* 0x808141A0: a member's virtual (its vtable 0x80960758 + 0x1C) (by use) */
static void jf_mvt0758_1C(GM_CTX) {
    I2_FN(0x808141A0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(0) = gm_u32(R(30) + 4);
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
            { ctx->lr = 0x808141F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(30) + 20);
        R(0) = gm_u8(R(3) + R(31));
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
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
                { ctx->lr = 0x80814240u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(4) = gm_u32(R(30) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            R(3) = 0;
            R(0) = gm_u8(R(4) + R(31));
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(4) + R(31), (uint8_t)R(0));
            R(4) = gm_u32(R(30) + 24);
            R(0) = R(4) + 1;
            gm_set_u32(R(30) + 24, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(30) + 4);
                if (CMPS(R(31), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(30) + 0);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80814294u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(30) + 8);
            R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
            R(3) = R(3) + R(0);
            return;
        }
        NV_R(31, R(31) + 1);
    }
    R(3) = 0;
}

/* 0x808142D0: a member's virtual (its vtable 0x80960758 + 0x18) (by use) */
static void jf_mvt0758_18(GM_CTX) {
    return;
}

/* 0x808142E0: not read further (by use): calls search__7fBase_cFUi; fields + 1816, + 1820 */
static void jf_142e0(GM_CTX) {
    I2_FN(0x808142E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(0) = R(3) + 1816;
    R(4) = 0;
    gm_set_u32(sp + 24, R(4));
    NV_R(27, R(3));
    gm_set_u32(sp + 28, R(0));
    for (;;) {
        NV_R(28, gm_u32(sp + 28));
        R(4) = gm_u32(sp + 24);
        R(0) = gm_u32(R(28) + 4);
        if (CMPS(R(4), R(0)) >= 0) break;
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(3) = 0;
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(28) + 16);
            if (CMPS(R(4), R(0)) < 0) {
                R(3) = 1;
            }
        }
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(28) + 12);
            R(3) = R(28) + 12;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80814364u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(28) + 20);
        R(0) = gm_u32(sp + 24);
        R(0) = gm_u8(R(3) + R(0));
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(3) = gm_u32(sp + 24);
        R(0) = R(3) + 1;
        gm_set_u32(sp + 24, R(0));
    }
    NV_R(29, gm_u32(sp + 24));
    NV_R(31, R(27) + 1816);
    NV_R(28, gm_u32(sp + 28));
    NV_R(30, 0);
    gm_set_u32(sp + 48, R(29));
    gm_set_u32(sp + 52, R(28));
    int at_test_1 = 1;                    /* (the loop is entered at its test) */
    for (;;) {
        if (!at_test_1) do {
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            R(3) = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(28) + 4);
                if (CMPS(R(29), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(28) + 0);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x808143CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(28) + 8);
            NV_R(26, rotl32(R(29), 2) & 0xFFFFFFFCu);
            R(3) = gm_u32(R(3) + R(26));
            BL(0x808143DCu, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) == 0) {
                cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                R(3) = 0;
                if (!CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(28) + 4);
                    if (CMPS(R(29), R(0)) < 0) {
                        R(3) = 1;
                    }
                }
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(28) + 0);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8081441Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                R(12) = gm_u32(R(27) + 1816);
                R(3) = R(27) + 1816;
                R(0) = gm_u32(R(28) + 8);
                R(12) = gm_u32(R(12) + 36);
                R(4) = R(0) + R(26);
                ctx->ctr = R(12);
                { ctx->lr = 0x80814438u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = R(27) + 1816;
                gm_set_u32(sp + 16, R(30));
                gm_set_u32(sp + 20, R(0));
                for (;;) {
                    NV_R(26, gm_u32(sp + 20));
                    R(4) = gm_u32(sp + 16);
                    R(0) = gm_u32(R(26) + 4);
                    if (CMPS(R(4), R(0)) >= 0) break;
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    R(3) = 0;
                    if (!CR_BIT(ctx, 0)) {
                        R(0) = gm_u32(R(26) + 16);
                        if (CMPS(R(4), R(0)) < 0) {
                            R(3) = 1;
                        }
                    }
                    if (CMPS(R(3), 0) == 0) {
                        R(12) = gm_u32(R(26) + 12);
                        R(3) = R(26) + 12;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808144A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    R(3) = gm_u32(R(26) + 20);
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
                NV_R(29, gm_u32(sp + 16));
                NV_R(28, gm_u32(sp + 20));
                gm_set_u32(sp + 40, R(29));
                gm_set_u32(sp + 44, R(28));
                break;   /* (to the loop's test) */
            }
            NV_R(29, R(29) + 1);
            for (;;) {
                R(0) = gm_u32(R(28) + 4);
                if (CMPS(R(29), R(0)) >= 0) break;
                cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                R(3) = 0;
                if (!CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(28) + 16);
                    if (CMPS(R(29), R(0)) < 0) {
                        R(3) = 1;
                    }
                }
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(28) + 12);
                    R(3) = R(28) + 12;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80814518u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                R(3) = gm_u32(R(28) + 20);
                R(0) = gm_u8(R(3) + R(29));
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) break;
                GM_LOOP();
                NV_R(29, R(29) + 1);
            }
        } while (0);
        at_test_1 = 0;
        R(0) = gm_u32(R(27) + 1820);
        gm_set_u32(sp + 8, R(0));
        gm_set_u32(sp + 12, R(31));
        for (;;) {
            NV_R(26, gm_u32(sp + 12));
            R(4) = gm_u32(sp + 8);
            R(0) = gm_u32(R(26) + 4);
            if (CMPS(R(4), R(0)) >= 0) break;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            R(3) = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(26) + 16);
                if (CMPS(R(4), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(26) + 12);
                R(3) = R(26) + 12;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80814590u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(26) + 20);
            R(0) = gm_u32(sp + 8);
            R(0) = gm_u8(R(3) + R(0));
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(3) = gm_u32(sp + 8);
            R(0) = R(3) + 1;
            gm_set_u32(sp + 8, R(0));
        }
        R(3) = gm_u32(sp + 12);
        R(0) = 0;
        R(4) = gm_u32(sp + 8);
        cr_cmp_u(ctx, 0, R(28), R(3));
        gm_set_u32(sp + 32, R(4));
        gm_set_u32(sp + 36, R(3));
        int skip_21 = 0;
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(29), R(4)) == 0) skip_21 = 1;
        }
        if (!skip_21) {
            R(0) = 1;
        }
        if (CMPS(R(0), 0) == 0) break;
        GM_LOOP();
    }
    R(11) = sp + 80;
}

/* 0x808145F0: a member's virtual (its vtable 0x80960758 + 0x24) (by use) */
static void jf_mvt0758_24(GM_CTX) {
    I2_FN(0x808145F0u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = gm_u32(R(28) + 4);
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
            { ctx->lr = 0x80814654u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = gm_u32(R(28) + 8);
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
                { ctx->lr = 0x8081469Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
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
                    { ctx->lr = 0x808146F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        NV_R(30, R(30) + 4);
        NV_R(31, R(31) + 1);
    }
    R(3) = 0;
}

/* 0x80814750: not read further (by use): no calls; fields + 1840 */
static void jf_14750(GM_CTX) {
    R(0) = gm_u32(R(3) + 1840);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80814760: not read further (by use): no calls */
static void jf_14760(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 580);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = ld16(base, (R(3) + 8));
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) - 296;
            R(0) = R(0) & 0xFFFFu;
            if (CMPU(R(0), 0x2u) <= 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x808147B0: not read further (by use): no calls */
static void jf_147b0(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 580);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = ld16(base, (R(3) + 8));
            R(3) = R(3) + 0x10000u;
            R(0) = R(3) - 300;
            R(0) = R(0) & 0xFFFFu;
            if (CMPU(R(0), 0x2u) <= 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80814800: (empty; no StateID or vtable here refers to it) (by use) */
static void jf_noop_14800(GM_CTX) {
    return;
}

/* 0x80814810: not read further (by use): calls fn_801611C0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 172, + 176, + 260, + 840, + 1788, + 1792 */
static void jf_14810(GM_CTX) {
    I2_FN(0x80814810u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(0, F_0_7AE4);
    NV_R(29, R(3));
    R(5) = gm_u32(R(3) + 1788);
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(5) + 0);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = 0;
    } else {
        R(0) = 1;
    }
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1788);
    LFS(1, R(3) + 172);
    LFS(5, R(4) + 0);
    LFS(4, R(4) + 4);
    LFS(3, R(4) + 8);
    FS(2, F(5) - F(1));
    LFS(0, R(3) + 176);
    STFS(sp + 12, 5);
    FS(1, F(4) - F(0));
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    BL(0x8081488Cu, hle_fn_801611C0);
    R(0) = gm_u8(R(29) + 840);
    NV_R(30, (int16_t)R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_22 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_22 = 1;
    }
    int skip_23 = 0;
    if (!skip_22) {
        R(0) = R(30) - 12289;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x4FFFu) <= 0) {
            NV_R(30, 12288);
            skip_23 = 1;
        }
        if (!skip_23) {
            R(0) = R(30) & 0xFFFFu;
            if (CMPU(R(0), 0x8000u) <= 0) {
                skip_23 = 1;
            }
            if (!skip_23) {
                if (CMPU(R(0), 0xD000u) >= 0) {
                    skip_23 = 1;
                }
                if (!skip_23) {
                    NV_R(30, -12288);
                    skip_23 = 1;
                }
            }
        }
    }
    if (!skip_23) {
        R(0) = R(30) & 0xFFFFu;
        if (CMPU(R(0), 0x4FFFu) <= 0) {
            NV_R(30, 20480);
            skip_23 = 1;
        }
        if (!skip_23) {
            if (CMPU(R(0), 0xB000u) > 0) {
                NV_R(30, -20480);
            }
        }
    }
    R(3) = R(30) + 0x10000u;
    R(4) = sp + 10;
    R(0) = R(3) - 16384;
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    st16(base, sp + 10, R(30));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80930000u);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80814918u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(29) + 1792);
    R(3) = sp + 8;
    FS(0, F(0) * F(1));
    STFS(R(29) + AC_SPEED_X, 0);
    st16(base, sp + 8, R(30));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 31468);
    FS(1, F(0) * F(1));
    BL(0x8081493Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(29) + 1792);
    R(3) = 0x80930000u;
    LFS(0, F_0_7AE4);
    FS(1, F(2) * F(1));
    STFS(R(29) + AC_SPEED_Z, 0);
    STFS(R(29) + AC_SPEED_Y, 1);
}

/* 0x80814970: not read further (by use): calls checkFoot__5dBc_cFv, checkHead__5dBc_cFUl, checkWall__5dBc_cFPf; fields + 96, + 916 */
static void jf_14970(GM_CTX) {
    I2_FN(0x80814970u);
    NV_R(31, R(3));
    R(3) = R(3) + 492;
    BL(0x8081498Cu, checkFoot__5dBc_cFv_8006DB30);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 364);
        ctx->ctr = R(12);
        { ctx->lr = 0x808149ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = JF_SID_BURNFLOOR;
            ctx->ctr = R(12);
            { ctx->lr = 0x808149D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x808149E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 0;
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 344);
        ctx->ctr = R(12);
        { ctx->lr = 0x80814A04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80814A18u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 344);
        ctx->ctr = R(12);
        { ctx->lr = 0x80814A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80814A4Cu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 2;
        R(12) = gm_u32(R(12) + 364);
        ctx->ctr = R(12);
        { ctx->lr = 0x80814A6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = JF_SID_BURNFLOOR;
            ctx->ctr = R(12);
            { ctx->lr = 0x80814A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80814AA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 0;
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 2;
        R(12) = gm_u32(R(12) + 344);
        ctx->ctr = R(12);
        { ctx->lr = 0x80814AC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80814AF0: not read further (by use): no calls; fields + 1796, + 1798, + 1804 */
static void jf_14af0(GM_CTX) {
    R(7) = gm_u32(R(4) + 0);
    LFS(1, R(4) + 4);
    R(6) = (int16_t)ld16(base, (R(4) + 8));
    R(5) = (int16_t)ld16(base, (R(4) + 10));
    R(0) = (int16_t)ld16(base, (R(4) + 12));
    LFS(0, R(4) + 16);
    gm_set_u32(R(3) + 1788, R(7));
    STFS(R(3) + 1792, 1);
    st16(base, (R(3) + 1796), R(6));
    st16(base, (R(3) + 1798), R(5));
    st16(base, (R(3) + 1804), R(0));
    STFS(R(3) + 1808, 0);
}

/* 0x80814B30: daJrFire_c::initializeState_BurnFloor (its StateID's, sinit) */
static void jf_initializeState_BurnFloor(GM_CTX) {
    I2_FN(0x80814B30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 356);
    ctx->ctr = R(12);
    { ctx->lr = 0x80814B54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1456);
    R(3) = R(31) + 1456;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80814B68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1008;
    R(4) = 1;
    R(5) = 1;
    BL(0x80814B78u, hle_fn_8016A0F0);
    R(3) = R(31) + 328;
    BL(0x80814B80u, hle_removeFromList__13ActivePhysicsFv);
    LFS(2, R(31) + AC_POS_X);
    R(3) = R(31);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + AC_POS_Z);
    STFS(R(31) + 1772, 2);
    STFS(R(31) + 1776, 1);
    STFS(R(31) + 1780, 0);
    STFS(R(31) + 1760, 2);
    STFS(R(31) + 1764, 1);
    STFS(R(31) + 1768, 0);
    BL(0x80814BACu, hle_fn_2_A6950);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x80814BB8u, hle_fn_2_A6980);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80814BE0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void jf_playSound_4be0(GM_CTX) {
    I2_FN(0x80814BE0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x80814C08u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1457;
    R(6) = 0;
    BL(0x80814C1Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80814C30: daJrFire_c::finalizeState_BurnFloor (its StateID's, sinit) */
static void jf_finalizeState_BurnFloor(GM_CTX) {
    return;
}

/* 0x80814C40: daJrFire_c::executeState_BurnFloor (its StateID's, sinit) */
static void jf_executeState_BurnFloor(GM_CTX) {
    I2_FN(0x80814C40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + 864);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_24 = 0;
    int skip_25 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_24 = 1;
        }
        if (!skip_24) {
            skip_25 = 1;
        }
    }
    if (!skip_25) {
        if (!skip_24) {
            R(5) = 0x80930000u;
            R(4) = JF_RO_7AD8;
            NV_R(29, 0x80430000u);
            { uint32_t ea_ = (R(5) + 31480); FU(30) = ld64(base, ea_); }
            NV_R(28, R(31));
            LFS(31, R(4) + 4);
            NV_R(29, R(29) - 15968);
            NV_R(27, R(3) + 1760);
            NV_R(26, 0);
            NV_R(30, 0x43300000u);
            for (;;) {
                R(0) = gm_u8(R(29) + 0);
                R(3) = R(31);
                gm_set_u32(sp + 16, R(30));
                R(0) = (int8_t)R(0);
                LFS(0, R(28) + 1760);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
                FS(1, F(1) - F(30));
                FS(1, F(1) * F(31));
                FS(0, F(0) + F(1));
                STFS(R(28) + 1760, 0);
                BL(0x80814CE0u, hle_fn_2_A6950);
                R(3) = R(31);
                R(4) = R(27);
                BL(0x80814CECu, hle_fn_2_A6980);
                NV_R(26, R(26) + 1);
                NV_R(28, R(28) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(26), 2);
                NV_R(27, R(27) + 12);
                NV_R(29, R(29) + 1);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            R(4) = 0x80930000u;
            R(3) = 0x80930000u;
            LFS(2, F_25);
            LFS(0, F_0_5_7AF0);
            LFS(1, R(31) + AC_POS_X);
            FS(2, F(2) * F(0));
            LFS(0, R(31) + 1760);
            FS(1, F(1) + F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                skip_25 = 1;
            }
            if (!skip_25) {
                R(3) = gm_u32(R(31) + 864);
                R(0) = ld16(base, (R(31) + 1812));
                R(3) = R(3) + 1;
                gm_set_u32(R(31) + 864, R(3));
                gm_set_u32(R(31) + 1752, R(0));
                skip_25 = 1;
            }
        }
        if (!skip_25) {
            BL(0x80814D48u, hle_fn_2_A6B30);
            R(0) = gm_u32(R(31) + 1752);
            R(0) = R(0) & 0xFFFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x80814D5Cu, hle_fn_2_A6FA0);
                if (CMPS(R(3), 0) == 0) {
                    skip_25 = 1;
                }
            }
            if (!skip_25) {
                R(3) = R(31);
                BL(0x80814D6Cu, hle_Delete__7fBase_cFv);
                R(11) = sp + 48;
                return;
            }
        }
    }
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(31) + 0));
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(31) + AC_POS_X;
    BL(0x80814D88u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = sp + 8;
    R(4) = 1458;
    R(7) = 0;
    BL(0x80814DA0u, fn_80199390);
    R(11) = sp + 48;
}

/* 0x80814DD0: not read further (by use): calls jf_14110; fields + 96, + 1798, + 1800, + 1802, + 1804, + 1806 */
static void jf_14dd0(GM_CTX) {
    I2_FN(0x80814DD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 328);
    ctx->ctr = R(12);
    { ctx->lr = 0x80814DF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)ld16(base, (R(31) + 1798));
    R(3) = JF_RO_7AD8;
    gm_set_u32(R(31) + 1756, R(0));
    LFS(0, R(3) + 8);
    R(3) = R(31);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    R(0) = R(0) & 0xFFFFu;
    gm_set_u32(R(31) + 1752, R(0));
    BL(0x80814E24u, hle_fn_2_A6960);
    R(4) = (int16_t)ld16(base, (R(31) + 1804));
    R(0) = 1;
    st16(base, (R(31) + 1800), R(3));
    st16(base, (R(31) + 1802), R(3));
    st16(base, (R(31) + 1806), R(4));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80814E50: a tail call to fn_2_C2490 (no StateID or vtable here refers to it) (by use) */
static void jf_thunk_14e50(GM_CTX) {
    hle_fn_2_C2490(ctx, base); return;
}

/* 0x80814E60: not read further (by use): calls ActivePhysics_AddToList, jf_14110, SmoothRotation__FPsss, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, UpdateObjectPosBasedOnSpeedValues_real ..; fields + 96, + 172, + 176, + 864, + 1076, + 1752, + 1756, + 1788 */
static void jf_14e60(GM_CTX) {
    I2_FN(0x80814E60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x43300000u;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1752);
    gm_set_u32(sp + 32, R(4));
    R(0) = R(0) & 0xFFFFu;
    CR0(ctx, R(0));
    gm_set_u32(sp + 40, R(4));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 328;
        BL(0x80814E98u, hle_ActivePhysics_AddToList);
    }
    R(3) = (int16_t)ld16(base, (R(31) + 1806));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(31) + 1806), R(0));
    }
    R(5) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
    int skip_26 = 0;
    int skip_28 = 0;
    int skip_29 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 2) == 0) {
            skip_26 = 1;
        }
        if (!skip_26) {
            if (CMPS(R(5), 3) == 0) {
                skip_28 = 1;
            }
            if (!skip_28) {
                skip_29 = 1;
            }
        }
    }
    if (!skip_29) {
        if (!skip_28) {
            if (!skip_26) {
                R(0) = gm_u32(R(31) + 1756);
                if (CMPS(R(0), 0) != 0) {
                    skip_29 = 1;
                }
                if (!skip_29) {
                    R(0) = (int16_t)ld16(base, (R(31) + 1796));
                    R(3) = 2;
                    gm_set_u32(R(31) + 864, R(3));
                    gm_set_u32(R(31) + 1756, R(0));
                    skip_29 = 1;
                }
            }
            if (!skip_29) {
                R(0) = gm_u32(R(31) + 1756);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                int skip_27 = 0;
                if (!CR_BIT(ctx, 2)) {
                    skip_27 = 1;
                }
                if (!skip_27) {
                    R(6) = gm_u32(R(31) + 1788);
                    if (CMPS(R(6), 0) == 0) {
                        skip_27 = 1;
                    }
                    if (!skip_27) {
                        LFS(3, R(31) + AC_POS_Y);
                        R(4) = sp + 16;
                        LFS(1, R(6) + 4);
                        R(3) = 0x80930000u;
                        LFS(2, R(31) + AC_POS_X);
                        FS(3, F(3) - F(1));
                        LFS(0, R(6) + 0);
                        LFS(1, F_0_7AE4);
                        FS(2, F(2) - F(0));
                        STFS(sp + 20, 3);
                        LFS(0, R(31) + 1808);
                        STFS(sp + 16, 2);
                        FS(0, F(0) * F(0));
                        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        STFS(sp + 24, 1);
                        { double a_ = frsp(F(2) * F(2)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
                        { double a_ = frsp(F(1) * F(1) + F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1] + ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                        { double a_ = frsp(F(1) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = R(5) + 1;
                            gm_set_u32(R(31) + 864, R(0));
                            skip_29 = 1;
                        }
                        if (!skip_29) {
                            R(0) = (int16_t)ld16(base, (R(31) + 1806));
                            if (CMPS(R(0), 0) == 0) {
                                R(0) = R(5) + 1;
                                gm_set_u32(R(31) + 864, R(0));
                                skip_29 = 1;
                            }
                            if (!skip_29) {
                                R(3) = R(31);
                                BL(0x80814F80u, hle_fn_2_A6960);
                                R(0) = (int16_t)ld16(base, (R(31) + 1796));
                                st16(base, (R(31) + 1800), R(3));
                                gm_set_u32(R(31) + 1756, R(0));
                            }
                        }
                    }
                }
                if (!skip_29) {
                    R(3) = (int16_t)ld16(base, (R(31) + 1800));
                    if (CMPS(R(3), 0) < 0) {
                        R(0) = -28672;
                        R(3) = R(3) ^ 0x80000000u;
                        gm_set_u32(sp + 36, R(3));
                        R(0) = R(0) ^ 0x80000000u;
                        R(3) = 0x80930000u;
                        gm_set_u32(sp + 44, R(0));
                        { uint32_t ea_ = (R(3) + 31480); FU(2) = ld64(base, ea_); }
                        { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
                        { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
                        FS(1, F(1) - F(2));
                        FS(0, F(0) - F(2));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            gm_set_u32(sp + 36, R(0));
                            { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                            FS(1, F(0) - F(2));
                        } else {
                            R(0) = -4096;
                            R(0) = R(0) ^ 0x80000000u;
                            gm_set_u32(sp + 44, R(0));
                            { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
                            FS(0, F(0) - F(2));
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 1)) {
                                gm_set_u32(sp + 36, R(0));
                                { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                                FS(1, F(0) - F(2));
                            }
                        }
                        FU(0) = fctiw_bits(F(1), 1);
                        R(3) = R(31) + 1802;
                        R(5) = 128;
                        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
                        R(0) = gm_u32(sp + 52);
                        st16(base, (R(31) + 1800), R(0));
                        R(4) = (int16_t)R(0);
                        BL(0x80815024u, hle_SmoothRotation__FPsss);
                    }
                    R(0) = (int16_t)ld16(base, (R(31) + 1802));
                    R(3) = sp + 14;
                    st16(base, sp + 14, R(0));
                    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                    NV_R(30, 0x80930000u);
                    LFS(0, F_0_00390625);
                    FS(1, F(0) * F(1));
                    BL(0x80815044u, hle_CosFIdx__Q24nw4r4mathFf);
                    LFS(0, R(31) + 1792);
                    R(3) = sp + 12;
                    R(0) = (int16_t)ld16(base, (R(31) + 1802));
                    FS(0, F(0) * F(1));
                    STFS(R(31) + AC_SPEED_X, 0);
                    st16(base, sp + 12, R(0));
                    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                    LFS(0, R(30) + 31468);
                    FS(1, F(0) * F(1));
                    BL(0x8081506Cu, hle_SinFIdx__Q24nw4r4mathFf);
                    LFS(0, R(31) + 1792);
                    FS(0, F(0) * F(1));
                    STFS(R(31) + AC_SPEED_Y, 0);
                    skip_29 = 1;
                }
            }
        }
        if (!skip_29) {
            R(0) = (int16_t)ld16(base, (R(31) + 1802));
            R(3) = sp + 10;
            st16(base, sp + 10, R(0));
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            NV_R(30, 0x80930000u);
            LFS(0, F_0_00390625);
            FS(1, F(0) * F(1));
            BL(0x8081509Cu, hle_CosFIdx__Q24nw4r4mathFf);
            LFS(0, R(31) + 1792);
            R(3) = sp + 8;
            R(0) = (int16_t)ld16(base, (R(31) + 1802));
            FS(0, F(0) * F(1));
            STFS(R(31) + AC_SPEED_X, 0);
            st16(base, sp + 8, R(0));
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, R(30) + 31468);
            FS(1, F(0) * F(1));
            BL(0x808150C4u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(0, R(31) + 1792);
            FS(0, F(0) * F(1));
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(12) = gm_u32(R(31) + 1076);
    R(3) = R(31) + 1076;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808150E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808150ECu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 316);
    ctx->ctr = R(12);
    { ctx->lr = 0x80815100u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 340);
    ctx->ctr = R(12);
    { ctx->lr = 0x80815114u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 356);
        ctx->ctr = R(12);
        { ctx->lr = 0x80815130u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80815138u, hle_Delete__7fBase_cFv);
    }
}

/* 0x80815150: (empty; no StateID or vtable here refers to it) (by use) */
static void jf_noop_15150(GM_CTX) {
    return;
}

/* 0x80815160: not read further (by use): no calls */
static void jf_15160(GM_CTX) {
    LFS(0, R(4) + 0);
    STFS(R(3) + 1128, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 1132, 0);
    LFS(0, R(4) + 8);
    STFS(R(3) + 1136, 0);
}

/* 0x80815180: not read further (by use): no calls */
static void jf_15180(GM_CTX) {
    gm_set_u32(R(3) + 1124, R(4));
}

/* 0x80815190: not read further (by use): no calls; fields + 1120 */
static void jf_15190(GM_CTX) {
    R(3) = gm_u32(R(3) + 1120);
}

/* 0x808151A0: not read further (by use): no calls */
static void jf_151a0(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 1120, R(0));
}

/* 0x808151B0: not read further (by use): no calls; fields + 4 */
static void jf_151b0(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(3) = rotl32(R(0), 24) & 0x7u;
}

/* 0x808151C0: not read further (by use): no calls; fields + 4 */
static void jf_151c0(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(3) = rotl32(R(0), 28) & 0x1u;
}

/* 0x808151D0: not read further (by use): no calls; fields + 4 */
static void jf_151d0(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(3) = R(0) & 0x3u;
}

/* 0x808151E0: daJrFire_c::dtor (vtable 0x809605E8 + 0x48) */
static void jf_dtor(GM_CTX) {
    I2_FN(0x808151E0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x718u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(31); R(0) = a_ + 0xCu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(31) + 20);
            R(3) = JF_DATA_B7D4;
            gm_set_u32(R(31) + 12, R(3));
            if (CMPS(R(4), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(4) - 16;
                    BL(0x8081523Cu, hle___dla__FPv);
                }
                R(0) = 0;
                gm_set_u32(R(31) + 20, R(0));
            }
        }
        if (CMPS(R(31), 0) != 0) {
            R(3) = gm_u32(R(31) + 8);
            R(4) = JF_MEMBER_VT_0780;
            gm_set_u32(R(31) + 0, R(4));
            if (CMPS(R(3), 0) != 0) {
                BL(0x80815268u, hle___dla__FPv);
                R(0) = 0;
                gm_set_u32(R(31) + 8, R(0));
            }
        }
    }
    R(3) = R(29) + 1760;
    R(4) = D_8076F390;
    R(5) = 12;
    R(6) = 2;
    BL(0x80815288u, __destroy_arr_802DCA98);
    if (CMPS(R(29), 0) != 0) {
        { uint32_t a_ = R(29); R(31) = a_ + 0x5B0u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x808152ACu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x808152C0u, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x488u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x808152DCu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x808152F0u, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1076;
        R(4) = -1;
        BL(0x808152FCu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 1008;
        R(4) = -1;
        BL(0x80815308u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 976;
        R(4) = -1;
        BL(0x80815314u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80815320u, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80815330u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80815350: a member's virtual (its vtable 0x80960758 + 0x14) (by use) */
static void jf_mvt0758_14(GM_CTX) {
    I2_FN(0x80815350u);
    R(5) = R(4);
    R(6) = 0;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 12);
    R(4) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 12;
    { ctx->lr = 0x80815388u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u32(R(30) + 24, R(0));
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(30) + 4);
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
            { ctx->lr = 0x808153D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(30) + 20);
        R(0) = gm_u8(R(3) + R(31));
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + R(31), (uint8_t)R(0));
        NV_R(31, R(31) + 1);
    }
}

/* 0x80815410: a member's virtual (its vtable 0x80960758 + 0x20) (by use) */
static void jf_mvt0758_20(GM_CTX) {
    I2_FN(0x80815410u);
    NV_R(31, 0);
    NV_R(30, R(3));
    NV_R(29, 0);
    NV_R(28, R(4));
    for (;;) {
        R(0) = gm_u32(R(30) + 4);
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
            { ctx->lr = 0x80815478u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(30) + 20);
        R(0) = gm_u8(R(3) + R(31));
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            R(3) = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(30) + 4);
                if (CMPS(R(31), R(0)) < 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(30) + 0);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x808154C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(0) = gm_u32(R(30) + 8);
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
                    { ctx->lr = 0x80815508u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        NV_R(29, R(29) + 4);
        NV_R(31, R(31) + 1);
    }
    R(3) = 0;
}

/* 0x80815570: a member's virtual (its vtable 0x80960758 + 0xC) (by use) */
static void jf_mvt0758_C(GM_CTX) {
    I2_FN(0x80815570u);
    NV_R(31, R(3));
    gm_set_u32(R(3) + 4, R(4));
    R(3) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    BL(0x80815590u, __nwa__FUl_802B9250);
    gm_set_u32(R(31) + 8, R(3));
    R(3) = R(31);
    R(4) = 0;
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808155ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808155C0: a member's virtual (its vtable 0x80960758 + 0x10) (by use) */
static void jf_mvt0758_10(GM_CTX) {
    I2_FN(0x808155C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(5));
    NV_R(30, R(3));
    gm_set_u32(R(3) + 4, R(4));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        NV_R(31, gm_u32(D_8042AE10));
    }
    R(0) = gm_u32(R(3) + 4);
    R(4) = R(31);
    R(5) = 4;
    R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    BL(0x80815604u, __nwa__FUlPQ23EGG4Heapi_802B9270);
    gm_set_u32(R(30) + 8, R(3));
    R(3) = R(30);
    R(4) = R(31);
    R(12) = gm_u32(R(30) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80815620u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80815640: a member's virtual (its vtable 0x80960780 + 0x14) (by use) */
static void jf_mvt0780_14(GM_CTX) {
    return;
}

/* 0x80815650: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void jf_sinit(GM_CTX) {
    I2_FN(0x80815650u);
    gptr sp = gm_frame_sp;
    NV_R(31, JF_PROFILE);
    R(3) = R(31) + 576;
    R(6) = R(31) + 588;
    R(5) = R(31) + 600;
    NV_R(30, JF_BSS_99E0);
    R(4) = R(31) + 648;
    NV_R(28, gm_u32(R(31) + 576));
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(30) + 16;
    R(10) = gm_u32(R(31) + 588);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(31) + 600);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(28));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x808156DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 16;
    NV_R(28, gm_u32(sp + 68));
    NV_R(29, JF_DATA_0870);
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    R(4) = D_80815840;
    R(10) = gm_u32(sp + 56);
    R(5) = R(30) + 0;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(30) + 16, R(29));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80815744u, __register_global_object_8076D820);
    R(5) = R(31) + 612;
    R(4) = R(31) + 624;
    R(3) = R(31) + 636;
    R(11) = gm_u32(R(31) + 612);
    R(10) = gm_u32(R(5) + 4);
    NV_R(29, R(31) + 680);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(31) + 624);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(31) + 636);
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
    BL(0x808157A0u, hle_fn_2_A8150);
    NV_R(28, R(3));
    R(4) = R(29);
    R(3) = R(30) + 76;
    BL(0x808157B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 76;
    NV_R(29, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = JF_DATA_083C;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_808158A0;
    R(9) = gm_u32(sp + 28);
    R(5) = R(30) + 64;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(31));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(30) + 76, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x8081581Cu, __register_global_object_8076D820);
}

/* 0x80815900: not read further (by use): no calls */
static void jf_15900(GM_CTX) {
    R(3) = JF_BSS_AA6C;
}

/* 0x80815BF0: the profile's build (JR_FLOOR_FIRE_MGR): new daJrFloorFireMgr_c, its constructor inlined (the vtable 0x80960B98) */
static void jffm_build(GM_CTX) {
    I2_FN(0x80815BF0u);
    R(3) = 1520;
    BL(0x80815C04u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80815C10u, hle_fn_2_A8520);
    }
}

/* 0x80815C20: the profile's build (JR_FLOOR_FIRE): new daJrFloorFire_c, its constructor inlined (the vtable 0x80960918) */
static void jff_build(GM_CTX) {
    I2_FN(0x80815C20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 1936;
    BL(0x80815C3Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80815C4Cu, hle___ct__5dEn_cFv);
        NV_R(27, R(29) + 1316);
        R(3) = JFF_VTABLE;
        gm_set_u32(R(29) + 96, R(3));
        R(3) = R(27);
        BL(0x80815C64u, hle___ct__Q23EGG6EffectFv);
        NV_R(30, 0);
        gm_set_u32(R(27) + 276, R(30));
        NV_R(28, R(29) + 1612);
        gm_set_u32(R(27) + 280, R(30));
        NV_R(31, D_80310ED8);
        R(3) = R(28);
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(27) + 0, R(31));
        BL(0x80815C98u, hle___ct__Q23EGG6EffectFv);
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

/* 0x80815CD0: daJrFloorFireMgr_c::daJrFloorFireMgr_c (by use: the build's constructor, the vtable 0x80960B98) */
static void jffm_ctor(GM_CTX) {
    I2_FN(0x80815CD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(22, R(3));
    BL(0x80815CECu, hle___ct__13dStageActor_cFv);
    NV_R(23, R(22) + 920);
    R(6) = D_8030EBB8;
    R(3) = JFF_DATA_B678;
    NV_R(25, JFF_DATA_B6E8);
    NV_R(26, STATE_ID_CHK_VT);
    NV_R(27, JFF_DATA_B718);
    NV_R(28, JFF_DATA_B730);
    NV_R(29, 0);
    gm_set_u32(R(22) + 916, R(3));
    NV_R(30, 0x80370000u);
    R(5) = R(23) + 8;
    R(4) = R(23) + 4;
    gm_set_u32(R(22) + FB_VTABLE, R(6));
    R(3) = R(23) + 24;
    R(6) = R(30) + 31236;
    gm_set_u32(R(22) + 920, R(25));
    gm_set_u32(R(22) + 924, R(26));
    gm_set_u32(R(22) + 928, R(27));
    gm_set_u32(R(22) + 932, R(28));
    gm_set_u32(R(22) + 936, R(22));
    gm_set_u32(R(22) + 940, R(29));
    BL(0x80815D5Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    NV_R(24, R(22) + 980);
    NV_R(31, JFF_DATA_B6B8);
    gm_set_u32(R(22) + JFFM_STATE, R(25));
    R(5) = R(24) + 8;
    R(4) = R(24) + 4;
    gm_set_u32(R(23) + 0, R(31));
    R(3) = R(24) + 24;
    R(6) = R(30) + 31236;
    gm_set_u32(R(22) + 984, R(26));
    gm_set_u32(R(22) + 988, R(27));
    gm_set_u32(R(22) + 992, R(28));
    gm_set_u32(R(22) + 996, R(22));
    gm_set_u32(R(22) + 1000, R(29));
    BL(0x80815D98u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(0) = R(23);
    gm_set_u32(R(24) + 0, R(31));
    R(5) = JFF_DATA_B638;
    R(4) = JFFM_VTABLE;
    gm_set_u32(R(22) + 1040, R(0));
    R(11) = sp + 48;
    R(3) = R(22);
    gm_set_u32(R(22) + 916, R(5));
    gm_set_u32(R(22) + FB_VTABLE, R(4));
}

/* 0x80815DE0: not read further (by use): calls fn_80067270, _Z17FreeFromGameHeap1Pv */
static void jff_15de0(GM_CTX) {
    I2_FN(0x80815DE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80815E0Cu, fn_80067270);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80815E1Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80815E40: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80960B98) (by use) */
static void jff_stateIfB98_dtor(GM_CTX) {
    I2_FN(0x80815E40u);
    gptr sp = gm_frame_sp;
    R(4) = 56;
    R(5) = 0x80930000u;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) + 31576); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(4));
    R(4) = 0x80930000u;
    LFS(0, F_448);
    R(6) = 0x80930000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = 2;
    LFS(3, R(3) + 176);
    R(5) = R(3);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    R(4) = 0;
    LFS(4, R(3) + 172);
    FS(1, F(1) - F(2));
    LFS(2, R(6) + 31564);
    STFS(R(3) + 1044, 4);
    FS(0, F(0) / F(1));
    LFS(1, R(3) + 180);
    STFS(R(3) + 1048, 3);
    STFS(R(3) + 1052, 1);
    STFS(R(3) + 1060, 0);
    FS(0, F(3) - F(2));
    STFS(R(3) + 1056, 0);
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(5) + 1064, R(4));
        gm_set_u32(R(5) + 1068, R(4));
        gm_set_u32(R(5) + 1072, R(4));
        gm_set_u32(R(5) + 1076, R(4));
        gm_set_u32(R(5) + 1080, R(4));
        gm_set_u32(R(5) + 1084, R(4));
        gm_set_u32(R(5) + 1088, R(4));
        gm_set_u32(R(5) + 1092, R(4));
        gm_set_u32(R(5) + 1096, R(4));
        gm_set_u32(R(5) + 1100, R(4));
        gm_set_u32(R(5) + 1104, R(4));
        gm_set_u32(R(5) + 1108, R(4));
        gm_set_u32(R(5) + 1112, R(4));
        gm_set_u32(R(5) + 1116, R(4));
        gm_set_u32(R(5) + 1120, R(4));
        gm_set_u32(R(5) + 1124, R(4));
        gm_set_u32(R(5) + 1128, R(4));
        gm_set_u32(R(5) + 1132, R(4));
        gm_set_u32(R(5) + 1136, R(4));
        gm_set_u32(R(5) + 1140, R(4));
        gm_set_u32(R(5) + 1144, R(4));
        gm_set_u32(R(5) + 1148, R(4));
        gm_set_u32(R(5) + 1152, R(4));
        gm_set_u32(R(5) + 1156, R(4));
        gm_set_u32(R(5) + 1160, R(4));
        gm_set_u32(R(5) + 1164, R(4));
        gm_set_u32(R(5) + 1168, R(4));
        gm_set_u32(R(5) + 1172, R(4));
        gm_set_u32(R(5) + 1176, R(4));
        gm_set_u32(R(5) + 1180, R(4));
        gm_set_u32(R(5) + 1184, R(4));
        gm_set_u32(R(5) + 1188, R(4));
        gm_set_u32(R(5) + 1192, R(4));
        gm_set_u32(R(5) + 1196, R(4));
        gm_set_u32(R(5) + 1200, R(4));
        gm_set_u32(R(5) + 1204, R(4));
        gm_set_u32(R(5) + 1208, R(4));
        gm_set_u32(R(5) + 1212, R(4));
        gm_set_u32(R(5) + 1216, R(4));
        gm_set_u32(R(5) + 1220, R(4));
        gm_set_u32(R(5) + 1224, R(4));
        gm_set_u32(R(5) + 1228, R(4));
        gm_set_u32(R(5) + 1232, R(4));
        gm_set_u32(R(5) + 1236, R(4));
        gm_set_u32(R(5) + 1240, R(4));
        gm_set_u32(R(5) + 1244, R(4));
        gm_set_u32(R(5) + 1248, R(4));
        gm_set_u32(R(5) + 1252, R(4));
        gm_set_u32(R(5) + 1256, R(4));
        gm_set_u32(R(5) + 1260, R(4));
        gm_set_u32(R(5) + 1264, R(4));
        gm_set_u32(R(5) + 1268, R(4));
        gm_set_u32(R(5) + 1272, R(4));
        gm_set_u32(R(5) + 1276, R(4));
        gm_set_u32(R(5) + 1280, R(4));
        gm_set_u32(R(5) + 1284, R(4));
        R(5) = R(5) + 224;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(3) + 96);
    R(4) = JFF_SID_IDLE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80815FB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80815FD0: not read further (by use): no calls */
static void jff_15fd0(GM_CTX) {
    I2_FN(0x80815FD0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80815FECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80816000: not read further (by use): no calls */
static void jff_16000(GM_CTX) {
    R(3) = 1;
}

/* 0x80816010: not read further (by use): calls jff_160d0, search__7fBase_cFUi, jff_16130, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 4 */
static void jff_16010(GM_CTX) {
    I2_FN(0x80816010u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    BL(0x80816034u, hle_fn_2_A8920);
    if (CMPS(R(3), 0) >= 0) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        NV_R(31, R(27) + R(0));
        NV_R(30, gm_u32(R(31) + 1064));
        R(3) = R(30);
        BL(0x80816050u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(27) + FB_PARAM);
            R(4) = R(27);
            R(5) = R(28);
            R(3) = sp + 8;
            NV_R(30, R(0) & 0x1u);
            BL(0x80816070u, hle_fn_2_A8980);
            R(4) = R(30);
            R(5) = sp + 8;
            R(3) = 309;
            R(6) = 0;
            R(7) = 0;
            BL(0x80816088u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
            gm_set_u32(R(3) + 1916, R(29));
            gm_set_u32(R(3) + 1908, R(29));
            NV_R(30, gm_u32(R(3) + 0));
            gm_set_u32(R(31) + 1064, R(30));
        } else {
            R(0) = gm_u32(R(3) + 1916);
            gm_set_u32(R(3) + 1908, R(0));
        }
        R(3) = R(30);
    } else {
        R(3) = 0;
    }
    R(11) = sp + 48;
}

/* 0x808160D0: not read further (by use): no calls; fields + 1044, + 1060 */
static void jff_160d0(GM_CTX) {
    GM_FN(0x808160D0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = 0x80930000u;
    R(5) = 0x80930000u;
    LFS(0, F_0_5_7B60);
    LFS(4, R(3) + 1060);
    LFS(2, R(3) + 1044);
    LFS(1, F_224);
    FS(3, F(4) * F(0));
    LFS(0, R(4) + 0);
    FS(1, F(2) - F(1));
    FS(1, F(3) + F(1));
    FS(0, F(0) - F(1));
    FS(0, F(0) / F(4));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
    if (CMPS(R(3), 0) >= 0) {
        if (CMPS(R(3), 56) < 0) {
            return;
        }
    }
    R(3) = -1;
}

/* 0x80816130: not read further (by use): calls jff_160d0 */
static void jff_16130(GM_CTX) {
    I2_FN(0x80816130u);
    gptr sp = gm_frame_sp;
    NV_R(31, JFF_RO_7B00);
    NV_R(30, R(4));
    LFS(2, R(31) + 96);
    NV_R(29, R(3));
    LFS(0, R(31) + 100);
    R(3) = R(30);
    LFS(3, R(4) + 1060);
    R(4) = R(5);
    LFS(1, R(30) + 1044);
    FS(2, F(3) * F(2));
    FS(0, F(1) - F(0));
    FS(31, F(2) + F(0));
    BL(0x80816188u, hle_fn_2_A8920);
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    { uint32_t ea_ = (R(31) + 88); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(1, R(30) + 1060);
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    LFS(0, R(31) + 104);
    FS(2, F(2) - F(3));
    FS(1, F(1) * F(2));
    FS(1, F(31) + F(1));
    STFS(R(29) + 0, 1);
    LFS(1, R(30) + 1056);
    STFS(R(29) + FB_PARAM, 1);
    STFS(R(29) + FB_PROF_NAME, 0);
}

/* 0x808161F0: daJrFloorFire_c::initializeState_Idle (its StateID's, sinit) */
static void jff_initializeState_Idle(GM_CTX) {
    return;
}

/* 0x80816200: daJrFloorFire_c::finalizeState_Idle (its StateID's, sinit) */
static void jff_finalizeState_Idle(GM_CTX) {
    return;
}

/* 0x80816210: daJrFloorFire_c::executeState_Idle (its StateID's, sinit) */
static void jff_executeState_Idle(GM_CTX) {
    return;
}

/* 0x80816220: not read further (by use): calls jff_16460; fields + 4 */
static void jff_16220(GM_CTX) {
    I2_FN(0x80816220u);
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
        { ctx->lr = 0x80816260u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = JFF_SID_VANISH;
        ctx->ctr = R(12);
        { ctx->lr = 0x8081627Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(4) + 45);
    if (CMPU(R(0), 0x2u) == 0) {
        R(0) = gm_u8(R(3) + 161);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(3) + 161, (uint8_t)R(0));
        R(3) = R(31);
        BL(0x808162A0u, hle_fn_2_A8CB0);
    }
}

/* 0x808162C0: daJrFloorFire_c::create (vtable 0x80960918 + 0x8) */
static void jff_create(GM_CTX) {
    I2_FN(0x808162C0u);
    NV_R(30, R(3));
    BL(0x808162DCu, hle_onCreate__7fBase_cFv);
    NV_R(31, JFF_RO_7B28);
    R(4) = R(30);
    LFS(0, R(31) + 4);
    R(3) = R(30) + 328;
    STFS(R(30) + AC_SCALE_X, 0);
    R(5) = JFF_RO_7B00;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80816308u, hle_ActivePhysics_InitWithStruct);
    LFS(0, R(31) + 8);
    R(8) = 0;
    R(0) = 10;
    R(9) = FN_JFF_16220;
    STFS(R(30) + 364, 0);
    R(4) = R(30);
    R(3) = R(30) + 492;
    STFS(R(30) + 368, 0);
    R(5) = R(30) + 1920;
    R(6) = 0;
    R(7) = 0;
    gm_set_u32(R(30) + 388, R(9));
    gm_set_u32(R(30) + 1916, R(8));
    gm_set_u32(R(30) + 1908, R(8));
    gm_set_u32(R(30) + 1912, R(0));
    gm_set_u32(R(30) + 1920, R(8));
    gm_set_u32(R(30) + 1924, R(8));
    gm_set_u32(R(30) + 1928, R(8));
    BL(0x80816358u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = JFF_SID_BURN;
    ctx->ctr = R(12);
    { ctx->lr = 0x80816374u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + AC_PROPERTIES);
    R(3) = 1;
    R(0) = R(0) | 0x80u;
    gm_set_u32(R(30) + AC_PROPERTIES, R(0));
}

/* 0x808163A0: daJrFloorFire_c::execute (vtable 0x80960918 + 0x20) */
static void jff_execute(GM_CTX) {
    I2_FN(0x808163A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808163B8u, onExecute__7fBase_cFv_801620D0);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808163CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808163F0: daJrFloorFire_c::doDelete (vtable 0x80960918 + 0x14) */
static void jff_doDelete(GM_CTX) {
    I2_FN(0x808163F0u);
    R(3) = R(3) + 328;
    BL(0x80816404u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = 1;
}

/* 0x80816420: daJrFloorFire_c::hitCallback_Star (vtable 0x80960918 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void jff_hitCallback_Star(GM_CTX) {
    I2_FN(0x80816420u);
    BL(0x80816430u, hle_Delete__7fBase_cFv);
    R(3) = 1;
}

/* 0x80816450: daJrFloorFire_c::setDeathInfo_Quake (vtable 0x80960918 + 0x144; the slot's name from NSMBW-Decomp's dEn_c) */
static void jff_setDeathInfo_Quake(GM_CTX) {
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x80816460: probably a sound at a position (startSound / holdSound); calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, Delete__7fBase_cFv; fields + 220, + 224, + 228 (by use) */
static void jff_playSound_6460(GM_CTX) {
    I2_FN(0x80816460u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80930000u;
    R(4) = 0x80960000u;
    R(7) = sp + 16;
    LFS(2, F_0_3);
    R(6) = 0;
    NV_R(30, R(3));
    R(5) = R(30) + AC_POS_X;
    LFS(3, R(3) + AC_SCALE_Z);
    LFS(1, R(3) + AC_SCALE_Y);
    LFS(0, R(3) + AC_SCALE_X);
    FS(3, F(3) * F(2));
    FS(1, F(1) * F(2));
    R(3) = R(4) + 2240;
    FS(0, F(0) * F(2));
    STFS(sp + 24, 3);
    R(4) = 0;
    STFS(sp + 16, 0);
    STFS(sp + 20, 1);
    BL(0x808164C0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = R(30) + AC_POS_X;
    R(3) = JFF_DATA_08D0;
    R(7) = sp + 16;
    R(4) = 0;
    R(6) = 0;
    BL(0x808164DCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x808164F0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1311;
    R(6) = 0;
    BL(0x80816504u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(30);
    BL(0x8081650Cu, hle_Delete__7fBase_cFv);
}

/* 0x80816530: daJrFloorFire_c::initializeState_Burn (its StateID's, sinit) */
static void jff_initializeState_Burn(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = JFF_RO_7B28;
    R(0) = gm_u32(R(3) + 1916);
    LFS(1, F_0_7B70);
    LFS(0, R(4) + 20);
    gm_set_u32(R(3) + 1908, R(0));
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x80816560: daJrFloorFire_c::finalizeState_Burn (its StateID's, sinit) */
static void jff_finalizeState_Burn(GM_CTX) {
    return;
}

/* 0x80816570: daJrFloorFire_c::executeState_Burn (its StateID's, sinit) */
static void jff_executeState_Burn(GM_CTX) {
    I2_FN(0x80816570u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80816594u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x8081659Cu, hle_doSpriteMovement);
        R(3) = R(31) + 492;
        BL(0x808165A4u, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80930000u;
            LFS(1, R(31) + AC_SPEED_Y);
            LFS(0, F_0_7B70);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                STFS(R(31) + AC_SPEED_Y, 0);
            }
        }
    }
    R(3) = JFF_RO_7B28;
    LFS(2, R(31) + AC_POS_Y);
    LFS(0, R(3) + 12);
    R(3) = R(31) + 1316;
    LFS(1, R(31) + AC_POS_Z);
    R(4) = JFF_DATA_08F0;
    LFS(3, R(31) + AC_POS_X);
    FS(0, F(2) + F(0));
    STFS(sp + 8, 3);
    R(6) = sp + 8;
    R(8) = R(31) + AC_SCALE_X;
    R(5) = 0;
    STFS(sp + 16, 1);
    R(7) = 0;
    STFS(sp + 12, 0);
    R(12) = gm_u32(R(31) + 1316);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80816618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1612);
    R(3) = R(31) + 1612;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = JFF_DATA_0900;
    R(8) = R(31) + AC_SCALE_X;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80816644u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 1912);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 1912, R(0));
    }
    R(0) = gm_u32(R(31) + 1912);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 328;
        BL(0x8081666Cu, hle_ActivePhysics_AddToList);
    }
    R(3) = gm_u32(R(31) + 1908);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1908, R(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(31) + 1316);
        R(3) = R(31) + 1316;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80816690u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80816698u, hle_Delete__7fBase_cFv);
    }
}

/* 0x808166B0: daJrFloorFire_c::initializeState_Vanish (its StateID's, sinit) */
static void jff_initializeState_Vanish(GM_CTX) {
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x808166C0: daJrFloorFire_c::finalizeState_Vanish (its StateID's, sinit) */
static void jff_finalizeState_Vanish(GM_CTX) {
    return;
}

/* 0x808166D0: daJrFloorFire_c::executeState_Vanish (its StateID's, sinit) */
static void jff_executeState_Vanish(GM_CTX) {
    return;
}

/* 0x808166E0: daJrFloorFire_c::allEnemyDeathEffSet (vtable 0x80960918 + 0xB0) */
static void jff_allEnemyDeathEffSet(GM_CTX) {
    return;
}

/* 0x808166F0: daJrFloorFire_c::isQuakeDamage (vtable 0x80960918 + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void jff_isQuakeDamage(GM_CTX) {
    R(3) = 1;
}

/* 0x80816700: daJrFloorFire_c::dtor (vtable 0x80960918 + 0x48) */
static void jff_dtor(GM_CTX) {
    I2_FN(0x80816700u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x64Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80816748u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8081675Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x524u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x8081677Cu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80816790u, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x8081679Cu, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808167ACu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808167D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void jff_sinit(GM_CTX) {
    I2_FN(0x808167D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, JFFM_PROFILE);
    R(3) = R(29) + 1384;
    NV_R(27, gm_u32(R(29) + 1384));
    R(6) = R(29) + 1396;
    R(5) = R(29) + 1408;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, JFF_BSS_9A60);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1492;
    R(10) = gm_u32(R(29) + 1396);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1408);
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
    BL(0x80816854u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, JFF_DATA_0EE0);
    R(12) = gm_u32(sp + 108);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80816A60;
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
    BL(0x808168BCu, __register_global_object_8076D820);
    R(3) = R(29) + 1420;
    R(6) = R(29) + 1432;
    R(5) = R(29) + 1444;
    NV_R(27, gm_u32(R(29) + 1420));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1528;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1432);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1444);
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
    BL(0x8081691Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, JFF_DATA_0F14);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80810000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 27328;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 64;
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
    BL(0x80816984u, __register_global_object_8076D820);
    R(3) = R(29) + 1456;
    R(6) = R(29) + 1468;
    R(5) = R(29) + 1480;
    NV_R(27, gm_u32(R(29) + 1456));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1560;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1468);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1480);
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
    BL(0x808169E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 27328;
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
    BL(0x80816A40u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80816D60: the profile's build (KAMECK_FOR_AIRSHIP_DEMO): new daKameckForAirshipDemo_c, its constructor inlined (the vtable 0x80961058) */
static void kfad_build(GM_CTX) {
    I2_FN(0x80816D60u);
    R(3) = 2144;
    BL(0x80816D74u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80816D80u, hle_fn_2_A9620);
    }
}

/* 0x80816D90: not read further (by use): no calls */
static void kfad_16d90(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80816DA0: not read further (by use): no calls */
static void kfad_16da0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80816DB0: not read further (by use): no calls */
static void kfad_16db0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80816DC0: not read further (by use): no calls */
static void kfad_16dc0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80816DD0: daKameckForAirshipDemo_c::daKameckForAirshipDemo_c (by use: the build's constructor, the vtable 0x80961058) */
static void kfad_ctor(GM_CTX) {
    I2_FN(0x80816DD0u);
    NV_R(28, R(3));
    BL(0x80816DF4u, hle___ct__5dEn_cFv);
    R(3) = R(28) + 1316;
    R(4) = KFAD_VTABLE;
    gm_set_u32(R(28) + FB_VTABLE, R(4));
    BL(0x80816E08u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(30, 0);
    gm_set_u32(R(28) + 1344, R(30));
    R(3) = R(28) + 1348;
    BL(0x80816E18u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(29, R(28) + 1412);
    R(3) = R(29);
    BL(0x80816E24u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(28) + 1468;
    NV_R(31, KFAD_DATA_1528);
    gm_set_u32(R(29) + 0, R(31));
    BL(0x80816E38u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(29, R(28) + 1532);
    R(3) = R(29);
    BL(0x80816E44u, hle___ct__Q23m3d6fanm_cFv);
    gm_set_u32(R(29) + 0, R(31));
    R(3) = R(28) + 1592;
    gm_set_u32(R(28) + 1588, R(30));
    BL(0x80816E54u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(29, R(28) + 1656);
    R(3) = R(29);
    BL(0x80816E60u, hle___ct__Q23m3d6fanm_cFv);
    gm_set_u32(R(29) + 0, R(31));
    R(3) = R(28) + 1736;
    gm_set_u32(R(28) + 1728, R(30));
    BL(0x80816E70u, hle_fn_800E8130);
    R(9) = R(28) + 1760;
    R(3) = D_80350068;
    R(0) = R(9) + 12;
    R(8) = KFAD_DATA_B628;
    gm_set_u32(R(28) + 1772, R(3));
    R(3) = R(28) + 1788;
    R(4) = D_807F31E0;
    R(5) = D_807F3230;
    gm_set_u32(R(28) + 1768, R(0));
    R(6) = 24;
    R(7) = 3;
    gm_set_u32(R(28) + 1764, R(30));
    gm_set_u32(R(9) + 16, R(9));
    gm_set_u32(R(28) + 1780, R(30));
    gm_set_u32(R(28) + 1784, R(30));
    gm_set_u32(R(28) + 1760, R(8));
    BL(0x80816EC4u, __construct_array_802DC9A0);
    NV_R(29, R(28) + 1860);
    R(3) = R(29);
    BL(0x80816ED0u, hle___ct__Q23EGG6EffectFv);
    R(3) = R(28);
    R(4) = KFAD_DATA_FDD0;
    gm_set_u32(R(29) + 0, R(4));
}

/* 0x80816F00: daKameckForAirshipDemo_c::dtor (vtable 0x80961058 + 0x48) */
static void kfad_dtor(GM_CTX) {
    I2_FN(0x80816F00u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x744u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80816F3Cu, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1788;
    R(4) = D_807F3230;
    R(5) = 24;
    R(6) = 3;
    BL(0x80816F54u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x6E0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x80816F6Cu, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x80816F78u, fn_802BE7C0);
        }
    }
    R(3) = R(29) + 1736;
    R(4) = -1;
    BL(0x80816F84u, hle_fn_800E8160);
    { uint32_t a_ = R(29); R(3) = a_ + 0x678u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80816F94u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1592;
    R(4) = -1;
    BL(0x80816FA0u, hle___dt__Q23m3d5mdl_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x5FCu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80816FB0u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1468;
    R(4) = -1;
    BL(0x80816FBCu, hle___dt__Q23m3d5mdl_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80816FCCu, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x80816FD8u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x80816FE4u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80816FF0u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80817000u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80817020: not read further (by use): no calls; fields + 96 */
static void kfad_17020(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    gm_set_u32(R(3) + 1732, R(4));
    int skip_30 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 1) == 0) {
            skip_30 = 1;
        }
        if (!skip_30) {
            if (CMPS(R(4), 2) == 0) {
                R(0) = 1;
                gm_set_u32(R(3) + 1728, R(0));
                return;
            }
            return;
        }
    }
    if (!skip_30) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = KFAD_SID_DEMO1BEGIN;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    R(12) = gm_u32(R(3) + 96);
    R(4) = KFAD_SID_DEMO1BEGIN;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    R(0) = 1;
    gm_set_u32(R(3) + 1728, R(0));
}

/* 0x80817080: not read further (by use): no calls; fields + 1728 */
static void kfad_17080(GM_CTX) {
    R(3) = gm_u32(R(3) + 1728);
}

/* 0x80817090: daKameckForAirshipDemo_c::create (vtable 0x80961058 + 0x8) */
static void kfad_create(GM_CTX) {
    I2_FN(0x80817090u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x808170B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 692);
    ctx->ctr = R(12);
    { ctx->lr = 0x808170C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = KFAD_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x808170E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808170F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
    R(3) = 1;
}

/* 0x80817120: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1596 (by use) */
static void kfad_createModel_7120(GM_CTX) {
    I2_FN(0x80817120u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(27, R(3));
    NV_R(29, KFAD_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1316;
    BL(0x8081715Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    NV_R(30, 0x80430000u);
    R(5) = R(29) + 12;
    R(3) = gm_u32(D_8042A038);
    R(4) = R(29) + 32;
    R(3) = R(3) + 4;
    BL(0x80817174u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1344, R(3));
    R(3) = R(27) + 1344;
    R(4) = R(29) + 32;
    BL(0x80817184u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1348;
    R(4) = sp + 44;
    R(5) = R(27) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x808171A8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1348;
    BL(0x808171B0u, fn_80064C00);
    R(3) = R(27) + 1344;
    R(4) = R(29) + 40;
    BL(0x808171BCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(3) = R(27) + 1412;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 40, R(31));
    R(6) = R(27) + 1316;
    R(7) = 0;
    BL(0x808171DCu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(27) + 1344;
    R(4) = R(29) + 52;
    BL(0x808171E8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1468;
    R(4) = sp + 32;
    R(5) = R(27) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x8081720Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1468;
    BL(0x80817214u, fn_80064C00);
    R(3) = R(27) + 1344;
    R(4) = R(29) + 72;
    BL(0x80817220u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(27) + 1532;
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 28, R(31));
    R(6) = R(27) + 1316;
    R(7) = 0;
    BL(0x80817240u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = gm_u32(R(30) - 24520);
    R(5) = R(29) + 88;
    R(4) = R(29) + 112;
    R(3) = R(3) + 4;
    BL(0x80817254u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1588, R(3));
    R(3) = R(27) + 1588;
    R(4) = R(29) + 112;
    BL(0x80817264u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1592;
    R(4) = sp + 20;
    R(5) = R(27) + 1316;
    R(6) = 363;
    R(7) = 1;
    R(8) = 0;
    BL(0x80817288u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(30, gm_u32(R(27) + 1596));
    NV_R(28, 0);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 16, R(4));
        R(4) = sp + 16;
        R(12) = gm_u32(R(30) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x808172BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(28, 1);
        }
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(30);
    } else {
        R(3) = 0;
    }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x30000u;
    R(4) = R(4) + 1;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x808172F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(27) + 1592;
    BL(0x80817300u, hle_fn_80168400);
    gm_set_u32(sp + 48, R(3));
    R(3) = sp + 48;
    R(4) = R(29) + 120;
    BL(0x80817310u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(27) + 1592;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = 0;
    BL(0x80817330u, fn_8000D660);
    R(3) = R(27) + 1592;
    BL(0x80817338u, fn_80064C00);
    R(3) = R(27) + 1588;
    R(4) = R(29) + 128;
    BL(0x80817344u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1656;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(27) + 1316;
    R(7) = 0;
    BL(0x80817364u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(27) + 1316;
    BL(0x8081736Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 80;
}

/* 0x80817390: not read further (by use): no calls; fields + 172, + 176, + 180, + 288, + 1724 */
static void kfad_17390(GM_CTX) {
    LFS(2, R(3) + AC_POS_X);
    R(4) = KFAD_RO_7B78;
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    LFS(3, R(4) + 4);
    R(4) = 0;
    R(5) = R(0) & 0xFFFFFFF7u;
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    R(6) = 3;
    R(0) = -1;
    STFS(R(3) + 1712, 2);
    STFS(R(3) + 1716, 1);
    STFS(R(3) + 1720, 0);
    STFS(R(3) + AC_SCALE_X, 3);
    STFS(R(3) + AC_SCALE_Y, 3);
    STFS(R(3) + AC_SCALE_Z, 3);
    gm_set_u32(R(3) + 896, R(6));
    gm_set_u32(R(3) + AC_PROPERTIES, R(5));
    st16(base, (R(3) + 1724), R(4));
    gm_set_u32(R(3) + 1728, R(4));
    gm_set_u32(R(3) + 1732, R(0));
    STFS(R(3) + 2136, 2);
    R(3) = 1;
}

/* 0x80817400: daKameckForAirshipDemo_c::execute (vtable 0x80961058 + 0x20) */
static void kfad_execute(GM_CTX) {
    I2_FN(0x80817400u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80817428u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 696);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081743Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80817460: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void kfad_calcModel_7460(GM_CTX) {
    I2_FN(0x80817460u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80817488u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8081749Cu, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808174B0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808174C4u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x808174D0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808174DCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1468;
    R(4) = R(31) + 124;
    BL(0x808174E8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1468;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808174F4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1592;
    R(4) = R(31) + 124;
    BL(0x80817500u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1592;
    R(4) = KFAD_RO_7B78;
    LFS(1, R(4) + 12);
    FU(2) = FU(1);
    FU(3) = FU(1);
    BL(0x8081751Cu, hle_setScale__Q23m3d5mdl_cFfff);
}

/* 0x80817530: daKameckForAirshipDemo_c::draw (vtable 0x80961058 + 0x2C) */
static void kfad_draw(GM_CTX) {
    I2_FN(0x80817530u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80817558u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081756Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817580u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KFAD_SID_DEMO2BEGIN;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817598u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1592);
        R(3) = R(31) + 1592;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808175B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808175D0: daKameckForAirshipDemo_c::doDelete (vtable 0x80961058 + 0x14) */
static void kfad_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808175E0: not read further (by use): calls fn_802BE800, hle_fn_800E81A0; fields + 1784, + 1808, + 1856 */
static void kfad_175e0(GM_CTX) {
    I2_FN(0x808175E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3) + 1772);
    NV_R(30, KFAD_RO_7B78);
    NV_R(27, R(3));
    LFS(6, R(30) + 44);
    NV_R(29, R(3) + 1788);
    LFS(3, R(30) + 56);
    NV_R(28, 0);
    LFS(5, R(30) + 48);
    LFS(4, R(30) + 52);
    LFS(2, R(30) + 60);
    LFS(1, R(30) + 64);
    LFS(0, R(30) + 68);
    STFS(R(3) + 1808, 6);
    STFS(R(3) + 1832, 5);
    STFS(R(3) + 1856, 4);
    STFS(R(3) + 1800, 3);
    STFS(R(3) + 1824, 2);
    STFS(R(3) + 1848, 3);
    STFS(R(3) + 1804, 1);
    STFS(R(3) + 1828, 6);
    STFS(R(3) + 1852, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x80817658u, fn_802BE800);
        R(3) = gm_u32(R(27) + 1784);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 3);
        NV_R(29, R(29) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(27) + 1784, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(27) + 1808);
    R(3) = R(27) + 1736;
    LFS(2, R(27) + 1856);
    BL(0x80817684u, hle_fn_800E81A0);
    R(3) = R(30) + 0;
    LFS(2, R(30) + 76);
    LFS(0, R(3) + 40);
    R(11) = sp + 32;
    LFS(1, R(30) + 72);
    FS(2, F(2) * F(0));
    LFS(0, R(30) + 48);
    FS(1, F(1) + F(2));
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    FS(0, F(1) / F(0));
    STFS(R(27) + AC_SPEED_X, 0);
}

/* 0x808176D0: not read further (by use): calls fn_802BE800, hle_fn_800E81A0; fields + 1712, + 1784, + 1808, + 1856, + 2136 */
static void kfad_176d0(GM_CTX) {
    I2_FN(0x808176D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    LFS(2, R(3) + 1712);
    NV_R(30, KFAD_RO_7B78);
    LFS(8, R(3) + 2136);
    R(4) = R(30) + 0;
    LFS(6, R(30) + 44);
    LFS(1, R(30) + 76);
    NV_R(31, R(3) + 1772);
    LFS(0, R(4) + 40);
    NV_R(27, R(3));
    LFS(4, R(30) + 56);
    NV_R(29, R(3) + 1788);
    FS(3, F(1) * F(0));
    LFS(0, R(30) + 72);
    LFS(5, R(30) + 80);
    NV_R(28, 0);
    LFS(1, R(30) + 64);
    FS(3, F(0) + F(3));
    LFS(0, R(30) + 68);
    LFS(7, R(4) + 28);
    FS(9, F(2) - F(3));
    LFS(3, R(30) + 60);
    LFS(2, R(4) + 32);
    STFS(R(3) + 1808, 6);
    FS(8, F(8) - F(9));
    FS(2, F(3) * F(2));
    STFS(R(3) + 1856, 5);
    FS(3, F(8) / F(7));
    STFS(R(3) + 1800, 4);
    STFS(R(3) + 1824, 2);
    STFS(R(3) + 1848, 4);
    STFS(R(3) + 1804, 1);
    STFS(R(3) + 1828, 6);
    STFS(R(3) + 1832, 3);
    STFS(R(3) + 1852, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x8081777Cu, fn_802BE800);
        R(3) = gm_u32(R(27) + 1784);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 3);
        NV_R(29, R(29) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(27) + 1784, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(27) + 1808);
    R(3) = R(27) + 1736;
    LFS(2, R(27) + 1856);
    BL(0x808177A8u, hle_fn_800E81A0);
    R(3) = R(30) + 0;
    R(11) = sp + 32;
    LFS(0, R(3) + 28);
    STFS(R(27) + AC_SPEED_X, 0);
}

/* 0x808177D0: daKameckForAirshipDemo_c::getLookatPos (vtable 0x80961058 + 0x70) */
static void kfad_getLookatPos(GM_CTX) {
    I2_FN(0x808177D0u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(4) + 1348;
    R(4) = 1;
    BL(0x808177F4u, hle_fn_80168230);
    LFS(0, sp + 8);
    STFS(R(31) + 0, 0);
    LFS(0, sp + 12);
    STFS(R(31) + FB_PARAM, 0);
}

/* 0x80817820: not read further (by use): calls SmoothRotation__FPsss; fields + 96 */
static void kfad_17820(GM_CTX) {
    I2_FN(0x80817820u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 704);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081784Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(5) = R(31);
    R(3) = R(30) + AC_ANGLE_Y;
    R(4) = (int16_t)R(0);
    BL(0x80817860u, hle_SmoothRotation__FPsss);
}

/* 0x80817880: not read further (by use): no calls; fields + 96, + 840 */
static void kfad_17880(GM_CTX) {
    I2_FN(0x80817880u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 700);
    ctx->ctr = R(12);
    { ctx->lr = 0x808178A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    NV_R(31, gm_u32(sp + 12));
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = (int16_t)R(0);
}

/* 0x808178E0: not read further (by use): no calls */
static void kfad_178e0(GM_CTX) {
    R(3) = 8192;
}

/* 0x808178F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 288 (by use) */
static void kfad_setAnim_78f0(GM_CTX) {
    I2_FN(0x808178F0u);
    gptr sp = gm_frame_sp;
    R(4) = KFAD_DATA_0F70;
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x8081791Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80817934u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80930000u);
    R(3) = R(29) + 1348;
    LFS(1, F_0_7BA4);
    R(4) = R(29) + 1412;
    BL(0x80817948u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80930000u);
    R(3) = R(29) + 1412;
    LFS(1, F_1_7BBC);
    BL(0x80817958u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1344;
    R(4) = KFAD_DATA_0F90;
    BL(0x80817968u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1532;
    R(4) = R(29) + 1468;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80817980u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 31652);
    R(3) = R(29) + 1468;
    R(4) = R(29) + 1532;
    BL(0x80817990u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 31676);
    R(3) = R(29) + 1532;
    BL(0x8081799Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29);
    R(4) = R(29) + AC_POS_X;
    BL(0x808179A8u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = gm_u32(R(29) + AC_PROPERTIES);
    R(0) = 0;
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(3) = R(4) & 0xFFFFFFF7u;
    gm_set_u32(R(29) + AC_PROPERTIES, R(3));
    gm_set_u8(R(29) + AC_VISIBLE, (uint8_t)R(0));
}

/* 0x808179E0: (empty; no StateID or vtable here refers to it) (by use) */
static void kfad_noop_179e0(GM_CTX) {
    return;
}

/* 0x808179F0: not read further (by use): calls kfad_17820; fields + 96, + 1348, + 1468 */
static void kfad_179f0(GM_CTX) {
    I2_FN(0x808179F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80817A18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817A2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 708);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817A40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80817A50u, hle_fn_2_AA070);
}

/* 0x80817A70: not read further (by use): no calls */
static void kfad_17a70(GM_CTX) {
    R(3) = 2048;
}

/* 0x80817A80: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 258, + 288, + 1280, + 1712, + 1716, + 1720 (by use) */
static void kfad_setAnim_7a80(GM_CTX) {
    I2_FN(0x80817A80u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80960000u);
    R(4) = R(31) + 4040;
    NV_R(30, KFAD_RO_7B78);
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x80817AB4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 16;
    R(6) = 1;
    BL(0x80817ACCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 44);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1412;
    BL(0x80817ADCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 68);
    R(3) = R(29) + 1412;
    BL(0x80817AE8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1344;
    R(4) = KFAD_DATA_0FD8;
    BL(0x80817AF8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1532;
    R(4) = R(29) + 1468;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80817B10u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 44);
    R(3) = R(29) + 1468;
    R(4) = R(29) + 1532;
    BL(0x80817B20u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 68);
    R(3) = R(29) + 1532;
    BL(0x80817B2Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1588;
    R(4) = R(31) + 4040;
    BL(0x80817B38u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1656;
    R(4) = R(29) + 1592;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80817B50u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 44);
    R(3) = R(29) + 1592;
    R(4) = R(29) + 1656;
    BL(0x80817B60u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 68);
    R(3) = R(29) + 1656;
    BL(0x80817B6Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(2, R(30) + 44);
    R(3) = 1;
    LFS(0, R(29) + 1720);
    LFS(4, R(30) + 84);
    R(4) = D_8042C1A4;
    FS(5, F(0) + F(2));
    LFS(3, R(30) + 88);
    LFS(1, R(29) + 1716);
    R(6) = 120;
    LFS(0, R(29) + 1712);
    R(5) = 0;
    FS(1, F(1) + F(3));
    R(0) = gm_u32(R(29) + AC_PROPERTIES);
    FS(0, F(0) + F(4));
    R(4) = (int16_t)ld16(base, (R(4) + 0));
    R(0) = R(0) & 0xFFFFFFF7u;
    st16(base, (R(29) + 1280), R(6));
    STFS(R(29) + AC_POS_X, 0);
    STFS(R(29) + AC_POS_Y, 1);
    STFS(R(29) + AC_POS_Z, 5);
    gm_set_u8(R(29) + 840, (uint8_t)R(5));
    st16(base, (R(29) + AC_ANGLE_Y), R(4));
    gm_set_u8(R(29) + AC_VISIBLE, (uint8_t)R(3));
    gm_set_u32(R(29) + AC_PROPERTIES, R(0));
    gm_set_u32(R(29) + 864, R(3));
    NV_R(31, gm_u32(sp + 60));
    NV_R(30, gm_u32(sp + 56));
    NV_R(29, gm_u32(sp + 52));
    STFS(sp + 32, 4);
    STFS(sp + 36, 3);
    STFS(sp + 40, 2);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 5);
}

/* 0x80817C10: (empty; no StateID or vtable here refers to it) (by use) */
static void kfad_noop_17c10(GM_CTX) {
    return;
}

/* 0x80817C20: probably the model's matrix (setDrawMatrix / calcWorld); calls calcWorld__Q23m3d5mdl_cFb, cvtSndObjctPos__6dAudioFRC7mVec2_c, fn_80198660, isAnimationDone__Q23m3d6fanm_cFv, getPlayer__9daPyMng_cFi; fields + 0, + 96, + 288, + 864, + 1348, + 1468, + 1592, + 1716 (by use) */
static void kfad_calcModel_7c20(GM_CTX) {
    I2_FN(0x80817C20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80817C54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817C68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1592);
    R(3) = R(31) + 1592;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817C7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 696);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817C90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80817C9Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = R(31);
    R(3) = sp + 24;
    R(12) = gm_u32(R(12) + 112);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817CB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(29, gm_u32(R(31) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = sp + 24;
    BL(0x80817CCCu, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
    R(3) = R(30);
    R(5) = R(29);
    R(6) = sp + 8;
    R(4) = 1427;
    R(7) = 0;
    BL(0x80817CE4u, fn_80198660);
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31) + 1412;
            BL(0x80817DB8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = KFAD_SID_DEMO1MAGIC;
                ctx->ctr = R(12);
                { ctx->lr = 0x80817DDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = R(31);
    R(3) = sp + 16;
    R(12) = gm_u32(R(12) + 112);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817D14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80930000u;
    R(4) = KFAD_RO_7B78;
    LFS(2, F_16);
    LFS(1, R(4) + 36);
    LFS(0, R(31) + 1716);
    FS(1, F(2) * F(1));
    LFS(2, sp + 20);
    FS(0, F(0) + F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 2) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u32(R(31) + AC_PROPERTIES);
    NV_R(28, 0);
    NV_R(29, 0x80430000u);
    NV_R(30, 1);
    R(0) = R(0) | 0x8u;
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    for (;;) {
        R(0) = R(28) & 0xFFu;
        R(3) = gm_u8(R(29) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x80817D7Cu, hle_getPlayer__9daPyMng_cFi);
            R(12) = gm_u32(R(3) + 96);
            R(4) = 67;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 1076);
            ctx->ctr = R(12);
            { ctx->lr = 0x80817D94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(31) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80817E00: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void kfad_setAnim_7e00(GM_CTX) {
    I2_FN(0x80817E00u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80960000u);
    R(4) = R(29) + 4080;
    NV_R(28, R(3));
    R(3) = R(3) + 1344;
    BL(0x80817E30u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 16;
    R(6) = 1;
    BL(0x80817E48u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80930000u);
    R(3) = R(28) + 1348;
    LFS(1, F_0_7BA4);
    R(4) = R(28) + 1412;
    BL(0x80817E5Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80930000u);
    R(3) = R(28) + 1412;
    LFS(1, F_1_7BBC);
    BL(0x80817E6Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1344;
    R(4) = KFAD_DATA_1000;
    BL(0x80817E7Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1532;
    R(4) = R(28) + 1468;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80817E94u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 31652);
    R(3) = R(28) + 1468;
    R(4) = R(28) + 1532;
    BL(0x80817EA4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 31676);
    R(3) = R(28) + 1532;
    BL(0x80817EB0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1588;
    R(4) = R(29) + 4080;
    BL(0x80817EBCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1656;
    R(4) = R(28) + 1592;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80817ED4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 31652);
    R(3) = R(28) + 1592;
    R(4) = R(28) + 1656;
    BL(0x80817EE4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 31676);
    R(3) = R(28) + 1656;
    BL(0x80817EF0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u32(R(28) + 864, R(0));
}

/* 0x80817F20: (empty; no StateID or vtable here refers to it) (by use) */
static void kfad_noop_17f20(GM_CTX) {
    return;
}

/* 0x80817F30: probably an animation bound (bind / bindAnim); calls calcWorld__Q23m3d5mdl_cFb, search__7fBase_cF6ActorsP7fBase_c, fn_4_2EAF0_80B4B540, fn_4_30850_80B4D2A0, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul ..; fields + 96, + 864, + 1280, + 1348, + 1468, + 1592, + 1732 (by use) */
static void kfad_setAnim_7f30(GM_CTX) {
    I2_FN(0x80817F30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, KFAD_RO_7B78);
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80817F68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817F7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1592);
    R(3) = R(31) + 1592;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817F90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 696);
    ctx->ctr = R(12);
    { ctx->lr = 0x80817FA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80817FB0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(0) = gm_u32(R(31) + 1732);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 305;
                R(4) = 0;
                BL(0x80818190u, hle_search__7fBase_cF6ActorsP7fBase_c);
                BL(0x80818194u, hle_fn_4_2EAF0);
            } else {
                if (CMPS(R(0), 1) == 0) {
                    R(3) = 306;
                    R(4) = 0;
                    BL(0x808181ACu, hle_search__7fBase_cF6ActorsP7fBase_c);
                    BL(0x808181B0u, hle_fn_4_30850);
                }
            }
            R(4) = 0x80430000u;
            R(3) = sp + 24;
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(31) + 1712;
            BL(0x808181C4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = sp + 24;
            R(4) = 1451;
            R(6) = 0;
            BL(0x808181D8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(3) = gm_u32(R(31) + 864);
            R(0) = 100;
            st16(base, (R(31) + 1280), R(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(0) = 1;
                gm_set_u32(R(31) + 1728, R(0));
            }
            return;
        }
        return;
    }
    LFS(1, R(29) + 92);
    R(3) = R(31) + 1656;
    BL(0x80817FDCu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = R(31);
        R(3) = sp + 56;
        R(12) = gm_u32(R(12) + 112);
        ctx->ctr = R(12);
        { ctx->lr = 0x80817FFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80430000u;
        R(3) = sp + 40;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = sp + 56;
        BL(0x80818010u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(30);
        R(5) = sp + 40;
        R(4) = 1255;
        R(6) = 0;
        BL(0x80818024u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    } else {
        LFS(1, R(29) + 96);
        R(3) = R(31) + 1656;
        BL(0x80818034u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = R(31);
            R(3) = sp + 48;
            R(12) = gm_u32(R(12) + 112);
            ctx->ctr = R(12);
            { ctx->lr = 0x80818054u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = 0x80430000u;
            R(3) = sp + 32;
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(4) = sp + 48;
            BL(0x80818068u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
            R(3) = R(30);
            R(5) = sp + 32;
            R(4) = 1254;
            R(6) = 0;
            BL(0x8081807Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        }
    }
    R(3) = R(31) + 1412;
    BL(0x80818084u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    NV_R(30, 0x80960000u);
    R(3) = R(31) + 1344;
    R(4) = R(30) + 4120;
    BL(0x8081809Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 16;
    R(6) = 0;
    BL(0x808180B4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 44);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x808180C4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(29) + 68);
    R(3) = R(31) + 1412;
    BL(0x808180D0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31) + 1344;
    R(4) = KFAD_DATA_102C;
    BL(0x808180E0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(31) + 1532;
    R(4) = R(31) + 1468;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x808180F8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 44);
    R(3) = R(31) + 1468;
    R(4) = R(31) + 1532;
    BL(0x80818108u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(29) + 68);
    R(3) = R(31) + 1532;
    BL(0x80818114u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31) + 1588;
    R(4) = R(30) + 4120;
    BL(0x80818120u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1656;
    R(4) = R(31) + 1592;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80818138u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 44);
    R(3) = R(31) + 1592;
    R(4) = R(31) + 1656;
    BL(0x80818148u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(29) + 68);
    R(3) = R(31) + 1656;
    BL(0x80818154u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(31) + 864);
    R(0) = 15;
    st16(base, (R(31) + 1280), R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80818220: probably an animation bound (bind / bindAnim); calls kfad_175e0, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, hle_fn_800E81C0; fields + 258, + 1712, + 1716, + 1720, + 1724 (by use) */
static void kfad_setAnim_8220(GM_CTX) {
    I2_FN(0x80818220u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(0) = 2;
    R(4) = R(0) ^ 0x80000000u;
    NV_R(31, KFAD_RO_7B78);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 20, R(4));
    R(4) = 0x80430000u;
    { uint32_t ea_ = (R(31) + 104); FU(2) = ld64(base, ea_); }
    R(4) = R(4) - 15968;
    gm_set_u32(sp + 16, R(0));
    LFS(0, R(31) + 60);
    NV_R(30, R(3));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    LFS(3, R(3) + 1716);
    FS(1, F(1) - F(2));
    R(0) = gm_u8(R(4) + 1);
    LFS(4, R(3) + 1712);
    LFS(2, R(3) + 1720);
    R(0) = (int8_t)R(0);
    FS(0, F(0) * F(1));
    STFS(R(3) + 172, 4);
    FS(0, F(3) + F(0));
    STFS(R(3) + 180, 2);
    STFS(R(3) + 176, 0);
    gm_set_u32(R(3) + 864, R(5));
    gm_set_u8(R(3) + 840, (uint8_t)R(5));
    st16(base, (R(3) + 258), R(0));
    gm_set_u8(R(3) + 292, (uint8_t)R(5));
    BL(0x808182ACu, hle_fn_2_A9E30);
    R(3) = R(30) + 1344;
    R(4) = KFAD_DATA_1048;
    BL(0x808182BCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x808182D4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 44);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x808182E4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 68);
    R(3) = R(30) + 1412;
    BL(0x808182F0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30) + 1344;
    R(4) = KFAD_DATA_104C;
    BL(0x80818300u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1532;
    R(4) = R(30) + 1468;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80818318u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 44);
    R(3) = R(30) + 1468;
    R(4) = R(30) + 1532;
    BL(0x80818328u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 68);
    R(3) = R(30) + 1532;
    BL(0x80818334u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 25;
    st16(base, (R(30) + 1724), R(0));
    LFS(1, R(31) + 68);
    R(3) = R(30) + 1736;
    R(4) = 2;
    BL(0x8081834Cu, hle_fn_800E81C0);
    R(3) = R(31) + 0;
    LFS(0, R(31) + 100);
    LFS(2, R(31) + 76);
    LFS(1, R(3) + 40);
    LFS(4, R(3) + 8);
    FS(3, F(2) * F(1));
    LFS(2, R(31) + 72);
    STFS(R(30) + 180, 0);
    LFS(1, R(30) + 1712);
    FS(0, F(2) + F(3));
    STFS(R(30) + 220, 4);
    STFS(R(30) + 224, 4);
    FS(0, F(1) + F(0));
    STFS(R(30) + 228, 4);
    STFS(R(30) + 172, 0);
}

/* 0x808183A0: (empty; no StateID or vtable here refers to it) (by use) */
static void kfad_noop_183a0(GM_CTX) {
    return;
}

/* 0x808183B0: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec2_c, fn_80198660, hle_fn_800E81E0, fn_800E85A0, kfad_176d0, kfad_17820; fields + 0, + 96, + 172, + 232, + 864, + 1348, + 1468, + 1712 */
static void kfad_183b0(GM_CTX) {
    I2_FN(0x808183B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, KFAD_RO_7B78);
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x808183ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80818400u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = R(31);
    R(3) = sp + 16;
    R(12) = gm_u32(R(12) + 112);
    ctx->ctr = R(12);
    { ctx->lr = 0x80818418u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(31) + 0));
    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80818430u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
    R(3) = R(28);
    R(5) = R(30);
    R(6) = sp + 8;
    R(4) = 1429;
    R(7) = 0;
    BL(0x80818448u, fn_80198660);
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_31 = 0;
    int skip_32 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_31 = 1;
        }
        if (!skip_31) {
            skip_32 = 1;
        }
    }
    if (!skip_32) {
        if (!skip_31) {
            R(3) = (int16_t)ld16(base, (R(31) + 1724));
            R(0) = R(3) - 1;
            st16(base, (R(31) + 1724), R(0));
            R(0) = (int16_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 0)) {
                skip_32 = 1;
            }
            if (!skip_32) {
                R(3) = R(31) + 1736;
                BL(0x8081847Cu, hle_fn_800E81E0);
                LFS(1, R(31) + 1736);
                R(3) = R(31) + 1760;
                BL(0x80818488u, fn_800E85A0);
                LFS(0, R(31) + 1716);
                R(3) = 1;
                R(0) = gm_u8(R(31) + 1752);
                FS(2, F(0) + F(1));
                LFS(1, R(31) + AC_POS_X);
                LFS(0, R(31) + AC_SPEED_X);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                STFS(R(31) + AC_POS_Y, 2);
                FS(0, F(1) + F(0));
                gm_set_u8(R(31) + 840, (uint8_t)R(3));
                STFS(R(31) + AC_POS_X, 0);
                if (CR_BIT(ctx, 2)) {
                    skip_32 = 1;
                }
                if (!skip_32) {
                    NV_R(30, R(29) + 0);
                    R(0) = 0;
                    LFS(2, R(29) + 76);
                    R(3) = R(31);
                    LFS(0, R(30) + 40);
                    LFS(1, R(29) + 72);
                    FS(2, F(2) * F(0));
                    LFS(0, R(31) + 1712);
                    gm_set_u8(R(31) + 840, (uint8_t)R(0));
                    FS(1, F(1) + F(2));
                    FU(1) = FU(1) ^ 0x8000000000000000ull;
                    FS(0, F(0) + F(1));
                    STFS(R(31) + AC_POS_X, 0);
                    BL(0x808184F0u, hle_fn_2_A9F20);
                    LFS(1, R(29) + 60);
                    R(4) = 25;
                    LFS(0, R(30) + 32);
                    R(3) = gm_u32(R(31) + 864);
                    LFS(2, R(30) + 4);
                    FS(1, F(1) * F(0));
                    LFS(0, R(29) + 112);
                    R(0) = R(3) + 1;
                    STFS(R(31) + 1824, 1);
                    STFS(R(31) + AC_SCALE_X, 2);
                    STFS(R(31) + AC_SCALE_Y, 2);
                    STFS(R(31) + AC_SCALE_Z, 2);
                    STFS(R(31) + AC_POS_Z, 0);
                    st16(base, (R(31) + 1724), R(4));
                    gm_set_u32(R(31) + 864, R(0));
                    skip_32 = 1;
                }
            }
        }
        if (!skip_32) {
            R(3) = (int16_t)ld16(base, (R(31) + 1724));
            R(0) = R(3) - 1;
            st16(base, (R(31) + 1724), R(0));
            R(0) = (int16_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 0)) {
                R(3) = R(31) + 1736;
                BL(0x8081854Cu, hle_fn_800E81E0);
                LFS(1, R(31) + 1736);
                R(3) = R(31) + 1760;
                BL(0x80818558u, fn_800E85A0);
                LFS(0, R(31) + 1716);
                LFS(3, R(31) + AC_POS_X);
                FS(4, F(0) + F(1));
                LFS(2, R(31) + AC_SPEED_X);
                LFS(5, R(31) + 1736);
                LFS(0, R(29) + 44);
                FS(1, F(3) + F(2));
                STFS(R(31) + AC_POS_Y, 4);
                cr_fcmp(ctx, 0, F(0), F(5));
                STFS(R(31) + AC_POS_X, 1);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u32(R(31) + 1728, R(0));
                    R(3) = R(31);
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(4) = KFAD_SID_DEMOWAIT;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808185A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 708);
    ctx->ctr = R(12);
    { ctx->lr = 0x808185BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x808185CCu, hle_fn_2_AA070);
}

/* 0x808185F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kfad_sinit(GM_CTX) {
    I2_FN(0x808185F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    NV_R(29, KFAD_PROFILE);
    R(5) = R(29) + 1228;
    R(11) = gm_u32(R(29) + 1228);
    R(4) = R(29) + 1240;
    R(3) = R(29) + 1252;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, KFAD_BSS_9B20);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 1372);
    R(8) = gm_u32(R(29) + 1240);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1252);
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
    BL(0x80818670u, hle_fn_2_A95E0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80818680u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(11) = gm_u32(sp + 148);
    NV_R(30, KFAD_DATA_1560);
    R(10) = gm_u32(sp + 128);
    NV_R(31, 0x80820000u);
    R(9) = gm_u32(sp + 132);
    R(4) = R(31) - 30256;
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
    BL(0x808186ECu, __register_global_object_8076D820);
    R(5) = R(29) + 1264;
    R(4) = R(29) + 1276;
    R(3) = R(29) + 1288;
    R(11) = gm_u32(R(29) + 1264);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1416);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1276);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1288);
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
    BL(0x80818748u, hle_fn_2_A95F0);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80818758u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 30256;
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
    BL(0x808187B8u, __register_global_object_8076D820);
    R(5) = R(29) + 1300;
    R(4) = R(29) + 1312;
    R(3) = R(29) + 1324;
    R(11) = gm_u32(R(29) + 1300);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1464);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1312);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1324);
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
    BL(0x80818814u, hle_fn_2_A9600);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80818824u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 30256;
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
    BL(0x80818884u, __register_global_object_8076D820);
    R(5) = R(29) + 1336;
    R(4) = R(29) + 1348;
    R(3) = R(29) + 1360;
    R(11) = gm_u32(R(29) + 1336);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1512);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1348);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1360);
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
    BL(0x808188E0u, hle_fn_2_A9610);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x808188F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 30256;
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
    BL(0x80818950u, __register_global_object_8076D820);
    R(11) = sp + 192;
}

/* 0x80818D10: the profile's build (KAMECK_FOR_CASTLE_DEMO): new daKameckForCastleDemo_c, its constructor inlined (the vtable 0x80961680) */
static void kfcd_build(GM_CTX) {
    I2_FN(0x80818D10u);
    R(3) = 2408;
    BL(0x80818D24u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80818D30u, hle_fn_2_AB5C0);
    }
}

/* 0x80818D40: not read further (by use): no calls */
static void kfcd_18d40(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80818D50: not read further (by use): no calls */
static void kfcd_18d50(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80818D60: not read further (by use): no calls */
static void kfcd_18d60(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80818D70: daKameckForCastleDemo_c::daKameckForCastleDemo_c (by use: the build's constructor, the vtable 0x80961680) */
static void kfcd_ctor(GM_CTX) {
    I2_FN(0x80818D70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, R(3));
    BL(0x80818D8Cu, hle___ct__5dEn_cFv);
    R(3) = R(31) + 1316;
    R(4) = KFCD_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x80818DA0u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(25, 0);
    gm_set_u32(R(31) + 1344, R(25));
    R(3) = R(31) + 1348;
    BL(0x80818DB0u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(27, R(31) + 1412);
    R(3) = R(27);
    BL(0x80818DBCu, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(31) + 1468;
    NV_R(26, KFCD_DATA_1528);
    gm_set_u32(R(27) + 0, R(26));
    BL(0x80818DD0u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(24, R(31) + 1532);
    R(3) = R(24);
    BL(0x80818DDCu, hle___ct__Q23m3d6fanm_cFv);
    R(8) = R(31) + 1604;
    NV_R(29, 0x807F0000u);
    NV_R(27, D_80350068);
    R(0) = R(8) + 12;
    NV_R(28, KFCD_DATA_B628);
    NV_R(30, 0x807F0000u);
    gm_set_u32(R(24) + 0, R(26));
    R(3) = R(31) + 1632;
    R(4) = R(29) + 12768;
    R(5) = R(30) + 12848;
    gm_set_u32(R(31) + 1616, R(27));
    R(6) = 24;
    R(7) = 3;
    gm_set_u32(R(31) + 1612, R(0));
    gm_set_u32(R(31) + 1608, R(25));
    gm_set_u32(R(8) + 16, R(8));
    gm_set_u32(R(31) + 1624, R(25));
    gm_set_u32(R(31) + 1628, R(25));
    gm_set_u32(R(31) + 1604, R(28));
    BL(0x80818E34u, __construct_array_802DC9A0);
    R(3) = R(31) + 1704;
    BL(0x80818E3Cu, hle_fn_800E8130);
    R(8) = R(31) + 1728;
    gm_set_u32(R(8) + 16, R(8));
    R(0) = R(8) + 12;
    R(3) = R(31) + 1756;
    gm_set_u32(R(31) + 1740, R(27));
    R(4) = R(29) + 12768;
    R(5) = R(30) + 12848;
    R(6) = 24;
    gm_set_u32(R(31) + 1736, R(0));
    R(7) = 7;
    gm_set_u32(R(31) + 1732, R(25));
    gm_set_u32(R(31) + 1748, R(25));
    gm_set_u32(R(31) + 1752, R(25));
    gm_set_u32(R(31) + 1728, R(28));
    BL(0x80818E78u, __construct_array_802DC9A0);
    R(3) = R(31) + 1924;
    BL(0x80818E80u, hle_fn_800E8130);
    NV_R(24, R(31) + 1948);
    R(3) = R(24);
    BL(0x80818E8Cu, hle___ct__Q23EGG6EffectFv);
    NV_R(26, R(31) + 2228);
    R(3) = KFCD_DATA_FDD0;
    gm_set_u32(R(24) + 0, R(3));
    R(3) = 0x80430000u;
    R(4) = 0;
    R(5) = gm_u32(SND_AUDIO_MGR_P);
    R(3) = R(26);
    R(5) = gm_u32(R(5) + 1468);
    BL(0x80818EB4u, __ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer_80197300);
    R(4) = 0x80930000u;
    R(3) = 0x80930000u;
    LFS(1, F_1_7C2C);
    LFS(0, F_0_7C30);
    R(6) = KFCD_DATA_1998;
    gm_set_u32(R(26) + 0, R(6));
    R(3) = R(26) + 116;
    R(4) = FN_KFCD_18F50;
    R(5) = FN_KFCD_18F70;
    STFS(R(26) + 100, 1);
    R(6) = 8;
    R(7) = 6;
    gm_set_u32(R(26) + 104, R(25));
    STFS(R(26) + 108, 1);
    STFS(R(26) + 112, 0);
    BL(0x80818F00u, __construct_array_802DC9A0);
    R(3) = R(26);
    R(4) = 0;
    R(5) = 4;
    BL(0x80818F10u, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
    R(3) = 6;
    R(4) = KFCD_DATA_1958;
    R(0) = 1;
    gm_set_u32(R(26) + 84, R(3));
    R(11) = sp + 48;
    R(3) = R(31);
    gm_set_u32(R(26) + 88, R(0));
    gm_set_u32(R(26) + 0, R(4));
}

/* 0x80818F50: not read further (by use): no calls */
static void kfcd_18f50(GM_CTX) {
    R(4) = 0x80930000u;
    R(0) = 0;
    LFS(0, F_1_7C2C);
    gm_set_u32(R(3) + 0, R(0));
    STFS(R(3) + FB_PARAM, 0);
}

/* 0x80818F70: not read further (by use): calls DetachSound__Q34nw4r3snd11SoundHandleFv, __dl__FPv */
static void kfcd_18f70(GM_CTX) {
    I2_FN(0x80818F70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            BL(0x80818F9Cu, DetachSound__Q34nw4r3snd11SoundHandleFv_8027A200);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80818FACu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80818FD0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80961998) (by use) */
static void kfcd_stateIf1998_dtor(GM_CTX) {
    I2_FN(0x80818FD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 8;
        R(4) = FN_KFCD_18F70;
        R(6) = 6;
        R(3) = R(3) + 116;
        BL(0x8081900Cu, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80819018u, __dt__15NMSndObjectBaseFv_80197380);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80819028u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80819050: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80961958) (by use) */
static void kfcd_stateIf1958_dtor(GM_CTX) {
    I2_FN(0x80819050u);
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
            R(4) = FN_KFCD_18F70;
            R(6) = 6;
            R(3) = R(3) + 116;
            BL(0x80819094u, __destroy_arr_802DCA98);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808190A0u, __dt__15NMSndObjectBaseFv_80197380);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808190B0u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x808190D0: daKameckForCastleDemo_c::dtor (vtable 0x80961680 + 0x48) */
static void kfcd_dtor(GM_CTX) {
    I2_FN(0x808190D0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x8B4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + 116;
                R(4) = FN_KFCD_18F70;
                R(5) = 8;
                R(6) = 6;
                BL(0x80819120u, __destroy_arr_802DCA98);
                R(3) = R(31);
                R(4) = 0;
                BL(0x8081912Cu, __dt__15NMSndObjectBaseFv_80197380);
            }
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x79Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80819140u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1924;
    R(4) = -1;
    BL(0x8081914Cu, hle_fn_800E8160);
    R(3) = R(29) + 1756;
    R(4) = D_807F3230;
    R(5) = 24;
    R(6) = 7;
    BL(0x80819164u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x6C0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x8081917Cu, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x80819188u, fn_802BE7C0);
        }
    }
    R(3) = R(29) + 1704;
    R(4) = -1;
    BL(0x80819194u, hle_fn_800E8160);
    R(3) = R(29) + 1632;
    R(4) = D_807F3230;
    R(5) = 24;
    R(6) = 3;
    BL(0x808191ACu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x644u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x808191C4u, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x808191D0u, fn_802BE7C0);
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x5FCu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808191E0u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1468;
    R(4) = -1;
    BL(0x808191ECu, hle___dt__Q23m3d5mdl_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808191FCu, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x80819208u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x80819214u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80819220u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80819230u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80819250: not read further (by use): no calls; fields + 0 */
static void kfcd_19250(GM_CTX) {
    I2_FN(0x80819250u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081926Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KFCD_SID_DEMOWAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80819284u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808192A0: not read further (by use): no calls; fields + 1924 */
static void kfcd_192a0(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(1, R(3) + 1924);
    LFS(0, F_285);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x808192C0: not read further (by use): calls fn_800E85A0; fields + 916, + 1924, + 2224 */
static void kfcd_192c0(GM_CTX) {
    I2_FN(0x808192C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808192E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KFCD_SID_DEMOST2;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80819300u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 1924);
        R(3) = R(31) + 1728;
        BL(0x80819314u, fn_800E85A0);
        R(3) = 0x80930000u;
        F(2) = frsp(F(1));
        LFS(0, F_0_7C30);
        STFS(R(31) + 2224, 1);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0x80930000u;
            LFS(0, F_1_7C2C);
            cr_fcmp(ctx, 0, F(2), F(0));
        }
        LFS(1, R(31) + 2224);
    } else {
        R(3) = 0x80930000u;
        LFS(1, F_0_7C30);
    }
}

/* 0x80819360: daKameckForCastleDemo_c::create (vtable 0x80961680 + 0x8) */
static void kfcd_create(GM_CTX) {
    I2_FN(0x80819360u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x80819384u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 680);
    ctx->ctr = R(12);
    { ctx->lr = 0x80819398u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = KFCD_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x808193B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808193C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
    R(3) = 1;
}

/* 0x808193F0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void kfcd_createModel_93f0(GM_CTX) {
    I2_FN(0x808193F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, KFCD_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80819430u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 32;
    R(3) = R(3) + 4;
    BL(0x80819448u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 32;
    BL(0x80819458u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 28;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x8081947Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80819484u, fn_80064C00);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 40;
    BL(0x80819490u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x808194B0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 52;
    BL(0x808194BCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1468;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x808194E0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1468;
    BL(0x808194E8u, fn_80064C00);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 72;
    BL(0x808194F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1532;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80819514u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x8081951Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80819540: not read further (by use): calls kfcd_198f0; fields + 96, + 172, + 176, + 180, + 288, + 1600 */
static void kfcd_19540(GM_CTX) {
    I2_FN(0x80819540u);
    gptr sp = gm_frame_sp;
    R(4) = KFCD_RO_7C18;
    LFS(3, R(4) + 4);
    R(0) = 3;
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1588, 2);
    STFS(R(3) + 1592, 1);
    STFS(R(3) + 1596, 0);
    STFS(R(3) + AC_SCALE_X, 3);
    STFS(R(3) + AC_SCALE_Y, 3);
    STFS(R(3) + AC_SCALE_Z, 3);
    gm_set_u32(R(3) + 896, R(0));
    BL(0x80819590u, hle_fn_2_AC140);
    R(3) = 0x80930000u;
    R(4) = gm_u32(R(31) + AC_PROPERTIES);
    LFS(0, F_0_7C30);
    R(0) = 0;
    R(3) = R(4) & 0xFFFFFFF7u;
    gm_set_u32(R(31) + AC_PROPERTIES, R(3));
    R(3) = R(31);
    st16(base, (R(31) + 1600), R(0));
    STFS(R(31) + 2224, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x808195C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808195E0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 840, + 1948 (by use) */
static void kfcd_calcModel_95e0(GM_CTX) {
    I2_FN(0x808195E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80819608u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8081961Cu, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80819630u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80819644u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80819650u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8081965Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80819668u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(0) = 0;
    st16(base, sp + 20, R(0));
    R(3) = R(31) + 1348;
    R(5) = sp + 88;
    st16(base, sp + 22, R(0));
    R(4) = 15;
    st16(base, sp + 24, R(0));
    BL(0x80819688u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(1, F_0_7C30);
    R(3) = sp + 40;
    LFS(2, F_24);
    FU(3) = FU(1);
    BL(0x808196A4u, PSMTXTrans_801C0BD0);
    R(3) = sp + 88;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x808196B4u, PSMTXConcat_801C0540);
    R(3) = sp + 88;
    R(4) = sp + 28;
    BL(0x808196C0u, hle_fn_8016F130);
    R(0) = gm_u8(R(31) + 840);
    R(3) = -16384;
    if (CMPS(R(0), 0) == 0) {
        R(3) = 16384;
    }
    st16(base, sp + 22, R(3));
    R(3) = R(31) + 1948;
    R(4) = sp + 28;
    R(5) = sp + 20;
    R(12) = gm_u32(R(31) + 1948);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    { ctx->lr = 0x808196F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80819710: daKameckForCastleDemo_c::execute (vtable 0x80961680 + 0x20) */
static void kfcd_execute(GM_CTX) {
    I2_FN(0x80819710u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80819738u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081974Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80819770: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void kfcd_calcModel_9770(GM_CTX) {
    I2_FN(0x80819770u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80819798u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x808197ACu, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x808197C0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x808197D4u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x808197E0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808197ECu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x808197F8u, hle_calcWorld__Q23m3d5mdl_cFb);
    LFS(1, R(31) + AC_POS_X);
    R(3) = sp + 32;
    LFS(2, R(31) + AC_POS_Y);
    LFS(3, R(31) + AC_POS_Z);
    BL(0x8081980Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = sp + 32;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80819820u, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = sp + 32;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80819834u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = sp + 32;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80819848u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 1468;
    R(4) = sp + 32;
    BL(0x80819854u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1468;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80819860u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x80819880: daKameckForCastleDemo_c::draw (vtable 0x80961680 + 0x2C) */
static void kfcd_draw(GM_CTX) {
    I2_FN(0x80819880u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x808198A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808198BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808198E0: daKameckForCastleDemo_c::doDelete (vtable 0x80961680 + 0x14) */
static void kfcd_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808198F0: not read further (by use): calls fn_802BE800, hle_fn_800E81A0; fields + 1628, + 1652, + 1700, + 1752, + 1776, + 1920 */
static void kfcd_198f0(GM_CTX) {
    I2_FN(0x808198F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3) + 1616);
    NV_R(30, KFCD_RO_7C18);
    NV_R(27, R(3));
    LFS(1, R(30) + 44);
    NV_R(29, R(3) + 1632);
    LFS(4, R(30) + 24);
    NV_R(28, 0);
    LFS(3, R(30) + 36);
    LFS(2, R(30) + 40);
    LFS(0, R(30) + 48);
    STFS(R(3) + 1652, 4);
    STFS(R(3) + 1676, 3);
    STFS(R(3) + 1700, 2);
    STFS(R(3) + 1644, 1);
    STFS(R(3) + 1668, 0);
    STFS(R(3) + 1692, 1);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x80819954u, fn_802BE800);
        R(3) = gm_u32(R(27) + 1628);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 3);
        NV_R(29, R(29) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(27) + 1628, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(27) + 1652);
    R(3) = R(27) + 1704;
    LFS(2, R(27) + 1700);
    BL(0x80819980u, hle_fn_800E81A0);
    LFS(9, R(30) + 24);
    NV_R(31, R(27) + 1740);
    LFS(1, R(30) + 76);
    NV_R(29, R(27) + 1756);
    LFS(8, R(30) + 52);
    NV_R(28, 0);
    LFS(7, R(30) + 56);
    LFS(6, R(30) + 60);
    LFS(5, R(30) + 64);
    LFS(4, R(30) + 28);
    LFS(3, R(30) + 68);
    LFS(2, R(30) + 72);
    LFS(0, R(30) + 20);
    STFS(R(27) + 1776, 9);
    STFS(R(27) + 1800, 8);
    STFS(R(27) + 1824, 7);
    STFS(R(27) + 1848, 6);
    STFS(R(27) + 1872, 5);
    STFS(R(27) + 1896, 4);
    STFS(R(27) + 1920, 3);
    STFS(R(27) + 1768, 9);
    STFS(R(27) + 1792, 9);
    STFS(R(27) + 1816, 2);
    STFS(R(27) + 1840, 1);
    STFS(R(27) + 1864, 1);
    STFS(R(27) + 1888, 0);
    STFS(R(27) + 1912, 9);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x808199F8u, fn_802BE800);
        R(3) = gm_u32(R(27) + 1752);
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 7);
        NV_R(29, R(29) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(27) + 1752, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(27) + 1776);
    R(3) = R(27) + 1924;
    LFS(2, R(27) + 1920);
    BL(0x80819A24u, hle_fn_800E81A0);
    R(11) = sp + 32;
}

/* 0x80819A40: daKameckForCastleDemo_c::getLookatPos (vtable 0x80961680 + 0x70) */
static void kfcd_getLookatPos(GM_CTX) {
    I2_FN(0x80819A40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(4) + 864);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(4) + 1348;
        R(5) = sp + 24;
        R(4) = 1;
        BL(0x80819A70u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = sp + 24;
        R(4) = sp + 8;
        BL(0x80819A7Cu, hle_fn_8016F130);
        LFS(0, sp + 8);
        STFS(R(31) + 0, 0);
        LFS(0, sp + 12);
        STFS(R(31) + FB_PARAM, 0);
    } else {
        LFS(0, R(4) + 172);
        STFS(R(3) + 0, 0);
        LFS(0, R(4) + 176);
        STFS(R(3) + 4, 0);
    }
}

/* 0x80819AC0: not read further (by use): calls SmoothRotation__FPsss; fields + 96 */
static void kfcd_19ac0(GM_CTX) {
    I2_FN(0x80819AC0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 696);
    ctx->ctr = R(12);
    { ctx->lr = 0x80819AECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(5) = R(31);
    R(3) = R(30) + AC_ANGLE_Y;
    R(4) = (int16_t)R(0);
    BL(0x80819B00u, hle_SmoothRotation__FPsss);
}

/* 0x80819B20: not read further (by use): no calls; fields + 96, + 840 */
static void kfcd_19b20(GM_CTX) {
    I2_FN(0x80819B20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 692);
    ctx->ctr = R(12);
    { ctx->lr = 0x80819B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    NV_R(31, gm_u32(sp + 12));
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = (int16_t)R(0);
}

/* 0x80819B80: not read further (by use): no calls */
static void kfcd_19b80(GM_CTX) {
    R(3) = 8192;
}

/* 0x80819B90: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 288 (by use) */
static void kfcd_setAnim_9b90(GM_CTX) {
    I2_FN(0x80819B90u);
    gptr sp = gm_frame_sp;
    R(4) = KFCD_DATA_15F0;
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x80819BBCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80819BD4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80930000u);
    R(3) = R(29) + 1348;
    LFS(1, F_0_7C30);
    R(4) = R(29) + 1412;
    BL(0x80819BE8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80930000u);
    R(3) = R(29) + 1412;
    LFS(1, F_1_7C2C);
    BL(0x80819BF8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1344;
    R(4) = KFCD_DATA_1610;
    BL(0x80819C08u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1532;
    R(4) = R(29) + 1468;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80819C20u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 31792);
    R(3) = R(29) + 1468;
    R(4) = R(29) + 1532;
    BL(0x80819C30u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 31788);
    R(3) = R(29) + 1532;
    BL(0x80819C3Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29);
    R(4) = R(29) + AC_POS_X;
    BL(0x80819C48u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = gm_u32(R(29) + AC_PROPERTIES);
    R(0) = 0;
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(3) = R(4) & 0xFFFFFFF7u;
    gm_set_u32(R(29) + AC_PROPERTIES, R(3));
    gm_set_u8(R(29) + AC_VISIBLE, (uint8_t)R(0));
}

/* 0x80819C80: (empty; no StateID or vtable here refers to it) (by use) */
static void kfcd_noop_19c80(GM_CTX) {
    return;
}

/* 0x80819C90: not read further (by use): calls kfcd_19ac0; fields + 96, + 1348, + 1468 */
static void kfcd_19c90(GM_CTX) {
    I2_FN(0x80819C90u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80819CB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80819CCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 700);
    ctx->ctr = R(12);
    { ctx->lr = 0x80819CE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80819CF0u, hle_fn_2_AC310);
}

/* 0x80819D10: not read further (by use): no calls */
static void kfcd_19d10(GM_CTX) {
    R(3) = 2048;
}

/* 0x80819D20: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, getCurrentFrame__Q23m3d6banm_cFv ..; fields + 258, + 288, + 1588, + 1592, + 1596, + 2228 (by use) */
static void kfcd_setAnim_9d20(GM_CTX) {
    I2_FN(0x80819D20u);
    gptr sp = gm_frame_sp;
    R(4) = KFCD_DATA_1620;
    NV_R(31, KFCD_RO_7C18);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80819D50u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80819D68u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 24);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80819D78u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 20);
    R(3) = R(30) + 1412;
    BL(0x80819D84u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30) + 1344;
    R(4) = KFCD_DATA_1630;
    BL(0x80819D94u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1532;
    R(4) = R(30) + 1468;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80819DACu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 24);
    R(3) = R(30) + 1468;
    R(4) = R(30) + 1532;
    BL(0x80819DBCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 20);
    R(3) = R(30) + 1532;
    BL(0x80819DC8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = 5;
    R(5) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(3));
    R(0) = 2;
    { uint32_t ea_ = (R(31) + 96); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(5));
    R(0) = R(0) ^ 0x80000000u;
    LFS(2, R(31) + 80);
    R(3) = R(30);
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    R(4) = R(30) + AC_POS_X;
    gm_set_u32(sp + 28, R(0));
    FS(1, F(0) - F(3));
    LFS(5, R(30) + 1588);
    gm_set_u32(sp + 24, R(5));
    LFS(4, R(30) + 1592);
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(1, F(2) * F(1));
    FS(0, F(0) - F(3));
    LFS(3, R(30) + 1596);
    FS(1, F(5) + F(1));
    STFS(R(30) + AC_POS_Z, 3);
    FS(0, F(2) * F(0));
    STFS(R(30) + AC_POS_X, 1);
    FS(0, F(4) + F(0));
    STFS(R(30) + AC_POS_Y, 0);
    BL(0x80819E38u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(5) = R(3) & 0xFFu;
    R(4) = D_8042C1A0;
    R(0) = gm_u32(R(30) + AC_PROPERTIES);
    R(4) = gm_u8(R(4) + R(5));
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(0) | 0x8u;
    R(0) = 1;
    R(4) = (int8_t)R(4);
    gm_set_u32(R(30) + AC_PROPERTIES, R(3));
    R(3) = R(30) + 1412;
    st16(base, (R(30) + AC_ANGLE_Y), R(4));
    gm_set_u8(R(30) + AC_VISIBLE, (uint8_t)R(0));
    BL(0x80819E70u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 84);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(30) + 2228);
        R(3) = R(30) + 2228;
        R(4) = 1427;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80819E98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + 88);
    R(3) = R(30) + 1412;
    BL(0x80819EA4u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 2228);
        R(3) = R(30) + 2228;
        R(4) = 1242;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80819EC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30) + 1412;
    BL(0x80819ED0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 92);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(30) + 2228);
        R(3) = R(30) + 2228;
        R(4) = 1428;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80819EFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80819F20: a tail call to holdSound__11SndObjctEmyFUlUl (no StateID or vtable here refers to it) (by use) */
static void kfcd_thunk_19f20(GM_CTX) {
    holdSound__11SndObjctEmyFUlUl_801977A0(ctx, base); return;
}

/* 0x80819F30: a tail call to startSound__11SndObjctEmyFUlUl (no StateID or vtable here refers to it) (by use) */
static void kfcd_thunk_19f30(GM_CTX) {
    startSound__11SndObjctEmyFUlUl_80197650(ctx, base); return;
}

/* 0x80819F40: (empty; no StateID or vtable here refers to it) (by use) */
static void kfcd_noop_19f40(GM_CTX) {
    return;
}

/* 0x80819F50: not read further (by use): calls getCurrentFrame__Q23m3d6banm_cFv, querySomething__Q23m3d6fanm_cFv, isAnimationDone__Q23m3d6fanm_cFv, kfcd_19ac0; fields + 96, + 1348, + 1468, + 2228 */
static void kfcd_19f50(GM_CTX) {
    I2_FN(0x80819F50u);
    NV_R(31, KFCD_RO_7C18);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80819F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1468);
    R(3) = R(30) + 1468;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80819F98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1412;
    BL(0x80819FA0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 84);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(30) + 2228);
        R(3) = R(30) + 2228;
        R(4) = 1427;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80819FC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + 88);
    R(3) = R(30) + 1412;
    BL(0x80819FD4u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 2228);
        R(3) = R(30) + 2228;
        R(4) = 1242;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80819FF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30) + 1412;
    BL(0x8081A000u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 92);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(30) + 2228);
        R(3) = R(30) + 2228;
        R(4) = 1428;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8081A02Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30) + 1412;
    BL(0x8081A034u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KFCD_SID_DEMOST2;
        ctx->ctr = R(12);
        { ctx->lr = 0x8081A058u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 700);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081A06Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x8081A07Cu, hle_fn_2_AC310);
}

/* 0x8081A0A0: probably an animation bound (bind / bindAnim); calls hle_fn_800E81A0, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf ..; fields + 258, + 288, + 840, + 1588, + 1592, + 1596, + 1600, + 1652 (by use) */
static void kfcd_setAnim_a0a0(GM_CTX) {
    I2_FN(0x8081A0A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, KFCD_PROFILE);
    NV_R(30, KFCD_RO_7C18);
    NV_R(29, R(3));
    LFS(1, R(3) + 1652);
    LFS(2, R(3) + 1700);
    R(3) = R(3) + 1704;
    BL(0x8081A0E0u, hle_fn_800E81A0);
    LFS(1, R(29) + 1776);
    R(3) = R(29) + 1924;
    LFS(2, R(29) + 1920);
    BL(0x8081A0F0u, hle_fn_800E81A0);
    R(3) = 5;
    R(5) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 140, R(3));
    R(0) = 2;
    NV_R(28, 1);
    gm_set_u32(sp + 136, R(5));
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (R(30) + 96); FU(3) = ld64(base, ea_); }
    R(3) = R(29);
    { uint32_t ea_ = sp + 136; FU(0) = ld64(base, ea_); }
    R(4) = R(29) + AC_POS_X;
    gm_set_u32(sp + 148, R(0));
    FS(1, F(0) - F(3));
    LFS(2, R(30) + 80);
    gm_set_u32(sp + 144, R(5));
    LFS(5, R(29) + 1588);
    { uint32_t ea_ = sp + 144; FU(0) = ld64(base, ea_); }
    FS(1, F(2) * F(1));
    LFS(4, R(29) + 1592);
    FS(0, F(0) - F(3));
    LFS(3, R(29) + 1596);
    FS(1, F(5) + F(1));
    STFS(R(29) + AC_POS_Z, 3);
    FS(0, F(2) * F(0));
    STFS(R(29) + AC_POS_X, 1);
    gm_set_u32(R(29) + 864, R(28));
    FS(0, F(4) + F(0));
    STFS(R(29) + AC_POS_Y, 0);
    BL(0x8081A168u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = gm_u32(R(29) + AC_PROPERTIES);
    R(5) = R(3) & 0xFFu;
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(4) = D_8042C1A0;
    R(0) = R(0) | 0x8u;
    R(4) = gm_u8(R(4) + R(5));
    R(3) = R(29) + 1344;
    gm_set_u32(R(29) + AC_PROPERTIES, R(0));
    R(0) = (int8_t)R(4);
    R(4) = R(31) + 124;
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    gm_set_u8(R(29) + AC_VISIBLE, (uint8_t)R(28));
    BL(0x8081A1A0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x8081A1B8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 24);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1412;
    BL(0x8081A1C8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 20);
    R(3) = R(29) + 1412;
    BL(0x8081A1D4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 140;
    BL(0x8081A1E0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1532;
    R(4) = R(29) + 1468;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x8081A1F8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 24);
    R(3) = R(29) + 1468;
    R(4) = R(29) + 1532;
    BL(0x8081A208u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 20);
    R(3) = R(29) + 1532;
    BL(0x8081A214u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 25;
    st16(base, (R(29) + 1600), R(0));
    LFS(1, R(30) + 20);
    R(3) = R(29) + 1704;
    R(4) = 2;
    BL(0x8081A22Cu, hle_fn_800E81C0);
    LFS(1, R(30) + 20);
    R(3) = R(29) + 1924;
    R(4) = 0;
    BL(0x8081A23Cu, hle_fn_800E81C0);
    LFS(1, R(29) + 1716);
    LFS(0, R(30) + 24);
    if (wm_fge(GM_PASS, 1, 0)) {
        NV_R(28, 0);
    }
    gm_set_u8(R(29) + 840, (uint8_t)R(28));
    R(4) = 0x80430000u;
    LFS(0, R(30) + 76);
    R(3) = R(29) + 1604;
    R(4) = gm_u32(R(4) - 25088);
    LFS(2, R(30) + 48);
    LFS(3, R(4) + 64);
    LFS(1, R(29) + 1704);
    FS(3, F(0) * F(3));
    LFS(0, R(29) + 1588);
    FS(2, F(2) + F(3));
    FU(2) = FU(2) ^ 0x8000000000000000ull;
    FS(0, F(0) + F(2));
    STFS(R(29) + AC_POS_X, 0);
    BL(0x8081A290u, fn_800E85A0);
    LFS(0, R(29) + 1592);
    R(0) = 0;
    R(3) = R(29) + 1348;
    R(5) = sp + 88;
    FS(0, F(0) + F(1));
    R(4) = 15;
    STFS(R(29) + AC_POS_Y, 0);
    st16(base, sp + 16, R(0));
    st16(base, sp + 18, R(0));
    st16(base, sp + 20, R(0));
    BL(0x8081A2BCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(1, R(30) + 24);
    R(3) = sp + 40;
    LFS(2, R(30) + 32);
    FU(3) = FU(1);
    BL(0x8081A2D0u, PSMTXTrans_801C0BD0);
    R(3) = sp + 88;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x8081A2E0u, PSMTXConcat_801C0540);
    R(3) = sp + 88;
    R(4) = sp + 24;
    BL(0x8081A2ECu, hle_fn_8016F130);
    R(0) = gm_u8(R(29) + 840);
    R(3) = -16384;
    if (CMPS(R(0), 0) == 0) {
        R(3) = 16384;
    }
    st16(base, sp + 18, R(3));
    R(3) = R(29) + 1948;
    R(4) = R(31) + 160;
    R(6) = R(29) + AC_POS_X;
    R(12) = gm_u32(R(29) + 1948);
    R(7) = sp + 16;
    R(5) = 0;
    R(8) = 0;
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081A32Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8081A350: (empty; no StateID or vtable here refers to it) (by use) */
static void kfcd_noop_1a350(GM_CTX) {
    return;
}

/* 0x8081A360: not read further (by use): calls hle_fn_800E81E0, fn_800E85A0, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, PSMTXTrans_801C0BD0, PSMTXConcat_801C0540, fn_8016F130 ..; fields + 0, + 96, + 172, + 840, + 864, + 1348, + 1468, + 1588 */
static void kfcd_1a360(GM_CTX) {
    I2_FN(0x8081A360u);
    gptr sp = gm_frame_sp;
    NV_R(31, KFCD_RO_7C18);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8081A39Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1468);
    R(3) = R(30) + 1468;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081A3B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1924;
    BL(0x8081A3B8u, hle_fn_800E81E0);
    R(0) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_33 = 0;
    int skip_34 = 0;
    int skip_35 = 0;
    int skip_36 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_33 = 1;
        }
        if (!skip_33) {
            if (CMPS(R(0), 3) == 0) {
                skip_34 = 1;
            }
            if (!skip_34) {
                if (CMPS(R(0), 4) == 0) {
                    skip_35 = 1;
                }
                if (!skip_35) {
                    skip_36 = 1;
                }
            }
        }
    }
    if (!skip_36) {
        if (!skip_35) {
            if (!skip_34) {
                if (!skip_33) {
                    R(3) = (int16_t)ld16(base, (R(30) + 1600));
                    R(0) = R(3) - 1;
                    st16(base, (R(30) + 1600), R(0));
                    R(0) = (int16_t)R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 0)) {
                        skip_36 = 1;
                    }
                    if (!skip_36) {
                        R(3) = R(30) + 1704;
                        BL(0x8081A3FCu, hle_fn_800E81E0);
                        LFS(1, R(30) + 1704);
                        R(3) = R(30) + 1604;
                        BL(0x8081A408u, fn_800E85A0);
                        LFS(0, R(30) + 1592);
                        R(5) = 0;
                        R(4) = 0x80430000u;
                        R(3) = 0x43300000u;
                        FS(0, F(0) + F(1));
                        R(0) = gm_u8(D_8042C1A0);
                        gm_set_u8(R(30) + 840, (uint8_t)R(5));
                        R(6) = 0x80430000u;
                        R(0) = (int8_t)R(0);
                        LFS(5, R(31) + 76);
                        STFS(R(30) + 176, 0);
                        R(4) = R(0) ^ 0x80000000u;
                        R(0) = gm_u8(R(30) + 1720);
                        R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
                        LFS(4, R(31) + 48);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        LFS(0, R(5) + 64);
                        LFS(1, R(31) + 104);
                        FS(0, F(5) * F(0));
                        gm_set_u32(sp + 148, R(4));
                        LFS(6, R(30) + 1712);
                        gm_set_u32(sp + 144, R(3));
                        FS(3, F(4) + F(0));
                        { uint32_t ea_ = (R(31) + 96); FU(2) = ld64(base, ea_); }
                        LFS(0, R(30) + 172);
                        FS(3, F(1) * F(3));
                        { uint32_t ea_ = sp + 144; FU(1) = ld64(base, ea_); }
                        FS(1, F(1) - F(2));
                        FS(2, F(3) / F(6));
                        FS(1, F(1) * F(2));
                        FS(0, F(0) + F(1));
                        STFS(R(30) + 172, 0);
                        if (CR_BIT(ctx, 2)) {
                            skip_36 = 1;
                        }
                        if (!skip_36) {
                            R(3) = gm_u32(R(6) - 25088);
                            R(4) = 1;
                            LFS(0, R(30) + 1588);
                            R(0) = 70;
                            LFS(1, R(3) + 64);
                            R(3) = R(30) + 1948;
                            FS(1, F(5) * F(1));
                            gm_set_u8(R(30) + 840, (uint8_t)R(4));
                            st16(base, (R(30) + 1600), R(0));
                            FS(1, F(4) + F(1));
                            FS(0, F(0) + F(1));
                            STFS(R(30) + 172, 0);
                            R(12) = gm_u32(R(30) + 1948);
                            R(12) = gm_u32(R(12) + 16);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8081A4CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(3) = gm_u32(R(30) + 864);
                            R(0) = R(3) + 1;
                            gm_set_u32(R(30) + 864, R(0));
                            skip_36 = 1;
                        }
                    }
                }
                if (!skip_36) {
                    R(3) = (int16_t)ld16(base, (R(30) + 1600));
                    R(0) = R(3) - 1;
                    st16(base, (R(30) + 1600), R(0));
                    R(0) = (int16_t)R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        skip_36 = 1;
                    }
                    if (!skip_36) {
                        R(0) = 0;
                        st16(base, sp + 24, R(0));
                        R(3) = R(30) + 1348;
                        R(5) = sp + 96;
                        st16(base, sp + 26, R(0));
                        R(4) = 15;
                        st16(base, sp + 28, R(0));
                        BL(0x8081A510u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
                        LFS(1, R(31) + 24);
                        R(3) = sp + 48;
                        LFS(2, R(31) + 32);
                        FU(3) = FU(1);
                        BL(0x8081A524u, PSMTXTrans_801C0BD0);
                        R(3) = sp + 96;
                        R(4) = sp + 48;
                        R(5) = R(3);
                        BL(0x8081A534u, PSMTXConcat_801C0540);
                        R(3) = sp + 96;
                        R(4) = sp + 32;
                        BL(0x8081A540u, hle_fn_8016F130);
                        R(0) = gm_u8(R(30) + 840);
                        R(3) = -16384;
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = 16384;
                        }
                        st16(base, sp + 26, R(3));
                        R(3) = R(30) + 1948;
                        R(6) = R(30) + 172;
                        R(12) = gm_u32(R(30) + 1948);
                        R(4) = KFCD_DATA_1668;
                        R(7) = sp + 24;
                        R(5) = 0;
                        R(12) = gm_u32(R(12) + 160);
                        R(8) = 0;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8081A584u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = gm_u32(R(30) + 864);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(30) + 864, R(0));
                        skip_36 = 1;
                    }
                }
            }
            if (!skip_36) {
                R(3) = R(30) + 1704;
                BL(0x8081A59Cu, hle_fn_800E81E0);
                LFS(1, R(30) + 1704);
                R(3) = R(30) + 1604;
                BL(0x8081A5A8u, fn_800E85A0);
                LFS(0, R(30) + 1592);
                R(0) = 0x43300000u;
                R(5) = 0x80430000u;
                FS(0, F(0) + F(1));
                LFS(2, R(31) + 76);
                R(4) = gm_u8(R(30) + 840);
                R(3) = D_8042C1A0;
                STFS(R(30) + 176, 0);
                R(3) = gm_u8(R(3) + R(4));
                R(5) = gm_u32(R(5) - 25088);
                R(3) = (int8_t)R(3);
                LFS(1, R(31) + 48);
                LFS(3, R(5) + 64);
                R(3) = R(3) ^ 0x80000000u;
                LFS(0, R(31) + 104);
                FS(2, F(2) * F(3));
                gm_set_u32(sp + 148, R(3));
                LFS(5, R(30) + 1712);
                gm_set_u32(sp + 144, R(0));
                FS(2, F(1) + F(2));
                { uint32_t ea_ = (R(31) + 96); FU(3) = ld64(base, ea_); }
                LFS(1, R(30) + 172);
                LFS(6, R(30) + 1704);
                FS(4, F(0) * F(2));
                { uint32_t ea_ = sp + 144; FU(2) = ld64(base, ea_); }
                LFS(0, R(31) + 24);
                FS(2, F(2) - F(3));
                FS(3, F(4) / F(5));
                FS(2, F(2) * F(3));
                cr_fcmp(ctx, 0, F(0), F(6));
                FS(0, F(1) + F(2));
                STFS(R(30) + 172, 0);
                if (!CR_BIT(ctx, 2)) {
                    skip_36 = 1;
                }
                if (!skip_36) {
                    R(12) = gm_u32(R(30) + 1948);
                    R(3) = R(30) + 1948;
                    R(12) = gm_u32(R(12) + 16);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8081A644u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = gm_u32(R(30) + 864);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 864, R(0));
                    skip_36 = 1;
                }
            }
        }
        if (!skip_36) {
            R(0) = gm_u8(R(30) + 1940);
            if (CMPS(R(0), 0) != 0) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = KFCD_SID_DEMOWAIT;
                ctx->ctr = R(12);
                { ctx->lr = 0x8081A67Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 700);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081A690u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x8081A6A0u, hle_fn_2_AC310);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081A6B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 2228);
    R(3) = R(30) + 2228;
    R(4) = 1430;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081A6D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    BL(0x8081A6D4u, getDispCenterY__8dGameComFv_800B30E0);
    FU(31) = FU(1);
    BL(0x8081A6DCu, fn_800B30C0);
    STFS(sp + 16, 1);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    STFS(sp + 20, 31);
    R(4) = sp + 16;
    NV_R(30, gm_u32(R(30) + 0));
    BL(0x8081A6FCu, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
    R(3) = R(31);
    R(5) = R(30);
    R(6) = sp + 8;
    R(4) = 1431;
    R(7) = 0;
    BL(0x8081A714u, fn_80199390);
}

/* 0x8081A740: not read further (by use): calls GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi, fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul, get3DCtrlFlag__11SndAudioMgrFUl, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi ..; fields + 84, + 92, + 100, + 104, + 112 */
static void kfcd_1a740(GM_CTX) {
    I2_FN(0x8081A740u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    LFS(1, R(4) + 0);
    NV_R(31, R(3));
    LFS(0, R(4) + 4);
    NV_R(28, 0);
    STFS(R(3) + 164, 1);
    STFS(R(3) + 168, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(28);
        BL(0x8081A778u, GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi_80275560);
        if (CMPS(R(3), 0) > 0) {
            R(3) = gm_u32(R(31) + 92);
            R(4) = R(31) + 100;
            R(5) = R(31) + 164;
            R(6) = 0;
            BL(0x8081A794u, fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul_8019ECE0);
            NV_R(27, R(31));
            NV_R(28, 0);
            NV_R(29, 0x80430000u);
            NV_R(30, 0x80430000u);
            for (;;) {
                R(0) = gm_u32(R(31) + 84);
                if (CMPU(R(28), R(0)) >= 0) break;
                GM_LOOP();
                R(4) = gm_u32(R(27) + 116);
                if (CMPS(R(4), 0) != 0) {
                    R(3) = gm_u32(R(29) - 23416);
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = gm_u32(R(4) + 156);
                    } else {
                        R(4) = -1;
                    }
                    BL(0x8081A7CCu, get3DCtrlFlag__11SndAudioMgrFUl_80196660);
                    NV_R(26, ~(R(3) | R(3)));
                    R(0) = R(26) & 0x1u;
                    CR0(ctx, R(0));
                    int skip_37 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(27) + 116);
                        LFS(1, R(31) + 100);
                        if (CMPS(R(3), 0) == 0) {
                            skip_37 = 1;
                        }
                        if (!skip_37) {
                            R(4) = 0;
                            BL(0x8081A7F0u, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                            skip_37 = 1;
                        }
                    }
                    if (!skip_37) {
                        R(3) = gm_u32(R(30) - 23384);
                        R(0) = gm_u32(R(3) + 20);
                        if (CMPS(R(0), 3) != 0) {
                            if (CMPS(R(0), 2) != 0) {
                                skip_37 = 1;
                            }
                            if (!skip_37) {
                                R(0) = gm_u32(R(3) + 16);
                                if (CMPS(R(0), 3) != 0) {
                                    skip_37 = 1;
                                }
                            }
                        }
                        if (!skip_37) {
                            R(3) = gm_u32(R(27) + 116);
                            LFS(1, R(31) + 100);
                            if (CMPS(R(3), 0) != 0) {
                                R(4) = 0;
                                BL(0x8081A830u, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420);
                            }
                        }
                    }
                    R(0) = R(26) & 0x8u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = gm_u32(R(27) + 116);
                        R(3) = gm_u32(R(29) - 23416);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        R(3) = gm_u32(R(3) + 256);
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = gm_u32(R(4) + 156);
                        } else {
                            R(4) = -1;
                        }
                        R(5) = sp + 8;
                        BL(0x8081A860u, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo_80275780);
                        R(4) = gm_u32(R(31) + 104);
                        if (CMPS(R(4), 0) < 0) {
                            R(3) = gm_u32(R(27) + 116);
                            R(0) = gm_u32(sp + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            R(4) = R(0) + R(4);
                            if (!CR_BIT(ctx, 2)) {
                                BL(0x8081A884u, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                            }
                        } else {
                            R(3) = gm_u32(R(27) + 116);
                            R(4) = gm_u32(sp + 20);
                            if (CMPS(R(3), 0) != 0) {
                                BL(0x8081A89Cu, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                            }
                        }
                    }
                    R(0) = R(26) & 0x2u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(27) + 116);
                        LFS(1, R(31) + 112);
                        if (CMPS(R(3), 0) != 0) {
                            BL(0x8081A8B8u, SetPan__Q44nw4r3snd6detail10BasicSoundFf_802674C0);
                        }
                    }
                }
                NV_R(27, R(27) + 8);
                NV_R(28, R(28) + 1);
            }
        } else {
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) < 0) { GM_LOOP(); continue; }
        }
        R(11) = sp + 64;
        return;
    }
}

/* 0x8081A900: probably a sound at a position (startSound / holdSound); calls holdSound__11SndObjctEmyFUlsUl (by use) */
static void kfcd_playSound_a900(GM_CTX) {
    R(5) = (int16_t)R(5);
    holdSound__11SndObjctEmyFUlsUl_80197A70(ctx, base); return;
}

/* 0x8081A910: probably a sound at a position (startSound / holdSound); calls startSound__11SndObjctEmyFUlsUl (by use) */
static void kfcd_playSound_a910(GM_CTX) {
    R(5) = (int16_t)R(5);
    startSound__11SndObjctEmyFUlsUl_801978F0(ctx, base); return;
}

/* 0x8081A920: not read further (by use): calls detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl; fields + 84 */
static void kfcd_1a920(GM_CTX) {
    I2_FN(0x8081A920u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = 0;
    NV_R(28, R(3));
    R(5) = R(28);
    R(0) = gm_u32(R(3) + 84);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    int skip_38 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_38 = 1;
    }
    int skip_39 = 0;
    if (!skip_38) {
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                R(4) = 0x80930000u;
                R(3) = R(3) + R(0);
                LFS(0, F_1_7C2C);
                STFS(R(3) + 120, 0);
                NV_R(31, R(3) + 116);
                skip_39 = 1;
                break;
            }
            if (skip_39) break;
            R(5) = R(5) + 8;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_39) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8081A9B4u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x8081A9DCu, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = R(31);
        return;
    }
    R(3) = 0;
}

/* 0x8081AA10: not read further (by use): calls detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl, GetSoundType__Q34nw4r3snd12SoundArchiveCFUl, __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle, WriteVariable__Q44nw4r3snd6detail8SeqSoundFis, DetachSound__Q34nw4r3snd14SeqSoundHandleFv; fields + 84 */
static void kfcd_1aa10(GM_CTX) {
    I2_FN(0x8081AA10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + 84);
    NV_R(28, R(4));
    NV_R(27, R(3));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(4) = 0;
    R(5) = R(27);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    int skip_40 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_40 = 1;
    }
    int skip_41 = 0;
    if (!skip_40) {
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                R(4) = 0x80930000u;
                R(3) = R(3) + R(0);
                LFS(0, F_1_7C2C);
                STFS(R(3) + 120, 0);
                NV_R(31, R(3) + 116);
                skip_41 = 1;
                break;
            }
            if (skip_41) break;
            R(5) = R(5) + 8;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_41) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x8081AAA4u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 48;
            return;
        }
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = R(30);
        BL(0x8081AACCu, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = 0x80430000u;
        R(4) = R(28);
        R(3) = gm_u32(R(3) - 23416);
        R(3) = gm_u32(R(3) + 256);
        BL(0x8081AAE0u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
        if (CMPS(R(3), 1) == 0) {
            R(4) = R(31);
            R(3) = sp + 8;
            BL(0x8081AAF4u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
            R(3) = gm_u32(sp + 8);
            if (CMPS(R(3), 0) != 0) {
                R(5) = R(29);
                R(4) = 0;
                BL(0x8081AB0Cu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
            }
            R(3) = sp + 8;
            BL(0x8081AB14u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
        }
        R(3) = R(31);
        R(11) = sp + 48;
        return;
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x8081AB40: not read further (by use): calls detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl; fields + 84 */
static void kfcd_1ab40(GM_CTX) {
    I2_FN(0x8081AB40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(3) + 84);
    NV_R(28, R(4));
    NV_R(27, R(3));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(4) = 0;
    R(5) = R(27);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    int skip_42 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_42 = 1;
    }
    int skip_43 = 0;
    if (!skip_42) {
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                R(4) = 0x80930000u;
                R(3) = R(3) + R(0);
                LFS(0, F_1_7C2C);
                STFS(R(3) + 120, 0);
                NV_R(31, R(3) + 116);
                skip_43 = 1;
                break;
            }
            if (skip_43) break;
            R(5) = R(5) + 8;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_43) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x8081ABD4u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(3) = 0x80430000u;
        R(4) = R(31);
        R(3) = gm_u32(R(3) - 23416);
        R(5) = R(29);
        BL(0x8081ABFCu, setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2_80196190);
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = R(30);
        BL(0x8081AC10u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = R(31);
        R(11) = sp + 32;
        return;
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x8081AC40: not read further (by use): calls detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl; fields + 84 */
static void kfcd_1ac40(GM_CTX) {
    I2_FN(0x8081AC40u);
    NV_R(31, R(5));
    R(5) = 0;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(6) = R(29);
    R(8) = gm_u32(R(3) + 84);
    ctx->ctr = R(8);
    cr_cmp_u(ctx, 0, R(8), 0x0u);
    int skip_44 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_44 = 1;
    }
    int skip_45 = 0;
    if (!skip_44) {
        for (;;) {
            R(7) = gm_u32(R(6) + 116);
            if (CMPS(R(7), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(7) + 156);
                } else {
                    R(0) = -1;
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                    R(4) = R(3) + R(0);
                    NV_R(28, R(4) + 116);
                    skip_45 = 1;
                    break;
                }
                if (skip_45) break;
            }
            if (skip_45) break;
            R(6) = R(6) + 8;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_45) {
        NV_R(28, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    int skip_47 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = R(29);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    R(4) = 0x80930000u;
                    R(3) = R(3) + R(0);
                    LFS(0, F_1_7C2C);
                    STFS(R(3) + 120, 0);
                    NV_R(28, R(3) + 116);
                    skip_47 = 1;
                    break;
                }
                if (skip_47) break;
                R(5) = R(5) + 8;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        if (!skip_47) {
            NV_R(28, 0);
        }
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(29);
        R(4) = R(28);
        R(5) = R(30);
        R(6) = 0;
        BL(0x8081AD34u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(28) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = R(29);
        R(4) = R(28);
        R(5) = R(30);
        R(6) = R(31);
        BL(0x8081AD5Cu, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = R(28);
        return;
    }
    R(3) = 0;
}

/* 0x8081AD90: not read further (by use): calls detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl, GetSoundType__Q34nw4r3snd12SoundArchiveCFUl, __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle, WriteVariable__Q44nw4r3snd6detail8SeqSoundFis, DetachSound__Q34nw4r3snd14SeqSoundHandleFv; fields + 84 */
static void kfcd_1ad90(GM_CTX) {
    I2_FN(0x8081AD90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(8) = gm_u32(R(3) + 84);
    NV_R(30, R(5));
    NV_R(28, R(3));
    NV_R(31, R(6));
    NV_R(29, R(4));
    R(5) = 0;
    R(6) = R(28);
    ctx->ctr = R(8);
    cr_cmp_u(ctx, 0, R(8), 0x0u);
    int skip_48 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_48 = 1;
    }
    int skip_49 = 0;
    if (!skip_48) {
        for (;;) {
            R(7) = gm_u32(R(6) + 116);
            if (CMPS(R(7), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(7) + 156);
                } else {
                    R(0) = -1;
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                    R(4) = R(3) + R(0);
                    NV_R(27, R(4) + 116);
                    skip_49 = 1;
                    break;
                }
                if (skip_49) break;
            }
            if (skip_49) break;
            R(6) = R(6) + 8;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_49) {
        NV_R(27, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    int skip_51 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    R(4) = 0x80930000u;
                    R(3) = R(3) + R(0);
                    LFS(0, F_1_7C2C);
                    STFS(R(3) + 120, 0);
                    NV_R(27, R(3) + 116);
                    skip_51 = 1;
                    break;
                }
                if (skip_51) break;
                R(5) = R(5) + 8;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        if (!skip_51) {
            NV_R(27, 0);
        }
    }
    if (CMPS(R(27), 0) != 0) {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8081AE84u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(27) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 48;
            return;
        }
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = R(31);
        BL(0x8081AEACu, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = 0x80430000u;
        R(4) = R(29);
        R(3) = gm_u32(R(3) - 23416);
        R(3) = gm_u32(R(3) + 256);
        BL(0x8081AEC0u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
        if (CMPS(R(3), 1) == 0) {
            R(4) = R(27);
            R(3) = sp + 8;
            BL(0x8081AED4u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
            R(3) = gm_u32(sp + 8);
            if (CMPS(R(3), 0) != 0) {
                R(5) = R(30);
                R(4) = 0;
                BL(0x8081AEECu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
            }
            R(3) = sp + 8;
            BL(0x8081AEF4u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
        }
        R(3) = R(27);
        R(11) = sp + 48;
        return;
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x8081AF20: not read further (by use): calls detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl; fields + 84 */
static void kfcd_1af20(GM_CTX) {
    I2_FN(0x8081AF20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(8) = gm_u32(R(3) + 84);
    NV_R(30, R(5));
    NV_R(28, R(3));
    NV_R(31, R(6));
    NV_R(29, R(4));
    R(5) = 0;
    R(6) = R(28);
    ctx->ctr = R(8);
    cr_cmp_u(ctx, 0, R(8), 0x0u);
    int skip_52 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_52 = 1;
    }
    int skip_53 = 0;
    if (!skip_52) {
        for (;;) {
            R(7) = gm_u32(R(6) + 116);
            if (CMPS(R(7), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(7) + 156);
                } else {
                    R(0) = -1;
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                    R(4) = R(3) + R(0);
                    NV_R(27, R(4) + 116);
                    skip_53 = 1;
                    break;
                }
                if (skip_53) break;
            }
            if (skip_53) break;
            R(6) = R(6) + 8;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_53) {
        NV_R(27, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    int skip_55 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    R(4) = 0x80930000u;
                    R(3) = R(3) + R(0);
                    LFS(0, F_1_7C2C);
                    STFS(R(3) + 120, 0);
                    NV_R(27, R(3) + 116);
                    skip_55 = 1;
                    break;
                }
                if (skip_55) break;
                R(5) = R(5) + 8;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        if (!skip_55) {
            NV_R(27, 0);
        }
    }
    if (CMPS(R(27), 0) != 0) {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8081B014u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(27) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(3) = 0x80430000u;
        R(4) = R(27);
        R(3) = gm_u32(R(3) - 23416);
        R(5) = R(30);
        BL(0x8081B03Cu, setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2_80196190);
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = R(31);
        BL(0x8081B050u, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = R(27);
        R(11) = sp + 32;
        return;
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x8081B080: not read further (by use): calls detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl; fields + 84 */
static void kfcd_1b080(GM_CTX) {
    I2_FN(0x8081B080u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = 0;
    NV_R(28, R(3));
    R(5) = R(28);
    R(0) = gm_u32(R(3) + 84);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    int skip_56 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_56 = 1;
    }
    int skip_57 = 0;
    if (!skip_56) {
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                R(4) = 0x80930000u;
                R(3) = R(3) + R(0);
                LFS(0, F_1_7C2C);
                STFS(R(3) + 120, 0);
                NV_R(31, R(3) + 116);
                skip_57 = 1;
                break;
            }
            if (skip_57) break;
            R(5) = R(5) + 8;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_57) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8081B114u, hle_detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x8081B13Cu, sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl_80197400);
        R(3) = R(31);
        return;
    }
    R(3) = 0;
}

/* 0x8081B170: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kfcd_sinit(GM_CTX) {
    I2_FN(0x8081B170u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, KFCD_PROFILE);
    R(5) = R(29) + 1260;
    R(11) = gm_u32(R(29) + 1260);
    R(4) = R(29) + 1272;
    R(3) = R(29) + 1284;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, KFCD_BSS_9C20);
    R(9) = gm_u32(R(5) + 8);
    NV_R(26, R(29) + 1368);
    R(8) = gm_u32(R(29) + 1272);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1284);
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
    BL(0x8081B1F0u, hle_fn_2_AB590);
    NV_R(27, R(3));
    R(4) = R(26);
    R(3) = R(28) + 12;
    BL(0x8081B200u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(11) = gm_u32(sp + 112);
    NV_R(30, KFCD_DATA_1BA4);
    R(10) = gm_u32(sp + 92);
    NV_R(31, 0x80820000u);
    R(9) = gm_u32(sp + 96);
    R(4) = R(31) - 19328;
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
    BL(0x8081B26Cu, __register_global_object_8076D820);
    R(5) = R(29) + 1296;
    R(4) = R(29) + 1308;
    R(3) = R(29) + 1320;
    R(11) = gm_u32(R(29) + 1296);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1416);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1308);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1320);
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
    BL(0x8081B2C8u, hle_fn_2_AB5A0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x8081B2D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 19328;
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
    BL(0x8081B338u, __register_global_object_8076D820);
    R(5) = R(29) + 1332;
    R(4) = R(29) + 1344;
    R(3) = R(29) + 1356;
    R(11) = gm_u32(R(29) + 1332);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1456);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1344);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1356);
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
    BL(0x8081B394u, hle_fn_2_AB5B0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x8081B3A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 19328;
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
    BL(0x8081B404u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x8081B7C0: the profile's build (KAMECK_MAGIC): new daKameckMagic_c, its constructor inlined (the vtable 0x80961CF8) */
static void km_build(GM_CTX) {
    I2_FN(0x8081B7C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 1760;
    BL(0x8081B7DCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8081B7ECu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = KM_DATA_5418;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x8081B800u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x8081B810u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1072, R(30));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(29) + 1088;
        gm_set_u32(R(29) + 1080, R(30));
        gm_set_u32(R(29) + 1084, R(30));
        BL(0x8081B830u, hle___ct__12mAllocator_cFv);
        NV_R(28, R(29) + 1160);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(28);
        gm_set_u32(R(29) + 1116, R(30));
        gm_set_u32(R(29) + 1120, R(30));
        BL(0x8081B850u, hle___ct__Q23EGG6EffectFv);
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
        BL(0x8081B880u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = KM_VTABLE;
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

/* 0x8081B8D0: daKameckMagic_c::create (vtable 0x80961CF8 + 0x8) */
static void km_create(GM_CTX) {
    I2_FN(0x8081B8D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, KM_PROFILE);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 304);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081B900u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80930000u;
    R(4) = R(30);
    LFS(0, F_1_7CA8);
    R(3) = R(30) + 328;
    STFS(R(30) + AC_SCALE_X, 0);
    R(5) = R(31) + 48;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x8081B924u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(31) + 24;
    R(6) = R(31) + 12;
    R(7) = R(31) + 36;
    BL(0x8081B93Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u32(R(30) + AC_PROPERTIES);
    R(3) = R(30) + 916;
    R(0) = R(0) | 0x80u;
    gm_set_u32(R(30) + AC_PROPERTIES, R(0));
    R(4) = KM_SID_WAIT;
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081B964u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8081B980: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064BE0, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void km_createModel_b980(GM_CTX) {
    I2_FN(0x8081B980u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, KM_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8081B9BCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 84;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 112;
    R(3) = R(3) + 4;
    BL(0x8081B9D4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 128;
    BL(0x8081B9E4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8081BA04u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x8081BA0Cu, hle_fn_80064BE0);
    R(3) = R(30) + 976;
    BL(0x8081BA14u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8081BA30: daKameckMagic_c::execute (vtable 0x80961CF8 + 0x20) */
static void km_execute(GM_CTX) {
    I2_FN(0x8081BA30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8081BA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x8081BA64u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8081BA80: daKameckMagic_c::postExecute (vtable 0x80961CF8 + 0x28) */
static void km_postExecute(GM_CTX) {
    I2_FN(0x8081BA80u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 308);
        ctx->ctr = R(12);
        { ctx->lr = 0x8081BAB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8081BAC0u, hle_afterExecute__13dStageActor_cFi);
}

/* 0x8081BAE0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void km_calcModel_bae0(GM_CTX) {
    I2_FN(0x8081BAE0u);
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
    BL(0x8081BB34u, hle_fn_80064AF0);
    LFS(1, sp + 28);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    BL(0x8081BB48u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8081BB5Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8081BB70u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8081BB84u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x8081BB90u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8081BB9Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x8081BBA8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8081BBC0: daKameckMagic_c::draw (vtable 0x80961CF8 + 0x2C) */
static void km_draw(GM_CTX) {
    I2_FN(0x8081BBC0u);
    BL(0x8081BBD0u, hle_fn_2_C1A60);
    R(3) = 1;
}

/* 0x8081BBF0: daKameckMagic_c::deleteReady (vtable 0x80961CF8 + 0x38) */
static void km_deleteReady(GM_CTX) {
    hle_fn_2_C1A90(ctx, base); return;
}

/* 0x8081BC00: daKameckMagic_c::doDelete (vtable 0x80961CF8 + 0x14) */
static void km_doDelete(GM_CTX) {
    hle_fn_2_C1AA0(ctx, base); return;
}

/* 0x8081BC10: not read further (by use): calls fn_801611C0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 172, + 176, + 260, + 840, + 1128, + 1132 */
static void km_1bc10(GM_CTX) {
    I2_FN(0x8081BC10u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    LFS(3, R(3) + 1132);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + 1128);
    LFS(0, R(3) + AC_POS_X);
    FS(1, F(3) - F(1));
    FS(2, F(2) - F(0));
    BL(0x8081BC50u, hle_fn_801611C0);
    R(0) = gm_u8(R(29) + 840);
    NV_R(30, (int16_t)R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_58 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_58 = 1;
    }
    int skip_59 = 0;
    if (!skip_58) {
        if (CMPS(R(30), 12288) > 0) {
            NV_R(30, 12288);
            skip_59 = 1;
        }
        if (!skip_59) {
            if (CMPS(R(30), -12288) >= 0) {
                skip_59 = 1;
            }
            if (!skip_59) {
                NV_R(30, -12288);
                skip_59 = 1;
            }
        }
    }
    if (!skip_59) {
        R(0) = R(30) & 0xFFFFu;
        if (CMPU(R(0), 0x4FFFu) <= 0) {
            NV_R(30, 20480);
            skip_59 = 1;
        }
        if (!skip_59) {
            R(0) = R(30) + 20479;
            R(0) = R(0) & 0xFFFFu;
            if (CMPU(R(0), 0x4FFEu) <= 0) {
                NV_R(30, -20480);
            }
        }
    }
    st16(base, sp + 10, R(30));
    R(3) = 0x80930000u;
    R(4) = sp + 10;
    LFS(31, F_1_7CB8);
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80930000u);
    LFS(0, F_0_00390625_7CAC);
    FS(1, F(0) * F(1));
    BL(0x8081BCCCu, hle_CosFIdx__Q24nw4r4mathFf);
    FS(0, F(31) * F(1));
    R(3) = sp + 8;
    STFS(R(29) + AC_SPEED_X, 0);
    st16(base, sp + 8, R(30));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 31916);
    FS(1, F(0) * F(1));
    BL(0x8081BCECu, hle_SinFIdx__Q24nw4r4mathFf);
    FS(1, F(31) * F(1));
    R(3) = 0x80930000u;
    LFS(0, F_0_7CB0);
    R(0) = R(30) - 16384;
    STFS(R(29) + AC_SPEED_Y, 1);
    STFS(R(29) + AC_SPEED_Z, 0);
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
}

/* 0x8081BD30: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180, + 232 (by use) */
static void km_effect_bd30(GM_CTX) {
    I2_FN(0x8081BD30u);
    gptr sp = gm_frame_sp;
    if (CMPU(R(4), 0x2u) <= 0) {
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
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80930000u;
            LFS(1, R(3) + 232);
            LFS(0, F_0_7CB0);
            if (wm_fge(GM_PASS, 1, 0)) {
                R(0) = 16384;
            } else {
                R(0) = -16384;
            }
            st16(base, sp + 12, R(0));
        }
        R(5) = sp + 16;
        R(3) = KM_DATA_1CA0;
        R(6) = sp + 8;
        R(4) = 0;
        R(7) = 0;
        BL(0x8081BDB8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x8081BDD0: not read further (by use): calls hle_fn_800E78E0; fields + 220, + 224, + 228, + 1456 */
static void km_1bdd0(GM_CTX) {
    I2_FN(0x8081BDD0u);
    gptr sp = gm_frame_sp;
    R(5) = KM_DATA_1C90;
    R(6) = D_80377DC8;
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(4) = R(31) + 1008;
    BL(0x8081BE00u, hle_fn_800E78E0);
    LFS(0, R(31) + AC_SCALE_Z);
    LFS(1, R(31) + AC_SCALE_Y);
    R(3) = R(31) + 1456;
    LFS(2, R(31) + AC_SCALE_X);
    R(4) = KM_DATA_1CB4;
    STFS(sp + 8, 2);
    R(6) = sp + 20;
    R(8) = sp + 8;
    R(5) = 0;
    STFS(sp + 12, 1);
    R(7) = 0;
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(31) + 1456);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081BE44u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8081BE60: not read further (by use): no calls; fields + 172, + 176, + 180 */
static void km_1be60(GM_CTX) {
    I2_FN(0x8081BE60u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = KM_DATA_1CC8;
    R(6) = sp + 8;
    R(7) = 0;
    LFS(0, R(3) + AC_POS_Z);
    R(8) = 0;
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 1456; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081BEACu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8081BEC0: not read further (by use): no calls; fields + 172, + 176, + 180 */
static void km_1bec0(GM_CTX) {
    I2_FN(0x8081BEC0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = KM_DATA_1CE0;
    R(6) = sp + 8;
    R(7) = 0;
    LFS(0, R(3) + AC_POS_Z);
    R(8) = 0;
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 1456; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081BF0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8081BF20: a tail call to fn_2_C2330 (no StateID or vtable here refers to it) (by use) */
static void km_thunk_1bf20(GM_CTX) {
    hle_fn_2_C2330(ctx, base); return;
}

/* 0x8081BF30: not read further (by use): calls GetObjectParent, Delete__7fBase_cFv; fields + 96, + 916, + 1120 */
static void km_1bf30(GM_CTX) {
    I2_FN(0x8081BF30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 320);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081BF54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8081BF5Cu, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 1120);
            if (CMPS(R(0), 0) != 0) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = KM_SID_MOVE;
                ctx->ctr = R(12);
                { ctx->lr = 0x8081BFA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 308);
                ctx->ctr = R(12);
                { ctx->lr = 0x8081BFB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                { ctx->lr = 0x8081BFCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
    }
    R(3) = R(31);
    BL(0x8081BF78u, hle_Delete__7fBase_cFv);
}

/* 0x8081BFE0: a tail call to fn_2_C2350 (no StateID or vtable here refers to it) (by use) */
static void km_thunk_1bfe0(GM_CTX) {
    hle_fn_2_C2350(ctx, base); return;
}

/* 0x8081BFF0: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80199390, fn_2_C2410; fields + 0 */
static void km_1bff0(GM_CTX) {
    I2_FN(0x8081BFF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + 0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(29) + AC_POS_X;
    BL(0x8081C024u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 1421;
    R(7) = 0;
    BL(0x8081C03Cu, fn_80199390);
    R(3) = R(29);
    BL(0x8081C044u, hle_fn_2_C2410);
}

/* 0x8081C060: not read further (by use): calls UpdateObjectPosBasedOnSpeedValues_real, Actor_GetVec3WithValuesAdded, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80199390, Delete__7fBase_cFv; fields + 0, + 96, + 1152 */
static void km_1c060(GM_CTX) {
    I2_FN(0x8081C060u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x8081C080u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = gm_u32(R(29) + 1152);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(29) + 1152, R(0));
        R(3) = R(29);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 320);
        ctx->ctr = R(12);
        { ctx->lr = 0x8081C0A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 316);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081C0BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(29);
    R(3) = sp + 16;
    BL(0x8081C0C8u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x8081C0E0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 1421;
    R(7) = 0;
    BL(0x8081C0F8u, fn_80199390);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 340);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081C10Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 356);
        ctx->ctr = R(12);
        { ctx->lr = 0x8081C128u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(29);
        BL(0x8081C130u, hle_Delete__7fBase_cFv);
    }
}

/* 0x8081C150: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void km_playSound_c150(GM_CTX) {
    I2_FN(0x8081C150u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x8081C178u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1310;
    R(6) = 0;
    BL(0x8081C18Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x8081C1A0: a tail call to fn_2_C2490 (no StateID or vtable here refers to it) (by use) */
static void km_thunk_1c1a0(GM_CTX) {
    hle_fn_2_C2490(ctx, base); return;
}

/* 0x8081C1B0: daKameckMagic_c::dtor (vtable 0x80961CF8 + 0x48) */
static void km_dtor(GM_CTX) {
    I2_FN(0x8081C1B0u);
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
            BL(0x8081C1F8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8081C20Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x488u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x8081C228u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8081C23Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1076;
        R(4) = -1;
        BL(0x8081C248u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 1008;
        R(4) = -1;
        BL(0x8081C254u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 976;
        R(4) = -1;
        BL(0x8081C260u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x8081C26Cu, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8081C27Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8081C2A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void km_sinit(GM_CTX) {
    I2_FN(0x8081C2A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, KM_PROFILE);
    R(5) = R(29) + 592;
    R(11) = gm_u32(R(29) + 592);
    R(4) = R(29) + 604;
    R(3) = R(29) + 616;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, KM_BSS_9CE0);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 664);
    R(8) = gm_u32(R(29) + 604);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 616);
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
    BL(0x8081C320u, hle_fn_2_AEDA0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x8081C330u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, KM_DATA_1EE8);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80820000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 15136;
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
    BL(0x8081C39Cu, __register_global_object_8076D820);
    R(5) = R(29) + 628;
    R(4) = R(29) + 640;
    R(3) = R(29) + 652;
    R(11) = gm_u32(R(29) + 628);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 696);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 640);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 652);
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
    BL(0x8081C3F8u, hle_fn_2_AED90);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x8081C408u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 15136;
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
    BL(0x8081C468u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x8081C540: not read further (by use): no calls */
static void km_1c540(GM_CTX) {
    R(3) = KM_BSS_AA6C;
}

/* 0x8081C550: not read further (by use): no calls */
static void km_1c550(GM_CTX) {
    R(3) = KM_BSS_AA2C;
}

/* 0x8081C840: the profile's build (AC_KANBAN_ARROW): new daKanbanArrow_c, its constructor inlined (the vtable 0x80961F90) */
static void ka_build(GM_CTX) {
    I2_FN(0x8081C840u);
    R(3) = 1136;
    BL(0x8081C85Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8081C86Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = KA_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8081C880u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x8081C890u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1072);
        R(3) = R(30);
        BL(0x8081C89Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = KA_DATA_1528;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x8081C8D0: daKanbanArrow_c::create (vtable 0x80961F90 + 0x8) */
static void ka_create(GM_CTX) {
    I2_FN(0x8081C8D0u);
    gptr sp = gm_frame_sp;
    R(5) = KA_RO_7CC0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(4), 28) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(5) + 4);
        STFS(R(3) + 180, 0);
    } else {
        LFS(0, R(5) + 8);
        STFS(R(3) + 180, 0);
    }
    R(4) = R(4) & 0x7u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(4));
    { uint32_t ea_ = (R(5) + 16); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(0, R(5) + 12);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    STFS(R(3) + 220, 0);
    FS(1, F(1) - F(2));
    STFS(R(3) + 224, 0);
    STFS(R(3) + 1128, 1);
    STFS(R(3) + 228, 0);
    R(3) = R(31);
    BL(0x8081C944u, hle_fn_2_AF330);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = KA_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8081C960u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8081C980: daKanbanArrow_c::execute (vtable 0x80961F90 + 0x20) */
static void ka_execute(GM_CTX) {
    I2_FN(0x8081C980u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8081C9A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x8081C9B4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8081C9D0: daKanbanArrow_c::draw (vtable 0x80961F90 + 0x2C) */
static void ka_draw(GM_CTX) {
    I2_FN(0x8081C9D0u);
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
    BL(0x8081CA24u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8081CA38u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8081CA4Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8081CA60u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8081CA74u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x8081CA80u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8081CA8Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x8081CA98u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081CAACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x8081CAD0: daKanbanArrow_c::doDelete (vtable 0x80961F90 + 0x14) */
static void ka_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8081CAE0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1128 (by use) */
static void ka_createModel_cae0(GM_CTX) {
    I2_FN(0x8081CAE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8081CB18u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80960000u);
    R(5) = KA_DATA_1F5C;
    R(4) = R(31) + 8056;
    R(3) = R(3) + 4;
    BL(0x8081CB38u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(31) + 8056;
    BL(0x8081CB48u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8081CB6Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x8081CB74u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(31) + 8056;
    BL(0x8081CB80u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1072;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    R(7) = 0;
    BL(0x8081CBA4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1072;
    R(4) = R(29) + 1008;
    R(5) = sp + 20;
    R(6) = 1;
    BL(0x8081CBBCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80930000u;
    R(3) = R(29) + 1008;
    LFS(1, F_1_7CCC);
    R(4) = R(29) + 1072;
    BL(0x8081CBD0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(29) + 1128);
    R(3) = R(29) + 1072;
    BL(0x8081CBDCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(29) + 976;
    BL(0x8081CBE4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8081CC00: daKanbanArrow_c::initializeState_Wait (its StateID's, sinit) */
static void ka_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x8081CC10: daKanbanArrow_c::finalizeState_Wait (its StateID's, sinit) */
static void ka_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8081CC20: daKanbanArrow_c::executeState_Wait (its StateID's, sinit) */
static void ka_executeState_Wait(GM_CTX) {
    return;
}

/* 0x8081CC30: daKanbanArrow_c::dtor (vtable 0x80961F90 + 0x48) */
static void ka_dtor(GM_CTX) {
    I2_FN(0x8081CC30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8081CC64u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x8081CC70u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x8081CC7Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8081CC88u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8081CC98u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8081CCC0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ka_sinit(GM_CTX) {
    I2_FN(0x8081CCC0u);
    gptr sp = gm_frame_sp;
    R(7) = KA_PROFILE;
    R(3) = R(7) + 312;
    R(6) = R(7) + 324;
    R(5) = R(7) + 336;
    R(4) = R(7) + 348;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 312));
    R(10) = gm_u32(R(7) + 324);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 25232;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 336);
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
    BL(0x8081CD44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 25232;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, KA_DATA_20CC);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_8081CDD0;
    R(9) = gm_u32(sp + 24);
    R(5) = KA_BSS_9D60;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 25232, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8081CDB0u, __register_global_object_8076D820);
}

/* 0x8081CF50: the profile's build (KATAMUKIYUKA): new daKatamukiyuka_c, its constructor inlined (the vtable 0x80962168) */
static void kat_build(GM_CTX) {
    I2_FN(0x8081CF50u);
    R(3) = 1176;
    BL(0x8081CF68u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8081CF78u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = KAT_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8081CF8Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x8081CF9Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1076;
        BL(0x8081CFA4u, hle___ct__18StandOnTopColliderFv);
    }
    R(3) = R(31);
}

/* 0x8081CFC0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void kat_createModel_cfc0(GM_CTX) {
    I2_FN(0x8081CFC0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(4));
    R(4) = -1;
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(R(5) + 31816);
    BL(0x8081CFF8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = KAT_DATA_2134;
    R(4) = KAT_DATA_2150;
    R(3) = R(3) + 4;
    BL(0x8081D018u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = R(30) + 1004;
    R(4) = KAT_RO_7CD8;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8081D034u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8081D054u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x8081D05Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x8081D064u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8081D080: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void kat_1d080(GM_CTX) {
    I2_FN(0x8081D080u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 419;
        BL(0x8081D0B8u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 924);
        if (CMPU(R(31), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x8081D0E0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void kat_1d0e0(GM_CTX) {
    I2_FN(0x8081D0E0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 420;
        BL(0x8081D118u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 994);
        if (CMPU(R(31), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x8081D140: not read further (by use): calls kat_1d080, kat_1d0e0 */
static void kat_1d140(GM_CTX) {
    I2_FN(0x8081D140u);
    NV_R(31, R(3));
    BL(0x8081D158u, hle_fn_2_AF8D0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x8081D16Cu, hle_fn_2_AF930);
    }
}

/* 0x8081D180: not read further (by use): no calls */
static void kat_1d180(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 1072, R(0));
}

/* 0x8081D190: not read further (by use): no calls; fields + 260 */
static void kat_1d190(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(4) + 260));
    R(0) = R(4) + 16384;
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
}

/* 0x8081D1A0: not read further (by use): calls search__7fBase_cFUi, kat_1d190; fields + 1072 */
static void kat_1d1a0(GM_CTX) {
    I2_FN(0x8081D1A0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1072);
    BL(0x8081D1C0u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x8081D1D8u, hle_fn_2_AF9E0);
    }
    R(3) = R(31);
}

/* 0x8081D200: not read further (by use): calls kat_1d140, kat_1d180, kat_1d190; fields + 916 */
static void kat_1d200(GM_CTX) {
    I2_FN(0x8081D200u);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x8081D220u, hle_fn_2_AF990);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x8081D238u, hle_fn_2_AF9D0);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x8081D244u, hle_fn_2_AF9E0);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KAT_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8081D260u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x8081D280: daKatamukiyuka_c::create (vtable 0x80962168 + 0x8) */
static void kat_create(GM_CTX) {
    I2_FN(0x8081D280u);
    gptr sp = gm_frame_sp;
    NV_R(31, KAT_RO_7CD8);
    LFS(2, R(31) + 16);
    LFS(1, R(31) + 20);
    NV_R(28, R(3));
    LFS(0, R(31) + 24);
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    STFS(R(3) + AC_SCALE_X, 2);
    NV_R(29, rotl32(R(30), 24) & 0x1u);
    STFS(R(3) + AC_SCALE_Y, 2);
    R(4) = R(29);
    STFS(R(3) + AC_SCALE_Z, 2);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 0);
    STFS(R(3) + 796, 0);
    BL(0x8081D2E0u, hle_fn_2_AF810);
    R(0) = 0;
    gm_set_u32(R(28) + 1072, R(0));
    R(3) = R(28);
    R(4) = R(30) & 0xFFu;
    gm_set_u8(R(28) + 1172, (uint8_t)R(30));
    BL(0x8081D2F8u, hle_fn_2_AFA50);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KAT_SID_SEARCH;
        ctx->ctr = R(12);
        { ctx->lr = 0x8081D31Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + 8;
    LFS(4, R(3) + R(0));
    R(3) = 0x80430000u;
    LFS(1, R(31) + 20);
    R(4) = R(28);
    R(0) = gm_u8(D_80429D28);
    FU(5) = FU(4) ^ 0x8000000000000000ull;
    FU(2) = FU(1);
    gm_set_u8(R(28) + 1150, (uint8_t)R(0));
    LFS(3, R(31) + 28);
    R(3) = R(28) + 1076;
    R(5) = (int16_t)ld16(base, (R(28) + AC_ANGLE_Z));
    R(6) = 1;
    R(7) = 0;
    BL(0x8081D35Cu, hle_init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d);
    R(0) = 4;
    gm_set_u32(R(28) + 1136, R(0));
    R(3) = R(28) + 1076;
    BL(0x8081D36Cu, hle_addToList__13BasicColliderFv);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8081D390: daKatamukiyuka_c::execute (vtable 0x80962168 + 0x20) */
static void kat_execute(GM_CTX) {
    I2_FN(0x8081D390u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1072);
    if (CMPS(R(0), 0) != 0) {
        BL(0x8081D3B4u, hle_fn_2_AF9F0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            R(4) = 1;
            BL(0x8081D3C8u, hle_Delete__13dStageActor_cFUc);
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081D3E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 1076;
    st16(base, (R(31) + 1140), R(0));
    R(12) = gm_u32(R(31) + 1076);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081D400u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8081D420: daKatamukiyuka_c::draw (vtable 0x80962168 + 0x2C) */
static void kat_draw(GM_CTX) {
    I2_FN(0x8081D420u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x8081D448u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8081D45Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x8081D468u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8081D474u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081D488u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8081D4A0: daKatamukiyuka_c::doDelete (vtable 0x80962168 + 0x14) */
static void kat_doDelete(GM_CTX) {
    I2_FN(0x8081D4A0u);
    R(3) = R(3) + 1076;
    BL(0x8081D4B4u, hle_fn_800DAED0);
    R(3) = 1;
}

/* 0x8081D4D0: daKatamukiyuka_c::initializeState_Search (its StateID's, sinit) */
static void kat_initializeState_Search(GM_CTX) {
    return;
}

/* 0x8081D4E0: daKatamukiyuka_c::finalizeState_Search (its StateID's, sinit) */
static void kat_finalizeState_Search(GM_CTX) {
    return;
}

/* 0x8081D4F0: daKatamukiyuka_c::executeState_Search (its StateID's, sinit) */
static void kat_executeState_Search(GM_CTX) {
    R(4) = gm_u8(R(3) + 1172);
    hle_fn_2_AFA50(ctx, base); return;
}

/* 0x8081D500: daKatamukiyuka_c::initializeState_Move (its StateID's, sinit) */
static void kat_initializeState_Move(GM_CTX) {
    return;
}

/* 0x8081D510: daKatamukiyuka_c::finalizeState_Move (its StateID's, sinit) */
static void kat_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x8081D520: daKatamukiyuka_c::executeState_Move (its StateID's, sinit) */
static void kat_executeState_Move(GM_CTX) {
    return;
}

/* 0x8081D530: daKatamukiyuka_c::dtor (vtable 0x80962168 + 0x48) */
static void kat_dtor(GM_CTX) {
    I2_FN(0x8081D530u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x434u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8081D564u, hle___dt__13BasicColliderFv);
        }
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x8081D570u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x8081D57Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8081D588u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8081D598u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8081D5C0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kat_sinit(GM_CTX) {
    I2_FN(0x8081D5C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, KAT_PROFILE);
    R(3) = R(29) + 328;
    NV_R(27, gm_u32(R(29) + 328));
    R(6) = R(29) + 340;
    R(5) = R(29) + 352;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, KAT_BSS_9DA0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 400;
    R(10) = gm_u32(R(29) + 340);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 352);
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
    BL(0x8081D644u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, KAT_DATA_22D4);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80820000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 10368;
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
    BL(0x8081D6ACu, __register_global_object_8076D820);
    R(3) = R(29) + 364;
    R(6) = R(29) + 376;
    R(5) = R(29) + 388;
    NV_R(27, gm_u32(R(29) + 364));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 436;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 376);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 388);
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
    BL(0x8081D70Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 10368;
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
    BL(0x8081D768u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x8081D900: the profile's build (KAWANAGARE): new daKawanagare_c, its constructor inlined (the vtable 0x80962314) */
static void kaw_build(GM_CTX) {
    I2_FN(0x8081D900u);
    R(3) = 920;
    BL(0x8081D918u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8081D928u, hle___ct__13dStageActor_cFv);
        R(3) = KAW_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x8081D950: daKawanagare_c::create (vtable 0x80962314 + 0x8) */
static void kaw_create(GM_CTX) {
    I2_FN(0x8081D950u);
    BL(0x8081D960u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x8081D980: daKawanagare_c::execute (vtable 0x80962314 + 0x20) */
static void kaw_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x8081D990: daKawanagare_c::draw (vtable 0x80962314 + 0x2C) */
static void kaw_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8081D9A0: daKawanagare_c::deleteReady (vtable 0x80962314 + 0x38) */
static void kaw_deleteReady(GM_CTX) {
    return;
}

/* 0x8081D9B0: daKawanagare_c::doDelete (vtable 0x80962314 + 0x14) */
static void kaw_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8081D9C0: daKawanagare_c::dtor (vtable 0x80962314 + 0x48) */
static void kaw_dtor(GM_CTX) {
    I2_FN(0x8081D9C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8081D9ECu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8081D9FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8081DA20: the profile's build (KAZAN_MGR): new daKazanMgr_c, its constructor inlined (the vtable 0x809623F8) */
static void kam_build(GM_CTX) {
    I2_FN(0x8081DA20u);
    R(3) = 1008;
    BL(0x8081DA38u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8081DA48u, __ct__13dActorState_cFv_80066FC0);
        R(3) = KAM_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x8081DA70: daKazanMgr_c::create (vtable 0x809623F8 + 0x8) */
static void kam_create(GM_CTX) {
    I2_FN(0x8081DA70u);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 992, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = 0;
        gm_set_u32(R(3) + 1000, R(0));
        R(4) = 0x809A0000u;
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(4) - 25040;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8081DAACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25280);
    R(0) = gm_u32(R(4) + 28);
    if (CMPS(R(0), 0) != 0) {
        BL(0x8081DAC8u, hle_Delete__7fBase_cFv);
        R(3) = 0;
        return;
    }
    gm_set_u32(R(4) + 28, R(3));
    R(0) = 1;
    gm_set_u32(R(3) + 1000, R(0));
    R(4) = KAM_SID_USUALWAIT;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081DAF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8081DB10: daKazanMgr_c::execute (vtable 0x809623F8 + 0x20) */
static void kam_execute(GM_CTX) {
    I2_FN(0x8081DB10u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081DB2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8081DB40: daKazanMgr_c::draw (vtable 0x809623F8 + 0x2C) */
static void kam_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8081DB50: daKazanMgr_c::deleteReady (vtable 0x809623F8 + 0x38) */
static void kam_deleteReady(GM_CTX) {
    return;
}

/* 0x8081DB60: daKazanMgr_c::doDelete (vtable 0x809623F8 + 0x14) */
static void kam_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8081DB70: not read further (by use): calls kam_1dd40, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc */
static void kam_1db70(GM_CTX) {
    I2_FN(0x8081DB70u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(7) = KAM_RO_7CF8;
    LFS(0, R(4) + 0);
    R(0) = gm_u32(R(4) + 8);
    R(8) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(4) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(0) = R(7) + 0;
    LFS(1, R(8) + 64);
    R(6) = R(0) + R(4);
    R(5) = gm_u32(R(6) + 4);
    R(4) = sp + 16;
    FS(0, F(0) * F(1));
    LFS(2, R(8) + 56);
    R(6) = gm_u32(R(6) + 0);
    R(0) = rotl32(R(5), 4) & 0xFFFFFFF0u;
    LFS(1, R(7) + 608);
    FS(0, F(2) + F(0));
    gm_set_u32(sp + 8, R(6));
    NV_R(31, R(0) | R(6));
    STFS(sp + 16, 0);
    LFS(0, R(7) + 612);
    LFS(2, R(8) + 60);
    gm_set_u32(sp + 12, R(5));
    FS(1, F(1) + F(2));
    STFS(sp + 24, 0);
    STFS(sp + 20, 1);
    BL(0x8081DBF0u, hle_fn_2_B0590);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31);
        R(5) = sp + 16;
        R(3) = 346;
        R(6) = 0;
        R(7) = 0;
        BL(0x8081DC10u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    } else {
        R(3) = 0;
    }
}

/* 0x8081DC30: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, getPlayer__9daPyMng_cFi; fields + 992 */
static void kam_1dc30(GM_CTX) {
    I2_FN(0x8081DC30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(6) = R(3);
    R(4) = gm_u32(R(4) - 24120);
    R(3) = gm_u32(CD_P);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(6) + 992);
    R(5) = sp + 40;
    R(4) = R(0) & 0xFFu;
    BL(0x8081DC84u, hle_getRectByID__9dCourse_cFUcP5mRect);
    LFS(3, sp + 44);
    NV_R(31, 0);
    LFS(2, sp + 40);
    LFS(1, sp + 52);
    LFS(0, sp + 48);
    FS(1, F(3) - F(1));
    STFS(sp + 16, 2);
    FS(0, F(2) + F(0));
    STFS(sp + 20, 3);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    for (;;) {
        R(3) = R(31);
        BL(0x8081DCB8u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            LFS(3, R(3) + 172);
            LFS(0, sp + 16);
            LFS(1, R(3) + 180);
            LFS(2, R(3) + 176);
            cr_fcmp(ctx, 0, F(3), F(0));
            STFS(sp + 24, 3);
            STFS(sp + 28, 2);
            STFS(sp + 32, 1);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, sp + 8);
                cr_fcmp(ctx, 0, F(3), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, sp + 20);
                    if (wm_fle(GM_PASS, 2, 0)) {
                        LFS(0, sp + 12);
                        cr_fcmp(ctx, 0, F(2), F(0));
                        if (CR_BIT(ctx, 1)) {
                            R(3) = 1;
                            return;
                        }
                    }
                }
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x8081DD40: not read further (by use): calls fn_8008E410, search__7fBase_cF6ActorsP7fBase_c; fields + 841 */
static void kam_1dd40(GM_CTX) {
    I2_FN(0x8081DD40u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(6) = 0x80430000u;
    R(7) = R(3);
    NV_R(31, R(4));
    R(5) = gm_u32(R(5) - 24120);
    R(3) = gm_u32(CD_P);
    R(0) = gm_u8(R(5) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(7) + 841);
    R(5) = sp + 8;
    BL(0x8081DD94u, hle_fn_8008E410);
    R(3) = 0x80930000u;
    LFS(1, sp + 8);
    LFS(2, F_16_7F58);
    LFS(3, R(31) + 0);
    FS(0, F(2) + F(1));
    cr_fcmp(ctx, 0, F(3), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, sp + 16);
        FS(0, F(1) + F(0));
        FS(0, F(0) - F(2));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 151;
            R(4) = 0;
            BL(0x8081DDD8u, hle_search__7fBase_cF6ActorsP7fBase_c);
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0x80930000u;
                LFS(1, R(3) + 172);
                LFS(0, F_32);
                LFS(2, R(31) + 0);
                FS(0, F(1) - F(0));
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 1)) {
                    R(3) = 0;
                    return;
                }
            }
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8081DE20: daKazanMgr_c::initializeState_Ready (its StateID's, sinit) */
static void kam_initializeState_Ready(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(ACTORMNG_P);
    gm_set_u32(R(3) + 48, R(0));
    R(3) = gm_u32(ACTORMNG_P);
    R(3) = gm_u32(R(3) + 28);
    if (CMPS(R(3), 0) == 0) return;
    R(0) = gm_u32(R(3) + 1000);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 1;
    gm_set_u32(R(3) + 1000, R(0));
}

/* 0x8081DE60: daKazanMgr_c::finalizeState_Ready (its StateID's, sinit) */
static void kam_finalizeState_Ready(GM_CTX) {
    return;
}

/* 0x8081DE70: daKazanMgr_c::executeState_Ready (its StateID's, sinit) */
static void kam_executeState_Ready(GM_CTX) {
    I2_FN(0x8081DE70u);
    NV_R(31, R(3));
    BL(0x8081DE88u, hle_fn_2_B0480);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(3) = gm_u32(R(3) + 28);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 1000);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(3) + 1000, R(0));
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = KAM_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8081DED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081DEE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8081DF00: daKazanMgr_c::initializeState_Wait (its StateID's, sinit) */
static void kam_initializeState_Wait(GM_CTX) {
    I2_FN(0x8081DF00u);
    NV_R(31, R(3));
    R(3) = 4;
    BL(0x8081DF1Cu, rndInt__8dGameComFUl_800B2EE0);
    R(4) = rotl32(R(3), 5) & 0xFFFFFFE0u;
    R(3) = R(31) + 916;
    R(0) = R(4) + 420;
    gm_set_u32(R(31) + 976, R(0));
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081DF3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KAM_SID_MAKE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081DF54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 10;
        gm_set_u32(R(31) + 976, R(0));
    }
}

/* 0x8081DF80: daKazanMgr_c::finalizeState_Wait (its StateID's, sinit) */
static void kam_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8081DF90: daKazanMgr_c::executeState_Wait (its StateID's, sinit) */
static void kam_executeState_Wait(GM_CTX) {
    I2_FN(0x8081DF90u);
    NV_R(31, R(3));
    BL(0x8081DFA8u, hle_fn_2_B0480);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KAM_SID_READY;
        ctx->ctr = R(12);
        { ctx->lr = 0x8081DFCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8081DFE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(31) + 976);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 976, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KAM_SID_VOLCANO;
        ctx->ctr = R(12);
        { ctx->lr = 0x8081E010u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8081E024u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8081E040: daKazanMgr_c::initializeState_Volcano (its StateID's, sinit) */
static void kam_initializeState_Volcano(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 1;
    R(3) = gm_u32(R(3) - 25280);
    gm_set_u32(R(3) + 48, R(0));
}

/* 0x8081E060: daKazanMgr_c::finalizeState_Volcano (its StateID's, sinit) */
static void kam_finalizeState_Volcano(GM_CTX) {
    return;
}

/* 0x8081E070: daKazanMgr_c::executeState_Volcano (its StateID's, sinit) */
static void kam_executeState_Volcano(GM_CTX) {
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25280);
    R(0) = gm_u32(R(4) + 48);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = KAM_SID_VOLCANOED;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8081E09C: (empty; no StateID or vtable here refers to it) (by use) */
static void kam_noop_1e09c(GM_CTX) {
    return;
}

/* 0x8081E0A0: daKazanMgr_c::initializeState_VolcanoEd (its StateID's, sinit) */
static void kam_initializeState_VolcanoEd(GM_CTX) {
    R(0) = 120;
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x8081E0B0: daKazanMgr_c::finalizeState_VolcanoEd (its StateID's, sinit) */
static void kam_finalizeState_VolcanoEd(GM_CTX) {
    return;
}

/* 0x8081E0C0: daKazanMgr_c::executeState_VolcanoEd (its StateID's, sinit) */
static void kam_executeState_VolcanoEd(GM_CTX) {
    R(4) = gm_u32(R(3) + 976);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 976, R(0));
    if ((CR_BIT(ctx, 1))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = KAM_SID_MAKE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8081E0E8: (empty; no StateID or vtable here refers to it) (by use) */
static void kam_noop_1e0e8(GM_CTX) {
    return;
}

/* 0x8081E0F0: daKazanMgr_c::initializeState_Make (its StateID's, sinit) */
static void kam_initializeState_Make(GM_CTX) {
    I2_FN(0x8081E0F0u);
    NV_R(31, R(3));
    R(3) = 3;
    BL(0x8081E10Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = 0;
    gm_set_u32(R(31) + 984, R(0));
    R(4) = ((int32_t)R(3) * 120);
    R(5) = KAM_RO_7D28;
    gm_set_u32(R(31) + 980, R(3));
    R(0) = ((int32_t)R(0) * 12);
    R(3) = R(5) + R(4);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 4);
    gm_set_u32(R(31) + 988, R(0));
}

/* 0x8081E150: daKazanMgr_c::finalizeState_Make (its StateID's, sinit) */
static void kam_finalizeState_Make(GM_CTX) {
    return;
}

/* 0x8081E160: daKazanMgr_c::executeState_Make (its StateID's, sinit) */
static void kam_executeState_Make(GM_CTX) {
    I2_FN(0x8081E160u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 988);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 988, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(4) = gm_u32(R(3) + 980);
        R(0) = gm_u32(R(3) + 984);
        NV_R(31, KAM_RO_7D28);
        R(5) = ((int32_t)R(4) * 120);
        R(4) = ((int32_t)R(0) * 12);
        R(0) = R(31) + R(5);
        R(4) = R(4) + R(0);
        BL(0x8081E1ACu, hle_fn_2_B03C0);
        R(3) = gm_u32(R(30) + 984);
        R(0) = R(3) + 1;
        gm_set_u32(R(30) + 984, R(0));
        if (CMPS(R(0), 10) >= 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = KAM_SID_WAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8081E1DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(3) = gm_u32(R(30) + 980);
            R(0) = ((int32_t)R(0) * 12);
            R(3) = ((int32_t)R(3) * 120);
            R(3) = R(31) + R(3);
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(3) + 4);
            gm_set_u32(R(30) + 988, R(0));
        }
    }
}

/* 0x8081E220: daKazanMgr_c::initializeState_UsualWait (its StateID's, sinit) */
static void kam_initializeState_UsualWait(GM_CTX) {
    R(0) = 30;
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x8081E230: daKazanMgr_c::finalizeState_UsualWait (its StateID's, sinit) */
static void kam_finalizeState_UsualWait(GM_CTX) {
    return;
}

/* 0x8081E240: daKazanMgr_c::executeState_UsualWait (its StateID's, sinit) */
static void kam_executeState_UsualWait(GM_CTX) {
    I2_FN(0x8081E240u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1000);
    if (CMPS(R(0), 0) == 0) {
        BL(0x8081E264u, hle_fn_2_B0A70);
    }
    R(3) = gm_u32(R(31) + 976);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 976, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KAM_SID_USUALMAKE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8081E290u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8081E2B0: daKazanMgr_c::initializeState_UsualMake (its StateID's, sinit) */
static void kam_initializeState_UsualMake(GM_CTX) {
    I2_FN(0x8081E2B0u);
    NV_R(30, R(3));
    R(3) = 1;
    BL(0x8081E2D0u, rndInt__8dGameComFUl_800B2EE0);
    gm_set_u32(R(30) + 980, R(3));
    NV_R(31, 0);
    R(3) = 16;
    gm_set_u32(R(30) + 984, R(31));
    BL(0x8081E2E4u, rndInt__8dGameComFUl_800B2EE0);
    gm_set_u32(R(30) + 996, R(3));
    gm_set_u32(R(30) + 988, R(31));
}

/* 0x8081E310: daKazanMgr_c::finalizeState_UsualMake (its StateID's, sinit) */
static void kam_finalizeState_UsualMake(GM_CTX) {
    return;
}

/* 0x8081E320: daKazanMgr_c::executeState_UsualMake (its StateID's, sinit) */
static void kam_executeState_UsualMake(GM_CTX) {
    I2_FN(0x8081E320u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1000);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = KAM_SID_USUALWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8081E35Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(4) = gm_u32(R(3) + 988);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 988, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(4) = gm_u32(R(3) + 996);
        R(0) = gm_u32(R(3) + 984);
        NV_R(31, KAM_RO_7E90);
        R(5) = gm_u32(R(3) + 980);
        R(4) = R(4) + R(0);
        R(0) = rotl32(R(4), 28) & 0xF0000000u;
        R(4) = rotl32(R(4), 1) & 0x1u;
        R(0) = R(0) - R(4);
        R(0) = rotl32(R(0), 4) & 0xFFFFFFFFu;
        R(0) = R(0) + R(4);
        R(5) = ((int32_t)R(5) * 192);
        R(4) = ((int32_t)R(0) * 12);
        R(0) = R(31) + R(5);
        R(4) = R(4) + R(0);
        BL(0x8081E3B0u, hle_fn_2_B03C0);
        R(3) = gm_u32(R(30) + 984);
        R(3) = R(3) + 1;
        gm_set_u32(R(30) + 984, R(3));
        if (CMPS(R(3), 16) >= 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = KAM_SID_USUALWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8081E3E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = gm_u32(R(30) + 996);
            R(4) = gm_u32(R(30) + 980);
            R(3) = R(0) + R(3);
            R(0) = rotl32(R(3), 28) & 0xF0000000u;
            R(3) = rotl32(R(3), 1) & 0x1u;
            R(0) = R(0) - R(3);
            R(0) = rotl32(R(0), 4) & 0xFFFFFFFFu;
            R(0) = R(0) + R(3);
            R(4) = ((int32_t)R(4) * 192);
            R(0) = ((int32_t)R(0) * 12);
            R(3) = R(31) + R(4);
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(3) + 4);
            gm_set_u32(R(30) + 988, R(0));
        }
    }
}

/* 0x8081E440: daKazanMgr_c::dtor (vtable 0x809623F8 + 0x48) */
static void kam_dtor(GM_CTX) {
    I2_FN(0x8081E440u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8081E46Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8081E47Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8081E4A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kam_sinit(GM_CTX) {
    I2_FN(0x8081E4A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, KAM_PROFILE);
    R(3) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 240));
    R(6) = R(29) + 252;
    R(5) = R(29) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, KAM_BSS_9E20);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 492;
    R(10) = gm_u32(R(29) + 252);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 264);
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
    BL(0x8081E524u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, KAM_DATA_26B0);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x80820000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) - 5616;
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
    BL(0x8081E58Cu, __register_global_object_8076D820);
    R(3) = R(29) + 276;
    R(6) = R(29) + 288;
    R(5) = R(29) + 300;
    NV_R(27, gm_u32(R(29) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 520;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 288);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 300);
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
    BL(0x8081E5ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 5616;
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
    BL(0x8081E648u, __register_global_object_8076D820);
    R(3) = R(29) + 312;
    R(6) = R(29) + 324;
    R(5) = R(29) + 336;
    NV_R(27, gm_u32(R(29) + 312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 548;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 324);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 336);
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
    BL(0x8081E6A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 5616;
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
    BL(0x8081E704u, __register_global_object_8076D820);
    R(3) = R(29) + 348;
    R(6) = R(29) + 360;
    R(5) = R(29) + 372;
    NV_R(27, gm_u32(R(29) + 348));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 584;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 360);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 372);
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
    BL(0x8081E764u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 5616;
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
    BL(0x8081E7C0u, __register_global_object_8076D820);
    R(3) = R(29) + 384;
    R(6) = R(29) + 396;
    R(5) = R(29) + 408;
    NV_R(27, gm_u32(R(29) + 384));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 616;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 396);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 408);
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
    BL(0x8081E820u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 5616;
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
    BL(0x8081E87Cu, __register_global_object_8076D820);
    R(3) = R(29) + 420;
    R(6) = R(29) + 432;
    R(5) = R(29) + 444;
    NV_R(27, gm_u32(R(29) + 420));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 648;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 432);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 444);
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
    BL(0x8081E8DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 5616;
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
    BL(0x8081E938u, __register_global_object_8076D820);
    R(3) = R(29) + 456;
    R(6) = R(29) + 468;
    R(5) = R(29) + 480;
    NV_R(27, gm_u32(R(29) + 456));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 680;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 468);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 480);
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
    BL(0x8081E998u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 5616;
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
    BL(0x8081E9F4u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x8081EB90: the profile's build (KAZAN_ROCK): new daKazanRock_c, its constructor inlined (the vtable 0x80962778) */
static void kr_build(GM_CTX) {
    I2_FN(0x8081EB90u);
    R(3) = 1152;
    BL(0x8081EBACu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8081EBBCu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = KR_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8081EBD0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x8081EBE0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1072, R(3));
        R(3) = R(30) + 1084;
        gm_set_u32(R(30) + 1076, R(31));
        gm_set_u32(R(30) + 1080, R(31));
        BL(0x8081EBFCu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1072, R(3));
        gm_set_u32(R(30) + 1112, R(31));
    }
    R(3) = R(30);
}

/* 0x8081EC30: daKazanRock_c::create (vtable 0x80962778 + 0x8) */
static void kr_create(GM_CTX) {
    I2_FN(0x8081EC30u);
    gptr sp = gm_frame_sp;
    NV_R(31, KR_RO_7F68);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0x1u;
    gm_set_u32(R(3) + 1124, R(0));
    BL(0x8081EC60u, hle_fn_2_B1610);
    LFS(0, R(31) + 96);
    R(0) = gm_u32(R(30) + 1124);
    R(4) = KR_DATA_271C;
    STFS(R(30) + AC_SCALE_X, 0);
    R(3) = R(30) + 1004;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8081EC8Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1072;
    R(4) = R(30) + 1008;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x8081ECA8u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(30) + 1008);
    R(3) = R(30) + 1008;
    R(4) = R(30) + 1072;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081ECC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1072;
    R(4) = 0;
    BL(0x8081ECD0u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 48;
    BL(0x8081ECE0u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x8081ECE8u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + 1124);
    R(3) = 0;
    gm_set_u32(R(30) + 1132, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(30) + 1128, R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 100);
        R(4) = R(30);
        LFS(0, R(31) + 104);
        R(3) = R(30) + 492;
        STFS(R(30) + 364, 1);
        R(5) = R(31) + 16;
        R(6) = 0;
        R(7) = 0;
        STFS(R(30) + 368, 1);
        STFS(R(30) + 792, 0);
        STFS(R(30) + 796, 0);
        BL(0x8081ED30u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KR_SID_FALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x8081ED4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 108);
        R(4) = R(30);
        LFS(0, R(31) + 112);
        R(3) = R(30) + 492;
        STFS(R(30) + 364, 1);
        R(5) = R(31) + 32;
        R(6) = 0;
        R(7) = 0;
        STFS(R(30) + 368, 1);
        STFS(R(30) + 792, 0);
        STFS(R(30) + 796, 0);
        BL(0x8081ED80u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = KR_SID_BIGFALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x8081ED9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8081EDC0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1124 (by use) */
static void kr_createModel_edc0(GM_CTX) {
    I2_FN(0x8081EDC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, KR_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8081EE00u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 64;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 88;
    R(3) = R(3) + 4;
    BL(0x8081EE18u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(29) + 1124);
    R(4) = R(30) + 40;
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8081EE34u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x8081EE58u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x8081EE60u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(29) + 1124);
    R(4) = R(30) + 52;
    R(3) = R(29) + 1004;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8081EE78u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1072;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 976;
    R(7) = 0;
    R(8) = 1;
    BL(0x8081EE9Cu, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(3) = R(29) + 976;
    BL(0x8081EEA4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8081EEC0: daKazanRock_c::execute (vtable 0x80962778 + 0x20) */
static void kr_execute(GM_CTX) {
    I2_FN(0x8081EEC0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8081EEECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1072);
    R(3) = R(30) + 1072;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081EF00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8081EF08u, hle_fn_2_B1850);
    R(0) = gm_u32(R(30) + 1132);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x8081EF1Cu, hle_fn_2_B1C20);
    }
    R(0) = gm_u32(R(30) + 1128);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x8081EF30u, hle_fn_2_B1990);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(30) + 1128, R(3));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(30) + AC_POS_Y);
            R(5) = 0x80430000u;
            LFS(0, R(30) + 796);
            R(3) = sp + 8;
            LFS(3, R(30) + AC_POS_Z);
            R(4) = sp + 16;
            LFS(2, R(30) + AC_POS_X);
            FS(0, F(1) - F(0));
            STFS(sp + 16, 2);
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            STFS(sp + 20, 0);
            STFS(sp + 24, 3);
            BL(0x8081EF70u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 716;
            R(6) = 0;
            BL(0x8081EF84u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
    }
    R(3) = R(30);
    BL(0x8081EF8Cu, hle_fn_2_B19C0);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x8081EFB0: daKazanRock_c::draw (vtable 0x80962778 + 0x2C) */
static void kr_draw(GM_CTX) {
    I2_FN(0x8081EFB0u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081EFCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8081EFE0: daKazanRock_c::deleteReady (vtable 0x80962778 + 0x38) */
static void kr_deleteReady(GM_CTX) {
    return;
}

/* 0x8081EFF0: daKazanRock_c::doDelete (vtable 0x80962778 + 0x14) */
static void kr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8081F000: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void kr_calcModel_f000(GM_CTX) {
    I2_FN(0x8081F000u);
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
    BL(0x8081F054u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8081F068u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8081F07Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8081F090u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8081F0A4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x8081F0B0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8081F0BCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x8081F0C8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x8081F0D0u, hle_fn_2_B1940);
}

/* 0x8081F0F0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void kr_1f0f0(GM_CTX) {
    I2_FN(0x8081F0F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x8081F114u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1136;
    BL(0x8081F120u, hle_fn_8016F130);
}

/* 0x8081F140: not read further (by use): no calls; fields + 176, + 796 */
static void kr_1f140(GM_CTX) {
    R(4) = 0x80430000u;
    LFS(1, R(3) + 796);
    R(4) = gm_u32(R(4) - 25088);
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(4) + 60);
    FS(1, F(1) + F(2));
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x8081F170: not read further (by use): calls checkZoneBoundaries__13dStageActor_cFUi; fields + 176 */
static void kr_1f170(GM_CTX) {
    R(4) = 0x80430000u;
    LFS(0, R(3) + AC_POS_Y);
    R(4) = gm_u32(R(4) - 25088);
    LFS(1, R(4) + 68);
    LFS(2, R(4) + 60);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    if ((!CR_BIT(ctx, 0))) return;
    R(4) = 0;
    hle_checkZoneBoundaries__13dStageActor_cFUi(ctx, base); return;
}

/* 0x8081F198: (empty; no StateID or vtable here refers to it) (by use) */
static void kr_noop_1f198(GM_CTX) {
    return;
}

/* 0x8081F1A0: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, kr_1f270, kr_1f320, Delete__7fBase_cFv; fields + 11, + 1124 */
static void kr_1f1a0(GM_CTX) {
    I2_FN(0x8081F1A0u);
    gptr sp = gm_frame_sp;
    R(8) = 0x809A0000u;
    NV_R(29, R(3));
    R(0) = gm_u8(KR_BSS_A068);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(6) = 0x809A0000u;
        R(7) = 714;
        R(4) = R(6) - 24480;
        R(5) = 715;
        R(0) = 1;
        gm_set_u32(KR_BSS_A060, R(7));
        gm_set_u32(R(4) + 4, R(5));
        gm_set_u8(R(8) - 24472, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(3) + 11);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 1124);
        R(5) = 0x80430000u;
        R(3) = sp + 8;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = KR_BSS_A060;
        NV_R(31, gm_u32(R(4) + R(0)));
        R(4) = R(29) + AC_POS_X;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        BL(0x8081F220u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x8081F234u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = R(29);
        BL(0x8081F23Cu, hle_fn_2_B1AC0);
        R(3) = R(29);
        BL(0x8081F244u, hle_fn_2_B1B70);
        R(3) = R(29);
        BL(0x8081F24Cu, hle_Delete__7fBase_cFv);
    }
}

/* 0x8081F270: not read further (by use): calls fn_80092830; fields + 172, + 176, + 180, + 1124 */
static void kr_1f270(GM_CTX) {
    I2_FN(0x8081F270u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(0, F_0_7FDC);
    R(0) = gm_u32(R(3) + 1124);
    STFS(sp + 20, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80930000u;
        R(5) = 4;
        LFS(0, F_M8);
        STFS(sp + 24, 0);
    } else {
        R(5) = 5;
        R(4) = KR_RO_7FC0;
        LFS(0, R(4) + 4);
        STFS(sp + 24, 0);
    }
    LFS(1, R(3) + 180);
    R(7) = 0x80430000u;
    LFS(0, sp + 28);
    R(4) = sp + 8;
    LFS(3, R(3) + 176);
    R(6) = -1;
    FS(4, F(1) + F(0));
    LFS(1, R(3) + 172);
    LFS(2, sp + 24);
    LFS(0, sp + 20);
    FS(2, F(3) + F(2));
    STFS(sp + 16, 4);
    FS(0, F(1) + F(0));
    R(3) = gm_u32(EFFACTORMNG_P);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    BL(0x8081F308u, fn_80092830);
}

/* 0x8081F320: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 180, + 1124, + 1136, + 1140 (by use) */
static void kr_effect_f320(GM_CTX) {
    I2_FN(0x8081F320u);
    gptr sp = gm_frame_sp;
    R(8) = 0x80960000u;
    R(4) = KR_RO_7F68;
    LFS(1, R(4) + 112);
    R(10) = R(4) + 120;
    LFS(0, R(3) + AC_POS_Z);
    R(9) = R(4) + 128;
    LFS(3, R(3) + 1140);
    R(5) = sp + 32;
    LFS(2, R(3) + 1136);
    FS(0, F(1) + F(0));
    STFS(sp + 32, 2);
    R(7) = sp + 20;
    R(4) = 0;
    R(6) = 0;
    STFS(sp + 36, 3);
    STFS(sp + 40, 0);
    R(0) = gm_u32(R(3) + 1124);
    R(3) = R(8) + 10060;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(10) + R(0));
    LFS(1, R(9) + R(0));
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
    BL(0x8081F3A0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = sp + 32;
    R(3) = KR_DATA_2760;
    R(7) = sp + 8;
    R(4) = 0;
    R(6) = 0;
    BL(0x8081F3BCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8081F3D0: not read further (by use): calls fn_80094600, fn_80094630; fields + 180, + 1124, + 1136, + 1140 */
static void kr_1f3d0(GM_CTX) {
    I2_FN(0x8081F3D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(1, F_32_7FD8);
    LFS(0, R(3) + AC_POS_Z);
    LFS(3, R(3) + 1140);
    LFS(2, R(3) + 1136);
    FS(0, F(1) + F(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 3);
    STFS(sp + 16, 0);
    R(0) = gm_u32(R(3) + 1124);
    if (CMPS(R(0), 0) == 0) {
        R(3) = sp + 8;
        BL(0x8081F414u, fn_80094600);
    } else {
        R(3) = sp + 8;
        BL(0x8081F420u, fn_80094630);
    }
}

/* 0x8081F430: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, KazanRock_Explode; fields + 4 (by use) */
static void kr_playSound_f430(GM_CTX) {
    I2_FN(0x8081F430u);
    gptr sp = gm_frame_sp;
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(30) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            if (CMPU(R(0), 0x3u) != 0) {
                R(0) = gm_u8(R(4) + 45);
                if (CMPU(R(0), 0x1u) == 0) {
                    R(4) = 0x80430000u;
                    R(3) = sp + 16;
                    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(4) = R(30) + 172;
                    BL(0x8081F4DCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(31);
                    R(5) = sp + 16;
                    R(4) = 614;
                    R(6) = 0;
                    BL(0x8081F4F0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                } else {
                    if (CMPU(R(0), 0x2u) == 0) {
                        R(4) = 0x80430000u;
                        R(3) = sp + 8;
                        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                        R(4) = R(30) + 172;
                        BL(0x8081F510u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(31);
                        R(5) = sp + 8;
                        R(4) = 617;
                        R(6) = 0;
                        BL(0x8081F524u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    }
                }
            }
            return;
        }
    }
    R(0) = gm_u8(R(3) + 161);
    R(0) = R(0) | 0x2u;
    gm_set_u8(R(3) + 161, (uint8_t)R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 980);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081F480u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x8081F490u, hle_KazanRock_Explode);
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(4) = R(31);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x8081F4B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8081F540: not read further (by use): calls getRide__5dRc_cCFv */
static void kr_1f540(GM_CTX) {
    I2_FN(0x8081F540u);
    R(3) = R(3) + 732;
    BL(0x8081F554u, hle_getRide__5dRc_cCFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = gm_u32(R(3) + 4);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = ld16(base, (R(3) + 8));
    if (CMPS(R(0), 571) != 0) {
        if (CMPS(R(0), 492) == 0) {
            R(0) = 1;
            gm_set_u8(R(3) + 1156, (uint8_t)R(0));
            return;
        }
        return;
    }
    R(0) = 1;
    gm_set_u8(R(3) + 4955, (uint8_t)R(0));
}

/* 0x8081F5B0: daKazanRock_c::initializeState_Fall (its StateID's, sinit) */
static void kr_initializeState_Fall(GM_CTX) {
    GM_FN(0x8081F5B0u); GM_NV_KEEP;
    NV_R(31, KR_BSS_9FE0);
    R(0) = gm_u8(R(31) + 137);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(10) = R(31) + 144;
        R(12) = 512;
        R(9) = 64;
        R(7) = -64;
        R(6) = 768;
        R(11) = 170;
        R(8) = -170;
        R(5) = 255;
        R(4) = -255;
        R(0) = 1;
        st16(base, (R(31) + 144), R(12));
        st16(base, (R(10) + 2), R(11));
        st16(base, (R(10) + 4), R(9));
        st16(base, (R(10) + 6), R(12));
        st16(base, (R(10) + 8), R(8));
        st16(base, (R(10) + 10), R(7));
        st16(base, (R(10) + 12), R(6));
        st16(base, (R(10) + 14), R(5));
        st16(base, (R(10) + 16), R(9));
        st16(base, (R(10) + 18), R(6));
        st16(base, (R(10) + 20), R(4));
        st16(base, (R(10) + 22), R(7));
        gm_set_u8(R(31) + 137, (uint8_t)R(0));
    }
    R(6) = gm_u32(R(31) + 168);
    R(4) = 0x80930000u;
    LFS(0, F_0_7FDC);
    R(5) = ((int32_t)R(6) * 6);
    R(4) = R(31) + 144;
    R(8) = gm_u32(R(3) + 4);
    R(0) = R(6) + 1;
    R(7) = KR_RO_7F68;
    STFS(R(3) + 232, 0);
    R(6) = (int16_t)ld16(base, (R(4) + R(5)));
    R(9) = R(4) + R(5);
    R(4) = rotl32(R(8), 30) & 0xCu;
    R(5) = (int16_t)ld16(base, (R(9) + 2));
    LFS(1, R(7) + R(4));
    R(0) = R(0) & 0x3u;
    R(4) = (int16_t)ld16(base, (R(9) + 4));
    STFS(R(3) + 236, 1);
    STFS(R(3) + 240, 0);
    st16(base, (R(3) + 1116), R(6));
    st16(base, (R(3) + 1118), R(5));
    st16(base, (R(3) + 1120), R(4));
    gm_set_u32(R(31) + 168, R(0));
}

/* 0x8081F690: daKazanRock_c::finalizeState_Fall (its StateID's, sinit) */
static void kr_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x8081F6A0: daKazanRock_c::executeState_Fall (its StateID's, sinit) */
static void kr_executeState_Fall(GM_CTX) {
    I2_FN(0x8081F6A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, KR_RO_7F68);
    BL(0x8081F6C4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(5) = ld16(base, (R(31) + 1116));
    R(3) = R(31) + 492;
    R(0) = ld16(base, (R(31) + 1120));
    R(4) = ld16(base, (R(31) + 1118));
    R(7) = (int16_t)R(5);
    R(8) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    R(0) = (int16_t)R(0);
    R(5) = (int16_t)R(4);
    R(6) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(7) = R(8) + R(7);
    R(5) = R(6) + R(5);
    st16(base, (R(31) + AC_ANGLE_X), R(7));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(5));
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    BL(0x8081F708u, checkFootEnm__5dBc_cFv_80072BC0);
    R(3) = R(31) + 492;
    BL(0x8081F710u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) & 0x400000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1132);
            if (CMPS(R(0), 0) == 0) {
                LFS(0, R(30) + 116);
                R(4) = sp + 8;
                STFS(sp + 8, 0);
                LFS(0, R(30) + 136);
                LFS(2, R(31) + AC_POS_Y);
                LFS(1, R(31) + AC_POS_X);
                FS(2, F(2) - F(0));
                R(3) = gm_u8(R(31) + 911);
                BL(0x8081F768u, checkWater__5dBc_cFffUcPf_80075270);
                if (CMPS(R(3), 3) == 0) {
                    LFS(1, R(31) + AC_POS_X);
                    R(3) = R(31);
                    LFS(2, sp + 8);
                    R(4) = sp + 12;
                    LFS(0, R(30) + 140);
                    STFS(sp + 12, 1);
                    LFS(1, R(30) + 144);
                    STFS(sp + 16, 2);
                    STFS(sp + 20, 0);
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 204);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8081F7A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 1;
                    gm_set_u32(R(31) + 1132, R(0));
                }
            }
            return;
        }
    }
    R(3) = R(31);
    BL(0x8081F72Cu, hle_KazanRock_Explode);
    R(3) = R(31);
    BL(0x8081F734u, hle_fn_2_B1D90);
}

/* 0x8081F7D0: daKazanRock_c::initializeState_BigFall (its StateID's, sinit) */
static void kr_initializeState_BigFall(GM_CTX) {
    GM_FN(0x8081F7D0u); GM_NV_KEEP;
    NV_R(31, KR_BSS_9FE0);
    R(0) = gm_u8(R(31) + 172);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(10) = R(31) + 176;
        R(12) = 512;
        R(9) = 64;
        R(7) = -64;
        R(6) = 640;
        R(11) = 170;
        R(8) = -170;
        R(5) = 204;
        R(4) = -204;
        R(0) = 1;
        st16(base, (R(31) + 176), R(12));
        st16(base, (R(10) + 2), R(11));
        st16(base, (R(10) + 4), R(9));
        st16(base, (R(10) + 6), R(12));
        st16(base, (R(10) + 8), R(8));
        st16(base, (R(10) + 10), R(7));
        st16(base, (R(10) + 12), R(6));
        st16(base, (R(10) + 14), R(5));
        st16(base, (R(10) + 16), R(9));
        st16(base, (R(10) + 18), R(6));
        st16(base, (R(10) + 20), R(4));
        st16(base, (R(10) + 22), R(7));
        gm_set_u8(R(31) + 172, (uint8_t)R(0));
    }
    R(6) = gm_u32(R(31) + 200);
    R(4) = 0x80930000u;
    LFS(0, F_0_7FDC);
    R(5) = ((int32_t)R(6) * 6);
    R(4) = R(31) + 176;
    R(8) = gm_u32(R(3) + 4);
    R(0) = R(6) + 1;
    R(7) = KR_RO_7F68;
    STFS(R(3) + 232, 0);
    R(6) = (int16_t)ld16(base, (R(4) + R(5)));
    R(9) = R(4) + R(5);
    R(4) = rotl32(R(8), 30) & 0xCu;
    R(5) = (int16_t)ld16(base, (R(9) + 2));
    LFS(1, R(7) + R(4));
    R(0) = R(0) & 0x3u;
    R(4) = (int16_t)ld16(base, (R(9) + 4));
    STFS(R(3) + 236, 1);
    STFS(R(3) + 240, 0);
    st16(base, (R(3) + 1116), R(6));
    st16(base, (R(3) + 1118), R(5));
    st16(base, (R(3) + 1120), R(4));
    gm_set_u32(R(31) + 200, R(0));
}

/* 0x8081F8B0: daKazanRock_c::finalizeState_BigFall (its StateID's, sinit) */
static void kr_finalizeState_BigFall(GM_CTX) {
    return;
}

/* 0x8081F8C0: daKazanRock_c::executeState_BigFall (its StateID's, sinit) */
static void kr_executeState_BigFall(GM_CTX) {
    I2_FN(0x8081F8C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, KR_RO_7F68);
    BL(0x8081F8E4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(5) = ld16(base, (R(31) + 1116));
    R(3) = R(31) + 492;
    R(0) = ld16(base, (R(31) + 1120));
    R(4) = ld16(base, (R(31) + 1118));
    R(7) = (int16_t)R(5);
    R(8) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    R(0) = (int16_t)R(0);
    R(5) = (int16_t)R(4);
    R(6) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(7) = R(8) + R(7);
    R(5) = R(6) + R(5);
    st16(base, (R(31) + AC_ANGLE_X), R(7));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(5));
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    BL(0x8081F928u, checkFootEnm__5dBc_cFv_80072BC0);
    R(3) = R(31) + 492;
    BL(0x8081F930u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) & 0x400000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1132);
            if (CMPS(R(0), 0) == 0) {
                LFS(0, R(30) + 116);
                R(4) = sp + 8;
                STFS(sp + 8, 0);
                LFS(0, R(30) + 104);
                LFS(2, R(31) + AC_POS_Y);
                LFS(1, R(31) + AC_POS_X);
                FS(2, F(2) - F(0));
                R(3) = gm_u8(R(31) + 911);
                BL(0x8081F9A4u, checkWater__5dBc_cFffUcPf_80075270);
                if (CMPS(R(3), 3) == 0) {
                    LFS(1, R(31) + AC_POS_X);
                    R(3) = R(31);
                    LFS(2, sp + 8);
                    R(4) = sp + 12;
                    LFS(0, R(30) + 140);
                    STFS(sp + 12, 1);
                    LFS(1, R(30) + 96);
                    STFS(sp + 16, 2);
                    STFS(sp + 20, 0);
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 204);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8081F9E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 1;
                    gm_set_u32(R(31) + 1132, R(0));
                }
            }
            return;
        }
    }
    R(0) = gm_u32(R(31) + 628);
    R(3) = 1;
    R(0) = R(0) & 0x400000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
    }
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(31);
    BL(0x8081F968u, hle_KazanRock_Explode);
    R(3) = R(31);
    BL(0x8081F970u, hle_fn_2_B1D90);
}

/* 0x8081FA00: daKazanRock_c::dtor (vtable 0x80962778 + 0x48) */
static void kr_dtor(GM_CTX) {
    I2_FN(0x8081FA00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1072;
        BL(0x8081FA30u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x8081FA3Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x8081FA48u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8081FA54u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8081FA64u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8081FA80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void kr_sinit(GM_CTX) {
    I2_FN(0x8081FA80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, KR_PROFILE);
    R(3) = R(29) + 368;
    NV_R(27, gm_u32(R(29) + 368));
    R(6) = R(29) + 380;
    R(5) = R(29) + 392;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, KR_BSS_9FE0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 440;
    R(10) = gm_u32(R(29) + 380);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 392);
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
    BL(0x8081FB04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, KR_DATA_28DC);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80820000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 960;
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
    BL(0x8081FB6Cu, __register_global_object_8076D820);
    R(3) = R(29) + 404;
    R(6) = R(29) + 416;
    R(5) = R(29) + 428;
    NV_R(27, gm_u32(R(29) + 404));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 468;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 416);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 428);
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
    BL(0x8081FBCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 960;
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
    BL(0x8081FC28u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o7_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj07) */
GM_HLE_VOID(fn_2_A14A0, A(0), JCFJCD_SIZE) { jcfjcd_build(GM_PASS); }
GM_HLE_VOID(fn_2_A14D0, A(0), JCFJCD_SIZE) { jcfjcd_ctor(GM_PASS); }
GM_HLE_INT (fn_2_A1510, A(0), JCFJCD_SIZE) { jcfjcd_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_A1570, A(0), JCFJCD_SIZE) { jcfjcd_noop_ed20(GM_PASS); }
GM_HLE_INT (fn_2_A1580, A(0), JCFJCD_SIZE) { jcfjcd_ed30(GM_PASS); }
GM_HLE_INT (fn_2_A1720, A(0), JCFJCD_SIZE) { jcfjcd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_A1730, A(0), JCFJCD_SIZE) { jcfjcd_effect_eee0(GM_PASS); }
GM_HLE_VOID(fn_2_A17B0, A(0), JCFJCD_SIZE) { jcfjcd_setAnim_ef60(GM_PASS); }
GM_HLE_VOID(fn_2_A18F0, A(0), JCFJCD_SIZE) { jcfjcd_thunk_f0a0(GM_PASS); }
GM_HLE_VOID(fn_2_A1900, A(0), JCFJCD_SIZE) { jcfjcd_f0b0(GM_PASS); }
GM_HLE_VOID(fn_2_A1C00, A(0), JCFJCD_SIZE) { jcfjcd_f3b0(GM_PASS); }
GM_HLE_INT (fn_2_A1C10, A(0), JCFJCD_SIZE) { jcfjcd_f3c0(GM_PASS); }
GM_HLE_VOID(fn_2_A1C20, A(0), JCFJCD_SIZE) { jcfjcd_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_A1DA0, A(0), JCFJCD_SIZE) { jcfjcd_f550(GM_PASS); }
GM_HLE_INT (fn_2_A1E80, A(0), JCFJCD_SIZE) { jcfjcd_f630(GM_PASS); }
GM_HLE_VOID(fn_2_A2170, A(0), JCFP_SIZE) { jcfp_build(GM_PASS); }
GM_HLE_INT (fn_2_A21A0, A(0), JCFP_SIZE) { jcfp_f950(GM_PASS); }
GM_HLE_VOID(fn_2_A21E0, A(0), JCFP_SIZE) { jcfp_playSound_f990(GM_PASS); }
GM_HLE_VOID(fn_2_A2290, A(0), JCFP_SIZE) { jcfp_fa40(GM_PASS); }
GM_HLE_VOID(fn_2_A23D0, A(0), JCFP_SIZE) { jcfp_fb80(GM_PASS); }
GM_HLE_VOID(fn_2_A2A30, A(0), JCFP_SIZE) { jcfp_101e0(GM_PASS); }
GM_HLE_VOID(fn_2_A2B80, A(0), JCFP_SIZE) { jcfp_10330(GM_PASS); }
GM_HLE_VOID(__ct__20daJrClownForPlayer_cFv, A(0), JCFP_SIZE) { jcfp___ct__20daJrClownForPlayer_cFv(GM_PASS); }
GM_HLE_INT (fn_2_A2D60, A(0), JCFP_SIZE) { jcfp_mvt02B0_dtor(GM_PASS); }
GM_HLE_INT (__dt__20daJrClownForPlayer_cFv, A(0), JCFP_SIZE) { jcfp___dt__20daJrClownForPlayer_cFv(GM_PASS); }
GM_HLE_VOID(fn_2_A2E20, A(0), JCFP_SIZE) { jcfp_createModel_5d0(GM_PASS); }
GM_HLE_INT (fn_2_A2FE0, A(0), JCFP_SIZE) { jcfp_10790(GM_PASS); }
GM_HLE_VOID(fn_2_A3220, A(0), JCFP_SIZE) { jcfp_109d0(GM_PASS); }
GM_HLE_VOID(fn_2_A32C0, A(0), JCFP_SIZE) { jcfp_playSound_a70(GM_PASS); }
GM_HLE_VOID(fn_2_A33E0, A(0), JCFP_SIZE) { jcfp_thunk_10b90(GM_PASS); }
GM_HLE_INT (PClownCarDraw, A(0), JCFP_SIZE) { jcfp_10ba0(GM_PASS); }
GM_HLE_INT (fn_2_A3420, A(0), JCFP_SIZE) { jcfp_10bd0(GM_PASS); }
GM_HLE_VOID(fn_2_A3450, A(0), JCFP_SIZE) { jcfp_10c00(GM_PASS); }
GM_HLE_VOID(fn_2_A34F0, A(0), JCFP_SIZE) { jcfp_10ca0(GM_PASS); }
GM_HLE_VOID(fn_2_A3510, A(0), JCFP_SIZE) { jcfp_10cc0(GM_PASS); }
GM_HLE_VOID(fn_2_A35C0, A(0), JCFP_SIZE) { jcfp_10d70(GM_PASS); }
GM_HLE_VOID(fn_2_A35E0, A(0), JCFP_SIZE) { jcfp_setAnim_d90(GM_PASS); }
GM_HLE_VOID(fn_2_A3840, A(0), JCFP_SIZE) { jcfp_10ff0(GM_PASS); }
GM_HLE_VOID(fn_2_A3930, A(0), JCFP_SIZE) { jcfp_110e0(GM_PASS); }
GM_HLE_VOID(fn_2_A3AC0, A(0), JCFP_SIZE) { jcfp_11270(GM_PASS); }
GM_HLE_VOID(fn_2_A3BB0, A(0), JCFP_SIZE) { jcfp_11360(GM_PASS); }
GM_HLE_INT (fn_2_A3C40, A(0), JCFP_SIZE) { jcfp_113f0(GM_PASS); }
GM_HLE_INT (fn_2_A3CB0, A(0), JCFP_SIZE) { jcfp_11460(GM_PASS); }
GM_HLE_VOID(fn_2_A3CE0, A(0), JCFP_SIZE) { jcfp_11490(GM_PASS); }
GM_HLE_VOID(fn_2_A3E20, A(0), JCFP_SIZE) { jcfp_115d0(GM_PASS); }
GM_HLE_VOID(fn_2_A3F10, A(0), JCFP_SIZE) { jcfp_116c0(GM_PASS); }
GM_HLE_INT (fn_2_A3FF0, A(0), JCFP_SIZE) { jcfp_117a0(GM_PASS); }
GM_HLE_INT (fn_2_A41A0, A(0), JCFP_SIZE) { jcfp_11950(GM_PASS); }
GM_HLE_VOID(fn_2_A42F0, A(0), JCFP_SIZE) { jcfp_11aa0(GM_PASS); }
GM_HLE_VOID(fn_2_A4380, A(0), JCFP_SIZE) { jcfp_11b30(GM_PASS); }
GM_HLE_VOID(fn_2_A4460, A(0), JCFP_SIZE) { jcfp_11c10(GM_PASS); }
GM_HLE_VOID(fn_2_A44A0, A(0), JCFP_SIZE) { jcfp_thunk_11c50(GM_PASS); }
GM_HLE_VOID(fn_2_A44B0, A(0), JCFP_SIZE) { jcfp_11c60(GM_PASS); }
GM_HLE_VOID(fn_2_A4650, A(0), JCFP_SIZE) { jcfp_11e00(GM_PASS); }
GM_HLE_VOID(fn_2_A4670, A(0), JCFP_SIZE) { jcfp_11e20(GM_PASS); }
GM_HLE_VOID(fn_2_A4680, A(0), JCFP_SIZE) { jcfp_11e30(GM_PASS); }
GM_HLE_VOID(fn_2_A46C0, A(0), JCFP_SIZE) { jcfp_noop_11e70(GM_PASS); }
GM_HLE_VOID(PClownCarMove, A(0), JCFP_SIZE) { jcfp_11e80(GM_PASS); }
GM_HLE_VOID(fn_2_A4B00, A(0), JCFP_SIZE) { jcfp_initializeState_Drone(GM_PASS); }
GM_HLE_VOID(fn_2_A4B70, A(0), JCFP_SIZE) { jcfp_finalizeState_Drone(GM_PASS); }
GM_HLE_VOID(fn_2_A4B80, A(0), JCFP_SIZE) { jcfp_executeState_Drone(GM_PASS); }
GM_HLE_VOID(fn_2_A4D80, A(0), JCFP_SIZE) { jcfp_playSound_2530(GM_PASS); }
GM_HLE_VOID(fn_2_A4E30, A(0), JCFP_SIZE) { jcfp_125e0(GM_PASS); }
GM_HLE_VOID(fn_2_A4E40, A(0), JCFP_SIZE) { jcfp_125f0(GM_PASS); }
GM_HLE_VOID(fn_2_A5220, A(0), JCFP_SIZE) { jcfp_initializeState_EndDemo(GM_PASS); }
GM_HLE_VOID(fn_2_A52B0, A(0), JCFP_SIZE) { jcfp_finalizeState_EndDemo(GM_PASS); }
GM_HLE_VOID(fn_2_A52C0, A(0), JCFP_SIZE) { jcfp_executeState_EndDemo(GM_PASS); }
GM_HLE_VOID(fn_2_A5690, A(0), JCFP_SIZE) { jcfp_mvt02B0_C(GM_PASS); }
GM_HLE_VOID(fn_2_A56F0, A(0), JCFP_SIZE) { jcfp_playSound_2ea0(GM_PASS); }
GM_HLE_VOID(fn_2_A5740, A(0), JCFP_SIZE) { jcfp_12ef0(GM_PASS); }
GM_HLE_VOID(fn_2_A5750, A(0), JCFP_SIZE) { jcfp_12f00(GM_PASS); }
GM_HLE_INT (fn_2_A5760, A(0), JCFP_SIZE) { jcfp_12f10(GM_PASS); }
GM_HLE_VOID(fn_2_A5770, A(0), JCFP_SIZE) { jcfp_noop_12f20(GM_PASS); }
GM_HLE_VOID(fn_2_A5780, A(0), JCFP_SIZE) { jcfp_noop_12f30(GM_PASS); }
GM_HLE_INT (fn_2_A5790, A(0), JCFP_SIZE) { jcfp_12f40(GM_PASS); }
GM_HLE_VOID(fn_2_A57A0, A(0), JCFP_SIZE) { jcfp_sinit(GM_PASS); }
GM_HLE_INT (fn_2_A5CB0, A(0), JCFP_SIZE) { jcfp_13460(GM_PASS); }
GM_HLE_INT (fn_2_A5CC0, A(0), JCFP_SIZE) { jcfp_13470(GM_PASS); }
GM_HLE_INT (fn_2_A5CD0, A(0), JCFP_SIZE) { jcfp_13480(GM_PASS); }
GM_HLE_INT (fn_2_A5FC0, A(0), JF_SIZE) { jf_build(GM_PASS); }
GM_HLE_INT (fn_2_A6110, A(0), JF_SIZE) { jf_138c0(GM_PASS); }
GM_HLE_INT (fn_2_A6200, A(0), JF_SIZE) { jf_mvt0780_dtor(GM_PASS); }
GM_HLE_INT (fn_2_A6280, A(0), JF_SIZE) { jf_mvt0758_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_A6330, A(0), JF_SIZE) { jf_13ae0(GM_PASS); }
GM_HLE_VOID(fn_2_A6420, A(0), JF_SIZE) { jf_13bd0(GM_PASS); }
GM_HLE_VOID(fn_2_A6440, A(0), JF_SIZE) { jf_create(GM_PASS); }
GM_HLE_VOID(fn_2_A6510, A(0), JF_SIZE) { jf_createModel_3cc0(GM_PASS); }
GM_HLE_INT (fn_2_A6640, A(0), JF_SIZE) { jf_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_A6650, A(0), JF_SIZE) { jf_execute(GM_PASS); }
GM_HLE_VOID(fn_2_A6690, A(0), JF_SIZE) { jf_calcModel_3e40(GM_PASS); }
GM_HLE_VOID(fn_2_A6790, A(0), JF_SIZE) { jf_13f40(GM_PASS); }
GM_HLE_VOID(fn_2_A6800, A(0), JF_SIZE) { jf_13fb0(GM_PASS); }
GM_HLE_VOID(fn_2_A6830, A(0), JF_SIZE) { jf_noop_13fe0(GM_PASS); }
GM_HLE_VOID(fn_2_A6840, A(0), JF_SIZE) { jf_effect_3ff0(GM_PASS); }
GM_HLE_VOID(fn_2_A6860, A(0), JF_SIZE) { jf_allEnemyDeathEffSet(GM_PASS); }
GM_HLE_VOID(fn_2_A68B0, A(0), JF_SIZE) { jf_effect_4060(GM_PASS); }
GM_HLE_VOID(fn_2_A6950, A(0), JF_SIZE) { jf_14100(GM_PASS); }
GM_HLE_VOID(fn_2_A6960, A(0), JF_SIZE) { jf_14110(GM_PASS); }
GM_HLE_VOID(fn_2_A6980, A(0), JF_SIZE) { jf_14130(GM_PASS); }
GM_HLE_INT (fn_2_A69F0, A(0), JF_SIZE) { jf_mvt0758_1C(GM_PASS); }
GM_HLE_VOID(fn_2_A6B20, A(0), JF_SIZE) { jf_mvt0758_18(GM_PASS); }
GM_HLE_VOID(fn_2_A6B30, A(0), JF_SIZE) { jf_142e0(GM_PASS); }
GM_HLE_INT (fn_2_A6E40, A(0), JF_SIZE) { jf_mvt0758_24(GM_PASS); }
GM_HLE_INT (fn_2_A6FA0, A(0), JF_SIZE) { jf_14750(GM_PASS); }
GM_HLE_INT (fn_2_A6FB0, A(0), JF_SIZE) { jf_14760(GM_PASS); }
GM_HLE_INT (fn_2_A7000, A(0), JF_SIZE) { jf_147b0(GM_PASS); }
GM_HLE_VOID(fn_2_A7050, A(0), JF_SIZE) { jf_noop_14800(GM_PASS); }
GM_HLE_VOID(fn_2_A7060, A(0), JF_SIZE) { jf_14810(GM_PASS); }
GM_HLE_INT (fn_2_A71C0, A(0), JF_SIZE) { jf_14970(GM_PASS); }
GM_HLE_VOID(fn_2_A7340, A(0), JF_SIZE) { jf_14af0(GM_PASS); }
GM_HLE_VOID(fn_2_A7380, A(0), JF_SIZE) { jf_initializeState_BurnFloor(GM_PASS); }
GM_HLE_VOID(fn_2_A7430, A(0), JF_SIZE) { jf_playSound_4be0(GM_PASS); }
GM_HLE_VOID(fn_2_A7480, A(0), JF_SIZE) { jf_finalizeState_BurnFloor(GM_PASS); }
GM_HLE_VOID(fn_2_A7490, A(0), JF_SIZE) { jf_executeState_BurnFloor(GM_PASS); }
GM_HLE_VOID(fn_2_A7620, A(0), JF_SIZE) { jf_14dd0(GM_PASS); }
GM_HLE_VOID(fn_2_A76A0, A(0), JF_SIZE) { jf_thunk_14e50(GM_PASS); }
GM_HLE_VOID(fn_2_A76B0, A(0), JF_SIZE) { jf_14e60(GM_PASS); }
GM_HLE_VOID(fn_2_A79A0, A(0), JF_SIZE) { jf_noop_15150(GM_PASS); }
GM_HLE_VOID(fn_2_A79B0, A(0), JF_SIZE) { jf_15160(GM_PASS); }
GM_HLE_VOID(fn_2_A79D0, A(0), JF_SIZE) { jf_15180(GM_PASS); }
GM_HLE_INT (fn_2_A79E0, A(0), JF_SIZE) { jf_15190(GM_PASS); }
GM_HLE_VOID(fn_2_A79F0, A(0), JF_SIZE) { jf_151a0(GM_PASS); }
GM_HLE_INT (fn_2_A7A00, A(0), JF_SIZE) { jf_151b0(GM_PASS); }
GM_HLE_INT (fn_2_A7A10, A(0), JF_SIZE) { jf_151c0(GM_PASS); }
GM_HLE_INT (fn_2_A7A20, A(0), JF_SIZE) { jf_151d0(GM_PASS); }
GM_HLE_INT (fn_2_A7A30, A(0), JF_SIZE) { jf_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_A7BA0, A(0), JF_SIZE) { jf_mvt0758_14(GM_PASS); }
GM_HLE_INT (fn_2_A7C60, A(0), JF_SIZE) { jf_mvt0758_20(GM_PASS); }
GM_HLE_VOID(fn_2_A7DC0, A(0), JF_SIZE) { jf_mvt0758_C(GM_PASS); }
GM_HLE_VOID(fn_2_A7E10, A(0), JF_SIZE) { jf_mvt0758_10(GM_PASS); }
GM_HLE_VOID(fn_2_A7E90, A(0), JF_SIZE) { jf_mvt0780_14(GM_PASS); }
GM_HLE_VOID(fn_2_A7EA0, A(0), JF_SIZE) { jf_sinit(GM_PASS); }
GM_HLE_INT (fn_2_A8150, A(0), JF_SIZE) { jf_15900(GM_PASS); }
GM_HLE_VOID(fn_2_A8440, A(0), JFFM_SIZE) { jffm_build(GM_PASS); }
GM_HLE_INT (fn_2_A8470, A(0), JFF_SIZE) { jff_build(GM_PASS); }
GM_HLE_VOID(fn_2_A8520, A(0), JFF_SIZE) { jffm_ctor(GM_PASS); }
GM_HLE_INT (fn_2_A8630, A(0), JFF_SIZE) { jff_15de0(GM_PASS); }
GM_HLE_INT (fn_2_A8690, A(0), JFF_SIZE) { jff_stateIfB98_dtor(GM_PASS); }
GM_HLE_INT (fn_2_A8820, A(0), JFF_SIZE) { jff_15fd0(GM_PASS); }
GM_HLE_INT (fn_2_A8850, A(0), JFF_SIZE) { jff_16000(GM_PASS); }
GM_HLE_VOID(fn_2_A8860, A(0), JFF_SIZE) { jff_16010(GM_PASS); }
GM_HLE_INT (fn_2_A8920, A(0), JFF_SIZE) { jff_160d0(GM_PASS); }
GM_HLE_VOID(fn_2_A8980, A(0), JFF_SIZE) { jff_16130(GM_PASS); }
GM_HLE_VOID(fn_2_A8A40, A(0), JFF_SIZE) { jff_initializeState_Idle(GM_PASS); }
GM_HLE_VOID(fn_2_A8A50, A(0), JFF_SIZE) { jff_finalizeState_Idle(GM_PASS); }
GM_HLE_VOID(fn_2_A8A60, A(0), JFF_SIZE) { jff_executeState_Idle(GM_PASS); }
GM_HLE_VOID(fn_2_A8A70, A(0), JFF_SIZE) { jff_16220(GM_PASS); }
GM_HLE_VOID(fn_2_A8B10, A(0), JFF_SIZE) { jff_create(GM_PASS); }
GM_HLE_INT (fn_2_A8BF0, A(0), JFF_SIZE) { jff_execute(GM_PASS); }
GM_HLE_INT (fn_2_A8C40, A(0), JFF_SIZE) { jff_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_A8C70, A(0), JFF_SIZE) { jff_hitCallback_Star(GM_PASS); }
GM_HLE_VOID(fn_2_A8CA0, A(0), JFF_SIZE) { jff_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_2_A8CB0, A(0), JFF_SIZE) { jff_playSound_6460(GM_PASS); }
GM_HLE_VOID(fn_2_A8D80, A(0), JFF_SIZE) { jff_initializeState_Burn(GM_PASS); }
GM_HLE_VOID(fn_2_A8DB0, A(0), JFF_SIZE) { jff_finalizeState_Burn(GM_PASS); }
GM_HLE_VOID(fn_2_A8DC0, A(0), JFF_SIZE) { jff_executeState_Burn(GM_PASS); }
GM_HLE_VOID(fn_2_A8F00, A(0), JFF_SIZE) { jff_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_A8F10, A(0), JFF_SIZE) { jff_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_A8F20, A(0), JFF_SIZE) { jff_executeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_A8F30, A(0), JFF_SIZE) { jff_allEnemyDeathEffSet(GM_PASS); }
GM_HLE_INT (fn_2_A8F40, A(0), JFF_SIZE) { jff_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_2_A8F50, A(0), JFF_SIZE) { jff_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_A9020, A(0), JFF_SIZE) { jff_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_A95B0, A(0), KFAD_SIZE) { kfad_build(GM_PASS); }
GM_HLE_INT (fn_2_A95E0, A(0), KFAD_SIZE) { kfad_16d90(GM_PASS); }
GM_HLE_INT (fn_2_A95F0, A(0), KFAD_SIZE) { kfad_16da0(GM_PASS); }
GM_HLE_INT (fn_2_A9600, A(0), KFAD_SIZE) { kfad_16db0(GM_PASS); }
GM_HLE_INT (fn_2_A9610, A(0), KFAD_SIZE) { kfad_16dc0(GM_PASS); }
GM_HLE_VOID(fn_2_A9620, A(0), KFAD_SIZE) { kfad_ctor(GM_PASS); }
GM_HLE_INT (fn_2_A9750, A(0), KFAD_SIZE) { kfad_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_A9870, A(0), KFAD_SIZE) { kfad_17020(GM_PASS); }
GM_HLE_INT (fn_2_A98D0, A(0), KFAD_SIZE) { kfad_17080(GM_PASS); }
GM_HLE_INT (fn_2_A98E0, A(0), KFAD_SIZE) { kfad_create(GM_PASS); }
GM_HLE_VOID(fn_2_A9970, A(0), KFAD_SIZE) { kfad_createModel_7120(GM_PASS); }
GM_HLE_INT (fn_2_A9BE0, A(0), KFAD_SIZE) { kfad_17390(GM_PASS); }
GM_HLE_INT (fn_2_A9C50, A(0), KFAD_SIZE) { kfad_execute(GM_PASS); }
GM_HLE_VOID(fn_2_A9CB0, A(0), KFAD_SIZE) { kfad_calcModel_7460(GM_PASS); }
GM_HLE_INT (fn_2_A9D80, A(0), KFAD_SIZE) { kfad_draw(GM_PASS); }
GM_HLE_INT (fn_2_A9E20, A(0), KFAD_SIZE) { kfad_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_A9E30, A(0), KFAD_SIZE) { kfad_175e0(GM_PASS); }
GM_HLE_VOID(fn_2_A9F20, A(0), KFAD_SIZE) { kfad_176d0(GM_PASS); }
GM_HLE_VOID(fn_2_AA020, A(0), KFAD_SIZE) { kfad_getLookatPos(GM_PASS); }
GM_HLE_VOID(fn_2_AA070, A(0), KFAD_SIZE) { kfad_17820(GM_PASS); }
GM_HLE_INT (fn_2_AA0D0, A(0), KFAD_SIZE) { kfad_17880(GM_PASS); }
GM_HLE_INT (fn_2_AA130, A(0), KFAD_SIZE) { kfad_178e0(GM_PASS); }
GM_HLE_VOID(fn_2_AA140, A(0), KFAD_SIZE) { kfad_setAnim_78f0(GM_PASS); }
GM_HLE_VOID(fn_2_AA230, A(0), KFAD_SIZE) { kfad_noop_179e0(GM_PASS); }
GM_HLE_VOID(fn_2_AA240, A(0), KFAD_SIZE) { kfad_179f0(GM_PASS); }
GM_HLE_INT (fn_2_AA2C0, A(0), KFAD_SIZE) { kfad_17a70(GM_PASS); }
GM_HLE_VOID(fn_2_AA2D0, A(0), KFAD_SIZE) { kfad_setAnim_7a80(GM_PASS); }
GM_HLE_VOID(fn_2_AA460, A(0), KFAD_SIZE) { kfad_noop_17c10(GM_PASS); }
GM_HLE_VOID(fn_2_AA470, A(0), KFAD_SIZE) { kfad_calcModel_7c20(GM_PASS); }
GM_HLE_VOID(fn_2_AA650, A(0), KFAD_SIZE) { kfad_setAnim_7e00(GM_PASS); }
GM_HLE_VOID(fn_2_AA770, A(0), KFAD_SIZE) { kfad_noop_17f20(GM_PASS); }
GM_HLE_VOID(fn_2_AA780, A(0), KFAD_SIZE) { kfad_setAnim_7f30(GM_PASS); }
GM_HLE_VOID(fn_2_AAA70, A(0), KFAD_SIZE) { kfad_setAnim_8220(GM_PASS); }
GM_HLE_VOID(fn_2_AABF0, A(0), KFAD_SIZE) { kfad_noop_183a0(GM_PASS); }
GM_HLE_VOID(fn_2_AAC00, A(0), KFAD_SIZE) { kfad_183b0(GM_PASS); }
GM_HLE_VOID(fn_2_AAE40, A(0), KFAD_SIZE) { kfad_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_AB560, A(0), KFCD_SIZE) { kfcd_build(GM_PASS); }
GM_HLE_INT (fn_2_AB590, A(0), KFCD_SIZE) { kfcd_18d40(GM_PASS); }
GM_HLE_INT (fn_2_AB5A0, A(0), KFCD_SIZE) { kfcd_18d50(GM_PASS); }
GM_HLE_INT (fn_2_AB5B0, A(0), KFCD_SIZE) { kfcd_18d60(GM_PASS); }
GM_HLE_VOID(fn_2_AB5C0, A(0), KFCD_SIZE) { kfcd_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_AB7A0, A(0), KFCD_SIZE) { kfcd_18f50(GM_PASS); }
GM_HLE_INT (fn_2_AB7C0, A(0), KFCD_SIZE) { kfcd_18f70(GM_PASS); }
GM_HLE_INT (fn_2_AB820, A(0), KFCD_SIZE) { kfcd_stateIf1998_dtor(GM_PASS); }
GM_HLE_INT (fn_2_AB8A0, A(0), KFCD_SIZE) { kfcd_stateIf1958_dtor(GM_PASS); }
GM_HLE_INT (fn_2_AB920, A(0), KFCD_SIZE) { kfcd_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_ABAA0, A(0), KFCD_SIZE) { kfcd_19250(GM_PASS); }
GM_HLE_INT (fn_2_ABAF0, A(0), KFCD_SIZE) { kfcd_192a0(GM_PASS); }
GM_HLE_VOID(fn_2_ABB10, A(0), KFCD_SIZE) { kfcd_192c0(GM_PASS); }
GM_HLE_INT (fn_2_ABBB0, A(0), KFCD_SIZE) { kfcd_create(GM_PASS); }
GM_HLE_VOID(fn_2_ABC40, A(0), KFCD_SIZE) { kfcd_createModel_93f0(GM_PASS); }
GM_HLE_INT (fn_2_ABD90, A(0), KFCD_SIZE) { kfcd_19540(GM_PASS); }
GM_HLE_VOID(fn_2_ABE30, A(0), KFCD_SIZE) { kfcd_calcModel_95e0(GM_PASS); }
GM_HLE_INT (fn_2_ABF60, A(0), KFCD_SIZE) { kfcd_execute(GM_PASS); }
GM_HLE_VOID(fn_2_ABFC0, A(0), KFCD_SIZE) { kfcd_calcModel_9770(GM_PASS); }
GM_HLE_INT (fn_2_AC0D0, A(0), KFCD_SIZE) { kfcd_draw(GM_PASS); }
GM_HLE_INT (fn_2_AC130, A(0), KFCD_SIZE) { kfcd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_AC140, A(0), KFCD_SIZE) { kfcd_198f0(GM_PASS); }
GM_HLE_VOID(fn_2_AC290, A(0), KFCD_SIZE) { kfcd_getLookatPos(GM_PASS); }
GM_HLE_VOID(fn_2_AC310, A(0), KFCD_SIZE) { kfcd_19ac0(GM_PASS); }
GM_HLE_INT (fn_2_AC370, A(0), KFCD_SIZE) { kfcd_19b20(GM_PASS); }
GM_HLE_INT (fn_2_AC3D0, A(0), KFCD_SIZE) { kfcd_19b80(GM_PASS); }
GM_HLE_VOID(fn_2_AC3E0, A(0), KFCD_SIZE) { kfcd_setAnim_9b90(GM_PASS); }
GM_HLE_VOID(fn_2_AC4D0, A(0), KFCD_SIZE) { kfcd_noop_19c80(GM_PASS); }
GM_HLE_VOID(fn_2_AC4E0, A(0), KFCD_SIZE) { kfcd_19c90(GM_PASS); }
GM_HLE_INT (fn_2_AC560, A(0), KFCD_SIZE) { kfcd_19d10(GM_PASS); }
GM_HLE_VOID(fn_2_AC570, A(0), KFCD_SIZE) { kfcd_setAnim_9d20(GM_PASS); }
GM_HLE_VOID(fn_2_AC770, A(0), KFCD_SIZE) { kfcd_thunk_19f20(GM_PASS); }
GM_HLE_VOID(fn_2_AC780, A(0), KFCD_SIZE) { kfcd_thunk_19f30(GM_PASS); }
GM_HLE_VOID(fn_2_AC790, A(0), KFCD_SIZE) { kfcd_noop_19f40(GM_PASS); }
GM_HLE_VOID(fn_2_AC7A0, A(0), KFCD_SIZE) { kfcd_19f50(GM_PASS); }
GM_HLE_VOID(fn_2_AC8F0, A(0), KFCD_SIZE) { kfcd_setAnim_a0a0(GM_PASS); }
GM_HLE_VOID(fn_2_ACBA0, A(0), KFCD_SIZE) { kfcd_noop_1a350(GM_PASS); }
GM_HLE_VOID(fn_2_ACBB0, A(0), KFCD_SIZE) { kfcd_1a360(GM_PASS); }
GM_HLE_VOID(fn_2_ACF90, A(0), KFCD_SIZE) { kfcd_1a740(GM_PASS); }
GM_HLE_VOID(fn_2_AD150, A(0), KFCD_SIZE) { kfcd_playSound_a900(GM_PASS); }
GM_HLE_VOID(fn_2_AD160, A(0), KFCD_SIZE) { kfcd_playSound_a910(GM_PASS); }
GM_HLE_INT (fn_2_AD170, A(0), KFCD_SIZE) { kfcd_1a920(GM_PASS); }
GM_HLE_VOID(fn_2_AD260, A(0), KFCD_SIZE) { kfcd_1aa10(GM_PASS); }
GM_HLE_VOID(fn_2_AD390, A(0), KFCD_SIZE) { kfcd_1ab40(GM_PASS); }
GM_HLE_INT (fn_2_AD490, A(0), KFCD_SIZE) { kfcd_1ac40(GM_PASS); }
GM_HLE_VOID(fn_2_AD5E0, A(0), KFCD_SIZE) { kfcd_1ad90(GM_PASS); }
GM_HLE_VOID(fn_2_AD770, A(0), KFCD_SIZE) { kfcd_1af20(GM_PASS); }
GM_HLE_INT (fn_2_AD8D0, A(0), KFCD_SIZE) { kfcd_1b080(GM_PASS); }
GM_HLE_VOID(fn_2_AD9C0, A(0), KFCD_SIZE) { kfcd_sinit(GM_PASS); }
GM_HLE_INT (fn_2_AE010, A(0), KM_SIZE) { km_build(GM_PASS); }
GM_HLE_INT (fn_2_AE120, A(0), KM_SIZE) { km_create(GM_PASS); }
GM_HLE_VOID(fn_2_AE1D0, A(0), KM_SIZE) { km_createModel_b980(GM_PASS); }
GM_HLE_INT (fn_2_AE280, A(0), KM_SIZE) { km_execute(GM_PASS); }
GM_HLE_VOID(fn_2_AE2D0, A(0), KM_SIZE) { km_postExecute(GM_PASS); }
GM_HLE_VOID(fn_2_AE330, A(0), KM_SIZE) { km_calcModel_bae0(GM_PASS); }
GM_HLE_INT (fn_2_AE410, A(0), KM_SIZE) { km_draw(GM_PASS); }
GM_HLE_VOID(fn_2_AE440, A(0), KM_SIZE) { km_deleteReady(GM_PASS); }
GM_HLE_VOID(fn_2_AE450, A(0), KM_SIZE) { km_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_AE460, A(0), KM_SIZE) { km_1bc10(GM_PASS); }
GM_HLE_VOID(fn_2_AE580, A(0), KM_SIZE) { km_effect_bd30(GM_PASS); }
GM_HLE_VOID(fn_2_AE620, A(0), KM_SIZE) { km_1bdd0(GM_PASS); }
GM_HLE_VOID(fn_2_AE6B0, A(0), KM_SIZE) { km_1be60(GM_PASS); }
GM_HLE_VOID(fn_2_AE710, A(0), KM_SIZE) { km_1bec0(GM_PASS); }
GM_HLE_VOID(fn_2_AE770, A(0), KM_SIZE) { km_thunk_1bf20(GM_PASS); }
GM_HLE_VOID(fn_2_AE780, A(0), KM_SIZE) { km_1bf30(GM_PASS); }
GM_HLE_VOID(fn_2_AE830, A(0), KM_SIZE) { km_thunk_1bfe0(GM_PASS); }
GM_HLE_VOID(fn_2_AE840, A(0), KM_SIZE) { km_1bff0(GM_PASS); }
GM_HLE_VOID(fn_2_AE8B0, A(0), KM_SIZE) { km_1c060(GM_PASS); }
GM_HLE_VOID(fn_2_AE9A0, A(0), KM_SIZE) { km_playSound_c150(GM_PASS); }
GM_HLE_VOID(fn_2_AE9F0, A(0), KM_SIZE) { km_thunk_1c1a0(GM_PASS); }
GM_HLE_INT (fn_2_AEA00, A(0), KM_SIZE) { km_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_AEAF0, A(0), KM_SIZE) { km_sinit(GM_PASS); }
GM_HLE_INT (fn_2_AED90, A(0), KM_SIZE) { km_1c540(GM_PASS); }
GM_HLE_INT (fn_2_AEDA0, A(0), KM_SIZE) { km_1c550(GM_PASS); }
GM_HLE_INT (fn_2_AF090, A(0), KA_SIZE) { ka_build(GM_PASS); }
GM_HLE_INT (fn_2_AF120, A(0), KA_SIZE) { ka_create(GM_PASS); }
GM_HLE_INT (fn_2_AF1D0, A(0), KA_SIZE) { o7_selftest(GM_PASS); ka_execute(GM_PASS); }
GM_HLE_INT (fn_2_AF220, A(0), KA_SIZE) { ka_draw(GM_PASS); }
GM_HLE_INT (fn_2_AF320, A(0), KA_SIZE) { ka_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_AF330, A(0), KA_SIZE) { ka_createModel_cae0(GM_PASS); }
GM_HLE_VOID(fn_2_AF450, A(0), KA_SIZE) { ka_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_AF460, A(0), KA_SIZE) { ka_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_AF470, A(0), KA_SIZE) { ka_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_AF480, A(0), KA_SIZE) { ka_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_AF510, A(0), KA_SIZE) { ka_sinit(GM_PASS); }
GM_HLE_INT (fn_2_AF7A0, A(0), KAT_SIZE) { kat_build(GM_PASS); }
GM_HLE_VOID(fn_2_AF810, A(0), KAT_SIZE) { kat_createModel_cfc0(GM_PASS); }
GM_HLE_INT (fn_2_AF8D0, A(0), KAT_SIZE) { kat_1d080(GM_PASS); }
GM_HLE_INT (fn_2_AF930, A(0), KAT_SIZE) { kat_1d0e0(GM_PASS); }
GM_HLE_VOID(fn_2_AF990, A(0), KAT_SIZE) { kat_1d140(GM_PASS); }
GM_HLE_VOID(fn_2_AF9D0, A(0), KAT_SIZE) { kat_1d180(GM_PASS); }
GM_HLE_VOID(fn_2_AF9E0, A(0), KAT_SIZE) { kat_1d190(GM_PASS); }
GM_HLE_INT (fn_2_AF9F0, A(0), KAT_SIZE) { kat_1d1a0(GM_PASS); }
GM_HLE_INT (fn_2_AFA50, A(0), KAT_SIZE) { kat_1d200(GM_PASS); }
GM_HLE_INT (fn_2_AFAD0, A(0), KAT_SIZE) { kat_create(GM_PASS); }
GM_HLE_INT (fn_2_AFBE0, A(0), KAT_SIZE) { kat_execute(GM_PASS); }
GM_HLE_INT (fn_2_AFC70, A(0), KAT_SIZE) { kat_draw(GM_PASS); }
GM_HLE_INT (fn_2_AFCF0, A(0), KAT_SIZE) { kat_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_AFD20, A(0), KAT_SIZE) { kat_initializeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_AFD30, A(0), KAT_SIZE) { kat_finalizeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_AFD40, A(0), KAT_SIZE) { kat_executeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_AFD50, A(0), KAT_SIZE) { kat_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_AFD60, A(0), KAT_SIZE) { kat_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_AFD70, A(0), KAT_SIZE) { kat_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_AFD80, A(0), KAT_SIZE) { kat_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_AFE10, A(0), KAT_SIZE) { kat_sinit(GM_PASS); }
GM_HLE_INT (fn_2_B0150, A(0), KAW_SIZE) { kaw_build(GM_PASS); }
GM_HLE_INT (fn_2_B01A0, A(0), KAW_SIZE) { kaw_create(GM_PASS); }
GM_HLE_INT (fn_2_B01D0, A(0), KAW_SIZE) { kaw_execute(GM_PASS); }
GM_HLE_INT (fn_2_B01E0, A(0), KAW_SIZE) { kaw_draw(GM_PASS); }
GM_HLE_VOID(fn_2_B01F0, A(0), KAW_SIZE) { kaw_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_B0200, A(0), KAW_SIZE) { kaw_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_B0210, A(0), KAW_SIZE) { kaw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_B0270, A(0), KAM_SIZE) { kam_build(GM_PASS); }
GM_HLE_INT (fn_2_B02C0, A(0), KAM_SIZE) { kam_create(GM_PASS); }
GM_HLE_INT (fn_2_B0360, A(0), KAM_SIZE) { kam_execute(GM_PASS); }
GM_HLE_INT (fn_2_B0390, A(0), KAM_SIZE) { kam_draw(GM_PASS); }
GM_HLE_VOID(fn_2_B03A0, A(0), KAM_SIZE) { kam_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_B03B0, A(0), KAM_SIZE) { kam_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_B03C0, A(0), KAM_SIZE) { kam_1db70(GM_PASS); }
GM_HLE_INT (fn_2_B0480, A(0), KAM_SIZE) { kam_1dc30(GM_PASS); }
GM_HLE_INT (fn_2_B0590, A(0), KAM_SIZE) { kam_1dd40(GM_PASS); }
GM_HLE_VOID(fn_2_B0670, A(0), KAM_SIZE) { kam_initializeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_B06B0, A(0), KAM_SIZE) { kam_finalizeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_B06C0, A(0), KAM_SIZE) { kam_executeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_B0750, A(0), KAM_SIZE) { kam_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_B07D0, A(0), KAM_SIZE) { kam_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_B07E0, A(0), KAM_SIZE) { kam_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_B0890, A(0), KAM_SIZE) { kam_initializeState_Volcano(GM_PASS); }
GM_HLE_VOID(fn_2_B08B0, A(0), KAM_SIZE) { kam_finalizeState_Volcano(GM_PASS); }
GM_HLE_VOID(fn_2_B08C0, A(0), KAM_SIZE) { kam_executeState_Volcano(GM_PASS); }
GM_HLE_VOID(fn_2_B08EC, A(0), KAM_SIZE) { kam_noop_1e09c(GM_PASS); }
GM_HLE_VOID(fn_2_B08F0, A(0), KAM_SIZE) { kam_initializeState_VolcanoEd(GM_PASS); }
GM_HLE_VOID(fn_2_B0900, A(0), KAM_SIZE) { kam_finalizeState_VolcanoEd(GM_PASS); }
GM_HLE_VOID(fn_2_B0910, A(0), KAM_SIZE) { kam_executeState_VolcanoEd(GM_PASS); }
GM_HLE_VOID(fn_2_B0938, A(0), KAM_SIZE) { kam_noop_1e0e8(GM_PASS); }
GM_HLE_VOID(fn_2_B0940, A(0), KAM_SIZE) { kam_initializeState_Make(GM_PASS); }
GM_HLE_VOID(fn_2_B09A0, A(0), KAM_SIZE) { kam_finalizeState_Make(GM_PASS); }
GM_HLE_VOID(fn_2_B09B0, A(0), KAM_SIZE) { kam_executeState_Make(GM_PASS); }
GM_HLE_VOID(fn_2_B0A70, A(0), KAM_SIZE) { kam_initializeState_UsualWait(GM_PASS); }
GM_HLE_VOID(fn_2_B0A80, A(0), KAM_SIZE) { kam_finalizeState_UsualWait(GM_PASS); }
GM_HLE_VOID(fn_2_B0A90, A(0), KAM_SIZE) { kam_executeState_UsualWait(GM_PASS); }
GM_HLE_VOID(fn_2_B0B00, A(0), KAM_SIZE) { kam_initializeState_UsualMake(GM_PASS); }
GM_HLE_VOID(fn_2_B0B60, A(0), KAM_SIZE) { kam_finalizeState_UsualMake(GM_PASS); }
GM_HLE_VOID(fn_2_B0B70, A(0), KAM_SIZE) { kam_executeState_UsualMake(GM_PASS); }
GM_HLE_INT (fn_2_B0C90, A(0), KAM_SIZE) { kam_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_B0CF0, A(0), KAM_SIZE) { kam_sinit(GM_PASS); }
GM_HLE_INT (fn_2_B13E0, A(0), KR_SIZE) { kr_build(GM_PASS); }
GM_HLE_INT (fn_2_B1480, A(0), KR_SIZE) { kr_create(GM_PASS); }
GM_HLE_VOID(fn_2_B1610, A(0), KR_SIZE) { kr_createModel_edc0(GM_PASS); }
GM_HLE_INT (fn_2_B1710, A(0), KR_SIZE) { kr_execute(GM_PASS); }
GM_HLE_INT (fn_2_B1800, A(0), KR_SIZE) { kr_draw(GM_PASS); }
GM_HLE_VOID(fn_2_B1830, A(0), KR_SIZE) { kr_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_B1840, A(0), KR_SIZE) { kr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_B1850, A(0), KR_SIZE) { kr_calcModel_f000(GM_PASS); }
GM_HLE_VOID(fn_2_B1940, A(0), KR_SIZE) { kr_1f0f0(GM_PASS); }
GM_HLE_INT (fn_2_B1990, A(0), KR_SIZE) { kr_1f140(GM_PASS); }
GM_HLE_VOID(fn_2_B19C0, A(0), KR_SIZE) { kr_1f170(GM_PASS); }
GM_HLE_VOID(fn_2_B19E8, A(0), KR_SIZE) { kr_noop_1f198(GM_PASS); }
GM_HLE_VOID(KazanRock_Explode, A(0), KR_SIZE) { kr_1f1a0(GM_PASS); }
GM_HLE_VOID(fn_2_B1AC0, A(0), KR_SIZE) { kr_1f270(GM_PASS); }
GM_HLE_VOID(fn_2_B1B70, A(0), KR_SIZE) { kr_effect_f320(GM_PASS); }
GM_HLE_VOID(fn_2_B1C20, A(0), KR_SIZE) { kr_1f3d0(GM_PASS); }
GM_HLE_VOID(KazanRock_OriginalCollisionCallback, A(0), KR_SIZE) { kr_playSound_f430(GM_PASS); }
GM_HLE_VOID(fn_2_B1D90, A(0), KR_SIZE) { kr_1f540(GM_PASS); }
GM_HLE_VOID(fn_2_B1E00, A(0), KR_SIZE) { kr_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_B1EE0, A(0), KR_SIZE) { kr_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_B1EF0, A(0), KR_SIZE) { kr_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_B2020, A(0), KR_SIZE) { kr_initializeState_BigFall(GM_PASS); }
GM_HLE_VOID(fn_2_B2100, A(0), KR_SIZE) { kr_finalizeState_BigFall(GM_PASS); }
GM_HLE_VOID(fn_2_B2110, A(0), KR_SIZE) { kr_executeState_BigFall(GM_PASS); }
GM_HLE_INT (fn_2_B2250, A(0), KR_SIZE) { kr_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_B22D0, A(0), KR_SIZE) { kr_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj07)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-07.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O7_SCRATCH          0x80380000u
#define O7_SCRATCH_LEN      0x2000
#define O7_S_PTR            (O7_SCRATCH + 0x1FF0)
#define O7_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O7_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O7_LOWMEM_LEN       0x20000
static const gm_test_t o7_tests[] = {
    GM_TEST(fn_2_A1570, 0, ""), GM_TEST(fn_2_A1720, 0, ""), GM_TEST(fn_2_A1C00, 0, ""), GM_TEST(fn_2_A1C10, 0, ""),
    GM_TEST(fn_2_A1E80, 0, ""), GM_TEST(fn_2_A21A0, 0, ""), GM_TEST(fn_2_A34F0, 0, "P"), GM_TEST(fn_2_A3CB0, 0, ""),
    GM_TEST(fn_2_A4650, 0, ""), GM_TEST(fn_2_A4670, 0, ""), GM_TEST(fn_2_A46C0, 0, ""), GM_TEST(fn_2_A4B70, 0, ""),
    GM_TEST(fn_2_A52B0, 0, ""), GM_TEST(fn_2_A5740, 0, ""), GM_TEST(fn_2_A5750, 0, ""), GM_TEST(fn_2_A5760, 0, ""),
    GM_TEST(fn_2_A5770, 0, ""), GM_TEST(fn_2_A5780, 0, ""), GM_TEST(fn_2_A5790, 0, ""), GM_TEST(fn_2_A5CB0, 0, ""),
    GM_TEST(fn_2_A5CC0, 0, ""), GM_TEST(fn_2_A5CD0, 0, ""), GM_TEST(fn_2_A6640, 0, ""), GM_TEST(fn_2_A6830, 0, ""),
    GM_TEST(fn_2_A6B20, 0, ""), GM_TEST(fn_2_A6FA0, 0, ""), GM_TEST(fn_2_A6FB0, 0, "i"), GM_TEST(fn_2_A7000, 0, "i"),
    GM_TEST(fn_2_A7050, 0, ""), GM_TEST(fn_2_A7480, 0, ""), GM_TEST(fn_2_A79A0, 0, ""), GM_TEST(fn_2_A79B0, 0, "P"),
    GM_TEST(fn_2_A79D0, 0, "i"), GM_TEST(fn_2_A79E0, 0, ""), GM_TEST(fn_2_A79F0, 0, ""), GM_TEST(fn_2_A7A00, 0, ""),
    GM_TEST(fn_2_A7A10, 0, ""), GM_TEST(fn_2_A7A20, 0, ""), GM_TEST(fn_2_A7E90, 0, ""), GM_TEST(fn_2_A8150, 0, ""),
    GM_TEST(fn_2_A8850, 0, ""), GM_TEST(fn_2_A8A40, 0, ""), GM_TEST(fn_2_A8A50, 0, ""), GM_TEST(fn_2_A8A60, 0, ""),
    GM_TEST(fn_2_A8D80, 0, "Pi"), GM_TEST(fn_2_A8DB0, 0, ""), GM_TEST(fn_2_A8F10, 0, ""), GM_TEST(fn_2_A8F20, 0, ""),
    GM_TEST(fn_2_A8F30, 0, ""), GM_TEST(fn_2_A8F40, 0, ""), GM_TEST(fn_2_A95E0, 0, ""), GM_TEST(fn_2_A95F0, 0, ""),
    GM_TEST(fn_2_A9600, 0, ""), GM_TEST(fn_2_A9610, 0, ""), GM_TEST(fn_2_A98D0, 0, ""), GM_TEST(fn_2_A9E20, 0, ""),
    GM_TEST(fn_2_AA130, 0, ""), GM_TEST(fn_2_AA230, 0, ""), GM_TEST(fn_2_AA2C0, 0, ""), GM_TEST(fn_2_AA460, 0, ""),
    GM_TEST(fn_2_AA770, 0, ""), GM_TEST(fn_2_AABF0, 0, ""), GM_TEST(fn_2_AB590, 0, ""), GM_TEST(fn_2_AB5A0, 0, ""),
    GM_TEST(fn_2_AB5B0, 0, ""), GM_TEST(fn_2_AB7A0, 0, "i"), GM_TEST(fn_2_ABAF0, 0, "i"), GM_TEST(fn_2_AC130, 0, ""),
    GM_TEST(fn_2_AC3D0, 0, ""), GM_TEST(fn_2_AC4D0, 0, ""), GM_TEST(fn_2_AC560, 0, ""), GM_TEST(fn_2_AC790, 0, ""),
    GM_TEST(fn_2_ACBA0, 0, ""), GM_TEST(fn_2_AED90, 0, ""), GM_TEST(fn_2_AEDA0, 0, ""), GM_TEST(fn_2_AF320, 0, ""),
    GM_TEST(fn_2_AF450, 0, ""), GM_TEST(fn_2_AF460, 0, ""), GM_TEST(fn_2_AF470, 0, ""), GM_TEST(fn_2_AF9D0, 0, "P"),
    GM_TEST(fn_2_AFD20, 0, ""), GM_TEST(fn_2_AFD30, 0, ""), GM_TEST(fn_2_AFD50, 0, ""), GM_TEST(fn_2_AFD60, 0, ""),
    GM_TEST(fn_2_AFD70, 0, ""), GM_TEST(fn_2_B01D0, 0, ""), GM_TEST(fn_2_B01E0, 0, ""), GM_TEST(fn_2_B01F0, 0, ""),
    GM_TEST(fn_2_B0200, 0, ""), GM_TEST(fn_2_B0390, 0, ""), GM_TEST(fn_2_B03A0, 0, ""), GM_TEST(fn_2_B03B0, 0, ""),
    GM_TEST(fn_2_B0670, 0, "i"), GM_TEST(fn_2_B06B0, 0, ""), GM_TEST(fn_2_B07D0, 0, ""), GM_TEST(fn_2_B0890, 0, ""),
    GM_TEST(fn_2_B08B0, 0, ""), GM_TEST(fn_2_B08EC, 0, ""), GM_TEST(fn_2_B08F0, 0, ""), GM_TEST(fn_2_B0900, 0, ""),
    GM_TEST(fn_2_B0938, 0, ""), GM_TEST(fn_2_B09A0, 0, ""), GM_TEST(fn_2_B0A70, 0, ""), GM_TEST(fn_2_B0A80, 0, ""),
    GM_TEST(fn_2_B0B60, 0, ""), GM_TEST(fn_2_B1830, 0, ""), GM_TEST(fn_2_B1840, 0, ""), GM_TEST(fn_2_B1990, 0, "P"),
    GM_TEST(fn_2_B19E8, 0, ""), GM_TEST(fn_2_B1EE0, 0, ""), GM_TEST(fn_2_B2100, 0, ""),
};
static void o7_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O7_SCRATCH_LEN; a += 4)
        gm_set_u32(O7_SCRATCH + a, gm_rand() % 2 ? O7_SCRATCH + (gm_rand() % O7_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o7_arg(char k) {
    if (k == 'P') return O7_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o7_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj07")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O7_SCRATCH, O7_SCRATCH_LEN, O7_LOWMEM, O7_LOWMEM_LEN };
    const gm_selftest_t t = { "obj07", o7_tests, (int)(sizeof o7_tests / sizeof *o7_tests), 300, r, 2, o7_randomize, o7_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
