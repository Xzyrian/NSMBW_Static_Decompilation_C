/* gm_boss_02.c - d_en_bossNP's boss units (linked 0x80B26A30-0x80B34EEF), the profiles built at
 * 0x80B26A30-0x80B32580: daEnBossCastleLudwig_c (EN_BOSS_CASTLE_LUDWIG), daEnBossCastleMorton_c
 * (EN_BOSS_CASTLE_MORTON), daEnBossCastleRoy_c (EN_BOSS_CASTLE_ROY), daEnBossCastleWendy_c
 * (EN_BOSS_CASTLE_WENDY): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_boss-02.md). Functions that were in gm_eb_boss.c (the module's transliteration) or
 * recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register; the virtuals by their
 * vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's from its d_enemy.hpp); the
 * rest by use (a name whose comment starts "probably" is a reading of its calls and fields, not of
 * every branch; "not read further" lists what a function calls and reads). Not here: the StateID
 * template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define EBCL_SIZE           4840        /* daEnBossCastleLudwig_c */
#define EBCM_SIZE           4112        /* daEnBossCastleMorton_c */
#define EBCR_SIZE           4376        /* daEnBossCastleRoy_c */
#define EBCW_SIZE           4048        /* daEnBossCastleWendy_c */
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
#define AC_VISIBLE          292         /* dBaseActor_c: bool mVisible (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_80350068          0x80350068u /* (by use) */
#define D_803576F4          0x803576F4u /* (by use) */
#define D_80358144          0x80358144u /* (by use) */
#define D_803581C4          0x803581C4u /* (by use) */
#define D_80358244          0x80358244u /* (by use) */
#define D_80358284          0x80358284u /* (by use) */
#define D_803582C4          0x803582C4u /* (by use) */
#define D_80358384          0x80358384u /* (by use) */
#define D_803583C4          0x803583C4u /* (by use) */
#define D_80358404          0x80358404u /* (by use) */
#define D_80358484          0x80358484u /* (by use) */
#define D_80358544          0x80358544u /* (by use) */
#define D_80358584          0x80358584u /* (by use) */
#define D_803585C4          0x803585C4u /* (by use) */
#define D_803586C4          0x803586C4u /* (by use) */
#define D_80358704          0x80358704u /* (by use) */
#define D_80358744          0x80358744u /* (by use) */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8093A338          0x8093A338u /* (by use) */
#define D_80999CAC          0x80999CACu /* (by use) */
#define D_8099DB08          0x8099DB08u /* (by use) */
#define D_8099DB48          0x8099DB48u /* (by use) */
#define D_8099DB88          0x8099DB88u /* (by use) */
#define D_8099DBC8          0x8099DBC8u /* (by use) */
#define D_8099DC08          0x8099DC08u /* (by use) */
#define D_8099DE38          0x8099DE38u /* (by use) */
#define D_8099DF08          0x8099DF08u /* (by use) */
#define D_8099DF14          0x8099DF14u /* (by use) */
#define D_8099DF28          0x8099DF28u /* (by use) */
#define D_8099DF68          0x8099DF68u /* (by use) */
#define D_80B1CF10          0x80B1CF10u /* (by use) */
#define D_80B215E0          0x80B215E0u /* (by use) */
#define D_80B21620          0x80B21620u /* (by use) */
#define EBCL_BSS_A3E8       0x80B8A3E8u /* (daEnBossCastleLudwig_c's bss, by use) */
#define EBCL_BSS_D14C       0x80B8D14Cu /* (daEnBossCastleLudwig_c's bss, by use) */
#define EBCL_BSS_D18C       0x80B8D18Cu /* (daEnBossCastleLudwig_c's bss, by use) */
#define EBCL_BSS_D34C       0x80B8D34Cu /* (daEnBossCastleLudwig_c's bss, by use) */
#define EBCL_BSS_D3CC       0x80B8D3CCu /* (daEnBossCastleLudwig_c's bss, by use) */
#define EBCL_BSS_D40C       0x80B8D40Cu /* (daEnBossCastleLudwig_c's bss, by use) */
#define EBCL_BSS_D44C       0x80B8D44Cu /* (daEnBossCastleLudwig_c's bss, by use) */
#define EBCL_DATA_4028      0x80B84028u /* (daEnBossCastleLudwig_c's data, by use) */
#define EBCL_DATA_46D8      0x80B846D8u /* (daEnBossCastleLudwig_c's data, by use) */
#define EBCL_DATA_8198      0x80B78198u /* (daEnBossCastleLudwig_c's data, by use) */
#define EBCL_DATA_82A4      0x80B782A4u /* (daEnBossCastleLudwig_c's data, by use) */
#define EBCL_DATA_82B8      0x80B782B8u /* (daEnBossCastleLudwig_c's data, by use) */
#define EBCL_DATA_82C4      0x80B782C4u /* (daEnBossCastleLudwig_c's data, by use) */
#define EBCL_DATA_897C      0x80B7897Cu /* (daEnBossCastleLudwig_c's data, by use) */
#define EBCL_DATA_8988      0x80B78988u /* (daEnBossCastleLudwig_c's data, by use) */
#define EBCL_DATA_8EA0      0x80B78EA0u /* (daEnBossCastleLudwig_c's data, by use) */
#define EBCL_DATA_8ED4      0x80B78ED4u /* (daEnBossCastleLudwig_c's data, by use) */
#define EBCL_PROFILE        0x80B78188u /* the profile EN_BOSS_CASTLE_LUDWIG (its build first) and the unit's data after it */
#define EBCL_RO_3DC0        0x80B73DC0u /* (daEnBossCastleLudwig_c's rodata, by use) */
#define EBCL_SID_AIRSTOMP   0x80B8A474u /* daEnBossCastleLudwig_c StateID_AirStomp (sFStateID_c, its static init) */
#define EBCL_SID_AIRSTRUGGLE 0x80B8A438u /* daEnBossCastleLudwig_c StateID_AirStruggle (sFStateID_c, its static init) */
#define EBCL_SID_ATTACK     0x80B8A734u /* daEnBossCastleLudwig_c StateID_Attack (sFStateID_c, its static init) */
#define EBCL_SID_DEMOAWAKEEND 0x80B8A6B8u /* daEnBossCastleLudwig_c StateID_DemoAwakeEnd (sFStateID_c, its static init) */
#define EBCL_SID_GOUPTOAIRSHIP 0x80B8A4B8u /* daEnBossCastleLudwig_c StateID_GoUpToAirship (sFStateID_c, its static init) */
#define EBCL_SID_REACHATAIRSHIP 0x80B8A4F8u /* daEnBossCastleLudwig_c StateID_ReachAtAirship (sFStateID_c, its static init) */
#define EBCL_SID_SHELLATK_ED 0x80B8A5B8u /* daEnBossCastleLudwig_c StateID_ShellAtk_Ed (sFStateID_c, its static init) */
#define EBCL_VTABLE         0x80B782D0u /* daEnBossCastleLudwig_c's vtable */
#define EBCM_BSS_A770       0x80B8A770u /* (daEnBossCastleMorton_c's bss, by use) */
#define EBCM_BSS_D6D4       0x80B8D6D4u /* (daEnBossCastleMorton_c's bss, by use) */
#define EBCM_BSS_D714       0x80B8D714u /* (daEnBossCastleMorton_c's bss, by use) */
#define EBCM_BSS_D7D4       0x80B8D7D4u /* (daEnBossCastleMorton_c's bss, by use) */
#define EBCM_BSS_D894       0x80B8D894u /* (daEnBossCastleMorton_c's bss, by use) */
#define EBCM_BSS_D8D4       0x80B8D8D4u /* (daEnBossCastleMorton_c's bss, by use) */
#define EBCM_DATA_5948      0x80B85948u /* (daEnBossCastleMorton_c's data, by use) */
#define EBCM_DATA_8F74      0x80B78F74u /* (daEnBossCastleMorton_c's data, by use) */
#define EBCM_DATA_8F88      0x80B78F88u /* (daEnBossCastleMorton_c's data, by use) */
#define EBCM_DATA_8F94      0x80B78F94u /* (daEnBossCastleMorton_c's data, by use) */
#define EBCM_DATA_8FA4      0x80B78FA4u /* (daEnBossCastleMorton_c's data, by use) */
#define EBCM_DATA_9B34      0x80B79B34u /* (daEnBossCastleMorton_c's data, by use) */
#define EBCM_DATA_9B68      0x80B79B68u /* (daEnBossCastleMorton_c's data, by use) */
#define EBCM_PROFILE        0x80B78F08u /* the profile EN_BOSS_CASTLE_MORTON (its build first) and the unit's data after it */
#define EBCM_RO_3EE0        0x80B73EE0u /* (daEnBossCastleMorton_c's rodata, by use) */
#define EBCM_RO_3F50        0x80B73F50u /* (daEnBossCastleMorton_c's rodata, by use) */
#define EBCM_RO_4020        0x80B74020u /* (daEnBossCastleMorton_c's rodata, by use) */
#define EBCM_SID_DEMOAWAKEEND 0x80B8AAC0u /* daEnBossCastleMorton_c StateID_DemoAwakeEnd (sFStateID_c, its static init) */
#define EBCM_SID_FIREHIT    0x80B8A9FCu /* daEnBossCastleMorton_c StateID_FireHit (sFStateID_c, its static init) */
#define EBCM_SID_QUAKE      0x80B8A7C0u /* daEnBossCastleMorton_c StateID_Quake (sFStateID_c, its static init) */
#define EBCM_SID_QUAKEFALL  0x80B8A780u /* daEnBossCastleMorton_c StateID_QuakeFall (sFStateID_c, its static init) */
#define EBCM_SID_SHELLATK   0x80B8A97Cu /* daEnBossCastleMorton_c StateID_ShellAtk (sFStateID_c, its static init) */
#define EBCM_SID_SHELLATKWAIT 0x80B8A940u /* daEnBossCastleMorton_c StateID_ShellAtkWait (sFStateID_c, its static init) */
#define EBCM_SID_SHELLATK_ST 0x80B8A8FCu /* daEnBossCastleMorton_c StateID_ShellAtk_St (sFStateID_c, its static init) */
#define EBCM_SID_STARTWAIT  0x80B8AB00u /* daEnBossCastleMorton_c StateID_StartWait (sFStateID_c, its static init) */
#define EBCM_VTABLE         0x80B78FB0u /* daEnBossCastleMorton_c's vtable */
#define EBCR_BSS_AB30       0x80B8AB30u /* (daEnBossCastleRoy_c's bss, by use) */
#define EBCR_BSS_DB54       0x80B8DB54u /* (daEnBossCastleRoy_c's bss, by use) */
#define EBCR_BSS_DB94       0x80B8DB94u /* (daEnBossCastleRoy_c's bss, by use) */
#define EBCR_BSS_DE14       0x80B8DE14u /* (daEnBossCastleRoy_c's bss, by use) */
#define EBCR_DATA_6360      0x80B86360u /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_69B8      0x80B869B8u /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_9BD0      0x80B79BD0u /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_9C04      0x80B79C04u /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_9C10      0x80B79C10u /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_9C20      0x80B79C20u /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_9C2C      0x80B79C2Cu /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_9C38      0x80B79C38u /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_9C44      0x80B79C44u /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_9C50      0x80B79C50u /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_9C5C      0x80B79C5Cu /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_9C6C      0x80B79C6Cu /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_9C78      0x80B79C78u /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_AAFC      0x80B7AAFCu /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_DATA_AB64      0x80B7AB64u /* (daEnBossCastleRoy_c's data, by use) */
#define EBCR_PROFILE        0x80B79BA0u /* the profile EN_BOSS_CASTLE_ROY (its build first) and the unit's data after it */
#define EBCR_RO_40D0        0x80B740D0u /* (daEnBossCastleRoy_c's rodata, by use) */
#define EBCR_RO_40F0        0x80B740F0u /* (daEnBossCastleRoy_c's rodata, by use) */
#define EBCR_SID_BIGJUMP    0x80B8AC3Cu /* daEnBossCastleRoy_c StateID_BigJump (sFStateID_c, its static init) */
#define EBCR_SID_BIGJUMP_ST 0x80B8ABFCu /* daEnBossCastleRoy_c StateID_BigJump_St (sFStateID_c, its static init) */
#define EBCR_SID_DEMOAWAKE_WAIT 0x80B8ABBCu /* daEnBossCastleRoy_c StateID_DemoAwake_Wait (sFStateID_c, its static init) */
#define EBCR_SID_DROP       0x80B8ADFCu /* daEnBossCastleRoy_c StateID_Drop (sFStateID_c, its static init) */
#define EBCR_SID_ENTER      0x80B8AC7Cu /* daEnBossCastleRoy_c StateID_Enter (sFStateID_c, its static init) */
#define EBCR_SID_EXIT       0x80B8ADBCu /* daEnBossCastleRoy_c StateID_Exit (sFStateID_c, its static init) */
#define EBCR_SID_FEINT      0x80B8AD7Cu /* daEnBossCastleRoy_c StateID_Feint (sFStateID_c, its static init) */
#define EBCR_SID_FIREHIT    0x80B8AFBCu /* daEnBossCastleRoy_c StateID_FireHit (sFStateID_c, its static init) */
#define EBCR_SID_HIDE       0x80B8ACBCu /* daEnBossCastleRoy_c StateID_Hide (sFStateID_c, its static init) */
#define EBCR_SID_LANDON     0x80B8AE3Cu /* daEnBossCastleRoy_c StateID_LandOn (sFStateID_c, its static init) */
#define EBCR_SID_PEEK       0x80B8ACFCu /* daEnBossCastleRoy_c StateID_Peek (sFStateID_c, its static init) */
#define EBCR_SID_PEEK_WAIT  0x80B8AD3Cu /* daEnBossCastleRoy_c StateID_Peek_Wait (sFStateID_c, its static init) */
#define EBCR_SID_SHELLATK   0x80B8AEBCu /* daEnBossCastleRoy_c StateID_ShellAtk (sFStateID_c, its static init) */
#define EBCR_SID_SHELLOUT   0x80B8AF3Cu /* daEnBossCastleRoy_c StateID_ShellOut (sFStateID_c, its static init) */
#define EBCR_VTABLE         0x80B79D18u /* daEnBossCastleRoy_c's vtable */
#define EBCW_BSS_B038       0x80B8B038u /* (daEnBossCastleWendy_c's bss, by use) */
#define EBCW_BSS_DE9C       0x80B8DE9Cu /* (daEnBossCastleWendy_c's bss, by use) */
#define EBCW_BSS_DEDC       0x80B8DEDCu /* (daEnBossCastleWendy_c's bss, by use) */
#define EBCW_BSS_DF5C       0x80B8DF5Cu /* (daEnBossCastleWendy_c's bss, by use) */
#define EBCW_BSS_DF9C       0x80B8DF9Cu /* (daEnBossCastleWendy_c's bss, by use) */
#define EBCW_BSS_DFDC       0x80B8DFDCu /* (daEnBossCastleWendy_c's bss, by use) */
#define EBCW_BSS_E01C       0x80B8E01Cu /* (daEnBossCastleWendy_c's bss, by use) */
#define EBCW_BSS_E21C       0x80B8E21Cu /* (daEnBossCastleWendy_c's bss, by use) */
#define EBCW_BSS_E25C       0x80B8E25Cu /* (daEnBossCastleWendy_c's bss, by use) */
#define EBCW_BSS_E29C       0x80B8E29Cu /* (daEnBossCastleWendy_c's bss, by use) */
#define EBCW_DATA_7298      0x80B77298u /* (daEnBossCastleWendy_c's data, by use) */
#define EBCW_DATA_7594      0x80B87594u /* (daEnBossCastleWendy_c's data, by use) */
#define EBCW_DATA_ABB8      0x80B7ABB8u /* (daEnBossCastleWendy_c's data, by use) */
#define EBCW_DATA_ABD0      0x80B7ABD0u /* (daEnBossCastleWendy_c's data, by use) */
#define EBCW_DATA_ABE0      0x80B7ABE0u /* (daEnBossCastleWendy_c's data, by use) */
#define EBCW_DATA_ABEC      0x80B7ABECu /* (daEnBossCastleWendy_c's data, by use) */
#define EBCW_DATA_ABF4      0x80B7ABF4u /* (daEnBossCastleWendy_c's data, by use) */
#define EBCW_DATA_AC00      0x80B7AC00u /* (daEnBossCastleWendy_c's data, by use) */
#define EBCW_DATA_AC08      0x80B7AC08u /* (daEnBossCastleWendy_c's data, by use) */
#define EBCW_DATA_B2E8      0x80B7B2E8u /* (daEnBossCastleWendy_c's data, by use) */
#define EBCW_DATA_B6BC      0x80B7B6BCu /* (daEnBossCastleWendy_c's data, by use) */
#define EBCW_PROFILE        0x80B7AB78u /* the profile EN_BOSS_CASTLE_WENDY (its build first) and the unit's data after it */
#define EBCW_RO_4198        0x80B74198u /* (daEnBossCastleWendy_c's rodata, by use) */
#define EBCW_SID_DEMOAWAKE_WAIT 0x80B8B0C4u /* daEnBossCastleWendy_c StateID_DemoAwake_Wait (sFStateID_c, its static init) */
#define EBCW_SID_SHELLATK   0x80B8B144u /* daEnBossCastleWendy_c StateID_ShellAtk (sFStateID_c, its static init) */
#define EBCW_VTABLE         0x80B7ACC0u /* daEnBossCastleWendy_c's vtable */
#define FN_EBCL_26BB0       0x80B26BB0u /* ebcl_26bb0 (a function pointer) */
#define FN_EBCL_26C90       0x80B26C90u /* ebcl_26c90 (a function pointer) */
#define FN_EBCL_STATEIF897C_DTOR 0x80B26CB0u /* ebcl_stateIf897C_dtor (a function pointer) */
#define F_0                 0x80B73DD4u /* 0f */
#define F_0_3               0x80B73E24u /* 0.3f */
#define F_0_3FF0            0x80B73FF0u /* 0f */
#define F_0_3_4034          0x80B74034u /* 0.3f */
#define F_0_3_4100          0x80B74100u /* 0.3f */
#define F_0_3_41C8          0x80B741C8u /* 0.3f */
#define F_0_40D0            0x80B740D0u /* 0f */
#define F_0_4198            0x80B74198u /* 0f */
#define F_0_5               0x80B73E28u /* 0.5f */
#define F_0_8               0x80B73F50u /* 0.8f */
#define F_1                 0x80B73E10u /* 1f */
#define F_10                0x80B73E50u /* 10f */
#define F_10_4060           0x80B74060u /* 10f */
#define F_10_41D0           0x80B741D0u /* 10f */
#define F_14                0x80B7405Cu /* 14f */
#define F_15                0x80B73E58u /* 15f */
#define F_15_4058           0x80B74058u /* 15f */
#define F_15_411C           0x80B7411Cu /* 15f */
#define F_16                0x80B741DCu /* 16f */
#define F_17                0x80B73E5Cu /* 17f */
#define F_17_41E0           0x80B741E0u /* 17f */
#define F_1_2               0x80B7AC08u /* 1.2f */
#define F_1_3FEC            0x80B73FECu /* 1f */
#define F_1_40DC            0x80B740DCu /* 1f */
#define F_1_41A4            0x80B741A4u /* 1f */
#define F_1_5               0x80B74030u /* 1.5f */
#define F_2                 0x80B740E0u /* 2f */
#define F_22                0x80B741D8u /* 22f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_3_40282e38        0x80B73E08u /* 3.40282e+38f */
#define F_4                 0x80B73E04u /* 4f */
#define F_4500              0x80B73E2Cu /* 4500f */
#define F_4500_4104         0x80B74104u /* 4500f */
#define F_4500_41CC         0x80B741CCu /* 4500f */
#define F_53                0x80B74054u /* 53f */
#define F_5500              0x80B73DFCu /* 5500f */
#define F_5500_41B0         0x80B741B0u /* 5500f */
#define F_64                0x80B73DF8u /* 64f */
#define F_64_3FBC           0x80B73FBCu /* 64f */
#define F_64_4118           0x80B74118u /* 64f */
#define F_64_41B4           0x80B741B4u /* 64f */
#define F_768               0x80B73DE8u /* 768f */
#define F_8                 0x80B74110u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_9                 0x80B79C78u /* 9f */
#define F_M1                0x80B73E60u /* -1f */
#define F_M100              0x80B73DECu /* -100f */
#define F_M1_4004           0x80B74004u /* -1f */
#define F_M1_4114           0x80B74114u /* -1f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */

/* 0x80B26A30: the profile's build (EN_BOSS_CASTLE_LUDWIG): new daEnBossCastleLudwig_c, its constructor inlined (the vtable 0x80B782D0) */
static void ebcl_build(GM_CTX) {
    I2_FN(0x80B26A30u);
    R(3) = 4840;
    BL(0x80B26A50u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B26A60u, hle_fn_800A88A0);
        R(3) = EBCL_DATA_4028;
        gm_set_u32(R(30) + 96, R(3));
        gm_set_u32(R(30) + 3724, R(30));
        R(6) = EBCL_DATA_46D8;
        R(3) = R(30) + 3780;
        R(4) = FN_EBCL_26BB0;
        gm_set_u32(R(30) + 3772, R(6));
        R(5) = D_80B1CF10;
        R(6) = 296;
        R(7) = 2;
        gm_set_u32(R(30) + 3776, R(30));
        BL(0x80B26AA0u, __construct_array_802DC9A0);
        R(3) = EBCL_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(30) + 4428;
        R(4) = FN_EBCL_26C90;
        R(5) = FN_EBCL_STATEIF897C_DTOR;
        R(6) = 16;
        R(7) = 3;
        BL(0x80B26ACCu, __construct_array_802DC9A0);
        R(6) = R(30) + 4476;
        R(3) = D_80350068;
        gm_set_u32(R(30) + 4488, R(3));
        R(0) = R(6) + 12;
        gm_set_u32(R(30) + 4484, R(0));
        NV_R(31, 0);
        NV_R(29, R(30) + 4540);
        gm_set_u32(R(30) + 4480, R(31));
        R(5) = EBCL_DATA_8988;
        R(4) = EBCL_DATA_897C;
        R(3) = R(29);
        gm_set_u32(R(6) + 16, R(6));
        gm_set_u32(R(30) + 4496, R(31));
        gm_set_u32(R(30) + 4500, R(31));
        gm_set_u32(R(30) + 4476, R(5));
        gm_set_u32(R(30) + 4508, R(31));
        gm_set_u32(R(30) + 4512, R(31));
        gm_set_u32(R(30) + 4504, R(4));
        BL(0x80B26B24u, hle___ct__Q23EGG6EffectFv);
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

/* 0x80B26B70: not read further (by use): calls __dl__FPv */
static void ebcl_26b70(GM_CTX) {
    I2_FN(0x80B26B70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B26B98u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B26BB0: not read further (by use): calls __ct__Q23EGG6EffectFv */
static void ebcl_26bb0(GM_CTX) {
    I2_FN(0x80B26BB0u);
    NV_R(31, R(3));
    BL(0x80B26BC8u, hle___ct__Q23EGG6EffectFv);
    R(0) = 0;
    R(3) = LEVEL_EFFECT_VT;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + AC_ACCEL_Y, R(0));
    gm_set_u32(R(31) + AC_MAX_FALL_SPEED, R(0));
    gm_set_u8(R(31) + AC_ACCEL_F, (uint8_t)R(0));
    gm_set_u8(R(31) + 285, (uint8_t)R(0));
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    gm_set_u32(R(31) + AC_VISIBLE, R(0));
}

/* 0x80B26C10: not read further (by use): calls __destroy_arr, fn_800A8B10, _Z17FreeFromGameHeap1Pv */
static void ebcl_26c10(GM_CTX) {
    I2_FN(0x80B26C10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 296;
        R(4) = D_80B1CF10;
        R(6) = 2;
        R(3) = R(3) + 3780;
        BL(0x80B26C4Cu, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80B26C58u, hle_fn_800A8B10);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B26C68u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B26C90: not read further (by use): no calls */
static void ebcl_26c90(GM_CTX) {
    R(0) = 0;
    R(4) = EBCL_DATA_897C;
    gm_set_u32(R(3) + FB_PARAM, R(0));
    gm_set_u32(R(3) + FB_PROF_NAME, R(0));
    gm_set_u32(R(3) + 0, R(4));
}

/* 0x80B26CB0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80B7897C) (by use) */
static void ebcl_stateIf897C_dtor(GM_CTX) {
    I2_FN(0x80B26CB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B26CDCu, hle_fn_802BE7C0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B26CECu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80B26D10: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80B78988) (by use) */
static void ebcl_stateIf8988_dtor(GM_CTX) {
    I2_FN(0x80B26D10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 12;
            BL(0x80B26D44u, hle_fn_802BE7C0);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80B26D50u, hle_fn_802BE7C0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B26D60u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80B26D80: daEnBossCastleLudwig_c::create (vtable 0x80B782D0 + 0x8) */
static void ebcl_create(GM_CTX) {
    LFS(5, R(3) + AC_POS_X);
    R(4) = EBCL_RO_3DC0;
    LFS(4, R(3) + AC_POS_Y);
    { uint32_t ea_ = (R(4) + 8); FU(1) = ld64(base, ea_); }
    LFS(3, R(3) + 180);
    F(2) = F(1) + F(5);
    LFS(0, R(4) + 16);
    STFS(R(3) + 3736, 5);
    FS(1, F(4) - F(0));
    LFS(0, R(4) + 20);
    F(2) = frsp(F(2));
    STFS(R(3) + 3740, 4);
    STFS(R(3) + 3744, 3);
    STFS(R(3) + 4376, 2);
    STFS(R(3) + 4380, 1);
    STFS(R(3) + 4384, 0);
    hle_fn_80098660(ctx, base); return;
}

/* 0x80B26DD0: not read further (by use): calls fn_4_3D640, ebcl_27050, ebcl_271f0, ebcl_27270; fields + 288, + 3740, + 4424 */
static void ebcl_26dd0(GM_CTX) {
    I2_FN(0x80B26DD0u);
    NV_R(30, EBCL_RO_3DC0);
    NV_R(29, R(3));
    BL(0x80B26DF8u, hle_fn_4_3D640);
    LFS(2, R(30) + 24);
    LFS(0, R(29) + 3740);
    R(4) = 0x80430000u;
    LFS(1, R(30) + 20);
    NV_R(31, EBCL_DATA_8198);
    FS(0, F(2) + F(0));
    R(0) = 0;
    R(3) = R(29);
    STFS(R(29) + 4388, 0);
    R(4) = gm_u32(R(4) - 25088);
    LFS(0, R(4) + 60);
    STFS(R(29) + 4392, 0);
    STFS(R(29) + 4396, 1);
    LFS(0, R(31) + 52);
    STFS(R(29) + 4400, 0);
    gm_set_u8(R(29) + 4404, (uint8_t)R(0));
    STFS(R(29) + 4408, 1);
    STFS(R(29) + 4412, 1);
    STFS(R(29) + 4524, 1);
    STFS(R(29) + 4528, 1);
    STFS(R(29) + 4532, 1);
    gm_set_u8(R(29) + 4536, (uint8_t)R(0));
    BL(0x80B26E58u, hle_fn_4_A600);
    R(3) = R(29);
    BL(0x80B26E60u, hle_fn_4_A7A0);
    R(3) = R(29);
    BL(0x80B26E68u, hle_fn_4_A820);
    R(4) = gm_u32(R(29) + 4424);
    R(3) = 1;
    R(0) = gm_u32(R(29) + AC_PROPERTIES);
    LFS(1, R(4) + 172);
    LFS(0, R(30) + 28);
    R(0) = R(0) & 0xFFFFFFF7u;
    STFS(R(29) + AC_POS_X, 1);
    STFS(R(29) + AC_POS_Z, 0);
    LFS(1, R(31) + 164);
    LFS(0, R(31) + 160);
    STFS(R(29) + 356, 0);
    STFS(R(29) + 360, 1);
    LFS(1, R(31) + 172);
    LFS(0, R(31) + 168);
    STFS(R(29) + 364, 0);
    STFS(R(29) + 368, 1);
    gm_set_u32(R(29) + AC_PROPERTIES, R(0));
}

/* 0x80B26ED0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi ..; fields + 1540 (by use) */
static void ebcl_createModel_6ed0(GM_CTX) {
    I2_FN(0x80B26ED0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EBCL_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 208;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 228;
    R(3) = R(6) + 4;
    BL(0x80B26F0Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1536, R(3));
    R(3) = R(29) + 1536;
    R(4) = R(30) + 228;
    BL(0x80B26F1Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1540;
    R(4) = sp + 36;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B26F40u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1540;
    BL(0x80B26F48u, hle_fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 236;
    BL(0x80B26F54u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    R(3) = R(29) + 1604;
    R(4) = sp + 32;
    R(5) = sp + 28;
    gm_set_u32(sp + 32, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B26F74u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 244;
    BL(0x80B26F80u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1660;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 2;
    BL(0x80B26FA4u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1540);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B26FBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1660;
    R(4) = 0;
    R(5) = 0;
    BL(0x80B26FCCu, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 252;
    BL(0x80B26FD8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1752;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B26FFCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1752;
    BL(0x80B27004u, hle_fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 268;
    BL(0x80B27010u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1816;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B27030u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80B27050: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 4376, + 4380, + 4384, + 4392, + 4416, + 4420, + 4424 */
static void ebcl_27050(GM_CTX) {
    I2_FN(0x80B27050u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(4) = EBCL_RO_3DC0;
    NV_R(27, R(3));
    NV_R(31, EBCL_DATA_8198);
    LFS(2, R(4) + 32);
    LFS(1, R(31) + 4);
    NV_R(29, R(27));
    LFS(0, R(4) + 20);
    NV_R(30, sp + 32);
    FS(2, F(2) * F(1));
    LFS(1, R(4) + 36);
    STFS(sp + 36, 1);
    NV_R(28, 0);
    FU(3) = FU(2) ^ 0x8000000000000000ull;
    STFS(sp + 40, 0);
    STFS(sp + 32, 3);
    STFS(sp + 44, 0);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    STFS(sp + 56, 2);
    STFS(sp + 60, 1);
    STFS(sp + 64, 0);
    for (;;) {
        LFS(3, R(27) + 4384);
        R(5) = sp + 20;
        LFS(1, R(30) + 8);
        R(3) = 255;
        LFS(2, R(27) + 4380);
        R(4) = 0;
        FS(3, F(3) + F(1));
        LFS(0, R(30) + 4);
        LFS(1, R(27) + 4376);
        R(6) = 0;
        FS(2, F(2) + F(0));
        LFS(0, R(30) + 0);
        FS(0, F(1) + F(0));
        STFS(sp + 16, 3);
        R(7) = 0;
        STFS(sp + 12, 2);
        STFS(sp + 8, 0);
        STFS(sp + 20, 0);
        STFS(sp + 24, 2);
        STFS(sp + 28, 3);
        BL(0x80B27114u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        gm_set_u32(R(29) + 4416, R(3));
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 3);
        NV_R(30, R(30) + 12);
        LFS(1, R(27) + 4392);
        NV_R(29, R(29) + 4);
        LFS(0, R(31) + 56);
        FS(0, F(1) + F(0));
        STFS(R(3) + 1880, 0);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(31, 0x809A0000u);
    R(5) = EBCL_DATA_8198;
    R(3) = gm_u32(R(27) + 4416);
    LFS(0, R(5) + 60);
    R(4) = R(31) - 9976;
    STFS(R(3) + 1872, 0);
    R(3) = gm_u32(R(27) + 4420);
    LFS(0, R(5) + 64);
    STFS(R(3) + 1872, 0);
    R(3) = gm_u32(R(27) + 4424);
    LFS(0, R(5) + 68);
    STFS(R(3) + 1872, 0);
    R(3) = gm_u32(R(27) + 4416);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B27184u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(27) + 4420);
    R(4) = R(31) - 9976;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2719Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(27) + 4424);
    R(4) = R(31) - 9976;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B271B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(27) + 4424);
    R(11) = sp + 96;
    R(3) = gm_u32(R(27) + 4416);
    R(0) = R(4) + 1696;
    gm_set_u32(R(3) + 1868, R(0));
    R(4) = gm_u32(R(27) + 4424);
    R(3) = gm_u32(R(27) + 4420);
    R(0) = R(4) + 1696;
    gm_set_u32(R(3) + 1868, R(0));
}

/* 0x80B271F0: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 4376, + 4380, + 4384 */
static void ebcl_271f0(GM_CTX) {
    I2_FN(0x80B271F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80B70000u;
    R(7) = 0x80B70000u;
    R(5) = sp + 8;
    R(6) = 0;
    NV_R(31, R(3));
    LFS(1, R(3) + 4384);
    LFS(0, R(3) + 4380);
    LFS(2, R(3) + 4376);
    STFS(sp + 8, 2);
    LFS(2, F_768);
    R(4) = 0;
    STFS(sp + 12, 0);
    LFS(0, F_M100);
    R(7) = 0;
    STFS(sp + 16, 1);
    LFS(1, R(3) + 4380);
    R(3) = 391;
    FS(1, F(2) + F(1));
    STFS(sp + 16, 0);
    STFS(sp + 12, 1);
    BL(0x80B27254u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    gm_set_u32(R(31) + 4520, R(3));
}

/* 0x80B27270: not read further (by use): calls fn_802BE800, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, fn_2_F52A0, fn_2_F52C0; fields + 4376, + 4380, + 4432, + 4436, + 4440, + 4484, + 4500, + 4524 */
static void ebcl_27270(GM_CTX) {
    I2_FN(0x80B27270u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(31, R(3));
    NV_R(28, EBCL_RO_3DC0);
    LFS(2, R(3) + 4380);
    LFS(1, R(3) + 4376);
    R(0) = R(3) + 4488;
    LFS(0, R(28) + 20);
    R(4) = R(31) + 4428;
    STFS(sp + 8, 1);
    LFS(1, R(28) + 24);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    LFS(0, R(3) + 4380);
    FS(0, F(1) + F(0));
    STFS(R(3) + 4524, 0);
    STFS(R(3) + 4528, 0);
    R(3) = R(0);
    BL(0x80B272E4u, hle_fn_802BE800);
    R(5) = gm_u32(R(31) + 4500);
    R(3) = R(31) + 4488;
    R(4) = R(31) + 4444;
    R(0) = R(5) + 1;
    gm_set_u32(R(31) + 4500, R(0));
    BL(0x80B272FCu, hle_fn_802BE800);
    R(5) = gm_u32(R(31) + 4500);
    R(3) = R(31) + 4488;
    R(4) = R(31) + 4460;
    R(0) = R(5) + 1;
    gm_set_u32(R(31) + 4500, R(0));
    BL(0x80B27314u, hle_fn_802BE800);
    R(3) = gm_u32(R(31) + 4500);
    NV_R(30, R(31) + 4488);
    NV_R(27, gm_u32(R(31) + 4484));
    NV_R(26, 0);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 4500, R(0));
    { uint32_t ea_ = (R(28) + 48); FU(29) = ld64(base, ea_); }
    NV_R(29, 0x43300000u);
    LFS(30, R(28) + 24);
    LFS(31, R(28) + 44);
    for (;;) {
        if (CMPU(R(27), R(30)) == 0) break;
        GM_LOOP();
        R(0) = R(26) - 1;
        LFS(0, R(31) + 4524);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        R(5) = sp + 8;
        R(3) = 392;
        gm_set_u32(sp + 24, R(29));
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        STFS(sp + 16, 31);
        FS(1, F(1) - F(29));
        FS(1, F(30) * F(1));
        FS(0, F(0) + F(1));
        STFS(sp + 12, 0);
        BL(0x80B27384u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        gm_set_u32(R(27) + 12, R(3));
        NV_R(26, R(26) + 1);
        NV_R(27, gm_u32(R(27) + 8));
    }
    LFS(2, R(31) + 4524);
    R(5) = sp + 8;
    LFS(1, R(28) + 24);
    R(3) = 393;
    LFS(0, R(28) + 44);
    R(4) = 0;
    FS(1, F(2) - F(1));
    STFS(sp + 16, 0);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 12, 1);
    BL(0x80B273C8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    gm_set_u32(R(31) + 4516, R(3));
    R(4) = 0;
    BL(0x80B273D4u, hle_fn_2_F52A0);
    R(3) = gm_u32(R(31) + 4440);
    R(4) = 0;
    BL(0x80B273E0u, hle_fn_2_F52C0);
    R(3) = gm_u32(R(31) + 4432);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 4436);
        gm_set_u32(R(3) + 8, R(0));
    }
    R(3) = gm_u32(R(31) + 4436);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 4432);
        gm_set_u32(R(3) + 4, R(0));
    }
    R(5) = gm_u32(R(31) + 4500);
    R(6) = 0;
    R(3) = gm_u32(R(31) + 4484);
    R(4) = R(31) + 4504;
    R(0) = R(5) - 1;
    gm_set_u32(R(31) + 4432, R(6));
    gm_set_u32(R(31) + 4436, R(6));
    gm_set_u32(R(31) + 4500, R(0));
    BL(0x80B2742Cu, hle_fn_802BE800);
    R(3) = gm_u32(R(31) + 4500);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 4500, R(0));
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    R(11) = sp + 64;
}

/* 0x80B27470: probably a sound at a position (startSound / holdSound); calls ebcl_275b0, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__11SndObjctEmyFUlRCQ34nw4r4math4VEC2Ul; fields + 4536 (by use) */
static void ebcl_playSound_7470(GM_CTX) {
    I2_FN(0x80B27470u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80B70000u;
    R(4) = 0x80B70000u;
    R(6) = 0x80B70000u;
    NV_R(26, R(3));
    { uint32_t ea_ = (R(5) + 15856); FU(30) = ld64(base, ea_); }
    NV_R(30, R(26));
    LFS(31, R(4) + 15840);
    NV_R(29, 0);
    LFS(29, R(6) + 15864);
    NV_R(28, 0);
    NV_R(31, 0x43300000u);
    for (;;) {
        R(3) = gm_u32(R(30) + 4416);
        NV_R(27, 0);
        LFS(0, R(3) + 172);
        FS(28, F(0) - F(29));
        for (;;) {
            R(0) = R(27) ^ 0x80000000u;
            R(4) = gm_u32(R(30) + 4416);
            gm_set_u32(sp + 20, R(0));
            R(3) = R(26);
            LFS(0, R(4) + 176);
            gm_set_u32(sp + 16, R(31));
            FS(2, F(31) + F(0));
            { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
            FS(0, F(1) - F(30));
            FS(0, F(31) * F(0));
            FS(1, F(28) + F(0));
            BL(0x80B27510u, hle_fn_4_AB60);
            R(3) = R(29) | R(3);
            NV_R(27, R(27) + 1);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 8);
            NV_R(29, rotl32(R(0), 1) & 0x1u);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(28), 3) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u8(R(26) + 4536);
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(29), 0) != 0) {
            R(3) = sp + 8;
            R(4) = R(26) + 4376;
            BL(0x80B2755Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(26) + 1348;
            R(5) = sp + 8;
            R(4) = 1418;
            R(6) = 0;
            BL(0x80B27570u, hle_startSound__11SndObjctEmyFUlRCQ34nw4r4math4VEC2Ul);
            R(0) = 1;
            gm_set_u8(R(26) + 4536, (uint8_t)R(0));
        }
    }
    R(11) = sp + 48;
}

/* 0x80B275B0: probably an effect created; calls fn_800775A0, placeTile__8BgGmBaseFUsUsii, spawnTile__17dEffectBreakMgr_cFP7Point3dUic; fields + 911 (by use) */
static void ebcl_effect_75b0(GM_CTX) {
    I2_FN(0x80B275B0u);
    gptr sp = gm_frame_sp;
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    R(7) = 1;
    FU(3) = fctiw_bits(F(1), 1);
    FU(0) = fctiw_bits(F(0), 1);
    FU(31) = FU(2);
    FU(30) = FU(1);
    NV_R(31, 0x80430000u);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(3)); }
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 28);
    NV_R(30, R(3));
    R(5) = gm_u32(sp + 36);
    R(4) = R(4) & 0xFFFFu;
    R(3) = gm_u32(R(31) - 25136);
    R(6) = gm_u8(R(30) + 911);
    R(5) = R(5) & 0xFFFFu;
    BL(0x80B27618u, hle_fn_800775A0);
    R(0) = R(3) & 0xFFFFu;
    if (CMPU(R(0), 0x30u) == 0) {
        FU(0) = FU(31) ^ 0x8000000000000000ull;
        R(3) = gm_u32(R(31) - 25136);
        FU(1) = fctiw_bits(F(30), 1);
        R(6) = gm_u8(R(30) + 911);
        R(7) = 0;
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 36);
        R(5) = gm_u32(sp + 28);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x80B27658u, hle_placeTile__8BgGmBaseFUsUsii);
        R(4) = 0x80B70000u;
        R(3) = 0x80430000u;
        LFS(0, F_5500);
        R(4) = sp + 8;
        STFS(sp + 8, 30);
        R(5) = 2;
        R(3) = gm_u32(R(3) - 24856);
        R(6) = 0;
        STFS(sp + 12, 31);
        STFS(sp + 16, 0);
        BL(0x80B27684u, hle_spawnTile__17dEffectBreakMgr_cFP7Point3dUic);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80B276C0: daEnBossCastleLudwig_c::execute (vtable 0x80B782D0 + 0x20) */
static void ebcl_execute(GM_CTX) {
    I2_FN(0x80B276C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B276E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(5) = EBCL_DATA_8198;
    LFS(0, R(31) + 4392);
    R(3) = 1;
    STFS(R(4) + 92, 0);
    R(4) = gm_u32(R(31) + 4416);
    LFS(0, R(5) + 60);
    STFS(R(4) + 1872, 0);
    R(4) = gm_u32(R(31) + 4420);
    LFS(0, R(5) + 64);
    STFS(R(4) + 1872, 0);
}

/* 0x80B27730: daEnBossCastleLudwig_c::postExecute (vtable 0x80B782D0 + 0x28) */
static void ebcl_postExecute(GM_CTX) {
    I2_FN(0x80B27730u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(30, EBCL_BSS_A3E8);
    NV_R(29, EBCL_RO_3DC0);
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B27784u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30) + 652;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B27798u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(25) + 916);
            R(3) = R(25) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B277B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(30) + 208;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B277C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(25) + 916);
                R(3) = R(25) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B277E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(30) + 272;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B277F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    LFS(2, R(25) + 4524);
                    LFS(0, R(25) + 4532);
                    LFS(1, R(25) + 4528);
                    FS(2, F(2) - F(0));
                    LFS(0, R(29) + 20);
                    STFS(R(25) + 4524, 2);
                    FS(1, F(2) - F(1));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = gm_u32(R(25) + 4440);
                        R(4) = gm_u32(R(25) + 4456);
                        R(12) = gm_u32(R(3) + 96);
                        R(12) = gm_u32(R(12) + 644);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B2783Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = gm_u32(R(25) + 4456);
                        R(12) = gm_u32(R(3) + 96);
                        R(12) = gm_u32(R(12) + 640);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B27850u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        LFS(1, R(25) + 4524);
                        LFS(0, R(29) + 24);
                        FS(0, F(1) + F(0));
                        STFS(R(25) + 4524, 0);
                    }
                }
            }
        }
        LFS(1, R(25) + 4380);
        NV_R(31, R(25) + 4488);
        LFS(2, R(25) + 4376);
        NV_R(27, 0);
        LFS(0, R(29) + 64);
        NV_R(30, 0x43300000u);
        NV_R(28, gm_u32(R(25) + 4484));
        STFS(sp + 8, 2);
        { uint32_t ea_ = (R(29) + 48); FU(30) = ld64(base, ea_); }
        STFS(sp + 12, 1);
        LFS(31, R(29) + 24);
        STFS(sp + 16, 0);
        for (;;) {
            if (CMPU(R(28), R(31)) == 0) break;
            GM_LOOP();
            R(0) = R(27) - 1;
            gm_set_u32(sp + 24, R(30));
            R(0) = R(0) ^ 0x80000000u;
            LFS(1, R(25) + 4524);
            gm_set_u32(sp + 28, R(0));
            R(3) = gm_u32(R(28) + 12);
            { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
            LFS(0, sp + 8);
            FS(2, F(2) - F(30));
            STFS(R(3) + 172, 0);
            LFS(0, sp + 16);
            FS(2, F(31) * F(2));
            FS(1, F(1) + F(2));
            STFS(R(3) + 176, 1);
            STFS(R(3) + 180, 0);
            R(3) = gm_u32(R(28) + 12);
            STFS(sp + 12, 1);
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 648);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B278E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(28, gm_u32(R(28) + 8));
            NV_R(27, R(27) + 1);
        }
    }
    R(3) = R(25);
    R(4) = R(26);
    BL(0x80B27904u, hle_fn_800A8D90);
    R(11) = sp + 64;
}

/* 0x80B27930: daEnBossCastleLudwig_c::draw (vtable 0x80B782D0 + 0x2C) */
static void ebcl_draw(GM_CTX) {
    I2_FN(0x80B27930u);
    BL(0x80B27940u, hle_fn_800A8E10);
    R(3) = 1;
}

/* 0x80B27960: daEnBossCastleLudwig_c::deleteReady (vtable 0x80B782D0 + 0x38) */
static void ebcl_deleteReady(GM_CTX) {
    return;
}

/* 0x80B27970: daEnBossCastleLudwig_c::doDelete (vtable 0x80B782D0 + 0x14) */
static void ebcl_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B27980: not read further (by use): calls fn_4_3DEF0 */
static void ebcl_27980(GM_CTX) {
    I2_FN(0x80B27980u);
    NV_R(31, R(3));
    BL(0x80B27998u, hle_fn_4_3DEF0);
    R(3) = EBCL_DATA_8198;
    LFS(1, R(3) + 164);
    LFS(0, R(3) + 160);
    STFS(R(31) + 356, 0);
    STFS(R(31) + 360, 1);
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 168);
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 1);
}

/* 0x80B279E0: not read further (by use): calls fn_4_3DF40 */
static void ebcl_279e0(GM_CTX) {
    I2_FN(0x80B279E0u);
    NV_R(31, R(3));
    BL(0x80B279F8u, hle_fn_4_3DF40);
    R(3) = EBCL_DATA_8198;
    LFS(1, R(3) + 180);
    LFS(0, R(3) + 176);
    STFS(R(31) + 356, 0);
    STFS(R(31) + 360, 1);
    LFS(1, R(3) + 188);
    LFS(0, R(3) + 184);
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 1);
}

/* 0x80B27A40: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 172, + 176 */
static void ebcl_27a40(GM_CTX) {
    I2_FN(0x80B27A40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80B27A5Cu, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 24;
    R(4) = 8;
    BL(0x80B27A6Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80B27A78u, hle_fn_8016F130);
    LFS(3, sp + 12);
    R(3) = EBCL_DATA_8198;
    LFS(1, sp + 8);
    LFS(2, R(3) + 164);
    LFS(0, R(3) + 160);
    FS(3, F(3) + F(2));
    LFS(2, R(31) + AC_POS_Y);
    FS(1, F(1) + F(0));
    LFS(0, R(31) + AC_POS_X);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(31) + 360, 2);
    STFS(R(31) + 356, 0);
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 168);
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 1);
}

/* 0x80B27AE0: not read further (by use): calls ebcl_27e70, fn_2_EEE70; fields + 840 */
static void ebcl_27ae0(GM_CTX) {
    I2_FN(0x80B27AE0u);
    NV_R(31, R(3));
    BL(0x80B27AF8u, hle_fn_4_B420);
    R(4) = gm_u8(R(31) + 840);
    BL(0x80B27B00u, hle_fn_2_EEE70);
    R(0) = 0;
    gm_set_u32(R(31) + 1904, R(0));
}

/* 0x80B27B20: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_2_EEB80; fields + 840, + 1892, + 1908, + 1912, + 1916 */
static void ebcl_27b20(GM_CTX) {
    I2_FN(0x80B27B20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1892);
    BL(0x80B27B3Cu, hle_getPlayer__9daPyMng_cFi);
    R(5) = 0x80B70000u;
    R(4) = 0x80B70000u;
    LFS(0, F_0);
    R(9) = 0;
    LFS(3, F_4);
    R(4) = 16384;
    R(0) = 3;
    gm_set_u32(sp + 20, R(9));
    R(8) = R(3) + 172;
    gm_set_u32(sp + 24, R(9));
    R(7) = EBCL_DATA_8198;
    R(6) = (int16_t)ld16(base, (R(7) + 116));
    R(3) = sp + 8;
    st16(base, sp + 28, R(4));
    R(5) = (int16_t)ld16(base, (R(7) + 114));
    st16(base, sp + 30, R(0));
    LFS(2, R(7) + 120);
    STFS(sp + 32, 0);
    R(4) = (int16_t)ld16(base, (R(7) + 128));
    STFS(sp + 40, 0);
    R(0) = (int16_t)ld16(base, (R(7) + 130));
    st16(base, sp + 36, R(9));
    LFS(1, R(7) + 132);
    st16(base, sp + 38, R(9));
    LFS(0, R(7) + 124);
    STFS(sp + 44, 3);
    gm_set_u32(sp + 48, R(9));
    LFS(3, R(31) + 1908);
    STFS(sp + 8, 3);
    LFS(3, R(31) + 1912);
    STFS(sp + 12, 3);
    LFS(3, R(31) + 1916);
    STFS(sp + 16, 3);
    R(7) = gm_u8(R(31) + 840);
    gm_set_u32(sp + 20, R(7));
    gm_set_u32(sp + 24, R(8));
    st16(base, sp + 28, R(6));
    st16(base, sp + 30, R(5));
    STFS(sp + 32, 2);
    st16(base, sp + 36, R(4));
    st16(base, sp + 38, R(0));
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    gm_set_u32(sp + 48, R(31));
    BL(0x80B27BF4u, hle_fn_2_EEB80);
    gm_set_u32(R(31) + 1904, R(3));
    R(3) = 0;
}

/* 0x80B27C10: not read further (by use): no calls */
static void ebcl_27c10(GM_CTX) {
    R(3) = EBCL_DATA_8198;
    LFS(1, R(3) + 92);
}

/* 0x80B27C20: not read further (by use): no calls; fields + 1528 */
static void ebcl_27c20(GM_CTX) {
    I2_FN(0x80B27C20u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B27C50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B27C6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBCL_DATA_8198;
        R(3) = (int16_t)ld16(base, (R(3) + 84));
    } else {
        R(3) = EBCL_DATA_8198;
        R(3) = (int16_t)ld16(base, (R(3) + 86));
    }
}

/* 0x80B27CC0: not read further (by use): no calls; fields + 1528 */
static void ebcl_27cc0(GM_CTX) {
    I2_FN(0x80B27CC0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B27CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B27D0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBCL_DATA_8198;
        R(3) = (int16_t)ld16(base, (R(3) + 88));
    } else {
        R(3) = EBCL_DATA_8198;
        R(3) = (int16_t)ld16(base, (R(3) + 90));
    }
}

/* 0x80B27D60: not read further (by use): no calls */
static void ebcl_27d60(GM_CTX) {
    R(3) = EBCL_DATA_8198;
    R(3) = (int16_t)ld16(base, (R(3) + 80));
}

/* 0x80B27D70: not read further (by use): no calls */
static void ebcl_27d70(GM_CTX) {
    R(3) = EBCL_DATA_8198;
    R(3) = (int16_t)ld16(base, (R(3) + 82));
}

/* 0x80B27D80: not read further (by use): no calls; fields + 96 */
static void ebcl_27d80(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBCL_BSS_D14C;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B27DA0: not read further (by use): no calls; fields + 4416, + 4420, + 4424 */
static void ebcl_27da0(GM_CTX) {
    R(5) = gm_u32(R(3) + 4416);
    R(4) = 0x80B70000u;
    R(6) = 0x80B70000u;
    LFS(0, F_0);
    LFS(2, R(5) + 172);
    R(0) = 0;
    LFS(3, F_3_40282e38);
    FS(2, F(1) - F(2));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(2) = FU(2) ^ 0x8000000000000000ull;
    }
    cr_fcmp(ctx, 0, F(2), F(3));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        FU(3) = FU(2);
    }
    R(5) = gm_u32(R(3) + 4420);
    LFS(2, R(5) + 172);
    FS(2, F(1) - F(2));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(2) = FU(2) ^ 0x8000000000000000ull;
    }
    cr_fcmp(ctx, 0, F(2), F(3));
    if (CR_BIT(ctx, 0)) {
        R(0) = 1;
        FU(3) = FU(2);
    }
    R(5) = gm_u32(R(3) + 4424);
    LFS(2, R(5) + 172);
    FS(2, F(1) - F(2));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(2) = FU(2) ^ 0x8000000000000000ull;
    }
    cr_fcmp(ctx, 0, F(2), F(3));
    if (CR_BIT(ctx, 0)) {
        R(0) = 2;
    }
    R(3) = R(0);
}

/* 0x80B27E40: not read further (by use): no calls; fields + 4404, + 4408 */
static void ebcl_27e40(GM_CTX) {
    R(0) = gm_u8(R(3) + 4404);
    LFS(1, R(3) + 4408);
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 4416);
    LFS(0, R(4) + 176);
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_Y, 0);
}

/* 0x80B27E70: not read further (by use): calls search__7fBase_cFUi; fields + 1904 */
static void ebcl_27e70(GM_CTX) {
    R(3) = gm_u32(R(3) + 1904);
    hle_search__7fBase_cFUi(ctx, base); return;
}

/* 0x80B27E80: not read further (by use): no calls; fields + 4376, + 4380, + 4384, + 4540 */
static void ebcl_27e80(GM_CTX) {
    I2_FN(0x80B27E80u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = EBCL_DATA_82A4;
    R(6) = sp + 20;
    R(7) = 0;
    NV_R(31, EBCL_DATA_8198);
    R(8) = 0;
    NV_R(30, EBCL_RO_3DC0);
    NV_R(29, R(3));
    LFS(1, R(30) + 32);
    LFS(0, R(31) + 152);
    LFS(2, R(3) + 4380);
    FS(0, F(1) * F(0));
    LFS(1, R(3) + 4384);
    LFS(3, R(3) + 4376);
    STFS(sp + 20, 3);
    FS(0, F(2) + F(0));
    STFS(sp + 28, 1);
    STFS(sp + 24, 0);
    { uint32_t ea_ = R(3) + 4540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B27EFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 80);
    R(3) = R(29) + 4540;
    LFS(1, R(30) + 76);
    R(4) = sp + 8;
    STFS(sp + 8, 1);
    R(5) = 0;
    R(6) = 3;
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(29) + 4540);
    R(12) = gm_u32(R(12) + 116);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B27F30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 4540);
    R(3) = R(29) + 4540;
    LFS(1, R(31) + 148);
    R(4) = 3;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B27F4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B27F70: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96, + 1348 (by use) */
static void ebcl_setAnim_7f70(GM_CTX) {
    I2_FN(0x80B27F70u);
    gptr sp = gm_frame_sp;
    R(4) = EBCL_DATA_82B8;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B27F98u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B27FB0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80B70000u);
    R(3) = R(30) + 1540;
    LFS(1, F_0);
    R(4) = R(30) + 1604;
    BL(0x80B27FC4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1604;
    LFS(1, F_1);
    BL(0x80B27FD4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 15828);
    R(4) = EBCL_DATA_8198;
    R(3) = R(30);
    LFS(1, R(4) + 16);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    LFS(0, R(4) + 20);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(30) + AC_ACCEL_Y, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28010u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1372);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28024u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1223;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28040u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B28060: not read further (by use): no calls */
static void ebcl_28060(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1287;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B28080: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_28080(GM_CTX) {
    return;
}

/* 0x80B28090: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 176, + 236, + 1540, + 4412 */
static void ebcl_28090(GM_CTX) {
    I2_FN(0x80B28090u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B280B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B280C0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B280C8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B280DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0x43300000u;
        R(3) = EBCL_DATA_8198;
        R(4) = 0x80B70000u;
        R(5) = (int16_t)ld16(base, (R(3) + 24));
        R(3) = 0x80B70000u;
        gm_set_u32(sp + 8, R(0));
        R(0) = R(5) ^ 0x80000000u;
        { uint32_t ea_ = (R(4) + 15856); FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 12, R(0));
        LFS(2, R(3) + 15840);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        LFS(0, R(31) + 4412);
        FS(3, F(1) - F(3));
        LFS(1, R(31) + AC_POS_Y);
        FS(2, F(2) * F(3));
        FS(0, F(2) + F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBCL_SID_AIRSTRUGGLE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B28158u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B28170: daEnBossCastleLudwig_c::initializeState_AirStruggle (its StateID's, sinit) */
static void ebcl_initializeState_AirStruggle(GM_CTX) {
    I2_FN(0x80B28170u);
    gptr sp = gm_frame_sp;
    R(4) = EBCL_DATA_82C4;
    NV_R(31, EBCL_RO_3DC0);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B281A0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B281B8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 68);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B281C8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 80);
    R(3) = R(30) + 1604;
    BL(0x80B281D4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = 3;
    BL(0x80B281DCu, hle_fn_800B2ED0);
    R(0) = R(3) & 0xFFu;
    R(0) = (int8_t)R(0);
    gm_set_u8(R(30) + 4404, (uint8_t)R(3));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = EBCL_DATA_8198;
    R(3) = R(30) + R(0);
    LFS(3, R(30) + 4412);
    R(3) = gm_u32(R(3) + 4416);
    LFS(1, R(31) + 20);
    LFS(0, R(3) + 172);
    STFS(R(30) + AC_POS_X, 0);
    LFS(0, R(31) + 96);
    LFS(2, R(4) + 40);
    FS(2, F(3) + F(2));
    STFS(R(30) + AC_POS_Y, 2);
    LFS(2, R(4) + 28);
    FU(2) = FU(2) ^ 0x8000000000000000ull;
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_ACCEL_Y, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
}

/* 0x80B28250: daEnBossCastleLudwig_c::finalizeState_AirStruggle (its StateID's, sinit) */
static void ebcl_finalizeState_AirStruggle(GM_CTX) {
    return;
}

/* 0x80B28260: daEnBossCastleLudwig_c::executeState_AirStruggle (its StateID's, sinit) */
static void ebcl_executeState_AirStruggle(GM_CTX) {
    I2_FN(0x80B28260u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B28288u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B28290u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B28298u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B282ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80B282BCu, hle_fn_800AA620);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B282D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1409;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B282ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + 4412);
    R(3) = EBCL_DATA_8198;
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, R(3) + 32);
    FS(1, F(2) + F(1));
    if (wm_fle(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCL_SID_AIRSTOMP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2832Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B28340: not read further (by use): calls fn_4_3F750; fields + 1348 */
static void ebcl_28340(GM_CTX) {
    I2_FN(0x80B28340u);
    NV_R(31, R(3));
    BL(0x80B28358u, hle_fn_4_3F750);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1224;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28374u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80B70000u;
    LFS(0, F_0);
    R(3) = EBCL_DATA_8198;
    STFS(R(31) + AC_ACCEL_F, 0);
    LFS(0, R(3) + 44);
    STFS(R(31) + AC_SPEED_Y, 0);
    LFS(0, R(3) + 48);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(31) + AC_ACCEL_Y, 0);
}

/* 0x80B283B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_283b0(GM_CTX) {
    return;
}

/* 0x80B283C0: a tail call to fn_4_3F7F0 (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_283c0(GM_CTX) {
    hle_fn_4_3F7F0(ctx, base); return;
}

/* 0x80B283D0: not read further (by use): calls fn_800ACC20; fields + 176, + 4404 */
static void ebcl_283d0(GM_CTX) {
    I2_FN(0x80B283D0u);
    NV_R(31, R(3));
    BL(0x80B283E8u, hle_fn_800ACC20);
    R(0) = gm_u8(R(31) + 4404);
    LFS(1, R(31) + AC_POS_Y);
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 4416);
    LFS(0, R(3) + 176);
    FS(0, F(1) - F(0));
    STFS(R(31) + 4408, 0);
}

/* 0x80B28420: a tail call to fn_800ACD60 (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_28420(GM_CTX) {
    hle_fn_800ACD60(ctx, base); return;
}

/* 0x80B28430: not read further (by use): calls fn_800ACD70, ebcl_27e40 */
static void ebcl_28430(GM_CTX) {
    I2_FN(0x80B28430u);
    NV_R(31, R(3));
    BL(0x80B28448u, hle_fn_800ACD70);
    R(3) = R(31);
    BL(0x80B28450u, hle_fn_4_B3F0);
}

/* 0x80B28470: not read further (by use): calls fn_800AD9D0, ebcl_27da0; fields + 172, + 1280 */
static void ebcl_28470(GM_CTX) {
    I2_FN(0x80B28470u);
    gptr sp = gm_frame_sp;
    NV_R(30, EBCL_DATA_8198);
    NV_R(29, R(3));
    LFS(0, R(30) + 96);
    STFS(sp + 8, 0);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(sp + 12, 0);
    BL(0x80B284A8u, hle_fn_800AD9D0);
    R(3) = 0x80B70000u;
    NV_R(31, 1);
    LFS(0, F_0_3);
    R(3) = R(29);
    gm_set_u32(R(29) + 864, R(31));
    LFS(1, R(29) + AC_POS_X);
    STFS(R(29) + AC_ACCEL_F, 0);
    LFS(0, R(30) + 104);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(29) + AC_ACCEL_Y, 0);
    BL(0x80B284D4u, hle_fn_4_B350);
    R(0) = (int8_t)R(3);
    LFS(0, R(29) + AC_POS_X);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(29) + R(0);
    R(3) = gm_u32(R(3) + 4416);
    LFS(1, R(3) + 172);
    STFS(R(29) + 2756, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        NV_R(31, 0);
    }
    R(4) = rotl32(R(31), 2) & 0x3FCu;
    R(3) = sp + 8;
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    LFS(1, R(3) + R(4));
    LFS(0, R(3) + R(0));
    gm_set_u8(R(29) + 840, (uint8_t)R(31));
    R(3) = EBCL_DATA_8198;
    STFS(R(29) + AC_SPEED_X, 1);
    STFS(R(29) + AC_SPEED_MAX_X, 0);
    LFS(0, R(3) + 108);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(29) + 1280), R(0));
}

/* 0x80B28560: a tail call to dGeomEnable (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_28560(GM_CTX) {
    hle_dGeomEnable(ctx, base); return;
}

/* 0x80B28570: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, fn_2_114540, checkFootEnm__5dBc_cFv; fields + 96, + 172, + 232, + 258, + 260, + 840, + 864, + 1280 */
static void ebcl_28570(GM_CTX) {
    I2_FN(0x80B28570u);
    NV_R(31, R(3));
    LFS(31, R(3) + AC_POS_X);
    BL(0x80B28598u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B285A0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B285A8u, hle_doSpriteMovement);
    LFS(2, R(31) + 2756);
    R(3) = EBCL_DATA_8198;
    LFS(3, R(31) + AC_POS_X);
    LFS(1, R(3) + 100);
    FS(0, F(2) - F(1));
    if (wm_fle(GM_PASS, 3, 0)) {
        LFS(0, R(3) + 96);
        STFS(R(31) + AC_SPEED_MAX_X, 0);
    } else {
        FS(0, F(2) + F(1));
        if (wm_fge(GM_PASS, 3, 0)) {
            LFS(0, R(3) + 96);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(31) + AC_SPEED_MAX_X, 0);
        }
    }
    R(3) = gm_u32(R(31) + 4416);
    BL(0x80B285FCu, hle_fn_2_114540);
    R(3) = 0x80B70000u;
    LFS(2, R(31) + 2756);
    LFS(0, F_0_5);
    LFS(3, R(31) + AC_POS_X);
    FS(1, F(1) * F(0));
    FS(0, F(2) - F(1));
    if (wm_fle(GM_PASS, 3, 0)) {
        STFS(R(31) + AC_POS_X, 0);
    } else {
        FS(0, F(2) + F(1));
        if (wm_fge(GM_PASS, 3, 0)) {
            STFS(R(31) + AC_POS_X, 0);
        }
    }
    R(3) = R(31) + 492;
    BL(0x80B28644u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_X);
    LFS(0, F_0);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = 0;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    }
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B286A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B286BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B286D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 2756);
    NV_R(30, 0);
    cr_fcmp(ctx, 0, F(31), F(1));
    int skip_1 = 0;
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(31) + AC_POS_X);
        if (wm_fge(GM_PASS, 0, 1)) {
            skip_1 = 1;
        }
    }
    int skip_2 = 0;
    if (!skip_1) {
        LFS(1, R(31) + 2756);
        cr_fcmp(ctx, 0, F(31), F(1));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(31) + AC_POS_X);
            if (wm_fle(GM_PASS, 0, 1)) {
                skip_1 = 1;
            }
        }
        if (!skip_1) {
            LFS(1, R(31) + 2756);
            if (wm_fle(GM_PASS, 31, 1)) {
                LFS(0, R(31) + AC_POS_X);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 1)) {
                    skip_1 = 1;
                }
            }
            if (!skip_1) {
                LFS(1, R(31) + 2756);
                if (!wm_fge(GM_PASS, 31, 1)) {
                    skip_2 = 1;
                }
                if (!skip_2) {
                    LFS(0, R(31) + AC_POS_X);
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 0)) {
                        skip_2 = 1;
                    }
                }
            }
        }
    }
    if (!skip_2) {
        R(4) = gm_u32(R(31) + 2760);
        R(3) = R(31);
        NV_R(30, 1);
        R(0) = R(4) - 1;
        gm_set_u32(R(31) + 2760, R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1312);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B28768u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(5) = gm_u8(R(31) + 840);
        R(4) = D_8042C1A0;
        R(0) = 0;
        R(4) = gm_u8(R(4) + R(5));
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
        R(0) = (int8_t)R(4);
        R(0) = ((int32_t)R(0) * (int32_t)R(3));
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            if (CMPS(R(30), 0) != 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EBCL_SID_SHELLATK_ED;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B287E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B28800: not read further (by use): no calls; fields + 232, + 260 */
static void ebcl_28800(GM_CTX) {
    GM_FN(0x80B28800u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0;
    R(5) = 0x80B70000u;
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    R(4) = EBCL_DATA_8198;
    LFS(0, R(3) + AC_SPEED_X);
    R(0) = 0x43300000u;
    R(4) = (int16_t)ld16(base, (R(4) + 112));
    gm_set_u32(sp + 8, R(0));
    FU(0) = FU(0) & ~0x8000000000000000ull;
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) + 15856); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    R(4) = 0x80B70000u;
    F(3) = frsp(F(0));
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    LFS(0, R(4) + 15828);
    FS(1, F(1) - F(2));
    STFS(R(3) + 244, 0);
    FS(0, F(3) / F(1));
    STFS(R(3) + 284, 0);
}

/* 0x80B28860: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_28860(GM_CTX) {
    return;
}

/* 0x80B28870: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 232, + 258, + 284, + 840, + 2752 */
static void ebcl_28870(GM_CTX) {
    I2_FN(0x80B28870u);
    NV_R(31, R(3));
    BL(0x80B28888u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B28890u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B28898u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B288A0u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B288C0u, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = gm_u8(R(31) + 840);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B288F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = R(3) - 96;
    st16(base, (R(31) + 2752), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), 3584) < 0) {
        R(0) = 3584;
        st16(base, (R(31) + 2752), R(0));
    }
    LFS(1, R(31) + AC_SPEED_X);
    LFS(0, R(31) + AC_ACCEL_F);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(31) + 2752));
    F(1) = frsp(F(1));
    R(0) = R(3) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = 0x80B70000u;
        R(3) = R(31);
        LFS(0, F_0);
        R(4) = R(31) + AC_POS_X;
        STFS(R(31) + AC_SPEED_X, 0);
        BL(0x80B28954u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1312);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2896Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(31) + 840);
        R(5) = D_8042C1A0;
        R(0) = gm_u8(R(5) + R(0));
        R(4) = D_803585C4;
        R(0) = (int8_t)R(0);
        R(0) = ((int32_t)R(0) * (int32_t)R(3));
        R(3) = R(31);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B289A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B289C0: a tail call to fn_4_3FA10 (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_289c0(GM_CTX) {
    hle_fn_4_3FA10(ctx, base); return;
}

/* 0x80B289D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_289d0(GM_CTX) {
    return;
}

/* 0x80B289E0: not read further (by use): calls fn_80166280, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA400, ebcl_27e70 ..; fields + 96, + 864, + 1528, + 1540, + 1896, + 1944, + 2764 */
static void ebcl_289e0(GM_CTX) {
    I2_FN(0x80B289E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B28A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1660;
    R(4) = 1;
    BL(0x80B28A18u, hle_fn_80166280);
    R(3) = R(30);
    BL(0x80B28A20u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B28A28u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B28A30u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28A58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80B28A64u, hle_fn_800AA400);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1400);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28A78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1156);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B28B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = R(30);
            R(3) = sp + 8;
            R(12) = gm_u32(R(12) + 1252);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B28B90u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, sp + 8);
            R(3) = R(30);
            STFS(R(30) + 1908, 0);
            LFS(0, sp + 12);
            STFS(R(30) + 1912, 0);
            LFS(0, sp + 16);
            STFS(R(30) + 1916, 0);
            BL(0x80B28BB0u, hle_fn_4_B420);
            R(4) = R(30) + 1908;
            BL(0x80B28BB8u, hle_fn_2_EED00);
            R(3) = gm_u32(R(30) + 1896);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(30) + 1896, R(0));
            if (!CR_BIT(ctx, 1)) {
                if (CMPS(R(31), 0) != 0) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EBCL_SID_ATTACK;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B28BECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30);
    BL(0x80B28A98u, hle_fn_800AA2A0);
    gm_set_u32(R(30) + 1892, R(3));
    R(3) = R(30);
    BL(0x80B28AA4u, hle_fn_800AB650);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1228);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28AC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1944);
        if (CMPS(R(0), 1) == 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1192);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B28AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (int16_t)R(3);
            gm_set_u32(R(30) + 1896, R(0));
            R(0) = 2;
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1188);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28B1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int16_t)R(3);
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(3));
    R(3) = 0x80B70000u;
    LFS(0, R(30) + 2764);
    gm_set_u32(sp + 24, R(0));
    { uint32_t ea_ = (R(3) + 15856); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(1) / F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    gm_set_u32(R(30) + 1896, R(0));
    R(0) = 2;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B28C10: not read further (by use): calls fn_4_3FCA0, ebcl_27e70, fn_2_EEDD0; fields + 96 */
static void ebcl_28c10(GM_CTX) {
    I2_FN(0x80B28C10u);
    NV_R(31, R(3));
    BL(0x80B28C28u, hle_fn_4_3FCA0);
    R(3) = R(31);
    BL(0x80B28C30u, hle_fn_4_B420);
    BL(0x80B28C34u, hle_fn_2_EEDD0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1420);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28C48u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B28C60: not read further (by use): no calls */
static void ebcl_28c60(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1222;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B28C80: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_28c80(GM_CTX) {
    return;
}

/* 0x80B28C90: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, ebcl_27e70, fn_2_EED00 ..; fields + 96, + 864, + 1540, + 1944 */
static void ebcl_28c90(GM_CTX) {
    I2_FN(0x80B28C90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B28CB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B28CC0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B28CC8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B28CD0u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31) + 1604;
            BL(0x80B28D9Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(31) + 1944);
                { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(31) + 1944, R(0));
                if (CR_BIT(ctx, 1)) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_803582C4;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B28DD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80358384;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B28DF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1156);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28D10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = R(31);
    R(3) = sp + 8;
    R(12) = gm_u32(R(12) + 1252);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28D28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 8);
    R(3) = R(31);
    STFS(R(31) + 1908, 0);
    LFS(0, sp + 12);
    STFS(R(31) + 1912, 0);
    LFS(0, sp + 16);
    STFS(R(31) + 1916, 0);
    BL(0x80B28D48u, hle_fn_4_B420);
    R(4) = R(31) + 1908;
    BL(0x80B28D50u, hle_fn_2_EED00);
    R(3) = R(31);
    BL(0x80B28D58u, hle_fn_800AB700);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1256);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28D74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1660;
    LFS(1, F_0);
    R(4) = 1;
    BL(0x80B28D88u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B28E10: not read further (by use): calls fn_4_40130 */
static void ebcl_28e10(GM_CTX) {
    I2_FN(0x80B28E10u);
    NV_R(31, R(3));
    BL(0x80B28E28u, hle_fn_4_40130);
    R(3) = 0x80B70000u;
    R(0) = 1;
    LFS(0, F_4500);
    STFS(R(31) + AC_POS_Z, 0);
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B28E50: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcl_noop_28e50(GM_CTX) {
    return;
}

/* 0x80B28E60: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 236, + 864, + 1348, + 1540 */
static void ebcl_28e60(GM_CTX) {
    I2_FN(0x80B28E60u);
    NV_R(31, EBCL_RO_3DC0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B28E94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B28E9Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B28EA4u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1356);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B28EB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(30) + 492;
            BL(0x80B28F18u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            LFS(1, R(31) + 80);
            R(12) = gm_u32(R(12) + 1360);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B28F38u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1411;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B28F54u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(30) + 864);
            LFS(1, R(31) + 112);
            LFS(0, R(31) + 116);
            R(0) = R(3) + 1;
            STFS(R(30) + AC_SPEED_Y, 1);
            STFS(R(30) + AC_ACCEL_Y, 0);
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBCL_SID_GOUPTOAIRSHIP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B28F90u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        return;
    }
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 20);
    if (!wm_fle(GM_PASS, 1, 0)) {
        return;
    }
    R(3) = 0x80430000u;
    R(0) = 1;
    R(3) = gm_u32(R(3) - 25280);
    R(3) = gm_u32(R(3) + 24);
    gm_set_u32(R(3) + 980, R(0));
    R(3) = gm_u32(R(30) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B28FB0: daEnBossCastleLudwig_c::initializeState_GoUpToAirship (its StateID's, sinit) */
static void ebcl_initializeState_GoUpToAirship(GM_CTX) {
    I2_FN(0x80B28FB0u);
    R(4) = 0x80B70000u;
    LFS(0, F_0);
    NV_R(31, 0x809A0000u);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(30, R(28));
    STFS(R(3) + 4396, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 4416);
        R(4) = R(31) - 9784;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B29000u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 3) >= 0) break;
        GM_LOOP();
    }
    R(0) = 1;
    gm_set_u32(R(28) + 864, R(0));
}

/* 0x80B29040: daEnBossCastleLudwig_c::finalizeState_GoUpToAirship (its StateID's, sinit) */
static void ebcl_finalizeState_GoUpToAirship(GM_CTX) {
    return;
}

/* 0x80B29050: daEnBossCastleLudwig_c::executeState_GoUpToAirship (its StateID's, sinit) */
static void ebcl_executeState_GoUpToAirship(GM_CTX) {
    I2_FN(0x80B29050u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EBCL_RO_3DC0);
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2909Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B290A4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B290ACu, hle_doSpriteMovement);
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(2, R(31) + 4524);
            LFS(0, R(31) + 4532);
            LFS(1, R(31) + 4528);
            FS(2, F(2) - F(0));
            LFS(0, R(30) + 20);
            STFS(R(31) + 4524, 2);
            FS(1, F(2) - F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
            LFS(0, R(30) + 24);
            R(4) = 0;
            R(3) = gm_u32(R(31) + 4520);
            FS(0, F(0) + F(2));
            STFS(R(3) + 176, 0);
            LFS(0, R(31) + 4532);
            STFS(R(31) + 4396, 0);
            R(3) = gm_u32(R(31) + 4472);
            BL(0x80B291ACu, hle_fn_2_F52C0);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            LFS(1, R(31) + 4528);
            R(4) = 0x80430000u;
            LFS(0, R(30) + 120);
            R(3) = gm_u32(R(31) + 4520);
            FS(31, F(1) - F(0));
            LFS(3, R(30) + 56);
            LFS(0, R(3) + 176);
            R(4) = gm_u32(R(4) - 25280);
            FS(2, F(0) - F(31));
            LFS(1, R(30) + 124);
            FS(30, F(3) + F(31));
            LFS(0, R(31) + 4396);
            LFS(3, R(31) + 4532);
            FS(1, F(2) / F(1));
            NV_R(28, gm_u32(R(4) + 24));
            STFS(R(31) + 4400, 1);
            FS(0, F(0) + F(1));
            cr_fcmp(ctx, 0, F(0), F(3));
            if (CR_BIT(ctx, 1)) {
                FU(0) = FU(3);
            }
            STFS(R(31) + 4396, 0);
            F(0) = frsp(F(0));
            R(3) = gm_u32(R(31) + 4520);
            LFS(1, R(3) + 176);
            FS(0, F(1) - F(0));
            STFS(R(3) + 176, 0);
            LFS(1, R(31) + 4524);
            LFS(0, R(31) + 4396);
            R(3) = gm_u32(R(31) + 4520);
            FS(0, F(1) - F(0));
            STFS(R(31) + 4524, 0);
            BL(0x80B2923Cu, hle_fn_2_142F60);
            R(3) = R(28);
            BL(0x80B29244u, hle_fn_2_6D980);
            R(3) = gm_u32(R(31) + 4520);
            LFS(0, R(3) + 176);
            if (wm_fle(GM_PASS, 0, 30)) {
                R(0) = 1;
                gm_set_u32(R(28) + 1116, R(0));
            }
            R(3) = gm_u32(R(31) + 4520);
            LFS(0, R(3) + 176);
            if (wm_fle(GM_PASS, 0, 31)) {
                BL(0x80B29278u, hle_getDispCenterY__8dGameComFv);
                FU(30) = FU(1);
                BL(0x80B29280u, hle_fn_800B30C0);
                R(3) = 0x80430000u;
                STFS(sp + 16, 1);
                NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(3) = sp + 8;
                STFS(sp + 20, 30);
                R(4) = sp + 16;
                BL(0x80B2929Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec2_c);
                R(3) = R(29);
                R(5) = sp + 8;
                R(4) = 1419;
                R(6) = 0;
                BL(0x80B292B0u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
                R(3) = gm_u32(R(31) + 4520);
                LFS(0, R(30) + 24);
                STFS(R(3) + 176, 31);
                FS(0, F(31) - F(0));
                R(3) = gm_u32(R(31) + 4520);
                STFS(R(31) + 4524, 0);
                BL(0x80B292CCu, hle_fn_2_142F60);
                R(3) = R(28);
                BL(0x80B292D4u, hle_fn_2_6D980);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EBCL_SID_REACHATAIRSHIP;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B292F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    LFS(2, R(31) + 4524);
    LFS(0, R(31) + 4532);
    LFS(1, R(31) + 4528);
    FS(2, F(2) - F(0));
    LFS(0, R(30) + 20);
    STFS(R(31) + 4524, 2);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = gm_u32(R(31) + 4440);
        R(4) = gm_u32(R(31) + 4456);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B29108u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 4456);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 640);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2911Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) + 4524);
        LFS(0, R(30) + 24);
        FS(0, F(1) + F(0));
        STFS(R(31) + 4524, 0);
    }
    LFS(1, R(31) + 4532);
    R(3) = EBCL_DATA_8198;
    LFS(0, R(3) + 136);
    FS(1, F(1) * F(0));
    STFS(R(31) + 4532, 1);
    LFS(0, R(3) + 140);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    R(3) = gm_u32(R(31) + 864);
    STFS(R(31) + 4532, 0);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B29320: daEnBossCastleLudwig_c::initializeState_ReachAtAirship (its StateID's, sinit) */
static void ebcl_initializeState_ReachAtAirship(GM_CTX) {
    return;
}

/* 0x80B29330: daEnBossCastleLudwig_c::finalizeState_ReachAtAirship (its StateID's, sinit) */
static void ebcl_finalizeState_ReachAtAirship(GM_CTX) {
    return;
}

/* 0x80B29340: daEnBossCastleLudwig_c::executeState_ReachAtAirship (its StateID's, sinit) */
static void ebcl_executeState_ReachAtAirship(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 628, R(0));
    R(4) = 0;
    hle_checkZoneBoundaries__13dStageActor_cFUi(ctx, base); return;
}

/* 0x80B29350: not read further (by use): calls fn_800AE420, removeFromList__13ActivePhysicsFv */
static void ebcl_29350(GM_CTX) {
    I2_FN(0x80B29350u);
    NV_R(31, R(3));
    BL(0x80B29368u, hle_fn_800AE420);
    R(3) = R(31) + 328;
    BL(0x80B29370u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B29390: not read further (by use): calls fn_800AE500, ActivePhysics_AddToList */
static void ebcl_29390(GM_CTX) {
    I2_FN(0x80B29390u);
    NV_R(31, R(3));
    BL(0x80B293A8u, hle_fn_800AE500);
    R(3) = R(31) + 328;
    BL(0x80B293B0u, hle_ActivePhysics_AddToList);
}

/* 0x80B293D0: not read further (by use): calls fn_800AE510, search__7fBase_cF6ActorsP7fBase_c, fn_2_ABB10, fn_2_ABAF0, ebcl_27e80; fields + 864, + 1280, + 4416, + 4420, + 4424 */
static void ebcl_293d0(GM_CTX) {
    I2_FN(0x80B293D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B293F0u, hle_fn_800AE510);
    R(3) = 30;
    R(4) = 0;
    BL(0x80B293FCu, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(0) = gm_u32(R(31) + 864);
    NV_R(29, R(3));
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            if (CMPS(R(3), 0) != 0) {
                BL(0x80B2947Cu, hle_fn_2_ABB10);
                R(0) = 0x43300000u;
                NV_R(30, EBCL_DATA_8198);
                R(4) = 0x80B70000u;
                R(5) = (int16_t)ld16(base, (R(30) + 156));
                R(3) = R(29);
                gm_set_u32(sp + 8, R(0));
                R(0) = R(5) ^ 0x80000000u;
                { uint32_t ea_ = (R(4) + 15856); FU(2) = ld64(base, ea_); }
                gm_set_u32(sp + 12, R(0));
                { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                FS(0, F(0) - F(2));
                FS(0, F(0) * F(1));
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
                NV_R(29, gm_u32(sp + 20));
                BL(0x80B294C0u, hle_fn_2_ABAF0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = (int16_t)ld16(base, (R(30) + 156));
                    NV_R(29, R(0) & 0xFFu);
                }
                R(3) = gm_u32(R(31) + 4416);
                gm_set_u8(R(3) + 1408, (uint8_t)R(29));
                R(3) = gm_u32(R(31) + 4420);
                gm_set_u8(R(3) + 1408, (uint8_t)R(29));
                R(3) = gm_u32(R(31) + 4424);
                gm_set_u8(R(3) + 1408, (uint8_t)R(29));
            }
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31);
                BL(0x80B294FCu, hle_fn_4_B430);
            }
            return;
        }
        return;
    }
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B29430u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80999CAC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B29448u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = gm_u32(R(31) + 864);
    R(0) = 110;
    st16(base, (R(31) + 1280), R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B29520: probably a sound at a position (startSound / holdSound); calls fn_800D8850, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__11SndObjctEmyFUlRCQ34nw4r4math4VEC2Ul; fields + 288, + 1280, + 4528 (by use) */
static void ebcl_playSound_9520(GM_CTX) {
    I2_FN(0x80B29520u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    R(4) = EBCL_DATA_8198;
    NV_R(27, R(3));
    R(0) = R(0) | 0x8u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
    NV_R(28, 0);
    NV_R(31, 0x80430000u);
    R(0) = ld16(base, (R(4) + 144));
    NV_R(29, 0x80430000u);
    st16(base, (R(3) + 1280), R(0));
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
            R(5) = 0;
            R(6) = 3;
            R(7) = 0;
            BL(0x80B29590u, hle_fn_800D8850);
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = sp + 8;
    R(4) = R(27) + 4376;
    BL(0x80B295A8u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(27) + 1348;
    R(5) = sp + 8;
    R(4) = 1417;
    R(6) = 0;
    BL(0x80B295BCu, hle_startSound__11SndObjctEmyFUlRCQ34nw4r4math4VEC2Ul);
    LFS(0, R(27) + 4528);
    R(0) = 1;
    STFS(R(27) + 4524, 0);
    R(11) = sp + 48;
    gm_set_u32(R(27) + 864, R(0));
}

/* 0x80B295F0: a tail call to fn_800AE660 (no StateID or vtable here refers to it) (by use) */
static void ebcl_thunk_295f0(GM_CTX) {
    hle_fn_800AE660(ctx, base); return;
}

/* 0x80B29600: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA620, getDispCenterY__8dGameComFv, ebcl_27e80 ..; fields + 96, + 864, + 1280, + 1540, + 4392, + 4416, + 4420, + 4424 */
static void ebcl_29600(GM_CTX) {
    I2_FN(0x80B29600u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(12) = gm_u32(R(3) + 1540);
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B29634u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B2963Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B29644u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B2964Cu, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B29674u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80B29684u, hle_fn_800AA620);
    BL(0x80B29688u, hle_getDispCenterY__8dGameComFv);
    STFS(R(31) + 4412, 1);
    R(3) = R(31);
    BL(0x80B29694u, hle_fn_4_B430);
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(1, R(31) + 4392);
            NV_R(29, EBCL_DATA_8198);
            R(3) = R(31);
            LFS(0, R(29) + 56);
            FS(31, F(1) + F(0));
            BL(0x80B29738u, hle_fn_4_AA20);
            R(3) = gm_u32(R(31) + 4420);
            LFS(0, R(3) + 176);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 0)) {
                R(11) = sp + 32;
                return;
            }
            R(3) = gm_u32(R(31) + 4416);
            NV_R(28, 0x809A0000u);
            R(4) = R(28) - 9848;
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B29764u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 4420);
            R(4) = R(28) - 9848;
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2977Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 4424);
            R(4) = R(28) - 9848;
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B29794u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u32(R(31) + 4420);
            NV_R(28, 0x80430000u);
            LFS(0, R(31) + 4392);
            LFS(1, R(4) + 236);
            STFS(R(31) + 4396, 1);
            R(3) = gm_u32(R(31) + 4416);
            LFS(1, R(4) + 176);
            FS(1, F(1) - F(31));
            FS(1, F(0) + F(1));
            STFS(R(31) + 4392, 1);
            LFS(0, R(29) + 56);
            FS(0, F(1) + F(0));
            STFS(R(3) + 1880, 0);
            LFS(1, R(31) + 4392);
            LFS(0, R(29) + 56);
            R(3) = gm_u32(R(31) + 4420);
            FS(0, F(1) + F(0));
            STFS(R(3) + 1880, 0);
            LFS(1, R(31) + 4392);
            LFS(0, R(29) + 56);
            R(3) = gm_u32(R(31) + 4424);
            FS(0, F(1) + F(0));
            STFS(R(3) + 1880, 0);
            R(3) = gm_u32(QUAKE_P);
            BL(0x80B297F8u, hle_fn_800D8A80);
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
                    R(3) = gm_u32(R(28) - 24568);
                    R(4) = (int8_t)R(27);
                    R(5) = 11;
                    R(6) = 3;
                    R(7) = 0;
                    R(8) = 0;
                    BL(0x80B29834u, hle_fn_800D8B00);
                }
                NV_R(27, R(27) + 1);
                if (CMPS(R(27), 4) >= 0) break;
                GM_LOOP();
            }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 32;
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBCL_SID_DEMOAWAKEEND;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2986Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 32;
            return;
        }
        R(11) = sp + 32;
        return;
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 32;
        return;
    }
    R(3) = gm_u32(R(31) + 4416);
    NV_R(28, 0x809A0000u);
    R(4) = R(28) - 9912;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B296DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 4420);
    R(4) = R(28) - 9912;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B296F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 4424);
    R(4) = R(28) - 9912;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2970Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
    R(11) = sp + 32;
}

/* 0x80B29890: daEnBossCastleLudwig_c::initializeState_DemoAwakeEnd (its StateID's, sinit) */
static void ebcl_initializeState_DemoAwakeEnd(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80B298A0: daEnBossCastleLudwig_c::finalizeState_DemoAwakeEnd (its StateID's, sinit) */
static void ebcl_finalizeState_DemoAwakeEnd(GM_CTX) {
    R(4) = gm_u32(R(3) + 4416);
    R(0) = 0;
    gm_set_u8(R(4) + 1408, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 4420);
    gm_set_u8(R(4) + 1408, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 4424);
    gm_set_u8(R(3) + 1408, (uint8_t)R(0));
}

/* 0x80B298C0: daEnBossCastleLudwig_c::executeState_DemoAwakeEnd (its StateID's, sinit) */
static void ebcl_executeState_DemoAwakeEnd(GM_CTX) {
    I2_FN(0x80B298C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EBCL_RO_3DC0);
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B298F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B298FCu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B29904u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B2990Cu, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + 20);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(5) = gm_u32(R(31) + 4416);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(31);
    R(4) = gm_u8(R(5) + 1408);
    gm_set_u32(sp + 12, R(4));
    { uint32_t ea_ = (R(30) + 136); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(1, R(30) + 128);
    FS(0, F(0) - F(2));
    gm_set_u32(sp + 24, R(0));
    gm_set_u32(sp + 40, R(0));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    gm_set_u8(R(5) + 1408, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 4420);
    R(0) = gm_u8(R(4) + 1408);
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    gm_set_u8(R(4) + 1408, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 4424);
    R(0) = gm_u8(R(4) + 1408);
    gm_set_u32(sp + 44, R(0));
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 52);
    gm_set_u8(R(4) + 1408, (uint8_t)R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B299C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80B299D0u, hle_fn_800AA620);
    BL(0x80B299D4u, hle_getDispCenterY__8dGameComFv);
    R(0) = gm_u32(R(31) + 864);
    STFS(R(31) + 4412, 1);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31);
        BL(0x80B299ECu, hle_fn_4_AA20);
        LFS(2, R(31) + 4396);
        LFS(1, R(31) + 4400);
        LFS(0, R(30) + 68);
        FS(1, F(2) + F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(1) = FU(0);
        }
        F(3) = frsp(F(1));
        LFS(0, R(31) + 4392);
        LFS(2, R(31) + 4388);
        STFS(R(31) + 4396, 1);
        FS(0, F(0) + F(3));
        STFS(R(31) + 4392, 0);
        if (wm_fle(GM_PASS, 2, 0)) {
            FS(1, F(2) - F(2));
            LFS(0, R(31) + 4524);
            STFS(R(31) + 4392, 2);
            R(4) = 0;
            R(3) = gm_u32(R(31) + 4516);
            FS(0, F(0) - F(1));
            STFS(R(31) + 4532, 3);
            STFS(R(31) + 4524, 0);
            BL(0x80B29A50u, hle_fn_2_F52C0);
            R(3) = gm_u32(R(31) + 4440);
            R(4) = 1;
            BL(0x80B29A5Cu, hle_fn_2_F52C0);
            R(3) = gm_u32(R(31) + 4516);
            R(4) = gm_u32(R(31) + 4440);
            LFS(0, R(3) + 172);
            STFS(R(4) + 172, 0);
            LFS(0, R(3) + 176);
            STFS(R(4) + 176, 0);
            LFS(0, R(3) + 180);
            STFS(R(4) + 180, 0);
            R(3) = gm_u32(R(31) + 4508);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(31) + 4512);
                gm_set_u32(R(3) + 8, R(0));
            }
            R(3) = gm_u32(R(31) + 4512);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(31) + 4508);
                gm_set_u32(R(3) + 4, R(0));
            }
            R(5) = gm_u32(R(31) + 4500);
            R(6) = 0;
            R(3) = gm_u32(R(31) + 4484);
            R(4) = R(31) + 4428;
            R(0) = R(5) - 1;
            gm_set_u32(R(31) + 4508, R(6));
            gm_set_u32(R(31) + 4512, R(6));
            gm_set_u32(R(31) + 4500, R(0));
            BL(0x80B29AC8u, hle_fn_802BE800);
            R(4) = gm_u32(R(31) + 4500);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(4) + 1;
            gm_set_u32(R(31) + 4500, R(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
        }
        LFS(1, R(31) + 4392);
        R(4) = EBCL_DATA_8198;
        R(3) = gm_u32(R(31) + 4416);
        LFS(0, R(4) + 56);
        FS(0, F(1) + F(0));
        STFS(R(3) + 1880, 0);
        LFS(1, R(31) + 4392);
        LFS(0, R(4) + 56);
        R(3) = gm_u32(R(31) + 4420);
        FS(0, F(1) + F(0));
        STFS(R(3) + 1880, 0);
        LFS(1, R(31) + 4392);
        LFS(0, R(4) + 56);
        R(3) = gm_u32(R(31) + 4424);
        FS(0, F(1) + F(0));
        STFS(R(3) + 1880, 0);
    }
}

/* 0x80B29B40: not read further (by use): no calls */
static void ebcl_29b40(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_15);
}

/* 0x80B29B50: not read further (by use): no calls */
static void ebcl_29b50(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_17);
}

/* 0x80B29B60: not read further (by use): no calls */
static void ebcl_29b60(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1);
}

/* 0x80B29B70: not read further (by use): no calls */
static void ebcl_29b70(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1);
}

/* 0x80B29B80: not read further (by use): no calls */
static void ebcl_29b80(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_M1);
}

/* 0x80B29B90: not read further (by use): no calls */
static void ebcl_29b90(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_64);
}

/* 0x80B29BA0: not read further (by use): no calls */
static void ebcl_29ba0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1230;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B29BC0: not read further (by use): no calls */
static void ebcl_29bc0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_10);
}

/* 0x80B29BD0: daEnBossCastleLudwig_c::dtor (vtable 0x80B782D0 + 0x48) */
static void ebcl_dtor(GM_CTX) {
    I2_FN(0x80B29BD0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x11BCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80B29C18u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80B29C2Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x1198u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B29C3Cu, hle_fn_802BE7C0);
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x117Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x80B29C54u, hle_fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x80B29C60u, hle_fn_802BE7C0);
        }
    }
    R(3) = R(29) + 4428;
    R(4) = FN_EBCL_STATEIF897C_DTOR;
    R(5) = 16;
    R(6) = 3;
    BL(0x80B29C78u, __destroy_arr_802DCA98);
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29) + 3780;
        R(4) = D_80B1CF10;
        R(5) = 296;
        R(6) = 2;
        BL(0x80B29C98u, __destroy_arr_802DCA98);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80B29CA4u, hle_fn_800A8B10);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80B29CB4u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80B29CE0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebcl_sinit(GM_CTX) {
    I2_FN(0x80B29CE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 592;
    NV_R(26, EBCL_BSS_A3E8);
    R(0) = gm_u8(R(26) + 896);
    NV_R(27, EBCL_PROFILE);
    R(4) = EBCL_RO_3DC0;
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 172);
        R(3) = R(27) + 16;
        LFS(4, R(4) + 20);
        R(0) = 1;
        LFS(3, R(4) + 164);
        LFS(2, R(4) + 168);
        LFS(1, R(4) + 144);
        STFS(sp + 32, 4);
        STFS(sp + 36, 3);
        STFS(R(3) + 160, 4);
        STFS(R(3) + 164, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(R(3) + 168, 2);
        STFS(R(3) + 172, 1);
        STFS(sp + 16, 4);
        STFS(sp + 20, 0);
        STFS(R(3) + 176, 4);
        STFS(R(3) + 180, 0);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(R(3) + 184, 0);
        STFS(R(3) + 188, 0);
        gm_set_u8(R(26) + 896, (uint8_t)R(0));
    }
    R(5) = R(27) + 2228;
    R(4) = R(27) + 2240;
    R(3) = R(27) + 2252;
    R(11) = gm_u32(R(27) + 2228);
    R(10) = gm_u32(R(5) + 4);
    NV_R(23, R(27) + 2736);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2240);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2252);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 508, R(11));
    gm_set_u32(sp + 512, R(10));
    gm_set_u32(sp + 516, R(9));
    gm_set_u32(sp + 520, R(8));
    gm_set_u32(sp + 524, R(7));
    gm_set_u32(sp + 528, R(6));
    gm_set_u32(sp + 532, R(5));
    gm_set_u32(sp + 536, R(4));
    gm_set_u32(sp + 540, R(0));
    BL(0x80B29DD4u, hle_fn_4_DF70);
    NV_R(24, R(3));
    R(4) = R(23);
    R(3) = R(26) + 12;
    BL(0x80B29DE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 12;
    NV_R(23, gm_u32(sp + 532));
    R(12) = gm_u32(sp + 536);
    R(11) = gm_u32(sp + 540);
    NV_R(29, EBCL_DATA_8EA0);
    R(10) = gm_u32(sp + 520);
    R(9) = gm_u32(sp + 524);
    NV_R(30, 0x80B30000u);
    R(8) = gm_u32(sp + 528);
    NV_R(28, EBCL_DATA_8ED4);
    R(7) = gm_u32(sp + 508);
    R(4) = R(30) - 22304;
    R(6) = gm_u32(sp + 512);
    R(5) = R(26) + 0;
    R(0) = gm_u32(sp + 516);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 12, R(29));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B29E58u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2264;
    R(6) = R(27) + 2276;
    R(5) = R(27) + 2288;
    NV_R(23, gm_u32(R(27) + 2264));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 2776;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 80;
    R(10) = gm_u32(R(27) + 2276);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2288);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 472, R(23));
    gm_set_u32(sp + 476, R(12));
    gm_set_u32(sp + 480, R(11));
    gm_set_u32(sp + 484, R(10));
    gm_set_u32(sp + 488, R(9));
    gm_set_u32(sp + 492, R(8));
    gm_set_u32(sp + 496, R(7));
    gm_set_u32(sp + 500, R(6));
    gm_set_u32(sp + 504, R(0));
    BL(0x80B29EB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 80;
    NV_R(23, gm_u32(sp + 496));
    R(12) = gm_u32(sp + 500);
    NV_R(31, 0x80B30000u);
    R(11) = gm_u32(sp + 504);
    R(4) = R(31) - 22400;
    R(10) = gm_u32(sp + 484);
    R(5) = R(26) + 64;
    R(9) = gm_u32(sp + 488);
    R(8) = gm_u32(sp + 492);
    R(7) = gm_u32(sp + 472);
    R(6) = gm_u32(sp + 476);
    R(0) = gm_u32(sp + 480);
    gm_set_u32(R(26) + 80, R(28));
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B29F18u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2300;
    R(4) = R(27) + 2312;
    R(3) = R(27) + 2324;
    R(11) = gm_u32(R(27) + 2300);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2820);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2312);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2324);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 436, R(11));
    gm_set_u32(sp + 440, R(10));
    gm_set_u32(sp + 444, R(9));
    gm_set_u32(sp + 448, R(8));
    gm_set_u32(sp + 452, R(7));
    gm_set_u32(sp + 456, R(6));
    gm_set_u32(sp + 460, R(5));
    gm_set_u32(sp + 464, R(4));
    gm_set_u32(sp + 468, R(0));
    BL(0x80B29F74u, hle_fn_4_DF60);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 140;
    BL(0x80B29F84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 140;
    NV_R(23, gm_u32(sp + 460));
    R(12) = gm_u32(sp + 464);
    R(4) = R(30) - 22304;
    R(11) = gm_u32(sp + 468);
    R(5) = R(26) + 128;
    R(10) = gm_u32(sp + 448);
    R(9) = gm_u32(sp + 452);
    R(8) = gm_u32(sp + 456);
    R(7) = gm_u32(sp + 436);
    R(6) = gm_u32(sp + 440);
    R(0) = gm_u32(sp + 444);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 140, R(29));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B29FE4u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2336;
    R(6) = R(27) + 2348;
    R(5) = R(27) + 2360;
    NV_R(23, gm_u32(R(27) + 2336));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 2864;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 208;
    R(10) = gm_u32(R(27) + 2348);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2360);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 400, R(23));
    gm_set_u32(sp + 404, R(12));
    gm_set_u32(sp + 408, R(11));
    gm_set_u32(sp + 412, R(10));
    gm_set_u32(sp + 416, R(9));
    gm_set_u32(sp + 420, R(8));
    gm_set_u32(sp + 424, R(7));
    gm_set_u32(sp + 428, R(6));
    gm_set_u32(sp + 432, R(0));
    BL(0x80B2A044u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 208;
    NV_R(23, gm_u32(sp + 424));
    R(12) = gm_u32(sp + 428);
    R(4) = R(31) - 22400;
    R(11) = gm_u32(sp + 432);
    R(5) = R(26) + 192;
    R(10) = gm_u32(sp + 412);
    R(9) = gm_u32(sp + 416);
    R(8) = gm_u32(sp + 420);
    R(7) = gm_u32(sp + 400);
    R(6) = gm_u32(sp + 404);
    R(0) = gm_u32(sp + 408);
    gm_set_u32(R(26) + 208, R(28));
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B2A0A0u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2372;
    R(6) = R(27) + 2384;
    R(5) = R(27) + 2396;
    NV_R(23, gm_u32(R(27) + 2372));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 2912;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 272;
    R(10) = gm_u32(R(27) + 2384);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2396);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 364, R(23));
    gm_set_u32(sp + 368, R(12));
    gm_set_u32(sp + 372, R(11));
    gm_set_u32(sp + 376, R(10));
    gm_set_u32(sp + 380, R(9));
    gm_set_u32(sp + 384, R(8));
    gm_set_u32(sp + 388, R(7));
    gm_set_u32(sp + 392, R(6));
    gm_set_u32(sp + 396, R(0));
    BL(0x80B2A100u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 272;
    NV_R(23, gm_u32(sp + 388));
    R(12) = gm_u32(sp + 392);
    R(4) = R(31) - 22400;
    R(11) = gm_u32(sp + 396);
    R(5) = R(26) + 256;
    R(10) = gm_u32(sp + 376);
    R(9) = gm_u32(sp + 380);
    R(8) = gm_u32(sp + 384);
    R(7) = gm_u32(sp + 364);
    R(6) = gm_u32(sp + 368);
    R(0) = gm_u32(sp + 372);
    gm_set_u32(R(26) + 272, R(28));
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B2A15Cu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2408;
    R(4) = R(27) + 2420;
    R(3) = R(27) + 2432;
    R(11) = gm_u32(R(27) + 2408);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2960);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2420);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2432);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 328, R(11));
    gm_set_u32(sp + 332, R(10));
    gm_set_u32(sp + 336, R(9));
    gm_set_u32(sp + 340, R(8));
    gm_set_u32(sp + 344, R(7));
    gm_set_u32(sp + 348, R(6));
    gm_set_u32(sp + 352, R(5));
    gm_set_u32(sp + 356, R(4));
    gm_set_u32(sp + 360, R(0));
    BL(0x80B2A1B8u, hle_fn_4_DF50);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 332;
    BL(0x80B2A1C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 332;
    NV_R(23, gm_u32(sp + 352));
    R(12) = gm_u32(sp + 356);
    R(4) = R(30) - 22304;
    R(11) = gm_u32(sp + 360);
    R(5) = R(26) + 320;
    R(10) = gm_u32(sp + 340);
    R(9) = gm_u32(sp + 344);
    R(8) = gm_u32(sp + 348);
    R(7) = gm_u32(sp + 328);
    R(6) = gm_u32(sp + 332);
    R(0) = gm_u32(sp + 336);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 332, R(29));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2A228u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2444;
    R(4) = R(27) + 2456;
    R(3) = R(27) + 2468;
    R(11) = gm_u32(R(27) + 2444);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3000);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2456);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2468);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 292, R(11));
    gm_set_u32(sp + 296, R(10));
    gm_set_u32(sp + 300, R(9));
    gm_set_u32(sp + 304, R(8));
    gm_set_u32(sp + 308, R(7));
    gm_set_u32(sp + 312, R(6));
    gm_set_u32(sp + 316, R(5));
    gm_set_u32(sp + 320, R(4));
    gm_set_u32(sp + 324, R(0));
    BL(0x80B2A284u, hle_fn_4_DF40);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 396;
    BL(0x80B2A294u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 396;
    NV_R(23, gm_u32(sp + 316));
    R(12) = gm_u32(sp + 320);
    R(4) = R(30) - 22304;
    R(11) = gm_u32(sp + 324);
    R(5) = R(26) + 384;
    R(10) = gm_u32(sp + 304);
    R(9) = gm_u32(sp + 308);
    R(8) = gm_u32(sp + 312);
    R(7) = gm_u32(sp + 292);
    R(6) = gm_u32(sp + 296);
    R(0) = gm_u32(sp + 300);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 396, R(29));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2A2F4u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2480;
    R(6) = R(27) + 2492;
    R(5) = R(27) + 2504;
    NV_R(23, gm_u32(R(27) + 2480));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 3044;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 464;
    R(10) = gm_u32(R(27) + 2492);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2504);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 256, R(23));
    gm_set_u32(sp + 260, R(12));
    gm_set_u32(sp + 264, R(11));
    gm_set_u32(sp + 268, R(10));
    gm_set_u32(sp + 272, R(9));
    gm_set_u32(sp + 276, R(8));
    gm_set_u32(sp + 280, R(7));
    gm_set_u32(sp + 284, R(6));
    gm_set_u32(sp + 288, R(0));
    BL(0x80B2A354u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 464;
    NV_R(23, gm_u32(sp + 280));
    R(12) = gm_u32(sp + 284);
    R(4) = R(31) - 22400;
    R(11) = gm_u32(sp + 288);
    R(5) = R(26) + 448;
    R(10) = gm_u32(sp + 268);
    R(9) = gm_u32(sp + 272);
    R(8) = gm_u32(sp + 276);
    R(7) = gm_u32(sp + 256);
    R(6) = gm_u32(sp + 260);
    R(0) = gm_u32(sp + 264);
    gm_set_u32(R(26) + 464, R(28));
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B2A3B0u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2516;
    R(4) = R(27) + 2528;
    R(3) = R(27) + 2540;
    R(11) = gm_u32(R(27) + 2516);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3088);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2528);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2540);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 220, R(11));
    gm_set_u32(sp + 224, R(10));
    gm_set_u32(sp + 228, R(9));
    gm_set_u32(sp + 232, R(8));
    gm_set_u32(sp + 236, R(7));
    gm_set_u32(sp + 240, R(6));
    gm_set_u32(sp + 244, R(5));
    gm_set_u32(sp + 248, R(4));
    gm_set_u32(sp + 252, R(0));
    BL(0x80B2A40Cu, hle_fn_4_DF30);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 524;
    BL(0x80B2A41Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 524;
    NV_R(23, gm_u32(sp + 244));
    R(12) = gm_u32(sp + 248);
    R(4) = R(30) - 22304;
    R(11) = gm_u32(sp + 252);
    R(5) = R(26) + 512;
    R(10) = gm_u32(sp + 232);
    R(9) = gm_u32(sp + 236);
    R(8) = gm_u32(sp + 240);
    R(7) = gm_u32(sp + 220);
    R(6) = gm_u32(sp + 224);
    R(0) = gm_u32(sp + 228);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 524, R(29));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2A47Cu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2552;
    R(4) = R(27) + 2564;
    R(3) = R(27) + 2576;
    R(11) = gm_u32(R(27) + 2552);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3128);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2564);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2576);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 184, R(11));
    gm_set_u32(sp + 188, R(10));
    gm_set_u32(sp + 192, R(9));
    gm_set_u32(sp + 196, R(8));
    gm_set_u32(sp + 200, R(7));
    gm_set_u32(sp + 204, R(6));
    gm_set_u32(sp + 208, R(5));
    gm_set_u32(sp + 212, R(4));
    gm_set_u32(sp + 216, R(0));
    BL(0x80B2A4D8u, hle_fn_4_DF20);
    NV_R(23, R(3));
    R(4) = R(25);
    R(3) = R(26) + 588;
    BL(0x80B2A4E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 588;
    NV_R(24, gm_u32(sp + 208));
    R(12) = gm_u32(sp + 212);
    R(4) = R(30) - 22304;
    R(11) = gm_u32(sp + 216);
    R(5) = R(26) + 576;
    R(10) = gm_u32(sp + 196);
    R(9) = gm_u32(sp + 200);
    R(8) = gm_u32(sp + 204);
    R(7) = gm_u32(sp + 184);
    R(6) = gm_u32(sp + 188);
    R(0) = gm_u32(sp + 192);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 588, R(29));
    gm_set_u32(R(3) + 48, R(23));
    BL(0x80B2A548u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2588;
    R(4) = R(27) + 2600;
    R(3) = R(27) + 2612;
    R(11) = gm_u32(R(27) + 2588);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3172);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2600);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2612);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 148, R(11));
    gm_set_u32(sp + 152, R(10));
    gm_set_u32(sp + 156, R(9));
    gm_set_u32(sp + 160, R(8));
    gm_set_u32(sp + 164, R(7));
    gm_set_u32(sp + 168, R(6));
    gm_set_u32(sp + 172, R(5));
    gm_set_u32(sp + 176, R(4));
    gm_set_u32(sp + 180, R(0));
    BL(0x80B2A5A4u, hle_fn_4_DF10);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 652;
    BL(0x80B2A5B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 652;
    NV_R(25, gm_u32(sp + 172));
    R(12) = gm_u32(sp + 176);
    R(4) = R(30) - 22304;
    R(11) = gm_u32(sp + 180);
    R(5) = R(26) + 640;
    R(10) = gm_u32(sp + 160);
    R(9) = gm_u32(sp + 164);
    R(8) = gm_u32(sp + 168);
    R(7) = gm_u32(sp + 148);
    R(6) = gm_u32(sp + 152);
    R(0) = gm_u32(sp + 156);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 652, R(29));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2A614u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2624;
    R(6) = R(27) + 2636;
    R(5) = R(27) + 2648;
    NV_R(25, gm_u32(R(27) + 2624));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 3216;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 720;
    R(10) = gm_u32(R(27) + 2636);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2648);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 112, R(25));
    gm_set_u32(sp + 116, R(12));
    gm_set_u32(sp + 120, R(11));
    gm_set_u32(sp + 124, R(10));
    gm_set_u32(sp + 128, R(9));
    gm_set_u32(sp + 132, R(8));
    gm_set_u32(sp + 136, R(7));
    gm_set_u32(sp + 140, R(6));
    gm_set_u32(sp + 144, R(0));
    BL(0x80B2A674u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 720;
    NV_R(25, gm_u32(sp + 136));
    R(12) = gm_u32(sp + 140);
    R(4) = R(31) - 22400;
    R(11) = gm_u32(sp + 144);
    R(5) = R(26) + 704;
    R(10) = gm_u32(sp + 124);
    R(9) = gm_u32(sp + 128);
    R(8) = gm_u32(sp + 132);
    R(7) = gm_u32(sp + 112);
    R(6) = gm_u32(sp + 116);
    R(0) = gm_u32(sp + 120);
    gm_set_u32(R(26) + 720, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B2A6D0u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2660;
    R(4) = R(27) + 2672;
    R(3) = R(27) + 2684;
    R(11) = gm_u32(R(27) + 2660);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3264);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2672);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2684);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 76, R(11));
    gm_set_u32(sp + 80, R(10));
    gm_set_u32(sp + 84, R(9));
    gm_set_u32(sp + 88, R(8));
    gm_set_u32(sp + 92, R(7));
    gm_set_u32(sp + 96, R(6));
    gm_set_u32(sp + 100, R(5));
    gm_set_u32(sp + 104, R(4));
    gm_set_u32(sp + 108, R(0));
    BL(0x80B2A72Cu, hle_fn_4_DF00);
    NV_R(28, R(3));
    R(4) = R(25);
    R(3) = R(26) + 780;
    BL(0x80B2A73Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 780;
    NV_R(25, gm_u32(sp + 100));
    R(12) = gm_u32(sp + 104);
    R(4) = R(30) - 22304;
    R(11) = gm_u32(sp + 108);
    R(5) = R(26) + 768;
    R(10) = gm_u32(sp + 88);
    R(9) = gm_u32(sp + 92);
    R(8) = gm_u32(sp + 96);
    R(7) = gm_u32(sp + 76);
    R(6) = gm_u32(sp + 80);
    R(0) = gm_u32(sp + 84);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 780, R(29));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x80B2A79Cu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2696;
    R(4) = R(27) + 2708;
    R(3) = R(27) + 2720;
    R(11) = gm_u32(R(27) + 2696);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 3312);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2708);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2720);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 40, R(11));
    gm_set_u32(sp + 44, R(10));
    gm_set_u32(sp + 48, R(9));
    gm_set_u32(sp + 52, R(8));
    gm_set_u32(sp + 56, R(7));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(5));
    gm_set_u32(sp + 68, R(4));
    gm_set_u32(sp + 72, R(0));
    BL(0x80B2A7F8u, hle_fn_4_DEF0);
    NV_R(27, R(3));
    R(4) = R(25);
    R(3) = R(26) + 844;
    BL(0x80B2A808u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 844;
    NV_R(25, gm_u32(sp + 64));
    R(12) = gm_u32(sp + 68);
    R(4) = R(30) - 22304;
    R(11) = gm_u32(sp + 72);
    R(5) = R(26) + 832;
    R(10) = gm_u32(sp + 52);
    R(9) = gm_u32(sp + 56);
    R(8) = gm_u32(sp + 60);
    R(7) = gm_u32(sp + 40);
    R(6) = gm_u32(sp + 44);
    R(0) = gm_u32(sp + 48);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 844, R(29));
    gm_set_u32(R(3) + 48, R(27));
    BL(0x80B2A868u, __register_global_object_80B1CAC0);
    R(11) = sp + 592;
}

/* 0x80B2A940: not read further (by use): no calls */
static void ebcl_2a940(GM_CTX) {
    R(3) = EBCL_BSS_D44C;
}

/* 0x80B2A950: not read further (by use): no calls */
static void ebcl_2a950(GM_CTX) {
    R(3) = EBCL_BSS_D40C;
}

/* 0x80B2A960: not read further (by use): no calls */
static void ebcl_2a960(GM_CTX) {
    R(3) = D_80358704;
}

/* 0x80B2A970: not read further (by use): no calls */
static void ebcl_2a970(GM_CTX) {
    R(3) = D_803586C4;
}

/* 0x80B2A980: not read further (by use): no calls */
static void ebcl_2a980(GM_CTX) {
    R(3) = EBCL_BSS_D3CC;
}

/* 0x80B2A990: not read further (by use): no calls */
static void ebcl_2a990(GM_CTX) {
    R(3) = D_80358584;
}

/* 0x80B2A9A0: not read further (by use): no calls */
static void ebcl_2a9a0(GM_CTX) {
    R(3) = D_803583C4;
}

/* 0x80B2A9B0: not read further (by use): no calls */
static void ebcl_2a9b0(GM_CTX) {
    R(3) = EBCL_BSS_D34C;
}

/* 0x80B2A9C0: not read further (by use): no calls */
static void ebcl_2a9c0(GM_CTX) {
    R(3) = EBCL_BSS_D18C;
}

/* 0x80B2ACB0: the profile's build (EN_BOSS_CASTLE_MORTON): new daEnBossCastleMorton_c, its constructor inlined (the vtable 0x80B78FB0) */
static void ebcm_build(GM_CTX) {
    I2_FN(0x80B2ACB0u);
    R(3) = 4112;
    BL(0x80B2ACC4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B2ACD0u, hle_fn_4_E290);
    }
}

/* 0x80B2ACE0: daEnBossCastleMorton_c::daEnBossCastleMorton_c (by use: the build's constructor, the vtable 0x80B78FB0) */
static void ebcm_ctor(GM_CTX) {
    I2_FN(0x80B2ACE0u);
    NV_R(30, R(3));
    BL(0x80B2ACFCu, hle_fn_800A88A0);
    R(3) = EBCM_DATA_5948;
    NV_R(31, R(30) + 3808);
    R(4) = EBCM_VTABLE;
    gm_set_u32(R(30) + 3700, R(3));
    R(3) = R(31);
    gm_set_u32(R(30) + 3704, R(30));
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80B2AD24u, hle___ct__Q23EGG6EffectFv);
    R(0) = 0;
    R(4) = D_80310ED8;
    gm_set_u32(R(31) + 276, R(0));
    R(3) = R(30);
    gm_set_u32(R(31) + 280, R(0));
    gm_set_u8(R(31) + 284, (uint8_t)R(0));
    gm_set_u8(R(31) + 285, (uint8_t)R(0));
    gm_set_u32(R(31) + 288, R(0));
    gm_set_u32(R(31) + 292, R(0));
    gm_set_u32(R(31) + 0, R(4));
    gm_set_u32(R(30) + 3744, R(0));
    gm_set_u32(R(30) + 3748, R(0));
    gm_set_u32(R(30) + 3752, R(0));
    gm_set_u32(R(30) + 3756, R(0));
    gm_set_u32(R(30) + 3760, R(0));
    gm_set_u32(R(30) + 3764, R(0));
}

/* 0x80B2AD80: not read further (by use): calls __dl__FPv */
static void ebcm_2ad80(GM_CTX) {
    I2_FN(0x80B2AD80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B2ADA8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B2ADC0: not read further (by use): calls fn_800A8B10, _Z17FreeFromGameHeap1Pv */
static void ebcm_2adc0(GM_CTX) {
    I2_FN(0x80B2ADC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B2ADECu, hle_fn_800A8B10);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B2ADFCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B2AE20: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 3740, + 3744, + 3748, + 3752, + 3756, + 3780, + 3784 */
static void ebcm_2ae20(GM_CTX) {
    I2_FN(0x80B2AE20u);
    gptr sp = gm_frame_sp;
    R(4) = EBCM_RO_3EE0;
    LFS(0, R(4) + 208);
    LFS(1, R(4) + 212);
    LFS(31, R(4) + 224);
    NV_R(30, 1);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, R(28));
    LFS(2, R(3) + 3780);
    FS(3, F(2) - F(0));
    LFS(2, R(4) + 216);
    LFS(0, R(4) + 220);
    STFS(R(3) + 3792, 3);
    FS(1, F(1) + F(3));
    STFS(sp + 8, 1);
    LFS(1, R(3) + 3784);
    FS(1, F(2) + F(1));
    STFS(sp + 16, 0);
    STFS(sp + 12, 1);
    for (;;) {
        R(5) = sp + 8;
        R(3) = 270;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80B2AEACu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(31) + 3744, R(3));
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 0);
        }
        LFS(0, sp + 8);
        NV_R(29, R(29) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 6);
        NV_R(31, R(31) + 4);
        FS(0, F(0) + F(31));
        STFS(sp + 8, 0);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 2;
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = gm_u32(R(28) + 3744);
            R(0) = gm_u32(R(28) + 3740);
            gm_set_u32(R(3) + 1644, R(0));
        }
        R(0) = R(4) + 1;
        if (CMPS(R(0), 6) < 0) {
            R(3) = gm_u32(R(28) + 3744);
            R(0) = gm_u32(R(28) + 3748);
            gm_set_u32(R(3) + 1640, R(0));
        }
        if (CMPS(R(4), 0) >= 0) {
            R(3) = gm_u32(R(28) + 3748);
            R(0) = gm_u32(R(28) + 3744);
            gm_set_u32(R(3) + 1644, R(0));
        }
        R(0) = R(4) + 2;
        if (CMPS(R(0), 6) < 0) {
            R(3) = gm_u32(R(28) + 3748);
            R(0) = gm_u32(R(28) + 3752);
            gm_set_u32(R(3) + 1640, R(0));
        }
        { uint32_t a_ = R(4); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = gm_u32(R(28) + 3752);
            R(0) = gm_u32(R(28) + 3748);
            gm_set_u32(R(3) + 1644, R(0));
        }
        R(0) = R(4) + 3;
        if (CMPS(R(0), 6) < 0) {
            R(3) = gm_u32(R(28) + 3752);
            R(0) = gm_u32(R(28) + 3756);
            gm_set_u32(R(3) + 1640, R(0));
        }
        NV_R(28, R(28) + 12);
        R(4) = R(4) + 3;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(30);
}

/* 0x80B2AFB0: not read further (by use): calls fn_4_42C80, ebcm_2ae20, ebcm_2b490, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc; fields + 96, + 172, + 176, + 180, + 288, + 3768, + 3772, + 3796 */
static void ebcm_2afb0(GM_CTX) {
    I2_FN(0x80B2AFB0u);
    NV_R(31, EBCM_RO_3EE0);
    NV_R(30, R(3));
    LFS(1, R(31) + 228);
    LFS(4, R(3) + AC_POS_X);
    LFS(3, R(3) + AC_POS_Y);
    LFS(0, R(31) + 232);
    FS(1, F(1) + F(4));
    LFS(2, R(3) + AC_POS_Z);
    FS(0, F(3) - F(0));
    STFS(R(3) + 3768, 4);
    STFS(R(3) + 3772, 3);
    STFS(R(3) + 3776, 2);
    STFS(R(3) + 3780, 1);
    STFS(R(3) + 3784, 0);
    BL(0x80B2B004u, hle_fn_4_42C80);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1240);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2B018u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B2B020u, hle_fn_4_E3D0);
    LFS(1, R(31) + 248);
    R(0) = 0;
    LFS(0, R(30) + 3768);
    R(3) = R(30);
    LFS(3, R(31) + 236);
    LFS(2, R(31) + 240);
    FS(1, F(1) + F(0));
    LFS(0, R(31) + 244);
    STFS(R(30) + 2112, 3);
    STFS(R(30) + 2116, 2);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    gm_set_u8(R(30) + 3800, (uint8_t)R(0));
    gm_set_u8(R(30) + 3801, (uint8_t)R(0));
    gm_set_u32(R(30) + 3804, R(0));
    BL(0x80B2B05Cu, hle_fn_4_EA40);
    R(0) = (int8_t)R(3);
    LFS(1, R(30) + 3772);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(31) + 252);
    R(4) = R(30) + R(0);
    R(3) = R(30) + AC_POS_X;
    R(6) = gm_u32(R(4) + 3744);
    FS(0, F(1) - F(0));
    R(4) = R(30) + 3796;
    R(5) = 0;
    LFS(1, R(6) + 172);
    R(6) = 1;
    STFS(R(30) + AC_POS_X, 1);
    R(7) = -1;
    STFS(R(30) + AC_POS_Y, 0);
    BL(0x80B2B09Cu, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
    LFS(1, R(31) + 256);
    R(3) = 1;
    LFS(0, R(30) + 3796);
    R(0) = gm_u32(R(30) + AC_PROPERTIES);
    FS(0, F(1) + F(0));
    R(0) = R(0) & 0xFFFFFFF7u;
    gm_set_u32(R(30) + AC_PROPERTIES, R(0));
    STFS(R(30) + AC_POS_Y, 0);
}

/* 0x80B2B0E0: daEnBossCastleMorton_c::draw (vtable 0x80B78FB0 + 0x2C) */
static void ebcm_draw(GM_CTX) {
    hle_fn_800A8E10(ctx, base); return;
}

/* 0x80B2B0F0: not read further (by use): no calls; fields + 96 */
static void ebcm_2b0f0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBCM_SID_STARTWAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B2B110: not read further (by use): no calls; fields + 3780, + 3784, + 3808 */
static void ebcm_2b110(GM_CTX) {
    I2_FN(0x80B2B110u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = EBCM_DATA_8F74;
    R(6) = sp + 20;
    R(7) = 0;
    R(8) = 0;
    NV_R(30, EBCM_RO_3EE0);
    NV_R(31, R(30) + 112);
    LFS(0, R(31) + 60);
    NV_R(29, R(3));
    LFS(2, R(3) + 3784);
    LFS(3, R(3) + 3780);
    FS(0, F(2) + F(0));
    LFS(1, R(30) + 260);
    STFS(sp + 20, 3);
    STFS(sp + 28, 1);
    STFS(sp + 24, 0);
    { uint32_t ea_ = R(3) + 3808; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2B180u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(30) + 264);
    R(3) = R(29) + 3808;
    LFS(1, R(30) + 256);
    R(4) = sp + 8;
    LFS(0, R(30) + 268);
    R(5) = 0;
    STFS(sp + 8, 2);
    R(6) = 3;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(29) + 3808);
    R(12) = gm_u32(R(12) + 116);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2B1B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 3808);
    R(3) = R(29) + 3808;
    LFS(1, R(31) + 64);
    R(4) = 3;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2B1D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B2B1F0: daEnBossCastleMorton_c::execute (vtable 0x80B78FB0 + 0x20) */
static void ebcm_execute(GM_CTX) {
    I2_FN(0x80B2B1F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B2B218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 3708);
    if (CMPS(R(0), 0) > 0) {
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 3708, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80B2B238u, hle_fn_4_43810);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80B2B250: daEnBossCastleMorton_c::deleteReady (vtable 0x80B78FB0 + 0x38) */
static void ebcm_deleteReady(GM_CTX) {
    hle_fn_4_43810(ctx, base); return;
}

/* 0x80B2B260: daEnBossCastleMorton_c::doDelete (vtable 0x80B78FB0 + 0x14) */
static void ebcm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B2B270: not read further (by use): no calls; fields + 96, + 2120 */
static void ebcm_2b270(GM_CTX) {
    I2_FN(0x80B2B270u);
    R(0) = 3;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 2120, R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1204);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2B29Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2120);
    STFS(R(31) + AC_ACCEL_Y, 1);
    if (CMPS(R(0), 1) > 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80358144;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2B2C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803581C4;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2B2E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B2B300: not read further (by use): no calls; fields + 1876 */
static void ebcm_2b300(GM_CTX) {
    R(6) = gm_u32(R(3) + 1876);
    if (CMPS(R(6), 0) == 0) return;
    R(4) = 0x80B70000u;
    LFS(0, F_0_8);
    R(5) = R(4) + 16208;
    STFS(R(6) + 20, 0);
    LFS(0, R(5) + 4);
    R(4) = gm_u32(R(3) + 1876);
    LFS(1, R(5) + 8);
    STFS(R(4) + 24, 0);
    LFS(0, R(5) + 12);
    R(4) = gm_u32(R(3) + 1876);
    LFS(3, R(5) + 16);
    STFS(R(4) + 28, 1);
    LFS(2, R(5) + 20);
    R(4) = gm_u32(R(3) + 1876);
    LFS(1, R(5) + 24);
    STFS(R(4) + 32, 0);
    LFS(0, R(5) + 28);
    R(4) = gm_u32(R(3) + 1876);
    STFS(R(4) + 36, 3);
    R(4) = gm_u32(R(3) + 1876);
    STFS(R(4) + 40, 2);
    R(4) = gm_u32(R(3) + 1876);
    STFS(R(4) + 44, 1);
    R(3) = gm_u32(R(3) + 1876);
    STFS(R(3) + 48, 0);
}

/* 0x80B2B380: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebcm_2b380(GM_CTX) {
    R(4) = R(3);
    R(7) = EBCM_RO_3EE0;
    R(8) = R(7) + 112;
    LFS(1, R(8) + 76);
    R(5) = R(7) + 16;
    LFS(0, R(8) + 72);
    R(6) = R(7) + 0;
    LFS(3, R(8) + 84);
    R(7) = R(7) + 32;
    LFS(2, R(8) + 80);
    STFS(R(3) + 356, 0);
    STFS(R(3) + 360, 1);
    STFS(R(3) + 364, 2);
    STFS(R(3) + 368, 3);
    R(3) = R(3) + 492;
    hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c(ctx, base); return;
}

/* 0x80B2B3D0: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebcm_2b3d0(GM_CTX) {
    R(4) = R(3);
    R(7) = EBCM_RO_3EE0;
    LFS(1, R(7) + 276);
    R(5) = R(7) + 64;
    LFS(2, R(7) + 272);
    R(6) = R(7) + 48;
    LFS(0, R(7) + 280);
    R(7) = R(7) + 88;
    STFS(R(3) + 356, 2);
    STFS(R(3) + 360, 1);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c(ctx, base); return;
}

/* 0x80B2B410: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ebcm_2b410(GM_CTX) {
    I2_FN(0x80B2B410u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80B2B42Cu, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 24;
    R(4) = 8;
    BL(0x80B2B43Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80B2B448u, hle_fn_8016F130);
    R(3) = EBCM_RO_3F50;
    LFS(1, R(3) + 76);
    LFS(0, R(3) + 72);
    LFS(3, R(3) + 84);
    LFS(2, R(3) + 80);
    STFS(R(31) + 356, 0);
    STFS(R(31) + 360, 1);
    STFS(R(31) + 364, 2);
    STFS(R(31) + 368, 3);
}

/* 0x80B2B490: not read further (by use): no calls; fields + 3792 */
static void ebcm_2b490(GM_CTX) {
    GM_FN(0x80B2B490u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    LFS(0, R(3) + 3792);
    R(3) = EBCM_RO_3EE0;
    FS(2, F(1) - F(0));
    LFS(1, R(3) + 224);
    LFS(0, R(3) + 272);
    FS(1, F(2) / F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
        FU(0) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 12);
        return;
    }
    LFS(0, R(3) + 284);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        FU(1) = FU(0);
    }
    FU(0) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
}

/* 0x80B2B4F0: not read further (by use): no calls */
static void ebcm_2b4f0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_64_3FBC);
}

/* 0x80B2B500: not read further (by use): no calls; fields + 276, + 1876 */
static void ebcm_2b500(GM_CTX) {
    GM_FN(0x80B2B500u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80B70000u;
    LFS(0, F_0_3FF0);
    R(4) = 0;
    R(5) = gm_u32(R(3) + 1876);
    LFS(1, R(5) + 32);
    LFS(2, R(5) + 28);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    for (;;) {
        LFS(2, sp + 12);
        R(4) = R(4) + 1;
        LFS(1, R(3) + 276);
        FS(1, F(2) + F(1));
        STFS(sp + 12, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    R(3) = R(4);
}

/* 0x80B2B550: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 1540 */
static void ebcm_2b550(GM_CTX) {
    I2_FN(0x80B2B550u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2B578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B2B580u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B2B588u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B2B590u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_3FF0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80B2B5C0: not read further (by use): no calls; fields + 1280 */
static void ebcm_2b5c0(GM_CTX) {
    R(0) = 10;
    st16(base, (R(3) + 1280), R(0));
}

/* 0x80B2B5D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcm_noop_2b5d0(GM_CTX) {
    return;
}

/* 0x80B2B5E0: not read further (by use): no calls; fields + 96, + 1280 */
static void ebcm_2b5e0(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1280));
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBCM_SID_QUAKEFALL;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B2B604: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcm_noop_2b604(GM_CTX) {
    return;
}

/* 0x80B2B610: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ebcm_setAnim_b610(GM_CTX) {
    I2_FN(0x80B2B610u);
    gptr sp = gm_frame_sp;
    R(4) = EBCM_DATA_8F88;
    NV_R(31, EBCM_RO_3EE0);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B2B640u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B2B658u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 272);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B2B668u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 268);
    R(3) = R(30) + 1604;
    BL(0x80B2B674u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 272);
    LFS(0, R(31) + 312);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + AC_ACCEL_Y, 0);
}

/* 0x80B2B6B0: not read further (by use): no calls; fields + 96 */
static void ebcm_2b6b0(GM_CTX) {
    I2_FN(0x80B2B6B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1204);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2B6D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + AC_ACCEL_Y, 1);
}

/* 0x80B2B6F0: not read further (by use): calls HandleYSpeed, doSpriteMovement, fn_4_43DA0, checkFootEnm__5dBc_cFv, fn_4_43E00; fields + 96, + 1348, + 1540 */
static void ebcm_2b6f0(GM_CTX) {
    I2_FN(0x80B2B6F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2B718u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B2B720u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B2B728u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80B2B730u, hle_fn_4_43DA0);
    R(3) = R(31) + 492;
    BL(0x80B2B738u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80B70000u;
        R(3) = R(31);
        LFS(0, F_0_3FF0);
        STFS(R(31) + AC_SPEED_Y, 0);
        BL(0x80B2B754u, hle_fn_4_43E00);
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1290;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2B770u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCM_SID_QUAKE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2B78Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B2B7A0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib, ebcm_2b490 ..; fields + 172, + 1280 (by use) */
static void ebcm_setAnim_b7a0(GM_CTX) {
    I2_FN(0x80B2B7A0u);
    gptr sp = gm_frame_sp;
    R(4) = EBCM_DATA_8F94;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B2B7C8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B2B7E0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80B70000u);
    R(3) = R(31) + 1540;
    LFS(1, F_0_3FF0);
    R(4) = R(31) + 1604;
    BL(0x80B2B7F4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_3FEC);
    BL(0x80B2B804u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(30) + 16368);
    R(3) = 0x80430000u;
    STFS(R(31) + AC_SPEED_X, 0);
    R(4) = 0;
    R(5) = 1;
    R(6) = 0;
    STFS(R(31) + AC_SPEED_Y, 0);
    R(7) = 0;
    STFS(R(31) + AC_SPEED_Z, 0);
    R(3) = gm_u32(R(3) - 24568);
    BL(0x80B2B830u, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
    R(0) = 210;
    st16(base, (R(31) + 1280), R(0));
    LFS(1, R(31) + AC_POS_X);
    R(3) = R(31);
    BL(0x80B2B844u, hle_fn_4_EA40);
    R(0) = (int8_t)R(3);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    NV_R(30, R(3));
    R(3) = R(31) + R(0);
    R(4) = D_8099DC08;
    R(3) = gm_u32(R(3) + 3744);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2B870u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int8_t)R(30);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 0)) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + R(0);
        R(3) = gm_u32(R(3) + 3744);
        R(4) = D_8099DB48;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2B8A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = (int8_t)R(30);
    R(0) = R(3) + 1;
    if (CMPS(R(0), 6) < 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + R(0);
        R(3) = gm_u32(R(3) + 3744);
        R(4) = D_8099DB48;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2B8D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(31) + AC_POS_X;
    BL(0x80B2B8E8u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(30);
    R(5) = sp + 16;
    R(4) = 1396;
    R(6) = 0;
    BL(0x80B2B8FCu, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x80B2B920: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcm_noop_2b920(GM_CTX) {
    return;
}

/* 0x80B2B930: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 1280, + 1540 */
static void ebcm_2b930(GM_CTX) {
    I2_FN(0x80B2B930u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2B958u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B2B960u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B2B968u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B2B970u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_3FF0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1172);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2B9A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B2B9C0: not read further (by use): calls fn_800AD4F0, ebcm_2b490; fields + 172 */
static void ebcm_2b9c0(GM_CTX) {
    I2_FN(0x80B2B9C0u);
    NV_R(31, R(3));
    BL(0x80B2B9D8u, hle_fn_800AD4F0);
    LFS(1, R(31) + AC_POS_X);
    R(3) = R(31);
    BL(0x80B2B9E4u, hle_fn_4_EA40);
    R(0) = (int8_t)R(3);
    R(3) = 0x80B70000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, F_0_3FF0);
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 3744);
    STFS(R(3) + 1684, 0);
}

/* 0x80B2BA20: a tail call to fn_800AD710 (no StateID or vtable here refers to it) (by use) */
static void ebcm_thunk_2ba20(GM_CTX) {
    hle_fn_800AD710(ctx, base); return;
}

/* 0x80B2BA30: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv, fn_800AA480, HandleYSpeed, doSpriteMovement, checkHead__5dBc_cFUl, checkFootEnm__5dBc_cFv; fields + 96, + 236, + 258, + 260, + 916, + 1540, + 1752, + 1940 */
static void ebcm_2ba30(GM_CTX) {
    I2_FN(0x80B2BA30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2BA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1752);
    R(3) = R(31) + 1752;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2BA6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1604;
    BL(0x80B2BA74u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1940);
        if (CMPS(R(0), 2) != 0) {
            R(3) = R(31);
            BL(0x80B2BA90u, hle_fn_800AA480);
            R(0) = 2;
            gm_set_u32(R(31) + 1940, R(0));
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2BAACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBCM_SID_FIREHIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2BAC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_3 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BAE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358484;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BAF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) skip_3 = 1;
    }
    int skip_4 = 0;
    if (!skip_3) {
        R(3) = 0x80B70000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_3FF0);
        if (!wm_fge(GM_PASS, 1, 0)) {
            R(0) = gm_u32(R(31) + 1940);
            if (CMPS(R(0), 2) != 0) {
                skip_4 = 1;
            }
        }
        if (!skip_4) {
            R(3) = R(31);
            BL(0x80B2BB2Cu, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B2BB34u, hle_doSpriteMovement);
            skip_4 = 1;
        }
    }
    if (!skip_4) {
        R(3) = R(31);
        BL(0x80B2BB40u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B2BB48u, hle_doSpriteMovement);
    }
    R(0) = gm_u32(R(31) + 1940);
    if (CMPS(R(0), 2) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + 2752));
        R(0) = R(3) + 512;
        st16(base, (R(31) + 2752), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), 6144) > 0) {
            R(0) = 6144;
            st16(base, (R(31) + 2752), R(0));
        }
        R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        R(3) = R(31);
        R(0) = (int16_t)ld16(base, (R(31) + 2752));
        R(0) = R(4) + R(0);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1392);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BB98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1348);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BBACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BBC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EBCM_SID_FIREHIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BBDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1340);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2BBF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = 0;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B2BC0Cu, hle_checkHead__5dBc_cFUl);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_3FF0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 492;
    BL(0x80B2BC34u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1380);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BC50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1332);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BC64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 2720);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 2720, R(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = EBCM_RO_4020;
            LFS(0, R(3) + R(0));
            STFS(R(31) + AC_SPEED_Y, 0);
        } else {
            R(3) = 0x80B70000u;
            LFS(0, F_0_3FF0);
            R(3) = R(31);
            STFS(R(31) + AC_SPEED_Y, 0);
            R(4) = EBCM_SID_SHELLATKWAIT;
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2BCB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B2BCD0: not read further (by use): no calls */
static void ebcm_2bcd0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1296;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B2BCF0: not read further (by use): no calls */
static void ebcm_2bcf0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1294;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B2BD10: daEnBossCastleMorton_c::initializeState_ShellAtkWait (its StateID's, sinit) */
static void ebcm_initializeState_ShellAtkWait(GM_CTX) {
    return;
}

/* 0x80B2BD20: daEnBossCastleMorton_c::finalizeState_ShellAtkWait (its StateID's, sinit) */
static void ebcm_finalizeState_ShellAtkWait(GM_CTX) {
    return;
}

/* 0x80B2BD30: daEnBossCastleMorton_c::executeState_ShellAtkWait (its StateID's, sinit) */
static void ebcm_executeState_ShellAtkWait(GM_CTX) {
    I2_FN(0x80B2BD30u);
    R(5) = 0;
    NV_R(28, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + 2752));
    st16(base, (R(3) + AC_ANGLE_Z), R(5));
    R(0) = R(4) + R(0);
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2BD78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2BD8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    BL(0x80B2BD94u, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x80B2BD9Cu, hle_doSpriteMovement);
    LFS(1, R(28) + AC_POS_X);
    R(3) = R(28);
    BL(0x80B2BDA8u, hle_fn_4_EA40);
    R(3) = (int8_t)R(3);
    R(0) = R(3) + 1;
    if (CMPS(R(0), 6) == 0) {
        R(0) = 4;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    NV_R(30, 1);
    NV_R(31, R(28) + R(0));
    NV_R(29, 1);
    R(3) = gm_u32(R(31) + 3744);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2BDE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_8099DB48;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2BDF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 3744);
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BE14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_8099DB88;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BE2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) == 0) {
        R(3) = gm_u32(R(31) + 3744);
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BE54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_8099DBC8;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BE6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    R(3) = R(28) + 492;
    BL(0x80B2BE80u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 1380);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BE9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 1332);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2BEB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0x80B70000u;
        LFS(1, R(28) + AC_SPEED_Y);
        LFS(0, F_0_3FF0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            if (CMPS(R(30), 0) == 0) {
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EBCM_SID_SHELLATK;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B2BEE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(3) = 0x80B70000u;
                LFS(0, F_1_5);
                STFS(R(28) + AC_SPEED_Y, 0);
            }
        }
    }
}

/* 0x80B2BF20: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 288, + 1280 */
static void ebcm_2bf20(GM_CTX) {
    I2_FN(0x80B2BF20u);
    gptr sp = gm_frame_sp;
    R(4) = 240;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    st16(base, (R(3) + 1280), R(4));
    R(4) = R(3) + AC_POS_X;
    R(0) = R(0) & 0xFFFFFDFFu;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
    BL(0x80B2BF50u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = 1;
    R(4) = EBCM_RO_3F50;
    R(6) = 0x80B70000u;
    LFS(1, R(4) + 88);
    R(5) = rotl32(R(3), 2) & 0x3FCu;
    LFS(2, F_0_3_4034);
    R(4) = sp + 8;
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    LFS(0, R(4) + R(5));
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    STFS(R(31) + AC_ACCEL_F, 2);
    STFS(R(31) + AC_SPEED_MAX_X, 0);
    gm_set_u8(R(31) + 3801, (uint8_t)R(0));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B2BFB0: not read further (by use): no calls; fields + 288 */
static void ebcm_2bfb0(GM_CTX) {
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
}

/* 0x80B2BFC0: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, fn_800AAF80 ..; fields + 96, + 172, + 232, + 244, + 258, + 840, + 864, + 1280 */
static void ebcm_2bfc0(GM_CTX) {
    I2_FN(0x80B2BFC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B2BFDCu, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B2BFE4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B2BFECu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B2BFF4u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 3801);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1380);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2C01Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1332);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2C030u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 0x80B70000u;
        R(0) = 1;
        LFS(0, F_0_3FF0);
        STFS(R(31) + AC_SPEED_Y, 0);
        gm_set_u8(R(31) + 3801, (uint8_t)R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(31) + 3801, (uint8_t)R(0));
    }
    R(3) = R(31) + 492;
    NV_R(30, 0);
    R(4) = 0;
    BL(0x80B2C060u, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80B2C070u, hle_fn_800AAF80);
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1298;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2C08Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) + AC_SPEED_X);
        NV_R(30, 1);
        LFS(0, R(31) + AC_SPEED_MAX_X);
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        R(0) = gm_u8(R(31) + 840);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        STFS(R(31) + AC_SPEED_X, 1);
        STFS(R(31) + AC_SPEED_MAX_X, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2C0C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(30);
    R(3) = R(31);
    R(0) = R(0) | R(30);
    R(4) = rotl32(R(0), 1) & 0x1u;
    BL(0x80B2C0DCu, hle_fn_4_43C20);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2C0F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 864);
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(31) + 2752));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(0) = R(3) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 2) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBCM_BSS_D7D4;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2C178u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        return;
    }
    R(4) = gm_u32(R(31) + 3744);
    R(3) = gm_u32(R(31) + 3764);
    R(0) = ld16(base, (R(31) + 1280));
    LFS(2, R(4) + 172);
    LFS(1, R(3) + 172);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    LFS(0, R(31) + AC_POS_X);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B2C190: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 258, + 840 (by use) */
static void ebcm_setAnim_c190(GM_CTX) {
    I2_FN(0x80B2C190u);
    gptr sp = gm_frame_sp;
    R(4) = EBCM_DATA_8FA4;
    NV_R(31, EBCM_RO_3EE0);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B2C1C0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B2C1D8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 272);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B2C1E8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 268);
    R(3) = R(30) + 1604;
    BL(0x80B2C1F4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 0;
    gm_set_u8(R(30) + 1074, (uint8_t)R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2C210u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 272);
    R(3) = R(30);
    LFS(0, R(31) + 344);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 1);
    BL(0x80B2C230u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(0, R(31) + 348);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    STFS(R(30) + AC_POS_Z, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2C250u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    NV_R(31, 1);
    R(0) = gm_u8(R(4) + R(0));
    gm_set_u32(R(30) + 1940, R(31));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(30);
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1432);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2C288u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(30) + 864, R(31));
}

/* 0x80B2C2B0: not read further (by use): no calls */
static void ebcm_2c2b0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1210;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B2C2D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcm_noop_2c2d0(GM_CTX) {
    return;
}

/* 0x80B2C2E0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkZoneBoundaries__13dStageActor_cFUi, checkHead__5dBc_cFUl; fields + 96, + 236, + 864, + 1348, + 1540 */
static void ebcm_2c2e0(GM_CTX) {
    I2_FN(0x80B2C2E0u);
    NV_R(31, EBCM_RO_3EE0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2C314u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B2C31Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B2C324u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1356);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2C338u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(30) + 492;
            BL(0x80B2C3C0u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            LFS(1, R(31) + 268);
            R(12) = gm_u32(R(12) + 1360);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2C3E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1399;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2C3FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(30) + 864);
            LFS(1, R(31) + 352);
            LFS(0, R(31) + 356);
            R(0) = R(3) + 1;
            STFS(R(30) + AC_SPEED_Y, 1);
            STFS(R(30) + AC_ACCEL_Y, 0);
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 628, R(0));
            R(3) = R(30);
            R(4) = 0;
            BL(0x80B2C430u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            return;
        }
        return;
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80B2C364u, hle_checkHead__5dBc_cFUl);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 272);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 272);
    if (!wm_fle(GM_PASS, 1, 0)) {
        return;
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(3) = gm_u32(R(3) + 24);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = 1;
    gm_set_u32(R(3) + 980, R(0));
    gm_set_u32(R(3) + 1116, R(0));
    R(3) = gm_u32(R(30) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B2C450: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, ebcm_2b500 ..; fields + 96, + 172, + 840, + 1528, + 1876, + 3792 (by use) */
static void ebcm_setAnim_c450(GM_CTX) {
    I2_FN(0x80B2C450u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, EBCM_RO_3EE0);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1876);
    gm_set_u32(sp + 24, R(0));
    R(4) = gm_u32(R(4) + 12);
    gm_set_u32(sp + 32, R(0));
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B2C498u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1604;
        R(4) = R(30) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B2C4B0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 272);
        R(3) = R(30) + 1540;
        R(4) = R(30) + 1604;
        BL(0x80B2C4C0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 268);
        R(3) = R(30) + 1604;
        BL(0x80B2C4CCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = gm_u32(R(30) + 1528);
    NV_R(29, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2C4E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2C500u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = gm_u32(R(30) + 1876);
        LFS(1, R(3) + 28);
        LFS(0, R(3) + 32);
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
    } else {
        R(3) = gm_u32(R(30) + 1876);
        LFS(1, R(3) + 44);
        LFS(0, R(3) + 48);
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
    }
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x80B2C54Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    BL(0x80B2C558u, hle_fn_4_EAB0);
    LFS(1, R(30) + AC_POS_X);
    NV_R(29, R(3));
    R(3) = R(30);
    BL(0x80B2C568u, hle_fn_4_EA40);
    R(0) = R(29) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    R(4) = gm_u8(R(30) + 840);
    R(5) = (int8_t)R(3);
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(0) = R(5) ^ 0x80000000u;
    R(3) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    { uint32_t ea_ = (R(31) + 304); FU(6) = ld64(base, ea_); }
    { uint32_t a_ = R(3); R(3) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
    gm_set_u32(sp + 28, R(0));
    R(0) = R(3) ^ 0x80000000u;
    FS(3, F(0) - F(6));
    gm_set_u32(sp + 36, R(0));
    LFS(2, sp + 16);
    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
    FS(5, F(3) * F(2));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(4, F(1) - F(6));
    LFS(2, R(31) + 224);
    FS(0, F(0) - F(6));
    LFS(3, R(30) + AC_POS_X);
    FS(4, F(5) * F(4));
    LFS(1, R(30) + 3792);
    FS(0, F(2) * F(0));
    FS(3, F(3) + F(4));
    FS(0, F(1) + F(0));
    cr_fcmp(ctx, 0, F(3), F(0));
    int skip_5 = 0;
    if (!CR_BIT(ctx, 0)) {
        R(0) = R(5) + 1;
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(6));
        FS(0, F(2) * F(0));
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (!CR_BIT(ctx, 1)) skip_5 = 1;
    }
    if (!skip_5) {
        R(0) = R(5) + R(3);
        { uint32_t ea_ = (R(31) + 304); FU(2) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        LFS(0, R(31) + 272);
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(1) = FU(0);
        } else {
            LFS(0, R(31) + 284);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                FU(1) = FU(0);
            }
        }
        FU(0) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 44);
    }
    R(0) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(0));
    LFS(0, sp + 20);
    R(0) = R(29) ^ 0x80000000u;
    { uint32_t ea_ = (R(31) + 304); FU(6) = ld64(base, ea_); }
    R(3) = R(30);
    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
    LFS(2, R(31) + 224);
    FS(3, F(1) - F(6));
    gm_set_u32(sp + 28, R(0));
    LFS(4, R(30) + 3792);
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    FS(5, F(2) * F(3));
    STFS(R(30) + AC_SPEED_Y, 0);
    LFS(3, R(31) + 212);
    FS(1, F(1) - F(6));
    LFS(2, R(30) + AC_POS_X);
    FS(0, F(4) + F(5));
    FS(0, F(3) + F(0));
    FS(0, F(0) - F(2));
    FS(0, F(0) / F(1));
    STFS(R(30) + AC_SPEED_X, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2C6ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1372);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2C6C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B2C6E0: a tail call to fn_4_44140 (no StateID or vtable here refers to it) (by use) */
static void ebcm_thunk_2c6e0(GM_CTX) {
    hle_fn_4_44140(ctx, base); return;
}

/* 0x80B2C6F0: not read further (by use): calls HandleYSpeed, doSpriteMovement, fn_800AA150, fn_800AA620, checkFootEnm__5dBc_cFv; fields + 96, + 236, + 1540 */
static void ebcm_2c6f0(GM_CTX) {
    I2_FN(0x80B2C6F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2C720u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(31, R(31) + AC_SPEED_Y);
    R(3) = R(31);
    BL(0x80B2C72Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B2C734u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2C748u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B2C750u, hle_fn_800AA150);
    R(3) = R(31);
    R(4) = 1024;
    BL(0x80B2C75Cu, hle_fn_800AA620);
    R(3) = R(31) + 492;
    BL(0x80B2C764u, hle_checkFootEnm__5dBc_cFv);
    R(3) = 0x80B70000u;
    LFS(1, F_0_3FF0);
    cr_fcmp(ctx, 0, F(31), F(1));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + AC_SPEED_Y);
        if (wm_fle(GM_PASS, 0, 1)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBCM_BSS_D6D4;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2C7A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B2C7C0: not read further (by use): calls fn_800ABFD0 */
static void ebcm_2c7c0(GM_CTX) {
    I2_FN(0x80B2C7C0u);
    NV_R(31, R(3));
    BL(0x80B2C7D8u, hle_fn_800ABFD0);
    R(0) = 0;
    gm_set_u8(R(31) + 3801, (uint8_t)R(0));
}

/* 0x80B2C800: not read further (by use): no calls */
static void ebcm_2c800(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 3800, (uint8_t)R(0));
    gm_set_u8(R(3) + 3801, (uint8_t)R(0));
}

/* 0x80B2C810: not read further (by use): calls fn_800AC0B0; fields + 3801 */
static void ebcm_2c810(GM_CTX) {
    I2_FN(0x80B2C810u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 3801);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    gm_set_u8(R(3) + 3800, (uint8_t)R(0));
    BL(0x80B2C838u, hle_fn_800AC0B0);
    R(0) = 1;
    gm_set_u8(R(31) + 3801, (uint8_t)R(0));
}

/* 0x80B2C860: not read further (by use): calls fn_800ACC20, ebcm_2b490; fields + 172 */
static void ebcm_2c860(GM_CTX) {
    I2_FN(0x80B2C860u);
    NV_R(31, R(3));
    BL(0x80B2C878u, hle_fn_800ACC20);
    LFS(1, R(31) + AC_POS_X);
    R(3) = R(31);
    BL(0x80B2C884u, hle_fn_4_EA40);
    R(0) = (int8_t)R(3);
    R(3) = 0x80B70000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, F_1_3FEC);
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 3744);
    STFS(R(3) + 1684, 0);
}

/* 0x80B2C8C0: a tail call to fn_800ACD60 (no StateID or vtable here refers to it) (by use) */
static void ebcm_thunk_2c8c0(GM_CTX) {
    hle_fn_800ACD60(ctx, base); return;
}

/* 0x80B2C8D0: not read further (by use): calls checkHead__5dBc_cFUl; fields + 96, + 220, + 224, + 228, + 236, + 864, + 916, + 1280 */
static void ebcm_2c8d0(GM_CTX) {
    I2_FN(0x80B2C8D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2C900u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1208);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2C914u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    FU(31) = FU(1);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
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
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1224);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2C944u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) != 0) {
                skip_7 = 1;
            }
            if (!skip_7) {
                LFS(0, R(31) + 2724);
                R(4) = R(3) ^ 0x80000000u;
                R(3) = 0x43300000u;
                LFS(1, R(31) + 2728);
                FS(6, F(31) - F(0));
                gm_set_u32(sp + 12, R(4));
                R(5) = 0x80B70000u;
                LFS(0, R(31) + 2732);
                gm_set_u32(sp + 8, R(3));
                FS(3, F(31) - F(1));
                gm_set_u32(sp + 20, R(4));
                FS(1, F(31) - F(0));
                { uint32_t ea_ = (R(5) + 16400); FU(5) = ld64(base, ea_); }
                R(0) = 2;
                gm_set_u32(sp + 16, R(3));
                { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                FS(4, F(2) - F(5));
                gm_set_u32(sp + 28, R(4));
                FS(2, F(0) - F(5));
                gm_set_u32(sp + 24, R(3));
                FS(4, F(6) / F(4));
                { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
                gm_set_u32(R(31) + 864, R(0));
                STFS(R(31) + 2736, 4);
                FS(0, F(0) - F(5));
                FS(2, F(3) / F(2));
                STFS(R(31) + 2740, 2);
                FS(0, F(1) / F(0));
                STFS(R(31) + 2744, 0);
                skip_7 = 1;
            }
        }
        if (!skip_7) {
            LFS(2, R(31) + AC_SCALE_Y);
            LFS(0, R(31) + 2740);
            LFS(5, R(31) + AC_SCALE_X);
            FS(3, F(2) + F(0));
            LFS(4, R(31) + 2736);
            LFS(2, R(31) + AC_SCALE_Z);
            LFS(0, R(31) + 2744);
            FS(4, F(5) + F(4));
            cr_fcmp(ctx, 0, F(3), F(1));
            FS(0, F(2) + F(0));
            STFS(R(31) + AC_SCALE_X, 4);
            STFS(R(31) + AC_SCALE_Y, 3);
            STFS(R(31) + AC_SCALE_Z, 0);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                STFS(R(31) + AC_SCALE_X, 1);
                R(3) = R(31);
                STFS(R(31) + AC_SCALE_Y, 1);
                R(4) = EBCM_SID_SHELLATK_ST;
                STFS(R(31) + AC_SCALE_Z, 1);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B2CA30u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B2CA44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B2CA50u, hle_checkHead__5dBc_cFUl);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_3FF0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
}

/* 0x80B2CA90: a tail call to fn_800ACF20 (no StateID or vtable here refers to it) (by use) */
static void ebcm_thunk_2ca90(GM_CTX) {
    hle_fn_800ACF20(ctx, base); return;
}

/* 0x80B2CAA0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcm_noop_2caa0(GM_CTX) {
    return;
}

/* 0x80B2CAB0: not read further (by use): calls fn_800AD000, checkHead__5dBc_cFUl; fields + 236 */
static void ebcm_2cab0(GM_CTX) {
    I2_FN(0x80B2CAB0u);
    NV_R(31, R(3));
    BL(0x80B2CAC8u, hle_fn_800AD000);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B2CAD4u, hle_checkHead__5dBc_cFUl);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_3FF0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
}

/* 0x80B2CB10: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, removeFromList__13ActivePhysicsFv; fields + 96, + 258, + 840, + 1888 (by use) */
static void ebcm_setAnim_cb10(GM_CTX) {
    I2_FN(0x80B2CB10u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBCM_RO_3EE0);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1888);
    if (CMPS(R(4), 0) != 0) {
        R(4) = gm_u32(R(4) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(3) + 1536;
            BL(0x80B2CB50u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(30) + 1604;
            R(4) = R(30) + 1540;
            R(5) = sp + 8;
            R(6) = 0;
            BL(0x80B2CB68u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 284);
            R(3) = R(30) + 1540;
            R(4) = R(30) + 1604;
            BL(0x80B2CB78u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 268);
            R(3) = R(30) + 1604;
            BL(0x80B2CB84u, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
    }
    LFS(0, R(31) + 272);
    R(3) = R(30);
    STFS(R(30) + AC_SPEED_X, 0);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x80B2CBA0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2CBB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    NV_R(31, 1);
    R(0) = gm_u8(R(4) + R(0));
    gm_set_u32(R(30) + 1940, R(31));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(30) + 328;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    BL(0x80B2CBE4u, hle_removeFromList__13ActivePhysicsFv);
    gm_set_u32(R(30) + 864, R(31));
}

/* 0x80B2CC00: not read further (by use): calls fn_800AE500, ActivePhysics_AddToList */
static void ebcm_2cc00(GM_CTX) {
    I2_FN(0x80B2CC00u);
    NV_R(31, R(3));
    BL(0x80B2CC18u, hle_fn_800AE500);
    R(3) = R(31) + 328;
    BL(0x80B2CC20u, hle_ActivePhysics_AddToList);
}

/* 0x80B2CC40: not read further (by use): calls fn_800AE510, search__7fBase_cF6ActorsP7fBase_c, fn_2_ABB10, fn_2_ABAF0, ebcm_2b110; fields + 864, + 1280, + 3744, + 3748, + 3752, + 3756, + 3760, + 3764 */
static void ebcm_2cc40(GM_CTX) {
    I2_FN(0x80B2CC40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B2CC5Cu, hle_fn_800AE510);
    R(3) = 30;
    R(4) = 0;
    BL(0x80B2CC68u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(0) = gm_u32(R(31) + 864);
    NV_R(30, R(3));
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            if (CMPS(R(3), 0) != 0) {
                BL(0x80B2CCE8u, hle_fn_2_ABB10);
                R(3) = 128;
                R(0) = 0x43300000u;
                R(3) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(3));
                R(4) = 0x80B70000u;
                gm_set_u32(sp + 8, R(0));
                R(3) = R(30);
                { uint32_t ea_ = (R(4) + 16400); FU(2) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                FS(0, F(0) - F(2));
                FS(0, F(0) * F(1));
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
                NV_R(30, gm_u32(sp + 20));
                BL(0x80B2CD24u, hle_fn_2_ABAF0);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(30, 128);
                }
                R(3) = gm_u32(R(31) + 3744);
                gm_set_u8(R(3) + 1636, (uint8_t)R(30));
                R(3) = gm_u32(R(31) + 3748);
                gm_set_u8(R(3) + 1636, (uint8_t)R(30));
                R(3) = gm_u32(R(31) + 3752);
                gm_set_u8(R(3) + 1636, (uint8_t)R(30));
                R(3) = gm_u32(R(31) + 3756);
                gm_set_u8(R(3) + 1636, (uint8_t)R(30));
                R(3) = gm_u32(R(31) + 3760);
                gm_set_u8(R(3) + 1636, (uint8_t)R(30));
                R(3) = gm_u32(R(31) + 3764);
                gm_set_u8(R(3) + 1636, (uint8_t)R(30));
            }
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31);
                BL(0x80B2CD74u, hle_fn_4_E6C0);
            }
            return;
        }
        return;
    }
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2CC9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80999CAC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2CCB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = gm_u32(R(31) + 864);
    R(0) = 110;
    st16(base, (R(31) + 1280), R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B2CD90: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 288, + 1280 (by use) */
static void ebcm_playSound_cd90(GM_CTX) {
    I2_FN(0x80B2CD90u);
    gptr sp = gm_frame_sp;
    R(4) = 6;
    R(5) = 0x80430000u;
    R(0) = 0;
    NV_R(30, R(3));
    gm_set_u32(R(3) + 3804, R(4));
    R(4) = R(30) + 3780;
    st16(base, (R(3) + 1280), R(0));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    BL(0x80B2CDCCu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1404;
    R(6) = 0;
    BL(0x80B2CDE0u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    R(3) = gm_u32(R(30) + AC_PROPERTIES);
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
    R(0) = R(3) | 0x8u;
    gm_set_u32(R(30) + AC_PROPERTIES, R(0));
}

/* 0x80B2CE10: a tail call to fn_800AE660 (no StateID or vtable here refers to it) (by use) */
static void ebcm_thunk_2ce10(GM_CTX) {
    hle_fn_800AE660(ctx, base); return;
}

/* 0x80B2CE20: not read further (by use): calls ebcm_2b550; fields + 96, + 864, + 1280, + 3804 */
static void ebcm_2ce20(GM_CTX) {
    I2_FN(0x80B2CE20u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) != 0) {
        return;
    }
    BL(0x80B2CE44u, hle_fn_4_EB00);
    R(3) = gm_u32(R(31) + 3804);
    if (CMPS(R(3), 0) != 0) {
        R(0) = ld16(base, (R(31) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(3) - 1;
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            gm_set_u32(R(31) + 3804, R(3));
            R(3) = R(31) + R(0);
            R(4) = D_8099DB08;
            R(3) = gm_u32(R(3) + 3744);
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2CE88u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 9;
            st16(base, (R(31) + 1280), R(0));
        }
    }
    R(0) = gm_u32(R(31) + 3804);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCM_SID_DEMOAWAKEEND;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2CEB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B2CED0: daEnBossCastleMorton_c::initializeState_DemoAwakeEnd (its StateID's, sinit) */
static void ebcm_initializeState_DemoAwakeEnd(GM_CTX) {
    I2_FN(0x80B2CED0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1204);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2CEF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + AC_ACCEL_Y, 1);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 936);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2CF0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B2CF30: daEnBossCastleMorton_c::finalizeState_DemoAwakeEnd (its StateID's, sinit) */
static void ebcm_finalizeState_DemoAwakeEnd(GM_CTX) {
    R(4) = gm_u32(R(3) + 3744);
    R(0) = 0;
    gm_set_u8(R(4) + 1636, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 3748);
    gm_set_u8(R(4) + 1636, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 3752);
    gm_set_u8(R(4) + 1636, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 3756);
    gm_set_u8(R(4) + 1636, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 3760);
    gm_set_u8(R(4) + 1636, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 3764);
    gm_set_u8(R(3) + 1636, (uint8_t)R(0));
}

/* 0x80B2CF70: daEnBossCastleMorton_c::executeState_DemoAwakeEnd (its StateID's, sinit) */
static void ebcm_executeState_DemoAwakeEnd(GM_CTX) {
    I2_FN(0x80B2CF70u);
    gptr sp = gm_frame_sp;
    R(6) = 0x43300000u;
    R(5) = 0x80B70000u;
    R(4) = D_8093A338;
    { uint32_t ea_ = (R(5) + 16456); FU(2) = ld64(base, ea_); }
    LFS(1, R(4) + 132);
    NV_R(31, R(3));
    R(7) = gm_u32(R(3) + 3744);
    gm_set_u32(sp + 8, R(6));
    R(0) = gm_u8(R(7) + 1636);
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(6));
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    gm_set_u8(R(7) + 1636, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 3748);
    R(0) = gm_u8(R(4) + 1636);
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    gm_set_u8(R(4) + 1636, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 3752);
    R(0) = gm_u8(R(4) + 1636);
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 44);
    gm_set_u8(R(4) + 1636, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 3756);
    R(0) = gm_u8(R(4) + 1636);
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 52);
    gm_set_u8(R(4) + 1636, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 3760);
    R(0) = gm_u8(R(4) + 1636);
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 60);
    gm_set_u8(R(4) + 1636, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 3764);
    R(0) = gm_u8(R(4) + 1636);
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 64; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 68);
    gm_set_u8(R(4) + 1636, (uint8_t)R(0));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2D14Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(31, R(31) + 236);
            R(3) = R(31);
            BL(0x80B2D158u, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B2D160u, hle_doSpriteMovement);
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1324);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2D174u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x80B2D17Cu, hle_fn_800AA150);
            R(3) = R(31);
            R(4) = 1024;
            BL(0x80B2D188u, hle_fn_800AA620);
            R(3) = 0x80B70000u;
            LFS(1, F_0_3FF0);
            cr_fcmp(ctx, 0, F(31), F(1));
            if (!CR_BIT(ctx, 1)) {
                return;
            }
            LFS(0, R(31) + 236);
            if (!wm_fle(GM_PASS, 0, 1)) {
                return;
            }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1508);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2D1BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 3;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(0) = ld16(base, (R(3) + 1280));
            R(4) = (int16_t)ld16(base, (R(3) + 256));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(0) = R(4) + 6544;
            st16(base, (R(3) + 256), R(0));
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(0) = 0;
            st16(base, (R(3) + 256), R(0));
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 1520);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2D1F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 4;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(0) = ld16(base, (R(3) + 1280));
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 1532);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2D220u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 5;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2D23Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x80B2D244u, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B2D24Cu, hle_doSpriteMovement);
            R(3) = R(31);
            BL(0x80B2D254u, hle_fn_4_43DA0);
            R(3) = R(31) + 492;
            BL(0x80B2D25Cu, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(4) = 0x80B70000u;
            R(3) = R(31);
            LFS(0, F_0_3FF0);
            STFS(R(31) + 236, 0);
            BL(0x80B2D278u, hle_fn_4_43E00);
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(4) = 1290;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2D294u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1544);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2D2A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 6;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 6) == 0) {
            BL(0x80B2D2B8u, hle_fn_4_EB00);
            return;
        }
        return;
    }
    BL(0x80B2D0DCu, hle_fn_4_EB00);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2D0F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80B2D100u, hle_fn_800AA620);
    NV_R(30, R(3));
    R(3) = R(31) + 1604;
    BL(0x80B2D10Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    if (CMPS(R(30), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 948);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2D130u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B2D2E0: daEnBossCastleMorton_c::initializeState_StartWait (its StateID's, sinit) */
static void ebcm_initializeState_StartWait(GM_CTX) {
    R(0) = 130;
    st16(base, (R(3) + 1280), R(0));
}

/* 0x80B2D2F0: daEnBossCastleMorton_c::finalizeState_StartWait (its StateID's, sinit) */
static void ebcm_finalizeState_StartWait(GM_CTX) {
    return;
}

/* 0x80B2D300: daEnBossCastleMorton_c::executeState_StartWait (its StateID's, sinit) */
static void ebcm_executeState_StartWait(GM_CTX) {
    I2_FN(0x80B2D300u);
    NV_R(31, R(3));
    BL(0x80B2D318u, hle_fn_4_EB00);
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1172);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2D338u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B2D350: not read further (by use): calls querySomething__Q23m3d6fanm_cFv; fields + 1348 */
static void ebcm_2d350(GM_CTX) {
    I2_FN(0x80B2D350u);
    R(4) = 0x80B70000u;
    LFS(1, F_53);
    NV_R(31, R(3));
    R(3) = R(3) + 1604;
    BL(0x80B2D374u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1398;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2D398u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B2D3B0: not read further (by use): no calls */
static void ebcm_2d3b0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1289;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B2D3D0: not read further (by use): no calls */
static void ebcm_2d3d0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_15_4058);
}

/* 0x80B2D3E0: not read further (by use): no calls */
static void ebcm_2d3e0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_14);
}

/* 0x80B2D3F0: not read further (by use): no calls */
static void ebcm_2d3f0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_10_4060);
}

/* 0x80B2D400: not read further (by use): no calls */
static void ebcm_2d400(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1_3FEC);
}

/* 0x80B2D410: not read further (by use): no calls */
static void ebcm_2d410(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1_3FEC);
}

/* 0x80B2D420: not read further (by use): no calls */
static void ebcm_2d420(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_M1_4004);
}

/* 0x80B2D430: not read further (by use): no calls */
static void ebcm_2d430(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_10_4060);
}

/* 0x80B2D440: not read further (by use): no calls; fields + 96 */
static void ebcm_2d440(GM_CTX) {
    I2_FN(0x80B2D440u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1188);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2D45Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)R(3);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
}

/* 0x80B2D480: not read further (by use): no calls */
static void ebcm_2d480(GM_CTX) {
    R(3) = 0;
}

/* 0x80B2D490: daEnBossCastleMorton_c::dtor (vtable 0x80B78FB0 + 0x48) */
static void ebcm_dtor(GM_CTX) {
    I2_FN(0x80B2D490u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0xEE0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80B2D4D8u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80B2D4ECu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x80B2D500u, hle_fn_800A8B10);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80B2D510u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80B2D530: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebcm_sinit(GM_CTX) {
    I2_FN(0x80B2D530u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 624;
    NV_R(27, EBCM_PROFILE);
    R(3) = EBCM_RO_3EE0;
    NV_R(23, gm_u32(R(27) + 1936));
    LFS(4, R(3) + 268);
    NV_R(24, R(27) + 56);
    R(7) = R(27) + 1936;
    R(6) = R(27) + 1948;
    LFS(3, R(3) + 284);
    R(5) = R(27) + 1960;
    LFS(2, R(3) + 344);
    NV_R(26, EBCM_BSS_A770);
    LFS(1, R(3) + 388);
    R(4) = R(27) + 2476;
    LFS(0, R(3) + 392);
    R(3) = R(26) + 16;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(27) + 1948);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1960);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(sp + 32, 4);
    STFS(sp + 36, 3);
    STFS(R(24) + 20, 4);
    STFS(R(24) + 24, 3);
    STFS(sp + 24, 4);
    STFS(sp + 28, 2);
    STFS(R(24) + 28, 4);
    STFS(R(24) + 32, 2);
    STFS(sp + 16, 4);
    STFS(sp + 20, 1);
    STFS(R(24) + 36, 4);
    STFS(R(24) + 40, 1);
    STFS(sp + 8, 4);
    STFS(sp + 12, 0);
    STFS(R(24) + 44, 4);
    STFS(R(24) + 48, 0);
    gm_set_u32(sp + 544, R(23));
    gm_set_u32(sp + 548, R(12));
    gm_set_u32(sp + 552, R(11));
    gm_set_u32(sp + 556, R(10));
    gm_set_u32(sp + 560, R(9));
    gm_set_u32(sp + 564, R(8));
    gm_set_u32(sp + 568, R(7));
    gm_set_u32(sp + 572, R(6));
    gm_set_u32(sp + 576, R(0));
    BL(0x80B2D614u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 16;
    NV_R(23, gm_u32(sp + 568));
    NV_R(28, EBCM_DATA_9B68);
    R(12) = gm_u32(sp + 572);
    NV_R(29, 0x80B30000u);
    R(11) = gm_u32(sp + 576);
    R(4) = R(29) - 7792;
    R(10) = gm_u32(sp + 556);
    R(5) = R(26) + 0;
    R(9) = gm_u32(sp + 560);
    R(8) = gm_u32(sp + 564);
    R(7) = gm_u32(sp + 544);
    R(6) = gm_u32(sp + 548);
    R(0) = gm_u32(sp + 552);
    gm_set_u32(R(26) + 16, R(28));
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B2D67Cu, __register_global_object_80B1CAC0);
    R(3) = R(27) + 1972;
    R(6) = R(27) + 1984;
    R(5) = R(27) + 1996;
    NV_R(23, gm_u32(R(27) + 1972));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 2520;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 80;
    R(10) = gm_u32(R(27) + 1984);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1996);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 508, R(23));
    gm_set_u32(sp + 512, R(12));
    gm_set_u32(sp + 516, R(11));
    gm_set_u32(sp + 520, R(10));
    gm_set_u32(sp + 524, R(9));
    gm_set_u32(sp + 528, R(8));
    gm_set_u32(sp + 532, R(7));
    gm_set_u32(sp + 536, R(6));
    gm_set_u32(sp + 540, R(0));
    BL(0x80B2D6DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 80;
    NV_R(23, gm_u32(sp + 532));
    R(12) = gm_u32(sp + 536);
    R(4) = R(29) - 7792;
    R(11) = gm_u32(sp + 540);
    R(5) = R(26) + 64;
    R(10) = gm_u32(sp + 520);
    R(9) = gm_u32(sp + 524);
    R(8) = gm_u32(sp + 528);
    R(7) = gm_u32(sp + 508);
    R(6) = gm_u32(sp + 512);
    R(0) = gm_u32(sp + 516);
    gm_set_u32(R(26) + 80, R(28));
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B2D738u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2008;
    R(4) = R(27) + 2020;
    R(3) = R(27) + 2032;
    R(11) = gm_u32(R(27) + 2008);
    R(10) = gm_u32(R(5) + 4);
    NV_R(30, R(27) + 2560);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2020);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2032);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 472, R(11));
    gm_set_u32(sp + 476, R(10));
    gm_set_u32(sp + 480, R(9));
    gm_set_u32(sp + 484, R(8));
    gm_set_u32(sp + 488, R(7));
    gm_set_u32(sp + 492, R(6));
    gm_set_u32(sp + 496, R(5));
    gm_set_u32(sp + 500, R(4));
    gm_set_u32(sp + 504, R(0));
    BL(0x80B2D794u, hle_fn_4_11890);
    NV_R(24, R(3));
    R(4) = R(30);
    R(3) = R(26) + 140;
    BL(0x80B2D7A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 140;
    NV_R(23, gm_u32(sp + 496));
    R(12) = gm_u32(sp + 500);
    R(11) = gm_u32(sp + 504);
    NV_R(30, EBCM_DATA_9B34);
    R(10) = gm_u32(sp + 484);
    NV_R(31, 0x80B30000u);
    R(9) = gm_u32(sp + 488);
    R(4) = R(31) - 7696;
    R(8) = gm_u32(sp + 492);
    R(5) = R(26) + 128;
    R(7) = gm_u32(sp + 472);
    R(6) = gm_u32(sp + 476);
    R(0) = gm_u32(sp + 480);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 140, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2D810u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2044;
    R(4) = R(27) + 2056;
    R(3) = R(27) + 2068;
    R(11) = gm_u32(R(27) + 2044);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2600);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2056);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2068);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 436, R(11));
    gm_set_u32(sp + 440, R(10));
    gm_set_u32(sp + 444, R(9));
    gm_set_u32(sp + 448, R(8));
    gm_set_u32(sp + 452, R(7));
    gm_set_u32(sp + 456, R(6));
    gm_set_u32(sp + 460, R(5));
    gm_set_u32(sp + 464, R(4));
    gm_set_u32(sp + 468, R(0));
    BL(0x80B2D86Cu, hle_fn_4_11880);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 204;
    BL(0x80B2D87Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 204;
    NV_R(23, gm_u32(sp + 460));
    R(12) = gm_u32(sp + 464);
    R(4) = R(31) - 7696;
    R(11) = gm_u32(sp + 468);
    R(5) = R(26) + 192;
    R(10) = gm_u32(sp + 448);
    R(9) = gm_u32(sp + 452);
    R(8) = gm_u32(sp + 456);
    R(7) = gm_u32(sp + 436);
    R(6) = gm_u32(sp + 440);
    R(0) = gm_u32(sp + 444);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 204, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2D8DCu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2080;
    R(4) = R(27) + 2092;
    R(3) = R(27) + 2104;
    R(11) = gm_u32(R(27) + 2080);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2640);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2092);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2104);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 400, R(11));
    gm_set_u32(sp + 404, R(10));
    gm_set_u32(sp + 408, R(9));
    gm_set_u32(sp + 412, R(8));
    gm_set_u32(sp + 416, R(7));
    gm_set_u32(sp + 420, R(6));
    gm_set_u32(sp + 424, R(5));
    gm_set_u32(sp + 428, R(4));
    gm_set_u32(sp + 432, R(0));
    BL(0x80B2D938u, hle_fn_4_11870);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 268;
    BL(0x80B2D948u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 268;
    NV_R(23, gm_u32(sp + 424));
    R(12) = gm_u32(sp + 428);
    R(4) = R(31) - 7696;
    R(11) = gm_u32(sp + 432);
    R(5) = R(26) + 256;
    R(10) = gm_u32(sp + 412);
    R(9) = gm_u32(sp + 416);
    R(8) = gm_u32(sp + 420);
    R(7) = gm_u32(sp + 400);
    R(6) = gm_u32(sp + 404);
    R(0) = gm_u32(sp + 408);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 268, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2D9A8u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2116;
    R(4) = R(27) + 2128;
    R(3) = R(27) + 2140;
    R(11) = gm_u32(R(27) + 2116);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2680);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2128);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2140);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 364, R(11));
    gm_set_u32(sp + 368, R(10));
    gm_set_u32(sp + 372, R(9));
    gm_set_u32(sp + 376, R(8));
    gm_set_u32(sp + 380, R(7));
    gm_set_u32(sp + 384, R(6));
    gm_set_u32(sp + 388, R(5));
    gm_set_u32(sp + 392, R(4));
    gm_set_u32(sp + 396, R(0));
    BL(0x80B2DA04u, hle_fn_4_11860);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 332;
    BL(0x80B2DA14u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 332;
    NV_R(23, gm_u32(sp + 388));
    R(12) = gm_u32(sp + 392);
    R(4) = R(31) - 7696;
    R(11) = gm_u32(sp + 396);
    R(5) = R(26) + 320;
    R(10) = gm_u32(sp + 376);
    R(9) = gm_u32(sp + 380);
    R(8) = gm_u32(sp + 384);
    R(7) = gm_u32(sp + 364);
    R(6) = gm_u32(sp + 368);
    R(0) = gm_u32(sp + 372);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 332, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2DA74u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2152;
    R(4) = R(27) + 2164;
    R(3) = R(27) + 2176;
    R(11) = gm_u32(R(27) + 2152);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2720);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2164);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2176);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 328, R(11));
    gm_set_u32(sp + 332, R(10));
    gm_set_u32(sp + 336, R(9));
    gm_set_u32(sp + 340, R(8));
    gm_set_u32(sp + 344, R(7));
    gm_set_u32(sp + 348, R(6));
    gm_set_u32(sp + 352, R(5));
    gm_set_u32(sp + 356, R(4));
    gm_set_u32(sp + 360, R(0));
    BL(0x80B2DAD0u, hle_fn_4_11850);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 396;
    BL(0x80B2DAE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 396;
    NV_R(23, gm_u32(sp + 352));
    R(12) = gm_u32(sp + 356);
    R(4) = R(31) - 7696;
    R(11) = gm_u32(sp + 360);
    R(5) = R(26) + 384;
    R(10) = gm_u32(sp + 340);
    R(9) = gm_u32(sp + 344);
    R(8) = gm_u32(sp + 348);
    R(7) = gm_u32(sp + 328);
    R(6) = gm_u32(sp + 332);
    R(0) = gm_u32(sp + 336);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 396, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2DB40u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2188;
    R(6) = R(27) + 2200;
    R(5) = R(27) + 2212;
    NV_R(23, gm_u32(R(27) + 2188));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 2764;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 464;
    R(10) = gm_u32(R(27) + 2200);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2212);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 292, R(23));
    gm_set_u32(sp + 296, R(12));
    gm_set_u32(sp + 300, R(11));
    gm_set_u32(sp + 304, R(10));
    gm_set_u32(sp + 308, R(9));
    gm_set_u32(sp + 312, R(8));
    gm_set_u32(sp + 316, R(7));
    gm_set_u32(sp + 320, R(6));
    gm_set_u32(sp + 324, R(0));
    BL(0x80B2DBA0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 464;
    NV_R(23, gm_u32(sp + 316));
    R(12) = gm_u32(sp + 320);
    R(4) = R(29) - 7792;
    R(11) = gm_u32(sp + 324);
    R(5) = R(26) + 448;
    R(10) = gm_u32(sp + 304);
    R(9) = gm_u32(sp + 308);
    R(8) = gm_u32(sp + 312);
    R(7) = gm_u32(sp + 292);
    R(6) = gm_u32(sp + 296);
    R(0) = gm_u32(sp + 300);
    gm_set_u32(R(26) + 464, R(28));
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B2DBFCu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2224;
    R(4) = R(27) + 2236;
    R(3) = R(27) + 2248;
    R(11) = gm_u32(R(27) + 2224);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2812);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2236);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2248);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 256, R(11));
    gm_set_u32(sp + 260, R(10));
    gm_set_u32(sp + 264, R(9));
    gm_set_u32(sp + 268, R(8));
    gm_set_u32(sp + 272, R(7));
    gm_set_u32(sp + 276, R(6));
    gm_set_u32(sp + 280, R(5));
    gm_set_u32(sp + 284, R(4));
    gm_set_u32(sp + 288, R(0));
    BL(0x80B2DC58u, hle_fn_4_11840);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 524;
    BL(0x80B2DC68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 524;
    NV_R(23, gm_u32(sp + 280));
    R(12) = gm_u32(sp + 284);
    R(4) = R(31) - 7696;
    R(11) = gm_u32(sp + 288);
    R(5) = R(26) + 512;
    R(10) = gm_u32(sp + 268);
    R(9) = gm_u32(sp + 272);
    R(8) = gm_u32(sp + 276);
    R(7) = gm_u32(sp + 256);
    R(6) = gm_u32(sp + 260);
    R(0) = gm_u32(sp + 264);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 524, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2DCC8u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2260;
    R(4) = R(27) + 2272;
    R(3) = R(27) + 2284;
    R(11) = gm_u32(R(27) + 2260);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2856);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2272);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2284);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 220, R(11));
    gm_set_u32(sp + 224, R(10));
    gm_set_u32(sp + 228, R(9));
    gm_set_u32(sp + 232, R(8));
    gm_set_u32(sp + 236, R(7));
    gm_set_u32(sp + 240, R(6));
    gm_set_u32(sp + 244, R(5));
    gm_set_u32(sp + 248, R(4));
    gm_set_u32(sp + 252, R(0));
    BL(0x80B2DD24u, hle_fn_4_11830);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 588;
    BL(0x80B2DD34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 588;
    NV_R(23, gm_u32(sp + 244));
    R(12) = gm_u32(sp + 248);
    R(4) = R(31) - 7696;
    R(11) = gm_u32(sp + 252);
    R(5) = R(26) + 576;
    R(10) = gm_u32(sp + 232);
    R(9) = gm_u32(sp + 236);
    R(8) = gm_u32(sp + 240);
    R(7) = gm_u32(sp + 220);
    R(6) = gm_u32(sp + 224);
    R(0) = gm_u32(sp + 228);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 588, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2DD94u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2296;
    R(4) = R(27) + 2308;
    R(3) = R(27) + 2320;
    R(11) = gm_u32(R(27) + 2296);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2896);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2308);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2320);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 184, R(11));
    gm_set_u32(sp + 188, R(10));
    gm_set_u32(sp + 192, R(9));
    gm_set_u32(sp + 196, R(8));
    gm_set_u32(sp + 200, R(7));
    gm_set_u32(sp + 204, R(6));
    gm_set_u32(sp + 208, R(5));
    gm_set_u32(sp + 212, R(4));
    gm_set_u32(sp + 216, R(0));
    BL(0x80B2DDF0u, hle_fn_4_11820);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 652;
    BL(0x80B2DE00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 652;
    NV_R(23, gm_u32(sp + 208));
    R(12) = gm_u32(sp + 212);
    R(4) = R(31) - 7696;
    R(11) = gm_u32(sp + 216);
    R(5) = R(26) + 640;
    R(10) = gm_u32(sp + 196);
    R(9) = gm_u32(sp + 200);
    R(8) = gm_u32(sp + 204);
    R(7) = gm_u32(sp + 184);
    R(6) = gm_u32(sp + 188);
    R(0) = gm_u32(sp + 192);
    gm_set_u32(R(3) + 12, R(23));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 652, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2DE60u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2332;
    R(4) = R(27) + 2344;
    R(3) = R(27) + 2356;
    R(11) = gm_u32(R(27) + 2332);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2936);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2344);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2356);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 148, R(11));
    gm_set_u32(sp + 152, R(10));
    gm_set_u32(sp + 156, R(9));
    gm_set_u32(sp + 160, R(8));
    gm_set_u32(sp + 164, R(7));
    gm_set_u32(sp + 168, R(6));
    gm_set_u32(sp + 172, R(5));
    gm_set_u32(sp + 176, R(4));
    gm_set_u32(sp + 180, R(0));
    BL(0x80B2DEBCu, hle_fn_4_11810);
    NV_R(23, R(3));
    R(4) = R(25);
    R(3) = R(26) + 716;
    BL(0x80B2DECCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 716;
    NV_R(24, gm_u32(sp + 172));
    R(12) = gm_u32(sp + 176);
    R(4) = R(31) - 7696;
    R(11) = gm_u32(sp + 180);
    R(5) = R(26) + 704;
    R(10) = gm_u32(sp + 160);
    R(9) = gm_u32(sp + 164);
    R(8) = gm_u32(sp + 168);
    R(7) = gm_u32(sp + 148);
    R(6) = gm_u32(sp + 152);
    R(0) = gm_u32(sp + 156);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 716, R(30));
    gm_set_u32(R(3) + 48, R(23));
    BL(0x80B2DF2Cu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 2368;
    R(4) = R(27) + 2380;
    R(3) = R(27) + 2392;
    R(11) = gm_u32(R(27) + 2368);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(27) + 2980);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 2380);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 2392);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 112, R(11));
    gm_set_u32(sp + 116, R(10));
    gm_set_u32(sp + 120, R(9));
    gm_set_u32(sp + 124, R(8));
    gm_set_u32(sp + 128, R(7));
    gm_set_u32(sp + 132, R(6));
    gm_set_u32(sp + 136, R(5));
    gm_set_u32(sp + 140, R(4));
    gm_set_u32(sp + 144, R(0));
    BL(0x80B2DF88u, hle_fn_4_11800);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(26) + 780;
    BL(0x80B2DF98u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 780;
    NV_R(25, gm_u32(sp + 136));
    R(12) = gm_u32(sp + 140);
    R(4) = R(31) - 7696;
    R(11) = gm_u32(sp + 144);
    R(5) = R(26) + 768;
    R(10) = gm_u32(sp + 124);
    R(9) = gm_u32(sp + 128);
    R(8) = gm_u32(sp + 132);
    R(7) = gm_u32(sp + 112);
    R(6) = gm_u32(sp + 116);
    R(0) = gm_u32(sp + 120);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 780, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B2DFF8u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2404;
    R(6) = R(27) + 2416;
    R(5) = R(27) + 2428;
    NV_R(25, gm_u32(R(27) + 2404));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 3024;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 848;
    R(10) = gm_u32(R(27) + 2416);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2428);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 76, R(25));
    gm_set_u32(sp + 80, R(12));
    gm_set_u32(sp + 84, R(11));
    gm_set_u32(sp + 88, R(10));
    gm_set_u32(sp + 92, R(9));
    gm_set_u32(sp + 96, R(8));
    gm_set_u32(sp + 100, R(7));
    gm_set_u32(sp + 104, R(6));
    gm_set_u32(sp + 108, R(0));
    BL(0x80B2E058u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 848;
    NV_R(25, gm_u32(sp + 100));
    R(12) = gm_u32(sp + 104);
    R(4) = R(29) - 7792;
    R(11) = gm_u32(sp + 108);
    R(5) = R(26) + 832;
    R(10) = gm_u32(sp + 88);
    R(9) = gm_u32(sp + 92);
    R(8) = gm_u32(sp + 96);
    R(7) = gm_u32(sp + 76);
    R(6) = gm_u32(sp + 80);
    R(0) = gm_u32(sp + 84);
    gm_set_u32(R(26) + 848, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B2E0B4u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 2440;
    R(6) = R(27) + 2452;
    R(5) = R(27) + 2464;
    NV_R(25, gm_u32(R(27) + 2440));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 3072;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 912;
    R(10) = gm_u32(R(27) + 2452);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 2464);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 40, R(25));
    gm_set_u32(sp + 44, R(12));
    gm_set_u32(sp + 48, R(11));
    gm_set_u32(sp + 52, R(10));
    gm_set_u32(sp + 56, R(9));
    gm_set_u32(sp + 60, R(8));
    gm_set_u32(sp + 64, R(7));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(0));
    BL(0x80B2E114u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 912;
    NV_R(25, gm_u32(sp + 64));
    R(12) = gm_u32(sp + 68);
    R(4) = R(29) - 7792;
    R(11) = gm_u32(sp + 72);
    R(5) = R(26) + 896;
    R(10) = gm_u32(sp + 52);
    R(9) = gm_u32(sp + 56);
    R(8) = gm_u32(sp + 60);
    R(7) = gm_u32(sp + 40);
    R(6) = gm_u32(sp + 44);
    R(0) = gm_u32(sp + 48);
    gm_set_u32(R(26) + 912, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B2E170u, __register_global_object_80B1CAC0);
    R(11) = sp + 624;
}

/* 0x80B2E250: not read further (by use): no calls */
static void ebcm_2e250(GM_CTX) {
    R(3) = D_80358704;
}

/* 0x80B2E260: not read further (by use): no calls */
static void ebcm_2e260(GM_CTX) {
    R(3) = D_803586C4;
}

/* 0x80B2E270: not read further (by use): no calls */
static void ebcm_2e270(GM_CTX) {
    R(3) = D_80358404;
}

/* 0x80B2E280: not read further (by use): no calls */
static void ebcm_2e280(GM_CTX) {
    R(3) = D_803583C4;
}

/* 0x80B2E290: not read further (by use): no calls */
static void ebcm_2e290(GM_CTX) {
    R(3) = EBCM_BSS_D8D4;
}

/* 0x80B2E2A0: not read further (by use): no calls */
static void ebcm_2e2a0(GM_CTX) {
    R(3) = D_80358544;
}

/* 0x80B2E2B0: not read further (by use): no calls */
static void ebcm_2e2b0(GM_CTX) {
    R(3) = D_80358244;
}

/* 0x80B2E2C0: not read further (by use): no calls */
static void ebcm_2e2c0(GM_CTX) {
    R(3) = EBCM_BSS_D894;
}

/* 0x80B2E2D0: not read further (by use): no calls */
static void ebcm_2e2d0(GM_CTX) {
    R(3) = D_803576F4;
}

/* 0x80B2E2E0: not read further (by use): no calls */
static void ebcm_2e2e0(GM_CTX) {
    R(3) = EBCM_BSS_D714;
}

/* 0x80B2E5D0: the profile's build (EN_BOSS_CASTLE_ROY): new daEnBossCastleRoy_c, its constructor inlined (the vtable 0x80B79D18) */
static void ebcr_build(GM_CTX) {
    I2_FN(0x80B2E5D0u);
    R(3) = 4376;
    BL(0x80B2E5E8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B2E5F8u, hle_fn_800A88A0);
        R(4) = EBCR_DATA_6360;
        gm_set_u32(R(31) + 96, R(4));
        R(3) = EBCR_DATA_69B8;
        gm_set_u32(R(31) + 3700, R(3));
        R(3) = R(31) + 3752;
        R(5) = D_80B21620;
        gm_set_u32(R(31) + 3704, R(31));
        R(4) = D_80B215E0;
        R(6) = 276;
        R(7) = 1;
        BL(0x80B2E634u, __construct_array_802DC9A0);
        R(3) = R(31) + 4028;
        R(6) = 296;
        R(4) = FN_EBCL_26BB0;
        R(5) = D_80B1CF10;
        R(7) = 1;
        BL(0x80B2E654u, __construct_array_802DC9A0);
        R(3) = EBCR_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80B2E680: not read further (by use): calls __dl__FPv */
static void ebcr_2e680(GM_CTX) {
    I2_FN(0x80B2E680u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B2E6A8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B2E6C0: not read further (by use): calls __destroy_arr, fn_800A8B10, _Z17FreeFromGameHeap1Pv */
static void ebcr_2e6c0(GM_CTX) {
    I2_FN(0x80B2E6C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 296;
        R(4) = D_80B1CF10;
        R(6) = 1;
        R(3) = R(3) + 4028;
        BL(0x80B2E6FCu, __destroy_arr_802DCA98);
        R(3) = R(30) + 3752;
        R(4) = D_80B21620;
        R(5) = 276;
        R(6) = 1;
        BL(0x80B2E714u, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80B2E720u, hle_fn_800A8B10);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B2E730u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B2E750: not read further (by use): no calls */
static void ebcr_2e750(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B2E760: not read further (by use): no calls */
static void ebcr_2e760(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B2E770: not read further (by use): no calls */
static void ebcr_2e770(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B2E780: not read further (by use): no calls */
static void ebcr_2e780(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B2E790: not read further (by use): no calls */
static void ebcr_2e790(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B2E7A0: not read further (by use): no calls */
static void ebcr_2e7a0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B2E7B0: not read further (by use): no calls */
static void ebcr_2e7b0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B2E7C0: not read further (by use): no calls */
static void ebcr_2e7c0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B2E7D0: not read further (by use): calls fn_4_46880, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, Actor_GetVec3WithValuesAdded; fields + 172, + 176, + 4328, + 4332, + 4336, + 4340, + 4360 */
static void ebcr_2e7d0(GM_CTX) {
    I2_FN(0x80B2E7D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBCR_RO_40D0);
    LFS(0, R(31) + 0);
    NV_R(29, R(3));
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    STFS(R(3) + 4328, 1);
    STFS(R(3) + 4332, 2);
    STFS(R(3) + 4336, 0);
    BL(0x80B2E818u, hle_fn_4_46880);
    R(3) = EBCR_DATA_9BD0;
    gm_set_u32(R(29) + 1876, R(3));
    R(7) = EBCR_DATA_9C78;
    R(4) = 0x809A0000u;
    LFS(7, R(29) + 4336);
    R(6) = 0x80430000u;
    LFS(0, R(7) + 116);
    R(5) = 0x80430000u;
    LFS(6, R(29) + 4332);
    R(3) = R(4) - 8648;
    FS(8, F(7) + F(0));
    LFS(1, R(7) + 112);
    LFS(0, R(7) + 108);
    NV_R(30, R(29));
    FS(9, F(6) + F(1));
    LFS(5, R(29) + 4328);
    FS(10, F(5) + F(0));
    STFS(R(29) + AC_POS_Z, 8);
    LFS(3, R(31) + 4);
    STFS(R(29) + AC_POS_Y, 9);
    LFS(2, R(31) + 8);
    NV_R(31, 0);
    STFS(R(29) + AC_POS_X, 10);
    LFS(1, F_80);
    LFS(0, R(7) + 88);
    STFS(R(29) + 208, 0);
    LFS(0, F_256);
    LFS(4, R(7) + 92);
    STFS(R(29) + 212, 4);
    LFS(4, R(7) + 96);
    STFS(R(29) + 216, 4);
    STFS(R(29) + 2112, 3);
    STFS(R(29) + 2116, 2);
    LFS(11, R(7) + 132);
    LFS(4, R(7) + 128);
    LFS(3, R(7) + 124);
    LFS(2, R(7) + 120);
    STFS(R(29) + 800, 2);
    STFS(R(29) + 804, 3);
    STFS(R(29) + 792, 4);
    STFS(R(29) + 796, 11);
    STFS(R(29) + 808, 1);
    STFS(R(29) + 812, 0);
    STFS(sp + 44, 10);
    STFS(sp + 48, 9);
    STFS(sp + 52, 8);
    STFS(D_8099DE38, 5);
    STFS(R(3) + 4, 6);
    STFS(R(3) + 8, 7);
    for (;;) {
        R(4) = R(31) & 0xFu;
        R(3) = 271;
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80B2E8FCu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        NV_R(31, R(31) + 1);
        gm_set_u32(R(30) + 4340, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(31), 5);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u32(R(29) + 4360, R(0));
    R(3) = sp + 32;
    R(4) = gm_u32(R(29) + 4340);
    BL(0x80B2E924u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 32);
    NV_R(31, R(29) + 4);
    LFS(0, R(29) + AC_POS_X);
    NV_R(30, 1);
    FS(0, F(1) - F(0));
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(31) = frsp(F(0));
    for (;;) {
        R(4) = gm_u32(R(31) + 4340);
        R(3) = sp + 20;
        BL(0x80B2E94Cu, hle_Actor_GetVec3WithValuesAdded);
        LFS(1, sp + 20);
        LFS(0, R(29) + AC_POS_X);
        FS(0, F(1) - F(0));
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 0)) {
            gm_set_u32(R(29) + 4360, R(30));
            FU(31) = FU(0);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 5) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(29) + 4360);
    R(3) = sp + 8;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(29) + R(0);
    R(4) = gm_u32(R(4) + 4340);
    BL(0x80B2E998u, hle_Actor_GetVec3WithValuesAdded);
    LFS(0, sp + 8);
    R(0) = 0;
    STFS(R(29) + AC_POS_X, 0);
    R(3) = 1;
    gm_set_u8(R(29) + 4368, (uint8_t)R(0));
}

/* 0x80B2E9D0: daEnBossCastleRoy_c::execute (vtable 0x80B79D18 + 0x20) */
static void ebcr_execute(GM_CTX) {
    I2_FN(0x80B2E9D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B2E9F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 3732);
    if (CMPS(R(0), 0) > 0) {
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 3732, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80B2EA18u, hle_fn_4_47300);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80B2EA30: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, PSMTXConcat, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 208, + 212, + 216, + 256, + 258 (by use) */
static void ebcr_calcModel_ea30(GM_CTX) {
    I2_FN(0x80B2EA30u);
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
    BL(0x80B2EA84u, hle_fn_80064AF0);
    LFS(0, R(31) + 216);
    R(3) = R(31) + 124;
    LFS(2, R(31) + 212);
    LFS(1, R(31) + 208);
    STFS(sp + 28, 1);
    LFS(1, sp + 40);
    STFS(sp + 32, 2);
    LFS(2, sp + 44);
    STFS(sp + 36, 0);
    LFS(3, sp + 48);
    BL(0x80B2EAB0u, PSMTXTrans_801C0BD0);
    LFS(3, sp + 36);
    R(3) = sp + 104;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B2EAC4u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x80B2EAD4u, hle_PSMTXConcat);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B2EAE8u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B2EAFCu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B2EB10u, hle_applyRotationZ__4mMtxFPs);
    LFS(2, sp + 36);
    R(3) = sp + 56;
    LFS(1, sp + 32);
    FU(3) = FU(2) ^ 0x8000000000000000ull;
    LFS(0, sp + 28);
    FU(2) = FU(1) ^ 0x8000000000000000ull;
    FU(1) = FU(0) ^ 0x8000000000000000ull;
    BL(0x80B2EB30u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x80B2EB40u, hle_PSMTXConcat);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 124;
    BL(0x80B2EB4Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1540;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80B2EB58u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1540;
    R(4) = 0;
    BL(0x80B2EB64u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B2EB80: daEnBossCastleRoy_c::draw (vtable 0x80B79D18 + 0x2C) */
static void ebcr_draw(GM_CTX) {
    I2_FN(0x80B2EB80u);
    BL(0x80B2EB90u, hle_fn_800A8E10);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80B2EBB0: daEnBossCastleRoy_c::postDraw (vtable 0x80B79D18 + 0x34) */
static void ebcr_postDraw(GM_CTX) {
    hle_afterDraw__13dStageActor_cFi(ctx, base); return;
}

/* 0x80B2EBC0: daEnBossCastleRoy_c::doDelete (vtable 0x80B79D18 + 0x14) */
static void ebcr_doDelete(GM_CTX) {
    I2_FN(0x80B2EBC0u);
    BL(0x80B2EBD0u, hle_fn_4_46C20);
    R(3) = 1;
}

/* 0x80B2EBF0: not read further (by use): calls ActivePhysics_AddToList; fields + 96 */
static void ebcr_2ebf0(GM_CTX) {
    I2_FN(0x80B2EBF0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80B2EC0Cu, hle_ActivePhysics_AddToList);
    R(0) = 0;
    gm_set_u32(R(31) + 896, R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1204);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2EC28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + AC_ACCEL_Y, 1);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = EBCR_SID_BIGJUMP_ST;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2EC48u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B2EC60: not read further (by use): no calls; fields + 96 */
static void ebcr_2ec60(GM_CTX) {
    I2_FN(0x80B2EC60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1204);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2EC84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + AC_ACCEL_Y, 1);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = EBCR_SID_BIGJUMP_ST;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2ECA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B2ECC0: not read further (by use): no calls; fields + 1876 */
static void ebcr_2ecc0(GM_CTX) {
    R(6) = gm_u32(R(3) + 1876);
    if (CMPS(R(6), 0) == 0) return;
    R(4) = 0x80B70000u;
    R(5) = 0x80B80000u;
    LFS(1, F_0_40D0);
    STFS(R(6) + 20, 1);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, F_9);
    STFS(R(4) + 24, 0);
    R(4) = gm_u32(R(3) + 1876);
    STFS(R(4) + 28, 1);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, F_9);
    STFS(R(4) + 32, 0);
    R(4) = gm_u32(R(3) + 1876);
    STFS(R(4) + 36, 1);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, F_9);
    STFS(R(4) + 40, 0);
    R(4) = gm_u32(R(3) + 1876);
    STFS(R(4) + 44, 1);
    R(3) = gm_u32(R(3) + 1876);
    LFS(0, F_9);
    STFS(R(3) + 48, 0);
}

/* 0x80B2ED30: not read further (by use): no calls */
static void ebcr_2ed30(GM_CTX) {
    R(3) = EBCR_DATA_9C78;
    LFS(1, R(3) + 4);
}

/* 0x80B2ED40: not read further (by use): calls fn_80197E30, fn_800A9EC0 */
static void ebcr_2ed40(GM_CTX) {
    I2_FN(0x80B2ED40u);
    R(4) = 1324;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80B2ED60u, hle_fn_80197E30);
    R(3) = R(31);
    BL(0x80B2ED68u, hle_fn_800A9EC0);
}

/* 0x80B2ED80: not read further (by use): calls fn_80197E30, fn_800A9F70 */
static void ebcr_2ed80(GM_CTX) {
    I2_FN(0x80B2ED80u);
    R(4) = 1324;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80B2EDA0u, hle_fn_80197E30);
    R(3) = R(31);
    BL(0x80B2EDA8u, hle_fn_800A9F70);
}

/* 0x80B2EDC0: not read further (by use): calls fn_800AE420, removeFromList__13ActivePhysicsFv */
static void ebcr_2edc0(GM_CTX) {
    I2_FN(0x80B2EDC0u);
    NV_R(31, R(3));
    BL(0x80B2EDD8u, hle_fn_800AE420);
    R(0) = 1;
    gm_set_u8(R(31) + 4368, (uint8_t)R(0));
    R(3) = R(31) + 328;
    BL(0x80B2EDE8u, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80B2EE00: not read further (by use): calls fn_800AE510, search__7fBase_cF6ActorsP7fBase_c, fn_2_ABB10, fn_2_119300, fn_2_1192F0; fields + 4340 */
static void ebcr_2ee00(GM_CTX) {
    I2_FN(0x80B2EE00u);
    NV_R(30, R(3));
    BL(0x80B2EE24u, hle_fn_800AE510);
    R(3) = 30;
    R(4) = 0;
    BL(0x80B2EE30u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B2EE3Cu, hle_fn_2_ABB10);
        FU(31) = FU(1);
    } else {
        R(3) = 0x80B70000u;
        LFS(31, F_0_40D0);
    }
    NV_R(31, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 4340);
        BL(0x80B2EE58u, hle_fn_2_119300);
        cr_fcmp(ctx, 0, F(31), F(1));
        if (!CR_BIT(ctx, 0)) {
            FU(1) = FU(31);
        }
        R(3) = gm_u32(R(30) + 4340);
        BL(0x80B2EE70u, hle_fn_2_1192F0);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(31), 5) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80B2EEA0: a tail call to fn_800AE500 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_2eea0(GM_CTX) {
    hle_fn_800AE500(ctx, base); return;
}

/* 0x80B2EEB0: not read further (by use): no calls; fields + 288 */
static void ebcr_2eeb0(GM_CTX) {
    I2_FN(0x80B2EEB0u);
    NV_R(31, 0x809A0000u);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(30, R(28));
    for (;;) {
        R(3) = gm_u32(R(30) + 4340);
        R(4) = R(31) - 8560;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2EEF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 5) >= 0) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(28) + AC_PROPERTIES);
    R(3) = 3;
    R(0) = 1;
    gm_set_u32(R(28) + 896, R(3));
    R(3) = R(4) | 0x8u;
    gm_set_u32(R(28) + AC_PROPERTIES, R(3));
    gm_set_u8(R(28) + 4368, (uint8_t)R(0));
}

/* 0x80B2EF40: not read further (by use): no calls; fields + 96 */
static void ebcr_2ef40(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBCR_SID_DEMOAWAKE_WAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B2EF60: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_2ef60(GM_CTX) {
    return;
}

/* 0x80B2EF70: not read further (by use): no calls */
static void ebcr_2ef70(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 4368, (uint8_t)R(0));
}

/* 0x80B2EF80: a tail call to fn_800AE510 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_2ef80(GM_CTX) {
    hle_fn_800AE510(ctx, base); return;
}

/* 0x80B2EF90: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_2ef90(GM_CTX) {
    return;
}

/* 0x80B2EFA0: not read further (by use): calls fn_800ABC30 */
static void ebcr_2efa0(GM_CTX) {
    I2_FN(0x80B2EFA0u);
    NV_R(31, R(3));
    BL(0x80B2EFB8u, hle_fn_800ABC30);
    R(0) = 0;
    gm_set_u8(R(31) + 4368, (uint8_t)R(0));
}

/* 0x80B2EFE0: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, ebcr_2f0f0, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 258, + 1540 */
static void ebcr_2efe0(GM_CTX) {
    I2_FN(0x80B2EFE0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2F00Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x80B2F018u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(0) = R(3) & 0xFFu;
    R(4) = D_8042C1A0;
    R(5) = EBCR_DATA_9C78;
    R(6) = gm_u8(R(4) + R(0));
    R(3) = R(30) + AC_ANGLE_Y;
    R(0) = (int16_t)ld16(base, (R(5) + 102));
    R(4) = sp + 8;
    R(6) = (int8_t)R(6);
    R(5) = (int16_t)ld16(base, (R(5) + 104));
    R(0) = ((int32_t)R(6) * (int32_t)R(0));
    st16(base, sp + 8, R(0));
    BL(0x80B2F054u, hle_fn_4_126A0);
    st16(base, (R(30) + AC_ANGLE_Y), R(3));
    R(0) = (int16_t)R(3);
    R(3) = R(30);
    R(4) = (int16_t)ld16(base, sp + 8);
    R(0) = R(0) - R(4);
    R(0) = cntlzw(R(0));
    NV_R(31, rotl32(R(0), 27) & 0x7FFFFFFu);
    BL(0x80B2F074u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B2F07Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B2F084u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_40D0);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 1604;
    BL(0x80B2F0A0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBCR_SID_BIGJUMP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2F0CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B2F0F0: not read further (by use): no calls; fields + 0 */
static void ebcr_2f0f0(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(4) + 0));
    R(3) = (int16_t)ld16(base, (R(3) + 0));
    if (CMPS(R(3), R(4)) == 0) {
        R(3) = R(4);
        return;
    }
    if (CMPS(R(5), 0) < 0) {
        R(0) = (uint32_t)-(int32_t)R(5);
        R(5) = (int16_t)R(0);
    }
    if (CMPS(R(3), R(4)) < 0) {
        if (!CR_BIT(ctx, 1)) {
            R(0) = R(3) + R(5);
            if (CMPS(R(0), R(4)) >= 0) {
                R(3) = R(4);
                return;
            }
        }
        R(0) = R(3) + R(5);
        R(3) = (int16_t)R(0);
        return;
    }
    if (!CR_BIT(ctx, 0)) {
        R(0) = R(3) - R(5);
        if (CMPS(R(0), R(4)) <= 0) {
            R(3) = R(4);
            return;
        }
    }
    R(0) = R(3) - R(5);
    R(3) = (int16_t)R(0);
}

/* 0x80B2F170: a tail call to fn_800ABCD0 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_2f170(GM_CTX) {
    hle_fn_800ABCD0(ctx, base); return;
}

/* 0x80B2F180: not read further (by use): calls fn_800ABDB0; fields + 4360 */
static void ebcr_2f180(GM_CTX) {
    I2_FN(0x80B2F180u);
    NV_R(31, R(3));
    BL(0x80B2F198u, hle_fn_800ABDB0);
    R(3) = gm_u32(R(31) + 4360);
    R(4) = EBCR_DATA_9C78;
    R(0) = 1;
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    LFS(1, R(4) + 152);
    R(3) = R(31) + R(3);
    R(3) = gm_u32(R(3) + 4340);
    LFS(0, R(3) + 180);
    FS(0, F(1) + F(0));
    gm_set_u8(R(31) + 4368, (uint8_t)R(0));
    STFS(R(31) + AC_POS_Z, 0);
}

/* 0x80B2F1E0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 176, + 212, + 1540, + 4360 */
static void ebcr_2f1e0(GM_CTX) {
    I2_FN(0x80B2F1E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2F208u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B2F210u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B2F218u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B2F220u, hle_checkFootEnm__5dBc_cFv);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2F234u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 4360);
    LFS(1, R(31) + AC_POS_Y);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(31) + 212);
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 4340);
    FS(1, F(1) + F(0));
    LFS(0, R(3) + 176);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCR_SID_ENTER;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2F27Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B2F290: a tail call to fn_800ABF20 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_2f290(GM_CTX) {
    hle_fn_800ABF20(ctx, base); return;
}

/* 0x80B2F2A0: probably an effect created; calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 1348, + 4360 (by use) */
static void ebcr_effect_f2a0(GM_CTX) {
    I2_FN(0x80B2F2A0u);
    gptr sp = gm_frame_sp;
    R(4) = EBCR_DATA_9C04;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B2F2C4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80B70000u;
    R(5) = 0x80B70000u;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1540;
    LFS(1, F_0_40D0);
    R(4) = R(31) + 1604;
    LFS(2, F_1_40DC);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B2F2ECu, hle_fn_800E7970);
    R(0) = gm_u32(R(31) + 4360);
    R(4) = EBCR_DATA_9C78;
    LFS(0, R(4) + 12);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(31) + AC_SPEED_Y, 0);
    R(8) = R(31) + R(0);
    R(0) = 1;
    R(3) = EBCR_DATA_9C10;
    R(6) = gm_u32(R(8) + 4340);
    R(5) = sp + 12;
    LFS(1, R(4) + 152);
    R(4) = 0;
    LFS(0, R(6) + 180);
    R(6) = 0;
    R(7) = 0;
    FS(0, F(1) + F(0));
    gm_set_u8(R(31) + 4368, (uint8_t)R(0));
    STFS(R(31) + AC_POS_Z, 0);
    R(8) = gm_u32(R(8) + 4340);
    LFS(0, R(8) + 180);
    LFS(1, R(8) + 176);
    LFS(2, R(8) + 172);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    BL(0x80B2F35Cu, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1323;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2F378u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1119;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2F394u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B2F3B0: not read further (by use): calls doSpriteMovement, getCurrentFrame__Q23m3d6banm_cFv, isAnimationDone__Q23m3d6fanm_cFv, fn_800B2ED0; fields + 96, + 176, + 1348, + 1540, + 4360 */
static void ebcr_2f3b0(GM_CTX) {
    I2_FN(0x80B2F3B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2F3DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B2F3E4u, hle_doSpriteMovement);
    R(3) = R(30) + 1604;
    BL(0x80B2F3ECu, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FU(0) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    if (CMPS(R(0), 36) == 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1324;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2F41Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(30) + 4360);
    LFS(1, R(30) + AC_POS_Y);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(30) + R(0);
    R(3) = gm_u32(R(3) + 4340);
    LFS(0, R(3) + 176);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(30) + 1604;
        BL(0x80B2F444u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
    }
    R(3) = EBCR_DATA_9C78;
    NV_R(31, gm_u32(R(3) + 32));
    R(3) = gm_u32(R(3) + 36);
    BL(0x80B2F460u, hle_fn_800B2ED0);
    R(0) = R(31) + R(3);
    gm_set_u32(R(30) + 4364, R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = EBCR_SID_HIDE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2F484u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B2F4A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_2f4a0(GM_CTX) {
    return;
}

/* 0x80B2F4B0: not read further (by use): calls fn_800B2ED0, removeFromList__13ActivePhysicsFv; fields + 1280, + 1940 */
static void ebcr_2f4b0(GM_CTX) {
    I2_FN(0x80B2F4B0u);
    R(4) = EBCR_DATA_9C78;
    NV_R(30, R(3));
    R(3) = gm_u32(R(4) + 20);
    NV_R(31, gm_u32(R(4) + 16));
    R(3) = R(3) + 1;
    BL(0x80B2F4E0u, hle_fn_800B2ED0);
    R(0) = gm_u32(R(30) + 1940);
    R(3) = R(31) + R(3);
    st16(base, (R(30) + 1280), R(3));
    R(3) = R(30) + 328;
    R(0) = R(0) & 0xFFFFFFFCu;
    gm_set_u32(R(30) + 1940, R(0));
    BL(0x80B2F4FCu, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 1;
    gm_set_u8(R(30) + 4368, (uint8_t)R(0));
}

/* 0x80B2F520: not read further (by use): no calls; fields + 96, + 1280 */
static void ebcr_2f520(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1280));
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBCR_SID_PEEK;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B2F544: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_2f544(GM_CTX) {
    return;
}

/* 0x80B2F550: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_2f550(GM_CTX) {
    return;
}

/* 0x80B2F560: probably an effect created; calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, getCtrlPlayer__9daPyMng_cFi, fn_800B2ED0, Actor_GetVec3WithValuesAdded, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3 ..; fields + 96, + 212, + 258, + 260, + 840, + 1348, + 1940, + 4340 (by use) */
static void ebcr_effect_f560(GM_CTX) {
    I2_FN(0x80B2F560u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    NV_R(31, EBCR_RO_40D0);
    R(4) = EBCR_DATA_9C20;
    BL(0x80B2F5A0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1540;
    LFS(1, R(31) + 0);
    R(4) = R(29) + 1604;
    LFS(2, R(31) + 12);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B2F5C0u, hle_fn_800E7970);
    R(0) = gm_u32(R(29) + 1940);
    NV_R(26, sp + 64);
    NV_R(30, 0);
    NV_R(25, 0);
    R(0) = R(0) | 0x1u;
    gm_set_u32(R(29) + 1940, R(0));
    NV_R(27, 0x80430000u);
    NV_R(28, 1);
    for (;;) {
        R(0) = R(25) & 0xFFu;
        R(3) = gm_u8(R(27) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(28) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(25);
            BL(0x80B2F5FCu, hle_getCtrlPlayer__9daPyMng_cFi);
            gm_set_u32(R(26) + 0, R(3));
            NV_R(26, R(26) + 4);
            NV_R(30, R(30) + 1);
        }
        NV_R(25, R(25) + 1);
        if (CMPS(R(25), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(29) + 4364);
    R(3) = EBCR_DATA_9C78;
    R(3) = gm_u8(R(3) + 157);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    int skip_8 = 0;
    if (!CR_BIT(ctx, 1)) {
        if (CMPS(R(30), 0) > 0) {
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(30);
                BL(0x80B2F650u, hle_fn_800B2ED0);
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(3) = sp + 64;
                R(4) = gm_u32(R(3) + R(0));
                R(0) = 0;
                R(3) = sp + 36;
                LFS(31, R(4) + 172);
                gm_set_u32(R(29) + 4360, R(0));
                R(4) = gm_u32(R(29) + 4340);
                BL(0x80B2F674u, hle_Actor_GetVec3WithValuesAdded);
                LFS(0, sp + 36);
                NV_R(27, R(29) + 4);
                NV_R(25, 1);
                FS(0, F(0) - F(31));
                FU(0) = FU(0) & ~0x8000000000000000ull;
                F(30) = frsp(F(0));
                for (;;) {
                    R(4) = gm_u32(R(27) + 4340);
                    R(3) = sp + 24;
                    BL(0x80B2F698u, hle_Actor_GetVec3WithValuesAdded);
                    LFS(0, sp + 24);
                    FS(0, F(0) - F(31));
                    FU(0) = FU(0) & ~0x8000000000000000ull;
                    F(0) = frsp(F(0));
                    cr_fcmp(ctx, 0, F(0), F(30));
                    if (CR_BIT(ctx, 0)) {
                        gm_set_u32(R(29) + 4360, R(25));
                        FU(30) = FU(0);
                    }
                    NV_R(25, R(25) + 1);
                    NV_R(27, R(27) + 4);
                    if (CMPS(R(25), 5) >= 0) break;
                    GM_LOOP();
                }
                skip_8 = 1;
            }
        }
    }
    if (!skip_8) {
        NV_R(25, gm_u32(R(29) + 4360));
        for (;;) {
            R(0) = gm_u32(R(29) + 4360);
            if (CMPS(R(25), R(0)) != 0) break;
            GM_LOOP();
            R(3) = 5;
            BL(0x80B2F6DCu, hle_fn_800B2ED0);
            gm_set_u32(R(29) + 4360, R(3));
        }
    }
    R(0) = gm_u32(R(29) + 4360);
    R(4) = EBCR_DATA_9C78;
    R(3) = sp + 12;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(30, R(4) + 152);
    R(4) = R(29) + R(0);
    R(4) = gm_u32(R(4) + 4340);
    BL(0x80B2F710u, hle_Actor_GetVec3WithValuesAdded);
    R(0) = gm_u32(R(29) + 4360);
    R(3) = R(29);
    LFS(1, R(31) + 16);
    R(4) = R(29) + AC_POS_X;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(29) + 212);
    R(5) = R(29) + R(0);
    LFS(3, sp + 12);
    R(5) = gm_u32(R(5) + 4340);
    FS(1, F(1) * F(0));
    LFS(2, R(5) + 180);
    LFS(0, R(5) + 176);
    FS(2, F(30) + F(2));
    FS(0, F(0) - F(1));
    STFS(R(29) + AC_POS_X, 3);
    STFS(R(29) + AC_POS_Y, 0);
    STFS(R(29) + AC_POS_Z, 2);
    BL(0x80B2F758u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2F770u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = gm_u8(R(29) + 840);
    R(4) = D_8042C1A0;
    R(0) = -32768;
    R(4) = gm_u8(R(4) + R(5));
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    R(0) = (int8_t)R(4);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(29) + 328;
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    BL(0x80B2F79Cu, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(29) + 4360);
    R(4) = 1;
    gm_set_u8(R(29) + 4368, (uint8_t)R(4));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = sp + 48;
    R(4) = R(29) + R(0);
    R(3) = EBCR_DATA_9C10;
    R(8) = gm_u32(R(4) + 4340);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    LFS(0, R(8) + 180);
    LFS(1, R(8) + 176);
    LFS(2, R(8) + 172);
    STFS(sp + 48, 2);
    STFS(sp + 52, 1);
    STFS(sp + 56, 0);
    BL(0x80B2F7E8u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = 1118;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2F804u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 112;
}

/* 0x80B2F830: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebcr_2f830(GM_CTX) {
    I2_FN(0x80B2F830u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2F858u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1604;
    BL(0x80B2F860u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCR_SID_PEEK_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2F884u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B2F8A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_2f8a0(GM_CTX) {
    return;
}

/* 0x80B2F8B0: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, fn_800B2ED0; fields + 1280 */
static void ebcr_2f8b0(GM_CTX) {
    I2_FN(0x80B2F8B0u);
    gptr sp = gm_frame_sp;
    R(4) = EBCR_DATA_9C2C;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B2F8D8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80B70000u;
    R(5) = 0x80B70000u;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1540;
    LFS(1, F_0_40D0);
    R(4) = R(30) + 1604;
    LFS(2, F_1_40DC);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B2F900u, hle_fn_800E7970);
    R(0) = 1;
    gm_set_u8(R(30) + 4368, (uint8_t)R(0));
    R(4) = EBCR_DATA_9C78;
    R(3) = gm_u32(R(4) + 28);
    NV_R(31, gm_u32(R(4) + 24));
    R(3) = R(3) + 1;
    BL(0x80B2F920u, hle_fn_800B2ED0);
    R(0) = R(31) + R(3);
    st16(base, (R(30) + 1280), R(0));
}

/* 0x80B2F940: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800AA620; fields + 96, + 1280, + 1540, + 4364 */
static void ebcr_2f940(GM_CTX) {
    I2_FN(0x80B2F940u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2F968u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x80B2F974u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(3) = R(31);
    R(4) = 1024;
    BL(0x80B2F984u, hle_fn_800AA620);
    R(4) = gm_u32(R(31) + 4364);
    if (CMPS(R(4), 0) <= 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCR_SID_EXIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2F9ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(31) + 4364, R(0));
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = EBCR_SID_FEINT;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2F9E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B2FA00: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_2fa00(GM_CTX) {
    return;
}

/* 0x80B2FA10: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970 */
static void ebcr_2fa10(GM_CTX) {
    I2_FN(0x80B2FA10u);
    gptr sp = gm_frame_sp;
    R(4) = EBCR_DATA_9C38;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B2FA34u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80B70000u;
    R(5) = 0x80B70000u;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1540;
    LFS(1, F_0_40D0);
    R(4) = R(31) + 1604;
    LFS(2, F_1_40DC);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B2FA5Cu, hle_fn_800E7970);
    R(0) = 1;
    gm_set_u8(R(31) + 4368, (uint8_t)R(0));
}

/* 0x80B2FA80: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebcr_2fa80(GM_CTX) {
    I2_FN(0x80B2FA80u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2FAA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1604;
    BL(0x80B2FAB0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCR_SID_HIDE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2FAD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B2FAF0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_2faf0(GM_CTX) {
    return;
}

/* 0x80B2FB00: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970; fields + 1280, + 1348 */
static void ebcr_2fb00(GM_CTX) {
    I2_FN(0x80B2FB00u);
    gptr sp = gm_frame_sp;
    R(4) = EBCR_DATA_9C44;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B2FB28u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, 0x80B70000u);
    R(5) = 0x80B70000u;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1540;
    LFS(2, F_1_40DC);
    R(4) = R(30) + 1604;
    LFS(1, F_0_40D0);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B2FB50u, hle_fn_800E7970);
    LFS(0, R(31) + 16592);
    R(3) = EBCR_DATA_9C78;
    R(0) = 1;
    R(4) = gm_u32(R(3) + 40);
    R(3) = R(30) + 1348;
    st16(base, (R(30) + 1280), R(4));
    R(4) = 1120;
    R(5) = 0;
    STFS(R(30) + AC_SPEED_Y, 0);
    gm_set_u8(R(30) + 4368, (uint8_t)R(0));
    R(12) = gm_u32(R(30) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2FB8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B2FBB0: not read further (by use): calls HandleYSpeed, doSpriteMovement, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 176, + 212, + 1280, + 1540, + 4360 */
static void ebcr_2fbb0(GM_CTX) {
    I2_FN(0x80B2FBB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2FBD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B2FBE0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B2FBE8u, hle_doSpriteMovement);
    R(0) = gm_u32(R(31) + 4360);
    R(3) = 0x80B70000u;
    LFS(1, F_2);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(31) + 212);
    R(3) = R(31) + R(0);
    R(4) = EBCR_DATA_9C78;
    R(3) = gm_u32(R(3) + 4340);
    FS(2, F(1) * F(0));
    LFS(0, R(4) + 44);
    LFS(1, R(3) + 176);
    LFS(3, R(31) + AC_POS_Y);
    FS(1, F(1) - F(2));
    FS(0, F(0) + F(1));
    cr_fcmp(ctx, 0, F(3), F(0));
    if (!CR_BIT(ctx, 0)) {
        FU(0) = FU(3);
    }
    R(0) = ld16(base, (R(31) + 1280));
    STFS(R(31) + AC_POS_Y, 0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 1604;
        BL(0x80B2FC4Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBCR_SID_DROP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B2FC70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B2FC90: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_2fc90(GM_CTX) {
    return;
}

/* 0x80B2FCA0: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970; fields + 4336 */
static void ebcr_2fca0(GM_CTX) {
    I2_FN(0x80B2FCA0u);
    gptr sp = gm_frame_sp;
    R(4) = EBCR_DATA_9C50;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B2FCC8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, 0x80B70000u);
    R(5) = 0x80B70000u;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1540;
    LFS(2, F_1_40DC);
    R(4) = R(30) + 1604;
    LFS(1, F_0_40D0);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B2FCF0u, hle_fn_800E7970);
    LFS(0, R(31) + 16592);
    STFS(R(30) + AC_SPEED_Y, 0);
    R(3) = EBCR_DATA_9C78;
    LFS(1, R(30) + 4336);
    R(0) = 1;
    LFS(0, R(3) + 48);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    LFS(0, R(3) + 116);
    FS(0, F(1) + F(0));
    gm_set_u8(R(30) + 4368, (uint8_t)R(0));
    STFS(R(30) + AC_POS_Z, 0);
}

/* 0x80B2FD40: not read further (by use): calls HandleYSpeed, doSpriteMovement, ebcr_2fec0, fn_4_5BC0, checkFootEnm__5dBc_cFv; fields + 96, + 172, + 176, + 180, + 212, + 260, + 840, + 1540 */
static void ebcr_2fd40(GM_CTX) {
    I2_FN(0x80B2FD40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B2FD68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B2FD70u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B2FD78u, hle_doSpriteMovement);
    R(0) = gm_u32(R(31) + 4360);
    R(3) = 0x80B70000u;
    R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = 0x43300000u;
    R(4) = R(31) + R(4);
    LFS(1, F_2);
    LFS(0, R(31) + 212);
    R(8) = EBCR_DATA_9C78;
    R(3) = gm_u32(R(4) + 4340);
    R(7) = D_8042C1A0;
    FS(2, F(1) * F(0));
    LFS(0, R(8) + 44);
    LFS(1, R(3) + 176);
    R(5) = 0x80B70000u;
    gm_set_u32(sp + 32, R(0));
    R(6) = 0x80B70000u;
    FS(3, F(1) - F(2));
    { uint32_t ea_ = (R(5) + 16616); FU(2) = ld64(base, ea_); }
    LFS(1, R(8) + 148);
    R(3) = R(31) + AC_POS_Y;
    R(4) = sp + 16;
    R(5) = sp + 12;
    FS(3, F(0) + F(3));
    LFS(0, R(6) + 16612);
    STFS(sp + 16, 3);
    LFS(3, R(31) + 4332);
    FS(1, F(3) + F(1));
    STFS(sp + 12, 1);
    R(0) = gm_u8(R(31) + 840);
    R(0) = gm_u8(R(7) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(0));
    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(sp + 8, 0);
    BL(0x80B2FE18u, hle_fn_4_13470);
    R(3) = sp + 8;
    R(4) = EBCR_DATA_9C5C;
    BL(0x80B2FE28u, hle_fn_4_5BC0);
    FU(0) = fctiw_bits(F(1), 1);
    R(4) = 0x80B80000u;
    LFS(1, R(31) + AC_POS_Z);
    R(3) = R(31) + 4028;
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    R(4) = R(4) - 25504;
    R(0) = gm_u32(sp + 44);
    R(6) = sp + 20;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    R(5) = 0;
    LFS(0, R(31) + AC_POS_Y);
    R(7) = 0;
    LFS(2, R(31) + AC_POS_X);
    R(8) = 0;
    STFS(sp + 20, 2);
    STFS(sp + 24, 0);
    STFS(sp + 28, 1);
    R(12) = gm_u32(R(31) + 4028);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B2FE7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B2FE84u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBCR_SID_LANDON;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B2FEA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B2FEC0: not read further (by use): no calls */
static void ebcr_2fec0(GM_CTX) {
    LFS(3, R(4) + 0);
    LFS(2, R(5) + 0);
    cr_fcmp(ctx, 1, F(3), F(2));
    if (CR_BIT(ctx, 6)) {
        R(3) = 0x80B70000u;
        LFS(1, F_0_40D0);
        return;
    }
    cr_fcmp(ctx, 0, F(3), F(2));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 0);
        if (!wm_fle(GM_PASS, 0, 3)) {
            if (!CR_BIT(ctx, 6)) {
                if (wm_fge(GM_PASS, 0, 2)) {
                    R(3) = 0x80B70000u;
                    LFS(1, F_1_40DC);
                    return;
                }
                FS(1, F(0) - F(3));
                FS(0, F(2) - F(3));
                FS(1, F(1) / F(0));
                return;
            }
        }
        R(3) = 0x80B70000u;
        LFS(1, F_0_40D0);
        return;
    }
    LFS(0, R(3) + 0);
    if (!wm_fge(GM_PASS, 0, 3)) {
        if (!CR_BIT(ctx, 6)) {
            if (wm_fle(GM_PASS, 0, 2)) {
                R(3) = 0x80B70000u;
                LFS(1, F_1_40DC);
                return;
            }
            FS(1, F(0) - F(3));
            FS(0, F(2) - F(3));
            FS(1, F(1) / F(0));
            return;
        }
    }
    R(3) = 0x80B70000u;
    LFS(1, F_0_40D0);
}

/* 0x80B2FF80: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_2ff80(GM_CTX) {
    return;
}

/* 0x80B2FF90: probably an effect created; calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib, fn_4_47250, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180, + 260, + 1280, + 1348 (by use) */
static void ebcr_effect_ff90(GM_CTX) {
    I2_FN(0x80B2FF90u);
    gptr sp = gm_frame_sp;
    R(4) = EBCR_DATA_9C6C;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B2FFB8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, 0x80B70000u);
    R(5) = 0x80B70000u;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1540;
    LFS(2, F_1_40DC);
    R(4) = R(30) + 1604;
    LFS(1, F_0_40D0);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B2FFE0u, hle_fn_800E7970);
    LFS(0, R(31) + 16592);
    NV_R(31, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    R(3) = 0x80430000u;
    R(4) = 0;
    R(5) = 1;
    st16(base, (R(30) + AC_ANGLE_Z), R(31));
    R(6) = 0;
    R(7) = 0;
    R(3) = gm_u32(R(3) - 24568);
    BL(0x80B3000Cu, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
    R(3) = R(30);
    BL(0x80B30014u, hle_fn_4_47250);
    gm_set_u8(R(30) + 4368, (uint8_t)R(31));
    LFS(2, R(30) + AC_POS_Z);
    R(3) = EBCR_DATA_AB64;
    LFS(1, R(30) + AC_POS_Y);
    R(5) = sp + 12;
    LFS(0, R(30) + AC_POS_X);
    R(4) = 0;
    STFS(sp + 12, 0);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 16, 1);
    STFS(sp + 20, 2);
    BL(0x80B3004Cu, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1290;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30068u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = EBCR_DATA_9C78;
    R(0) = gm_u32(R(3) + 56);
    st16(base, (R(30) + 1280), R(0));
}

/* 0x80B30090: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1280, + 1540 */
static void ebcr_30090(GM_CTX) {
    I2_FN(0x80B30090u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B300B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B300C0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B300C8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B300D0u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_40D0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 1604;
        BL(0x80B300F8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80358284;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3011Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B30130: a tail call to fn_800AC0A0 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_30130(GM_CTX) {
    hle_fn_800AC0A0(ctx, base); return;
}

/* 0x80B30140: not read further (by use): calls fn_800ACC20; fields + 4336 */
static void ebcr_30140(GM_CTX) {
    I2_FN(0x80B30140u);
    NV_R(31, R(3));
    BL(0x80B30158u, hle_fn_800ACC20);
    LFS(1, R(31) + 4336);
    R(3) = EBCR_DATA_9C78;
    LFS(0, R(3) + 116);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Z, 0);
}

/* 0x80B30190: a tail call to fn_800ACD70 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_30190(GM_CTX) {
    hle_fn_800ACD70(ctx, base); return;
}

/* 0x80B301A0: a tail call to fn_800ACD60 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_301a0(GM_CTX) {
    hle_fn_800ACD60(ctx, base); return;
}

/* 0x80B301B0: not read further (by use): calls fn_800ACF20; fields + 260, + 4336 */
static void ebcr_301b0(GM_CTX) {
    I2_FN(0x80B301B0u);
    NV_R(31, R(3));
    BL(0x80B301C8u, hle_fn_800ACF20);
    LFS(1, R(31) + 4336);
    R(3) = EBCR_DATA_9C78;
    R(0) = 0;
    LFS(0, R(3) + 116);
    FS(0, F(1) + F(0));
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    STFS(R(31) + AC_POS_Z, 0);
}

/* 0x80B30200: a tail call to fn_800AD000 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_30200(GM_CTX) {
    hle_fn_800AD000(ctx, base); return;
}

/* 0x80B30210: a tail call to fn_800ACFF0 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_30210(GM_CTX) {
    hle_fn_800ACFF0(ctx, base); return;
}

/* 0x80B30220: a tail call to fn_800AD4F0 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_30220(GM_CTX) {
    hle_fn_800AD4F0(ctx, base); return;
}

/* 0x80B30230: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv, fn_800AA480, HandleYSpeed, doSpriteMovement; fields + 96, + 176, + 236, + 258, + 260, + 916, + 1540, + 1752 */
static void ebcr_30230(GM_CTX) {
    I2_FN(0x80B30230u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B30258u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1752);
    R(3) = R(31) + 1752;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3026Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1604;
    BL(0x80B30274u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1940);
        if (CMPS(R(0), 2) != 0) {
            R(3) = R(31);
            BL(0x80B30290u, hle_fn_800AA480);
            R(0) = 2;
            gm_set_u32(R(31) + 1940, R(0));
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B302ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBCR_SID_FIREHIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B302C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_9 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B302E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358484;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B302F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) skip_9 = 1;
    }
    int skip_10 = 0;
    if (!skip_9) {
        R(3) = 0x80B70000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_40D0);
        if (!wm_fge(GM_PASS, 1, 0)) {
            R(0) = gm_u32(R(31) + 1940);
            if (CMPS(R(0), 2) != 0) {
                skip_10 = 1;
            }
        }
        if (!skip_10) {
            R(3) = R(31);
            BL(0x80B3032Cu, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B30334u, hle_doSpriteMovement);
            skip_10 = 1;
        }
    }
    if (!skip_10) {
        R(3) = R(31);
        BL(0x80B30340u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B30348u, hle_doSpriteMovement);
    }
    R(0) = gm_u32(R(31) + 1940);
    if (CMPS(R(0), 2) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + 2752));
        R(0) = R(3) + 512;
        st16(base, (R(31) + 2752), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), 6144) > 0) {
            R(0) = 6144;
            st16(base, (R(31) + 2752), R(0));
        }
        R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        R(3) = R(31);
        R(0) = (int16_t)ld16(base, (R(31) + 2752));
        R(0) = R(4) + R(0);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1392);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B30398u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1348);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B303ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B303C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EBCR_SID_FIREHIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B303DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1340);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B303F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = 0;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    R(3) = EBCR_DATA_9C78;
    LFS(2, R(31) + 4332);
    LFS(1, R(3) + 148);
    LFS(0, R(31) + AC_POS_Y);
    FS(1, F(2) + F(1));
    if (wm_fle(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1380);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B30438u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1332);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3044Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 2720);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 2720, R(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = EBCR_RO_40F0;
            LFS(0, R(3) + R(0));
            STFS(R(31) + AC_SPEED_Y, 0);
        } else {
            R(3) = 0x80B70000u;
            LFS(0, F_0_40D0);
            R(3) = R(31);
            STFS(R(31) + AC_SPEED_Y, 0);
            R(4) = EBCR_SID_SHELLATK;
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B3049Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B304B0: not read further (by use): no calls */
static void ebcr_304b0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1296;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B304D0: not read further (by use): no calls */
static void ebcr_304d0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1294;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B304F0: a tail call to fn_800AD710 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_304f0(GM_CTX) {
    hle_fn_800AD710(ctx, base); return;
}

/* 0x80B30500: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer; fields + 172, + 260, + 288, + 1280 */
static void ebcr_30500(GM_CTX) {
    I2_FN(0x80B30500u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80B3051Cu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    LFS(1, R(31) + AC_POS_X);
    LFS(0, R(3) + 172);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(7) = 1;
    } else {
        R(7) = 0;
    }
    R(5) = 0x80B70000u;
    R(4) = D_8042C1A0;
    LFS(2, F_0_3_4100);
    R(0) = gm_u8(R(4) + R(7));
    R(3) = 0x43300000u;
    gm_set_u32(sp + 16, R(3));
    R(6) = 0x80B70000u;
    R(5) = (int8_t)R(0);
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(5));
    R(0) = gm_u32(R(31) + AC_PROPERTIES);
    R(4) = EBCR_DATA_9C78;
    { uint32_t ea_ = (R(6) + 16616); FU(1) = ld64(base, ea_); }
    R(3) = 0;
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    R(0) = R(0) & 0xFFFFFDFFu;
    gm_set_u8(R(31) + 840, (uint8_t)R(7));
    FS(1, F(0) - F(1));
    STFS(R(31) + AC_ACCEL_F, 2);
    LFS(0, R(4) + 64);
    FS(0, F(1) * F(0));
    st16(base, (R(31) + AC_ANGLE_Z), R(3));
    STFS(R(31) + AC_SPEED_MAX_X, 0);
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    gm_set_u8(R(31) + 4368, (uint8_t)R(3));
    R(0) = gm_u32(R(4) + 68);
    st16(base, (R(31) + 1280), R(0));
}

/* 0x80B305D0: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWallEnm__5dBc_cFPf, fn_800AAF80; fields + 96, + 172, + 232, + 258, + 840, + 1280, + 1348, + 2752 */
static void ebcr_305d0(GM_CTX) {
    I2_FN(0x80B305D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, R(3));
    BL(0x80B305FCu, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B30604u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B3060Cu, hle_doSpriteMovement);
    R(4) = (int16_t)ld16(base, (R(31) + 2752));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30630u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30644u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30658u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B30660u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_40D0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B30680u, hle_checkWallEnm__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80B30690u, hle_fn_800AAF80);
        R(3) = gm_u8(R(31) + 840);
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = 0x43300000u;
        R(5) = cntlzw(R(3));
        R(3) = 0x80B70000u;
        R(7) = rotl32(R(5), 27) & 0xFFu;
        R(4) = D_8042C1A0;
        R(4) = gm_u8(R(4) + R(7));
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        gm_set_u32(sp + 8, R(0));
        R(6) = 0x80B80000u;
        R(0) = (int8_t)R(4);
        { uint32_t ea_ = (R(3) + 16616); FU(1) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        R(6) = R(6) - 25480;
        R(3) = R(31) + 1348;
        R(4) = 1298;
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        R(5) = 0;
        gm_set_u8(R(31) + 840, (uint8_t)R(7));
        FS(1, F(0) - F(1));
        STFS(R(31) + AC_SPEED_X, 2);
        LFS(0, R(6) + 64);
        FS(0, F(1) * F(0));
        STFS(R(31) + AC_SPEED_MAX_X, 0);
        R(12) = gm_u32(R(31) + 1348);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3070Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(4) = EBCR_DATA_9C78;
        R(3) = gm_u8(R(4) + 156);
        LFS(4, R(4) + 80);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        NV_R(27, rotl32(R(0), 1) & 0x1u);
        CR0(ctx, R(27));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80B70000u;
            LFS(4, F_0_40D0);
        }
        R(3) = gm_u8(R(31) + 840);
        NV_R(28, D_8042C1A0);
        R(0) = 0x43300000u;
        R(4) = gm_u8(R(28) + R(3));
        R(3) = 0x80B70000u;
        LFS(0, R(31) + AC_SPEED_X);
        NV_R(26, R(31));
        R(4) = (int8_t)R(4);
        gm_set_u32(sp + 8, R(0));
        R(0) = R(4) ^ 0x80000000u;
        FU(3) = FU(0) & ~0x8000000000000000ull;
        gm_set_u32(sp + 12, R(0));
        NV_R(25, 0);
        { uint32_t ea_ = (R(3) + 16616); FU(2) = ld64(base, ea_); }
        NV_R(29, 0x80B90000u);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        LFS(0, R(31) + AC_POS_X);
        F(3) = frsp(F(3));
        FS(1, F(1) - F(2));
        NV_R(30, 0x80B90000u);
        FS(1, F(4) * F(1));
        FS(0, F(0) + F(1));
        FS(31, F(0) - F(3));
        FS(30, F(0) + F(3));
        for (;;) {
            R(3) = gm_u32(R(26) + 4340);
            LFS(0, R(3) + 172);
            if (wm_fge(GM_PASS, 0, 31)) {
                if (wm_fle(GM_PASS, 0, 30)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                    gm_set_u32(R(31) + 4360, R(25));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 1312);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B307E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(31) + 840);
                        R(4) = R(29) - 20676;
                        R(0) = gm_u8(R(28) + R(0));
                        R(0) = (int8_t)R(0);
                        R(0) = ((int32_t)R(0) * (int32_t)R(3));
                        R(3) = R(31);
                        st16(base, (R(31) + AC_ANGLE_Y), R(0));
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B30810u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(3) = R(31);
                        R(4) = R(30) - 20740;
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B3082Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
            NV_R(25, R(25) + 1);
            NV_R(26, R(26) + 4);
            if (CMPS(R(25), 5) >= 0) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 48;
}

/* 0x80B30870: not read further (by use): no calls; fields + 288 */
static void ebcr_30870(GM_CTX) {
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
}

/* 0x80B30880: not read further (by use): no calls */
static void ebcr_30880(GM_CTX) {
    R(4) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_0_40D0);
    STFS(R(3) + AC_ACCEL_F, 0);
    gm_set_u8(R(3) + 4368, (uint8_t)R(0));
}

/* 0x80B308A0: not read further (by use): calls HandleYSpeed, fn_4_5BC0, checkFootEnm__5dBc_cFv, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 172, + 258, + 840, + 2752, + 4360 */
static void ebcr_308a0(GM_CTX) {
    I2_FN(0x80B308A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B308B8u, hle_HandleYSpeed);
    R(0) = gm_u32(R(31) + 4360);
    R(4) = EBCR_DATA_9C78;
    R(3) = R(31) + AC_POS_X;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(4) + 72);
    R(5) = R(31) + R(0);
    R(4) = sp + 8;
    R(5) = gm_u32(R(5) + 4340);
    LFS(0, R(5) + 172);
    STFS(sp + 8, 0);
    BL(0x80B308E8u, hle_fn_4_5BC0);
    STFS(R(31) + AC_POS_X, 1);
    R(3) = R(31) + 492;
    BL(0x80B308F4u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_40D0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = (int16_t)ld16(base, (R(31) + 2752));
    R(4) = EBCR_DATA_9C78;
    R(0) = (int16_t)ld16(base, (R(4) + 84));
    R(4) = (int16_t)ld16(base, (R(4) + 86));
    R(0) = R(3) + R(0);
    R(3) = (int16_t)R(0);
    if (CMPS(R(3), R(4)) < 0) {
        R(3) = R(4);
    }
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(4) = (int16_t)R(3);
    st16(base, (R(31) + 2752), R(3));
    R(3) = R(31);
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30958u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3096Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30980u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, sp + 8);
    LFS(1, R(31) + AC_POS_X);
    R(3) = EBCR_DATA_9C78;
    LFS(0, R(3) + 76);
    FS(1, F(2) - F(1));
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    if (wm_fle(GM_PASS, 1, 0)) {
        R(4) = 0x80B70000u;
        R(3) = R(31);
        LFS(0, F_0_40D0);
        R(4) = R(31) + AC_POS_X;
        STFS(R(31) + AC_SPEED_X, 0);
        BL(0x80B309C4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(31) + 840, (uint8_t)R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1312);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B309DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(31) + 840);
        R(4) = D_8042C1A0;
        R(5) = (int16_t)ld16(base, (R(31) + 2752));
        R(4) = gm_u8(R(4) + R(0));
        R(6) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        { uint32_t a_ = R(5); R(0) = 0x7FFFu - a_; ctx->xer_ca = 0x7FFFu >= a_; }
        R(4) = (int8_t)R(4);
        R(3) = ((int32_t)R(4) * (int32_t)R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
        R(4) = (int16_t)R(3);
        if (CR_BIT(ctx, 0)) {
            if (CMPS(R(6), R(4)) <= 0) {
                R(0) = R(5) + R(6);
                if (CMPS(R(4), R(0)) <= 0) {
                    st16(base, (R(31) + AC_ANGLE_Y), R(4));
                    R(3) = R(31);
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(4) = EBCR_SID_SHELLOUT;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B30A40u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            if (CMPS(R(6), R(4)) > 0) {
                R(3) = 0x10000u;
                R(0) = R(3) - 32768;
                if (CMPS(R(4), R(0)) < 0) {
                    return;
                }
                R(0) = R(5) + R(6);
                if (CMPS(R(4), R(0)) > 0) {
                    return;
                }
            }
            st16(base, (R(31) + AC_ANGLE_Y), R(4));
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = EBCR_SID_SHELLOUT;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B30A88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B30AA0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_30aa0(GM_CTX) {
    return;
}

/* 0x80B30AB0: not read further (by use): calls fn_800ADCE0; fields + 1280 */
static void ebcr_30ab0(GM_CTX) {
    I2_FN(0x80B30AB0u);
    NV_R(31, R(3));
    BL(0x80B30AC8u, hle_fn_800ADCE0);
    R(0) = 0;
    gm_set_u8(R(31) + 4368, (uint8_t)R(0));
    R(3) = EBCR_DATA_9C78;
    R(0) = gm_u32(R(3) + 60);
    st16(base, (R(31) + 1280), R(0));
}

/* 0x80B30B00: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, querySomething__Q23m3d6fanm_cFv, fn_800AA4F0; fields + 96, + 864, + 1280, + 1540, + 1752, + 1940 */
static void ebcr_30b00(GM_CTX) {
    I2_FN(0x80B30B00u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B30B28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1752);
    R(3) = R(31) + 1752;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30B3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B30B44u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B30B4Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B30B54u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_40D0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1424);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31) + 1604;
                BL(0x80B30C40u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 1172);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B30C5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(0) = gm_u32(R(31) + 1940);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1284);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B30BB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1604;
        BL(0x80B30BBCu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1940);
            R(0) = R(0) | 0x1u;
            gm_set_u32(R(31) + 1940, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 1940);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1288);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B30BF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1604;
        BL(0x80B30BF8u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1940);
            R(0) = R(0) & 0xFFFFFFFDu;
            gm_set_u32(R(31) + 1940, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 1940);
    if (CMPS(R(0), 1) != 0) {
        return;
    }
    R(3) = R(31);
    BL(0x80B30C20u, hle_fn_800AA4F0);
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B30C70: a tail call to fn_800ADE40 (no StateID or vtable here refers to it) (by use) */
static void ebcr_thunk_30c70(GM_CTX) {
    hle_fn_800ADE40(ctx, base); return;
}

/* 0x80B30C80: not read further (by use): calls fn_4_47D30; fields + 260 */
static void ebcr_30c80(GM_CTX) {
    I2_FN(0x80B30C80u);
    NV_R(31, R(3));
    BL(0x80B30C98u, hle_fn_4_47D30);
    R(3) = 0x80B70000u;
    LFS(0, F_4500_4104);
    R(5) = EBCR_DATA_9C78;
    STFS(R(31) + AC_POS_Z, 0);
    R(4) = 0x80430000u;
    R(3) = 1;
    R(0) = 0;
    LFS(0, R(5) + 136);
    STFS(R(31) + AC_SPEED_MAX_Y, 0);
    R(4) = gm_u32(R(4) - 25280);
    R(4) = gm_u32(R(4) + 24);
    gm_set_u32(R(4) + 980, R(3));
    gm_set_u32(R(4) + 1116, R(3));
    gm_set_u8(R(31) + 4368, (uint8_t)R(0));
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    gm_set_u32(R(31) + 864, R(3));
}

/* 0x80B30CF0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkZoneBoundaries__13dStageActor_cFUi; fields + 96, + 176, + 236, + 864, + 1348, + 1540, + 4332 */
static void ebcr_30cf0(GM_CTX) {
    I2_FN(0x80B30CF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B30D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B30D20u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B30D28u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1356);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30D3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80B30DFCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
            return;
        }
        return;
    }
    R(3) = 0x80B70000u;
    R(5) = EBCR_DATA_9C78;
    LFS(3, R(31) + 4332);
    LFS(2, R(5) + 148);
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0_40D0);
    FS(2, F(3) + F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    LFS(0, R(31) + AC_POS_Y);
    if (!wm_fle(GM_PASS, 0, 2)) {
        return;
    }
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    LFS(2, R(5) + 140);
    R(4) = 0x80B70000u;
    R(0) = 0;
    R(3) = R(31);
    LFS(1, F_1_40DC);
    FS(0, F(2) * F(0));
    STFS(R(31) + AC_SPEED_Y, 0);
    LFS(0, R(5) + 144);
    STFS(R(31) + AC_ACCEL_Y, 0);
    gm_set_u32(R(31) + 628, R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1360);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30DC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1325;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30DE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B30E10: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcr_noop_30e10(GM_CTX) {
    return;
}

/* 0x80B30E20: not read further (by use): no calls */
static void ebcr_30e20(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1289;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B30E40: not read further (by use): no calls */
static void ebcr_30e40(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_8);
}

/* 0x80B30E50: not read further (by use): no calls */
static void ebcr_30e50(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1_40DC);
}

/* 0x80B30E60: not read further (by use): no calls */
static void ebcr_30e60(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1_40DC);
}

/* 0x80B30E70: not read further (by use): no calls */
static void ebcr_30e70(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_M1_4114);
}

/* 0x80B30E80: not read further (by use): no calls */
static void ebcr_30e80(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_0_40D0);
}

/* 0x80B30E90: not read further (by use): no calls; fields + 96 */
static void ebcr_30e90(GM_CTX) {
    I2_FN(0x80B30E90u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1188);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B30EACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)R(3);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
}

/* 0x80B30ED0: not read further (by use): no calls */
static void ebcr_30ed0(GM_CTX) {
    R(3) = 0;
}

/* 0x80B30EE0: not read further (by use): no calls */
static void ebcr_30ee0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_64_4118);
}

/* 0x80B30EF0: not read further (by use): no calls */
static void ebcr_30ef0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_15_411C);
}

/* 0x80B30F00: not read further (by use): calls fn_800A9090; fields + 4368 */
static void ebcr_30f00(GM_CTX) {
    I2_FN(0x80B30F00u);
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x80B30F20u, hle_fn_800A9090);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 4368);
        if (CMPS(R(0), 0) == 0) {
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x80B30F60: not read further (by use): no calls */
static void ebcr_30f60(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 1125;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B30F80: daEnBossCastleRoy_c::dtor (vtable 0x80B79D18 + 0x48) */
static void ebcr_dtor(GM_CTX) {
    I2_FN(0x80B30F80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(5) = 296;
            R(4) = D_80B1CF10;
            R(6) = 1;
            R(3) = R(3) + 4028;
            BL(0x80B30FC0u, __destroy_arr_802DCA98);
            R(3) = R(30) + 3752;
            R(4) = D_80B21620;
            R(5) = 276;
            R(6) = 1;
            BL(0x80B30FD8u, __destroy_arr_802DCA98);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80B30FE4u, hle_fn_800A8B10);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B30FF4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B31010: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebcr_sinit(GM_CTX) {
    I2_FN(0x80B31010u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 832;
    NV_R(28, EBCR_PROFILE);
    NV_R(29, EBCR_RO_40D0);
    R(11) = gm_u32(R(28) + 2424);
    LFS(1, R(29) + 0);
    R(12) = R(28) + 48;
    LFS(0, R(29) + 80);
    R(5) = R(28) + 2424;
    R(4) = R(28) + 2436;
    R(3) = R(28) + 2448;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, EBCR_BSS_AB30);
    R(9) = gm_u32(R(5) + 8);
    NV_R(24, R(28) + 3144);
    R(8) = gm_u32(R(28) + 2436);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2448);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    STFS(R(12) + 20, 1);
    STFS(R(12) + 24, 0);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    STFS(R(12) + 28, 1);
    STFS(R(12) + 32, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    STFS(R(12) + 36, 1);
    STFS(R(12) + 40, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    STFS(R(12) + 44, 1);
    STFS(R(12) + 48, 0);
    gm_set_u32(sp + 764, R(11));
    gm_set_u32(sp + 768, R(10));
    gm_set_u32(sp + 772, R(9));
    gm_set_u32(sp + 776, R(8));
    gm_set_u32(sp + 780, R(7));
    gm_set_u32(sp + 784, R(6));
    gm_set_u32(sp + 788, R(5));
    gm_set_u32(sp + 792, R(4));
    gm_set_u32(sp + 796, R(0));
    BL(0x80B310E4u, hle_fn_4_15840);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(27) + 12;
    BL(0x80B310F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 12;
    NV_R(24, gm_u32(sp + 788));
    R(12) = gm_u32(sp + 792);
    R(11) = gm_u32(sp + 796);
    NV_R(30, EBCR_DATA_AAFC);
    R(10) = gm_u32(sp + 776);
    NV_R(31, 0x80B30000u);
    R(9) = gm_u32(sp + 780);
    R(4) = R(31) + 8576;
    R(8) = gm_u32(sp + 784);
    R(5) = R(27) + 0;
    R(7) = gm_u32(sp + 764);
    R(6) = gm_u32(sp + 768);
    R(0) = gm_u32(sp + 772);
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
    BL(0x80B31160u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2460;
    R(4) = R(28) + 2472;
    R(3) = R(28) + 2484;
    R(11) = gm_u32(R(28) + 2460);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3184);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2472);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2484);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 728, R(11));
    gm_set_u32(sp + 732, R(10));
    gm_set_u32(sp + 736, R(9));
    gm_set_u32(sp + 740, R(8));
    gm_set_u32(sp + 744, R(7));
    gm_set_u32(sp + 748, R(6));
    gm_set_u32(sp + 752, R(5));
    gm_set_u32(sp + 756, R(4));
    gm_set_u32(sp + 760, R(0));
    BL(0x80B311BCu, hle_fn_4_15830);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 76;
    BL(0x80B311CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 76;
    NV_R(24, gm_u32(sp + 752));
    R(12) = gm_u32(sp + 756);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 760);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 740);
    R(9) = gm_u32(sp + 744);
    R(8) = gm_u32(sp + 748);
    R(7) = gm_u32(sp + 728);
    R(6) = gm_u32(sp + 732);
    R(0) = gm_u32(sp + 736);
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
    BL(0x80B3122Cu, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2496;
    R(4) = R(28) + 2508;
    R(3) = R(28) + 2520;
    R(11) = gm_u32(R(28) + 2496);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3224);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2508);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2520);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 692, R(11));
    gm_set_u32(sp + 696, R(10));
    gm_set_u32(sp + 700, R(9));
    gm_set_u32(sp + 704, R(8));
    gm_set_u32(sp + 708, R(7));
    gm_set_u32(sp + 712, R(6));
    gm_set_u32(sp + 716, R(5));
    gm_set_u32(sp + 720, R(4));
    gm_set_u32(sp + 724, R(0));
    BL(0x80B31288u, hle_fn_4_15820);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 140;
    BL(0x80B31298u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 140;
    NV_R(24, gm_u32(sp + 716));
    R(12) = gm_u32(sp + 720);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 724);
    R(5) = R(27) + 128;
    R(10) = gm_u32(sp + 704);
    R(9) = gm_u32(sp + 708);
    R(8) = gm_u32(sp + 712);
    R(7) = gm_u32(sp + 692);
    R(6) = gm_u32(sp + 696);
    R(0) = gm_u32(sp + 700);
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
    BL(0x80B312F8u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2532;
    R(4) = R(28) + 2544;
    R(3) = R(28) + 2556;
    R(11) = gm_u32(R(28) + 2532);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3272);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2544);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2556);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 656, R(11));
    gm_set_u32(sp + 660, R(10));
    gm_set_u32(sp + 664, R(9));
    gm_set_u32(sp + 668, R(8));
    gm_set_u32(sp + 672, R(7));
    gm_set_u32(sp + 676, R(6));
    gm_set_u32(sp + 680, R(5));
    gm_set_u32(sp + 684, R(4));
    gm_set_u32(sp + 688, R(0));
    BL(0x80B31354u, hle_fn_4_15810);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 204;
    BL(0x80B31364u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 204;
    NV_R(24, gm_u32(sp + 680));
    R(12) = gm_u32(sp + 684);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 688);
    R(5) = R(27) + 192;
    R(10) = gm_u32(sp + 668);
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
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
    BL(0x80B313C4u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2568;
    R(4) = R(28) + 2580;
    R(3) = R(28) + 2592;
    R(11) = gm_u32(R(28) + 2568);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3312);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2580);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2592);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 620, R(11));
    gm_set_u32(sp + 624, R(10));
    gm_set_u32(sp + 628, R(9));
    gm_set_u32(sp + 632, R(8));
    gm_set_u32(sp + 636, R(7));
    gm_set_u32(sp + 640, R(6));
    gm_set_u32(sp + 644, R(5));
    gm_set_u32(sp + 648, R(4));
    gm_set_u32(sp + 652, R(0));
    BL(0x80B31420u, hle_fn_4_15800);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 268;
    BL(0x80B31430u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 268;
    NV_R(24, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 652);
    R(5) = R(27) + 256;
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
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
    BL(0x80B31490u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2604;
    R(4) = R(28) + 2616;
    R(3) = R(28) + 2628;
    R(11) = gm_u32(R(28) + 2604);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3352);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2616);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2628);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 584, R(11));
    gm_set_u32(sp + 588, R(10));
    gm_set_u32(sp + 592, R(9));
    gm_set_u32(sp + 596, R(8));
    gm_set_u32(sp + 600, R(7));
    gm_set_u32(sp + 604, R(6));
    gm_set_u32(sp + 608, R(5));
    gm_set_u32(sp + 612, R(4));
    gm_set_u32(sp + 616, R(0));
    BL(0x80B314ECu, hle_fn_4_11D00);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 332;
    BL(0x80B314FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 332;
    NV_R(24, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 616);
    R(5) = R(27) + 320;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 332, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3155Cu, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2640;
    R(4) = R(28) + 2652;
    R(3) = R(28) + 2664;
    R(11) = gm_u32(R(28) + 2640);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3388);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2652);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2664);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 548, R(11));
    gm_set_u32(sp + 552, R(10));
    gm_set_u32(sp + 556, R(9));
    gm_set_u32(sp + 560, R(8));
    gm_set_u32(sp + 564, R(7));
    gm_set_u32(sp + 568, R(6));
    gm_set_u32(sp + 572, R(5));
    gm_set_u32(sp + 576, R(4));
    gm_set_u32(sp + 580, R(0));
    BL(0x80B315B8u, hle_fn_4_11D10);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 396;
    BL(0x80B315C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 396;
    NV_R(24, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 580);
    R(5) = R(27) + 384;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(R(3) + 12, R(24));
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
    BL(0x80B31628u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2676;
    R(4) = R(28) + 2688;
    R(3) = R(28) + 2700;
    R(11) = gm_u32(R(28) + 2676);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3424);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2688);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2700);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 512, R(11));
    gm_set_u32(sp + 516, R(10));
    gm_set_u32(sp + 520, R(9));
    gm_set_u32(sp + 524, R(8));
    gm_set_u32(sp + 528, R(7));
    gm_set_u32(sp + 532, R(6));
    gm_set_u32(sp + 536, R(5));
    gm_set_u32(sp + 540, R(4));
    gm_set_u32(sp + 544, R(0));
    BL(0x80B31684u, hle_fn_4_11D20);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 460;
    BL(0x80B31694u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 460;
    NV_R(24, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 544);
    R(5) = R(27) + 448;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 460, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B316F4u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2712;
    R(4) = R(28) + 2724;
    R(3) = R(28) + 2736;
    R(11) = gm_u32(R(28) + 2712);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3460);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2724);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2736);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 476, R(11));
    gm_set_u32(sp + 480, R(10));
    gm_set_u32(sp + 484, R(9));
    gm_set_u32(sp + 488, R(8));
    gm_set_u32(sp + 492, R(7));
    gm_set_u32(sp + 496, R(6));
    gm_set_u32(sp + 500, R(5));
    gm_set_u32(sp + 504, R(4));
    gm_set_u32(sp + 508, R(0));
    BL(0x80B31750u, hle_fn_4_11D30);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 524;
    BL(0x80B31760u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 524;
    NV_R(24, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 508);
    R(5) = R(27) + 512;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 524, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B317C0u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2748;
    R(4) = R(28) + 2760;
    R(3) = R(28) + 2772;
    R(11) = gm_u32(R(28) + 2748);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3500);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2760);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2772);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 440, R(11));
    gm_set_u32(sp + 444, R(10));
    gm_set_u32(sp + 448, R(9));
    gm_set_u32(sp + 452, R(8));
    gm_set_u32(sp + 456, R(7));
    gm_set_u32(sp + 460, R(6));
    gm_set_u32(sp + 464, R(5));
    gm_set_u32(sp + 468, R(4));
    gm_set_u32(sp + 472, R(0));
    BL(0x80B3181Cu, hle_fn_4_11D40);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 588;
    BL(0x80B3182Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 588;
    NV_R(24, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 472);
    R(5) = R(27) + 576;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 588, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B3188Cu, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2784;
    R(4) = R(28) + 2796;
    R(3) = R(28) + 2808;
    R(11) = gm_u32(R(28) + 2784);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3536);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2796);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2808);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 404, R(11));
    gm_set_u32(sp + 408, R(10));
    gm_set_u32(sp + 412, R(9));
    gm_set_u32(sp + 416, R(8));
    gm_set_u32(sp + 420, R(7));
    gm_set_u32(sp + 424, R(6));
    gm_set_u32(sp + 428, R(5));
    gm_set_u32(sp + 432, R(4));
    gm_set_u32(sp + 436, R(0));
    BL(0x80B318E8u, hle_fn_4_11D50);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 652;
    BL(0x80B318F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 652;
    NV_R(24, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 436);
    R(5) = R(27) + 640;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 652, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B31958u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2820;
    R(4) = R(28) + 2832;
    R(3) = R(28) + 2844;
    R(11) = gm_u32(R(28) + 2820);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3572);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2832);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2844);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 368, R(11));
    gm_set_u32(sp + 372, R(10));
    gm_set_u32(sp + 376, R(9));
    gm_set_u32(sp + 380, R(8));
    gm_set_u32(sp + 384, R(7));
    gm_set_u32(sp + 388, R(6));
    gm_set_u32(sp + 392, R(5));
    gm_set_u32(sp + 396, R(4));
    gm_set_u32(sp + 400, R(0));
    BL(0x80B319B4u, hle_fn_4_11D60);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 716;
    BL(0x80B319C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 716;
    NV_R(24, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 400);
    R(5) = R(27) + 704;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 716, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B31A24u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2856;
    R(4) = R(28) + 2868;
    R(3) = R(28) + 2880;
    R(11) = gm_u32(R(28) + 2856);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3608);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2868);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2880);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 332, R(11));
    gm_set_u32(sp + 336, R(10));
    gm_set_u32(sp + 340, R(9));
    gm_set_u32(sp + 344, R(8));
    gm_set_u32(sp + 348, R(7));
    gm_set_u32(sp + 352, R(6));
    gm_set_u32(sp + 356, R(5));
    gm_set_u32(sp + 360, R(4));
    gm_set_u32(sp + 364, R(0));
    BL(0x80B31A80u, hle_fn_4_157F0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 780;
    BL(0x80B31A90u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 780;
    NV_R(24, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 364);
    R(5) = R(27) + 768;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 780, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B31AF0u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2892;
    R(4) = R(28) + 2904;
    R(3) = R(28) + 2916;
    R(11) = gm_u32(R(28) + 2892);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3644);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2904);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2916);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 296, R(11));
    gm_set_u32(sp + 300, R(10));
    gm_set_u32(sp + 304, R(9));
    gm_set_u32(sp + 308, R(8));
    gm_set_u32(sp + 312, R(7));
    gm_set_u32(sp + 316, R(6));
    gm_set_u32(sp + 320, R(5));
    gm_set_u32(sp + 324, R(4));
    gm_set_u32(sp + 328, R(0));
    BL(0x80B31B4Cu, hle_fn_4_157E0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 844;
    BL(0x80B31B5Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 844;
    NV_R(24, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 328);
    R(5) = R(27) + 832;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 844, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B31BBCu, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2928;
    R(4) = R(28) + 2940;
    R(3) = R(28) + 2952;
    R(11) = gm_u32(R(28) + 2928);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3688);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2940);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2952);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 260, R(11));
    gm_set_u32(sp + 264, R(10));
    gm_set_u32(sp + 268, R(9));
    gm_set_u32(sp + 272, R(8));
    gm_set_u32(sp + 276, R(7));
    gm_set_u32(sp + 280, R(6));
    gm_set_u32(sp + 284, R(5));
    gm_set_u32(sp + 288, R(4));
    gm_set_u32(sp + 292, R(0));
    BL(0x80B31C18u, hle_fn_4_157D0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 908;
    BL(0x80B31C28u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 908;
    NV_R(24, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 292);
    R(5) = R(27) + 896;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 908, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B31C88u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2964;
    R(4) = R(28) + 2976;
    R(3) = R(28) + 2988;
    R(11) = gm_u32(R(28) + 2964);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3728);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2976);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2988);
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
    BL(0x80B31CE4u, hle_fn_4_11D70);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 972;
    BL(0x80B31CF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 972;
    NV_R(24, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 256);
    R(5) = R(27) + 960;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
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
    gm_set_u32(R(27) + 972, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B31D54u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 3000;
    R(4) = R(28) + 3012;
    R(3) = R(28) + 3024;
    R(11) = gm_u32(R(28) + 3000);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3772);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 3012);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 3024);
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
    BL(0x80B31DB0u, hle_fn_4_157C0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1036;
    BL(0x80B31DC0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1036;
    NV_R(24, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 220);
    R(5) = R(27) + 1024;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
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
    gm_set_u32(R(27) + 1036, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B31E20u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 3036;
    R(4) = R(28) + 3048;
    R(3) = R(28) + 3060;
    R(11) = gm_u32(R(28) + 3036);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3812);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 3048);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 3060);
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
    BL(0x80B31E7Cu, hle_fn_4_157B0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1100;
    BL(0x80B31E8Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1100;
    NV_R(24, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 184);
    R(5) = R(27) + 1088;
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
    gm_set_u32(R(27) + 1100, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B31EECu, __register_global_object_80B1CAC0);
    R(5) = R(28) + 3072;
    R(4) = R(28) + 3084;
    R(3) = R(28) + 3096;
    R(11) = gm_u32(R(28) + 3072);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3852);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 3084);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 3096);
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
    BL(0x80B31F48u, hle_fn_4_157A0);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1164;
    BL(0x80B31F58u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1164;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 148);
    R(5) = R(27) + 1152;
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
    gm_set_u32(R(27) + 1164, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B31FB8u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 3108;
    R(4) = R(28) + 3120;
    R(3) = R(28) + 3132;
    R(11) = gm_u32(R(28) + 3108);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 3892);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 3120);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 3132);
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
    BL(0x80B32014u, hle_fn_4_15790);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 1228;
    BL(0x80B32024u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 1228;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 8576;
    R(11) = gm_u32(sp + 112);
    R(5) = R(27) + 1216;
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
    gm_set_u32(R(27) + 1228, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B32084u, __register_global_object_80B1CAC0);
    R(0) = gm_u8(R(27) + 1280);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(6, R(29) + 0);
        R(3) = R(28) + 216;
        LFS(0, R(29) + 104);
        R(0) = 1;
        LFS(5, R(29) + 84);
        LFS(4, R(29) + 88);
        LFS(3, R(29) + 92);
        LFS(2, R(29) + 96);
        LFS(1, R(29) + 100);
        STFS(sp + 68, 6);
        STFS(sp + 72, 5);
        STFS(sp + 76, 6);
        STFS(R(3) + 88, 6);
        STFS(R(3) + 92, 5);
        STFS(R(3) + 96, 6);
        STFS(sp + 56, 4);
        STFS(sp + 60, 3);
        STFS(sp + 64, 2);
        STFS(R(3) + 108, 4);
        STFS(R(3) + 112, 3);
        STFS(R(3) + 116, 2);
        STFS(sp + 16, 6);
        STFS(sp + 20, 1);
        STFS(R(3) + 120, 6);
        STFS(R(3) + 124, 1);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(R(3) + 128, 0);
        STFS(R(3) + 132, 0);
        gm_set_u8(R(27) + 1280, (uint8_t)R(0));
    }
    R(11) = sp + 832;
}

/* 0x80B321E0: not read further (by use): no calls */
static void ebcr_321e0(GM_CTX) {
    R(3) = EBCR_BSS_DB54;
}

/* 0x80B321F0: not read further (by use): no calls */
static void ebcr_321f0(GM_CTX) {
    R(3) = D_80358404;
}

/* 0x80B32200: not read further (by use): no calls */
static void ebcr_32200(GM_CTX) {
    R(3) = D_803583C4;
}

/* 0x80B32210: not read further (by use): no calls */
static void ebcr_32210(GM_CTX) {
    R(3) = D_803585C4;
}

/* 0x80B32220: not read further (by use): no calls */
static void ebcr_32220(GM_CTX) {
    R(3) = EBCR_BSS_DE14;
}

/* 0x80B32230: not read further (by use): no calls */
static void ebcr_32230(GM_CTX) {
    R(3) = D_80358544;
}

/* 0x80B32240: not read further (by use): no calls */
static void ebcr_32240(GM_CTX) {
    R(3) = D_80358244;
}

/* 0x80B32250: not read further (by use): no calls */
static void ebcr_32250(GM_CTX) {
    R(3) = EBCR_BSS_DB94;
}

/* 0x80B32260: not read further (by use): no calls */
static void ebcr_32260(GM_CTX) {
    R(3) = D_803581C4;
}

/* 0x80B32270: not read further (by use): no calls */
static void ebcr_32270(GM_CTX) {
    R(3) = D_80358744;
}

/* 0x80B32280: not read further (by use): no calls */
static void ebcr_32280(GM_CTX) {
    R(3) = D_80358704;
}

/* 0x80B32290: not read further (by use): no calls */
static void ebcr_32290(GM_CTX) {
    R(3) = D_803586C4;
}

/* 0x80B32580: the profile's build (EN_BOSS_CASTLE_WENDY): new daEnBossCastleWendy_c, its constructor inlined (the vtable 0x80B7ACC0) */
static void ebcw_build(GM_CTX) {
    I2_FN(0x80B32580u);
    R(3) = 4048;
    BL(0x80B3259Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B325ACu, hle_fn_800A88A0);
        R(4) = EBCW_DATA_7594;
        gm_set_u32(R(31) + 96, R(4));
        R(3) = EBCW_DATA_B2E8;
        NV_R(30, R(31) + 3708);
        gm_set_u32(R(31) + 3700, R(3));
        R(3) = R(30);
        gm_set_u32(R(31) + 3704, R(31));
        BL(0x80B325D4u, hle___ct__Q23EGG6EffectFv);
        R(4) = EBCW_DATA_7298;
        gm_set_u32(R(30) + 0, R(4));
        R(3) = EBCW_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80B32610: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80B7B2E8) (by use) */
static void ebcw_stateIfB2E8_dtor(GM_CTX) {
    I2_FN(0x80B32610u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80B32638u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80B32650: not read further (by use): calls __dt__Q23EGG6EffectFv, fn_800A8B10, _Z17FreeFromGameHeap1Pv */
static void ebcw_32650(GM_CTX) {
    I2_FN(0x80B32650u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0xE7Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80B32688u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80B32694u, hle_fn_800A8B10);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80B326A4u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80B326C0: not read further (by use): calls fn_4_4A850, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 172, + 176, + 3988, + 3992, + 3996 */
static void ebcw_326c0(GM_CTX) {
    I2_FN(0x80B326C0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B70000u;
    R(4) = EBCW_DATA_AC08;
    LFS(3, F_0_4198);
    NV_R(30, R(3));
    LFS(5, R(3) + AC_POS_Y);
    LFS(4, R(3) + AC_POS_X);
    STFS(R(3) + 3988, 4);
    STFS(R(3) + 3992, 5);
    STFS(R(3) + 3996, 3);
    LFS(2, R(4) + 116);
    LFS(1, R(4) + 112);
    LFS(0, R(4) + 108);
    FS(2, F(3) + F(2));
    FS(1, F(5) + F(1));
    FS(0, F(4) + F(0));
    STFS(sp + 28, 2);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    STFS(R(3) + AC_POS_X, 0);
    STFS(R(3) + AC_POS_Y, 1);
    STFS(R(3) + AC_POS_Z, 2);
    BL(0x80B32730u, hle_fn_4_4A850);
    LFS(0, R(30) + 3996);
    R(10) = 0x809A0000u;
    LFS(1, R(30) + 3992);
    R(9) = R(10) - 8440;
    LFS(2, R(30) + 3988);
    R(8) = 0x809A0000u;
    NV_R(31, 0);
    STFS(sp + 8, 2);
    R(3) = 273;
    R(4) = 0;
    STFS(sp + 12, 1);
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 16, 0);
    STFS(D_8099DF08, 2);
    STFS(R(9) + 4, 1);
    STFS(R(9) + 8, 0);
    gm_set_u32(D_8099DF14, R(31));
    BL(0x80B32780u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    gm_set_u32(R(30) + 4000, R(3));
    R(3) = 1;
    gm_set_u8(R(30) + 4020, (uint8_t)R(31));
}

/* 0x80B327B0: not read further (by use): calls checkGround__5dBc_cFPC7mVec3_cPfUcUcSc, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c, setWaterInWave__5dBg_cFffUc, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer; fields + 172, + 911, + 4020 */
static void ebcw_327b0(GM_CTX) {
    I2_FN(0x80B327B0u);
    gptr sp = gm_frame_sp;
    R(6) = 1;
    R(7) = -1;
    R(4) = sp + 8;
    FU(31) = FU(1);
    NV_R(31, EBCW_RO_4198);
    NV_R(30, 0);
    LFS(0, R(31) + 4);
    NV_R(29, R(3));
    STFS(R(3) + 4016, 1);
    LFS(2, R(3) + AC_POS_X);
    R(3) = sp + 36;
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    STFS(sp + 8, 1);
    R(5) = gm_u8(R(29) + 911);
    BL(0x80B32818u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, sp + 8);
        LFS(0, R(31) + 8);
        FS(1, F(31) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            NV_R(30, 1);
        }
    }
    R(0) = gm_u8(R(29) + 4020);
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
    BL(0x80B32890u, hle_createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c);
    R(0) = gm_u8(R(29) + 4020);
    R(3) = 0x80430000u;
    FU(2) = FU(31);
    R(3) = gm_u32(R(3) - 25136);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(1, R(29) + AC_POS_X);
    R(4) = 7;
    if (!CR_BIT(ctx, 2)) {
        R(4) = 6;
    }
    BL(0x80B328B8u, hle_setWaterInWave__5dBg_cFffUc);
    R(3) = 0x80430000u;
    NV_R(30, gm_u8(R(29) + 4020));
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 16;
    R(4) = sp + 36;
    BL(0x80B328D0u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 16;
    R(6) = (int16_t)R(30);
    R(4) = 642;
    R(7) = 0;
    BL(0x80B328E8u, hle_YetAnotherSoundPlayer);
}

/* 0x80B32910: daEnBossCastleWendy_c::execute (vtable 0x80B7ACC0 + 0x20) */
static void ebcw_execute(GM_CTX) {
    I2_FN(0x80B32910u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80B70000u;
    LFS(0, F_0_4198);
    NV_R(31, EBCW_PROFILE);
    NV_R(29, R(3));
    STFS(sp + 8, 0);
    R(0) = gm_u32(R(3) + 1940);
    if (CMPS(R(0), 1) == 0) {
        R(3) = sp + 24;
        R(4) = R(29) + 1540;
        R(5) = R(31) + 20;
        R(6) = D_80377DC8;
        BL(0x80B32980u, hle_fn_800E78E0);
        LFS(31, sp + 28);
    } else {
        R(3) = sp + 12;
        R(4) = R(29) + 1752;
        R(5) = R(31) + 32;
        R(6) = D_80377DC8;
        BL(0x80B329A0u, hle_fn_800E78E0);
        LFS(1, sp + 16);
        R(3) = EBCW_DATA_AC08;
        LFS(0, R(3) + 144);
        FS(31, F(1) + F(0));
    }
    FU(2) = FU(31);
    LFS(1, R(29) + AC_POS_X);
    R(3) = gm_u8(R(29) + 911);
    R(4) = sp + 8;
    BL(0x80B329C8u, hle_checkWater__5dBc_cFffUcPf);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = EBCW_DATA_AC08;
        LFS(30, R(3) + 120);
    } else {
        R(3) = 0x80B70000u;
        LFS(30, F_1_41A4);
    }
    R(3) = gm_u32(R(29) + 1528);
    R(4) = EBCW_DATA_AC08;
    NV_R(28, 1);
    R(12) = gm_u32(R(3) + 0);
    LFS(29, R(4) + 72);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B32A10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(29) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B32A2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(28, 0);
        }
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_1_41A4);
    } else {
        FU(0) = FU(29);
    }
    FS(1, F(30) * F(0));
    R(3) = R(29) + 1604;
    STFS(R(29) + 2764, 1);
    BL(0x80B32A60u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(29) + 2764);
    R(3) = R(29) + 1816;
    BL(0x80B32A6Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B32A80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25088);
    LFS(0, R(3) + 60);
    LFS(1, R(3) + 68);
    FS(0, F(0) - F(1));
    cr_fcmp(ctx, 0, F(31), F(0));
    int skip_11 = 0;
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u8(R(29) + 4020);
        if (CMPS(R(0), 0) == 0) {
            if (CMPS(R(30), 1) == 0) {
                R(0) = 1;
                gm_set_u8(R(29) + 4020, (uint8_t)R(0));
                R(3) = R(29);
                LFS(1, sp + 8);
                BL(0x80B32AC4u, hle_fn_4_15D60);
                skip_11 = 1;
            }
        }
        if (!skip_11) {
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(30), 0) == 0) {
                    R(0) = 0;
                    gm_set_u8(R(29) + 4020, (uint8_t)R(0));
                    R(3) = 0x80430000u;
                    LFS(1, R(29) + AC_POS_X);
                    R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
                    R(4) = sp + 8;
                    R(3) = gm_u8(R(29) + 911);
                    LFS(0, R(5) + 60);
                    LFS(2, R(5) + 68);
                    FS(2, F(0) - F(2));
                    BL(0x80B32B04u, hle_checkWater__5dBc_cFffUcPf);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                    NV_R(30, R(3));
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, sp + 8);
                        R(3) = R(29);
                        BL(0x80B32B1Cu, hle_fn_4_15D60);
                    }
                }
            }
        }
    }
    R(0) = gm_u32(R(29) + 1940);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(29) + 4028);
        R(0) = 0x43300000u;
        R(3) = 0x80B70000u;
        R(6) = EBCW_DATA_AC08;
        R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(4) = R(6) + R(4);
        gm_set_u32(sp + 64, R(0));
        R(0) = gm_u32(R(4) + 160);
        { uint32_t ea_ = (R(3) + 16808); FU(1) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 68, R(0));
        R(0) = gm_u32(R(29) + 4032);
        { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(0, F(0) / F(29));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 72; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 76);
        if (CMPS(R(0), R(3)) >= 0) {
            R(0) = -1;
            gm_set_u32(R(29) + 4032, R(0));
            R(3) = R(5) + 1;
            R(4) = R(31) + 12;
            R(5) = R(31) + 16;
            BL(0x80B32B94u, hle_fn_4_16230);
            gm_set_u32(R(29) + 4028, R(3));
        }
        R(3) = gm_u32(R(29) + 4028);
        R(0) = gm_u8(R(29) + 4020);
        R(5) = EBCW_DATA_AC08;
        R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = R(5) + R(3);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(3) = gm_u32(R(3) + 172);
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(30), 1) == 0) {
                R(0) = gm_u32(R(29) + 4036);
                if (CMPS(R(0), R(3)) >= 0) {
                    LFS(0, R(5) + 156);
                    R(3) = sp + 36;
                    LFS(1, R(5) + 152);
                    R(4) = R(29) + 1540;
                    LFS(2, R(5) + 148);
                    R(5) = R(31) + 56;
                    STFS(sp + 48, 2);
                    R(6) = sp + 48;
                    STFS(sp + 52, 1);
                    STFS(sp + 56, 0);
                    BL(0x80B32BFCu, hle_fn_800E78E0);
                    R(3) = 0x80430000u;
                    LFS(1, sp + 36);
                    R(3) = gm_u32(R(3) - 25136);
                    R(4) = 2;
                    LFS(2, sp + 40);
                    R(5) = 1;
                    BL(0x80B32C18u, hle_fn_80078470);
                    R(0) = -1;
                    gm_set_u32(R(29) + 4036, R(0));
                }
            }
        }
    }
    R(5) = gm_u32(R(29) + 4032);
    R(3) = 1;
    R(4) = gm_u32(R(29) + 4036);
    R(6) = gm_u8(R(29) + 4020);
    R(5) = R(5) + 1;
    R(0) = R(4) + 1;
    st16(base, (R(29) + 1520), R(6));
    gm_set_u32(R(29) + 4032, R(5));
    gm_set_u32(R(29) + 4036, R(0));
}

/* 0x80B32C80: not read further (by use): no calls */
static void ebcw_32c80(GM_CTX) {
    R(5) = gm_u32(R(5) + 0);
    if (CMPS(R(5), 0) == 0) {
        R(3) = gm_u32(R(4) + 0);
        return;
    }
    R(4) = gm_u32(R(4) + 0);
    R(0) = R(4) - R(3);
    R(0) = divw((int32_t)R(0), (int32_t)R(5));
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(3) = R(3) + R(0);
    if (CR_BIT(ctx, 1)) {
        for (;;) {
            if (CMPS(R(3), R(4)) >= 0) break;
            GM_LOOP();
            R(3) = R(3) + R(5);
        }
        R(0) = R(4) + R(5);
        for (;;) {
            if (CMPS(R(3), R(0)) < 0) break;
            GM_LOOP();
            R(3) = R(3) - R(5);
        }
        return;
    }
    for (;;) {
        if (CMPS(R(3), R(4)) <= 0) break;
        GM_LOOP();
        R(3) = R(3) + R(5);
    }
    R(0) = R(4) + R(5);
    for (;;) {
        if (CMPS(R(3), R(0)) > 0) break;
        GM_LOOP();
        R(3) = R(3) - R(5);
    }
}

/* 0x80B32D10: daEnBossCastleWendy_c::draw (vtable 0x80B7ACC0 + 0x2C) */
static void ebcw_draw(GM_CTX) {
    I2_FN(0x80B32D10u);
    BL(0x80B32D20u, hle_fn_800A8E10);
    R(3) = 1;
}

/* 0x80B32D40: daEnBossCastleWendy_c::doDelete (vtable 0x80B7ACC0 + 0x14) */
static void ebcw_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B32D50: not read further (by use): no calls; fields + 1876 */
static void ebcw_32d50(GM_CTX) {
    R(6) = gm_u32(R(3) + 1876);
    if (CMPS(R(6), 0) == 0) return;
    R(4) = 0x80B80000u;
    LFS(0, F_1_2);
    R(5) = R(4) - 21496;
    STFS(R(6) + 20, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 4);
    STFS(R(4) + 24, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 8);
    STFS(R(4) + 28, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 12);
    STFS(R(4) + 32, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 16);
    STFS(R(4) + 36, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 20);
    STFS(R(4) + 40, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 24);
    STFS(R(4) + 44, 0);
    R(3) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 28);
    STFS(R(3) + 48, 0);
}

/* 0x80B32DD0: not read further (by use): calls fn_4_4AFF0, fn_2_B7570, createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 840 */
static void ebcw_32dd0(GM_CTX) {
    I2_FN(0x80B32DD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B32DE8u, hle_fn_4_4AFF0);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B32DF4u, hle_fn_2_B7570);
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = 272;
    R(5) = R(3) | 0x5u;
    if (CMPS(R(0), 0) == 0) {
        R(5) = R(3) | 0x7u;
    }
    LFS(0, R(31) + AC_POS_Z);
    R(4) = R(31);
    LFS(1, R(31) + AC_POS_Y);
    R(6) = sp + 8;
    LFS(2, R(31) + AC_POS_X);
    R(3) = 263;
    STFS(sp + 8, 2);
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80B32E3Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x80B32E70: not read further (by use): no calls */
static void ebcw_32e70(GM_CTX) {
    R(3) = EBCW_DATA_AC08;
    LFS(1, R(3) + 48);
}

/* 0x80B32E80: not read further (by use): no calls; fields + 1528 */
static void ebcw_32e80(GM_CTX) {
    I2_FN(0x80B32E80u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B32EB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B32ECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBCW_DATA_AC08;
        R(3) = (int16_t)ld16(base, (R(3) + 42));
    } else {
        R(3) = EBCW_DATA_AC08;
        R(3) = (int16_t)ld16(base, (R(3) + 44));
    }
}

/* 0x80B32F20: not read further (by use): no calls */
static void ebcw_32f20(GM_CTX) {
    R(3) = EBCW_DATA_AC08;
    R(3) = (int16_t)ld16(base, (R(3) + 40));
}

/* 0x80B32F30: not read further (by use): no calls */
static void ebcw_32f30(GM_CTX) {
    R(3) = EBCW_DATA_AC08;
    LFS(1, R(3) + 68);
}

/* 0x80B32F40: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcw_noop_32f40(GM_CTX) {
    return;
}

/* 0x80B32F50: not read further (by use): no calls; fields + 1528 */
static void ebcw_32f50(GM_CTX) {
    I2_FN(0x80B32F50u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B32F80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B32F9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBCW_DATA_AC08;
        LFS(1, R(3) + 32);
    } else {
        R(3) = EBCW_DATA_AC08;
        LFS(1, R(3) + 36);
    }
}

/* 0x80B32FF0: not read further (by use): no calls */
static void ebcw_32ff0(GM_CTX) {
    R(4) = EBCW_DATA_AC08;
    LFS(2, R(4) + 60);
    LFS(1, R(4) + 56);
    LFS(0, R(4) + 52);
    STFS(R(3) + 0, 0);
    STFS(R(3) + FB_PARAM, 1);
    STFS(R(3) + FB_PROF_NAME, 2);
}

/* 0x80B33020: not read further (by use): no calls */
static void ebcw_33020(GM_CTX) {
    R(3) = EBCW_DATA_AC08;
    R(3) = (int16_t)ld16(base, (R(3) + 64));
}

/* 0x80B33030: not read further (by use): no calls */
static void ebcw_33030(GM_CTX) {
    R(3) = EBCW_DATA_AC08;
    R(3) = (int16_t)ld16(base, (R(3) + 76));
}

/* 0x80B33040: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 2800, + 4020 (by use) */
static void ebcw_effect_3040(GM_CTX) {
    I2_FN(0x80B33040u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 4020);
    if (CMPS(R(0), 0) != 0) {
        R(5) = EBCW_DATA_ABB8;
    } else {
        R(4) = gm_u32(R(3) + 2800);
        R(5) = gm_u32(R(4) + 4);
    }
    if (CMPS(R(5), 0) != 0) {
        R(4) = 0x80B70000u;
        LFS(2, R(3) + 176);
        LFS(1, R(3) + 172);
        R(3) = R(5);
        LFS(0, F_5500_41B0);
        R(5) = sp + 8;
        STFS(sp + 8, 1);
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 12, 2);
        STFS(sp + 16, 0);
        BL(0x80B330A8u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    }
}

/* 0x80B330C0: not read further (by use): no calls; fields + 180, + 2776, + 2780, + 2800, + 4020 */
static void ebcw_330c0(GM_CTX) {
    I2_FN(0x80B330C0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 4020);
    if (CMPS(R(0), 0) != 0) {
        R(4) = EBCW_DATA_ABD0;
    } else {
        R(4) = gm_u32(R(3) + 2800);
        R(4) = gm_u32(R(4) + 28);
    }
    if (CMPS(R(4), 0) != 0) {
        R(5) = 0x80B70000u;
        LFS(1, R(3) + 180);
        LFS(0, F_64_41B4);
        R(6) = sp + 8;
        LFS(3, R(3) + 2780);
        R(5) = 0;
        LFS(2, R(3) + 2776);
        FS(0, F(1) - F(0));
        STFS(sp + 8, 2);
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 12, 3);
        STFS(sp + 16, 0);
        { uint32_t ea_ = R(3) + 2804; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B33138u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B33150: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 2800, + 4020 (by use) */
static void ebcw_effect_3150(GM_CTX) {
    I2_FN(0x80B33150u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 4020);
    if (CMPS(R(0), 0) != 0) {
        R(5) = EBCW_DATA_ABB8;
    } else {
        R(4) = gm_u32(R(3) + 2800);
        R(5) = gm_u32(R(4) + 4);
    }
    if (CMPS(R(5), 0) != 0) {
        R(4) = 0x80B70000u;
        LFS(2, R(3) + 176);
        LFS(1, R(3) + 172);
        R(3) = R(5);
        LFS(0, F_5500_41B0);
        R(5) = sp + 8;
        STFS(sp + 8, 1);
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 12, 2);
        STFS(sp + 16, 0);
        BL(0x80B331B8u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    }
}

/* 0x80B331D0: not read further (by use): calls fn_800AE420, removeFromList__13ActivePhysicsFv */
static void ebcw_331d0(GM_CTX) {
    I2_FN(0x80B331D0u);
    NV_R(31, R(3));
    BL(0x80B331E8u, hle_fn_800AE420);
    R(3) = R(31) + 328;
    BL(0x80B331F0u, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80B33210: not read further (by use): calls fn_800AE510, search__7fBase_cF6ActorsP7fBase_c, fn_2_ABB10, fn_2_11D320, fn_2_11D310; fields + 4000 */
static void ebcw_33210(GM_CTX) {
    I2_FN(0x80B33210u);
    NV_R(30, R(3));
    BL(0x80B33234u, hle_fn_800AE510);
    R(3) = 30;
    R(4) = 0;
    BL(0x80B33240u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B3324Cu, hle_fn_2_ABB10);
        FU(31) = FU(1);
    } else {
        R(3) = 0x80B70000u;
        LFS(31, F_0_4198);
    }
    NV_R(31, 0x80B70000u);
    LFS(0, F_0_4198);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = gm_u32(R(30) + 4000);
        BL(0x80B33274u, hle_fn_2_11D320);
        LFS(0, R(31) + 16792);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x809A0000u;
            R(0) = gm_u32(D_8099DF14);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 1;
                gm_set_u32(R(3) - 8428, R(0));
            }
        }
    }
    R(3) = gm_u32(R(30) + 4000);
    BL(0x80B332A0u, hle_fn_2_11D320);
    cr_fcmp(ctx, 0, F(31), F(1));
    if (!CR_BIT(ctx, 0)) {
        FU(1) = FU(31);
    }
    R(3) = gm_u32(R(30) + 4000);
    BL(0x80B332B8u, hle_fn_2_11D310);
}

/* 0x80B332E0: a tail call to fn_800AE500 (no StateID or vtable here refers to it) (by use) */
static void ebcw_thunk_332e0(GM_CTX) {
    hle_fn_800AE500(ctx, base); return;
}

/* 0x80B332F0: not read further (by use): no calls; fields + 288 */
static void ebcw_332f0(GM_CTX) {
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    R(0) = R(0) | 0x8u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
}

/* 0x80B33300: not read further (by use): no calls; fields + 96, + 1540, + 4000 */
static void ebcw_33300(GM_CTX) {
    I2_FN(0x80B33300u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B33328u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 4000);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3333Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_8099DF28;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B33354u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 4000);
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B33378u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_8099DF68;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B33390u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBCW_SID_DEMOAWAKE_WAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B333BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B333D0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcw_noop_333d0(GM_CTX) {
    return;
}

/* 0x80B333E0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcw_noop_333e0(GM_CTX) {
    return;
}

/* 0x80B333F0: not read further (by use): no calls */
static void ebcw_333f0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B33400: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcw_noop_33400(GM_CTX) {
    return;
}

/* 0x80B33410: not read further (by use): calls fn_4_4B900; fields + 232, + 236, + 240 */
static void ebcw_33410(GM_CTX) {
    I2_FN(0x80B33410u);
    NV_R(31, R(3));
    BL(0x80B33428u, hle_fn_4_4B900);
    R(3) = 0x80B70000u;
    LFS(2, R(31) + AC_SPEED_X);
    LFS(3, F_0_4198);
    R(3) = 1;
    LFS(1, R(31) + AC_SPEED_Y);
    R(0) = -1;
    LFS(0, R(31) + AC_SPEED_Z);
    STFS(R(31) + 4024, 3);
    gm_set_u32(R(31) + 4028, R(3));
    gm_set_u32(R(31) + 4032, R(0));
    STFS(R(31) + 4004, 2);
    STFS(R(31) + 4008, 1);
    STFS(R(31) + 4012, 0);
}

/* 0x80B33470: not read further (by use): calls getUpdateRate__Q23m3d6banm_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, setCurrentFrame__Q23m3d6fanm_cFf, doSpriteMovement, fn_800AA150 ..; fields + 96, + 276, + 1540, + 4004, + 4008, + 4012, + 4020, + 4024 */
static void ebcw_33470(GM_CTX) {
    I2_FN(0x80B33470u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1604;
    BL(0x80B33494u, hle_getUpdateRate__Q23m3d6banm_cFv);
    R(0) = gm_u8(R(31) + 4020);
    FU(31) = FU(1);
    R(3) = R(31) + 1536;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(4) = EBCW_DATA_ABEC;
    if (!CR_BIT(ctx, 2)) {
        R(4) = EBCW_DATA_ABE0;
    }
    BL(0x80B334BCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80B70000u;
    FU(2) = FU(31);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1540;
    LFS(1, F_0_4198);
    R(4) = R(31) + 1604;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B334E0u, hle_fn_800E7970);
    LFS(1, R(31) + 4024);
    R(3) = R(31) + 1604;
    BL(0x80B334ECu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B33500u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 4024);
    R(0) = gm_u8(R(31) + 4020);
    R(3) = EBCW_DATA_AC08;
    FS(0, F(0) + F(31));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(31) + 4024, 0);
    LFS(4, R(3) + 120);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80B70000u;
        LFS(4, F_1_41A4);
    }
    LFS(1, R(31) + AC_ACCEL_Y);
    R(3) = R(31);
    LFS(0, R(31) + 4012);
    FS(2, F(1) * F(4));
    LFS(1, R(31) + 4008);
    FS(3, F(0) * F(4));
    LFS(0, R(31) + 4004);
    FS(1, F(1) + F(2));
    STFS(sp + 20, 3);
    FS(2, F(0) * F(4));
    STFS(R(31) + 4008, 1);
    FS(0, F(1) * F(4));
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(R(31) + AC_SPEED_X, 2);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 3);
    BL(0x80B33578u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3358Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B33594u, hle_fn_800AA150);
    R(3) = R(31);
    R(4) = 1024;
    BL(0x80B335A0u, hle_fn_800AA620);
    R(3) = R(31) + 492;
    BL(0x80B335A8u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80358244;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B335CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B335F0: a tail call to fn_4_4BA60 (no StateID or vtable here refers to it) (by use) */
static void ebcw_thunk_335f0(GM_CTX) {
    hle_fn_4_4BA60(ctx, base); return;
}

/* 0x80B33600: not read further (by use): calls fn_4_4BB00; fields + 232, + 236, + 240 */
static void ebcw_33600(GM_CTX) {
    I2_FN(0x80B33600u);
    NV_R(31, R(3));
    BL(0x80B33618u, hle_fn_4_4BB00);
    R(3) = 0x80B70000u;
    LFS(2, R(31) + AC_SPEED_X);
    LFS(3, F_0_4198);
    R(3) = 1;
    LFS(1, R(31) + AC_SPEED_Y);
    R(0) = -1;
    LFS(0, R(31) + AC_SPEED_Z);
    STFS(R(31) + 4024, 3);
    gm_set_u32(R(31) + 4028, R(3));
    gm_set_u32(R(31) + 4032, R(0));
    STFS(R(31) + 4004, 2);
    STFS(R(31) + 4008, 1);
    STFS(R(31) + 4012, 0);
}

/* 0x80B33660: not read further (by use): calls getUpdateRate__Q23m3d6banm_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, setCurrentFrame__Q23m3d6fanm_cFf, doSpriteMovement, fn_800AA150 ..; fields + 96, + 276, + 1540, + 4004, + 4008, + 4012, + 4020, + 4024 */
static void ebcw_33660(GM_CTX) {
    I2_FN(0x80B33660u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1604;
    BL(0x80B33684u, hle_getUpdateRate__Q23m3d6banm_cFv);
    R(0) = gm_u8(R(31) + 4020);
    FU(31) = FU(1);
    R(3) = R(31) + 1536;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(4) = EBCW_DATA_AC00;
    if (!CR_BIT(ctx, 2)) {
        R(4) = EBCW_DATA_ABF4;
    }
    BL(0x80B336ACu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80B70000u;
    FU(2) = FU(31);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1540;
    LFS(1, F_0_4198);
    R(4) = R(31) + 1604;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B336D0u, hle_fn_800E7970);
    LFS(1, R(31) + 4024);
    R(3) = R(31) + 1604;
    BL(0x80B336DCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B336F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 4024);
    R(0) = gm_u8(R(31) + 4020);
    R(3) = EBCW_DATA_AC08;
    FS(0, F(0) + F(31));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(31) + 4024, 0);
    LFS(4, R(3) + 120);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80B70000u;
        LFS(4, F_1_41A4);
    }
    LFS(1, R(31) + AC_ACCEL_Y);
    R(3) = R(31);
    LFS(0, R(31) + 4012);
    FS(2, F(1) * F(4));
    LFS(1, R(31) + 4008);
    FS(3, F(0) * F(4));
    LFS(0, R(31) + 4004);
    FS(1, F(1) + F(2));
    STFS(sp + 20, 3);
    FS(2, F(0) * F(4));
    STFS(R(31) + 4008, 1);
    FS(0, F(1) * F(4));
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(R(31) + AC_SPEED_X, 2);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 3);
    BL(0x80B33768u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1324);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3377Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B33784u, hle_fn_800AA150);
    R(3) = R(31);
    R(4) = 1024;
    BL(0x80B33790u, hle_fn_800AA620);
    R(3) = R(31) + 492;
    BL(0x80B33798u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80358244;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B337BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B337E0: a tail call to fn_4_4BB90 (no StateID or vtable here refers to it) (by use) */
static void ebcw_thunk_337e0(GM_CTX) {
    hle_fn_4_4BB90(ctx, base); return;
}

/* 0x80B337F0: not read further (by use): calls fn_4_4C070; fields + 232, + 236, + 240 */
static void ebcw_337f0(GM_CTX) {
    I2_FN(0x80B337F0u);
    NV_R(31, R(3));
    BL(0x80B33808u, hle_fn_4_4C070);
    LFS(2, R(31) + AC_SPEED_X);
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, R(31) + AC_SPEED_Z);
    STFS(R(31) + 4004, 2);
    STFS(R(31) + 4008, 1);
    STFS(R(31) + 4012, 0);
}

/* 0x80B33840: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv, fn_800AA480, doSpriteMovement, getDispCenterY__8dGameComFv, checkFootEnm__5dBc_cFv; fields + 96, + 176, + 236, + 258, + 260, + 276, + 916, + 1540 */
static void ebcw_33840(GM_CTX) {
    I2_FN(0x80B33840u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBCW_RO_4198);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B3387Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1752);
    R(3) = R(30) + 1752;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B33890u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1604;
    BL(0x80B33898u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1940);
        if (CMPS(R(0), 2) != 0) {
            R(3) = R(30);
            BL(0x80B338B4u, hle_fn_800AA480);
            R(0) = 2;
            gm_set_u32(R(30) + 1940, R(0));
        }
    }
    R(0) = gm_u8(R(30) + 4020);
    R(3) = EBCW_DATA_AC08;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(31, R(3) + 120);
    if (CR_BIT(ctx, 2)) {
        LFS(31, R(31) + 12);
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B338F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358404;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B33908u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_12 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B33924u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358484;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B3393Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) skip_12 = 1;
    }
    int skip_13 = 0;
    if (!skip_12) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 0);
        if (!wm_fge(GM_PASS, 1, 0)) {
            R(0) = gm_u32(R(30) + 1940);
            if (CMPS(R(0), 2) != 0) {
                skip_13 = 1;
            }
        }
        if (!skip_13) {
            LFS(1, R(30) + AC_ACCEL_Y);
            R(3) = R(30);
            LFS(0, R(30) + 4012);
            FS(2, F(1) * F(31));
            LFS(1, R(30) + 4008);
            FS(3, F(0) * F(31));
            LFS(0, R(30) + 4004);
            FS(1, F(1) + F(2));
            STFS(sp + 28, 3);
            FS(2, F(0) * F(31));
            STFS(R(30) + 4008, 1);
            FS(0, F(1) * F(31));
            STFS(sp + 20, 2);
            STFS(sp + 24, 0);
            STFS(R(30) + AC_SPEED_X, 2);
            STFS(R(30) + AC_SPEED_Y, 0);
            STFS(R(30) + AC_SPEED_Z, 3);
            BL(0x80B339ACu, hle_doSpriteMovement);
            skip_13 = 1;
        }
    }
    if (!skip_13) {
        LFS(1, R(30) + AC_ACCEL_Y);
        R(3) = R(30);
        LFS(0, R(30) + 4012);
        FS(2, F(1) * F(31));
        LFS(1, R(30) + 4008);
        FS(3, F(0) * F(31));
        LFS(0, R(30) + 4004);
        FS(1, F(1) + F(2));
        STFS(sp + 16, 3);
        FS(2, F(0) * F(31));
        STFS(R(30) + 4008, 1);
        FS(0, F(1) * F(31));
        STFS(sp + 8, 2);
        STFS(sp + 12, 0);
        STFS(R(30) + AC_SPEED_X, 2);
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_SPEED_Z, 3);
        BL(0x80B339F8u, hle_doSpriteMovement);
    }
    R(0) = gm_u32(R(30) + 1940);
    if (CMPS(R(0), 2) == 0) {
        R(3) = (int16_t)ld16(base, (R(30) + 2752));
        R(0) = R(3) + 512;
        st16(base, (R(30) + 2752), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), 6144) > 0) {
            R(0) = 6144;
            st16(base, (R(30) + 2752), R(0));
        }
        R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        R(3) = R(30);
        R(0) = (int16_t)ld16(base, (R(30) + 2752));
        R(0) = R(4) + R(0);
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1392);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B33A48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1348);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B33A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B33A74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358404;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B33A8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1340);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B33AA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = 0;
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    BL(0x80B33AB4u, hle_getDispCenterY__8dGameComFv);
    LFS(0, R(30) + AC_POS_Y);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(3) = R(30) + 492;
        BL(0x80B33ACCu, hle_checkFootEnm__5dBc_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1380);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B33AE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1332);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B33AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(30) + 2720);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(30) + 2720, R(0));
            if (CR_BIT(ctx, 1)) {
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(31) + 32;
                LFS(0, R(3) + R(0));
                STFS(R(30) + 4008, 0);
            } else {
                LFS(0, R(31) + 0);
                STFS(R(30) + 4008, 0);
                R(3) = R(30);
                R(4) = EBCW_SID_SHELLATK;
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B33B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80B33B70: a tail call to fn_4_4C300 (no StateID or vtable here refers to it) (by use) */
static void ebcw_thunk_33b70(GM_CTX) {
    hle_fn_4_4C300(ctx, base); return;
}

/* 0x80B33B80: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 260, + 288, + 1280 */
static void ebcw_33b80(GM_CTX) {
    I2_FN(0x80B33B80u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    BL(0x80B33B9Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = 0x43300000u;
    R(5) = R(3) & 0xFFu;
    gm_set_u32(sp + 8, R(0));
    R(4) = D_8042C1A0;
    R(8) = 0x80B70000u;
    R(4) = gm_u8(R(4) + R(5));
    R(7) = 0x80B70000u;
    LFS(3, F_0_3_41C8);
    R(6) = 0x80B80000u;
    R(4) = (int8_t)R(4);
    R(0) = gm_u32(R(31) + AC_PROPERTIES);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    { uint32_t ea_ = (R(7) + 16808); FU(1) = ld64(base, ea_); }
    R(6) = R(6) - 21496;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    R(5) = 0x80B70000u;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(0) = R(0) & 0xFFFFFDFFu;
    FS(2, F(0) - F(1));
    LFS(0, F_0_4198);
    STFS(R(31) + AC_ACCEL_F, 3);
    R(4) = 0;
    LFS(1, R(6) + 80);
    FS(1, F(2) * F(1));
    STFS(R(31) + 4004, 0);
    STFS(R(31) + AC_SPEED_MAX_X, 1);
    STFS(R(31) + 4008, 0);
    st16(base, (R(31) + AC_ANGLE_Z), R(4));
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
    R(0) = gm_u32(R(6) + 84);
    st16(base, (R(31) + 1280), R(0));
}

/* 0x80B33C40: not read further (by use): calls doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, fn_800AAF80; fields + 96, + 244, + 258, + 276, + 284, + 840, + 1280, + 1348 */
static void ebcw_33c40(GM_CTX) {
    I2_FN(0x80B33C40u);
    gptr sp = gm_frame_sp;
    R(4) = EBCW_DATA_AC08;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 4020);
    LFS(4, R(4) + 120);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80B70000u;
        LFS(4, F_1_41A4);
    }
    LFS(1, R(3) + 4004);
    LFS(0, R(3) + 244);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 284);
        FS(0, F(0) * F(4));
        FS(0, F(1) + F(0));
        STFS(R(3) + 4004, 0);
    } else {
        LFS(0, R(3) + 284);
        FS(0, F(0) * F(4));
        FS(0, F(1) - F(0));
        STFS(R(3) + 4004, 0);
    }
    LFS(1, R(3) + 276);
    LFS(0, R(3) + 4012);
    FS(2, F(1) * F(4));
    LFS(1, R(3) + 4008);
    FS(3, F(0) * F(4));
    LFS(0, R(3) + 4004);
    FS(1, F(1) + F(2));
    STFS(sp + 16, 3);
    FS(2, F(0) * F(4));
    STFS(R(3) + 4008, 1);
    FS(0, F(1) * F(4));
    STFS(sp + 8, 2);
    STFS(sp + 12, 0);
    STFS(R(3) + 232, 2);
    STFS(R(3) + 236, 0);
    STFS(R(3) + 240, 3);
    R(3) = R(31);
    BL(0x80B33CF4u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B33CFCu, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_4198);
        STFS(R(31) + 4008, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B33D1Cu, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80B33D2Cu, hle_fn_800AAF80);
        R(3) = gm_u8(R(31) + 840);
        LFS(0, R(31) + 4004);
        R(0) = 0x43300000u;
        R(5) = cntlzw(R(3));
        R(3) = 0x80B70000u;
        R(6) = rotl32(R(5), 27) & 0xFFu;
        R(4) = D_8042C1A0;
        R(4) = gm_u8(R(4) + R(6));
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        gm_set_u32(sp + 24, R(0));
        R(7) = 0x80B80000u;
        R(0) = (int8_t)R(4);
        { uint32_t ea_ = (R(3) + 16808); FU(1) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        R(7) = R(7) - 21496;
        R(3) = R(31) + 1348;
        R(5) = (int16_t)ld16(base, (R(31) + 1520));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        R(4) = 1297;
        gm_set_u8(R(31) + 840, (uint8_t)R(6));
        R(6) = 0;
        FS(1, F(0) - F(1));
        STFS(R(31) + 4004, 2);
        LFS(0, R(7) + 80);
        FS(0, F(1) * F(0));
        STFS(R(31) + AC_SPEED_MAX_X, 0);
        R(12) = gm_u32(R(31) + 1348);
        R(12) = gm_u32(R(12) + 48);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B33DACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B33DD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B33DE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B33DF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(3) = EBCW_DATA_AC08;
        R(0) = gm_u8(R(3) + 104);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1312);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B33E2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(31) + 840);
            R(5) = D_8042C1A0;
            R(0) = gm_u8(R(5) + R(0));
            R(4) = EBCW_BSS_DEDC;
            R(0) = (int8_t)R(0);
            R(0) = ((int32_t)R(0) * (int32_t)R(3));
            R(3) = R(31);
            st16(base, (R(31) + AC_ANGLE_Y), R(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B33E64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBCW_BSS_E29C;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B33E84u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B33EA0: not read further (by use): no calls; fields + 288 */
static void ebcw_33ea0(GM_CTX) {
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
}

/* 0x80B33EB0: not read further (by use): calls fn_4_4D0D0; fields + 232, + 236, + 240 */
static void ebcw_33eb0(GM_CTX) {
    I2_FN(0x80B33EB0u);
    NV_R(31, R(3));
    BL(0x80B33EC8u, hle_fn_4_4D0D0);
    R(3) = 0x80B70000u;
    LFS(3, R(31) + AC_SPEED_X);
    LFS(0, F_4500_41CC);
    LFS(2, R(31) + AC_SPEED_Y);
    R(8) = EBCW_DATA_AC08;
    LFS(1, R(31) + AC_SPEED_Z);
    R(6) = 0x809A0000u;
    STFS(R(31) + 4004, 3);
    R(4) = 0x80430000u;
    R(7) = 3;
    R(5) = 1;
    STFS(R(31) + 4008, 2);
    R(3) = 2;
    R(0) = -1;
    STFS(R(31) + 4012, 1);
    STFS(R(31) + AC_POS_Z, 0);
    LFS(0, R(8) + 128);
    STFS(R(31) + AC_SPEED_MAX_Y, 0);
    gm_set_u32(D_8099DF14, R(7));
    R(4) = gm_u32(R(4) - 25280);
    R(4) = gm_u32(R(4) + 24);
    gm_set_u32(R(4) + 980, R(5));
    gm_set_u32(R(31) + 4028, R(3));
    gm_set_u32(R(31) + 4032, R(0));
    gm_set_u32(R(31) + 864, R(5));
}

/* 0x80B33F50: not read further (by use): calls checkZoneBoundaries__13dStageActor_cFUi, doSpriteMovement, Delete__7fBase_cFv, getDispCenterY__8dGameComFv, checkFootEnm__5dBc_cFv; fields + 96, + 176, + 236, + 248, + 276, + 864, + 1348, + 1540 */
static void ebcw_33f50(GM_CTX) {
    I2_FN(0x80B33F50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B33F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B33F98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 4020);
    R(3) = EBCW_DATA_AC08;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(31, R(3) + 120);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80B70000u;
        LFS(31, F_1_41A4);
    }
    R(3) = R(31);
    R(4) = 2;
    BL(0x80B33FC8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    NV_R(30, rotl32(R(0), 1) & 0x1u);
    CR0(ctx, R(30));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_ACCEL_Y);
        LFS(0, R(31) + 4008);
        FS(1, F(31) * F(1));
        LFS(3, R(31) + AC_SPEED_MAX_Y);
        FS(0, F(0) + F(1));
        STFS(R(31) + 4008, 0);
        cr_fcmp(ctx, 0, F(0), F(3));
        if (!CR_BIT(ctx, 0)) {
            FU(3) = FU(0);
        }
        F(1) = frsp(F(3));
        LFS(2, R(31) + 4012);
        LFS(0, R(31) + 4004);
        R(3) = R(31);
        FS(2, F(2) * F(31));
        STFS(R(31) + 4008, 3);
        FS(1, F(1) * F(31));
        STFS(sp + 16, 2);
        FS(0, F(0) * F(31));
        STFS(sp + 12, 1);
        STFS(sp + 8, 0);
        STFS(R(31) + AC_SPEED_X, 0);
        STFS(R(31) + AC_SPEED_Y, 1);
        STFS(R(31) + AC_SPEED_Z, 2);
        BL(0x80B3403Cu, hle_doSpriteMovement);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1356);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B34050u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = 0x809A0000u;
            R(0) = gm_u32(D_8099DF14);
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(3) = 0x80430000u;
            R(4) = 1;
            R(3) = gm_u32(R(3) - 25280);
            R(0) = 3;
            R(3) = gm_u32(R(3) + 24);
            gm_set_u32(R(3) + 1116, R(4));
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(31);
                BL(0x80B34154u, hle_Delete__7fBase_cFv);
            }
            return;
        }
        return;
    }
    BL(0x80B34074u, hle_getDispCenterY__8dGameComFv);
    LFS(0, R(31) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0_4198);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    R(3) = R(31) + 492;
    BL(0x80B3409Cu, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    LFS(0, R(31) + 4008);
    R(5) = EBCW_DATA_AC08;
    R(4) = 0x80B70000u;
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    LFS(2, R(5) + 132);
    R(0) = 0;
    R(3) = R(31);
    LFS(1, F_1_41A4);
    FS(0, F(0) * F(2));
    STFS(R(31) + 4008, 0);
    LFS(0, R(5) + 136);
    STFS(R(31) + AC_ACCEL_Y, 0);
    gm_set_u32(R(31) + 628, R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1360);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B340ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1368;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B34108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 2;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B34180: (empty; no StateID or vtable here refers to it) (by use) */
static void ebcw_noop_34180(GM_CTX) {
    return;
}

/* 0x80B34190: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebcw_34190(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1356;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B341B0: not read further (by use): calls ActivePhysics_AddToList; fields + 96 */
static void ebcw_341b0(GM_CTX) {
    I2_FN(0x80B341B0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80B341CCu, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80358284;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B341E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B34200: not read further (by use): no calls */
static void ebcw_34200(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_22);
}

/* 0x80B34210: not read further (by use): no calls */
static void ebcw_34210(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_1_41A4);
}

/* 0x80B34220: not read further (by use): no calls */
static void ebcw_34220(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_10_41D0);
}

/* 0x80B34230: not read further (by use): no calls */
static void ebcw_34230(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_16);
}

/* 0x80B34240: not read further (by use): no calls */
static void ebcw_34240(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_0_4198);
}

/* 0x80B34250: not read further (by use): no calls; fields + 96 */
static void ebcw_34250(GM_CTX) {
    I2_FN(0x80B34250u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1188);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B3426Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)R(3);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
}

/* 0x80B34290: not read further (by use): no calls */
static void ebcw_34290(GM_CTX) {
    R(3) = 0;
}

/* 0x80B342A0: not read further (by use): no calls */
static void ebcw_342a0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_64_41B4);
}

/* 0x80B342B0: not read further (by use): no calls */
static void ebcw_342b0(GM_CTX) {
    R(3) = 0x80B70000u;
    LFS(1, F_17_41E0);
}

/* 0x80B342C0: not read further (by use): no calls; fields + 1348, + 1520 */
static void ebcw_342c0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1348);
    R(4) = 1162;
    R(5) = (int16_t)ld16(base, (R(3) + 1520));
    R(6) = 0;
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B342E0: not read further (by use): no calls; fields + 1940, + 4020 */
static void ebcw_342e0(GM_CTX) {
    R(0) = gm_u8(R(3) + 4020);
    R(4) = 0;
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 1940);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
    }
    R(4) = 1;
    R(3) = R(4);
}

/* 0x80B34310: not read further (by use): no calls; fields + 1940, + 4020 */
static void ebcw_34310(GM_CTX) {
    R(0) = gm_u8(R(3) + 4020);
    R(4) = 0;
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 1940);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
    }
    R(4) = 1;
    R(3) = R(4);
}

/* 0x80B34340: daEnBossCastleWendy_c::dtor (vtable 0x80B7ACC0 + 0x48) */
static void ebcw_dtor(GM_CTX) {
    I2_FN(0x80B34340u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0xE7Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80B3437Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x80B34388u, hle_fn_800A8B10);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80B34398u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80B343C0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebcw_sinit(GM_CTX) {
    I2_FN(0x80B343C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 352;
    NV_R(28, EBCW_PROFILE);
    R(5) = R(28) + 2264;
    R(11) = gm_u32(R(28) + 2264);
    R(4) = R(28) + 2276;
    R(3) = R(28) + 2288;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, EBCW_BSS_B038);
    R(9) = gm_u32(R(5) + 8);
    NV_R(29, EBCW_RO_4198);
    R(8) = gm_u32(R(28) + 2276);
    NV_R(24, R(28) + 2552);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2288);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 284, R(11));
    gm_set_u32(sp + 288, R(10));
    gm_set_u32(sp + 292, R(9));
    gm_set_u32(sp + 296, R(8));
    gm_set_u32(sp + 300, R(7));
    gm_set_u32(sp + 304, R(6));
    gm_set_u32(sp + 308, R(5));
    gm_set_u32(sp + 312, R(4));
    gm_set_u32(sp + 316, R(0));
    BL(0x80B34448u, hle_fn_4_181B0);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(27) + 12;
    BL(0x80B34458u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 12;
    NV_R(24, gm_u32(sp + 308));
    R(12) = gm_u32(sp + 312);
    R(11) = gm_u32(sp + 316);
    NV_R(30, EBCW_DATA_B6BC);
    R(10) = gm_u32(sp + 296);
    NV_R(31, 0x80B30000u);
    R(9) = gm_u32(sp + 300);
    R(4) = R(31) + 19248;
    R(8) = gm_u32(sp + 304);
    R(5) = R(27) + 0;
    R(7) = gm_u32(sp + 284);
    R(6) = gm_u32(sp + 288);
    R(0) = gm_u32(sp + 292);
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
    BL(0x80B344C4u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2300;
    R(4) = R(28) + 2312;
    R(3) = R(28) + 2324;
    R(11) = gm_u32(R(28) + 2300);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2592);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2312);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2324);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 248, R(11));
    gm_set_u32(sp + 252, R(10));
    gm_set_u32(sp + 256, R(9));
    gm_set_u32(sp + 260, R(8));
    gm_set_u32(sp + 264, R(7));
    gm_set_u32(sp + 268, R(6));
    gm_set_u32(sp + 272, R(5));
    gm_set_u32(sp + 276, R(4));
    gm_set_u32(sp + 280, R(0));
    BL(0x80B34520u, hle_fn_4_181A0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 76;
    BL(0x80B34530u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 76;
    NV_R(24, gm_u32(sp + 272));
    R(12) = gm_u32(sp + 276);
    R(4) = R(31) + 19248;
    R(11) = gm_u32(sp + 280);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 260);
    R(9) = gm_u32(sp + 264);
    R(8) = gm_u32(sp + 268);
    R(7) = gm_u32(sp + 248);
    R(6) = gm_u32(sp + 252);
    R(0) = gm_u32(sp + 256);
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
    BL(0x80B34590u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2336;
    R(4) = R(28) + 2348;
    R(3) = R(28) + 2360;
    R(11) = gm_u32(R(28) + 2336);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2636);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2348);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2360);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 212, R(11));
    gm_set_u32(sp + 216, R(10));
    gm_set_u32(sp + 220, R(9));
    gm_set_u32(sp + 224, R(8));
    gm_set_u32(sp + 228, R(7));
    gm_set_u32(sp + 232, R(6));
    gm_set_u32(sp + 236, R(5));
    gm_set_u32(sp + 240, R(4));
    gm_set_u32(sp + 244, R(0));
    BL(0x80B345ECu, hle_fn_4_18190);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 140;
    BL(0x80B345FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 140;
    NV_R(24, gm_u32(sp + 236));
    R(12) = gm_u32(sp + 240);
    R(4) = R(31) + 19248;
    R(11) = gm_u32(sp + 244);
    R(5) = R(27) + 128;
    R(10) = gm_u32(sp + 224);
    R(9) = gm_u32(sp + 228);
    R(8) = gm_u32(sp + 232);
    R(7) = gm_u32(sp + 212);
    R(6) = gm_u32(sp + 216);
    R(0) = gm_u32(sp + 220);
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
    BL(0x80B3465Cu, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2372;
    R(4) = R(28) + 2384;
    R(3) = R(28) + 2396;
    R(11) = gm_u32(R(28) + 2372);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2684);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2384);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2396);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 176, R(11));
    gm_set_u32(sp + 180, R(10));
    gm_set_u32(sp + 184, R(9));
    gm_set_u32(sp + 188, R(8));
    gm_set_u32(sp + 192, R(7));
    gm_set_u32(sp + 196, R(6));
    gm_set_u32(sp + 200, R(5));
    gm_set_u32(sp + 204, R(4));
    gm_set_u32(sp + 208, R(0));
    BL(0x80B346B8u, hle_fn_4_18180);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 204;
    BL(0x80B346C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 204;
    NV_R(24, gm_u32(sp + 200));
    R(12) = gm_u32(sp + 204);
    R(4) = R(31) + 19248;
    R(11) = gm_u32(sp + 208);
    R(5) = R(27) + 192;
    R(10) = gm_u32(sp + 188);
    R(9) = gm_u32(sp + 192);
    R(8) = gm_u32(sp + 196);
    R(7) = gm_u32(sp + 176);
    R(6) = gm_u32(sp + 180);
    R(0) = gm_u32(sp + 184);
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
    BL(0x80B34728u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2408;
    R(4) = R(28) + 2420;
    R(3) = R(28) + 2432;
    R(11) = gm_u32(R(28) + 2408);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2728);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2420);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2432);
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
    BL(0x80B34784u, hle_fn_4_18170);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 268;
    BL(0x80B34794u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 268;
    NV_R(24, gm_u32(sp + 164));
    R(12) = gm_u32(sp + 168);
    R(4) = R(31) + 19248;
    R(11) = gm_u32(sp + 172);
    R(5) = R(27) + 256;
    R(10) = gm_u32(sp + 152);
    R(9) = gm_u32(sp + 156);
    R(8) = gm_u32(sp + 160);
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
    gm_set_u32(R(27) + 268, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B347F4u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2444;
    R(4) = R(28) + 2456;
    R(3) = R(28) + 2468;
    R(11) = gm_u32(R(28) + 2444);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2768);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2456);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2468);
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
    BL(0x80B34850u, hle_fn_4_18160);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 332;
    BL(0x80B34860u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 332;
    NV_R(24, gm_u32(sp + 128));
    R(12) = gm_u32(sp + 132);
    R(4) = R(31) + 19248;
    R(11) = gm_u32(sp + 136);
    R(5) = R(27) + 320;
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
    gm_set_u32(R(27) + 332, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B348C0u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2480;
    R(4) = R(28) + 2492;
    R(3) = R(28) + 2504;
    R(11) = gm_u32(R(28) + 2480);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2804);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2492);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2504);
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
    BL(0x80B3491Cu, hle_fn_4_18150);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(27) + 396;
    BL(0x80B3492Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 396;
    NV_R(25, gm_u32(sp + 92));
    R(12) = gm_u32(sp + 96);
    R(4) = R(31) + 19248;
    R(11) = gm_u32(sp + 100);
    R(5) = R(27) + 384;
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
    gm_set_u32(R(27) + 396, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B3498Cu, __register_global_object_80B1CAC0);
    R(5) = R(28) + 2516;
    R(4) = R(28) + 2528;
    R(3) = R(28) + 2540;
    R(11) = gm_u32(R(28) + 2516);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 2844);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2528);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2540);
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
    BL(0x80B349E8u, hle_fn_4_18140);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 460;
    BL(0x80B349F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 460;
    NV_R(26, gm_u32(sp + 56));
    R(12) = gm_u32(sp + 60);
    R(4) = R(31) + 19248;
    R(11) = gm_u32(sp + 64);
    R(5) = R(27) + 448;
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
    gm_set_u32(R(27) + 460, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B34A58u, __register_global_object_80B1CAC0);
    R(0) = gm_u8(R(27) + 512);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(29) + 0);
        R(3) = R(28) + 144;
        LFS(4, R(29) + 76);
        R(0) = 1;
        LFS(3, R(29) + 80);
        LFS(2, R(29) + 84);
        LFS(1, R(29) + 88);
        STFS(sp + 20, 4);
        STFS(sp + 24, 3);
        STFS(sp + 28, 2);
        STFS(R(3) + 108, 4);
        STFS(R(3) + 112, 3);
        STFS(R(3) + 116, 2);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(R(3) + 148, 1);
        STFS(R(3) + 152, 0);
        STFS(R(3) + 156, 0);
        gm_set_u8(R(27) + 512, (uint8_t)R(0));
    }
    R(11) = sp + 352;
}

/* 0x80B34B90: not read further (by use): no calls */
static void ebcw_34b90(GM_CTX) {
    R(3) = EBCW_BSS_DE9C;
}

/* 0x80B34BA0: not read further (by use): no calls */
static void ebcw_34ba0(GM_CTX) {
    R(3) = EBCW_BSS_DF9C;
}

/* 0x80B34BB0: not read further (by use): no calls */
static void ebcw_34bb0(GM_CTX) {
    R(3) = EBCW_BSS_DF5C;
}

/* 0x80B34BC0: not read further (by use): no calls */
static void ebcw_34bc0(GM_CTX) {
    R(3) = EBCW_BSS_E25C;
}

/* 0x80B34BD0: not read further (by use): no calls */
static void ebcw_34bd0(GM_CTX) {
    R(3) = EBCW_BSS_E21C;
}

/* 0x80B34BE0: not read further (by use): no calls */
static void ebcw_34be0(GM_CTX) {
    R(3) = EBCW_BSS_E01C;
}

/* 0x80B34BF0: not read further (by use): no calls */
static void ebcw_34bf0(GM_CTX) {
    R(3) = EBCW_BSS_DFDC;
}

/* 0x80B34C00: not read further (by use): no calls */
static void ebcw_34c00(GM_CTX) {
    R(3) = D_803586C4;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void z2_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=boss02) */
GM_HLE_INT (fn_4_9FE0, A(0), EBCL_SIZE) { ebcl_build(GM_PASS); }
GM_HLE_INT (fn_4_A120, A(0), EBCL_SIZE) { ebcl_26b70(GM_PASS); }
GM_HLE_VOID(fn_4_A160, A(0), EBCL_SIZE) { ebcl_26bb0(GM_PASS); }
GM_HLE_INT (fn_4_A1C0, A(0), EBCL_SIZE) { ebcl_26c10(GM_PASS); }
GM_HLE_VOID(fn_4_A240, A(0), EBCL_SIZE) { ebcl_26c90(GM_PASS); }
GM_HLE_INT (fn_4_A260, A(0), EBCL_SIZE) { ebcl_stateIf897C_dtor(GM_PASS); }
GM_HLE_INT (fn_4_A2C0, A(0), EBCL_SIZE) { ebcl_stateIf8988_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_A330, A(0), EBCL_SIZE) { ebcl_create(GM_PASS); }
GM_HLE_VOID(fn_4_A380, A(0), EBCL_SIZE) { ebcl_26dd0(GM_PASS); }
GM_HLE_VOID(fn_4_A480, A(0), EBCL_SIZE) { ebcl_createModel_6ed0(GM_PASS); }
GM_HLE_VOID(fn_4_A600, A(0), EBCL_SIZE) { ebcl_27050(GM_PASS); }
GM_HLE_VOID(fn_4_A7A0, A(0), EBCL_SIZE) { ebcl_271f0(GM_PASS); }
GM_HLE_VOID(fn_4_A820, A(0), EBCL_SIZE) { ebcl_27270(GM_PASS); }
GM_HLE_VOID(fn_4_AA20, A(0), EBCL_SIZE) { ebcl_playSound_7470(GM_PASS); }
GM_HLE_INT (fn_4_AB60, A(0), EBCL_SIZE) { ebcl_effect_75b0(GM_PASS); }
GM_HLE_VOID(fn_4_AC70, A(0), EBCL_SIZE) { z2_selftest(GM_PASS); ebcl_execute(GM_PASS); }
GM_HLE_VOID(fn_4_ACE0, A(0), EBCL_SIZE) { ebcl_postExecute(GM_PASS); }
GM_HLE_INT (fn_4_AEE0, A(0), EBCL_SIZE) { ebcl_draw(GM_PASS); }
GM_HLE_VOID(fn_4_AF10, A(0), EBCL_SIZE) { ebcl_deleteReady(GM_PASS); }
GM_HLE_INT (fn_4_AF20, A(0), EBCL_SIZE) { ebcl_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_AF30, A(0), EBCL_SIZE) { ebcl_27980(GM_PASS); }
GM_HLE_VOID(fn_4_AF90, A(0), EBCL_SIZE) { ebcl_279e0(GM_PASS); }
GM_HLE_VOID(fn_4_AFF0, A(0), EBCL_SIZE) { ebcl_27a40(GM_PASS); }
GM_HLE_VOID(fn_4_B090, A(0), EBCL_SIZE) { ebcl_27ae0(GM_PASS); }
GM_HLE_INT (fn_4_B0D0, A(0), EBCL_SIZE) { ebcl_27b20(GM_PASS); }
GM_HLE_VOID(fn_4_B1C0, A(0), EBCL_SIZE) { ebcl_27c10(GM_PASS); }
GM_HLE_INT (fn_4_B1D0, A(0), EBCL_SIZE) { ebcl_27c20(GM_PASS); }
GM_HLE_INT (fn_4_B270, A(0), EBCL_SIZE) { ebcl_27cc0(GM_PASS); }
GM_HLE_INT (fn_4_B310, A(0), EBCL_SIZE) { ebcl_27d60(GM_PASS); }
GM_HLE_INT (fn_4_B320, A(0), EBCL_SIZE) { ebcl_27d70(GM_PASS); }
GM_HLE_VOID(fn_4_B330, A(0), EBCL_SIZE) { ebcl_27d80(GM_PASS); }
GM_HLE_INT (fn_4_B350, A(0), EBCL_SIZE) { ebcl_27da0(GM_PASS); }
GM_HLE_VOID(fn_4_B3F0, A(0), EBCL_SIZE) { ebcl_27e40(GM_PASS); }
GM_HLE_VOID(fn_4_B420, A(0), EBCL_SIZE) { ebcl_27e70(GM_PASS); }
GM_HLE_VOID(fn_4_B430, A(0), EBCL_SIZE) { ebcl_27e80(GM_PASS); }
GM_HLE_VOID(fn_4_B520, A(0), EBCL_SIZE) { ebcl_setAnim_7f70(GM_PASS); }
GM_HLE_VOID(fn_4_B610, A(0), EBCL_SIZE) { ebcl_28060(GM_PASS); }
GM_HLE_VOID(fn_4_B630, A(0), EBCL_SIZE) { ebcl_noop_28080(GM_PASS); }
GM_HLE_VOID(fn_4_B640, A(0), EBCL_SIZE) { ebcl_28090(GM_PASS); }
GM_HLE_VOID(fn_4_B720, A(0), EBCL_SIZE) { ebcl_initializeState_AirStruggle(GM_PASS); }
GM_HLE_VOID(fn_4_B800, A(0), EBCL_SIZE) { ebcl_finalizeState_AirStruggle(GM_PASS); }
GM_HLE_VOID(fn_4_B810, A(0), EBCL_SIZE) { ebcl_executeState_AirStruggle(GM_PASS); }
GM_HLE_VOID(fn_4_B8F0, A(0), EBCL_SIZE) { ebcl_28340(GM_PASS); }
GM_HLE_VOID(fn_4_B960, A(0), EBCL_SIZE) { ebcl_noop_283b0(GM_PASS); }
GM_HLE_VOID(fn_4_B970, A(0), EBCL_SIZE) { ebcl_thunk_283c0(GM_PASS); }
GM_HLE_VOID(fn_4_B980, A(0), EBCL_SIZE) { ebcl_283d0(GM_PASS); }
GM_HLE_VOID(fn_4_B9D0, A(0), EBCL_SIZE) { ebcl_thunk_28420(GM_PASS); }
GM_HLE_VOID(fn_4_B9E0, A(0), EBCL_SIZE) { ebcl_28430(GM_PASS); }
GM_HLE_VOID(fn_4_BA20, A(0), EBCL_SIZE) { ebcl_28470(GM_PASS); }
GM_HLE_VOID(fn_4_BB10, A(0), EBCL_SIZE) { ebcl_thunk_28560(GM_PASS); }
GM_HLE_VOID(fn_4_BB20, A(0), EBCL_SIZE) { ebcl_28570(GM_PASS); }
GM_HLE_VOID(fn_4_BDB0, A(0), EBCL_SIZE) { ebcl_28800(GM_PASS); }
GM_HLE_VOID(fn_4_BE10, A(0), EBCL_SIZE) { ebcl_noop_28860(GM_PASS); }
GM_HLE_VOID(fn_4_BE20, A(0), EBCL_SIZE) { ebcl_28870(GM_PASS); }
GM_HLE_VOID(fn_4_BF70, A(0), EBCL_SIZE) { ebcl_thunk_289c0(GM_PASS); }
GM_HLE_VOID(fn_4_BF80, A(0), EBCL_SIZE) { ebcl_noop_289d0(GM_PASS); }
GM_HLE_VOID(fn_4_BF90, A(0), EBCL_SIZE) { ebcl_289e0(GM_PASS); }
GM_HLE_VOID(fn_4_C1C0, A(0), EBCL_SIZE) { ebcl_28c10(GM_PASS); }
GM_HLE_VOID(fn_4_C210, A(0), EBCL_SIZE) { ebcl_28c60(GM_PASS); }
GM_HLE_VOID(fn_4_C230, A(0), EBCL_SIZE) { ebcl_noop_28c80(GM_PASS); }
GM_HLE_VOID(fn_4_C240, A(0), EBCL_SIZE) { ebcl_28c90(GM_PASS); }
GM_HLE_VOID(fn_4_C3C0, A(0), EBCL_SIZE) { ebcl_28e10(GM_PASS); }
GM_HLE_VOID(fn_4_C400, A(0), EBCL_SIZE) { ebcl_noop_28e50(GM_PASS); }
GM_HLE_VOID(fn_4_C410, A(0), EBCL_SIZE) { ebcl_28e60(GM_PASS); }
GM_HLE_VOID(fn_4_C560, A(0), EBCL_SIZE) { ebcl_initializeState_GoUpToAirship(GM_PASS); }
GM_HLE_VOID(fn_4_C5F0, A(0), EBCL_SIZE) { ebcl_finalizeState_GoUpToAirship(GM_PASS); }
GM_HLE_VOID(fn_4_C600, A(0), EBCL_SIZE) { ebcl_executeState_GoUpToAirship(GM_PASS); }
GM_HLE_VOID(fn_4_C8D0, A(0), EBCL_SIZE) { ebcl_initializeState_ReachAtAirship(GM_PASS); }
GM_HLE_VOID(fn_4_C8E0, A(0), EBCL_SIZE) { ebcl_finalizeState_ReachAtAirship(GM_PASS); }
GM_HLE_VOID(fn_4_C8F0, A(0), EBCL_SIZE) { ebcl_executeState_ReachAtAirship(GM_PASS); }
GM_HLE_VOID(fn_4_C900, A(0), EBCL_SIZE) { ebcl_29350(GM_PASS); }
GM_HLE_VOID(fn_4_C940, A(0), EBCL_SIZE) { ebcl_29390(GM_PASS); }
GM_HLE_VOID(fn_4_C980, A(0), EBCL_SIZE) { ebcl_293d0(GM_PASS); }
GM_HLE_VOID(fn_4_CAD0, A(0), EBCL_SIZE) { ebcl_playSound_9520(GM_PASS); }
GM_HLE_VOID(fn_4_CBA0, A(0), EBCL_SIZE) { ebcl_thunk_295f0(GM_PASS); }
GM_HLE_VOID(fn_4_CBB0, A(0), EBCL_SIZE) { ebcl_29600(GM_PASS); }
GM_HLE_VOID(fn_4_CE40, A(0), EBCL_SIZE) { ebcl_initializeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_VOID(fn_4_CE50, A(0), EBCL_SIZE) { ebcl_finalizeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_VOID(fn_4_CE70, A(0), EBCL_SIZE) { ebcl_executeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_VOID(fn_4_D0F0, A(0), EBCL_SIZE) { ebcl_29b40(GM_PASS); }
GM_HLE_VOID(fn_4_D100, A(0), EBCL_SIZE) { ebcl_29b50(GM_PASS); }
GM_HLE_VOID(fn_4_D110, A(0), EBCL_SIZE) { ebcl_29b60(GM_PASS); }
GM_HLE_VOID(fn_4_D120, A(0), EBCL_SIZE) { ebcl_29b70(GM_PASS); }
GM_HLE_VOID(fn_4_D130, A(0), EBCL_SIZE) { ebcl_29b80(GM_PASS); }
GM_HLE_VOID(fn_4_D140, A(0), EBCL_SIZE) { ebcl_29b90(GM_PASS); }
GM_HLE_VOID(fn_4_D150, A(0), EBCL_SIZE) { ebcl_29ba0(GM_PASS); }
GM_HLE_VOID(fn_4_D170, A(0), EBCL_SIZE) { ebcl_29bc0(GM_PASS); }
GM_HLE_INT (fn_4_D180, A(0), EBCL_SIZE) { ebcl_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_D290, A(0), EBCL_SIZE) { ebcl_sinit(GM_PASS); }
GM_HLE_INT (fn_4_DEF0, A(0), EBCL_SIZE) { ebcl_2a940(GM_PASS); }
GM_HLE_INT (fn_4_DF00, A(0), EBCL_SIZE) { ebcl_2a950(GM_PASS); }
GM_HLE_INT (fn_4_DF10, A(0), EBCL_SIZE) { ebcl_2a960(GM_PASS); }
GM_HLE_INT (fn_4_DF20, A(0), EBCL_SIZE) { ebcl_2a970(GM_PASS); }
GM_HLE_INT (fn_4_DF30, A(0), EBCL_SIZE) { ebcl_2a980(GM_PASS); }
GM_HLE_INT (fn_4_DF40, A(0), EBCL_SIZE) { ebcl_2a990(GM_PASS); }
GM_HLE_INT (fn_4_DF50, A(0), EBCL_SIZE) { ebcl_2a9a0(GM_PASS); }
GM_HLE_INT (fn_4_DF60, A(0), EBCL_SIZE) { ebcl_2a9b0(GM_PASS); }
GM_HLE_INT (fn_4_DF70, A(0), EBCL_SIZE) { ebcl_2a9c0(GM_PASS); }
GM_HLE_VOID(fn_4_E260, A(0), EBCM_SIZE) { ebcm_build(GM_PASS); }
GM_HLE_VOID(fn_4_E290, A(0), EBCM_SIZE) { ebcm_ctor(GM_PASS); }
GM_HLE_INT (fn_4_E330, A(0), EBCM_SIZE) { ebcm_2ad80(GM_PASS); }
GM_HLE_INT (fn_4_E370, A(0), EBCM_SIZE) { ebcm_2adc0(GM_PASS); }
GM_HLE_INT (fn_4_E3D0, A(0), EBCM_SIZE) { ebcm_2ae20(GM_PASS); }
GM_HLE_VOID(fn_4_E560, A(0), EBCM_SIZE) { ebcm_2afb0(GM_PASS); }
GM_HLE_VOID(fn_4_E690, A(0), EBCM_SIZE) { ebcm_draw(GM_PASS); }
GM_HLE_VOID(fn_4_E6A0, A(0), EBCM_SIZE) { ebcm_2b0f0(GM_PASS); }
GM_HLE_VOID(fn_4_E6C0, A(0), EBCM_SIZE) { ebcm_2b110(GM_PASS); }
GM_HLE_INT (fn_4_E7A0, A(0), EBCM_SIZE) { ebcm_execute(GM_PASS); }
GM_HLE_VOID(fn_4_E800, A(0), EBCM_SIZE) { ebcm_deleteReady(GM_PASS); }
GM_HLE_INT (fn_4_E810, A(0), EBCM_SIZE) { ebcm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_E820, A(0), EBCM_SIZE) { ebcm_2b270(GM_PASS); }
GM_HLE_VOID(fn_4_E8B0, A(0), EBCM_SIZE) { ebcm_2b300(GM_PASS); }
GM_HLE_VOID(fn_4_E930, A(0), EBCM_SIZE) { ebcm_2b380(GM_PASS); }
GM_HLE_VOID(fn_4_E980, A(0), EBCM_SIZE) { ebcm_2b3d0(GM_PASS); }
GM_HLE_VOID(fn_4_E9C0, A(0), EBCM_SIZE) { ebcm_2b410(GM_PASS); }
GM_HLE_INT (fn_4_EA40, A(0), EBCM_SIZE) { ebcm_2b490(GM_PASS); }
GM_HLE_VOID(fn_4_EAA0, A(0), EBCM_SIZE) { ebcm_2b4f0(GM_PASS); }
GM_HLE_INT (fn_4_EAB0, A(0), EBCM_SIZE) { ebcm_2b500(GM_PASS); }
GM_HLE_VOID(fn_4_EB00, A(0), EBCM_SIZE) { ebcm_2b550(GM_PASS); }
GM_HLE_VOID(fn_4_EB70, A(0), EBCM_SIZE) { ebcm_2b5c0(GM_PASS); }
GM_HLE_VOID(fn_4_EB80, A(0), EBCM_SIZE) { ebcm_noop_2b5d0(GM_PASS); }
GM_HLE_VOID(fn_4_EB90, A(0), EBCM_SIZE) { ebcm_2b5e0(GM_PASS); }
GM_HLE_VOID(fn_4_EBB4, A(0), EBCM_SIZE) { ebcm_noop_2b604(GM_PASS); }
GM_HLE_VOID(fn_4_EBC0, A(0), EBCM_SIZE) { ebcm_setAnim_b610(GM_PASS); }
GM_HLE_VOID(fn_4_EC60, A(0), EBCM_SIZE) { ebcm_2b6b0(GM_PASS); }
GM_HLE_VOID(fn_4_ECA0, A(0), EBCM_SIZE) { ebcm_2b6f0(GM_PASS); }
GM_HLE_VOID(fn_4_ED50, A(0), EBCM_SIZE) { ebcm_setAnim_b7a0(GM_PASS); }
GM_HLE_VOID(fn_4_EED0, A(0), EBCM_SIZE) { ebcm_noop_2b920(GM_PASS); }
GM_HLE_VOID(fn_4_EEE0, A(0), EBCM_SIZE) { ebcm_2b930(GM_PASS); }
GM_HLE_VOID(fn_4_EF70, A(0), EBCM_SIZE) { ebcm_2b9c0(GM_PASS); }
GM_HLE_VOID(fn_4_EFD0, A(0), EBCM_SIZE) { ebcm_thunk_2ba20(GM_PASS); }
GM_HLE_VOID(fn_4_EFE0, A(0), EBCM_SIZE) { ebcm_2ba30(GM_PASS); }
GM_HLE_VOID(fn_4_F280, A(0), EBCM_SIZE) { ebcm_2bcd0(GM_PASS); }
GM_HLE_VOID(fn_4_F2A0, A(0), EBCM_SIZE) { ebcm_2bcf0(GM_PASS); }
GM_HLE_VOID(fn_4_F2C0, A(0), EBCM_SIZE) { ebcm_initializeState_ShellAtkWait(GM_PASS); }
GM_HLE_VOID(fn_4_F2D0, A(0), EBCM_SIZE) { ebcm_finalizeState_ShellAtkWait(GM_PASS); }
GM_HLE_VOID(fn_4_F2E0, A(0), EBCM_SIZE) { ebcm_executeState_ShellAtkWait(GM_PASS); }
GM_HLE_VOID(fn_4_F4D0, A(0), EBCM_SIZE) { ebcm_2bf20(GM_PASS); }
GM_HLE_VOID(fn_4_F560, A(0), EBCM_SIZE) { ebcm_2bfb0(GM_PASS); }
GM_HLE_VOID(fn_4_F570, A(0), EBCM_SIZE) { ebcm_2bfc0(GM_PASS); }
GM_HLE_VOID(fn_4_F740, A(0), EBCM_SIZE) { ebcm_setAnim_c190(GM_PASS); }
GM_HLE_VOID(fn_4_F860, A(0), EBCM_SIZE) { ebcm_2c2b0(GM_PASS); }
GM_HLE_VOID(fn_4_F880, A(0), EBCM_SIZE) { ebcm_noop_2c2d0(GM_PASS); }
GM_HLE_VOID(fn_4_F890, A(0), EBCM_SIZE) { ebcm_2c2e0(GM_PASS); }
GM_HLE_VOID(fn_4_FA00, A(0), EBCM_SIZE) { ebcm_setAnim_c450(GM_PASS); }
GM_HLE_VOID(fn_4_FC90, A(0), EBCM_SIZE) { ebcm_thunk_2c6e0(GM_PASS); }
GM_HLE_VOID(fn_4_FCA0, A(0), EBCM_SIZE) { ebcm_2c6f0(GM_PASS); }
GM_HLE_VOID(fn_4_FD70, A(0), EBCM_SIZE) { ebcm_2c7c0(GM_PASS); }
GM_HLE_VOID(fn_4_FDB0, A(0), EBCM_SIZE) { ebcm_2c800(GM_PASS); }
GM_HLE_VOID(fn_4_FDC0, A(0), EBCM_SIZE) { ebcm_2c810(GM_PASS); }
GM_HLE_VOID(fn_4_FE10, A(0), EBCM_SIZE) { ebcm_2c860(GM_PASS); }
GM_HLE_VOID(fn_4_FE70, A(0), EBCM_SIZE) { ebcm_thunk_2c8c0(GM_PASS); }
GM_HLE_VOID(fn_4_FE80, A(0), EBCM_SIZE) { ebcm_2c8d0(GM_PASS); }
GM_HLE_VOID(fn_4_10040, A(0), EBCM_SIZE) { ebcm_thunk_2ca90(GM_PASS); }
GM_HLE_VOID(fn_4_10050, A(0), EBCM_SIZE) { ebcm_noop_2caa0(GM_PASS); }
GM_HLE_VOID(fn_4_10060, A(0), EBCM_SIZE) { ebcm_2cab0(GM_PASS); }
GM_HLE_VOID(fn_4_100C0, A(0), EBCM_SIZE) { ebcm_setAnim_cb10(GM_PASS); }
GM_HLE_VOID(fn_4_101B0, A(0), EBCM_SIZE) { ebcm_2cc00(GM_PASS); }
GM_HLE_VOID(fn_4_101F0, A(0), EBCM_SIZE) { ebcm_2cc40(GM_PASS); }
GM_HLE_VOID(fn_4_10340, A(0), EBCM_SIZE) { ebcm_playSound_cd90(GM_PASS); }
GM_HLE_VOID(fn_4_103C0, A(0), EBCM_SIZE) { ebcm_thunk_2ce10(GM_PASS); }
GM_HLE_VOID(fn_4_103D0, A(0), EBCM_SIZE) { ebcm_2ce20(GM_PASS); }
GM_HLE_VOID(fn_4_10480, A(0), EBCM_SIZE) { ebcm_initializeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_VOID(fn_4_104E0, A(0), EBCM_SIZE) { ebcm_finalizeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_VOID(fn_4_10520, A(0), EBCM_SIZE) { ebcm_executeState_DemoAwakeEnd(GM_PASS); }
GM_HLE_VOID(fn_4_10890, A(0), EBCM_SIZE) { ebcm_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_4_108A0, A(0), EBCM_SIZE) { ebcm_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_4_108B0, A(0), EBCM_SIZE) { ebcm_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_4_10900, A(0), EBCM_SIZE) { ebcm_2d350(GM_PASS); }
GM_HLE_VOID(fn_4_10960, A(0), EBCM_SIZE) { ebcm_2d3b0(GM_PASS); }
GM_HLE_VOID(fn_4_10980, A(0), EBCM_SIZE) { ebcm_2d3d0(GM_PASS); }
GM_HLE_VOID(fn_4_10990, A(0), EBCM_SIZE) { ebcm_2d3e0(GM_PASS); }
GM_HLE_VOID(fn_4_109A0, A(0), EBCM_SIZE) { ebcm_2d3f0(GM_PASS); }
GM_HLE_VOID(fn_4_109B0, A(0), EBCM_SIZE) { ebcm_2d400(GM_PASS); }
GM_HLE_VOID(fn_4_109C0, A(0), EBCM_SIZE) { ebcm_2d410(GM_PASS); }
GM_HLE_VOID(fn_4_109D0, A(0), EBCM_SIZE) { ebcm_2d420(GM_PASS); }
GM_HLE_VOID(fn_4_109E0, A(0), EBCM_SIZE) { ebcm_2d430(GM_PASS); }
GM_HLE_INT (fn_4_109F0, A(0), EBCM_SIZE) { ebcm_2d440(GM_PASS); }
GM_HLE_INT (fn_4_10A30, A(0), EBCM_SIZE) { ebcm_2d480(GM_PASS); }
GM_HLE_INT (fn_4_10A40, A(0), EBCM_SIZE) { ebcm_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_10AE0, A(0), EBCM_SIZE) { ebcm_sinit(GM_PASS); }
GM_HLE_INT (fn_4_11800, A(0), EBCM_SIZE) { ebcm_2e250(GM_PASS); }
GM_HLE_INT (fn_4_11810, A(0), EBCM_SIZE) { ebcm_2e260(GM_PASS); }
GM_HLE_INT (fn_4_11820, A(0), EBCM_SIZE) { ebcm_2e270(GM_PASS); }
GM_HLE_INT (fn_4_11830, A(0), EBCM_SIZE) { ebcm_2e280(GM_PASS); }
GM_HLE_INT (fn_4_11840, A(0), EBCM_SIZE) { ebcm_2e290(GM_PASS); }
GM_HLE_INT (fn_4_11850, A(0), EBCM_SIZE) { ebcm_2e2a0(GM_PASS); }
GM_HLE_INT (fn_4_11860, A(0), EBCM_SIZE) { ebcm_2e2b0(GM_PASS); }
GM_HLE_INT (fn_4_11870, A(0), EBCM_SIZE) { ebcm_2e2c0(GM_PASS); }
GM_HLE_INT (fn_4_11880, A(0), EBCM_SIZE) { ebcm_2e2d0(GM_PASS); }
GM_HLE_INT (fn_4_11890, A(0), EBCM_SIZE) { ebcm_2e2e0(GM_PASS); }
GM_HLE_INT (fn_4_11B80, A(0), EBCR_SIZE) { ebcr_build(GM_PASS); }
GM_HLE_INT (fn_4_11C30, A(0), EBCR_SIZE) { ebcr_2e680(GM_PASS); }
GM_HLE_INT (fn_4_11C70, A(0), EBCR_SIZE) { ebcr_2e6c0(GM_PASS); }
GM_HLE_INT (fn_4_11D00, A(0), EBCR_SIZE) { ebcr_2e750(GM_PASS); }
GM_HLE_INT (fn_4_11D10, A(0), EBCR_SIZE) { ebcr_2e760(GM_PASS); }
GM_HLE_INT (fn_4_11D20, A(0), EBCR_SIZE) { ebcr_2e770(GM_PASS); }
GM_HLE_INT (fn_4_11D30, A(0), EBCR_SIZE) { ebcr_2e780(GM_PASS); }
GM_HLE_INT (fn_4_11D40, A(0), EBCR_SIZE) { ebcr_2e790(GM_PASS); }
GM_HLE_INT (fn_4_11D50, A(0), EBCR_SIZE) { ebcr_2e7a0(GM_PASS); }
GM_HLE_INT (fn_4_11D60, A(0), EBCR_SIZE) { ebcr_2e7b0(GM_PASS); }
GM_HLE_INT (fn_4_11D70, A(0), EBCR_SIZE) { ebcr_2e7c0(GM_PASS); }
GM_HLE_VOID(fn_4_11D80, A(0), EBCR_SIZE) { ebcr_2e7d0(GM_PASS); }
GM_HLE_INT (fn_4_11F80, A(0), EBCR_SIZE) { ebcr_execute(GM_PASS); }
GM_HLE_VOID(fn_4_11FE0, A(0), EBCR_SIZE) { ebcr_calcModel_ea30(GM_PASS); }
GM_HLE_INT (fn_4_12130, A(0), EBCR_SIZE) { ebcr_draw(GM_PASS); }
GM_HLE_VOID(fn_4_12160, A(0), EBCR_SIZE) { ebcr_postDraw(GM_PASS); }
GM_HLE_INT (fn_4_12170, A(0), EBCR_SIZE) { ebcr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_121A0, A(0), EBCR_SIZE) { ebcr_2ebf0(GM_PASS); }
GM_HLE_VOID(fn_4_12210, A(0), EBCR_SIZE) { ebcr_2ec60(GM_PASS); }
GM_HLE_VOID(fn_4_12270, A(0), EBCR_SIZE) { ebcr_2ecc0(GM_PASS); }
GM_HLE_VOID(fn_4_122E0, A(0), EBCR_SIZE) { ebcr_2ed30(GM_PASS); }
GM_HLE_VOID(fn_4_122F0, A(0), EBCR_SIZE) { ebcr_2ed40(GM_PASS); }
GM_HLE_VOID(fn_4_12330, A(0), EBCR_SIZE) { ebcr_2ed80(GM_PASS); }
GM_HLE_VOID(fn_4_12370, A(0), EBCR_SIZE) { ebcr_2edc0(GM_PASS); }
GM_HLE_VOID(fn_4_123B0, A(0), EBCR_SIZE) { ebcr_2ee00(GM_PASS); }
GM_HLE_VOID(fn_4_12450, A(0), EBCR_SIZE) { ebcr_thunk_2eea0(GM_PASS); }
GM_HLE_VOID(fn_4_12460, A(0), EBCR_SIZE) { ebcr_2eeb0(GM_PASS); }
GM_HLE_VOID(fn_4_124F0, A(0), EBCR_SIZE) { ebcr_2ef40(GM_PASS); }
GM_HLE_VOID(fn_4_12510, A(0), EBCR_SIZE) { ebcr_noop_2ef60(GM_PASS); }
GM_HLE_VOID(fn_4_12520, A(0), EBCR_SIZE) { ebcr_2ef70(GM_PASS); }
GM_HLE_VOID(fn_4_12530, A(0), EBCR_SIZE) { ebcr_thunk_2ef80(GM_PASS); }
GM_HLE_VOID(fn_4_12540, A(0), EBCR_SIZE) { ebcr_noop_2ef90(GM_PASS); }
GM_HLE_VOID(fn_4_12550, A(0), EBCR_SIZE) { ebcr_2efa0(GM_PASS); }
GM_HLE_VOID(fn_4_12590, A(0), EBCR_SIZE) { ebcr_2efe0(GM_PASS); }
GM_HLE_INT (fn_4_126A0, A(0), EBCR_SIZE) { ebcr_2f0f0(GM_PASS); }
GM_HLE_VOID(fn_4_12720, A(0), EBCR_SIZE) { ebcr_thunk_2f170(GM_PASS); }
GM_HLE_VOID(fn_4_12730, A(0), EBCR_SIZE) { ebcr_2f180(GM_PASS); }
GM_HLE_VOID(fn_4_12790, A(0), EBCR_SIZE) { ebcr_2f1e0(GM_PASS); }
GM_HLE_VOID(fn_4_12840, A(0), EBCR_SIZE) { ebcr_thunk_2f290(GM_PASS); }
GM_HLE_VOID(fn_4_12850, A(0), EBCR_SIZE) { ebcr_effect_f2a0(GM_PASS); }
GM_HLE_VOID(fn_4_12960, A(0), EBCR_SIZE) { ebcr_2f3b0(GM_PASS); }
GM_HLE_VOID(fn_4_12A50, A(0), EBCR_SIZE) { ebcr_noop_2f4a0(GM_PASS); }
GM_HLE_VOID(fn_4_12A60, A(0), EBCR_SIZE) { ebcr_2f4b0(GM_PASS); }
GM_HLE_VOID(fn_4_12AD0, A(0), EBCR_SIZE) { ebcr_2f520(GM_PASS); }
GM_HLE_VOID(fn_4_12AF4, A(0), EBCR_SIZE) { ebcr_noop_2f544(GM_PASS); }
GM_HLE_VOID(fn_4_12B00, A(0), EBCR_SIZE) { ebcr_noop_2f550(GM_PASS); }
GM_HLE_VOID(fn_4_12B10, A(0), EBCR_SIZE) { ebcr_effect_f560(GM_PASS); }
GM_HLE_VOID(fn_4_12DE0, A(0), EBCR_SIZE) { ebcr_2f830(GM_PASS); }
GM_HLE_VOID(fn_4_12E50, A(0), EBCR_SIZE) { ebcr_noop_2f8a0(GM_PASS); }
GM_HLE_VOID(fn_4_12E60, A(0), EBCR_SIZE) { ebcr_2f8b0(GM_PASS); }
GM_HLE_VOID(fn_4_12EF0, A(0), EBCR_SIZE) { ebcr_2f940(GM_PASS); }
GM_HLE_VOID(fn_4_12FB0, A(0), EBCR_SIZE) { ebcr_noop_2fa00(GM_PASS); }
GM_HLE_VOID(fn_4_12FC0, A(0), EBCR_SIZE) { ebcr_2fa10(GM_PASS); }
GM_HLE_VOID(fn_4_13030, A(0), EBCR_SIZE) { ebcr_2fa80(GM_PASS); }
GM_HLE_VOID(fn_4_130A0, A(0), EBCR_SIZE) { ebcr_noop_2faf0(GM_PASS); }
GM_HLE_VOID(fn_4_130B0, A(0), EBCR_SIZE) { ebcr_2fb00(GM_PASS); }
GM_HLE_VOID(fn_4_13160, A(0), EBCR_SIZE) { ebcr_2fbb0(GM_PASS); }
GM_HLE_VOID(fn_4_13240, A(0), EBCR_SIZE) { ebcr_noop_2fc90(GM_PASS); }
GM_HLE_VOID(fn_4_13250, A(0), EBCR_SIZE) { ebcr_2fca0(GM_PASS); }
GM_HLE_VOID(fn_4_132F0, A(0), EBCR_SIZE) { ebcr_2fd40(GM_PASS); }
GM_HLE_VOID(fn_4_13470, A(0), EBCR_SIZE) { ebcr_2fec0(GM_PASS); }
GM_HLE_VOID(fn_4_13530, A(0), EBCR_SIZE) { ebcr_noop_2ff80(GM_PASS); }
GM_HLE_VOID(fn_4_13540, A(0), EBCR_SIZE) { ebcr_effect_ff90(GM_PASS); }
GM_HLE_VOID(fn_4_13640, A(0), EBCR_SIZE) { ebcr_30090(GM_PASS); }
GM_HLE_VOID(fn_4_136E0, A(0), EBCR_SIZE) { ebcr_thunk_30130(GM_PASS); }
GM_HLE_VOID(fn_4_136F0, A(0), EBCR_SIZE) { ebcr_30140(GM_PASS); }
GM_HLE_VOID(fn_4_13740, A(0), EBCR_SIZE) { ebcr_thunk_30190(GM_PASS); }
GM_HLE_VOID(fn_4_13750, A(0), EBCR_SIZE) { ebcr_thunk_301a0(GM_PASS); }
GM_HLE_VOID(fn_4_13760, A(0), EBCR_SIZE) { ebcr_301b0(GM_PASS); }
GM_HLE_VOID(fn_4_137B0, A(0), EBCR_SIZE) { ebcr_thunk_30200(GM_PASS); }
GM_HLE_VOID(fn_4_137C0, A(0), EBCR_SIZE) { ebcr_thunk_30210(GM_PASS); }
GM_HLE_VOID(fn_4_137D0, A(0), EBCR_SIZE) { ebcr_thunk_30220(GM_PASS); }
GM_HLE_VOID(fn_4_137E0, A(0), EBCR_SIZE) { ebcr_30230(GM_PASS); }
GM_HLE_VOID(fn_4_13A60, A(0), EBCR_SIZE) { ebcr_304b0(GM_PASS); }
GM_HLE_VOID(fn_4_13A80, A(0), EBCR_SIZE) { ebcr_304d0(GM_PASS); }
GM_HLE_VOID(fn_4_13AA0, A(0), EBCR_SIZE) { ebcr_thunk_304f0(GM_PASS); }
GM_HLE_VOID(fn_4_13AB0, A(0), EBCR_SIZE) { ebcr_30500(GM_PASS); }
GM_HLE_VOID(fn_4_13B80, A(0), EBCR_SIZE) { ebcr_305d0(GM_PASS); }
GM_HLE_VOID(fn_4_13E20, A(0), EBCR_SIZE) { ebcr_30870(GM_PASS); }
GM_HLE_VOID(fn_4_13E30, A(0), EBCR_SIZE) { ebcr_30880(GM_PASS); }
GM_HLE_VOID(fn_4_13E50, A(0), EBCR_SIZE) { ebcr_308a0(GM_PASS); }
GM_HLE_VOID(fn_4_14050, A(0), EBCR_SIZE) { ebcr_noop_30aa0(GM_PASS); }
GM_HLE_VOID(fn_4_14060, A(0), EBCR_SIZE) { ebcr_30ab0(GM_PASS); }
GM_HLE_VOID(fn_4_140B0, A(0), EBCR_SIZE) { ebcr_30b00(GM_PASS); }
GM_HLE_VOID(fn_4_14220, A(0), EBCR_SIZE) { ebcr_thunk_30c70(GM_PASS); }
GM_HLE_VOID(fn_4_14230, A(0), EBCR_SIZE) { ebcr_30c80(GM_PASS); }
GM_HLE_VOID(fn_4_142A0, A(0), EBCR_SIZE) { ebcr_30cf0(GM_PASS); }
GM_HLE_VOID(fn_4_143C0, A(0), EBCR_SIZE) { ebcr_noop_30e10(GM_PASS); }
GM_HLE_VOID(fn_4_143D0, A(0), EBCR_SIZE) { ebcr_30e20(GM_PASS); }
GM_HLE_VOID(fn_4_143F0, A(0), EBCR_SIZE) { ebcr_30e40(GM_PASS); }
GM_HLE_VOID(fn_4_14400, A(0), EBCR_SIZE) { ebcr_30e50(GM_PASS); }
GM_HLE_VOID(fn_4_14410, A(0), EBCR_SIZE) { ebcr_30e60(GM_PASS); }
GM_HLE_VOID(fn_4_14420, A(0), EBCR_SIZE) { ebcr_30e70(GM_PASS); }
GM_HLE_VOID(fn_4_14430, A(0), EBCR_SIZE) { ebcr_30e80(GM_PASS); }
GM_HLE_INT (fn_4_14440, A(0), EBCR_SIZE) { ebcr_30e90(GM_PASS); }
GM_HLE_INT (fn_4_14480, A(0), EBCR_SIZE) { ebcr_30ed0(GM_PASS); }
GM_HLE_VOID(fn_4_14490, A(0), EBCR_SIZE) { ebcr_30ee0(GM_PASS); }
GM_HLE_VOID(fn_4_144A0, A(0), EBCR_SIZE) { ebcr_30ef0(GM_PASS); }
GM_HLE_INT (fn_4_144B0, A(0), EBCR_SIZE) { ebcr_30f00(GM_PASS); }
GM_HLE_VOID(fn_4_14510, A(0), EBCR_SIZE) { ebcr_30f60(GM_PASS); }
GM_HLE_INT (fn_4_14530, A(0), EBCR_SIZE) { ebcr_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_145C0, A(0), EBCR_SIZE) { ebcr_sinit(GM_PASS); }
GM_HLE_INT (fn_4_15790, A(0), EBCR_SIZE) { ebcr_321e0(GM_PASS); }
GM_HLE_INT (fn_4_157A0, A(0), EBCR_SIZE) { ebcr_321f0(GM_PASS); }
GM_HLE_INT (fn_4_157B0, A(0), EBCR_SIZE) { ebcr_32200(GM_PASS); }
GM_HLE_INT (fn_4_157C0, A(0), EBCR_SIZE) { ebcr_32210(GM_PASS); }
GM_HLE_INT (fn_4_157D0, A(0), EBCR_SIZE) { ebcr_32220(GM_PASS); }
GM_HLE_INT (fn_4_157E0, A(0), EBCR_SIZE) { ebcr_32230(GM_PASS); }
GM_HLE_INT (fn_4_157F0, A(0), EBCR_SIZE) { ebcr_32240(GM_PASS); }
GM_HLE_INT (fn_4_15800, A(0), EBCR_SIZE) { ebcr_32250(GM_PASS); }
GM_HLE_INT (fn_4_15810, A(0), EBCR_SIZE) { ebcr_32260(GM_PASS); }
GM_HLE_INT (fn_4_15820, A(0), EBCR_SIZE) { ebcr_32270(GM_PASS); }
GM_HLE_INT (fn_4_15830, A(0), EBCR_SIZE) { ebcr_32280(GM_PASS); }
GM_HLE_INT (fn_4_15840, A(0), EBCR_SIZE) { ebcr_32290(GM_PASS); }
GM_HLE_INT (fn_4_15B30, A(0), EBCW_SIZE) { ebcw_build(GM_PASS); }
GM_HLE_INT (fn_4_15BC0, A(0), EBCW_SIZE) { ebcw_stateIfB2E8_dtor(GM_PASS); }
GM_HLE_INT (fn_4_15C00, A(0), EBCW_SIZE) { ebcw_32650(GM_PASS); }
GM_HLE_VOID(fn_4_15C70, A(0), EBCW_SIZE) { ebcw_326c0(GM_PASS); }
GM_HLE_VOID(fn_4_15D60, A(0), EBCW_SIZE) { ebcw_327b0(GM_PASS); }
GM_HLE_VOID(fn_4_15EC0, A(0), EBCW_SIZE) { ebcw_execute(GM_PASS); }
GM_HLE_INT (fn_4_16230, A(0), EBCW_SIZE) { ebcw_32c80(GM_PASS); }
GM_HLE_INT (fn_4_162C0, A(0), EBCW_SIZE) { ebcw_draw(GM_PASS); }
GM_HLE_INT (fn_4_162F0, A(0), EBCW_SIZE) { ebcw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_16300, A(0), EBCW_SIZE) { ebcw_32d50(GM_PASS); }
GM_HLE_INT (fn_4_16380, A(0), EBCW_SIZE) { ebcw_32dd0(GM_PASS); }
GM_HLE_VOID(fn_4_16420, A(0), EBCW_SIZE) { ebcw_32e70(GM_PASS); }
GM_HLE_INT (fn_4_16430, A(0), EBCW_SIZE) { ebcw_32e80(GM_PASS); }
GM_HLE_INT (fn_4_164D0, A(0), EBCW_SIZE) { ebcw_32f20(GM_PASS); }
GM_HLE_VOID(fn_4_164E0, A(0), EBCW_SIZE) { ebcw_32f30(GM_PASS); }
GM_HLE_VOID(fn_4_164F0, A(0), EBCW_SIZE) { ebcw_noop_32f40(GM_PASS); }
GM_HLE_VOID(fn_4_16500, A(0), EBCW_SIZE) { ebcw_32f50(GM_PASS); }
GM_HLE_VOID(fn_4_165A0, A(0), EBCW_SIZE) { ebcw_32ff0(GM_PASS); }
GM_HLE_INT (fn_4_165D0, A(0), EBCW_SIZE) { ebcw_33020(GM_PASS); }
GM_HLE_INT (fn_4_165E0, A(0), EBCW_SIZE) { ebcw_33030(GM_PASS); }
GM_HLE_VOID(fn_4_165F0, A(0), EBCW_SIZE) { ebcw_effect_3040(GM_PASS); }
GM_HLE_VOID(fn_4_16670, A(0), EBCW_SIZE) { ebcw_330c0(GM_PASS); }
GM_HLE_VOID(fn_4_16700, A(0), EBCW_SIZE) { ebcw_effect_3150(GM_PASS); }
GM_HLE_VOID(fn_4_16780, A(0), EBCW_SIZE) { ebcw_331d0(GM_PASS); }
GM_HLE_VOID(fn_4_167C0, A(0), EBCW_SIZE) { ebcw_33210(GM_PASS); }
GM_HLE_VOID(fn_4_16890, A(0), EBCW_SIZE) { ebcw_thunk_332e0(GM_PASS); }
GM_HLE_VOID(fn_4_168A0, A(0), EBCW_SIZE) { ebcw_332f0(GM_PASS); }
GM_HLE_VOID(fn_4_168B0, A(0), EBCW_SIZE) { ebcw_33300(GM_PASS); }
GM_HLE_VOID(fn_4_16980, A(0), EBCW_SIZE) { ebcw_noop_333d0(GM_PASS); }
GM_HLE_VOID(fn_4_16990, A(0), EBCW_SIZE) { ebcw_noop_333e0(GM_PASS); }
GM_HLE_VOID(fn_4_169A0, A(0), EBCW_SIZE) { ebcw_333f0(GM_PASS); }
GM_HLE_VOID(fn_4_169B0, A(0), EBCW_SIZE) { ebcw_noop_33400(GM_PASS); }
GM_HLE_VOID(fn_4_169C0, A(0), EBCW_SIZE) { ebcw_33410(GM_PASS); }
GM_HLE_VOID(fn_4_16A20, A(0), EBCW_SIZE) { ebcw_33470(GM_PASS); }
GM_HLE_VOID(fn_4_16BA0, A(0), EBCW_SIZE) { ebcw_thunk_335f0(GM_PASS); }
GM_HLE_VOID(fn_4_16BB0, A(0), EBCW_SIZE) { ebcw_33600(GM_PASS); }
GM_HLE_VOID(fn_4_16C10, A(0), EBCW_SIZE) { ebcw_33660(GM_PASS); }
GM_HLE_VOID(fn_4_16D90, A(0), EBCW_SIZE) { ebcw_thunk_337e0(GM_PASS); }
GM_HLE_VOID(fn_4_16DA0, A(0), EBCW_SIZE) { ebcw_337f0(GM_PASS); }
GM_HLE_VOID(fn_4_16DF0, A(0), EBCW_SIZE) { ebcw_33840(GM_PASS); }
GM_HLE_VOID(fn_4_17120, A(0), EBCW_SIZE) { ebcw_thunk_33b70(GM_PASS); }
GM_HLE_VOID(fn_4_17130, A(0), EBCW_SIZE) { ebcw_33b80(GM_PASS); }
GM_HLE_VOID(fn_4_171F0, A(0), EBCW_SIZE) { ebcw_33c40(GM_PASS); }
GM_HLE_VOID(fn_4_17450, A(0), EBCW_SIZE) { ebcw_33ea0(GM_PASS); }
GM_HLE_VOID(fn_4_17460, A(0), EBCW_SIZE) { ebcw_33eb0(GM_PASS); }
GM_HLE_VOID(fn_4_17500, A(0), EBCW_SIZE) { ebcw_33f50(GM_PASS); }
GM_HLE_VOID(fn_4_17730, A(0), EBCW_SIZE) { ebcw_noop_34180(GM_PASS); }
GM_HLE_VOID(fn_4_17740, A(0), EBCW_SIZE) { ebcw_34190(GM_PASS); }
GM_HLE_VOID(fn_4_17760, A(0), EBCW_SIZE) { ebcw_341b0(GM_PASS); }
GM_HLE_VOID(fn_4_177B0, A(0), EBCW_SIZE) { ebcw_34200(GM_PASS); }
GM_HLE_VOID(fn_4_177C0, A(0), EBCW_SIZE) { ebcw_34210(GM_PASS); }
GM_HLE_VOID(fn_4_177D0, A(0), EBCW_SIZE) { ebcw_34220(GM_PASS); }
GM_HLE_VOID(fn_4_177E0, A(0), EBCW_SIZE) { ebcw_34230(GM_PASS); }
GM_HLE_VOID(fn_4_177F0, A(0), EBCW_SIZE) { ebcw_34240(GM_PASS); }
GM_HLE_INT (fn_4_17800, A(0), EBCW_SIZE) { ebcw_34250(GM_PASS); }
GM_HLE_INT (fn_4_17840, A(0), EBCW_SIZE) { ebcw_34290(GM_PASS); }
GM_HLE_VOID(fn_4_17850, A(0), EBCW_SIZE) { ebcw_342a0(GM_PASS); }
GM_HLE_VOID(fn_4_17860, A(0), EBCW_SIZE) { ebcw_342b0(GM_PASS); }
GM_HLE_VOID(fn_4_17870, A(0), EBCW_SIZE) { ebcw_342c0(GM_PASS); }
GM_HLE_INT (fn_4_17890, A(0), EBCW_SIZE) { ebcw_342e0(GM_PASS); }
GM_HLE_INT (fn_4_178C0, A(0), EBCW_SIZE) { ebcw_34310(GM_PASS); }
GM_HLE_INT (fn_4_178F0, A(0), EBCW_SIZE) { ebcw_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_17970, A(0), EBCW_SIZE) { ebcw_sinit(GM_PASS); }
GM_HLE_INT (fn_4_18140, A(0), EBCW_SIZE) { ebcw_34b90(GM_PASS); }
GM_HLE_INT (fn_4_18150, A(0), EBCW_SIZE) { ebcw_34ba0(GM_PASS); }
GM_HLE_INT (fn_4_18160, A(0), EBCW_SIZE) { ebcw_34bb0(GM_PASS); }
GM_HLE_INT (fn_4_18170, A(0), EBCW_SIZE) { ebcw_34bc0(GM_PASS); }
GM_HLE_INT (fn_4_18180, A(0), EBCW_SIZE) { ebcw_34bd0(GM_PASS); }
GM_HLE_INT (fn_4_18190, A(0), EBCW_SIZE) { ebcw_34be0(GM_PASS); }
GM_HLE_INT (fn_4_181A0, A(0), EBCW_SIZE) { ebcw_34bf0(GM_PASS); }
GM_HLE_INT (fn_4_181B0, A(0), EBCW_SIZE) { ebcw_34c00(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=boss02)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_boss-02.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define Z2_SCRATCH          0x80380000u
#define Z2_SCRATCH_LEN      0x2000
#define Z2_S_PTR            (Z2_SCRATCH + 0x1FF0)
#define Z2_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define Z2_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define Z2_LOWMEM_LEN       0x20000
static const gm_test_t z2_tests[] = {
    GM_TEST(fn_4_A240, 0, "i"), GM_TEST(fn_4_AF10, 0, ""), GM_TEST(fn_4_AF20, 0, ""), GM_TEST(fn_4_B1C0, 0, ""),
    GM_TEST(fn_4_B310, 0, ""), GM_TEST(fn_4_B320, 0, ""), GM_TEST(fn_4_B350, 0, "iP"), GM_TEST(fn_4_B3F0, 0, "P"),
    GM_TEST(fn_4_B630, 0, ""), GM_TEST(fn_4_B800, 0, ""), GM_TEST(fn_4_B960, 0, ""), GM_TEST(fn_4_BE10, 0, ""),
    GM_TEST(fn_4_BF80, 0, ""), GM_TEST(fn_4_C230, 0, ""), GM_TEST(fn_4_C400, 0, ""), GM_TEST(fn_4_C5F0, 0, ""),
    GM_TEST(fn_4_C8D0, 0, ""), GM_TEST(fn_4_C8E0, 0, ""), GM_TEST(fn_4_CE40, 0, ""), GM_TEST(fn_4_CE50, 0, "i"),
    GM_TEST(fn_4_D0F0, 0, ""), GM_TEST(fn_4_D100, 0, ""), GM_TEST(fn_4_D110, 0, ""), GM_TEST(fn_4_D120, 0, ""),
    GM_TEST(fn_4_D130, 0, ""), GM_TEST(fn_4_D140, 0, ""), GM_TEST(fn_4_D170, 0, ""), GM_TEST(fn_4_DEF0, 0, ""),
    GM_TEST(fn_4_DF00, 0, ""), GM_TEST(fn_4_DF10, 0, ""), GM_TEST(fn_4_DF20, 0, ""), GM_TEST(fn_4_DF30, 0, ""),
    GM_TEST(fn_4_DF40, 0, ""), GM_TEST(fn_4_DF50, 0, ""), GM_TEST(fn_4_DF60, 0, ""), GM_TEST(fn_4_DF70, 0, ""),
    GM_TEST(fn_4_E810, 0, ""), GM_TEST(fn_4_E8B0, 0, "iP"), GM_TEST(fn_4_EAA0, 0, ""), GM_TEST(fn_4_EB80, 0, ""),
    GM_TEST(fn_4_EBB4, 0, ""), GM_TEST(fn_4_EED0, 0, ""), GM_TEST(fn_4_F2C0, 0, ""), GM_TEST(fn_4_F2D0, 0, ""),
    GM_TEST(fn_4_F560, 0, ""), GM_TEST(fn_4_F880, 0, ""), GM_TEST(fn_4_FDB0, 0, ""), GM_TEST(fn_4_10050, 0, ""),
    GM_TEST(fn_4_104E0, 0, "i"), GM_TEST(fn_4_108A0, 0, ""), GM_TEST(fn_4_10980, 0, ""), GM_TEST(fn_4_10990, 0, ""),
    GM_TEST(fn_4_109A0, 0, ""), GM_TEST(fn_4_109B0, 0, ""), GM_TEST(fn_4_109C0, 0, ""), GM_TEST(fn_4_109D0, 0, ""),
    GM_TEST(fn_4_109E0, 0, ""), GM_TEST(fn_4_10A30, 0, ""), GM_TEST(fn_4_11800, 0, ""), GM_TEST(fn_4_11810, 0, ""),
    GM_TEST(fn_4_11820, 0, ""), GM_TEST(fn_4_11830, 0, ""), GM_TEST(fn_4_11840, 0, ""), GM_TEST(fn_4_11850, 0, ""),
    GM_TEST(fn_4_11860, 0, ""), GM_TEST(fn_4_11870, 0, ""), GM_TEST(fn_4_11880, 0, ""), GM_TEST(fn_4_11890, 0, ""),
    GM_TEST(fn_4_11D00, 0, ""), GM_TEST(fn_4_11D10, 0, ""), GM_TEST(fn_4_11D20, 0, ""), GM_TEST(fn_4_11D30, 0, ""),
    GM_TEST(fn_4_11D40, 0, ""), GM_TEST(fn_4_11D50, 0, ""), GM_TEST(fn_4_11D60, 0, ""), GM_TEST(fn_4_11D70, 0, ""),
    GM_TEST(fn_4_12270, 0, "ii"), GM_TEST(fn_4_122E0, 0, ""), GM_TEST(fn_4_12510, 0, ""), GM_TEST(fn_4_12520, 0, ""),
    GM_TEST(fn_4_12540, 0, ""), GM_TEST(fn_4_126A0, 0, "Pi"), GM_TEST(fn_4_12A50, 0, ""), GM_TEST(fn_4_12AF4, 0, ""),
    GM_TEST(fn_4_12B00, 0, ""), GM_TEST(fn_4_12E50, 0, ""), GM_TEST(fn_4_12FB0, 0, ""), GM_TEST(fn_4_130A0, 0, ""),
    GM_TEST(fn_4_13240, 0, ""), GM_TEST(fn_4_13470, 0, "PP"), GM_TEST(fn_4_13530, 0, ""), GM_TEST(fn_4_13E20, 0, ""),
    GM_TEST(fn_4_13E30, 0, "i"), GM_TEST(fn_4_14050, 0, ""), GM_TEST(fn_4_143C0, 0, ""), GM_TEST(fn_4_143F0, 0, ""),
    GM_TEST(fn_4_14400, 0, ""), GM_TEST(fn_4_14410, 0, ""), GM_TEST(fn_4_14420, 0, ""), GM_TEST(fn_4_14430, 0, ""),
    GM_TEST(fn_4_14480, 0, ""), GM_TEST(fn_4_14490, 0, ""), GM_TEST(fn_4_144A0, 0, ""), GM_TEST(fn_4_15790, 0, ""),
    GM_TEST(fn_4_157A0, 0, ""), GM_TEST(fn_4_157B0, 0, ""), GM_TEST(fn_4_157C0, 0, ""), GM_TEST(fn_4_157D0, 0, ""),
    GM_TEST(fn_4_157E0, 0, ""), GM_TEST(fn_4_157F0, 0, ""), GM_TEST(fn_4_15800, 0, ""), GM_TEST(fn_4_15810, 0, ""),
    GM_TEST(fn_4_15820, 0, ""), GM_TEST(fn_4_15830, 0, ""), GM_TEST(fn_4_15840, 0, ""), GM_TEST(fn_4_162F0, 0, ""),
    GM_TEST(fn_4_16300, 0, "iP"), GM_TEST(fn_4_16420, 0, ""), GM_TEST(fn_4_164D0, 0, ""), GM_TEST(fn_4_164E0, 0, ""),
    GM_TEST(fn_4_164F0, 0, ""), GM_TEST(fn_4_165A0, 0, "P"), GM_TEST(fn_4_165D0, 0, ""), GM_TEST(fn_4_165E0, 0, ""),
    GM_TEST(fn_4_168A0, 0, ""), GM_TEST(fn_4_16980, 0, ""), GM_TEST(fn_4_16990, 0, ""), GM_TEST(fn_4_169B0, 0, ""),
    GM_TEST(fn_4_17450, 0, ""), GM_TEST(fn_4_17730, 0, ""), GM_TEST(fn_4_177B0, 0, ""), GM_TEST(fn_4_177C0, 0, ""),
    GM_TEST(fn_4_177D0, 0, ""), GM_TEST(fn_4_177E0, 0, ""), GM_TEST(fn_4_177F0, 0, ""), GM_TEST(fn_4_17840, 0, ""),
    GM_TEST(fn_4_17850, 0, ""), GM_TEST(fn_4_17860, 0, ""), GM_TEST(fn_4_17890, 0, "i"), GM_TEST(fn_4_178C0, 0, "i"),
    GM_TEST(fn_4_18140, 0, ""), GM_TEST(fn_4_18150, 0, ""), GM_TEST(fn_4_18160, 0, ""), GM_TEST(fn_4_18170, 0, ""),
    GM_TEST(fn_4_18180, 0, ""), GM_TEST(fn_4_18190, 0, ""), GM_TEST(fn_4_181A0, 0, ""), GM_TEST(fn_4_181B0, 0, ""),
};
static void z2_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < Z2_SCRATCH_LEN; a += 4)
        gm_set_u32(Z2_SCRATCH + a, gm_rand() % 2 ? Z2_SCRATCH + (gm_rand() % Z2_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t z2_arg(char k) {
    if (k == 'P') return Z2_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void z2_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("boss02")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { Z2_SCRATCH, Z2_SCRATCH_LEN, Z2_LOWMEM, Z2_LOWMEM_LEN };
    const gm_selftest_t t = { "boss02", z2_tests, (int)(sizeof z2_tests / sizeof *z2_tests), 300, r, 2, z2_randomize, z2_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
