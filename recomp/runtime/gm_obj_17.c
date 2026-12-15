/* gm_obj_17.c - d_basesNP's stage-object units (linked 0x808AC630-0x808BB7AF), the profiles built
 * at 0x808AC630-0x808BAEE0: daTagScroll_c (TAG_SCROLL), daTagThunder_c (TAG_THUNDER), daTagWater_c
 * (TAG_WATER), daTagWind_c (TAG_WIND), daTarzanRope_c (TARZAN_ROPE), daTarzanTsuta_c
 * (TARZAN_TSUTA), daTarzanIvy_c (TARZAN_IVY), daTeamPukuPuku_c (AC_TEAM_PUKUPUKU),
 * daTopBGForCastleLudwig_c (TOP_BG_FOR_CASTLE_LUDWIG), daTorchiLight_c (TORCHILIGHT),
 * daTorideKokoopaDemo_c (TORIDE_KOKOOPA_DEMO), daUnitChikuwa_c (UNIT_CHIKUWA), daUnitRail_c
 * (UNIT_RAIL), daUnteiRope_c (UNTEI_ROPE), daWakiAnkoh_c (WAKI_ANKOH), daWakiFire_c (WAKI_FIRE),
 * daWakiIceAshiba_c (WAKI_ICE_ASHIBA), daWakiIceAshibaWater_c (WAKI_ICE_ASHIBA_WATER),
 * daWakiKeronpa_c (WAKI_KERONPA), daWakiKiller_c (AC_WAKI_KILLER), daWakiKokoopaFire_c
 * (WAKI_KOKOOPA_FIRE), daWakiKoopaFire_c (AC_WAKI_KOOPA_FIRE), daWakiParabom_c (WAKI_PARABOM),
 * daWakiPukuPuku_c (AC_WAKI_PUKUPUKU), daWakiSearchMagKiller_c (AC_WAKI_SEARCH_MAGKILLER),
 * daWakiSlipPenguin2_c (WAKI_SLIP_PENGUIN2), daWakiTobiPuku_c (AC_WAKI_TOBIPUKU): the game's own
 * code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_obj-17.md). Functions that were
 * in gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daTagScroll_c, daTagThunder_c, daTagWater_c, daTagWind_c, daTarzanRope_c,
 * daTarzanTsuta_c, daTarzanIvy_c, daUnitChikuwa_c, daUnitRail_c, daUnteiRope_c, daWakiIceAshiba_c,
 * daWakiIceAshibaWater_c, daWakiKeronpa_c, daWakiSlipPenguin2_c); the virtuals by their vtable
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

#define TS_SIZE             928         /* daTagScroll_c */
#define TT_SIZE             920         /* daTagThunder_c */
#define TW_SIZE             920         /* daTagWater_c */
#define TA_SIZE             952         /* daTagWind_c */
#define TR_SIZE             920         /* daTarzanRope_c */
#define TAT_SIZE            2032        /* daTarzanTsuta_c */
#define TI_SIZE             2184        /* daTarzanIvy_c */
#define TP_SIZE             1016        /* daTeamPukuPuku_c */
#define TBFCL_SIZE          2720        /* daTopBGForCastleLudwig_c */
#define TO_SIZE             1528        /* daTorchiLight_c */
#define TKD_SIZE            1008        /* daTorideKokoopaDemo_c */
#define UC_SIZE             396         /* daUnitChikuwa_c */
#define UR_SIZE             340         /* daUnitRail_c */
#define UN_SIZE             1600        /* daUnteiRope_c */
#define WA_SIZE             1400        /* daWakiAnkoh_c */
#define WF_SIZE             1008        /* daWakiFire_c */
#define WIA_SIZE            928         /* daWakiIceAshiba_c */
#define WIAW_SIZE           936         /* daWakiIceAshibaWater_c */
#define WK_SIZE             928         /* daWakiKeronpa_c */
#define WAK_SIZE            1008        /* daWakiKiller_c */
#define WKF_SIZE            1056        /* daWakiKokoopaFire_c */
#define WAKF_SIZE           1192        /* daWakiKoopaFire_c */
#define WP_SIZE             1016        /* daWakiParabom_c */
#define WAP_SIZE            1080        /* daWakiPukuPuku_c */
#define WSM_SIZE            984         /* daWakiSearchMagKiller_c */
#define WSP_SIZE            936         /* daWakiSlipPenguin2_c */
#define WT_SIZE             992         /* daWakiTobiPuku_c */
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
#define AC_ANGLE_X          256         /* dBaseActor_c: mAng3_c mAngle (s16 x, y + 2, z + 4) (NSMBW-Decomp's member order) */
#define AC_ANGLE_Y          258         /* dBaseActor_c: mAngle.y (NSMBW-Decomp's member order) */
#define AC_ANGLE_Z          260         /* dBaseActor_c: mAngle.z (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define CD_P                0x80429E98u /* dCd_c::m_instance */
#define DAPYDEMOMNG_C_MSPINSTANCE 0x80429C94u /* daPyDemoMng_c::mspInstance */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_CTR_C___CT      0x8007F7A0u /* dBg_ctr_c::__ct */
#define DBG_CTR_C___DT      0x8007F810u /* dBg_ctr_c::__dt */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DCIRCLELIGHTMASK_C___VT 0x80317860u /* dCircleLightMask_c::__vt */
#define DSCSTAGE_C_M_EXEFRAME 0x8042A200u /* dScStage_c::m_exeFrame */
#define DSTAGEACTORMGR_C_INSTANCE 0x80429D48u /* dStageActorMgr_c::instance */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_802F8FF0          0x802F8FF0u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_803526B0          0x803526B0u /* (by use) */
#define D_803526F0          0x803526F0u /* (by use) */
#define D_80352730          0x80352730u /* (by use) */
#define D_80358704          0x80358704u /* (by use) */
#define D_80358784          0x80358784u /* (by use) */
#define D_80358804          0x80358804u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042AE10          0x8042AE10u /* (by use) */
#define D_8042AE88          0x8042AE88u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8076F3D0          0x8076F3D0u /* (by use) */
#define D_807BAE10          0x807BAE10u /* (by use) */
#define D_80801F80          0x80801F80u /* (by use) */
#define D_808AFE90          0x808AFE90u /* (by use) */
#define D_808B08F0          0x808B08F0u /* (by use) */
#define D_808B1460          0x808B1460u /* (by use) */
#define D_808B54B0          0x808B54B0u /* (by use) */
#define D_808B6690          0x808B6690u /* (by use) */
#define D_808B7840          0x808B7840u /* (by use) */
#define D_808BABB0          0x808BABB0u /* (by use) */
#define D_808BB630          0x808BB630u /* (by use) */
#define ENEMYMNG_P          0x80429F10u /* dEnemyMng_c::m_instance */
#define F_0                 0x8093B650u /* 0f */
#define F_0_00390625        0x8093B570u /* 0.00390625f */
#define F_0_03125           0x8093BAF4u /* 0.03125f */
#define F_0_5               0x8093BB1Cu /* 0.5f */
#define F_0_5_BC14          0x8093BC14u /* 0.5f */
#define F_0_B71C            0x8093B71Cu /* 0f */
#define F_0_B980            0x8093B980u /* 0f */
#define F_0_B9B8            0x8093B9B8u /* 0f */
#define F_0_BB0C            0x8093BB0Cu /* 0f */
#define F_0_BB30            0x8093BB30u /* 0f */
#define F_0_BB60            0x8093BB60u /* 0f */
#define F_0_BC28            0x8093BC28u /* 0f */
#define F_0_BCB4            0x8093BCB4u /* 0f */
#define F_1                 0x8093B720u /* 1f */
#define F_128               0x8093B640u /* 128f */
#define F_128_BB18          0x8093BB18u /* 128f */
#define F_12_5              0x8093B574u /* 12.5f */
#define F_1500              0x8093BC3Cu /* 1500f */
#define F_1500_BCA8         0x8093BCA8u /* 1500f */
#define F_16                0x8093BA08u /* 16f */
#define F_16_BB34           0x8093BB34u /* 16f */
#define F_1_BC18            0x8093BC18u /* 1f */
#define F_1e06              0x8093BC1Cu /* 1e+06f */
#define F_2                 0x8093B654u /* 2f */
#define F_24                0x8093BC10u /* 24f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_2_B758            0x8093B758u /* 2f */
#define F_32                0x8093BA50u /* 32f */
#define F_40                0x8093BB10u /* 40f */
#define F_48                0x8093BA40u /* 48f */
#define F_64                0x8093BB28u /* 64f */
#define F_64_BB88           0x8093BB88u /* 64f */
#define F_8                 0x8093B660u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_8_B76C            0x8093B76Cu /* 8f */
#define F_8_B9BC            0x8093B9BCu /* 8f */
#define F_M1                0x8093BCA4u /* -1f */
#define F_M100              0x8093BA38u /* -100f */
#define F_M1e06             0x8093BC20u /* -1e+06f */
#define F_M500000           0x8093BBCCu /* -500000f */
#define GAMEKEY_P           0x80429F50u /* dGameKey_c::m_instance */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define RIDEABLEACTORCOLLIDER___CT 0x800DB450u /* RideableActorCollider::__ct */
#define TAT_DATA_5100       0x80965100u /* (daTarzanTsuta_c's data, by use) */
#define TAT_DATA_5110       0x80965110u /* (daTarzanTsuta_c's data, by use) */
#define TAT_DATA_D144       0x8097D144u /* (daTarzanTsuta_c's data, by use) */
#define TAT_DATA_D240       0x8097D240u /* (daTarzanTsuta_c's data, by use) */
#define TAT_RO_B5B8         0x8093B5B8u /* (daTarzanTsuta_c's rodata, by use) */
#define TAT_VTABLE          0x8097D168u /* daTarzanTsuta_c's vtable */
#define TA_RO_B588          0x8093B588u /* (daTagWind_c's rodata, by use) */
#define TA_VTABLE           0x8097CF04u /* daTagWind_c's vtable */
#define TBFCL_BSS_F420      0x8099F420u /* (daTopBGForCastleLudwig_c's bss, by use) */
#define TBFCL_DATA_D5DC     0x8097D5DCu /* (daTopBGForCastleLudwig_c's data, by use) */
#define TBFCL_DATA_D8F8     0x8097D8F8u /* (daTopBGForCastleLudwig_c's data, by use) */
#define TBFCL_PROFILE       0x8097D5D0u /* the profile TOP_BG_FOR_CASTLE_LUDWIG (its build first) and the unit's data after it */
#define TBFCL_RO_B920       0x8093B920u /* (daTopBGForCastleLudwig_c's rodata, by use) */
#define TBFCL_SID_DEMOWAIT  0x8099F42Cu /* daTopBGForCastleLudwig_c StateID_DemoWait (sFStateID_c, its static init) */
#define TBFCL_VTABLE        0x8097D610u /* daTopBGForCastleLudwig_c's vtable */
#define TI_DATA_1528        0x80951528u /* (daTarzanIvy_c's data, by use) */
#define TI_DATA_5100        0x80965100u /* (daTarzanIvy_c's data, by use) */
#define TI_DATA_5110        0x80965110u /* (daTarzanIvy_c's data, by use) */
#define TI_DATA_D3F8        0x8097D3F8u /* (daTarzanIvy_c's data, by use) */
#define TI_PROFILE          0x8097D258u /* the profile TARZAN_IVY (its build first) and the unit's data after it */
#define TI_RO_B680          0x8093B680u /* (daTarzanIvy_c's rodata, by use) */
#define TI_VTABLE           0x8097D320u /* daTarzanIvy_c's vtable */
#define TKD_BSS_F4A0        0x8099F4A0u /* (daTorideKokoopaDemo_c's bss, by use) */
#define TKD_DATA_DB1C       0x8097DB1Cu /* (daTorideKokoopaDemo_c's data, by use) */
#define TKD_DATA_DD20       0x8097DD20u /* (daTorideKokoopaDemo_c's data, by use) */
#define TKD_PROFILE         0x8097DB10u /* the profile TORIDE_KOKOOPA_DEMO (its build first) and the unit's data after it */
#define TKD_RO_B9A8         0x8093B9A8u /* (daTorideKokoopaDemo_c's rodata, by use) */
#define TKD_VTABLE          0x8097DB44u /* daTorideKokoopaDemo_c's vtable */
#define TO_BSS_F460         0x8099F460u /* (daTorchiLight_c's bss, by use) */
#define TO_DATA_DAD8        0x8097DAD8u /* (daTorchiLight_c's data, by use) */
#define TO_PROFILE          0x8097D960u /* the profile TORCHILIGHT (its build first) and the unit's data after it */
#define TO_RO_B980          0x8093B980u /* (daTorchiLight_c's rodata, by use) */
#define TO_SID_STILL        0x8099F470u /* daTorchiLight_c StateID_Still (sFStateID_c, its static init) */
#define TO_VTABLE           0x8097D9A0u /* daTorchiLight_c's vtable */
#define TP_BSS_F3E0         0x8099F3E0u /* (daTeamPukuPuku_c's bss, by use) */
#define TP_DATA_D598        0x8097D598u /* (daTeamPukuPuku_c's data, by use) */
#define TP_PROFILE          0x8097D460u /* the profile AC_TEAM_PUKUPUKU (its build first) and the unit's data after it */
#define TP_RO_B790          0x8093B790u /* (daTeamPukuPuku_c's rodata, by use) */
#define TP_SID_DELWAIT      0x8099F3F0u /* daTeamPukuPuku_c StateID_DelWait (sFStateID_c, its static init) */
#define TP_VTABLE           0x8097D470u /* daTeamPukuPuku_c's vtable */
#define TR_VTABLE           0x8097CFE4u /* daTarzanRope_c's vtable */
#define TS_VTABLE           0x8097CC64u /* daTagScroll_c's vtable */
#define TT_VTABLE           0x8097CD44u /* daTagThunder_c's vtable */
#define TW_VTABLE           0x8097CE24u /* daTagWater_c's vtable */
#define UC_BSS_F520         0x8099F520u /* (daUnitChikuwa_c's bss, by use) */
#define UC_BSS_F52C         0x8099F52Cu /* (daUnitChikuwa_c's bss, by use) */
#define UC_DATA_DD94        0x8097DD94u /* (daUnitChikuwa_c's data, by use) */
#define UC_DATA_DDB4        0x8097DDB4u /* (daUnitChikuwa_c's data, by use) */
#define UC_VTABLE           0x8097DDE8u /* daUnitChikuwa_c's vtable */
#define UN_PROFILE          0x8097E148u /* the profile UNTEI_ROPE (its build first) and the unit's data after it */
#define UN_RO_BA08          0x8093BA08u /* (daUnteiRope_c's rodata, by use) */
#define UN_VTABLE           0x8097E18Cu /* daUnteiRope_c's vtable */
#define UR_BSS_F530         0x8099F530u /* (daUnitRail_c's bss, by use) */
#define UR_DATA_DE54        0x8097DE54u /* (daUnitRail_c's data, by use) */
#define UR_DATA_DFA8        0x8097DFA8u /* (daUnitRail_c's data, by use) */
#define UR_DATA_DFC4        0x8097DFC4u /* (daUnitRail_c's data, by use) */
#define UR_PROFILE          0x8097DE48u /* the profile UNIT_RAIL (its build first) and the unit's data after it */
#define UR_RO_B9C0          0x8093B9C0u /* (daUnitRail_c's rodata, by use) */
#define UR_VTABLE           0x8097E0E8u /* daUnitRail_c's vtable */
#define WAKF_BSS_F728       0x8099F728u /* (daWakiKoopaFire_c's bss, by use) */
#define WAKF_DATA_ECD8      0x8097ECD8u /* (daWakiKoopaFire_c's data, by use) */
#define WAKF_PROFILE        0x8097EB48u /* the profile AC_WAKI_KOOPA_FIRE (its build first) and the unit's data after it */
#define WAKF_RO_BC40        0x8093BC40u /* (daWakiKoopaFire_c's rodata, by use) */
#define WAKF_SID_GUSH       0x8099F774u /* daWakiKoopaFire_c StateID_Gush (sFStateID_c, its static init) */
#define WAKF_SID_WAIT       0x8099F734u /* daWakiKoopaFire_c StateID_Wait (sFStateID_c, its static init) */
#define WAKF_VTABLE         0x8097EB58u /* daWakiKoopaFire_c's vtable */
#define WAK_BSS_F6A8        0x8099F6A8u /* (daWakiKiller_c's bss, by use) */
#define WAK_DATA_E984       0x8097E984u /* (daWakiKiller_c's data, by use) */
#define WAK_PROFILE         0x8097E850u /* the profile AC_WAKI_KILLER (its build first) and the unit's data after it */
#define WAK_RO_BB50         0x8093BB50u /* (daWakiKiller_c's rodata, by use) */
#define WAK_SID_MOVE        0x8099F6B8u /* daWakiKiller_c StateID_Move (sFStateID_c, its static init) */
#define WAK_VTABLE          0x8097E860u /* daWakiKiller_c's vtable */
#define WAP_BSS_F868        0x8099F868u /* (daWakiPukuPuku_c's bss, by use) */
#define WAP_DATA_F0B8       0x8097F0B8u /* (daWakiPukuPuku_c's data, by use) */
#define WAP_PROFILE         0x8097EF30u /* the profile AC_WAKI_PUKUPUKU (its build first) and the unit's data after it */
#define WAP_RO_BCB0         0x8093BCB0u /* (daWakiPukuPuku_c's rodata, by use) */
#define WAP_SID_NORMALWAKI  0x8099F878u /* daWakiPukuPuku_c StateID_NormalWaki (sFStateID_c, its static init) */
#define WAP_SID_SEARCHWAKI  0x8099F8B8u /* daWakiPukuPuku_c StateID_SearchWaki (sFStateID_c, its static init) */
#define WAP_VTABLE          0x8097EF40u /* daWakiPukuPuku_c's vtable */
#define WA_BSS_F538         0x8099F538u /* (daWakiAnkoh_c's bss, by use) */
#define WA_DATA_E414        0x8097E414u /* (daWakiAnkoh_c's data, by use) */
#define WA_PROFILE          0x8097E260u /* the profile WAKI_ANKOH (its build first) and the unit's data after it */
#define WA_RO_BA38          0x8093BA38u /* (daWakiAnkoh_c's rodata, by use) */
#define WA_SID_READY        0x8099F548u /* daWakiAnkoh_c StateID_Ready (sFStateID_c, its static init) */
#define WA_SID_WAIT         0x8099F5C8u /* daWakiAnkoh_c StateID_Wait (sFStateID_c, its static init) */
#define WA_SID_WAKI         0x8099F588u /* daWakiAnkoh_c StateID_Waki (sFStateID_c, its static init) */
#define WA_VTABLE           0x8097E270u /* daWakiAnkoh_c's vtable */
#define WF_BSS_F5F8         0x8099F5F8u /* (daWakiFire_c's bss, by use) */
#define WF_DATA_E578        0x8097E578u /* (daWakiFire_c's data, by use) */
#define WF_PROFILE          0x8097E448u /* the profile WAKI_FIRE (its build first) and the unit's data after it */
#define WF_SID_WAKI         0x8099F608u /* daWakiFire_c StateID_Waki (sFStateID_c, its static init) */
#define WF_VTABLE           0x8097E458u /* daWakiFire_c's vtable */
#define WIAW_BSS_F678       0x8099F678u /* (daWakiIceAshibaWater_c's bss, by use) */
#define WIAW_VTABLE         0x8097E69Cu /* daWakiIceAshibaWater_c's vtable */
#define WIA_BSS_F638        0x8099F638u /* (daWakiIceAshiba_c's bss, by use) */
#define WIA_VTABLE          0x8097E5BCu /* daWakiIceAshiba_c's vtable */
#define WKF_BSS_F6E8        0x8099F6E8u /* (daWakiKokoopaFire_c's bss, by use) */
#define WKF_DATA_E9C4       0x8097E9C4u /* (daWakiKokoopaFire_c's data, by use) */
#define WKF_DATA_EB10       0x8097EB10u /* (daWakiKokoopaFire_c's data, by use) */
#define WKF_PROFILE         0x8097E9B8u /* the profile WAKI_KOKOOPA_FIRE (its build first) and the unit's data after it */
#define WKF_RO_BB90         0x8093BB90u /* (daWakiKokoopaFire_c's rodata, by use) */
#define WKF_RO_BB98         0x8093BB98u /* (daWakiKokoopaFire_c's rodata, by use) */
#define WKF_RO_BBD0         0x8093BBD0u /* (daWakiKokoopaFire_c's rodata, by use) */
#define WKF_SID_WAKI        0x8099F6F8u /* daWakiKokoopaFire_c StateID_Waki (sFStateID_c, its static init) */
#define WKF_VTABLE          0x8097E9E8u /* daWakiKokoopaFire_c's vtable */
#define WK_RO_BB30          0x8093BB30u /* (daWakiKeronpa_c's rodata, by use) */
#define WK_VTABLE           0x8097E77Cu /* daWakiKeronpa_c's vtable */
#define WP_BSS_F7A8         0x8099F7A8u /* (daWakiParabom_c's bss, by use) */
#define WP_DATA_EEFC        0x8097EEFCu /* (daWakiParabom_c's data, by use) */
#define WP_PROFILE          0x8097ED40u /* the profile WAKI_PARABOM (its build first) and the unit's data after it */
#define WP_RO_BC78          0x8093BC78u /* (daWakiParabom_c's rodata, by use) */
#define WP_SID_READY        0x8099F7B8u /* daWakiParabom_c StateID_Ready (sFStateID_c, its static init) */
#define WP_SID_WAIT         0x8099F838u /* daWakiParabom_c StateID_Wait (sFStateID_c, its static init) */
#define WP_SID_WAKI         0x8099F7F8u /* daWakiParabom_c StateID_Waki (sFStateID_c, its static init) */
#define WP_VTABLE           0x8097ED50u /* daWakiParabom_c's vtable */
#define WSM_BSS_F8E8        0x8099F8E8u /* (daWakiSearchMagKiller_c's bss, by use) */
#define WSM_DATA_F22C       0x8097F22Cu /* (daWakiSearchMagKiller_c's data, by use) */
#define WSM_PROFILE         0x8097F0F0u /* the profile AC_WAKI_SEARCH_MAGKILLER (its build first) and the unit's data after it */
#define WSM_SID_WAIT        0x8099F8F8u /* daWakiSearchMagKiller_c StateID_Wait (sFStateID_c, its static init) */
#define WSM_VTABLE          0x8097F100u /* daWakiSearchMagKiller_c's vtable */
#define WSP_BSS_F928        0x8099F928u /* (daWakiSlipPenguin2_c's bss, by use) */
#define WSP_DATA_F270       0x8097F270u /* (daWakiSlipPenguin2_c's data, by use) */
#define WSP_VTABLE          0x8097F280u /* daWakiSlipPenguin2_c's vtable */
#define WT_BSS_F930         0x8099F930u /* (daWakiTobiPuku_c's bss, by use) */
#define WT_DATA_F494        0x8097F494u /* (daWakiTobiPuku_c's data, by use) */
#define WT_PROFILE          0x8097F358u /* the profile AC_WAKI_TOBIPUKU (its build first) and the unit's data after it */
#define WT_RO_BCF8          0x8093BCF8u /* (daWakiTobiPuku_c's rodata, by use) */
#define WT_SID_NORMALWAKI   0x8099F940u /* daWakiTobiPuku_c StateID_NormalWaki (sFStateID_c, its static init) */
#define WT_VTABLE           0x8097F368u /* daWakiTobiPuku_c's vtable */

/* 0x808AC630: the profile's build (TAG_SCROLL): new daTagScroll_c, its constructor inlined (the vtable 0x8097CC64) */
static void ts_build(GM_CTX) {
    I2_FN(0x808AC630u);
    R(3) = 928;
    BL(0x808AC648u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808AC658u, hle___ct__13dStageActor_cFv);
        R(3) = TS_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808AC680: daTagScroll_c::create (vtable 0x8097CC64 + 0x8) */
static void ts_create(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 920), R(0));
    R(3) = 1;
}

/* 0x808AC690: daTagScroll_c::execute (vtable 0x8097CC64 + 0x20) */
static void ts_execute(GM_CTX) {
    I2_FN(0x808AC690u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = sp + 8;
    NV_R(30, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + 920));
    st16(base, sp + 8, R(0));
    NV_R(31, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x808AC6D0u, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = 0x80940000u;
    LFS(0, F_12_5);
    R(3) = 1;
    FS(0, F(0) * F(1));
    STFS(R(31) + 124, 0);
    R(4) = ld16(base, (R(30) + 920));
    R(0) = R(4) + 100;
    st16(base, (R(30) + 920), R(0));
}

/* 0x808AC710: daTagScroll_c::doDelete (vtable 0x8097CC64 + 0x14) */
static void ts_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808AC720: daTagScroll_c::dtor (vtable 0x8097CC64 + 0x48) */
static void ts_dtor(GM_CTX) {
    I2_FN(0x808AC720u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808AC74Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808AC75Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808AC780: the profile's build (TAG_THUNDER): new daTagThunder_c, its constructor inlined (the vtable 0x8097CD44) */
static void tt_build(GM_CTX) {
    I2_FN(0x808AC780u);
    R(3) = 920;
    BL(0x808AC798u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808AC7A8u, hle___ct__13dStageActor_cFv);
        R(3) = TT_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808AC7D0: daTagThunder_c::create (vtable 0x8097CD44 + 0x8) */
static void tt_create(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = R(0) & 0xFu;
    R(0) = rotl32(R(0), 28) & 0xFu;
    R(4) = ((int32_t)R(4) * 60);
    st16(base, (R(3) + 914), R(4));
    R(0) = ((int32_t)R(0) * 60);
    st16(base, (R(3) + 916), R(0));
    R(3) = 1;
}

/* 0x808AC800: daTagThunder_c::execute (vtable 0x8097CD44 + 0x20) */
static void tt_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x808AC810: daTagThunder_c::doDelete (vtable 0x8097CD44 + 0x14) */
static void tt_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808AC820: daTagThunder_c::dtor (vtable 0x8097CD44 + 0x48) */
static void tt_dtor(GM_CTX) {
    I2_FN(0x808AC820u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808AC84Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808AC85Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808AC880: the profile's build (TAG_WATER): new daTagWater_c, its constructor inlined (the vtable 0x8097CE24) */
static void tw_build(GM_CTX) {
    I2_FN(0x808AC880u);
    R(3) = 920;
    BL(0x808AC898u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808AC8A8u, hle___ct__13dStageActor_cFv);
        R(3) = TW_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808AC8D0: daTagWater_c::create (vtable 0x8097CE24 + 0x8) */
static void tw_create(GM_CTX) {
    GM_FN(0x808AC8D0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = 0x43300000u;
    R(7) = 0x80940000u;
    R(5) = 0x80940000u;
    R(8) = gm_u32(R(3) + FB_PARAM);
    R(3) = 0x80940000u;
    gm_set_u32(sp + 8, R(6));
    R(0) = rotl32(R(8), 4) & 0xFu;
    R(4) = rotl32(R(8), 8) & 0xFu;
    gm_set_u32(sp + 12, R(0));
    R(0) = R(8) & 0x1u;
    CR0(ctx, R(0));
    { uint32_t ea_ = (R(7) - 19072); FU(4) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(4));
    FS(3, F(0) - F(4));
    LFS(2, R(5) - 19080);
    gm_set_u32(sp + 16, R(6));
    LFS(0, R(3) - 19076);
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    FS(2, F(2) * F(3));
    FS(1, F(1) - F(4));
    FS(0, F(0) * F(1));
    FS(0, F(2) - F(0));
    if (!CR_BIT(ctx, 2)) {
        FU(0) = FU(0) ^ 0x8000000000000000ull;
    }
    R(4) = 0x80430000u;
    R(3) = 2;
    R(4) = gm_u32(R(4) - 24320);
    STFS(R(4) + 2240, 0);
}

/* 0x808AC950: daTagWater_c::dtor (vtable 0x8097CE24 + 0x48) */
static void tw_dtor(GM_CTX) {
    I2_FN(0x808AC950u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808AC97Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808AC98Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808AC9B0: the profile's build (TAG_WIND): new daTagWind_c, its constructor inlined (the vtable 0x8097CF04) */
static void ta_build(GM_CTX) {
    I2_FN(0x808AC9B0u);
    R(3) = 952;
    BL(0x808AC9C8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808AC9D8u, hle___ct__13dStageActor_cFv);
        R(3) = TA_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808ACA00: daTagWind_c::create (vtable 0x8097CF04 + 0x8) */
static void ta_create(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(7) = TA_RO_B588;
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    int skip_1 = 0;
    int skip_2 = 0;
    int skip_3 = 0;
    int skip_4 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            if (CMPS(R(0), 2) == 0) {
                skip_2 = 1;
            }
            if (!skip_2) {
                if (CMPS(R(0), 3) == 0) {
                    skip_3 = 1;
                }
                if (!skip_3) {
                    skip_4 = 1;
                }
            }
        }
    }
    if (!skip_4) {
        if (!skip_3) {
            if (!skip_2) {
                if (!skip_1) {
                    LFS(0, R(7) + 0);
                    STFS(R(3) + 920, 0);
                    skip_4 = 1;
                }
                if (!skip_4) {
                    LFS(0, R(7) + 4);
                    STFS(R(3) + 920, 0);
                    skip_4 = 1;
                }
            }
            if (!skip_4) {
                LFS(0, R(7) + 8);
                STFS(R(3) + 920, 0);
                skip_4 = 1;
            }
        }
        if (!skip_4) {
            LFS(0, R(7) + 12);
            STFS(R(3) + 920, 0);
        }
    }
    R(6) = gm_u32(R(3) + 4);
    LFS(0, R(3) + 920);
    R(0) = rotl32(R(6), 4) & 0xFu;
    R(4) = rotl32(R(6), 8) & 0xFu;
    R(5) = ((int32_t)R(0) * 60);
    STFS(R(3) + 916, 0);
    R(0) = rotl32(R(6), 12) & 0x1u;
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 936, R(5));
    R(0) = ((int32_t)R(4) * 60);
    gm_set_u32(R(3) + 940, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(7) + 12);
        STFS(R(3) + 928, 0);
    } else {
        LFS(0, R(7) + 16);
        STFS(R(3) + 928, 0);
    }
    R(0) = gm_u32(R(3) + 936);
    R(5) = 1;
    LFS(0, R(7) + 12);
    R(4) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(3) + 944, R(5));
    gm_set_u32(R(3) + 948, R(4));
    STFS(R(3) + 924, 0);
    if (!CR_BIT(ctx, 1)) {
        LFS(0, R(7) + 20);
        STFS(R(3) + 924, 0);
    }
    R(3) = 1;
}

/* 0x808ACAD0: daTagWind_c::execute (vtable 0x8097CF04 + 0x20) */
static void ta_execute(GM_CTX) {
    I2_FN(0x808ACAD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, TA_RO_B588);
    R(0) = gm_u32(R(3) + 936);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_7 = 0;
    if (CR_BIT(ctx, 1)) {
        R(6) = gm_u32(R(3) + 940);
        if (CMPS(R(6), 0) > 0) {
            R(5) = gm_u32(R(3) + 944);
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            int skip_5 = 0;
            int skip_6 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(5), 1) == 0) {
                    skip_5 = 1;
                }
                if (!skip_5) {
                    if (CMPS(R(5), 2) == 0) {
                        skip_6 = 1;
                    }
                    if (!skip_6) {
                        skip_7 = 1;
                    }
                }
            }
            if (!skip_7) {
                if (!skip_6) {
                    if (!skip_5) {
                        R(4) = gm_u32(R(3) + 948);
                        if (CMPS(R(4), 180) > 0) {
                            R(0) = R(5) + 1;
                            R(4) = 0;
                            gm_set_u32(R(3) + 948, R(4));
                            gm_set_u32(R(3) + 944, R(0));
                        } else {
                            R(0) = R(4) + 1;
                            gm_set_u32(R(3) + 948, R(0));
                        }
                        LFS(0, R(3) + 920);
                        R(3) = R(3) + 924;
                        LFS(1, R(30) + 12);
                        LFS(3, R(30) + 0);
                        FS(0, F(1) / F(0));
                        LFS(2, R(30) + 24);
                        LFS(4, R(30) + 28);
                        FS(1, F(3) * F(0));
                        BL(0x808ACB74u, hle_fn_8015F140);
                    } else {
                        R(4) = gm_u32(R(3) + 948);
                        if (CMPS(R(4), R(0)) > 0) {
                            R(0) = R(5) + 1;
                            R(4) = 0;
                            gm_set_u32(R(3) + 948, R(4));
                            gm_set_u32(R(3) + 944, R(0));
                        } else {
                            R(0) = R(4) + 1;
                            gm_set_u32(R(3) + 948, R(0));
                        }
                        LFS(1, R(30) + 12);
                        R(3) = R(3) + 924;
                        LFS(2, R(30) + 32);
                        LFS(3, R(30) + 28);
                        LFS(4, R(30) + 36);
                        BL(0x808ACBB8u, hle_fn_8015F140);
                    }
                } else {
                    R(4) = gm_u32(R(3) + 948);
                    if (CMPS(R(4), R(6)) > 0) {
                        R(0) = 0;
                        gm_set_u32(R(3) + 948, R(0));
                        gm_set_u32(R(3) + 944, R(0));
                    } else {
                        R(0) = R(4) + 1;
                        gm_set_u32(R(3) + 948, R(0));
                    }
                    LFS(1, R(30) + 20);
                    R(3) = R(3) + 924;
                    LFS(2, R(30) + 32);
                    LFS(3, R(30) + 28);
                    LFS(4, R(30) + 36);
                    BL(0x808ACBF8u, hle_fn_8015F140);
                }
            }
        }
    }
    LFS(1, R(30) + 40);
    R(3) = 0x80430000u;
    LFS(0, R(31) + 920);
    R(4) = 779;
    R(3) = gm_u32(R(3) - 25244);
    R(6) = 0;
    FS(1, F(1) * F(0));
    LFS(0, R(31) + 924);
    R(12) = gm_u32(R(3) + 0);
    FS(0, F(1) * F(0));
    R(12) = gm_u32(R(12) + 44);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    R(5) = (int16_t)R(0);
    ctx->ctr = R(12);
    { ctx->lr = 0x808ACC3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + 920);
    R(3) = 1;
    LFS(1, R(31) + 924);
    LFS(0, R(31) + 928);
    FS(1, F(2) * F(1));
    FS(0, F(0) * F(1));
    STFS(R(31) + 916, 0);
}

/* 0x808ACC70: daTagWind_c::doDelete (vtable 0x8097CF04 + 0x14) */
static void ta_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808ACC80: daTagWind_c::dtor (vtable 0x8097CF04 + 0x48) */
static void ta_dtor(GM_CTX) {
    I2_FN(0x808ACC80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808ACCACu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808ACCBCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808ACCE0: the profile's build (TARZAN_ROPE): new daTarzanRope_c, its constructor inlined (the vtable 0x8097CFE4) */
static void tr_build(GM_CTX) {
    I2_FN(0x808ACCE0u);
    R(3) = 920;
    BL(0x808ACCF8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808ACD08u, hle___ct__13dStageActor_cFv);
        R(3) = TR_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808ACD30: daTarzanRope_c::create (vtable 0x8097CFE4 + 0x8) */
static void tr_create(GM_CTX) {
    R(3) = 2;
}

/* 0x808ACD40: daTarzanRope_c::dtor (vtable 0x8097CFE4 + 0x48) */
static void tr_dtor(GM_CTX) {
    I2_FN(0x808ACD40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808ACD6Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808ACD7Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808ACDA0: the profile's build (TARZAN_TSUTA): new daTarzanTsuta_c, its constructor inlined (the vtable 0x8097D168) */
static void tat_build(GM_CTX) {
    I2_FN(0x808ACDA0u);
    R(3) = 2032;
    BL(0x808ACDBCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808ACDCCu, hle___ct__13dStageActor_cFv);
        R(3) = TAT_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(4) = TAT_DATA_D240;
        gm_set_u32(R(31) + 916, R(4));
        R(3) = R(31) + 924;
        gm_set_u32(R(31) + 920, R(31));
        BL(0x808ACDF0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 952, R(0));
        R(3) = R(31) + 956;
        BL(0x808ACE00u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1020);
        R(3) = TAT_DATA_5110;
        gm_set_u32(R(31) + 1020, R(3));
        R(3) = R(30);
        BL(0x808ACE18u, fn_800D2390);
        R(3) = TAT_DATA_5100;
        gm_set_u32(R(30) + 0, R(3));
        R(3) = R(31) + 1728;
        R(4) = D_807BAE10;
        R(5) = D_8076F3D0;
        R(6) = 8;
        R(7) = 17;
        BL(0x808ACE44u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x808ACE60: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8097D240) (by use) */
static void tat_stateIfD240_dtor(GM_CTX) {
    I2_FN(0x808ACE60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808ACE88u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808ACEA0: not read further (by use): calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, PSMTXCopy_801C0500, applyRotationZ__4mMtxFPs; fields + 4 */
static void tat_acea0(GM_CTX) {
    I2_FN(0x808ACEA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(25, R(3));
    NV_R(24, R(5));
    R(3) = R(6);
    BL(0x808ACEC4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(4) = gm_u32(R(25) + 4);
    NV_R(29, TAT_RO_B5B8);
    NV_R(30, gm_u32(R(3) + 8));
    NV_R(31, R(3));
    NV_R(27, R(4) + 1868);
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
        BL(0x808ACF08u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            { uint32_t a_ = sp; R(4) = a_ + 0x10u; ctx->xer_ca = R(4) < a_; }
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(24) + 0);
                BL(0x808ACF20u, PSMTXCopy_801C0500);
            }
            st16(base, sp + 8, R(25));
            R(3) = sp + 16;
            R(4) = sp + 8;
            BL(0x808ACF30u, hle_applyRotationZ__4mMtxFPs);
            R(4) = gm_u32(R(24) + 0);
            R(3) = sp + 16;
            BL(0x808ACF3Cu, PSMTXCopy_801C0500);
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

/* 0x808ACF70: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void tat_createModel_cf70(GM_CTX) {
    I2_FN(0x808ACF70u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 924;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808ACFA4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = TAT_DATA_D144;
    R(4) = R(31) - 11940;
    R(3) = R(3) + 4;
    BL(0x808ACFC4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 952, R(3));
    R(3) = R(30) + 952;
    R(4) = R(31) - 11940;
    BL(0x808ACFD4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 956;
    R(4) = sp + 8;
    R(5) = R(30) + 924;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808ACFF4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 956;
    BL(0x808ACFFCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 924;
    BL(0x808AD004u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808AD020: not read further (by use): no calls */
static void tat_ad020(GM_CTX) {
    R(4) = R(3) + 48;
    R(0) = -1;
    for (;;) {
        gm_set_u8(R(3) + 10, (uint8_t)R(0));
        gm_set_u8(R(3) + 11, (uint8_t)R(0));
        R(3) = R(3) + 12;
        if (CMPU(R(3), R(4)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AD040: not read further (by use): no calls; fields + 10 */
static void tat_ad040(GM_CTX) {
    R(4) = R(3) + 48;
    R(0) = -1;
    for (;;) {
        R(5) = gm_u8(R(3) + 10);
        gm_set_u8(R(3) + 10, (uint8_t)R(0));
        R(5) = (int8_t)R(5);
        gm_set_u8(R(3) + 11, (uint8_t)R(5));
        R(3) = R(3) + 12;
        if (CMPU(R(3), R(4)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AD070: not read further (by use): calls tat_ad040, getAngle__5dPc_cCFv; fields + 1036 */
static void tat_ad070(GM_CTX) {
    I2_FN(0x808AD070u);
    NV_R(30, R(3));
    NV_R(29, R(4));
    R(3) = R(29);
    BL(0x808AD098u, hle_fn_2_13F890);
    NV_R(31, gm_u32(R(30) + 1036));
    if (CMPS(R(31), 0) != 0) {
        for (;;) {
            if (CMPS(R(31), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(31) + 4);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(3) + 908);
                if (CMPU(R(0), 0x1u) == 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808AD0D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = gm_u8(R(3) + 0);
                    R(4) = (int8_t)R(4);
                    if (CMPU(R(4), 0x4u) < 0) {
                        R(0) = ((int32_t)R(4) * 12);
                        R(3) = R(31);
                        NV_R(30, R(29) + R(0));
                        gm_set_u8(R(30) + 10, (uint8_t)R(4));
                        LFS(0, R(31) + 28);
                        STFS(R(29) + R(0), 0);
                        LFS(0, R(31) + 36);
                        STFS(R(30) + 4, 0);
                        BL(0x808AD104u, hle_getAngle__5dPc_cCFv);
                        st16(base, (R(30) + 8), R(3));
                    }
                }
            }
            NV_R(31, gm_u32(R(31) + 8));
        }
    }
}

/* 0x808AD130: not read further (by use): calls hle_fn_800DF860 */
static void tat_ad130(GM_CTX) {
    I2_FN(0x808AD130u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80940000u;
    NV_R(28, R(3) + 1152);
    LFS(31, F_0);
    NV_R(27, R(3) + 1664);
    NV_R(30, 0);
    NV_R(31, -1);
    NV_R(29, 32);
    for (;;) {
        gm_set_u32(sp + 8, R(29));
        R(3) = R(28);
        R(4) = 64;
        R(5) = 512;
        R(6) = 1;
        R(7) = 512;
        R(8) = 0;
        R(9) = 64;
        R(10) = 8;
        BL(0x808AD190u, hle_fn_800DF860);
        STFS(R(28) + 20, 31);
        STFS(R(28) + 24, 31);
        gm_set_u8(R(28) + 28, (uint8_t)R(30));
        gm_set_u8(R(28) + 29, (uint8_t)R(31));
        NV_R(28, R(28) + 32);
        if (CMPU(R(28), R(27)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x808AD1D0: not read further (by use): no calls */
static void tat_ad1d0(GM_CTX) {
    R(5) = R(3) + 1152;
    R(6) = R(3) + 1664;
    R(0) = -1;
    for (;;) {
        R(7) = gm_u8(R(5) + 29);
        R(7) = (int8_t)R(7);
        if (CMPU(R(7), 0x4u) < 0) {
            R(4) = ((int32_t)R(7) * 12);
            R(4) = R(3) + R(4);
            R(4) = gm_u8(R(4) + 1114);
            R(4) = (int8_t)R(4);
            if (CMPS(R(7), R(4)) != 0) {
                gm_set_u8(R(5) + 29, (uint8_t)R(0));
            }
        }
        R(5) = R(5) + 32;
        if (CMPU(R(5), R(6)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AD220: not read further (by use): calls hle_fn_800DF860 */
static void tat_ad220(GM_CTX) {
    I2_FN(0x808AD220u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(31, F_128);
    NV_R(26, R(3));
    LFS(30, F_0);
    NV_R(29, R(3) + 1104);
    NV_R(28, R(3) + 1152);
    NV_R(30, 1);
    NV_R(31, 32);
    for (;;) {
        R(3) = gm_u8(R(29) + 10);
        R(3) = (int8_t)R(3);
        if (CMPU(R(3), 0x4u) < 0) {
            R(0) = gm_u8(R(29) + 11);
            R(0) = (int8_t)R(0);
            if (CMPS(R(3), R(0)) != 0) {
                NV_R(27, R(26) + 1152);
                R(4) = R(26) + 1664;
                for (;;) {
                    R(0) = gm_u8(R(27) + 28);
                    if (CMPS(R(0), 0) == 0) {
                        gm_set_u8(R(27) + 28, (uint8_t)R(30));
                        gm_set_u8(R(27) + 29, (uint8_t)R(3));
                        LFS(0, R(29) + 4);
                        FS(0, F(0) * F(31));
                        FS(0, F(0) + F(30));
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
                        R(4) = gm_u32(sp + 20);
                        R(3) = (int16_t)R(4);
                        CR0(ctx, R(3));
                        R(0) = R(4) + 64;
                        R(9) = (int16_t)R(0);
                        if (CR_BIT(ctx, 0)) {
                            R(0) = R(4) - 64;
                            R(9) = (int16_t)R(0);
                        }
                        gm_set_u32(sp + 8, R(31));
                        R(3) = R(27);
                        R(4) = 64;
                        R(5) = 512;
                        R(8) = (int16_t)ld16(base, (R(29) + 8));
                        R(6) = 1;
                        R(7) = 512;
                        R(10) = 8;
                        BL(0x808AD2F8u, hle_fn_800DF860);
                        LFS(0, R(29) + 0);
                        STFS(R(27) + 20, 0);
                        STFS(R(27) + 24, 0);
                        break;
                    }
                    NV_R(27, R(27) + 32);
                    if (CMPU(R(27), R(4)) >= 0) break;
                    GM_LOOP();
                }
            }
        }
        NV_R(29, R(29) + 12);
        if (CMPU(R(29), R(28)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x808AD350: not read further (by use): no calls */
static void tat_ad350(GM_CTX) {
    R(4) = R(3) + 1152;
    R(0) = R(3) + 1664;
    for (;;) {
        LFS(0, R(4) + 20);
        STFS(R(4) + 24, 0);
        R(4) = R(4) + 32;
        if (CMPU(R(4), R(0)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AD370: not read further (by use): no calls; fields + 1084, + 1086, + 1088, + 1090, + 1092, + 1094, + 1096, + 1098 */
static void tat_ad370(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_2);
    R(5) = R(3) + 1152;
    LFS(0, F_0);
    R(6) = R(3) + 1664;
    R(0) = 0;
    for (;;) {
        R(4) = gm_u8(R(5) + 28);
        if (CMPS(R(4), 0) != 0) {
            R(4) = gm_u8(R(5) + 29);
            LFS(2, R(5) + 20);
            R(4) = (int8_t)R(4);
            cr_cmp_u(ctx, 0, R(4), 0x4u);
            int skip_8 = 0;
            if (!CR_BIT(ctx, 0)) {
                skip_8 = 1;
            }
            int skip_9 = 0;
            if (!skip_8) {
                R(4) = ((int32_t)R(4) * 12);
                R(4) = R(3) + R(4);
                LFS(3, R(4) + 1104);
                cr_fcmp(ctx, 0, F(2), F(3));
                if (CR_BIT(ctx, 0)) {
                    FS(2, F(2) + F(1));
                    cr_fcmp(ctx, 0, F(2), F(3));
                    if (!CR_BIT(ctx, 1)) {
                        skip_9 = 1;
                    }
                    if (!skip_9) {
                        FU(2) = FU(3);
                        skip_9 = 1;
                    }
                }
                if (!skip_9) {
                    FS(2, F(2) - F(1));
                    cr_fcmp(ctx, 0, F(2), F(3));
                    if (!CR_BIT(ctx, 0)) {
                        skip_9 = 1;
                    }
                    if (!skip_9) {
                        FU(2) = FU(3);
                        skip_9 = 1;
                    }
                }
            }
            if (!skip_9) {
                FS(2, F(2) - F(1));
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(4) = (int16_t)ld16(base, (R(5) + 0));
                    st16(base, (R(3) + 1084), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 2));
                    st16(base, (R(3) + 1086), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 4));
                    st16(base, (R(3) + 1088), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 6));
                    st16(base, (R(3) + 1090), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 8));
                    st16(base, (R(3) + 1092), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 10));
                    st16(base, (R(3) + 1094), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 12));
                    st16(base, (R(3) + 1096), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 14));
                    st16(base, (R(3) + 1098), R(4));
                    R(4) = gm_u32(R(5) + 16);
                    gm_set_u32(R(3) + 1100, R(4));
                    gm_set_u8(R(5) + 28, (uint8_t)R(0));
                }
            }
            STFS(R(5) + 20, 2);
        }
        R(5) = R(5) + 32;
        if (CMPU(R(5), R(6)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AD460: not read further (by use): no calls */
static void tat_ad460(GM_CTX) {
    GM_FN(0x808AD460u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = R(3) + 1152;
    R(5) = R(3) + 1664;
    R(7) = sp + 8;
    for (;;) {
        R(0) = gm_u8(R(4) + 28);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(4) + 29);
            R(0) = (int8_t)R(0);
            if (CMPU(R(0), 0x4u) >= 0) {
                R(6) = R(3) + 1152;
                R(8) = R(3) + 1664;
                for (;;) {
                    if (CMPU(R(6), R(4)) != 0) {
                        R(0) = gm_u8(R(6) + 28);
                        if (CMPS(R(0), 0) != 0) {
                            LFS(1, R(4) + 24);
                            LFS(0, R(6) + 24);
                            if (wm_fge(GM_PASS, 1, 0)) {
                                LFS(1, R(4) + 20);
                                LFS(0, R(6) + 20);
                                if (wm_fle(GM_PASS, 1, 0)) {
                                    gm_set_u32(R(7) + 0, R(4));
                                    R(7) = R(7) + 4;
                                    break;
                                }
                            }
                        }
                    }
                    R(6) = R(6) + 32;
                    if (CMPU(R(6), R(8)) >= 0) break;
                    GM_LOOP();
                }
            }
        }
        R(4) = R(4) + 32;
        if (CMPU(R(4), R(5)) >= 0) break;
        GM_LOOP();
    }
    R(8) = sp + 8;
    cr_cmp_u(ctx, 1, R(8), R(7));
    if (!CR_BIT(ctx, 4)) {
        return;
    }
    R(5) = R(7) - R(8);
    R(3) = R(7) - 32;
    R(6) = R(5) + 3;
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (v_ >> 2); }
    { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    if (CMPS(R(0), 8) > 0) {
        R(4) = 0;
        if (!CR_BIT(ctx, 5)) {
            R(0) = R(5) & 0x80000000u;
            CR0(ctx, R(0));
            R(5) = 1;
            if (CR_BIT(ctx, 2)) {
                R(0) = R(6) & 0x80000000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = 0;
                }
            }
            if (CMPS(R(5), 0) != 0) {
                R(4) = 1;
            }
        }
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(3) + 31;
            R(4) = 0;
            R(0) = R(0) - R(8);
            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
            ctx->ctr = R(0);
            if (CMPU(R(8), R(3)) < 0) {
                for (;;) {
                    R(3) = gm_u32(R(8) + 0);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 4);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 8);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 12);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 16);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 20);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 24);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 28);
                    R(8) = R(8) + 32;
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
    }
    R(0) = R(7) + 3;
    R(4) = 0;
    R(0) = R(0) - R(8);
    R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
    ctx->ctr = R(0);
    if (CMPU(R(8), R(7)) < 0) {
        for (;;) {
            R(3) = gm_u32(R(8) + 0);
            R(8) = R(8) + 4;
            gm_set_u8(R(3) + 28, (uint8_t)R(4));
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
}

/* 0x808AD5F0: not read further (by use): calls hle_fn_800DF890 */
static void tat_ad5f0(GM_CTX) {
    I2_FN(0x808AD5F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    R(0) = 0x43300000u;
    R(6) = 0x80430000u;
    gm_set_u32(sp + 8, R(0));
    NV_R(26, R(3) + 1152);
    NV_R(28, gm_u32(GAMEKEY_P));
    NV_R(27, R(3) + 1664);
    gm_set_u32(sp + 16, R(0));
    NV_R(31, 4);
    { uint32_t ea_ = (R(5) - 18856); FU(30) = ld64(base, ea_); }
    NV_R(29, 512);
    LFS(31, R(4) - 18864);
    NV_R(30, 1);
    NV_R(25, 0);
    for (;;) {
        R(0) = gm_u8(R(26) + 28);
        if (CMPS(R(0), 0) != 0) {
            st16(base, (R(26) + 4), R(29));
            st16(base, (R(26) + 8), R(29));
            st16(base, (R(26) + 6), R(30));
            R(0) = gm_u8(R(26) + 29);
            R(0) = (int8_t)R(0);
            if (CMPU(R(0), 0x4u) < 0) {
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(28) + R(0);
                R(3) = gm_u32(R(3) + 4);
                R(3) = gm_u32(R(3) + 20);
                R(0) = R(3) & 0x8u;
                CR0(ctx, R(0));
                int skip_10 = 0;
                if (CR_BIT(ctx, 2)) {
                    skip_10 = 1;
                }
                if (!skip_10) {
                    R(0) = (int16_t)ld16(base, (R(26) + 0));
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(0));
                    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                    FS(0, F(0) - F(30));
                    cr_fcmp(ctx, 0, F(0), F(31));
                    if (CR_BIT(ctx, 1)) {
                        st16(base, (R(26) + 6), R(31));
                    } else {
                        R(0) = (int16_t)ld16(base, (R(26) + 2));
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(sp + 20, R(0));
                        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                        FS(0, F(0) - F(30));
                        cr_fcmp(ctx, 0, F(0), F(31));
                        if (CR_BIT(ctx, 1)) {
                            R(3) = (int16_t)ld16(base, (R(26) + 0));
                            R(0) = R(3) - 8;
                            st16(base, (R(26) + 0), R(0));
                        }
                    }
                } else {
                    R(0) = R(3) & 0x4u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = (int16_t)ld16(base, (R(26) + 0));
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(sp + 12, R(0));
                        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                        FS(0, F(0) - F(30));
                        cr_fcmp(ctx, 0, F(0), F(31));
                        if (CR_BIT(ctx, 0)) {
                            st16(base, (R(26) + 6), R(31));
                        } else {
                            R(0) = (int16_t)ld16(base, (R(26) + 2));
                            R(0) = R(0) ^ 0x80000000u;
                            gm_set_u32(sp + 20, R(0));
                            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                            FS(0, F(0) - F(30));
                            cr_fcmp(ctx, 0, F(0), F(31));
                            if (CR_BIT(ctx, 0)) {
                                R(3) = (int16_t)ld16(base, (R(26) + 0));
                                R(0) = R(3) + 8;
                                st16(base, (R(26) + 0), R(0));
                            }
                        }
                    }
                }
            }
            NV_R(24, (int16_t)ld16(base, (R(26) + 2)));
            cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
            int skip_11 = 0;
            if (CR_BIT(ctx, 0)) {
                R(0) = (int16_t)ld16(base, (R(26) + 0));
                if (CMPS(R(0), 0) < 0) {
                    skip_11 = 1;
                }
                if (!skip_11) {
                    st16(base, (R(26) + 6), R(25));
                    skip_11 = 1;
                }
            }
            if (!skip_11) {
                R(0) = (int16_t)ld16(base, (R(26) + 0));
                if (CMPS(R(0), 0) <= 0) {
                    st16(base, (R(26) + 6), R(25));
                }
            }
            R(3) = R(26);
            BL(0x808AD76Cu, hle_fn_800DF890);
            if (CMPS(R(24), 0) <= 0) {
                R(0) = (int16_t)R(3);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(3) = (int16_t)ld16(base, (R(26) + 0));
                    R(0) = (int16_t)ld16(base, (R(26) + 14));
                    if (CMPS(R(3), R(0)) < 0) {
                        R(0) = (int16_t)ld16(base, (R(26) + 14));
                        st16(base, (R(26) + 0), R(0));
                    }
                }
            } else {
                R(0) = (int16_t)R(3);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 1)) {
                    R(3) = (int16_t)ld16(base, (R(26) + 14));
                    R(0) = (int16_t)ld16(base, (R(26) + 0));
                    R(3) = (uint32_t)-(int32_t)R(3);
                    if (CMPS(R(0), R(3)) > 0) {
                        st16(base, (R(26) + 0), R(3));
                    }
                }
            }
        }
        NV_R(26, R(26) + 32);
        if (CMPU(R(26), R(27)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x808AD7F0: not read further (by use): no calls; fields + 1072, + 1074, + 1076, + 1078 */
static void tat_ad7f0(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1072), R(0));
    R(6) = R(3) + 1152;
    R(7) = R(3) + 1664;
    st16(base, (R(3) + 1074), R(0));
    st16(base, (R(3) + 1076), R(0));
    st16(base, (R(3) + 1078), R(0));
    for (;;) {
        R(0) = gm_u8(R(6) + 28);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(6) + 29);
            R(0) = (int8_t)R(0);
            if (CMPU(R(0), 0x4u) < 0) {
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(5) = (int16_t)ld16(base, (R(6) + 0));
                R(4) = R(3) + R(0);
                st16(base, (R(4) + 1072), R(5));
            }
        }
        R(6) = R(6) + 32;
        if (CMPU(R(6), R(7)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AD850: not read further (by use): calls tat_ad1d0, tat_ad220, tat_ad350, tat_ad370, tat_ad460, tat_ad8e0 .. */
static void tat_ad850(GM_CTX) {
    I2_FN(0x808AD850u);
    NV_R(30, R(3));
    BL(0x808AD86Cu, hle_fn_2_13FA20);
    R(3) = R(30);
    BL(0x808AD874u, hle_fn_2_13FA70);
    R(3) = R(30);
    BL(0x808AD87Cu, hle_fn_2_13FBA0);
    R(3) = R(30);
    BL(0x808AD884u, hle_fn_2_13FBC0);
    R(3) = R(30);
    BL(0x808AD88Cu, hle_fn_2_13FCB0);
    R(3) = R(30);
    R(4) = R(30) + 1664;
    BL(0x808AD898u, hle_fn_2_140130);
    NV_R(31, R(3));
    gm_set_u8(R(30) + 2029, (uint8_t)R(3));
    R(4) = R(31);
    R(3) = R(30) + 1664;
    BL(0x808AD8ACu, hle_fn_2_140170);
    R(4) = R(31);
    R(3) = R(30) + 1664;
    BL(0x808AD8B8u, hle_fn_2_1401D0);
    R(3) = R(30);
    BL(0x808AD8C0u, hle_fn_2_13FE40);
    R(3) = R(30);
    BL(0x808AD8C8u, hle_fn_2_140040);
}

/* 0x808AD8E0: not read further (by use): no calls */
static void tat_ad8e0(GM_CTX) {
    R(6) = R(3) + 1152;
    R(7) = R(3) + 1664;
    R(3) = 0;
    R(5) = 0;
    for (;;) {
        R(0) = gm_u8(R(6) + 28);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u32(R(4) + R(5), R(6));
            R(3) = R(3) + 1;
            R(5) = R(5) + 4;
        }
        R(6) = R(6) + 32;
        if (CMPU(R(6), R(7)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AD920: not read further (by use): no calls */
static void tat_ad920(GM_CTX) {
    R(0) = R(4) - 1;
    R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(9) = 1;
    ctx->ctr = R(0);
    if (CMPU(R(4), 0x1u) <= 0) return;
    for (;;) {
        R(10) = R(4);
        R(6) = R(3) + R(5);
        for (;;) {
            R(8) = gm_u32(R(6) - 4);
            R(10) = R(10) - 1;
            R(7) = gm_u32(R(6) - 8);
            R(6) = R(6) - 4;
            LFS(0, R(8) + 20);
            LFS(1, R(7) + 20);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                gm_set_u32(R(6) - 4, R(8));
                gm_set_u32(R(6) + 0, R(7));
            }
            if (CMPU(R(10), R(9)) <= 0) break;
            GM_LOOP();
        }
        R(9) = R(9) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x808AD980: not read further (by use): no calls; fields + 0, + 4 */
static void tat_ad980(GM_CTX) {
    R(5) = R(4) - 1;
    R(7) = 0;
    ctx->ctr = R(4);
    if (CMPU(R(4), 0x0u) <= 0) return;
    for (;;) {
        R(8) = gm_u32(R(3) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
        R(9) = 0;
        R(10) = 0;
        R(6) = (int16_t)ld16(base, (R(8) + 2));
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(3) - 4);
            R(9) = (int16_t)ld16(base, (R(4) + 2));
            R(9) = R(9) - R(6);
            R(0) = (int16_t)R(9);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFu) != 0; R(9) = (v_ >> 12); }
        }
        if (CMPU(R(7), R(5)) < 0) {
            R(4) = gm_u32(R(3) + 4);
            R(10) = (int16_t)ld16(base, (R(4) + 2));
            R(10) = R(10) - R(6);
            R(0) = (int16_t)R(10);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFu) != 0; R(10) = (v_ >> 12); }
        }
        R(0) = (int16_t)ld16(base, (R(8) + 0));
        R(4) = R(9) + R(10);
        R(3) = R(3) + 4;
        R(7) = R(7) + 1;
        R(0) = R(0) + R(4);
        st16(base, (R(8) + 0), R(0));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x808ADA00: not read further (by use): calls SmoothRotation__FPsss; fields + 1086, + 2028, + 2029 */
static void tat_ada00(GM_CTX) {
    I2_FN(0x808ADA00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u8(R(3) + 2029);
    R(6) = 0x80940000u;
    R(5) = (int16_t)ld16(base, (R(3) + 1086));
    R(4) = 0x80940000u;
    NV_R(31, R(3));
    NV_R(28, R(3) + 1664);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    st16(base, sp + 8, R(5));
    LFS(30, F_0);
    NV_R(30, R(31));
    LFS(31, F_8);
    NV_R(27, R(28) + R(0));
    NV_R(29, 0);
    for (;;) {
        if (CMPU(R(28), R(27)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(28) + 0);
        NV_R(26, (int16_t)ld16(base, (R(3) + 2)));
        LFS(29, R(3) + 20);
        for (;;) {
            if (!wm_fge(GM_PASS, 29, 30)) break;
            GM_LOOP();
            if (CMPU(R(29), 0x10u) == 0) break;
            R(0) = (int16_t)ld16(base, (R(30) + 1868));
            R(4) = R(26);
            st16(base, sp + 8, R(0));
            R(3) = sp + 8;
            R(5) = 512;
            BL(0x808ADA94u, hle_SmoothRotation__FPsss);
            R(0) = (int16_t)ld16(base, sp + 8);
            FS(30, F(30) + F(31));
            st16(base, (R(30) + 1868), R(0));
            NV_R(30, R(30) + 2);
            NV_R(29, R(29) + 1);
        }
        NV_R(28, R(28) + 4);
    }
    R(7) = gm_u8(R(31) + 2028);
    R(0) = rotl32(R(29), 1) & 0xFFFFFFFEu;
    R(6) = R(31) + R(0);
    cr_cmp_u(ctx, 0, R(29), 0x10u);
    R(7) = R(7) + 1;
    gm_set_u8(R(31) + 2028, (uint8_t)R(7));
    R(7) = R(7) & 0x3Fu;
    { uint32_t a_ = R(29); R(3) = 0x10u - a_; ctx->xer_ca = 0x10u >= a_; }
    R(0) = rotl32(R(7), 1) & 0xFFFFFFFEu;
    R(5) = (int16_t)ld16(base, sp + 8);
    R(4) = R(31) + R(0);
    R(7) = R(7) - 1;
    st16(base, (R(4) + 1900), R(5));
    if (CR_BIT(ctx, 0)) {
        R(0) = rotl32(R(3), 29) & 0x1FFFFFFFu;
        CR0(ctx, R(0));
        ctx->ctr = R(0);
        if (!CR_BIT(ctx, 2)) {
            for (;;) {
                R(7) = R(7) - 2;
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 1900));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 1868), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 1900));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 1870), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 1900));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 1872), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 1900));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 1874), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 1900));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 1876), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 1900));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 1878), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 1900));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 1880), R(0));
                R(4) = R(31) + R(4);
                R(0) = (int16_t)ld16(base, (R(4) + 1900));
                st16(base, (R(6) + 1882), R(0));
                R(6) = R(6) + 16;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
            R(3) = R(3) & 0x7u;
            CR0(ctx, R(3));
            if (CR_BIT(ctx, 2)) {
                R(11) = sp + 48;
                return;
            }
        }
        ctx->ctr = R(3);
        for (;;) {
            R(7) = R(7) - 2;
            R(7) = R(7) & 0x3Fu;
            R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
            R(4) = R(31) + R(4);
            R(0) = (int16_t)ld16(base, (R(4) + 1900));
            st16(base, (R(6) + 1868), R(0));
            R(6) = R(6) + 2;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 48;
}

/* 0x808ADC30: not read further (by use): calls hle_fn_800DF890, tat_ada00; fields + 1086, + 1088, + 1092 */
static void tat_adc30(GM_CTX) {
    I2_FN(0x808ADC30u);
    R(0) = 512;
    NV_R(31, R(3) + 1084);
    NV_R(30, R(3));
    NV_R(29, (int16_t)ld16(base, (R(3) + 1086)));
    st16(base, (R(3) + 1088), R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    st16(base, (R(3) + 1092), R(0));
    int skip_12 = 0;
    if (!CR_BIT(ctx, 0)) {
        skip_12 = 1;
    }
    int skip_13 = 0;
    if (!skip_12) {
        R(0) = (int16_t)ld16(base, (R(31) + 0));
        if (CMPS(R(0), 0) < 0) {
            R(0) = 1;
            st16(base, (R(31) + 6), R(0));
            skip_13 = 1;
        }
        if (!skip_13) {
            R(0) = 0;
            st16(base, (R(31) + 6), R(0));
            skip_13 = 1;
        }
    }
    if (!skip_13) {
        R(0) = (int16_t)ld16(base, (R(31) + 0));
        if (CMPS(R(0), 0) > 0) {
            R(0) = 1;
            st16(base, (R(31) + 6), R(0));
            skip_13 = 1;
        }
        if (!skip_13) {
            R(0) = 0;
            st16(base, (R(31) + 6), R(0));
        }
    }
    R(3) = R(31);
    BL(0x808ADCB4u, hle_fn_800DF890);
    if (CMPS(R(29), 0) <= 0) {
        R(0) = (int16_t)R(3);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(30);
            BL(0x808ADD08u, hle_fn_2_140250);
            return;
        }
        R(3) = (int16_t)ld16(base, (R(31) + 0));
        R(0) = (int16_t)ld16(base, (R(31) + 14));
        if (CMPS(R(3), R(0)) >= 0) {
            R(3) = R(30);
            BL(0x808ADD08u, hle_fn_2_140250);
            return;
        }
        R(0) = (int16_t)ld16(base, (R(31) + 14));
        st16(base, (R(31) + 0), R(0));
        R(3) = R(30);
        BL(0x808ADD08u, hle_fn_2_140250);
        return;
    }
    R(0) = (int16_t)R(3);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = (int16_t)ld16(base, (R(31) + 14));
        R(0) = (int16_t)ld16(base, (R(31) + 0));
        R(3) = (uint32_t)-(int32_t)R(3);
        if (CMPS(R(0), R(3)) > 0) {
            st16(base, (R(31) + 0), R(3));
        }
    }
    R(3) = R(30);
    BL(0x808ADD08u, hle_fn_2_140250);
}

/* 0x808ADD30: daTarzanTsuta_c::create (vtable 0x8097D168 + 0x8) */
static void tat_create(GM_CTX) {
    I2_FN(0x808ADD30u);
    gptr sp = gm_frame_sp;
    NV_R(31, TAT_RO_B5B8);
    NV_R(30, R(3));
    LFS(1, R(31) + 172);
    LFS(0, R(31) + 176);
    STFS(R(3) + AC_SCALE_X, 1);
    STFS(R(3) + AC_SCALE_Y, 1);
    STFS(R(3) + AC_SCALE_Z, 1);
    STFS(R(3) + AC_POS_Z, 0);
    BL(0x808ADD6Cu, hle_fn_2_13F7C0);
    LFS(3, R(31) + 152);
    R(0) = 32;
    LFS(2, R(31) + 180);
    R(3) = R(30) + 1084;
    LFS(1, R(31) + 184);
    R(4) = 64;
    LFS(0, R(31) + 188);
    R(5) = 512;
    STFS(R(30) + 800, 3);
    R(6) = 1;
    R(7) = 512;
    R(8) = 0;
    STFS(R(30) + 804, 2);
    R(9) = 64;
    R(10) = 8;
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    gm_set_u32(sp + 8, R(0));
    BL(0x808ADDB8u, hle_fn_800DF860);
    LFS(0, R(31) + 152);
    R(3) = R(30) + 1104;
    STFS(R(30) + 1864, 0);
    BL(0x808ADDC8u, hle_fn_2_13F870);
    R(3) = R(30);
    BL(0x808ADDD0u, hle_fn_2_13F980);
    R(0) = 0;
    gm_set_u32(sp + 8, R(0));
    R(4) = R(30);
    R(3) = R(30) + 1020;
    R(6) = R(30) + 1728;
    R(7) = R(31) + 72;
    R(8) = R(30) + 1868;
    R(5) = 16;
    R(9) = 0;
    R(10) = 1;
    BL(0x808ADDFCu, fn_800D2610);
    R(3) = R(30) + 1020;
    BL(0x808ADE04u, hle_fn_800D23B0);
    R(3) = R(30) + 956;
    R(4) = R(30) + 916;
    BL(0x808ADE10u, hle_fn_8016A000);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808ADE30: daTarzanTsuta_c::execute (vtable 0x8097D168 + 0x20) */
static void tat_execute(GM_CTX) {
    I2_FN(0x808ADE30u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1036);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
        BL(0x808ADE58u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = R(31);
    R(4) = R(31) + 1104;
    BL(0x808ADE74u, hle_fn_2_13F8C0);
    R(3) = R(31);
    BL(0x808ADE7Cu, hle_fn_2_1400A0);
    R(3) = R(31);
    BL(0x808ADE84u, hle_fn_2_140480);
    R(3) = R(31) + 1020;
    BL(0x808ADE8Cu, hle_fn_800D2690);
    R(3) = 1;
}

/* 0x808ADEB0: daTarzanTsuta_c::draw (vtable 0x8097D168 + 0x2C) */
static void tat_draw(GM_CTX) {
    I2_FN(0x808ADEB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x808ADED8u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 956;
    R(4) = R(31) + 124;
    BL(0x808ADEE4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 956;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808ADEF0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 956);
    R(3) = R(31) + 956;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808ADF04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808ADF20: daTarzanTsuta_c::dtor (vtable 0x8097D168 + 0x48) */
static void tat_dtor(GM_CTX) {
    I2_FN(0x808ADF20u);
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
    R(3) = R(3) + 1728;
    BL(0x808ADF5Cu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(30); R(3) = a_ + 0x3FCu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = TAT_DATA_5110;
            gm_set_u32(R(3) + 0, R(4));
            BL(0x808ADF78u, hle_fn_800D2400);
        }
    }
    R(3) = R(30) + 956;
    R(4) = -1;
    BL(0x808ADF84u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(30) + 924;
    R(4) = -1;
    BL(0x808ADF90u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(30);
    R(4) = 0;
    BL(0x808ADF9Cu, hle___dt__13dStageActor_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808ADFACu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808ADFD0: the profile's build (TARZAN_IVY): new daTarzanIvy_c, its constructor inlined (the vtable 0x8097D320) */
static void ti_build(GM_CTX) {
    I2_FN(0x808ADFD0u);
    R(3) = 2184;
    BL(0x808ADFECu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808ADFFCu, hle___ct__13dStageActor_cFv);
        R(3) = TI_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(4) = TI_DATA_D3F8;
        gm_set_u32(R(31) + 1008, R(4));
        R(3) = R(31) + 1016;
        gm_set_u32(R(31) + 1012, R(31));
        BL(0x808AE020u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, R(31) + 1048);
        R(0) = 0;
        gm_set_u32(R(31) + 1044, R(0));
        R(3) = R(30);
        BL(0x808AE034u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(31) + 1104;
        R(4) = TI_DATA_1528;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x808AE048u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1168);
        R(3) = TI_DATA_5110;
        gm_set_u32(R(31) + 1168, R(3));
        R(3) = R(30);
        BL(0x808AE060u, fn_800D2390);
        R(3) = TI_DATA_5100;
        gm_set_u32(R(30) + 0, R(3));
        R(3) = R(31) + 1876;
        R(4) = D_807BAE10;
        R(5) = D_8076F3D0;
        R(6) = 8;
        R(7) = 17;
        BL(0x808AE08Cu, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x808AE0B0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8097D3F8) (by use) */
static void ti_stateIfD3F8_dtor(GM_CTX) {
    I2_FN(0x808AE0B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808AE0D8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808AE0F0: not read further (by use): calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, PSMTXCopy_801C0500, applyRotationZ__4mMtxFPs; fields + 4 */
static void ti_ae0f0(GM_CTX) {
    I2_FN(0x808AE0F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(25, R(3));
    NV_R(24, R(5));
    R(3) = R(6);
    BL(0x808AE114u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(4) = gm_u32(R(25) + 4);
    NV_R(29, TI_RO_B680);
    NV_R(30, gm_u32(R(3) + 8));
    NV_R(31, R(3));
    NV_R(27, R(4) + 2016);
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
        BL(0x808AE158u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            { uint32_t a_ = sp; R(4) = a_ + 0x10u; ctx->xer_ca = R(4) < a_; }
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(24) + 0);
                BL(0x808AE170u, PSMTXCopy_801C0500);
            }
            st16(base, sp + 8, R(25));
            R(3) = sp + 16;
            R(4) = sp + 8;
            BL(0x808AE180u, hle_applyRotationZ__4mMtxFPs);
            R(4) = gm_u32(R(24) + 0);
            R(3) = sp + 16;
            BL(0x808AE18Cu, PSMTXCopy_801C0500);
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

/* 0x808AE1C0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 4 (by use) */
static void ti_createModel_e1c0(GM_CTX) {
    I2_FN(0x808AE1C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, TI_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1016;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808AE200u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 140;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 164;
    R(3) = R(3) + 4;
    BL(0x808AE218u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(29) + FB_PARAM);
    R(4) = R(31) + 164;
    gm_set_u32(R(29) + 1044, R(3));
    R(3) = R(29) + 1044;
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31) + 176;
    }
    BL(0x808AE238u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1104;
    R(4) = sp + 16;
    R(5) = R(29) + 1016;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808AE25Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1104;
    BL(0x808AE264u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1044;
    R(4) = R(31) + 188;
    BL(0x808AE270u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1048;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1016;
    R(7) = 0;
    BL(0x808AE294u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1048;
    R(4) = R(29) + 1104;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x808AE2ACu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1104;
    LFS(1, F_0_B71C);
    R(4) = R(29) + 1048;
    BL(0x808AE2C0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1048;
    LFS(1, F_1);
    BL(0x808AE2D0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1016;
    BL(0x808AE2D8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808AE300: not read further (by use): no calls */
static void ti_ae300(GM_CTX) {
    R(4) = R(3) + 48;
    R(0) = -1;
    for (;;) {
        gm_set_u8(R(3) + 10, (uint8_t)R(0));
        gm_set_u8(R(3) + 11, (uint8_t)R(0));
        R(3) = R(3) + 12;
        if (CMPU(R(3), R(4)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AE320: not read further (by use): calls getAngle__5dPc_cCFv; fields + 916, + 920, + 932, + 936, + 948, + 984, + 1184 */
static void ti_ae320(GM_CTX) {
    I2_FN(0x808AE320u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u8(R(3) + 984);
    R(6) = 0;
    R(5) = 0x80940000u;
    gm_set_u8(R(3) + 985, (uint8_t)R(0));
    LFS(0, F_0_B71C);
    NV_R(26, R(3));
    gm_set_u8(R(3) + 984, (uint8_t)R(6));
    NV_R(27, R(4));
    R(0) = gm_u32(R(3) + 916);
    if (CMPS(R(0), -1) != 0) {
        R(0) = gm_u8(R(3) + 920);
        gm_set_u8(R(3) + 921, (uint8_t)R(0));
        gm_set_u8(R(3) + 920, (uint8_t)R(6));
        STFS(R(3) + 924, 0);
        STFS(R(3) + 928, 0);
    }
    R(0) = gm_u32(R(3) + 932);
    if (CMPS(R(0), -1) != 0) {
        R(0) = gm_u8(R(3) + 936);
        gm_set_u8(R(3) + 937, (uint8_t)R(0));
        gm_set_u8(R(3) + 936, (uint8_t)R(6));
        STFS(R(3) + 940, 0);
        STFS(R(3) + 944, 0);
    }
    R(0) = gm_u32(R(3) + 948);
    R(4) = R(3) + 32;
    if (CMPS(R(0), -1) != 0) {
        R(0) = gm_u8(R(4) + 920);
        gm_set_u8(R(4) + 921, (uint8_t)R(0));
        gm_set_u8(R(4) + 920, (uint8_t)R(6));
        STFS(R(4) + 924, 0);
        STFS(R(4) + 928, 0);
    }
    R(0) = gm_u32(R(4) + 932);
    if (CMPS(R(0), -1) != 0) {
        R(0) = gm_u8(R(4) + 936);
        gm_set_u8(R(4) + 937, (uint8_t)R(0));
        gm_set_u8(R(4) + 936, (uint8_t)R(6));
        STFS(R(4) + 940, 0);
        STFS(R(4) + 944, 0);
    }
    NV_R(30, gm_u32(R(3) + 1184));
    if (CMPS(R(30), 0) != 0) {
        R(3) = 0x80940000u;
        NV_R(31, 1);
        LFS(31, F_0_B71C);
        for (;;) {
            if (CMPS(R(30), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(30) + 4);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(3) + 908);
                if (CMPU(R(0), 0x1u) == 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808AE424u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    NV_R(29, gm_u8(R(3) + 0));
                    NV_R(29, (int8_t)R(29));
                    if (CMPU(R(29), 0x4u) < 0) {
                        R(0) = ((int32_t)R(29) * 12);
                        R(3) = R(30);
                        NV_R(28, R(27) + R(0));
                        gm_set_u8(R(28) + 10, (uint8_t)R(29));
                        STFS(R(27) + R(0), 31);
                        LFS(0, R(30) + 36);
                        STFS(R(28) + 4, 0);
                        BL(0x808AE454u, hle_getAngle__5dPc_cCFv);
                        R(0) = rotl32(R(29), 4) & 0xFFFFFFF0u;
                        st16(base, (R(28) + 8), R(3));
                        R(3) = R(26) + R(0);
                        gm_set_u8(R(3) + 920, (uint8_t)R(31));
                        LFS(0, R(30) + 28);
                        STFS(R(3) + 924, 0);
                        LFS(0, R(30) + 36);
                        STFS(R(3) + 928, 0);
                        gm_set_u8(R(26) + 984, (uint8_t)R(31));
                    }
                }
            }
            NV_R(30, gm_u32(R(30) + 8));
        }
    }
    R(11) = sp + 32;
}

/* 0x808AE4B0: not read further (by use): calls hle_fn_800DF860 */
static void ti_ae4b0(GM_CTX) {
    I2_FN(0x808AE4B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(31, F_0_B71C);
    NV_R(31, -1);
    NV_R(30, 0);
    NV_R(29, R(3) + 1300);
    NV_R(28, R(3) + 1812);
    for (;;) {
        gm_set_u32(sp + 8, R(30));
        R(3) = R(29);
        R(4) = 0;
        R(5) = 512;
        R(6) = 1;
        R(7) = 512;
        R(8) = 0;
        R(9) = 0;
        R(10) = 0;
        BL(0x808AE514u, hle_fn_800DF860);
        STFS(R(29) + 20, 31);
        STFS(R(29) + 24, 31);
        gm_set_u8(R(29) + 28, (uint8_t)R(30));
        gm_set_u8(R(29) + 29, (uint8_t)R(31));
        NV_R(29, R(29) + 32);
        if (CMPU(R(29), R(28)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AE560: not read further (by use): no calls */
static void ti_ae560(GM_CTX) {
    R(5) = R(3) + 1300;
    R(6) = R(3) + 1812;
    R(0) = -1;
    for (;;) {
        R(7) = gm_u8(R(5) + 29);
        R(7) = (int8_t)R(7);
        if (CMPU(R(7), 0x4u) < 0) {
            R(4) = ((int32_t)R(7) * 12);
            R(4) = R(3) + R(4);
            R(4) = gm_u8(R(4) + 1262);
            R(4) = (int8_t)R(4);
            if (CMPS(R(7), R(4)) != 0) {
                gm_set_u8(R(5) + 29, (uint8_t)R(0));
            }
        }
        R(5) = R(5) + 32;
        if (CMPU(R(5), R(6)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AE5B0: not read further (by use): no calls; fields + 916, + 920, + 924, + 932, + 936, + 940 */
static void ti_ae5b0(GM_CTX) {
    R(0) = gm_u32(R(3) + 916);
    R(4) = TI_RO_B680;
    cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
    LFS(2, R(4) + 156);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 920);
        if (CMPS(R(0), 0) != 0) {
            LFS(0, R(3) + 924);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                FU(2) = FU(0);
            }
        }
    }
    R(0) = gm_u32(R(3) + 932);
    if (CMPS(R(0), -1) != 0) {
        R(0) = gm_u8(R(3) + 936);
        if (CMPS(R(0), 0) != 0) {
            LFS(0, R(3) + 940);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                FU(2) = FU(0);
            }
        }
    }
    R(3) = R(3) + 32;
    R(0) = gm_u32(R(3) + 916);
    if (CMPS(R(0), -1) != 0) {
        R(0) = gm_u8(R(3) + 920);
        if (CMPS(R(0), 0) != 0) {
            LFS(0, R(3) + 924);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                FU(2) = FU(0);
            }
        }
    }
    R(0) = gm_u32(R(3) + 932);
    if (CMPS(R(0), -1) != 0) {
        R(0) = gm_u8(R(3) + 936);
        if (CMPS(R(0), 0) != 0) {
            LFS(0, R(3) + 940);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                FU(2) = FU(0);
            }
        }
    }
    LFS(0, R(4) + 156);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(4) + 168);
        LFS(1, R(4) + 172);
        FS(2, F(3) * F(2));
        LFS(0, R(4) + 164);
        FS(1, F(2) / F(1));
        FS(1, F(0) + F(1));
        cr_fcmp(ctx, 0, F(1), F(3));
        if ((!CR_BIT(ctx, 1))) return;
        FU(1) = FU(3);
        return;
    }
    LFS(1, R(4) + 168);
}

/* 0x808AE6A0: not read further (by use): no calls; fields + 916, + 920, + 921, + 924, + 928, + 932, + 940, + 948 */
static void ti_ae6a0(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(7) = TI_RO_B680;
    R(5) = R(3) + 1252;
    LFS(0, R(7) + 156);
    R(6) = R(3) + 1300;
    R(10) = R(3) + 1812;
    R(0) = 1;
    for (;;) {
        R(8) = gm_u8(R(5) + 10);
        R(8) = (int8_t)R(8);
        if (CMPU(R(8), 0x4u) < 0) {
            R(4) = gm_u8(R(5) + 11);
            R(4) = (int8_t)R(4);
            if (CMPS(R(8), R(4)) != 0) {
                R(9) = R(3) + 1300;
                for (;;) {
                    R(4) = gm_u8(R(9) + 28);
                    if (CMPS(R(4), 0) == 0) {
                        gm_set_u8(R(9) + 28, (uint8_t)R(0));
                        gm_set_u8(R(9) + 29, (uint8_t)R(8));
                        STFS(R(9) + 20, 0);
                        STFS(R(9) + 24, 0);
                        break;
                    }
                    R(9) = R(9) + 32;
                    if (CMPU(R(9), R(10)) >= 0) break;
                    GM_LOOP();
                }
            }
        }
        R(5) = R(5) + 12;
        if (CMPU(R(5), R(6)) >= 0) break;
        GM_LOOP();
    }
    R(5) = 4;
    R(8) = R(3);
    { uint32_t ea_ = (R(7) + 208); FU(8) = ld64(base, ea_); }
    R(6) = 0x43300000u;
    { uint32_t ea_ = (R(7) + 176); FU(7) = ld64(base, ea_); }
    LFS(5, R(7) + 184);
    LFS(6, R(7) + 156);
    LFS(4, R(7) + 188);
    LFS(3, R(7) + 192);
    LFS(2, R(7) + 196);
    LFS(1, R(7) + 200);
    ctx->ctr = R(5);
    for (;;) {
        R(7) = gm_u32(R(8) + 916);
        cr_cmp_s(ctx, 0, (int32_t)R(7), -1);
        int skip_14 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(8) + 920);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(8) + 921);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = gm_u32(R(3) + 916);
                    R(9) = 0;
                    if (CMPS(R(0), -1) != 0) {
                        if (CMPS(R(0), R(7)) != 0) {
                            LFS(9, R(8) + 924);
                            LFS(0, R(3) + 924);
                            cr_fcmp(ctx, 0, F(9), F(0));
                            if (CR_BIT(ctx, 0)) {
                                R(9) = 1;
                            }
                        }
                    }
                    R(0) = gm_u32(R(3) + 932);
                    if (CMPS(R(0), -1) != 0) {
                        if (CMPS(R(0), R(7)) != 0) {
                            LFS(9, R(8) + 924);
                            LFS(0, R(3) + 940);
                            cr_fcmp(ctx, 0, F(9), F(0));
                            if (CR_BIT(ctx, 0)) {
                                R(9) = 1;
                            }
                        }
                    }
                    R(0) = gm_u32(R(3) + 948);
                    R(4) = R(3) + 32;
                    if (CMPS(R(0), -1) != 0) {
                        if (CMPS(R(0), R(7)) != 0) {
                            LFS(9, R(8) + 924);
                            LFS(0, R(4) + 924);
                            cr_fcmp(ctx, 0, F(9), F(0));
                            if (CR_BIT(ctx, 0)) {
                                R(9) = 1;
                            }
                        }
                    }
                    R(0) = gm_u32(R(4) + 932);
                    if (CMPS(R(0), -1) != 0) {
                        if (CMPS(R(0), R(7)) != 0) {
                            LFS(9, R(8) + 924);
                            LFS(0, R(4) + 940);
                            cr_fcmp(ctx, 0, F(9), F(0));
                            if (CR_BIT(ctx, 0)) {
                                R(9) = 1;
                            }
                        }
                    }
                    if (CMPS(R(9), 0) == 0) {
                        R(0) = gm_u8(R(3) + 984);
                        if (CMPS(R(0), 0) != 0) {
                            R(0) = gm_u8(R(3) + 985);
                            if (CMPS(R(0), 0) == 0) {
                                R(0) = (int16_t)ld16(base, (R(3) + 1300));
                                gm_set_u32(sp + 8, R(6));
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(sp + 12, R(0));
                                { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                                F(0) = F(0) - F(8);
                                FU(0) = FU(0) & ~0x8000000000000000ull;
                                if (wm_fle(GM_PASS, 0, 7)) {
                                    gm_set_u32(R(3) + 988, R(5));
                                }
                            }
                        }
                        LFS(0, R(8) + 928);
                        if (wm_fge(GM_PASS, 0, 6)) {
                            if (wm_fle(GM_PASS, 0, 5)) {
                                R(4) = (int16_t)ld16(base, (R(3) + 1300));
                                R(0) = R(4) + 16;
                                st16(base, (R(3) + 1300), R(0));
                                skip_14 = 1;
                            }
                        }
                        if (!skip_14) {
                            LFS(0, R(8) + 928);
                            cr_fcmp(ctx, 0, F(0), F(6));
                            if (CR_BIT(ctx, 0)) {
                                if (wm_fge(GM_PASS, 0, 4)) {
                                    R(4) = (int16_t)ld16(base, (R(3) + 1300));
                                    R(0) = R(4) - 16;
                                    st16(base, (R(3) + 1300), R(0));
                                    skip_14 = 1;
                                }
                            }
                            if (!skip_14) {
                                LFS(0, R(8) + 924);
                                LFS(9, R(8) + 928);
                                FS(0, F(0) / F(3));
                                FS(0, F(9) * F(0));
                                FS(0, F(0) * F(2));
                                cr_fcmp(ctx, 0, F(0), F(1));
                                if (CR_BIT(ctx, 1)) {
                                    FU(0) = FU(1);
                                }
                                FU(0) = fctiw_bits(F(0), 1);
                                R(4) = (int16_t)ld16(base, (R(3) + 1300));
                                { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
                                R(0) = gm_u32(sp + 12);
                                R(0) = R(4) + R(0);
                                st16(base, (R(3) + 1300), R(0));
                            }
                        }
                    }
                }
            }
        }
        R(8) = R(8) + 16;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x808AE910: not read further (by use): no calls */
static void ti_ae910(GM_CTX) {
    R(4) = R(3) + 1300;
    R(0) = R(3) + 1812;
    for (;;) {
        LFS(0, R(4) + 20);
        STFS(R(4) + 24, 0);
        R(4) = R(4) + 32;
        if (CMPU(R(4), R(0)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AE930: not read further (by use): no calls; fields + 1232, + 1234, + 1236, + 1238, + 1240, + 1242, + 1244, + 1246 */
static void ti_ae930(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = 0x80940000u;
    LFS(2, F_0_B71C);
    R(5) = R(3) + 1300;
    LFS(0, F_2_B758);
    R(6) = R(3) + 1812;
    R(0) = 0;
    for (;;) {
        R(4) = gm_u8(R(5) + 28);
        if (CMPS(R(4), 0) != 0) {
            R(4) = gm_u8(R(5) + 29);
            LFS(1, R(5) + 20);
            R(4) = (int8_t)R(4);
            cr_cmp_u(ctx, 0, R(4), 0x4u);
            int skip_15 = 0;
            if (!CR_BIT(ctx, 0)) {
                skip_15 = 1;
            }
            int skip_16 = 0;
            if (!skip_15) {
                cr_fcmp(ctx, 0, F(1), F(2));
                if (CR_BIT(ctx, 0)) {
                    FS(1, F(1) + F(0));
                    cr_fcmp(ctx, 0, F(1), F(2));
                    if (!CR_BIT(ctx, 1)) {
                        skip_16 = 1;
                    }
                    if (!skip_16) {
                        FU(1) = FU(2);
                        skip_16 = 1;
                    }
                }
                if (!skip_16) {
                    FS(1, F(1) - F(0));
                    cr_fcmp(ctx, 0, F(1), F(2));
                    if (!CR_BIT(ctx, 0)) {
                        skip_16 = 1;
                    }
                    if (!skip_16) {
                        FU(1) = FU(2);
                        skip_16 = 1;
                    }
                }
            }
            if (!skip_16) {
                FS(1, F(1) - F(0));
                cr_fcmp(ctx, 0, F(1), F(2));
                if (CR_BIT(ctx, 0)) {
                    R(4) = (int16_t)ld16(base, (R(5) + 0));
                    st16(base, (R(3) + 1232), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 2));
                    st16(base, (R(3) + 1234), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 4));
                    st16(base, (R(3) + 1236), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 6));
                    st16(base, (R(3) + 1238), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 8));
                    st16(base, (R(3) + 1240), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 10));
                    st16(base, (R(3) + 1242), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 12));
                    st16(base, (R(3) + 1244), R(4));
                    R(4) = (int16_t)ld16(base, (R(5) + 14));
                    st16(base, (R(3) + 1246), R(4));
                    R(4) = gm_u32(R(5) + 16);
                    gm_set_u32(R(3) + 1248, R(4));
                    gm_set_u8(R(5) + 28, (uint8_t)R(0));
                }
            }
            STFS(R(5) + 20, 1);
        }
        R(5) = R(5) + 32;
        if (CMPU(R(5), R(6)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AEA10: not read further (by use): no calls */
static void ti_aea10(GM_CTX) {
    GM_FN(0x808AEA10u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = R(3) + 1300;
    R(5) = R(3) + 1812;
    R(7) = sp + 8;
    for (;;) {
        R(0) = gm_u8(R(4) + 28);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(4) + 29);
            R(0) = (int8_t)R(0);
            if (CMPU(R(0), 0x4u) >= 0) {
                R(6) = R(3) + 1300;
                R(8) = R(3) + 1812;
                for (;;) {
                    if (CMPU(R(6), R(4)) != 0) {
                        R(0) = gm_u8(R(6) + 28);
                        if (CMPS(R(0), 0) != 0) {
                            LFS(1, R(4) + 24);
                            LFS(0, R(6) + 24);
                            if (wm_fge(GM_PASS, 1, 0)) {
                                LFS(1, R(4) + 20);
                                LFS(0, R(6) + 20);
                                if (wm_fle(GM_PASS, 1, 0)) {
                                    gm_set_u32(R(7) + 0, R(4));
                                    R(7) = R(7) + 4;
                                    break;
                                }
                            }
                        }
                    }
                    R(6) = R(6) + 32;
                    if (CMPU(R(6), R(8)) >= 0) break;
                    GM_LOOP();
                }
            }
        }
        R(4) = R(4) + 32;
        if (CMPU(R(4), R(5)) >= 0) break;
        GM_LOOP();
    }
    R(8) = sp + 8;
    cr_cmp_u(ctx, 1, R(8), R(7));
    if (!CR_BIT(ctx, 4)) {
        return;
    }
    R(5) = R(7) - R(8);
    R(3) = R(7) - 32;
    R(6) = R(5) + 3;
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (v_ >> 2); }
    { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    if (CMPS(R(0), 8) > 0) {
        R(4) = 0;
        if (!CR_BIT(ctx, 5)) {
            R(0) = R(5) & 0x80000000u;
            CR0(ctx, R(0));
            R(5) = 1;
            if (CR_BIT(ctx, 2)) {
                R(0) = R(6) & 0x80000000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = 0;
                }
            }
            if (CMPS(R(5), 0) != 0) {
                R(4) = 1;
            }
        }
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(3) + 31;
            R(4) = 0;
            R(0) = R(0) - R(8);
            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
            ctx->ctr = R(0);
            if (CMPU(R(8), R(3)) < 0) {
                for (;;) {
                    R(3) = gm_u32(R(8) + 0);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 4);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 8);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 12);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 16);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 20);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 24);
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    R(3) = gm_u32(R(8) + 28);
                    R(8) = R(8) + 32;
                    gm_set_u8(R(3) + 28, (uint8_t)R(4));
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
    }
    R(0) = R(7) + 3;
    R(4) = 0;
    R(0) = R(0) - R(8);
    R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
    ctx->ctr = R(0);
    if (CMPU(R(8), R(7)) < 0) {
        for (;;) {
            R(3) = gm_u32(R(8) + 0);
            R(8) = R(8) + 4;
            gm_set_u8(R(3) + 28, (uint8_t)R(4));
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
}

/* 0x808AEBA0: not read further (by use): calls ti_ae5b0, fn_8015F470, hle_fn_800DF890, abs_802DE514, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer_80198FC0; fields + 4, + 980, + 984, + 992, + 996 */
static void ti_aeba0(GM_CTX) {
    I2_FN(0x808AEBA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(0) = 0x43300000u;
    NV_R(31, TI_RO_B680);
    NV_R(29, R(3) + 1300);
    NV_R(28, R(3));
    R(3) = R(3) + 1812;
    gm_set_u32(sp + 24, R(0));
    NV_R(30, gm_u32(GAMEKEY_P));
    gm_set_u32(sp + 32, R(0));
    for (;;) {
        R(0) = gm_u8(R(29) + 28);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            BL(0x808AEBFCu, hle_fn_2_140E00);
            LFS(0, R(28) + 980);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 1)) {
                LFS(2, R(31) + 220);
            } else {
                LFS(2, R(31) + 160);
            }
            R(3) = R(28) + 980;
            BL(0x808AEC1Cu, fn_8015F470);
            R(0) = 512;
            st16(base, (R(29) + 4), R(0));
            LFS(0, R(28) + 980);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 44);
            st16(base, (R(29) + 8), R(0));
            R(0) = gm_u8(R(28) + 984);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int skip_18 = 0;
            if (CR_BIT(ctx, 2)) {
                skip_18 = 1;
            }
            int skip_19 = 0;
            if (!skip_18) {
                R(3) = (int16_t)ld16(base, (R(29) + 0));
                R(0) = R(3) & 0xFFFFu;
                if (CMPU(R(0), 0x10u) <= 0) {
                    LFS(0, R(31) + 156);
                    R(0) = 0;
                    STFS(R(28) + 992, 0);
                    st16(base, (R(29) + 10), R(0));
                    st16(base, (R(29) + 12), R(0));
                    skip_19 = 1;
                }
                if (!skip_19) {
                    R(0) = R(3) + 16;
                    R(0) = R(0) & 0xFFFFu;
                    if (CMPU(R(0), 0xFu) <= 0) {
                        LFS(0, R(31) + 156);
                        R(0) = 0;
                        STFS(R(28) + 992, 0);
                        st16(base, (R(29) + 10), R(0));
                        st16(base, (R(29) + 12), R(0));
                        skip_19 = 1;
                    }
                    if (!skip_19) {
                        R(0) = 1;
                        { uint32_t ea_ = (R(31) + 208); FU(2) = ld64(base, ea_); }
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(sp + 28, R(0));
                        LFS(0, R(31) + 224);
                        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
                        FS(1, F(1) - F(2));
                        FS(0, F(0) * F(1));
                        STFS(R(28) + 992, 0);
                        skip_19 = 1;
                    }
                }
            }
            if (!skip_19) {
                R(0) = 1;
                { uint32_t ea_ = (R(31) + 208); FU(2) = ld64(base, ea_); }
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 36, R(0));
                LFS(0, R(31) + 228);
                R(3) = 8;
                { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
                R(0) = 32;
                FS(1, F(1) - F(2));
                FS(0, F(0) * F(1));
                STFS(R(28) + 992, 0);
                st16(base, (R(29) + 10), R(3));
                st16(base, (R(29) + 12), R(0));
            }
            LFS(0, R(28) + 992);
            R(6) = 4;
            R(3) = R(28);
            { uint32_t ea_ = (R(31) + 208); FU(3) = ld64(base, ea_); }
            FU(0) = fctiw_bits(F(0), 1);
            R(5) = 10;
            LFS(2, R(31) + 156);
            { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
            LFS(1, R(31) + 232);
            R(0) = gm_u32(sp + 44);
            st16(base, (R(29) + 6), R(0));
            ctx->ctr = R(6);
            for (;;) {
                R(0) = gm_u32(R(3) + 916);
                if (CMPS(R(0), -1) != 0) {
                    R(0) = gm_u8(R(3) + 920);
                    if (CMPS(R(0), 0) != 0) {
                        R(4) = gm_u32(R(30) + 4);
                        R(4) = gm_u32(R(4) + 20);
                        R(0) = R(4) & 0x8u;
                        CR0(ctx, R(0));
                        int skip_21 = 0;
                        if (CR_BIT(ctx, 2)) {
                            skip_21 = 1;
                        }
                        if (!skip_21) {
                            R(0) = (int16_t)ld16(base, (R(29) + 0));
                            R(0) = R(0) ^ 0x80000000u;
                            gm_set_u32(sp + 28, R(0));
                            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
                            FS(0, F(0) - F(3));
                            cr_fcmp(ctx, 0, F(0), F(2));
                            if (CR_BIT(ctx, 1)) {
                                st16(base, (R(29) + 6), R(6));
                            } else {
                                R(0) = (int16_t)ld16(base, (R(29) + 2));
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(sp + 36, R(0));
                                { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                                FS(0, F(0) - F(3));
                                if (wm_fge(GM_PASS, 0, 2)) {
                                    LFS(0, R(3) + 924);
                                    R(0) = R(5) ^ 0x80000000u;
                                    gm_set_u32(sp + 28, R(0));
                                    FS(4, F(0) / F(1));
                                    R(4) = (int16_t)ld16(base, (R(29) + 0));
                                    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
                                    FS(0, F(0) - F(3));
                                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                                    FS(0, F(4) * F(0));
                                    FU(0) = fctiw_bits(F(0), 1);
                                    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
                                    R(0) = gm_u32(sp + 44);
                                    R(0) = R(4) + R(0);
                                    st16(base, (R(29) + 0), R(0));
                                }
                            }
                        } else {
                            R(0) = R(4) & 0x4u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = (int16_t)ld16(base, (R(29) + 0));
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(sp + 36, R(0));
                                { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                                FS(0, F(0) - F(3));
                                cr_fcmp(ctx, 0, F(0), F(2));
                                if (CR_BIT(ctx, 0)) {
                                    st16(base, (R(29) + 6), R(6));
                                } else {
                                    R(0) = (int16_t)ld16(base, (R(29) + 2));
                                    R(0) = R(0) ^ 0x80000000u;
                                    gm_set_u32(sp + 28, R(0));
                                    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
                                    FS(0, F(0) - F(3));
                                    if (wm_fle(GM_PASS, 0, 2)) {
                                        LFS(0, R(3) + 924);
                                        R(0) = R(5) ^ 0x80000000u;
                                        gm_set_u32(sp + 36, R(0));
                                        FS(4, F(0) / F(1));
                                        R(4) = (int16_t)ld16(base, (R(29) + 0));
                                        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                                        FS(0, F(0) - F(3));
                                        FS(0, F(4) * F(0));
                                        FU(0) = fctiw_bits(F(0), 1);
                                        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
                                        R(0) = gm_u32(sp + 44);
                                        R(0) = R(4) + R(0);
                                        st16(base, (R(29) + 0), R(0));
                                    }
                                }
                            }
                        }
                    }
                }
                R(3) = R(3) + 16;
                NV_R(30, R(30) + 4);
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
            R(0) = (int16_t)ld16(base, (R(29) + 2));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int skip_20 = 0;
            if (CR_BIT(ctx, 0)) {
                R(0) = (int16_t)ld16(base, (R(29) + 0));
                if (CMPS(R(0), 0) < 0) {
                    skip_20 = 1;
                }
                if (!skip_20) {
                    R(0) = 0;
                    st16(base, (R(29) + 6), R(0));
                    skip_20 = 1;
                }
            }
            if (!skip_20) {
                R(0) = (int16_t)ld16(base, (R(29) + 0));
                if (CMPS(R(0), 0) <= 0) {
                    R(0) = 0;
                    st16(base, (R(29) + 6), R(0));
                }
            }
            R(3) = R(29);
            BL(0x808AEE94u, hle_fn_800DF890);
            R(3) = (int16_t)R(3);
            R(0) = (int16_t)ld16(base, (R(29) + 4));
            R(3) = (uint32_t)-(int32_t)R(3);
            R(4) = gm_u32(R(28) + 996);
            R(3) = divw((int32_t)R(3), (int32_t)R(0));
            gm_set_u32(R(28) + 1000, R(4));
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            R(0) = (int16_t)ld16(base, (R(29) + 0));
            R(5) = 0;
            gm_set_u32(R(28) + 996, R(0));
            int skip_17 = 0;
            if (CR_BIT(ctx, 1)) {
                if (CMPS(R(0), 0) <= 0) {
                    R(5) = 1;
                    skip_17 = 1;
                }
            }
            if (!skip_17) {
                if (CMPS(R(4), 0) < 0) {
                    R(0) = gm_u32(R(28) + 996);
                    if (CMPS(R(0), 0) >= 0) {
                        R(5) = 1;
                    }
                }
            }
            if (CMPS(R(5), 0) == 0) break;
            R(0) = gm_u32(R(28) + FB_PARAM);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                BL(0x808AEF00u, abs_802DE514);
                R(4) = 0x80430000u;
                NV_R(29, (int16_t)R(3));
                NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(3) = sp + 16;
                R(4) = R(28) + AC_POS_X;
                BL(0x808AEF18u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(6) = R(29);
                R(5) = sp + 16;
                R(4) = 298;
                R(7) = 0;
                BL(0x808AEF30u, YetAnotherSoundPlayer_80198FC0);
                break;
            }
            BL(0x808AEF38u, abs_802DE514);
            R(4) = 0x80430000u;
            NV_R(29, (int16_t)R(3));
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 8;
            R(4) = R(28) + AC_POS_X;
            BL(0x808AEF50u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(6) = R(29);
            R(5) = sp + 8;
            R(4) = 302;
            R(7) = 0;
            BL(0x808AEF68u, YetAnotherSoundPlayer_80198FC0);
            break;
        }
        NV_R(29, R(29) + 32);
        if (CMPU(R(29), R(3)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AEFA0: not read further (by use): no calls; fields + 916, + 920, + 932, + 936, + 952, + 1220, + 1222, + 1300 */
static void ti_aefa0(GM_CTX) {
    R(0) = gm_u8(R(3) + 920);
    R(6) = 0;
    if (CMPS(R(0), 0) == 0) {
        st16(base, (R(3) + 1220), R(6));
    } else {
        R(0) = gm_u32(R(3) + 916);
        R(5) = (int16_t)ld16(base, (R(3) + 1300));
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = R(3) + R(0);
        st16(base, (R(4) + 1220), R(5));
    }
    R(0) = gm_u8(R(3) + 936);
    if (CMPS(R(0), 0) == 0) {
        st16(base, (R(3) + 1222), R(6));
    } else {
        R(0) = gm_u32(R(3) + 932);
        R(5) = (int16_t)ld16(base, (R(3) + 1300));
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = R(3) + R(0);
        st16(base, (R(4) + 1220), R(5));
    }
    R(0) = gm_u8(R(3) + 952);
    R(7) = R(3) + 32;
    R(8) = R(3) + 4;
    if (CMPS(R(0), 0) == 0) {
        st16(base, (R(8) + 1220), R(6));
    } else {
        R(0) = gm_u32(R(7) + 916);
        R(5) = (int16_t)ld16(base, (R(3) + 1300));
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = R(3) + R(0);
        st16(base, (R(4) + 1220), R(5));
    }
    R(0) = gm_u8(R(7) + 936);
    if (CMPS(R(0), 0) == 0) {
        st16(base, (R(8) + 1222), R(6));
        return;
    }
    R(0) = gm_u32(R(7) + 932);
    R(5) = (int16_t)ld16(base, (R(3) + 1300));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = R(3) + R(0);
    st16(base, (R(4) + 1220), R(5));
}

/* 0x808AF050: not read further (by use): calls ti_ae560, ti_ae6a0, ti_ae910, ti_ae930, ti_aea10, ti_af0c0 .. */
static void ti_af050(GM_CTX) {
    I2_FN(0x808AF050u);
    NV_R(31, R(3));
    BL(0x808AF068u, hle_fn_2_140DB0);
    R(3) = R(31);
    BL(0x808AF070u, hle_fn_2_140EF0);
    R(3) = R(31);
    BL(0x808AF078u, hle_fn_2_141160);
    R(3) = R(31);
    BL(0x808AF080u, hle_fn_2_141180);
    R(3) = R(31);
    BL(0x808AF088u, hle_fn_2_141260);
    R(3) = R(31);
    R(4) = R(31) + 1812;
    BL(0x808AF094u, hle_fn_2_141910);
    gm_set_u8(R(31) + 2177, (uint8_t)R(3));
    R(3) = R(31);
    BL(0x808AF0A0u, hle_fn_2_1413F0);
    R(3) = R(31);
    BL(0x808AF0A8u, hle_fn_2_1417F0);
}

/* 0x808AF0C0: not read further (by use): no calls */
static void ti_af0c0(GM_CTX) {
    R(6) = R(3) + 1300;
    R(7) = R(3) + 1812;
    R(3) = 0;
    R(5) = 0;
    for (;;) {
        R(0) = gm_u8(R(6) + 28);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u32(R(4) + R(5), R(6));
            R(3) = R(3) + 1;
            R(5) = R(5) + 4;
        }
        R(6) = R(6) + 32;
        if (CMPU(R(6), R(7)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808AF100: not read further (by use): calls SmoothRotation__FPsss; fields + 1234, + 2176, + 2177 */
static void ti_af100(GM_CTX) {
    I2_FN(0x808AF100u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u8(R(3) + 2177);
    R(6) = 0x80940000u;
    R(5) = (int16_t)ld16(base, (R(3) + 1234));
    R(4) = 0x80940000u;
    NV_R(31, R(3));
    NV_R(28, R(3) + 1812);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    st16(base, sp + 8, R(5));
    LFS(30, F_0_B71C);
    NV_R(30, R(31));
    LFS(31, F_8_B76C);
    NV_R(27, R(28) + R(0));
    NV_R(29, 0);
    for (;;) {
        if (CMPU(R(28), R(27)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(28) + 0);
        NV_R(26, (int16_t)ld16(base, (R(3) + 2)));
        LFS(29, R(3) + 20);
        for (;;) {
            if (!wm_fge(GM_PASS, 29, 30)) break;
            GM_LOOP();
            if (CMPU(R(29), 0x10u) == 0) break;
            R(0) = (int16_t)ld16(base, (R(30) + 2016));
            R(4) = R(26);
            st16(base, sp + 8, R(0));
            R(3) = sp + 8;
            R(5) = 512;
            BL(0x808AF194u, hle_SmoothRotation__FPsss);
            R(0) = (int16_t)ld16(base, sp + 8);
            FS(30, F(30) + F(31));
            st16(base, (R(30) + 2016), R(0));
            NV_R(30, R(30) + 2);
            NV_R(29, R(29) + 1);
        }
        NV_R(28, R(28) + 4);
    }
    R(7) = gm_u8(R(31) + 2176);
    R(0) = rotl32(R(29), 1) & 0xFFFFFFFEu;
    R(6) = R(31) + R(0);
    cr_cmp_u(ctx, 0, R(29), 0x10u);
    R(7) = R(7) + 1;
    gm_set_u8(R(31) + 2176, (uint8_t)R(7));
    R(7) = R(7) & 0x3Fu;
    { uint32_t a_ = R(29); R(3) = 0x10u - a_; ctx->xer_ca = 0x10u >= a_; }
    R(0) = rotl32(R(7), 1) & 0xFFFFFFFEu;
    R(5) = (int16_t)ld16(base, sp + 8);
    R(4) = R(31) + R(0);
    R(7) = R(7) - 1;
    st16(base, (R(4) + 2048), R(5));
    if (CR_BIT(ctx, 0)) {
        R(0) = rotl32(R(3), 29) & 0x1FFFFFFFu;
        CR0(ctx, R(0));
        ctx->ctr = R(0);
        if (!CR_BIT(ctx, 2)) {
            for (;;) {
                R(7) = R(7) - 2;
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 2048));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 2016), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 2048));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 2018), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 2048));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 2020), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 2048));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 2022), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 2048));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 2024), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 2048));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 2026), R(0));
                R(4) = R(31) + R(4);
                R(7) = R(7) - 2;
                R(0) = (int16_t)ld16(base, (R(4) + 2048));
                R(7) = R(7) & 0x3Fu;
                R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                st16(base, (R(6) + 2028), R(0));
                R(4) = R(31) + R(4);
                R(0) = (int16_t)ld16(base, (R(4) + 2048));
                st16(base, (R(6) + 2030), R(0));
                R(6) = R(6) + 16;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
            R(3) = R(3) & 0x7u;
            CR0(ctx, R(3));
            if (CR_BIT(ctx, 2)) {
                R(11) = sp + 48;
                return;
            }
        }
        ctx->ctr = R(3);
        for (;;) {
            R(7) = R(7) - 2;
            R(7) = R(7) & 0x3Fu;
            R(4) = rotl32(R(7), 1) & 0xFFFFFFFEu;
            R(4) = R(31) + R(4);
            R(0) = (int16_t)ld16(base, (R(4) + 2048));
            st16(base, (R(6) + 2016), R(0));
            R(6) = R(6) + 2;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 48;
}

/* 0x808AF330: a tail call to fn_2_141950_808AF100 (no StateID or vtable here refers to it) (by use) */
static void ti_thunk_af330(GM_CTX) {
    hle_fn_2_141950(ctx, base); return;
}

/* 0x808AF340: daTarzanIvy_c::create (vtable 0x8097D320 + 0x8) */
static void ti_create(GM_CTX) {
    I2_FN(0x808AF340u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    NV_R(26, R(3));
    R(12) = gm_u32(R(12) + 212);
    NV_R(29, TI_RO_B680);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AF378u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(26) + FB_PARAM);
    LFS(1, R(29) + 160);
    LFS(0, R(29) + 240);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    STFS(R(26) + AC_SCALE_X, 1);
    STFS(R(26) + AC_SCALE_Y, 1);
    STFS(R(26) + AC_SCALE_Z, 1);
    STFS(R(26) + AC_POS_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(26) + AC_POS_Y);
        LFS(0, R(29) + 236);
        FS(0, F(1) - F(0));
        STFS(R(26) + AC_POS_Y, 0);
    }
    LFS(3, R(29) + 156);
    NV_R(30, 0);
    LFS(2, R(29) + 244);
    R(0) = 32;
    LFS(1, R(29) + 248);
    R(3) = R(26) + 1232;
    LFS(0, R(29) + 252);
    R(4) = 0;
    st16(base, (R(26) + AC_ANGLE_X), R(30));
    R(5) = 512;
    R(6) = 1;
    R(7) = 512;
    st16(base, (R(26) + AC_ANGLE_Y), R(30));
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    st16(base, (R(26) + AC_ANGLE_Z), R(30));
    STFS(R(26) + 800, 3);
    STFS(R(26) + 804, 2);
    STFS(R(26) + 792, 1);
    STFS(R(26) + 796, 0);
    gm_set_u32(sp + 8, R(0));
    BL(0x808AF408u, hle_fn_800DF860);
    LFS(0, R(29) + 156);
    R(3) = R(26) + 1252;
    STFS(R(26) + 2012, 0);
    BL(0x808AF418u, hle_fn_2_140B50);
    R(3) = R(26);
    BL(0x808AF420u, hle_fn_2_140D00);
    gm_set_u32(sp + 8, R(30));
    R(4) = R(26);
    R(3) = R(26) + 1168;
    R(6) = R(26) + 1876;
    R(0) = gm_u32(R(26) + FB_PARAM);
    R(7) = R(29) + 72;
    R(8) = R(26) + 2016;
    R(5) = 16;
    R(9) = R(0) & 0x1u;
    R(10) = 1;
    BL(0x808AF44Cu, fn_800D2610);
    R(3) = R(26) + 1168;
    BL(0x808AF454u, hle_fn_800D23B0);
    R(3) = R(26) + 1104;
    R(4) = R(26) + 1008;
    BL(0x808AF460u, hle_fn_8016A000);
    LFS(31, R(29) + 156);
    NV_R(28, R(26));
    NV_R(27, 0);
    NV_R(31, -1);
    for (;;) {
        R(3) = R(27);
        BL(0x808AF478u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u32(R(28) + 916, R(27));
        } else {
            gm_set_u32(R(28) + 916, R(31));
        }
        gm_set_u8(R(28) + 920, (uint8_t)R(30));
        NV_R(27, R(27) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        gm_set_u8(R(28) + 921, (uint8_t)R(30));
        STFS(R(28) + 924, 31);
        STFS(R(28) + 928, 31);
        NV_R(28, R(28) + 16);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 512;
    R(5) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(3));
    R(0) = 1;
    R(4) = 0;
    gm_set_u32(sp + 16, R(5));
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (R(29) + 208); FU(2) = ld64(base, ea_); }
    R(3) = 1;
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(0));
    FS(1, F(0) - F(2));
    gm_set_u32(sp + 24, R(5));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    STFS(R(26) + 980, 1);
    FS(0, F(0) - F(2));
    gm_set_u8(R(26) + 984, (uint8_t)R(4));
    gm_set_u8(R(26) + 985, (uint8_t)R(4));
    STFS(R(26) + 992, 0);
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 64;
}

/* 0x808AF520: daTarzanIvy_c::execute (vtable 0x8097D320 + 0x20) */
static void ti_execute(GM_CTX) {
    I2_FN(0x808AF520u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1184);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
        BL(0x808AF54Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = R(30);
    R(4) = R(30) + 1252;
    BL(0x808AF568u, hle_fn_2_140B70);
    R(3) = R(30);
    BL(0x808AF570u, hle_fn_2_1418A0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(30) + 988);
        if (CMPS(R(31), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(30);
        BL(0x808AF580u, hle_fn_2_1413F0);
        R(3) = R(30);
        BL(0x808AF588u, hle_fn_2_141B80);
        R(3) = gm_u32(R(30) + 988);
        R(0) = R(3) - 1;
        if (CMPS(R(31), R(0)) == 0) {
            gm_set_u32(R(30) + 988, R(0));
        }
        NV_R(31, R(31) + 1);
    }
    R(0) = gm_u8(R(30) + 984);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(30) + 1104);
        R(3) = R(30) + 1104;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x808AF5CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = gm_u8(R(30) + 985);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_22 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 984);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, 0x80940000u);
            R(3) = R(30) + 1048;
            LFS(1, F_0_B71C);
            BL(0x808AF5F4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(31) - 18660);
            R(3) = R(30) + 1048;
            BL(0x808AF600u, hle_setUpdateRate__Q23m3d6banm_cFf);
            skip_22 = 1;
        }
    }
    if (!skip_22) {
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(30) + 984);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 0x80940000u;
                R(3) = R(30) + 1048;
                LFS(1, F_0_B71C);
                BL(0x808AF628u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                R(4) = 0x80940000u;
                R(3) = R(30) + 1048;
                LFS(1, F_1);
                BL(0x808AF638u, hle_setUpdateRate__Q23m3d6banm_cFf);
            }
        }
    }
    R(3) = R(30);
    BL(0x808AF640u, hle_fn_2_141B80);
    R(3) = R(30) + 1168;
    BL(0x808AF648u, hle_fn_800D2690);
    R(3) = 1;
}

/* 0x808AF670: daTarzanIvy_c::draw (vtable 0x8097D320 + 0x2C) */
static void ti_draw(GM_CTX) {
    I2_FN(0x808AF670u);
    { uint32_t ea_ = R(3) + 1104; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AF68Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808AF6A0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ti_calcModel_f6a0(GM_CTX) {
    I2_FN(0x808AF6A0u);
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
    BL(0x808AF6F4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x808AF708u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808AF71Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808AF730u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808AF744u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1104;
    R(4) = R(31) + 124;
    BL(0x808AF750u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1104;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808AF75Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x808AF770: daTarzanIvy_c::finalUpdate (vtable 0x8097D320 + 0x5C) */
static void ti_finalUpdate(GM_CTX) {
    hle_fn_2_141EF0(ctx, base); return;
}

/* 0x808AF780: daTarzanIvy_c::dtor (vtable 0x8097D320 + 0x48) */
static void ti_dtor(GM_CTX) {
    I2_FN(0x808AF780u);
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
    R(3) = R(3) + 1876;
    BL(0x808AF7BCu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(30); R(3) = a_ + 0x490u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = TI_DATA_5110;
            gm_set_u32(R(3) + 0, R(4));
            BL(0x808AF7D8u, hle_fn_800D2400);
        }
    }
    R(3) = R(30) + 1104;
    R(4) = -1;
    BL(0x808AF7E4u, hle___dt__Q23m3d5mdl_cFv);
    { uint32_t a_ = R(30); R(3) = a_ + 0x418u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808AF7F4u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(30) + 1016;
    R(4) = -1;
    BL(0x808AF800u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(30);
    R(4) = 0;
    BL(0x808AF80Cu, hle___dt__13dStageActor_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808AF81Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808AF840: the profile's build (AC_TEAM_PUKUPUKU): new daTeamPukuPuku_c, its constructor inlined (the vtable 0x8097D470) */
static void tp_build(GM_CTX) {
    I2_FN(0x808AF840u);
    R(3) = 1016;
    BL(0x808AF858u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808AF868u, __ct__13dActorState_cFv_80066FC0);
        R(3) = TP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808AF890: daTeamPukuPuku_c::create (vtable 0x8097D470 + 0x8) */
static void tp_create(GM_CTX) {
    I2_FN(0x808AF890u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = R(0) & 0xFu;
    R(7) = rotl32(R(0), 28) & 0xFu;
    R(6) = rotl32(R(0), 24) & 0xFu;
    R(5) = rotl32(R(0), 20) & 0xFu;
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u32(R(3) + 992, R(4));
    gm_set_u32(R(3) + 996, R(7));
    gm_set_u32(R(3) + 1000, R(6));
    gm_set_u32(R(3) + 1008, R(5));
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    BL(0x808AF8D4u, hle_fn_2_142350);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = TP_SID_DELWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x808AF8F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808AF910: daTeamPukuPuku_c::execute (vtable 0x8097D470 + 0x20) */
static void tp_execute(GM_CTX) {
    I2_FN(0x808AF910u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AF92Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808AF940: daTeamPukuPuku_c::draw (vtable 0x8097D470 + 0x2C) */
static void tp_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808AF950: daTeamPukuPuku_c::doDelete (vtable 0x8097D470 + 0x14) */
static void tp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808AF960: not read further (by use): calls rndInt__8dGameComFUl; fields + 1000 */
static void tp_af960(GM_CTX) {
    R(3) = gm_u32(R(3) + 1000);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = 4;
    rndInt__8dGameComFUl_800B2EE0(ctx, base); return;
}

/* 0x808AF974: (empty; no StateID or vtable here refers to it) (by use) */
static void tp_noop_af974(GM_CTX) {
    return;
}

/* 0x808AF980: not read further (by use): calls rndInt__8dGameComFUl; fields + 996 */
static void tp_af980(GM_CTX) {
    I2_FN(0x808AF980u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = 2;
    BL(0x808AF99Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u32(R(31) + 996);
    R(4) = TP_RO_B790;
    NV_R(31, gm_u32(sp + 12));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = R(0) + R(3);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(4) + R(0));
}

/* 0x808AF9D0: not read further (by use): calls rndInt__8dGameComFUl; fields + 1008 */
static void tp_af9d0(GM_CTX) {
    I2_FN(0x808AF9D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(3) + 1008);
    NV_R(27, R(3));
    NV_R(30, 0);
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(0), 0x4u) == 0) {
            NV_R(30, 15);
        } else {
            NV_R(29, 0);
            NV_R(28, 0);
            NV_R(31, 1);
            for (;;) {
                R(0) = gm_u32(R(27) + 1008);
                if (CMPU(R(29), R(0)) >= 0) break;
                GM_LOOP();
                R(3) = 4;
                BL(0x808AFA20u, rndInt__8dGameComFUl_800B2EE0);
                { uint32_t s_ = R(3) & 63; R(3) = s_ > 31 ? 0 : R(31) << s_; }
                R(0) = R(30) & 0xFFu;
                R(0) = R(0) & R(3);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(3) & 0xFFu;
                    NV_R(29, R(29) + 1);
                    NV_R(30, R(30) | R(0));
                }
                NV_R(28, R(28) + 1);
                if (CMPS(R(28), 8) >= 0) break;
            }
        }
    }
    R(11) = sp + 32;
    R(3) = R(30);
}

/* 0x808AFA70: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 911 */
static void tp_afa70(GM_CTX) {
    I2_FN(0x808AFA70u);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    R(6) = R(4);
    NV_R(31, R(7));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(8) = gm_u8(R(30) + 911);
        R(4) = R(30);
        R(3) = 161;
        R(7) = 0;
        BL(0x808AFAACu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    } else {
        R(8) = gm_u8(R(30) + 911);
        R(4) = R(30);
        R(3) = 159;
        R(7) = 0;
        BL(0x808AFAC4u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    }
    if (CMPS(R(3), 0) != 0) {
        R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(3) + 0);
        R(3) = R(30) + R(0);
        gm_set_u32(R(3) + 976, R(4));
    }
}

/* 0x808AFB00: not read further (by use): calls tp_af960, tp_af9d0, tp_af980, tp_afa70; fields + 172, + 176, + 180, + 840 */
static void tp_afb00(GM_CTX) {
    I2_FN(0x808AFB00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(21, R(3));
    NV_R(22, R(4));
    NV_R(20, TP_RO_B790);
    BL(0x808AFB28u, hle_fn_2_1421B0);
    NV_R(23, rotl32(R(3), 2) & 0xFFFFFFFCu);
    R(3) = R(21);
    BL(0x808AFB34u, hle_fn_2_142220);
    R(9) = rotl32(R(23), 2) & 0xFFFFFFFCu;
    R(8) = R(20) + 16;
    R(7) = R(20) + 80;
    R(6) = R(20) + 144;
    R(5) = R(20) + 208;
    R(4) = R(20) + 272;
    R(0) = R(20) + 336;
    NV_R(31, R(3));
    NV_R(29, R(8) + R(9));
    NV_R(28, R(7) + R(9));
    NV_R(27, R(6) + R(9));
    NV_R(26, R(5) + R(9));
    NV_R(25, R(4) + R(9));
    NV_R(24, R(0) + R(9));
    NV_R(23, 0);
    NV_R(30, 0);
    NV_R(20, 1);
    for (;;) {
        R(3) = R(21);
        BL(0x808AFB80u, hle_fn_2_1421D0);
        R(3) = rotl32(R(3), 12) & 0xFFFFF000u;
        R(0) = gm_u8(R(21) + 840);
        R(3) = R(30) | R(3);
        LFS(0, R(21) + AC_POS_Z);
        LFS(2, R(21) + AC_POS_Y);
        cr_cmp_s(ctx, 0, (int32_t)R(22), 0);
        LFS(3, R(21) + AC_POS_X);
        R(3) = R(3) | 0x40000000u;
        R(0) = rotl32(R(0), 31) & 0x80000000u;
        STFS(sp + 8, 3);
        R(5) = R(0) | R(3);
        STFS(sp + 12, 2);
        STFS(sp + 16, 0);
        int skip_23 = 0;
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(29) + 0);
            LFS(0, R(28) + 0);
            FS(1, F(3) + F(1));
            FS(0, F(2) + F(0));
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            skip_23 = 1;
        }
        if (!skip_23) {
            if (CMPU(R(22), 0x1u) == 0) {
                LFS(1, R(27) + 0);
                LFS(0, R(26) + 0);
                FS(1, F(3) + F(1));
                FS(0, F(2) + F(0));
                STFS(sp + 8, 1);
                STFS(sp + 12, 0);
                skip_23 = 1;
            }
            if (!skip_23) {
                LFS(1, R(25) + 0);
                LFS(0, R(24) + 0);
                FS(1, F(3) + F(1));
                FS(0, F(2) + F(0));
                STFS(sp + 8, 1);
                STFS(sp + 12, 0);
            }
        }
        { uint32_t s_ = R(23) & 63; R(0) = s_ > 31 ? 0 : R(20) << s_; }
        R(3) = R(21);
        R(0) = R(31) & R(0);
        R(7) = R(23);
        R(4) = sp + 8;
        R(6) = R(0) & 0xFFu;
        BL(0x808AFC2Cu, hle_fn_2_1422C0);
        NV_R(23, R(23) + 1);
        NV_R(29, R(29) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(23), 4);
        NV_R(28, R(28) + 4);
        NV_R(27, R(27) + 4);
        NV_R(26, R(26) + 4);
        NV_R(25, R(25) + 4);
        NV_R(24, R(24) + 4);
        NV_R(30, R(30) + 16);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 80;
}

/* 0x808AFC70: daTeamPukuPuku_c::initializeState_DelWait (its StateID's, sinit) */
static void tp_initializeState_DelWait(GM_CTX) {
    return;
}

/* 0x808AFC80: daTeamPukuPuku_c::finalizeState_DelWait (its StateID's, sinit) */
static void tp_finalizeState_DelWait(GM_CTX) {
    return;
}

/* 0x808AFC90: daTeamPukuPuku_c::executeState_DelWait (its StateID's, sinit) */
static void tp_executeState_DelWait(GM_CTX) {
    I2_FN(0x808AFC90u);
    NV_R(30, 0);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {
        R(3) = gm_u32(R(31) + 976);
        if (CMPS(R(3), 0) != 0) {
            BL(0x808AFCCCu, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) == 0) {
                NV_R(30, R(30) + 1);
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 4) == 0) {
        R(3) = R(28);
        R(4) = 0;
        BL(0x808AFCFCu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x808AFD20: daTeamPukuPuku_c::dtor (vtable 0x8097D470 + 0x48) */
static void tp_dtor(GM_CTX) {
    I2_FN(0x808AFD20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808AFD4Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808AFD5Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808AFD80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void tp_sinit(GM_CTX) {
    I2_FN(0x808AFD80u);
    gptr sp = gm_frame_sp;
    R(7) = TP_PROFILE;
    R(3) = R(7) + 240;
    R(6) = R(7) + 252;
    R(5) = R(7) + 264;
    R(4) = R(7) + 276;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 240));
    R(10) = gm_u32(R(7) + 252);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 3088;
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
    BL(0x808AFE04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 3088;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, TP_DATA_D598);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808AFE90;
    R(9) = gm_u32(sp + 24);
    R(5) = TP_BSS_F3E0;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 3088, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808AFE70u, __register_global_object_8076D820);
}

/* 0x808B0010: the profile's build (TOP_BG_FOR_CASTLE_LUDWIG): new daTopBGForCastleLudwig_c, its constructor inlined (the vtable 0x8097D610) */
static void tbfcl_build(GM_CTX) {
    I2_FN(0x808B0010u);
    R(3) = 2720;
    BL(0x808B0024u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808B0030u, hle_fn_2_1428A0);
    }
}

/* 0x808B0040: not read further (by use): no calls */
static void tbfcl_b0040(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x808B0050: daTopBGForCastleLudwig_c::daTopBGForCastleLudwig_c (by use: the build's constructor, the vtable 0x8097D610) */
static void tbfcl_ctor(GM_CTX) {
    I2_FN(0x808B0050u);
    NV_R(31, R(3));
    BL(0x808B0068u, hle___ct__5dEn_cFv);
    R(3) = R(31) + 1316;
    R(4) = TBFCL_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x808B007Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 1344, R(0));
    R(3) = R(31) + 1348;
    BL(0x808B008Cu, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31) + 1412;
    R(6) = 92;
    R(4) = RIDEABLEACTORCOLLIDER___CT;
    R(5) = D_80801F80;
    R(7) = 4;
    BL(0x808B00ACu, __construct_array_802DC9A0);
    R(3) = R(31) + 1780;
    R(6) = 228;
    R(4) = DBG_CTR_C___CT;
    R(5) = DBG_CTR_C___DT;
    R(7) = 4;
    BL(0x808B00CCu, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808B00F0: daTopBGForCastleLudwig_c::dtor (vtable 0x8097D610 + 0x48) */
static void tbfcl_dtor(GM_CTX) {
    I2_FN(0x808B00F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 228;
        R(4) = DBG_CTR_C___DT;
        R(6) = 4;
        R(3) = R(3) + 1780;
        BL(0x808B012Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1412;
        R(4) = D_80801F80;
        R(5) = 92;
        R(6) = 4;
        BL(0x808B0144u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x808B0150u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x808B015Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808B0168u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B0178u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B01A0: daTopBGForCastleLudwig_c::create (vtable 0x8097D610 + 0x8) */
static void tbfcl_create(GM_CTX) {
    I2_FN(0x808B01A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 652);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B01C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 656);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B01D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = TBFCL_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x808B01F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B0208u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B0220: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064BE0, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void tbfcl_createModel_220(GM_CTX) {
    I2_FN(0x808B0220u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808B0254u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = TBFCL_DATA_D5DC;
    R(4) = R(31) - 10760;
    R(3) = R(3) + 4;
    BL(0x808B0274u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) - 10760;
    BL(0x808B0284u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808B02A4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x808B02ACu, hle_fn_80064BE0);
    R(3) = R(30) + 1316;
    BL(0x808B02B4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808B02D0: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv, init__21RideableActorColliderFP13dStageActor_cffff, addToList__13BasicColliderFv; fields + 172, + 176, + 180, + 911 */
static void tbfcl_b02d0(GM_CTX) {
    I2_FN(0x808B02D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    LFS(0, R(3) + AC_POS_X);
    NV_R(31, TBFCL_RO_B920);
    LFS(6, R(3) + AC_POS_Y);
    LFS(4, R(31) + 40);
    NV_R(26, R(3));
    LFS(5, R(3) + AC_POS_Z);
    NV_R(24, 0);
    STFS(R(3) + 2692, 0);
    R(4) = R(26);
    LFS(3, R(31) + 44);
    R(5) = sp + 56;
    STFS(R(3) + 2704, 0);
    R(8) = sp + 8;
    LFS(2, R(31) + 48);
    R(6) = 3;
    STFS(R(3) + 2696, 6);
    LFS(1, R(31) + 52);
    STFS(R(3) + 2700, 5);
    LFS(0, R(31) + 56);
    STFS(R(3) + 2708, 6);
    STFS(R(3) + 2712, 5);
    STFS(R(3) + AC_SCALE_X, 4);
    STFS(R(3) + AC_SCALE_Y, 4);
    STFS(R(3) + AC_SCALE_Z, 4);
    STFS(sp + 8, 4);
    STFS(sp + 12, 4);
    STFS(sp + 16, 4);
    STFS(sp + 56, 3);
    STFS(sp + 60, 2);
    STFS(sp + 64, 1);
    STFS(sp + 68, 0);
    gm_set_u32(sp + 72, R(24));
    gm_set_u32(sp + 76, R(24));
    gm_set_u32(sp + 80, R(24));
    R(7) = gm_u8(R(3) + 911);
    R(3) = R(3) + 1780;
    BL(0x808B0384u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(26) + 1780;
    BL(0x808B038Cu, hle_entry__9dBg_ctr_cFv);
    LFS(3, R(31) + 60);
    R(4) = R(26);
    LFS(2, R(31) + 48);
    R(3) = R(26) + 2008;
    LFS(1, R(31) + 64);
    R(5) = sp + 56;
    LFS(0, R(31) + 68);
    R(8) = sp + 8;
    STFS(sp + 56, 3);
    R(6) = 3;
    STFS(sp + 60, 2);
    STFS(sp + 64, 1);
    STFS(sp + 68, 0);
    gm_set_u32(sp + 72, R(24));
    gm_set_u32(sp + 76, R(24));
    gm_set_u32(sp + 80, R(24));
    R(7) = gm_u8(R(26) + 911);
    BL(0x808B03D4u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(26) + 2008;
    BL(0x808B03DCu, hle_entry__9dBg_ctr_cFv);
    LFS(3, R(31) + 60);
    R(4) = R(26);
    LFS(2, R(31) + 72);
    R(3) = R(26) + 2236;
    LFS(1, R(31) + 64);
    R(5) = sp + 56;
    LFS(0, R(31) + 56);
    R(8) = sp + 8;
    STFS(sp + 56, 3);
    R(6) = 3;
    STFS(sp + 60, 2);
    STFS(sp + 64, 1);
    STFS(sp + 68, 0);
    gm_set_u32(sp + 72, R(24));
    gm_set_u32(sp + 76, R(24));
    gm_set_u32(sp + 80, R(24));
    R(7) = gm_u8(R(26) + 911);
    BL(0x808B0424u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(26) + 2236;
    BL(0x808B042Cu, hle_entry__9dBg_ctr_cFv);
    LFS(3, R(31) + 44);
    R(4) = R(26);
    LFS(2, R(31) + 76);
    R(3) = R(26) + 2464;
    LFS(1, R(31) + 64);
    R(5) = sp + 56;
    LFS(0, R(31) + 48);
    R(8) = sp + 8;
    STFS(sp + 56, 3);
    R(6) = 3;
    STFS(sp + 60, 2);
    STFS(sp + 64, 1);
    STFS(sp + 68, 0);
    gm_set_u32(sp + 72, R(24));
    gm_set_u32(sp + 76, R(24));
    gm_set_u32(sp + 80, R(24));
    R(7) = gm_u8(R(26) + 911);
    BL(0x808B0474u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(26) + 2464;
    BL(0x808B047Cu, hle_entry__9dBg_ctr_cFv);
    R(8) = R(31) + 8;
    R(10) = gm_u32(R(31) + 8);
    R(9) = gm_u32(R(8) + 4);
    NV_R(30, R(26));
    R(7) = gm_u32(R(8) + 8);
    NV_R(29, sp + 24);
    R(6) = gm_u32(R(8) + 12);
    NV_R(28, R(26) + 1412);
    R(5) = gm_u32(R(8) + 16);
    NV_R(27, 0);
    R(4) = gm_u32(R(8) + 20);
    NV_R(24, 0x80430000u);
    R(3) = gm_u32(R(8) + 24);
    NV_R(25, 3);
    R(0) = gm_u32(R(8) + 28);
    gm_set_u32(sp + 24, R(10));
    LFS(31, R(31) + 68);
    gm_set_u32(sp + 28, R(9));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(5));
    gm_set_u32(sp + 44, R(4));
    gm_set_u32(sp + 48, R(3));
    gm_set_u32(sp + 52, R(0));
    for (;;) {
        R(0) = gm_u8(R(24) - 25304);
        R(3) = R(28);
        LFS(1, R(29) + 0);
        R(4) = R(26);
        LFS(2, R(31) + 72);
        LFS(0, R(29) + 4);
        FS(1, F(31) * F(1));
        gm_set_u8(R(30) + 1486, (uint8_t)R(0));
        FU(4) = FU(2);
        FS(3, F(31) * F(0));
        gm_set_u8(R(30) + 1481, (uint8_t)R(25));
        BL(0x808B050Cu, hle_init__21RideableActorColliderFP13dStageActor_cffff);
        R(3) = R(28);
        BL(0x808B0514u, hle_addToList__13BasicColliderFv);
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        NV_R(28, R(28) + 92);
        NV_R(30, R(30) + 92);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)sp + 136; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 128; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 128;
}

/* 0x808B0550: daTopBGForCastleLudwig_c::execute (vtable 0x8097D610 + 0x20) */
static void tbfcl_execute(GM_CTX) {
    I2_FN(0x808B0550u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808B0580u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 660);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B0594u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(29) + 1412);
    NV_R(30, 0);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B05B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 92);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, R(29) + 1780);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x808B05D0u, hle_calc__9dBg_ctr_cFv);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 228);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808B0600: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; fields + 172, + 176, + 180 (by use) */
static void tbfcl_calcModel_600(GM_CTX) {
    I2_FN(0x808B0600u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x808B0628u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x808B0634u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808B0640u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x808B0660: daTopBGForCastleLudwig_c::doDelete (vtable 0x8097D610 + 0x14) */
static void tbfcl_doDelete(GM_CTX) {
    I2_FN(0x808B0660u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1780);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x808B068Cu, hle_release__9dBg_ctr_cFv);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 228);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, R(29) + 1412);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x808B06ACu, hle_fn_800DAED0);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 92);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808B06E0: daTopBGForCastleLudwig_c::draw (vtable 0x8097D610 + 0x2C) */
static void tbfcl_draw(GM_CTX) {
    I2_FN(0x808B06E0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B06FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808B0710: not read further (by use): no calls; fields + 176 */
static void tbfcl_b0710(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(1, R(3) + AC_POS_Y);
    { uint32_t ea_ = (R(4) - 18064); FU(0) = ld64(base, ea_); }
    F(1) = F(1) - F(0);
    F(1) = frsp(F(1));
}

/* 0x808B0730: (empty; no StateID or vtable here refers to it) (by use) */
static void tbfcl_noop_b0730(GM_CTX) {
    return;
}

/* 0x808B0740: (empty; no StateID or vtable here refers to it) (by use) */
static void tbfcl_noop_b0740(GM_CTX) {
    return;
}

/* 0x808B0750: (empty; no StateID or vtable here refers to it) (by use) */
static void tbfcl_noop_b0750(GM_CTX) {
    return;
}

/* 0x808B0760: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void tbfcl_sinit(GM_CTX) {
    I2_FN(0x808B0760u);
    gptr sp = gm_frame_sp;
    R(12) = TBFCL_PROFILE;
    R(5) = R(12) + 728;
    R(4) = R(12) + 740;
    R(3) = R(12) + 752;
    NV_R(30, R(12) + 764);
    R(11) = gm_u32(R(12) + 728);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 740);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 752);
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
    BL(0x808B07E0u, hle_fn_2_142890);
    NV_R(29, 0x809A0000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) - 3028;
    BL(0x808B07F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 3028;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = TBFCL_DATA_D8F8;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_808B08F0;
    R(8) = gm_u32(sp + 8);
    R(5) = TBFCL_BSS_F420;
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
    gm_set_u32(R(29) - 3028, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x808B0864u, __register_global_object_8076D820);
}

/* 0x808B0C30: the profile's build (TORCHILIGHT): new daTorchiLight_c, its constructor inlined (the vtable 0x8097D9A0) */
static void to_build(GM_CTX) {
    I2_FN(0x808B0C30u);
    gptr sp = gm_frame_sp;
    R(3) = 1528;
    BL(0x808B0C50u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B0C60u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = TO_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x808B0C74u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x808B0C84u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1072, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1088;
        gm_set_u32(R(29) + 1076, R(31));
        gm_set_u32(R(29) + 1080, R(30));
        gm_set_u32(R(29) + 1084, R(30));
        BL(0x808B0CA4u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(29) + 1132;
        gm_set_u32(R(29) + 1116, R(30));
        gm_set_u32(R(29) + 1120, R(31));
        gm_set_u32(R(29) + 1124, R(30));
        gm_set_u32(R(29) + 1128, R(30));
        BL(0x808B0CC8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1120, R(3));
        R(3) = R(29) + 1164;
        gm_set_u32(R(29) + 1160, R(30));
        BL(0x808B0CE0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, R(29) + 1192);
        R(3) = R(31);
        BL(0x808B0CECu, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(3));
        R(3) = 0x80940000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(31) + 276, R(30));
        LFS(0, F_0_B980);
        gm_set_u32(R(31) + 280, R(30));
        gm_set_u8(R(31) + 284, (uint8_t)R(30));
        gm_set_u8(R(31) + 285, (uint8_t)R(30));
        gm_set_u32(R(31) + 288, R(30));
        gm_set_u32(R(31) + 292, R(30));
        gm_set_u32(R(29) + 1488, R(4));
        STFS(R(29) + 1504, 0);
        gm_set_u32(R(29) + 1508, R(30));
        gm_set_u32(R(29) + 1512, R(30));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808B0D50: daTorchiLight_c::create (vtable 0x8097D9A0 + 0x8) */
static void to_create(GM_CTX) {
    I2_FN(0x808B0D50u);
    gptr sp = gm_frame_sp;
    NV_R(31, TO_RO_B980);
    NV_R(30, R(3));
    BL(0x808B0D74u, hle_fn_2_143670);
    R(3) = R(30);
    R(4) = R(30) + 1164;
    BL(0x808B0D80u, hle_fn_2_143800);
    R(3) = 0x80430000u;
    LFS(5, R(31) + 8);
    LFS(0, F_256);
    LFS(2, R(31) + 12);
    R(5) = 0x80430000u;
    LFS(1, R(31) + 16);
    R(3) = R(30) + 916;
    FS(4, F(2) + F(0));
    LFS(0, F_80);
    LFS(2, R(31) + 20);
    R(4) = TO_SID_STILL;
    FS(3, F(1) + F(0));
    LFS(1, R(31) + 0);
    LFS(0, R(31) + 24);
    STFS(R(30) + AC_POS_Z, 5);
    STFS(R(30) + 792, 2);
    STFS(R(30) + 796, 2);
    STFS(R(30) + 824, 4);
    STFS(R(30) + 828, 4);
    STFS(R(30) + 832, 3);
    STFS(R(30) + 836, 3);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 0);
    R(12) = gm_u32(R(30) + 916);
    STFS(sp + 8, 4);
    R(12) = gm_u32(R(12) + 24);
    STFS(sp + 12, 4);
    STFS(sp + 16, 3);
    STFS(sp + 20, 3);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B0E00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808B0E20: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1008, + 1072 (by use) */
static void to_createModel_e20(GM_CTX) {
    I2_FN(0x808B0E20u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, TO_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808B0E60u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x808B0E78u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(31) + 36;
    BL(0x808B0E88u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 24;
    R(5) = R(29) + 976;
    R(6) = 812;
    R(7) = 1;
    R(8) = 0;
    BL(0x808B0EACu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x808B0EB4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(31) + 48;
    BL(0x808B0EC0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1072, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(30));
    BL(0x808B0EE8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1072);
    R(3) = R(29) + 1076;
    gm_set_u32(sp + 32, R(0));
    R(4) = R(29) + 1008;
    R(5) = sp + 32;
    R(6) = 0;
    R(7) = 0;
    BL(0x808B0F08u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1008;
    LFS(1, F_0_B980);
    R(4) = R(29) + 1076;
    BL(0x808B0F1Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1004;
    R(4) = R(31) + 48;
    BL(0x808B0F28u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1120;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    R(7) = 0;
    R(8) = 1;
    BL(0x808B0F50u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(29) + 1120;
    R(4) = R(29) + 1008;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x808B0F6Cu, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(29) + 1008);
    R(3) = R(29) + 1008;
    R(4) = R(29) + 1120;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B0F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 976;
    BL(0x808B0F8Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808B0FB0: not read further (by use): no calls */
static void to_b0fb0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1488; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(5) = 2;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808B0FD0: daTorchiLight_c::execute (vtable 0x8097D9A0 + 0x20) */
static void to_execute(GM_CTX) {
    I2_FN(0x808B0FD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808B0FF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808B1000u, hle_fn_2_1439D0);
    R(3) = R(31);
    BL(0x808B1008u, hle_fn_2_143900);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808B1014u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B1030: daTorchiLight_c::draw (vtable 0x8097D9A0 + 0x2C) */
static void to_draw(GM_CTX) {
    I2_FN(0x808B1030u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1008);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1008;
    { ctx->lr = 0x808B1058u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1488);
    R(3) = R(31) + 1488;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B106Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B1090: daTorchiLight_c::deleteReady (vtable 0x8097D9A0 + 0x38) */
static void to_deleteReady(GM_CTX) {
    return;
}

/* 0x808B10A0: daTorchiLight_c::doDelete (vtable 0x8097D9A0 + 0x14) */
static void to_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808B10B0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 172, + 176, + 180, + 1488, + 1516 */
static void to_b10b0(GM_CTX) {
    I2_FN(0x808B10B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, TO_RO_B980);
    NV_R(30, R(3));
    LFS(1, R(31) + 28);
    R(4) = gm_u32(R(3) + 1516);
    LFS(3, R(3) + AC_POS_Z);
    R(0) = R(4) + 1;
    LFS(2, R(3) + AC_POS_X);
    gm_set_u32(R(3) + 1516, R(0));
    R(0) = ((int32_t)R(0) * 900);
    LFS(0, R(3) + AC_POS_Y);
    R(4) = sp + 8;
    STFS(sp + 12, 2);
    FS(0, F(1) + F(0));
    st16(base, sp + 8, R(0));
    STFS(sp + 16, 0);
    STFS(sp + 20, 3);
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 32);
    FS(1, F(0) * F(1));
    BL(0x808B1118u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(5, R(31) + 4);
    R(3) = R(30) + 1488;
    LFS(0, sp + 16);
    FS(4, F(1) * F(5));
    LFS(3, R(31) + 36);
    LFS(2, sp + 12);
    LFS(1, sp + 20);
    FS(3, F(3) * F(4));
    STFS(R(30) + 1496, 0);
    STFS(R(30) + 1492, 2);
    FS(0, F(3) + F(5));
    STFS(R(30) + 1500, 1);
    STFS(R(30) + 1504, 0);
    R(12) = gm_u32(R(30) + 1488);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B115Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808B1180: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180 (by use) */
static void to_calcModel_1180(GM_CTX) {
    I2_FN(0x808B1180u);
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
    BL(0x808B11BCu, hle_fn_80064AF0);
    LFS(3, sp + 16);
    R(3) = sp + 24;
    LFS(2, sp + 12);
    LFS(1, sp + 8);
    BL(0x808B11D0u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1008;
    R(4) = sp + 24;
    BL(0x808B11DCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808B11E8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808B11F4u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808B1210: daTorchiLight_c::initializeState_Still (its StateID's, sinit) */
static void to_initializeState_Still(GM_CTX) {
    return;
}

/* 0x808B1220: daTorchiLight_c::finalizeState_Still (its StateID's, sinit) */
static void to_finalizeState_Still(GM_CTX) {
    return;
}

/* 0x808B1230: daTorchiLight_c::executeState_Still (its StateID's, sinit) */
static void to_executeState_Still(GM_CTX) {
    I2_FN(0x808B1230u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1120);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1120;
    { ctx->lr = 0x808B1258u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1076);
    R(3) = R(31) + 1076;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B126Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808B1280: daTorchiLight_c::dtor (vtable 0x8097D9A0 + 0x48) */
static void to_dtor(GM_CTX) {
    I2_FN(0x808B1280u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x4A8u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x808B12C4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x808B12D8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1164;
    R(4) = -1;
    BL(0x808B12E4u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29) + 1120;
    R(4) = -1;
    BL(0x808B12F0u, hle___dt__Q23m3d8anmClr_cFv);
    R(3) = R(29) + 1076;
    R(4) = -1;
    BL(0x808B12FCu, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1008;
    R(4) = -1;
    BL(0x808B1308u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x808B1314u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x808B1320u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808B1330u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808B1350: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void to_sinit(GM_CTX) {
    I2_FN(0x808B1350u);
    gptr sp = gm_frame_sp;
    R(7) = TO_PROFILE;
    R(3) = R(7) + 308;
    R(6) = R(7) + 320;
    R(5) = R(7) + 332;
    R(4) = R(7) + 344;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 308));
    R(10) = gm_u32(R(7) + 320);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 2960;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 332);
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
    BL(0x808B13D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 2960;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, TO_DATA_DAD8);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808B1460;
    R(9) = gm_u32(sp + 24);
    R(5) = TO_BSS_F460;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 2960, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808B1440u, __register_global_object_8076D820);
}

/* 0x808B15E0: the profile's build (TORIDE_KOKOOPA_DEMO): new daTorideKokoopaDemo_c, its constructor inlined (the vtable 0x8097DB44) */
static void tkd_build(GM_CTX) {
    I2_FN(0x808B15E0u);
    R(3) = 1008;
    BL(0x808B15F8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B1608u, __ct__13dActorState_cFv_80066FC0);
        R(0) = 0;
        gm_set_u32(R(31) + 984, R(0));
        R(3) = TKD_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808B1640: not read further (by use): no calls; fields + 4 */
static void tkd_b1640(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 992, R(0));
}

/* 0x808B1650: daTorideKokoopaDemo_c::doDelete (vtable 0x8097DB44 + 0x14) */
static void tkd_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808B1660: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 992 */
static void tkd_b1660(GM_CTX) {
    R(0) = gm_u32(R(3) + 992);
    R(3) = TKD_RO_B9A8;
    R(4) = 0;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = ld16(base, (R(3) + R(0)));
    hle_search__7fBase_cF6ActorsP7fBase_c(ctx, base); return;
}

/* 0x808B1680: not read further (by use): calls fn_8019bd90__11SndSceneMgrFi */
static void tkd_b1680(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23384);
    fn_8019bd90__11SndSceneMgrFi_8019BC50(ctx, base); return;
}

/* 0x808B1690: not read further (by use): calls fn_8019be60__11SndSceneMgrFi */
static void tkd_b1690(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23384);
    fn_8019be60__11SndSceneMgrFi_8019BD20(ctx, base); return;
}

/* 0x808B16A0: not read further (by use): no calls; fields + 992 */
static void tkd_b16a0(GM_CTX) {
    GM_FN(0x808B16A0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = 45;
    R(4) = 40;
    R(0) = gm_u32(R(3) + 992);
    R(3) = 17;
    st16(base, sp + 8, R(3));
    R(3) = sp + 8;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    st16(base, sp + 10, R(5));
    st16(base, sp + 12, R(5));
    st16(base, sp + 14, R(5));
    st16(base, sp + 16, R(5));
    st16(base, sp + 18, R(4));
    st16(base, sp + 20, R(5));
    R(3) = (int16_t)ld16(base, (R(3) + R(0)));
}

/* 0x808B16F0: not read further (by use): no calls */
static void tkd_b16f0(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = 1;
    R(4) = gm_u32(R(4) - 24816);
    gm_set_u32(R(4) + 348, R(0));
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x808B1710: (empty; no StateID or vtable here refers to it) (by use) */
static void tkd_noop_b1710(GM_CTX) {
    return;
}

/* 0x808B1720: not read further (by use): calls fn_8005CDD0, search__7fBase_cFUi, tkd_b16a0, fn_8005CCD0; fields + 96, + 864, + 976, + 984 */
static void tkd_b1720(GM_CTX) {
    I2_FN(0x808B1720u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 864);
    NV_R(30, gm_u32(DAPYDEMOMNG_C_MSPINSTANCE));
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(30);
            BL(0x808B17A0u, hle_fn_8005CDD0);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = gm_u32(R(31) + 984);
            BL(0x808B17B0u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 96);
                R(4) = D_80358704;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x808B17D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = R(31);
            BL(0x808B17D8u, hle_fn_2_143EF0);
            R(4) = gm_u32(R(31) + 864);
            gm_set_u32(R(31) + 976, R(3));
            R(0) = R(4) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = gm_u32(R(3) + 984);
            BL(0x808B17F4u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(4) = gm_u32(R(31) + 976);
            { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(31) + 976, R(0));
            if (CR_BIT(ctx, 1)) {
                return;
            }
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x808B181Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358704;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x808B1834u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = gm_u32(R(3) + 984);
            BL(0x808B185Cu, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(29, R(3));
            if (CR_BIT(ctx, 2)) {
                return;
            }
            R(3) = R(30);
            R(4) = 1;
            BL(0x808B1874u, hle_fn_8005CCD0);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80358784;
            ctx->ctr = R(12);
            { ctx->lr = 0x808B1898u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 280);
            ctx->ctr = R(12);
            { ctx->lr = 0x808B18ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = 140;
            gm_set_u32(R(31) + 976, R(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            R(4) = gm_u32(R(3) + 976);
            { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 976, R(0));
            if (!CR_BIT(ctx, 1)) {
                R(0) = gm_u32(R(3) + 992);
                if (CMPS(R(0), 5) == 0) {
                    R(4) = 0x80430000u;
                    R(0) = 1;
                    R(4) = gm_u32(R(4) - 24816);
                    gm_set_u32(R(4) + 352, R(0));
                }
                R(5) = 0x80430000u;
                R(5) = gm_u32(R(5) - 24816);
                R(0) = 0;
                R(4) = D_803526F0;
                gm_set_u32(R(5) + 348, R(0));
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x808B1918u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x808B1780u, hle_fn_8005CCD0);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = gm_u32(R(31) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x808B1940: not read further (by use): calls fn_8001CD20 */
static void tkd_b1940(GM_CTX) {
    I2_FN(0x808B1940u);
    R(4) = 0x80430000u;
    NV_R(31, 1);
    NV_R(30, R(3));
    R(5) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
    R(4) = 0x80430000u;
    gm_set_u8(R(5) + 3018, (uint8_t)R(31));
    R(4) = gm_u32(R(4) - 24816);
    gm_set_u32(R(4) + 348, R(31));
    BL(0x808B1978u, fn_8001CD20);
    gm_set_u32(R(30) + 864, R(31));
}

/* 0x808B19A0: (empty; no StateID or vtable here refers to it) (by use) */
static void tkd_noop_b19a0(GM_CTX) {
    return;
}

/* 0x808B19B0: not read further (by use): calls fn_8005CCD0, sub_8019C390_8019C250, GameMgrBossEndFunc_8001CDB0, search__7fBase_cFUi, fn_8001CE60, setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e; fields + 864 */
static void tkd_b19b0(GM_CTX) {
    I2_FN(0x808B19B0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 864);
    R(6) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    if (CMPU(R(5), 0x9u) > 0) {
        return;
    }
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = TKD_DATA_DB1C;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x808B19F0u: {
        R(3) = R(6);
        R(4) = 2;
        BL(0x808B19FCu, hle_fn_8005CCD0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x808B1A14u: {
        R(0) = gm_u32(R(3) + 996);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = R(5) + 1;
        gm_set_u32(R(3) + 864, R(0));
        return;
    }
    case 0x808B1A2Cu: {
        R(3) = R(6);
        R(4) = 3;
        BL(0x808B1A38u, hle_fn_8005CCD0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 0;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x808B1A50u, sub_8019C390_8019C250);
        R(3) = gm_u32(R(31) + 864);
        R(0) = 260;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x808B1A68u: {
        R(4) = gm_u32(R(3) + 976);
        { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(3) + 976, R(0));
        if (CR_BIT(ctx, 1)) {
            return;
        }
        R(4) = 0x80430000u;
        R(0) = 1;
        R(4) = gm_u32(R(4) - 23768);
        gm_set_u8(R(4) + 1100, (uint8_t)R(0));
        BL(0x808B1A8Cu, GameMgrBossEndFunc_8001CDB0);
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x808B1A9Cu: {
        R(4) = 0x80430000u;
        R(4) = gm_u32(R(4) - 23768);
        R(0) = gm_u32(R(4) + 1092);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = R(5) + 1;
        R(4) = 1;
        gm_set_u32(R(3) + 976, R(4));
        gm_set_u32(R(3) + 864, R(0));
        return;
    }
    case 0x808B1AC4u: {
        R(4) = gm_u32(R(3) + 976);
        { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(3) + 976, R(0));
        if (CR_BIT(ctx, 1)) {
            return;
        }
        R(3) = gm_u32(R(3) + 984);
        BL(0x808B1ADCu, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 3;
            gm_set_u32(R(3) + 896, R(0));
            R(12) = gm_u32(R(3) + 96);
            R(4) = D_80358804;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x808B1B04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x808B1B14u: {
        R(3) = R(6);
        R(4) = 4;
        BL(0x808B1B20u, hle_fn_8005CCD0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = gm_u32(R(31) + 864);
        R(0) = 200;
        gm_set_u32(R(31) + 976, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x808B1B40u: {
        R(4) = gm_u32(R(3) + 976);
        { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(3) + 976, R(0));
        if (CR_BIT(ctx, 1)) {
            return;
        }
        R(4) = 0;
        BL(0x808B1B58u, fn_8001CE60);
        R(3) = gm_u32(R(31) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    case 0x808B1B68u: {
        R(3) = 3;
        R(4) = 0;
        R(5) = 0;
        R(6) = 5;
        BL(0x808B1B7Cu, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
    }
    case 0x808B1B7Cu: {
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x808B1B90: not read further (by use): no calls */
static void tkd_b1b90(GM_CTX) {
    R(3) = 1;
}

/* 0x808B1BA0: daTorideKokoopaDemo_c::dtor (vtable 0x8097DB44 + 0x48) */
static void tkd_dtor(GM_CTX) {
    I2_FN(0x808B1BA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808B1BD0u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B1BE0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B1C00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void tkd_sinit(GM_CTX) {
    I2_FN(0x808B1C00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, TKD_PROFILE);
    R(5) = R(29) + 368;
    R(11) = gm_u32(R(29) + 368);
    R(4) = R(29) + 380;
    R(3) = R(29) + 392;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, TKD_BSS_F4A0);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 440);
    R(8) = gm_u32(R(29) + 380);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 392);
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
    BL(0x808B1C80u, hle_fn_2_144700);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x808B1C90u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, TKD_DATA_DD20);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x808B0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) + 7744;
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
    BL(0x808B1CFCu, __register_global_object_8076D820);
    R(5) = R(29) + 404;
    R(4) = R(29) + 416;
    R(3) = R(29) + 428;
    R(11) = gm_u32(R(29) + 404);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 484);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 416);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 428);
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
    BL(0x808B1D58u, hle_fn_2_1446F0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x808B1D68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 7744;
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
    BL(0x808B1DC8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x808B1EA0: not read further (by use): no calls */
static void tkd_b1ea0(GM_CTX) {
    R(3) = D_80352730;
}

/* 0x808B1EB0: not read further (by use): no calls */
static void tkd_b1eb0(GM_CTX) {
    R(3) = D_803526B0;
}

/* 0x808B21A0: the profile's build (UNIT_CHIKUWA): new daUnitChikuwa_c, its constructor inlined (the vtable 0x8097DDE8) */
static void uc_build(GM_CTX) {
    I2_FN(0x808B21A0u);
    R(3) = 396;
    BL(0x808B21BCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B21CCu, hle___ct__8dActor_cFv);
        R(3) = R(30) + 296;
        R(4) = UC_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x808B21E0u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(30) + 324;
        BL(0x808B21E8u, hle_fn_8016A2F0);
        NV_R(31, 0);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 336, R(3));
        R(3) = R(30) + 348;
        gm_set_u32(R(30) + 340, R(31));
        gm_set_u32(R(30) + 344, R(31));
        BL(0x808B2208u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 336, R(3));
        gm_set_u32(R(30) + 376, R(31));
    }
    R(3) = R(30);
}

/* 0x808B2240: daUnitChikuwa_c::create (vtable 0x8097DDE8 + 0x8) */
static void uc_create(GM_CTX) {
    I2_FN(0x808B2240u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(6) = UC_DATA_DD94;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 296;
    R(5) = gm_u32(D_8042AE10);
    R(4) = 2048;
    BL(0x808B2278u, hle_fn_8016A960);
    R(3) = R(31);
    BL(0x808B2280u, hle_fn_2_144BA0);
    R(3) = R(31) + 296;
    BL(0x808B2288u, hle_fn_8016A9B0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B22A0: daUnitChikuwa_c::execute (vtable 0x8097DDE8 + 0x20) */
static void uc_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x808B22B0: daUnitChikuwa_c::draw (vtable 0x8097DDE8 + 0x2C) */
static void uc_draw(GM_CTX) {
    I2_FN(0x808B22B0u);
    { uint32_t ea_ = R(3) + 324; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B22CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808B22E0: daUnitChikuwa_c::doDelete (vtable 0x8097DDE8 + 0x14) */
static void uc_doDelete(GM_CTX) {
    I2_FN(0x808B22E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808B22F8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 316);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 336);
        R(3) = R(31) + 336;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B2318u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 324);
        R(3) = R(31) + 324;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B232Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 296;
        BL(0x808B2334u, hle_fn_8016A880);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B2350: not read further (by use): calls uc_b2450 */
static void uc_b2350(GM_CTX) {
    I2_FN(0x808B2350u);
    BL(0x808B2360u, hle_fn_2_144CA0);
    R(3) = 1;
}

/* 0x808B2380: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationYXZ__4mMtxFPsPsPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 256, + 258, + 260, + 380, + 384, + 388 (by use) */
static void uc_calcModel_2380(GM_CTX) {
    I2_FN(0x808B2380u);
    gptr sp = gm_frame_sp;
    R(4) = UC_BSS_F520;
    NV_R(31, R(3));
    LFS(1, R(3) + 384);
    LFS(0, R(4) + 8);
    LFS(4, R(3) + 380);
    FS(2, F(1) + F(0));
    LFS(0, R(4) + 4);
    LFS(3, R(3) + 388);
    FS(1, F(4) + F(0));
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = R(3) + 124;
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    BL(0x808B23E4u, PSMTXTrans_801C0BD0);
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
    BL(0x808B2410u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 324;
    R(4) = R(31) + 124;
    BL(0x808B241Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 324;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808B2428u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 324;
    R(4) = 0;
    BL(0x808B2434u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808B2450: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii, setEntryByte34__Q23m3d11anmTexPat_cFUci ..; fields + 172, + 176, + 180, + 324 (by use) */
static void uc_createModel_2450(GM_CTX) {
    I2_FN(0x808B2450u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = UC_DATA_DDB4;
    NV_R(30, 0x80980000u);
    NV_R(29, R(3));
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) - 8752;
    R(3) = R(6) + 4;
    BL(0x808B248Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(3) = sp + 20;
    R(4) = R(30) - 8752;
    BL(0x808B249Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 324;
    R(4) = sp + 8;
    R(5) = R(29) + 296;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x808B24C0u, hle_fn_8016A3A0);
    R(3) = sp + 20;
    R(4) = R(30) - 8752;
    BL(0x808B24CCu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 336;
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(31));
    R(6) = R(29) + 296;
    R(7) = 0;
    R(8) = 1;
    BL(0x808B24F0u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(29) + 336;
    R(4) = 1;
    R(5) = 0;
    BL(0x808B2500u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    NV_R(31, 0x80940000u);
    R(3) = R(29) + 336;
    LFS(1, F_0_B9B8);
    R(4) = 0;
    BL(0x808B2514u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) - 17992);
    R(3) = R(29) + 336;
    R(4) = 0;
    BL(0x808B2524u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(12) = gm_u32(R(29) + 324);
    R(3) = R(29) + 324;
    R(4) = R(29) + 336;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B253Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 324;
    R(4) = 0;
    BL(0x808B2548u, SetSoftLight_MapObj__8dGameComFRQ23m3d6bmdl_ci_800B42B0);
    R(4) = 0x80940000u;
    LFS(3, R(29) + AC_POS_Z);
    LFS(1, R(29) + AC_POS_X);
    R(3) = R(29);
    LFS(2, F_8_B9BC);
    LFS(0, R(29) + AC_POS_Y);
    FS(1, F(1) - F(2));
    LFS(4, R(29) + AC_POS_X);
    FS(0, F(0) + F(2));
    LFS(2, R(29) + AC_POS_Y);
    STFS(R(29) + 380, 4);
    STFS(R(29) + 384, 2);
    STFS(R(29) + 388, 3);
    STFS(R(29) + AC_POS_X, 1);
    STFS(R(29) + AC_POS_Y, 0);
    STFS(R(29) + AC_LAST_POS_X, 1);
    STFS(R(29) + AC_LAST_POS_Y, 0);
    STFS(R(29) + 192, 3);
    BL(0x808B2594u, hle_fn_2_144BD0);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x808B25C0: daUnitChikuwa_c::dtor (vtable 0x8097DDE8 + 0x48) */
static void uc_dtor(GM_CTX) {
    I2_FN(0x808B25C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 336;
        BL(0x808B25F0u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 324;
        R(4) = -1;
        BL(0x808B25FCu, hle_fn_8016A340);
        R(3) = R(30) + 296;
        R(4) = -1;
        BL(0x808B2608u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808B2614u, hle___dt__8dActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B2624u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B2640: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void uc_sinit(GM_CTX) {
    R(6) = 0x809A0000u;
    R(0) = gm_u8(UC_BSS_F52C);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(4) = 0x80430000u;
    R(3) = R(4) - 20856;
    R(0) = 1;
    R(5) = UC_BSS_F520;
    LFS(0, R(3) + 4);
    LFS(1, D_8042AE88);
    STFS(R(5) + 4, 1);
    STFS(R(5) + 8, 0);
    gm_set_u8(R(6) - 2772, (uint8_t)R(0));
}

/* 0x808B2680: the profile's build (UNIT_RAIL): new daUnitRail_c, its constructor inlined (the vtable 0x8097E0E8) */
static void ur_build(GM_CTX) {
    I2_FN(0x808B2680u);
    R(3) = 340;
    BL(0x808B2698u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B26A8u, hle___ct__8dActor_cFv);
        R(3) = R(31) + 296;
        R(4) = UR_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808B26BCu, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(31) + 324;
        BL(0x808B26C4u, hle_fn_8016A2F0);
    }
    R(3) = R(31);
}

/* 0x808B26E0: daUnitRail_c::create (vtable 0x8097E0E8 + 0x8) */
static void ur_create(GM_CTX) {
    I2_FN(0x808B26E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(6) = UR_DATA_DFA8;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 296;
    R(5) = gm_u32(D_8042AE10);
    R(4) = 1024;
    BL(0x808B2718u, hle_fn_8016A960);
    R(3) = R(31);
    BL(0x808B2720u, hle_fn_2_145150);
    R(3) = R(31) + 296;
    BL(0x808B2728u, hle_fn_8016A9B0);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25052);
    R(0) = rotl32(R(0), 24) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 0)) {
        if (CMPS(R(0), 1) <= 0) {
            R(4) = 0;
            BL(0x808B2758u, fn_80089DE0);
            R(12) = gm_u32(R(3) + 0);
            R(4) = gm_u32(R(3) + 228);
            R(12) = gm_u32(R(12) + 52);
            R(5) = gm_u32(R(31) + 328);
            ctx->ctr = R(12);
            { ctx->lr = 0x808B2770u; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u8(R(31) + 336, (uint8_t)R(3));
            NV_R(31, gm_u32(sp + 12));
            R(3) = 1;
            return;
        }
    }
    if (CMPS(R(0), 2) != 0) {
        NV_R(31, gm_u32(sp + 12));
        R(3) = 1;
        return;
    }
    R(4) = 1;
    BL(0x808B2780u, fn_80089DE0);
    R(12) = gm_u32(R(3) + 0);
    R(4) = gm_u32(R(3) + 228);
    R(12) = gm_u32(R(12) + 52);
    R(5) = gm_u32(R(31) + 328);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B2798u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u8(R(31) + 336, (uint8_t)R(3));
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B27C0: daUnitRail_c::execute (vtable 0x8097E0E8 + 0x20) */
static void ur_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x808B27D0: daUnitRail_c::draw (vtable 0x8097E0E8 + 0x2C) */
static void ur_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808B27E0: daUnitRail_c::doDelete (vtable 0x8097E0E8 + 0x14) */
static void ur_doDelete(GM_CTX) {
    I2_FN(0x808B27E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808B27F8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 316);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 324);
        R(3) = R(31) + 324;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B2818u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 296;
        BL(0x808B2820u, hle_fn_8016A880);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B2840: daUnitRail_c::deleteReady (vtable 0x8097E0E8 + 0x38) */
static void ur_deleteReady(GM_CTX) {
    I2_FN(0x808B2840u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = gm_u32(R(4) - 25052);
    R(0) = rotl32(R(0), 24) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 0)) {
        if (CMPS(R(0), 1) <= 0) {
            R(0) = gm_u8(R(3) + 336);
            if (CMPS(R(0), 0) == 0) {
                return;
            }
            R(3) = R(4);
            R(4) = 0;
            BL(0x808B2894u, fn_80089DE0);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(12) = gm_u32(R(3) + 0);
            R(4) = gm_u32(R(31) + 328);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x808B28B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    if (CMPS(R(0), 2) != 0) {
        return;
    }
    R(0) = gm_u8(R(3) + 336);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(4);
        R(4) = 1;
        BL(0x808B28CCu, fn_80089DE0);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = gm_u32(R(31) + 328);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x808B28E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808B2900: not read further (by use): calls ur_b2be0 */
static void ur_b2900(GM_CTX) {
    I2_FN(0x808B2900u);
    BL(0x808B2910u, hle_fn_2_145430);
    R(3) = 1;
}

/* 0x808B2930: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationYXZ__4mMtxFPsPsPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 4, + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ur_calcModel_2930(GM_CTX) {
    I2_FN(0x808B2930u);
    gptr sp = gm_frame_sp;
    R(4) = UR_DATA_DE54;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(3, R(3) + AC_POS_Z);
    R(0) = rotl32(R(0), 3) & 0x7F8u;
    R(6) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = R(4) + R(0);
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(4) + 88);
    LFS(4, R(3) + AC_POS_X);
    FS(2, F(1) + F(0));
    LFS(0, R(4) + 84);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = R(3) + 124;
    FS(1, F(4) + F(0));
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(6));
    st16(base, sp + 22, R(5));
    st16(base, sp + 24, R(0));
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    BL(0x808B29A0u, PSMTXTrans_801C0BD0);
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
    BL(0x808B29CCu, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 324;
    R(4) = R(31) + 124;
    BL(0x808B29D8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 324;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808B29E4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 324;
    R(4) = 0;
    BL(0x808B29F0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808B2A10: not read further (by use): calls ur_b2b20 */
static void ur_b2a10(GM_CTX) {
    I2_FN(0x808B2A10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = sp + 12;
    NV_R(31, UR_DATA_DE54);
    NV_R(29, R(3));
    R(4) = gm_u32(R(4) - 25128);
    R(0) = gm_u32(R(4) + 64);
    R(4) = 1;
    NV_R(30, rotl32(R(0), 2) & 0xFFFFFFFCu);
    R(6) = R(31) + R(30);
    R(0) = gm_u32(R(6) + 4);
    gm_set_u32(sp + 12, R(0));
    BL(0x808B2A5Cu, hle_fn_2_145370);
    R(3) = R(31) + R(30);
    R(5) = sp + 8;
    R(0) = gm_u32(R(3) + 24);
    R(3) = R(29);
    gm_set_u32(sp + 8, R(0));
    R(4) = 2;
    BL(0x808B2A78u, hle_fn_2_145370);
}

/* 0x808B2AA0: not read further (by use): calls fn_80168400, GetResMat__Q34nw4r3g3d6ResMdlCFPCc */
static void ur_b2aa0(GM_CTX) {
    I2_FN(0x808B2AA0u);
    gptr sp = gm_frame_sp;
    R(3) = R(3) + 324;
    BL(0x808B2AB4u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = UR_DATA_DFC4;
    BL(0x808B2AC8u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    R(5) = R(3) + 424;
    R(0) = gm_u32(R(5) + 0);
    R(4) = 0x80430000u;
    R(3) = UR_DATA_DE54;
    R(0) = R(0) & 0xFFFF7FFFu;
    gm_set_u32(R(5) + 0, R(0));
    R(4) = gm_u32(R(4) - 25128);
    R(0) = gm_u32(R(4) + 64);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(3) = R(3) + R(0);
    LFS(0, R(3) + 44);
    STFS(R(5) + 80, 0);
    LFS(0, R(3) + 48);
    STFS(R(5) + 84, 0);
}

/* 0x808B2B20: not read further (by use): calls fn_80168400, GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv, GetResMat__Q34nw4r3g3d6ResMdlCFUl, GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor, DCStore__Q34nw4r3g3d14ResMatTevColorFb */
static void ur_b2b20(GM_CTX) {
    I2_FN(0x808B2B20u);
    gptr sp = gm_frame_sp;
    R(3) = R(3) + 324;
    NV_R(30, R(5));
    NV_R(29, R(4));
    BL(0x808B2B48u, hle_fn_80168400);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, 0);
    for (;;) {
        R(3) = sp + 16;
        BL(0x808B2BB0u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(31);
        R(3) = sp + 16;
        BL(0x808B2B60u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
        R(0) = gm_u32(R(3) + 60);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + R(0);
        } else {
            R(3) = 0;
        }
        R(0) = R(3) + 32;
        gm_set_u32(sp + 12, R(0));
        R(4) = R(29);
        R(3) = sp + 12;
        R(0) = gm_u32(R(30) + 0);
        R(5) = sp + 8;
        gm_set_u32(sp + 8, R(0));
        BL(0x808B2B98u, hle_GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor);
        R(3) = sp + 12;
        R(4) = 0;
        BL(0x808B2BA4u, hle_DCStore__Q34nw4r3g3d14ResMatTevColorFb);
        NV_R(31, R(31) + 1);
    }
}

/* 0x808B2BE0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, fn_8000F030, ur_b2a10, ur_b2aa0 ..; fields + 4 (by use) */
static void ur_createModel_2be0(GM_CTX) {
    I2_FN(0x808B2BE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, UR_PROFILE);
    R(5) = R(31) + 648;
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = gm_u32(R(4) - 24520);
    NV_R(30, R(0) & 0xFFu);
    R(3) = R(4) + 4;
    R(4) = R(31) + 664;
    BL(0x808B2C24u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(4) = R(31) + 544;
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 12;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x808B2C3Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 324;
    R(4) = sp + 8;
    R(5) = R(29) + 296;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x808B2C5Cu, hle_fn_8016A3A0);
    R(3) = R(29) + 324;
    R(4) = 0;
    BL(0x808B2C68u, fn_8000F030);
    R(3) = R(29);
    BL(0x808B2C70u, hle_fn_2_145260);
    R(3) = R(29);
    BL(0x808B2C78u, hle_fn_2_1452F0);
    R(3) = R(29);
    BL(0x808B2C80u, hle_fn_2_145180);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808B2CA0: daUnitRail_c::dtor (vtable 0x8097E0E8 + 0x48) */
static void ur_dtor(GM_CTX) {
    I2_FN(0x808B2CA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 324;
        BL(0x808B2CD0u, hle_fn_8016A340);
        R(3) = R(30) + 296;
        R(4) = -1;
        BL(0x808B2CDCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808B2CE8u, hle___dt__8dActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B2CF8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B2D20: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ur_sinit(GM_CTX) {
    I2_FN(0x808B2D20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    R(4) = 0x809A0000u;
    R(0) = gm_u8(UR_BSS_F530);
    R(5) = UR_RO_B9C0;
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(10) = 255;
        NV_R(26, 0);
        NV_R(31, 170);
        NV_R(28, 200);
        NV_R(30, 150);
        NV_R(29, 100);
        R(11) = 120;
        R(12) = 160;
        R(9) = 250;
        R(8) = 130;
        R(6) = 240;
        R(7) = 50;
        R(0) = 55;
        gm_set_u8(sp + 44, (uint8_t)R(26));
        R(3) = UR_DATA_DE54;
        gm_set_u8(sp + 45, (uint8_t)R(26));
        gm_set_u8(sp + 46, (uint8_t)R(26));
        gm_set_u8(sp + 47, (uint8_t)R(26));
        NV_R(27, gm_u32(sp + 44));
        gm_set_u8(sp + 40, (uint8_t)R(28));
        gm_set_u8(sp + 41, (uint8_t)R(30));
        gm_set_u8(sp + 42, (uint8_t)R(29));
        gm_set_u8(sp + 43, (uint8_t)R(30));
        NV_R(30, gm_u32(sp + 40));
        gm_set_u8(sp + 36, (uint8_t)R(12));
        gm_set_u8(sp + 37, (uint8_t)R(11));
        gm_set_u8(sp + 38, (uint8_t)R(11));
        gm_set_u8(sp + 39, (uint8_t)R(31));
        R(12) = gm_u32(sp + 36);
        gm_set_u8(sp + 32, (uint8_t)R(9));
        gm_set_u8(sp + 33, (uint8_t)R(28));
        gm_set_u8(sp + 34, (uint8_t)R(29));
        gm_set_u8(sp + 35, (uint8_t)R(8));
        R(11) = gm_u32(sp + 32);
        gm_set_u8(sp + 28, (uint8_t)R(6));
        gm_set_u8(sp + 29, (uint8_t)R(31));
        gm_set_u8(sp + 30, (uint8_t)R(31));
        gm_set_u8(sp + 31, (uint8_t)R(10));
        R(9) = gm_u32(sp + 28);
        gm_set_u8(sp + 24, (uint8_t)R(26));
        gm_set_u8(sp + 25, (uint8_t)R(26));
        gm_set_u8(sp + 26, (uint8_t)R(26));
        gm_set_u8(sp + 27, (uint8_t)R(26));
        R(8) = gm_u32(sp + 24);
        gm_set_u8(sp + 20, (uint8_t)R(10));
        gm_set_u8(sp + 21, (uint8_t)R(10));
        gm_set_u8(sp + 22, (uint8_t)R(10));
        gm_set_u8(sp + 23, (uint8_t)R(7));
        R(6) = gm_u32(sp + 20);
        gm_set_u8(sp + 16, (uint8_t)R(10));
        gm_set_u8(sp + 17, (uint8_t)R(10));
        gm_set_u8(sp + 18, (uint8_t)R(10));
        gm_set_u8(sp + 19, (uint8_t)R(0));
        R(0) = gm_u32(sp + 16);
        gm_set_u32(R(3) + 4, R(27));
        gm_set_u32(R(3) + 8, R(30));
        gm_set_u32(R(3) + 12, R(12));
        gm_set_u32(R(3) + 16, R(11));
        gm_set_u32(R(3) + 20, R(9));
        gm_set_u32(R(3) + 24, R(8));
        gm_set_u32(R(3) + 28, R(6));
        gm_set_u32(R(3) + 32, R(0));
        gm_set_u8(sp + 12, (uint8_t)R(10));
        gm_set_u8(sp + 13, (uint8_t)R(10));
        gm_set_u8(sp + 14, (uint8_t)R(10));
        gm_set_u8(sp + 15, (uint8_t)R(7));
        R(0) = 40;
        LFS(8, R(5) + 32);
        LFS(9, R(5) + 28);
        LFS(11, R(5) + 0);
        LFS(7, R(5) + 36);
        LFS(6, R(5) + 40);
        LFS(4, R(5) + 4);
        LFS(3, R(5) + 8);
        LFS(2, R(5) + 12);
        LFS(1, R(5) + 16);
        LFS(0, R(5) + 20);
        LFS(10, R(5) + 24);
        R(6) = gm_u32(sp + 12);
        gm_set_u8(sp + 8, (uint8_t)R(10));
        gm_set_u8(sp + 9, (uint8_t)R(10));
        gm_set_u8(sp + 10, (uint8_t)R(10));
        gm_set_u8(sp + 11, (uint8_t)R(0));
        R(0) = gm_u32(sp + 8);
        gm_set_u32(R(3) + 36, R(6));
        gm_set_u32(R(3) + 40, R(0));
        STFS(sp + 288, 11);
        STFS(sp + 292, 11);
        STFS(R(3) + 44, 11);
        STFS(R(3) + 48, 11);
        STFS(sp + 280, 4);
        STFS(sp + 284, 11);
        STFS(R(3) + 52, 4);
        STFS(R(3) + 56, 11);
        STFS(sp + 272, 3);
        STFS(sp + 276, 2);
        STFS(R(3) + 60, 3);
        STFS(R(3) + 64, 2);
        STFS(sp + 264, 11);
        STFS(sp + 268, 11);
        STFS(R(3) + 68, 11);
        STFS(R(3) + 72, 11);
        STFS(sp + 256, 1);
        STFS(sp + 260, 0);
        STFS(R(3) + 76, 1);
        STFS(R(3) + 80, 0);
        STFS(sp + 248, 10);
        STFS(sp + 252, 9);
        STFS(R(3) + 84, 10);
        STFS(R(3) + 88, 9);
        STFS(sp + 240, 8);
        STFS(sp + 244, 9);
        STFS(R(3) + 92, 8);
        STFS(R(3) + 96, 9);
        STFS(sp + 232, 8);
        STFS(sp + 236, 9);
        STFS(R(3) + 100, 8);
        STFS(R(3) + 104, 9);
        STFS(sp + 224, 8);
        STFS(sp + 228, 7);
        STFS(R(3) + 108, 8);
        STFS(R(3) + 112, 7);
        STFS(sp + 216, 8);
        STFS(sp + 220, 7);
        STFS(R(3) + 116, 8);
        STFS(R(3) + 120, 7);
        STFS(sp + 208, 8);
        STFS(sp + 212, 9);
        STFS(R(3) + 124, 8);
        STFS(R(3) + 128, 9);
        STFS(sp + 200, 8);
        STFS(sp + 204, 9);
        STFS(R(3) + 132, 8);
        STFS(R(3) + 136, 9);
        STFS(sp + 192, 6);
        STFS(sp + 196, 9);
        STFS(R(3) + 140, 6);
        STFS(R(3) + 144, 9);
        STFS(sp + 184, 6);
        STFS(sp + 188, 9);
        STFS(R(3) + 148, 6);
        STFS(R(3) + 152, 9);
        STFS(sp + 176, 8);
        STFS(sp + 180, 8);
        STFS(R(3) + 156, 8);
        STFS(R(3) + 160, 8);
        STFS(sp + 168, 6);
        STFS(sp + 172, 7);
        STFS(R(3) + 164, 6);
        STFS(R(3) + 168, 7);
        STFS(sp + 160, 6);
        STFS(sp + 164, 7);
        R(7) = 0x80430000u;
        LFS(3, R(5) + 52);
        R(6) = R(7) - 20856;
        LFS(13, D_8042AE88);
        LFS(12, R(6) + 4);
        R(0) = 1;
        LFS(5, R(5) + 44);
        LFS(4, R(5) + 48);
        LFS(1, R(5) + 60);
        LFS(2, R(5) + 56);
        LFS(0, R(5) + 64);
        STFS(R(3) + 172, 6);
        STFS(R(3) + 176, 7);
        STFS(sp + 152, 6);
        STFS(sp + 156, 7);
        STFS(R(3) + 180, 6);
        STFS(R(3) + 184, 7);
        STFS(sp + 144, 6);
        STFS(sp + 148, 7);
        STFS(R(3) + 188, 6);
        STFS(R(3) + 192, 7);
        STFS(sp + 136, 8);
        STFS(sp + 140, 9);
        STFS(R(3) + 196, 8);
        STFS(R(3) + 200, 9);
        STFS(sp + 128, 8);
        STFS(sp + 132, 9);
        STFS(R(3) + 204, 8);
        STFS(R(3) + 208, 9);
        STFS(sp + 120, 8);
        STFS(sp + 124, 9);
        STFS(R(3) + 212, 8);
        STFS(R(3) + 216, 9);
        STFS(sp + 112, 8);
        STFS(sp + 116, 9);
        STFS(R(3) + 220, 8);
        STFS(R(3) + 224, 9);
        STFS(sp + 104, 5);
        STFS(sp + 108, 4);
        STFS(R(3) + 228, 5);
        STFS(R(3) + 232, 4);
        STFS(sp + 96, 11);
        STFS(sp + 100, 3);
        STFS(R(3) + 236, 11);
        STFS(R(3) + 240, 3);
        STFS(sp + 88, 11);
        STFS(sp + 92, 5);
        STFS(R(3) + 244, 11);
        STFS(R(3) + 248, 5);
        STFS(sp + 80, 3);
        STFS(sp + 84, 4);
        STFS(R(3) + 252, 3);
        STFS(R(3) + 256, 4);
        STFS(sp + 72, 2);
        STFS(sp + 76, 3);
        STFS(R(3) + 260, 2);
        STFS(R(3) + 264, 3);
        STFS(sp + 64, 1);
        STFS(sp + 68, 10);
        STFS(R(3) + 268, 1);
        STFS(R(3) + 272, 10);
        STFS(sp + 56, 9);
        STFS(sp + 60, 9);
        STFS(R(3) + 276, 9);
        STFS(R(3) + 280, 9);
        STFS(sp + 48, 0);
        STFS(sp + 52, 1);
        STFS(R(3) + 284, 0);
        STFS(R(3) + 288, 1);
        STFS(R(3) + 292, 13);
        STFS(R(3) + 296, 12);
        STFS(R(3) + 300, 13);
        STFS(R(3) + 304, 12);
        STFS(R(3) + 308, 13);
        STFS(R(3) + 312, 12);
        STFS(R(3) + 316, 13);
        STFS(R(3) + 320, 12);
        STFS(R(3) + 324, 13);
        STFS(R(3) + 328, 12);
        STFS(R(3) + 332, 13);
        STFS(R(3) + 336, 12);
        gm_set_u8(R(4) - 2768, (uint8_t)R(0));
    }
    R(11) = sp + 320;
}

/* 0x808B3110: the profile's build (UNTEI_ROPE): new daUnteiRope_c, its constructor inlined (the vtable 0x8097E18C) */
static void un_build(GM_CTX) {
    I2_FN(0x808B3110u);
    R(3) = 1600;
    BL(0x808B3128u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B3138u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = UN_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808B314Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x808B315Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1012;
        R(6) = 64;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(7) = 2;
        BL(0x808B317Cu, __construct_array_802DC9A0);
        R(3) = R(31) + 1140;
        R(6) = 228;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(7) = 2;
        BL(0x808B319Cu, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x808B31C0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void un_createModel_31c0(GM_CTX) {
    I2_FN(0x808B31C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, UN_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808B3204u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x808B321Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 944, R(3));
    R(3) = R(28) + 944;
    R(4) = R(31) + 36;
    BL(0x808B322Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 948;
    R(4) = sp + 12;
    R(5) = R(28) + 916;
    R(6) = 37;
    R(7) = 1;
    R(8) = 0;
    BL(0x808B324Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 948;
    BL(0x808B3254u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    NV_R(30, R(28) + 1012);
    NV_R(29, R(28) + 1140);
    for (;;) {
        R(3) = R(28) + 944;
        R(4) = R(31) + 48;
        BL(0x808B3268u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = R(28) + 916;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x808B3288u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(30);
        BL(0x808B3290u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(30, R(30) + 64);
        if (CMPU(R(30), R(29)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(28) + 916;
    BL(0x808B32A4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808B32D0: not read further (by use): calls __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl, fn_8025C470, PSMTXScale_801C0C60, fn_8023CFA0; fields + 952 */
static void un_b32d0(GM_CTX) {
    I2_FN(0x808B32D0u);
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
        { ctx->lr = 0x808B3320u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
    BL(0x808B334Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 64;
    R(4) = 0;
    BL(0x808B3358u, hle_fn_8025C470);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    LFS(3, R(29) + 8);
    LFS(2, R(29) + 4);
    LFS(1, R(29) + 0);
    BL(0x808B3370u, PSMTXScale_801C0C60);
    R(3) = sp + 12;
    R(5) = sp + 16;
    R(4) = 0;
    BL(0x808B3380u, hle_fn_8023CFA0);
}

/* 0x808B33A0: not read further (by use): calls placeTile__8BgGmBaseFUsUsii; fields + 172, + 176 */
static void un_b33a0(GM_CTX) {
    I2_FN(0x808B33A0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(3) + AC_POS_Y);
    R(5) = 0x80940000u;
    FU(1) = FU(0) ^ 0x8000000000000000ull;
    LFS(0, R(3) + AC_POS_X);
    LFS(31, F_16);
    FS(30, F(31) + F(0));
    FU(0) = fctiw_bits(F(1), 1);
    NV_R(31, 0x80430000u);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    NV_R(29, R(4));
    NV_R(30, gm_u32(sp + 12));
    for (;;) {
        FU(0) = fctiw_bits(F(30), 1);
        R(3) = gm_u32(R(31) - 25136);
        R(5) = R(30) & 0xFFFFu;
        R(6) = 0;
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(7) = 147;
        R(4) = gm_u32(sp + 12);
        R(4) = R(4) & 0xFFFFu;
        BL(0x808B3418u, hle_placeTile__8BgGmBaseFUsUsii);
        FS(30, F(30) + F(31));
        { uint32_t a_ = R(29); R(29) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(29) < a_; }
        CR0(ctx, R(29));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
}

/* 0x808B3450: daUnteiRope_c::create (vtable 0x8097E18C + 0x8) */
static void un_create(GM_CTX) {
    I2_FN(0x808B3450u);
    gptr sp = gm_frame_sp;
    NV_R(31, UN_RO_BA08);
    LFS(4, R(31) + 8);
    NV_R(29, R(3));
    LFS(5, R(31) + 4);
    LFS(3, R(31) + 12);
    LFS(2, R(31) + 16);
    LFS(1, R(31) + 20);
    LFS(0, R(31) + 0);
    STFS(R(3) + AC_POS_Z, 5);
    STFS(R(3) + AC_SCALE_X, 4);
    STFS(R(3) + AC_SCALE_Y, 4);
    STFS(R(3) + AC_SCALE_Z, 4);
    STFS(R(3) + 800, 3);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 0);
    BL(0x808B34B8u, hle_fn_2_145A10);
    R(4) = gm_u32(R(29) + FB_PARAM);
    R(0) = 0x43300000u;
    LFS(0, R(31) + 8);
    R(3) = R(29);
    NV_R(30, R(4) & 0x3Fu);
    gm_set_u32(sp + 32, R(0));
    R(0) = R(30) + 1;
    { uint32_t ea_ = (R(31) + 40); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 36, R(0));
    R(4) = sp + 20;
    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
    STFS(sp + 24, 0);
    FS(31, F(1) - F(2));
    STFS(sp + 28, 0);
    STFS(sp + 20, 31);
    BL(0x808B34F8u, hle_fn_2_145B20);
    LFS(1, R(31) + 24);
    R(4) = R(29);
    LFS(2, R(31) + 28);
    R(3) = R(29) + 1140;
    FU(4) = FU(1);
    R(5) = 0;
    FU(3) = FU(2);
    R(6) = 0;
    R(7) = 0;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    BL(0x808B352Cu, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(29) + 1140;
    BL(0x808B3534u, hle_entry__9dBg_ctr_cFv);
    LFS(0, R(31) + 0);
    R(4) = R(29);
    LFS(2, R(31) + 28);
    R(3) = R(29) + 1368;
    FS(3, F(0) * F(31));
    LFS(0, R(31) + 32);
    LFS(4, R(31) + 24);
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    FS(1, F(2) + F(3));
    R(8) = 3;
    FS(3, F(0) + F(3));
    R(9) = 0;
    R(10) = 0;
    BL(0x808B3574u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(29) + 1368;
    BL(0x808B357Cu, hle_entry__9dBg_ctr_cFv);
    R(3) = R(29);
    R(4) = R(30) + 1;
    BL(0x808B3588u, hle_fn_2_145BF0);
    LFS(4, R(31) + 28);
    R(3) = R(29) + 124;
    LFS(0, R(29) + AC_POS_X);
    FS(1, F(4) * F(31));
    LFS(3, R(29) + AC_POS_Z);
    LFS(2, R(29) + AC_POS_Y);
    FS(0, F(0) + F(1));
    FS(1, F(4) + F(0));
    BL(0x808B35ACu, PSMTXTrans_801C0BD0);
    R(3) = R(29) + 948;
    R(4) = R(29) + 124;
    BL(0x808B35B8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(0, R(31) + 8);
    R(3) = R(29) + 948;
    STFS(sp + 8, 31);
    R(4) = sp + 8;
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x808B35D4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 948;
    R(4) = 0;
    BL(0x808B35E0u, hle_calcWorld__Q23m3d5mdl_cFb);
    LFS(1, R(29) + AC_POS_X);
    R(3) = R(29) + 124;
    LFS(2, R(29) + AC_POS_Y);
    LFS(3, R(29) + AC_POS_Z);
    BL(0x808B35F4u, PSMTXTrans_801C0BD0);
    R(3) = R(29) + 1012;
    R(4) = R(29) + 124;
    BL(0x808B3600u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1012;
    R(4) = R(29) + AC_SCALE_X;
    BL(0x808B360Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1012;
    R(4) = 0;
    BL(0x808B3618u, hle_calcWorld__Q23m3d5mdl_cFb);
    LFS(4, R(31) + 0);
    R(3) = R(29) + 124;
    LFS(0, R(29) + AC_POS_X);
    FS(1, F(4) * F(31));
    LFS(3, R(29) + AC_POS_Z);
    LFS(2, R(29) + AC_POS_Y);
    FS(0, F(0) + F(1));
    FS(1, F(4) + F(0));
    BL(0x808B363Cu, PSMTXTrans_801C0BD0);
    R(3) = R(29) + 1076;
    R(4) = R(29) + 124;
    BL(0x808B3648u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1076;
    R(4) = R(29) + AC_SCALE_X;
    BL(0x808B3654u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1076;
    R(4) = 0;
    BL(0x808B3660u, hle_calcWorld__Q23m3d5mdl_cFb);
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x808B3690: daUnteiRope_c::execute (vtable 0x8097E18C + 0x20) */
static void un_execute(GM_CTX) {
    I2_FN(0x808B3690u);
    R(4) = 0;
    NV_R(30, R(3));
    BL(0x808B36B0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    NV_R(31, R(30) + 1140);
    NV_R(30, R(30) + 1596);
    for (;;) {
        R(3) = R(31);
        BL(0x808B36D0u, hle_calc__9dBg_ctr_cFv);
        NV_R(31, R(31) + 228);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1;
}

/* 0x808B3700: daUnteiRope_c::draw (vtable 0x8097E18C + 0x2C) */
static void un_draw(GM_CTX) {
    I2_FN(0x808B3700u);
    gptr sp = gm_frame_sp;
    R(4) = 2;
    R(5) = 1;
    NV_R(30, R(3));
    R(3) = R(3) + 948;
    BL(0x808B3728u, hle_fn_8016A0F0);
    R(12) = gm_u32(R(30) + 948);
    R(3) = R(30) + 948;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B373Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(30) + 1012);
    NV_R(30, R(30) + 1140);
    for (;;) {
        R(3) = R(31);
        R(4) = 2;
        R(5) = 1;
        BL(0x808B3754u, hle_fn_8016A0F0);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B3768u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 64);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B3790: daUnteiRope_c::doDelete (vtable 0x8097E18C + 0x14) */
static void un_doDelete(GM_CTX) {
    I2_FN(0x808B3790u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1140);
    NV_R(30, R(3) + 1596);
    for (;;) {
        R(3) = R(31);
        BL(0x808B37B4u, hle_release__9dBg_ctr_cFv);
        NV_R(31, R(31) + 228);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B37E0: daUnteiRope_c::dtor (vtable 0x8097E18C + 0x48) */
static void un_dtor(GM_CTX) {
    I2_FN(0x808B37E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 228;
        R(4) = DBG_CTR_C___DT;
        R(6) = 2;
        R(3) = R(3) + 1140;
        BL(0x808B381Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1012;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 2;
        BL(0x808B3834u, __destroy_arr_802DCA98);
        R(3) = R(30) + 948;
        R(4) = -1;
        BL(0x808B3840u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x808B384Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808B3858u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B3868u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B3890: the profile's build (WAKI_ANKOH): new daWakiAnkoh_c, its constructor inlined (the vtable 0x8097E270) */
static void wa_build(GM_CTX) {
    I2_FN(0x808B3890u);
    R(3) = 1400;
    BL(0x808B38A8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B38B8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = 0x80940000u;
        R(4) = WA_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        R(0) = -1;
        LFS(0, F_M100);
        gm_set_u32(R(31) + 976, R(0));
        R(0) = 0;
        STFS(R(31) + 984, 0);
        gm_set_u32(R(31) + 988, R(0));
    }
    R(3) = R(31);
}

/* 0x808B3900: daWakiAnkoh_c::create (vtable 0x8097E270 + 0x8) */
static void wa_create(GM_CTX) {
    I2_FN(0x808B3900u);
    R(4) = WA_SID_READY;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 976, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B3930u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808B3950: daWakiAnkoh_c::execute (vtable 0x8097E270 + 0x20) */
static void wa_execute(GM_CTX) {
    I2_FN(0x808B3950u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x808B396Cu, hle_fn_2_1462E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_24 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B3988u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = WA_SID_READY;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B39A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            skip_24 = 1;
        }
        if (!skip_24) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = WA_SID_WAKI;
            ctx->ctr = R(12);
            { ctx->lr = 0x808B39CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_24 = 1;
        }
    }
    if (!skip_24) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B39E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        NV_R(31, 0x809A0000u);
        R(4) = R(31) - 2744;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B39FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) - 2744;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808B3A24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B3A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B3A60: daWakiAnkoh_c::draw (vtable 0x8097E270 + 0x2C) */
static void wa_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808B3A70: daWakiAnkoh_c::deleteReady (vtable 0x8097E270 + 0x38) */
static void wa_deleteReady(GM_CTX) {
    return;
}

/* 0x808B3A80: daWakiAnkoh_c::doDelete (vtable 0x8097E270 + 0x14) */
static void wa_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808B3A90: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, getPlayer__9daPyMng_cFi; fields + 976 */
static void wa_b3a90(GM_CTX) {
    I2_FN(0x808B3A90u);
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
    R(0) = gm_u32(R(6) + 976);
    R(5) = sp + 40;
    R(4) = R(0) & 0xFFu;
    BL(0x808B3AE4u, hle_getRectByID__9dCourse_cFUcP5mRect);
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
        BL(0x808B3B18u, hle_getPlayer__9daPyMng_cFi);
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

/* 0x808B3BA0: not read further (by use): no calls; fields + 980 */
static void wa_b3ba0(GM_CTX) {
    R(4) = gm_u32(R(3) + 980);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 980, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = 1;
        return;
    }
    R(5) = 0x80430000u;
    R(4) = 0x80940000u;
    R(5) = gm_u32(R(5) - 25088);
    LFS(1, R(3) + 984);
    LFS(2, R(5) + 56);
    LFS(0, F_48);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x808B3BF0: not read further (by use): no calls; fields + 992, + 996 */
static void wa_b3bf0(GM_CTX) {
    R(5) = 0x80430000u;
    R(5) = gm_u32(R(5) - 25088);
    R(6) = WA_RO_BA38;
    LFS(1, R(6) + 28);
    LFS(3, R(5) + 64);
    LFS(0, R(6) + 32);
    FS(2, F(1) * F(3));
    LFS(4, R(5) + 56);
    FS(0, F(0) * F(3));
    LFS(3, R(4) + 0);
    LFS(1, R(6) + 24);
    FS(2, F(4) + F(2));
    FS(5, F(3) - F(1));
    R(0) = gm_u32(R(3) + 992);
    LFS(1, R(6) + 36);
    FS(4, F(4) + F(0));
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            R(4) = gm_u32(R(3) + 996);
            LFS(0, R(4) + 176);
            FS(6, F(1) + F(0));
            FS(0, F(0) - F(1));
            cr_fcmp(ctx, 0, F(6), F(3));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            int skip_25 = 0;
            if (CR_BIT(ctx, 2)) {
                if (wm_fge(GM_PASS, 6, 5)) skip_25 = 1;
            }
            int skip_26 = 0;
            if (!skip_25) {
                if (!wm_fle(GM_PASS, 0, 3)) {
                    skip_26 = 1;
                }
                if (!skip_26) {
                    if (!wm_fge(GM_PASS, 0, 5)) {
                        skip_26 = 1;
                    }
                }
            }
            if (!skip_26) {
                R(0) = gm_u32(R(4) + 4);
                R(0) = rotl32(R(0), 4) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(0, R(4) + 172);
                    if (wm_fge(GM_PASS, 0, 4)) {
                        R(3) = 0;
                        return;
                    }
                }
                LFS(0, R(4) + 172);
                if (wm_fge(GM_PASS, 0, 2)) {
                    R(3) = 0;
                    return;
                }
            }
            R(3) = R(3) + 4;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(3) = 1;
}

/* 0x808B3CD0: not read further (by use): calls wa_b3f20, wa_b3fa0, rndInt__8dGameComFUl, __ptmf_scall, wa_b47b0 */
static void wa_b3cd0(GM_CTX) {
    I2_FN(0x808B3CD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(31, R(3));
    R(4) = 0;
    R(0) = 2;
    R(6) = R(31);
    gm_set_u32(R(3) + 992, R(4));
    NV_R(30, WA_RO_BA38);
    R(5) = 0;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(6) + 996, R(4));
        R(5) = R(5) + 48;
        gm_set_u32(R(6) + 1000, R(4));
        gm_set_u32(R(6) + 1004, R(4));
        gm_set_u32(R(6) + 1008, R(4));
        gm_set_u32(R(6) + 1012, R(4));
        gm_set_u32(R(6) + 1016, R(4));
        gm_set_u32(R(6) + 1020, R(4));
        gm_set_u32(R(6) + 1024, R(4));
        gm_set_u32(R(6) + 1028, R(4));
        gm_set_u32(R(6) + 1032, R(4));
        gm_set_u32(R(6) + 1036, R(4));
        gm_set_u32(R(6) + 1040, R(4));
        gm_set_u32(R(6) + 1044, R(4));
        gm_set_u32(R(6) + 1048, R(4));
        gm_set_u32(R(6) + 1052, R(4));
        gm_set_u32(R(6) + 1056, R(4));
        gm_set_u32(R(6) + 1060, R(4));
        gm_set_u32(R(6) + 1064, R(4));
        gm_set_u32(R(6) + 1068, R(4));
        gm_set_u32(R(6) + 1072, R(4));
        gm_set_u32(R(6) + 1076, R(4));
        gm_set_u32(R(6) + 1080, R(4));
        gm_set_u32(R(6) + 1084, R(4));
        gm_set_u32(R(6) + 1088, R(4));
        gm_set_u32(R(6) + 1092, R(4));
        gm_set_u32(R(6) + 1096, R(4));
        gm_set_u32(R(6) + 1100, R(4));
        gm_set_u32(R(6) + 1104, R(4));
        gm_set_u32(R(6) + 1108, R(4));
        gm_set_u32(R(6) + 1112, R(4));
        gm_set_u32(R(6) + 1116, R(4));
        gm_set_u32(R(6) + 1120, R(4));
        gm_set_u32(R(6) + 1124, R(4));
        gm_set_u32(R(6) + 1128, R(4));
        gm_set_u32(R(6) + 1132, R(4));
        gm_set_u32(R(6) + 1136, R(4));
        gm_set_u32(R(6) + 1140, R(4));
        gm_set_u32(R(6) + 1144, R(4));
        gm_set_u32(R(6) + 1148, R(4));
        gm_set_u32(R(6) + 1152, R(4));
        gm_set_u32(R(6) + 1156, R(4));
        gm_set_u32(R(6) + 1160, R(4));
        gm_set_u32(R(6) + 1164, R(4));
        gm_set_u32(R(6) + 1168, R(4));
        gm_set_u32(R(6) + 1172, R(4));
        gm_set_u32(R(6) + 1176, R(4));
        gm_set_u32(R(6) + 1180, R(4));
        gm_set_u32(R(6) + 1184, R(4));
        R(6) = R(6) + 192;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(0) = 0;
    R(4) = R(3) + R(4);
    R(3) = R(31);
    gm_set_u32(R(4) + 996, R(0));
    gm_set_u32(R(4) + 1000, R(0));
    gm_set_u32(R(4) + 1004, R(0));
    gm_set_u32(R(4) + 1008, R(0));
    BL(0x808B3E10u, hle_fn_2_146770);
    R(3) = R(31);
    R(4) = sp + 24;
    R(5) = 50;
    BL(0x808B3E20u, hle_fn_2_1467F0);
    R(3) = 8;
    BL(0x808B3E28u, rndInt__8dGameComFUl_800B2EE0);
    R(4) = 0x80430000u;
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(3) = R(30) + 144;
    R(6) = gm_u32(R(3) + R(0));
    R(4) = R(30) + 40;
    LFS(1, R(5) + 64);
    R(0) = R(30) + 56;
    LFS(2, R(5) + 56);
    R(3) = ((int32_t)R(6) * 12);
    R(5) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    LFS(0, R(30) + 176);
    FS(1, F(2) + F(1));
    NV_R(28, gm_u32(R(4) + R(5)));
    LFS(30, R(30) + 180);
    LFS(31, R(30) + 184);
    NV_R(29, R(0) + R(3));
    FS(29, F(0) + F(1));
    NV_R(30, R(30) + 104);
    NV_R(27, 0);
    for (;;) {
        if (CMPS(R(27), R(28)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(29) + 0);
        if (CMPS(R(0), -1) != 0) {
            R(0) = ((int32_t)R(0) * 12);
            R(3) = R(31);
            R(4) = sp + 8;
            R(5) = sp + 24;
            R(12) = R(30) + R(0);
            R(6) = 50;
            BL(0x808B3EA4u, __ptmf_scall_802DCBFC);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, sp + 8);
                R(3) = R(31);
                STFS(sp + 12, 29);
                R(4) = sp + 12;
                STFS(sp + 16, 0);
                STFS(sp + 20, 30);
                BL(0x808B3ECCu, hle_fn_2_147000);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(3) + 0);
                    gm_set_u32(R(31) + 988, R(0));
                }
            }
        }
        FS(29, F(29) + F(31));
        NV_R(29, R(29) + 4);
        NV_R(27, R(27) + 1);
    }
    R(11) = sp + 256;
}

/* 0x808B3F20: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 992 */
static void wa_b3f20(GM_CTX) {
    I2_FN(0x808B3F20u);
    R(4) = 0;
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = 325;
        BL(0x808B3F48u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 992);
            NV_R(31, R(31) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 100);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = R(30) + R(0);
            gm_set_u32(R(5) + 996, R(3));
            R(3) = gm_u32(R(30) + 992);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 992, R(0));
            if ((CR_BIT(ctx, 0))) { GM_LOOP(); continue; }
        }
        return;
    }
}

/* 0x808B3FA0: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, wa_b3bf0; fields + 976 */
static void wa_b3fa0(GM_CTX) {
    I2_FN(0x808B3FA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(5) = 0x80430000u;
    R(6) = 0x80430000u;
    R(5) = gm_u32(R(5) - 24120);
    NV_R(26, R(3));
    R(3) = gm_u32(CD_P);
    NV_R(27, R(4));
    R(0) = gm_u8(R(5) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(26) + 976);
    R(5) = sp + 16;
    R(4) = R(0) & 0xFFu;
    BL(0x808B4014u, hle_getRectByID__9dCourse_cFUcP5mRect);
    R(5) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(1, sp + 28);
    R(3) = 0x80940000u;
    LFS(0, F_0_03125);
    NV_R(28, 0);
    R(4) = gm_u32(R(4) - 25088);
    NV_R(31, 0);
    FS(0, F(1) * F(0));
    LFS(2, sp + 20);
    LFS(30, R(4) + 60);
    NV_R(30, 1);
    LFS(1, R(4) + 68);
    FU(0) = fctiw_bits(F(0), 1);
    FS(29, F(30) - F(1));
    STFS(sp + 8, 2);
    LFS(31, F_32);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    NV_R(29, gm_u32(sp + 36));
    for (;;) {
        if (CMPS(R(28), R(29)) >= 0) break;
        GM_LOOP();
        F(1) = frsp(F(2));
        FS(0, F(1) - F(31));
        cr_fcmp(ctx, 0, F(0), F(30));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        int skip_27 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (!wm_fle(GM_PASS, 1, 29)) skip_27 = 1;
        }
        int skip_28 = 0;
        if (!skip_27) {
            gm_set_u32(R(27) + 0, R(31));
            skip_28 = 1;
        }
        if (!skip_28) {
            R(3) = R(26);
            R(4) = sp + 8;
            BL(0x808B4098u, hle_fn_2_146440);
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(27) + 0, R(30));
                skip_28 = 1;
            }
            if (!skip_28) {
                gm_set_u32(R(27) + 0, R(31));
            }
        }
        LFS(0, sp + 8);
        NV_R(27, R(27) + 4);
        NV_R(28, R(28) + 1);
        FS(2, F(0) - F(31));
        STFS(sp + 8, 2);
    }
    R(11) = sp + 64;
}

/* 0x808B4100: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, rndInt__8dGameComFUl, wa_b4620; fields + 976 */
static void wa_b4100(GM_CTX) {
    I2_FN(0x808B4100u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 272;
    R(7) = 0x80430000u;
    R(8) = 0x80430000u;
    R(7) = gm_u32(R(7) - 24120);
    R(8) = gm_u32(R(8) - 24936);
    NV_R(27, R(3));
    R(0) = gm_u8(R(7) + 4622);
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(0) = ((int32_t)R(0) * 944);
    NV_R(31, WA_RO_BA38);
    R(3) = R(8) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(27) + 976);
    R(5) = sp + 8;
    R(4) = R(0) & 0xFFu;
    BL(0x808B4174u, hle_getRectByID__9dCourse_cFUcP5mRect);
    R(3) = 0x80430000u;
    LFS(0, R(31) + 36);
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(5) = sp + 24;
    LFS(31, sp + 12);
    R(3) = 0;
    LFS(1, R(4) + 60);
    R(8) = 0;
    LFS(2, R(4) + 68);
    FS(3, F(1) - F(0));
    LFS(0, R(31) + 192);
    LFS(1, R(31) + 188);
    FS(0, F(0) * F(2));
    FS(2, F(31) - F(3));
    FS(0, F(0) * F(1));
    FU(2) = FU(2) & ~0x8000000000000000ull;
    FU(0) = fctiw_bits(F(0), 1);
    F(2) = frsp(F(2));
    { uint32_t ea_ = sp + 232; st64(base, ea_, FU(0)); }
    FS(0, F(2) * F(1));
    R(7) = gm_u32(sp + 236);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 224; st64(base, ea_, FU(0)); }
    R(6) = gm_u32(sp + 228);
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = R(29) + R(0);
    ctx->ctr = R(7);
    if (CMPS(R(7), 0) > 0) {
        for (;;) {
            R(0) = gm_u32(R(4) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(0) = R(6) + R(8);
                gm_set_u32(R(5) + 0, R(0));
                R(5) = R(5) + 4;
                R(3) = R(3) + 1;
            }
            R(4) = R(4) + 4;
            R(8) = R(8) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (CMPS(R(3), 0) > 0) {
        BL(0x808B421Cu, rndInt__8dGameComFUl_800B2EE0);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = sp + 24;
        R(3) = gm_u32(R(3) + R(0));
        R(0) = 0x43300000u;
        gm_set_u32(sp + 232, R(0));
        R(5) = 0;
        R(0) = R(3) ^ 0x80000000u;
        R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        gm_set_u32(sp + 236, R(0));
        R(3) = 1;
        { uint32_t ea_ = (R(31) + 200); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 232; FU(0) = ld64(base, ea_); }
        LFS(1, R(31) + 24);
        FS(2, F(0) - F(2));
        LFS(0, R(31) + 36);
        gm_set_u32(R(29) + R(4), R(5));
        FS(1, F(1) * F(2));
        FS(1, F(31) - F(1));
        FS(0, F(1) - F(0));
        STFS(R(28) + 0, 0);
    } else {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x808B4284u, hle_fn_2_146E70);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    }
    R(11) = sp + 272;
}

/* 0x808B42B0: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, getDispCenterY__8dGameComFv, rndInt__8dGameComFUl, wa_b4620; fields + 976 */
static void wa_b42b0(GM_CTX) {
    I2_FN(0x808B42B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 272;
    R(7) = 0x80430000u;
    R(8) = 0x80430000u;
    R(7) = gm_u32(R(7) - 24120);
    R(8) = gm_u32(R(8) - 24936);
    NV_R(27, R(3));
    R(0) = gm_u8(R(7) + 4622);
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(0) = ((int32_t)R(0) * 944);
    NV_R(31, WA_RO_BA38);
    R(3) = R(8) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(27) + 976);
    R(5) = sp + 8;
    R(4) = R(0) & 0xFFu;
    BL(0x808B4324u, hle_getRectByID__9dCourse_cFUcP5mRect);
    LFS(31, sp + 12);
    BL(0x808B432Cu, getDispCenterY__8dGameComFv_800B30E0);
    FS(1, F(31) - F(1));
    R(3) = 0x80430000u;
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(5) = sp + 24;
    LFS(0, R(31) + 192);
    R(3) = 0;
    FU(2) = FU(1) & ~0x8000000000000000ull;
    LFS(3, R(4) + 68);
    LFS(1, R(31) + 188);
    R(8) = 0;
    FS(0, F(0) * F(3));
    F(2) = frsp(F(2));
    FS(0, F(0) * F(1));
    FS(1, F(2) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    FU(1) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 232; st64(base, ea_, FU(0)); }
    { uint32_t ea_ = sp + 224; st64(base, ea_, FU(1)); }
    R(7) = gm_u32(sp + 236);
    R(6) = gm_u32(sp + 228);
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = R(29) + R(0);
    ctx->ctr = R(7);
    if (CMPS(R(7), 0) > 0) {
        for (;;) {
            R(0) = gm_u32(R(4) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(0) = R(6) + R(8);
                gm_set_u32(R(5) + 0, R(0));
                R(5) = R(5) + 4;
                R(3) = R(3) + 1;
            }
            R(4) = R(4) + 4;
            R(8) = R(8) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (CMPS(R(3), 0) > 0) {
        BL(0x808B43C4u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = sp + 24;
        R(3) = gm_u32(R(3) + R(0));
        R(0) = 0x43300000u;
        gm_set_u32(sp + 232, R(0));
        R(5) = 0;
        R(0) = R(3) ^ 0x80000000u;
        R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        gm_set_u32(sp + 236, R(0));
        R(3) = 1;
        { uint32_t ea_ = (R(31) + 200); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 232; FU(0) = ld64(base, ea_); }
        LFS(1, R(31) + 24);
        FS(2, F(0) - F(2));
        LFS(0, R(31) + 36);
        gm_set_u32(R(29) + R(4), R(5));
        FS(1, F(1) * F(2));
        FS(1, F(31) - F(1));
        FS(0, F(1) - F(0));
        STFS(R(28) + 0, 0);
    } else {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x808B442Cu, hle_fn_2_146E70);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    }
    R(11) = sp + 272;
}

/* 0x808B4460: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, rndInt__8dGameComFUl, wa_b4620; fields + 976 */
static void wa_b4460(GM_CTX) {
    I2_FN(0x808B4460u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 272;
    R(7) = 0x80430000u;
    R(8) = 0x80430000u;
    R(7) = gm_u32(R(7) - 24120);
    R(8) = gm_u32(R(8) - 24936);
    NV_R(27, R(3));
    R(0) = gm_u8(R(7) + 4622);
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(0) = ((int32_t)R(0) * 944);
    NV_R(31, WA_RO_BA38);
    R(3) = R(8) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(27) + 976);
    R(5) = sp + 8;
    R(4) = R(0) & 0xFFu;
    BL(0x808B44D4u, hle_getRectByID__9dCourse_cFUcP5mRect);
    R(3) = 0x80430000u;
    LFS(1, R(31) + 208);
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(5) = sp + 24;
    LFS(0, R(31) + 192);
    R(3) = 0;
    LFS(3, R(4) + 68);
    R(7) = 0;
    LFS(4, R(4) + 60);
    FS(2, F(1) * F(3));
    LFS(31, sp + 12);
    FS(0, F(0) * F(3));
    LFS(1, R(31) + 188);
    FS(2, F(4) - F(2));
    FS(0, F(0) * F(1));
    FS(2, F(31) - F(2));
    FU(0) = fctiw_bits(F(0), 1);
    FU(2) = FU(2) & ~0x8000000000000000ull;
    { uint32_t ea_ = sp + 232; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 236);
    F(0) = frsp(F(2));
    { uint32_t a_ = R(4); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 224; st64(base, ea_, FU(0)); }
    R(6) = gm_u32(sp + 228);
    R(4) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = R(29) + R(4);
    ctx->ctr = R(0);
    if (CR_BIT(ctx, 1)) {
        for (;;) {
            R(0) = gm_u32(R(4) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(0) = R(6) + R(7);
                gm_set_u32(R(5) + 0, R(0));
                R(5) = R(5) + 4;
                R(3) = R(3) + 1;
            }
            R(4) = R(4) + 4;
            R(7) = R(7) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (CMPS(R(3), 0) > 0) {
        BL(0x808B4584u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = sp + 24;
        R(3) = gm_u32(R(3) + R(0));
        R(0) = 0x43300000u;
        gm_set_u32(sp + 232, R(0));
        R(5) = 0;
        R(0) = R(3) ^ 0x80000000u;
        R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        gm_set_u32(sp + 236, R(0));
        R(3) = 1;
        { uint32_t ea_ = (R(31) + 200); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 232; FU(0) = ld64(base, ea_); }
        LFS(1, R(31) + 24);
        FS(2, F(0) - F(2));
        LFS(0, R(31) + 36);
        gm_set_u32(R(29) + R(4), R(5));
        FS(1, F(1) * F(2));
        FS(1, F(31) - F(1));
        FS(0, F(1) - F(0));
        STFS(R(28) + 0, 0);
    } else {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x808B45ECu, hle_fn_2_146E70);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    }
    R(11) = sp + 272;
}

/* 0x808B4620: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, rndInt__8dGameComFUl; fields + 976 */
static void wa_b4620(GM_CTX) {
    I2_FN(0x808B4620u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80430000u;
    R(7) = 0x80430000u;
    R(8) = R(3);
    NV_R(31, WA_RO_BA38);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(6) = gm_u32(R(6) - 24120);
    R(7) = gm_u32(R(7) - 24936);
    R(0) = gm_u8(R(6) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(7) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(8) + 976);
    R(5) = sp + 8;
    R(4) = R(0) & 0xFFu;
    BL(0x808B4694u, hle_getRectByID__9dCourse_cFUcP5mRect);
    R(3) = 0x80430000u;
    LFS(0, R(31) + 36);
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(5) = sp + 24;
    LFS(31, sp + 12);
    R(3) = 0;
    LFS(2, R(4) + 60);
    R(8) = 0;
    LFS(1, R(31) + 188);
    FS(2, F(2) - F(0));
    LFS(0, R(4) + 68);
    FS(0, F(0) * F(1));
    FS(2, F(31) - F(2));
    FU(0) = fctiw_bits(F(0), 1);
    FU(2) = FU(2) & ~0x8000000000000000ull;
    { uint32_t ea_ = sp + 232; st64(base, ea_, FU(0)); }
    F(0) = frsp(F(2));
    R(7) = gm_u32(sp + 236);
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 224; st64(base, ea_, FU(0)); }
    R(6) = gm_u32(sp + 228);
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = R(30) + R(0);
    ctx->ctr = R(7);
    if (CMPS(R(7), 0) > 0) {
        for (;;) {
            R(0) = gm_u32(R(4) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(0) = R(6) + R(8);
                gm_set_u32(R(5) + 0, R(0));
                R(5) = R(5) + 4;
                R(3) = R(3) + 1;
            }
            R(4) = R(4) + 4;
            R(8) = R(8) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (CMPS(R(3), 0) > 0) {
        BL(0x808B4734u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = sp + 24;
        R(3) = gm_u32(R(3) + R(0));
        R(0) = 0x43300000u;
        gm_set_u32(sp + 232, R(0));
        R(5) = 0;
        R(0) = R(3) ^ 0x80000000u;
        R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        gm_set_u32(sp + 236, R(0));
        R(3) = 1;
        { uint32_t ea_ = (R(31) + 200); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 232; FU(0) = ld64(base, ea_); }
        LFS(1, R(31) + 24);
        FS(2, F(0) - F(2));
        LFS(0, R(31) + 36);
        gm_set_u32(R(30) + R(4), R(5));
        FS(1, F(1) * F(2));
        FS(1, F(31) - F(1));
        FS(0, F(1) - F(0));
        STFS(R(29) + 0, 0);
    } else {
        R(3) = 0;
    }
}

/* 0x808B47B0: not read further (by use): calls fn_800B30C0, getDispCenterY__8dGameComFv, checkWater__5dBc_cFffUcPf, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 911 */
static void wa_b47b0(GM_CTX) {
    I2_FN(0x808B47B0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(4) + 8);
    LFS(1, R(4) + 4);
    LFS(2, R(4) + 0);
    NV_R(31, R(3));
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    BL(0x808B47E8u, fn_800B30C0);
    FU(31) = FU(1);
    BL(0x808B47F0u, getDispCenterY__8dGameComFv_800B30E0);
    R(3) = 0x80940000u;
    FU(2) = FU(1);
    LFS(0, F_0_BB0C);
    FU(1) = FU(31);
    STFS(sp + 8, 0);
    R(4) = sp + 8;
    R(3) = gm_u8(R(31) + 911);
    BL(0x808B4810u, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(1, sp + 8);
        LFS(0, F_40);
        LFS(2, sp + 16);
        FS(0, F(1) - F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(sp + 16, 0);
        }
    }
    R(3) = 0x10000000u;
    R(5) = sp + 12;
    R(4) = R(3) + 4112;
    R(6) = 0;
    R(3) = 325;
    R(7) = 0;
    BL(0x808B4854u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x808B4870: daWakiAnkoh_c::initializeState_Ready (its StateID's, sinit) */
static void wa_initializeState_Ready(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_M100);
    STFS(R(3) + 984, 0);
}

/* 0x808B4880: daWakiAnkoh_c::finalizeState_Ready (its StateID's, sinit) */
static void wa_finalizeState_Ready(GM_CTX) {
    return;
}

/* 0x808B4890: daWakiAnkoh_c::executeState_Ready (its StateID's, sinit) */
static void wa_executeState_Ready(GM_CTX) {
    return;
}

/* 0x808B48A0: daWakiAnkoh_c::initializeState_Waki (its StateID's, sinit) */
static void wa_initializeState_Waki(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = R(5) - 17856;
    R(6) = 0x80430000u;
    LFS(1, F_48);
    LFS(0, R(4) + 4);
    R(6) = gm_u32(R(6) - 25088);
    FS(0, F(1) / F(0));
    LFS(2, R(6) + 56);
    STFS(R(3) + 984, 2);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(3) + 980, R(0));
}

/* 0x808B48E0: daWakiAnkoh_c::finalizeState_Waki (its StateID's, sinit) */
static void wa_finalizeState_Waki(GM_CTX) {
    return;
}

/* 0x808B48F0: daWakiAnkoh_c::executeState_Waki (its StateID's, sinit) */
static void wa_executeState_Waki(GM_CTX) {
    I2_FN(0x808B48F0u);
    R(4) = 0x80430000u;
    R(6) = 0x80430000u;
    NV_R(31, R(3));
    R(5) = gm_u32(DBG_C_M_BG_P);
    R(4) = 0x80940000u;
    R(6) = gm_u32(R(6) - 25088);
    R(5) = R(5) + 0x90000u;
    LFS(0, F_0_BB0C);
    LFS(1, R(6) + 56);
    LFS(2, R(5) - 344);
    FS(1, F(1) - F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x808B4938u, hle_fn_2_1463F0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x808B4948u, hle_fn_2_146520);
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = WA_SID_WAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x808B4964u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808B4980: daWakiAnkoh_c::initializeState_Wait (its StateID's, sinit) */
static void wa_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x808B4990: daWakiAnkoh_c::finalizeState_Wait (its StateID's, sinit) */
static void wa_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808B49A0: daWakiAnkoh_c::executeState_Wait (its StateID's, sinit) */
static void wa_executeState_Wait(GM_CTX) {
    I2_FN(0x808B49A0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 988);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = WA_SID_WAKI;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B49D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(0);
    BL(0x808B49E4u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WA_SID_WAKI;
        ctx->ctr = R(12);
        { ctx->lr = 0x808B4A08u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(4) = 0x80430000u;
    LFS(0, R(3) + 172);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + 64);
    LFS(2, R(3) + 56);
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WA_SID_WAKI;
        ctx->ctr = R(12);
        { ctx->lr = 0x808B4A48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808B4A60: daWakiAnkoh_c::dtor (vtable 0x8097E270 + 0x48) */
static void wa_dtor(GM_CTX) {
    I2_FN(0x808B4A60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808B4A8Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B4A9Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B4AC0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wa_sinit(GM_CTX) {
    I2_FN(0x808B4AC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, WA_PROFILE);
    R(3) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 240));
    R(6) = R(29) + 252;
    R(5) = R(29) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, WA_BSS_F538);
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
    BL(0x808B4B44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, WA_DATA_E414);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x808B0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 19776;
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
    BL(0x808B4BACu, __register_global_object_8076D820);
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
    BL(0x808B4C0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 19776;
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
    BL(0x808B4C68u, __register_global_object_8076D820);
    R(3) = R(29) + 312;
    R(6) = R(29) + 324;
    R(5) = R(29) + 336;
    NV_R(27, gm_u32(R(29) + 312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 408;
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
    BL(0x808B4CC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 19776;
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
    BL(0x808B4D24u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x808B4EC0: the profile's build (WAKI_FIRE): new daWakiFire_c, its constructor inlined (the vtable 0x8097E458) */
static void wf_build(GM_CTX) {
    I2_FN(0x808B4EC0u);
    R(3) = 1008;
    BL(0x808B4ED8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B4EE8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = WF_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808B4F10: daWakiFire_c::create (vtable 0x8097E458 + 0x8) */
static void wf_create(GM_CTX) {
    I2_FN(0x808B4F10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 980, R(0));
    if (CR_BIT(ctx, 1)) {
        BL(0x808B4F38u, hle_fn_2_147820);
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = WF_SID_WAKI;
    ctx->ctr = R(12);
    { ctx->lr = 0x808B4F54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B4F70: daWakiFire_c::execute (vtable 0x8097E458 + 0x20) */
static void wf_execute(GM_CTX) {
    I2_FN(0x808B4F70u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B4F8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808B4FA0: daWakiFire_c::draw (vtable 0x8097E458 + 0x2C) */
static void wf_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808B4FB0: daWakiFire_c::deleteReady (vtable 0x8097E458 + 0x38) */
static void wf_deleteReady(GM_CTX) {
    return;
}

/* 0x808B4FC0: daWakiFire_c::doDelete (vtable 0x8097E458 + 0x14) */
static void wf_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808B4FD0: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect; fields + 980 */
static void wf_b4fd0(GM_CTX) {
    I2_FN(0x808B4FD0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) - 24120);
    R(3) = gm_u32(CD_P);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(31) + 980);
    R(5) = sp + 8;
    R(4) = R(0) & 0xFFu;
    BL(0x808B5024u, hle_getRectByID__9dCourse_cFUcP5mRect);
    LFS(0, sp + 8);
    STFS(R(31) + 984, 0);
    LFS(0, sp + 12);
    STFS(R(31) + 988, 0);
    LFS(1, sp + 8);
    LFS(0, sp + 16);
    FS(0, F(1) + F(0));
    STFS(R(31) + 992, 0);
    LFS(1, sp + 12);
    LFS(0, sp + 20);
    FS(0, F(1) - F(0));
    STFS(R(31) + 996, 0);
}

/* 0x808B5070: not read further (by use): calls getPlayer__9daPyMng_cFi, wf_b5110 */
static void wf_b5070(GM_CTX) {
    I2_FN(0x808B5070u);
    NV_R(31, 1);
    NV_R(30, 0x80430000u);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(29);
        BL(0x808B50A4u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(29) & 0xFFu;
            R(3) = gm_u8(R(30) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                R(4) = R(4) + 172;
                BL(0x808B50D0u, hle_fn_2_147960);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0;
                    return;
                }
            }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1;
}

/* 0x808B5110: not read further (by use): no calls; fields + 984 */
static void wf_b5110(GM_CTX) {
    LFS(1, R(4) + 0);
    LFS(0, R(3) + 984);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    LFS(0, R(3) + 992);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(4) + 4);
    LFS(0, R(3) + 988);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    LFS(0, R(3) + 996);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x808B5170: not read further (by use): no calls */
static void wf_b5170(GM_CTX) {
    R(0) = 30;
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x808B5180: not read further (by use): no calls; fields + 4 */
static void wf_b5180(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 24) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = ((int32_t)R(0) * 30);
        gm_set_u32(R(3) + 976, R(0));
        return;
    }
    R(0) = 140;
    gm_set_u32(R(3) + 976, R(0));
    R(4) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
    R(4) = R(0) & 0x7Fu;
    R(0) = R(4) + 140;
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x808B51C0: not read further (by use): calls fn_800B30C0, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 4, + 172, + 176, + 180 */
static void wf_b51c0(GM_CTX) {
    I2_FN(0x808B51C0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80430000u;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    R(6) = gm_u32(R(6) - 25088);
    STFS(sp + 12, 1);
    LFS(1, F_0_5);
    STFS(sp + 16, 0);
    LFS(0, F_128_BB18);
    LFS(2, R(6) + 64);
    R(0) = gm_u32(R(3) + FB_PARAM);
    FS(1, F(1) * F(2));
    NV_R(31, rotl32(R(0), 28) & 0x1u);
    FS(31, F(0) + F(1));
    BL(0x808B5228u, fn_800B30C0);
    R(0) = 0x43300000u;
    R(3) = D_8042C1A0;
    R(4) = 0x80940000u;
    R(6) = gm_u8(R(3) + R(31));
    R(5) = sp + 8;
    gm_set_u32(sp + 24, R(0));
    R(3) = 282;
    R(0) = (int8_t)R(6);
    { uint32_t ea_ = (R(4) - 17632); FU(2) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    R(6) = 0;
    R(7) = 0;
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(31) * F(0));
    FS(0, F(1) + F(0));
    STFS(sp + 8, 0);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(4) = rotl32(R(0), 28) & 0x1u;
    BL(0x808B5280u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x808B52A0: daWakiFire_c::initializeState_Waki (its StateID's, sinit) */
static void wf_initializeState_Waki(GM_CTX) {
    hle_fn_2_1479C0(ctx, base); return;
}

/* 0x808B52B0: daWakiFire_c::finalizeState_Waki (its StateID's, sinit) */
static void wf_finalizeState_Waki(GM_CTX) {
    return;
}

/* 0x808B52C0: daWakiFire_c::executeState_Waki (its StateID's, sinit) */
static void wf_executeState_Waki(GM_CTX) {
    I2_FN(0x808B52C0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 980);
    if (CMPS(R(0), 0) > 0) {
        BL(0x808B52E4u, hle_fn_2_1478C0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x808B52F4u, hle_fn_2_1479C0);
            return;
        }
    }
    R(3) = gm_u32(R(31) + 976);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 976, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(31);
        BL(0x808B5310u, hle_fn_2_147A10);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x808B5320u, hle_fn_2_1479D0);
        }
    }
}

/* 0x808B5340: daWakiFire_c::dtor (vtable 0x8097E458 + 0x48) */
static void wf_dtor(GM_CTX) {
    I2_FN(0x808B5340u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808B536Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B537Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B53A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wf_sinit(GM_CTX) {
    I2_FN(0x808B53A0u);
    gptr sp = gm_frame_sp;
    R(7) = WF_PROFILE;
    R(3) = R(7) + 240;
    R(6) = R(7) + 252;
    R(5) = R(7) + 264;
    R(4) = R(7) + 276;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 240));
    R(10) = gm_u32(R(7) + 252);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 2552;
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
    BL(0x808B5424u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 2552;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, WF_DATA_E578);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808B54B0;
    R(9) = gm_u32(sp + 24);
    R(5) = WF_BSS_F5F8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 2552, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808B5490u, __register_global_object_8076D820);
}

/* 0x808B5630: the profile's build (WAKI_ICE_ASHIBA): new daWakiIceAshiba_c, its constructor inlined (the vtable 0x8097E5BC) */
static void wia_build(GM_CTX) {
    I2_FN(0x808B5630u);
    R(3) = 928;
    BL(0x808B5648u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B5658u, hle___ct__13dStageActor_cFv);
        R(3) = WIA_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808B5680: daWakiIceAshiba_c::create (vtable 0x8097E5BC + 0x8) */
static void wia_create(GM_CTX) {
    R(0) = 1;
    R(4) = WIA_BSS_F638;
    gm_set_u32(R(3) + 916, R(4));
    gm_set_u8(R(3) + 920, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x808B56A0: daWakiIceAshiba_c::execute (vtable 0x8097E5BC + 0x20) */
static void wia_execute(GM_CTX) {
    I2_FN(0x808B56A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u8(R(3) + 920);
    R(0) = R(4) - 1;
    gm_set_u8(R(3) + 920, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(R(3) + 916));
        R(5) = R(30) + AC_POS_X;
        R(3) = 454;
        R(6) = 0;
        R(4) = gm_u32(R(31) + 0);
        R(7) = 0;
        BL(0x808B56E8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        R(4) = R(31) + 4;
        R(3) = WIA_BSS_F638;
        R(0) = R(3) + 60;
        if (CMPU(R(4), R(0)) == 0) {
            R(4) = R(3);
        }
        R(0) = 144;
        gm_set_u32(R(30) + 916, R(4));
        gm_set_u8(R(30) + 920, (uint8_t)R(0));
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B5730: daWakiIceAshiba_c::dtor (vtable 0x8097E5BC + 0x48) */
static void wia_dtor(GM_CTX) {
    I2_FN(0x808B5730u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808B575Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B576Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B5790: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wia_sinit(GM_CTX) {
    R(6) = 0x809A0000u;
    R(7) = 11;
    R(4) = R(6) - 2504;
    R(5) = 0;
    R(3) = 3;
    R(0) = 12;
    gm_set_u32(WIA_BSS_F638, R(7));
    gm_set_u32(R(4) + 4, R(5));
    gm_set_u32(R(4) + 8, R(3));
    gm_set_u32(R(4) + 12, R(0));
    gm_set_u32(R(4) + 16, R(3));
    gm_set_u32(R(4) + 20, R(3));
    gm_set_u32(R(4) + 24, R(5));
    gm_set_u32(R(4) + 28, R(0));
    gm_set_u32(R(4) + 32, R(5));
    gm_set_u32(R(4) + 36, R(5));
    gm_set_u32(R(4) + 40, R(3));
    gm_set_u32(R(4) + 44, R(0));
    gm_set_u32(R(4) + 48, R(3));
    gm_set_u32(R(4) + 52, R(5));
    gm_set_u32(R(4) + 56, R(5));
}

/* 0x808B57F0: the profile's build (WAKI_ICE_ASHIBA_WATER): new daWakiIceAshibaWater_c, its constructor inlined (the vtable 0x8097E69C) */
static void wiaw_build(GM_CTX) {
    I2_FN(0x808B57F0u);
    R(3) = 936;
    BL(0x808B5808u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B5818u, hle___ct__13dStageActor_cFv);
        R(3) = WIAW_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808B5840: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, fn_2_91E70_807FF620; fields + 928, + 932 */
static void wiaw_b5840(GM_CTX) {
    I2_FN(0x808B5840u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(31, 256);
    NV_R(30, WIAW_BSS_F678);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        NV_R(28, R(28) - 1);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(3) = ld16(base, (R(27) + 932));
        R(0) = R(3) - 1;
        st16(base, (R(27) + 932), R(0));
        R(0) = R(0) & 0xFFFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(29, gm_u32(R(27) + 928));
            R(5) = R(27) + 916;
            R(3) = 455;
            R(6) = 0;
            R(4) = gm_u32(R(29) + 0);
            R(7) = 0;
            BL(0x808B589Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
            if (CMPS(R(3), 0) != 0) {
                R(4) = R(28);
                BL(0x808B58ACu, hle_fn_2_91E70);
            }
            R(0) = R(30) + 48;
            R(3) = R(29) + 4;
            if (CMPU(R(3), R(0)) == 0) {
                R(3) = R(30);
            }
            gm_set_u32(R(27) + 928, R(3));
            st16(base, (R(27) + 932), R(31));
        }
    }
    R(11) = sp + 32;
}

/* 0x808B58F0: daWakiIceAshibaWater_c::create (vtable 0x8097E69C + 0x8) */
static void wiaw_create(GM_CTX) {
    I2_FN(0x808B58F0u);
    R(4) = 0x80940000u;
    R(5) = WIAW_BSS_F678;
    LFS(0, F_64);
    R(0) = 1;
    LFS(2, R(3) + AC_POS_Y);
    R(4) = 512;
    LFS(3, R(3) + AC_POS_X);
    FS(0, F(2) - F(0));
    LFS(1, R(3) + AC_POS_Z);
    STFS(R(3) + 916, 3);
    STFS(R(3) + 924, 1);
    STFS(R(3) + 920, 0);
    gm_set_u32(R(3) + 928, R(5));
    st16(base, (R(3) + 932), R(0));
    BL(0x808B593Cu, hle_fn_2_148090);
    R(3) = 1;
}

/* 0x808B5950: daWakiIceAshibaWater_c::execute (vtable 0x8097E69C + 0x20) */
static void wiaw_execute(GM_CTX) {
    I2_FN(0x808B5950u);
    R(4) = 1;
    BL(0x808B5964u, hle_fn_2_148090);
    R(3) = 1;
}

/* 0x808B5980: daWakiIceAshibaWater_c::dtor (vtable 0x8097E69C + 0x48) */
static void wiaw_dtor(GM_CTX) {
    I2_FN(0x808B5980u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808B59ACu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B59BCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B59E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wiaw_sinit(GM_CTX) {
    R(5) = 0x809A0000u;
    R(6) = 1;
    R(3) = R(5) - 2440;
    R(0) = 9;
    R(4) = 8;
    gm_set_u32(WIAW_BSS_F678, R(6));
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 12, R(4));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 20, R(6));
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u32(R(3) + 28, R(4));
    gm_set_u32(R(3) + 32, R(6));
    gm_set_u32(R(3) + 36, R(0));
    gm_set_u32(R(3) + 40, R(0));
    gm_set_u32(R(3) + 44, R(6));
}

/* 0x808B5A30: the profile's build (WAKI_KERONPA): new daWakiKeronpa_c, its constructor inlined (the vtable 0x8097E77C) */
static void wk_build(GM_CTX) {
    I2_FN(0x808B5A30u);
    R(3) = 928;
    BL(0x808B5A48u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B5A58u, hle___ct__13dStageActor_cFv);
        R(0) = 0;
        R(3) = WK_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        gm_set_u32(R(31) + 920, R(0));
        st16(base, (R(31) + 924), R(0));
    }
    R(3) = R(31);
}

/* 0x808B5A90: daWakiKeronpa_c::create (vtable 0x8097E77C + 0x8) */
static void wk_create(GM_CTX) {
    R(7) = gm_u32(R(3) + FB_PARAM);
    R(4) = 0x80940000u;
    LFS(3, F_0_BB30);
    R(6) = 0x80940000u;
    R(0) = rotl32(R(7), 28) & 0xFu;
    LFS(2, F_16_BB34);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = ((int32_t)R(0) * 60);
    LFS(1, F_80);
    LFS(0, F_256);
    R(6) = R(7) & 0xFu;
    gm_set_u32(R(3) + 916, R(6));
    st16(base, (R(3) + 926), R(0));
    STFS(R(3) + 800, 3);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 3);
    STFS(R(3) + 796, 3);
    STFS(R(3) + 808, 1);
    STFS(R(3) + 812, 0);
    R(3) = 1;
}

/* 0x808B5AF0: daWakiKeronpa_c::execute (vtable 0x8097E77C + 0x20) */
static void wk_execute(GM_CTX) {
    I2_FN(0x808B5AF0u);
    BL(0x808B5B00u, hle_fn_2_1483A0);
    R(3) = 1;
}

/* 0x808B5B20: daWakiKeronpa_c::draw (vtable 0x8097E77C + 0x2C) */
static void wk_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808B5B30: daWakiKeronpa_c::deleteReady (vtable 0x8097E77C + 0x38) */
static void wk_deleteReady(GM_CTX) {
    return;
}

/* 0x808B5B40: daWakiKeronpa_c::doDelete (vtable 0x8097E77C + 0x14) */
static void wk_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808B5B50: not read further (by use): calls wk_b5d70, Delete__13dStageActor_cFUc, wk_b5ba0 */
static void wk_b5b50(GM_CTX) {
    I2_FN(0x808B5B50u);
    NV_R(31, R(3));
    BL(0x808B5B68u, hle_fn_2_1485C0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x808B5B80u, hle_Delete__13dStageActor_cFUc);
    } else {
        R(3) = R(31);
        BL(0x808B5B8Cu, hle_fn_2_1483F0);
    }
}

/* 0x808B5BA0: not read further (by use): calls wk_b5c60, wk_b5de0, search__7fBase_cFUi; fields + 920, + 924, + 926 */
static void wk_b5ba0(GM_CTX) {
    I2_FN(0x808B5BA0u);
    NV_R(31, R(3));
    BL(0x808B5BB8u, hle_fn_2_1484B0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 920);
        if (CMPS(R(3), 0) == 0) {
            R(3) = (int16_t)ld16(base, (R(31) + 924));
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                st16(base, (R(31) + 924), R(0));
                return;
            }
            R(3) = R(31);
            BL(0x808B5BECu, hle_fn_2_148630);
            gm_set_u32(R(31) + 920, R(3));
            return;
        }
        BL(0x808B5BF8u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        R(0) = (int16_t)ld16(base, (R(31) + 926));
        R(3) = 0;
        gm_set_u32(R(31) + 920, R(3));
        st16(base, (R(31) + 924), R(0));
        return;
    }
    R(3) = gm_u32(R(31) + 920);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808B5C24u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            st16(base, (R(3) + 1080), R(0));
        } else {
            R(0) = (int16_t)ld16(base, (R(31) + 926));
            R(3) = 0;
            gm_set_u32(R(31) + 920, R(3));
            st16(base, (R(31) + 924), R(0));
        }
    }
}

/* 0x808B5C60: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, getLoopPosX__10dScStage_cFf; fields + 916 */
static void wk_b5c60(GM_CTX) {
    I2_FN(0x808B5C60u);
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
    R(0) = gm_u32(R(7) + 916);
    R(5) = sp + 8;
    R(4) = R(0) & 0xFFu;
    BL(0x808B5CD8u, hle_getRectByID__9dCourse_cFUcP5mRect);
    LFS(31, sp + 8);
    LFS(1, sp + 16);
    LFS(30, sp + 12);
    LFS(0, sp + 20);
    FS(29, F(31) + F(1));
    LFS(1, R(31) + 172);
    FS(28, F(30) - F(0));
    BL(0x808B5CF8u, hle_getLoopPosX__10dScStage_cFf);
    cr_fcmp(ctx, 0, F(31), F(1));
    LFS(0, R(31) + 176);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        if (wm_fle(GM_PASS, 1, 29)) {
            if (wm_fge(GM_PASS, 30, 0)) {
                if (wm_fge(GM_PASS, 0, 28)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x808B5D70: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 841 */
static void wk_b5d70(GM_CTX) {
    I2_FN(0x808B5D70u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x808B5D94u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u8(R(3) + 841);
            R(0) = gm_u8(R(30) + 841);
            if (CMPU(R(4), R(0)) == 0) {
                return;
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x808B5DE0: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 176 */
static void wk_b5de0(GM_CTX) {
    I2_FN(0x808B5DE0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(8) = WK_RO_BB30;
    R(5) = gm_u32(R(5) - 25136);
    R(7) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(4) = R(5) + 0x90000u;
    LFS(0, R(8) + 0);
    LFS(1, R(4) - 344);
    R(4) = R(3);
    LFS(5, R(7) + 56);
    FS(1, F(5) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    LFS(1, R(7) + 64);
    R(6) = cntlzw(R(0));
    R(5) = D_8042C1A0;
    R(6) = rotl32(R(6), 27) & 0xFFu;
    LFS(0, R(8) + 8);
    R(5) = gm_u8(R(5) + R(6));
    R(0) = 0x43300000u;
    FS(4, F(0) * F(1));
    LFS(0, R(8) + 12);
    R(5) = (int8_t)R(5);
    gm_set_u32(sp + 24, R(0));
    R(5) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = (R(8) + 24); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(5));
    FS(1, F(0) + F(4));
    LFS(0, R(8) + 16);
    FS(4, F(5) + F(4));
    { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
    R(6) = sp + 8;
    R(5) = 0;
    FS(2, F(2) - F(3));
    R(7) = 0;
    R(8) = 0;
    FS(1, F(2) * F(1));
    FS(1, F(4) + F(1));
    STFS(sp + 8, 1);
    LFS(1, R(3) + 176);
    R(3) = 224;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x808B5EACu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 0);
    } else {
        R(3) = 0;
    }
}

/* 0x808B5ED0: daWakiKeronpa_c::dtor (vtable 0x8097E77C + 0x48) */
static void wk_dtor(GM_CTX) {
    I2_FN(0x808B5ED0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808B5EFCu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B5F0Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B5F30: the profile's build (AC_WAKI_KILLER): new daWakiKiller_c, its constructor inlined (the vtable 0x8097E860) */
static void wak_build(GM_CTX) {
    I2_FN(0x808B5F30u);
    R(3) = 1008;
    BL(0x808B5F48u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B5F58u, __ct__13dActorState_cFv_80066FC0);
        R(3) = WAK_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808B5F80: daWakiKiller_c::create (vtable 0x8097E860 + 0x8) */
static void wak_create(GM_CTX) {
    I2_FN(0x808B5F80u);
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(0, R(3) + AC_POS_Y);
    R(6) = rotl32(R(0), 28) & 0xFu;
    CR0(ctx, R(6));
    R(7) = R(0) & 0xFu;
    R(5) = rotl32(R(0), 24) & 0xFFu;
    R(4) = rotl32(R(0), 16) & 0x3u;
    R(0) = rotl32(R(0), 12) & 0x3u;
    STFS(R(3) + 992, 0);
    gm_set_u8(R(3) + 1002, (uint8_t)R(7));
    gm_set_u32(R(3) + 996, R(6));
    gm_set_u8(R(3) + 1003, (uint8_t)R(5));
    gm_set_u8(R(3) + 1004, (uint8_t)R(4));
    gm_set_u8(R(3) + 1005, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 996, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = WAK_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B5FE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808B6000: daWakiKiller_c::execute (vtable 0x8097E860 + 0x20) */
static void wak_execute(GM_CTX) {
    I2_FN(0x808B6000u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808B6028u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808B6030u, hle_fn_2_1488A0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B6050: not read further (by use): calls getPlayer__9daPyMng_cFi, Delete__13dStageActor_cFUc; fields + 841 */
static void wak_b6050(GM_CTX) {
    I2_FN(0x808B6050u);
    NV_R(30, 0);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, gm_u8(R(3) + 841));
    for (;;) {
        R(3) = R(29);
        BL(0x808B6084u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(3) + 841);
            if (CMPU(R(31), R(0)) == 0) {
                NV_R(30, 1);
            }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 0) == 0) {
        R(3) = R(28);
        R(4) = 1;
        BL(0x808B60BCu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x808B60E0: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect; fields + 1003 */
static void wak_b60e0(GM_CTX) {
    I2_FN(0x808B60E0u);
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
    R(4) = gm_u8(R(7) + 1003);
    R(5) = sp + 8;
    BL(0x808B6134u, hle_getRectByID__9dCourse_cFUcP5mRect);
    LFS(4, sp + 8);
    LFS(0, R(31) + 172);
    LFS(3, sp + 16);
    LFS(2, sp + 12);
    cr_fcmp(ctx, 0, F(4), F(0));
    LFS(1, sp + 20);
    FS(3, F(4) + F(3));
    FS(1, F(2) - F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        if (wm_fle(GM_PASS, 0, 3)) {
            LFS(0, R(31) + 176);
            if (wm_fge(GM_PASS, 2, 0)) {
                if (wm_fge(GM_PASS, 0, 1)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x808B61B0: not read further (by use): calls rndInt__8dGameComFUl, CalculateDistanceFromActorsNextPosToFurthestPlayer, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 992, + 1002, + 1004, + 1005 */
static void wak_b61b0(GM_CTX) {
    I2_FN(0x808B61B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80430000u);
    NV_R(30, WAK_RO_BB50);
    NV_R(29, R(3));
    LFS(3, R(30) + 16);
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(0) = gm_u8(R(3) + 1002);
    LFS(0, R(4) + 64);
    LFS(1, R(4) + 56);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(30) + 20);
    FS(1, F(1) + F(0));
    LFS(0, R(30) + 24);
    STFS(sp + 32, 3);
    FS(0, F(0) + F(1));
    STFS(sp + 36, 2);
    STFS(sp + 28, 0);
    int skip_29 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = 127;
        BL(0x808B6220u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 44, R(3));
        { uint32_t ea_ = (R(30) + 48); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 40, R(0));
        LFS(0, R(30) + 28);
        { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(31) - 25088);
        FS(1, F(1) - F(2));
        LFS(2, R(3) + 60);
        FS(0, F(0) + F(1));
        FS(0, F(2) - F(0));
        STFS(sp + 32, 0);
        skip_29 = 1;
    }
    if (!skip_29) {
        if (CMPU(R(0), 0x1u) == 0) {
            R(4) = sp + 8;
            BL(0x808B6264u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            LFS(1, R(3) + 176);
            LFS(0, R(3) + 212);
            FS(0, F(1) + F(0));
            STFS(sp + 32, 0);
            skip_29 = 1;
        }
        if (!skip_29) {
            R(3) = gm_u32(R(3) + 996);
            BL(0x808B6288u, rndInt__8dGameComFUl_800B2EE0);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 44, R(3));
            { uint32_t ea_ = (R(30) + 48); FU(3) = ld64(base, ea_); }
            gm_set_u32(sp + 40, R(0));
            LFS(2, R(30) + 32);
            { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
            LFS(1, R(29) + 992);
            FS(3, F(0) - F(3));
            LFS(0, R(30) + 24);
            FS(2, F(2) * F(3));
            FS(1, F(1) + F(2));
            FS(0, F(1) - F(0));
            STFS(sp + 32, 0);
        }
    }
    LFS(0, sp + 36);
    R(6) = 0x43300000u;
    LFS(1, sp + 32);
    R(3) = R(30) + 0;
    LFS(2, sp + 28);
    STFS(sp + 16, 2);
    { uint32_t ea_ = (R(30) + 48); FU(3) = ld64(base, ea_); }
    STFS(sp + 20, 1);
    LFS(2, R(30) + 32);
    STFS(sp + 24, 0);
    R(5) = gm_u8(R(29) + 1004);
    R(7) = gm_u8(R(29) + 1005);
    R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    gm_set_u32(sp + 44, R(7));
    LFS(0, R(3) + R(4));
    R(0) = R(5) & 0x1u;
    CR0(ctx, R(0));
    gm_set_u32(sp + 40, R(6));
    FS(1, F(1) + F(0));
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    STFS(sp + 20, 1);
    FS(0, F(0) - F(3));
    FS(2, F(2) * F(0));
    int skip_30 = 0;
    if (CR_BIT(ctx, 2)) {
        if (CMPU(R(5), 0x2u) != 0) {
            skip_30 = 1;
        }
        if (!skip_30) {
            FS(0, F(1) + F(2));
            STFS(sp + 20, 0);
            skip_30 = 1;
        }
    }
    if (!skip_30) {
        LFS(0, R(30) + 36);
        cr_cmp_u(ctx, 0, R(5), 0x3u);
        FS(0, F(0) * F(2));
        FS(0, F(1) + F(0));
        STFS(sp + 20, 0);
        if (CR_BIT(ctx, 2)) {
            FS(0, F(0) + F(2));
            STFS(sp + 20, 0);
        }
    }
    LFS(0, R(30) + 40);
    NV_R(30, 0);
    FS(31, F(0) + F(2));
    for (;;) {
        R(3) = gm_u8(R(29) + 1004);
        R(0) = R(3) + 1;
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(5) = sp + 16;
        R(3) = 127;
        R(4) = 4;
        R(6) = 0;
        R(7) = 0;
        BL(0x808B6374u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        LFS(0, sp + 20);
        NV_R(30, R(30) + 1);
        FS(0, F(0) - F(31));
        STFS(sp + 20, 0);
    }
}

/* 0x808B63C0: daWakiKiller_c::initializeState_Move (its StateID's, sinit) */
static void wak_initializeState_Move(GM_CTX) {
    R(0) = 31;
    st16(base, (R(3) + 1000), R(0));
}

/* 0x808B63D0: daWakiKiller_c::finalizeState_Move (its StateID's, sinit) */
static void wak_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808B63E0: daWakiKiller_c::executeState_Move (its StateID's, sinit) */
static void wak_executeState_Move(GM_CTX) {
    I2_FN(0x808B63E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(30);
        BL(0x808B640Cu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x808B6420u, hle_fn_2_148930);
            if (CMPS(R(3), 0) != 0) {
                NV_R(31, 1);
                break;
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = ld16(base, (R(29) + 1000));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            st16(base, (R(29) + 1000), R(0));
        }
        R(0) = ld16(base, (R(29) + 1000));
        if (CMPU(R(0), 0x1Eu) == 0) {
            R(3) = R(29);
            R(4) = sp + 16;
            BL(0x808B6470u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(4) = 0x80430000u;
            R(6) = 0x80940000u;
            R(4) = gm_u32(R(4) - 25088);
            R(7) = 0x80940000u;
            LFS(3, R(3) + 176);
            R(5) = 0x80430000u;
            LFS(1, R(4) + 64);
            R(3) = sp + 8;
            LFS(2, R(4) + 56);
            R(4) = R(29) + 980;
            LFS(0, F_0_BB60);
            FS(2, F(2) + F(1));
            LFS(1, F_64_BB88);
            STFS(R(29) + 984, 3);
            FS(1, F(1) + F(2));
            STFS(R(29) + 988, 0);
            STFS(R(29) + 980, 1);
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            BL(0x808B64C4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 445;
            R(6) = 0;
            BL(0x808B64D8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(0) = ld16(base, (R(29) + 1000));
        if (CMPS(R(0), 0) == 0) {
            R(3) = 64;
            BL(0x808B64ECu, rndInt__8dGameComFUl_800B2EE0);
            R(4) = R(3) & 0xFFFFu;
            R(3) = R(29);
            R(0) = R(4) + 240;
            st16(base, (R(29) + 1000), R(0));
            BL(0x808B6500u, hle_fn_2_148A00);
        }
    }
}

/* 0x808B6520: daWakiKiller_c::dtor (vtable 0x8097E860 + 0x48) */
static void wak_dtor(GM_CTX) {
    I2_FN(0x808B6520u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808B654Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B655Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B6580: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wak_sinit(GM_CTX) {
    I2_FN(0x808B6580u);
    gptr sp = gm_frame_sp;
    R(7) = WAK_PROFILE;
    R(3) = R(7) + 240;
    R(6) = R(7) + 252;
    R(5) = R(7) + 264;
    R(4) = R(7) + 276;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 240));
    R(10) = gm_u32(R(7) + 252);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 2376;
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
    BL(0x808B6604u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 2376;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, WAK_DATA_E984);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808B6690;
    R(9) = gm_u32(sp + 24);
    R(5) = WAK_BSS_F6A8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 2376, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808B6670u, __register_global_object_8076D820);
}

/* 0x808B6810: the profile's build (WAKI_KOKOOPA_FIRE): new daWakiKokoopaFire_c, its constructor inlined (the vtable 0x8097E9E8) */
static void wkf_build(GM_CTX) {
    I2_FN(0x808B6810u);
    R(3) = 1056;
    BL(0x808B6828u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B6838u, __ct__13dActorState_cFv_80066FC0);
        R(3) = WKF_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808B6860: daWakiKokoopaFire_c::create (vtable 0x8097E9E8 + 0x8) */
static void wkf_create(GM_CTX) {
    I2_FN(0x808B6860u);
    gptr sp = gm_frame_sp;
    R(4) = -1;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(R(3) + 1004, R(4));
    R(0) = rotl32(R(0), 28) & 0xFu;
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1008, R(4));
    gm_set_u32(R(3) + 1012, R(4));
    gm_set_u32(R(3) + 1016, R(4));
    gm_set_u32(R(3) + 1020, R(4));
    gm_set_u32(R(3) + 1028, R(0));
    if (CR_BIT(ctx, 1)) {
        BL(0x808B68A0u, hle_fn_2_1493F0);
    }
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(3) = R(31) + 916;
    R(0) = R(0) & 0x1u;
    gm_set_u32(R(31) + 1024, R(0));
    R(4) = WKF_SID_WAKI;
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B68C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B68E0: daWakiKokoopaFire_c::execute (vtable 0x8097E9E8 + 0x20) */
static void wkf_execute(GM_CTX) {
    I2_FN(0x808B68E0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B68FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808B6910: daWakiKokoopaFire_c::draw (vtable 0x8097E9E8 + 0x2C) */
static void wkf_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808B6920: daWakiKokoopaFire_c::deleteReady (vtable 0x8097E9E8 + 0x38) */
static void wkf_deleteReady(GM_CTX) {
    return;
}

/* 0x808B6930: daWakiKokoopaFire_c::doDelete (vtable 0x8097E9E8 + 0x14) */
static void wkf_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808B6940: not read further (by use): calls wkf_b69a0, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 4 */
static void wkf_b6940(GM_CTX) {
    I2_FN(0x808B6940u);
    gptr sp = gm_frame_sp;
    R(5) = R(4);
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x808B6964u, hle_fn_2_1491F0);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(5) = sp + 8;
    R(3) = 280;
    R(6) = 0;
    R(4) = rotl32(R(0), 20) & 0x30u;
    R(7) = 0;
    BL(0x808B6980u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x808B69A0: not read further (by use): calls __ptmf_scall4 */
static void wkf_b69a0(GM_CTX) {
    I2_FN(0x808B69A0u);
    R(6) = WKF_RO_BB98;
    R(0) = gm_u32(R(4) + 1024);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(6) + R(0);
    BL(0x808B69C4u, __ptmf_scall4_802DCC24);
}

/* 0x808B69E0: not read further (by use): calls rndInt__8dGameComFUl, getDispCenterY__8dGameComFv; fields + 4 */
static void wkf_b69e0(GM_CTX) {
    I2_FN(0x808B69E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(31, WKF_RO_BB90);
    R(3) = 5;
    BL(0x808B6A10u, rndInt__8dGameComFUl_800B2EE0);
    NV_R(30, R(3) - 3);
    BL(0x808B6A18u, getDispCenterY__8dGameComFv_800B30E0);
    R(0) = gm_u32(R(28) + 4);
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    int skip_31 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(29) + 4);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) skip_31 = 1;
    }
    if (!skip_31) {
        LFS(0, R(31) + 32);
        FS(0, F(0) + F(1));
        STFS(R(27) + FB_PARAM, 0);
    } else {
        LFS(0, R(31) + 32);
        FS(0, F(1) - F(0));
        STFS(R(27) + FB_PARAM, 0);
    }
    R(3) = R(30) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80430000u;
    { uint32_t ea_ = (R(31) + 48); FU(1) = ld64(base, ea_); }
    R(11) = sp + 48;
    R(3) = gm_u32(R(3) - 25088);
    gm_set_u32(sp + 8, R(0));
    LFS(3, R(3) + 64);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(4, R(3) + 56);
    FS(2, F(0) - F(1));
    LFS(0, R(31) + 40);
    FS(4, F(4) + F(3));
    LFS(3, R(31) + 36);
    LFS(1, R(27) + FB_PARAM);
    FS(2, F(0) * F(2));
    LFS(0, R(31) + 44);
    FS(3, F(3) + F(4));
    STFS(R(27) + FB_PROF_NAME, 0);
    FS(0, F(1) + F(2));
    STFS(R(27) + 0, 3);
    STFS(R(27) + FB_PARAM, 0);
}

/* 0x808B6AC0: not read further (by use): calls rndInt__8dGameComFUl, fn_800B30C0; fields + 0 */
static void wkf_b6ac0(GM_CTX) {
    I2_FN(0x808B6AC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, WKF_RO_BB90);
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(3) = 5;
    BL(0x808B6AF4u, rndInt__8dGameComFUl_800B2EE0);
    NV_R(30, R(3) - 3);
    BL(0x808B6AFCu, fn_800B30C0);
    LFS(0, R(29) + 0);
    if (wm_fge(GM_PASS, 0, 1)) {
        LFS(0, R(31) + 32);
        FS(0, F(1) - F(0));
        STFS(R(28) + 0, 0);
    } else {
        LFS(0, R(31) + 32);
        FS(0, F(0) + F(1));
        STFS(R(28) + 0, 0);
    }
    R(3) = R(30) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80430000u;
    { uint32_t ea_ = (R(31) + 48); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    R(3) = gm_u32(R(3) - 25088);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    LFS(0, R(31) + 56);
    FS(3, F(1) - F(2));
    LFS(4, R(3) + 60);
    LFS(1, R(31) + 36);
    LFS(2, R(28) + 0);
    FS(3, F(0) * F(3));
    LFS(0, R(31) + 44);
    FS(1, F(1) + F(4));
    STFS(R(28) + FB_PROF_NAME, 0);
    FS(0, F(2) + F(3));
    STFS(R(28) + FB_PARAM, 1);
    STFS(R(28) + 0, 0);
}

/* 0x808B6BA0: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect; fields + 1028 */
static void wkf_b6ba0(GM_CTX) {
    I2_FN(0x808B6BA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) - 24120);
    R(3) = gm_u32(CD_P);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(31) + 1028);
    R(5) = sp + 8;
    R(4) = R(0) & 0xFFu;
    BL(0x808B6BF4u, hle_getRectByID__9dCourse_cFUcP5mRect);
    LFS(0, sp + 8);
    STFS(R(31) + 1032, 0);
    LFS(0, sp + 12);
    STFS(R(31) + 1036, 0);
    LFS(1, sp + 8);
    LFS(0, sp + 16);
    FS(0, F(1) + F(0));
    STFS(R(31) + 1040, 0);
    LFS(1, sp + 12);
    LFS(0, sp + 20);
    FS(0, F(1) - F(0));
    STFS(R(31) + 1044, 0);
}

/* 0x808B6C40: not read further (by use): calls getPlayer__9daPyMng_cFi, wkf_b6ce0 */
static void wkf_b6c40(GM_CTX) {
    I2_FN(0x808B6C40u);
    NV_R(31, 1);
    NV_R(30, 0x80430000u);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(29);
        BL(0x808B6C74u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(29) & 0xFFu;
            R(3) = gm_u8(R(30) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                R(4) = R(4) + 172;
                BL(0x808B6CA0u, hle_fn_2_149530);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0;
                    return;
                }
            }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1;
}

/* 0x808B6CE0: not read further (by use): no calls; fields + 1032 */
static void wkf_b6ce0(GM_CTX) {
    LFS(1, R(4) + 0);
    LFS(0, R(3) + 1032);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    LFS(0, R(3) + 1040);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(4) + 4);
    LFS(0, R(3) + 1036);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    LFS(0, R(3) + 1044);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x808B6D40: not read further (by use): no calls; fields + 1004, + 1008, + 1012, + 1016 */
static void wkf_b6d40(GM_CTX) {
    R(7) = gm_u32(R(3) + 1016);
    R(6) = gm_u32(R(3) + 1012);
    R(5) = gm_u32(R(3) + 1008);
    R(0) = gm_u32(R(3) + 1004);
    gm_set_u32(R(3) + 1020, R(7));
    gm_set_u32(R(3) + 1016, R(6));
    gm_set_u32(R(3) + 1012, R(5));
    gm_set_u32(R(3) + 1008, R(0));
    gm_set_u32(R(3) + 1004, R(4));
}

/* 0x808B6D70: not read further (by use): no calls; fields + 4, + 976 */
static void wkf_b6d70(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 20) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = ((int32_t)R(0) * 60);
        gm_set_u32(R(3) + 976, R(0));
    } else {
        R(0) = 140;
        gm_set_u32(R(3) + 976, R(0));
    }
    R(0) = gm_u32(R(3) + 976);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x808B6DA0: not read further (by use): no calls; fields + 4 */
static void wkf_b6da0(GM_CTX) {
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 20) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = ((int32_t)R(0) * 60);
        gm_set_u32(R(3) + 976, R(0));
        return;
    }
    R(0) = 140;
    gm_set_u32(R(3) + 976, R(0));
    R(4) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
    R(4) = R(0) & 0x7Fu;
    R(0) = R(4) + 140;
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x808B6DE0: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 1024 */
static void wkf_b6de0(GM_CTX) {
    I2_FN(0x808B6DE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(4) = 0x80940000u;
    NV_R(30, R(3));
    LFS(31, F_M500000);
    NV_R(27, sp + 8);
    NV_R(26, sp + 24);
    NV_R(31, 0);
    NV_R(25, 0);
    NV_R(28, 0x80430000u);
    NV_R(29, 1);
    for (;;) {
        R(3) = R(25);
        BL(0x808B6E28u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        STFS(R(27) + 0, 31);
        gm_set_u32(R(26) + 0, R(25));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(25) & 0xFFu;
            R(4) = gm_u8(R(28) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
            R(0) = R(4) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 1024);
                if (CMPS(R(0), 1) == 0) {
                    LFS(0, R(3) + 172);
                    STFS(R(27) + 0, 0);
                } else {
                    LFS(0, R(3) + 176);
                    STFS(R(27) + 0, 0);
                }
                NV_R(31, R(31) + 1);
            }
        }
        NV_R(25, R(25) + 1);
        NV_R(26, R(26) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(27, R(27) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = sp + 8;
    R(4) = sp + 24;
    R(8) = 0;
    for (;;) {
        R(9) = R(8) + 1;
        R(5) = sp + 8;
        R(7) = rotl32(R(9), 2) & 0xFFFFFFFCu;
        R(6) = sp + 24;
        { uint32_t a_ = R(9); R(0) = 0x4u - a_; ctx->xer_ca = 0x4u >= a_; }
        R(5) = R(5) + R(7);
        R(6) = R(6) + R(7);
        ctx->ctr = R(0);
        if (CMPS(R(9), 4) < 0) {
            for (;;) {
                LFS(1, R(3) + 0);
                LFS(0, R(5) + 0);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(7) = gm_u32(R(4) + 0);
                    R(0) = gm_u32(R(6) + 0);
                    gm_set_u32(R(4) + 0, R(0));
                    STFS(R(3) + 0, 0);
                    gm_set_u32(R(6) + 0, R(7));
                    STFS(R(5) + 0, 1);
                }
                R(5) = R(5) + 4;
                R(6) = R(6) + 4;
                R(9) = R(9) + 1;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        R(8) = R(8) + 1;
        R(4) = R(4) + 4;
        cr_cmp_s(ctx, 0, (int32_t)R(8), 3);
        R(3) = R(3) + 4;
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(6) = gm_u32(sp + 24);
    R(3) = R(31);
    R(5) = gm_u32(sp + 28);
    R(4) = gm_u32(sp + 32);
    R(0) = gm_u32(sp + 36);
    gm_set_u32(R(30) + 988, R(6));
    gm_set_u32(R(30) + 992, R(5));
    gm_set_u32(R(30) + 996, R(4));
    gm_set_u32(R(30) + 1000, R(0));
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 80;
}

/* 0x808B6F50: not read further (by use): calls rndInt__8dGameComFUl; fields + 1004, + 1008 */
static void wkf_b6f50(GM_CTX) {
    I2_FN(0x808B6F50u);
    gptr sp = gm_frame_sp;
    R(8) = 0;
    R(5) = 0;
    R(0) = 8;
    R(6) = sp + 8;
    ctx->ctr = R(0);
    R(7) = R(3) + FB_PROF_NAME;
    for (;;) {
        R(0) = gm_u32(R(3) + 1004);
        gm_set_u32(R(6) + 0, R(5));
        if (CMPS(R(8), R(0)) == 0) {
            R(4) = gm_u32(R(6) + 0);
            R(0) = R(4) + 1;
            gm_set_u32(R(6) + 0, R(0));
        }
        R(0) = gm_u32(R(3) + 1008);
        if (CMPS(R(8), R(0)) == 0) {
            R(4) = gm_u32(R(6) + 0);
            R(0) = R(4) + 1;
            gm_set_u32(R(6) + 0, R(0));
        }
        R(0) = gm_u32(R(7) + 1004);
        if (CMPS(R(8), R(0)) == 0) {
            R(4) = gm_u32(R(6) + 0);
            R(0) = R(4) + 1;
            gm_set_u32(R(6) + 0, R(0));
        }
        R(0) = gm_u32(R(7) + 1008);
        if (CMPS(R(8), R(0)) == 0) {
            R(4) = gm_u32(R(6) + 0);
            R(0) = R(4) + 1;
            gm_set_u32(R(6) + 0, R(0));
        }
        R(0) = gm_u32(R(7) + 1012);
        if (CMPS(R(8), R(0)) == 0) {
            R(4) = gm_u32(R(6) + 0);
            R(0) = R(4) + 1;
            gm_set_u32(R(6) + 0, R(0));
        }
        R(6) = R(6) + 4;
        R(8) = R(8) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    NV_R(31, sp + 8);
    NV_R(30, WKF_RO_BBD0);
    NV_R(29, 0);
    for (;;) {
        R(3) = 16;
        BL(0x808B7020u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(30) + R(0));
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(31) + R(0));
        if (CMPS(R(0), 3) >= 0) {
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), 30) < 0) { GM_LOOP(); continue; }
        }
        return;
    }
}

/* 0x808B7060: not read further (by use): calls wkf_b7290, wkf_b7390, wkf_b7470, wkf_b7520, wkf_b72e0; fields + 4 */
static void wkf_b7060(GM_CTX) {
    I2_FN(0x808B7060u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, R(4));
    R(6) = gm_u32(R(4) + 980);
    if (CMPS(R(6), 1) <= 0) {
        R(5) = 0;
    }
    if (CMPU(R(5), 0x7u) <= 0) {
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(3) = WKF_DATA_E9C4;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x808B70ACu: {
            R(5) = gm_u32(R(30) + 988);
            R(4) = R(30);
            R(3) = sp + 92;
            BL(0x808B70BCu, hle_fn_2_149AE0);
            LFS(0, sp + 92);
            STFS(R(31) + 0, 0);
            LFS(0, sp + 96);
            STFS(R(31) + FB_PARAM, 0);
            LFS(0, sp + 100);
            STFS(R(31) + FB_PROF_NAME, 0);
            break;
        }
        case 0x808B70D8u: {
            R(5) = gm_u32(R(30) + 992);
            R(4) = R(30);
            R(3) = sp + 80;
            BL(0x808B70E8u, hle_fn_2_149AE0);
            LFS(0, sp + 80);
            STFS(R(31) + 0, 0);
            LFS(0, sp + 84);
            STFS(R(31) + FB_PARAM, 0);
            LFS(0, sp + 88);
            STFS(R(31) + FB_PROF_NAME, 0);
            break;
        }
        case 0x808B7104u: {
            { uint32_t a_ = R(6); R(0) = a_ + 0xFFFFFFFEu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = 0;
            }
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(30);
            R(5) = R(30) + R(0);
            R(3) = sp + 68;
            R(5) = gm_u32(R(5) + 988);
            BL(0x808B7128u, hle_fn_2_149AE0);
            LFS(0, sp + 68);
            STFS(R(31) + 0, 0);
            LFS(0, sp + 72);
            STFS(R(31) + FB_PARAM, 0);
            LFS(0, sp + 76);
            STFS(R(31) + FB_PROF_NAME, 0);
            break;
        }
        case 0x808B7144u: {
            { uint32_t a_ = R(6); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = 0;
            }
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(30);
            R(5) = R(30) + R(0);
            R(3) = sp + 56;
            R(5) = gm_u32(R(5) + 988);
            BL(0x808B7168u, hle_fn_2_149AE0);
            LFS(0, sp + 56);
            STFS(R(31) + 0, 0);
            LFS(0, sp + 60);
            STFS(R(31) + FB_PARAM, 0);
            LFS(0, sp + 64);
            STFS(R(31) + FB_PROF_NAME, 0);
            break;
        }
        case 0x808B7184u: {
            R(3) = R(30);
            BL(0x808B718Cu, hle_fn_2_149BE0);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(4) = R(30);
            R(5) = R(30) + R(0);
            R(3) = sp + 44;
            R(5) = gm_u32(R(5) + 988);
            BL(0x808B71A4u, hle_fn_2_149AE0);
            LFS(0, sp + 44);
            STFS(R(31) + 0, 0);
            LFS(0, sp + 48);
            STFS(R(31) + FB_PARAM, 0);
            LFS(0, sp + 52);
            STFS(R(31) + FB_PROF_NAME, 0);
            break;
        }
        case 0x808B71C0u: {
            R(3) = R(30);
            BL(0x808B71C8u, hle_fn_2_149CC0);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(4) = R(30);
            R(5) = R(30) + R(0);
            R(3) = sp + 32;
            R(5) = gm_u32(R(5) + 988);
            BL(0x808B71E0u, hle_fn_2_149AE0);
            LFS(0, sp + 32);
            STFS(R(31) + 0, 0);
            LFS(0, sp + 36);
            STFS(R(31) + FB_PARAM, 0);
            LFS(0, sp + 40);
            STFS(R(31) + FB_PROF_NAME, 0);
            break;
        }
        case 0x808B71FCu: {
            R(3) = R(30);
            BL(0x808B7204u, hle_fn_2_149D70);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(4) = R(30);
            R(5) = R(30) + R(0);
            R(3) = sp + 20;
            R(5) = gm_u32(R(5) + 988);
            BL(0x808B721Cu, hle_fn_2_149AE0);
            LFS(0, sp + 20);
            STFS(R(31) + 0, 0);
            LFS(0, sp + 24);
            STFS(R(31) + FB_PARAM, 0);
            LFS(0, sp + 28);
            STFS(R(31) + FB_PROF_NAME, 0);
            break;
        }
        case 0x808B7238u: {
            R(5) = gm_u32(R(30) + 988);
            R(4) = R(30);
            R(6) = gm_u32(R(30) + 992);
            R(3) = sp + 8;
            BL(0x808B724Cu, hle_fn_2_149B30);
            LFS(0, sp + 8);
            STFS(R(31) + 0, 0);
            LFS(0, sp + 12);
            STFS(R(31) + FB_PARAM, 0);
            LFS(0, sp + 16);
            STFS(R(31) + FB_PROF_NAME, 0);
            break;                                  /* (the original runs on into the code after the table) */
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = 0x80940000u;
    LFS(1, R(31) + FB_PARAM);
    LFS(0, F_24);
    FS(0, F(1) + F(0));
    STFS(R(31) + FB_PARAM, 0);
}

/* 0x808B7290: not read further (by use): calls getPlayer__9daPyMng_cFi */
static void wkf_b7290(GM_CTX) {
    I2_FN(0x808B7290u);
    NV_R(31, R(3));
    R(3) = R(5);
    BL(0x808B72ACu, hle_getPlayer__9daPyMng_cFi);
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(R(31) + 0, 2);
    STFS(R(31) + FB_PARAM, 1);
    STFS(R(31) + FB_PROF_NAME, 0);
}

/* 0x808B72E0: not read further (by use): calls wkf_b7290 */
static void wkf_b72e0(GM_CTX) {
    I2_FN(0x808B72E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(6));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = sp + 20;
    BL(0x808B730Cu, hle_fn_2_149AE0);
    R(4) = R(30);
    R(5) = R(31);
    R(3) = sp + 8;
    BL(0x808B731Cu, hle_fn_2_149AE0);
    R(4) = 0x80940000u;
    R(3) = 0x80940000u;
    LFS(3, F_0_5_BC14);
    LFS(1, F_1_BC18);
    LFS(0, sp + 8);
    FS(2, F(1) - F(3));
    LFS(1, sp + 20);
    FS(0, F(3) * F(0));
    FS(1, F(2) * F(1));
    FS(0, F(1) + F(0));
    STFS(R(29) + 0, 0);
    LFS(1, sp + 24);
    LFS(0, sp + 12);
    FS(1, F(2) * F(1));
    FS(0, F(3) * F(0));
    FS(0, F(1) + F(0));
    STFS(R(29) + FB_PARAM, 0);
    LFS(0, R(30) + 180);
    STFS(R(29) + FB_PROF_NAME, 0);
}

/* 0x808B7390: not read further (by use): calls fn_800B30C0, getDispCenterY__8dGameComFv, getPlayer__9daPyMng_cFi; fields + 980, + 1024 */
static void wkf_b7390(GM_CTX) {
    I2_FN(0x808B7390u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    BL(0x808B73BCu, fn_800B30C0);
    STFS(sp + 8, 1);
    BL(0x808B73C4u, getDispCenterY__8dGameComFv_800B30E0);
    R(3) = 0x80940000u;
    STFS(sp + 12, 1);
    LFS(31, F_1e06);
    NV_R(31, R(28));
    NV_R(30, -1);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + 980);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 988);
        BL(0x808B73E8u, hle_getPlayer__9daPyMng_cFi);
        R(0) = gm_u32(R(28) + 1024);
        if (CMPS(R(0), 1) == 0) {
            LFS(1, R(3) + 176);
            LFS(0, sp + 12);
            FS(0, F(1) - F(0));
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
        } else {
            LFS(1, R(3) + 172);
            LFS(0, sp + 8);
            FS(0, F(1) - F(0));
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
        }
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 0)) {
            FU(31) = FU(0);
            NV_R(30, R(29));
        }
        NV_R(31, R(31) + 4);
        NV_R(29, R(29) + 1);
    }
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(30);
}

/* 0x808B7470: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 980, + 1024 */
static void wkf_b7470(GM_CTX) {
    I2_FN(0x808B7470u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(31, F_M1e06);
    NV_R(30, -1);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {
        R(0) = gm_u32(R(28) + 980);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 988);
        BL(0x808B74B8u, hle_getPlayer__9daPyMng_cFi);
        R(0) = gm_u32(R(28) + 1024);
        if (CMPS(R(0), 1) == 0) {
            LFS(0, R(3) + 176);
        } else {
            LFS(0, R(3) + 172);
        }
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 1)) {
            FU(31) = FU(0);
            NV_R(30, R(29));
        }
        NV_R(31, R(31) + 4);
        NV_R(29, R(29) + 1);
    }
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(30);
}

/* 0x808B7520: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 980, + 1024 */
static void wkf_b7520(GM_CTX) {
    I2_FN(0x808B7520u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(31, F_1e06);
    NV_R(30, -1);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {
        R(0) = gm_u32(R(28) + 980);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 988);
        BL(0x808B7568u, hle_getPlayer__9daPyMng_cFi);
        R(0) = gm_u32(R(28) + 1024);
        if (CMPS(R(0), 1) == 0) {
            LFS(0, R(3) + 176);
        } else {
            LFS(0, R(3) + 172);
        }
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 0)) {
            FU(31) = FU(0);
            NV_R(30, R(29));
        }
        NV_R(31, R(31) + 4);
        NV_R(29, R(29) + 1);
    }
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(30);
}

/* 0x808B75D0: daWakiKokoopaFire_c::initializeState_Waki (its StateID's, sinit) */
static void wkf_initializeState_Waki(GM_CTX) {
    hle_fn_2_1495C0(ctx, base); return;
}

/* 0x808B75E0: daWakiKokoopaFire_c::finalizeState_Waki (its StateID's, sinit) */
static void wkf_finalizeState_Waki(GM_CTX) {
    return;
}

/* 0x808B75F0: daWakiKokoopaFire_c::executeState_Waki (its StateID's, sinit) */
static void wkf_executeState_Waki(GM_CTX) {
    I2_FN(0x808B75F0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1028);
    if (CMPS(R(0), 0) > 0) {
        BL(0x808B7618u, hle_fn_2_149490);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            BL(0x808B7628u, hle_fn_2_1495C0);
            return;
        }
    }
    R(3) = gm_u32(R(30) + 976);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 976, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(30);
        BL(0x808B7644u, hle_fn_2_149630);
        gm_set_u32(R(30) + 980, R(3));
        R(3) = R(30);
        BL(0x808B7650u, hle_fn_2_1497A0);
        NV_R(31, R(3));
        R(4) = R(30);
        R(5) = R(31);
        R(3) = sp + 20;
        BL(0x808B7664u, hle_fn_2_1498B0);
        R(3) = R(30);
        R(4) = sp + 20;
        BL(0x808B7670u, hle_fn_2_149190);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, sp + 28);
            LFS(1, sp + 24);
            LFS(2, sp + 20);
            STFS(R(3) + 1120, 2);
            STFS(R(3) + 1124, 1);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            STFS(R(3) + 1128, 0);
        }
        R(3) = R(30);
        R(4) = R(31);
        BL(0x808B76A8u, hle_fn_2_149590);
        R(3) = R(30);
        BL(0x808B76B0u, hle_fn_2_1495F0);
    }
}

/* 0x808B76D0: daWakiKokoopaFire_c::dtor (vtable 0x8097E9E8 + 0x48) */
static void wkf_dtor(GM_CTX) {
    I2_FN(0x808B76D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808B76FCu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B770Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B7730: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wkf_sinit(GM_CTX) {
    I2_FN(0x808B7730u);
    gptr sp = gm_frame_sp;
    R(7) = WKF_PROFILE;
    R(3) = R(7) + 272;
    R(6) = R(7) + 284;
    R(5) = R(7) + 296;
    R(4) = R(7) + 308;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 272));
    R(10) = gm_u32(R(7) + 284);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 2312;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 296);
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
    BL(0x808B77B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 2312;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, WKF_DATA_EB10);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808B7840;
    R(9) = gm_u32(sp + 24);
    R(5) = WKF_BSS_F6E8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 2312, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808B7820u, __register_global_object_8076D820);
}

/* 0x808B79C0: the profile's build (AC_WAKI_KOOPA_FIRE): new daWakiKoopaFire_c, its constructor inlined (the vtable 0x8097EB58) */
static void wakf_build(GM_CTX) {
    I2_FN(0x808B79C0u);
    R(3) = 1192;
    BL(0x808B79D8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B79E8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = WAKF_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808B7A10: not read further (by use): no calls */
static void wakf_b7a10(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x808B7A20: not read further (by use): no calls */
static void wakf_b7a20(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x808B7A30: daWakiKoopaFire_c::create (vtable 0x8097EB58 + 0x8) */
static void wakf_create(GM_CTX) {
    I2_FN(0x808B7A30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) - 24120);
    R(3) = gm_u32(CD_P);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(5) = R(31) + 980;
    R(4) = rotl32(R(0), 20) & 0xFu;
    BL(0x808B7A84u, hle_getRectByID__9dCourse_cFUcP5mRect);
    R(0) = 0;
    gm_set_u32(R(31) + 1116, R(0));
    R(3) = R(31) + 916;
    gm_set_u32(R(31) + 1120, R(0));
    R(4) = WAKF_SID_WAIT;
    gm_set_u32(R(31) + 1124, R(0));
    gm_set_u32(R(31) + 1128, R(0));
    gm_set_u32(R(31) + 1132, R(0));
    gm_set_u32(R(31) + 1136, R(0));
    gm_set_u32(R(31) + 1140, R(0));
    gm_set_u32(R(31) + 1144, R(0));
    gm_set_u32(R(31) + 1148, R(0));
    gm_set_u32(R(31) + 1152, R(0));
    gm_set_u32(R(31) + 1156, R(0));
    gm_set_u32(R(31) + 1160, R(0));
    gm_set_u32(R(31) + 1164, R(0));
    gm_set_u32(R(31) + 1168, R(0));
    gm_set_u32(R(31) + 1172, R(0));
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B7AE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B7B00: daWakiKoopaFire_c::execute (vtable 0x8097EB58 + 0x20) */
static void wakf_execute(GM_CTX) {
    I2_FN(0x808B7B00u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808B7B28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 976);
    R(3) = 1;
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 976, R(0));
}

/* 0x808B7B50: daWakiKoopaFire_c::draw (vtable 0x8097EB58 + 0x2C) */
static void wakf_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808B7B60: daWakiKoopaFire_c::deleteReady (vtable 0x8097EB58 + 0x38) */
static void wakf_deleteReady(GM_CTX) {
    return;
}

/* 0x808B7B70: daWakiKoopaFire_c::doDelete (vtable 0x8097EB58 + 0x14) */
static void wakf_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808B7B80: not read further (by use): calls getNumInGame__9daPyMng_cFv; fields + 4, + 980, + 984, + 988, + 992 */
static void wakf_b7b80(GM_CTX) {
    I2_FN(0x808B7B80u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(2);
    FU(30) = FU(1);
    NV_R(31, R(3));
    BL(0x808B7BB0u, hle_getNumInGame__9daPyMng_cFv);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(4) = 0x80430000u;
    R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(0) = R(0) & 0xFu;
    LFS(0, R(5) + 60);
    R(4) = WAKF_RO_BC40;
    LFS(1, R(5) + 56);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    LFS(2, R(5) + 68);
    LFS(3, R(5) + 64);
    STFS(sp + 32, 1);
    LFS(1, R(4) + 52);
    STFS(sp + 20, 0);
    STFS(sp + 24, 3);
    STFS(sp + 12, 2);
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 1) > 0) {
            FU(2) = FU(1) ^ 0x8000000000000000ull;
        } else {
            R(3) = 0x80940000u;
            LFS(2, F_0_BC28);
        }
        LFS(1, R(31) + 980);
        if (wm_fge(GM_PASS, 30, 1)) {
            LFS(0, R(31) + 988);
            FS(0, F(1) + F(0));
            FS(0, F(2) + F(0));
            cr_fcmp(ctx, 0, F(30), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(1, R(31) + 984);
                cr_fcmp(ctx, 0, F(31), F(1));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, R(31) + 992);
                    FS(0, F(1) - F(0));
                    if (wm_fge(GM_PASS, 31, 0)) {
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x808B7C80: not read further (by use): no calls */
static void wakf_b7c80(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x808B7C90: not read further (by use): calls search__7fBase_cFUi, wakf_b7b80; fields + 4, + 172, + 176, + 916, + 976, + 1180, + 1184 */
static void wakf_b7c90(GM_CTX) {
    I2_FN(0x808B7C90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = 0x43300000u;
    gm_set_u32(sp + 24, R(4));
    NV_R(28, R(3));
    NV_R(30, rotl32(R(0), 24) & 0xFu);
    CR0(ctx, R(30));
    gm_set_u32(sp + 32, R(4));
    if (!CR_BIT(ctx, 1)) {
        NV_R(30, 5);
    }
    NV_R(26, R(28));
    NV_R(29, 1);
    NV_R(27, 0);
    for (;;) {
        if (CMPS(R(27), R(30)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(26) + 1116);
        if (CMPS(R(3), 0) != 0) {
            BL(0x808B7CECu, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 0);
                gm_set_u32(R(28) + 976, R(29));
                break;
            }
        }
        NV_R(26, R(26) + 4);
        NV_R(27, R(27) + 1);
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(28) + FB_PARAM);
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(0) = R(0) & 0xFu;
    LFS(1, R(28) + AC_POS_Y);
    LFS(2, R(4) + 60);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    LFS(3, R(4) + 56);
    R(3) = WAKF_RO_BC40;
    LFS(4, R(4) + 68);
    LFS(5, R(4) + 64);
    LFS(0, R(28) + AC_POS_X);
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 8, 5);
    STFS(sp + 12, 4);
    STFS(R(28) + 1180, 0);
    STFS(R(28) + 1184, 1);
    if (CR_BIT(ctx, 2)) {
        FS(1, F(3) + F(5));
        LFS(0, R(3) + 40);
        FS(0, F(0) + F(1));
        STFS(R(28) + 1180, 0);
    }
    R(0) = gm_u32(R(28) + FB_PARAM);
    NV_R(25, rotl32(R(0), 28) & 0xFu);
    CR0(ctx, R(25));
    if (!CR_BIT(ctx, 1)) {
        NV_R(25, 3);
    }
    R(0) = R(0) & 0xFu;
    R(3) = WAKF_RO_BC40;
    NV_R(31, 0);
    LFS(0, R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    LFS(31, R(3) + 24);
    NV_R(26, 0);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    NV_R(24, gm_u32(sp + 44));
    if (CR_BIT(ctx, 2)) {
        LFS(1, sp + 16);
        R(3) = R(28);
        LFS(0, sp + 8);
        LFS(2, R(28) + 1184);
        FS(1, F(1) + F(0));
        BL(0x808B7DC8u, hle_fn_2_14A3D0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(25) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            NV_R(27, 0x80940000u);
            LFS(4, sp + 16);
            { uint32_t ea_ = (R(27) - 17360); FU(1) = ld64(base, ea_); }
            R(3) = R(28);
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            LFS(3, sp + 8);
            FS(2, F(0) - F(1));
            LFS(0, R(28) + 1184);
            FS(1, F(4) + F(3));
            FS(2, F(2) * F(31));
            FS(2, F(0) - F(2));
            BL(0x808B7E08u, hle_fn_2_14A3D0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = ((int32_t)R(30) * (int32_t)R(24));
                { uint32_t ea_ = (R(27) - 17360); FU(3) = ld64(base, ea_); }
                LFS(0, R(28) + 1180);
                R(3) = R(28);
                LFS(2, R(28) + 1184);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 36, R(0));
                { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
                FS(1, F(1) - F(3));
                FS(1, F(0) + F(1));
                BL(0x808B7E3Cu, hle_fn_2_14A3D0);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(26, 1);
                }
            }
        }
    }
    if (CMPS(R(26), 0) != 0) {
        R(4) = ((int32_t)R(30) * (int32_t)R(24));
        R(0) = R(25) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        R(3) = 0x80940000u;
        { uint32_t ea_ = (R(3) - 17360); FU(4) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        R(0) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        FS(1, F(0) - F(4));
        LFS(3, R(28) + 1180);
        { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
        R(3) = R(28);
        LFS(0, R(28) + 1184);
        FS(4, F(2) - F(4));
        FS(2, F(1) * F(31));
        FS(1, F(3) + F(4));
        FS(2, F(0) - F(2));
        BL(0x808B7E98u, hle_fn_2_14A3D0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, 1);
        }
    }
    R(0) = gm_u32(R(28) + FB_PARAM);
    R(0) = rotl32(R(0), 16) & 0xFFu;
    R(3) = ((int32_t)R(0) * 60);
    if (CMPS(R(3), 0) <= 0) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(28) + 976);
    if (CMPS(R(0), R(3)) >= 0) {
        if (CMPS(R(29), 0) != 0) {
            if (CMPS(R(31), 0) != 0) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = WAKF_SID_GUSH;
                ctx->ctr = R(12);
                { ctx->lr = 0x808B7EF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(11) = sp + 80;
}

/* 0x808B7F20: (empty; no StateID or vtable here refers to it) (by use) */
static void wakf_noop_b7f20(GM_CTX) {
    return;
}

/* 0x808B7F30: not read further (by use): calls fn_800B2ED0; fields + 4 */
static void wakf_b7f30(GM_CTX) {
    I2_FN(0x808B7F30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    NV_R(30, R(3));
    NV_R(31, rotl32(R(4), 24) & 0xFu);
    CR0(ctx, R(31));
    gm_set_u32(sp + 16, R(0));
    if (!CR_BIT(ctx, 1)) {
        NV_R(31, 5);
    }
    NV_R(27, rotl32(R(4), 28) & 0xFu);
    CR0(ctx, R(27));
    if (!CR_BIT(ctx, 1)) {
        NV_R(27, 3);
    }
    NV_R(26, R(30));
    NV_R(28, 0);
    for (;;) {
        if (CMPS(R(28), R(31)) >= 0) break;
        GM_LOOP();
        R(3) = R(27);
        BL(0x808B7F8Cu, fn_800B2ED0);
        gm_set_u32(R(26) + 1056, R(3));
        for (int again_32 = 0;; again_32 = 1) {   /* (entered at its test: the first pass skips the head) */
            if (again_32) {
                R(3) = R(27);
                BL(0x808B7F9Cu, fn_800B2ED0);
                gm_set_u32(R(26) + 1056, R(3));
            }
            if (CMPS(R(28), 0) > 0) {
                R(3) = gm_u32(R(26) + 1052);
                R(0) = gm_u32(R(26) + 1056);
                if (CMPS(R(3), R(0)) == 0) { GM_LOOP(); continue; }
            }
            NV_R(26, R(26) + 4);
            NV_R(28, R(28) + 1);
            break;
        }
    }
    R(3) = gm_u32(R(30) + FB_PARAM);
    R(0) = R(27) - 1;
    R(5) = R(30);
    R(6) = 0;
    R(3) = R(3) & 0xFu;
    R(4) = R(3) - 1;
    { uint32_t a_ = R(3); R(3) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
    R(3) = ~(R(4) | R(3));
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (v_ >> 31); }
    NV_R(27, R(0) & R(3));
    ctx->ctr = R(31);
    if (CMPS(R(31), 0) > 0) {
        for (;;) {
            R(0) = gm_u32(R(5) + 1056);
            if (CMPS(R(27), R(0)) == 0) {
                R(6) = R(6) + 1;
            }
            R(5) = R(5) + 4;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    { uint32_t a_ = R(6); R(26) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
    NV_R(28, 0);
    for (int again_35 = 0;; again_35 = 1) {   /* (entered at its test: the first pass skips the head) */
        if (again_35) {
            R(3) = R(31);
            BL(0x808B802Cu, fn_800B2ED0);
            for (;;) {
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(3) = R(30) + R(0);
                R(0) = gm_u32(R(3) + 1056);
                if (CMPS(R(27), R(0)) != 0) break;
                GM_LOOP();
                R(3) = R(31);
                BL(0x808B8038u, fn_800B2ED0);
            }
            gm_set_u32(R(3) + 1056, R(27));
            NV_R(28, R(28) + 1);
        }
        if (CMPS(R(28), R(26)) < 0) {
            if (CMPS(R(28), R(31)) < 0) { GM_LOOP(); continue; }
        }
        cr_cmp_s(ctx, 1, (int32_t)R(31), 0);
        R(3) = WAKF_RO_BC40;
        R(12) = 0;
        LFS(0, R(3) + 4);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(11) = gm_u32(sp + 28);
        if (CR_BIT(ctx, 5)) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 8);
            NV_R(26, R(31) - 8);
            if (CR_BIT(ctx, 1)) {
                R(4) = 0;
                if (!CR_BIT(ctx, 4)) {
                    R(3) = 0x80000000u;
                    R(0) = R(3) - 2;
                    if (CMPS(R(31), R(0)) <= 0) {
                        R(4) = 1;
                    }
                }
                if (CMPS(R(4), 0) != 0) {
                    NV_R(29, R(26) + 7);
                    R(0) = rotl32(R(11), 2) & 0xFFFFFFFCu;
                    R(4) = rotl32(R(11), 3) & 0xFFFFFFF8u;
                    R(3) = 0x80940000u;
                    { uint32_t ea_ = (R(3) - 17360); FU(3) = ld64(base, ea_); }
                    NV_R(29, rotl32(R(29), 29) & 0x1FFFFFFFu);
                    R(5) = R(30);
                    R(6) = rotl32(R(11), 1) & 0xFFFFFFFEu;
                    R(7) = R(0) - R(11);
                    R(8) = R(0) + R(11);
                    R(10) = R(4) - R(11);
                    R(3) = 0;
                    R(9) = ((int32_t)R(11) * 6);
                    ctx->ctr = R(29);
                    if (CMPS(R(26), 0) > 0) {
                        for (;;) {
                            NV_R(26, R(3) ^ 0x80000000u);
                            gm_set_u32(sp + 12, R(26));
                            NV_R(27, R(3) + R(11));
                            NV_R(29, R(3) + R(9));
                            NV_R(27, R(27) ^ 0x80000000u);
                            gm_set_u32(sp + 20, R(27));
                            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
                            NV_R(26, R(3) + R(6));
                            NV_R(27, R(26) ^ 0x80000000u);
                            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                            FS(1, F(1) - F(3));
                            gm_set_u32(sp + 12, R(27));
                            NV_R(26, R(3) + R(7));
                            FS(2, F(0) - F(3));
                            NV_R(27, R(26) ^ 0x80000000u);
                            STFS(R(5) + 996, 1);
                            { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                            NV_R(26, R(3) + R(0));
                            gm_set_u32(sp + 20, R(27));
                            NV_R(26, R(26) ^ 0x80000000u);
                            FS(1, F(0) - F(3));
                            NV_R(27, R(3) + R(8));
                            STFS(R(5) + 1000, 2);
                            NV_R(27, R(27) ^ 0x80000000u);
                            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                            NV_R(28, R(3) + R(10));
                            gm_set_u32(sp + 12, R(26));
                            FS(2, F(0) - F(3));
                            NV_R(29, R(29) ^ 0x80000000u);
                            NV_R(28, R(28) ^ 0x80000000u);
                            { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                            R(3) = R(3) + R(4);
                            STFS(R(5) + 1004, 1);
                            FS(1, F(0) - F(3));
                            R(12) = R(12) + 8;
                            gm_set_u32(sp + 20, R(27));
                            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                            STFS(R(5) + 1008, 2);
                            FS(2, F(0) - F(3));
                            gm_set_u32(sp + 12, R(29));
                            STFS(R(5) + 1012, 1);
                            { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                            gm_set_u32(sp + 20, R(28));
                            FS(1, F(0) - F(3));
                            STFS(R(5) + 1016, 2);
                            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                            STFS(R(5) + 1020, 1);
                            FS(0, F(0) - F(3));
                            STFS(R(5) + 1024, 0);
                            R(5) = R(5) + 32;
                            ctx->ctr--;
                            if (!(ctx->ctr != 0)) break;
                            GM_LOOP();
                        }
                    }
                }
            }
            R(5) = ((int32_t)R(12) * (int32_t)R(11));
            R(3) = 0x80940000u;
            R(4) = rotl32(R(12), 2) & 0xFFFFFFFCu;
            { uint32_t ea_ = (R(3) - 17360); FU(1) = ld64(base, ea_); }
            R(0) = R(31) - R(12);
            R(3) = R(30) + R(4);
            ctx->ctr = R(0);
            if (CMPS(R(12), R(31)) < 0) {
                for (;;) {
                    R(0) = R(5) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(0));
                    R(5) = R(5) + R(11);
                    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                    FS(0, F(0) - F(1));
                    STFS(R(3) + 996, 0);
                    R(3) = R(3) + 4;
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
        R(3) = 0x80940000u;
        NV_R(28, R(11) ^ 0x80000000u);
        { uint32_t ea_ = (R(3) - 17360); FU(31) = ld64(base, ea_); }
        NV_R(29, R(31) - 1);
        NV_R(26, 0);
        for (int again_34 = 0;; again_34 = 1) {   /* (entered at its test: the first pass skips the head) */
            if (again_34) {
                R(3) = R(31) - 1;
                BL(0x808B8228u, fn_800B2ED0);
                R(3) = R(3) + 1;
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(31));
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(3) = R(31) - R(3);
                R(4) = R(30) + R(0);
                int skip_33 = 0;
                if (CR_BIT(ctx, 0)) {
                    R(0) = rotl32(R(3), 29) & 0x1FFFFFFFu;
                    CR0(ctx, R(0));
                    ctx->ctr = R(0);
                    if (!CR_BIT(ctx, 2)) {
                        for (;;) {
                            gm_set_u32(sp + 20, R(28));
                            LFS(0, R(4) + 996);
                            { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
                            FS(1, F(2) - F(31));
                            gm_set_u32(sp + 20, R(28));
                            { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
                            FS(0, F(0) + F(1));
                            FS(1, F(2) - F(31));
                            gm_set_u32(sp + 20, R(28));
                            STFS(R(4) + 996, 0);
                            { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
                            LFS(0, R(4) + 1000);
                            gm_set_u32(sp + 20, R(28));
                            FS(0, F(0) + F(1));
                            FS(1, F(2) - F(31));
                            { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
                            STFS(R(4) + 1000, 0);
                            LFS(0, R(4) + 1004);
                            gm_set_u32(sp + 20, R(28));
                            FS(0, F(0) + F(1));
                            FS(1, F(2) - F(31));
                            { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
                            STFS(R(4) + 1004, 0);
                            LFS(0, R(4) + 1008);
                            gm_set_u32(sp + 20, R(28));
                            FS(0, F(0) + F(1));
                            FS(1, F(2) - F(31));
                            { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
                            STFS(R(4) + 1008, 0);
                            LFS(0, R(4) + 1012);
                            gm_set_u32(sp + 20, R(28));
                            FS(0, F(0) + F(1));
                            FS(1, F(2) - F(31));
                            { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
                            STFS(R(4) + 1012, 0);
                            LFS(0, R(4) + 1016);
                            gm_set_u32(sp + 20, R(28));
                            FS(0, F(0) + F(1));
                            FS(1, F(2) - F(31));
                            { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
                            STFS(R(4) + 1016, 0);
                            LFS(0, R(4) + 1020);
                            FS(0, F(0) + F(1));
                            FS(1, F(2) - F(31));
                            STFS(R(4) + 1020, 0);
                            LFS(0, R(4) + 1024);
                            FS(0, F(0) + F(1));
                            STFS(R(4) + 1024, 0);
                            R(4) = R(4) + 32;
                            ctx->ctr--;
                            if (!(ctx->ctr != 0)) break;
                            GM_LOOP();
                        }
                        R(3) = R(3) & 0x7u;
                        CR0(ctx, R(3));
                        if (CR_BIT(ctx, 2)) {
                            skip_33 = 1;
                        }
                    }
                    if (!skip_33) {
                        ctx->ctr = R(3);
                        for (;;) {
                            gm_set_u32(sp + 20, R(28));
                            LFS(0, R(4) + 996);
                            { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
                            FS(1, F(2) - F(31));
                            FS(0, F(0) + F(1));
                            STFS(R(4) + 996, 0);
                            R(4) = R(4) + 4;
                            ctx->ctr--;
                            if (!(ctx->ctr != 0)) break;
                            GM_LOOP();
                        }
                    }
                }
                NV_R(26, R(26) + 1);
            }
            if (CMPS(R(26), 0) < 0) {
                if (CMPS(R(26), R(29)) < 0) { GM_LOOP(); continue; }
            }
            R(3) = 0;
            R(0) = 30;
            gm_set_u32(R(30) + 1176, R(3));
            gm_set_u32(R(30) + 976, R(0));
            { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
            { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
            R(11) = sp + 64;
            return;
        }
        break;
    }
}

/* 0x808B8390: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, fn_2_BAD90_80828540; fields + 4, + 916, + 976, + 1176, + 1180, + 1184 */
static void wakf_b8390(GM_CTX) {
    I2_FN(0x808B8390u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(9) = gm_u32(R(3) + FB_PARAM);
    NV_R(31, rotl32(R(9), 24) & 0xFu);
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 1)) {
        NV_R(31, 5);
    }
    R(0) = gm_u32(R(3) + 976);
    if (CMPS(R(0), 30) < 0) {
        return;
    }
    R(6) = gm_u32(R(3) + 1176);
    R(0) = 0x43300000u;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(7) = R(3) + R(6);
    R(9) = R(9) & 0xFu;
    R(6) = gm_u32(R(7) + 1056);
    R(8) = WAKF_RO_BC40;
    gm_set_u32(sp + 40, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(9), 1);
    R(0) = R(6) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) - 17360); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 44, R(0));
    LFS(0, R(4) - 17352);
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    LFS(3, R(8) + 24);
    FS(1, F(1) - F(2));
    FS(0, F(0) + F(1));
    FS(3, F(3) * F(0));
    int skip_36 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 1184);
        R(4) = 0x80940000u;
        LFS(2, R(3) + 1180);
        LFS(1, R(7) + 996);
        FS(3, F(0) - F(3));
        LFS(0, F_1500);
        FS(1, F(2) + F(1));
        STFS(sp + 28, 3);
        STFS(sp + 24, 1);
        STFS(sp + 32, 0);
        skip_36 = 1;
    }
    if (!skip_36) {
        if (CMPS(R(9), 0) == 0) {
            LFS(0, R(3) + 1184);
            R(4) = 0x80940000u;
            LFS(2, R(3) + 1180);
            LFS(1, R(7) + 996);
            FS(3, F(0) - F(3));
            LFS(0, F_1500);
            FS(1, F(2) - F(1));
            STFS(sp + 28, 3);
            STFS(sp + 24, 1);
            STFS(sp + 32, 0);
            skip_36 = 1;
        }
        if (!skip_36) {
            if (CMPS(R(9), 2) == 0) {
                LFS(0, R(3) + 1180);
                R(4) = 0x80940000u;
                LFS(2, R(3) + 1184);
                LFS(1, R(7) + 996);
                FS(3, F(0) + F(3));
                LFS(0, F_1500);
                FS(1, F(2) - F(1));
                STFS(sp + 24, 3);
                STFS(sp + 28, 1);
                STFS(sp + 32, 0);
                skip_36 = 1;
            }
            if (!skip_36) {
                if (CMPS(R(9), 3) == 0) {
                    LFS(0, R(3) + 1180);
                    R(4) = 0x80940000u;
                    LFS(2, R(3) + 1184);
                    LFS(1, R(7) + 996);
                    FS(3, F(0) + F(3));
                    LFS(0, F_1500);
                    FS(1, F(2) + F(1));
                    STFS(sp + 24, 3);
                    STFS(sp + 28, 1);
                    STFS(sp + 32, 0);
                }
            }
        }
    }
    R(4) = 0x80430000u;
    LFS(1, sp + 24);
    R(4) = gm_u32(R(4) - 25088);
    LFS(0, R(4) + 56);
    LFS(2, R(4) + 60);
    LFS(3, R(4) + 68);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(4) + 64);
    STFS(sp + 16, 0);
    STFS(sp + 20, 2);
    STFS(sp + 8, 4);
    STFS(sp + 12, 3);
    if (CR_BIT(ctx, 1)) {
        FS(0, F(0) + F(4));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(1, sp + 28);
            cr_fcmp(ctx, 0, F(1), F(2));
            if (CR_BIT(ctx, 0)) {
                FS(0, F(2) - F(3));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                    R(4) = WAKF_SID_WAIT;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808B8550u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
        }
    }
    R(5) = sp + 24;
    R(3) = 261;
    R(4) = 48;
    R(6) = 0;
    R(7) = 0;
    BL(0x808B856Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(0) = gm_u32(R(30) + 1176);
    R(5) = gm_u32(R(3) + 0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(30) + R(0);
    gm_set_u32(R(4) + 1116, R(5));
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_37 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = -32768;
        BL(0x808B8598u, hle_fn_2_BAD90);
        skip_37 = 1;
    }
    if (!skip_37) {
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0;
            BL(0x808B85ACu, hle_fn_2_BAD90);
            skip_37 = 1;
        }
        if (!skip_37) {
            if (CMPS(R(0), 2) == 0) {
                R(4) = 16384;
                BL(0x808B85C0u, hle_fn_2_BAD90);
                skip_37 = 1;
            }
            if (!skip_37) {
                if (CMPS(R(0), 3) == 0) {
                    R(4) = -16384;
                    BL(0x808B85D4u, hle_fn_2_BAD90);
                }
            }
        }
    }
    R(3) = gm_u32(R(30) + 1176);
    R(0) = 0;
    gm_set_u32(R(30) + 976, R(0));
    R(0) = R(3) + 1;
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(31));
    gm_set_u32(R(30) + 1176, R(0));
    if (!CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WAKF_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808B860Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808B8630: (empty; no StateID or vtable here refers to it) (by use) */
static void wakf_noop_b8630(GM_CTX) {
    return;
}

/* 0x808B8640: daWakiKoopaFire_c::dtor (vtable 0x8097EB58 + 0x48) */
static void wakf_dtor(GM_CTX) {
    I2_FN(0x808B8640u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808B866Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B867Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B86A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wakf_sinit(GM_CTX) {
    I2_FN(0x808B86A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, WAKF_PROFILE);
    R(5) = R(29) + 264;
    R(11) = gm_u32(R(29) + 264);
    R(4) = R(29) + 276;
    R(3) = R(29) + 288;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, WAKF_BSS_F728);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 336);
    R(8) = gm_u32(R(29) + 276);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 288);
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
    BL(0x808B8720u, hle_fn_2_14A260);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x808B8730u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, WAKF_DATA_ECD8);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x808C0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 30496;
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
    BL(0x808B879Cu, __register_global_object_8076D820);
    R(5) = R(29) + 300;
    R(4) = R(29) + 312;
    R(3) = R(29) + 324;
    R(11) = gm_u32(R(29) + 300);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 368);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 312);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 324);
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
    BL(0x808B87F8u, hle_fn_2_14A270);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x808B8808u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 30496;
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
    BL(0x808B8868u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x808B8C20: the profile's build (WAKI_PARABOM): new daWakiParabom_c, its constructor inlined (the vtable 0x8097ED50) */
static void wp_build(GM_CTX) {
    I2_FN(0x808B8C20u);
    R(3) = 1016;
    BL(0x808B8C38u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B8C48u, __ct__13dActorState_cFv_80066FC0);
        R(3) = WP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808B8C70: daWakiParabom_c::create (vtable 0x8097ED50 + 0x8) */
static void wp_create(GM_CTX) {
    I2_FN(0x808B8C70u);
    R(4) = WP_SID_READY;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(5) = R(0) & 0xFu;
    R(0) = rotl32(R(0), 28) & 0x3u;
    gm_set_u32(R(3) + 976, R(5));
    gm_set_u32(R(3) + 992, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B8CA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808B8CC0: daWakiParabom_c::execute (vtable 0x8097ED50 + 0x20) */
static void wp_execute(GM_CTX) {
    I2_FN(0x808B8CC0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x808B8CDCu, hle_fn_2_14B650);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_38 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B8CF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = WP_SID_READY;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B8D10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            skip_38 = 1;
        }
        if (!skip_38) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = WP_SID_WAKI;
            ctx->ctr = R(12);
            { ctx->lr = 0x808B8D3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_38 = 1;
        }
    }
    if (!skip_38) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B8D54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        NV_R(31, 0x809A0000u);
        R(4) = R(31) - 2120;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B8D6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) - 2120;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808B8D94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808B8DA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B8DD0: daWakiParabom_c::draw (vtable 0x8097ED50 + 0x2C) */
static void wp_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808B8DE0: daWakiParabom_c::deleteReady (vtable 0x8097ED50 + 0x38) */
static void wp_deleteReady(GM_CTX) {
    return;
}

/* 0x808B8DF0: daWakiParabom_c::doDelete (vtable 0x8097ED50 + 0x14) */
static void wp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808B8E00: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect, getPlayer__9daPyMng_cFi; fields + 976 */
static void wp_b8e00(GM_CTX) {
    I2_FN(0x808B8E00u);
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
    R(0) = gm_u32(R(6) + 976);
    R(5) = sp + 40;
    R(4) = R(0) & 0xFFu;
    BL(0x808B8E54u, hle_getRectByID__9dCourse_cFUcP5mRect);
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
        BL(0x808B8E88u, hle_getPlayer__9daPyMng_cFi);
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

/* 0x808B8F10: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc */
static void wp_b8f10(GM_CTX) {
    I2_FN(0x808B8F10u);
    gptr sp = gm_frame_sp;
    LFS(0, R(4) + 8);
    R(3) = 134;
    R(5) = sp + 8;
    LFS(1, R(4) + 4);
    R(6) = 0;
    LFS(2, R(4) + 0);
    R(4) = 0;
    STFS(sp + 8, 2);
    R(7) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x808B8F4Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x808B8F60: not read further (by use): calls rndInt__8dGameComFUl, wp_b90a0 */
static void wp_b8f60(GM_CTX) {
    I2_FN(0x808B8F60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25088);
    NV_R(30, WP_RO_BC78);
    LFS(0, R(30) + 16);
    NV_R(27, R(3));
    LFS(4, R(4) + 64);
    NV_R(28, 0);
    LFS(3, R(4) + 56);
    NV_R(31, 0x43300000u);
    FS(2, F(0) * F(4));
    LFS(1, R(30) + 20);
    FS(4, F(3) + F(4));
    LFS(29, R(30) + 0);
    LFS(0, R(30) + 24);
    FS(28, F(3) + F(2));
    FS(1, F(4) - F(1));
    { uint32_t ea_ = (R(30) + 32); FU(31) = ld64(base, ea_); }
    FS(30, F(0) * F(29));
    FS(27, F(1) - F(28));
    FS(0, F(27) / F(29));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 20);
    NV_R(29, R(3) + 1);
    for (;;) {
        R(3) = R(29);
        BL(0x808B9008u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        R(3) = R(27);
        R(4) = sp + 8;
        gm_set_u32(sp + 16, R(31));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(31));
        FS(0, F(29) * F(0));
        FS(0, F(28) + F(0));
        FS(0, F(30) + F(0));
        STFS(sp + 8, 0);
        BL(0x808B9038u, hle_fn_2_14B8F0);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, sp + 8);
        } else {
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 50) < 0) { GM_LOOP(); continue; }
            LFS(0, R(30) + 24);
            FS(0, F(0) * F(27));
            FS(1, F(28) + F(0));
        }
        R(11) = sp + 48;
        return;
    }
}

/* 0x808B90A0: not read further (by use): no calls; fields + 980, + 996 */
static void wp_b90a0(GM_CTX) {
    R(0) = gm_u32(R(3) + 980);
    R(5) = WP_RO_BC78;
    LFS(1, R(4) + 0);
    LFS(2, R(5) + 24);
    { uint32_t a_ = R(0); R(0) = 0x3u - a_; ctx->xer_ca = 0x3u >= a_; }
    LFS(0, R(5) + 0);
    FS(2, F(2) * F(0));
    LFS(0, R(5) + 40);
    FS(3, F(1) - F(2));
    FS(1, F(1) + F(2));
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            LFS(2, R(3) + 996);
            if (wm_fge(GM_PASS, 2, 0)) {
                if (wm_fge(GM_PASS, 2, 3)) {
                    if (wm_fle(GM_PASS, 2, 1)) {
                        R(3) = 0;
                        return;
                    }
                }
            }
            R(3) = R(3) + 4;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(3) = 1;
}

/* 0x808B9120: daWakiParabom_c::initializeState_Ready (its StateID's, sinit) */
static void wp_initializeState_Ready(GM_CTX) {
    return;
}

/* 0x808B9130: daWakiParabom_c::finalizeState_Ready (its StateID's, sinit) */
static void wp_finalizeState_Ready(GM_CTX) {
    return;
}

/* 0x808B9140: daWakiParabom_c::executeState_Ready (its StateID's, sinit) */
static void wp_executeState_Ready(GM_CTX) {
    return;
}

/* 0x808B9150: daWakiParabom_c::initializeState_Waki (its StateID's, sinit) */
static void wp_initializeState_Waki(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = 3;
    LFS(0, F_M1);
    R(0) = 0;
    gm_set_u32(R(3) + 980, R(5));
    gm_set_u32(R(3) + 984, R(0));
    STFS(R(3) + 996, 0);
    STFS(R(3) + 1000, 0);
    STFS(R(3) + 1004, 0);
}

/* 0x808B9180: daWakiParabom_c::finalizeState_Waki (its StateID's, sinit) */
static void wp_finalizeState_Waki(GM_CTX) {
    return;
}

/* 0x808B9190: daWakiParabom_c::executeState_Waki (its StateID's, sinit) */
static void wp_executeState_Waki(GM_CTX) {
    I2_FN(0x808B9190u);
    gptr sp = gm_frame_sp;
    R(7) = 60;
    R(6) = 90;
    R(5) = 120;
    R(0) = 150;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 984);
    gm_set_u32(sp + 24, R(7));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 984, R(0));
        return;
    }
    BL(0x808B91E8u, hle_fn_2_14B7B0);
    LFS(2, R(31) + AC_POS_Y);
    R(3) = 0x80940000u;
    LFS(0, F_1500_BCA8);
    FU(31) = FU(1);
    STFS(sp + 8, 1);
    R(3) = R(31);
    R(4) = sp + 8;
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x808B9210u, hle_fn_2_14B760);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 980);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 980, R(0));
        { uint32_t a_ = R(3); R(0) = 0x3u - a_; ctx->xer_ca = 0x3u >= a_; }
        if (CR_BIT(ctx, 1)) {
            R(3) = gm_u32(R(31) + 992);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = sp + 24;
            R(5) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(3) = R(31) + R(0);
            R(0) = gm_u32(R(4) + R(5));
            gm_set_u32(R(31) + 984, R(0));
            STFS(R(3) + 996, 31);
        } else {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = WP_SID_WAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x808B926Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808B9290: daWakiParabom_c::initializeState_Wait (its StateID's, sinit) */
static void wp_initializeState_Wait(GM_CTX) {
    R(0) = 360;
    gm_set_u32(R(3) + 988, R(0));
}

/* 0x808B92A0: daWakiParabom_c::finalizeState_Wait (its StateID's, sinit) */
static void wp_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808B92B0: daWakiParabom_c::executeState_Wait (its StateID's, sinit) */
static void wp_executeState_Wait(GM_CTX) {
    R(4) = gm_u32(R(3) + 988);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 988, R(0));
    if ((CR_BIT(ctx, 1))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = WP_SID_WAKI;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808B92D8: (empty; no StateID or vtable here refers to it) (by use) */
static void wp_noop_b92d8(GM_CTX) {
    return;
}

/* 0x808B92E0: daWakiParabom_c::dtor (vtable 0x8097ED50 + 0x48) */
static void wp_dtor(GM_CTX) {
    I2_FN(0x808B92E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808B930Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808B931Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808B9340: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wp_sinit(GM_CTX) {
    I2_FN(0x808B9340u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, WP_PROFILE);
    R(3) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 240));
    R(6) = R(29) + 252;
    R(5) = R(29) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, WP_BSS_F7A8);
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
    BL(0x808B93C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, WP_DATA_EEFC);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x808C0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 27200;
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
    BL(0x808B942Cu, __register_global_object_8076D820);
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
    BL(0x808B948Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 27200;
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
    BL(0x808B94E8u, __register_global_object_8076D820);
    R(3) = R(29) + 312;
    R(6) = R(29) + 324;
    R(5) = R(29) + 336;
    NV_R(27, gm_u32(R(29) + 312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 412;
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
    BL(0x808B9548u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 27200;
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
    BL(0x808B95A4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x808B9740: the profile's build (AC_WAKI_PUKUPUKU): new daWakiPukuPuku_c, its constructor inlined (the vtable 0x8097EF40) */
static void wap_build(GM_CTX) {
    I2_FN(0x808B9740u);
    R(3) = 1080;
    BL(0x808B9758u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808B9768u, __ct__13dActorState_cFv_80066FC0);
        R(3) = WAP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808B9790: daWakiPukuPuku_c::create (vtable 0x8097EF40 + 0x8) */
static void wap_create(GM_CTX) {
    I2_FN(0x808B9790u);
    R(4) = 255;
    R(0) = 0;
    R(5) = WAP_RO_BCB0;
    R(9) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(R(3) + 1048, R(4));
    R(6) = rotl32(R(9), 24) & 0xFu;
    CR0(ctx, R(6));
    R(7) = rotl32(R(9), 28) & 0xFu;
    R(7) = gm_u8(R(5) + R(7));
    R(8) = R(9) & 0xFu;
    R(5) = rotl32(R(9), 20) & 0xFFu;
    gm_set_u8(R(3) + 1072, (uint8_t)R(8));
    gm_set_u8(R(3) + 1073, (uint8_t)R(7));
    gm_set_u8(R(3) + 1074, (uint8_t)R(6));
    gm_set_u8(R(3) + 1075, (uint8_t)R(5));
    gm_set_u32(R(3) + 976, R(0));
    gm_set_u32(R(3) + 980, R(0));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = WAP_SID_NORMALWAKI;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B97FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = WAP_SID_SEARCHWAKI;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808B9818u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x808B9830: daWakiPukuPuku_c::execute (vtable 0x8097EF40 + 0x20) */
static void wap_execute(GM_CTX) {
    I2_FN(0x808B9830u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808B9858u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808B9860u, hle_fn_2_14C0D0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808B9880: not read further (by use): calls getPlayer__9daPyMng_cFi, Delete__13dStageActor_cFUc; fields + 841 */
static void wap_b9880(GM_CTX) {
    I2_FN(0x808B9880u);
    NV_R(30, 0);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, gm_u8(R(3) + 841));
    for (;;) {
        R(3) = R(29);
        BL(0x808B98B4u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(3) + 841);
            if (CMPU(R(31), R(0)) == 0) {
                NV_R(30, 1);
            }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 0) == 0) {
        R(3) = R(28);
        R(4) = 1;
        BL(0x808B98ECu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x808B9910: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect; fields + 1075 */
static void wap_b9910(GM_CTX) {
    I2_FN(0x808B9910u);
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
    R(4) = gm_u8(R(7) + 1075);
    R(5) = sp + 8;
    BL(0x808B9964u, hle_getRectByID__9dCourse_cFUcP5mRect);
    LFS(4, sp + 8);
    LFS(0, R(31) + 172);
    LFS(3, sp + 16);
    LFS(2, sp + 12);
    cr_fcmp(ctx, 0, F(4), F(0));
    LFS(1, sp + 20);
    FS(3, F(4) + F(3));
    FS(1, F(2) - F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        if (wm_fle(GM_PASS, 0, 3)) {
            LFS(0, R(31) + 176);
            if (wm_fge(GM_PASS, 2, 0)) {
                if (wm_fge(GM_PASS, 0, 1)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x808B99E0: not read further (by use): calls search__7fBase_cFUi */
static void wap_b99e0(GM_CTX) {
    I2_FN(0x808B99E0u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, R(29));
    for (;;) {
        R(3) = gm_u32(R(31) + 976);
        if (CMPS(R(3), 0) != 0) {
            BL(0x808B9A14u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) == 0) {
                R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
                R(4) = 0;
                R(3) = R(29) + R(0);
                gm_set_u32(R(3) + 976, R(4));
            } else {
                NV_R(30, R(30) + 1);
                NV_R(31, R(31) + 4);
                if (CMPS(R(30), 2) < 0) { GM_LOOP(); continue; }
            }
        }
        R(3) = R(30);
        return;
    }
}

/* 0x808B9A60: not read further (by use): calls rndInt__8dGameComFUl, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 1048, + 1072, + 1073 */
static void wap_b9a60(GM_CTX) {
    I2_FN(0x808B9A60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(31, R(3));
    NV_R(29, WAP_RO_BCB0);
    NV_R(27, R(4));
    LFS(2, R(29) + 4);
    NV_R(28, R(5));
    LFS(1, R(29) + 8);
    R(0) = 0;
    STFS(sp + 8, 2);
    LFS(0, R(29) + 12);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    LFS(1, R(4) + 268);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(0) = 1;
    }
    R(3) = 0x80430000u;
    LFS(0, R(29) + 16);
    R(3) = gm_u32(R(3) - 25088);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(1, R(3) + 64);
    LFS(2, R(3) + 56);
    FS(1, F(2) + F(1));
    FS(0, F(0) + F(1));
    STFS(sp + 8, 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, 0);
    } else {
        R(3) = 2;
        BL(0x808B9AF0u, rndInt__8dGameComFUl_800B2EE0);
        NV_R(30, R(3));
    }
    R(0) = gm_u8(R(31) + 1072);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 8;
        BL(0x808B9B08u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = gm_u32(R(31) + 1048);
        if (CMPS(R(0), R(3)) == 0) {
            R(3) = R(3) + 2;
            R(3) = R(3) & 0x7u;
        }
        R(4) = R(3) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 28, R(4));
        R(4) = 0x80430000u;
        { uint32_t ea_ = (R(29) + 32); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 24, R(0));
        LFS(1, R(29) + 20);
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        gm_set_u32(R(31) + 1048, R(3));
        FS(2, F(0) - F(2));
        LFS(0, R(29) + 24);
        R(3) = gm_u32(R(4) - 25088);
        FS(2, F(1) * F(2));
        LFS(1, R(3) + 60);
        FS(1, F(1) - F(2));
        FS(0, F(1) - F(0));
        STFS(sp + 12, 0);
    } else {
        LFS(1, R(29) + 16);
        LFS(0, R(27) + 176);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    }
    R(0) = rotl32(R(30), 12) & 0xFFFFF000u;
    R(3) = gm_u8(R(31) + 1073);
    R(0) = R(0) | 0x80000000u;
    R(5) = sp + 8;
    R(4) = R(3) | R(0);
    R(3) = 159;
    R(6) = 0;
    R(7) = 0;
    BL(0x808B9B98u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(3) + 0);
        R(3) = R(31) + R(0);
        gm_set_u32(R(3) + 976, R(4));
    }
    R(11) = sp + 64;
}

/* 0x808B9BD0: not read further (by use): calls rndInt__8dGameComFUl, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 1056, + 1058, + 1060, + 1062, + 1064, + 1068, + 1073 */
static void wap_b9bd0(GM_CTX) {
    I2_FN(0x808B9BD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(26, R(3));
    NV_R(31, WAP_RO_BCB0);
    NV_R(28, R(4));
    LFS(1, R(31) + 4);
    R(3) = 4;
    LFS(0, R(31) + 8);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x808B9C10u, rndInt__8dGameComFUl_800B2EE0);
    NV_R(30, R(3) & 0xFFu);
    R(0) = 1;
    R(4) = ld16(base, (R(26) + 1062));
    { uint32_t s_ = R(30) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(4) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, R(30) - 1);
        R(0) = (int8_t)R(30);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            NV_R(30, 3);
        }
        R(0) = R(30) & 0xFFu;
        R(3) = 1;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(30, R(30) - 1);
            R(0) = (int8_t)R(30);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(30, 3);
            }
            R(0) = R(30) & 0xFFu;
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
            R(0) = R(4) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                NV_R(30, R(30) - 1);
                R(0) = (int8_t)R(30);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 0)) {
                    NV_R(30, 3);
                }
                R(0) = R(30) & 0xFFu;
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
                R(0) = R(4) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(30, R(30) - 1);
                    R(0) = (int8_t)R(30);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 0)) {
                        NV_R(30, 3);
                    }
                    R(0) = R(30) & 0xFFu;
                    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
                    R(0) = R(4) & R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(30, R(30) - 1);
                        R(0) = (int8_t)R(30);
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 0)) {
                            NV_R(30, 3);
                        }
                    }
                }
            }
        }
    }
    R(3) = 0x80430000u;
    LFS(0, R(31) + 40);
    R(3) = gm_u32(R(3) - 25088);
    LFS(1, R(3) + 68);
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    NV_R(27, gm_u32(sp + 28));
    R(3) = R(27);
    BL(0x808B9CE4u, rndInt__8dGameComFUl_800B2EE0);
    NV_R(29, R(3) & 0xFFu);
    R(0) = 1;
    R(5) = ld16(base, (R(26) + 1064));
    { uint32_t s_ = R(29) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(5) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, R(29) - 1);
        R(0) = (int8_t)R(29);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = R(27) - 1;
            NV_R(29, R(0) & 0xFFu);
        }
        { uint32_t a_ = R(27); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        R(4) = 1;
        ctx->ctr = R(0);
        if (CR_BIT(ctx, 1)) {
            for (;;) {
                R(3) = R(29) & 0xFFu;
                { uint32_t s_ = R(3) & 63; R(3) = s_ > 31 ? 0 : R(4) << s_; }
                R(3) = R(5) & R(3);
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(29, R(29) - 1);
                    R(3) = (int8_t)R(29);
                    CR0(ctx, R(3));
                    if (CR_BIT(ctx, 0)) {
                        NV_R(29, R(0) & 0xFFu);
                    }
                    ctx->ctr--;
                    if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
                }
                break;
            }
        }
    }
    R(0) = gm_u8(R(26) + 1073);
    R(4) = 0;
    NV_R(27, 0);
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    int skip_39 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_39 = 1;
    }
    int skip_40 = 0;
    if (!skip_39) {
        R(0) = gm_u8(R(28) + 840);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30) & 0xFFu;
            R(0) = 0x43300000u;
            gm_set_u32(sp + 28, R(3));
            R(3) = 0x80430000u;
            { uint32_t ea_ = (R(31) + 48); FU(1) = ld64(base, ea_); }
            NV_R(28, 0);
            gm_set_u32(sp + 24, R(0));
            R(3) = gm_u32(R(3) - 25088);
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            LFS(3, R(3) + 56);
            FS(0, F(0) - F(1));
            LFS(2, R(31) + 20);
            FS(1, F(3) - F(2));
            FS(0, F(2) * F(0));
            FS(0, F(1) - F(0));
            STFS(sp + 8, 0);
            skip_40 = 1;
        }
        if (!skip_40) {
            R(4) = 1;
            skip_40 = 1;
        }
    }
    if (!skip_40) {
        LFS(1, R(28) + 268);
        LFS(0, R(31) + 12);
        if (wm_fle(GM_PASS, 1, 0)) {
            NV_R(27, 1);
        }
        R(4) = 1;
    }
    if (CMPS(R(4), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = R(30) & 0xFFu;
        R(4) = gm_u32(R(4) - 25088);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 28, R(3));
        NV_R(28, 1);
        LFS(0, R(4) + 64);
        gm_set_u32(sp + 24, R(0));
        LFS(1, R(4) + 56);
        { uint32_t ea_ = (R(31) + 48); FU(3) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
        FS(1, F(1) + F(0));
        LFS(0, R(31) + 16);
        FS(3, F(2) - F(3));
        LFS(2, R(31) + 20);
        FS(0, F(0) + F(1));
        FS(1, F(2) * F(3));
        FS(0, F(1) + F(0));
        STFS(sp + 8, 0);
    }
    R(3) = 9;
    BL(0x808B9E28u, rndInt__8dGameComFUl_800B2EE0);
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    NV_R(27, R(3) & 0xFFu);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(0) = ld16(base, (R(26) + 1056));
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_41 = 0;
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            skip_41 = 1;
        }
        if (!skip_41) {
            if (CMPU(R(0), 0x2u) == 0) {
                R(3) = 2;
                BL(0x808B9E60u, rndInt__8dGameComFUl_800B2EE0);
                skip_41 = 1;
            }
            if (!skip_41) {
                R(3) = 1;
            }
        }
        R(0) = 1;
        R(5) = ld16(base, (R(26) + 1058));
        { uint32_t s_ = R(27) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
        R(0) = R(5) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(27, R(27) - 2);
            R(0) = (int8_t)R(27);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(27, 8);
            }
            R(0) = 3;
            R(6) = 0;
            R(4) = 1;
            ctx->ctr = R(0);
            for (;;) {
                R(0) = R(27) & 0xFFu;
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
                R(0) = R(5) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(27, R(27) - 1);
                    R(0) = (int8_t)R(27);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 0)) {
                        NV_R(27, 8);
                    }
                    R(0) = R(27) & 0xFFu;
                    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
                    R(0) = R(5) & R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(27, R(27) - 1);
                        R(0) = (int8_t)R(27);
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 0)) {
                            NV_R(27, 8);
                        }
                        R(0) = R(27) & 0xFFu;
                        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
                        R(0) = R(5) & R(0);
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            NV_R(27, R(27) - 1);
                            R(0) = (int8_t)R(27);
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 0)) {
                                NV_R(27, 8);
                            }
                            R(6) = R(6) + 2;
                            ctx->ctr--;
                            if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
                        }
                    }
                }
                break;
            }
        }
    }
    R(5) = R(29) & 0xFFu;
    R(7) = 1;
    R(6) = R(30) & 0xFFu;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 28, R(5));
    { uint32_t s_ = R(5) & 63; R(5) = s_ > 31 ? 0 : R(7) << s_; }
    R(4) = R(27) & 0xFFu;
    { uint32_t s_ = R(6) & 63; R(6) = s_ > 31 ? 0 : R(7) << s_; }
    gm_set_u32(sp + 24, R(0));
    { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(7) << s_; }
    R(4) = R(6) & 0xFFFFu;
    R(7) = ld16(base, (R(26) + 1062));
    R(6) = ld16(base, (R(26) + 1064));
    R(5) = R(5) & 0xFFFFu;
    R(7) = R(7) | R(4);
    st16(base, (R(26) + 1062), R(7));
    R(5) = R(6) | R(5);
    R(4) = ld16(base, (R(26) + 1058));
    R(0) = R(0) & 0xFFFFu;
    st16(base, (R(26) + 1064), R(5));
    R(0) = R(4) | R(0);
    { uint32_t ea_ = (R(31) + 48); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(8) = 0x80430000u;
    st16(base, (R(26) + 1058), R(0));
    R(4) = rotl32(R(3), 12) & 0xFFFFF000u;
    FS(2, F(0) - F(1));
    LFS(1, R(31) + 20);
    R(8) = gm_u32(R(8) - 25088);
    R(5) = sp + 8;
    LFS(0, R(31) + 24);
    R(3) = 159;
    FS(1, F(1) * F(2));
    LFS(2, R(8) + 60);
    R(6) = 0;
    R(7) = 0;
    FS(1, F(2) - F(1));
    FS(0, F(1) - F(0));
    STFS(sp + 12, 0);
    R(0) = gm_u8(R(26) + 1073);
    R(0) = (rotl32(R(28), 31) & 0x80000000u) | (R(0) & ~0x80000000u);
    R(4) = R(4) | R(0);
    BL(0x808B9FB4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(3) = ld16(base, (R(26) + 1056));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(26) + 1056), R(0));
    }
    R(0) = ld16(base, (R(26) + 1056));
    if (CMPS(R(0), 0) == 0) {
        R(4) = ld16(base, (R(26) + 1060));
        R(3) = ld16(base, (R(26) + 1068));
        R(0) = R(4) + 1;
        R(4) = R(0) & 0x1u;
        CR0(ctx, R(4));
        R(0) = R(3) + 1;
        st16(base, (R(26) + 1068), R(0));
        st16(base, (R(26) + 1060), R(4));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            st16(base, (R(26) + 1058), R(0));
        }
    }
    R(11) = sp + 64;
}

/* 0x808BA020: not read further (by use): calls wap_b9910 */
static void wap_ba020(GM_CTX) {
    I2_FN(0x808BA020u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BA054u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u8(R(3) + 0));
    R(3) = R(29);
    R(4) = R(30);
    NV_R(31, (int8_t)R(31));
    BL(0x808BA068u, hle_fn_2_14C160);
    if (CMPS(R(3), 0) != 0) {
        R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        LFS(1, R(30) + 172);
        R(3) = R(29) + R(0);
        LFS(2, R(3) + 1016);
        LFS(0, R(3) + 1032);
        FS(1, F(2) - F(1));
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        FS(0, F(0) + F(1));
        STFS(R(3) + 1032, 0);
    }
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    LFS(0, R(30) + 172);
    R(3) = R(29) + R(0);
    STFS(R(3) + 1016, 0);
}

/* 0x808BA0D0: daWakiPukuPuku_c::initializeState_NormalWaki (its StateID's, sinit) */
static void wap_initializeState_NormalWaki(GM_CTX) {
    R(4) = 8;
    R(0) = 0;
    st16(base, (R(3) + 1066), R(4));
    gm_set_u32(R(3) + 1052, R(0));
}

/* 0x808BA0F0: daWakiPukuPuku_c::finalizeState_NormalWaki (its StateID's, sinit) */
static void wap_finalizeState_NormalWaki(GM_CTX) {
    return;
}

/* 0x808BA100: daWakiPukuPuku_c::executeState_NormalWaki (its StateID's, sinit) */
static void wap_executeState_NormalWaki(GM_CTX) {
    I2_FN(0x808BA100u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(31, 0);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(28);
        BL(0x808BA128u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27);
            R(4) = R(29);
            BL(0x808BA140u, hle_fn_2_14C160);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(27) + 1052);
                NV_R(30, R(29));
                NV_R(31, 1);
                if (CMPS(R(0), R(28)) != 0) {
                    gm_set_u32(R(27) + 1052, R(28));
                    break;
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(31), 0) != 0) {
        if (CMPS(R(28), 4) == 0) {
            NV_R(29, R(30));
        }
        R(3) = ld16(base, (R(27) + 1066));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            st16(base, (R(27) + 1066), R(0));
        }
        R(0) = ld16(base, (R(27) + 1066));
        if (CMPS(R(0), 0) == 0) {
            R(0) = 31;
            st16(base, (R(27) + 1066), R(0));
            R(3) = R(27);
            BL(0x808BA1B4u, hle_fn_2_14C230);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            R(5) = R(3);
            if (CR_BIT(ctx, 0)) {
                R(3) = R(27);
                R(4) = R(29);
                BL(0x808BA1CCu, hle_fn_2_14C2B0);
            }
        }
    }
    R(11) = sp + 32;
}

/* 0x808BA1F0: daWakiPukuPuku_c::initializeState_SearchWaki (its StateID's, sinit) */
static void wap_initializeState_SearchWaki(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_0_BCB4);
    R(4) = 8;
    st16(base, (R(3) + 1066), R(4));
    st16(base, (R(3) + 1070), R(0));
    STFS(R(3) + 1032, 0);
    STFS(R(3) + 1036, 0);
    STFS(R(3) + 1040, 0);
    STFS(R(3) + 1044, 0);
    gm_set_u32(R(3) + 1052, R(0));
}

/* 0x808BA220: daWakiPukuPuku_c::finalizeState_SearchWaki (its StateID's, sinit) */
static void wap_finalizeState_SearchWaki(GM_CTX) {
    return;
}

/* 0x808BA230: daWakiPukuPuku_c::executeState_SearchWaki (its StateID's, sinit) */
static void wap_executeState_SearchWaki(GM_CTX) {
    I2_FN(0x808BA230u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = ld16(base, (R(3) + 1056));
    NV_R(29, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, WAP_RO_BCB0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        R(0) = 0;
        if (CR_BIT(ctx, 2)) {
            R(4) = ld16(base, (R(3) + 1070));
            if (CMPS(R(4), 0) != 0) {
                R(0) = R(4) - 1;
                st16(base, (R(3) + 1070), R(0));
                R(0) = 1;
            }
        }
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            BL(0x808BA298u, hle_getPlayer__9daPyMng_cFi);
            R(4) = R(3);
            R(3) = R(29);
            R(5) = 0;
            BL(0x808BA2A8u, hle_fn_2_14C420);
        }
    }
    LFS(31, R(31) + 4);
    NV_R(30, R(29));
    NV_R(28, 0);
    NV_R(27, 0);
    for (;;) {
        R(3) = R(27);
        BL(0x808BA2C0u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(3) + 172);
            LFS(0, R(30) + 1016);
            FS(0, F(1) - F(0));
            if (wm_fge(GM_PASS, 0, 31)) {
                R(3) = R(29);
                BL(0x808BA2ECu, hle_fn_2_14C870);
                NV_R(28, 1);
            } else {
                STFS(R(30) + 1016, 1);
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(28), 0) == 0) {
        R(3) = ld16(base, (R(29) + 1066));
        R(0) = R(3) + 1;
        st16(base, (R(29) + 1066), R(0));
    }
    R(0) = gm_u8(R(29) + 1073);
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    R(0) = gm_u8(R(29) + 1073);
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    R(3) = ld16(base, (R(29) + 1066));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(29) + 1066), R(0));
    }
    R(0) = ld16(base, (R(29) + 1066));
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u8(R(29) + 1073);
    if (CMPU(R(0), 0x6u) != 0) {
        R(3) = 64;
        BL(0x808BA360u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = R(3) + 320;
        st16(base, (R(29) + 1066), R(0));
    } else {
        R(3) = 32;
        BL(0x808BA374u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = R(3) + 576;
        st16(base, (R(29) + 1066), R(0));
    }
    LFS(0, R(31) + 4);
    NV_R(27, 0);
    STFS(R(29) + 1032, 0);
    NV_R(26, 0);
    NV_R(28, 0);
    STFS(R(29) + 1036, 0);
    STFS(R(29) + 1040, 0);
    STFS(R(29) + 1044, 0);
    for (;;) {
        R(3) = R(28);
        BL(0x808BA3A4u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = R(30);
            BL(0x808BA3BCu, hle_fn_2_14C160);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(29) + 1052);
                NV_R(26, R(30));
                NV_R(27, 1);
                if (CMPS(R(0), R(28)) != 0) {
                    gm_set_u32(R(29) + 1052, R(28));
                    break;
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(27), 0) == 0) {
        R(11) = sp + 32;
        return;
    }
    if (CMPS(R(28), 4) == 0) {
        NV_R(30, R(26));
    }
    R(0) = gm_u8(R(29) + 1073);
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    int skip_42 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_42 = 1;
    }
    int skip_43 = 0;
    if (!skip_42) {
        R(0) = ld16(base, (R(29) + 1068));
        R(0) = R(0) & 0x7u;
        if (CMPS(R(0), 5) == 0) {
            R(0) = 2;
            st16(base, (R(29) + 1056), R(0));
            skip_43 = 1;
        }
        if (!skip_43) {
            R(0) = 1;
            st16(base, (R(29) + 1056), R(0));
            skip_43 = 1;
        }
    }
    if (!skip_43) {
        R(0) = ld16(base, (R(29) + 1068));
        R(0) = R(0) & 0x7u;
        if (CMPS(R(0), 5) == 0) {
            R(0) = 2;
            st16(base, (R(29) + 1056), R(0));
            skip_43 = 1;
        }
        if (!skip_43) {
            R(0) = 3;
            st16(base, (R(29) + 1056), R(0));
        }
    }
    R(0) = 0;
    st16(base, (R(29) + 1062), R(0));
    R(3) = 4;
    st16(base, (R(29) + 1064), R(0));
    BL(0x808BA46Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(3) = R(31) + 56;
    R(0) = ld16(base, (R(3) + R(0)));
    R(3) = R(29);
    st16(base, (R(29) + 1070), R(0));
    R(4) = R(30);
    R(5) = 0;
    BL(0x808BA48Cu, hle_fn_2_14C420);
    R(11) = sp + 32;
}

/* 0x808BA4B0: daWakiPukuPuku_c::dtor (vtable 0x8097EF40 + 0x48) */
static void wap_dtor(GM_CTX) {
    I2_FN(0x808BA4B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808BA4DCu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808BA4ECu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808BA510: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wap_sinit(GM_CTX) {
    I2_FN(0x808BA510u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, WAP_PROFILE);
    R(3) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 240));
    R(6) = R(29) + 252;
    R(5) = R(29) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, WAP_BSS_F868);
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
    BL(0x808BA594u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, WAP_DATA_F0B8);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x808C0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 22832;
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
    BL(0x808BA5FCu, __register_global_object_8076D820);
    R(3) = R(29) + 276;
    R(6) = R(29) + 288;
    R(5) = R(29) + 300;
    NV_R(27, gm_u32(R(29) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 352;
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
    BL(0x808BA65Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 22832;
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
    BL(0x808BA6B8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x808BA850: the profile's build (AC_WAKI_SEARCH_MAGKILLER): new daWakiSearchMagKiller_c, its constructor inlined (the vtable 0x8097F100) */
static void wsm_build(GM_CTX) {
    I2_FN(0x808BA850u);
    R(3) = 984;
    BL(0x808BA868u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BA878u, __ct__13dActorState_cFv_80066FC0);
        R(3) = WSM_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808BA8A0: daWakiSearchMagKiller_c::create (vtable 0x8097F100 + 0x8) */
static void wsm_create(GM_CTX) {
    I2_FN(0x808BA8A0u);
    R(4) = WSM_SID_WAIT;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 8) & 0xFFu;
    R(0) = ((int32_t)R(0) * 20);
    gm_set_u32(R(3) + 980, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BA8D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808BA8F0: daWakiSearchMagKiller_c::execute (vtable 0x8097F100 + 0x20) */
static void wsm_execute(GM_CTX) {
    I2_FN(0x808BA8F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808BA918u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x808BA924u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808BA940: daWakiSearchMagKiller_c::doDelete (vtable 0x8097F100 + 0x14) */
static void wsm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808BA950: probably a sound at a position (startSound / holdSound); calls fn_800A7740, fn_3_AA390_80A4D160, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 172, + 176, + 180, + 976, + 980 (by use) */
static void wsm_playSound_a950(GM_CTX) {
    I2_FN(0x808BA950u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 976);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 976, R(0));
    }
    R(0) = gm_u32(R(3) + 976);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(3) + 180);
        R(4) = 0x80430000u;
        LFS(1, R(3) + 176);
        LFS(2, R(3) + 172);
        STFS(sp + 16, 2);
        R(3) = gm_u32(ENEMYMNG_P);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        BL(0x808BA9ACu, fn_800A7740);
        STFS(sp + 24, 1);
        R(3) = sp + 16;
        R(4) = 1;
        R(0) = gm_u32(R(30) + 980);
        gm_set_u32(R(30) + 976, R(0));
        BL(0x808BA9C4u, hle_fn_3_AA390);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(30) + AC_POS_X;
            BL(0x808BA9E0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 453;
            R(6) = 0;
            BL(0x808BA9F4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
    }
}

/* 0x808BAA10: daWakiSearchMagKiller_c::initializeState_Wait (its StateID's, sinit) */
static void wsm_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x808BAA20: daWakiSearchMagKiller_c::finalizeState_Wait (its StateID's, sinit) */
static void wsm_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808BAA30: daWakiSearchMagKiller_c::executeState_Wait (its StateID's, sinit) */
static void wsm_executeState_Wait(GM_CTX) {
    hle_fn_2_14D1A0(ctx, base); return;
}

/* 0x808BAA40: daWakiSearchMagKiller_c::dtor (vtable 0x8097F100 + 0x48) */
static void wsm_dtor(GM_CTX) {
    I2_FN(0x808BAA40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808BAA6Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808BAA7Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808BAAA0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wsm_sinit(GM_CTX) {
    I2_FN(0x808BAAA0u);
    gptr sp = gm_frame_sp;
    R(7) = WSM_PROFILE;
    R(3) = R(7) + 240;
    R(6) = R(7) + 252;
    R(5) = R(7) + 264;
    R(4) = R(7) + 276;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 240));
    R(10) = gm_u32(R(7) + 252);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 1800;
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
    BL(0x808BAB24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 1800;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, WSM_DATA_F22C);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808BABB0;
    R(9) = gm_u32(sp + 24);
    R(5) = WSM_BSS_F8E8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 1800, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808BAB90u, __register_global_object_8076D820);
}

/* 0x808BAD30: the profile's build (WAKI_SLIP_PENGUIN2): new daWakiSlipPenguin2_c, its constructor inlined (the vtable 0x8097F280) */
static void wsp_build(GM_CTX) {
    I2_FN(0x808BAD30u);
    R(3) = 936;
    BL(0x808BAD48u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BAD58u, hle___ct__13dStageActor_cFv);
        R(3) = WSP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808BAD80: daWakiSlipPenguin2_c::create (vtable 0x8097F280 + 0x8) */
static void wsp_create(GM_CTX) {
    R(7) = 0x809A0000u;
    R(8) = gm_u32(R(3) + FB_PARAM);
    R(0) = gm_u8(WSP_BSS_F928);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x10000000u;
        R(5) = WSP_DATA_F270;
        R(0) = 1;
        R(6) = R(4) + 1;
        R(4) = R(4) + 2;
        gm_set_u32(R(5) + 4, R(6));
        gm_set_u32(R(5) + 12, R(4));
        gm_set_u8(R(7) - 1752, (uint8_t)R(0));
    }
    R(5) = rotl32(R(8), 3) & 0x8u;
    R(4) = WSP_DATA_F270;
    { uint32_t ea_ = R(4) + R(5); F(0) = ctx->ps1[0] = ldfs(base, ea_); R(4) = ea_; }
    LFS(3, R(3) + 172);
    R(0) = 1;
    LFS(2, R(3) + 176);
    FS(0, F(3) + F(0));
    LFS(1, R(3) + 180);
    R(4) = gm_u32(R(4) + 4);
    STFS(R(3) + 920, 2);
    STFS(R(3) + 924, 1);
    STFS(R(3) + 916, 0);
    gm_set_u32(R(3) + 928, R(4));
    gm_set_u8(R(3) + 932, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x808BAE00: daWakiSlipPenguin2_c::execute (vtable 0x8097F280 + 0x20) */
static void wsp_execute(GM_CTX) {
    I2_FN(0x808BAE00u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x808BAE1Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(3) = gm_u8(R(31) + 932);
    R(0) = R(3) - 1;
    gm_set_u8(R(31) + 932, (uint8_t)R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + 928);
        R(5) = R(31) + 916;
        R(3) = 198;
        R(6) = 0;
        R(7) = 0;
        BL(0x808BAE58u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        R(0) = 180;
        gm_set_u8(R(31) + 932, (uint8_t)R(0));
    }
    R(3) = 1;
}

/* 0x808BAE80: daWakiSlipPenguin2_c::dtor (vtable 0x8097F280 + 0x48) */
static void wsp_dtor(GM_CTX) {
    I2_FN(0x808BAE80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808BAEACu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808BAEBCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808BAEE0: the profile's build (AC_WAKI_TOBIPUKU): new daWakiTobiPuku_c, its constructor inlined (the vtable 0x8097F368) */
static void wt_build(GM_CTX) {
    I2_FN(0x808BAEE0u);
    R(3) = 992;
    BL(0x808BAEF8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808BAF08u, __ct__13dActorState_cFv_80066FC0);
        R(3) = WT_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808BAF30: daWakiTobiPuku_c::create (vtable 0x8097F368 + 0x8) */
static void wt_create(GM_CTX) {
    I2_FN(0x808BAF30u);
    R(4) = WT_SID_NORMALWAKI;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 20) & 0xFFu;
    gm_set_u8(R(3) + 988, (uint8_t)R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808BAF60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808BAF80: daWakiTobiPuku_c::execute (vtable 0x8097F368 + 0x20) */
static void wt_execute(GM_CTX) {
    I2_FN(0x808BAF80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808BAFA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808BAFB0u, hle_fn_2_14D820);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808BAFD0: not read further (by use): calls getPlayer__9daPyMng_cFi, Delete__13dStageActor_cFUc; fields + 841 */
static void wt_bafd0(GM_CTX) {
    I2_FN(0x808BAFD0u);
    NV_R(30, 0);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, gm_u8(R(3) + 841));
    for (;;) {
        R(3) = R(29);
        BL(0x808BB004u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(3) + 841);
            if (CMPU(R(31), R(0)) == 0) {
                NV_R(30, 1);
            }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 0) == 0) {
        R(3) = R(28);
        R(4) = 1;
        BL(0x808BB03Cu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x808BB060: not read further (by use): no calls */
static void wt_bb060(GM_CTX) {
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25136);
    R(3) = gm_u32(R(3) - 25088);
    R(4) = R(4) + 0x90000u;
    LFS(0, R(4) - 344);
    LFS(1, R(3) + 56);
    FS(1, F(1) - F(0));
}

/* 0x808BB090: not read further (by use): calls getRectByID__9dCourse_cFUcP5mRect; fields + 988 */
static void wt_bb090(GM_CTX) {
    I2_FN(0x808BB090u);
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
    R(4) = gm_u8(R(7) + 988);
    R(5) = sp + 8;
    BL(0x808BB0E4u, hle_getRectByID__9dCourse_cFUcP5mRect);
    LFS(4, sp + 8);
    LFS(0, R(31) + 172);
    LFS(3, sp + 16);
    LFS(2, sp + 12);
    cr_fcmp(ctx, 0, F(4), F(0));
    LFS(1, sp + 20);
    FS(3, F(4) + F(3));
    FS(1, F(2) - F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        if (wm_fle(GM_PASS, 0, 3)) {
            LFS(0, R(31) + 176);
            if (wm_fge(GM_PASS, 2, 0)) {
                if (wm_fge(GM_PASS, 0, 1)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x808BB160: not read further (by use): calls fn_8006CF10 */
static void wt_bb160(GM_CTX) {
    I2_FN(0x808BB160u);
    R(4) = 388;
    BL(0x808BB174u, hle_fn_8006CF10);
    R(0) = R(3) ^ 0x8u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
    R(0) = R(0) & 0x8u;
    R(0) = R(3) - R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x808BB1A0: not read further (by use): no calls; fields + 976 */
static void wt_bb1a0(GM_CTX) {
    R(4) = gm_u32(R(3) + 976);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 976, R(0));
    if (CMPS(R(0), 8) < 0) return;
    R(0) = 0;
    gm_set_u32(R(3) + 976, R(0));
}

/* 0x808BB1C0: not read further (by use): calls wt_bb1a0; fields + 976 */
static void wt_bb1c0(GM_CTX) {
    I2_FN(0x808BB1C0u);
    gptr sp = gm_frame_sp;
    R(4) = gm_u32(R(3) + 976);
    R(0) = 0x43300000u;
    R(6) = 0x80940000u;
    R(5) = 0x80940000u;
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    R(4) = 0x80940000u;
    { uint32_t ea_ = (R(6) - 17152); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(1, R(5) - 17156);
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    LFS(0, R(4) - 17160);
    FS(2, F(2) - F(3));
    FS(1, F(1) * F(2));
    FS(31, F(0) - F(1));
    BL(0x808BB214u, hle_fn_2_14D9F0);
    FU(1) = FU(31);
}

/* 0x808BB230: not read further (by use): calls wt_bb060, rndInt__8dGameComFUl, wt_bb1c0, fn_80068BC0, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc */
static void wt_bb230(GM_CTX) {
    I2_FN(0x808BB230u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, WT_RO_BCF8);
    NV_R(30, 0);
    LFS(2, R(31) + 16);
    NV_R(29, R(3));
    LFS(1, R(31) + 4);
    R(4) = gm_u32(R(4) - 25088);
    STFS(sp + 8, 2);
    LFS(0, R(31) + 20);
    STFS(sp + 12, 2);
    STFS(sp + 16, 2);
    LFS(2, R(4) + 68);
    LFS(3, R(4) + 60);
    FS(2, F(3) - F(2));
    FS(1, F(2) - F(1));
    STFS(sp + 12, 1);
    LFS(1, R(4) + 64);
    LFS(2, R(4) + 56);
    FS(31, F(0) * F(1));
    FS(0, F(31) + F(2));
    STFS(sp + 8, 0);
    BL(0x808BB2ACu, hle_fn_2_14D8B0);
    LFS(0, R(31) + 24);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(3) = 2;
        BL(0x808BB2C4u, rndInt__8dGameComFUl_800B2EE0);
        NV_R(30, R(3));
    }
    if (CMPS(R(30), 0) == 0) {
        LFS(1, R(31) + 20);
        LFS(0, sp + 8);
        FS(1, F(1) * F(31));
        FS(0, F(0) + F(1));
        STFS(sp + 8, 0);
    } else {
        LFS(1, R(31) + 20);
        LFS(0, sp + 8);
        FS(1, F(1) * F(31));
        FS(0, F(0) - F(1));
        STFS(sp + 8, 0);
    }
    R(3) = 0x80430000u;
    LFS(0, R(31) + 28);
    R(3) = gm_u32(R(3) - 25280);
    R(0) = 0;
    LFS(2, R(3) + 68);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 32);
        LFS(0, sp + 8);
        FS(1, F(2) - F(1));
        if (wm_fle(GM_PASS, 1, 0)) {
            R(0) = 1;
        }
    }
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(29);
        BL(0x808BB344u, hle_fn_2_14DA10);
        STFS(sp + 16, 1);
    } else {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25272);
        BL(0x808BB358u, hle_fn_80068BC0);
        STFS(sp + 16, 1);
    }
    R(4) = rotl32(R(30), 28) & 0xF0000000u;
    R(5) = sp + 8;
    R(3) = 388;
    R(6) = 0;
    R(7) = 0;
    BL(0x808BB374u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x808BB3A0: daWakiTobiPuku_c::initializeState_NormalWaki (its StateID's, sinit) */
static void wt_initializeState_NormalWaki(GM_CTX) {
    R(0) = 8;
    gm_set_u32(R(3) + 980, R(0));
}

/* 0x808BB3B0: daWakiTobiPuku_c::finalizeState_NormalWaki (its StateID's, sinit) */
static void wt_finalizeState_NormalWaki(GM_CTX) {
    return;
}

/* 0x808BB3C0: daWakiTobiPuku_c::executeState_NormalWaki (its StateID's, sinit) */
static void wt_executeState_NormalWaki(GM_CTX) {
    I2_FN(0x808BB3C0u);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 980);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 980, R(0));
    }
    R(0) = gm_u32(R(3) + 980);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, 0);
        NV_R(30, 0);
        for (;;) {
            R(3) = R(30);
            BL(0x808BB40Cu, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(4) = R(3);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29);
                BL(0x808BB420u, hle_fn_2_14D8E0);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(31, 1);
                }
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(29);
            BL(0x808BB448u, hle_fn_2_14D9B0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 25272);
                R(0) = gm_u8(R(3) + 3018);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(29);
                    BL(0x808BB46Cu, hle_fn_2_14DA80);
                    R(3) = gm_u32(R(29) + 984);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(29) + 984, R(0));
                    if (CMPS(R(0), 5) >= 0) {
                        R(3) = 0;
                        R(0) = 180;
                        gm_set_u32(R(29) + 984, R(3));
                        gm_set_u32(R(29) + 980, R(0));
                    } else {
                        R(0) = 80;
                        gm_set_u32(R(29) + 980, R(0));
                    }
                }
            }
        }
    }
}

/* 0x808BB4C0: daWakiTobiPuku_c::dtor (vtable 0x8097F368 + 0x48) */
static void wt_dtor(GM_CTX) {
    I2_FN(0x808BB4C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808BB4ECu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808BB4FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808BB520: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wt_sinit(GM_CTX) {
    I2_FN(0x808BB520u);
    gptr sp = gm_frame_sp;
    R(7) = WT_PROFILE;
    R(3) = R(7) + 240;
    R(6) = R(7) + 252;
    R(5) = R(7) + 264;
    R(4) = R(7) + 276;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 240));
    R(10) = gm_u32(R(7) + 252);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 1728;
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
    BL(0x808BB5A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 1728;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, WT_DATA_F494);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808BB630;
    R(9) = gm_u32(sp + 24);
    R(5) = WT_BSS_F930;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 1728, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808BB610u, __register_global_object_8076D820);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o17_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj17) */
GM_HLE_INT (fn_2_13EE80, A(0), TS_SIZE) { ts_build(GM_PASS); }
GM_HLE_INT (fn_2_13EED0, A(0), TS_SIZE) { ts_create(GM_PASS); }
GM_HLE_VOID(fn_2_13EEE0, A(0), TS_SIZE) { ts_execute(GM_PASS); }
GM_HLE_INT (fn_2_13EF60, A(0), TS_SIZE) { ts_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_13EF70, A(0), TS_SIZE) { ts_dtor(GM_PASS); }
GM_HLE_INT (fn_2_13EFD0, A(0), TT_SIZE) { tt_build(GM_PASS); }
GM_HLE_INT (fn_2_13F020, A(0), TT_SIZE) { tt_create(GM_PASS); }
GM_HLE_INT (fn_2_13F050, A(0), TT_SIZE) { tt_execute(GM_PASS); }
GM_HLE_INT (fn_2_13F060, A(0), TT_SIZE) { tt_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_13F070, A(0), TT_SIZE) { tt_dtor(GM_PASS); }
GM_HLE_INT (fn_2_13F0D0, A(0), TW_SIZE) { tw_build(GM_PASS); }
GM_HLE_VOID(fn_2_13F120, A(0), TW_SIZE) { tw_create(GM_PASS); }
GM_HLE_INT (fn_2_13F1A0, A(0), TW_SIZE) { tw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_13F200, A(0), TA_SIZE) { ta_build(GM_PASS); }
GM_HLE_INT (fn_2_13F250, A(0), TA_SIZE) { ta_create(GM_PASS); }
GM_HLE_VOID(fn_2_13F320, A(0), TA_SIZE) { ta_execute(GM_PASS); }
GM_HLE_INT (fn_2_13F4C0, A(0), TA_SIZE) { ta_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_13F4D0, A(0), TA_SIZE) { ta_dtor(GM_PASS); }
GM_HLE_INT (fn_2_13F530, A(0), TR_SIZE) { tr_build(GM_PASS); }
GM_HLE_INT (fn_2_13F580, A(0), TR_SIZE) { tr_create(GM_PASS); }
GM_HLE_INT (fn_2_13F590, A(0), TR_SIZE) { tr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_13F5F0, A(0), TAT_SIZE) { tat_build(GM_PASS); }
GM_HLE_INT (fn_2_13F6B0, A(0), TAT_SIZE) { tat_stateIfD240_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_13F6F0, A(0), TAT_SIZE) { tat_acea0(GM_PASS); }
GM_HLE_VOID(fn_2_13F7C0, A(0), TAT_SIZE) { tat_createModel_cf70(GM_PASS); }
GM_HLE_VOID(fn_2_13F870, A(0), TAT_SIZE) { tat_ad020(GM_PASS); }
GM_HLE_VOID(fn_2_13F890, A(0), TAT_SIZE) { tat_ad040(GM_PASS); }
GM_HLE_VOID(fn_2_13F8C0, A(0), TAT_SIZE) { tat_ad070(GM_PASS); }
GM_HLE_VOID(fn_2_13F980, A(0), TAT_SIZE) { tat_ad130(GM_PASS); }
GM_HLE_VOID(fn_2_13FA20, A(0), TAT_SIZE) { tat_ad1d0(GM_PASS); }
GM_HLE_VOID(fn_2_13FA70, A(0), TAT_SIZE) { tat_ad220(GM_PASS); }
GM_HLE_VOID(fn_2_13FBA0, A(0), TAT_SIZE) { tat_ad350(GM_PASS); }
GM_HLE_VOID(fn_2_13FBC0, A(0), TAT_SIZE) { tat_ad370(GM_PASS); }
GM_HLE_VOID(fn_2_13FCB0, A(0), TAT_SIZE) { tat_ad460(GM_PASS); }
GM_HLE_VOID(fn_2_13FE40, A(0), TAT_SIZE) { tat_ad5f0(GM_PASS); }
GM_HLE_VOID(fn_2_140040, A(0), TAT_SIZE) { tat_ad7f0(GM_PASS); }
GM_HLE_VOID(fn_2_1400A0, A(0), TAT_SIZE) { tat_ad850(GM_PASS); }
GM_HLE_VOID(fn_2_140130, A(0), TAT_SIZE) { tat_ad8e0(GM_PASS); }
GM_HLE_VOID(fn_2_140170, A(0), TAT_SIZE) { tat_ad920(GM_PASS); }
GM_HLE_VOID(fn_2_1401D0, A(0), TAT_SIZE) { tat_ad980(GM_PASS); }
GM_HLE_VOID(fn_2_140250, A(0), TAT_SIZE) { tat_ada00(GM_PASS); }
GM_HLE_VOID(fn_2_140480, A(0), TAT_SIZE) { tat_adc30(GM_PASS); }
GM_HLE_INT (fn_2_140580, A(0), TAT_SIZE) { tat_create(GM_PASS); }
GM_HLE_INT (fn_2_140680, A(0), TAT_SIZE) { tat_execute(GM_PASS); }
GM_HLE_INT (fn_2_140700, A(0), TAT_SIZE) { tat_draw(GM_PASS); }
GM_HLE_INT (fn_2_140770, A(0), TAT_SIZE) { tat_dtor(GM_PASS); }
GM_HLE_INT (fn_2_140820, A(0), TI_SIZE) { ti_build(GM_PASS); }
GM_HLE_INT (fn_2_140900, A(0), TI_SIZE) { ti_stateIfD3F8_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_140940, A(0), TI_SIZE) { ti_ae0f0(GM_PASS); }
GM_HLE_VOID(fn_2_140A10, A(0), TI_SIZE) { ti_createModel_e1c0(GM_PASS); }
GM_HLE_VOID(fn_2_140B50, A(0), TI_SIZE) { ti_ae300(GM_PASS); }
GM_HLE_VOID(fn_2_140B70, A(0), TI_SIZE) { ti_ae320(GM_PASS); }
GM_HLE_VOID(fn_2_140D00, A(0), TI_SIZE) { ti_ae4b0(GM_PASS); }
GM_HLE_VOID(fn_2_140DB0, A(0), TI_SIZE) { ti_ae560(GM_PASS); }
GM_HLE_VOID(fn_2_140E00, A(0), TI_SIZE) { ti_ae5b0(GM_PASS); }
GM_HLE_VOID(fn_2_140EF0, A(0), TI_SIZE) { ti_ae6a0(GM_PASS); }
GM_HLE_VOID(fn_2_141160, A(0), TI_SIZE) { ti_ae910(GM_PASS); }
GM_HLE_VOID(fn_2_141180, A(0), TI_SIZE) { ti_ae930(GM_PASS); }
GM_HLE_VOID(fn_2_141260, A(0), TI_SIZE) { ti_aea10(GM_PASS); }
GM_HLE_VOID(fn_2_1413F0, A(0), TI_SIZE) { ti_aeba0(GM_PASS); }
GM_HLE_VOID(fn_2_1417F0, A(0), TI_SIZE) { ti_aefa0(GM_PASS); }
GM_HLE_VOID(fn_2_1418A0, A(0), TI_SIZE) { ti_af050(GM_PASS); }
GM_HLE_VOID(fn_2_141910, A(0), TI_SIZE) { ti_af0c0(GM_PASS); }
GM_HLE_VOID(fn_2_141950, A(0), TI_SIZE) { ti_af100(GM_PASS); }
GM_HLE_VOID(fn_2_141B80, A(0), TI_SIZE) { ti_thunk_af330(GM_PASS); }
GM_HLE_VOID(fn_2_141B90, A(0), TI_SIZE) { ti_create(GM_PASS); }
GM_HLE_INT (fn_2_141D70, A(0), TI_SIZE) { ti_execute(GM_PASS); }
GM_HLE_INT (fn_2_141EC0, A(0), TI_SIZE) { ti_draw(GM_PASS); }
GM_HLE_VOID(fn_2_141EF0, A(0), TI_SIZE) { ti_calcModel_f6a0(GM_PASS); }
GM_HLE_VOID(fn_2_141FC0, A(0), TI_SIZE) { ti_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_141FD0, A(0), TI_SIZE) { ti_dtor(GM_PASS); }
GM_HLE_INT (fn_2_142090, A(0), TP_SIZE) { tp_build(GM_PASS); }
GM_HLE_INT (fn_2_1420E0, A(0), TP_SIZE) { tp_create(GM_PASS); }
GM_HLE_INT (fn_2_142160, A(0), TP_SIZE) { tp_execute(GM_PASS); }
GM_HLE_INT (fn_2_142190, A(0), TP_SIZE) { tp_draw(GM_PASS); }
GM_HLE_INT (fn_2_1421A0, A(0), TP_SIZE) { tp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1421B0, A(0), TP_SIZE) { tp_af960(GM_PASS); }
GM_HLE_VOID(fn_2_1421C4, A(0), TP_SIZE) { tp_noop_af974(GM_PASS); }
GM_HLE_INT (fn_2_1421D0, A(0), TP_SIZE) { tp_af980(GM_PASS); }
GM_HLE_INT (fn_2_142220, A(0), TP_SIZE) { tp_af9d0(GM_PASS); }
GM_HLE_VOID(fn_2_1422C0, A(0), TP_SIZE) { tp_afa70(GM_PASS); }
GM_HLE_VOID(fn_2_142350, A(0), TP_SIZE) { tp_afb00(GM_PASS); }
GM_HLE_VOID(fn_2_1424C0, A(0), TP_SIZE) { tp_initializeState_DelWait(GM_PASS); }
GM_HLE_VOID(fn_2_1424D0, A(0), TP_SIZE) { tp_finalizeState_DelWait(GM_PASS); }
GM_HLE_VOID(fn_2_1424E0, A(0), TP_SIZE) { tp_executeState_DelWait(GM_PASS); }
GM_HLE_INT (fn_2_142570, A(0), TP_SIZE) { tp_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1425D0, A(0), TP_SIZE) { tp_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_142860, A(0), TBFCL_SIZE) { tbfcl_build(GM_PASS); }
GM_HLE_INT (fn_2_142890, A(0), TBFCL_SIZE) { tbfcl_b0040(GM_PASS); }
GM_HLE_INT (fn_2_1428A0, A(0), TBFCL_SIZE) { tbfcl_ctor(GM_PASS); }
GM_HLE_INT (fn_2_142940, A(0), TBFCL_SIZE) { tbfcl_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1429F0, A(0), TBFCL_SIZE) { tbfcl_create(GM_PASS); }
GM_HLE_VOID(fn_2_142A70, A(0), TBFCL_SIZE) { tbfcl_createModel_220(GM_PASS); }
GM_HLE_VOID(fn_2_142B20, A(0), TBFCL_SIZE) { tbfcl_b02d0(GM_PASS); }
GM_HLE_INT (fn_2_142DA0, A(0), TBFCL_SIZE) { tbfcl_execute(GM_PASS); }
GM_HLE_VOID(fn_2_142E50, A(0), TBFCL_SIZE) { tbfcl_calcModel_600(GM_PASS); }
GM_HLE_INT (fn_2_142EB0, A(0), TBFCL_SIZE) { tbfcl_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_142F30, A(0), TBFCL_SIZE) { tbfcl_draw(GM_PASS); }
GM_HLE_VOID(fn_2_142F60, A(0), TBFCL_SIZE) { tbfcl_b0710(GM_PASS); }
GM_HLE_VOID(fn_2_142F80, A(0), TBFCL_SIZE) { tbfcl_noop_b0730(GM_PASS); }
GM_HLE_VOID(fn_2_142F90, A(0), TBFCL_SIZE) { tbfcl_noop_b0740(GM_PASS); }
GM_HLE_VOID(fn_2_142FA0, A(0), TBFCL_SIZE) { tbfcl_noop_b0750(GM_PASS); }
GM_HLE_VOID(fn_2_142FB0, A(0), TBFCL_SIZE) { tbfcl_sinit(GM_PASS); }
GM_HLE_INT (fn_2_143480, A(0), TO_SIZE) { to_build(GM_PASS); }
GM_HLE_INT (fn_2_1435A0, A(0), TO_SIZE) { to_create(GM_PASS); }
GM_HLE_VOID(fn_2_143670, A(0), TO_SIZE) { to_createModel_e20(GM_PASS); }
GM_HLE_VOID(fn_2_143800, A(0), TO_SIZE) { to_b0fb0(GM_PASS); }
GM_HLE_INT (fn_2_143820, A(0), TO_SIZE) { to_execute(GM_PASS); }
GM_HLE_INT (fn_2_143880, A(0), TO_SIZE) { to_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1438E0, A(0), TO_SIZE) { to_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_1438F0, A(0), TO_SIZE) { to_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_143900, A(0), TO_SIZE) { to_b10b0(GM_PASS); }
GM_HLE_VOID(fn_2_1439D0, A(0), TO_SIZE) { to_calcModel_1180(GM_PASS); }
GM_HLE_VOID(fn_2_143A60, A(0), TO_SIZE) { to_initializeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_143A70, A(0), TO_SIZE) { to_finalizeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_143A80, A(0), TO_SIZE) { to_executeState_Still(GM_PASS); }
GM_HLE_INT (fn_2_143AD0, A(0), TO_SIZE) { to_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_143BA0, A(0), TO_SIZE) { to_sinit(GM_PASS); }
GM_HLE_INT (fn_2_143E30, A(0), TKD_SIZE) { tkd_build(GM_PASS); }
GM_HLE_VOID(fn_2_143E90, A(0), TKD_SIZE) { tkd_b1640(GM_PASS); }
GM_HLE_INT (fn_2_143EA0, A(0), TKD_SIZE) { tkd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_143EB0, A(0), TKD_SIZE) { tkd_b1660(GM_PASS); }
GM_HLE_VOID(fn_2_143ED0, A(0), TKD_SIZE) { tkd_b1680(GM_PASS); }
GM_HLE_VOID(fn_2_143EE0, A(0), TKD_SIZE) { tkd_b1690(GM_PASS); }
GM_HLE_INT (fn_2_143EF0, A(0), TKD_SIZE) { tkd_b16a0(GM_PASS); }
GM_HLE_VOID(fn_2_143F40, A(0), TKD_SIZE) { tkd_b16f0(GM_PASS); }
GM_HLE_VOID(fn_2_143F60, A(0), TKD_SIZE) { tkd_noop_b1710(GM_PASS); }
GM_HLE_VOID(fn_2_143F70, A(0), TKD_SIZE) { tkd_b1720(GM_PASS); }
GM_HLE_VOID(fn_2_144190, A(0), TKD_SIZE) { tkd_b1940(GM_PASS); }
GM_HLE_VOID(fn_2_1441F0, A(0), TKD_SIZE) { tkd_noop_b19a0(GM_PASS); }
GM_HLE_VOID(fn_2_144200, A(0), TKD_SIZE) { tkd_b19b0(GM_PASS); }
GM_HLE_INT (fn_2_1443E0, A(0), TKD_SIZE) { tkd_b1b90(GM_PASS); }
GM_HLE_INT (fn_2_1443F0, A(0), TKD_SIZE) { tkd_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_144450, A(0), TKD_SIZE) { tkd_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1446F0, A(0), TKD_SIZE) { tkd_b1ea0(GM_PASS); }
GM_HLE_INT (fn_2_144700, A(0), TKD_SIZE) { tkd_b1eb0(GM_PASS); }
GM_HLE_INT (fn_2_1449F0, A(0), UC_SIZE) { uc_build(GM_PASS); }
GM_HLE_INT (fn_2_144A90, A(0), UC_SIZE) { uc_create(GM_PASS); }
GM_HLE_INT (fn_2_144AF0, A(0), UC_SIZE) { uc_execute(GM_PASS); }
GM_HLE_INT (fn_2_144B00, A(0), UC_SIZE) { uc_draw(GM_PASS); }
GM_HLE_INT (fn_2_144B30, A(0), UC_SIZE) { uc_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_144BA0, A(0), UC_SIZE) { uc_b2350(GM_PASS); }
GM_HLE_VOID(fn_2_144BD0, A(0), UC_SIZE) { uc_calcModel_2380(GM_PASS); }
GM_HLE_INT (fn_2_144CA0, A(0), UC_SIZE) { uc_createModel_2450(GM_PASS); }
GM_HLE_INT (fn_2_144E10, A(0), UC_SIZE) { uc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_144E90, A(0), UC_SIZE) { uc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_144ED0, A(0), UR_SIZE) { ur_build(GM_PASS); }
GM_HLE_INT (fn_2_144F30, A(0), UR_SIZE) { ur_create(GM_PASS); }
GM_HLE_INT (fn_2_145010, A(0), UR_SIZE) { o17_selftest(GM_PASS); ur_execute(GM_PASS); }
GM_HLE_INT (fn_2_145020, A(0), UR_SIZE) { ur_draw(GM_PASS); }
GM_HLE_INT (fn_2_145030, A(0), UR_SIZE) { ur_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_145090, A(0), UR_SIZE) { ur_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_145150, A(0), UR_SIZE) { ur_b2900(GM_PASS); }
GM_HLE_VOID(fn_2_145180, A(0), UR_SIZE) { ur_calcModel_2930(GM_PASS); }
GM_HLE_VOID(fn_2_145260, A(0), UR_SIZE) { ur_b2a10(GM_PASS); }
GM_HLE_VOID(fn_2_1452F0, A(0), UR_SIZE) { ur_b2aa0(GM_PASS); }
GM_HLE_VOID(fn_2_145370, A(0), UR_SIZE) { ur_b2b20(GM_PASS); }
GM_HLE_INT (fn_2_145430, A(0), UR_SIZE) { ur_createModel_2be0(GM_PASS); }
GM_HLE_INT (fn_2_1454F0, A(0), UR_SIZE) { ur_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_145570, A(0), UR_SIZE) { ur_sinit(GM_PASS); }
GM_HLE_INT (fn_2_145960, A(0), UN_SIZE) { un_build(GM_PASS); }
GM_HLE_VOID(fn_2_145A10, A(0), UN_SIZE) { un_createModel_31c0(GM_PASS); }
GM_HLE_VOID(fn_2_145B20, A(0), UN_SIZE) { un_b32d0(GM_PASS); }
GM_HLE_VOID(fn_2_145BF0, A(0), UN_SIZE) { un_b33a0(GM_PASS); }
GM_HLE_INT (fn_2_145CA0, A(0), UN_SIZE) { un_create(GM_PASS); }
GM_HLE_INT (fn_2_145EE0, A(0), UN_SIZE) { un_execute(GM_PASS); }
GM_HLE_INT (fn_2_145F50, A(0), UN_SIZE) { un_draw(GM_PASS); }
GM_HLE_INT (fn_2_145FE0, A(0), UN_SIZE) { un_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_146030, A(0), UN_SIZE) { un_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1460E0, A(0), WA_SIZE) { wa_build(GM_PASS); }
GM_HLE_INT (fn_2_146150, A(0), WA_SIZE) { wa_create(GM_PASS); }
GM_HLE_INT (fn_2_1461A0, A(0), WA_SIZE) { wa_execute(GM_PASS); }
GM_HLE_INT (fn_2_1462B0, A(0), WA_SIZE) { wa_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1462C0, A(0), WA_SIZE) { wa_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_1462D0, A(0), WA_SIZE) { wa_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1462E0, A(0), WA_SIZE) { wa_b3a90(GM_PASS); }
GM_HLE_INT (fn_2_1463F0, A(0), WA_SIZE) { wa_b3ba0(GM_PASS); }
GM_HLE_INT (fn_2_146440, A(0), WA_SIZE) { wa_b3bf0(GM_PASS); }
GM_HLE_VOID(fn_2_146520, A(0), WA_SIZE) { wa_b3cd0(GM_PASS); }
GM_HLE_VOID(fn_2_146770, A(0), WA_SIZE) { wa_b3f20(GM_PASS); }
GM_HLE_VOID(fn_2_1467F0, A(0), WA_SIZE) { wa_b3fa0(GM_PASS); }
GM_HLE_VOID(fn_2_146950, A(0), WA_SIZE) { wa_b4100(GM_PASS); }
GM_HLE_VOID(fn_2_146B00, A(0), WA_SIZE) { wa_b42b0(GM_PASS); }
GM_HLE_VOID(fn_2_146CB0, A(0), WA_SIZE) { wa_b4460(GM_PASS); }
GM_HLE_INT (fn_2_146E70, A(0), WA_SIZE) { wa_b4620(GM_PASS); }
GM_HLE_VOID(fn_2_147000, A(0), WA_SIZE) { wa_b47b0(GM_PASS); }
GM_HLE_VOID(fn_2_1470C0, A(0), WA_SIZE) { wa_initializeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_1470D0, A(0), WA_SIZE) { wa_finalizeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_1470E0, A(0), WA_SIZE) { wa_executeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_1470F0, A(0), WA_SIZE) { wa_initializeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_147130, A(0), WA_SIZE) { wa_finalizeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_147140, A(0), WA_SIZE) { wa_executeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_1471D0, A(0), WA_SIZE) { wa_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_1471E0, A(0), WA_SIZE) { wa_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_1471F0, A(0), WA_SIZE) { wa_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_1472B0, A(0), WA_SIZE) { wa_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_147310, A(0), WA_SIZE) { wa_sinit(GM_PASS); }
GM_HLE_INT (fn_2_147710, A(0), WF_SIZE) { wf_build(GM_PASS); }
GM_HLE_INT (fn_2_147760, A(0), WF_SIZE) { wf_create(GM_PASS); }
GM_HLE_INT (fn_2_1477C0, A(0), WF_SIZE) { wf_execute(GM_PASS); }
GM_HLE_INT (fn_2_1477F0, A(0), WF_SIZE) { wf_draw(GM_PASS); }
GM_HLE_VOID(fn_2_147800, A(0), WF_SIZE) { wf_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_147810, A(0), WF_SIZE) { wf_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_147820, A(0), WF_SIZE) { wf_b4fd0(GM_PASS); }
GM_HLE_INT (fn_2_1478C0, A(0), WF_SIZE) { wf_b5070(GM_PASS); }
GM_HLE_INT (fn_2_147960, A(0), WF_SIZE) { wf_b5110(GM_PASS); }
GM_HLE_VOID(fn_2_1479C0, A(0), WF_SIZE) { wf_b5170(GM_PASS); }
GM_HLE_VOID(fn_2_1479D0, A(0), WF_SIZE) { wf_b5180(GM_PASS); }
GM_HLE_VOID(fn_2_147A10, A(0), WF_SIZE) { wf_b51c0(GM_PASS); }
GM_HLE_VOID(fn_2_147AF0, A(0), WF_SIZE) { wf_initializeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_147B00, A(0), WF_SIZE) { wf_finalizeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_147B10, A(0), WF_SIZE) { wf_executeState_Waki(GM_PASS); }
GM_HLE_INT (fn_2_147B90, A(0), WF_SIZE) { wf_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_147BF0, A(0), WF_SIZE) { wf_sinit(GM_PASS); }
GM_HLE_INT (fn_2_147E80, A(0), WIA_SIZE) { wia_build(GM_PASS); }
GM_HLE_INT (fn_2_147ED0, A(0), WIA_SIZE) { wia_create(GM_PASS); }
GM_HLE_INT (fn_2_147EF0, A(0), WIA_SIZE) { wia_execute(GM_PASS); }
GM_HLE_INT (fn_2_147F80, A(0), WIA_SIZE) { wia_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_147FE0, A(0), WIA_SIZE) { wia_sinit(GM_PASS); }
GM_HLE_INT (fn_2_148040, A(0), WIAW_SIZE) { wiaw_build(GM_PASS); }
GM_HLE_VOID(fn_2_148090, A(0), WIAW_SIZE) { wiaw_b5840(GM_PASS); }
GM_HLE_INT (fn_2_148140, A(0), WIAW_SIZE) { wiaw_create(GM_PASS); }
GM_HLE_INT (fn_2_1481A0, A(0), WIAW_SIZE) { wiaw_execute(GM_PASS); }
GM_HLE_INT (fn_2_1481D0, A(0), WIAW_SIZE) { wiaw_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_148230, A(0), WIAW_SIZE) { wiaw_sinit(GM_PASS); }
GM_HLE_INT (fn_2_148280, A(0), WK_SIZE) { wk_build(GM_PASS); }
GM_HLE_INT (fn_2_1482E0, A(0), WK_SIZE) { wk_create(GM_PASS); }
GM_HLE_INT (fn_2_148340, A(0), WK_SIZE) { wk_execute(GM_PASS); }
GM_HLE_INT (fn_2_148370, A(0), WK_SIZE) { wk_draw(GM_PASS); }
GM_HLE_VOID(fn_2_148380, A(0), WK_SIZE) { wk_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_148390, A(0), WK_SIZE) { wk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1483A0, A(0), WK_SIZE) { wk_b5b50(GM_PASS); }
GM_HLE_VOID(fn_2_1483F0, A(0), WK_SIZE) { wk_b5ba0(GM_PASS); }
GM_HLE_INT (fn_2_1484B0, A(0), WK_SIZE) { wk_b5c60(GM_PASS); }
GM_HLE_INT (fn_2_1485C0, A(0), WK_SIZE) { wk_b5d70(GM_PASS); }
GM_HLE_INT (fn_2_148630, A(0), WK_SIZE) { wk_b5de0(GM_PASS); }
GM_HLE_INT (fn_2_148720, A(0), WK_SIZE) { wk_dtor(GM_PASS); }
GM_HLE_INT (fn_2_148780, A(0), WAK_SIZE) { wak_build(GM_PASS); }
GM_HLE_INT (fn_2_1487D0, A(0), WAK_SIZE) { wak_create(GM_PASS); }
GM_HLE_INT (fn_2_148850, A(0), WAK_SIZE) { wak_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1488A0, A(0), WAK_SIZE) { wak_b6050(GM_PASS); }
GM_HLE_INT (fn_2_148930, A(0), WAK_SIZE) { wak_b60e0(GM_PASS); }
GM_HLE_VOID(fn_2_148A00, A(0), WAK_SIZE) { wak_b61b0(GM_PASS); }
GM_HLE_VOID(fn_2_148C10, A(0), WAK_SIZE) { wak_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_148C20, A(0), WAK_SIZE) { wak_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_148C30, A(0), WAK_SIZE) { wak_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_148D70, A(0), WAK_SIZE) { wak_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_148DD0, A(0), WAK_SIZE) { wak_sinit(GM_PASS); }
GM_HLE_INT (fn_2_149060, A(0), WKF_SIZE) { wkf_build(GM_PASS); }
GM_HLE_INT (fn_2_1490B0, A(0), WKF_SIZE) { wkf_create(GM_PASS); }
GM_HLE_INT (fn_2_149130, A(0), WKF_SIZE) { wkf_execute(GM_PASS); }
GM_HLE_INT (fn_2_149160, A(0), WKF_SIZE) { wkf_draw(GM_PASS); }
GM_HLE_VOID(fn_2_149170, A(0), WKF_SIZE) { wkf_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_149180, A(0), WKF_SIZE) { wkf_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_149190, A(0), WKF_SIZE) { wkf_b6940(GM_PASS); }
GM_HLE_VOID(fn_2_1491F0, A(0), WKF_SIZE) { wkf_b69a0(GM_PASS); }
GM_HLE_VOID(fn_2_149230, A(0), WKF_SIZE) { wkf_b69e0(GM_PASS); }
GM_HLE_VOID(fn_2_149310, A(0), WKF_SIZE) { wkf_b6ac0(GM_PASS); }
GM_HLE_VOID(fn_2_1493F0, A(0), WKF_SIZE) { wkf_b6ba0(GM_PASS); }
GM_HLE_INT (fn_2_149490, A(0), WKF_SIZE) { wkf_b6c40(GM_PASS); }
GM_HLE_INT (fn_2_149530, A(0), WKF_SIZE) { wkf_b6ce0(GM_PASS); }
GM_HLE_VOID(fn_2_149590, A(0), WKF_SIZE) { wkf_b6d40(GM_PASS); }
GM_HLE_VOID(fn_2_1495C0, A(0), WKF_SIZE) { wkf_b6d70(GM_PASS); }
GM_HLE_VOID(fn_2_1495F0, A(0), WKF_SIZE) { wkf_b6da0(GM_PASS); }
GM_HLE_VOID(fn_2_149630, A(0), WKF_SIZE) { wkf_b6de0(GM_PASS); }
GM_HLE_VOID(fn_2_1497A0, A(0), WKF_SIZE) { wkf_b6f50(GM_PASS); }
GM_HLE_VOID(fn_2_1498B0, A(0), WKF_SIZE) { wkf_b7060(GM_PASS); }
GM_HLE_VOID(fn_2_149AE0, A(0), WKF_SIZE) { wkf_b7290(GM_PASS); }
GM_HLE_VOID(fn_2_149B30, A(0), WKF_SIZE) { wkf_b72e0(GM_PASS); }
GM_HLE_INT (fn_2_149BE0, A(0), WKF_SIZE) { wkf_b7390(GM_PASS); }
GM_HLE_INT (fn_2_149CC0, A(0), WKF_SIZE) { wkf_b7470(GM_PASS); }
GM_HLE_INT (fn_2_149D70, A(0), WKF_SIZE) { wkf_b7520(GM_PASS); }
GM_HLE_VOID(fn_2_149E20, A(0), WKF_SIZE) { wkf_initializeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_149E30, A(0), WKF_SIZE) { wkf_finalizeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_149E40, A(0), WKF_SIZE) { wkf_executeState_Waki(GM_PASS); }
GM_HLE_INT (fn_2_149F20, A(0), WKF_SIZE) { wkf_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_149F80, A(0), WKF_SIZE) { wkf_sinit(GM_PASS); }
GM_HLE_INT (fn_2_14A210, A(0), WAKF_SIZE) { wakf_build(GM_PASS); }
GM_HLE_INT (fn_2_14A260, A(0), WAKF_SIZE) { wakf_b7a10(GM_PASS); }
GM_HLE_INT (fn_2_14A270, A(0), WAKF_SIZE) { wakf_b7a20(GM_PASS); }
GM_HLE_INT (fn_2_14A280, A(0), WAKF_SIZE) { wakf_create(GM_PASS); }
GM_HLE_VOID(fn_2_14A350, A(0), WAKF_SIZE) { wakf_execute(GM_PASS); }
GM_HLE_INT (fn_2_14A3A0, A(0), WAKF_SIZE) { wakf_draw(GM_PASS); }
GM_HLE_VOID(fn_2_14A3B0, A(0), WAKF_SIZE) { wakf_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_14A3C0, A(0), WAKF_SIZE) { wakf_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_14A3D0, A(0), WAKF_SIZE) { wakf_b7b80(GM_PASS); }
GM_HLE_VOID(fn_2_14A4D0, A(0), WAKF_SIZE) { wakf_b7c80(GM_PASS); }
GM_HLE_VOID(fn_2_14A4E0, A(0), WAKF_SIZE) { wakf_b7c90(GM_PASS); }
GM_HLE_VOID(fn_2_14A770, A(0), WAKF_SIZE) { wakf_noop_b7f20(GM_PASS); }
GM_HLE_VOID(fn_2_14A780, A(0), WAKF_SIZE) { wakf_b7f30(GM_PASS); }
GM_HLE_VOID(fn_2_14ABE0, A(0), WAKF_SIZE) { wakf_b8390(GM_PASS); }
GM_HLE_VOID(fn_2_14AE80, A(0), WAKF_SIZE) { wakf_noop_b8630(GM_PASS); }
GM_HLE_INT (fn_2_14AE90, A(0), WAKF_SIZE) { wakf_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_14AEF0, A(0), WAKF_SIZE) { wakf_sinit(GM_PASS); }
GM_HLE_INT (fn_2_14B470, A(0), WP_SIZE) { wp_build(GM_PASS); }
GM_HLE_INT (fn_2_14B4C0, A(0), WP_SIZE) { wp_create(GM_PASS); }
GM_HLE_INT (fn_2_14B510, A(0), WP_SIZE) { wp_execute(GM_PASS); }
GM_HLE_INT (fn_2_14B620, A(0), WP_SIZE) { wp_draw(GM_PASS); }
GM_HLE_VOID(fn_2_14B630, A(0), WP_SIZE) { wp_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_14B640, A(0), WP_SIZE) { wp_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_14B650, A(0), WP_SIZE) { wp_b8e00(GM_PASS); }
GM_HLE_VOID(fn_2_14B760, A(0), WP_SIZE) { wp_b8f10(GM_PASS); }
GM_HLE_VOID(fn_2_14B7B0, A(0), WP_SIZE) { wp_b8f60(GM_PASS); }
GM_HLE_INT (fn_2_14B8F0, A(0), WP_SIZE) { wp_b90a0(GM_PASS); }
GM_HLE_VOID(fn_2_14B970, A(0), WP_SIZE) { wp_initializeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_14B980, A(0), WP_SIZE) { wp_finalizeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_14B990, A(0), WP_SIZE) { wp_executeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_14B9A0, A(0), WP_SIZE) { wp_initializeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_14B9D0, A(0), WP_SIZE) { wp_finalizeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_14B9E0, A(0), WP_SIZE) { wp_executeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_2_14BAE0, A(0), WP_SIZE) { wp_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_14BAF0, A(0), WP_SIZE) { wp_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_14BB00, A(0), WP_SIZE) { wp_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_14BB28, A(0), WP_SIZE) { wp_noop_b92d8(GM_PASS); }
GM_HLE_INT (fn_2_14BB30, A(0), WP_SIZE) { wp_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_14BB90, A(0), WP_SIZE) { wp_sinit(GM_PASS); }
GM_HLE_INT (fn_2_14BF90, A(0), WAP_SIZE) { wap_build(GM_PASS); }
GM_HLE_INT (fn_2_14BFE0, A(0), WAP_SIZE) { wap_create(GM_PASS); }
GM_HLE_INT (fn_2_14C080, A(0), WAP_SIZE) { wap_execute(GM_PASS); }
GM_HLE_VOID(fn_2_14C0D0, A(0), WAP_SIZE) { wap_b9880(GM_PASS); }
GM_HLE_INT (fn_2_14C160, A(0), WAP_SIZE) { wap_b9910(GM_PASS); }
GM_HLE_INT (fn_2_14C230, A(0), WAP_SIZE) { wap_b99e0(GM_PASS); }
GM_HLE_VOID(fn_2_14C2B0, A(0), WAP_SIZE) { wap_b9a60(GM_PASS); }
GM_HLE_VOID(fn_2_14C420, A(0), WAP_SIZE) { wap_b9bd0(GM_PASS); }
GM_HLE_VOID(fn_2_14C870, A(0), WAP_SIZE) { wap_ba020(GM_PASS); }
GM_HLE_VOID(fn_2_14C920, A(0), WAP_SIZE) { wap_initializeState_NormalWaki(GM_PASS); }
GM_HLE_VOID(fn_2_14C940, A(0), WAP_SIZE) { wap_finalizeState_NormalWaki(GM_PASS); }
GM_HLE_VOID(fn_2_14C950, A(0), WAP_SIZE) { wap_executeState_NormalWaki(GM_PASS); }
GM_HLE_VOID(fn_2_14CA40, A(0), WAP_SIZE) { wap_initializeState_SearchWaki(GM_PASS); }
GM_HLE_VOID(fn_2_14CA70, A(0), WAP_SIZE) { wap_finalizeState_SearchWaki(GM_PASS); }
GM_HLE_VOID(fn_2_14CA80, A(0), WAP_SIZE) { wap_executeState_SearchWaki(GM_PASS); }
GM_HLE_INT (fn_2_14CD00, A(0), WAP_SIZE) { wap_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_14CD60, A(0), WAP_SIZE) { wap_sinit(GM_PASS); }
GM_HLE_INT (fn_2_14D0A0, A(0), WSM_SIZE) { wsm_build(GM_PASS); }
GM_HLE_INT (fn_2_14D0F0, A(0), WSM_SIZE) { wsm_create(GM_PASS); }
GM_HLE_INT (fn_2_14D140, A(0), WSM_SIZE) { wsm_execute(GM_PASS); }
GM_HLE_INT (fn_2_14D190, A(0), WSM_SIZE) { wsm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_14D1A0, A(0), WSM_SIZE) { wsm_playSound_a950(GM_PASS); }
GM_HLE_VOID(fn_2_14D260, A(0), WSM_SIZE) { wsm_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_14D270, A(0), WSM_SIZE) { wsm_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_14D280, A(0), WSM_SIZE) { wsm_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_14D290, A(0), WSM_SIZE) { wsm_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_14D2F0, A(0), WSM_SIZE) { wsm_sinit(GM_PASS); }
GM_HLE_INT (fn_2_14D580, A(0), WSP_SIZE) { wsp_build(GM_PASS); }
GM_HLE_INT (fn_2_14D5D0, A(0), WSP_SIZE) { wsp_create(GM_PASS); }
GM_HLE_INT (fn_2_14D650, A(0), WSP_SIZE) { wsp_execute(GM_PASS); }
GM_HLE_INT (fn_2_14D6D0, A(0), WSP_SIZE) { wsp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_14D730, A(0), WT_SIZE) { wt_build(GM_PASS); }
GM_HLE_INT (fn_2_14D780, A(0), WT_SIZE) { wt_create(GM_PASS); }
GM_HLE_INT (fn_2_14D7D0, A(0), WT_SIZE) { wt_execute(GM_PASS); }
GM_HLE_VOID(fn_2_14D820, A(0), WT_SIZE) { wt_bafd0(GM_PASS); }
GM_HLE_VOID(fn_2_14D8B0, A(0), WT_SIZE) { wt_bb060(GM_PASS); }
GM_HLE_INT (fn_2_14D8E0, A(0), WT_SIZE) { wt_bb090(GM_PASS); }
GM_HLE_INT (fn_2_14D9B0, A(0), WT_SIZE) { wt_bb160(GM_PASS); }
GM_HLE_VOID(fn_2_14D9F0, A(0), WT_SIZE) { wt_bb1a0(GM_PASS); }
GM_HLE_VOID(fn_2_14DA10, A(0), WT_SIZE) { wt_bb1c0(GM_PASS); }
GM_HLE_VOID(fn_2_14DA80, A(0), WT_SIZE) { wt_bb230(GM_PASS); }
GM_HLE_VOID(fn_2_14DBF0, A(0), WT_SIZE) { wt_initializeState_NormalWaki(GM_PASS); }
GM_HLE_VOID(fn_2_14DC00, A(0), WT_SIZE) { wt_finalizeState_NormalWaki(GM_PASS); }
GM_HLE_VOID(fn_2_14DC10, A(0), WT_SIZE) { wt_executeState_NormalWaki(GM_PASS); }
GM_HLE_INT (fn_2_14DD10, A(0), WT_SIZE) { wt_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_14DD70, A(0), WT_SIZE) { wt_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj17)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-17.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O17_SCRATCH          0x80380000u
#define O17_SCRATCH_LEN      0x2000
#define O17_S_PTR            (O17_SCRATCH + 0x1FF0)
#define O17_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O17_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O17_LOWMEM_LEN       0x20000
static const gm_test_t o17_tests[] = {
    GM_TEST(fn_2_13EF60, 0, ""), GM_TEST(fn_2_13F050, 0, ""), GM_TEST(fn_2_13F060, 0, ""), GM_TEST(fn_2_13F250, 0, "ii"),
    GM_TEST(fn_2_13F4C0, 0, ""), GM_TEST(fn_2_13F580, 0, ""), GM_TEST(fn_2_140E00, 0, "P"), GM_TEST(fn_2_142190, 0, ""),
    GM_TEST(fn_2_1421A0, 0, ""), GM_TEST(fn_2_1421C4, 0, ""), GM_TEST(fn_2_1424C0, 0, ""), GM_TEST(fn_2_1424D0, 0, ""),
    GM_TEST(fn_2_142890, 0, ""), GM_TEST(fn_2_142F60, 0, "i"), GM_TEST(fn_2_142F80, 0, ""), GM_TEST(fn_2_142F90, 0, ""),
    GM_TEST(fn_2_142FA0, 0, ""), GM_TEST(fn_2_1438E0, 0, ""), GM_TEST(fn_2_1438F0, 0, ""), GM_TEST(fn_2_143A60, 0, ""),
    GM_TEST(fn_2_143A70, 0, ""), GM_TEST(fn_2_143E90, 0, ""), GM_TEST(fn_2_143EA0, 0, ""), GM_TEST(fn_2_143F40, 0, "i"),
    GM_TEST(fn_2_143F60, 0, ""), GM_TEST(fn_2_1441F0, 0, ""), GM_TEST(fn_2_1443E0, 0, ""), GM_TEST(fn_2_1446F0, 0, ""),
    GM_TEST(fn_2_144700, 0, ""), GM_TEST(fn_2_144AF0, 0, ""), GM_TEST(fn_2_144E90, 0, "ii"), GM_TEST(fn_2_145010, 0, ""),
    GM_TEST(fn_2_145020, 0, ""), GM_TEST(fn_2_1462B0, 0, ""), GM_TEST(fn_2_1462C0, 0, ""), GM_TEST(fn_2_1462D0, 0, ""),
    GM_TEST(fn_2_1463F0, 0, "iP"), GM_TEST(fn_2_1470C0, 0, "i"), GM_TEST(fn_2_1470D0, 0, ""), GM_TEST(fn_2_1470E0, 0, ""),
    GM_TEST(fn_2_147130, 0, ""), GM_TEST(fn_2_1471D0, 0, ""), GM_TEST(fn_2_1471E0, 0, ""), GM_TEST(fn_2_1477F0, 0, ""),
    GM_TEST(fn_2_147800, 0, ""), GM_TEST(fn_2_147810, 0, ""), GM_TEST(fn_2_147960, 0, "P"), GM_TEST(fn_2_1479C0, 0, ""),
    GM_TEST(fn_2_1479D0, 0, "i"), GM_TEST(fn_2_147B00, 0, ""), GM_TEST(fn_2_147ED0, 0, "i"), GM_TEST(fn_2_148370, 0, ""),
    GM_TEST(fn_2_148380, 0, ""), GM_TEST(fn_2_148390, 0, ""), GM_TEST(fn_2_148C20, 0, ""), GM_TEST(fn_2_149160, 0, ""),
    GM_TEST(fn_2_149170, 0, ""), GM_TEST(fn_2_149180, 0, ""), GM_TEST(fn_2_149530, 0, "P"), GM_TEST(fn_2_149590, 0, "ii"),
    GM_TEST(fn_2_1495C0, 0, ""), GM_TEST(fn_2_1495F0, 0, "i"), GM_TEST(fn_2_149E30, 0, ""), GM_TEST(fn_2_14A260, 0, ""),
    GM_TEST(fn_2_14A270, 0, ""), GM_TEST(fn_2_14A3A0, 0, ""), GM_TEST(fn_2_14A3B0, 0, ""), GM_TEST(fn_2_14A3C0, 0, ""),
    GM_TEST(fn_2_14A4D0, 0, ""), GM_TEST(fn_2_14A770, 0, ""), GM_TEST(fn_2_14AE80, 0, ""), GM_TEST(fn_2_14B620, 0, ""),
    GM_TEST(fn_2_14B630, 0, ""), GM_TEST(fn_2_14B640, 0, ""), GM_TEST(fn_2_14B970, 0, ""), GM_TEST(fn_2_14B980, 0, ""),
    GM_TEST(fn_2_14B990, 0, ""), GM_TEST(fn_2_14B9A0, 0, "ii"), GM_TEST(fn_2_14B9D0, 0, ""), GM_TEST(fn_2_14BAE0, 0, ""),
    GM_TEST(fn_2_14BAF0, 0, ""), GM_TEST(fn_2_14BB28, 0, ""), GM_TEST(fn_2_14C940, 0, ""), GM_TEST(fn_2_14CA70, 0, ""),
    GM_TEST(fn_2_14D190, 0, ""), GM_TEST(fn_2_14D260, 0, ""), GM_TEST(fn_2_14D270, 0, ""), GM_TEST(fn_2_14D5D0, 0, "Pi"),
    GM_TEST(fn_2_14D8B0, 0, "i"), GM_TEST(fn_2_14D9F0, 0, "i"), GM_TEST(fn_2_14DBF0, 0, ""), GM_TEST(fn_2_14DC00, 0, ""),
};
static void o17_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O17_SCRATCH_LEN; a += 4)
        gm_set_u32(O17_SCRATCH + a, gm_rand() % 2 ? O17_SCRATCH + (gm_rand() % O17_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o17_arg(char k) {
    if (k == 'P') return O17_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o17_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj17")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O17_SCRATCH, O17_SCRATCH_LEN, O17_LOWMEM, O17_LOWMEM_LEN };
    const gm_selftest_t t = { "obj17", o17_tests, (int)(sizeof o17_tests / sizeof *o17_tests), 300, r, 2, o17_randomize, o17_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
