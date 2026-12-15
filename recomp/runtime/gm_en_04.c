/* gm_en_04.c - d_enemiesNP's enemy units (linked 0x809CFFB0-0x809E4E5F), the profiles built at
 * 0x809CFFB0-0x809E0A00: daEnBoyon_c (EN_BOYON), daEnBkblock_c (EN_BKBLOCK), daEnBubble_c
 * (EN_BUBBLE), daEnBubbleControl_c (EN_BUBBLE_CONTROL), daEnCannonBullet_c (EN_CANNON_BULLET),
 * daEnCastledoor_c (EN_CASTLEDOOR), daEnChikuwa_c (EN_CHIKUWA_BLOCK), daEnChochinAnkoh_c
 * (EN_CHOCHIN_ANKOH), daEnChorobon_c (EN_CHOROBON), daEnChoropu_c (EN_CHOROPU), daEnCliffChikuwa_c
 * (EN_CLIFF_CHIKUWA_BLOCK), daEnCloud_c (EN_CLOUD), daEnCloudlt_c (EN_CLOUDLT), daEnCoin_c
 * (EN_COIN): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_en-04.md). Functions that were in gm_en_enemies.c (the module's transliteration) or
 * recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daEnBoyon_c, daEnBkblock_c, daEnBubbleControl_c, daEnCastledoor_c, daEnCloud_c,
 * daEnCloudlt_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers;
 * dEn_c's from its d_enemy.hpp); the rest by use (a name whose comment starts "probably" is a
 * reading of its calls and fields, not of every branch; "not read further" lists what a function
 * calls and reads). Not here: the StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define EB_SIZE             1320        /* daEnBoyon_c */
#define EN_SIZE             1736        /* daEnBkblock_c */
#define ENB_SIZE            2944        /* daEnBubble_c */
#define EBC_SIZE            26960       /* daEnBubbleControl_c */
#define ECB_SIZE            1464        /* daEnCannonBullet_c */
#define EC_SIZE             1504        /* daEnCastledoor_c */
#define ENCB_SIZE           1728        /* daEnChikuwa_c */
#define ECA_SIZE            1760        /* daEnChochinAnkoh_c */
#define ENC_SIZE            1728        /* daEnChorobon_c */
#define EC2_SIZE            2176        /* daEnChoropu_c */
#define ECCB_SIZE           1584        /* daEnCliffChikuwa_c */
#define EC3_SIZE            39520       /* daEnCloud_c */
#define EC4_SIZE            7216        /* daEnCloudlt_c */
#define EC5_SIZE            2760        /* daEnCoin_c */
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
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
#define AC_VISIBLE          292         /* dBaseActor_c: bool mVisible (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define DAENBLOCKMAIN_C_OPHYSICSCALLBACK 0x80020BF0u /* daEnBlockMain_c::OPhysicsCallback1 */
#define DAENBLOCKMAIN_C_OPHYSICSCA_0E70 0x80020E70u /* daEnBlockMain_c::OPhysicsCallback2 */
#define DAENBLOCKMAIN_C_PHYSICSCALLBACK1 0x80021180u /* daEnBlockMain_c::PhysicsCallback1 */
#define DAENBLOCKMAIN_C_PHYSICSCALLBACK2 0x80021170u /* daEnBlockMain_c::PhysicsCallback2 */
#define DAENBLOCKMAIN_C_PHYSICSCALLBACK3 0x800211A0u /* daEnBlockMain_c::PhysicsCallback3 */
#define DAENBLOCKMAIN_C_STATEID_DOWNMOVE 0x80352B34u /* daEnBlockMain_c::StateID_DownMove_Diff */
#define DAENBLOCKMAIN_C_STATEID_UPMOVE_D 0x80352AF4u /* daEnBlockMain_c::StateID_UpMove_Diff */
#define DAENBLOCKMAIN_C___VT 0x80301EA8u /* daEnBlockMain_c::__vt */
#define DAPYMNG_C_MNUM      0x80429CA0u /* daPyMng_c::mNum */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DCIRCLELIGHTMASK_C___VT 0x80317860u /* dCircleLightMask_c::__vt */
#define DEN_C_STATEID_DIEBIGFALL 0x80357C34u /* dEn_c::StateID_DieBigFall */
#define DEN_C_STATEID_DIEFALL 0x80357BF4u /* dEn_c::StateID_DieFall */
#define DEN_C_STATEID_DIEFUMI 0x80357BB4u /* dEn_c::StateID_DieFumi */
#define DEN_C_STATEID_DIEGOAL 0x80357D34u /* dEn_c::StateID_DieGoal */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define DSCSTAGE_C_M_EXEFRAME 0x8042A200u /* dScStage_c::m_exeFrame */
#define D_802EE4E0          0x802EE4E0u /* (by use) */
#define D_80302D78          0x80302D78u /* (by use) */
#define D_80303658          0x80303658u /* (by use) */
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80353090          0x80353090u /* (by use) */
#define D_803537F0          0x803537F0u /* (by use) */
#define D_80353830          0x80353830u /* (by use) */
#define D_80353870          0x80353870u /* (by use) */
#define D_803538B0          0x803538B0u /* (by use) */
#define D_803538F0          0x803538F0u /* (by use) */
#define D_80353930          0x80353930u /* (by use) */
#define D_80353970          0x80353970u /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80358044          0x80358044u /* (by use) */
#define D_80358084          0x80358084u /* (by use) */
#define D_803580C4          0x803580C4u /* (by use) */
#define D_80358104          0x80358104u /* (by use) */
#define D_80358E50          0x80358E50u /* (by use) */
#define D_80429CFA          0x80429CFAu /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042BB18          0x8042BB18u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042C1A8          0x8042C1A8u /* (by use) */
#define D_809A2EE0          0x809A2EE0u /* (by use) */
#define D_809A2F20          0x809A2F20u /* (by use) */
#define D_809AE280          0x809AE280u /* (by use) */
#define D_809D2350          0x809D2350u /* (by use) */
#define D_809D44E0          0x809D44E0u /* (by use) */
#define D_809D87F0          0x809D87F0u /* (by use) */
#define EBC_DATA_F4BC       0x80ADF4BCu /* (daEnBubbleControl_c's data, by use) */
#define EBC_M3D_SCNLEAF_VT_F798 0x80ADF798u /* an m3d::scnLeaf_c-derived member's vtable (its destructor, getType, then m3d::scnLeaf_c's) */
#define EBC_PROFILE         0x80ADF468u /* the profile EN_BUBBLE_CONTROL (its build first) and the unit's data after it */
#define EBC_RO_E9F0         0x80ACE9F0u /* (daEnBubbleControl_c's rodata, by use) */
#define EBC_VTABLE          0x80ADF518u /* daEnBubbleControl_c's vtable */
#define EB_VTABLE           0x80ADEA50u /* daEnBoyon_c's vtable */
#define EC2_BSS_32E8        0x80B132E8u /* (daEnChoropu_c's bss, by use) */
#define EC2_DATA_0A58       0x80AE0A58u /* (daEnChoropu_c's data, by use) */
#define EC2_DATA_0A80       0x80AE0A80u /* (daEnChoropu_c's data, by use) */
#define EC2_DATA_0AC0       0x80AE0AC0u /* (daEnChoropu_c's data, by use) */
#define EC2_DATA_0ACC       0x80AE0ACCu /* (daEnChoropu_c's data, by use) */
#define EC2_DATA_0AD8       0x80AE0AD8u /* (daEnChoropu_c's data, by use) */
#define EC2_DATA_0AF0       0x80AE0AF0u /* (daEnChoropu_c's data, by use) */
#define EC2_DATA_0B00       0x80AE0B00u /* (daEnChoropu_c's data, by use) */
#define EC2_DATA_0B08       0x80AE0B08u /* (daEnChoropu_c's data, by use) */
#define EC2_DATA_1060       0x80AE1060u /* (daEnChoropu_c's data, by use) */
#define EC2_DATA_1094       0x80AE1094u /* (daEnChoropu_c's data, by use) */
#define EC2_DATA_5DC0       0x80AD5DC0u /* (daEnChoropu_c's data, by use) */
#define EC2_PROFILE         0x80AE0A48u /* the profile EN_CHOROPU (its build first) and the unit's data after it */
#define EC2_RO_EDE0         0x80ACEDE0u /* (daEnChoropu_c's rodata, by use) */
#define EC2_RO_EE28         0x80ACEE28u /* (daEnChoropu_c's rodata, by use) */
#define EC2_SID_APPEAR      0x80B13378u /* daEnChoropu_c StateID_Appear (sFStateID_c, its static init) */
#define EC2_SID_APPEARREADY 0x80B13338u /* daEnChoropu_c StateID_AppearReady (sFStateID_c, its static init) */
#define EC2_SID_CRASH       0x80B13438u /* daEnChoropu_c StateID_Crash (sFStateID_c, its static init) */
#define EC2_SID_CRASHAFTER  0x80B13478u /* daEnChoropu_c StateID_CrashAfter (sFStateID_c, its static init) */
#define EC2_SID_HIDE        0x80B132F8u /* daEnChoropu_c StateID_Hide (sFStateID_c, its static init) */
#define EC2_SID_LANDON      0x80B133B8u /* daEnChoropu_c StateID_LandOn (sFStateID_c, its static init) */
#define EC2_SID_RUN         0x80B133F8u /* daEnChoropu_c StateID_Run (sFStateID_c, its static init) */
#define EC2_SID_SLIPTURN    0x80B134B8u /* daEnChoropu_c StateID_SlipTurn (sFStateID_c, its static init) */
#define EC2_VTABLE          0x80AE0B1Cu /* daEnChoropu_c's vtable */
#define EC3_BSS_3628        0x80B13628u /* (daEnCloud_c's bss, by use) */
#define EC3_DATA_17D8       0x80AE17D8u /* (daEnCloud_c's data, by use) */
#define EC3_PROFILE         0x80AE1498u /* the profile EN_CLOUD (its build first) and the unit's data after it */
#define EC3_RO_EF88         0x80ACEF88u /* (daEnCloud_c's rodata, by use) */
#define EC3_VTABLE          0x80AE1558u /* daEnCloud_c's vtable */
#define EC4_BSS_3630        0x80B13630u /* (daEnCloudlt_c's bss, by use) */
#define EC4_DATA_1B08       0x80AE1B08u /* (daEnCloudlt_c's data, by use) */
#define EC4_PROFILE         0x80AE1838u /* the profile EN_CLOUDLT (its build first) and the unit's data after it */
#define EC4_RO_F108         0x80ACF108u /* (daEnCloudlt_c's rodata, by use) */
#define EC4_VTABLE          0x80AE1888u /* daEnCloudlt_c's vtable */
#define EC5_BSS_3638        0x80B13638u /* (daEnCoin_c's bss, by use) */
#define EC5_DATA_1B74       0x80AE1B74u /* (daEnCoin_c's data, by use) */
#define EC5_DATA_25D4       0x80AE25D4u /* (daEnCoin_c's data, by use) */
#define EC5_DATA_2608       0x80AE2608u /* (daEnCoin_c's data, by use) */
#define EC5_DATA_5DC0       0x80AD5DC0u /* (daEnCoin_c's data, by use) */
#define EC5_DATA_D508       0x80ADD508u /* (daEnCoin_c's data, by use) */
#define EC5_PROFILE         0x80AE1B68u /* the profile EN_COIN (its build first) and the unit's data after it */
#define EC5_RO_F1C8         0x80ACF1C8u /* (daEnCoin_c's rodata, by use) */
#define EC5_RO_F2F0         0x80ACF2F0u /* (daEnCoin_c's rodata, by use) */
#define EC5_RO_F2FC         0x80ACF2FCu /* (daEnCoin_c's rodata, by use) */
#define EC5_SID_FIVEBLOCKMOVE 0x80B13808u /* daEnCoin_c StateID_FiveBlockMove (sFStateID_c, its static init) */
#define EC5_SID_MOVE        0x80B13648u /* daEnCoin_c StateID_Move (sFStateID_c, its static init) */
#define EC5_SID_WAITDOWN    0x80B13688u /* daEnCoin_c StateID_WaitDown (sFStateID_c, its static init) */
#define EC5_VTABLE          0x80AE1BB4u /* daEnCoin_c's vtable */
#define ECA_BSS_3120        0x80B13120u /* (daEnChochinAnkoh_c's bss, by use) */
#define ECA_DATA_01F0       0x80AE01F0u /* (daEnChochinAnkoh_c's data, by use) */
#define ECA_DATA_01F8       0x80AE01F8u /* (daEnChochinAnkoh_c's data, by use) */
#define ECA_DATA_0220       0x80AE0220u /* (daEnChochinAnkoh_c's data, by use) */
#define ECA_DATA_060C       0x80AE060Cu /* (daEnChochinAnkoh_c's data, by use) */
#define ECA_DATA_0640       0x80AE0640u /* (daEnChochinAnkoh_c's data, by use) */
#define ECA_DATA_5DC0       0x80AD5DC0u /* (daEnChochinAnkoh_c's data, by use) */
#define ECA_PROFILE         0x80AE01E0u /* the profile EN_CHOCHIN_ANKOH (its build first) and the unit's data after it */
#define ECA_RO_EC28         0x80ACEC28u /* (daEnChochinAnkoh_c's rodata, by use) */
#define ECA_RO_EC70         0x80ACEC70u /* (daEnChochinAnkoh_c's rodata, by use) */
#define ECA_SID_LRSWIM      0x80B13178u /* daEnChochinAnkoh_c StateID_LrSwim (sFStateID_c, its static init) */
#define ECA_SID_LRTURNSWIM  0x80B131B8u /* daEnChochinAnkoh_c StateID_LrTurnSwim (sFStateID_c, its static init) */
#define ECA_VTABLE          0x80AE0238u /* daEnChochinAnkoh_c's vtable */
#define ECB_BSS_3020        0x80B13020u /* (daEnCannonBullet_c's bss, by use) */
#define ECB_DATA_F804       0x80ADF804u /* (daEnCannonBullet_c's data, by use) */
#define ECB_DATA_FAF0       0x80ADFAF0u /* (daEnCannonBullet_c's data, by use) */
#define ECB_PROFILE         0x80ADF7F8u /* the profile EN_CANNON_BULLET (its build first) and the unit's data after it */
#define ECB_RO_EAC8         0x80ACEAC8u /* (daEnCannonBullet_c's rodata, by use) */
#define ECB_SID_MOVE        0x80B13030u /* daEnCannonBullet_c StateID_Move (sFStateID_c, its static init) */
#define ECB_VTABLE          0x80ADF828u /* daEnCannonBullet_c's vtable */
#define ECCB_BSS_3568       0x80B13568u /* (daEnCliffChikuwa_c's bss, by use) */
#define ECCB_DATA_10D4      0x80AE10D4u /* (daEnCliffChikuwa_c's data, by use) */
#define ECCB_DATA_1464      0x80AE1464u /* (daEnCliffChikuwa_c's data, by use) */
#define ECCB_PROFILE        0x80AE10C8u /* the profile EN_CLIFF_CHIKUWA_BLOCK (its build first) and the unit's data after it */
#define ECCB_RO_EF20        0x80ACEF20u /* (daEnCliffChikuwa_c's rodata, by use) */
#define ECCB_RO_EF68        0x80ACEF68u /* (daEnCliffChikuwa_c's rodata, by use) */
#define ECCB_SID_DOWNMOVE   0x80B135B8u /* daEnCliffChikuwa_c StateID_DownMove (sFStateID_c, its static init) */
#define ECCB_SID_WAIT       0x80B13578u /* daEnCliffChikuwa_c StateID_Wait (sFStateID_c, its static init) */
#define ECCB_SID_ZOOMUP     0x80B135F8u /* daEnCliffChikuwa_c StateID_ZoomUp (sFStateID_c, its static init) */
#define ECCB_VTABLE         0x80AE1108u /* daEnCliffChikuwa_c's vtable */
#define EC_DATA_5DC0        0x80AD5DC0u /* (daEnCastledoor_c's data, by use) */
#define EC_DATA_FB34        0x80ADFB34u /* (daEnCastledoor_c's data, by use) */
#define EC_DATA_FB54        0x80ADFB54u /* (daEnCastledoor_c's data, by use) */
#define EC_RO_EBA0          0x80ACEBA0u /* (daEnCastledoor_c's rodata, by use) */
#define EC_VTABLE           0x80ADFB68u /* daEnCastledoor_c's vtable */
#define ENB_BSS_2F60        0x80B12F60u /* (daEnBubble_c's bss, by use) */
#define ENB_DATA_5DC0       0x80AD5DC0u /* (daEnBubble_c's data, by use) */
#define ENB_DATA_EFD4       0x80ADEFD4u /* (daEnBubble_c's data, by use) */
#define ENB_DATA_EFEC       0x80ADEFECu /* (daEnBubble_c's data, by use) */
#define ENB_DATA_F048       0x80ADF048u /* (daEnBubble_c's data, by use) */
#define ENB_DATA_F058       0x80ADF058u /* (daEnBubble_c's data, by use) */
#define ENB_DATA_F400       0x80ADF400u /* (daEnBubble_c's data, by use) */
#define ENB_DATA_F434       0x80ADF434u /* (daEnBubble_c's data, by use) */
#define ENB_MEMBER_VT_F2E8  0x80ADF2E8u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define ENB_PROFILE         0x80ADEFC8u /* the profile EN_BUBBLE (its build first) and the unit's data after it */
#define ENB_RO_E8F8         0x80ACE8F8u /* (daEnBubble_c's rodata, by use) */
#define ENB_RO_E9DC         0x80ACE9DCu /* (daEnBubble_c's rodata, by use) */
#define ENB_SID_UPMOVE      0x80B12F70u /* daEnBubble_c StateID_UpMove (sFStateID_c, its static init) */
#define ENB_VTABLE          0x80ADF068u /* daEnBubble_c's vtable */
#define ENCB_BSS_3060       0x80B13060u /* (daEnChikuwa_c's bss, by use) */
#define ENCB_DATA_01A8      0x80AE01A8u /* (daEnChikuwa_c's data, by use) */
#define ENCB_DATA_FE2C      0x80ADFE2Cu /* (daEnChikuwa_c's data, by use) */
#define ENCB_PROFILE        0x80ADFE20u /* the profile EN_CHIKUWA_BLOCK (its build first) and the unit's data after it */
#define ENCB_RO_EBD0        0x80ACEBD0u /* (daEnChikuwa_c's rodata, by use) */
#define ENCB_RO_EC18        0x80ACEC18u /* (daEnChikuwa_c's rodata, by use) */
#define ENCB_SID_DOWNMOVE   0x80B130B0u /* daEnChikuwa_c StateID_DownMove (sFStateID_c, its static init) */
#define ENCB_SID_WAIT       0x80B13070u /* daEnChikuwa_c StateID_Wait (sFStateID_c, its static init) */
#define ENCB_SID_ZOOMUP     0x80B130F0u /* daEnChikuwa_c StateID_ZoomUp (sFStateID_c, its static init) */
#define ENCB_VTABLE         0x80ADFE60u /* daEnChikuwa_c's vtable */
#define ENC_BSS_3228        0x80B13228u /* (daEnChorobon_c's bss, by use) */
#define ENC_DATA_0674       0x80AE0674u /* (daEnChorobon_c's data, by use) */
#define ENC_DATA_09DC       0x80AE09DCu /* (daEnChorobon_c's data, by use) */
#define ENC_DATA_0A10       0x80AE0A10u /* (daEnChorobon_c's data, by use) */
#define ENC_DATA_5DC0       0x80AD5DC0u /* (daEnChorobon_c's data, by use) */
#define ENC_PROFILE         0x80AE0648u /* the profile EN_CHOROBON (its build first) and the unit's data after it */
#define ENC_RO_ED20         0x80ACED20u /* (daEnChorobon_c's rodata, by use) */
#define ENC_RO_ED68         0x80ACED68u /* (daEnChorobon_c's rodata, by use) */
#define ENC_RO_ED88         0x80ACED88u /* (daEnChorobon_c's rodata, by use) */
#define ENC_SID_MOVE        0x80B13238u /* daEnChorobon_c StateID_Move (sFStateID_c, its static init) */
#define ENC_VTABLE          0x80AE0678u /* daEnChorobon_c's vtable */
#define EN_RO_E8C8          0x80ACE8C8u /* (daEnBkblock_c's rodata, by use) */
#define EN_VTABLE           0x80ADECDCu /* daEnBkblock_c's vtable */
#define FN_EBC_NOOP_D2910   0x809D2910u /* ebc_noop_d2910 (a function pointer) */
#define FN_EC5_E2040        0x809E2040u /* ec5_e2040 (a function pointer) */
#define FN_ENB_D0620        0x809D0620u /* enb_d0620 (a function pointer) */
#define FN_ENB_D0690        0x809D0690u /* enb_d0690 (a function pointer) */
#define FN_ENCB_D5150       0x809D5150u /* encb_d5150 (a function pointer) */
#define F_0                 0x80ACE938u /* 0f */
#define F_0_00390625        0x80ACF2ECu /* 0.00390625f */
#define F_0_015625          0x80ACED08u /* 0.015625f */
#define F_0_05              0x80ACEF80u /* 0.05f */
#define F_0_06              0x80ACE968u /* 0.06f */
#define F_0_1               0x80ACF250u /* 0.1f */
#define F_0_5               0x80ACEC38u /* 0.5f */
#define F_0_8               0x80ACEE94u /* 0.8f */
#define F_0_EBC4            0x80ACEBC4u /* 0f */
#define F_0_EC08            0x80ACEC08u /* 0f */
#define F_0_EC30            0x80ACEC30u /* 0f */
#define F_0_ED74            0x80ACED74u /* 0f */
#define F_0_EE40            0x80ACEE40u /* 0f */
#define F_0_EF4C            0x80ACEF4Cu /* 0f */
#define F_0_EFF4            0x80ACEFF4u /* 0f */
#define F_0_F140            0x80ACF140u /* 0f */
#define F_0_F21C            0x80ACF21Cu /* 0f */
#define F_1                 0x80ACE930u /* 1f */
#define F_128               0x80ACEBC8u /* 128f */
#define F_16                0x80ACF248u /* 16f */
#define F_160               0x80ACEE88u /* 160f */
#define F_1_1108            0x80AD1108u /* 1f */
#define F_1_EBCC            0x80ACEBCCu /* 1f */
#define F_1_EC00            0x80ACEC00u /* 1f */
#define F_1_ECB4            0x80ACECB4u /* 1f */
#define F_1_ED68            0x80ACED68u /* 1f */
#define F_1_ED70            0x80ACED70u /* 1f */
#define F_1_EE38            0x80ACEE38u /* 1f */
#define F_1_EF48            0x80ACEF48u /* 1f */
#define F_1_F22C            0x80ACF22Cu /* 1f */
#define F_1e07              0x80ACEED4u /* 1e+07f */
#define F_2                 0x80ACEB80u /* 2f */
#define F_24                0x80ACE948u /* 24f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_3                 0x80ACEDC8u /* 3f */
#define F_3_1120            0x80AD1120u /* 3f */
#define F_4                 0x80ACF24Cu /* 4f */
#define F_4_5               0x80ACEEDCu /* 4.5f */
#define F_50                0x80ACED7Cu /* 50f */
#define F_5500              0x80ACEE8Cu /* 5500f */
#define F_6                 0x80ACD4ACu /* 6f */
#define F_6500              0x80ACE96Cu /* 6500f */
#define F_8                 0x80ACEBF8u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_8_D4A8            0x80ACD4A8u /* 8f */
#define F_8_EF5C            0x80ACEF5Cu /* 8f */
#define F_8_F220            0x80ACF220u /* 8f */
#define F_M0_1875           0x80ACEC1Cu /* -0.1875f */
#define F_M0_1875_1110      0x80AD1110u /* -0.1875f */
#define F_M2                0x80ACEC0Cu /* -2f */
#define F_M2_EF74           0x80ACEF74u /* -2f */
#define F_M8                0x80ACD4A4u /* -8f */
#define F_M8_110C           0x80AD110Cu /* -8f */
#define F_M999999           0x80ACEA34u /* -999999f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define SCOREMNG_P          0x8042A050u /* dScoreMng_c::m_instance */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */

/* 0x809CFFB0: the profile's build (EN_BOYON): new daEnBoyon_c, its constructor inlined (the vtable 0x80ADEA50) */
static void eb_build(GM_CTX) {
    I2_FN(0x809CFFB0u);
    R(3) = 1320;
    BL(0x809CFFC8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809CFFD8u, hle___ct__5dEn_cFv);
        R(3) = EB_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x809D0000: daEnBoyon_c::create (vtable 0x80ADEA50 + 0x8) */
static void eb_create(GM_CTX) {
    I2_FN(0x809D0000u);
    BL(0x809D0010u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x809D0030: daEnBoyon_c::execute (vtable 0x80ADEA50 + 0x20) */
static void eb_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x809D0040: daEnBoyon_c::draw (vtable 0x80ADEA50 + 0x2C) */
static void eb_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809D0050: daEnBoyon_c::deleteReady (vtable 0x80ADEA50 + 0x38) */
static void eb_deleteReady(GM_CTX) {
    return;
}

/* 0x809D0060: daEnBoyon_c::doDelete (vtable 0x80ADEA50 + 0x14) */
static void eb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809D0070: daEnBoyon_c::dtor (vtable 0x80ADEA50 + 0x48) */
static void eb_dtor(GM_CTX) {
    I2_FN(0x809D0070u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809D009Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809D00ACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809D00D0: the profile's build (EN_BKBLOCK): new daEnBkblock_c, its constructor inlined (the vtable 0x80ADECDC) */
static void en_build(GM_CTX) {
    I2_FN(0x809D00D0u);
    R(3) = 1736;
    BL(0x809D00E8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809D00F8u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809D010Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = EN_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x809D0130: daEnBkblock_c::block_hit_init (vtable 0x80ADECDC + 0x64) */
static void en_block_hit_init(GM_CTX) {
    return;
}

/* 0x809D0140: not read further (by use): calls fn_80021600; fields + 1638 */
static void en_d0140(GM_CTX) {
    R(0) = gm_u8(R(3) + 1638);
    if (CMPU(R(0), 0x2u) == 0) {
        hle_fn_80021600(ctx, base); return;
    }
    hle_fn_800214F0(ctx, base); return;
}

/* 0x809D0160: daEnBkblock_c::create (vtable 0x80ADECDC + 0x8) */
static void en_create(GM_CTX) {
    I2_FN(0x809D0160u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    NV_R(27, EN_RO_E8C8);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(27) + 24);
    R(0) = rotl32(R(31), 14) & 0x1u;
    CR0(ctx, R(0));
    LFS(1, R(3) + AC_POS_Y);
    NV_R(30, rotl32(R(31), 28) & 0x3u);
    LFS(0, R(27) + 28);
    FS(2, F(3) + F(2));
    R(0) = rotl32(R(31), 8) & 0x3u;
    gm_set_u8(R(3) + 1734, (uint8_t)R(30));
    FS(0, F(1) - F(0));
    NV_R(28, R(3));
    gm_set_u8(R(3) + 1638, (uint8_t)R(0));
    STFS(R(3) + AC_POS_X, 2);
    STFS(R(3) + AC_POS_Y, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = R(28);
        R(6) = R(27) + 0;
        R(5) = 0;
        R(7) = 0;
        R(3) = R(3) + 492;
        BL(0x809D01D4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    } else {
        R(4) = R(28);
        R(6) = R(27) + 12;
        R(5) = 0;
        R(7) = 0;
        R(3) = R(3) + 492;
        BL(0x809D01F0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    }
    R(0) = rotl32(R(31), 20) & 0xFu;
    CR0(ctx, R(0));
    NV_R(29, rotl32(R(31), 16) & 0x3u);
    R(11) = 0;
    gm_set_u8(R(28) + 909, (uint8_t)R(29));
    R(0) = 1;
    gm_set_u8(R(28) + 644, (uint8_t)R(29));
    st16(base, (R(28) + 1732), R(11));
    gm_set_u32(R(28) + 308, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 1734);
        LFS(4, R(27) + 32);
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        STFS(R(28) + AC_SCALE_X, 4);
        STFS(R(28) + AC_SCALE_Y, 4);
        STFS(R(28) + AC_SCALE_Z, 4);
        if (!CR_BIT(ctx, 2)) {
            LFS(3, R(27) + 36);
            LFS(2, R(27) + 28);
            LFS(1, R(27) + 24);
            R(10) = DAENBLOCKMAIN_C_OPHYSICSCALLBACK;
            LFS(0, R(27) + 40);
            R(9) = DAENBLOCKMAIN_C_OPHYSICSCA_0E70;
            STFS(R(28) + 1716, 4);
            R(4) = R(28);
            R(7) = gm_u8(R(28) + 911);
            R(3) = R(28) + 1332;
            STFS(R(28) + 1720, 4);
            R(5) = R(28) + 1688;
            R(8) = R(28) + 1716;
            R(6) = 3;
            STFS(R(28) + 1724, 4);
            STFS(R(28) + 1688, 3);
            STFS(R(28) + 1692, 2);
            STFS(R(28) + 1696, 1);
            STFS(R(28) + 1700, 0);
            gm_set_u32(R(28) + 1704, R(10));
            gm_set_u32(R(28) + 1708, R(9));
            gm_set_u32(R(28) + 1712, R(11));
            BL(0x809D0294u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
            R(0) = 3;
            gm_set_u32(R(28) + 1536, R(0));
            R(3) = R(29);
            BL(0x809D02A4u, hle_getCtrlPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(28) + 1388, R(3));
            }
            R(3) = R(28) + 1332;
            R(6) = DAENBLOCKMAIN_C_PHYSICSCALLBACK1;
            R(5) = DAENBLOCKMAIN_C_PHYSICSCALLBACK2;
            R(4) = DAENBLOCKMAIN_C_PHYSICSCALLBACK3;
            gm_set_u32(R(28) + 1408, R(6));
            gm_set_u32(R(28) + 1412, R(5));
            gm_set_u32(R(28) + 1416, R(4));
            BL(0x809D02DCu, hle_entry__9dBg_ctr_cFv);
            LFS(0, R(27) + 32);
            R(0) = 1;
            STFS(R(28) + AC_SPEED_Y, 0);
            st16(base, (R(28) + 1732), R(0));
        }
    }
    LFS(1, R(28) + AC_POS_Y);
    R(3) = R(28);
    BL(0x809D02F8u, hle_blockInit__15daEnBlockMain_cFf);
    R(0) = 4;
    R(5) = 1;
    st16(base, (R(28) + 1728), R(0));
    R(3) = 0x80430000u;
    R(0) = rotl32(R(31), 20) & 0xF00u;
    R(4) = R(28) + AC_POS_X;
    gm_set_u8(R(28) + 1663, (uint8_t)R(5));
    R(5) = R(30) | R(0);
    R(6) = (int8_t)R(29);
    R(3) = gm_u32(R(3) - 24856);
    BL(0x809D0324u, spawnTile__17dEffectBreakMgr_cFP7Point3dUic_800925F0);
    R(11) = sp + 32;
    R(3) = 1;
}

/* 0x809D0340: daEnBkblock_c::execute (vtable 0x80ADECDC + 0x20) */
static void en_execute(GM_CTX) {
    I2_FN(0x809D0340u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 492;
    BL(0x809D0360u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = ld16(base, (R(31) + 1728));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(31) + 1728), R(0));
        R(3) = R(31);
        BL(0x809D037Cu, hle_fn_3_2D370);
    } else {
        R(3) = R(31);
        BL(0x809D0388u, hle_Delete__7fBase_cFv);
    }
    R(0) = ld16(base, (R(31) + 1732));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 1332;
        BL(0x809D039Cu, hle_calc__9dBg_ctr_cFv);
    }
    R(3) = R(31);
    BL(0x809D03A4u, hle_blockUpdate__15daEnBlockMain_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 870, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x809D03D0: daEnBkblock_c::draw (vtable 0x80ADECDC + 0x2C) */
static void en_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809D03E0: daEnBkblock_c::doDelete (vtable 0x80ADECDC + 0x14) */
static void en_doDelete(GM_CTX) {
    I2_FN(0x809D03E0u);
    R(0) = ld16(base, (R(3) + 1732));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 1332;
        BL(0x809D0400u, hle_release__9dBg_ctr_cFv);
    }
    R(3) = 1;
}

/* 0x809D0420: daEnBkblock_c::dtor (vtable 0x80ADECDC + 0x48) */
static void en_dtor(GM_CTX) {
    I2_FN(0x809D0420u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1332;
            BL(0x809D0454u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809D0460u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809D0470u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809D0490: the profile's build (EN_BUBBLE): new daEnBubble_c, its constructor inlined (the vtable 0x80ADF068) */
static void enb_build(GM_CTX) {
    I2_FN(0x809D0490u);
    gptr sp = gm_frame_sp;
    R(3) = 2944;
    BL(0x809D04B4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809D04C4u, hle___ct__5dEn_cFv);
        R(3) = ENB_VTABLE;
        gm_set_u32(R(28) + 96, R(3));
        R(4) = ENB_MEMBER_VT_F2E8;
        gm_set_u32(R(28) + 1316, R(4));
        R(3) = R(28) + 1324;
        gm_set_u32(R(28) + 1320, R(28));
        BL(0x809D04E8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1352, R(29));
        R(3) = R(28) + 1356;
        BL(0x809D04F8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1420;
        BL(0x809D0500u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1484;
        BL(0x809D0508u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(28) + 1548, R(29));
        NV_R(30, D_803295D8);
        R(3) = R(28) + 1564;
        gm_set_u32(R(28) + 1552, R(30));
        gm_set_u32(R(28) + 1556, R(29));
        gm_set_u32(R(28) + 1560, R(29));
        BL(0x809D0528u, hle___ct__12mAllocator_cFv);
        R(3) = R(28) + 1608;
        NV_R(31, D_80329578);
        gm_set_u32(R(28) + 1552, R(31));
        gm_set_u32(R(28) + 1592, R(29));
        gm_set_u32(R(28) + 1596, R(30));
        gm_set_u32(R(28) + 1600, R(29));
        gm_set_u32(R(28) + 1604, R(29));
        BL(0x809D054Cu, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1596, R(31));
        R(3) = R(28) + 1652;
        gm_set_u32(R(28) + 1636, R(29));
        gm_set_u32(R(28) + 1640, R(30));
        gm_set_u32(R(28) + 1644, R(29));
        gm_set_u32(R(28) + 1648, R(29));
        BL(0x809D0568u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1640, R(31));
        NV_R(30, R(28) + 1684);
        R(3) = R(30);
        gm_set_u32(R(28) + 1680, R(29));
        BL(0x809D057Cu, hle___ct__Q23m3d6fanm_cFv);
        NV_R(29, R(28) + 1740);
        NV_R(31, ENB_DATA_5DC0);
        gm_set_u32(R(30) + 0, R(31));
        R(3) = R(29);
        BL(0x809D0594u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(29) + 0, R(31));
        R(3) = R(28) + 1796;
        R(4) = FN_ENB_D0620;
        R(5) = FN_ENB_D0690;
        R(6) = 136;
        R(7) = 8;
        BL(0x809D05B8u, __construct_array_802DC9A0);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x809D05E0: a member (vtable 0x80ADF2E8)'s destructor (this, flags; vtable 0x80ADF2E8) (by use) */
static void enb_mvtF2E8_dtor(GM_CTX) {
    I2_FN(0x809D05E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809D0608u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x809D0620: not read further (by use): calls __ct__Q23m3d5mdl_cFv, __ct__12mAllocator_cFv */
static void enb_d0620(GM_CTX) {
    I2_FN(0x809D0620u);
    NV_R(30, R(3));
    BL(0x809D063Cu, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, 0);
    R(3) = D_803295D8;
    gm_set_u32(R(30) + 64, R(3));
    R(3) = R(30) + 76;
    gm_set_u32(R(30) + 68, R(31));
    gm_set_u32(R(30) + 72, R(31));
    BL(0x809D065Cu, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(30) + 104, R(31));
    R(3) = D_80329578;
    gm_set_u32(R(30) + 64, R(3));
    R(3) = R(30);
}

/* 0x809D0690: not read further (by use): calls __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d5mdl_cFv, __dl__FPv */
static void enb_d0690(GM_CTX) {
    I2_FN(0x809D0690u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 64;
        BL(0x809D06C0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30);
        R(4) = -1;
        BL(0x809D06CCu, hle___dt__Q23m3d5mdl_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809D06DCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809D0700: daEnBubble_c::create (vtable 0x80ADF068 + 0x8) */
static void enb_create(GM_CTX) {
    I2_FN(0x809D0700u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENB_RO_E8F8);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    R(0) = ((int32_t)R(0) * 60);
    gm_set_u32(R(3) + 2900, R(0));
    BL(0x809D0734u, hle_fn_3_2DEF0);
    LFS(0, R(31) + 56);
    R(0) = 4;
    LFS(1, R(30) + AC_POS_Y);
    R(4) = R(30);
    STFS(R(30) + 2908, 1);
    R(3) = R(30) + 328;
    R(5) = R(31) + 20;
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x809D0764u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x809D076Cu, hle_ActivePhysics_AddToList);
    LFS(2, R(31) + 64);
    LFS(3, R(31) + 60);
    R(3) = R(30);
    LFS(1, R(31) + 68);
    R(4) = ENB_SID_UPMOVE;
    LFS(0, R(31) + 72);
    STFS(R(30) + AC_ACCEL_Y, 3);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + 208, 2);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 2);
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 2);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D07BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D07E0: daEnBubble_c::execute (vtable 0x80ADF068 + 0x20) */
static void enb_execute(GM_CTX) {
    I2_FN(0x809D07E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 2930));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 2930), R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D0818u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809D0820u, hle_fn_3_2E360);
    R(3) = R(31);
    BL(0x809D0828u, hle_fn_3_2E6F0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809D0834u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D0850: daEnBubble_c::draw (vtable 0x80ADF068 + 0x2C) */
static void enb_draw(GM_CTX) {
    I2_FN(0x809D0850u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1356);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1356;
    { ctx->lr = 0x809D0878u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = ld16(base, (R(31) + 2936));
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 1420);
        R(3) = R(31) + 1420;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D0898u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1484);
        R(3) = R(31) + 1484;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D08B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x809D08B8u, hle_fn_3_2E800);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D08D0: daEnBubble_c::doDelete (vtable 0x80ADF068 + 0x14) */
static void enb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809D08E0: daEnBubble_c::Normal_VsPlHitCheck (vtable 0x80ADF068 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_Normal_VsPlHitCheck(GM_CTX) {
    R(0) = gm_u32(R(5) + 4);
    R(4) = R(3);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(0);
    R(5) = 0;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809D0908: (empty; no StateID or vtable here refers to it) (by use) */
static void enb_noop_d0908(GM_CTX) {
    return;
}

/* 0x809D0910: daEnBubble_c::Normal_VsYoshiHitCheck (vtable 0x80ADF068 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_Normal_VsYoshiHitCheck(GM_CTX) {
    R(0) = gm_u32(R(5) + 4);
    R(4) = R(3);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(0);
    R(5) = 0;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809D0938: (empty; no StateID or vtable here refers to it) (by use) */
static void enb_noop_d0938(GM_CTX) {
    return;
}

/* 0x809D0940: daEnBubble_c::hitCallback_HipAttk (vtable 0x80ADF068 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x809D0940u);
    BL(0x809D0950u, hle_fn_3_2DB10);
    R(3) = 1;
}

/* 0x809D0970: daEnBubble_c::hitCallback_YoshiHipAttk (vtable 0x80ADF068 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x809D0970u);
    BL(0x809D0980u, hle_fn_3_2DB40);
    R(3) = 1;
}

/* 0x809D09A0: daEnBubble_c::hitCallback_Ice (vtable 0x80ADF068 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_hitCallback_Ice(GM_CTX) {
    I2_FN(0x809D09A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(3));
    BL(0x809D09C4u, hle_fn_80097EA0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(29) + AC_POS_X;
    BL(0x809D09D8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 465;
    R(6) = 0;
    BL(0x809D09ECu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(5) = R(29) + 2884;
    R(3) = ENB_DATA_EFD4;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809D0A08u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = R(29) + 2884;
    R(3) = ENB_DATA_EFEC;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809D0A24u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = gm_u32(R(30) + 4);
    R(4) = 0x80430000u;
    NV_R(31, gm_u32(SCOREMNG_P));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D0A40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    LFS(1, DSCOREMNG_C_SMC_SCORE_X);
    LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
    R(3) = R(31);
    R(4) = R(29);
    R(6) = (int8_t)R(0);
    R(5) = 1;
    BL(0x809D0A68u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    R(3) = R(29);
    R(4) = 1;
    BL(0x809D0A74u, hle_Delete__13dStageActor_cFUc);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809D0AA0: daEnBubble_c::hitCallback_Shell (vtable 0x80ADF068 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_hitCallback_Shell(GM_CTX) {
    I2_FN(0x809D0AA0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(6) = gm_u32(R(5) + 4);
    R(0) = ld16(base, (R(6) + 8));
    if (CMPU(R(0), 0x19Bu) == 0) {
        R(4) = gm_u32(R(6) + 308);
        R(3) = R(6);
        R(5) = 0;
        BL(0x809D0AE4u, hle_fn_80065B80);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x809D0AF4u, hle_fn_3_2DBD0);
    } else {
        R(3) = 0;
    }
}

/* 0x809D0B20: daEnBubble_c::hitCallback_Star (vtable 0x80ADF068 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_hitCallback_Star(GM_CTX) {
    I2_FN(0x809D0B20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(27, R(3));
    NV_R(29, R(4));
    NV_R(28, R(5));
    NV_R(30, ENB_RO_E8F8);
    BL(0x809D0B4Cu, hle_fn_80097EA0);
    R(5) = R(27) + 2884;
    R(3) = ENB_DATA_EFD4;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809D0B68u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = R(27) + 2884;
    R(3) = ENB_DATA_EFEC;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809D0B84u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    NV_R(28, gm_u32(R(28) + 4));
    LFS(1, R(27) + AC_POS_X);
    LFS(0, R(27) + 208);
    LFS(3, R(28) + 172);
    LFS(2, R(28) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x809D0BA4u, hle_fn_80064A30);
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D0BB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u8(R(3) + 0));
    R(3) = R(27);
    LFS(1, R(29) + 148);
    R(4) = sp + 24;
    LFS(2, R(29) + 144);
    LFS(0, R(30) + 76);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x809D0BE8u, hle_fn_800954D0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(27) + AC_POS_X;
    BL(0x809D0BFCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 8;
    R(4) = 465;
    R(6) = 0;
    BL(0x809D0C10u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D0C24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int8_t)R(3);
    R(3) = R(28);
    R(5) = 0;
    BL(0x809D0C34u, hle_fn_80065B80);
    R(3) = R(28);
    BL(0x809D0C3Cu, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(3);
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(31), 0x4u) < 0) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(6) = 0x80430000u;
            LFS(1, DSCOREMNG_C_SMC_SCORE_X);
            LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
            R(4) = R(27);
            R(3) = gm_u32(R(3) - 24496);
            R(6) = R(31);
            BL(0x809D0C74u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        } else {
            if (CMPU(R(31), 0x32u) == 0) {
                R(3) = 0x80430000u;
                LFS(1, R(30) + 64);
                R(3) = gm_u32(R(3) - 24496);
                R(4) = R(27);
                LFS(2, R(30) + 80);
                BL(0x809D0C98u, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
            }
        }
    }
    R(3) = R(27);
    R(4) = 1;
    BL(0x809D0CA4u, hle_Delete__13dStageActor_cFUc);
    R(11) = sp + 64;
    R(3) = 1;
}

/* 0x809D0CC0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, fn_8016A000 ..; fields + 1548 (by use) */
static void enb_createModel_cc0(GM_CTX) {
    I2_FN(0x809D0CC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(31, R(3));
    NV_R(27, ENB_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1324;
    BL(0x809D0CFCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(27) + 64;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(27) + 84;
    R(3) = R(3) + 4;
    BL(0x809D0D14u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + 1352, R(3));
    R(3) = R(31) + 1352;
    R(4) = R(27) + 84;
    BL(0x809D0D24u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 68, R(3));
    NV_R(28, R(3));
    R(3) = R(31) + 1356;
    R(4) = sp + 68;
    R(5) = R(31) + 1324;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x809D0D48u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(31) + 1356;
    BL(0x809D0D50u, hle_sub_80064BD0);
    R(3) = R(31) + 1356;
    R(4) = R(31) + 1316;
    BL(0x809D0D5Cu, hle_fn_8016A000);
    R(3) = R(31) + 1352;
    R(4) = R(27) + 84;
    BL(0x809D0D68u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(31) + 1548, R(3));
    R(4) = sp + 64;
    R(5) = sp + 60;
    R(6) = R(31) + 1324;
    gm_set_u32(sp + 60, R(3));
    R(3) = R(31) + 1552;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 64, R(28));
    BL(0x809D0D90u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(31) + 1548);
    R(3) = R(31) + 1552;
    gm_set_u32(sp + 92, R(0));
    R(4) = R(31) + 1356;
    R(5) = sp + 92;
    R(6) = 0;
    R(7) = 0;
    BL(0x809D0DB0u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    NV_R(28, 0x80AD0000u);
    R(3) = R(31) + 1356;
    LFS(1, F_1);
    R(4) = R(31) + 1552;
    BL(0x809D0DC4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(31) + 1352;
    R(4) = R(27) + 92;
    BL(0x809D0DD0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 56, R(3));
    NV_R(30, R(3));
    R(3) = R(31) + 1420;
    R(4) = sp + 56;
    R(5) = R(31) + 1324;
    R(6) = 292;
    R(7) = 1;
    R(8) = 0;
    BL(0x809D0DF4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(31) + 1352;
    R(4) = R(27) + 92;
    BL(0x809D0E00u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 48, R(3));
    NV_R(29, R(3));
    R(3) = R(31) + 1684;
    R(4) = sp + 52;
    gm_set_u32(sp + 52, R(30));
    R(5) = sp + 48;
    R(6) = R(31) + 1324;
    R(7) = 0;
    BL(0x809D0E24u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 88, R(29));
    R(3) = R(31) + 1684;
    R(4) = R(31) + 1420;
    R(5) = sp + 88;
    R(6) = 0;
    BL(0x809D0E3Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(28) - 5840);
    R(3) = R(31) + 1420;
    R(4) = R(31) + 1684;
    BL(0x809D0E4Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(31) + 1352;
    R(4) = R(27) + 92;
    BL(0x809D0E58u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(31) + 1548, R(3));
    R(4) = sp + 44;
    R(5) = sp + 40;
    R(6) = R(31) + 1324;
    gm_set_u32(sp + 40, R(3));
    R(3) = R(31) + 1596;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 44, R(30));
    BL(0x809D0E80u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(31) + 1548);
    R(3) = R(31) + 1596;
    gm_set_u32(sp + 84, R(0));
    R(4) = R(31) + 1420;
    R(5) = sp + 84;
    R(6) = 0;
    R(7) = 0;
    BL(0x809D0EA0u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(28) - 5840);
    R(3) = R(31) + 1420;
    R(4) = R(31) + 1596;
    BL(0x809D0EB0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(31) + 1352;
    R(4) = R(27) + 104;
    BL(0x809D0EBCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    NV_R(30, R(3));
    R(3) = R(31) + 1484;
    R(4) = sp + 36;
    R(5) = R(31) + 1324;
    R(6) = 292;
    R(7) = 1;
    R(8) = 0;
    BL(0x809D0EE0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(31) + 1352;
    R(4) = R(27) + 104;
    BL(0x809D0EECu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(29, R(3));
    R(3) = R(31) + 1740;
    R(4) = sp + 32;
    gm_set_u32(sp + 32, R(30));
    R(5) = sp + 28;
    R(6) = R(31) + 1324;
    R(7) = 0;
    BL(0x809D0F10u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 80, R(29));
    R(3) = R(31) + 1740;
    R(4) = R(31) + 1484;
    R(5) = sp + 80;
    R(6) = 0;
    BL(0x809D0F28u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(28) - 5840);
    R(3) = R(31) + 1484;
    R(4) = R(31) + 1740;
    BL(0x809D0F38u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(31) + 1352;
    R(4) = R(27) + 104;
    BL(0x809D0F44u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(31) + 1548, R(3));
    R(4) = sp + 24;
    R(5) = sp + 20;
    R(6) = R(31) + 1324;
    gm_set_u32(sp + 20, R(3));
    R(3) = R(31) + 1640;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 24, R(30));
    BL(0x809D0F6Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(31) + 1548);
    R(3) = R(31) + 1640;
    gm_set_u32(sp + 76, R(0));
    R(4) = R(31) + 1484;
    R(5) = sp + 76;
    R(6) = 0;
    R(7) = 0;
    BL(0x809D0F8Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(28) - 5840);
    R(3) = R(31) + 1484;
    R(4) = R(31) + 1640;
    BL(0x809D0F9Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(26, R(31) + 1796);
    NV_R(25, R(31) + 1860);
    NV_R(24, 0);
    for (;;) {
        R(3) = R(31) + 1352;
        R(4) = R(27) + 116;
        BL(0x809D0FB4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        NV_R(29, R(3));
        R(3) = R(26);
        R(4) = sp + 16;
        R(5) = R(31) + 1324;
        R(6) = 548;
        R(7) = 1;
        R(8) = 0;
        BL(0x809D0FD8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(31) + 1352;
        R(4) = R(27) + 116;
        BL(0x809D0FE4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(30, R(3));
        R(3) = R(25);
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(29));
        R(5) = sp + 8;
        R(6) = R(31) + 1324;
        R(7) = 0;
        R(8) = 1;
        BL(0x809D100Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
        gm_set_u32(sp + 72, R(30));
        R(3) = R(25);
        R(4) = R(26);
        R(5) = sp + 72;
        R(6) = 0;
        R(7) = 0;
        BL(0x809D1028u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        LFS(1, R(28) - 5840);
        R(3) = R(26);
        R(4) = R(25);
        BL(0x809D1038u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        NV_R(24, R(24) + 1);
        NV_R(25, R(25) + 136);
        cr_cmp_s(ctx, 0, (int32_t)R(24), 8);
        NV_R(26, R(26) + 136);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(31) + 1324;
    BL(0x809D1054u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 128;
}

/* 0x809D1070: a member's virtual (its vtable 0x80ADF2E8 + 0xC) (by use) */
static void enb_mvtF2E8_C(GM_CTX) {
    I2_FN(0x809D1070u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x809D1094u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = ENB_DATA_F048;
    BL(0x809D10B8u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x809D10CCu, hle_fn_80241710);
        R(3) = gm_u32(R(30) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80AD0000u;
        R(0) = (int16_t)ld16(base, (R(3) + 2920));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) - 5808); FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        STFS(sp + 8, 0);
        BL(0x809D1110u, hle_fn_80241AA0);
    }
}

/* 0x809D1130: not read further (by use): calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 2936, + 2938 */
static void enb_d1130(GM_CTX) {
    I2_FN(0x809D1130u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 44;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 64, 2);
    STFS(sp + 68, 1);
    STFS(sp + 72, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 44, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 46, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 64;
    st16(base, sp + 48, R(0));
    BL(0x809D1188u, hle_fn_80064AF0);
    LFS(3, sp + 72);
    R(3) = R(31) + 124;
    LFS(2, sp + 68);
    LFS(1, sp + 64);
    BL(0x809D119Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 46);
    R(3) = R(31) + 124;
    st16(base, sp + 40, R(0));
    R(4) = sp + 40;
    BL(0x809D11B0u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 44);
    R(3) = R(31) + 124;
    st16(base, sp + 36, R(0));
    R(4) = sp + 36;
    BL(0x809D11C4u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 48);
    R(3) = R(31) + 124;
    st16(base, sp + 32, R(0));
    R(4) = sp + 32;
    BL(0x809D11D8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1356;
    R(4) = R(31) + 124;
    BL(0x809D11E4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1356;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809D11F0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1356;
    R(4) = 0;
    BL(0x809D11FCu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1356;
    BL(0x809D1204u, hle_fn_80168400);
    R(3) = R(31) + 1356;
    R(5) = sp + 80;
    R(4) = 0;
    BL(0x809D1214u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    NV_R(30, 0x80AD0000u);
    LFS(3, sp + 124);
    LFS(2, sp + 108);
    R(3) = sp + 64;
    LFS(1, sp + 92);
    R(4) = sp + 44;
    LFS(0, F_24);
    R(5) = 1;
    STFS(R(31) + 2884, 1);
    FS(0, F(3) - F(0));
    STFS(R(31) + 2888, 2);
    STFS(R(31) + 2892, 3);
    STFS(sp + 64, 1);
    STFS(sp + 68, 2);
    STFS(sp + 72, 0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    st16(base, sp + 44, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 46, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    STFS(sp + 52, 1);
    STFS(sp + 56, 2);
    STFS(sp + 60, 3);
    st16(base, sp + 48, R(0));
    BL(0x809D1278u, hle_fn_80064AF0);
    LFS(3, sp + 72);
    R(3) = R(31) + 124;
    LFS(2, sp + 68);
    LFS(1, sp + 64);
    BL(0x809D128Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 46);
    R(3) = R(31) + 124;
    st16(base, sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x809D12A0u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 44);
    R(3) = R(31) + 124;
    st16(base, sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x809D12B4u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 48);
    R(3) = R(31) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x809D12C8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1420;
    R(4) = R(31) + 124;
    BL(0x809D12D4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1420;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809D12E0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1420;
    R(4) = 0;
    BL(0x809D12ECu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(0) = ld16(base, (R(31) + 2936));
    R(3) = R(31);
    R(4) = R(31) + 1420;
    R(5) = 2;
    R(6) = R(0) & 0xFFu;
    BL(0x809D1304u, hle_fn_3_2E620);
    LFS(1, sp + 60);
    R(3) = sp + 64;
    LFS(0, R(30) - 5816);
    R(4) = sp + 44;
    LFS(2, sp + 52);
    R(5) = 1;
    FS(0, F(1) - F(0));
    LFS(1, sp + 56);
    STFS(sp + 64, 2);
    STFS(sp + 68, 1);
    STFS(sp + 72, 0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    st16(base, sp + 44, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 46, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    st16(base, sp + 48, R(0));
    BL(0x809D134Cu, hle_fn_80064AF0);
    LFS(3, sp + 72);
    R(3) = R(31) + 124;
    LFS(2, sp + 68);
    LFS(1, sp + 64);
    BL(0x809D1360u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 46);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809D1374u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 44);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809D1388u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 48);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809D139Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1484;
    R(4) = R(31) + 124;
    BL(0x809D13A8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1484;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809D13B4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1484;
    R(4) = 0;
    BL(0x809D13C0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(0) = ld16(base, (R(31) + 2938));
    R(3) = R(31);
    R(4) = R(31) + 1484;
    R(5) = 2;
    R(6) = R(0) & 0xFFu;
    BL(0x809D13D8u, hle_fn_3_2E620);
}

/* 0x809D13F0: not read further (by use): calls fn_80168400, GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv, fn_80168480, fn_8023D300, fn_801685E0 */
static void enb_d13f0(GM_CTX) {
    I2_FN(0x809D13F0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(3) = R(28);
    BL(0x809D1420u, hle_fn_80168400);
    gm_set_u32(sp + 20, R(3));
    NV_R(31, 0);
    for (;;) {
        R(3) = sp + 20;
        BL(0x809D1498u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) >= 0) break;
        GM_LOOP();
        R(3) = R(28);
        R(4) = R(31);
        BL(0x809D1438u, hle_fn_80168480);
        R(0) = gm_u32(R(3) + 60);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + R(0);
        } else {
            R(3) = 0;
        }
        R(0) = R(3) + 32;
        gm_set_u32(sp + 16, R(0));
        R(4) = R(29);
        R(3) = sp + 16;
        R(5) = sp + 12;
        BL(0x809D1468u, hle_fn_8023D300);
        gm_set_u8(sp + 15, (uint8_t)R(30));
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(0) = gm_u32(sp + 12);
        R(6) = sp + 8;
        gm_set_u32(sp + 8, R(0));
        R(7) = 0;
        BL(0x809D148Cu, hle_fn_801685E0);
        NV_R(31, R(31) + 1);
    }
}

/* 0x809D14C0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 1904, + 1908, + 1912, + 1928 (by use) */
static void enb_calcModel_14c0(GM_CTX) {
    I2_FN(0x809D14C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(30, R(3));
    NV_R(29, R(3) + 1796);
    NV_R(28, R(3) + 1916);
    NV_R(27, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = ld16(base, (R(30) + 1928));
        if (CMPU(R(0), 0x1u) == 0) {
            LFS(0, R(30) + 1912);
            R(3) = sp + 28;
            LFS(1, R(30) + 1908);
            R(4) = sp + 20;
            LFS(2, R(30) + 1904);
            R(5) = 1;
            STFS(sp + 28, 2);
            STFS(sp + 32, 1);
            STFS(sp + 36, 0);
            st16(base, sp + 20, R(31));
            st16(base, sp + 22, R(31));
            st16(base, sp + 24, R(31));
            BL(0x809D1528u, hle_fn_80064AF0);
            LFS(3, sp + 36);
            R(3) = sp + 40;
            LFS(2, sp + 32);
            LFS(1, sp + 28);
            BL(0x809D153Cu, PSMTXTrans_801C0BD0);
            R(0) = ld16(base, sp + 22);
            R(3) = sp + 40;
            st16(base, sp + 16, R(0));
            R(4) = sp + 16;
            BL(0x809D1550u, hle_applyRotationY__4mMtxFPs);
            R(0) = ld16(base, sp + 20);
            R(3) = sp + 40;
            st16(base, sp + 12, R(0));
            R(4) = sp + 12;
            BL(0x809D1564u, hle_applyRotationX__4mMtxFPs);
            R(0) = ld16(base, sp + 24);
            R(3) = sp + 40;
            st16(base, sp + 8, R(0));
            R(4) = sp + 8;
            BL(0x809D1578u, hle_applyRotationZ__4mMtxFPs);
            R(3) = R(29);
            R(4) = sp + 40;
            BL(0x809D1584u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(29);
            R(4) = R(28);
            BL(0x809D1590u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(29);
            R(4) = 0;
            BL(0x809D159Cu, hle_calcWorld__Q23m3d5mdl_cFb);
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 136);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 8);
        NV_R(28, R(28) + 136);
        NV_R(30, R(30) + 136);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 112;
}

/* 0x809D15D0: not read further (by use): no calls; fields + 1928 */
static void enb_d15d0(GM_CTX) {
    I2_FN(0x809D15D0u);
    NV_R(31, R(3));
    NV_R(30, R(3) + 1796);
    NV_R(29, 0);
    for (;;) {
        R(0) = ld16(base, (R(31) + 1928));
        if (CMPU(R(0), 0x1u) == 0) {
            R(12) = gm_u32(R(30) + 0);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809D1614u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 136);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 8);
        NV_R(31, R(31) + 136);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x809D1650: not read further (by use): calls rndInt__8dGameComFUl; fields + 172, + 176, + 180, + 2896 */
static void enb_d1650(GM_CTX) {
    I2_FN(0x809D1650u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2896);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2896, R(0));
        return;
    }
    R(0) = 8;
    R(4) = 3;
    gm_set_u32(R(3) + 2896, R(4));
    R(5) = R(30);
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = ld16(base, (R(5) + 1928));
        if (CMPS(R(0), 0) == 0) {
            NV_R(31, ((int32_t)R(4) * 136));
            R(0) = 1;
            R(4) = R(3) + R(31);
            R(3) = 8;
            st16(base, (R(4) + 1928), R(0));
            BL(0x809D16BCu, rndInt__8dGameComFUl_800B2EE0);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 12, R(3));
            R(4) = 0x80AD0000u;
            R(5) = 0x80AD0000u;
            gm_set_u32(sp + 8, R(0));
            R(3) = 0x80AD0000u;
            { uint32_t ea_ = (R(4) - 5792); FU(3) = ld64(base, ea_); }
            R(4) = R(30) + R(31);
            { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
            LFS(2, R(30) + AC_POS_X);
            LFS(1, R(5) - 5828);
            FS(3, F(0) - F(3));
            LFS(0, R(3) - 5800);
            FS(1, F(2) - F(1));
            FS(1, F(1) + F(3));
            STFS(R(4) + 1904, 1);
            LFS(1, R(30) + AC_POS_Y);
            STFS(R(4) + 1908, 1);
            LFS(1, R(30) + AC_POS_Z);
            STFS(R(4) + 1912, 1);
            STFS(R(4) + 1916, 0);
            STFS(R(4) + 1920, 0);
            STFS(R(4) + 1924, 0);
            break;
        }
        R(5) = R(5) + 136;
        R(4) = R(4) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x809D1740: not read further (by use): no calls; fields + 1916, + 1928 */
static void enb_d1740(GM_CTX) {
    I2_FN(0x809D1740u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(31, F_0);
    LFS(30, F_0_06);
    NV_R(31, 0);
    NV_R(30, R(3));
    NV_R(29, R(3) + 1860);
    NV_R(28, 0);
    for (;;) {
        R(0) = ld16(base, (R(30) + 1928));
        if (CMPU(R(0), 0x1u) == 0) {
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809D17ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, R(30) + 1916);
            FS(0, F(0) - F(30));
            STFS(R(30) + 1916, 0);
            if (wm_fle(GM_PASS, 0, 31)) {
                st16(base, (R(30) + 1928), R(31));
            } else {
                LFS(0, R(30) + 1916);
                STFS(R(30) + 1920, 0);
                LFS(0, R(30) + 1916);
                STFS(R(30) + 1924, 0);
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 136);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 8);
        NV_R(30, R(30) + 136);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x809D1820: not read further (by use): calls queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi; fields + 172, + 176, + 911 */
static void enb_d1820(GM_CTX) {
    I2_FN(0x809D1820u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 24;
    R(5) = sp + 16;
    R(6) = sp + 12;
    R(7) = sp + 8;
    FU(31) = FU(1);
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(3) = 0x80430000u;
    FS(0, F(0) + F(1));
    STFS(sp + 24, 2);
    R(3) = gm_u32(R(3) - 24320);
    STFS(sp + 28, 0);
    R(8) = gm_u8(R(31) + 911);
    BL(0x809D1874u, queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi_800EB930);
    R(0) = (int8_t)R(3);
    if (CMPS(R(0), 1) == 0) {
        R(3) = 1;
        return;
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25136);
    R(3) = R(3) + 0x90000u;
    R(0) = gm_u8(R(3) + 44);
    if (CMPU(R(0), 0x3u) == 0) {
        LFS(0, R(31) + AC_POS_Y);
        LFS(1, R(3) - 316);
        FS(0, F(0) + F(31));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x809D18E0: probably an effect created; calls queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, setWaterInWave__5dBg_cFffUc, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul; fields + 172, + 176, + 188, + 911 (by use) */
static void enb_effect_18e0(GM_CTX) {
    I2_FN(0x809D18E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_LAST_POS_Y);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    LFS(0, R(3) + 172);
    R(3) = 0x80430000u;
    STFS(sp + 24, 0);
    R(4) = sp + 24;
    R(3) = gm_u32(R(3) - 24320);
    R(5) = sp + 32;
    STFS(sp + 28, 1);
    R(6) = sp + 12;
    R(7) = sp + 8;
    R(8) = gm_u8(R(30) + 911);
    BL(0x809D1944u, queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi_800EB930);
    R(0) = (int8_t)R(3);
    if (CMPS(R(0), 1) == 0) {
        NV_R(31, R(31) | 0x1u);
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25136);
    R(3) = R(3) + 0x90000u;
    R(0) = gm_u8(R(3) + 44);
    if (CMPU(R(0), 0x3u) == 0) {
        LFS(31, R(3) - 316);
        NV_R(31, R(31) | 0x2u);
    }
    if (CMPS(R(31), 2) == 0) {
        STFS(sp + 12, 31);
    } else {
        if (CMPS(R(31), 3) == 0) {
            LFS(0, sp + 12);
            if (wm_fle(GM_PASS, 0, 31)) {
                STFS(sp + 12, 31);
            }
        }
    }
    if (CMPS(R(31), 0) == 0) {
        return;
    }
    LFS(0, R(30) + AC_LAST_POS_Y);
    LFS(1, sp + 12);
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) skip_1 = 1;
    }
    if (!skip_1) {
        LFS(0, R(30) + AC_POS_Y);
        LFS(1, sp + 12);
        if (!wm_fle(GM_PASS, 0, 1)) {
            return;
        }
        LFS(0, R(30) + AC_LAST_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
    }
    LFS(1, R(30) + AC_POS_X);
    R(4) = 0x80AD0000u;
    LFS(0, F_6500);
    LFS(2, sp + 12);
    R(3) = ENB_DATA_F058;
    STFS(sp + 40, 1);
    R(5) = sp + 40;
    R(4) = 0;
    R(6) = 0;
    STFS(sp + 44, 2);
    R(7) = 0;
    STFS(sp + 48, 0);
    BL(0x809D1A20u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    LFS(1, R(30) + AC_LAST_POS_Y);
    LFS(0, sp + 12);
    if (wm_fle(GM_PASS, 1, 0)) {
        LFS(2, R(30) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (CR_BIT(ctx, 0)) {
            R(3) = 0x80430000u;
            LFS(1, R(30) + AC_POS_X);
            R(3) = gm_u32(R(3) - 25136);
            R(4) = 17;
            BL(0x809D1A54u, hle_setWaterInWave__5dBg_cFffUc);
            return;
        }
    }
    R(3) = 0x80430000u;
    LFS(1, R(30) + AC_POS_X);
    R(3) = gm_u32(R(3) - 25136);
    R(4) = 16;
    LFS(2, R(30) + AC_POS_Y);
    BL(0x809D1A70u, hle_setWaterInWave__5dBg_cFffUc);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x809D1A84u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 16;
    R(4) = 464;
    R(6) = 0;
    BL(0x809D1A98u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809D1AC0: not read further (by use): no calls; fields + 1420, + 1484, + 1552, + 1596, + 1640 */
static void enb_d1ac0(GM_CTX) {
    I2_FN(0x809D1AC0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1552);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1552;
    { ctx->lr = 0x809D1AE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1420);
    R(3) = R(31) + 1420;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D1AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1484);
    R(3) = R(31) + 1484;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D1B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1596);
    R(3) = R(31) + 1596;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D1B24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1640);
    R(3) = R(31) + 1640;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D1B38u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809D1B50: not read further (by use): no calls; fields + 2916, + 2920, + 2922, + 2936, + 2938 */
static void enb_d1b50(GM_CTX) {
    R(0) = gm_u32(R(3) + 2916);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = ld16(base, (R(3) + 2922));
    R(0) = R(4) + 4096;
    st16(base, (R(3) + 2922), R(0));
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0x8000u) >= 0) {
        R(5) = 0x10000u;
        R(4) = 0;
        R(5) = R(5) - 32768;
        R(0) = 255;
        st16(base, (R(3) + 2922), R(5));
        gm_set_u32(R(3) + 2916, R(4));
        st16(base, (R(3) + 2936), R(4));
        st16(base, (R(3) + 2938), R(0));
    }
    R(0) = ld16(base, (R(3) + 2922));
    R(4) = (int16_t)ld16(base, (R(3) + 2922));
    cr_cmp_u(ctx, 0, R(0), 0x4000u);
    st16(base, (R(3) + 2920), R(4));
    if (!CR_BIT(ctx, 1)) {
        R(5) = ld16(base, (R(3) + 2936));
        R(4) = 0;
        st16(base, (R(3) + 2938), R(4));
        R(5) = R(5) - 64;
        R(0) = (int16_t)R(5);
        CR0(ctx, R(0));
        st16(base, (R(3) + 2936), R(5));
        if ((!CR_BIT(ctx, 0))) return;
        st16(base, (R(3) + 2936), R(4));
        return;
    }
    R(4) = ld16(base, (R(3) + 2938));
    R(0) = 0;
    st16(base, (R(3) + 2936), R(0));
    R(4) = R(4) + 64;
    R(0) = R(4) & 0xFFFFu;
    st16(base, (R(3) + 2938), R(4));
    if (CMPU(R(0), 0xFFu) < 0) return;
    R(0) = 255;
    st16(base, (R(3) + 2938), R(0));
}

/* 0x809D1C00: daEnBubble_c::initializeState_UpMove (its StateID's, sinit) */
static void enb_initializeState_UpMove(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(5) = 0;
    LFS(0, F_0);
    R(0) = 255;
    st16(base, (R(3) + 2930), R(5));
    STFS(R(3) + AC_SPEED_Y, 0);
    st16(base, (R(3) + 2932), R(5));
    gm_set_u32(R(3) + 2916, R(5));
    st16(base, (R(3) + 2920), R(5));
    st16(base, (R(3) + 2922), R(5));
    st16(base, (R(3) + 2936), R(0));
    st16(base, (R(3) + 2938), R(5));
}

/* 0x809D1C40: daEnBubble_c::finalizeState_UpMove (its StateID's, sinit) */
static void enb_finalizeState_UpMove(GM_CTX) {
    return;
}

/* 0x809D1C50: daEnBubble_c::executeState_UpMove (its StateID's, sinit) */
static void enb_executeState_UpMove(GM_CTX) {
    I2_FN(0x809D1C50u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENB_RO_E8F8);
    NV_R(30, R(3));
    R(0) = ld16(base, (R(3) + 2930));
    if (CMPS(R(0), 0) == 0) {
        R(4) = ld16(base, (R(3) + 2932));
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            st16(base, (R(3) + 2932), R(0));
        }
        R(0) = ld16(base, (R(3) + 2932));
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            BL(0x809D1CA8u, hle_HandleYSpeed);
        }
        R(3) = R(30);
        BL(0x809D1CB0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        LFS(1, R(31) + 220);
        R(3) = R(30);
        BL(0x809D1CBCu, hle_fn_3_2EA50);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, R(30) + 2908);
            R(3) = R(31) + 120;
            LFS(1, R(30) + AC_POS_Y);
            LFS(0, R(31) + 64);
            FS(1, F(2) - F(1));
            FU(1) = FU(1) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            FU(1) = fctiw_bits(F(1), 1);
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
            R(0) = gm_u32(sp + 20);
            R(4) = rotl32(R(0), 28) & 0xFFFu;
            R(0) = R(4) + 1;
            R(0) = rotl32(R(0), 2) & 0x7Cu;
            LFS(1, R(3) + R(0));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                FU(1) = fctiw_bits(F(1), 1);
                LFS(0, R(31) + 72);
                STFS(R(30) + AC_SPEED_Y, 0);
                { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
                R(0) = gm_u32(sp + 20);
                st16(base, (R(30) + 2932), R(0));
            } else {
                STFS(R(30) + AC_SPEED_Y, 1);
            }
            R(4) = gm_u32(R(30) + 2904);
            R(3) = 0;
            if (CMPS(R(4), 0) != 0) {
                R(3) = R(4) + 1;
                BL(0x809D1D3Cu, rndInt__8dGameComFUl_800B2EE0);
            }
            R(0) = gm_u32(R(30) + 2900);
            R(0) = R(0) + R(3);
            st16(base, (R(30) + 2930), R(0));
            R(0) = R(0) & 0xFFFFu;
            if (CMPU(R(0), 0x1u) <= 0) {
                R(0) = 2;
                st16(base, (R(30) + 2930), R(0));
            }
            R(3) = gm_u32(R(30) + 380);
            R(0) = 1;
            R(5) = gm_u32(R(30) + 376);
            R(4) = -72;
            R(3) = R(3) & 0xFFFFFFF7u;
            gm_set_u32(R(30) + 380, R(3));
            R(3) = R(5) & R(4);
            gm_set_u32(R(30) + 376, R(3));
            st16(base, (R(30) + 2928), R(0));
        }
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 64);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
            gm_set_u32(R(30) + 2916, R(0));
        }
        R(3) = R(30);
        BL(0x809D1DA0u, hle_fn_3_2E970);
        R(3) = R(30);
        BL(0x809D1DA8u, hle_fn_3_2E880);
    } else {
        BL(0x809D1DB0u, hle_fn_3_2E970);
        R(0) = ld16(base, (R(30) + 2930));
        if (CMPU(R(0), 0x1u) == 0) {
            NV_R(31, 0);
            R(0) = 255;
            gm_set_u32(R(30) + 2916, R(31));
            R(5) = 0x80430000u;
            R(3) = sp + 8;
            R(4) = R(30) + AC_POS_X;
            st16(base, (R(30) + 2920), R(31));
            st16(base, (R(30) + 2922), R(31));
            st16(base, (R(30) + 2936), R(0));
            st16(base, (R(30) + 2938), R(31));
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
            BL(0x809D1DECu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = sp + 8;
            R(4) = 463;
            R(6) = 0;
            BL(0x809D1E00u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            R(3) = gm_u32(R(30) + 376);
            R(0) = gm_u32(R(30) + 380);
            R(3) = R(3) | 0x47u;
            st16(base, (R(30) + 2928), R(31));
            R(0) = R(0) | 0x8u;
            gm_set_u32(R(30) + 376, R(3));
            gm_set_u32(R(30) + 380, R(0));
        }
    }
    R(3) = R(30);
    BL(0x809D1E24u, hle_fn_3_2ED80);
    R(3) = R(30);
    BL(0x809D1E2Cu, hle_fn_3_2ECF0);
    R(3) = R(30);
    BL(0x809D1E34u, hle_fn_3_2EB10);
}

/* 0x809D1E50: daEnBubble_c::initializeState_DieFall (vtable 0x80ADF068 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_initializeState_DieFall(GM_CTX) {
    I2_FN(0x809D1E50u);
    NV_R(31, ENB_RO_E8F8);
    NV_R(30, R(3));
    BL(0x809D1E74u, hle_dieFall_Begin__5dEn_cFv);
    LFS(1, R(30) + AC_SPEED_X);
    LFS(0, R(31) + 64);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + 56);
        STFS(R(30) + AC_SPEED_X, 0);
    } else {
        LFS(0, R(31) + 224);
        STFS(R(30) + AC_SPEED_X, 0);
    }
}

/* 0x809D1EB0: daEnBubble_c::finalizeState_DieFall (vtable 0x80ADF068 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_finalizeState_DieFall(GM_CTX) {
    return;
}

/* 0x809D1EC0: daEnBubble_c::executeState_DieFall (vtable 0x80ADF068 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_executeState_DieFall(GM_CTX) {
    I2_FN(0x809D1EC0u);
    NV_R(31, R(3));
    R(5) = gm_u8(R(3) + 1113);
    R(0) = gm_u8(R(3) + 840);
    if (CMPU(R(0), R(5)) == 0) {
        R(5) = rotl32(R(5), 1) & 0x1FEu;
        R(4) = ENB_RO_E9DC;
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        R(4) = (int16_t)ld16(base, (R(4) + R(5)));
        R(0) = R(0) - R(4);
        st16(base, (R(3) + 258), R(0));
    } else {
        R(0) = rotl32(R(5), 1) & 0x1FEu;
        R(4) = ENB_RO_E9DC;
        R(5) = (int16_t)ld16(base, (R(3) + 258));
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        R(0) = R(5) + R(0);
        st16(base, (R(3) + 258), R(0));
    }
    R(3) = R(31);
    BL(0x809D1F28u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809D1F30u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(31) + 1552);
    R(3) = R(31) + 1552;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D1F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1420);
    R(3) = R(31) + 1420;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D1F58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809D1F64u, hle_checkZoneBoundaries__13dStageActor_cFUi);
}

/* 0x809D1F80: daEnBubble_c::initializeState_DieBigFall (vtable 0x80ADF068 + 0x184; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_initializeState_DieBigFall(GM_CTX) {
    hle_fn_3_2F080(ctx, base); return;
}

/* 0x809D1F90: daEnBubble_c::finalizeState_DieBigFall (vtable 0x80ADF068 + 0x18C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_finalizeState_DieBigFall(GM_CTX) {
    return;
}

/* 0x809D1FA0: daEnBubble_c::executeState_DieBigFall (vtable 0x80ADF068 + 0x188; the slot's name from NSMBW-Decomp's dEn_c) */
static void enb_executeState_DieBigFall(GM_CTX) {
    hle_fn_3_2F0F0(ctx, base); return;
}

/* 0x809D1FB0: daEnBubble_c::dtor (vtable 0x80ADF068 + 0x48) */
static void enb_dtor(GM_CTX) {
    I2_FN(0x809D1FB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 136;
        R(4) = FN_ENB_D0690;
        R(6) = 8;
        R(3) = R(3) + 1796;
        BL(0x809D1FECu, __destroy_arr_802DCA98);
        { uint32_t a_ = R(30); R(3) = a_ + 0x6CCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809D1FFCu, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x694u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809D200Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1640;
        R(4) = -1;
        BL(0x809D2018u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1596;
        R(4) = -1;
        BL(0x809D2024u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1552;
        R(4) = -1;
        BL(0x809D2030u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1484;
        R(4) = -1;
        BL(0x809D203Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1420;
        R(4) = -1;
        BL(0x809D2048u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1356;
        R(4) = -1;
        BL(0x809D2054u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1324;
        R(4) = -1;
        BL(0x809D2060u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809D206Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809D207Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809D20A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void enb_sinit(GM_CTX) {
    I2_FN(0x809D20A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, ENB_PROFILE);
    R(3) = R(29) + 872;
    NV_R(26, gm_u32(R(29) + 872));
    R(6) = R(29) + 884;
    R(5) = R(29) + 896;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENB_BSS_2F60);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 980;
    R(10) = gm_u32(R(29) + 884);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 896);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x809D2124u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 104));
    NV_R(27, ENB_DATA_F434);
    R(12) = gm_u32(sp + 108);
    R(11) = gm_u32(sp + 112);
    R(4) = D_809D2350;
    R(10) = gm_u32(sp + 92);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 16, R(27));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809D218Cu, __register_global_object_809A2E40);
    R(5) = R(29) + 908;
    R(4) = R(29) + 920;
    R(3) = R(29) + 932;
    R(11) = gm_u32(R(29) + 908);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1012);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 920);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 932);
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
    BL(0x809D21E8u, hle_fn_3_2F650);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x809D21F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, ENB_DATA_F400);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x809D0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) + 9136;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 64;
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
    BL(0x809D2264u, __register_global_object_809A2E40);
    R(5) = R(29) + 944;
    R(4) = R(29) + 956;
    R(3) = R(29) + 968;
    R(11) = gm_u32(R(29) + 944);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1044);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 956);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 968);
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
    BL(0x809D22C0u, hle_fn_3_2F640);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x809D22D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 9136;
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
    BL(0x809D2330u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* 0x809D2410: not read further (by use): no calls */
static void enb_d2410(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEBIGFALL;
}

/* 0x809D2420: not read further (by use): no calls */
static void enb_d2420(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809D2710: the profile's build (EN_BUBBLE_CONTROL): new daEnBubbleControl_c, its constructor inlined (the vtable 0x80ADF518) */
static void ebc_build(GM_CTX) {
    I2_FN(0x809D2710u);
    gptr sp = gm_frame_sp;
    R(3) = 26960;
    BL(0x809D2734u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809D2744u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = EBC_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809D2758u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, R(29) + 1348);
        R(0) = 0;
        gm_set_u32(R(29) + 1344, R(0));
        R(3) = R(28);
        BL(0x809D276Cu, hle___ct__Q23m3d9scnLeaf_cFv);
        NV_R(31, 0x809D0000u);
        R(3) = EBC_M3D_SCNLEAF_VT_F798;
        NV_R(30, 0x809A0000u);
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(28) + 40;
        R(4) = R(31) + 10512;
        R(5) = R(30) + 12064;
        R(6) = 8;
        R(7) = 500;
        BL(0x809D2798u, __construct_array_802DC9A0);
        R(3) = R(28) + 4040;
        R(4) = R(31) + 10512;
        R(5) = R(30) + 12064;
        R(6) = 8;
        R(7) = 500;
        BL(0x809D27B0u, __construct_array_802DC9A0);
        NV_R(31, 0x809D0000u);
        NV_R(30, 0x809C0000u);
        R(3) = R(28) + 10040;
        R(6) = 4;
        R(4) = R(31) + 10528;
        R(5) = R(30) + 22464;
        R(7) = 500;
        BL(0x809D27D0u, __construct_array_802DC9A0);
        R(3) = R(28) + 12040;
        R(4) = R(31) + 10528;
        R(5) = R(30) + 22464;
        R(6) = 4;
        R(7) = 500;
        BL(0x809D27E8u, __construct_array_802DC9A0);
        NV_R(30, 0x809D0000u);
        NV_R(31, 0x809A0000u);
        R(3) = R(28) + 18040;
        R(6) = 12;
        R(4) = R(30) + 10544;
        R(5) = R(31) + 12000;
        R(7) = 500;
        BL(0x809D2808u, __construct_array_802DC9A0);
        R(3) = R(29) + 26896;
        R(4) = R(30) + 10544;
        R(5) = R(31) + 12000;
        R(6) = 12;
        R(7) = 4;
        BL(0x809D2820u, __construct_array_802DC9A0);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809D2850: an m3d::scnLeaf_c member's destructor (this, flags; vtable 0x80ADF7D8) (by use) */
static void ebc_m3d_scnLeaf_dtor_2850(GM_CTX) {
    I2_FN(0x809D2850u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809D287Cu, hle___dt__Q23m3d9scnLeaf_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809D288Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809D28B0: an m3d::scnLeaf_c member's destructor (this, flags; vtable 0x80ADF7B8) (by use) */
static void ebc_m3d_scnLeaf_dtor_28b0(GM_CTX) {
    I2_FN(0x809D28B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809D28E0u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809D28F0u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809D2910: (empty; no StateID or vtable here refers to it) (by use) */
static void ebc_noop_d2910(GM_CTX) {
    return;
}

/* 0x809D2920: not read further (by use): no calls */
static void ebc_d2920(GM_CTX) {
    R(0) = -1;
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x809D2930: (empty; no StateID or vtable here refers to it) (by use) */
static void ebc_noop_d2930(GM_CTX) {
    return;
}

/* 0x809D2940: an m3d::scnLeaf_c member's destructor (this, flags; vtable 0x80ADF798) (by use) */
static void ebc_m3d_scnLeaf_dtor_2940(GM_CTX) {
    I2_FN(0x809D2940u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    R(5) = 12;
    R(4) = D_809A2EE0;
    R(6) = 500;
    R(3) = R(3) + 18040;
    BL(0x809D2980u, __destroy_arr_802DCA98);
    NV_R(31, 0x809C0000u);
    R(3) = R(29) + 12040;
    R(4) = R(31) + 22464;
    R(5) = 4;
    R(6) = 500;
    BL(0x809D2998u, __destroy_arr_802DCA98);
    R(3) = R(29) + 10040;
    R(4) = R(31) + 22464;
    R(5) = 4;
    R(6) = 500;
    BL(0x809D29ACu, __destroy_arr_802DCA98);
    NV_R(31, 0x809A0000u);
    R(3) = R(29) + 4040;
    R(4) = R(31) + 12064;
    R(5) = 8;
    R(6) = 500;
    BL(0x809D29C4u, __destroy_arr_802DCA98);
    R(3) = R(29) + 40;
    R(4) = R(31) + 12064;
    R(5) = 8;
    R(6) = 500;
    BL(0x809D29D8u, __destroy_arr_802DCA98);
    if (CMPS(R(29), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x809D29F0u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809D2A00u, __dl__FPv_802B9280);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809D2A20: daEnBubbleControl_c::create (vtable 0x80ADF518 + 0x8) */
static void ebc_create(GM_CTX) {
    I2_FN(0x809D2A20u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBC_PROFILE);
    NV_R(30, R(3));
    R(3) = 0;
    BL(0x809D2A48u, hle_getPlayer__9daPyMng_cFi);
    R(4) = 0x80370000u;
    R(3) = R(30) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    BL(0x809D2A64u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 40;
    R(3) = R(3) + 4;
    BL(0x809D2A7Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) + 56;
    BL(0x809D2A8Cu, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(7) = R(30) + 1316;
    R(5) = -1;
    R(6) = 132;
    BL(0x809D2AA8u, fn_800099D0);
    R(3) = R(30) + 1344;
    R(4) = R(31) + 72;
    BL(0x809D2AB4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = sp + 16;
    R(4) = 0;
    BL(0x809D2AC4u, hle_fn_8023B800);
    R(0) = gm_u32(R(3) + 60);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(0) = R(3) + 32;
    gm_set_u32(sp + 12, R(0));
    R(3) = sp + 12;
    R(5) = R(30) + 26944;
    R(4) = 1;
    BL(0x809D2AF4u, hle_fn_8023D300);
    R(3) = sp + 12;
    R(5) = R(30) + 26948;
    R(4) = 2;
    BL(0x809D2B04u, hle_fn_8023D300);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1316;
    LFS(0, F_M999999);
    STFS(R(30) + 26896, 0);
    STFS(R(30) + 26900, 0);
    STFS(R(30) + 26904, 0);
    STFS(R(30) + 26908, 0);
    STFS(R(30) + 26912, 0);
    STFS(R(30) + 26916, 0);
    STFS(R(30) + 26920, 0);
    STFS(R(30) + 26924, 0);
    STFS(R(30) + 26928, 0);
    STFS(R(30) + 26932, 0);
    STFS(R(30) + 26936, 0);
    STFS(R(30) + 26940, 0);
    BL(0x809D2B44u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D2B58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809D2B80: daEnBubbleControl_c::execute (vtable 0x80ADF518 + 0x20) */
static void ebc_execute(GM_CTX) {
    I2_FN(0x809D2B80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 368;
    NV_R(15, R(3));
    NV_R(24, EBC_RO_E9F0);
    R(3) = 0;
    BL(0x809D2C38u, hle_getPlayer__9daPyMng_cFi);
    R(4) = 0x80430000u;
    LFS(0, R(24) + 72);
    R(5) = 0x80430000u;
    R(0) = gm_u32(SCSTAGE_P);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    STFS(sp + 48, 0);
    NV_R(23, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    gm_set_u32(sp + 288, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        R(11) = sp + 368;
        return;
    }
    LFS(16, R(24) + 96);
    NV_R(16, R(15));
    LFS(14, R(24) + 104);
    NV_R(17, R(15) + 26896);
    LFS(17, R(24) + 92);
    NV_R(21, 0);
    LFS(15, R(24) + 100);
    NV_R(18, 0);
    LFS(18, R(24) + 68);
    NV_R(19, 0);
    NV_R(14, 0x80430000u);
    NV_R(22, 1);
    for (;;) {
        R(3) = R(21);
        BL(0x809D2C9Cu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(20, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 58;
            BL(0x809D2CB0u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(20);
                R(4) = 3;
                BL(0x809D2CC4u, hle_fn_8004DB40);
                if (CMPS(R(3), 0) == 0) {
                    LFS(0, R(16) + 26896);
                    cr_fcmp(ctx, 0, F(0), F(18));
                    if (CR_BIT(ctx, 1)) {
                        R(3) = R(20);
                        BL(0x809D2CE0u, hle_fn_80056E30);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 12);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x809D2CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        NV_R(25, R(3));
                        R(3) = R(20);
                        BL(0x809D2CFCu, hle_fn_80056E30);
                        R(12) = gm_u32(R(3) + 0);
                        R(5) = R(25);
                        R(4) = sp + 200;
                        R(12) = gm_u32(R(12) + 80);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x809D2D14u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u32(R(20) + 5332);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                        int skip_2 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            if (CMPS(R(0), 2) != 0) {
                                if (CMPS(R(0), 3) != 0) skip_2 = 1;
                            }
                        }
                        if (!skip_2) {
                            LFS(1, R(24) + 76);
                            R(3) = sp + 152;
                            LFS(2, R(24) + 80);
                            LFS(3, R(24) + 72);
                            BL(0x809D2D44u, PSMTXTrans_801C0BD0);
                            R(3) = sp + 200;
                            R(4) = sp + 152;
                            R(5) = R(3);
                            BL(0x809D2D54u, PSMTXConcat_801C0540);
                        } else {
                            LFS(1, R(24) + 84);
                            R(3) = sp + 104;
                            LFS(2, R(24) + 88);
                            LFS(3, R(24) + 72);
                            BL(0x809D2D6Cu, PSMTXTrans_801C0BD0);
                            R(3) = sp + 200;
                            R(4) = sp + 104;
                            R(5) = R(3);
                            BL(0x809D2D7Cu, PSMTXConcat_801C0540);
                        }
                        R(3) = sp + 200;
                        R(4) = sp + 76;
                        BL(0x809D2D88u, hle_fn_8016F130);
                        R(3) = R(17);
                        R(4) = R(20) + 172;
                        BL(0x809D2D94u, fn_801C1650);
                        BL(0x809D2D98u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                        FS(0, F(1) / F(17));
                        cr_fcmp(ctx, 0, F(0), F(16));
                        if (CR_BIT(ctx, 1)) {
                            FU(0) = FU(16);
                        }
                        FS(0, F(0) * F(0));
                        FS(1, F(16) - F(0));
                        FS(0, F(15) * F(1));
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 248; st64(base, ea_, FU(0)); }
                        R(5) = gm_u32(sp + 252);
                        if (CMPS(R(5), 1) < 0) {
                            R(5) = 1;
                        }
                        R(3) = gm_u32(R(14) - 24064);
                        R(0) = R(3) & 0x18u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
                        }
                        R(0) = R(3) & 0x7Fu;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(5) = (v_ >> 1); }
                        }
                        R(4) = gm_u32(R(14) - 24064);
                        R(3) = divwu(R(4), R(5));
                        R(0) = R(18) + R(4);
                        R(0) = R(0) & 0x20u;
                        CR0(ctx, R(0));
                        R(0) = ((int32_t)R(3) * (int32_t)R(5));
                        R(5) = R(4) - R(0);
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = 999;
                        }
                        FS(0, F(16) - F(1));
                        R(3) = R(19) + 20;
                        R(0) = R(3) - R(19);
                        R(6) = R(19);
                        FS(0, F(14) * F(0));
                        FU(0) = fctiw_bits(F(0), 1);
                        ctx->ctr = R(0);
                        if (CMPS(R(19), R(3)) < 0) {
                            for (;;) {
                                { uint32_t ea_ = sp + 248; st64(base, ea_, FU(0)); }
                                R(0) = gm_u32(sp + 252);
                                if (CMPS(R(5), R(0)) <= 0) {
                                    R(4) = R(15) + R(6);
                                    R(0) = gm_u8(R(4) + 26388);
                                    if (CMPS(R(0), 0) == 0) {
                                        R(0) = ((int32_t)R(6) * 12);
                                        LFS(2, sp + 84);
                                        LFS(1, sp + 80);
                                        LFS(0, sp + 76);
                                        R(3) = R(15) + R(0);
                                        LFS(3, R(24) + 108);
                                        STFS(R(3) + 19388, 0);
                                        STFS(R(3) + 19392, 1);
                                        STFS(R(3) + 19396, 2);
                                        R(0) = gm_u32(R(20) + 4240);
                                        if (CMPS(R(0), 0) == 0) {
                                            LFS(2, sp + 84);
                                            LFS(1, sp + 80);
                                            LFS(0, sp + 76);
                                            STFS(R(3) + 19388, 0);
                                            LFS(3, R(24) + 112);
                                            STFS(R(3) + 19392, 1);
                                            STFS(R(3) + 19396, 2);
                                        } else {
                                            if (CMPS(R(0), 3) == 0) {
                                                LFS(2, sp + 84);
                                                LFS(1, sp + 80);
                                                LFS(0, sp + 76);
                                                STFS(R(3) + 19388, 0);
                                                LFS(3, R(24) + 116);
                                                STFS(R(3) + 19392, 1);
                                                STFS(R(3) + 19396, 2);
                                            }
                                        }
                                        R(0) = rotl32(R(6), 3) & 0xFFFFFFF8u;
                                        R(3) = R(15) + R(0);
                                        STFS(R(3) + 1388, 3);
                                        STFS(R(3) + 1392, 3);
                                        gm_set_u8(R(4) + 26388, (uint8_t)R(22));
                                        break;
                                    }
                                }
                                R(6) = R(6) + 1;
                                ctx->ctr--;
                                if (!(ctx->ctr != 0)) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
            }
            LFS(0, R(20) + 172);
            STFS(R(16) + 26896, 0);
            LFS(0, R(20) + 176);
            STFS(R(16) + 26900, 0);
            LFS(0, R(20) + 180);
            STFS(R(16) + 26904, 0);
        }
        NV_R(21, R(21) + 1);
        NV_R(17, R(17) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(21), 4);
        NV_R(18, R(18) + 7);
        NV_R(19, R(19) + 20);
        NV_R(16, R(16) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(15, R(24) + 96);
    NV_R(18, 0);
    LFS(16, R(24) + 72);
    NV_R(22, 0);
    { uint32_t ea_ = (R(24) + 128); FU(14) = ld64(base, ea_); }
    NV_R(25, 0x80430000u);
    NV_R(29, 19);
    NV_R(28, 16);
    NV_R(27, 13);
    NV_R(26, 10);
    NV_R(31, 0);
    NV_R(30, 1);
    NV_R(14, 500);
    for (;;) {
        R(3) = R(18) + 0x90000u;
        R(4) = gm_u32(R(25) - 25136);
        R(0) = R(3) + 2104;
        R(0) = gm_u8(R(4) + R(0));
        if (CMPS(R(0), 0) != 0) {
            NV_R(19, 0);
            NV_R(17, 0);
            for (;;) {
                R(4) = gm_u32(R(25) - 25136);
                R(3) = R(4) + 0x90000u;
                R(0) = R(3) + 2304;
                R(0) = gm_u8(R(18) + R(0));
                if (CMPS(R(17), R(0)) >= 0) break;
                GM_LOOP();
                NV_R(16, 0);
                ctx->ctr = R(14);
                for (;;) {
                    NV_R(20, R(15) + R(16));
                    R(0) = gm_u8(R(20) + 26388);
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = R(22) + R(4);
                        R(3) = R(3) + 0x90000u;
                        R(0) = ((int32_t)R(16) * 12);
                        LFS(0, R(3) + 1304);
                        LFS(1, R(3) + 504);
                        NV_R(21, R(15) + R(0));
                        STFS(R(21) + 19388, 1);
                        STFS(R(21) + 19392, 0);
                        STFS(R(21) + 19396, 16);
                        R(4) = gm_u32(R(25) - 25136);
                        R(3) = R(4) + 0x90000u;
                        R(0) = R(3) + 2104;
                        R(0) = gm_u8(R(18) + R(0));
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                        int skip_4 = 0;
                        int skip_5 = 0;
                        int skip_6 = 0;
                        int skip_7 = 0;
                        int skip_8 = 0;
                        int skip_9 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            if (CMPS(R(0), 2) == 0) {
                                skip_4 = 1;
                            }
                            if (!skip_4) {
                                if (CMPS(R(0), 10) == 0) {
                                    skip_6 = 1;
                                }
                                if (!skip_6) {
                                    if (CMPS(R(0), 11) == 0) {
                                        skip_7 = 1;
                                    }
                                    if (!skip_7) {
                                        if (CMPS(R(0), 12) == 0) {
                                            skip_8 = 1;
                                        }
                                        if (!skip_8) {
                                            if (CMPS(R(0), 13) == 0) {
                                                skip_9 = 1;
                                            }
                                            if (!skip_9) {
                                                skip_5 = 1;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        int skip_10 = 0;
                        if (!skip_9) {
                            if (!skip_8) {
                                if (!skip_7) {
                                    if (!skip_6) {
                                        if (!skip_5) {
                                            if (!skip_4) {
                                                LFS(2, R(24) + 116);
                                                skip_10 = 1;
                                            }
                                            if (!skip_10) {
                                                LFS(2, R(24) + 112);
                                                skip_10 = 1;
                                            }
                                        }
                                        if (!skip_10) {
                                            LFS(2, R(24) + 108);
                                            skip_10 = 1;
                                        }
                                    }
                                    if (!skip_10) {
                                        R(3) = R(22) + R(4);
                                        LFS(1, R(24) + 120);
                                        R(3) = R(3) + 0x90000u;
                                        LFS(0, R(3) + 1304);
                                        LFS(18, R(3) + 504);
                                        FS(17, F(15) + F(0));
                                        BL(0x809D3024u, fn_800B2F60);
                                        FS(0, F(18) + F(1));
                                        R(0) = rotl32(R(16), 2) & 0xFFFFFFFCu;
                                        R(3) = R(15) + R(0);
                                        LFS(2, R(24) + 124);
                                        STFS(R(21) + 19388, 0);
                                        STFS(R(21) + 19392, 17);
                                        STFS(R(21) + 19396, 16);
                                        gm_set_u32(R(3) + 15388, R(26));
                                        skip_10 = 1;
                                    }
                                }
                                if (!skip_10) {
                                    R(3) = R(22) + R(4);
                                    LFS(1, R(24) + 120);
                                    R(3) = R(3) + 0x90000u;
                                    LFS(0, R(3) + 1304);
                                    LFS(18, R(3) + 504);
                                    FS(17, F(0) - F(15));
                                    BL(0x809D3064u, fn_800B2F60);
                                    FS(0, F(18) + F(1));
                                    R(0) = rotl32(R(16), 2) & 0xFFFFFFFCu;
                                    R(3) = R(15) + R(0);
                                    LFS(2, R(24) + 124);
                                    STFS(R(21) + 19388, 0);
                                    STFS(R(21) + 19392, 17);
                                    STFS(R(21) + 19396, 16);
                                    gm_set_u32(R(3) + 15388, R(27));
                                    skip_10 = 1;
                                }
                            }
                            if (!skip_10) {
                                R(0) = R(3) + 1304;
                                LFS(1, R(24) + 120);
                                LFS(17, R(22) + R(0));
                                BL(0x809D3098u, fn_800B2F60);
                                R(4) = gm_u32(R(25) - 25136);
                                R(0) = rotl32(R(16), 2) & 0xFFFFFFFCu;
                                R(3) = R(15) + R(0);
                                FS(1, F(17) + F(1));
                                R(4) = R(4) + 0x90000u;
                                LFS(2, R(24) + 124);
                                R(0) = R(4) + 504;
                                LFS(0, R(22) + R(0));
                                FS(0, F(15) + F(0));
                                STFS(R(21) + 19388, 0);
                                STFS(R(21) + 19392, 1);
                                STFS(R(21) + 19396, 16);
                                gm_set_u32(R(3) + 15388, R(28));
                                skip_10 = 1;
                            }
                        }
                        if (!skip_10) {
                            R(0) = R(3) + 1304;
                            LFS(1, R(24) + 120);
                            LFS(17, R(22) + R(0));
                            BL(0x809D30E0u, fn_800B2F60);
                            R(4) = gm_u32(R(25) - 25136);
                            R(0) = rotl32(R(16), 2) & 0xFFFFFFFCu;
                            R(3) = R(15) + R(0);
                            FS(1, F(17) + F(1));
                            R(4) = R(4) + 0x90000u;
                            LFS(2, R(24) + 124);
                            R(0) = R(4) + 504;
                            LFS(0, R(22) + R(0));
                            F(0) = F(0) - F(14);
                            F(0) = frsp(F(0));
                            STFS(R(21) + 19388, 0);
                            STFS(R(21) + 19392, 1);
                            STFS(R(21) + 19396, 16);
                            gm_set_u32(R(3) + 15388, R(29));
                        }
                        R(0) = rotl32(R(16), 3) & 0xFFFFFFF8u;
                        R(3) = R(15) + R(0);
                        STFS(R(3) + 1388, 2);
                        STFS(R(3) + 1392, 2);
                        gm_set_u8(R(20) + 26388, (uint8_t)R(30));
                        R(0) = gm_u32(R(25) - 25136);
                        R(3) = R(18) + R(0);
                        R(4) = R(3) + 0x90000u;
                        R(3) = gm_u8(R(4) + 2304);
                        R(0) = R(3) - 1;
                        if (CMPS(R(17), R(0)) < 0) break;
                        gm_set_u8(R(4) + 2104, (uint8_t)R(31));
                        NV_R(19, 1);
                        break;
                    }
                    NV_R(16, R(16) + 1);
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
                if (CMPS(R(19), 0) != 0) break;
                NV_R(17, R(17) + 1);
            }
        }
        NV_R(18, R(18) + 1);
        NV_R(22, R(22) + 4);
        if (CMPS(R(18), 200) >= 0) break;
        GM_LOOP();
    }
    LFS(0, R(24) + 176);
    NV_R(25, R(15));
    { uint32_t ea_ = sp + 264; st64(base, ea_, FU(0)); }
    NV_R(26, R(15));
    LFS(0, R(24) + 180);
    NV_R(27, R(15));
    { uint32_t ea_ = sp + 272; st64(base, ea_, FU(0)); }
    NV_R(29, R(15));
    LFS(0, R(24) + 184);
    NV_R(28, R(15) + 19388);
    LFS(29, R(24) + 104);
    NV_R(30, R(15) + 11388);
    LFS(30, R(24) + 96);
    NV_R(31, sp + 16);
    LFS(23, R(24) + 140);
    NV_R(18, sp + 14);
    LFS(24, R(24) + 148);
    NV_R(19, sp + 12);
    LFS(25, R(24) + 152);
    NV_R(20, sp + 10);
    LFS(26, R(24) + 156);
    NV_R(21, sp + 8);
    LFS(27, R(24) + 164);
    NV_R(16, 0);
    LFS(28, R(24) + 160);
    NV_R(17, 0);
    LFS(31, R(24) + 168);
    LFS(15, R(24) + 136);
    LFS(16, R(24) + 172);
    { uint32_t ea_ = (R(24) + 208); FU(17) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 280; st64(base, ea_, FU(0)); }
    LFS(18, R(24) + 196);
    LFS(19, R(24) + 200);
    LFS(20, R(24) + 108);
    for (;;) {
        LFS(0, R(25) + 1388);
        R(0) = gm_u32(R(26) + 15388);
        FS(21, F(0) * F(15));
        LFS(22, R(24) + 96);
        if (CMPU(R(0), 0x15u) <= 0) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = EBC_DATA_F4BC;
            R(3) = gm_u32(R(3) + R(0));
            ctx->ctr = R(3);
            switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
            case 0x809D3248u: {
                R(3) = R(15) + R(16);
                R(0) = gm_u8(R(3) + 26388);
                if (CMPS(R(0), 0) == 0) break;
                LFS(1, R(24) + 144);
                BL(0x809D3260u, fn_800B2F10);
                FS(0, F(23) + F(1));
                R(3) = 0x10000u;
                STFS(R(26) + 17388, 0);
                BL(0x809D3270u, rndInt__8dGameComFUl_800B2EE0);
                st16(base, (R(27) + 25388), R(3));
                R(0) = gm_u32(R(15) + 26944);
                gm_set_u32(sp + 36, R(0));
                R(0) = gm_u8(sp + 36);
                gm_set_u8(R(26) + 11388, (uint8_t)R(0));
                R(0) = gm_u8(sp + 37);
                gm_set_u8(R(26) + 11389, (uint8_t)R(0));
                R(0) = gm_u8(sp + 38);
                gm_set_u8(R(26) + 11390, (uint8_t)R(0));
                R(0) = gm_u8(sp + 39);
                gm_set_u8(R(26) + 11391, (uint8_t)R(0));
                R(0) = gm_u32(R(15) + 26948);
                gm_set_u32(sp + 32, R(0));
                R(0) = gm_u8(sp + 32);
                gm_set_u8(R(26) + 13388, (uint8_t)R(0));
                R(0) = gm_u8(sp + 33);
                gm_set_u8(R(26) + 13389, (uint8_t)R(0));
                R(0) = gm_u8(sp + 34);
                gm_set_u8(R(26) + 13390, (uint8_t)R(0));
                R(0) = gm_u8(sp + 35);
                gm_set_u8(R(26) + 13391, (uint8_t)R(0));
                R(3) = gm_u32(R(26) + 15388);
                R(0) = R(3) + 1;
                gm_set_u32(R(26) + 15388, R(0));
            }
            case 0x809D32D0u: {
                LFS(0, R(28) + 0);
                R(3) = sp + 18;
                STFS(sp + 88, 0);
                LFS(0, R(28) + 4);
                STFS(sp + 92, 0);
                LFS(0, R(28) + 8);
                STFS(sp + 96, 0);
                NV_R(14, (int16_t)ld16(base, (R(27) + 25388)));
                st16(base, sp + 18, R(14));
                { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(24) * F(0));
                BL(0x809D3300u, hle_SinFIdx__Q24nw4r4mathFf);
                LFS(0, R(26) + 17388);
                FS(1, F(25) * F(1));
                R(3) = gm_u32(sp + 288);
                FS(0, F(26) * F(0));
                FS(4, F(21) * F(1));
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 248; st64(base, ea_, FU(0)); }
                R(0) = gm_u32(sp + 252);
                NV_R(14, R(14) + R(0));
                st16(base, (R(27) + 25388), R(14));
                LFS(3, R(26) + 17388);
                LFS(0, sp + 92);
                FS(1, F(21) * F(3));
                LFS(2, sp + 88);
                FS(3, F(4) * F(3));
                LFS(4, sp + 96);
                FS(1, F(27) * F(1));
                FS(2, F(2) + F(3));
                FS(1, F(28) + F(1));
                STFS(sp + 88, 2);
                FS(0, F(0) + F(1));
                STFS(sp + 92, 0);
                STFS(R(29) + 19388, 2);
                STFS(R(29) + 19392, 0);
                STFS(R(29) + 19396, 4);
                R(0) = gm_u8(R(3) + 4620);
                cr_cmp_u(ctx, 0, R(0), 0x6u);
                int skip_12 = 0;
                if (!CR_BIT(ctx, 2)) {
                    skip_12 = 1;
                }
                int skip_14 = 0;
                if (!skip_12) {
                    R(0) = gm_u8(R(3) + 4621);
                    if (CMPU(R(0), 0x1u) != 0) {
                        skip_12 = 1;
                    }
                    if (!skip_12) {
                        R(0) = gm_u8(R(3) + 4622);
                        if (CMPS(R(0), 0) != 0) {
                            skip_12 = 1;
                        }
                        if (!skip_12) {
                            LFS(1, sp + 88);
                            R(4) = sp + 48;
                            LFS(2, sp + 92);
                            R(3) = 0;
                            BL(0x809D339Cu, checkWater__5dBc_cFffUcPf_80075270);
                            R(0) = R(3) & 0xFFu;
                            if (CMPU(R(0), 0x2u) == 0) {
                                R(3) = sp + 56;
                                BL(0x809D33B0u, getAirWaterHitPos__5dBc_cFP7mVec2_c_80075750);
                                LFS(2, sp + 56);
                                R(3) = sp + 64;
                                LFS(1, sp + 60);
                                R(4) = sp + 88;
                                LFS(0, sp + 96);
                                STFS(sp + 64, 2);
                                STFS(sp + 68, 1);
                                STFS(sp + 72, 0);
                                BL(0x809D33D4u, fn_801C1650);
                                BL(0x809D33D8u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                FS(1, F(29) / F(1));
                                cr_fcmp(ctx, 0, F(1), F(30));
                                if (CR_BIT(ctx, 1)) {
                                    FU(1) = FU(30);
                                }
                                FS(0, F(1) * F(1));
                                FS(0, F(1) * F(0));
                                FS(22, F(30) - F(0));
                                skip_14 = 1;
                            }
                            if (!skip_14) {
                                LFS(0, sp + 92);
                                STFS(sp + 48, 0);
                                skip_14 = 1;
                            }
                        }
                    }
                }
                if (!skip_14) {
                    LFS(1, sp + 92);
                    LFS(0, R(23) + 68);
                    LFS(3, R(23) + 60);
                    FS(2, F(1) - F(31));
                    FS(0, F(3) - F(0));
                    cr_fcmp(ctx, 0, F(2), F(0));
                    if (CR_BIT(ctx, 1)) {
                        LFS(1, sp + 88);
                        R(4) = sp + 48;
                        R(3) = 0;
                        BL(0x809D3430u, checkWater__5dBc_cFffUcPf_80075270);
                        skip_14 = 1;
                    }
                    if (!skip_14) {
                        FU(2) = FU(1);
                        LFS(1, sp + 88);
                        R(4) = sp + 48;
                        R(3) = 0;
                        BL(0x809D3448u, checkWater__5dBc_cFffUcPf_80075270);
                    }
                }
                R(0) = (int16_t)R(14);
                NV_R(14, rotl32(R(0), 2) & 0xFFFFFFFCu);
                st16(base, sp + 16, R(14));
                { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(24) * F(0));
                BL(0x809D3460u, hle_SinFIdx__Q24nw4r4mathFf);
                st16(base, sp + 14, R(14));
                FU(21) = FU(1);
                { uint32_t ea_ = (R(18) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(24) * F(0));
                BL(0x809D3474u, hle_CosFIdx__Q24nw4r4mathFf);
                LFS(5, R(25) + 1388);
                LFS(3, R(25) + 1392);
                FS(0, F(15) * F(5));
                LFS(4, R(26) + 17388);
                FS(2, F(15) * F(3));
                FS(0, F(4) * F(0));
                FS(2, F(4) * F(2));
                FS(0, F(21) * F(0));
                FS(1, F(1) * F(2));
                FS(0, F(5) + F(0));
                FS(1, F(3) + F(1));
                FS(0, F(22) * F(0));
                FS(1, F(22) * F(1));
                STFS(R(25) + 5388, 0);
                STFS(R(25) + 5392, 1);
                LFS(0, R(23) + 60);
                LFS(1, sp + 92);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 1)) {
                    LFS(0, sp + 48);
                    FS(0, F(0) - F(20));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) break;
                }
                R(3) = gm_u32(R(26) + 15388);
                R(0) = R(3) + 1;
                gm_set_u32(R(26) + 15388, R(0));
                break;
            }
            case 0x809D34E0u: {
                R(3) = R(15) + R(16);
                gm_set_u8(R(3) + 26388, (uint8_t)R(17));
                gm_set_u32(R(26) + 15388, R(17));
                break;
            }
            case 0x809D34F0u: {
                LFS(1, R(24) + 160);
                BL(0x809D34F8u, fn_800B2F10);
                FS(0, F(16) + F(1));
                R(3) = 0x10000u;
                STFS(R(26) + 17388, 0);
                BL(0x809D3508u, rndInt__8dGameComFUl_800B2EE0);
                st16(base, (R(27) + 25388), R(3));
                R(0) = 28;
                gm_set_u32(R(26) + 9388, R(0));
                R(0) = gm_u32(R(15) + 26944);
                gm_set_u32(sp + 28, R(0));
                R(0) = gm_u8(sp + 28);
                gm_set_u8(R(26) + 11388, (uint8_t)R(0));
                R(0) = gm_u8(sp + 29);
                gm_set_u8(R(26) + 11389, (uint8_t)R(0));
                R(0) = gm_u8(sp + 30);
                gm_set_u8(R(26) + 11390, (uint8_t)R(0));
                R(0) = gm_u8(sp + 31);
                gm_set_u8(R(26) + 11391, (uint8_t)R(0));
                R(0) = gm_u32(R(15) + 26948);
                gm_set_u32(sp + 24, R(0));
                R(0) = gm_u8(sp + 24);
                gm_set_u8(R(26) + 13388, (uint8_t)R(0));
                R(0) = gm_u8(sp + 25);
                gm_set_u8(R(26) + 13389, (uint8_t)R(0));
                R(0) = gm_u8(sp + 26);
                gm_set_u8(R(26) + 13390, (uint8_t)R(0));
                R(0) = gm_u8(sp + 27);
                gm_set_u8(R(26) + 13391, (uint8_t)R(0));
                R(3) = gm_u32(R(26) + 15388);
                R(0) = R(3) + 1;
                gm_set_u32(R(26) + 15388, R(0));
            }
            case 0x809D3570u: {
                R(3) = gm_u8(R(30) + 3);
                R(0) = 0x43300000u;
                gm_set_u32(sp + 248, R(0));
                R(5) = gm_u8(R(30) + 0);
                gm_set_u32(sp + 252, R(3));
                R(4) = gm_u8(R(30) + 1);
                { uint32_t ea_ = sp + 248; FU(0) = ld64(base, ea_); }
                R(0) = gm_u8(R(30) + 2);
                FS(1, F(0) - F(17));
                NV_R(14, gm_u32(R(26) + 9388));
                LFS(0, R(28) + 0);
                STFS(sp + 88, 0);
                { uint32_t ea_ = sp + 264; FU(0) = ld64(base, ea_); }
                gm_set_u8(sp + 44, (uint8_t)R(5));
                FS(22, F(1) / F(0));
                LFS(0, R(28) + 4);
                STFS(sp + 92, 0);
                LFS(0, R(28) + 8);
                STFS(sp + 96, 0);
                NV_R(22, (int16_t)ld16(base, (R(27) + 25388)));
                st16(base, sp + 12, R(22));
                gm_set_u8(sp + 45, (uint8_t)R(4));
                gm_set_u8(sp + 46, (uint8_t)R(0));
                gm_set_u8(sp + 47, (uint8_t)R(3));
                { uint32_t ea_ = (R(19) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(24) * F(0));
                BL(0x809D35DCu, hle_SinFIdx__Q24nw4r4mathFf);
                { uint32_t ea_ = sp + 272; FU(0) = ld64(base, ea_); }
                cr_cmp_s(ctx, 0, (int32_t)R(14), 0);
                LFS(2, R(26) + 17388);
                FS(1, F(0) * F(1));
                { uint32_t ea_ = sp + 280; FU(0) = ld64(base, ea_); }
                FS(0, F(0) * F(2));
                FS(1, F(21) * F(1));
                FU(0) = fctiw_bits(F(0), 1);
                FS(14, F(1) * F(2));
                { uint32_t ea_ = sp + 256; st64(base, ea_, FU(0)); }
                R(0) = gm_u32(sp + 260);
                NV_R(22, R(22) + R(0));
                st16(base, (R(27) + 25388), R(22));
                LFS(0, R(26) + 17388);
                STFS(sp + 40, 0);
                if (!CR_BIT(ctx, 1)) {
                    LFS(1, R(24) + 72);
                    R(3) = sp + 40;
                    LFS(2, R(24) + 136);
                    LFS(3, R(24) + 188);
                    LFS(4, R(24) + 192);
                    BL(0x809D3634u, hle_fn_8015F140);
                }
                LFS(0, sp + 40);
                STFS(R(26) + 17388, 0);
                R(0) = gm_u32(R(26) + 15388);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
                int skip_16 = 0;
                if (CR_BIT(ctx, 2)) {
                    LFS(3, R(26) + 17388);
                    LFS(2, sp + 88);
                    FS(1, F(21) * F(3));
                    LFS(0, sp + 92);
                    FS(3, F(14) * F(3));
                    FS(1, F(18) * F(1));
                    FS(2, F(2) + F(3));
                    FS(0, F(0) + F(1));
                    STFS(sp + 88, 2);
                    STFS(sp + 92, 0);
                    skip_16 = 1;
                }
                if (!skip_16) {
                    if (CMPS(R(0), 14) == 0) {
                        LFS(3, R(26) + 17388);
                        LFS(2, sp + 88);
                        FS(1, F(21) * F(3));
                        LFS(0, sp + 92);
                        FS(3, F(14) * F(3));
                        FS(1, F(18) * F(1));
                        FS(2, F(2) + F(3));
                        FS(0, F(0) - F(1));
                        STFS(sp + 88, 2);
                        STFS(sp + 92, 0);
                        skip_16 = 1;
                    }
                    if (!skip_16) {
                        if (CMPS(R(0), 17) == 0) {
                            LFS(2, R(26) + 17388);
                            LFS(0, sp + 40);
                            FS(4, F(21) * F(2));
                            LFS(1, sp + 92);
                            FS(2, F(14) * F(2));
                            LFS(3, sp + 88);
                            FS(0, F(30) - F(0));
                            FS(4, F(18) * F(4));
                            FS(1, F(1) + F(2));
                            FS(0, F(19) * F(0));
                            FS(2, F(3) + F(4));
                            FS(0, F(1) + F(0));
                            STFS(sp + 88, 2);
                            STFS(sp + 92, 0);
                            skip_16 = 1;
                        }
                        if (!skip_16) {
                            if (CMPS(R(0), 20) == 0) {
                                LFS(2, R(26) + 17388);
                                LFS(0, sp + 40);
                                FS(4, F(21) * F(2));
                                LFS(1, sp + 92);
                                FS(2, F(14) * F(2));
                                LFS(3, sp + 88);
                                FS(0, F(30) - F(0));
                                FS(4, F(18) * F(4));
                                FS(1, F(1) + F(2));
                                FS(0, F(19) * F(0));
                                FS(2, F(3) - F(4));
                                FS(0, F(1) + F(0));
                                STFS(sp + 88, 2);
                                STFS(sp + 92, 0);
                            }
                        }
                    }
                }
                LFS(2, sp + 96);
                R(0) = (int16_t)R(22);
                LFS(1, sp + 92);
                NV_R(22, rotl32(R(0), 2) & 0xFFFFFFFCu);
                LFS(0, sp + 88);
                STFS(R(29) + 19388, 0);
                STFS(R(29) + 19392, 1);
                STFS(R(29) + 19396, 2);
                st16(base, sp + 10, R(22));
                { uint32_t ea_ = (R(20) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(24) * F(0));
                BL(0x809D375Cu, hle_SinFIdx__Q24nw4r4mathFf);
                st16(base, sp + 8, R(22));
                FU(21) = FU(1);
                { uint32_t ea_ = (R(21) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(24) * F(0));
                BL(0x809D3770u, hle_CosFIdx__Q24nw4r4mathFf);
                LFS(5, R(25) + 1388);
                LFS(3, R(25) + 1392);
                FS(0, F(28) * F(5));
                LFS(4, R(26) + 17388);
                FS(2, F(28) * F(3));
                FS(0, F(4) * F(0));
                FS(2, F(4) * F(2));
                FS(0, F(21) * F(0));
                FS(1, F(1) * F(2));
                FS(0, F(5) + F(0));
                FS(1, F(3) + F(1));
                FS(0, F(22) * F(0));
                FS(1, F(22) * F(1));
                STFS(R(25) + 5388, 0);
                STFS(R(25) + 5392, 1);
                LFS(1, sp + 92);
                LFS(0, R(23) + 68);
                LFS(3, R(23) + 60);
                FS(2, F(1) - F(31));
                FS(0, F(3) - F(0));
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(1, sp + 88);
                    R(4) = sp + 48;
                    R(3) = 0;
                    BL(0x809D37D8u, checkWater__5dBc_cFffUcPf_80075270);
                } else {
                    FU(2) = FU(1);
                    LFS(1, sp + 88);
                    R(4) = sp + 48;
                    R(3) = 0;
                    BL(0x809D37F0u, checkWater__5dBc_cFffUcPf_80075270);
                }
                LFS(0, R(23) + 60);
                LFS(1, sp + 92);
                cr_fcmp(ctx, 0, F(1), F(0));
                int skip_3 = 0;
                if (!CR_BIT(ctx, 1)) {
                    LFS(0, sp + 48);
                    FS(0, F(0) - F(20));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) skip_3 = 1;
                }
                if (!skip_3) {
                    R(3) = gm_u32(R(26) + 15388);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(26) + 15388, R(0));
                    break;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(14), 0);
                int skip_18 = 0;
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u8(sp + 47);
                    if (CMPU(R(3), 0x19u) > 0) {
                        R(0) = R(3) - 25;
                        gm_set_u8(sp + 47, (uint8_t)R(0));
                    } else {
                        gm_set_u8(sp + 47, (uint8_t)R(17));
                    }
                    R(0) = gm_u32(sp + 44);
                    gm_set_u32(sp + 20, R(0));
                    R(0) = gm_u8(sp + 47);
                    R(3) = gm_u8(sp + 20);
                    gm_set_u8(R(26) + 11388, (uint8_t)R(3));
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    R(0) = gm_u8(sp + 21);
                    gm_set_u8(R(26) + 11389, (uint8_t)R(0));
                    R(0) = gm_u8(sp + 22);
                    gm_set_u8(R(26) + 11390, (uint8_t)R(0));
                    R(0) = gm_u8(sp + 23);
                    gm_set_u8(R(26) + 11391, (uint8_t)R(0));
                    if (!CR_BIT(ctx, 2)) {
                        skip_18 = 1;
                    }
                    if (!skip_18) {
                        R(3) = gm_u32(R(26) + 15388);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(26) + 15388, R(0));
                        skip_18 = 1;
                    }
                }
                if (!skip_18) {
                    NV_R(14, R(14) - 1);
                }
                gm_set_u32(R(26) + 9388, R(14));
                break;
            }
            case 0x809D3894u: {
                R(3) = R(15) + R(16);
                gm_set_u8(R(3) + 26388, (uint8_t)R(17));
                gm_set_u32(R(26) + 15388, R(17));
            }
            case 0x809D38A0u: {
                break;
            }
            default: ppc_call_indirect(ctx, base, ctx->ctr); return;
            }
        }
        NV_R(16, R(16) + 1);
        NV_R(26, R(26) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(16), 500);
        NV_R(27, R(27) + 2);
        NV_R(28, R(28) + 12);
        NV_R(29, R(29) + 12);
        NV_R(30, R(30) + 4);
        NV_R(25, R(25) + 8);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(24) + 72);
    R(3) = R(15) + 124;
    LFS(3, R(24) + 204);
    FU(2) = FU(1);
    BL(0x809D38D8u, PSMTXTrans_801C0BD0);
    R(3) = R(15) + 1348;
    R(4) = R(15) + 124;
    BL(0x809D38E4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = 1;
    R(11) = sp + 368;
}

/* 0x809D3990: daEnBubbleControl_c::draw (vtable 0x80ADF518 + 0x2C) */
static void ebc_draw(GM_CTX) {
    I2_FN(0x809D3990u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D39ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809D39C0: daEnBubbleControl_c::doDelete (vtable 0x80ADF518 + 0x14) */
static void ebc_doDelete(GM_CTX) {
    I2_FN(0x809D39C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809D39D8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D39F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D3A10: the m3d::scnLeaf_c member's getType (vtable 0x80ADF7D8 + 0xC) (by use) */
static void ebc_m3d_scnLeaf_getType_3a10(GM_CTX) {
    R(3) = 2;
}

/* 0x809D3A20: daEnBubbleControl_c::dtor (vtable 0x80ADF518 + 0x48) */
static void ebc_dtor(GM_CTX) {
    I2_FN(0x809D3A20u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    NV_R(31, 0x809A0000u);
    R(5) = 12;
    R(4) = R(31) + 12000;
    R(6) = 4;
    R(3) = R(3) + 26896;
    BL(0x809D3A64u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(28); R(30) = a_ + 0x544u; ctx->xer_ca = R(30) < a_; }
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 18040;
        R(4) = R(31) + 12000;
        R(5) = 12;
        R(6) = 500;
        BL(0x809D3A80u, __destroy_arr_802DCA98);
        NV_R(31, 0x809C0000u);
        R(3) = R(30) + 12040;
        R(4) = R(31) + 22464;
        R(5) = 4;
        R(6) = 500;
        BL(0x809D3A98u, __destroy_arr_802DCA98);
        R(3) = R(30) + 10040;
        R(4) = R(31) + 22464;
        R(5) = 4;
        R(6) = 500;
        BL(0x809D3AACu, __destroy_arr_802DCA98);
        NV_R(31, 0x809A0000u);
        R(3) = R(30) + 4040;
        R(4) = R(31) + 12064;
        R(5) = 8;
        R(6) = 500;
        BL(0x809D3AC4u, __destroy_arr_802DCA98);
        R(3) = R(30) + 40;
        R(4) = R(31) + 12064;
        R(5) = 8;
        R(6) = 500;
        BL(0x809D3AD8u, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x809D3AF0u, hle___dt__Q23m3d9scnLeaf_cFv);
            }
        }
    }
    R(3) = R(28) + 1316;
    R(4) = -1;
    BL(0x809D3AFCu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x809D3B08u, hle___dt__5dEn_cFv);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x809D3B18u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x809D3B40: a tail call to fn_80009BD0 (no StateID or vtable here refers to it) (by use) */
static void ebc_thunk_d3b40(GM_CTX) {
    fn_80009BD0(ctx, base); return;
}

/* 0x809D3B50: a tail call to fn_80009BD0 (no StateID or vtable here refers to it) (by use) */
static void ebc_thunk_d3b50(GM_CTX) {
    fn_80009BD0(ctx, base); return;
}

/* 0x809D3B60: (empty; no StateID or vtable here refers to it) (by use) */
static void ebc_noop_d3b60(GM_CTX) {
    return;
}

/* 0x809D3B70: (empty; no StateID or vtable here refers to it) (by use) */
static void ebc_noop_d3b70(GM_CTX) {
    return;
}

/* 0x809D3B80: the profile's build (EN_CANNON_BULLET): new daEnCannonBullet_c, its constructor inlined (the vtable 0x80ADF828) */
static void ecb_build(GM_CTX) {
    I2_FN(0x809D3B80u);
    R(3) = 1464;
    BL(0x809D3B98u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809D3BA8u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = ECB_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809D3BBCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809D3BCCu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x809D3BF0: daEnCannonBullet_c::create (vtable 0x80ADF828 + 0x8) */
static void ecb_create(GM_CTX) {
    I2_FN(0x809D3BF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, ECB_RO_EAC8);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(7) = R(0) & 0xFu;
    R(6) = rotl32(R(0), 28) & 0xFu;
    R(5) = rotl32(R(0), 12) & 0x1u;
    R(4) = rotl32(R(0), 11) & 0x1u;
    R(0) = rotl32(R(0), 24) & 0xFu;
    gm_set_u32(R(3) + 1440, R(7));
    gm_set_u32(R(3) + 1444, R(6));
    gm_set_u32(R(3) + 1448, R(5));
    gm_set_u32(R(3) + 1452, R(4));
    gm_set_u32(R(3) + 1456, R(0));
    BL(0x809D3C40u, hle_fn_3_312D0);
    R(0) = gm_u32(R(31) + 1440);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u32(R(31) + 1444);
        R(3) = R(30) + 152;
        LFS(0, R(30) + 192);
        R(5) = R(30) + 120;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(30) + 188);
        LFS(3, R(3) + R(0));
        R(4) = R(31);
        LFS(4, R(30) + 184);
        R(3) = R(31) + 328;
        LFS(2, R(5) + R(0));
        R(5) = R(30) + 84;
        FS(3, F(4) * F(3));
        STFS(R(31) + AC_SPEED_Z, 1);
        FS(1, F(4) * F(2));
        STFS(R(31) + AC_SPEED_Y, 3);
        STFS(R(31) + AC_SPEED_X, 1);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
        BL(0x809D3CA0u, hle_ActivePhysics_InitWithStruct);
        LFS(2, R(30) + 196);
        R(3) = R(30) + 32;
        LFS(1, R(31) + AC_SCALE_X);
        R(0) = 0;
        LFS(0, R(31) + AC_SCALE_Y);
        LFS(3, R(30) + 188);
        FS(1, F(2) * F(1));
        FS(0, F(2) * F(0));
        LFS(5, R(3) + 4);
        LFS(6, R(30) + 32);
        LFS(2, R(3) + 12);
        LFS(4, R(3) + 8);
        STFS(R(31) + 1412, 3);
        STFS(R(31) + 1416, 3);
        STFS(R(31) + 1420, 1);
        STFS(R(31) + 1424, 0);
        STFS(R(31) + 356, 3);
        STFS(R(31) + 360, 3);
        STFS(R(31) + 364, 1);
        STFS(R(31) + 368, 0);
        STFS(R(31) + 800, 6);
        STFS(R(31) + 804, 5);
        STFS(R(31) + 792, 4);
        STFS(R(31) + 796, 2);
        gm_set_u8(R(31) + 877, (uint8_t)R(0));
    } else {
        R(0) = gm_u32(R(31) + 1444);
        R(4) = R(30) + 152;
        LFS(0, R(30) + 200);
        R(3) = R(30) + 120;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(30) + 188);
        LFS(3, R(4) + R(0));
        R(4) = R(31);
        LFS(2, R(3) + R(0));
        R(3) = R(31) + 328;
        STFS(R(31) + AC_SPEED_X, 2);
        R(5) = R(30) + 48;
        STFS(R(31) + AC_SPEED_Y, 3);
        STFS(R(31) + AC_SPEED_Z, 1);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
        BL(0x809D3D50u, hle_ActivePhysics_InitWithStruct);
        R(3) = R(30) + 16;
        LFS(3, R(30) + 16);
        LFS(2, R(3) + 4);
        LFS(0, R(3) + 12);
        LFS(1, R(3) + 8);
        STFS(R(31) + 800, 3);
        STFS(R(31) + 804, 2);
        STFS(R(31) + 792, 1);
        STFS(R(31) + 796, 0);
    }
    R(3) = R(31) + 328;
    BL(0x809D3D7Cu, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ECB_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x809D3D98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D3DACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D3DD0: daEnCannonBullet_c::execute (vtable 0x80ADF828 + 0x20) */
static void ecb_execute(GM_CTX) {
    I2_FN(0x809D3DD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809D3DF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809D3E00u, hle_fn_3_310A0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809D3E0Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D3E30: daEnCannonBullet_c::draw (vtable 0x80ADF828 + 0x2C) */
static void ecb_draw(GM_CTX) {
    I2_FN(0x809D3E30u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D3E4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809D3E60: daEnCannonBullet_c::doDelete (vtable 0x80ADF828 + 0x14) */
static void ecb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809D3E70: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ecb_calcModel_3e70(GM_CTX) {
    I2_FN(0x809D3E70u);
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
    BL(0x809D3EC4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809D3ED8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809D3EECu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809D3F00u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809D3F14u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809D3F20u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809D3F2Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809D3F38u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809D3F50: daEnCannonBullet_c::Normal_VsPlHitCheck (vtable 0x80ADF828 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ecb_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x809D3F50u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809D3F8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ECB_SID_MOVE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D3FA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = R(28) + 328;
    NV_R(31, 0);
    cr_cmp_u(ctx, 0, R(29), R(0));
    int skip_19 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_19 = 1;
    }
    int skip_20 = 0;
    if (!skip_19) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        R(6) = 0;
        BL(0x809D3FD8u, hle_usedForDeterminingStatePress_or_playerCollision);
        if (CMPS(R(3), 0) != 0) {
            if (CMPS(R(3), 2) == 0) {
                skip_20 = 1;
            }
            if (!skip_20) {
                R(0) = gm_u32(R(28) + 1440);
                if (CMPU(R(0), 0x1u) == 0) {
                    R(3) = 0x80AD0000u;
                    LFS(0, F_2);
                    STFS(R(28) + AC_SCALE_X, 0);
                    STFS(R(28) + AC_SCALE_Y, 0);
                    STFS(R(28) + AC_SCALE_Z, 0);
                }
                R(4) = gm_u32(R(30) + 4);
                LFS(0, R(28) + AC_SPEED_Y);
                R(3) = R(28);
                LFS(1, R(28) + AC_SPEED_X);
                R(5) = sp + 8;
                STFS(sp + 8, 1);
                R(6) = DEN_C_STATEID_DIEFUMI;
                R(7) = 1;
                STFS(sp + 12, 0);
                BL(0x809D4034u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
                skip_20 = 1;
            }
        }
        if (!skip_20) {
            NV_R(31, 1);
            skip_20 = 1;
        }
    }
    if (!skip_20) {
        NV_R(31, 1);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = gm_u32(R(30) + 4);
        R(4) = R(28);
        R(5) = 0;
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D4068u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809D4090: daEnCannonBullet_c::Normal_VsYoshiHitCheck (vtable 0x80ADF828 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ecb_Normal_VsYoshiHitCheck(GM_CTX) {
    hle_fn_3_31180(ctx, base); return;
}

/* 0x809D40A0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ecb_createModel_40a0(GM_CTX) {
    I2_FN(0x809D40A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809D40D4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80AE0000u);
    R(5) = ECB_DATA_F804;
    R(4) = R(31) - 2020;
    R(3) = R(3) + 4;
    BL(0x809D40F4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) - 2020;
    BL(0x809D4104u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809D4124u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x809D412Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x809D4134u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809D4150: daEnCannonBullet_c::initializeState_Move (its StateID's, sinit) */
static void ecb_initializeState_Move(GM_CTX) {
    LFS(2, R(3) + AC_POS_X);
    R(5) = 0x80430000u;
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1432, 1);
    R(0) = gm_u32(R(3) + 1440);
    STFS(R(3) + 1436, 0);
    LFS(1, R(3) + AC_POS_X);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(3) + 1428, 2);
    LFS(0, R(3) + AC_POS_Y);
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(2, R(4) + 56);
    FS(1, F(1) - F(2));
    STFS(R(3) + 1428, 1);
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(4) + 60);
    FS(0, F(1) - F(0));
    STFS(R(3) + 1432, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 20;
        st16(base, (R(3) + 1280), R(0));
        return;
    }
    R(0) = 8;
    st16(base, (R(3) + 1280), R(0));
}

/* 0x809D41C0: daEnCannonBullet_c::finalizeState_Move (its StateID's, sinit) */
static void ecb_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x809D41D0: daEnCannonBullet_c::executeState_Move (its StateID's, sinit) */
static void ecb_executeState_Move(GM_CTX) {
    R(0) = gm_u32(R(3) + 1440);
    R(5) = ECB_RO_EAC8;
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(2, R(3) + 220);
        LFS(1, R(5) + 204);
        LFS(0, R(5) + 184);
        FS(1, F(2) + F(1));
        STFS(R(3) + 220, 1);
        if (wm_fge(GM_PASS, 1, 0)) {
            STFS(R(3) + 220, 0);
        }
        LFS(3, R(3) + 220);
        LFS(0, R(5) + 196);
        LFS(1, R(3) + 1412);
        FS(2, F(0) * F(3));
        LFS(0, R(3) + 1416);
        STFS(R(3) + 224, 3);
        STFS(R(3) + 228, 3);
        STFS(R(3) + 1420, 2);
        STFS(R(3) + 1424, 2);
        STFS(R(3) + 356, 1);
        STFS(R(3) + 360, 0);
        STFS(R(3) + 364, 2);
        STFS(R(3) + 368, 2);
    }
    R(0) = gm_u32(R(3) + 1448);
    R(4) = (int16_t)ld16(base, (R(3) + 260));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(0) = R(4) + 1024;
    st16(base, (R(3) + 260), R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 1428);
        R(4) = 0x80430000u;
        LFS(0, R(3) + 232);
        FS(0, F(1) + F(0));
        STFS(R(3) + 1428, 0);
        R(4) = gm_u32(R(4) - 25088);
        LFS(1, R(4) + 56);
        FS(0, F(0) + F(1));
        STFS(R(3) + 172, 0);
    } else {
        LFS(1, R(3) + 172);
        LFS(0, R(3) + 232);
        FS(0, F(1) + F(0));
        STFS(R(3) + 172, 0);
    }
    R(0) = gm_u32(R(3) + 1452);
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(1, R(3) + 1432);
        R(4) = 0x80430000u;
        LFS(0, R(3) + 236);
        FS(0, F(1) - F(0));
        STFS(R(3) + 1432, 0);
        R(4) = gm_u32(R(4) - 25088);
        LFS(1, R(4) + 60);
        FS(0, F(1) - F(0));
        STFS(R(3) + 176, 0);
    } else {
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 236);
        FS(0, F(1) + F(0));
        STFS(R(3) + 176, 0);
    }
    R(0) = ld16(base, (R(3) + 1280));
    if (CMPS(R(0), 0) != 0) return;
    LFS(0, R(5) + 208);
    STFS(R(3) + 180, 0);
}

/* 0x809D42F0: daEnCannonBullet_c::hitCallback_Ice (vtable 0x80ADF828 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void ecb_hitCallback_Ice(GM_CTX) {
    I2_FN(0x809D42F0u);
    BL(0x809D4300u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x809D4320: daEnCannonBullet_c::hitCallback_Fire (vtable 0x80ADF828 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void ecb_hitCallback_Fire(GM_CTX) {
    I2_FN(0x809D4320u);
    BL(0x809D4330u, fn_80097E50);
    R(3) = 1;
}

/* 0x809D4350: daEnCannonBullet_c::dtor (vtable 0x80ADF828 + 0x48) */
static void ecb_dtor(GM_CTX) {
    I2_FN(0x809D4350u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1348;
        BL(0x809D4380u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809D438Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809D4398u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809D43A8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809D43D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ecb_sinit(GM_CTX) {
    I2_FN(0x809D43D0u);
    gptr sp = gm_frame_sp;
    R(7) = ECB_PROFILE;
    R(3) = R(7) + 688;
    R(6) = R(7) + 700;
    R(5) = R(7) + 712;
    R(4) = R(7) + 724;
    NV_R(29, 0x80B10000u);
    NV_R(30, gm_u32(R(7) + 688));
    R(10) = gm_u32(R(7) + 700);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 12336;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 712);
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
    BL(0x809D4454u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 12336;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, ECB_DATA_FAF0);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_809D44E0;
    R(9) = gm_u32(sp + 24);
    R(5) = ECB_BSS_3020;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 12336, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809D44C0u, __register_global_object_809A2E40);
}

/* 0x809D4660: the profile's build (EN_CASTLEDOOR): new daEnCastledoor_c, its constructor inlined (the vtable 0x80ADFB68) */
static void ec_build(GM_CTX) {
    I2_FN(0x809D4660u);
    R(3) = 1504;
    BL(0x809D4680u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809D4690u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = D_80303658;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809D46A4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809D46B4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x809D46C0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EC_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = EC_VTABLE;
        gm_set_u32(R(30) + 1488, R(31));
        gm_set_u32(R(30) + 96, R(3));
    }
    R(3) = R(30);
}

/* 0x809D4700: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi (by use) */
static void ec_createModel_4700(GM_CTX) {
    I2_FN(0x809D4700u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = EC_DATA_FB34;
    NV_R(30, 0x80AE0000u);
    NV_R(29, R(3));
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) - 1196;
    R(3) = R(6) + 4;
    BL(0x809D473Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) - 1196;
    BL(0x809D474Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809D4770u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809D4778u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) - 1196;
    BL(0x809D4784u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809D47A4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x809D47C0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ec_setAnim_47c0(GM_CTX) {
    I2_FN(0x809D47C0u);
    gptr sp = gm_frame_sp;
    R(4) = EC_DATA_FB54;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x809D47E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x809D4800u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, F_0_EBC4);
    R(4) = R(30) + 1412;
    BL(0x809D4814u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 5180);
    R(3) = R(30) + 1412;
    BL(0x809D4820u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x809D4840: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList */
static void ec_d4840(GM_CTX) {
    I2_FN(0x809D4840u);
    R(5) = EC_RO_EBA0;
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = R(3) + 328;
    BL(0x809D4868u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x809D4870u, hle_ActivePhysics_AddToList);
}

/* 0x809D4890: not read further (by use): no calls */
static void ec_d4890(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80430000u;
    LFS(1, F_128);
    R(5) = 0x80430000u;
    LFS(0, F_80);
    FS(0, F(1) + F(0));
    LFS(2, F_256);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(3) + 824, 2);
    STFS(R(3) + 828, 2);
    STFS(R(3) + 832, 0);
    STFS(R(3) + 836, 0);
}

/* 0x809D48E0: not read further (by use): calls setUpdateRate__Q23m3d6banm_cFf */
static void ec_d48e0(GM_CTX) {
    I2_FN(0x809D48E0u);
    R(4) = 0x80AD0000u;
    LFS(1, F_1_EBCC);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x809D4904u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u8(R(31) + 1464, (uint8_t)R(0));
}

/* 0x809D4920: not read further (by use): calls setUpdateRate__Q23m3d6banm_cFf */
static void ec_d4920(GM_CTX) {
    I2_FN(0x809D4920u);
    R(4) = 0x80AD0000u;
    LFS(1, F_1_EBCC);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x809D4944u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 3;
    gm_set_u8(R(31) + 1464, (uint8_t)R(0));
}

/* 0x809D4960: not read further (by use): calls setUpdateRate__Q23m3d6banm_cFf, setCurrentFrame__Q23m3d6fanm_cFf */
static void ec_d4960(GM_CTX) {
    I2_FN(0x809D4960u);
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0_EBC4);
    NV_R(30, R(3));
    R(3) = R(3) + 1412;
    BL(0x809D4988u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 5180);
    R(3) = R(30) + 1412;
    BL(0x809D4994u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x809D49B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ec_noop_d49b0(GM_CTX) {
    return;
}

/* 0x809D49C0: daEnCastledoor_c::ActorDrawCullCheck (vtable 0x80ADFB68 + 0x60) */
static void ec_ActorDrawCullCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x809D49D0: not read further (by use): no calls */
static void ec_d49d0(GM_CTX) {
    R(3) = 0;
}

/* 0x809D49E0: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80199390; fields + 0 */
static void ec_d49e0(GM_CTX) {
    I2_FN(0x809D49E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = R(3);
    NV_R(31, gm_u32(R(3) + 0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x809D4A10u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 656;
    R(7) = 0;
    BL(0x809D4A28u, fn_80199390);
}

/* 0x809D4A40: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ec_playSound_4a40(GM_CTX) {
    I2_FN(0x809D4A40u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x809D4A68u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 657;
    R(6) = 0;
    BL(0x809D4A7Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x809D4A90: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ec_playSound_4a90(GM_CTX) {
    I2_FN(0x809D4A90u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x809D4AB8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 655;
    R(6) = 0;
    BL(0x809D4ACCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x809D4AE0: not read further (by use): no calls; fields + 0 */
static void ec_d4ae0(GM_CTX) {
    I2_FN(0x809D4AE0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D4AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353090;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D4B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x809D4B30: daEnCastledoor_c::dtor (vtable 0x80ADFB68 + 0x48) */
static void ec_dtor(GM_CTX) {
    I2_FN(0x809D4B30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809D4B68u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x809D4B74u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x809D4B80u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809D4B8Cu, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809D4B9Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809D4BC0: the profile's build (EN_CHIKUWA_BLOCK): new daEnChikuwa_c, its constructor inlined (the vtable 0x80ADFE60) */
static void encb_build(GM_CTX) {
    I2_FN(0x809D4BC0u);
    R(3) = 1728;
    BL(0x809D4BDCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809D4BECu, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = ENCB_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809D4C00u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809D4C10u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1412, R(3));
        R(3) = R(30) + 1424;
        gm_set_u32(R(30) + 1416, R(31));
        gm_set_u32(R(30) + 1420, R(31));
        BL(0x809D4C2Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1412, R(3));
        R(3) = R(30) + 1460;
        gm_set_u32(R(30) + 1452, R(31));
        BL(0x809D4C44u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x809D4C60: daEnChikuwa_c::create (vtable 0x80ADFE60 + 0x8) */
static void encb_create(GM_CTX) {
    I2_FN(0x809D4C60u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENCB_RO_EBD0);
    NV_R(30, R(3));
    BL(0x809D4C84u, hle_fn_3_32230);
    LFS(1, R(30) + AC_POS_X);
    R(0) = 0;
    LFS(6, R(31) + 40);
    LFS(0, R(30) + AC_POS_Y);
    R(7) = FN_ENCB_D5150;
    FS(5, F(1) + F(6));
    LFS(1, R(31) + 48);
    LFS(2, R(30) + AC_POS_Z);
    R(4) = R(30);
    LFS(4, R(31) + 44);
    R(3) = R(30) + 1460;
    FS(3, F(0) - F(4));
    gm_set_u32(R(30) + 1456, R(0));
    LFS(0, R(31) + 52);
    R(5) = sp + 28;
    STFS(R(30) + AC_POS_X, 5);
    R(8) = sp + 16;
    STFS(R(30) + AC_POS_Y, 3);
    R(6) = 3;
    STFS(R(30) + AC_LAST_POS_X, 5);
    STFS(R(30) + AC_LAST_POS_Y, 3);
    STFS(R(30) + 192, 2);
    STFS(R(30) + 1688, 5);
    STFS(R(30) + 1692, 3);
    STFS(R(30) + 1696, 2);
    STFS(R(30) + AC_SCALE_X, 1);
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + AC_SCALE_Z, 1);
    STFS(sp + 28, 0);
    STFS(sp + 32, 4);
    STFS(sp + 36, 6);
    STFS(sp + 40, 6);
    gm_set_u32(sp + 44, R(7));
    gm_set_u32(sp + 48, R(0));
    gm_set_u32(sp + 52, R(0));
    STFS(sp + 16, 1);
    STFS(sp + 20, 1);
    STFS(sp + 24, 1);
    R(7) = gm_u8(R(30) + 911);
    BL(0x809D4D28u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 0xC0000000u;
    gm_set_u32(R(30) + 1668, R(0));
    R(3) = R(30) + 1460;
    BL(0x809D4D38u, hle_entry__9dBg_ctr_cFv);
    LFS(1, R(31) + 44);
    R(6) = -1;
    LFS(0, R(30) + 1692);
    R(5) = R(31) + 24;
    LFS(3, R(31) + 56);
    R(0) = 4;
    FS(8, F(1) + F(0));
    LFS(2, R(31) + 60);
    LFS(6, R(5) + 4);
    R(3) = R(30);
    LFS(7, R(31) + 24);
    R(4) = sp + 8;
    LFS(4, R(5) + 12);
    LFS(5, R(5) + 8);
    LFS(1, R(30) + 1688);
    LFS(0, R(31) + 40);
    gm_set_u8(R(30) + 1724, (uint8_t)R(6));
    FS(0, F(1) - F(0));
    gm_set_u8(R(30) + 1725, (uint8_t)R(6));
    gm_set_u8(R(30) + 1726, (uint8_t)R(6));
    gm_set_u8(R(30) + 1727, (uint8_t)R(6));
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 3);
    STFS(R(30) + AC_SPEED_MAX_X, 3);
    STFS(R(30) + AC_SPEED_MAX_Y, 2);
    STFS(R(30) + 252, 3);
    STFS(R(30) + AC_ACCEL_Y, 3);
    st16(base, (R(30) + 1716), R(0));
    STFS(R(30) + 800, 7);
    STFS(R(30) + 804, 6);
    STFS(R(30) + 792, 5);
    STFS(R(30) + 796, 4);
    STFS(sp + 8, 0);
    STFS(sp + 12, 8);
    BL(0x809D4DC8u, hle_fn_3_32570);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x809D4DDCu, hle_fn_3_32600);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ENCB_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809D4DF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x809D4E20: daEnChikuwa_c::execute (vtable 0x80ADFE60 + 0x20) */
static void encb_execute(GM_CTX) {
    I2_FN(0x809D4E20u);
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 1714));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 1714), R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D4E58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1460;
    BL(0x809D4E60u, hle_calc__9dBg_ctr_cFv);
    R(0) = -1;
    gm_set_u8(R(31) + 1724, (uint8_t)R(0));
    R(3) = 1;
    gm_set_u8(R(31) + 1725, (uint8_t)R(0));
    gm_set_u8(R(31) + 1726, (uint8_t)R(0));
    gm_set_u8(R(31) + 1727, (uint8_t)R(0));
}

/* 0x809D4E90: daEnChikuwa_c::draw (vtable 0x80ADFE60 + 0x2C) */
static void encb_draw(GM_CTX) {
    I2_FN(0x809D4E90u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(0) = 0x43300000u;
    { uint32_t ea_ = (R(5) - 5104); FU(1) = ld64(base, ea_); }
    R(4) = sp + 20;
    NV_R(31, R(3));
    R(5) = 1;
    LFS(0, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(3, R(3) + 172);
    STFS(sp + 28, 3);
    STFS(sp + 32, 2);
    STFS(sp + 36, 0);
    R(6) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, sp + 20, R(6));
    R(6) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, sp + 22, R(6));
    R(7) = (int16_t)ld16(base, (R(3) + 260));
    st16(base, sp + 24, R(7));
    R(6) = (int16_t)ld16(base, (R(3) + 1712));
    gm_set_u32(sp + 40, R(0));
    R(0) = R(7) + R(6);
    st16(base, sp + 24, R(0));
    R(0) = gm_u32(R(3) + 1700);
    R(3) = sp + 28;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    FS(0, F(3) + F(0));
    STFS(sp + 28, 0);
    BL(0x809D4F1Cu, hle_fn_80064AF0);
    R(3) = 0x80AD0000u;
    LFS(0, sp + 32);
    LFS(2, F_8);
    R(3) = R(31) + 124;
    LFS(3, sp + 36);
    FS(2, F(2) + F(0));
    LFS(1, sp + 28);
    BL(0x809D4F3Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809D4F50u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809D4F64u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809D4F78u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809D4F84u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x809D4F90u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809D4F9Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D4FB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x809D4FD0: daEnChikuwa_c::doDelete (vtable 0x80ADFE60 + 0x14) */
static void encb_doDelete(GM_CTX) {
    I2_FN(0x809D4FD0u);
    R(3) = R(3) + 1460;
    BL(0x809D4FE4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x809D5000: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348 (by use) */
static void encb_createModel_5000(GM_CTX) {
    I2_FN(0x809D5000u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809D5038u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80AE0000u);
    R(5) = ENCB_DATA_FE2C;
    R(4) = R(31) - 440;
    R(3) = R(3) + 4;
    BL(0x809D5058u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) - 440;
    BL(0x809D5068u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x809D508Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809D5094u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(31) - 440;
    BL(0x809D50A0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x809D50C8u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 1;
    BL(0x809D50E4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1412;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D50FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1412;
    LFS(1, F_1_EC00);
    R(4) = 0;
    BL(0x809D5110u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1412;
    LFS(1, F_0_EC08);
    R(4) = 0;
    BL(0x809D5124u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(29) + 1316;
    BL(0x809D512Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809D5150: not read further (by use): no calls; fields + 1716 */
static void encb_d5150(GM_CTX) {
    I2_FN(0x809D5150u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(4) + 96);
    R(3) = R(4);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D518Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(3) + 0);
    R(0) = 4;
    R(3) = (int8_t)R(4);
    R(3) = R(31) + R(3);
    gm_set_u8(R(3) + 1724, (uint8_t)R(4));
    st16(base, (R(31) + 1716), R(0));
}

/* 0x809D51C0: not read further (by use): calls encb_d53d0, placeTile__8BgGmBaseFUsUsii, Delete__7fBase_cFv; fields + 172, + 176, + 276, + 1716, + 1724, + 1725, + 1726, + 1727 */
static void encb_d51c0(GM_CTX) {
    I2_FN(0x809D51C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENCB_RO_EBD0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1724);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    int skip_21 = 0;
    if (!CR_BIT(ctx, 0)) {
        R(0) = 4;
        st16(base, (R(3) + 1716), R(0));
        skip_21 = 1;
    }
    if (!skip_21) {
        R(0) = gm_u8(R(3) + 1725);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(0) = 4;
            st16(base, (R(3) + 1716), R(0));
            skip_21 = 1;
        }
        if (!skip_21) {
            R(0) = gm_u8(R(3) + 1726);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(0) = 4;
                st16(base, (R(3) + 1716), R(0));
                skip_21 = 1;
            }
            if (!skip_21) {
                R(0) = gm_u8(R(3) + 1727);
                R(0) = (int8_t)R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 4;
                    st16(base, (R(3) + 1716), R(0));
                }
            }
        }
    }
    R(0) = gm_u8(R(3) + 1724);
    R(4) = 0;
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        R(4) = 1;
    }
    R(0) = gm_u8(R(3) + 1725);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        R(4) = 1;
    }
    R(0) = gm_u8(R(3) + 1726);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        R(4) = 1;
    }
    R(0) = gm_u8(R(3) + 1727);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        R(4) = 1;
    }
    if (CMPS(R(4), 0) == 0) {
        LFS(1, R(3) + 276);
        LFS(0, R(31) + 56);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = ld16(base, (R(3) + 1716));
            if (CMPS(R(4), 0) != 0) {
                R(0) = R(4) - 1;
                st16(base, (R(3) + 1716), R(0));
            } else {
                R(3) = R(30);
                R(4) = 1;
                BL(0x809D52CCu, hle_fn_3_32600);
                LFS(2, R(31) + 44);
                R(3) = 0x80430000u;
                LFS(0, R(30) + AC_POS_Y);
                R(6) = 0;
                LFS(1, R(30) + AC_POS_X);
                R(7) = 7;
                FS(2, F(2) + F(0));
                LFS(0, R(31) + 40);
                R(3) = gm_u32(R(3) - 25136);
                FS(0, F(1) - F(0));
                FU(1) = FU(2) ^ 0x8000000000000000ull;
                FU(0) = fctiw_bits(F(0), 1);
                FU(1) = fctiw_bits(F(1), 1);
                { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
                { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
                R(0) = gm_u32(sp + 20);
                R(5) = gm_u32(sp + 12);
                R(4) = R(0) & 0xFFFFu;
                R(5) = R(5) & 0xFFFFu;
                BL(0x809D531Cu, hle_placeTile__8BgGmBaseFUsUsii);
                R(3) = R(30);
                BL(0x809D5324u, hle_Delete__7fBase_cFv);
            }
        }
    }
}

/* 0x809D5340: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void encb_d5340(GM_CTX) {
    I2_FN(0x809D5340u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 398;
        BL(0x809D53A4u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(31) + 0);
            LFS(0, R(3) + 172);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(31) + 4);
                LFS(0, R(3) + 176);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(3) + 0);
                    gm_set_u32(R(30) + 1456, R(0));
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x809D53D0: not read further (by use): calls search__7fBase_cFUi; fields + 1456 */
static void encb_d53d0(GM_CTX) {
    I2_FN(0x809D53D0u);
    NV_R(31, R(4));
    R(3) = gm_u32(R(3) + 1456);
    BL(0x809D53ECu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) == 0) {
            R(0) = 0;
            gm_set_u8(R(3) + 292, (uint8_t)R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(3) + 292, (uint8_t)R(0));
        }
    }
}

/* 0x809D5430: not read further (by use): no calls; fields + 1700, + 1712 */
static void encb_d5430(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) return;
    R(0) = gm_u32(R(3) + 1700);
    R(4) = ENCB_RO_EC18;
    R(0) = R(0) ^ 0x1u;
    gm_set_u32(R(3) + 1700, R(0));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    st16(base, (R(3) + 1712), R(0));
}

/* 0x809D5470: daEnChikuwa_c::initializeState_Wait (its StateID's, sinit) */
static void encb_initializeState_Wait(GM_CTX) {
    R(4) = 112;
    R(0) = 16;
    st16(base, (R(3) + 1714), R(4));
    gm_set_u32(R(3) + 1708, R(0));
}

/* 0x809D5490: daEnChikuwa_c::finalizeState_Wait (its StateID's, sinit) */
static void encb_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809D54A0: daEnChikuwa_c::executeState_Wait (its StateID's, sinit) */
static void encb_executeState_Wait(GM_CTX) {
    I2_FN(0x809D54A0u);
    NV_R(31, R(3));
    BL(0x809D54B8u, hle_fn_3_323F0);
    R(3) = R(31);
    BL(0x809D54C0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809D54C8u, hle_doSpriteMovement);
    R(3) = gm_u32(R(31) + 1708);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 1708, R(0));
    }
    R(0) = gm_u32(R(31) + 1708);
    if (CMPS(R(0), 1) > 0) {
        R(3) = R(31);
        BL(0x809D54F0u, hle_fn_3_32660);
    } else {
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            st16(base, (R(31) + 1712), R(0));
            gm_set_u32(R(31) + 1700, R(0));
        }
    }
    R(0) = ld16(base, (R(31) + 1714));
    if (CMPU(R(0), 0x50u) < 0) {
        if (CMPU(R(0), 0x40u) == 0) {
            R(3) = 0x80AD0000u;
            LFS(0, F_M0_1875);
            STFS(R(31) + AC_ACCEL_Y, 0);
        }
        R(3) = 0x80AD0000u;
        LFS(1, R(31) + AC_ACCEL_Y);
        LFS(0, F_0_EC08);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 1700);
                R(0) = R(0) ^ 0x1u;
                gm_set_u32(R(31) + 1700, R(0));
            }
        } else {
            R(0) = 0;
            gm_set_u32(R(31) + 1700, R(0));
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = ENCB_SID_DOWNMOVE;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809D557Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809D5590: daEnChikuwa_c::initializeState_DownMove (its StateID's, sinit) */
static void encb_initializeState_DownMove(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_M2);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
}

/* 0x809D55A0: daEnChikuwa_c::finalizeState_DownMove (its StateID's, sinit) */
static void encb_finalizeState_DownMove(GM_CTX) {
    return;
}

/* 0x809D55B0: daEnChikuwa_c::executeState_DownMove (its StateID's, sinit) */
static void encb_executeState_DownMove(GM_CTX) {
    I2_FN(0x809D55B0u);
    NV_R(30, R(3));
    BL(0x809D55CCu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809D55D4u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(30);
    LFS(1, F_1_EC00);
    R(4) = R(30) + AC_POS_X;
    BL(0x809D55E8u, hle_DoStuffAndMarkDead);
    R(3) = R(30);
    R(4) = 2;
    BL(0x809D55F4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30) + 1460;
        BL(0x809D5604u, hle_release__9dBg_ctr_cFv);
        NV_R(31, 0x80AD0000u);
        R(3) = R(30) + 1412;
        LFS(1, F_0_EC08);
        R(4) = 0;
        BL(0x809D5618u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, R(31) - 5112);
        LFS(0, R(30) + 1692);
        R(3) = R(30);
        STFS(R(30) + 1720, 1);
        R(4) = ENCB_SID_ZOOMUP;
        STFS(R(30) + AC_SCALE_X, 1);
        STFS(R(30) + AC_SCALE_Y, 1);
        STFS(R(30) + AC_SCALE_Z, 1);
        STFS(R(30) + AC_POS_Y, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D5650u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809D5670: daEnChikuwa_c::initializeState_ZoomUp (its StateID's, sinit) */
static void encb_initializeState_ZoomUp(GM_CTX) {
    return;
}

/* 0x809D5680: daEnChikuwa_c::finalizeState_ZoomUp (its StateID's, sinit) */
static void encb_finalizeState_ZoomUp(GM_CTX) {
    return;
}

/* 0x809D5690: daEnChikuwa_c::executeState_ZoomUp (its StateID's, sinit) */
static void encb_executeState_ZoomUp(GM_CTX) {
    I2_FN(0x809D5690u);
    gptr sp = gm_frame_sp;
    R(5) = ENCB_RO_EBD0;
    LFS(0, R(5) + 80);
    NV_R(31, R(3));
    LFS(3, R(5) + 48);
    LFS(1, R(3) + 1720);
    FS(0, F(1) + F(0));
    STFS(R(3) + 1720, 0);
    if (wm_fge(GM_PASS, 0, 3)) {
        LFS(2, R(5) + 44);
        R(4) = 0x80430000u;
        LFS(0, R(3) + 1692);
        R(6) = 0;
        LFS(1, R(3) + 1688);
        R(7) = 7;
        FS(2, F(2) + F(0));
        LFS(0, R(5) + 40);
        STFS(R(3) + 1720, 3);
        FS(0, F(1) - F(0));
        FU(1) = FU(2) ^ 0x8000000000000000ull;
        R(3) = gm_u32(DBG_C_M_BG_P);
        FU(0) = fctiw_bits(F(0), 1);
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(0) = gm_u32(sp + 20);
        R(5) = gm_u32(sp + 12);
        R(4) = R(0) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x809D5720u, hle_placeTile__8BgGmBaseFUsUsii);
        R(3) = R(31);
        R(4) = 1;
        BL(0x809D572Cu, hle_fn_3_32600);
        R(3) = R(31);
        BL(0x809D5734u, hle_Delete__7fBase_cFv);
    }
    LFS(0, R(31) + 1720);
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
}

/* 0x809D5760: daEnChikuwa_c::dtor (vtable 0x80ADFE60 + 0x48) */
static void encb_dtor(GM_CTX) {
    I2_FN(0x809D5760u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1460;
        BL(0x809D5790u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1412;
        R(4) = -1;
        BL(0x809D579Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809D57A8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809D57B4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809D57C0u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809D57D0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809D57F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void encb_sinit(GM_CTX) {
    I2_FN(0x809D57F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, ENCB_PROFILE);
    R(3) = R(29) + 704;
    NV_R(27, gm_u32(R(29) + 704));
    R(6) = R(29) + 716;
    R(5) = R(29) + 728;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENCB_BSS_3060);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 812;
    R(10) = gm_u32(R(29) + 716);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 728);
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
    BL(0x809D5874u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, ENCB_DATA_01A8);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x809D0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 23152;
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
    BL(0x809D58DCu, __register_global_object_809A2E40);
    R(3) = R(29) + 740;
    R(6) = R(29) + 752;
    R(5) = R(29) + 764;
    NV_R(27, gm_u32(R(29) + 740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 840;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 764);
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
    BL(0x809D593Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 23152;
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
    BL(0x809D5998u, __register_global_object_809A2E40);
    R(3) = R(29) + 776;
    R(6) = R(29) + 788;
    R(5) = R(29) + 800;
    NV_R(27, gm_u32(R(29) + 776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 872;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 800);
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
    BL(0x809D59F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 23152;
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
    BL(0x809D5A54u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* 0x809D5BF0: the profile's build (EN_CHOCHIN_ANKOH): new daEnChochinAnkoh_c, its constructor inlined (the vtable 0x80AE0238) */
static void eca_build(GM_CTX) {
    I2_FN(0x809D5BF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 1760;
    BL(0x809D5C0Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809D5C1Cu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = ECA_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809D5C30u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x809D5C40u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1412);
        R(3) = R(27);
        BL(0x809D5C4Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = ECA_DATA_5DC0;
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(29) + 1472;
        gm_set_u32(R(29) + 1468, R(30));
        BL(0x809D5C64u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1536, R(30));
        NV_R(31, D_803295D8);
        NV_R(28, R(29) + 1540);
        gm_set_u32(R(29) + 1540, R(31));
        R(3) = R(28) + 12;
        gm_set_u32(R(29) + 1544, R(30));
        gm_set_u32(R(29) + 1548, R(30));
        BL(0x809D5C88u, hle___ct__12mAllocator_cFv);
        NV_R(27, R(29) + 1584);
        R(3) = D_80329578;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(27) + 12;
        gm_set_u32(R(28) + 40, R(30));
        gm_set_u32(R(29) + 1584, R(31));
        gm_set_u32(R(29) + 1588, R(30));
        gm_set_u32(R(29) + 1592, R(30));
        BL(0x809D5CB0u, hle___ct__12mAllocator_cFv);
        R(5) = 0x80B10000u;
        R(3) = D_80329518;
        gm_set_u32(R(27) + 0, R(3));
        R(4) = R(5) + 12576;
        gm_set_u32(R(27) + 40, R(30));
        R(3) = R(29) + 1668;
        LFS(0, ECA_BSS_3120);
        STFS(R(29) + 1628, 0);
        LFS(0, R(4) + 4);
        STFS(R(29) + 1632, 0);
        LFS(0, R(4) + 8);
        STFS(R(29) + 1636, 0);
        BL(0x809D5CE8u, hle_fn_8016A740);
        R(3) = 0x80AD0000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(29) + 1696, R(4));
        LFS(0, F_0_EC30);
        STFS(R(29) + 1712, 0);
        gm_set_u32(R(29) + 1716, R(30));
        gm_set_u32(R(29) + 1720, R(30));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x809D5D30: daEnChochinAnkoh_c::create (vtable 0x80AE0238 + 0x8) */
static void eca_create(GM_CTX) {
    I2_FN(0x809D5D30u);
    gptr sp = gm_frame_sp;
    NV_R(31, ECA_BSS_3120);
    NV_R(30, R(3));
    NV_R(29, ECA_RO_EC28);
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(1, R(29) + 8);
    R(4) = R(0) & 0x3u;
    LFS(0, R(29) + 132);
    R(0) = rotl32(R(0), 28) & 0x1u;
    gm_set_u32(R(3) + 1652, R(4));
    gm_set_u32(R(3) + 1656, R(0));
    STFS(R(3) + 208, 1);
    STFS(R(3) + 212, 0);
    STFS(R(3) + 216, 1);
    BL(0x809D5D88u, hle_fn_3_33140);
    LFS(0, R(29) + 136);
    R(3) = R(30) + 1696;
    STFS(R(30) + 1736, 0);
    R(4) = R(30) + 1668;
    R(5) = 2;
    R(12) = gm_u32(R(30) + 1696);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D5DACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(29) + 140);
    R(4) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    R(3) = R(30) + 328;
    R(5) = R(29) + 96;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x809D5DCCu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x809D5DD4u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + 1652);
    R(3) = R(29) + 80;
    LFS(2, R(3) + 4);
    R(4) = 2;
    LFS(3, R(29) + 80);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(0, R(3) + 12);
    LFS(1, R(3) + 8);
    gm_set_u8(R(30) + 877, (uint8_t)R(4));
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + FB_PARAM);
        R(0) = rotl32(R(0), 20) & 0x1u;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
    } else {
        R(3) = R(30);
        R(4) = R(30) + AC_POS_X;
        BL(0x809D5E28u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(30) + 840, (uint8_t)R(3));
    }
    R(0) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    R(3) = R(29) + 16;
    R(0) = gm_u8(R(4) + R(0));
    R(7) = 0x80AE0000u;
    LFS(3, R(29) + 16);
    R(5) = 0x80AE0000u;
    R(0) = (int8_t)R(0);
    LFS(1, R(3) + 4);
    R(0) = ((int32_t)R(0) * 10000);
    LFS(0, R(30) + AC_POS_X);
    STFS(R(30) + 1648, 0);
    FU(2) = FU(3) ^ 0x8000000000000000ull;
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    R(6) = R(7) + 496;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    R(4) = R(5) + 504;
    R(3) = R(30);
    STFS(ECA_DATA_01F0, 3);
    STFS(R(6) + 4, 2);
    STFS(ECA_DATA_01F8, 1);
    STFS(R(4) + 4, 0);
    BL(0x809D5E8Cu, hle_fn_3_33540);
    R(0) = gm_u32(R(30) + 1652);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 88;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D5EB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 216;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D5ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = R(31) + 24;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D5EF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809D5F10: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void eca_createModel_5f10(GM_CTX) {
    I2_FN(0x809D5F10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, ECA_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809D5F50u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 32;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 48;
    R(3) = R(3) + 4;
    BL(0x809D5F68u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) + 48;
    BL(0x809D5F78u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809D5F9Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809D5FA4u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 56;
    BL(0x809D5FB0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809D5FD4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x809D5FECu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, F_1_ECB4);
    R(4) = R(29) + 1412;
    BL(0x809D6000u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1468;
    R(4) = R(29) + 1316;
    BL(0x809D600Cu, hle_fn_3_34150);
    R(3) = R(29) + 1316;
    BL(0x809D6014u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809D6030: daEnChochinAnkoh_c::execute (vtable 0x80AE0238 + 0x20) */
static void eca_execute(GM_CTX) {
    I2_FN(0x809D6030u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(7) = 0x80AE0000u;
    R(4) = R(5) - 5064;
    LFS(3, F_0_5);
    R(5) = 0x80AE0000u;
    LFS(1, R(4) + 4);
    FU(2) = FU(3) ^ 0x8000000000000000ull;
    R(6) = R(7) + 496;
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    R(4) = R(5) + 504;
    STFS(ECA_DATA_01F0, 3);
    NV_R(31, R(3));
    STFS(R(6) + 4, 2);
    STFS(ECA_DATA_01F8, 1);
    STFS(R(4) + 4, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D608Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(0) = rotl32(R(0), 4) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809D60A0u, hle_fn_3_33900);
    } else {
        R(3) = R(31);
        R(4) = 0;
        BL(0x809D60B0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D60D0: daEnChochinAnkoh_c::draw (vtable 0x80AE0238 + 0x2C) */
static void eca_draw(GM_CTX) {
    I2_FN(0x809D60D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809D60F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D610Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1696);
    R(3) = R(31) + 1696;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D6120u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D6140: daEnChochinAnkoh_c::doDelete (vtable 0x80AE0238 + 0x14) */
static void eca_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809D6150: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void eca_d6150(GM_CTX) {
    I2_FN(0x809D6150u);
    gptr sp = gm_frame_sp;
    R(4) = 3;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x809D6174u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1724;
    BL(0x809D6180u, hle_fn_8016F130);
    R(3) = R(31) + 1348;
    R(5) = sp + 8;
    R(4) = 6;
    BL(0x809D6190u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1740;
    BL(0x809D619Cu, hle_fn_8016F130);
}

/* 0x809D61B0: daEnChochinAnkoh_c::finalUpdate (vtable 0x80AE0238 + 0x5C) */
static void eca_finalUpdate(GM_CTX) {
    I2_FN(0x809D61B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ECA_RO_EC28);
    NV_R(30, R(3));
    BL(0x809D61DCu, hle_fn_3_33540);
    R(0) = gm_u8(R(30) + 912);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        BL(0x809D61F0u, isBgmAccentSign__6dAudioFUc_8006A200);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x809D6200u, hle_fn_3_336C0);
            R(3) = R(30);
            BL(0x809D6208u, hle_fn_3_336F0);
        }
    }
    R(3) = R(31) + 16;
    LFS(2, R(30) + 1736);
    LFS(1, R(3) + 8);
    LFS(31, R(31) + 8);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 12);
        FS(0, F(2) + F(0));
        STFS(R(30) + 1736, 0);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 1)) {
            STFS(R(30) + 1736, 1);
        }
    }
    R(4) = R(31) + 16;
    LFS(2, R(30) + 1732);
    LFS(1, R(30) + 1728);
    R(3) = R(30) + 1696;
    LFS(0, R(4) + 20);
    LFS(3, R(30) + 1724);
    FS(0, F(1) + F(0));
    LFS(1, R(4) + 16);
    LFS(4, R(4) + 8);
    FS(1, F(3) + F(1));
    STFS(R(30) + 1704, 0);
    STFS(R(30) + 1700, 1);
    STFS(R(30) + 1708, 2);
    STFS(R(30) + 1712, 4);
    R(12) = gm_u32(R(30) + 1696);
    STFS(sp + 40, 2);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D628Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80B10000u;
    LFS(3, R(31) + 136);
    LFS(0, R(30) + 1732);
    R(4) = R(3) + 12576;
    LFS(2, ECA_BSS_3120);
    R(3) = R(30) + 1468;
    FS(5, F(3) + F(0));
    LFS(1, R(4) + 4);
    LFS(0, R(4) + 8);
    FS(2, F(2) + F(31));
    FS(1, F(1) + F(31));
    LFS(4, R(30) + 1728);
    LFS(3, R(30) + 1724);
    FS(0, F(0) + F(31));
    STFS(sp + 20, 3);
    R(4) = sp + 20;
    STFS(sp + 24, 4);
    STFS(sp + 28, 5);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(30) + 1628, 2);
    STFS(R(30) + 1632, 1);
    STFS(R(30) + 1636, 0);
    BL(0x809D62F0u, hle_fn_3_342C0);
}

/* 0x809D6310: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1124, + 1128 (by use) */
static void eca_calcModel_6310(GM_CTX) {
    I2_FN(0x809D6310u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, ECA_RO_EC28);
    NV_R(30, R(3));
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
    BL(0x809D6380u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(30) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    LFS(31, R(31) + 144);
    LFS(30, R(31) + 148);
    BL(0x809D639Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809D63B0u, hle_applyRotationY__4mMtxFPs);
    FU(2) = FU(31);
    LFS(1, R(31) + 8);
    FU(3) = FU(30);
    R(3) = sp + 104;
    BL(0x809D63C4u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x809D63D4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809D63E8u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809D63FCu, hle_applyRotationZ__4mMtxFPs);
    FU(2) = FU(31) ^ 0x8000000000000000ull;
    LFS(1, R(31) + 8);
    FU(3) = FU(30) ^ 0x8000000000000000ull;
    R(3) = sp + 56;
    BL(0x809D6410u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x809D6420u, PSMTXConcat_801C0540);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x809D642Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(30) + 1132);
    R(3) = R(30) + 1348;
    LFS(1, R(30) + 1128);
    R(4) = sp + 28;
    LFS(0, R(30) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x809D6450u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x809D645Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30);
    BL(0x809D6464u, hle_fn_3_33380);
}

/* 0x809D6490: a tail call to fn_3_336D0 (no StateID or vtable here refers to it) (by use) */
static void eca_thunk_d6490(GM_CTX) {
    hle_fn_3_336D0(ctx, base); return;
}

/* 0x809D64A0: not read further (by use): calls fn_80078470; fields + 1740, + 1744 */
static void eca_d64a0(GM_CTX) {
    R(6) = R(3);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25136);
    R(4) = 2;
    LFS(1, R(6) + 1740);
    R(5) = 4;
    LFS(2, R(6) + 1744);
    hle_fn_80078470(ctx, base); return;
}

/* 0x809D64C0: not read further (by use): no calls; fields + 1660 */
static void eca_d64c0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1660);
    if (CMPS(R(0), 0) > 0) return;
    R(0) = 26;
    gm_set_u32(R(3) + 1660, R(0));
}

/* 0x809D64E0: daEnChochinAnkoh_c::createIceActor (vtable 0x80AE0238 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eca_createIceActor(GM_CTX) {
    I2_FN(0x809D64E0u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = ECA_RO_EC28;
    LFS(3, R(7) + 192);
    R(0) = 3;
    R(4) = sp + 32;
    LFS(2, R(7) + 196);
    R(5) = 1;
    LFS(6, R(3) + AC_POS_Z);
    LFS(4, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    LFS(0, R(7) + 132);
    gm_set_u32(sp + 36, R(6));
    FS(5, F(1) - F(0));
    LFS(1, R(7) + 200);
    gm_set_u32(sp + 40, R(6));
    LFS(0, R(7) + 8);
    gm_set_u32(sp + 44, R(6));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    STFS(sp + 20, 4);
    STFS(sp + 24, 5);
    STFS(sp + 28, 6);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 4);
    STFS(sp + 40, 5);
    STFS(sp + 44, 6);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 48, 3);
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
    BL(0x809D65C0u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809D65DCu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809D6600: not read further (by use): calls fn_80097B30 */
static void eca_d6600(GM_CTX) {
    I2_FN(0x809D6600u);
    gptr sp = gm_frame_sp;
    R(4) = 10000;
    R(0) = -10000;
    R(5) = ECA_RO_EC70;
    st16(base, sp + 8, R(4));
    R(4) = sp + 8;
    st16(base, sp + 10, R(0));
    BL(0x809D662Cu, hle_fn_80097B30);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x809D6650: not read further (by use): calls fn_801611C0, SmoothRotation__FPsss; fields + 840 */
static void eca_d6650(GM_CTX) {
    I2_FN(0x809D6650u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(4) + 4);
        LFS(1, R(4) + 0);
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        BL(0x809D6688u, hle_fn_801611C0);
        R(0) = R(3) + 16384;
        R(4) = (int16_t)R(0);
    } else {
        LFS(1, R(4) + 0);
        LFS(2, R(4) + 4);
        BL(0x809D66A0u, hle_fn_801611C0);
        R(0) = R(3) - 16384;
        R(4) = (int16_t)R(0);
    }
    R(5) = R(31);
    R(3) = R(30) + AC_ANGLE_X;
    BL(0x809D66B4u, hle_SmoothRotation__FPsss);
}

/* 0x809D66D0: not read further (by use): calls fn_800B30C0, Delete__7fBase_cFv; fields + 172, + 840 */
static void eca_d66d0(GM_CTX) {
    I2_FN(0x809D66D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ECA_RO_EC28);
    NV_R(30, R(3));
    BL(0x809D66F4u, fn_800B30C0);
    LFS(0, R(30) + AC_POS_X);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25088);
    FS(3, F(0) - F(1));
    LFS(1, R(31) + 204);
    LFS(2, R(3) + 64);
    LFS(0, R(31) + 136);
    FS(1, F(1) * F(2));
    FU(2) = FU(3) & ~0x8000000000000000ull;
    FS(1, F(0) + F(1));
    F(0) = frsp(F(2));
    if (wm_fge(GM_PASS, 0, 1)) {
        R(4) = gm_u8(R(30) + 840);
        R(3) = D_8042C1A0;
        R(0) = 0x43300000u;
        R(3) = gm_u8(R(3) + R(4));
        gm_set_u32(sp + 8, R(0));
        R(0) = (int8_t)R(3);
        { uint32_t ea_ = (R(31) + 152); FU(2) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        LFS(0, R(31) + 8);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(1, F(1) * F(3));
        if (wm_fge(GM_PASS, 1, 0)) {
            R(3) = R(30);
            BL(0x809D6778u, hle_Delete__7fBase_cFv);
        }
    }
}

/* 0x809D6790: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf (by use) */
static void eca_setAnim_6790(GM_CTX) {
    I2_FN(0x809D6790u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x809D67B4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809D67CCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x809D67DCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x809D6800: daEnChochinAnkoh_c::initializeState_Swim (its StateID's, sinit) */
static void eca_initializeState_Swim(GM_CTX) {
    I2_FN(0x809D6800u);
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0_EC30);
    NV_R(30, ECA_PROFILE);
    NV_R(29, R(3));
    R(4) = R(30) + 56;
    BL(0x809D6834u, hle_fn_3_339C0);
    R(0) = gm_u32(R(29) + 1656);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(29) + 840);
        R(3) = R(30) + 24;
        LFS(0, R(31) - 5072);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(3) + R(0));
        STFS(R(29) + AC_SPEED_X, 1);
        STFS(R(29) + AC_SPEED_Y, 0);
        STFS(R(29) + AC_SPEED_Z, 0);
    } else {
        R(0) = gm_u8(R(29) + 840);
        R(3) = R(30) + 16;
        LFS(0, R(31) - 5072);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(3) + R(0));
        STFS(R(29) + AC_SPEED_X, 1);
        STFS(R(29) + AC_SPEED_Y, 0);
        STFS(R(29) + AC_SPEED_Z, 0);
    }
}

/* 0x809D68A0: daEnChochinAnkoh_c::finalizeState_Swim (its StateID's, sinit) */
static void eca_finalizeState_Swim(GM_CTX) {
    return;
}

/* 0x809D68B0: daEnChochinAnkoh_c::executeState_Swim (its StateID's, sinit) */
static void eca_executeState_Swim(GM_CTX) {
    I2_FN(0x809D68B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809D68D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D68ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1584);
    R(3) = R(31) + 1584;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D6900u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809D6908u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(4) = 0x80AD0000u;
    LFS(2, R(31) + AC_SPEED_Y);
    LFS(1, R(31) + AC_SPEED_X);
    R(3) = sp + 8;
    LFS(0, F_0_EC30);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x809D692Cu, hle_fn_80170A00);
    R(3) = R(31);
    R(4) = sp + 8;
    R(5) = 256;
    BL(0x809D693Cu, hle_fn_3_33880);
}

/* 0x809D6950: daEnChochinAnkoh_c::initializeState_LrSwim (its StateID's, sinit) */
static void eca_initializeState_LrSwim(GM_CTX) {
    I2_FN(0x809D6950u);
    gptr sp = gm_frame_sp;
    NV_R(31, ECA_RO_EC28);
    NV_R(30, ECA_PROFILE);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809D6990u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ECA_SID_LRSWIM;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D69A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 8);
        R(3) = R(29);
        R(4) = R(30) + 56;
        BL(0x809D69C0u, hle_fn_3_339C0);
    }
    R(0) = gm_u32(R(29) + 1656);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(29) + 840);
        R(3) = R(30) + 24;
        LFS(0, R(31) + 8);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(3) + R(0));
        STFS(R(29) + AC_SPEED_X, 1);
        STFS(R(29) + AC_SPEED_Y, 0);
        STFS(R(29) + AC_SPEED_Z, 0);
    } else {
        R(0) = gm_u8(R(29) + 840);
        R(3) = R(30) + 16;
        LFS(0, R(31) + 8);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(3) + R(0));
        STFS(R(29) + AC_SPEED_X, 1);
        STFS(R(29) + AC_SPEED_Y, 0);
        STFS(R(29) + AC_SPEED_Z, 0);
    }
    R(3) = gm_u32(R(29) + FB_PARAM);
    R(0) = 0x43300000u;
    LFS(1, R(29) + AC_SPEED_X);
    R(3) = rotl32(R(3), 24) & 0xFu;
    LFS(0, R(31) + 208);
    R(3) = R(3) + 1;
    gm_set_u32(sp + 12, R(3));
    { uint32_t ea_ = (R(31) + 216); FU(5) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(3, R(31) + 132);
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(3));
    FS(4, F(2) - F(5));
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    FU(4) = FU(4) ^ 0x8000000000000000ull;
    STFS(R(29) + AC_SPEED_MAX_X, 1);
    FS(1, F(2) - F(5));
    FS(2, F(3) * F(4));
    STFS(R(29) + AC_ACCEL_F, 0);
    FS(0, F(3) * F(1));
    STFS(R(29) + 1644, 2);
    STFS(R(29) + 1640, 0);
}

/* 0x809D6A90: daEnChochinAnkoh_c::finalizeState_LrSwim (its StateID's, sinit) */
static void eca_finalizeState_LrSwim(GM_CTX) {
    return;
}

/* 0x809D6AA0: daEnChochinAnkoh_c::executeState_LrSwim (its StateID's, sinit) */
static void eca_executeState_LrSwim(GM_CTX) {
    I2_FN(0x809D6AA0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809D6AC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D6ADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1584);
    R(3) = R(31) + 1584;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D6AF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809D6AF8u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x809D6B00u, hle_doSpriteMovement);
    R(0) = gm_u8(R(31) + 840);
    LFS(2, R(31) + 1648);
    LFS(1, R(31) + 1644);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(0, R(31) + 1640);
    FS(1, F(2) + F(1));
    FS(2, F(2) + F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + AC_POS_X);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ECA_SID_LRTURNSWIM;
        ctx->ctr = R(12);
        { ctx->lr = 0x809D6B48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(0, R(31) + AC_POS_X);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ECA_SID_LRTURNSWIM;
        ctx->ctr = R(12);
        { ctx->lr = 0x809D6B74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809D6B90: daEnChochinAnkoh_c::initializeState_LrTurnSwim (its StateID's, sinit) */
static void eca_initializeState_LrTurnSwim(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, F_0_EC30);
    LFS(0, F_0_015625);
    R(0) = R(0) ^ 0x1u;
    STFS(R(3) + AC_SPEED_MAX_X, 1);
    STFS(R(3) + AC_ACCEL_F, 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x809D6BC0: daEnChochinAnkoh_c::finalizeState_LrTurnSwim (its StateID's, sinit) */
static void eca_finalizeState_LrTurnSwim(GM_CTX) {
    return;
}

/* 0x809D6BD0: daEnChochinAnkoh_c::executeState_LrTurnSwim (its StateID's, sinit) */
static void eca_executeState_LrTurnSwim(GM_CTX) {
    I2_FN(0x809D6BD0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809D6BF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D6C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1584);
    R(3) = R(31) + 1584;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D6C20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809D6C28u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x809D6C30u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x809D6C38u, hle_fn_3_33830);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ECA_SID_LRSWIM;
        ctx->ctr = R(12);
        { ctx->lr = 0x809D6C5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809D6C70: daEnChochinAnkoh_c::initializeState_Wait (its StateID's, sinit) */
static void eca_initializeState_Wait(GM_CTX) {
    I2_FN(0x809D6C70u);
    R(4) = ECA_DATA_0220;
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0_EC30);
    NV_R(30, R(3));
    BL(0x809D6C9Cu, hle_fn_3_339C0);
    LFS(0, R(31) - 5072);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x809D6CD0: daEnChochinAnkoh_c::finalizeState_Wait (its StateID's, sinit) */
static void eca_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809D6CE0: daEnChochinAnkoh_c::executeState_Wait (its StateID's, sinit) */
static void eca_executeState_Wait(GM_CTX) {
    I2_FN(0x809D6CE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809D6D08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D6D1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1584);
    R(3) = R(31) + 1584;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D6D30u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809D6D50: daEnChochinAnkoh_c::initializeState_DieFall (vtable 0x80AE0238 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void eca_initializeState_DieFall(GM_CTX) {
    I2_FN(0x809D6D50u);
    gptr sp = gm_frame_sp;
    NV_R(31, ECA_RO_EC28);
    NV_R(30, R(3));
    BL(0x809D6D74u, hle_dieFall_Begin__5dEn_cFv);
    R(0) = gm_u8(R(30) + 1113);
    R(7) = D_8042C1A0;
    R(6) = R(31) + 16;
    R(0) = gm_u8(R(7) + R(0));
    R(4) = 0x43300000u;
    LFS(3, R(31) + 8);
    R(5) = 0x80430000u;
    R(3) = (int8_t)R(0);
    gm_set_u32(sp + 8, R(4));
    R(3) = R(3) ^ 0x80000000u;
    R(0) = gm_u8(R(30) + 840);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1584;
    { uint32_t ea_ = (R(31) + 152); FU(2) = ld64(base, ea_); }
    R(4) = 0;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    R(0) = gm_u8(R(7) + R(0));
    FS(4, F(0) - F(2));
    LFS(1, R(6) + 28);
    R(0) = (int8_t)R(0);
    LFS(6, R(6) + 32);
    R(0) = ((int32_t)R(0) * 10000);
    LFS(2, R(5) - 15936);
    FS(5, F(4) * F(1));
    LFS(0, R(31) + 240);
    LFS(4, R(6) + 36);
    STFS(R(30) + AC_SPEED_Y, 6);
    LFS(1, R(31) + 144);
    STFS(R(30) + AC_SPEED_X, 5);
    STFS(R(30) + AC_SPEED_Z, 3);
    STFS(R(30) + AC_SPEED_MAX_X, 5);
    STFS(R(30) + AC_SPEED_MAX_Y, 2);
    STFS(R(30) + 252, 3);
    STFS(R(30) + AC_ACCEL_F, 0);
    STFS(R(30) + AC_ACCEL_Y, 4);
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    BL(0x809D6E0Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    LFS(1, R(31) + 144);
    R(3) = R(30) + 1540;
    R(4) = 0;
    BL(0x809D6E1Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x809D6E40: daEnChochinAnkoh_c::finalizeState_DieFall (vtable 0x80AE0238 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void eca_finalizeState_DieFall(GM_CTX) {
    return;
}

/* 0x809D6E50: daEnChochinAnkoh_c::executeState_DieFall (vtable 0x80AE0238 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eca_executeState_DieFall(GM_CTX) {
    I2_FN(0x809D6E50u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809D6E78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D6E8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1584);
    R(3) = R(31) + 1584;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D6EA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809D6EA8u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x809D6EB0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809D6EB8u, hle_doSpriteMovement);
    R(3) = gm_u8(R(31) + 840);
    R(0) = gm_u8(R(31) + 1113);
    if (CMPU(R(3), R(0)) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
        R(0) = R(3) + 400;
        st16(base, (R(31) + AC_ANGLE_X), R(0));
    } else {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
        R(0) = R(3) - 400;
        st16(base, (R(31) + AC_ANGLE_X), R(0));
    }
    R(0) = gm_u8(R(31) + 1113);
    R(3) = D_8042C1A0;
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = gm_u8(R(3) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * 30);
    R(0) = (int16_t)R(0);
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x809D6F20: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii ..; fields + 4, + 68 (by use) */
static void eca_createModel_6f20(GM_CTX) {
    I2_FN(0x809D6F20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(5) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    NV_R(31, ECA_PROFILE);
    NV_R(27, R(3));
    NV_R(28, R(4));
    R(5) = R(31) + 32;
    R(4) = R(31) + 48;
    R(3) = R(6) + 4;
    BL(0x809D6F5Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 0, R(3));
    R(3) = R(27);
    R(4) = R(31) + 72;
    BL(0x809D6F6Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(29, R(3));
    R(5) = R(28);
    R(3) = R(27) + FB_PARAM;
    R(4) = sp + 24;
    R(6) = 812;
    R(7) = 1;
    R(8) = 0;
    BL(0x809D6F90u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + FB_PARAM;
    BL(0x809D6F98u, hle_sub_80064BD0);
    R(3) = R(27);
    R(4) = R(31) + 72;
    BL(0x809D6FA4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(27) + 68, R(3));
    R(6) = R(28);
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(27) + 72;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(29));
    BL(0x809D6FCCu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(27) + 68);
    R(3) = R(27) + 72;
    gm_set_u32(sp + 32, R(0));
    R(4) = R(27) + FB_PARAM;
    R(5) = sp + 32;
    R(6) = 0;
    R(7) = 0;
    BL(0x809D6FECu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    NV_R(30, 0x80AD0000u);
    R(3) = R(27) + FB_PARAM;
    LFS(1, F_1_ECB4);
    R(4) = R(27) + 72;
    BL(0x809D7000u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(27);
    R(4) = R(31) + 72;
    BL(0x809D700Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(6) = R(28);
    R(3) = R(27) + 116;
    gm_set_u32(sp + 12, R(29));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(7) = 0;
    R(8) = 1;
    BL(0x809D7034u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(27) + 116;
    R(4) = R(27) + FB_PARAM;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x809D7050u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(27) + FB_PARAM);
    R(3) = R(27) + FB_PARAM;
    R(4) = R(27) + 116;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D7068u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) - 4940);
    R(3) = R(27) + 116;
    R(4) = 0;
    BL(0x809D7078u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(11) = sp + 64;
}

/* 0x809D7090: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb (by use) */
static void eca_calcModel_7090(GM_CTX) {
    I2_FN(0x809D7090u);
    gptr sp = gm_frame_sp;
    LFS(0, R(4) + 8);
    R(5) = 1;
    LFS(1, R(4) + 4);
    NV_R(31, R(3));
    LFS(2, R(4) + 0);
    R(3) = sp + 8;
    STFS(sp + 8, 2);
    R(4) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x809D70CCu, hle_fn_80064AF0);
    LFS(3, sp + 16);
    R(3) = sp + 24;
    LFS(2, sp + 12);
    LFS(1, sp + 8);
    BL(0x809D70E0u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + FB_PARAM;
    R(4) = sp + 24;
    BL(0x809D70ECu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + FB_PARAM;
    R(4) = R(31) + 160;
    BL(0x809D70F8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + FB_PARAM;
    R(4) = 0;
    BL(0x809D7104u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809D7120: daEnChochinAnkoh_c::setIceAnm (vtable 0x80AE0238 + 0x230; the slot's name from NSMBW-Decomp's dEn_c) */
static void eca_setIceAnm(GM_CTX) {
    I2_FN(0x809D7120u);
    R(4) = ECA_DATA_0640;
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0_EC30);
    NV_R(30, R(3));
    BL(0x809D714Cu, hle_fn_3_339C0);
    LFS(1, R(31) - 5072);
    R(3) = R(30) + 1412;
    BL(0x809D7158u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x809D7170: daEnChochinAnkoh_c::boyonBegin (vtable 0x80AE0238 + 0x224; the slot's name from NSMBW-Decomp's dEn_c) */
static void eca_boyonBegin(GM_CTX) {
    return;
}

/* 0x809D7180: daEnChochinAnkoh_c::dtor (vtable 0x80AE0238 + 0x48) */
static void eca_dtor(GM_CTX) {
    I2_FN(0x809D7180u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1668;
        BL(0x809D71B4u, hle_fn_8016A780);
        { uint32_t a_ = R(29); R(31) = a_ + 0x5BCu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 116;
            R(4) = -1;
            BL(0x809D71C8u, hle___dt__Q23m3d8anmClr_cFv);
            R(3) = R(31) + 72;
            R(4) = -1;
            BL(0x809D71D4u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(31) + 4;
            R(4) = -1;
            BL(0x809D71E0u, hle___dt__Q23m3d5mdl_cFv);
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809D71F0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x809D71FCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x809D7208u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x809D7214u, hle___dt__5dEn_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x809D7224u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809D7250: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eca_sinit(GM_CTX) {
    I2_FN(0x809D7250u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(28, ECA_PROFILE);
    R(3) = 0x80AD0000u;
    R(7) = R(28) + 776;
    NV_R(29, ECA_BSS_3120);
    R(6) = R(28) + 788;
    LFS(0, F_1_ECB4);
    NV_R(30, R(29) + 0);
    R(5) = R(28) + 800;
    NV_R(27, gm_u32(R(28) + 776));
    R(4) = R(28) + 920;
    R(12) = gm_u32(R(7) + 4);
    R(3) = R(29) + 24;
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(28) + 788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 800);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(29) + 0, 0);
    STFS(R(30) + 4, 0);
    STFS(R(30) + 8, 0);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x809D72ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 24;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, ECA_DATA_060C);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x809D0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 30112;
    R(10) = gm_u32(sp + 128);
    R(5) = R(29) + 12;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 24, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809D7354u, __register_global_object_809A2E40);
    R(3) = R(28) + 812;
    R(6) = R(28) + 824;
    R(5) = R(28) + 836;
    NV_R(27, gm_u32(R(28) + 812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 956;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 88;
    R(10) = gm_u32(R(28) + 824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 836);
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
    BL(0x809D73B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 88;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 30112;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 72;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 88, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809D7410u, __register_global_object_809A2E40);
    R(3) = R(28) + 848;
    R(6) = R(28) + 860;
    R(5) = R(28) + 872;
    NV_R(27, gm_u32(R(28) + 848));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 992;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 152;
    R(10) = gm_u32(R(28) + 860);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 872);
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
    BL(0x809D7470u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 152;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 30112;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 136;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 152, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809D74CCu, __register_global_object_809A2E40);
    R(3) = R(28) + 884;
    R(6) = R(28) + 896;
    R(5) = R(28) + 908;
    NV_R(27, gm_u32(R(28) + 884));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1032;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 216;
    R(10) = gm_u32(R(28) + 896);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 908);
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
    BL(0x809D752Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 216;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 30112;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 200;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 216, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809D7588u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* 0x809D7720: the profile's build (EN_CHOROBON): new daEnChorobon_c, its constructor inlined (the vtable 0x80AE0678) */
static void enc_build(GM_CTX) {
    I2_FN(0x809D7720u);
    R(3) = 1728;
    BL(0x809D773Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809D774Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = ENC_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809D7760u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809D7770u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x809D777Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(31) + 1468;
        R(4) = ENC_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x809D7790u, fn_800C0D70);
    }
    R(3) = R(31);
}

/* 0x809D77B0: daEnChorobon_c::create (vtable 0x80AE0678 + 0x8) */
static void enc_create(GM_CTX) {
    I2_FN(0x809D77B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENC_RO_ED20);
    NV_R(30, R(3));
    BL(0x809D77D4u, hle_fn_3_34B50);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 80);
        R(0) = 2;
        STFS(R(30) + AC_SCALE_X, 0);
        R(4) = R(30);
        R(3) = R(30) + 328;
        R(5) = R(31) + 0;
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
        gm_set_u8(R(30) + 877, (uint8_t)R(0));
        BL(0x809D7808u, hle_ActivePhysics_InitWithStruct);
    } else {
        R(3) = R(31) + 72;
        R(0) = 3;
        LFS(0, R(3) + 4);
        R(4) = R(30);
        STFS(R(30) + AC_SCALE_X, 0);
        R(3) = R(30) + 328;
        R(5) = R(31) + 36;
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
        gm_set_u8(R(30) + 877, (uint8_t)R(0));
        BL(0x809D7838u, hle_ActivePhysics_InitWithStruct);
    }
    R(0) = 1;
    gm_set_u8(R(30) + 486, (uint8_t)R(0));
    R(3) = R(30) + 328;
    BL(0x809D7848u, hle_ActivePhysics_AddToList);
    R(3) = 0x80430000u;
    LFS(3, R(31) + 84);
    LFS(1, F_80);
    R(3) = 0x80430000u;
    LFS(0, R(31) + 88);
    R(0) = 0;
    LFS(2, F_256);
    R(3) = R(30) + 1156;
    FS(0, F(0) + F(1));
    STFS(R(30) + 208, 3);
    R(4) = 0;
    R(5) = 7;
    STFS(R(30) + 212, 3);
    R(6) = 7;
    STFS(R(30) + 216, 3);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 3);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(30) + 824, 2);
    STFS(R(30) + 828, 2);
    STFS(R(30) + 832, 0);
    STFS(R(30) + 836, 0);
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 3);
    STFS(R(30) + 808, 1);
    STFS(R(30) + 812, 2);
    BL(0x809D78C8u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(3) = R(30);
    BL(0x809D78D0u, hle_fn_3_34FF0);
    R(0) = gm_u32(R(30) + AC_PROPERTIES);
    R(3) = R(30);
    R(0) = R(0) | 0x80u;
    gm_set_u32(R(30) + AC_PROPERTIES, R(0));
    R(4) = ENC_SID_MOVE;
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D78F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809D7920: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void enc_createModel_7920(GM_CTX) {
    I2_FN(0x809D7920u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, ENC_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809D7960u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 32;
    R(3) = R(3) + 4;
    BL(0x809D7978u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 32;
    BL(0x809D7988u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809D79ACu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809D79B4u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 44;
    BL(0x809D79C0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809D79E0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x809D79E8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809D7A10: daEnChorobon_c::execute (vtable 0x80AE0678 + 0x20) */
static void enc_execute(GM_CTX) {
    I2_FN(0x809D7A10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809D7A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, F_1_ED68);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
    } else {
        R(3) = ENC_RO_ED68;
        LFS(0, R(3) + 4);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809D7A80u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D7AA0: daEnChorobon_c::finalUpdate (vtable 0x80AE0678 + 0x5C) */
static void enc_finalUpdate(GM_CTX) {
    hle_fn_3_34CE0(ctx, base); return;
}

/* 0x809D7AB0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1124, + 1128 (by use) */
static void enc_calcModel_7ab0(GM_CTX) {
    I2_FN(0x809D7AB0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 40, 0);
    STFS(sp + 44, 1);
    STFS(sp + 48, 2);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 40;
    st16(base, sp + 24, R(0));
    BL(0x809D7B04u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x809D7B18u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809D7B2Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809D7B40u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809D7B54u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809D7B60u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x809D7B84u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809D7B90u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809D7BB0: daEnChorobon_c::draw (vtable 0x80AE0678 + 0x2C) */
static void enc_draw(GM_CTX) {
    I2_FN(0x809D7BB0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D7BCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809D7BE0: daEnChorobon_c::doDelete (vtable 0x80AE0678 + 0x14) */
static void enc_doDelete(GM_CTX) {
    I2_FN(0x809D7BE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809D7BF8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1412);
        R(3) = R(31) + 1412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D7C18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D7C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D7C50: daEnChorobon_c::setIceAnm (vtable 0x80AE0678 + 0x230; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_setIceAnm(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(3) = R(3) + 1412;
    LFS(1, F_50);
    hle_setCurrentFrame__Q23m3d6fanm_cFf(ctx, base); return;
}

/* 0x809D7C60: daEnChorobon_c::createIceActor (vtable 0x80AE0678 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_createIceActor(GM_CTX) {
    I2_FN(0x809D7C60u);
    gptr sp = gm_frame_sp;
    R(7) = ENC_RO_ED20;
    LFS(3, R(7) + 100);
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(1, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 20, 0);
    LFS(0, R(7) + 96);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    if (CR_BIT(ctx, 2)) {
        FS(0, F(2) - F(0));
        STFS(sp + 8, 3);
        STFS(sp + 24, 0);
        STFS(sp + 12, 3);
        STFS(sp + 16, 3);
    } else {
        R(4) = R(7) + 72;
        LFS(1, R(4) + 4);
        FS(0, F(0) * F(1));
        FS(3, F(3) * F(1));
        FS(0, F(2) - F(0));
        STFS(sp + 8, 3);
        STFS(sp + 24, 0);
        STFS(sp + 12, 3);
        STFS(sp + 16, 3);
    }
    R(6) = 0;
    gm_set_u32(sp + 36, R(6));
    LFS(3, sp + 20);
    R(0) = 4099;
    gm_set_u32(sp + 40, R(6));
    R(4) = sp + 32;
    LFS(2, sp + 24);
    R(5) = 1;
    gm_set_u32(sp + 44, R(6));
    R(3) = R(3) + 1156;
    LFS(1, sp + 28);
    gm_set_u32(sp + 48, R(6));
    LFS(6, sp + 8);
    gm_set_u32(sp + 52, R(6));
    LFS(5, sp + 12);
    gm_set_u32(sp + 56, R(6));
    LFS(4, sp + 16);
    gm_set_u32(sp + 60, R(6));
    LFS(0, R(7) + 84);
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 6);
    STFS(sp + 52, 5);
    STFS(sp + 56, 4);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x809D7D88u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809D7DA4u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809D7DC0: not read further (by use): calls fn_800C10F0, fn_800C1580; fields + 4, + 172, + 176 */
static void enc_d7dc0(GM_CTX) {
    I2_FN(0x809D7DC0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(8) = ENC_RO_ED88;
    R(4) = sp + 8;
    R(6) = 1;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    R(7) = gm_u32(R(3) + FB_PARAM);
    R(3) = R(3) + 1468;
    R(0) = rotl32(R(7), 5) & 0x20u;
    R(7) = rotl32(R(7), 30) & 0x1Cu;
    R(0) = R(8) + R(0);
    LFS(1, R(7) + R(0));
    BL(0x809D7E14u, fn_800C10F0);
    R(3) = R(31) + 1468;
    BL(0x809D7E1Cu, fn_800C1580);
    R(3) = 0;
    R(0) = -1;
    gm_set_u8(R(31) + 1704, (uint8_t)R(3));
    gm_set_u32(R(31) + 1712, R(0));
    gm_set_u32(R(31) + 1708, R(0));
    gm_set_u32(R(31) + 1720, R(3));
}

/* 0x809D7E50: not read further (by use): calls fn_800C1230, fn_800C12B0, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul, fn_800B2ED0; fields + 4, + 260, + 1160, + 1524, + 1576, + 1704, + 1708, + 1712 */
static void enc_d7e50(GM_CTX) {
    I2_FN(0x809D7E50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1468;
    BL(0x809D7E70u, fn_800C1230);
    R(3) = sp + 24;
    R(4) = R(31) + 1468;
    BL(0x809D7E7Cu, fn_800C12B0);
    R(0) = gm_u32(R(31) + 1160);
    LFS(1, sp + 24);
    LFS(0, sp + 28);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    STFS(R(31) + AC_POS_X, 1);
    STFS(R(31) + AC_POS_Y, 0);
    if (CR_BIT(ctx, 1)) {
        return;
    }
    R(0) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1576;
    gm_set_u32(R(31) + 1712, R(0));
    R(12) = gm_u32(R(31) + 1576);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D7EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358E50;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D7ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1712);
    gm_set_u32(R(31) + 1708, R(3));
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(3), 1) == 0) {
            R(3) = gm_u32(R(31) + 1720);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 1720, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 1720);
    if (CMPS(R(0), 0) > 0) {
        R(0) = gm_u8(R(31) + 1704);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + FB_PARAM);
            R(3) = 1;
            gm_set_u8(R(31) + 1704, (uint8_t)R(3));
            R(0) = rotl32(R(0), 24) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(4) = 0x80430000u;
                R(3) = sp + 16;
                NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
                R(4) = R(31) + AC_POS_X;
                BL(0x809D7F38u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 16;
                R(4) = 541;
                R(6) = 0;
                BL(0x809D7F4Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            } else {
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
                R(4) = R(31) + AC_POS_X;
                BL(0x809D7F64u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 8;
                R(4) = 542;
                R(6) = 0;
                BL(0x809D7F78u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            }
            R(3) = 0x80AD0000u;
            LFS(1, R(31) + 1524);
            LFS(0, F_0_ED74);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(0) = 0;
                gm_set_u32(R(31) + 1716, R(0));
            } else {
                if (CR_BIT(ctx, 0)) {
                    R(0) = 1;
                    gm_set_u32(R(31) + 1716, R(0));
                } else {
                    R(3) = 2;
                    BL(0x809D7FB0u, fn_800B2ED0);
                    gm_set_u32(R(31) + 1716, R(3));
                }
            }
        }
    }
    R(0) = gm_u8(R(31) + 1704);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(31) + 1716);
        if (CMPS(R(0), 0) == 0) {
            R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
            R(0) = R(3) - 2048;
            st16(base, (R(31) + AC_ANGLE_Z), R(0));
        } else {
            R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
            R(0) = R(3) + 2048;
            st16(base, (R(31) + AC_ANGLE_Z), R(0));
        }
        R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(31) + 1720);
            R(0) = 0;
            gm_set_u8(R(31) + 1704, (uint8_t)R(0));
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 1720, R(0));
        }
    }
}

/* 0x809D8020: daEnChorobon_c::YoshiFumiJumpSet (vtable 0x80AE0678 + 0x258; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_YoshiFumiJumpSet(GM_CTX) {
    R(12) = gm_u32(R(4) + 96);
    R(5) = 0x80AD0000u;
    LFS(1, F_3);
    R(3) = R(4);
    R(12) = gm_u32(R(12) + 1020);
    R(5) = 0;
    LFS(2, R(4) + 232);
    R(4) = 1;
    R(6) = 0;
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809D8050: daEnChorobon_c::initializeState_Move (its StateID's, sinit) */
static void enc_initializeState_Move(GM_CTX) {
    I2_FN(0x809D8050u);
    gptr sp = gm_frame_sp;
    R(4) = ENC_DATA_0674;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x809D8078u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809D8090u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1412;
    LFS(1, F_1_ED70);
    BL(0x809D80A0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 4752);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x809D80B0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = 10;
    BL(0x809D80B8u, fn_800B2ED0);
    LFS(0, R(30) + 1452);
    R(0) = R(3) ^ 0x80000000u;
    R(4) = 0x43300000u;
    R(6) = 0x66660000u;
    FU(0) = fctiw_bits(F(0), 1);
    R(5) = 0x80AD0000u;
    R(7) = R(6) + 26215;
    gm_set_u32(sp + 36, R(0));
    { uint32_t ea_ = (R(5) - 4656); FU(2) = ld64(base, ea_); }
    R(3) = R(30) + 1412;
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(6) = gm_u32(sp + 20);
    gm_set_u32(sp + 32, R(4));
    R(6) = (((int64_t)(int32_t)R(7) * (int32_t)R(6)) >> 32);
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 24, R(4));
    FS(0, F(0) - F(2));
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (v_ >> 2); }
    R(4) = rotl32(R(0), 1) & 0x1u;
    R(0) = R(0) + R(4);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(1, F(1) * F(0));
    BL(0x809D8120u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x809D8140: daEnChorobon_c::finalizeState_Move (its StateID's, sinit) */
static void enc_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x809D8150: daEnChorobon_c::executeState_Move (its StateID's, sinit) */
static void enc_executeState_Move(GM_CTX) {
    I2_FN(0x809D8150u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809D8178u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809D8180u, hle_fn_3_35080);
}

/* 0x809D81A0: daEnChorobon_c::initializeState_DieFall (vtable 0x80AE0678 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_initializeState_DieFall(GM_CTX) {
    I2_FN(0x809D81A0u);
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    BL(0x809D81BCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = D_8042C1A4;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(3) = R(31);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    BL(0x809D81DCu, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x809D81F0: daEnChorobon_c::finalizeState_DieFall (vtable 0x80AE0678 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x809D8200: daEnChorobon_c::executeState_DieFall (vtable 0x80AE0678 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_executeState_DieFall(GM_CTX) {
    I2_FN(0x809D8200u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809D8228u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809D8230u, dieFall_Execute__5dEn_cFv_800A1830);
}

/* 0x809D8250: daEnChorobon_c::Normal_VsPlHitCheck (vtable 0x80AE0678 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_Normal_VsPlHitCheck(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(5) + 4);
    R(5) = 0;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809D8270: daEnChorobon_c::hitCallback_HipAttk (vtable 0x80AE0678 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x809D8270u);
    BL(0x809D8280u, hle_fn_3_35480);
    R(3) = 1;
}

/* 0x809D82A0: daEnChorobon_c::hitCallback_Screw (vtable 0x80AE0678 + 0x120; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_hitCallback_Screw(GM_CTX) {
    I2_FN(0x809D82A0u);
    BL(0x809D82B0u, hle_fn_3_35480);
    R(3) = 1;
}

/* 0x809D82D0: daEnChorobon_c::hitCallback_PenguinSlide (vtable 0x80AE0678 + 0x124; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_hitCallback_PenguinSlide(GM_CTX) {
    I2_FN(0x809D82D0u);
    BL(0x809D82E0u, hle_fn_3_35480);
    R(3) = 1;
}

/* 0x809D8300: daEnChorobon_c::Normal_VsYoshiHitCheck (vtable 0x80AE0678 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x809D8300u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x809D832Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x809D8344u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    }
}

/* 0x809D8360: daEnChorobon_c::hitCallback_YoshiHipAttk (vtable 0x80AE0678 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x809D8360u);
    R(4) = 0x80AD0000u;
    R(6) = 0;
    LFS(1, F_3);
    R(4) = 1;
    R(3) = gm_u32(R(5) + 4);
    R(5) = 0;
    R(12) = gm_u32(R(3) + 96);
    LFS(2, R(3) + 232);
    R(12) = gm_u32(R(12) + 1020);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D8398u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809D83B0: daEnChorobon_c::initializeState_Ice (vtable 0x80AE0678 + 0x1FC; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_initializeState_Ice(GM_CTX) {
    hle_ice_Begin__5dEn_cFv(ctx, base); return;
}

/* 0x809D83C0: daEnChorobon_c::finalizeState_Ice (vtable 0x80AE0678 + 0x204; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_finalizeState_Ice(GM_CTX) {
    hle_ice_End__5dEn_cFv(ctx, base); return;
}

/* 0x809D83D0: daEnChorobon_c::executeState_Ice (vtable 0x80AE0678 + 0x200; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_executeState_Ice(GM_CTX) {
    I2_FN(0x809D83D0u);
    NV_R(31, R(3));
    BL(0x809D83E8u, hle_fn_3_35080);
    R(3) = R(31);
    BL(0x809D83F0u, hle_ice_Execute__5dEn_cFv);
}

/* 0x809D8410: daEnChorobon_c::hitCallback_Slip (vtable 0x80AE0678 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x809D8420: daEnChorobon_c::hitCallback_Spin (vtable 0x80AE0678 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x809D8430: daEnChorobon_c::YoshiFumiScoreSet (vtable 0x80AE0678 + 0x25C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_YoshiFumiScoreSet(GM_CTX) {
    return;
}

/* 0x809D8440: daEnChorobon_c::dtor (vtable 0x80AE0678 + 0x48) */
static void enc_dtor(GM_CTX) {
    I2_FN(0x809D8440u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x5BCu; ctx->xer_ca = R(31) < a_; }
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
                            BL(0x809D849Cu, hle___dt__15dStateMgrBase_cFv);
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
                            BL(0x809D84B8u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(31);
        R(4) = D_809A2F20;
        R(5) = 8;
        R(6) = 7;
        BL(0x809D84D0u, __destroy_arr_802DCA98);
    }
    { uint32_t a_ = R(28); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809D84E0u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(28) + 1348;
    R(4) = -1;
    BL(0x809D84ECu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1316;
    R(4) = -1;
    BL(0x809D84F8u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x809D8504u, hle___dt__5dEn_cFv);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x809D8514u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x809D8540: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void enc_sinit(GM_CTX) {
    I2_FN(0x809D8540u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, ENC_PROFILE);
    R(3) = R(29) + 712;
    NV_R(26, gm_u32(R(29) + 712));
    R(6) = R(29) + 724;
    R(5) = R(29) + 736;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENC_BSS_3228);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 820;
    R(10) = gm_u32(R(29) + 724);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 736);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x809D85C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 104));
    NV_R(27, ENC_DATA_0A10);
    R(12) = gm_u32(sp + 108);
    R(11) = gm_u32(sp + 112);
    R(4) = D_809D87F0;
    R(10) = gm_u32(sp + 92);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 16, R(27));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809D862Cu, __register_global_object_809A2E40);
    R(5) = R(29) + 748;
    R(4) = R(29) + 760;
    R(3) = R(29) + 772;
    R(11) = gm_u32(R(29) + 748);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 856);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 760);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 772);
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
    BL(0x809D8688u, hle_fn_3_35AF0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x809D8698u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, ENC_DATA_09DC);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x809E0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 30640;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 64;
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
    BL(0x809D8704u, __register_global_object_809A2E40);
    R(5) = R(29) + 784;
    R(4) = R(29) + 796;
    R(3) = R(29) + 808;
    R(11) = gm_u32(R(29) + 784);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 888);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 796);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 808);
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
    BL(0x809D8760u, hle_fn_3_35AE0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x809D8770u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 30640;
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
    BL(0x809D87D0u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* 0x809D88B0: not read further (by use): no calls */
static void enc_d88b0(GM_CTX) {
    R(3) = D_80358004;
}

/* 0x809D88C0: not read further (by use): no calls */
static void enc_d88c0(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809D8BB0: the profile's build (EN_CHOROPU): new daEnChoropu_c, its constructor inlined (the vtable 0x80AE0B1C) */
static void ec2_build(GM_CTX) {
    I2_FN(0x809D8BB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2176;
    BL(0x809D8BCCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809D8BDCu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = EC2_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809D8BF0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x809D8C00u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1412);
        R(3) = R(28);
        BL(0x809D8C0Cu, hle___ct__Q23m3d6fanm_cFv);
        NV_R(27, R(29) + 1508);
        R(3) = EC2_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        R(0) = 1;
        gm_set_u32(R(29) + 1468, R(0));
        R(3) = R(27);
        BL(0x809D8C2Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 276, R(30));
        NV_R(28, R(29) + 1804);
        gm_set_u32(R(27) + 280, R(30));
        NV_R(31, D_80310ED8);
        R(3) = R(28);
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(27) + 0, R(31));
        BL(0x809D8C5Cu, hle___ct__Q23EGG6EffectFv);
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

/* 0x809D8CA0: daEnChoropu_c::create (vtable 0x80AE0B1C + 0x8) */
static void ec2_create(GM_CTX) {
    I2_FN(0x809D8CA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EC2_RO_EDE0);
    NV_R(30, R(3));
    BL(0x809D8CC4u, hle_fn_3_35FE0);
    LFS(0, R(31) + 88);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x809D8CE0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(1, R(31) + 96);
    R(4) = R(30);
    LFS(2, R(31) + 92);
    R(5) = R(31) + 0;
    LFS(0, R(31) + 100);
    R(7) = R(31) + 16;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(6) = 0;
    gm_set_u8(R(30) + 2156, (uint8_t)R(3));
    R(3) = R(30) + 492;
    STFS(R(30) + AC_POS_Z, 2);
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    BL(0x809D8D1Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 28;
    BL(0x809D8D2Cu, hle_ActivePhysics_InitWithStruct);
    LFS(3, R(31) + 104);
    R(5) = 2;
    LFS(5, R(31) + 96);
    R(0) = 0;
    LFS(4, R(31) + 100);
    LFS(2, R(30) + AC_POS_X);
    R(3) = R(30);
    LFS(1, R(30) + AC_POS_Y);
    R(4) = EC2_SID_HIDE;
    LFS(0, R(30) + AC_POS_Z);
    gm_set_u8(R(30) + 877, (uint8_t)R(5));
    STFS(R(30) + 800, 5);
    STFS(R(30) + 804, 4);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 1484, 2);
    STFS(R(30) + 1488, 1);
    STFS(R(30) + 1492, 0);
    gm_set_u8(R(30) + 2148, (uint8_t)R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D8D8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D8DB0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ec2_createModel_8db0(GM_CTX) {
    I2_FN(0x809D8DB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EC2_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809D8DF0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 24;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 44;
    R(3) = R(3) + 4;
    BL(0x809D8E08u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 44;
    BL(0x809D8E18u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809D8E3Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809D8E44u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 56;
    BL(0x809D8E50u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809D8E70u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x809D8E78u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809D8EA0: daEnChoropu_c::execute (vtable 0x80AE0B1C + 0x20) */
static void ec2_execute(GM_CTX) {
    I2_FN(0x809D8EA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809D8EC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809D8ED4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D8EF0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ec2_calcModel_8ef0(GM_CTX) {
    I2_FN(0x809D8EF0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EC2_RO_EDE0);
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
    BL(0x809D8F50u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809D8F64u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809D8F78u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 96);
    R(3) = sp + 88;
    LFS(2, R(31) + 108);
    FU(3) = FU(1);
    BL(0x809D8F8Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x809D8F9Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809D8FB0u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 96);
    R(3) = sp + 40;
    LFS(2, R(31) + 112);
    FU(3) = FU(1);
    BL(0x809D8FC4u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x809D8FD4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809D8FE8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x809D8FF4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x809D9000u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x809D900Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809D9030: daEnChoropu_c::draw (vtable 0x80AE0B1C + 0x2C) */
static void ec2_draw(GM_CTX) {
    I2_FN(0x809D9030u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D904Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809D9060: daEnChoropu_c::finalUpdate (vtable 0x80AE0B1C + 0x5C) */
static void ec2_finalUpdate(GM_CTX) {
    hle_fn_3_36120(ctx, base); return;
}

/* 0x809D9070: daEnChoropu_c::doDelete (vtable 0x80AE0B1C + 0x14) */
static void ec2_doDelete(GM_CTX) {
    I2_FN(0x809D9070u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809D9088u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1412);
        R(3) = R(31) + 1412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D90A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D90BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809D90E0: daEnChoropu_c::preDraw (vtable 0x80AE0B1C + 0x30) */
static void ec2_preDraw(GM_CTX) {
    I2_FN(0x809D90E0u);
    NV_R(31, R(3));
    BL(0x809D90F8u, hle_beforeDraw__5dEn_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(31) + 1468);
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x809D9130: daEnChoropu_c::Normal_VsEnHitCheck (vtable 0x80AE0B1C + 0xF4; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x809D9130u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EC2_BSS_32E8);
    NV_R(29, R(4));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809D916Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(30) + 272;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D9180u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D9248u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30) + 464;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D925Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(31) + 2148, (uint8_t)R(0));
        }
        return;
    }
    R(5) = gm_u8(R(31) + 840);
    LFS(1, R(29) + 92);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    int skip_22 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_EE40);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) skip_22 = 1;
    }
    if (!skip_22) {
        if (CMPU(R(5), 0x1u) != 0) {
            return;
        }
        R(3) = 0x80AD0000u;
        LFS(0, F_0_EE40);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            return;
        }
    }
    LFS(1, R(31) + AC_SPEED_X);
    R(3) = 0x80AD0000u;
    LFS(0, F_1_EE38);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0x43300000u;
        R(4) = D_8042C1A0;
        R(3) = 0x80AD0000u;
        R(4) = gm_u8(R(4) + R(5));
        gm_set_u32(sp + 8, R(0));
        R(0) = (int8_t)R(4);
        { uint32_t ea_ = (R(3) - 4520); FU(1) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = R(30) + 336;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D9230u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809D9290: daEnChoropu_c::Normal_VsPlHitCheck (vtable 0x80AE0B1C + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x809D9290u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x809D92C4u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x809D92DCu, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
        return;
    }
    if (CMPS(R(3), 1) == 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_EE40);
        R(3) = R(28);
        STFS(sp + 8, 0);
        R(4) = R(31);
        R(5) = sp + 8;
        R(6) = DEN_C_STATEID_DIEFUMI;
        STFS(sp + 12, 0);
        R(7) = 1;
        BL(0x809D9314u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
        return;
    }
    if (CMPS(R(3), 3) == 0) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = 1;
        BL(0x809D9330u, killByDieFall__5dEn_cFP13dStageActor_c_800A1190);
    }
}

/* 0x809D9350: daEnChoropu_c::Normal_VsYoshiHitCheck (vtable 0x80AE0B1C + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x809D9350u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x809D9384u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x809D939Cu, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
        return;
    }
    if (CMPS(R(3), 1) == 0) {
        R(3) = R(28);
        R(4) = R(31);
        BL(0x809D93B4u, fn_800A0FB0);
    }
}

/* 0x809D93E0: not read further (by use): no calls; fields + 96, + 172, + 232, + 236, + 840, + 916 */
static void ec2_d93e0(GM_CTX) {
    I2_FN(0x809D93E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, EC2_RO_EDE0);
    NV_R(28, R(4));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809D9420u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EC2_SID_APPEARREADY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D9438u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D945Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        NV_R(28, R(28) + 172);
        NV_R(30, gm_u8(R(3) + 0));
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 520);
        R(4) = R(28);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D947Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(28);
        R(5) = R(30);
        R(12) = gm_u32(R(12) + 528);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D9498u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(7) = R(29) + 128;
        R(9) = gm_u32(R(29) + 128);
        R(4) = gm_u32(R(7) + 8);
        R(0) = 1;
        gm_set_u32(sp + 16, R(4));
        R(3) = gm_u32(R(7) + 12);
        gm_set_u32(sp + 20, R(3));
        R(6) = gm_u32(R(7) + 16);
        R(5) = gm_u32(R(7) + 20);
        R(4) = gm_u32(R(7) + 24);
        R(8) = gm_u32(R(7) + 4);
        R(3) = gm_u32(R(7) + 28);
        gm_set_u32(sp + 36, R(3));
        R(3) = gm_u8(R(31) + 840);
        LFS(3, R(31) + AC_SPEED_X);
        gm_set_u32(sp + 8, R(9));
        LFS(2, R(31) + AC_SPEED_Y);
        gm_set_u32(sp + 12, R(8));
        LFS(1, sp + 16);
        LFS(0, sp + 20);
        gm_set_u32(sp + 24, R(6));
        gm_set_u32(sp + 28, R(5));
        gm_set_u32(sp + 32, R(4));
        STFS(sp + 8, 3);
        STFS(sp + 12, 2);
        gm_set_u8(sp + 36, (uint8_t)R(3));
        gm_set_u8(sp + 37, (uint8_t)R(30));
        gm_set_u8(R(31) + 1074, (uint8_t)R(0));
        STFS(R(31) + 1044, 3);
        STFS(R(31) + 1048, 2);
        STFS(R(31) + 1052, 1);
        STFS(R(31) + 1056, 0);
        gm_set_u32(R(31) + 1060, R(6));
        gm_set_u32(R(31) + 1064, R(5));
        gm_set_u32(R(31) + 1068, R(4));
        gm_set_u8(R(31) + 1072, (uint8_t)R(3));
        gm_set_u8(R(31) + 1073, (uint8_t)R(30));
        return;
    }
    LFS(1, R(28) + 172);
    LFS(0, R(31) + AC_POS_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(29) + 160);
        STFS(R(31) + AC_SPEED_X, 0);
    } else {
        LFS(0, R(29) + 164);
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80358044;
    ctx->ctr = R(12);
    { ctx->lr = 0x809D9570u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809D9590: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172, + 176 */
static void ec2_d9590(GM_CTX) {
    I2_FN(0x809D9590u);
    R(4) = 0x80AD0000u;
    R(5) = EC2_RO_EE28;
    LFS(31, F_160);
    LFS(30, R(5) + 4);
    NV_R(31, 1);
    NV_R(30, 0x80430000u);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(29);
        BL(0x809D95E8u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(29) & 0xFFu;
            R(4) = gm_u8(R(30) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(4) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(3) + 172);
                LFS(0, R(28) + AC_POS_X);
                FS(0, F(1) - F(0));
                FU(0) = FU(0) & ~0x8000000000000000ull;
                F(0) = frsp(F(0));
                cr_fcmp(ctx, 0, F(0), F(30));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, R(3) + 176);
                    LFS(0, R(28) + AC_POS_Y);
                    FS(0, F(1) - F(0));
                    FU(0) = FU(0) & ~0x8000000000000000ull;
                    F(0) = frsp(F(0));
                    cr_fcmp(ctx, 0, F(0), F(31));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x809D9690: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, abs; fields + 258 */
static void ec2_d9690(GM_CTX) {
    I2_FN(0x809D9690u);
    R(4) = R(3) + AC_POS_X;
    NV_R(29, R(3));
    BL(0x809D96B4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(6) = rotl32(R(3), 1) & 0x1FEu;
    R(7) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    R(5) = D_8042C1A8;
    R(4) = D_8042C1A4;
    R(0) = (int16_t)ld16(base, (R(5) + R(6)));
    NV_R(30, (int16_t)ld16(base, (R(4) + R(6))));
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(0) = R(7) + R(0);
    R(3) = R(30);
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    BL(0x809D96E8u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    BL(0x809D96F4u, abs_802DE514);
    if (CMPS(R(3), R(31)) >= 0) {
        st16(base, (R(29) + AC_ANGLE_Y), R(30));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x809D9730: not read further (by use): calls SmoothRotation__FPsss; fields + 840 */
static void ec2_d9730(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = D_8042C1A4;
    R(5) = 1536;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(3) + AC_ANGLE_Y;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    hle_SmoothRotation__FPsss(ctx, base); return;
}

/* 0x809D9750: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, ec2_da990; fields + 96, + 840, + 2156 */
static void ec2_d9750(GM_CTX) {
    I2_FN(0x809D9750u);
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 840);
    gm_set_u8(R(3) + 2156, (uint8_t)R(0));
    BL(0x809D9774u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = gm_u8(R(31) + 2156);
    R(4) = R(3) & 0xFFu;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    if (CMPU(R(4), R(0)) != 0) {
        R(3) = R(31);
        BL(0x809D9790u, hle_fn_3_37BC0);
        gm_set_u32(R(31) + 2100, R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = EC2_SID_SLIPTURN;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D97B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809D97D0: daEnChoropu_c::initializeState_Hide (its StateID's, sinit) */
static void ec2_initializeState_Hide(GM_CTX) {
    return;
}

/* 0x809D97E0: daEnChoropu_c::finalizeState_Hide (its StateID's, sinit) */
static void ec2_finalizeState_Hide(GM_CTX) {
    return;
}

/* 0x809D97F0: daEnChoropu_c::executeState_Hide (its StateID's, sinit) */
static void ec2_executeState_Hide(GM_CTX) {
    I2_FN(0x809D97F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x809D9814u, hle_fn_3_367C0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EC2_SID_APPEARREADY;
        ctx->ctr = R(12);
        { ctx->lr = 0x809D9838u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(3) + 96);
    R(4) = EC2_SID_APPEARREADY;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809D9854u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809D9870: daEnChoropu_c::initializeState_AppearReady (its StateID's, sinit) */
static void ec2_initializeState_AppearReady(GM_CTX) {
    I2_FN(0x809D9870u);
    gptr sp = gm_frame_sp;
    R(5) = 30;
    R(4) = 1;
    R(0) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(R(3) + 1472, R(5));
    R(5) = R(3);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 864, R(4));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(5) + 172;
        BL(0x809D98B4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 537;
        R(6) = 0;
        BL(0x809D98C8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
}

/* 0x809D98E0: daEnChoropu_c::finalizeState_AppearReady (its StateID's, sinit) */
static void ec2_finalizeState_AppearReady(GM_CTX) {
    return;
}

/* 0x809D98F0: daEnChoropu_c::executeState_AppearReady (its StateID's, sinit) */
static void ec2_executeState_AppearReady(GM_CTX) {
    I2_FN(0x809D98F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EC2_PROFILE);
    NV_R(29, EC2_RO_EDE0);
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(4) = gm_u32(R(3) + 1472);
            { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 1472, R(0));
            if (!CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(3) + 96);
                R(4) = EC2_SID_APPEAR;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809D9B34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(29) + 100);
        R(4) = R(30) + 64;
        LFS(0, R(3) + 176);
        R(6) = sp + 28;
        LFS(2, R(3) + 172);
        R(5) = 0;
        FS(1, F(1) + F(0));
        LFS(0, R(29) + 172);
        STFS(sp + 28, 2);
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        { uint32_t ea_ = R(3) + 1508; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D9984u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 1472);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 1472, R(0));
        if (CR_BIT(ctx, 1)) {
            return;
        }
        LFS(1, R(31) + AC_POS_Y);
        R(3) = R(30) + 84;
        LFS(0, R(31) + 212);
        R(5) = sp + 16;
        LFS(2, R(31) + AC_POS_X);
        R(4) = 0;
        FS(1, F(1) + F(0));
        LFS(0, R(29) + 172);
        STFS(sp + 16, 2);
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        BL(0x809D99CCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = R(30) + 100;
        R(5) = sp + 16;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x809D99E4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(31) + AC_POS_X;
        BL(0x809D99F8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 538;
        R(6) = 0;
        BL(0x809D9A0Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        LFS(0, R(31) + 1488);
        R(4) = 0x80430000u;
        LFS(1, R(31) + 1484);
        NV_R(30, 0x80430000u);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(6) = gm_u8(D_80429D28);
        FU(1) = fctiw_bits(F(1), 1);
        R(3) = gm_u32(DBG_C_M_BG_P);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(1)); }
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 44);
        R(5) = gm_u32(sp + 52);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x809D9A4Cu, hle_CoinGetBitCheck__5dBg_cFUsUsi);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(31) + AC_POS_Y);
            R(5) = R(31) + 2136;
            LFS(0, R(31) + 212);
            R(3) = 350;
            LFS(2, R(31) + AC_POS_X);
            R(4) = 0;
            FS(1, F(1) + F(0));
            LFS(0, R(29) + 96);
            STFS(R(31) + 2136, 2);
            R(6) = 0;
            R(7) = 0;
            STFS(R(31) + 2140, 1);
            STFS(R(31) + 2144, 0);
            BL(0x809D9A94u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
            LFS(0, R(31) + 1488);
            LFS(1, R(31) + 1484);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(3) = gm_u32(R(30) - 25136);
            FU(1) = fctiw_bits(F(1), 1);
            R(6) = gm_u8(R(31) + 911);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 48; st64(base, ea_, FU(1)); }
            { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 52);
            R(5) = gm_u32(sp + 44);
            R(4) = R(4) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x809D9ACCu, hle_CoinGetBitSet__5dBg_cFUsUsi);
        }
        R(3) = R(31) + 328;
        BL(0x809D9AD4u, hle_ActivePhysics_AddToList);
        R(3) = 0;
        R(0) = 2;
        gm_set_u32(R(31) + 1468, R(3));
        gm_set_u32(R(31) + 1472, R(3));
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(3) = R(3) + 328;
    BL(0x809D9AF4u, hle_ActivePhysics_AddToList);
    R(3) = 0;
    R(0) = 2;
    gm_set_u32(R(31) + 1468, R(3));
    gm_set_u32(R(31) + 1472, R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x809D9B50: daEnChoropu_c::initializeState_Appear (its StateID's, sinit) */
static void ec2_initializeState_Appear(GM_CTX) {
    I2_FN(0x809D9B50u);
    gptr sp = gm_frame_sp;
    R(4) = EC2_DATA_0AC0;
    NV_R(31, EC2_RO_EDE0);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x809D9B80u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x809D9B98u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x809D9BA8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 88);
    R(3) = R(30) + 1412;
    BL(0x809D9BB4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 96);
        LFS(0, R(31) + 160);
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_SPEED_Z, 1);
    } else {
        LFS(0, R(31) + 96);
        STFS(R(30) + AC_SPEED_X, 0);
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_SPEED_Z, 0);
    }
}

/* 0x809D9C00: daEnChoropu_c::finalizeState_Appear (its StateID's, sinit) */
static void ec2_finalizeState_Appear(GM_CTX) {
    return;
}

/* 0x809D9C10: daEnChoropu_c::executeState_Appear (its StateID's, sinit) */
static void ec2_executeState_Appear(GM_CTX) {
    I2_FN(0x809D9C10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809D9C38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809D9C40u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809D9C48u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809D9C50u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_EE40);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = EC2_SID_LANDON;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809D9C80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809D9CA0: daEnChoropu_c::initializeState_LandOn (its StateID's, sinit) */
static void ec2_initializeState_LandOn(GM_CTX) {
    I2_FN(0x809D9CA0u);
    gptr sp = gm_frame_sp;
    R(4) = EC2_DATA_0ACC;
    NV_R(31, EC2_RO_EDE0);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x809D9CD0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x809D9CE8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x809D9CF8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 88);
    R(3) = R(30) + 1412;
    BL(0x809D9D04u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 176);
    STFS(sp + 36, 1);
    R(3) = EC2_DATA_0AD8;
    LFS(0, R(31) + 172);
    R(5) = sp + 24;
    STFS(sp + 40, 1);
    R(7) = sp + 36;
    R(4) = 0;
    R(6) = 0;
    STFS(sp + 44, 1);
    LFS(2, R(30) + AC_POS_Y);
    LFS(1, R(30) + AC_POS_X);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    STFS(sp + 32, 0);
    BL(0x809D9D48u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x809D9D5Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 16;
    R(4) = 539;
    R(6) = 0;
    BL(0x809D9D70u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = 10;
    R(0) = 1;
    gm_set_u32(R(30) + 1472, R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x809D9DA0: daEnChoropu_c::finalizeState_LandOn (its StateID's, sinit) */
static void ec2_finalizeState_LandOn(GM_CTX) {
    return;
}

/* 0x809D9DB0: daEnChoropu_c::executeState_LandOn (its StateID's, sinit) */
static void ec2_executeState_LandOn(GM_CTX) {
    I2_FN(0x809D9DB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809D9DD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809D9DE0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809D9DE8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809D9DF0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_EE40);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31);
            BL(0x809D9E50u, hle_fn_3_368C0);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EC2_SID_RUN;
                ctx->ctr = R(12);
                { ctx->lr = 0x809D9E74u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(31) + 1344;
                R(4) = EC2_DATA_0A80;
                BL(0x809D9E84u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 8, R(3));
                R(3) = R(31) + 1412;
                R(4) = R(31) + 1348;
                R(5) = sp + 8;
                R(6) = 0;
                BL(0x809D9E9Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                R(4) = 0x80AD0000u;
                R(3) = R(31) + 1348;
                LFS(1, F_0_EE40);
                R(4) = R(31) + 1412;
                BL(0x809D9EB0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                R(4) = 0x80AD0000u;
                R(3) = R(31) + 1412;
                LFS(1, F_0_8);
                BL(0x809D9EC0u, hle_setUpdateRate__Q23m3d6banm_cFf);
            }
            return;
        }
        return;
    }
    R(3) = gm_u32(R(31) + 1472);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1472, R(0));
    if (CR_BIT(ctx, 1)) {
        return;
    }
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x809D9E38u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = 2;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x809D9EE0: daEnChoropu_c::initializeState_Run (its StateID's, sinit) */
static void ec2_initializeState_Run(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(8) = EC2_RO_EDE0;
    R(4) = 0x80AE0000u;
    R(5) = R(8) + 72;
    R(7) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = R(8) + 64;
    LFS(1, R(5) + 12);
    LFS(0, R(6) + R(7));
    R(6) = R(4) + 2648;
    STFS(R(3) + AC_SPEED_X, 0);
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    LFS(4, R(8) + 184);
    R(5) = 0;
    STFS(EC2_DATA_0A58, 1);
    R(4) = 10;
    LFS(1, R(8) + 180);
    STFS(R(6) + 4, 0);
    R(0) = 1;
    LFS(5, R(6) + R(7));
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + AC_SPEED_MAX_X, 5);
    STFS(R(3) + AC_ACCEL_F, 4);
    STFS(R(3) + 1496, 3);
    STFS(R(3) + 1500, 2);
    STFS(R(3) + 1504, 0);
    gm_set_u8(R(3) + 2168, (uint8_t)R(5));
    gm_set_u32(R(3) + 1472, R(4));
    gm_set_u8(R(3) + 2169, (uint8_t)R(0));
    R(3) = R(3) + 1412;
    hle_setUpdateRate__Q23m3d6banm_cFf(ctx, base); return;
}

/* 0x809D9F70: daEnChoropu_c::finalizeState_Run (its StateID's, sinit) */
static void ec2_finalizeState_Run(GM_CTX) {
    return;
}

/* 0x809D9F80: daEnChoropu_c::executeState_Run (its StateID's, sinit) */
static void ec2_executeState_Run(GM_CTX) {
    I2_FN(0x809D9F80u);
    gptr sp = gm_frame_sp;
    NV_R(31, EC2_RO_EDE0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809D9FB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x809D9FBCu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x809D9FC4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809D9FCCu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x809D9FD4u, hle_fn_3_37F60);
    R(3) = R(30) + 1412;
    BL(0x809D9FDCu, hle_getUpdateRate__Q23m3d6banm_cFv);
    LFS(2, R(31) + 188);
    LFS(0, R(31) + 192);
    FS(1, F(2) + F(1));
    if (wm_fge(GM_PASS, 1, 0)) {
        FU(1) = FU(0);
    }
    R(3) = R(30) + 1412;
    BL(0x809DA000u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30) + 492;
    BL(0x809DA008u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_23 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 2169);
        LFS(0, R(31) + 96);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(30) + AC_SPEED_Y, 0);
        if (!CR_BIT(ctx, 2)) {
            skip_23 = 1;
        }
        if (!skip_23) {
            LFS(1, R(31) + 196);
            STFS(sp + 28, 1);
            R(3) = EC2_DATA_0AD8;
            LFS(0, R(31) + 172);
            R(5) = sp + 16;
            STFS(sp + 32, 1);
            R(7) = sp + 28;
            R(4) = 0;
            R(6) = 0;
            STFS(sp + 36, 1);
            LFS(2, R(30) + AC_POS_Y);
            LFS(1, R(30) + AC_POS_X);
            STFS(sp + 16, 1);
            STFS(sp + 20, 2);
            STFS(sp + 24, 0);
            BL(0x809DA068u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(4) = R(30) + AC_POS_X;
            BL(0x809DA07Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 539;
            R(6) = 0;
            BL(0x809DA090u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            R(0) = 1;
            gm_set_u8(R(30) + 2169, (uint8_t)R(0));
            skip_23 = 1;
        }
    }
    if (!skip_23) {
        R(0) = 0;
        gm_set_u8(R(30) + 2169, (uint8_t)R(0));
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x809DA0B0u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EC2_SID_CRASH;
        ctx->ctr = R(12);
        { ctx->lr = 0x809DA0D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(30) + 1472);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 1472, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u8(R(30) + 2168);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 1;
            R(0) = 0;
            gm_set_u8(R(30) + 2168, (uint8_t)R(3));
            gm_set_u32(R(30) + 1472, R(0));
        }
    }
    R(0) = gm_u8(R(30) + 2168);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 492;
        BL(0x809DA118u, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x809DA128u, hle_fn_3_36980);
        }
    }
}

/* 0x809DA140: daEnChoropu_c::initializeState_Crash (its StateID's, sinit) */
static void ec2_initializeState_Crash(GM_CTX) {
    I2_FN(0x809DA140u);
    gptr sp = gm_frame_sp;
    NV_R(31, EC2_RO_EDE0);
    NV_R(30, R(3));
    LFS(0, R(31) + 204);
    LFS(1, R(3) + AC_SPEED_X);
    LFS(2, R(31) + 200);
    STFS(R(3) + AC_SPEED_Y, 0);
    FS(2, F(2) * F(1));
    LFS(1, R(31) + 192);
    STFS(R(3) + AC_SPEED_X, 2);
    R(3) = R(3) + 1412;
    BL(0x809DA184u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u8(R(30) + 840);
    if (CMPS(R(0), 0) != 0) {
        LFS(3, R(31) + 208);
    } else {
        LFS(3, R(31) + 212);
    }
    LFS(2, R(30) + AC_POS_Y);
    LFS(1, R(30) + 212);
    R(3) = EC2_DATA_0AF0;
    LFS(0, R(30) + AC_POS_X);
    R(5) = sp + 16;
    FS(2, F(2) + F(1));
    LFS(1, R(31) + 216);
    FS(3, F(0) + F(3));
    LFS(0, R(31) + 172);
    STFS(sp + 24, 0);
    R(4) = 0;
    FS(0, F(1) + F(2));
    STFS(sp + 16, 3);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 20, 0);
    BL(0x809DA1E4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x809DA1F8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 540;
    R(6) = 0;
    BL(0x809DA20Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809DA230: daEnChoropu_c::finalizeState_Crash (its StateID's, sinit) */
static void ec2_finalizeState_Crash(GM_CTX) {
    return;
}

/* 0x809DA240: daEnChoropu_c::executeState_Crash (its StateID's, sinit) */
static void ec2_executeState_Crash(GM_CTX) {
    I2_FN(0x809DA240u);
    gptr sp = gm_frame_sp;
    NV_R(31, EC2_RO_EDE0);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809DA278u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x809DA280u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x809DA288u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x809DA290u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x809DA29Cu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 96);
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(3) = R(29) + 492;
    BL(0x809DA2B4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 196);
        STFS(sp + 28, 1);
        R(3) = EC2_DATA_0AD8;
        LFS(0, R(31) + 172);
        R(5) = sp + 16;
        STFS(sp + 32, 1);
        R(7) = sp + 28;
        R(4) = 0;
        R(6) = 0;
        STFS(sp + 36, 1);
        LFS(2, R(29) + AC_POS_Y);
        LFS(1, R(29) + AC_POS_X);
        STFS(sp + 16, 1);
        STFS(sp + 20, 2);
        STFS(sp + 24, 0);
        BL(0x809DA300u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(29) + AC_POS_X;
        BL(0x809DA314u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 539;
        R(6) = 0;
        BL(0x809DA328u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        LFS(0, R(31) + 96);
        STFS(R(29) + AC_SPEED_Y, 0);
        R(3) = R(29);
        R(4) = EC2_SID_CRASHAFTER;
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809DA34Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809DA370: daEnChoropu_c::initializeState_CrashAfter (its StateID's, sinit) */
static void ec2_initializeState_CrashAfter(GM_CTX) {
    I2_FN(0x809DA370u);
    R(4) = 0x80AD0000u;
    LFS(1, F_0_8);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x809DA394u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = 0x80AD0000u;
    R(0) = 1;
    LFS(0, F_0_EE40);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x809DA3D0: daEnChoropu_c::finalizeState_CrashAfter (its StateID's, sinit) */
static void ec2_finalizeState_CrashAfter(GM_CTX) {
    return;
}

/* 0x809DA3E0: daEnChoropu_c::executeState_CrashAfter (its StateID's, sinit) */
static void ec2_executeState_CrashAfter(GM_CTX) {
    I2_FN(0x809DA3E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809DA408u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809DA410u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809DA418u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809DA420u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_EE40);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31);
            BL(0x809DA49Cu, hle_fn_3_36960);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(0) = 3;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EC2_SID_RUN;
            ctx->ctr = R(12);
            { ctx->lr = 0x809DA4CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        return;
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = R(31);
    gm_set_u8(R(31) + 2156, (uint8_t)R(0));
    R(4) = R(31) + AC_POS_X;
    BL(0x809DA468u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = gm_u8(R(31) + 2156);
    R(4) = R(3) & 0xFFu;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    if (CMPU(R(4), R(0)) != 0) {
        R(0) = 2;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(0) = 3;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x809DA4E0: daEnChoropu_c::initializeState_SlipTurn (its StateID's, sinit) */
static void ec2_initializeState_SlipTurn(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 864, R(0));
    gm_set_u8(R(3) + 2132, (uint8_t)R(0));
}

/* 0x809DA4F0: daEnChoropu_c::finalizeState_SlipTurn (its StateID's, sinit) */
static void ec2_finalizeState_SlipTurn(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_EE40);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x809DA510: daEnChoropu_c::executeState_SlipTurn (its StateID's, sinit) */
static void ec2_executeState_SlipTurn(GM_CTX) {
    I2_FN(0x809DA510u);
    NV_R(31, R(3));
    NV_R(30, EC2_RO_EDE0);
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809DA554u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809DA55Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809DA564u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809DA56Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + 96);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x809DA588u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 2132);
        LFS(0, R(30) + 96);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(31) + AC_SPEED_X, 0);
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 180);
            R(3) = R(31) + 1412;
            BL(0x809DA5B0u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(0) = 6;
            gm_set_u32(R(31) + 864, R(0));
        } else {
            LFS(1, R(30) + 192);
            R(3) = R(31) + 1412;
            BL(0x809DA5C8u, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
    }
    R(3) = R(31);
    BL(0x809DA5D0u, hle_fn_3_37F60);
    R(0) = gm_u8(R(31) + 2148);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 2132);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(30) + 96);
            R(3) = R(31) + 1412;
            STFS(R(31) + AC_SPEED_X, 0);
            LFS(1, R(30) + 180);
            BL(0x809DA5FCu, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = 0;
            R(0) = 6;
            gm_set_u8(R(31) + 2148, (uint8_t)R(3));
            gm_set_u32(R(31) + 864, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(1, R(31) + 2128);
            LFS(0, R(30) + 96);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(3) = R(31) + 1412;
                BL(0x809DA7E0u, hle_getUpdateRate__Q23m3d6banm_cFv);
                LFS(2, R(31) + 2128);
                LFS(0, R(30) + 192);
                FS(1, F(2) + F(1));
                if (wm_fge(GM_PASS, 1, 0)) {
                    FU(1) = FU(0);
                }
                R(3) = R(31) + 1412;
                BL(0x809DA804u, hle_setUpdateRate__Q23m3d6banm_cFf);
            }
            LFS(1, R(31) + AC_SPEED_X);
            LFS(0, R(31) + 2124);
            LFS(2, R(31) + 2116);
            FS(0, F(1) + F(0));
            FU(1) = FU(2) & ~0x8000000000000000ull;
            STFS(R(31) + AC_SPEED_X, 0);
            FU(2) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(1));
            F(1) = frsp(F(2));
            if (wm_fge(GM_PASS, 1, 0)) {
                LFS(0, R(31) + 2120);
                STFS(R(31) + AC_SPEED_X, 0);
            }
            LFS(1, R(31) + 2120);
            LFS(0, R(30) + 96);
            cr_fcmp(ctx, 0, F(1), F(0));
            int skip_24 = 0;
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(31) + AC_SPEED_X);
                if (wm_fge(GM_PASS, 1, 0)) skip_24 = 1;
            }
            if (!skip_24) {
                LFS(1, R(31) + 2120);
                LFS(0, R(30) + 96);
                if (!wm_fle(GM_PASS, 1, 0)) {
                    return;
                }
                LFS(0, R(31) + AC_SPEED_X);
                if (!wm_fle(GM_PASS, 1, 0)) {
                    return;
                }
            }
            R(0) = 3;
            gm_set_u32(R(31) + 864, R(0));
            R(3) = R(31) + 1412;
            BL(0x809DA890u, hle_getUpdateRate__Q23m3d6banm_cFv);
            F(3) = frsp(F(1));
            LFS(2, R(30) + 180);
            LFS(4, R(30) + 96);
            LFS(0, R(30) + 160);
            FS(2, F(3) - F(2));
            STFS(R(31) + 1476, 1);
            STFS(R(31) + AC_SPEED_X, 4);
            FS(0, F(2) / F(0));
            STFS(R(31) + 1480, 0);
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            LFS(1, R(30) + 180);
            R(3) = R(31) + 1476;
            LFS(2, R(31) + 1480);
            BL(0x809DA8C8u, fn_8015F470);
            LFS(1, R(31) + 1476);
            NV_R(30, R(3));
            R(3) = R(31) + 1412;
            BL(0x809DA8D8u, hle_setUpdateRate__Q23m3d6banm_cFf);
            if (CMPS(R(30), 0) == 0) {
                return;
            }
            R(0) = 4;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(0) = gm_u8(R(31) + 840);
            R(3) = R(31);
            gm_set_u8(R(31) + 2156, (uint8_t)R(0));
            R(4) = R(31) + AC_POS_X;
            BL(0x809DA900u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
            R(0) = gm_u8(R(31) + 2156);
            R(4) = R(3) & 0xFFu;
            gm_set_u8(R(31) + 840, (uint8_t)R(3));
            if (CMPU(R(4), R(0)) != 0) {
                R(0) = 5;
                gm_set_u32(R(31) + 864, R(0));
                return;
            }
            R(0) = 6;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            R(3) = R(31);
            BL(0x809DA934u, hle_fn_3_36960);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(0) = 6;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 6) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EC2_SID_RUN;
            ctx->ctr = R(12);
            { ctx->lr = 0x809DA964u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        return;
    }
    R(3) = R(31);
    BL(0x809DA64Cu, hle_fn_3_36960);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    LFS(2, R(31) + AC_SPEED_X);
    R(3) = 0;
    LFS(0, R(30) + 220);
    R(0) = 2;
    LFS(1, R(30) + 96);
    FS(0, F(2) / F(0));
    gm_set_u8(R(31) + 2132, (uint8_t)R(3));
    gm_set_u32(R(31) + 864, R(0));
    STFS(R(31) + 2116, 2);
    STFS(R(31) + 2124, 1);
    STFS(R(31) + 2128, 1);
    cr_fcmp(ctx, 0, F(1), F(2));
    STFS(R(31) + 2120, 0);
    if (!CR_BIT(ctx, 2)) {
        FU(2) = FU(2) & ~0x8000000000000000ull;
        LFS(1, R(30) + 228);
        LFS(0, R(30) + 224);
        F(2) = frsp(F(2));
        FS(1, F(2) / F(1));
        FS(31, F(0) * F(1));
    } else {
        LFS(31, R(30) + 88);
    }
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_25 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809DA6C0u, hle_fn_3_37CF0);
        LFS(0, R(3) + 0);
        LFS(1, R(31) + AC_POS_X);
        FS(2, F(31) + F(0));
        LFS(0, R(30) + 96);
        FS(4, F(2) - F(1));
        cr_fcmp(ctx, 0, F(4), F(0));
        if (!CR_BIT(ctx, 0)) {
            skip_25 = 1;
        }
        if (!skip_25) {
            FU(4) = FU(4) ^ 0x8000000000000000ull;
            skip_25 = 1;
        }
    }
    if (!skip_25) {
        R(3) = R(31);
        BL(0x809DA6ECu, hle_fn_3_37CF0);
        LFS(0, R(3) + 0);
        LFS(1, R(31) + AC_POS_X);
        FS(2, F(0) - F(31));
        LFS(0, R(30) + 96);
        FS(1, F(1) - F(2));
        FU(4) = FU(1) ^ 0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(4), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(4) = FU(4) ^ 0x8000000000000000ull;
        }
    }
    LFS(0, R(30) + 96);
    cr_fcmp(ctx, 0, F(0), F(4));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(30) + 216);
        R(3) = R(31) + 1412;
        LFS(3, R(31) + 2116);
        FS(0, F(2) * F(4));
        LFS(1, R(31) + 2120);
        FS(2, F(2) * F(3));
        FS(3, F(1) - F(3));
        FS(2, F(2) * F(3));
        FS(1, F(3) * F(3));
        FS(1, F(2) + F(1));
        FS(0, F(1) / F(0));
        STFS(R(31) + 2124, 0);
        FS(30, F(3) / F(0));
        BL(0x809DA754u, hle_getUpdateRate__Q23m3d6banm_cFv);
        FU(31) = FU(1);
        R(3) = R(31) + 1412;
        BL(0x809DA760u, hle_getUpdateRate__Q23m3d6banm_cFv);
        LFS(0, R(30) + 232);
        FS(0, F(0) * F(1));
        FS(0, F(0) - F(31));
        FS(0, F(0) / F(30));
        STFS(R(31) + 2128, 0);
    } else {
        STFS(R(31) + 2124, 0);
        STFS(R(31) + 2128, 0);
        STFS(R(31) + AC_SPEED_X, 0);
    }
    LFS(2, R(31) + 2124);
    LFS(1, R(30) + 236);
    FU(0) = FU(2) & ~0x8000000000000000ull;
    F(0) = frsp(F(0));
    if (!wm_fle(GM_PASS, 0, 1)) {
        return;
    }
    LFS(0, R(30) + 96);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + 2124, 1);
        return;
    }
    LFS(0, R(30) + 240);
    STFS(R(31) + 2124, 0);
}

/* 0x809DA990: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172, + 840 */
static void ec2_da990(GM_CTX) {
    I2_FN(0x809DA990u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(30, F_1e07);
    NV_R(27, R(3));
    LFS(31, F_0_EE40);
    NV_R(29, -1);
    NV_R(28, 0);
    NV_R(30, 0x80430000u);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(28);
        BL(0x809DA9E0u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(28) & 0xFFu;
            R(4) = gm_u8(R(30) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(4) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(27) + 840);
                LFS(1, R(3) + 172);
                LFS(0, R(27) + AC_POS_X);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                FS(0, F(1) - F(0));
                if (CR_BIT(ctx, 2)) {
                    if (wm_fge(GM_PASS, 0, 31)) {
                        FU(0) = FU(0) & ~0x8000000000000000ull;
                        F(0) = frsp(F(0));
                        cr_fcmp(ctx, 0, F(0), F(30));
                        if (CR_BIT(ctx, 0)) {
                            R(12) = gm_u32(R(3) + 96);
                            FU(30) = FU(0);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x809DAA44u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            NV_R(29, gm_u8(R(3) + 0));
                            NV_R(29, (int8_t)R(29));
                        }
                    }
                } else {
                    if (wm_fle(GM_PASS, 0, 31)) {
                        FU(0) = FU(0) & ~0x8000000000000000ull;
                        F(0) = frsp(F(0));
                        cr_fcmp(ctx, 0, F(0), F(30));
                        if (CR_BIT(ctx, 0)) {
                            R(12) = gm_u32(R(3) + 96);
                            FU(30) = FU(0);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x809DAA80u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            NV_R(29, gm_u8(R(3) + 0));
                            NV_R(29, (int8_t)R(29));
                        }
                    }
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(29);
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 32;
}

/* 0x809DAAC0: not read further (by use): calls getPlayer__9daPyMng_cFi, Actor_GetVec3WithValuesAdded; fields + 2100 */
static void ec2_daac0(GM_CTX) {
    I2_FN(0x809DAAC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2100);
    if (CMPS(R(0), 0) >= 0) {
        R(3) = R(0);
        BL(0x809DAAE8u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(3);
            R(3) = sp + 8;
            BL(0x809DAAFCu, hle_Actor_GetVec3WithValuesAdded);
            LFS(0, sp + 8);
            STFS(R(31) + 2104, 0);
            LFS(0, sp + 12);
            STFS(R(31) + 2108, 0);
            LFS(0, sp + 16);
            STFS(R(31) + 2112, 0);
        }
    }
    R(3) = R(31) + 2104;
}

/* 0x809DAB30: daEnChoropu_c::initializeState_DieFumi (vtable 0x80AE0B1C + 0x16C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x809DAB30u);
    gptr sp = gm_frame_sp;
    R(4) = EC2_DATA_0B00;
    NV_R(31, EC2_RO_EDE0);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x809DAB60u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809DAB78u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 88);
    R(3) = R(30) + 1412;
    BL(0x809DAB84u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x809DAB94u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(30);
    BL(0x809DAB9Cu, dieFumi_Begin__5dEn_cFv_800A1470);
    LFS(2, R(30) + 1044);
    LFS(1, R(31) + 248);
    LFS(0, R(31) + 96);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x809DABD0: daEnChoropu_c::finalizeState_DieFumi (vtable 0x80AE0B1C + 0x174; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_finalizeState_DieFumi(GM_CTX) {
    hle_fn_800A15F0(ctx, base); return;
}

/* 0x809DABE0: daEnChoropu_c::executeState_DieFumi (vtable 0x80AE0B1C + 0x170; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_executeState_DieFumi(GM_CTX) {
    I2_FN(0x809DABE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809DAC08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809DAC10u, dieFumi_Execute__5dEn_cFv_800A1600);
}

/* 0x809DAC30: daEnChoropu_c::initializeState_DieFall (vtable 0x80AE0B1C + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_initializeState_DieFall(GM_CTX) {
    I2_FN(0x809DAC30u);
    gptr sp = gm_frame_sp;
    R(4) = EC2_DATA_0B00;
    NV_R(31, EC2_RO_EDE0);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x809DAC60u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809DAC78u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 88);
    R(3) = R(30) + 1412;
    BL(0x809DAC84u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x809DAC94u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(2, R(30) + 1044);
    R(3) = R(30);
    LFS(1, R(31) + 248);
    LFS(0, R(31) + 96);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x809DACB4u, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x809DACD0: daEnChoropu_c::finalizeState_DieFall (vtable 0x80AE0B1C + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x809DACE0: daEnChoropu_c::executeState_DieFall (vtable 0x80AE0B1C + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_executeState_DieFall(GM_CTX) {
    I2_FN(0x809DACE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809DAD08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809DAD10u, dieFall_Execute__5dEn_cFv_800A1830);
}

/* 0x809DAD30: not read further (by use): no calls; fields + 172, + 176 */
static void ec2_dad30(GM_CTX) {
    I2_FN(0x809DAD30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    R(6) = sp + 8;
    LFS(1, F_4_5);
    LFS(0, R(3) + AC_POS_Y);
    R(4) = EC2_DATA_0B08;
    LFS(2, R(3) + AC_POS_X);
    R(7) = 0;
    FS(1, F(1) + F(0));
    LFS(0, F_5500);
    STFS(sp + 8, 2);
    R(5) = 0;
    R(8) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 1804; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DAD8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809DADA0: daEnChoropu_c::createIceActor (vtable 0x80AE0B1C + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_createIceActor(GM_CTX) {
    I2_FN(0x809DADA0u);
    gptr sp = gm_frame_sp;
    R(4) = EC2_SID_APPEAR;
    NV_R(31, EC2_RO_EDE0);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 2160);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DADDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(31) + 160);
        LFS(2, R(30) + AC_POS_Z);
        FS(1, F(1) - F(0));
        LFS(0, R(30) + AC_POS_X);
        STFS(sp + 20, 0);
        STFS(sp + 24, 1);
        STFS(sp + 28, 2);
    } else {
        LFS(3, R(31) + 88);
        LFS(2, R(30) + AC_POS_Z);
        LFS(1, R(30) + AC_POS_Y);
        FS(3, F(3) + F(2));
        LFS(0, R(31) + 248);
        LFS(2, R(30) + AC_POS_X);
        FS(0, F(1) - F(0));
        STFS(sp + 20, 2);
        STFS(sp + 24, 0);
        STFS(sp + 28, 3);
    }
    R(0) = 0;
    gm_set_u32(sp + 36, R(0));
    LFS(3, R(31) + 256);
    R(3) = R(30) + 1156;
    gm_set_u32(sp + 48, R(0));
    R(4) = sp + 32;
    LFS(2, R(31) + 196);
    R(5) = 1;
    gm_set_u32(sp + 52, R(0));
    LFS(1, R(31) + 260);
    gm_set_u32(sp + 56, R(0));
    LFS(6, sp + 20);
    gm_set_u32(sp + 40, R(0));
    LFS(5, sp + 24);
    gm_set_u32(sp + 44, R(0));
    LFS(4, sp + 28);
    gm_set_u32(sp + 60, R(0));
    LFS(0, R(31) + 96);
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 6);
    STFS(sp + 40, 5);
    STFS(sp + 44, 4);
    STFS(sp + 48, 3);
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
    BL(0x809DAEE0u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809DAEFCu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809DAF20: daEnChoropu_c::hitCallback_Ice (vtable 0x80AE0B1C + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_hitCallback_Ice(GM_CTX) {
    I2_FN(0x809DAF20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809DAF58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(29) + 2160, R(3));
    R(4) = EC2_SID_APPEAR;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DAF74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29) + 1412;
        BL(0x809DAF84u, hle_getUpdateRate__Q23m3d6banm_cFv);
        STFS(R(29) + 2164, 1);
    }
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x809DAF98u, hle_collisionCat2_IceBall_15_YoshiIce__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809DAFC0: daEnChoropu_c::setIceAnm (vtable 0x80AE0B1C + 0x230; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_setIceAnm(GM_CTX) {
    I2_FN(0x809DAFC0u);
    R(4) = EC2_SID_APPEAR;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 2160);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DAFF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(31) + 1412;
        LFS(1, F_0_EE40);
        BL(0x809DB008u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    } else {
        R(3) = R(31);
        BL(0x809DB014u, hle__vf230__5dEn_cFv);
    }
}

/* 0x809DB030: daEnChoropu_c::returnAnm_Ice (vtable 0x80AE0B1C + 0x234; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec2_returnAnm_Ice(GM_CTX) {
    I2_FN(0x809DB030u);
    R(4) = EC2_SID_APPEAR;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 2160);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DB060u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 2164);
        R(3) = R(31) + 1412;
        BL(0x809DB074u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    } else {
        R(3) = R(31);
        BL(0x809DB080u, hle__vf234__5dEn_cFv);
    }
}

/* 0x809DB0A0: daEnChoropu_c::dtor (vtable 0x80AE0B1C + 0x48) */
static void ec2_dtor(GM_CTX) {
    I2_FN(0x809DB0A0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x70Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x809DB0E8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x809DB0FCu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x5E4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x809DB11Cu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x809DB130u, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809DB140u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x809DB14Cu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x809DB158u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x809DB164u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809DB174u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809DB1A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ec2_sinit(GM_CTX) {
    I2_FN(0x809DB1A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 400;
    NV_R(29, EC2_PROFILE);
    R(3) = R(29) + 880;
    NV_R(26, gm_u32(R(29) + 880));
    R(6) = R(29) + 892;
    R(5) = R(29) + 904;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EC2_BSS_32E8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1240;
    R(10) = gm_u32(R(29) + 892);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 904);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 332, R(26));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x809DB224u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 356));
    NV_R(31, EC2_DATA_1094);
    R(12) = gm_u32(sp + 360);
    NV_R(30, 0x809E0000u);
    R(11) = gm_u32(sp + 364);
    R(4) = R(30) - 18064;
    R(10) = gm_u32(sp + 344);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(28) + 16, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809DB28Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 916;
    R(6) = R(29) + 928;
    R(5) = R(29) + 940;
    NV_R(26, gm_u32(R(29) + 916));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1268;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 928);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 940);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 296, R(26));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x809DB2ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(30) - 18064;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(28) + 80, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809DB348u, __register_global_object_809A2E40);
    R(3) = R(29) + 952;
    R(6) = R(29) + 964;
    R(5) = R(29) + 976;
    NV_R(26, gm_u32(R(29) + 952));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1304;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 964);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 976);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 260, R(26));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x809DB3A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(26, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(30) - 18064;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(28) + 144, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809DB404u, __register_global_object_809A2E40);
    R(3) = R(29) + 988;
    R(6) = R(29) + 1000;
    R(5) = R(29) + 1012;
    NV_R(26, gm_u32(R(29) + 988));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1336;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1000);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1012);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 224, R(26));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x809DB464u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(30) - 18064;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 208, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809DB4C0u, __register_global_object_809A2E40);
    R(3) = R(29) + 1024;
    R(6) = R(29) + 1036;
    R(5) = R(29) + 1048;
    NV_R(26, gm_u32(R(29) + 1024));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1368;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1036);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1048);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x809DB520u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(30) - 18064;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 272, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809DB57Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 1060;
    R(6) = R(29) + 1072;
    R(5) = R(29) + 1084;
    NV_R(26, gm_u32(R(29) + 1060));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1396;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1072);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1084);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x809DB5DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(30) - 18064;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 336, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809DB638u, __register_global_object_809A2E40);
    R(3) = R(29) + 1096;
    R(6) = R(29) + 1108;
    R(5) = R(29) + 1120;
    NV_R(26, gm_u32(R(29) + 1096));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1428;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1108);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1120);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x809DB698u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) - 18064;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 400, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809DB6F4u, __register_global_object_809A2E40);
    R(3) = R(29) + 1132;
    R(6) = R(29) + 1144;
    R(5) = R(29) + 1156;
    NV_R(26, gm_u32(R(29) + 1132));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1464;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 1144);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1156);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x809DB754u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) - 18064;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 464, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809DB7B0u, __register_global_object_809A2E40);
    R(5) = R(29) + 1168;
    R(4) = R(29) + 1180;
    R(3) = R(29) + 1192;
    R(11) = gm_u32(R(29) + 1168);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1496);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1180);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1192);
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
    BL(0x809DB80Cu, hle_fn_3_38C70);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 524;
    BL(0x809DB81Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 524;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EC2_DATA_1060);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x809E0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 17968;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 512;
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
    gm_set_u32(R(28) + 524, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x809DB888u, __register_global_object_809A2E40);
    R(5) = R(29) + 1204;
    R(4) = R(29) + 1216;
    R(3) = R(29) + 1228;
    R(11) = gm_u32(R(29) + 1204);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1528);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1216);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1228);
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
    BL(0x809DB8E4u, hle_fn_3_38C60);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 588;
    BL(0x809DB8F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 588;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 17968;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 576;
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
    gm_set_u32(R(28) + 588, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x809DB954u, __register_global_object_809A2E40);
    R(11) = sp + 400;
}

/* 0x809DBA30: not read further (by use): no calls */
static void ec2_dba30(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFUMI;
}

/* 0x809DBA40: not read further (by use): no calls */
static void ec2_dba40(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809DBD30: the profile's build (EN_CLIFF_CHIKUWA_BLOCK): new daEnCliffChikuwa_c, its constructor inlined (the vtable 0x80AE1108) */
static void eccb_build(GM_CTX) {
    I2_FN(0x809DBD30u);
    R(3) = 1584;
    BL(0x809DBD4Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809DBD5Cu, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = ECCB_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809DBD70u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809DBD80u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1412, R(3));
        R(3) = R(30) + 1424;
        gm_set_u32(R(30) + 1416, R(31));
        gm_set_u32(R(30) + 1420, R(31));
        BL(0x809DBD9Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1412, R(3));
        R(3) = R(30) + 1456;
        gm_set_u32(R(30) + 1452, R(31));
        BL(0x809DBDB4u, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(30);
}

/* 0x809DBDD0: daEnCliffChikuwa_c::create (vtable 0x80AE1108 + 0x8) */
static void eccb_create(GM_CTX) {
    I2_FN(0x809DBDD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ECCB_RO_EF20);
    NV_R(30, R(3));
    BL(0x809DBDF4u, hle_fn_3_39320);
    LFS(1, R(31) + 44);
    R(4) = R(30);
    LFS(0, R(31) + 40);
    R(3) = R(30) + 1456;
    LFS(8, R(30) + AC_POS_X);
    FU(2) = FU(1);
    LFS(7, R(30) + AC_POS_Y);
    R(5) = 0;
    LFS(6, R(30) + AC_POS_Z);
    R(6) = 1;
    STFS(R(30) + AC_LAST_POS_X, 8);
    LFS(3, R(31) + 48);
    R(7) = 0;
    STFS(R(30) + AC_LAST_POS_Y, 7);
    LFS(4, R(31) + 52);
    STFS(R(30) + 192, 6);
    LFS(5, R(31) + 56);
    STFS(R(30) + 1552, 8);
    STFS(R(30) + 1556, 7);
    STFS(R(30) + 1560, 6);
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x809DBE54u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = 0;
    gm_set_u8(R(30) + 1522, (uint8_t)R(0));
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(30) + 1516);
    R(3) = gm_u8(R(3) - 25304);
    R(4) = 8;
    R(0) = R(0) | 0x4000u;
    gm_set_u8(R(30) + 1530, (uint8_t)R(3));
    R(3) = R(30) + 1456;
    gm_set_u8(R(30) + 1527, (uint8_t)R(4));
    gm_set_u32(R(30) + 1516, R(0));
    BL(0x809DBE84u, addToList__13BasicColliderFv_800DAE80);
    R(5) = R(31) + 24;
    R(6) = -1;
    LFS(2, R(5) + 4);
    R(0) = 4;
    LFS(3, R(31) + 24);
    LFS(0, R(5) + 12);
    R(3) = R(30);
    LFS(1, R(5) + 8);
    R(4) = ECCB_SID_WAIT;
    gm_set_u8(R(30) + 1580, (uint8_t)R(6));
    gm_set_u8(R(30) + 1581, (uint8_t)R(6));
    gm_set_u8(R(30) + 1582, (uint8_t)R(6));
    gm_set_u8(R(30) + 1583, (uint8_t)R(6));
    st16(base, (R(30) + 1578), R(0));
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DBEE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809DBF00: daEnCliffChikuwa_c::execute (vtable 0x80AE1108 + 0x20) */
static void eccb_execute(GM_CTX) {
    I2_FN(0x809DBF00u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1568);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1568, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DBF38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1456);
    R(3) = R(31) + 1456;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DBF4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = -1;
    gm_set_u8(R(31) + 1580, (uint8_t)R(0));
    R(3) = 1;
    gm_set_u8(R(31) + 1581, (uint8_t)R(0));
    gm_set_u8(R(31) + 1582, (uint8_t)R(0));
    gm_set_u8(R(31) + 1583, (uint8_t)R(0));
}

/* 0x809DBF80: daEnCliffChikuwa_c::draw (vtable 0x80AE1108 + 0x2C) */
static void eccb_draw(GM_CTX) {
    I2_FN(0x809DBF80u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(0) = 0x43300000u;
    { uint32_t ea_ = (R(5) - 4256); FU(1) = ld64(base, ea_); }
    R(4) = sp + 20;
    NV_R(31, R(3));
    R(5) = 1;
    LFS(0, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(3, R(3) + 172);
    STFS(sp + 28, 3);
    STFS(sp + 32, 2);
    STFS(sp + 36, 0);
    R(6) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, sp + 20, R(6));
    R(6) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, sp + 22, R(6));
    R(7) = (int16_t)ld16(base, (R(3) + 260));
    st16(base, sp + 24, R(7));
    R(6) = (int16_t)ld16(base, (R(3) + 1576));
    gm_set_u32(sp + 40, R(0));
    R(0) = R(7) + R(6);
    st16(base, sp + 24, R(0));
    R(0) = gm_u32(R(3) + 1564);
    R(3) = sp + 28;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    FS(0, F(3) + F(0));
    STFS(sp + 28, 0);
    BL(0x809DC00Cu, hle_fn_80064AF0);
    R(3) = 0x80AD0000u;
    LFS(0, sp + 32);
    LFS(2, F_8_EF5C);
    R(3) = R(31) + 124;
    LFS(3, sp + 36);
    FS(2, F(2) + F(0));
    LFS(1, sp + 28);
    BL(0x809DC02Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809DC040u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809DC054u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809DC068u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809DC074u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x809DC080u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809DC08Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DC0A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x809DC0C0: daEnCliffChikuwa_c::doDelete (vtable 0x80AE1108 + 0x14) */
static void eccb_doDelete(GM_CTX) {
    I2_FN(0x809DC0C0u);
    R(3) = R(3) + 1456;
    BL(0x809DC0D4u, fn_800DAED0);
    R(3) = 1;
}

/* 0x809DC0F0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348 (by use) */
static void eccb_createModel_c0f0(GM_CTX) {
    I2_FN(0x809DC0F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809DC128u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80AE0000u);
    R(5) = ECCB_DATA_10D4;
    R(4) = R(31) + 4336;
    R(3) = R(3) + 4;
    BL(0x809DC148u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) + 4336;
    BL(0x809DC158u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x809DC17Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809DC184u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 4336;
    BL(0x809DC190u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x809DC1B8u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 1;
    BL(0x809DC1D4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1412;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DC1ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1412;
    LFS(1, F_0_EF4C);
    R(4) = 0;
    BL(0x809DC200u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) - 4276);
    R(3) = R(29) + 1412;
    R(4) = 0;
    BL(0x809DC210u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(29) + 1316;
    BL(0x809DC218u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809DC240: not read further (by use): no calls; fields + 1564, + 1576 */
static void eccb_dc240(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) return;
    R(0) = gm_u32(R(3) + 1564);
    R(4) = ECCB_RO_EF68;
    R(0) = R(0) ^ 0x1u;
    gm_set_u32(R(3) + 1564, R(0));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    st16(base, (R(3) + 1576), R(0));
}

/* 0x809DC280: not read further (by use): no calls; fields + 1472 */
static void eccb_dc280(GM_CTX) {
    R(6) = gm_u32(R(3) + 1472);
    R(3) = 0;
    for (;;) {
        if (CMPS(R(6), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(6) + 4);
        if (CMPS(R(4), 0) != 0) {
            R(5) = gm_u8(R(4) + 908);
            if (CMPU(R(5), 0x1u) == 0) {
                R(0) = gm_u32(R(4) + 4240);
                if (CMPS(R(0), 3) != 0) {
                    R(3) = 1;
                }
            }
            if (CMPU(R(5), 0x2u) == 0) {
                R(3) = 1;
            }
        }
        R(6) = gm_u32(R(6) + 12);
    }
}

/* 0x809DC2E0: daEnCliffChikuwa_c::initializeState_Wait (its StateID's, sinit) */
static void eccb_initializeState_Wait(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(5) = 90;
    LFS(0, F_0_EF4C);
    R(0) = 0;
    gm_set_u32(R(3) + 1568, R(5));
    gm_set_u32(R(3) + 1564, R(0));
    STFS(R(3) + AC_ACCEL_Y, 0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    STFS(R(3) + AC_SPEED_MAX_X, 0);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
    STFS(R(3) + 252, 0);
}

/* 0x809DC320: daEnCliffChikuwa_c::finalizeState_Wait (its StateID's, sinit) */
static void eccb_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809DC330: daEnCliffChikuwa_c::executeState_Wait (its StateID's, sinit) */
static void eccb_executeState_Wait(GM_CTX) {
    I2_FN(0x809DC330u);
    NV_R(31, ECCB_RO_EF20);
    NV_R(30, R(3));
    BL(0x809DC354u, hle_fn_3_394B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 40);
        R(3) = R(30) + 1412;
        R(4) = 0;
        BL(0x809DC36Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        R(3) = gm_u32(R(30) + 1572);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(30) + 1572, R(0));
        }
        R(0) = gm_u32(R(30) + 1572);
        if (CMPS(R(0), 1) > 0) {
            R(3) = R(30);
            BL(0x809DC394u, hle_fn_3_39470);
        } else {
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                st16(base, (R(30) + 1576), R(0));
                gm_set_u32(R(30) + 1564, R(0));
            }
        }
        R(0) = gm_u32(R(30) + 1568);
        if (CMPS(R(0), 16) >= 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 1564);
            R(3) = R(31) + 76;
            R(0) = R(0) ^ 0x1u;
            gm_set_u32(R(30) + 1564, R(0));
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(0) = (int16_t)ld16(base, (R(3) + R(0)));
            st16(base, (R(30) + AC_ANGLE_Z), R(0));
        }
        R(0) = gm_u32(R(30) + 1568);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        LFS(0, R(31) + 80);
        R(0) = 0;
        STFS(R(30) + AC_ACCEL_Y, 0);
        R(3) = R(30);
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
        R(4) = ECCB_SID_DOWNMOVE;
        gm_set_u32(R(30) + 1564, R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809DC41Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = 0;
    R(3) = 16;
    R(4) = 90;
    gm_set_u32(R(30) + 1572, R(3));
    LFS(1, R(31) + 44);
    R(3) = R(30) + 1412;
    gm_set_u32(R(30) + 1568, R(4));
    R(4) = 0;
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    st16(base, (R(30) + 1576), R(0));
    gm_set_u32(R(30) + 1564, R(0));
    BL(0x809DC450u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x809DC470: daEnCliffChikuwa_c::initializeState_DownMove (its StateID's, sinit) */
static void eccb_initializeState_DownMove(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_M2_EF74);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
}

/* 0x809DC480: daEnCliffChikuwa_c::finalizeState_DownMove (its StateID's, sinit) */
static void eccb_finalizeState_DownMove(GM_CTX) {
    return;
}

/* 0x809DC490: daEnCliffChikuwa_c::executeState_DownMove (its StateID's, sinit) */
static void eccb_executeState_DownMove(GM_CTX) {
    I2_FN(0x809DC490u);
    gptr sp = gm_frame_sp;
    NV_R(31, ECCB_RO_EF20);
    NV_R(30, R(3));
    BL(0x809DC4B4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809DC4BCu, hle_doSpriteMovement);
    LFS(1, R(30) + AC_POS_Y);
    R(3) = R(30);
    LFS(0, R(31) + 88);
    R(4) = sp + 8;
    LFS(2, R(30) + AC_POS_Z);
    LFS(3, R(30) + AC_POS_X);
    FS(0, F(1) + F(0));
    STFS(sp + 8, 3);
    LFS(1, R(31) + 92);
    STFS(sp + 16, 2);
    STFS(sp + 12, 0);
    BL(0x809DC4ECu, hle_DoStuffAndMarkDead);
    R(3) = R(30);
    R(4) = 2;
    BL(0x809DC4F8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(3, R(31) + 44);
        R(3) = R(30) + 1456;
        LFS(2, R(30) + 1552);
        LFS(1, R(30) + 1556);
        LFS(0, R(30) + 1560);
        STFS(R(30) + AC_SCALE_X, 3);
        STFS(R(30) + AC_SCALE_Y, 3);
        STFS(R(30) + AC_SCALE_Z, 3);
        STFS(R(30) + AC_POS_X, 2);
        STFS(R(30) + AC_POS_Y, 1);
        STFS(R(30) + AC_POS_Z, 0);
        BL(0x809DC530u, fn_800DAED0);
        LFS(1, R(31) + 44);
        R(3) = R(30) + 1412;
        R(4) = 0;
        BL(0x809DC540u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ECCB_SID_ZOOMUP;
        ctx->ctr = R(12);
        { ctx->lr = 0x809DC55Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809DC580: daEnCliffChikuwa_c::initializeState_ZoomUp (its StateID's, sinit) */
static void eccb_initializeState_ZoomUp(GM_CTX) {
    return;
}

/* 0x809DC590: daEnCliffChikuwa_c::finalizeState_ZoomUp (its StateID's, sinit) */
static void eccb_finalizeState_ZoomUp(GM_CTX) {
    return;
}

/* 0x809DC5A0: daEnCliffChikuwa_c::executeState_ZoomUp (its StateID's, sinit) */
static void eccb_executeState_ZoomUp(GM_CTX) {
    I2_FN(0x809DC5A0u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, F_0_05);
    NV_R(31, R(3));
    LFS(0, F_1_EF48);
    LFS(2, R(3) + AC_SCALE_X);
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_SCALE_X, 1);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(3) + 220, 0);
        R(3) = R(3) + 1456;
        BL(0x809DC5E8u, addToList__13BasicColliderFv_800DAE80);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ECCB_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809DC604u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(0, R(31) + AC_SCALE_X);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
}

/* 0x809DC630: daEnCliffChikuwa_c::dtor (vtable 0x80AE1108 + 0x48) */
static void eccb_dtor(GM_CTX) {
    I2_FN(0x809DC630u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x5B0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809DC664u, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(30) + 1412;
        R(4) = -1;
        BL(0x809DC670u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809DC67Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809DC688u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809DC694u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809DC6A4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809DC6C0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eccb_sinit(GM_CTX) {
    I2_FN(0x809DC6C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, ECCB_PROFILE);
    R(3) = R(29) + 704;
    NV_R(27, gm_u32(R(29) + 704));
    R(6) = R(29) + 716;
    R(5) = R(29) + 728;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ECCB_BSS_3568);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 812;
    R(10) = gm_u32(R(29) + 716);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 728);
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
    BL(0x809DC744u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, ECCB_DATA_1464);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x809E0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 14016;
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
    BL(0x809DC7ACu, __register_global_object_809A2E40);
    R(3) = R(29) + 740;
    R(6) = R(29) + 752;
    R(5) = R(29) + 764;
    NV_R(27, gm_u32(R(29) + 740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 848;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 764);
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
    BL(0x809DC80Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 14016;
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
    BL(0x809DC868u, __register_global_object_809A2E40);
    R(3) = R(29) + 776;
    R(6) = R(29) + 788;
    R(5) = R(29) + 800;
    NV_R(27, gm_u32(R(29) + 776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 888;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 800);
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
    BL(0x809DC8C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 14016;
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
    BL(0x809DC924u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* 0x809DCAC0: the profile's build (EN_CLOUD): new daEnCloud_c, its constructor inlined (the vtable 0x80AE1558) */
static void ec3_build(GM_CTX) {
    I2_FN(0x809DCAC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 0x10000u;
    R(3) = R(3) - 26016;
    BL(0x809DCAE0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809DCAF0u, hle___ct__5dEn_cFv);
        R(3) = R(28) + 1316;
        R(4) = EC3_VTABLE;
        gm_set_u32(R(28) + 96, R(4));
        BL(0x809DCB04u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(27, R(28) + 1348);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1344, R(29));
        R(3) = R(27);
        BL(0x809DCB18u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = EC3_DATA_17D8;
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(27) + 108;
        R(4) = FN_EBC_NOOP_D2910;
        R(5) = D_809A2F20;
        R(6) = 8;
        R(7) = 500;
        BL(0x809DCB44u, __construct_array_802DC9A0);
        NV_R(31, 0x809D0000u);
        NV_R(30, 0x809C0000u);
        R(3) = R(27) + 6108;
        R(6) = 4;
        R(4) = R(31) + 10528;
        R(5) = R(30) + 22464;
        R(7) = 500;
        BL(0x809DCB64u, __construct_array_802DC9A0);
        R(3) = R(27) + 8108;
        R(4) = R(31) + 10528;
        R(5) = R(30) + 22464;
        R(6) = 4;
        R(7) = 500;
        BL(0x809DCB7Cu, __construct_array_802DC9A0);
        NV_R(30, 0x809D0000u);
        NV_R(31, 0x809A0000u);
        R(3) = R(27) + 16108;
        R(6) = 12;
        R(4) = R(30) + 10544;
        R(5) = R(31) + 12000;
        R(7) = 500;
        BL(0x809DCB9Cu, __construct_array_802DC9A0);
        R(3) = R(27) + 22108;
        R(4) = R(30) + 10544;
        R(5) = R(31) + 12000;
        R(6) = 12;
        R(7) = 500;
        BL(0x809DCBB4u, __construct_array_802DC9A0);
        R(3) = R(28) + 0x10000u;
        R(4) = R(30) + 10544;
        R(5) = R(31) + 12000;
        R(6) = 12;
        R(7) = 500;
        R(3) = R(3) - 32036;
        BL(0x809DCBD0u, __construct_array_802DC9A0);
        R(3) = R(28) + 0x10000u;
        gm_set_u32(R(3) - 26036, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x809DCC00: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80AE17D8) (by use) */
static void ec3_stateIf17D8_dtor(GM_CTX) {
    I2_FN(0x809DCC00u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    NV_R(31, 0x809A0000u);
    R(5) = 12;
    R(4) = R(31) + 12000;
    R(6) = 500;
    R(3) = R(3) + 22108;
    BL(0x809DCC40u, __destroy_arr_802DCA98);
    R(3) = R(29) + 16108;
    R(4) = R(31) + 12000;
    R(5) = 12;
    R(6) = 500;
    BL(0x809DCC54u, __destroy_arr_802DCA98);
    NV_R(31, 0x809C0000u);
    R(3) = R(29) + 8108;
    R(4) = R(31) + 22464;
    R(5) = 4;
    R(6) = 500;
    BL(0x809DCC6Cu, __destroy_arr_802DCA98);
    R(3) = R(29) + 6108;
    R(4) = R(31) + 22464;
    R(5) = 4;
    R(6) = 500;
    BL(0x809DCC80u, __destroy_arr_802DCA98);
    R(3) = R(29) + 108;
    R(4) = D_809A2F20;
    R(5) = 8;
    R(6) = 500;
    BL(0x809DCC98u, __destroy_arr_802DCA98);
    if (CMPS(R(29), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x809DCCB0u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809DCCC0u, __dl__FPv_802B9280);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809DCCE0: not read further (by use): calls fn_802E8868; fields + 0, + 4, + 8 */
static void ec3_dcce0(GM_CTX) {
    I2_FN(0x809DCCE0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    LFS(1, R(3) + 0);
    LFS(0, R(3) + FB_PARAM);
    FS(1, F(1) * F(1));
    LFS(2, R(3) + FB_PROF_NAME);
    FS(0, F(0) * F(0));
    FS(2, F(2) * F(2));
    FS(0, F(1) + F(0));
    FS(1, F(2) + F(0));
    BL(0x809DCD20u, hle_fn_802E8868);
    R(3) = 0x80AD0000u;
    F(1) = frsp(F(1));
    LFS(0, F_0_EFF4);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 0);
        FS(0, F(0) / F(1));
        STFS(R(31) + 0, 0);
        LFS(0, R(30) + FB_PARAM);
        FS(0, F(0) / F(1));
        STFS(R(31) + 4, 0);
        LFS(0, R(30) + FB_PROF_NAME);
        FS(0, F(0) / F(1));
        STFS(R(31) + 8, 0);
    } else {
        STFS(R(31) + 0, 0);
        STFS(R(31) + 4, 0);
        STFS(R(31) + 8, 0);
    }
}

/* 0x809DCD80: not read further (by use): calls ec3_dcce0; fields + 0, + 4, + 8 */
static void ec3_dcd80(GM_CTX) {
    I2_FN(0x809DCD80u);
    gptr sp = gm_frame_sp;
    R(6) = R(4);
    LFS(1, R(4) + 0);
    R(4) = R(5);
    LFS(0, R(3) + 0);
    FS(0, F(1) - F(0));
    STFS(sp + 8, 0);
    LFS(1, R(6) + 4);
    LFS(0, R(3) + FB_PARAM);
    FS(0, F(1) - F(0));
    STFS(sp + 12, 0);
    LFS(0, R(3) + FB_PROF_NAME);
    R(3) = sp + 8;
    LFS(1, R(6) + 8);
    FS(0, F(1) - F(0));
    STFS(sp + 16, 0);
    BL(0x809DCDCCu, hle_fn_3_39F10);
}

/* 0x809DCDE0: daEnCloud_c::create (vtable 0x80AE1558 + 0x8) */
static void ec3_create(GM_CTX) {
    I2_FN(0x809DCDE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(30, R(3));
    NV_R(31, EC3_RO_EF88);
    NV_R(27, EC3_PROFILE);
    R(4) = 244;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1316;
    BL(0x809DCE2Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(4) = gm_u32(R(30) + FB_PARAM);
    R(0) = 0;
    R(6) = R(30) + 0x10000u;
    LFS(0, R(31) + 108);
    R(3) = R(4) & 0xFu;
    R(7) = rotl32(R(4), 28) & 0xFu;
    gm_set_u8(R(30) + 31496, (uint8_t)R(3));
    R(3) = 0x80430000u;
    R(5) = R(27) + 12;
    R(4) = R(27) + 32;
    gm_set_u8(R(30) + 31497, (uint8_t)R(7));
    STFS(R(6) - 26032, 0);
    gm_set_u32(R(30) + 31492, R(0));
    R(3) = gm_u32(R(3) - 24520);
    R(3) = R(3) + 4;
    BL(0x809DCE6Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = gm_u8(R(30) + 31497);
    gm_set_u32(R(30) + 1344, R(3));
    cr_cmp_u(ctx, 0, R(4), 0x5u);
    int skip_28 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 1344;
        R(4) = R(27) + 44;
        BL(0x809DCE88u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        NV_R(29, R(3));
        R(3) = R(30) + 1344;
        R(4) = R(27) + 56;
        BL(0x809DCE98u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        NV_R(28, R(3));
        R(3) = R(30) + 1344;
        R(4) = R(27) + 68;
        BL(0x809DCEA8u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        skip_28 = 1;
    }
    if (!skip_28) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        int skip_26 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(4), 0x2u) != 0) {
                if (CMPU(R(4), 0x4u) != 0) skip_26 = 1;
            }
        }
        if (!skip_26) {
            R(3) = R(30) + 1344;
            R(4) = R(27) + 80;
            BL(0x809DCED0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
            NV_R(29, R(3));
            R(3) = R(30) + 1344;
            R(4) = R(27) + 92;
            BL(0x809DCEE0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
            NV_R(28, R(3));
            R(3) = R(30) + 1344;
            R(4) = R(27) + 104;
            BL(0x809DCEF0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
            skip_28 = 1;
        }
        if (!skip_28) {
            R(0) = R(4) + 249;
            R(0) = R(0) & 0xFFu;
            if (CMPU(R(0), 0x1u) <= 0) {
                R(3) = R(30) + 1344;
                R(4) = R(27) + 116;
                BL(0x809DCF10u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
                NV_R(29, R(3));
                R(3) = R(30) + 1344;
                R(4) = R(27) + 128;
                BL(0x809DCF20u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
                NV_R(28, R(3));
                R(3) = R(30) + 1344;
                R(4) = R(27) + 140;
                BL(0x809DCF30u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
                skip_28 = 1;
            }
            if (!skip_28) {
                R(3) = R(30) + 1344;
                R(4) = R(27) + 152;
                BL(0x809DCF40u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
                NV_R(29, R(3));
                R(3) = R(30) + 1344;
                R(4) = R(27) + 164;
                BL(0x809DCF50u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
                NV_R(28, R(3));
                R(3) = R(30) + 1344;
                R(4) = R(27) + 176;
                BL(0x809DCF60u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
            }
        }
    }
    R(0) = gm_u8(R(30) + 31497);
    if (CMPU(R(0), 0x8u) == 0) {
        gm_set_u32(sp + 20, R(3));
        R(3) = R(30) + 1348;
        R(4) = sp + 28;
        R(5) = sp + 24;
        gm_set_u32(sp + 24, R(28));
        R(6) = sp + 20;
        R(9) = R(30) + 1316;
        R(7) = 22;
        gm_set_u32(sp + 28, R(29));
        R(8) = -1;
        BL(0x809DCF98u, fn_80008A70);
    } else {
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1348;
        R(4) = sp + 16;
        R(5) = sp + 12;
        gm_set_u32(sp + 12, R(28));
        R(6) = sp + 8;
        R(9) = R(30) + 1316;
        R(7) = -1;
        gm_set_u32(sp + 16, R(29));
        R(8) = 133;
        BL(0x809DCFC8u, fn_80008A70);
    }
    R(3) = R(30) + 1316;
    BL(0x809DCFD0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(0) = gm_u8(R(30) + 31497);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_27 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x2u) != 0) {
            if (CMPU(R(0), 0x4u) != 0) {
                if (CMPU(R(0), 0x7u) != 0) skip_27 = 1;
            }
        }
    }
    if (!skip_27) {
        R(4) = 0x80430000u;
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(4) - 24120);
        R(3) = gm_u32(R(3) - 24936);
        R(0) = gm_u8(R(4) + 4622);
        R(0) = ((int32_t)R(0) * 944);
        R(3) = R(3) + R(0);
        R(0) = gm_u32(R(3) + 44);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        }
        R(4) = gm_u8(R(30) + 31496);
        R(5) = R(30) + 31456;
        BL(0x809DD030u, hle_getRectByID__9dCourse_cFUcP5mRect);
        LFS(3, R(30) + 31456);
        LFS(2, R(30) + 31464);
        LFS(1, R(30) + 31460);
        LFS(0, R(30) + 31468);
        FS(2, F(3) + F(2));
        FS(0, F(1) - F(0));
        STFS(R(30) + AC_POS_X, 2);
        STFS(R(30) + AC_POS_Y, 0);
    } else {
        if (CMPU(R(0), 0x5u) == 0) {
            R(4) = 0x80430000u;
            R(3) = 0x80430000u;
            R(4) = gm_u32(R(4) - 24120);
            R(3) = gm_u32(R(3) - 24936);
            R(0) = gm_u8(R(4) + 4622);
            R(0) = ((int32_t)R(0) * 944);
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(3) + 44);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0;
            }
            R(5) = 0x80430000u;
            R(4) = gm_u8(R(30) + 31496);
            NV_R(27, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
            R(5) = R(30) + 31456;
            BL(0x809DD0A0u, hle_getRectByID__9dCourse_cFUcP5mRect);
            R(3) = 0x80430000u;
            LFS(31, R(27) + 64);
            R(3) = gm_u32(R(3) - 25136);
            BL(0x809DD0B0u, hle_fn_800789A0);
            LFS(2, R(31) + 112);
            LFS(0, R(31) + 108);
            FS(4, F(2) * F(31));
            LFS(3, R(31) + 116);
            LFS(2, R(30) + 31464);
            STFS(R(30) + AC_POS_X, 0);
            FS(4, F(1) - F(4));
            FS(1, F(3) * F(2));
            STFS(R(30) + AC_POS_Y, 0);
            STFS(R(30) + 31456, 4);
            STFS(R(30) + 31464, 1);
        }
    }
    R(5) = 0x80B10000u;
    LFS(3, R(31) + 108);
    R(3) = ld16(base, (EC3_BSS_3628));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 36, R(3));
    R(4) = R(30) + 0x10000u;
    R(3) = R(3) + 10;
    { uint32_t ea_ = (R(31) + 128); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 32, R(0));
    R(0) = R(3) & 0xFFFFu;
    LFS(0, R(31) + 120);
    cr_cmp_u(ctx, 0, R(0), 0xC8u);
    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
    STFS(R(30) + 31472, 3);
    FS(1, F(1) - F(2));
    STFS(R(30) + 31476, 3);
    FS(0, F(0) + F(1));
    STFS(R(30) + 31480, 3);
    STFS(R(30) + 31484, 3);
    STFS(R(4) - 26028, 0);
    st16(base, (R(5) + 13864), R(3));
    if (CR_BIT(ctx, 1)) {
        R(0) = 0;
        st16(base, (R(5) + 13864), R(0));
    }
    R(0) = gm_u8(R(30) + 31497);
    if (CMPU(R(0), 0x5u) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x809DD15Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 64;
}

/* 0x809DD180: not read further (by use): calls getPlayer__9daPyMng_cFi, search__7fBase_cFUi, testFlag__10daPlBase_cFi, fn_8015F140, fn_800B2F10, rndInt__8dGameComFUl ..; fields + 172, + 176, + 180, + 31488, + 31492, + 31497 */
static void ec3_dd180(GM_CTX) {
    I2_FN(0x809DD180u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    R(0) = 0x43300000u;
    NV_R(15, R(3));
    gm_set_u32(sp + 112, R(0));
    NV_R(28, EC3_RO_EF88);
    R(3) = 0;
    gm_set_u32(sp + 120, R(0));
    BL(0x809DD244u, hle_getPlayer__9daPyMng_cFi);
    R(3) = R(15) + 0x10000u;
    NV_R(17, 0);
    R(3) = gm_u32(R(3) - 26036);
    BL(0x809DD254u, hle_search__7fBase_cFUi);
    LFS(0, R(28) + 108);
    NV_R(27, R(3));
    STFS(sp + 100, 0);
    NV_R(16, R(15) + 31472);
    LFS(16, R(28) + 136);
    NV_R(14, R(28) + 0);
    STFS(sp + 104, 0);
    NV_R(18, 0);
    STFS(sp + 108, 0);
    for (;;) {
        R(3) = R(18);
        BL(0x809DD280u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            NV_R(17, R(3));
        }
        R(3) = R(17);
        R(4) = 83;
        BL(0x809DD298u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(17);
            R(4) = 43;
            BL(0x809DD2ACu, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_29 = 0;
            if (CR_BIT(ctx, 2)) {
                R(3) = R(17);
                R(4) = 12;
                BL(0x809DD2C0u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) == 0) skip_29 = 1;
            }
            if (!skip_29) {
                LFS(1, R(28) + 136);
                R(3) = R(16);
                LFS(2, R(28) + 144);
                LFS(3, R(28) + 0);
                LFS(4, R(28) + 148);
                BL(0x809DD2E0u, hle_fn_8015F140);
            } else {
                R(3) = R(17);
                R(4) = 46;
                BL(0x809DD2F0u, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int skip_30 = 0;
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(17);
                    R(4) = 41;
                    BL(0x809DD304u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) == 0) skip_30 = 1;
                }
                if (!skip_30) {
                    LFS(1, R(28) + 152);
                    R(3) = R(16);
                    LFS(2, R(28) + 144);
                    LFS(3, R(28) + 0);
                    LFS(4, R(28) + 148);
                    BL(0x809DD324u, hle_fn_8015F140);
                } else {
                    LFS(1, R(28) + 108);
                    R(3) = R(16);
                    LFS(2, R(28) + 156);
                    LFS(3, R(14) + 4);
                    LFS(4, R(28) + 160);
                    BL(0x809DD340u, hle_fn_8015F140);
                }
            }
        }
        NV_R(18, R(18) + 1);
        NV_R(16, R(16) + 4);
        if (CMPS(R(18), 4) >= 0) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(15) + 31492);
    if (CMPS(R(4), 47) < 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
        R(0) = R(0) & 0x3u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(27), 0) != 0) {
                if (CMPS(R(4), 500) < 0) {
                    R(0) = R(4) + 1;
                    gm_set_u32(R(15) + 31492, R(0));
                }
            }
        }
    }
    LFS(0, R(28) + 180);
    R(3) = R(28) + 0;
    { uint32_t ea_ = sp + 144; st64(base, ea_, FU(0)); }
    NV_R(14, R(15) + 0x10000u);
    LFS(0, R(28) + 184);
    NV_R(26, R(15));
    { uint32_t ea_ = sp + 152; st64(base, ea_, FU(0)); }
    NV_R(25, R(15));
    LFS(0, R(28) + 188);
    NV_R(24, R(15));
    { uint32_t ea_ = sp + 160; st64(base, ea_, FU(0)); }
    NV_R(23, R(15));
    LFS(0, R(28) + 200);
    NV_R(22, R(15) + 17456);
    { uint32_t ea_ = sp + 168; st64(base, ea_, FU(0)); }
    NV_R(21, R(15) + 9456);
    LFS(0, R(28) + 236);
    NV_R(20, R(15) + 23456);
    LFS(29, R(3) + 8);
    NV_R(17, 0);
    LFS(30, R(28) + 224);
    NV_R(31, 10);
    LFS(18, R(28) + 164);
    NV_R(29, 255);
    LFS(19, R(28) + 168);
    NV_R(30, 0);
    LFS(20, R(3) + 24);
    NV_R(14, R(14) - 32036);
    LFS(21, R(3) + 20);
    { uint32_t ea_ = (R(28) + 248); FU(25) = ld64(base, ea_); }
    LFS(22, R(28) + 176);
    LFS(23, R(3) + 72);
    LFS(24, R(28) + 108);
    LFS(17, R(3) + 28);
    LFS(26, R(28) + 196);
    { uint32_t ea_ = (R(28) + 128); FU(27) = ld64(base, ea_); }
    LFS(28, R(28) + 220);
    LFS(31, R(28) + 228);
    { uint32_t ea_ = sp + 176; st64(base, ea_, FU(0)); }
    for (;;) {
        R(3) = gm_u32(R(26) + 11456);
        LFS(15, R(28) + 136);
        R(0) = R(3) - 2;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_32 = 0;
        if (!CR_BIT(ctx, 1)) {
            skip_32 = 1;
        }
        int skip_33 = 0;
        if (!skip_32) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_31 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(3), 1) == 0) {
                    skip_31 = 1;
                }
                if (!skip_31) {
                    if (CMPS(R(3), 10) == 0) {
                        skip_32 = 1;
                    }
                    if (!skip_32) {
                        skip_33 = 1;
                    }
                }
            }
            if (!skip_33) {
                if (!skip_32) {
                    if (!skip_31) {
                        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                        LFS(15, R(28) + 108);
                        if (CR_BIT(ctx, 2)) {
                            skip_33 = 1;
                        }
                        if (!skip_33) {
                            R(0) = gm_u32(R(27) + 1524);
                            if (CMPS(R(0), 0) != 0) {
                                skip_33 = 1;
                            }
                            if (!skip_33) {
                                R(0) = gm_u32(R(15) + 31492);
                                if (CMPS(R(17), R(0)) > 0) {
                                    skip_33 = 1;
                                }
                                if (!skip_33) {
                                    R(0) = R(3) + 1;
                                    gm_set_u32(R(26) + 11456, R(0));
                                    skip_33 = 1;
                                }
                            }
                        }
                    }
                    if (!skip_33) {
                        LFS(1, R(28) + 152);
                        BL(0x809DD488u, fn_800B2F10);
                        FS(16, F(18) + F(1));
                        R(3) = 0x10000u;
                        FS(0, F(16) * F(20));
                        FS(1, F(19) * F(16));
                        STFS(R(26) + 13456, 1);
                        FS(0, F(21) + F(0));
                        STFS(R(26) + 15456, 0);
                        LFS(2, R(15) + AC_POS_Z);
                        LFS(1, R(15) + AC_POS_Y);
                        LFS(0, R(15) + AC_POS_X);
                        STFS(R(25) + 17456, 0);
                        STFS(R(25) + 17460, 1);
                        STFS(R(25) + 17464, 2);
                        BL(0x809DD4C0u, rndInt__8dGameComFUl_800B2EE0);
                        gm_set_u8(sp + 48, (uint8_t)R(29));
                        FS(0, F(22) * F(23));
                        R(4) = R(25) + 0x10000u;
                        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                        gm_set_u8(sp + 49, (uint8_t)R(29));
                        FS(15, F(0) / F(23));
                        gm_set_u8(sp + 50, (uint8_t)R(29));
                        gm_set_u8(sp + 51, (uint8_t)R(29));
                        R(0) = gm_u32(sp + 48);
                        gm_set_u32(sp + 36, R(0));
                        st16(base, (R(24) + 29456), R(3));
                        R(0) = gm_u8(sp + 36);
                        gm_set_u8(R(26) + 7456, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 37);
                        gm_set_u8(R(26) + 7457, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 38);
                        gm_set_u8(sp + 48, (uint8_t)R(30));
                        R(3) = gm_u8(sp + 39);
                        gm_set_u8(R(26) + 7458, (uint8_t)R(0));
                        gm_set_u8(sp + 49, (uint8_t)R(30));
                        gm_set_u8(sp + 50, (uint8_t)R(30));
                        gm_set_u8(sp + 51, (uint8_t)R(29));
                        R(0) = gm_u32(sp + 48);
                        gm_set_u32(sp + 32, R(0));
                        gm_set_u8(R(26) + 7459, (uint8_t)R(3));
                        R(0) = gm_u8(sp + 32);
                        gm_set_u8(R(26) + 9456, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 33);
                        gm_set_u8(R(26) + 9457, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 34);
                        gm_set_u8(R(26) + 9458, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 35);
                        gm_set_u8(R(26) + 9459, (uint8_t)R(0));
                        R(0) = 150;
                        gm_set_u32(R(26) + 5456, R(0));
                        STFS(R(23) + 1456, 0);
                        STFS(R(23) + 1460, 0);
                        st16(base, (R(24) + 31498), R(30));
                        st16(base, (R(24) + 32498), R(30));
                        STFS(R(4) - 32036, 24);
                        STFS(R(4) - 32032, 24);
                        STFS(R(4) - 32028, 24);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = (int16_t)ld16(base, (R(27) + 258));
                            LFS(2, R(27) + 1528);
                            R(0) = R(0) ^ 0x80000000u;
                            gm_set_u32(sp + 116, R(0));
                            LFS(4, R(27) + 1536);
                            { uint32_t ea_ = sp + 112; FU(0) = ld64(base, ea_); }
                            LFS(3, R(27) + 1532);
                            FS(1, F(0) - F(25));
                            { uint32_t ea_ = sp + 144; FU(0) = ld64(base, ea_); }
                            STFS(sp + 92, 3);
                            FS(0, F(1) / F(0));
                            STFS(sp + 96, 4);
                            STFS(sp + 52, 2);
                            STFS(sp + 56, 3);
                            STFS(sp + 60, 4);
                            FU(1) = FU(0) ^ 0x8000000000000000ull;
                            { uint32_t ea_ = sp + 152; FU(0) = ld64(base, ea_); }
                            FS(0, F(0) * F(1));
                            FS(0, F(2) - F(0));
                            STFS(sp + 88, 0);
                            STFS(R(25) + 17456, 0);
                            STFS(R(25) + 17460, 3);
                            STFS(R(25) + 17464, 16);
                            R(3) = (int16_t)ld16(base, (R(24) + 31498));
                            R(0) = (int16_t)ld16(base, (R(27) + 256));
                            R(0) = R(3) + R(0);
                            st16(base, (R(24) + 31498), R(0));
                            R(3) = (int16_t)ld16(base, (R(24) + 32498));
                            R(0) = (int16_t)ld16(base, (R(27) + 258));
                            R(0) = R(3) + R(0);
                            st16(base, (R(24) + 32498), R(0));
                        }
                        LFS(1, R(26) + 15456);
                        { uint32_t ea_ = sp + 160; FU(0) = ld64(base, ea_); }
                        FS(0, F(0) * F(1));
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 128; st64(base, ea_, FU(0)); }
                        R(0) = gm_u32(sp + 132);
                        st16(base, (R(24) + 30456), R(0));
                        R(3) = gm_u32(R(26) + 11456);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(26) + 11456, R(0));
                    }
                }
            }
        }
        if (!skip_33) {
            LFS(0, R(22) + 0);
            R(3) = sp + 14;
            STFS(sp + 88, 0);
            LFS(0, R(22) + 4);
            STFS(sp + 92, 0);
            LFS(0, R(22) + 8);
            STFS(sp + 96, 0);
            NV_R(16, (int16_t)ld16(base, (R(24) + 29456)));
            st16(base, sp + 14, R(16));
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(26) * F(0));
            BL(0x809DD640u, hle_SinFIdx__Q24nw4r4mathFf);
            R(0) = 1200;
            LFS(0, R(26) + 15456);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 124, R(0));
            FS(0, F(17) * F(0));
            R(3) = sp + 12;
            { uint32_t ea_ = sp + 120; FU(2) = ld64(base, ea_); }
            FS(2, F(2) - F(25));
            FU(0) = fctiw_bits(F(0), 1);
            FS(1, F(2) * F(1));
            { uint32_t ea_ = sp + 136; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 140);
            FU(0) = fctiw_bits(F(1), 1);
            R(0) = R(16) + R(0);
            st16(base, (R(24) + 29456), R(0));
            { uint32_t ea_ = sp + 128; st64(base, ea_, FU(0)); }
            R(0) = (int16_t)ld16(base, (R(24) + 31498));
            NV_R(16, gm_u32(sp + 132));
            R(0) = R(16) + R(0);
            st16(base, sp + 12, R(0));
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(26) * F(0));
            BL(0x809DD69Cu, hle_CosFIdx__Q24nw4r4mathFf);
            R(0) = (int16_t)ld16(base, (R(24) + 32498));
            R(3) = sp + 10;
            st16(base, sp + 10, R(0));
            FU(14) = FU(1);
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(26) * F(0));
            BL(0x809DD6B8u, hle_SinFIdx__Q24nw4r4mathFf);
            R(0) = (int16_t)ld16(base, (R(24) + 31498));
            R(3) = sp + 8;
            FS(16, F(14) * F(1));
            R(0) = R(16) + R(0);
            st16(base, sp + 8, R(0));
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(26) * F(0));
            BL(0x809DD6D8u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(5, R(26) + 15456);
            R(4) = R(28) + 0;
            { uint32_t ea_ = sp + 168; FU(0) = ld64(base, ea_); }
            R(3) = sp + 40;
            FS(3, F(1) * F(5));
            LFS(2, sp + 92);
            FS(6, F(16) * F(5));
            LFS(4, sp + 88);
            STFS(sp + 40, 5);
            FS(0, F(0) * F(5));
            FS(5, F(2) + F(3));
            LFS(1, R(28) + 204);
            FS(6, F(4) + F(6));
            LFS(2, R(28) + 156);
            LFS(3, R(4) + 76);
            FS(0, F(5) + F(0));
            LFS(4, R(28) + 208);
            STFS(sp + 88, 6);
            STFS(sp + 92, 0);
            BL(0x809DD728u, hle_fn_8015F140);
            LFS(0, sp + 40);
            STFS(R(26) + 15456, 0);
            LFS(2, sp + 96);
            LFS(1, sp + 92);
            LFS(0, sp + 88);
            STFS(R(25) + 17456, 0);
            STFS(R(25) + 17460, 1);
            STFS(R(25) + 17464, 2);
            R(3) = gm_u32(R(26) + 11456);
            if (CMPS(R(3), 2) == 0) {
                R(4) = gm_u32(R(26) + 5456);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                R(4) = R(4) - 1;
                if (!CR_BIT(ctx, 1)) {
                    R(0) = R(3) + 1;
                    gm_set_u32(R(26) + 11456, R(0));
                }
                gm_set_u32(R(26) + 5456, R(4));
                R(4) = R(28) + 0;
                LFS(1, R(4) + 72);
                R(3) = sp + 44;
                LFS(0, R(23) + 1456);
                STFS(sp + 44, 0);
                LFS(2, R(28) + 212);
                LFS(3, R(28) + 168);
                LFS(4, R(28) + 216);
                BL(0x809DD794u, hle_fn_8015F140);
                LFS(0, sp + 44);
                STFS(R(23) + 1456, 0);
                STFS(R(23) + 1460, 0);
            } else {
                if (CMPS(R(3), 3) == 0) {
                    R(3) = gm_u8(R(21) + 3);
                    R(5) = gm_u8(R(21) + 0);
                    R(4) = gm_u8(R(21) + 1);
                    cr_cmp_u(ctx, 0, R(3), 0x8u);
                    R(0) = gm_u8(R(21) + 2);
                    gm_set_u8(sp + 48, (uint8_t)R(5));
                    gm_set_u8(sp + 49, (uint8_t)R(4));
                    gm_set_u8(sp + 50, (uint8_t)R(0));
                    gm_set_u8(sp + 51, (uint8_t)R(3));
                    if (CR_BIT(ctx, 0)) {
                        gm_set_u8(sp + 51, (uint8_t)R(30));
                    } else {
                        R(0) = R(3) - 8;
                        gm_set_u8(sp + 51, (uint8_t)R(0));
                    }
                    R(0) = gm_u32(sp + 48);
                    gm_set_u32(sp + 28, R(0));
                    R(0) = gm_u8(sp + 51);
                    R(3) = gm_u8(sp + 28);
                    gm_set_u8(R(26) + 9456, (uint8_t)R(3));
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    R(0) = gm_u8(sp + 29);
                    gm_set_u8(R(26) + 9457, (uint8_t)R(0));
                    R(0) = gm_u8(sp + 30);
                    gm_set_u8(R(26) + 9458, (uint8_t)R(0));
                    R(0) = gm_u8(sp + 31);
                    gm_set_u8(R(26) + 9459, (uint8_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(15) + 31492);
                        if (CMPS(R(17), R(0)) == 0) {
                            NV_R(16, gm_u32(R(26) + 5456));
                            cr_cmp_s(ctx, 0, (int32_t)R(16), 0);
                            NV_R(16, R(16) - 1);
                            if (!CR_BIT(ctx, 1)) {
                                R(3) = R(15);
                                R(4) = 1;
                                BL(0x809DD840u, hle_Delete__13dStageActor_cFUc);
                            }
                            gm_set_u32(R(26) + 5456, R(16));
                        }
                    }
                    R(0) = gm_u8(sp + 51);
                    gm_set_u32(sp + 116, R(0));
                    { uint32_t ea_ = sp + 112; FU(0) = ld64(base, ea_); }
                    FS(0, F(0) - F(27));
                    FS(15, F(0) / F(28));
                }
            }
            if (CMPS(R(27), 0) != 0) {
                R(0) = gm_u32(R(27) + 1524);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 3;
                    gm_set_u32(R(26) + 11456, R(0));
                }
            }
            LFS(16, R(15) + 31488);
            NV_R(19, R(15));
            NV_R(16, 0);
            for (;;) {
                LFS(0, R(19) + 31472);
                R(3) = R(16);
                FS(14, F(0) * F(29));
                BL(0x809DD890u, hle_getPlayer__9daPyMng_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(18, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 83;
                    BL(0x809DD8A4u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) == 0) {
                        LFS(0, R(18) + 172);
                        R(3) = sp + 100;
                        STFS(sp + 100, 0);
                        R(4) = sp + 88;
                        LFS(0, sp + 96);
                        LFS(1, R(18) + 176);
                        FS(1, F(1) + F(30));
                        STFS(sp + 108, 0);
                        STFS(sp + 104, 1);
                        BL(0x809DD8D4u, fn_801C1650);
                        BL(0x809DD8D8u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                        cr_fcmp(ctx, 0, F(1), F(14));
                        if (CR_BIT(ctx, 0)) {
                            R(3) = R(25) + 0x10000u;
                            LFS(0, sp + 100);
                            STFS(R(3) - 32036, 0);
                            LFS(0, sp + 104);
                            STFS(R(3) - 32032, 0);
                            LFS(0, sp + 108);
                            STFS(R(3) - 32028, 0);
                            gm_set_u32(R(26) + 11456, R(31));
                        }
                    }
                }
                NV_R(16, R(16) + 1);
                NV_R(19, R(19) + 4);
                if (CMPS(R(16), 4) >= 0) break;
                GM_LOOP();
            }
            R(0) = gm_u32(R(26) + 11456);
            if (CMPS(R(0), 10) == 0) {
                R(4) = R(14);
                R(3) = sp + 88;
                R(5) = sp + 76;
                BL(0x809DD92Cu, hle_fn_3_39FB0);
                LFS(1, sp + 76);
                LFS(0, sp + 80);
                FS(1, F(31) * F(1));
                LFS(4, R(20) + 0);
                LFS(2, R(20) + 8);
                FS(0, F(31) * F(0));
                LFS(3, R(20) + 4);
                FS(1, F(4) - F(1));
                FS(0, F(3) - F(0));
                STFS(sp + 72, 2);
                STFS(R(25) + 23456, 1);
                STFS(R(25) + 23460, 0);
                STFS(R(25) + 23464, 2);
                R(3) = gm_u8(R(21) + 3);
                R(5) = gm_u8(R(21) + 0);
                R(4) = gm_u8(R(21) + 1);
                cr_cmp_u(ctx, 0, R(3), 0x11u);
                R(0) = gm_u8(R(21) + 2);
                STFS(sp + 64, 1);
                STFS(sp + 68, 0);
                gm_set_u8(sp + 48, (uint8_t)R(5));
                gm_set_u8(sp + 49, (uint8_t)R(4));
                gm_set_u8(sp + 50, (uint8_t)R(0));
                gm_set_u8(sp + 51, (uint8_t)R(3));
                if (!CR_BIT(ctx, 1)) {
                    gm_set_u8(sp + 51, (uint8_t)R(30));
                } else {
                    R(0) = R(3) - 17;
                    gm_set_u8(sp + 51, (uint8_t)R(0));
                }
                R(3) = gm_u8(sp + 51);
                gm_set_u32(sp + 124, R(3));
                R(0) = gm_u32(sp + 48);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                { uint32_t ea_ = sp + 120; FU(0) = ld64(base, ea_); }
                gm_set_u32(sp + 24, R(0));
                FS(0, F(0) - F(27));
                R(0) = gm_u8(sp + 24);
                gm_set_u8(R(26) + 9456, (uint8_t)R(0));
                FS(15, F(0) / F(28));
                R(0) = gm_u8(sp + 25);
                gm_set_u8(R(26) + 9457, (uint8_t)R(0));
                R(0) = gm_u8(sp + 26);
                gm_set_u8(R(26) + 9458, (uint8_t)R(0));
                R(0) = gm_u8(sp + 27);
                gm_set_u8(R(26) + 9459, (uint8_t)R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 3;
                    gm_set_u32(R(26) + 11456, R(0));
                }
            }
        }
        R(3) = gm_u8(R(15) + 31497);
        FS(16, F(16) * F(15));
        gm_set_u8(sp + 48, (uint8_t)R(29));
        R(0) = R(3) + 254;
        R(0) = R(0) & 0xFFu;
        gm_set_u8(sp + 49, (uint8_t)R(29));
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        gm_set_u8(sp + 50, (uint8_t)R(29));
        if (!CR_BIT(ctx, 1)) {
            R(0) = 250;
            gm_set_u8(sp + 48, (uint8_t)R(0));
            R(0) = 250;
            gm_set_u8(sp + 49, (uint8_t)R(0));
            gm_set_u8(sp + 50, (uint8_t)R(29));
        }
        { uint32_t ea_ = sp + 176; FU(0) = ld64(base, ea_); }
        NV_R(17, R(17) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(17), 150);
        NV_R(25, R(25) + 12);
        FS(0, F(0) * F(16));
        NV_R(24, R(24) + 2);
        NV_R(23, R(23) + 8);
        NV_R(22, R(22) + 12);
        NV_R(14, R(14) + 12);
        NV_R(20, R(20) + 12);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 136; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 140);
        gm_set_u8(sp + 51, (uint8_t)R(0));
        R(0) = gm_u32(sp + 48);
        gm_set_u32(sp + 20, R(0));
        R(0) = gm_u8(sp + 20);
        gm_set_u8(R(26) + 7456, (uint8_t)R(0));
        R(0) = gm_u8(sp + 21);
        gm_set_u8(R(26) + 7457, (uint8_t)R(0));
        R(0) = gm_u8(sp + 22);
        gm_set_u8(R(26) + 7458, (uint8_t)R(0));
        R(0) = gm_u8(sp + 23);
        gm_set_u8(R(26) + 7459, (uint8_t)R(0));
        R(0) = gm_u8(R(21) + 3);
        NV_R(21, R(21) + 4);
        gm_set_u8(sp + 51, (uint8_t)R(0));
        R(0) = 199;
        gm_set_u8(sp + 48, (uint8_t)R(0));
        R(0) = 207;
        gm_set_u8(sp + 49, (uint8_t)R(0));
        gm_set_u8(sp + 50, (uint8_t)R(29));
        R(0) = gm_u32(sp + 48);
        gm_set_u32(sp + 16, R(0));
        R(0) = gm_u8(sp + 16);
        gm_set_u8(R(26) + 9456, (uint8_t)R(0));
        R(0) = gm_u8(sp + 17);
        gm_set_u8(R(26) + 9457, (uint8_t)R(0));
        R(0) = gm_u8(sp + 18);
        gm_set_u8(R(26) + 9458, (uint8_t)R(0));
        R(0) = gm_u8(sp + 19);
        gm_set_u8(R(26) + 9459, (uint8_t)R(0));
        NV_R(26, R(26) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(28) + 108);
    R(3) = R(15) + 0x10000u;
    LFS(3, R(3) - 26028);
    R(3) = R(15) + 124;
    FU(2) = FU(1);
    BL(0x809DDAECu, PSMTXTrans_801C0BD0);
    R(3) = R(15) + 1348;
    R(4) = R(15) + 124;
    BL(0x809DDAF8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(1, R(28) + 136);
    R(3) = R(15) + 31488;
    LFS(2, R(28) + 144);
    LFS(3, R(28) + 156);
    LFS(4, R(28) + 240);
    BL(0x809DDB10u, hle_fn_8015F140);
    { uint32_t ea_ = (uint32_t)sp + 536; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 528; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 520; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 512; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 504; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 496; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 488; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 480; ctx->f[28].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 472; psq_l(ctx, base, 27, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 464; ctx->f[27].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 456; psq_l(ctx, base, 26, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 448; ctx->f[26].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 440; psq_l(ctx, base, 25, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 432; ctx->f[25].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 424; psq_l(ctx, base, 24, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 416; ctx->f[24].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 408; psq_l(ctx, base, 23, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 400; ctx->f[23].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 392; psq_l(ctx, base, 22, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 384; ctx->f[22].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 376; psq_l(ctx, base, 21, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 368; ctx->f[21].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 360; psq_l(ctx, base, 20, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 352; ctx->f[20].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 344; psq_l(ctx, base, 19, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 336; ctx->f[19].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 328; psq_l(ctx, base, 18, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 320; ctx->f[18].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 312; psq_l(ctx, base, 17, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 304; ctx->f[17].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 296; psq_l(ctx, base, 16, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 288; ctx->f[16].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 280; psq_l(ctx, base, 15, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 272; ctx->f[15].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 264; psq_l(ctx, base, 14, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 256; ctx->f[14].u = ld64(base, ea_); }
    R(11) = sp + 256;
}

/* 0x809DDBC0: not read further (by use): calls getPlayer__9daPyMng_cFi, testFlag__10daPlBase_cFi, fn_8015F140, fn_800B2F10, rndInt__8dGameComFUl, fn_801C1650 ..; fields + 31456, + 31460, + 31464, + 31468, + 31488, + 31497 */
static void ec3_ddbc0(GM_CTX) {
    I2_FN(0x809DDBC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    R(4) = 0x80430000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 96, R(0));
    NV_R(28, R(3));
    NV_R(15, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    gm_set_u32(sp + 104, R(0));
    NV_R(25, EC3_RO_EF88);
    R(3) = 0;
    BL(0x809DDC8Cu, hle_getPlayer__9daPyMng_cFi);
    LFS(0, R(25) + 108);
    R(3) = 0x80430000u;
    STFS(sp + 68, 0);
    NV_R(14, 500);
    LFS(30, R(25) + 256);
    NV_R(31, 0);
    STFS(sp + 72, 0);
    NV_R(30, 0);
    LFS(29, R(25) + 260);
    STFS(sp + 76, 0);
    NV_R(16, gm_u32(SCSTAGE_P));
    LFS(2, R(28) + 31456);
    LFS(1, R(15) + 64);
    LFS(3, R(15) + 56);
    FS(0, F(2) - F(30));
    FS(1, F(3) + F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    int skip_34 = 0;
    if (!CR_BIT(ctx, 0)) {
        LFS(1, R(28) + 31464);
        FS(0, F(2) + F(1));
        FS(0, F(30) + F(0));
        cr_fcmp(ctx, 0, F(0), F(3));
        if (!CR_BIT(ctx, 0)) skip_34 = 1;
    }
    if (!skip_34) {
        R(3) = 1;
        R(11) = sp + 288;
        return;
    }
    LFS(0, R(25) + 264);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(28) + 31497);
        if (CMPU(R(0), 0x7u) == 0) {
            LFS(0, R(25) + 144);
            FS(0, F(0) * F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 112; st64(base, ea_, FU(0)); }
            NV_R(14, gm_u32(sp + 116));
        } else {
            LFS(0, R(25) + 172);
            LFS(29, R(25) + 268);
            FS(0, F(0) * F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 112; st64(base, ea_, FU(0)); }
            NV_R(14, gm_u32(sp + 116));
        }
    }
    R(0) = gm_u8(R(16) + 4620);
    if (CMPU(R(0), 0x6u) == 0) {
        R(0) = gm_u8(R(16) + 4621);
        if (CMPU(R(0), 0x5u) == 0) {
            NV_R(30, 1);
            NV_R(14, 60);
        }
    }
    if (CMPS(R(14), 500) > 0) {
        NV_R(14, 500);
    }
    gm_set_u32(R(28) + 1356, R(14));
    NV_R(18, R(28));
    LFS(14, R(25) + 108);
    NV_R(17, R(28) + 31472);
    NV_R(20, 0);
    for (;;) {
        R(3) = R(20);
        BL(0x809DDD80u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            NV_R(19, R(3));
            R(4) = 83;
            BL(0x809DDD94u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(19);
                R(4) = 43;
                BL(0x809DDDA8u, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int skip_36 = 0;
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(19);
                    R(4) = 12;
                    BL(0x809DDDBCu, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) == 0) skip_36 = 1;
                }
                if (!skip_36) {
                    LFS(1, R(25) + 136);
                    R(3) = R(17);
                    LFS(2, R(25) + 144);
                    LFS(3, R(25) + 0);
                    LFS(4, R(25) + 148);
                    BL(0x809DDDDCu, hle_fn_8015F140);
                } else {
                    R(3) = R(19);
                    R(4) = 46;
                    BL(0x809DDDECu, hle_testFlag__10daPlBase_cFi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    int skip_37 = 0;
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(19);
                        R(4) = 41;
                        BL(0x809DDE00u, hle_testFlag__10daPlBase_cFi);
                        if (CMPS(R(3), 0) == 0) skip_37 = 1;
                    }
                    if (!skip_37) {
                        LFS(1, R(25) + 176);
                        R(3) = R(17);
                        LFS(2, R(25) + 144);
                        LFS(3, R(25) + 0);
                        LFS(4, R(25) + 148);
                        BL(0x809DDE20u, hle_fn_8015F140);
                    } else {
                        STFS(R(18) + 31472, 14);
                    }
                }
            }
        }
        NV_R(20, R(20) + 1);
        NV_R(18, R(18) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(20), 4);
        NV_R(17, R(17) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = gm_u8(R(16) + 4620);
    cr_cmp_u(ctx, 0, R(3), 0x3u);
    int skip_35 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(16) + 4621);
        if (CMPU(R(0), 0x25u) == 0) skip_35 = 1;
    }
    int skip_39 = 0;
    if (!skip_35) {
        if (CMPU(R(3), 0x5u) != 0) {
            skip_39 = 1;
        }
        if (!skip_39) {
            R(0) = gm_u8(R(16) + 4621);
            if (CMPU(R(0), 0x25u) != 0) {
                skip_39 = 1;
            }
        }
    }
    if (!skip_39) {
        LFS(29, R(25) + 272);
        NV_R(31, 1);
        NV_R(14, 500);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(14), 0);
    NV_R(29, 0);
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(25) + 288);
        R(3) = R(25) + 0;
        { uint32_t ea_ = sp + 120; st64(base, ea_, FU(0)); }
        NV_R(17, R(28) + 0x10000u);
        LFS(0, R(25) + 296);
        NV_R(23, R(28));
        { uint32_t ea_ = sp + 128; st64(base, ea_, FU(0)); }
        NV_R(22, R(28));
        LFS(0, R(25) + 172);
        NV_R(21, R(28));
        { uint32_t ea_ = sp + 144; st64(base, ea_, FU(0)); }
        NV_R(20, R(28));
        LFS(0, R(25) + 224);
        NV_R(19, R(28) + 17456);
        { uint32_t ea_ = sp + 136; st64(base, ea_, FU(0)); }
        NV_R(18, R(28) + 9456);
        LFS(0, R(25) + 196);
        NV_R(16, R(28) + 23456);
        { uint32_t ea_ = sp + 152; st64(base, ea_, FU(0)); }
        NV_R(26, 0);
        LFS(0, R(25) + 304);
        NV_R(27, 255);
        { uint32_t ea_ = sp + 168; st64(base, ea_, FU(0)); }
        NV_R(17, R(17) - 32036);
        LFS(0, R(25) + 300);
        { uint32_t ea_ = sp + 160; st64(base, ea_, FU(0)); }
        LFS(0, R(25) + 308);
        { uint32_t ea_ = sp + 176; st64(base, ea_, FU(0)); }
        LFS(0, R(25) + 312);
        { uint32_t ea_ = sp + 184; st64(base, ea_, FU(0)); }
        LFS(0, R(25) + 316);
        { uint32_t ea_ = sp + 192; st64(base, ea_, FU(0)); }
        LFS(0, R(25) + 176);
        LFS(21, R(25) + 136);
        LFS(20, R(25) + 284);
        LFS(17, R(25) + 156);
        LFS(18, R(25) + 168);
        LFS(19, R(25) + 152);
        LFS(22, R(25) + 188);
        LFS(23, R(25) + 108);
        LFS(24, R(3) + 12);
        { uint32_t ea_ = (R(25) + 248); FU(25) = ld64(base, ea_); }
        LFS(26, R(25) + 320);
        { uint32_t ea_ = sp + 200; st64(base, ea_, FU(0)); }
        { uint32_t ea_ = (R(25) + 128); FU(27) = ld64(base, ea_); }
        LFS(28, R(25) + 220);
        for (;;) {
            if (CMPS(R(29), R(14)) >= 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(23) + 11456);
            LFS(14, R(25) + 136);
            R(0) = R(3) - 10;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            int skip_42 = 0;
            if (!CR_BIT(ctx, 1)) {
                skip_42 = 1;
            }
            int skip_45 = 0;
            if (!skip_42) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int skip_41 = 0;
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(3), 1) == 0) {
                        skip_41 = 1;
                    }
                    if (!skip_41) {
                        if (CMPS(R(3), 2) == 0) {
                            skip_42 = 1;
                        }
                        if (!skip_42) {
                            if (CMPS(R(3), 20) == 0) {
                                skip_42 = 1;
                            }
                            if (!skip_42) {
                                skip_45 = 1;
                            }
                        }
                    }
                }
                if (!skip_45) {
                    if (!skip_42) {
                        if (!skip_41) {
                            LFS(1, R(25) + 276);
                            BL(0x809DDF7Cu, fn_800B2F10);
                            FS(31, F(17) + F(1));
                            LFS(1, R(25) + 168);
                            BL(0x809DDF88u, fn_800B2F10);
                            FS(14, F(18) * F(1));
                            LFS(1, R(25) + 280);
                            BL(0x809DDF94u, fn_800B2F10);
                            FS(0, F(19) + F(1));
                            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                            STFS(R(23) + 13456, 0);
                            STFS(R(23) + 15456, 14);
                            int skip_40 = 0;
                            if (!CR_BIT(ctx, 2)) {
                                LFS(1, R(25) + 172);
                                BL(0x809DDFB0u, fn_800B2F10);
                                LFS(2, R(28) + 31468);
                                LFS(0, R(28) + 31460);
                                FS(2, F(2) * F(1));
                                LFS(15, R(15) + 64);
                                FS(0, F(20) + F(0));
                                LFS(14, R(15) + 56);
                                LFS(1, R(25) + 112);
                                FS(16, F(0) - F(2));
                                BL(0x809DDFD4u, fn_800B2F10);
                                FS(0, F(15) * F(1));
                                FS(0, F(14) + F(0));
                                STFS(R(22) + 17456, 0);
                                STFS(R(22) + 17460, 16);
                                STFS(R(22) + 17464, 31);
                                skip_40 = 1;
                            }
                            if (!skip_40) {
                                if (CMPS(R(30), 0) != 0) {
                                    LFS(1, R(25) + 136);
                                    BL(0x809DDFFCu, fn_800B2F10);
                                    LFS(2, R(28) + 31468);
                                    LFS(0, R(28) + 31460);
                                    FS(2, F(2) * F(1));
                                    LFS(14, R(15) + 64);
                                    LFS(15, R(15) + 56);
                                    LFS(1, R(25) + 112);
                                    FS(16, F(0) - F(2));
                                    BL(0x809DE01Cu, fn_800B2F10);
                                    FS(0, F(14) * F(1));
                                    FS(0, F(15) + F(0));
                                    STFS(R(22) + 17456, 0);
                                    STFS(R(22) + 17460, 16);
                                    STFS(R(22) + 17464, 31);
                                    skip_40 = 1;
                                }
                                if (!skip_40) {
                                    LFS(1, R(25) + 136);
                                    BL(0x809DE03Cu, fn_800B2F10);
                                    LFS(2, R(28) + 31468);
                                    LFS(0, R(28) + 31460);
                                    FS(2, F(2) * F(1));
                                    LFS(1, R(25) + 136);
                                    FS(16, F(0) - F(2));
                                    BL(0x809DE054u, fn_800B2F10);
                                    LFS(2, R(28) + 31464);
                                    LFS(0, R(28) + 31456);
                                    FS(1, F(2) * F(1));
                                    FS(0, F(0) + F(1));
                                    STFS(R(22) + 17456, 0);
                                    STFS(R(22) + 17460, 16);
                                    STFS(R(22) + 17464, 31);
                                }
                            }
                            gm_set_u8(sp + 40, (uint8_t)R(26));
                            R(3) = 0x10000u;
                            gm_set_u8(sp + 41, (uint8_t)R(26));
                            gm_set_u8(sp + 42, (uint8_t)R(26));
                            gm_set_u8(sp + 43, (uint8_t)R(27));
                            R(0) = gm_u32(sp + 40);
                            gm_set_u32(sp + 36, R(0));
                            STFS(R(28) + 31488, 21);
                            R(0) = gm_u8(sp + 36);
                            gm_set_u8(R(23) + 9456, (uint8_t)R(0));
                            R(0) = gm_u8(sp + 37);
                            gm_set_u8(R(23) + 9457, (uint8_t)R(0));
                            R(0) = gm_u8(sp + 38);
                            gm_set_u8(R(23) + 9458, (uint8_t)R(0));
                            R(0) = gm_u8(sp + 39);
                            gm_set_u8(R(23) + 9459, (uint8_t)R(0));
                            BL(0x809DE0B4u, rndInt__8dGameComFUl_800B2EE0);
                            st16(base, (R(21) + 29456), R(3));
                            LFS(0, R(23) + 15456);
                            FS(0, F(22) * F(0));
                            FU(0) = fctiw_bits(F(0), 1);
                            { uint32_t ea_ = sp + 112; st64(base, ea_, FU(0)); }
                            R(0) = gm_u32(sp + 116);
                            st16(base, (R(21) + 30456), R(0));
                            R(3) = gm_u32(R(23) + 11456);
                            R(0) = R(3) + 1;
                            gm_set_u32(R(23) + 11456, R(0));
                        }
                        STFS(R(22) + 23456, 23);
                        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                        STFS(R(22) + 23460, 23);
                        STFS(R(22) + 23464, 23);
                        gm_set_u32(R(23) + 5456, R(26));
                        if (!CR_BIT(ctx, 2)) {
                            LFS(0, R(23) + 15456);
                            FS(1, F(29) * F(0));
                            { uint32_t ea_ = sp + 120; FU(0) = ld64(base, ea_); }
                            FS(0, F(0) + F(1));
                            STFS(R(20) + 1456, 0);
                            STFS(R(20) + 1460, 0);
                        } else {
                            STFS(R(20) + 1456, 29);
                            STFS(R(20) + 1460, 29);
                        }
                        R(3) = gm_u32(R(23) + 11456);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(23) + 11456, R(0));
                    }
                }
            }
            if (!skip_45) {
                LFS(0, R(19) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                STFS(sp + 80, 0);
                LFS(0, R(19) + 4);
                STFS(sp + 84, 0);
                LFS(0, R(19) + 8);
                STFS(sp + 88, 0);
                int skip_38 = 0;
                if (CR_BIT(ctx, 2)) {
                    if (CMPS(R(30), 0) == 0) skip_38 = 1;
                }
                if (!skip_38) {
                    if (CMPS(R(31), 0) != 0) {
                        LFS(1, R(23) + 13456);
                        LFS(0, sp + 80);
                        FS(0, F(0) - F(1));
                        STFS(sp + 80, 0);
                    }
                    LFS(2, R(15) + 56);
                    LFS(1, sp + 80);
                    FS(0, F(2) - F(30));
                    if (wm_fle(GM_PASS, 1, 0)) {
                        LFS(0, R(15) + 64);
                        gm_set_u8(sp + 43, (uint8_t)R(27));
                        FS(0, F(30) + F(0));
                        FS(0, F(30) + F(0));
                        FS(0, F(1) + F(0));
                        STFS(sp + 80, 0);
                        R(4) = gm_u8(R(18) + 0);
                        R(3) = gm_u8(R(18) + 1);
                        R(0) = gm_u8(R(18) + 2);
                        gm_set_u8(sp + 40, (uint8_t)R(4));
                        gm_set_u8(sp + 41, (uint8_t)R(3));
                        gm_set_u8(sp + 42, (uint8_t)R(0));
                        R(0) = gm_u32(sp + 40);
                        gm_set_u32(sp + 32, R(0));
                        R(0) = gm_u8(sp + 32);
                        gm_set_u8(R(23) + 9456, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 33);
                        gm_set_u8(R(23) + 9457, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 34);
                        gm_set_u8(R(23) + 9458, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 35);
                        gm_set_u8(R(23) + 9459, (uint8_t)R(0));
                        R(0) = 1;
                        gm_set_u32(R(23) + 11456, R(0));
                    } else {
                        LFS(3, R(15) + 64);
                        FS(0, F(2) + F(3));
                        FS(0, F(30) + F(0));
                        if (wm_fge(GM_PASS, 1, 0)) {
                            FS(0, F(30) + F(3));
                            gm_set_u8(sp + 43, (uint8_t)R(27));
                            FS(0, F(30) + F(0));
                            FS(0, F(1) - F(0));
                            STFS(sp + 80, 0);
                            R(4) = gm_u8(R(18) + 0);
                            R(3) = gm_u8(R(18) + 1);
                            R(0) = gm_u8(R(18) + 2);
                            gm_set_u8(sp + 40, (uint8_t)R(4));
                            gm_set_u8(sp + 41, (uint8_t)R(3));
                            gm_set_u8(sp + 42, (uint8_t)R(0));
                            R(0) = gm_u32(sp + 40);
                            gm_set_u32(sp + 28, R(0));
                            R(0) = gm_u8(sp + 28);
                            gm_set_u8(R(23) + 9456, (uint8_t)R(0));
                            R(0) = gm_u8(sp + 29);
                            gm_set_u8(R(23) + 9457, (uint8_t)R(0));
                            R(0) = gm_u8(sp + 30);
                            gm_set_u8(R(23) + 9458, (uint8_t)R(0));
                            R(0) = gm_u8(sp + 31);
                            gm_set_u8(R(23) + 9459, (uint8_t)R(0));
                            R(0) = 1;
                            gm_set_u32(R(23) + 11456, R(0));
                        }
                    }
                    LFS(2, sp + 88);
                    LFS(1, sp + 84);
                    LFS(0, sp + 80);
                    STFS(R(22) + 17456, 0);
                    STFS(R(22) + 17460, 1);
                    STFS(R(22) + 17464, 2);
                }
                LFS(2, R(15) + 56);
                LFS(1, sp + 80);
                FS(0, F(2) - F(30));
                LFS(14, R(28) + 31488);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(14, R(25) + 108);
                    skip_45 = 1;
                }
                if (!skip_45) {
                    LFS(0, R(15) + 64);
                    FS(0, F(2) + F(0));
                    FS(0, F(30) + F(0));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 1)) {
                        LFS(14, R(25) + 108);
                        skip_45 = 1;
                    }
                    if (!skip_45) {
                        LFS(0, R(15) + 68);
                        LFS(2, R(15) + 60);
                        LFS(1, sp + 84);
                        FS(0, F(2) - F(0));
                        FS(0, F(0) - F(30));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            LFS(14, R(25) + 108);
                            skip_45 = 1;
                        }
                        if (!skip_45) {
                            FS(0, F(30) + F(2));
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 1)) {
                                LFS(14, R(25) + 108);
                                skip_45 = 1;
                            }
                            if (!skip_45) {
                                R(3) = 0x80430000u;
                                LFS(15, R(25) + 292);
                                R(3) = gm_u32(R(3) - 24064);
                                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                                R(0) = rotl32(R(3), 2) & 0xCu;
                                R(3) = R(3) & 0x3u;
                                R(4) = R(28) + R(0);
                                LFS(1, R(4) + 31472);
                                FS(0, F(1) * F(24));
                                FS(16, F(15) + F(0));
                                if (!CR_BIT(ctx, 2)) {
                                    { uint32_t ea_ = sp + 128; FU(0) = ld64(base, ea_); }
                                    LFS(15, R(25) + 108);
                                    FS(16, F(0) * F(1));
                                }
                                BL(0x809DE31Cu, hle_getPlayer__9daPyMng_cFi);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                NV_R(24, R(3));
                                if (!CR_BIT(ctx, 2)) {
                                    R(4) = 83;
                                    BL(0x809DE330u, hle_testFlag__10daPlBase_cFi);
                                    if (CMPS(R(3), 0) == 0) {
                                        LFS(0, R(24) + 172);
                                        R(3) = sp + 68;
                                        STFS(sp + 68, 0);
                                        R(4) = sp + 80;
                                        { uint32_t ea_ = sp + 136; FU(0) = ld64(base, ea_); }
                                        LFS(2, R(24) + 176);
                                        LFS(1, sp + 88);
                                        FS(0, F(2) + F(0));
                                        STFS(sp + 76, 1);
                                        STFS(sp + 72, 0);
                                        BL(0x809DE364u, fn_801C1650);
                                        BL(0x809DE368u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                        cr_fcmp(ctx, 0, F(1), F(15));
                                        int skip_43 = 0;
                                        if (!CR_BIT(ctx, 0)) {
                                            skip_43 = 1;
                                        }
                                        if (!skip_43) {
                                            R(0) = gm_u8(R(28) + 31497);
                                            if (CMPU(R(0), 0x4u) == 0) {
                                                R(0) = gm_u32(R(23) + 11456);
                                                if (CMPS(R(0), 10) != 0) {
                                                    if (CMPS(R(0), 20) != 0) {
                                                        R(12) = gm_u32(R(24) + 96);
                                                        R(3) = R(24);
                                                        R(4) = 0;
                                                        R(5) = 18;
                                                        R(12) = gm_u32(R(12) + 1012);
                                                        ctx->ctr = R(12);
                                                        { ctx->lr = 0x809DE3ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                                    }
                                                }
                                            } else {
                                                R(0) = gm_u32(R(23) + 11456);
                                                if (CMPS(R(0), 10) != 0) {
                                                    R(0) = 400;
                                                    R(0) = R(0) ^ 0x80000000u;
                                                    gm_set_u32(sp + 100, R(0));
                                                    { uint32_t ea_ = sp + 96; FU(0) = ld64(base, ea_); }
                                                    FS(1, F(0) - F(25));
                                                    { uint32_t ea_ = sp + 144; FU(0) = ld64(base, ea_); }
                                                    FS(0, F(0) * F(1));
                                                    FU(0) = fctiw_bits(F(0), 1);
                                                    { uint32_t ea_ = sp + 112; st64(base, ea_, FU(0)); }
                                                    R(0) = gm_u32(sp + 116);
                                                    gm_set_u32(R(23) + 5456, R(0));
                                                }
                                                R(0) = gm_u32(R(23) + 11456);
                                                if (CMPS(R(0), 10) != 0) {
                                                    if (CMPS(R(0), 20) != 0) {
                                                        R(3) = R(22) + 0x10000u;
                                                        LFS(0, sp + 68);
                                                        STFS(R(3) - 32036, 0);
                                                        R(0) = 20;
                                                        LFS(0, sp + 72);
                                                        STFS(R(3) - 32032, 0);
                                                        LFS(0, sp + 76);
                                                        STFS(R(3) - 32028, 0);
                                                        gm_set_u32(R(23) + 11456, R(0));
                                                    }
                                                }
                                            }
                                        } else {
                                            R(3) = sp + 68;
                                            R(4) = sp + 80;
                                            BL(0x809DE430u, fn_801C1650);
                                            BL(0x809DE434u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                            cr_fcmp(ctx, 0, F(1), F(16));
                                            if (CR_BIT(ctx, 0)) {
                                                R(3) = sp + 68;
                                                R(4) = sp + 80;
                                                BL(0x809DE448u, fn_801C1650);
                                                BL(0x809DE44Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                                FS(1, F(1) / F(24));
                                                R(0) = 400;
                                                R(0) = R(0) ^ 0x80000000u;
                                                gm_set_u32(sp + 108, R(0));
                                                { uint32_t ea_ = sp + 104; FU(0) = ld64(base, ea_); }
                                                FS(1, F(21) - F(1));
                                                FS(0, F(0) - F(25));
                                                FS(1, F(21) + F(1));
                                                FS(0, F(1) * F(0));
                                                FU(0) = fctiw_bits(F(0), 1);
                                                { uint32_t ea_ = sp + 112; st64(base, ea_, FU(0)); }
                                                R(0) = gm_u32(sp + 116);
                                                R(0) = (int16_t)R(0);
                                                gm_set_u32(R(23) + 5456, R(0));
                                                R(0) = gm_u32(R(23) + 11456);
                                                if (CMPS(R(0), 10) != 0) {
                                                    if (CMPS(R(0), 20) != 0) {
                                                        R(3) = R(22) + 0x10000u;
                                                        LFS(0, sp + 68);
                                                        STFS(R(3) - 32036, 0);
                                                        R(0) = 10;
                                                        LFS(0, sp + 72);
                                                        STFS(R(3) - 32032, 0);
                                                        LFS(0, sp + 76);
                                                        STFS(R(3) - 32028, 0);
                                                        gm_set_u32(R(23) + 11456, R(0));
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                NV_R(24, (int16_t)ld16(base, (R(21) + 29456)));
                                R(3) = sp + 8;
                                st16(base, sp + 8, R(24));
                                { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                                { uint32_t ea_ = sp + 152; FU(0) = ld64(base, ea_); }
                                FS(1, F(0) * F(1));
                                BL(0x809DE4D8u, hle_SinFIdx__Q24nw4r4mathFf);
                                if (CMPS(R(31), 0) != 0) {
                                    LFS(2, R(23) + 15456);
                                    { uint32_t ea_ = sp + 160; FU(0) = ld64(base, ea_); }
                                    FS(0, F(0) * F(2));
                                    FU(0) = fctiw_bits(F(0), 1);
                                    { uint32_t ea_ = sp + 112; st64(base, ea_, FU(0)); }
                                    R(0) = gm_u32(sp + 116);
                                    R(0) = (int16_t)R(0);
                                    R(0) = R(24) + R(0);
                                } else {
                                    LFS(2, R(23) + 15456);
                                    { uint32_t ea_ = sp + 168; FU(0) = ld64(base, ea_); }
                                    FS(0, F(0) * F(2));
                                    FU(0) = fctiw_bits(F(0), 1);
                                    { uint32_t ea_ = sp + 112; st64(base, ea_, FU(0)); }
                                    R(0) = gm_u32(sp + 116);
                                    R(0) = (int16_t)R(0);
                                    R(0) = R(24) + R(0);
                                }
                                { uint32_t ea_ = sp + 176; FU(0) = ld64(base, ea_); }
                                st16(base, (R(21) + 29456), R(0));
                                FS(0, F(0) * F(1));
                                FU(0) = fctiw_bits(F(0), 1);
                                { uint32_t ea_ = sp + 112; st64(base, ea_, FU(0)); }
                                R(0) = gm_u32(sp + 116);
                                st16(base, (R(21) + 30456), R(0));
                                R(0) = gm_u32(R(23) + 11456);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                int skip_44 = 0;
                                if (!CR_BIT(ctx, 2)) {
                                    if (CMPS(R(0), 20) != 0) {
                                        skip_44 = 1;
                                    }
                                }
                                if (!skip_44) {
                                    R(3) = R(22) + 0x10000u;
                                    LFS(0, sp + 88);
                                    STFS(R(3) - 32028, 0);
                                    R(4) = R(17);
                                    R(3) = sp + 80;
                                    BL(0x809DE56Cu, fn_801C1650);
                                    BL(0x809DE570u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                    { uint32_t ea_ = sp + 184; FU(0) = ld64(base, ea_); }
                                    FS(0, F(1) / F(0));
                                    cr_fcmp(ctx, 0, F(0), F(21));
                                    if (CR_BIT(ctx, 1)) {
                                        FU(0) = FU(21);
                                    }
                                    FS(1, F(21) - F(0));
                                    { uint32_t ea_ = sp + 192; FU(0) = ld64(base, ea_); }
                                    R(0) = gm_u32(R(23) + 11456);
                                    FS(1, F(0) * F(1));
                                    { uint32_t ea_ = sp + 200; FU(0) = ld64(base, ea_); }
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                    FS(14, F(0) + F(1));
                                    if (CR_BIT(ctx, 2)) {
                                        R(4) = R(17);
                                        R(3) = sp + 80;
                                        R(5) = sp + 56;
                                        BL(0x809DE5B4u, hle_fn_3_39FB0);
                                        LFS(1, sp + 56);
                                        LFS(0, sp + 60);
                                        FS(1, F(26) * F(1));
                                        LFS(2, R(16) + 8);
                                        FS(0, F(26) * F(0));
                                        LFS(4, R(16) + 0);
                                        LFS(3, R(16) + 4);
                                        FS(1, F(1) * F(14));
                                        FS(0, F(0) * F(14));
                                        STFS(sp + 52, 2);
                                        FS(1, F(4) - F(1));
                                        FS(0, F(3) - F(0));
                                        STFS(R(22) + 23456, 1);
                                        STFS(R(22) + 23460, 0);
                                        STFS(sp + 44, 1);
                                        STFS(sp + 48, 0);
                                        STFS(R(22) + 23464, 2);
                                    }
                                    R(3) = gm_u8(R(18) + 3);
                                    R(5) = gm_u8(R(18) + 0);
                                    R(4) = gm_u8(R(18) + 1);
                                    cr_cmp_u(ctx, 0, R(3), 0x8u);
                                    R(0) = gm_u8(R(18) + 2);
                                    gm_set_u8(sp + 40, (uint8_t)R(5));
                                    gm_set_u8(sp + 41, (uint8_t)R(4));
                                    gm_set_u8(sp + 42, (uint8_t)R(0));
                                    gm_set_u8(sp + 43, (uint8_t)R(3));
                                    if (!CR_BIT(ctx, 1)) {
                                        gm_set_u8(sp + 43, (uint8_t)R(26));
                                    } else {
                                        R(0) = R(3) - 8;
                                        gm_set_u8(sp + 43, (uint8_t)R(0));
                                    }
                                    R(0) = gm_u8(sp + 43);
                                    gm_set_u32(sp + 100, R(0));
                                    R(0) = gm_u32(sp + 40);
                                    { uint32_t ea_ = sp + 96; FU(0) = ld64(base, ea_); }
                                    gm_set_u32(sp + 24, R(0));
                                    FS(0, F(0) - F(27));
                                    R(0) = gm_u8(sp + 24);
                                    gm_set_u8(R(23) + 9456, (uint8_t)R(0));
                                    FS(14, F(0) / F(28));
                                    R(0) = gm_u8(sp + 25);
                                    gm_set_u8(R(23) + 9457, (uint8_t)R(0));
                                    R(0) = gm_u8(sp + 26);
                                    gm_set_u8(R(23) + 9458, (uint8_t)R(0));
                                    R(0) = gm_u8(sp + 27);
                                    gm_set_u8(R(23) + 9459, (uint8_t)R(0));
                                    R(3) = gm_u32(R(23) + 5456);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(0) = R(3) - 1;
                                        gm_set_u32(R(23) + 5456, R(0));
                                        skip_44 = 1;
                                    }
                                    if (!skip_44) {
                                        STFS(R(22) + 23456, 23);
                                        R(0) = 11;
                                        STFS(R(22) + 23460, 23);
                                        STFS(R(22) + 23464, 23);
                                        gm_set_u32(R(23) + 11456, R(0));
                                    }
                                }
                                R(0) = gm_u32(R(23) + 11456);
                                if (CMPS(R(0), 11) == 0) {
                                    R(3) = gm_u8(R(18) + 3);
                                    R(5) = gm_u8(R(18) + 0);
                                    R(4) = gm_u8(R(18) + 1);
                                    cr_cmp_u(ctx, 0, R(3), 0xFDu);
                                    R(0) = gm_u8(R(18) + 2);
                                    gm_set_u8(sp + 40, (uint8_t)R(5));
                                    gm_set_u8(sp + 41, (uint8_t)R(4));
                                    gm_set_u8(sp + 42, (uint8_t)R(0));
                                    gm_set_u8(sp + 43, (uint8_t)R(3));
                                    if (!CR_BIT(ctx, 0)) {
                                        R(0) = 1;
                                        gm_set_u8(sp + 43, (uint8_t)R(27));
                                        gm_set_u32(R(23) + 11456, R(0));
                                    } else {
                                        R(0) = R(3) + 2;
                                        gm_set_u8(sp + 43, (uint8_t)R(0));
                                    }
                                    R(0) = gm_u8(sp + 43);
                                    gm_set_u32(sp + 108, R(0));
                                    R(0) = gm_u32(sp + 40);
                                    { uint32_t ea_ = sp + 104; FU(0) = ld64(base, ea_); }
                                    gm_set_u32(sp + 20, R(0));
                                    FS(0, F(0) - F(27));
                                    R(0) = gm_u8(sp + 20);
                                    gm_set_u8(R(23) + 9456, (uint8_t)R(0));
                                    FS(14, F(0) / F(28));
                                    R(0) = gm_u8(sp + 21);
                                    gm_set_u8(R(23) + 9457, (uint8_t)R(0));
                                    R(0) = gm_u8(sp + 22);
                                    gm_set_u8(R(23) + 9458, (uint8_t)R(0));
                                    R(0) = gm_u8(sp + 23);
                                    gm_set_u8(R(23) + 9459, (uint8_t)R(0));
                                }
                                LFS(2, sp + 88);
                                LFS(1, sp + 84);
                                LFS(0, sp + 80);
                                STFS(R(22) + 17456, 0);
                                STFS(R(22) + 17460, 1);
                                STFS(R(22) + 17464, 2);
                            }
                        }
                    }
                }
            }
            R(0) = gm_u8(R(28) + 31497);
            gm_set_u8(sp + 40, (uint8_t)R(27));
            cr_cmp_u(ctx, 0, R(0), 0x7u);
            gm_set_u8(sp + 41, (uint8_t)R(27));
            gm_set_u8(sp + 42, (uint8_t)R(27));
            if (CR_BIT(ctx, 2)) {
                R(0) = 250;
                gm_set_u8(sp + 40, (uint8_t)R(0));
                R(0) = 250;
                gm_set_u8(sp + 41, (uint8_t)R(0));
                gm_set_u8(sp + 42, (uint8_t)R(27));
            }
            R(3) = gm_u8(R(28) + 31497);
            R(0) = R(3) + 252;
            R(0) = R(0) & 0xFFu;
            if (CMPU(R(0), 0x1u) <= 0) {
                R(0) = 5;
                gm_set_u8(sp + 40, (uint8_t)R(0));
                gm_set_u8(sp + 41, (uint8_t)R(26));
                gm_set_u8(sp + 42, (uint8_t)R(26));
            }
            FS(0, F(28) * F(14));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 112; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 116);
            gm_set_u8(sp + 43, (uint8_t)R(0));
            R(0) = gm_u32(sp + 40);
            gm_set_u32(sp + 16, R(0));
            R(0) = gm_u8(sp + 16);
            gm_set_u8(R(23) + 7456, (uint8_t)R(0));
            R(0) = gm_u8(sp + 17);
            gm_set_u8(R(23) + 7457, (uint8_t)R(0));
            R(0) = gm_u8(sp + 18);
            gm_set_u8(R(23) + 7458, (uint8_t)R(0));
            R(0) = gm_u8(sp + 19);
            gm_set_u8(R(23) + 7459, (uint8_t)R(0));
            R(0) = gm_u8(R(28) + 31497);
            R(3) = gm_u8(R(18) + 3);
            cr_cmp_u(ctx, 0, R(0), 0x7u);
            R(0) = 230;
            gm_set_u8(sp + 40, (uint8_t)R(0));
            R(0) = 230;
            gm_set_u8(sp + 43, (uint8_t)R(3));
            gm_set_u8(sp + 41, (uint8_t)R(0));
            gm_set_u8(sp + 42, (uint8_t)R(27));
            if (CR_BIT(ctx, 2)) {
                R(0) = 50;
                gm_set_u8(sp + 40, (uint8_t)R(26));
                gm_set_u8(sp + 41, (uint8_t)R(0));
                gm_set_u8(sp + 42, (uint8_t)R(27));
            }
            R(3) = gm_u8(R(28) + 31497);
            R(0) = R(3) + 252;
            R(0) = R(0) & 0xFFu;
            if (CMPU(R(0), 0x1u) <= 0) {
                R(0) = 145;
                gm_set_u8(sp + 40, (uint8_t)R(0));
                R(0) = 55;
                gm_set_u8(sp + 41, (uint8_t)R(26));
                gm_set_u8(sp + 42, (uint8_t)R(0));
            }
            R(0) = gm_u32(sp + 40);
            NV_R(22, R(22) + 12);
            gm_set_u32(sp + 12, R(0));
            NV_R(21, R(21) + 2);
            NV_R(20, R(20) + 8);
            NV_R(19, R(19) + 12);
            R(0) = gm_u8(sp + 12);
            NV_R(18, R(18) + 4);
            gm_set_u8(R(23) + 9456, (uint8_t)R(0));
            NV_R(17, R(17) + 12);
            R(0) = gm_u8(sp + 13);
            NV_R(16, R(16) + 12);
            gm_set_u8(R(23) + 9457, (uint8_t)R(0));
            NV_R(29, R(29) + 1);
            R(0) = gm_u8(sp + 14);
            gm_set_u8(R(23) + 9458, (uint8_t)R(0));
            R(0) = gm_u8(sp + 15);
            gm_set_u8(R(23) + 9459, (uint8_t)R(0));
            NV_R(23, R(23) + 4);
        }
    }
    LFS(1, R(25) + 108);
    R(4) = R(28) + 0x10000u;
    STFS(R(28) + AC_POS_X, 1);
    R(3) = R(28) + 124;
    LFS(3, R(4) - 26028);
    LFS(2, R(15) + 124);
    STFS(R(28) + AC_POS_Y, 2);
    STFS(R(28) + AC_POS_Z, 3);
    BL(0x809DE89Cu, PSMTXTrans_801C0BD0);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 124;
    BL(0x809DE8A8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(1, R(25) + 136);
    R(3) = R(28) + 31488;
    LFS(2, R(25) + 156);
    LFS(3, R(25) + 216);
    LFS(4, R(25) + 208);
    BL(0x809DE8C0u, hle_fn_8015F140);
    R(3) = 1;
    R(11) = sp + 288;
}

/* 0x809DE970: probably the model's matrix (setDrawMatrix / calcWorld); calls getPlayer__9daPyMng_cFi, fn_800B2F10, rndInt__8dGameComFUl, testFlag__10daPlBase_cFi, fn_801C1650, sqrt__Q23EGG7Math_f_Ff ..; fields + 172, + 31456, + 31460, + 31464, + 31468, + 31488 (by use) */
static void ec3_calcModel_e970(GM_CTX) {
    I2_FN(0x809DE970u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    R(0) = 0x43300000u;
    NV_R(27, EC3_RO_EF88);
    NV_R(17, R(3));
    LFS(0, R(27) + 108);
    R(3) = 0;
    gm_set_u32(sp + 56, R(0));
    LFS(31, R(27) + 140);
    gm_set_u32(sp + 64, R(0));
    STFS(sp + 40, 0);
    STFS(sp + 44, 0);
    STFS(sp + 48, 0);
    BL(0x809DEA48u, hle_getPlayer__9daPyMng_cFi);
    LFS(0, R(27) + 152);
    R(3) = 0x80430000u;
    { uint32_t ea_ = sp + 152; st64(base, ea_, FU(0)); }
    R(0) = 400;
    LFS(0, R(27) + 188);
    NV_R(24, R(17));
    { uint32_t ea_ = sp + 160; st64(base, ea_, FU(0)); }
    NV_R(23, R(17));
    LFS(0, R(27) + 224);
    NV_R(22, R(17));
    { uint32_t ea_ = sp + 168; st64(base, ea_, FU(0)); }
    NV_R(21, R(17));
    LFS(28, R(27) + 108);
    NV_R(26, sp + 8);
    LFS(0, R(27) + 176);
    NV_R(25, R(17) + 17456);
    { uint32_t ea_ = sp + 176; st64(base, ea_, FU(0)); }
    FU(22) = FU(28);
    LFS(0, R(27) + 336);
    FU(24) = FU(28);
    { uint32_t ea_ = sp + 184; st64(base, ea_, FU(0)); }
    NV_R(20, R(17) + 9456);
    LFS(0, R(27) + 340);
    { uint32_t ea_ = sp + 192; st64(base, ea_, FU(0)); }
    NV_R(18, 0);
    LFS(0, R(27) + 232);
    NV_R(28, 255);
    NV_R(19, gm_u32(R(3) - 25088));
    NV_R(29, 0);
    { uint32_t ea_ = sp + 200; st64(base, ea_, FU(0)); }
    NV_R(30, 0x80430000u);
    LFS(0, R(27) + 220);
    NV_R(31, 55);
    { uint32_t ea_ = sp + 208; st64(base, ea_, FU(0)); }
    LFS(0, R(27) + 196);
    LFS(17, R(27) + 136);
    LFS(30, R(27) + 192);
    gm_set_u32(R(17) + 1356, R(0));
    LFS(18, R(27) + 156);
    LFS(19, R(27) + 316);
    LFS(20, R(27) + 168);
    LFS(21, R(27) + 328);
    LFS(23, R(27) + 164);
    LFS(27, R(27) + 332);
    LFS(25, R(27) + 260);
    { uint32_t ea_ = (R(27) + 128); FU(26) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 216; st64(base, ea_, FU(0)); }
    for (;;) {
        LFS(0, R(25) + 0);
        FU(14) = FU(17);
        STFS(sp + 28, 0);
        LFS(1, R(25) + 4);
        STFS(sp + 32, 1);
        LFS(0, R(25) + 8);
        STFS(sp + 36, 0);
        LFS(2, R(19) + 68);
        LFS(0, R(19) + 60);
        R(3) = gm_u32(R(24) + 11456);
        FS(0, F(0) - F(2));
        R(0) = R(3) - 10;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        FS(0, F(1) - F(0));
        FS(0, F(0) / F(2));
        FS(0, F(0) * F(0));
        FS(0, F(17) - F(0));
        FS(0, F(0) * F(0));
        FS(0, F(0) * F(0));
        FS(15, F(17) - F(0));
        int skip_47 = 0;
        if (!CR_BIT(ctx, 1)) {
            skip_47 = 1;
        }
        int skip_48 = 0;
        if (!skip_47) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_46 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(3), 1) == 0) {
                    skip_46 = 1;
                }
                if (!skip_46) {
                    if (CMPS(R(3), 2) == 0) {
                        skip_47 = 1;
                    }
                    if (!skip_47) {
                        skip_48 = 1;
                    }
                }
            }
            if (!skip_48) {
                if (!skip_47) {
                    if (!skip_46) {
                        LFS(1, R(27) + 276);
                        BL(0x809DEB7Cu, fn_800B2F10);
                        FS(14, F(18) + F(1));
                        LFS(1, R(27) + 176);
                        BL(0x809DEB88u, fn_800B2F10);
                        FS(2, F(20) * F(14));
                        FS(0, F(19) + F(1));
                        LFS(1, R(27) + 324);
                        STFS(R(24) + 13456, 2);
                        STFS(R(24) + 15456, 0);
                        BL(0x809DEBA0u, fn_800B2F10);
                        FS(3, F(1) - F(21));
                        cr_fcmp(ctx, 0, F(3), F(22));
                        if (CR_BIT(ctx, 0)) {
                            FU(1) = FU(21);
                            BL(0x809DEBB4u, fn_800B2F10);
                            FU(3) = FU(1);
                        }
                        FS(29, F(17) - F(3));
                        LFS(2, R(17) + 31468);
                        LFS(0, R(17) + 31460);
                        FU(1) = FU(17);
                        FS(2, F(2) * F(3));
                        FS(3, F(29) * F(29));
                        FS(16, F(0) - F(2));
                        FS(0, F(29) * F(3));
                        FS(2, F(23) * F(0));
                        { uint32_t ea_ = sp + 152; FU(0) = ld64(base, ea_); }
                        FS(29, F(0) + F(2));
                        BL(0x809DEBE8u, fn_800B2F10);
                        LFS(2, R(17) + 31464);
                        R(3) = 0x10000u;
                        LFS(0, R(17) + 31456);
                        FS(1, F(2) * F(1));
                        gm_set_u8(sp + 24, (uint8_t)R(28));
                        gm_set_u8(sp + 25, (uint8_t)R(28));
                        FS(1, F(29) * F(1));
                        gm_set_u8(sp + 26, (uint8_t)R(28));
                        FS(0, F(0) + F(1));
                        gm_set_u8(sp + 27, (uint8_t)R(28));
                        STFS(R(23) + 17456, 0);
                        R(0) = gm_u32(sp + 24);
                        STFS(R(23) + 17460, 16);
                        STFS(R(23) + 17464, 14);
                        gm_set_u32(sp + 20, R(0));
                        STFS(R(17) + 31488, 17);
                        R(0) = gm_u8(sp + 20);
                        gm_set_u8(R(24) + 9456, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 21);
                        gm_set_u8(R(24) + 9457, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 22);
                        gm_set_u8(R(24) + 9458, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 23);
                        gm_set_u8(R(24) + 9459, (uint8_t)R(0));
                        BL(0x809DEC4Cu, rndInt__8dGameComFUl_800B2EE0);
                        st16(base, (R(22) + 29456), R(3));
                        { uint32_t ea_ = sp + 160; FU(0) = ld64(base, ea_); }
                        LFS(1, R(24) + 15456);
                        FS(0, F(0) * F(1));
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 72; st64(base, ea_, FU(0)); }
                        R(0) = gm_u32(sp + 76);
                        st16(base, (R(22) + 30456), R(0));
                        R(3) = gm_u32(R(24) + 11456);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(24) + 11456, R(0));
                    }
                    FS(0, F(17) - F(29));
                    STFS(R(23) + 23456, 24);
                    STFS(R(23) + 23460, 24);
                    FS(0, F(0) * F(0));
                    STFS(R(23) + 23464, 24);
                    FS(29, F(17) - F(0));
                    gm_set_u32(R(24) + 5456, R(29));
                    FS(0, F(30) * F(29));
                    STFS(R(21) + 1456, 0);
                    STFS(R(21) + 1460, 0);
                    R(3) = gm_u32(R(24) + 11456);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(24) + 11456, R(0));
                }
            }
        }
        if (!skip_48) {
            LFS(1, R(25) + 0);
            STFS(sp + 28, 1);
            R(0) = gm_u32(R(30) - 24064);
            LFS(0, R(25) + 4);
            STFS(sp + 32, 0);
            R(3) = R(0) & 0x3u;
            LFS(0, R(25) + 8);
            STFS(sp + 36, 0);
            LFS(0, R(17) + AC_POS_X);
            FS(0, F(1) + F(0));
            STFS(sp + 28, 0);
            LFS(14, R(17) + 31488);
            BL(0x809DECE0u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(16, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 83;
                BL(0x809DECF4u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) == 0) {
                    LFS(0, R(16) + 172);
                    STFS(sp + 40, 0);
                    { uint32_t ea_ = sp + 168; FU(0) = ld64(base, ea_); }
                    LFS(2, R(16) + 176);
                    LFS(1, sp + 36);
                    FS(0, F(2) + F(0));
                    STFS(sp + 48, 1);
                    STFS(sp + 44, 0);
                    R(0) = gm_u32(R(24) + 11456);
                    if (CMPS(R(0), 2) == 0) {
                        R(3) = sp + 40;
                        R(4) = sp + 28;
                        BL(0x809DED34u, fn_801C1650);
                        BL(0x809DED38u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                        cr_fcmp(ctx, 0, F(1), F(27));
                        if (CR_BIT(ctx, 0)) {
                            R(12) = gm_u32(R(16) + 96);
                            R(3) = R(16);
                            R(4) = 0;
                            R(5) = 18;
                            R(12) = gm_u32(R(12) + 1016);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x809DED5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    }
                }
            }
            LFS(2, R(19) + 56);
            LFS(1, sp + 28);
            FS(0, F(2) - F(31));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(14, R(27) + 108);
            } else {
                LFS(0, R(19) + 64);
                FS(0, F(2) + F(0));
                FS(0, F(31) + F(0));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(14, R(27) + 108);
                }
            }
            LFS(0, R(19) + 68);
            LFS(2, R(19) + 60);
            LFS(1, sp + 32);
            FS(0, F(2) - F(0));
            FS(0, F(0) - F(31));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(14, R(27) + 108);
            } else {
                FS(0, F(31) + F(2));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(14, R(27) + 108);
                }
            }
            FS(2, F(17) - F(15));
            LFS(1, R(24) + 15456);
            { uint32_t ea_ = sp + 184; FU(0) = ld64(base, ea_); }
            R(3) = (int16_t)ld16(base, (R(22) + 30456));
            FS(2, F(19) * F(2));
            FS(1, F(0) * F(1));
            { uint32_t ea_ = sp + 176; FU(0) = ld64(base, ea_); }
            FS(0, F(0) + F(2));
            FS(0, F(0) * F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 72; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 76);
            R(3) = R(3) + R(0);
            st16(base, (R(22) + 30456), R(3));
            LFS(1, sp + 28);
            LFS(0, R(17) + AC_POS_X);
            LFS(2, sp + 36);
            FS(0, F(1) - F(0));
            LFS(1, sp + 32);
            STFS(R(23) + 17456, 0);
            STFS(R(23) + 17460, 1);
            STFS(R(23) + 17464, 2);
            LFS(0, sp + 28);
            cr_fcmp(ctx, 0, F(28), F(0));
            if (CR_BIT(ctx, 0)) {
                FU(28) = FU(0);
            }
        }
        { uint32_t ea_ = sp + 208; FU(0) = ld64(base, ea_); }
        FS(6, F(17) - F(15));
        gm_set_u32(sp + 68, R(29));
        FS(1, F(0) * F(14));
        { uint32_t ea_ = sp + 192; FU(0) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 64; FU(3) = ld64(base, ea_); }
        FS(5, F(0) * F(6));
        { uint32_t ea_ = sp + 200; FU(0) = ld64(base, ea_); }
        gm_set_u32(sp + 68, R(29));
        FS(2, F(0) * F(6));
        FU(5) = fctiw_bits(F(5), 1);
        { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
        FS(4, F(3) - F(26));
        { uint32_t ea_ = sp + 80; st64(base, ea_, FU(5)); }
        FU(3) = fctiw_bits(F(2), 1);
        FS(2, F(0) - F(26));
        R(0) = gm_u32(sp + 84);
        FU(0) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 96; st64(base, ea_, FU(3)); }
        FS(5, F(25) * F(6));
        R(0) = R(0) & 0xFFu;
        gm_set_u32(sp + 60, R(0));
        FS(1, F(15) * F(2));
        R(0) = gm_u32(sp + 100);
        FS(3, F(15) * F(4));
        { uint32_t ea_ = sp + 56; FU(2) = ld64(base, ea_); }
        FU(4) = fctiw_bits(F(5), 1);
        R(0) = R(0) & 0xFFu;
        gm_set_u32(sp + 60, R(0));
        { uint32_t ea_ = sp + 72; st64(base, ea_, FU(4)); }
        FS(4, F(2) - F(26));
        { uint32_t ea_ = sp + 56; FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 112; st64(base, ea_, FU(0)); }
        FS(0, F(2) - F(26));
        R(3) = gm_u32(sp + 76);
        FS(3, F(4) + F(3));
        R(0) = gm_u32(sp + 116);
        R(3) = R(3) + 5;
        gm_set_u8(sp + 24, (uint8_t)R(3));
        FS(0, F(0) + F(1));
        gm_set_u8(sp + 27, (uint8_t)R(0));
        FU(2) = fctiw_bits(F(3), 1);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 88; st64(base, ea_, FU(2)); }
        R(3) = gm_u32(sp + 92);
        { uint32_t ea_ = sp + 104; st64(base, ea_, FU(0)); }
        gm_set_u8(sp + 25, (uint8_t)R(3));
        R(3) = gm_u32(sp + 108);
        gm_set_u8(sp + 26, (uint8_t)R(3));
        R(0) = gm_u32(sp + 24);
        gm_set_u32(sp + 16, R(0));
        R(0) = gm_u8(sp + 16);
        gm_set_u8(R(24) + 7456, (uint8_t)R(0));
        R(0) = gm_u8(sp + 17);
        gm_set_u8(R(24) + 7457, (uint8_t)R(0));
        R(0) = gm_u8(sp + 18);
        gm_set_u8(R(24) + 7458, (uint8_t)R(0));
        R(0) = gm_u8(sp + 19);
        gm_set_u8(R(24) + 7459, (uint8_t)R(0));
        R(3) = (int16_t)ld16(base, (R(22) + 30456));
        R(4) = gm_u8(R(20) + 3);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        gm_set_u8(sp + 27, (uint8_t)R(4));
        R(0) = R(0) + R(3);
        st16(base, sp + 8, R(0));
        { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        { uint32_t ea_ = sp + 216; FU(0) = ld64(base, ea_); }
        FS(1, F(0) * F(1));
        BL(0x809DEF40u, hle_SinFIdx__Q24nw4r4mathFf);
        FS(3, F(17) - F(15));
        gm_set_u32(sp + 68, R(31));
        FS(2, F(20) * F(1));
        NV_R(18, R(18) + 1);
        gm_set_u32(sp + 60, R(29));
        cr_cmp_s(ctx, 0, (int32_t)R(18), 400);
        { uint32_t ea_ = sp + 56; FU(1) = ld64(base, ea_); }
        FS(4, F(25) * F(3));
        FS(2, F(20) + F(2));
        { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
        FS(1, F(1) - F(26));
        NV_R(25, R(25) + 12);
        FS(0, F(0) - F(26));
        FS(2, F(4) * F(2));
        FS(1, F(15) * F(1));
        NV_R(23, R(23) + 12);
        FS(0, F(15) * F(0));
        NV_R(22, R(22) + 2);
        FU(3) = fctiw_bits(F(2), 1);
        FU(2) = fctiw_bits(F(4), 1);
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 120; st64(base, ea_, FU(3)); }
        FU(0) = fctiw_bits(F(0), 1);
        NV_R(21, R(21) + 8);
        { uint32_t ea_ = sp + 128; st64(base, ea_, FU(2)); }
        R(3) = gm_u32(sp + 124);
        { uint32_t ea_ = sp + 144; st64(base, ea_, FU(0)); }
        NV_R(20, R(20) + 4);
        R(5) = R(3) + 145;
        R(4) = gm_u32(sp + 132);
        { uint32_t ea_ = sp + 136; st64(base, ea_, FU(1)); }
        R(0) = gm_u32(sp + 148);
        R(3) = gm_u32(sp + 140);
        gm_set_u8(sp + 24, (uint8_t)R(5));
        R(3) = R(4) + R(3);
        gm_set_u8(sp + 25, (uint8_t)R(3));
        gm_set_u8(sp + 26, (uint8_t)R(0));
        R(0) = gm_u32(sp + 24);
        gm_set_u32(sp + 12, R(0));
        R(0) = gm_u8(sp + 12);
        gm_set_u8(R(24) + 9456, (uint8_t)R(0));
        R(0) = gm_u8(sp + 13);
        gm_set_u8(R(24) + 9457, (uint8_t)R(0));
        R(0) = gm_u8(sp + 14);
        gm_set_u8(R(24) + 9458, (uint8_t)R(0));
        R(0) = gm_u8(sp + 15);
        gm_set_u8(R(24) + 9459, (uint8_t)R(0));
        NV_R(24, R(24) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(4) = R(17) + 0x10000u;
    LFS(2, R(27) + 108);
    LFS(1, R(17) + AC_POS_X);
    R(3) = R(17) + 124;
    LFS(0, R(4) - 26032);
    LFS(3, R(4) - 26028);
    FS(1, F(1) + F(0));
    STFS(R(17) + AC_POS_Y, 2);
    STFS(R(17) + AC_POS_X, 1);
    STFS(R(17) + AC_POS_Z, 3);
    BL(0x809DF030u, PSMTXTrans_801C0BD0);
    R(3) = R(17) + 1348;
    R(4) = R(17) + 124;
    BL(0x809DF03Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(1, R(27) + 136);
    R(3) = R(17) + 31488;
    LFS(2, R(27) + 156);
    LFS(3, R(27) + 216);
    LFS(4, R(27) + 208);
    BL(0x809DF054u, hle_fn_8015F140);
    LFS(2, R(19) + 56);
    LFS(0, R(27) + 344);
    LFS(1, R(17) + AC_POS_X);
    FS(0, F(2) - F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(17) + AC_POS_X, 0);
    } else {
        R(3) = R(17) + 0x10000u;
        LFS(1, R(27) + 348);
        LFS(2, R(27) + 352);
        R(3) = R(3) - 26032;
        LFS(3, R(27) + 240);
        LFS(4, R(27) + 148);
        BL(0x809DF090u, hle_fn_8015F140);
    }
    LFS(0, R(19) + 72);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25244);
    R(4) = 785;
    FS(0, F(0) - F(28));
    R(6) = 0;
    R(12) = gm_u32(R(3) + 0);
    FU(0) = fctiw_bits(F(0), 1);
    R(12) = gm_u32(R(12) + 44);
    { uint32_t ea_ = sp + 144; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 148);
    R(5) = (int16_t)R(0);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DF0C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 568; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 560; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 552; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 544; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 536; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 528; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 520; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 512; ctx->f[28].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 504; psq_l(ctx, base, 27, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 496; ctx->f[27].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 488; psq_l(ctx, base, 26, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 480; ctx->f[26].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 472; psq_l(ctx, base, 25, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 464; ctx->f[25].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 456; psq_l(ctx, base, 24, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 448; ctx->f[24].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 440; psq_l(ctx, base, 23, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 432; ctx->f[23].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 424; psq_l(ctx, base, 22, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 416; ctx->f[22].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 408; psq_l(ctx, base, 21, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 400; ctx->f[21].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 392; psq_l(ctx, base, 20, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 384; ctx->f[20].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 376; psq_l(ctx, base, 19, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 368; ctx->f[19].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 360; psq_l(ctx, base, 18, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 352; ctx->f[18].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 344; psq_l(ctx, base, 17, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 336; ctx->f[17].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 328; psq_l(ctx, base, 16, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 320; ctx->f[16].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 312; psq_l(ctx, base, 15, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 304; ctx->f[15].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 296; psq_l(ctx, base, 14, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 288; ctx->f[14].u = ld64(base, ea_); }
    R(11) = sp + 288;
}

/* 0x809DF180: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_800B2F10, rndInt__8dGameComFUl, SinFIdx__Q24nw4r4mathFf, PSMTXTrans, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, fn_8015F140; fields + 31488 (by use) */
static void ec3_calcModel_f180(GM_CTX) {
    I2_FN(0x809DF180u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(4) = 0x80430000u;
    NV_R(29, EC3_RO_EF88);
    NV_R(21, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    LFS(0, R(29) + 220);
    NV_R(19, R(3));
    R(0) = 250;
    gm_set_u32(R(3) + 1356, R(0));
    LFS(30, R(29) + 140);
    NV_R(27, R(19));
    LFS(29, R(29) + 356);
    NV_R(26, R(19));
    LFS(17, R(29) + 164);
    NV_R(25, R(19));
    LFS(18, R(29) + 168);
    NV_R(24, R(19));
    LFS(19, R(29) + 152);
    NV_R(23, R(3) + 17456);
    LFS(20, R(29) + 360);
    NV_R(22, R(3) + 9456);
    LFS(21, R(29) + 136);
    NV_R(28, sp + 8);
    LFS(22, R(29) + 188);
    NV_R(20, 0);
    LFS(23, R(29) + 108);
    NV_R(30, 0);
    LFS(24, R(29) + 364);
    NV_R(31, 255);
    LFS(25, R(29) + 368);
    LFS(26, R(29) + 196);
    LFS(27, R(29) + 264);
    LFS(28, R(29) + 308);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
    for (;;) {
        R(3) = gm_u32(R(27) + 11456);
        LFS(14, R(29) + 136);
        R(0) = R(3) - 10;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_50 = 0;
        if (!CR_BIT(ctx, 1)) {
            skip_50 = 1;
        }
        int skip_51 = 0;
        if (!skip_50) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_49 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(3), 1) == 0) {
                    skip_49 = 1;
                }
                if (!skip_49) {
                    if (CMPS(R(3), 2) == 0) {
                        skip_50 = 1;
                    }
                    if (!skip_50) {
                        skip_51 = 1;
                    }
                }
            }
            if (!skip_51) {
                if (!skip_50) {
                    if (!skip_49) {
                        LFS(1, R(29) + 152);
                        BL(0x809DF2E0u, fn_800B2F10);
                        FS(31, F(17) + F(1));
                        LFS(1, R(29) + 168);
                        BL(0x809DF2ECu, fn_800B2F10);
                        FS(2, F(19) * F(31));
                        FS(0, F(18) * F(1));
                        STFS(R(27) + 13456, 2);
                        FU(1) = FU(18);
                        STFS(R(27) + 15456, 0);
                        LFS(14, R(21) + 68);
                        LFS(16, R(21) + 60);
                        BL(0x809DF30Cu, fn_800B2F10);
                        FS(2, F(14) * F(1));
                        LFS(15, R(21) + 64);
                        FS(0, F(20) + F(16));
                        LFS(14, R(21) + 56);
                        LFS(1, R(29) + 136);
                        FS(16, F(0) + F(2));
                        BL(0x809DF328u, fn_800B2F10);
                        FS(0, F(15) * F(1));
                        gm_set_u8(sp + 24, (uint8_t)R(30));
                        R(3) = 0x10000u;
                        gm_set_u8(sp + 25, (uint8_t)R(30));
                        FS(0, F(14) + F(0));
                        gm_set_u8(sp + 26, (uint8_t)R(30));
                        STFS(R(26) + 17456, 0);
                        STFS(R(26) + 17460, 16);
                        gm_set_u8(sp + 27, (uint8_t)R(31));
                        STFS(R(26) + 17464, 31);
                        R(0) = gm_u32(sp + 24);
                        gm_set_u32(sp + 20, R(0));
                        STFS(R(19) + 31488, 21);
                        R(0) = gm_u8(sp + 20);
                        gm_set_u8(R(27) + 9456, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 21);
                        gm_set_u8(R(27) + 9457, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 22);
                        gm_set_u8(R(27) + 9458, (uint8_t)R(0));
                        R(0) = gm_u8(sp + 23);
                        gm_set_u8(R(27) + 9459, (uint8_t)R(0));
                        BL(0x809DF380u, rndInt__8dGameComFUl_800B2EE0);
                        st16(base, (R(25) + 29456), R(3));
                        LFS(0, R(27) + 15456);
                        FS(0, F(22) * F(0));
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
                        R(0) = gm_u32(sp + 44);
                        st16(base, (R(25) + 30456), R(0));
                        R(3) = gm_u32(R(27) + 11456);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(27) + 11456, R(0));
                    }
                    STFS(R(26) + 23456, 23);
                    FS(0, F(29) * F(31));
                    STFS(R(26) + 23460, 23);
                    STFS(R(26) + 23464, 23);
                    gm_set_u32(R(27) + 5456, R(30));
                    STFS(R(24) + 1456, 0);
                    STFS(R(24) + 1460, 0);
                    R(3) = gm_u32(R(27) + 11456);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(27) + 11456, R(0));
                }
            }
        }
        if (!skip_51) {
            LFS(0, R(27) + 13456);
            LFS(5, R(21) + 56);
            FS(1, F(24) * F(0));
            LFS(3, R(23) + 4);
            FS(0, F(5) - F(30));
            LFS(4, R(23) + 0);
            LFS(2, R(23) + 8);
            FS(1, F(3) - F(1));
            cr_fcmp(ctx, 0, F(4), F(0));
            STFS(sp + 28, 4);
            LFS(14, R(19) + 31488);
            STFS(sp + 36, 2);
            STFS(sp + 32, 1);
            if (CR_BIT(ctx, 0)) {
                FS(0, F(25) * F(30));
                LFS(1, R(21) + 64);
                FS(0, F(0) + F(1));
                FS(0, F(4) + F(0));
                STFS(sp + 28, 0);
            } else {
                LFS(1, R(21) + 64);
                FS(0, F(5) + F(1));
                FS(0, F(30) + F(0));
                cr_fcmp(ctx, 0, F(4), F(0));
                if (CR_BIT(ctx, 1)) {
                    FS(0, F(25) * F(30));
                    FS(0, F(0) + F(1));
                    FS(0, F(4) - F(0));
                    STFS(sp + 28, 0);
                }
            }
            LFS(2, R(21) + 68);
            LFS(0, R(21) + 60);
            LFS(1, sp + 32);
            FS(0, F(0) - F(2));
            FS(0, F(0) - F(30));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                FS(0, F(25) * F(30));
                FS(0, F(0) + F(2));
                FS(0, F(1) + F(0));
                STFS(sp + 32, 0);
            }
            NV_R(18, (int16_t)ld16(base, (R(25) + 29456)));
            st16(base, sp + 8, R(18));
            { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(26) * F(0));
            BL(0x809DF484u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(3, R(27) + 15456);
            FS(0, F(28) * F(1));
            LFS(2, sp + 28);
            FS(1, F(27) * F(3));
            LFS(3, sp + 32);
            FU(0) = fctiw_bits(F(0), 1);
            LFS(4, sp + 36);
            FU(1) = fctiw_bits(F(1), 1);
            { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
            { uint32_t ea_ = sp + 40; st64(base, ea_, FU(1)); }
            R(3) = gm_u32(sp + 52);
            R(0) = gm_u32(sp + 44);
            R(0) = (int16_t)R(0);
            R(0) = R(18) + R(0);
            st16(base, (R(25) + 29456), R(0));
            st16(base, (R(25) + 30456), R(3));
            STFS(R(26) + 17456, 2);
            STFS(R(26) + 17460, 3);
            STFS(R(26) + 17464, 4);
        }
        { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
        NV_R(20, R(20) + 1);
        gm_set_u8(sp + 24, (uint8_t)R(31));
        cr_cmp_s(ctx, 0, (int32_t)R(20), 250);
        FS(0, F(0) * F(14));
        NV_R(26, R(26) + 12);
        gm_set_u8(sp + 25, (uint8_t)R(31));
        NV_R(25, R(25) + 2);
        NV_R(24, R(24) + 8);
        NV_R(23, R(23) + 12);
        FU(0) = fctiw_bits(F(0), 1);
        gm_set_u8(sp + 26, (uint8_t)R(31));
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 52);
        gm_set_u8(sp + 27, (uint8_t)R(0));
        R(0) = gm_u32(sp + 24);
        gm_set_u32(sp + 16, R(0));
        R(0) = gm_u8(sp + 16);
        gm_set_u8(R(27) + 7456, (uint8_t)R(0));
        R(0) = gm_u8(sp + 17);
        gm_set_u8(R(27) + 7457, (uint8_t)R(0));
        R(0) = gm_u8(sp + 18);
        gm_set_u8(R(27) + 7458, (uint8_t)R(0));
        R(0) = gm_u8(sp + 19);
        gm_set_u8(R(27) + 7459, (uint8_t)R(0));
        R(0) = gm_u8(R(22) + 3);
        NV_R(22, R(22) + 4);
        gm_set_u8(sp + 27, (uint8_t)R(0));
        gm_set_u8(sp + 24, (uint8_t)R(30));
        gm_set_u8(sp + 25, (uint8_t)R(30));
        gm_set_u8(sp + 26, (uint8_t)R(31));
        R(0) = gm_u32(sp + 24);
        gm_set_u32(sp + 12, R(0));
        R(0) = gm_u8(sp + 12);
        gm_set_u8(R(27) + 9456, (uint8_t)R(0));
        R(0) = gm_u8(sp + 13);
        gm_set_u8(R(27) + 9457, (uint8_t)R(0));
        R(0) = gm_u8(sp + 14);
        gm_set_u8(R(27) + 9458, (uint8_t)R(0));
        R(0) = gm_u8(sp + 15);
        gm_set_u8(R(27) + 9459, (uint8_t)R(0));
        NV_R(27, R(27) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(29) + 108);
    R(3) = R(19) + 124;
    LFS(3, R(29) + 372);
    FU(2) = FU(1);
    STFS(R(19) + AC_POS_X, 1);
    STFS(R(19) + AC_POS_Y, 1);
    STFS(R(19) + AC_POS_Z, 3);
    BL(0x809DF59Cu, PSMTXTrans_801C0BD0);
    R(3) = R(19) + 1348;
    R(4) = R(19) + 124;
    BL(0x809DF5A8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(1, R(29) + 136);
    R(3) = R(19) + 31488;
    LFS(2, R(29) + 156);
    LFS(3, R(29) + 216);
    LFS(4, R(29) + 208);
    BL(0x809DF5C0u, hle_fn_8015F140);
    { uint32_t ea_ = (uint32_t)sp + 408; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 400; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 392; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 384; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 376; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 368; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 360; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 352; ctx->f[28].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 344; psq_l(ctx, base, 27, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 336; ctx->f[27].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 328; psq_l(ctx, base, 26, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 320; ctx->f[26].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 312; psq_l(ctx, base, 25, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 304; ctx->f[25].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 296; psq_l(ctx, base, 24, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 288; ctx->f[24].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 280; psq_l(ctx, base, 23, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 272; ctx->f[23].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 264; psq_l(ctx, base, 22, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 256; ctx->f[22].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 248; psq_l(ctx, base, 21, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 240; ctx->f[21].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 232; psq_l(ctx, base, 20, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 224; ctx->f[20].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 216; psq_l(ctx, base, 19, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 208; ctx->f[19].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 200; psq_l(ctx, base, 18, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 192; ctx->f[18].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 184; psq_l(ctx, base, 17, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 176; ctx->f[17].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 168; psq_l(ctx, base, 16, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 160; ctx->f[16].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 152; psq_l(ctx, base, 15, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 144; ctx->f[15].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 136; psq_l(ctx, base, 14, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 128; ctx->f[14].u = ld64(base, ea_); }
    R(11) = sp + 128;
}

/* 0x809DF670: daEnCloud_c::execute (vtable 0x80AE1558 + 0x20) */
static void ec3_execute(GM_CTX) {
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25136);
    R(4) = R(4) + 0x90000u;
    R(0) = gm_u8(R(4) + 280);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80430000u;
        R(0) = gm_u8(D_80429CFA);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(0) = gm_u8(R(3) + 31497);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 4) == 0) {
            hle_Cloud_death_execute(ctx, base); return;
            hle_fn_3_3BBA0(ctx, base); return;
            hle_fn_3_3C3B0(ctx, base);
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            hle_fn_3_3BBA0(ctx, base); return;
            hle_fn_3_3C3B0(ctx, base);
            return;
        }
        if (CMPS(R(0), 8) == 0) {
            hle_fn_3_3C3B0(ctx, base);
            return;
        }
        hle_Cloud_death_execute(ctx, base); return;
    }
    hle_fn_3_3A3B0(ctx, base); return;
    hle_Cloud_death_execute(ctx, base); return;
    hle_fn_3_3BBA0(ctx, base); return;
    hle_fn_3_3C3B0(ctx, base); return;
}

/* 0x809DF6D8: (empty; no StateID or vtable here refers to it) (by use) */
static void ec3_noop_df6d8(GM_CTX) {
    return;
}

/* 0x809DF6E0: daEnCloud_c::draw (vtable 0x80AE1558 + 0x2C) */
static void ec3_draw(GM_CTX) {
    I2_FN(0x809DF6E0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809DF6FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809DF710: daEnCloud_c::doDelete (vtable 0x80AE1558 + 0x14) */
static void ec3_doDelete(GM_CTX) {
    I2_FN(0x809DF710u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809DF728u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x809DF748u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809DF760: daEnCloud_c::dtor (vtable 0x80AE1558 + 0x48) */
static void ec3_dtor(GM_CTX) {
    I2_FN(0x809DF760u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    R(3) = R(3) + 0x10000u;
    NV_R(31, 0x809A0000u);
    R(4) = R(31) + 12000;
    R(5) = 12;
    R(6) = 500;
    R(3) = R(3) - 32036;
    BL(0x809DF7A8u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(28); R(30) = a_ + 0x544u; ctx->xer_ca = R(30) < a_; }
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 22108;
        R(4) = R(31) + 12000;
        R(5) = 12;
        R(6) = 500;
        BL(0x809DF7C4u, __destroy_arr_802DCA98);
        R(3) = R(30) + 16108;
        R(4) = R(31) + 12000;
        R(5) = 12;
        R(6) = 500;
        BL(0x809DF7D8u, __destroy_arr_802DCA98);
        NV_R(31, 0x809C0000u);
        R(3) = R(30) + 8108;
        R(4) = R(31) + 22464;
        R(5) = 4;
        R(6) = 500;
        BL(0x809DF7F0u, __destroy_arr_802DCA98);
        R(3) = R(30) + 6108;
        R(4) = R(31) + 22464;
        R(5) = 4;
        R(6) = 500;
        BL(0x809DF804u, __destroy_arr_802DCA98);
        R(3) = R(30) + 108;
        R(4) = D_809A2F20;
        R(5) = 8;
        R(6) = 500;
        BL(0x809DF81Cu, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x809DF834u, hle___dt__Q23m3d9scnLeaf_cFv);
            }
        }
    }
    R(3) = R(28) + 1316;
    R(4) = -1;
    BL(0x809DF840u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x809DF84Cu, hle___dt__5dEn_cFv);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x809DF85Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x809DF880: a tail call to fn_80008C50 (no StateID or vtable here refers to it) (by use) */
static void ec3_thunk_df880(GM_CTX) {
    fn_80008C50(ctx, base); return;
}

/* 0x809DF890: a tail call to fn_80008C50 (no StateID or vtable here refers to it) (by use) */
static void ec3_thunk_df890(GM_CTX) {
    fn_80008C50(ctx, base); return;
}

/* 0x809DF8A0: the profile's build (EN_CLOUDLT): new daEnCloudlt_c, its constructor inlined (the vtable 0x80AE1888) */
static void ec4_build(GM_CTX) {
    I2_FN(0x809DF8A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 7216;
    BL(0x809DF8BCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809DF8CCu, hle___ct__5dEn_cFv);
        R(3) = R(28) + 1316;
        R(4) = EC4_VTABLE;
        gm_set_u32(R(28) + 96, R(4));
        BL(0x809DF8E0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(27, R(28) + 1348);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1344, R(29));
        R(3) = R(27);
        BL(0x809DF8F4u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = EC4_DATA_1B08;
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(27) + 108;
        R(4) = FN_EBC_NOOP_D2910;
        R(5) = D_809A2F20;
        R(6) = 8;
        R(7) = 75;
        BL(0x809DF920u, __construct_array_802DC9A0);
        NV_R(31, 0x809D0000u);
        NV_R(30, 0x809C0000u);
        R(3) = R(27) + 1008;
        R(6) = 4;
        R(4) = R(31) + 10528;
        R(5) = R(30) + 22464;
        R(7) = 75;
        BL(0x809DF940u, __construct_array_802DC9A0);
        R(3) = R(27) + 1308;
        R(4) = R(31) + 10528;
        R(5) = R(30) + 22464;
        R(6) = 4;
        R(7) = 75;
        BL(0x809DF958u, __construct_array_802DC9A0);
        NV_R(30, 0x809D0000u);
        NV_R(31, 0x809A0000u);
        R(3) = R(27) + 2508;
        R(6) = 12;
        R(4) = R(30) + 10544;
        R(5) = R(31) + 12000;
        R(7) = 75;
        BL(0x809DF978u, __construct_array_802DC9A0);
        R(3) = R(27) + 3408;
        R(4) = R(30) + 10544;
        R(5) = R(31) + 12000;
        R(6) = 12;
        R(7) = 75;
        BL(0x809DF990u, __construct_array_802DC9A0);
        R(3) = R(28) + 6300;
        R(4) = R(30) + 10544;
        R(5) = R(31) + 12000;
        R(6) = 12;
        R(7) = 75;
        BL(0x809DF9A8u, __construct_array_802DC9A0);
        gm_set_u32(R(28) + 7200, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x809DF9D0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80AE1B08) (by use) */
static void ec4_stateIf1B08_dtor(GM_CTX) {
    I2_FN(0x809DF9D0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    NV_R(31, 0x809A0000u);
    R(5) = 12;
    R(4) = R(31) + 12000;
    R(6) = 75;
    R(3) = R(3) + 3408;
    BL(0x809DFA10u, __destroy_arr_802DCA98);
    R(3) = R(29) + 2508;
    R(4) = R(31) + 12000;
    R(5) = 12;
    R(6) = 75;
    BL(0x809DFA24u, __destroy_arr_802DCA98);
    NV_R(31, 0x809C0000u);
    R(3) = R(29) + 1308;
    R(4) = R(31) + 22464;
    R(5) = 4;
    R(6) = 75;
    BL(0x809DFA3Cu, __destroy_arr_802DCA98);
    R(3) = R(29) + 1008;
    R(4) = R(31) + 22464;
    R(5) = 4;
    R(6) = 75;
    BL(0x809DFA50u, __destroy_arr_802DCA98);
    R(3) = R(29) + 108;
    R(4) = D_809A2F20;
    R(5) = 8;
    R(6) = 75;
    BL(0x809DFA68u, __destroy_arr_802DCA98);
    if (CMPS(R(29), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x809DFA80u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809DFA90u, __dl__FPv_802B9280);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809DFAB0: not read further (by use): calls fn_802E8868; fields + 0, + 4, + 8 */
static void ec4_dfab0(GM_CTX) {
    I2_FN(0x809DFAB0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    LFS(1, R(3) + 0);
    LFS(0, R(3) + FB_PARAM);
    FS(1, F(1) * F(1));
    LFS(2, R(3) + FB_PROF_NAME);
    FS(0, F(0) * F(0));
    FS(2, F(2) * F(2));
    FS(0, F(1) + F(0));
    FS(1, F(2) + F(0));
    BL(0x809DFAF0u, hle_fn_802E8868);
    R(3) = 0x80AD0000u;
    F(1) = frsp(F(1));
    LFS(0, F_0_F140);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 0);
        FS(0, F(0) / F(1));
        STFS(R(31) + 0, 0);
        LFS(0, R(30) + FB_PARAM);
        FS(0, F(0) / F(1));
        STFS(R(31) + 4, 0);
        LFS(0, R(30) + FB_PROF_NAME);
        FS(0, F(0) / F(1));
        STFS(R(31) + 8, 0);
    } else {
        STFS(R(31) + 0, 0);
        STFS(R(31) + 4, 0);
        STFS(R(31) + 8, 0);
    }
}

/* 0x809DFB50: not read further (by use): calls ec4_dfab0; fields + 0, + 4, + 8 */
static void ec4_dfb50(GM_CTX) {
    I2_FN(0x809DFB50u);
    gptr sp = gm_frame_sp;
    R(6) = R(4);
    LFS(1, R(4) + 0);
    R(4) = R(5);
    LFS(0, R(3) + 0);
    FS(0, F(1) - F(0));
    STFS(sp + 8, 0);
    LFS(1, R(6) + 4);
    LFS(0, R(3) + FB_PARAM);
    FS(0, F(1) - F(0));
    STFS(sp + 12, 0);
    LFS(0, R(3) + FB_PROF_NAME);
    R(3) = sp + 8;
    LFS(1, R(6) + 8);
    FS(0, F(1) - F(0));
    STFS(sp + 16, 0);
    BL(0x809DFB9Cu, hle_fn_3_3CCE0);
}

/* 0x809DFBB0: daEnCloudlt_c::create (vtable 0x80AE1888 + 0x8) */
static void ec4_create(GM_CTX) {
    I2_FN(0x809DFBB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 1316;
    NV_R(28, EC4_PROFILE);
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809DFBF4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80AD0000u;
    R(4) = gm_u32(R(31) + FB_PARAM);
    LFS(0, F_0_F140);
    R(0) = 0;
    gm_set_u8(R(31) + 5996, (uint8_t)R(4));
    R(3) = 0x80430000u;
    R(5) = R(28) + 12;
    R(4) = R(28) + 32;
    STFS(R(31) + 7204, 0);
    gm_set_u32(R(31) + 5992, R(0));
    R(3) = gm_u32(R(3) - 24520);
    R(3) = R(3) + 4;
    BL(0x809DFC28u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + 1344, R(3));
    R(3) = R(31) + 1344;
    R(4) = R(28) + 44;
    BL(0x809DFC38u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(29, R(3));
    R(3) = R(31) + 1344;
    R(4) = R(28) + 56;
    BL(0x809DFC48u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, R(3));
    R(3) = R(31) + 1344;
    R(4) = R(28) + 68;
    BL(0x809DFC58u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1348;
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(6) = sp + 8;
    R(9) = R(31) + 1316;
    R(7) = -1;
    gm_set_u32(sp + 16, R(29));
    R(8) = 133;
    BL(0x809DFC84u, fn_80009220);
    R(3) = R(31) + 1316;
    BL(0x809DFC8Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24120);
    R(4) = gm_u32(R(4) - 24936);
    R(0) = gm_u8(R(3) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(4) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(31) + 5996);
    R(5) = R(31) + 5956;
    BL(0x809DFCC8u, hle_getRectByID__9dCourse_cFUcP5mRect);
    R(6) = 0x80B10000u;
    R(0) = 0x43300000u;
    R(3) = ld16(base, (EC4_BSS_3630));
    R(5) = 0x80AD0000u;
    gm_set_u32(sp + 28, R(3));
    R(7) = 0x80AD0000u;
    LFS(2, F_0_F140);
    R(3) = R(3) + 10;
    gm_set_u32(sp + 24, R(0));
    R(0) = R(3) & 0xFFFFu;
    { uint32_t ea_ = (R(5) - 3768); FU(1) = ld64(base, ea_); }
    R(4) = 0x80AD0000u;
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0xC8u);
    LFS(4, R(31) + 5956);
    FS(1, F(0) - F(1));
    LFS(3, R(31) + 5964);
    LFS(0, R(4) - 3772);
    FS(4, F(4) + F(3));
    LFS(3, R(31) + 5960);
    FS(0, F(0) + F(1));
    LFS(1, R(31) + 5968);
    STFS(R(31) + AC_POS_X, 4);
    FS(1, F(3) - F(1));
    STFS(R(31) + 5972, 2);
    STFS(R(31) + AC_POS_Y, 1);
    STFS(R(31) + 5976, 2);
    STFS(R(31) + 5980, 2);
    STFS(R(31) + 5984, 2);
    STFS(R(31) + 7208, 0);
    st16(base, (R(6) + 13872), R(3));
    if (CR_BIT(ctx, 1)) {
        R(0) = 0;
        st16(base, (R(6) + 13872), R(0));
    }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x809DFD80: not read further (by use): calls getPlayer__9daPyMng_cFi, testFlag__10daPlBase_cFi, fn_8015F140, fn_800B2F60, fn_800B2F10, SinFIdx__Q24nw4r4mathFf ..; fields + 5956, + 5960, + 5964, + 5968, + 5988, + 7208 */
static void ec4_dfd80(GM_CTX) {
    I2_FN(0x809DFD80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 304;
    R(4) = 0x80430000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 104, R(0));
    NV_R(30, R(3));
    NV_R(15, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    gm_set_u32(sp + 112, R(0));
    NV_R(25, EC4_RO_F108);
    R(3) = 0;
    BL(0x809DFE4Cu, hle_getPlayer__9daPyMng_cFi);
    LFS(14, R(25) + 56);
    STFS(sp + 76, 14);
    LFS(30, R(25) + 72);
    STFS(sp + 80, 14);
    STFS(sp + 84, 14);
    LFS(5, R(30) + 5956);
    LFS(1, R(15) + 64);
    LFS(2, R(15) + 56);
    FS(0, F(5) - F(30));
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(3, R(30) + 5964);
        FS(0, F(5) + F(3));
        FS(0, F(30) + F(0));
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            LFS(0, R(25) + 84);
            R(0) = 75;
            LFS(2, R(30) + 5968);
            NV_R(16, R(30));
            FS(29, F(3) / F(0));
            LFS(4, R(25) + 80);
            LFS(1, R(30) + 5960);
            NV_R(14, R(30) + 5972);
            STFS(sp + 72, 14);
            NV_R(18, 0);
            FS(0, F(2) / F(0));
            gm_set_u32(R(30) + 1356, R(0));
            FS(3, F(4) * F(3));
            FS(2, F(4) * F(2));
            FS(29, F(29) + F(0));
            FS(3, F(5) + F(3));
            FS(0, F(1) - F(2));
            STFS(sp + 64, 3);
            STFS(sp + 68, 0);
            for (;;) {
                R(3) = R(18);
                BL(0x809DFEECu, hle_getPlayer__9daPyMng_cFi);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(17, R(3));
                    R(4) = 83;
                    BL(0x809DFF00u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(17);
                        R(4) = 43;
                        BL(0x809DFF14u, hle_testFlag__10daPlBase_cFi);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        int skip_52 = 0;
                        if (CR_BIT(ctx, 2)) {
                            R(3) = R(17);
                            R(4) = 12;
                            BL(0x809DFF28u, hle_testFlag__10daPlBase_cFi);
                            if (CMPS(R(3), 0) == 0) skip_52 = 1;
                        }
                        if (!skip_52) {
                            LFS(1, R(25) + 88);
                            R(3) = R(14);
                            LFS(2, R(25) + 92);
                            LFS(3, R(25) + 0);
                            LFS(4, R(25) + 96);
                            BL(0x809DFF48u, hle_fn_8015F140);
                        } else {
                            R(3) = R(17);
                            R(4) = 46;
                            BL(0x809DFF58u, hle_testFlag__10daPlBase_cFi);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            int skip_53 = 0;
                            if (CR_BIT(ctx, 2)) {
                                R(3) = R(17);
                                R(4) = 41;
                                BL(0x809DFF6Cu, hle_testFlag__10daPlBase_cFi);
                                if (CMPS(R(3), 0) == 0) skip_53 = 1;
                            }
                            if (!skip_53) {
                                LFS(1, R(25) + 100);
                                R(3) = R(14);
                                LFS(2, R(25) + 92);
                                LFS(3, R(25) + 0);
                                LFS(4, R(25) + 96);
                                BL(0x809DFF8Cu, hle_fn_8015F140);
                            } else {
                                STFS(R(16) + 5972, 14);
                            }
                        }
                    }
                }
                NV_R(18, R(18) + 1);
                NV_R(16, R(16) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(18), 4);
                NV_R(14, R(14) + 4);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            LFS(0, R(25) + 112);
            R(3) = R(25) + 0;
            { uint32_t ea_ = sp + 144; st64(base, ea_, FU(0)); }
            NV_R(23, R(30));
            LFS(0, R(25) + 128);
            NV_R(22, R(30));
            { uint32_t ea_ = sp + 152; st64(base, ea_, FU(0)); }
            NV_R(21, R(30));
            LFS(0, R(25) + 136);
            NV_R(20, R(30));
            { uint32_t ea_ = sp + 160; st64(base, ea_, FU(0)); }
            NV_R(19, R(30) + 3856);
            LFS(0, R(25) + 148);
            NV_R(18, R(30) + 6300);
            { uint32_t ea_ = sp + 176; st64(base, ea_, FU(0)); }
            NV_R(17, R(30) + 4756);
            LFS(0, R(25) + 144);
            NV_R(16, R(30) + 2656);
            { uint32_t ea_ = sp + 168; st64(base, ea_, FU(0)); }
            NV_R(14, sp + 8);
            LFS(0, R(25) + 152);
            NV_R(31, 0);
            { uint32_t ea_ = sp + 184; st64(base, ea_, FU(0)); }
            NV_R(26, 0);
            LFS(0, R(25) + 156);
            NV_R(27, 255);
            { uint32_t ea_ = sp + 192; st64(base, ea_, FU(0)); }
            NV_R(28, 400);
            LFS(0, R(25) + 160);
            NV_R(29, 250);
            { uint32_t ea_ = sp + 200; st64(base, ea_, FU(0)); }
            LFS(0, R(25) + 84);
            { uint32_t ea_ = sp + 208; st64(base, ea_, FU(0)); }
            LFS(0, R(25) + 164);
            { uint32_t ea_ = sp + 216; st64(base, ea_, FU(0)); }
            LFS(0, R(25) + 100);
            LFS(19, R(25) + 88);
            LFS(15, R(25) + 104);
            LFS(16, R(25) + 80);
            LFS(17, R(25) + 120);
            LFS(18, R(25) + 124);
            LFS(20, R(25) + 132);
            LFS(21, R(25) + 76);
            LFS(22, R(25) + 56);
            LFS(28, R(25) + 140);
            LFS(23, R(3) + 12);
            { uint32_t ea_ = (R(25) + 184); FU(24) = ld64(base, ea_); }
            LFS(25, R(25) + 168);
            { uint32_t ea_ = sp + 224; st64(base, ea_, FU(0)); }
            { uint32_t ea_ = (R(25) + 64); FU(26) = ld64(base, ea_); }
            LFS(27, R(25) + 172);
            for (;;) {
                LFS(1, R(25) + 88);
                BL(0x809E007Cu, fn_800B2F60);
                R(3) = gm_u32(R(23) + 2956);
                FU(14) = FU(1);
                LFS(31, R(25) + 88);
                R(0) = R(3) - 10;
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                int skip_55 = 0;
                if (!CR_BIT(ctx, 1)) {
                    skip_55 = 1;
                }
                int skip_57 = 0;
                if (!skip_55) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    int skip_54 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPS(R(3), 1) == 0) {
                            skip_54 = 1;
                        }
                        if (!skip_54) {
                            if (CMPS(R(3), 2) == 0) {
                                skip_55 = 1;
                            }
                            if (!skip_55) {
                                if (CMPS(R(3), 20) == 0) {
                                    skip_55 = 1;
                                }
                                if (!skip_55) {
                                    skip_57 = 1;
                                }
                            }
                        }
                    }
                    if (!skip_57) {
                        if (!skip_55) {
                            if (!skip_54) {
                                LFS(1, R(25) + 108);
                                BL(0x809E00C0u, fn_800B2F10);
                                FS(31, F(15) + F(1));
                                LFS(1, R(25) + 116);
                                BL(0x809E00CCu, fn_800B2F10);
                                FS(2, F(17) * F(14));
                                { uint32_t ea_ = sp + 144; FU(0) = ld64(base, ea_); }
                                FS(3, F(16) * F(31));
                                R(3) = sp + 12;
                                FS(1, F(0) * F(1));
                                FU(0) = fctiw_bits(F(2), 1);
                                STFS(R(23) + 3256, 3);
                                { uint32_t ea_ = sp + 120; st64(base, ea_, FU(0)); }
                                STFS(R(23) + 3556, 1);
                                R(0) = gm_u32(sp + 124);
                                st16(base, sp + 12, R(0));
                                { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                                FS(1, F(18) * F(0));
                                BL(0x809E0104u, hle_SinFIdx__Q24nw4r4mathFf);
                                LFS(3, R(30) + 5964);
                                FS(0, F(17) * F(14));
                                LFS(2, sp + 64);
                                R(3) = sp + 10;
                                FS(3, F(16) * F(3));
                                FU(0) = fctiw_bits(F(0), 1);
                                FS(1, F(3) * F(1));
                                { uint32_t ea_ = sp + 128; st64(base, ea_, FU(0)); }
                                R(0) = gm_u32(sp + 132);
                                FS(0, F(31) * F(1));
                                st16(base, sp + 10, R(0));
                                FS(0, F(2) + F(0));
                                STFS(sp + 88, 0);
                                { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                                FS(1, F(18) * F(0));
                                BL(0x809E0144u, hle_CosFIdx__Q24nw4r4mathFf);
                                LFS(5, R(30) + 5968);
                                FS(2, F(19) - F(31));
                                { uint32_t ea_ = sp + 152; FU(0) = ld64(base, ea_); }
                                FS(5, F(16) * F(5));
                                LFS(4, sp + 68);
                                FS(3, F(0) * F(29));
                                LFS(6, sp + 88);
                                FS(0, F(16) * F(2));
                                FS(1, F(5) * F(1));
                                FS(0, F(16) + F(0));
                                FS(1, F(31) * F(1));
                                FS(14, F(3) * F(0));
                                FS(0, F(4) + F(1));
                                STFS(sp + 92, 0);
                                cr_fcmp(ctx, 0, F(14), F(20));
                                STFS(R(22) + 3856, 6);
                                STFS(R(22) + 3860, 0);
                                STFS(R(22) + 3864, 31);
                                if (CR_BIT(ctx, 1)) {
                                    FU(14) = FU(20);
                                }
                                cr_fcmp(ctx, 0, F(14), F(21));
                                if (CR_BIT(ctx, 0)) {
                                    FU(14) = FU(21);
                                }
                                gm_set_u8(sp + 36, (uint8_t)R(26));
                                R(3) = 0x10000u;
                                gm_set_u8(sp + 37, (uint8_t)R(26));
                                gm_set_u8(sp + 38, (uint8_t)R(26));
                                gm_set_u8(sp + 39, (uint8_t)R(27));
                                R(0) = gm_u32(sp + 36);
                                gm_set_u32(sp + 32, R(0));
                                STFS(R(30) + 5988, 19);
                                R(0) = gm_u8(sp + 32);
                                gm_set_u8(R(23) + 2656, (uint8_t)R(0));
                                R(0) = gm_u8(sp + 33);
                                gm_set_u8(R(23) + 2657, (uint8_t)R(0));
                                R(0) = gm_u8(sp + 34);
                                gm_set_u8(R(23) + 2658, (uint8_t)R(0));
                                R(0) = gm_u8(sp + 35);
                                gm_set_u8(R(23) + 2659, (uint8_t)R(0));
                                BL(0x809E01E4u, rndInt__8dGameComFUl_800B2EE0);
                                st16(base, (R(21) + 5656), R(3));
                                { uint32_t ea_ = sp + 160; FU(0) = ld64(base, ea_); }
                                LFS(1, R(23) + 3556);
                                FS(0, F(0) * F(1));
                                FU(0) = fctiw_bits(F(0), 1);
                                { uint32_t ea_ = sp + 136; st64(base, ea_, FU(0)); }
                                R(0) = gm_u32(sp + 140);
                                st16(base, (R(21) + 5806), R(0));
                                STFS(R(20) + 1456, 14);
                                STFS(R(20) + 1460, 22);
                                R(3) = gm_u32(R(23) + 2956);
                                R(0) = R(3) + 1;
                                gm_set_u32(R(23) + 2956, R(0));
                            }
                            STFS(R(22) + 4756, 22);
                            STFS(R(22) + 4760, 22);
                            STFS(R(22) + 4764, 22);
                            gm_set_u32(R(23) + 2056, R(26));
                            R(3) = gm_u32(R(23) + 2956);
                            R(0) = R(3) + 1;
                            gm_set_u32(R(23) + 2956, R(0));
                        }
                    }
                }
                if (!skip_57) {
                    LFS(2, R(19) + 0);
                    STFS(sp + 88, 2);
                    LFS(1, R(19) + 4);
                    STFS(sp + 92, 1);
                    LFS(0, R(19) + 8);
                    STFS(sp + 96, 0);
                    LFS(3, R(15) + 56);
                    LFS(31, R(30) + 5988);
                    FS(0, F(3) - F(30));
                    cr_fcmp(ctx, 0, F(2), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(31, R(25) + 56);
                        skip_57 = 1;
                    }
                    if (!skip_57) {
                        LFS(0, R(15) + 64);
                        FS(0, F(3) + F(0));
                        FS(0, F(30) + F(0));
                        cr_fcmp(ctx, 0, F(2), F(0));
                        if (CR_BIT(ctx, 1)) {
                            LFS(31, R(25) + 56);
                            skip_57 = 1;
                        }
                        if (!skip_57) {
                            LFS(0, R(15) + 68);
                            LFS(2, R(15) + 60);
                            FS(0, F(2) - F(0));
                            FS(0, F(0) - F(30));
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 0)) {
                                LFS(31, R(25) + 56);
                                skip_57 = 1;
                            }
                            if (!skip_57) {
                                FS(0, F(30) + F(2));
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 1)) {
                                    LFS(31, R(25) + 56);
                                    skip_57 = 1;
                                }
                                if (!skip_57) {
                                    R(3) = 0x80430000u;
                                    R(3) = gm_u32(R(3) - 24064);
                                    R(0) = rotl32(R(3), 2) & 0xCu;
                                    R(3) = R(3) & 0x3u;
                                    R(4) = R(30) + R(0);
                                    LFS(0, R(4) + 5972);
                                    FS(0, F(0) * F(23));
                                    FS(14, F(28) + F(0));
                                    BL(0x809E02DCu, hle_getPlayer__9daPyMng_cFi);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    NV_R(24, R(3));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(4) = 83;
                                        BL(0x809E02F0u, hle_testFlag__10daPlBase_cFi);
                                        if (CMPS(R(3), 0) == 0) {
                                            LFS(0, R(24) + 172);
                                            R(3) = sp + 76;
                                            STFS(sp + 76, 0);
                                            R(4) = sp + 88;
                                            { uint32_t ea_ = sp + 168; FU(0) = ld64(base, ea_); }
                                            LFS(2, R(24) + 176);
                                            LFS(1, sp + 96);
                                            FS(0, F(2) + F(0));
                                            STFS(sp + 84, 1);
                                            STFS(sp + 80, 0);
                                            BL(0x809E0324u, fn_801C1650);
                                            BL(0x809E0328u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                            cr_fcmp(ctx, 0, F(1), F(28));
                                            if (CR_BIT(ctx, 0)) {
                                                R(0) = gm_u32(R(23) + 2956);
                                                if (CMPS(R(0), 10) != 0) {
                                                    R(0) = R(28) ^ 0x80000000u;
                                                    gm_set_u32(sp + 108, R(0));
                                                    { uint32_t ea_ = sp + 104; FU(0) = ld64(base, ea_); }
                                                    FS(1, F(0) - F(24));
                                                    { uint32_t ea_ = sp + 176; FU(0) = ld64(base, ea_); }
                                                    FS(0, F(0) * F(1));
                                                    FU(0) = fctiw_bits(F(0), 1);
                                                    { uint32_t ea_ = sp + 136; st64(base, ea_, FU(0)); }
                                                    R(0) = gm_u32(sp + 140);
                                                    gm_set_u32(R(23) + 2056, R(0));
                                                }
                                                R(0) = gm_u32(R(23) + 2956);
                                                if (CMPS(R(0), 10) != 0) {
                                                    if (CMPS(R(0), 20) != 0) {
                                                        LFS(0, sp + 76);
                                                        R(0) = 20;
                                                        STFS(R(22) + 6300, 0);
                                                        LFS(0, sp + 80);
                                                        STFS(R(22) + 6304, 0);
                                                        LFS(0, sp + 84);
                                                        STFS(R(22) + 6308, 0);
                                                        gm_set_u32(R(23) + 2956, R(0));
                                                    }
                                                }
                                            } else {
                                                R(3) = sp + 76;
                                                R(4) = sp + 88;
                                                BL(0x809E03A8u, fn_801C1650);
                                                BL(0x809E03ACu, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                                cr_fcmp(ctx, 0, F(1), F(14));
                                                if (CR_BIT(ctx, 0)) {
                                                    R(3) = sp + 76;
                                                    R(4) = sp + 88;
                                                    BL(0x809E03C0u, fn_801C1650);
                                                    BL(0x809E03C4u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                                    FS(1, F(1) / F(23));
                                                    R(0) = R(28) ^ 0x80000000u;
                                                    gm_set_u32(sp + 116, R(0));
                                                    { uint32_t ea_ = sp + 112; FU(0) = ld64(base, ea_); }
                                                    FS(1, F(19) - F(1));
                                                    FS(0, F(0) - F(24));
                                                    FS(1, F(19) + F(1));
                                                    FS(0, F(1) * F(0));
                                                    FU(0) = fctiw_bits(F(0), 1);
                                                    { uint32_t ea_ = sp + 136; st64(base, ea_, FU(0)); }
                                                    R(0) = gm_u32(sp + 140);
                                                    R(0) = (int16_t)R(0);
                                                    gm_set_u32(R(23) + 2056, R(0));
                                                    R(0) = gm_u32(R(23) + 2956);
                                                    if (CMPS(R(0), 10) != 0) {
                                                        if (CMPS(R(0), 20) != 0) {
                                                            LFS(0, sp + 76);
                                                            R(0) = 10;
                                                            STFS(R(22) + 6300, 0);
                                                            LFS(0, sp + 80);
                                                            STFS(R(22) + 6304, 0);
                                                            LFS(0, sp + 84);
                                                            STFS(R(22) + 6308, 0);
                                                            gm_set_u32(R(23) + 2956, R(0));
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    NV_R(24, (int16_t)ld16(base, (R(21) + 5656)));
                                    st16(base, sp + 8, R(24));
                                    { uint32_t ea_ = (R(14) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                                    FS(1, F(18) * F(0));
                                    BL(0x809E0440u, hle_SinFIdx__Q24nw4r4mathFf);
                                    { uint32_t ea_ = sp + 192; FU(0) = ld64(base, ea_); }
                                    LFS(3, R(23) + 3556);
                                    FS(2, F(0) * F(1));
                                    { uint32_t ea_ = sp + 184; FU(0) = ld64(base, ea_); }
                                    FS(3, F(0) * F(3));
                                    FU(0) = fctiw_bits(F(2), 1);
                                    FU(2) = fctiw_bits(F(3), 1);
                                    { uint32_t ea_ = sp + 128; st64(base, ea_, FU(0)); }
                                    { uint32_t ea_ = sp + 200; FU(0) = ld64(base, ea_); }
                                    { uint32_t ea_ = sp + 136; st64(base, ea_, FU(2)); }
                                    R(3) = gm_u32(sp + 132);
                                    R(0) = gm_u32(sp + 140);
                                    R(0) = (int16_t)R(0);
                                    R(0) = R(24) + R(0);
                                    st16(base, (R(21) + 5656), R(0));
                                    st16(base, (R(21) + 5806), R(3));
                                    LFS(2, R(20) + 1456);
                                    FS(0, F(0) * F(2));
                                    FS(0, F(0) * F(1));
                                    STFS(R(20) + 1460, 0);
                                    R(0) = gm_u32(R(23) + 2956);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                    int skip_56 = 0;
                                    if (!CR_BIT(ctx, 2)) {
                                        if (CMPS(R(0), 20) != 0) {
                                            skip_56 = 1;
                                        }
                                    }
                                    if (!skip_56) {
                                        LFS(0, sp + 96);
                                        R(4) = R(18);
                                        STFS(R(22) + 6308, 0);
                                        R(3) = sp + 88;
                                        BL(0x809E04B8u, fn_801C1650);
                                        BL(0x809E04BCu, sqrt__Q23EGG7Math_f_Ff_802BE470);
                                        { uint32_t ea_ = sp + 208; FU(0) = ld64(base, ea_); }
                                        FS(0, F(1) / F(0));
                                        cr_fcmp(ctx, 0, F(0), F(19));
                                        if (CR_BIT(ctx, 1)) {
                                            FU(0) = FU(19);
                                        }
                                        FS(1, F(19) - F(0));
                                        { uint32_t ea_ = sp + 216; FU(0) = ld64(base, ea_); }
                                        R(0) = gm_u32(R(23) + 2956);
                                        FS(1, F(0) * F(1));
                                        { uint32_t ea_ = sp + 224; FU(0) = ld64(base, ea_); }
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                        FS(14, F(0) + F(1));
                                        if (CR_BIT(ctx, 2)) {
                                            R(4) = R(18);
                                            R(3) = sp + 88;
                                            R(5) = sp + 52;
                                            BL(0x809E0500u, hle_fn_3_3CD80);
                                            LFS(1, sp + 52);
                                            LFS(0, sp + 56);
                                            FS(1, F(25) * F(1));
                                            LFS(2, R(17) + 8);
                                            FS(0, F(25) * F(0));
                                            LFS(4, R(17) + 0);
                                            LFS(3, R(17) + 4);
                                            FS(1, F(1) * F(14));
                                            FS(0, F(0) * F(14));
                                            STFS(sp + 48, 2);
                                            FS(1, F(4) - F(1));
                                            FS(0, F(3) - F(0));
                                            STFS(R(22) + 4756, 1);
                                            STFS(R(22) + 4760, 0);
                                            STFS(sp + 40, 1);
                                            STFS(sp + 44, 0);
                                            STFS(R(22) + 4764, 2);
                                        }
                                        R(3) = gm_u8(R(16) + 3);
                                        R(5) = gm_u8(R(16) + 0);
                                        R(4) = gm_u8(R(16) + 1);
                                        cr_cmp_u(ctx, 0, R(3), 0x11u);
                                        R(0) = gm_u8(R(16) + 2);
                                        gm_set_u8(sp + 36, (uint8_t)R(5));
                                        gm_set_u8(sp + 37, (uint8_t)R(4));
                                        gm_set_u8(sp + 38, (uint8_t)R(0));
                                        gm_set_u8(sp + 39, (uint8_t)R(3));
                                        if (!CR_BIT(ctx, 1)) {
                                            gm_set_u8(sp + 39, (uint8_t)R(26));
                                        } else {
                                            R(0) = R(3) - 17;
                                            gm_set_u8(sp + 39, (uint8_t)R(0));
                                        }
                                        R(0) = gm_u8(sp + 39);
                                        gm_set_u32(sp + 108, R(0));
                                        R(0) = gm_u32(sp + 36);
                                        { uint32_t ea_ = sp + 104; FU(0) = ld64(base, ea_); }
                                        gm_set_u32(sp + 28, R(0));
                                        FS(0, F(0) - F(26));
                                        R(0) = gm_u8(sp + 28);
                                        gm_set_u8(R(23) + 2656, (uint8_t)R(0));
                                        FS(31, F(0) / F(27));
                                        R(0) = gm_u8(sp + 29);
                                        gm_set_u8(R(23) + 2657, (uint8_t)R(0));
                                        R(0) = gm_u8(sp + 30);
                                        gm_set_u8(R(23) + 2658, (uint8_t)R(0));
                                        R(0) = gm_u8(sp + 31);
                                        gm_set_u8(R(23) + 2659, (uint8_t)R(0));
                                        R(3) = gm_u32(R(23) + 2056);
                                        if (CMPS(R(3), 0) != 0) {
                                            R(0) = R(3) - 1;
                                            gm_set_u32(R(23) + 2056, R(0));
                                            skip_56 = 1;
                                        }
                                        if (!skip_56) {
                                            STFS(R(22) + 4756, 22);
                                            R(0) = 11;
                                            STFS(R(22) + 4760, 22);
                                            STFS(R(22) + 4764, 22);
                                            gm_set_u32(R(23) + 2956, R(0));
                                        }
                                    }
                                    R(0) = gm_u32(R(23) + 2956);
                                    if (CMPS(R(0), 11) == 0) {
                                        R(3) = gm_u8(R(16) + 3);
                                        R(5) = gm_u8(R(16) + 0);
                                        R(4) = gm_u8(R(16) + 1);
                                        cr_cmp_u(ctx, 0, R(3), 0xFDu);
                                        R(0) = gm_u8(R(16) + 2);
                                        gm_set_u8(sp + 36, (uint8_t)R(5));
                                        gm_set_u8(sp + 37, (uint8_t)R(4));
                                        gm_set_u8(sp + 38, (uint8_t)R(0));
                                        gm_set_u8(sp + 39, (uint8_t)R(3));
                                        if (!CR_BIT(ctx, 0)) {
                                            R(0) = 1;
                                            gm_set_u8(sp + 39, (uint8_t)R(27));
                                            gm_set_u32(R(23) + 2956, R(0));
                                        } else {
                                            R(0) = R(3) + 2;
                                            gm_set_u8(sp + 39, (uint8_t)R(0));
                                        }
                                        R(0) = gm_u8(sp + 39);
                                        gm_set_u32(sp + 116, R(0));
                                        R(0) = gm_u32(sp + 36);
                                        { uint32_t ea_ = sp + 112; FU(0) = ld64(base, ea_); }
                                        gm_set_u32(sp + 24, R(0));
                                        FS(0, F(0) - F(26));
                                        R(0) = gm_u8(sp + 24);
                                        gm_set_u8(R(23) + 2656, (uint8_t)R(0));
                                        FS(31, F(0) / F(27));
                                        R(0) = gm_u8(sp + 25);
                                        gm_set_u8(R(23) + 2657, (uint8_t)R(0));
                                        R(0) = gm_u8(sp + 26);
                                        gm_set_u8(R(23) + 2658, (uint8_t)R(0));
                                        R(0) = gm_u8(sp + 27);
                                        gm_set_u8(R(23) + 2659, (uint8_t)R(0));
                                    }
                                    LFS(2, sp + 96);
                                    LFS(1, sp + 92);
                                    LFS(0, sp + 88);
                                    STFS(R(22) + 3856, 0);
                                    STFS(R(22) + 3860, 1);
                                    STFS(R(22) + 3864, 2);
                                }
                            }
                        }
                    }
                }
                FS(0, F(27) * F(31));
                NV_R(31, R(31) + 1);
                gm_set_u8(sp + 36, (uint8_t)R(29));
                cr_cmp_s(ctx, 0, (int32_t)R(31), 75);
                NV_R(22, R(22) + 12);
                NV_R(21, R(21) + 2);
                FU(0) = fctiw_bits(F(0), 1);
                gm_set_u8(sp + 37, (uint8_t)R(29));
                NV_R(20, R(20) + 8);
                NV_R(19, R(19) + 12);
                { uint32_t ea_ = sp + 136; st64(base, ea_, FU(0)); }
                NV_R(18, R(18) + 12);
                R(0) = gm_u32(sp + 140);
                NV_R(17, R(17) + 12);
                gm_set_u8(sp + 38, (uint8_t)R(27));
                gm_set_u8(sp + 39, (uint8_t)R(0));
                R(0) = gm_u32(sp + 36);
                gm_set_u32(sp + 20, R(0));
                R(0) = gm_u8(sp + 20);
                gm_set_u8(R(23) + 2356, (uint8_t)R(0));
                R(0) = gm_u8(sp + 21);
                gm_set_u8(R(23) + 2357, (uint8_t)R(0));
                R(0) = gm_u8(sp + 22);
                gm_set_u8(R(23) + 2358, (uint8_t)R(0));
                R(0) = gm_u8(sp + 23);
                gm_set_u8(R(23) + 2359, (uint8_t)R(0));
                R(0) = gm_u8(R(16) + 3);
                NV_R(16, R(16) + 4);
                gm_set_u8(sp + 39, (uint8_t)R(0));
                R(0) = 100;
                gm_set_u8(sp + 36, (uint8_t)R(26));
                gm_set_u8(sp + 37, (uint8_t)R(0));
                gm_set_u8(sp + 38, (uint8_t)R(27));
                R(0) = gm_u32(sp + 36);
                gm_set_u32(sp + 16, R(0));
                R(0) = gm_u8(sp + 16);
                gm_set_u8(R(23) + 2656, (uint8_t)R(0));
                R(0) = gm_u8(sp + 17);
                gm_set_u8(R(23) + 2657, (uint8_t)R(0));
                R(0) = gm_u8(sp + 18);
                gm_set_u8(R(23) + 2658, (uint8_t)R(0));
                R(0) = gm_u8(sp + 19);
                gm_set_u8(R(23) + 2659, (uint8_t)R(0));
                NV_R(23, R(23) + 4);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            LFS(1, R(25) + 56);
            R(3) = R(30) + 124;
            STFS(R(30) + AC_POS_X, 1);
            LFS(3, R(30) + 7208);
            LFS(2, R(15) + 124);
            STFS(R(30) + AC_POS_Y, 2);
            STFS(R(30) + AC_POS_Z, 3);
            BL(0x809E0758u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1348;
            R(4) = R(30) + 124;
            BL(0x809E0764u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            LFS(1, R(25) + 88);
            R(3) = R(30) + 5988;
            LFS(2, R(25) + 104);
            LFS(3, R(25) + 176);
            LFS(4, R(25) + 180);
            BL(0x809E077Cu, hle_fn_8015F140);
            R(3) = 1;
            R(11) = sp + 304;
            return;
        }
    }
    R(3) = 1;
    R(11) = sp + 304;
}

/* 0x809E0830: daEnCloudlt_c::execute (vtable 0x80AE1888 + 0x20) */
static void ec4_execute(GM_CTX) {
    hle_Cloud_execute(ctx, base); return;
}

/* 0x809E0840: daEnCloudlt_c::draw (vtable 0x80AE1888 + 0x2C) */
static void ec4_draw(GM_CTX) {
    I2_FN(0x809E0840u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E085Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809E0870: daEnCloudlt_c::doDelete (vtable 0x80AE1888 + 0x14) */
static void ec4_doDelete(GM_CTX) {
    I2_FN(0x809E0870u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809E0888u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E08A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E08C0: daEnCloudlt_c::dtor (vtable 0x80AE1888 + 0x48) */
static void ec4_dtor(GM_CTX) {
    I2_FN(0x809E08C0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    NV_R(31, 0x809A0000u);
    R(5) = 12;
    R(4) = R(31) + 12000;
    R(6) = 75;
    R(3) = R(3) + 6300;
    BL(0x809E0904u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(28); R(30) = a_ + 0x544u; ctx->xer_ca = R(30) < a_; }
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 3408;
        R(4) = R(31) + 12000;
        R(5) = 12;
        R(6) = 75;
        BL(0x809E0920u, __destroy_arr_802DCA98);
        R(3) = R(30) + 2508;
        R(4) = R(31) + 12000;
        R(5) = 12;
        R(6) = 75;
        BL(0x809E0934u, __destroy_arr_802DCA98);
        NV_R(31, 0x809C0000u);
        R(3) = R(30) + 1308;
        R(4) = R(31) + 22464;
        R(5) = 4;
        R(6) = 75;
        BL(0x809E094Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1008;
        R(4) = R(31) + 22464;
        R(5) = 4;
        R(6) = 75;
        BL(0x809E0960u, __destroy_arr_802DCA98);
        R(3) = R(30) + 108;
        R(4) = D_809A2F20;
        R(5) = 8;
        R(6) = 75;
        BL(0x809E0978u, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x809E0990u, hle___dt__Q23m3d9scnLeaf_cFv);
            }
        }
    }
    R(3) = R(28) + 1316;
    R(4) = -1;
    BL(0x809E099Cu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x809E09A8u, hle___dt__5dEn_cFv);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x809E09B8u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x809E09E0: a tail call to fn_80009400 (no StateID or vtable here refers to it) (by use) */
static void ec4_thunk_e09e0(GM_CTX) {
    fn_80009400(ctx, base); return;
}

/* 0x809E09F0: a tail call to fn_80009400 (no StateID or vtable here refers to it) (by use) */
static void ec4_thunk_e09f0(GM_CTX) {
    fn_80009400(ctx, base); return;
}

/* 0x809E0A00: the profile's build (EN_COIN): new daEnCoin_c, its constructor inlined (the vtable 0x80AE1BB4) */
static void ec5_build(GM_CTX) {
    I2_FN(0x809E0A00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 2760;
    BL(0x809E0A1Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809E0A2Cu, hle___ct__5dEn_cFv);
        R(3) = R(27) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E0A40u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(27) + 1688;
        R(4) = EC5_DATA_D508;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E0A54u, __ct__12TileRendererFv_800145B0);
        R(3) = R(27) + 1868;
        R(4) = D_80302D78;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E0A68u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, 0);
        gm_set_u32(R(27) + 1896, R(28));
        R(3) = R(27) + 1900;
        BL(0x809E0A78u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 1964;
        BL(0x809E0A80u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2028;
        BL(0x809E0A88u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(25, R(27) + 2092);
        R(3) = R(25);
        BL(0x809E0A94u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(26, R(27) + 2148);
        NV_R(29, EC5_DATA_5DC0);
        gm_set_u32(R(25) + 0, R(29));
        R(3) = R(26);
        BL(0x809E0AACu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(26) + 0, R(29));
        NV_R(30, D_803295D8);
        R(3) = R(27) + 2216;
        gm_set_u32(R(27) + 2204, R(30));
        gm_set_u32(R(27) + 2208, R(28));
        gm_set_u32(R(27) + 2212, R(28));
        BL(0x809E0ACCu, hle___ct__12mAllocator_cFv);
        NV_R(31, D_80329578);
        gm_set_u32(R(27) + 2204, R(31));
        R(4) = EC5_VTABLE;
        R(3) = R(27) + 2256;
        gm_set_u32(R(27) + 2244, R(28));
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E0AF0u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(27) + 2284, R(28));
        R(3) = R(27) + 2288;
        BL(0x809E0AFCu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2352;
        BL(0x809E0B04u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2416;
        BL(0x809E0B0Cu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(25, R(27) + 2480);
        R(3) = R(25);
        BL(0x809E0B18u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(26, R(27) + 2536);
        gm_set_u32(R(25) + 0, R(29));
        R(3) = R(26);
        BL(0x809E0B28u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(26) + 0, R(29));
        R(3) = R(27) + 2604;
        gm_set_u32(R(27) + 2592, R(30));
        gm_set_u32(R(27) + 2596, R(28));
        gm_set_u32(R(27) + 2600, R(28));
        BL(0x809E0B40u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 2592, R(31));
        gm_set_u32(R(27) + 2632, R(28));
        gm_set_u32(R(27) + 2636, R(28));
        gm_set_u32(R(27) + 2640, R(28));
    }
    R(11) = sp + 48;
    R(3) = R(27);
}

/* 0x809E0B70: not read further (by use): no calls */
static void ec5_e0b70(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 2704, R(0));
    gm_set_u8(R(3) + 2711, (uint8_t)R(0));
}

/* 0x809E0B80: daEnCoin_c::create (vtable 0x80AE1BB4 + 0x8) */
static void ec5_create(GM_CTX) {
    I2_FN(0x809E0B80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(29, gm_u32(R(3) + FB_PARAM));
    NV_R(31, EC5_RO_F1C8);
    LFS(3, R(3) + AC_POS_X);
    R(6) = rotl32(R(29), 12) & 0xFu;
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_Z);
    cr_cmp_u(ctx, 0, R(6), 0x2u);
    LFS(0, R(31) + 84);
    R(0) = R(29) & 0xFu;
    gm_set_u32(R(3) + 2684, R(0));
    NV_R(28, R(3));
    gm_set_u32(R(3) + 1816, R(6));
    NV_R(30, EC5_BSS_3638);
    STFS(R(3) + 1768, 3);
    STFS(R(3) + 1772, 2);
    STFS(R(3) + 1776, 1);
    STFS(R(3) + 2676, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 1;
        R(0) = 0;
        gm_set_u32(R(3) + 2724, R(4));
        gm_set_u32(R(3) + 1816, R(0));
    }
    cr_cmp_u(ctx, 0, R(6), 0x4u);
    int skip_59 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(6), 0x7u) != 0) skip_59 = 1;
    }
    if (!skip_59) {
        R(0) = 1;
        gm_set_u32(R(3) + 2740, R(0));
    }
    R(0) = gm_u32(R(3) + 2740);
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(6), 0x4u) == 0) {
            R(5) = 0;
        } else {
            if (CMPU(R(6), 0x7u) == 0) {
                R(5) = 1;
            }
        }
        R(4) = R(28);
        R(6) = R(28) + AC_POS_X;
        R(3) = 376;
        R(7) = 0;
        R(8) = 0;
        BL(0x809E0C54u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        R(3) = R(28);
        BL(0x809E0C5Cu, hle_fn_801625B0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(27, R(3));
        if (!CR_BIT(ctx, 2)) {
            LFS(31, R(31) + 88);
            for (;;) {
                if (CMPS(R(27), 0) == 0) break;
                GM_LOOP();
                R(4) = R(27);
                R(3) = sp + 28;
                BL(0x809E0C7Cu, hle_fn_2_4F870);
                LFS(0, sp + 28);
                R(4) = R(27);
                R(3) = sp + 16;
                FS(0, F(0) - F(31));
                STFS(R(28) + AC_POS_X, 0);
                BL(0x809E0C94u, hle_fn_2_4F870);
                LFS(0, sp + 20);
                R(3) = R(27);
                FS(0, F(31) + F(0));
                STFS(R(28) + AC_POS_Y, 0);
                BL(0x809E0CA8u, hle_fn_801625D0);
                NV_R(27, R(3));
            }
        }
    }
    LFS(2, R(31) + 88);
    R(0) = 0;
    LFS(0, R(28) + AC_POS_Y);
    R(3) = R(28);
    LFS(3, R(28) + AC_POS_X);
    FS(1, F(0) - F(2));
    gm_set_u32(R(28) + 1808, R(0));
    FS(0, F(3) + F(2));
    STFS(R(28) + AC_POS_Y, 1);
    STFS(R(28) + AC_POS_X, 0);
    BL(0x809E0CE0u, hle_blockInit__15daEnBlockMain_cFf);
    R(0) = gm_u8(R(28) + 911);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(31) + 92);
        STFS(R(28) + AC_POS_Z, 0);
    } else {
        LFS(0, R(31) + 96);
        STFS(R(28) + AC_POS_Z, 0);
    }
    R(0) = gm_u32(R(28) + 2684);
    R(5) = rotl32(R(29), 8) & 0xFFu;
    R(4) = rotl32(R(29), 16) & 0xFu;
    R(3) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(28) + 1820, R(5));
    gm_set_u8(R(28) + 840, (uint8_t)R(4));
    gm_set_u32(R(28) + 2688, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(29), 24) & 0xFu;
        CR0(ctx, R(0));
        gm_set_u32(R(28) + 2688, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 92);
            STFS(R(28) + AC_POS_Z, 0);
            STFS(R(28) + 1776, 0);
        }
    }
    R(3) = gm_u32(R(28) + 2684);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_60 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(3), 0xDu) != 0) skip_60 = 1;
    }
    if (!skip_60) {
        LFS(1, R(31) + 92);
        LFS(0, R(28) + AC_POS_Z);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(3), 0xDu) != 0) {
                LFS(0, R(31) + 96);
                STFS(R(28) + AC_POS_Z, 0);
            }
        }
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(28) + 2636);
        NV_R(27, gm_u32(DBG_C_M_BG_P));
        if (CMPU(R(27), R(4)) != 0) {
            if (CMPS(R(4), 0) != 0) {
                { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(4) + 100;
                R(4) = R(28) + 2636;
                BL(0x809E0DA4u, hle_fn_80161800);
            }
            if (CMPS(R(27), 0) != 0) {
                { uint32_t a_ = R(27); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(27) + 100;
                R(4) = R(28) + 2636;
                BL(0x809E0DC4u, hle_fn_80161750);
            }
        }
        R(3) = gm_u32(R(28) + 2636);
        R(4) = 0;
        BL(0x809E0DD0u, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(28) + 1688;
        BL(0x809E0DD8u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
        LFS(0, R(28) + 1772);
        R(0) = 30;
        st16(base, (R(28) + 1696), R(0));
        R(3) = R(28) + 1688;
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        LFS(1, R(28) + 1768);
        LFS(3, R(28) + AC_POS_Z);
        BL(0x809E0DF8u, setPosition__12TileRendererFfff_800146B0);
    } else {
        R(0) = R(3) - 1;
        R(4) = 0;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(4) = 1;
        }
        R(3) = R(28);
        BL(0x809E0E18u, hle_fn_800277A0);
    }
    R(0) = rotl32(R(29), 24) & 0xFu;
    gm_set_u8(R(28) + 2709, (uint8_t)R(0));
    R(3) = R(28);
    BL(0x809E0E28u, hle_fn_800272F0);
    R(4) = gm_u32(R(28) + 2688);
    R(0) = 0;
    LFS(0, R(31) + 100);
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    gm_set_u8(R(28) + 877, (uint8_t)R(0));
    STFS(R(28) + AC_SCALE_X, 0);
    STFS(R(28) + AC_SCALE_Y, 0);
    STFS(R(28) + AC_SCALE_Z, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = D_8042BB18;
        R(0) = gm_u8(R(3) + R(4));
        gm_set_u32(R(28) + 1680, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(28) + 1680, R(0));
    }
    R(4) = gm_u32(R(28) + 1680);
    R(3) = R(28);
    BL(0x809E0E74u, hle_fn_80027310);
    R(4) = gm_u32(R(28) + 2684);
    R(0) = 0;
    gm_set_u32(R(28) + 1744, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(3) = FN_EC5_E2040;
    gm_set_u32(R(28) + 1748, R(3));
    gm_set_u32(R(28) + 1752, R(0));
    gm_set_u32(R(28) + 1396, R(0));
    gm_set_u32(R(28) + 1400, R(3));
    gm_set_u32(R(28) + 1404, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(4), 0xDu) != 0) {
            R(3) = R(28);
            R(4) = R(28) + AC_POS_X;
            BL(0x809E0EB8u, hle_fn_80097700);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u8(R(28) + 1117, (uint8_t)R(0));
            }
        }
    }
    R(0) = gm_u32(R(28) + 2684);
    cr_cmp_u(ctx, 0, R(0), 0xFu);
    uint32_t sw_58;
    if (CR_BIT(ctx, 1)) {
        sw_58 = 0x809E1668u;   /* (out of the table: as its case)*/
    } else {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = EC5_DATA_1B74;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        sw_58 = ctx->ctr;
    }
    switch (sw_58) {                    /* (the jump table: CTR = the case's address) */
    case 0x809E0EECu: {
        R(0) = gm_u32(R(28) + 2724);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(28) + 1772);
            R(3) = 0x80430000u;
            LFS(1, R(28) + 1768);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(3) = gm_u32(R(3) - 25136);
            FU(1) = fctiw_bits(F(1), 1);
            R(6) = gm_u8(R(28) + 911);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 56; st64(base, ea_, FU(1)); }
            { uint32_t ea_ = sp + 64; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 60);
            R(5) = gm_u32(sp + 68);
            R(4) = R(4) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x809E0F34u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0x80430000u;
                R(3) = 2;
                R(4) = gm_u32(R(4) - 25324);
                R(0) = gm_u8(R(4) + 0);
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(4) + 0, (uint8_t)R(0));
                R(11) = sp + 96;
                return;
            }
        }
        R(0) = gm_u32(R(28) + 1816);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_63 = 0;
        if (!CR_BIT(ctx, 2)) {
            skip_63 = 1;
        }
        int skip_65 = 0;
        if (!skip_63) {
            R(0) = gm_u32(R(28) + 1820);
            if (CMPS(R(0), 0) != 0) {
                LFS(2, R(28) + AC_POS_X);
                LFS(1, R(28) + AC_POS_Y);
                R(3) = R(28);
                LFS(0, R(28) + AC_POS_Z);
                R(4) = D_803537F0;
                STFS(R(28) + 1780, 2);
                STFS(R(28) + 1784, 1);
                STFS(R(28) + 1788, 0);
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809E0FA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_65 = 1;
            }
            if (!skip_65) {
                LFS(1, R(28) + AC_POS_Y);
                R(3) = R(28);
                BL(0x809E0FB4u, hle_blockInit__15daEnBlockMain_cFf);
                R(0) = gm_u32(R(28) + 2684);
                if (CMPU(R(0), 0xDu) == 0) {
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(3) = R(28);
                    R(4) = R(30) + 16;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809E0FD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    skip_65 = 1;
                }
                if (!skip_65) {
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80353930;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809E0FF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    skip_65 = 1;
                }
            }
        }
        if (!skip_65) {
            if (CMPU(R(0), 0x8u) == 0) {
                R(3) = gm_u32(R(28) + 1820);
                R(0) = 0;
                gm_set_u32(R(28) + 1828, R(3));
                R(3) = R(28);
                LFS(1, R(28) + AC_POS_Y);
                gm_set_u32(R(28) + 1820, R(0));
                BL(0x809E1020u, hle_blockInit__15daEnBlockMain_cFf);
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_80353930;
                ctx->ctr = R(12);
                { ctx->lr = 0x809E103Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_65 = 1;
            }
            if (!skip_65) {
                if (CMPU(R(0), 0x3u) == 0) {
                    LFS(2, R(28) + AC_POS_X);
                    LFS(1, R(28) + AC_POS_Y);
                    R(3) = R(28);
                    LFS(0, R(28) + AC_POS_Z);
                    R(4) = D_80353870;
                    STFS(R(28) + 1780, 2);
                    STFS(R(28) + 1784, 1);
                    STFS(R(28) + 1788, 0);
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809E107Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    skip_65 = 1;
                }
                if (!skip_65) {
                    if (CMPU(R(0), 0x5u) == 0) {
                        LFS(2, R(28) + AC_POS_X);
                        LFS(1, R(28) + AC_POS_Y);
                        R(3) = R(28);
                        LFS(0, R(28) + AC_POS_Z);
                        R(4) = D_803538B0;
                        STFS(R(28) + 1780, 2);
                        STFS(R(28) + 1784, 1);
                        STFS(R(28) + 1788, 0);
                        R(12) = gm_u32(R(28) + FB_VTABLE);
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x809E10BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_65 = 1;
                    }
                    if (!skip_65) {
                        if (CMPU(R(0), 0x6u) == 0) {
                            LFS(2, R(28) + AC_POS_X);
                            LFS(1, R(28) + AC_POS_Y);
                            R(3) = R(28);
                            LFS(0, R(28) + AC_POS_Z);
                            R(4) = D_803538F0;
                            STFS(R(28) + 1780, 2);
                            STFS(R(28) + 1784, 1);
                            STFS(R(28) + 1788, 0);
                            R(12) = gm_u32(R(28) + FB_VTABLE);
                            R(12) = gm_u32(R(12) + 212);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x809E10FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            skip_65 = 1;
                        }
                        if (!skip_65) {
                            cr_cmp_u(ctx, 0, R(0), 0x4u);
                            int skip_61 = 0;
                            if (!CR_BIT(ctx, 2)) {
                                if (CMPU(R(0), 0x7u) != 0) skip_61 = 1;
                            }
                            if (!skip_61) {
                                LFS(2, R(28) + AC_POS_X);
                                LFS(1, R(28) + AC_POS_Y);
                                R(3) = R(28);
                                LFS(0, R(28) + AC_POS_Z);
                                R(4) = D_80353930;
                                STFS(R(28) + 1780, 2);
                                STFS(R(28) + 1784, 1);
                                STFS(R(28) + 1788, 0);
                                R(12) = gm_u32(R(28) + FB_VTABLE);
                                R(12) = gm_u32(R(12) + 212);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x809E1144u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                skip_65 = 1;
                            }
                            if (!skip_65) {
                                LFS(2, R(28) + AC_POS_X);
                                LFS(1, R(28) + AC_POS_Y);
                                R(3) = R(28);
                                LFS(0, R(28) + AC_POS_Z);
                                R(4) = D_80353830;
                                STFS(R(28) + 1780, 2);
                                STFS(R(28) + 1784, 1);
                                STFS(R(28) + 1788, 0);
                                R(12) = gm_u32(R(28) + FB_VTABLE);
                                R(12) = gm_u32(R(12) + 212);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x809E117Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        }
                    }
                }
            }
        }
        R(3) = 1;
        R(11) = sp + 96;
        return;
    }
    case 0x809E1184u: {
        LFS(0, R(28) + 1772);
        NV_R(29, 0x80430000u);
        LFS(1, R(28) + 1768);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(3) = gm_u32(DBG_C_M_BG_P);
        FU(1) = fctiw_bits(F(1), 1);
        R(6) = gm_u8(R(28) + 911);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 64; st64(base, ea_, FU(1)); }
        { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 68);
        R(5) = gm_u32(sp + 60);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x809E11C0u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80430000u;
            R(3) = 2;
            R(4) = gm_u32(R(4) - 25324);
            R(0) = gm_u8(R(4) + 0);
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(4) + 0, (uint8_t)R(0));
            R(11) = sp + 96;
            return;
        }
        LFS(0, R(28) + 1772);
        R(6) = 2;
        LFS(1, R(28) + 1768);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(3) = gm_u32(R(29) - 25136);
        FU(1) = fctiw_bits(F(1), 1);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 64; st64(base, ea_, FU(1)); }
        { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 68);
        R(5) = gm_u32(sp + 60);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x809E121Cu, hle_CoinGetBitCheck__5dBg_cFUsUsi);
        if (CMPS(R(3), 0) != 0) {
            NV_R(27, gm_u32(R(29) - 25136));
            R(3) = gm_u32(R(28) + 2636);
            if (CMPU(R(27), R(3)) != 0) {
                if (CMPS(R(3), 0) != 0) {
                    { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                    CR0(ctx, R(5));
                    if (!CR_BIT(ctx, 2)) {
                        R(5) = R(5) - 100;
                    }
                    R(3) = R(3) + 100;
                    R(4) = R(28) + 2636;
                    BL(0x809E1254u, hle_fn_80161800);
                }
                if (CMPS(R(27), 0) != 0) {
                    { uint32_t a_ = R(27); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                    CR0(ctx, R(5));
                    if (!CR_BIT(ctx, 2)) {
                        R(5) = R(5) - 100;
                    }
                    R(3) = R(27) + 100;
                    R(4) = R(28) + 2636;
                    BL(0x809E1274u, hle_fn_80161750);
                }
            }
            R(3) = gm_u32(R(28) + 2636);
            R(4) = 0;
            BL(0x809E1280u, hle_getTileRendererList__7dBgGm_cFi);
            R(4) = R(28) + 1688;
            BL(0x809E1288u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
            LFS(0, R(28) + 1772);
            R(0) = 30;
            st16(base, (R(28) + 1696), R(0));
            R(3) = R(28) + 1688;
            FU(2) = FU(0) ^ 0x8000000000000000ull;
            LFS(1, R(28) + 1768);
            LFS(3, R(28) + AC_POS_Z);
            BL(0x809E12A8u, setPosition__12TileRendererFfff_800146B0);
            R(0) = 0;
            gm_set_u32(R(28) + 2684, R(0));
            R(3) = R(28);
            R(4) = R(30) + 16;
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E12C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 96;
            return;
        }
        LFS(2, R(28) + AC_POS_Y);
        R(4) = R(28);
        LFS(0, R(31) + 88);
        R(6) = sp + 40;
        LFS(1, R(28) + AC_POS_Z);
        R(3) = 565;
        LFS(3, R(28) + AC_POS_X);
        FS(0, F(2) - F(0));
        STFS(sp + 40, 3);
        R(5) = 1;
        R(7) = 0;
        STFS(sp + 48, 1);
        STFS(sp + 44, 0);
        R(8) = gm_u8(R(28) + 911);
        BL(0x809E130Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        LFS(0, R(31) + 104);
        R(3) = R(28);
        STFS(R(28) + AC_SCALE_X, 0);
        R(4) = R(30) + 848;
        STFS(R(28) + AC_SCALE_Y, 0);
        STFS(R(28) + AC_SCALE_Z, 0);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1334u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        R(11) = sp + 96;
        return;
    }
    case 0x809E133Cu: {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(4) = R(30) + 784;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1354u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        R(11) = sp + 96;
        return;
    }
    case 0x809E135Cu: {
        R(0) = gm_u32(R(28) + 1816);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_67 = 0;
        if (!CR_BIT(ctx, 2)) {
            skip_67 = 1;
        }
        int skip_69 = 0;
        if (!skip_67) {
            R(0) = gm_u32(R(28) + 1820);
            if (CMPS(R(0), 0) != 0) {
                LFS(2, R(28) + AC_POS_X);
                LFS(1, R(28) + AC_POS_Y);
                R(3) = R(28);
                LFS(0, R(28) + AC_POS_Z);
                R(4) = D_803537F0;
                STFS(R(28) + 1780, 2);
                STFS(R(28) + 1784, 1);
                STFS(R(28) + 1788, 0);
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809E13A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_69 = 1;
            }
            if (!skip_69) {
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_80353930;
                ctx->ctr = R(12);
                { ctx->lr = 0x809E13C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_69 = 1;
            }
        }
        if (!skip_69) {
            LFS(2, R(28) + AC_POS_X);
            LFS(1, R(28) + AC_POS_Y);
            R(3) = R(28);
            LFS(0, R(28) + AC_POS_Z);
            R(4) = D_80353830;
            STFS(R(28) + 1780, 2);
            STFS(R(28) + 1784, 1);
            STFS(R(28) + 1788, 0);
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E1400u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(28);
        BL(0x809E1408u, hle_fn_3_3DDA0);
        R(0) = 0;
        gm_set_u32(R(28) + 2704, R(0));
        break;
    }
    case 0x809E1414u: {
        R(3) = R(28);
        BL(0x809E141Cu, hle_fn_3_3DDA0);
        R(3) = R(28);
        R(4) = R(28) + AC_POS_X;
        BL(0x809E1428u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(28) + 840, (uint8_t)R(3));
        R(3) = R(28);
        R(4) = R(30) + 336;
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1444u; ppc_call_indirect(ctx, base, ctx->ctr); }
        break;
    }
    case 0x809E1448u: {
        R(3) = R(28);
        BL(0x809E1450u, hle_fn_3_3DDA0);
        R(3) = R(28);
        R(4) = R(28) + AC_POS_X;
        BL(0x809E145Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        R(0) = 2;
        gm_set_u8(R(28) + 840, (uint8_t)R(3));
        R(3) = R(28);
        R(4) = R(30) + 336;
        gm_set_u8(R(28) + 2709, (uint8_t)R(0));
        gm_set_u8(R(28) + 2708, (uint8_t)R(0));
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1484u; ppc_call_indirect(ctx, base, ctx->ctr); }
        break;
    }
    case 0x809E1488u: {
        R(6) = rotl32(R(29), 30) & 0x3Cu;
        R(3) = R(31) + 8;
        R(0) = gm_u32(R(3) + R(6));
        R(4) = R(31) + 20;
        LFS(1, R(4) + R(6));
        R(5) = R(31) + 32;
        LFS(0, R(5) + R(6));
        R(3) = R(28);
        gm_set_u32(R(28) + 2680, R(0));
        R(4) = R(30) + 208;
        STFS(R(28) + 2664, 1);
        STFS(R(28) + 2660, 0);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E14C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        break;
    }
    case 0x809E14CCu: {
        R(3) = R(28);
        BL(0x809E14D4u, hle_fn_3_3DDA0);
        R(0) = rotl32(R(29), 30) & 0x3Cu;
        R(4) = R(31) + 48;
        LFS(1, R(4) + R(0));
        R(3) = R(31) + 64;
        LFS(0, R(3) + R(0));
        R(5) = 0;
        R(0) = 1;
        gm_set_u32(R(28) + 2704, R(5));
        R(3) = R(28);
        R(4) = R(30) + 400;
        STFS(R(28) + AC_SPEED_X, 1);
        STFS(R(28) + AC_SPEED_Y, 0);
        gm_set_u8(R(28) + AC_VISIBLE, (uint8_t)R(5));
        gm_set_u8(R(28) + 1117, (uint8_t)R(5));
        gm_set_u8(R(28) + 1116, (uint8_t)R(0));
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1520u; ppc_call_indirect(ctx, base, ctx->ctr); }
        break;
    }
    case 0x809E1524u: {
        R(0) = rotl32(R(29), 20) & 0xFu;
        gm_set_u8(R(28) + 2713, (uint8_t)R(0));
        R(3) = R(28);
        R(4) = R(30) + 528;
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1544u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u8(R(28) + 2713);
        R(3) = (int8_t)R(3);
        BL(0x809E1550u, getRemotePlayer__6dAudioFi_80069530);
        R(4) = 0x80430000u;
        NV_R(29, R(3));
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = R(28) + AC_POS_X;
        BL(0x809E1568u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(6) = R(29);
        R(5) = sp + 8;
        R(4) = 567;
        BL(0x809E157Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = R(28);
        BL(0x809E1584u, hle_fn_3_3F190);
        break;
    }
    case 0x809E1588u: {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(4) = R(30) + 592;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E15A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(28);
        BL(0x809E15A8u, hle_fn_3_3F190);
        break;
    }
    case 0x809E15ACu: {
        LFS(2, R(28) + AC_POS_Y);
        R(0) = 4095;
        LFS(0, R(31) + 108);
        R(3) = R(28);
        LFS(1, R(31) + 100);
        R(4) = R(30) + 144;
        FS(2, F(2) + F(0));
        LFS(0, R(31) + 84);
        gm_set_u32(R(28) + 2680, R(0));
        STFS(R(28) + AC_POS_Y, 2);
        STFS(R(28) + 2664, 1);
        STFS(R(28) + 2660, 0);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E15ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        break;
    }
    case 0x809E15F0u: {
        LFS(2, R(28) + 1768);
        R(3) = R(28);
        LFS(1, R(28) + 1772);
        R(4) = R(30) + 656;
        LFS(0, R(28) + 1776);
        STFS(R(28) + AC_POS_X, 2);
        STFS(R(28) + AC_POS_Y, 1);
        STFS(R(28) + AC_POS_Z, 0);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1620u; ppc_call_indirect(ctx, base, ctx->ctr); }
        break;
    }
    case 0x809E1624u: {
        LFS(2, R(28) + 1768);
        R(3) = R(28);
        LFS(1, R(28) + 1772);
        R(4) = R(30) + 720;
        LFS(0, R(28) + 1776);
        STFS(R(28) + AC_POS_X, 2);
        STFS(R(28) + AC_POS_Y, 1);
        STFS(R(28) + AC_POS_Z, 0);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1654u; ppc_call_indirect(ctx, base, ctx->ctr); }
        break;
    }
    case 0x809E1658u: {
        LFS(1, R(28) + AC_POS_Y);
        LFS(0, R(31) + 108);
        FS(0, F(1) + F(0));
        STFS(R(28) + AC_POS_Y, 0);
    }
    case 0x809E1668u: {
        LFS(1, R(31) + 100);
        R(0) = 4095;
        LFS(0, R(31) + 84);
        R(3) = R(28);
        gm_set_u32(R(28) + 2680, R(0));
        R(4) = R(30) + 144;
        STFS(R(28) + 2664, 1);
        STFS(R(28) + 2660, 0);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1698u; ppc_call_indirect(ctx, base, ctx->ctr); }
        break;                                  /* (the original runs on into the code after the table) */
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
    R(0) = gm_u32(R(28) + 2684);
    if (CMPU(R(0), 0x8u) == 0) {
        LFS(1, R(31) + 112);
        LFS(0, R(31) + 116);
        STFS(R(28) + 792, 1);
        STFS(R(28) + 796, 0);
    } else {
        LFS(1, R(31) + 120);
        LFS(0, R(31) + 124);
        STFS(R(28) + 792, 1);
        STFS(R(28) + 796, 0);
    }
    LFS(1, R(31) + 84);
    R(3) = 1;
    LFS(0, R(31) + 88);
    STFS(R(28) + 800, 1);
    STFS(R(28) + 804, 0);
    R(11) = sp + 96;
}

/* 0x809E1700: daEnCoin_c::execute (vtable 0x80AE1BB4 + 0x20) */
static void ec5_execute(GM_CTX) {
    I2_FN(0x809E1700u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u32(R(3) + 2720);
    NV_R(30, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, EC5_RO_F1C8);
    if (!CR_BIT(ctx, 2)) {
        BL(0x809E1738u, hle_Delete__7fBase_cFv);
        R(3) = 1;
        R(11) = sp + 64;
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E1750u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353970;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E1768u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E178Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE_D;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E17A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E17C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = DAENBLOCKMAIN_C_STATEID_DOWNMOVE;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E17E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30) + 1332;
                BL(0x809E17F8u, hle_release__9dBg_ctr_cFv);
            }
        }
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E180Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1816);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_74 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_74 = 1;
    }
    int skip_76 = 0;
    if (!skip_74) {
        R(0) = gm_u32(R(30) + 1820);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30);
            BL(0x809E182Cu, hle_fn_3_3F600);
            skip_76 = 1;
        }
        if (!skip_76) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E1844u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80353970;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E185Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            int skip_70 = 0;
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x809E1880u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE_D;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x809E1898u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + 916);
                    R(3) = R(30) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809E18BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = DAENBLOCKMAIN_C_STATEID_DOWNMOVE;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809E18D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) skip_70 = 1;
                }
            }
            if (!skip_70) {
                LFS(2, R(30) + 1772);
                LFS(1, R(31) + 88);
                LFS(0, R(30) + 1564);
                FS(1, F(2) - F(1));
                FS(0, F(1) + F(0));
                STFS(R(30) + AC_POS_Y, 0);
            }
            R(0) = gm_u32(R(30) + 2724);
            if (CMPS(R(0), 0) == 0) {
                skip_76 = 1;
            }
            if (!skip_76) {
                R(3) = R(30);
                BL(0x809E1910u, hle_fn_3_3F800);
                skip_76 = 1;
            }
        }
    }
    if (!skip_76) {
        if (CMPU(R(0), 0x8u) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E1930u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80353970;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E1948u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x809E196Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE_D;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x809E1984u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + 916);
                    R(3) = R(30) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809E19A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = DAENBLOCKMAIN_C_STATEID_DOWNMOVE;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809E19C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        skip_76 = 1;
                    }
                }
            }
            if (!skip_76) {
                LFS(2, R(30) + 1772);
                LFS(1, R(31) + 88);
                LFS(0, R(30) + 1564);
                FS(1, F(2) - F(1));
                FS(0, F(1) + F(0));
                STFS(R(30) + AC_POS_Y, 0);
                skip_76 = 1;
            }
        }
        if (!skip_76) {
            if (CMPU(R(0), 0x3u) == 0) {
                R(3) = R(30);
                BL(0x809E19FCu, hle_fn_3_3F750);
                skip_76 = 1;
            }
            if (!skip_76) {
                if (CMPU(R(0), 0x5u) == 0) {
                    R(3) = R(30);
                    BL(0x809E1A10u, hle_fn_3_3F8B0);
                    skip_76 = 1;
                }
                if (!skip_76) {
                    if (CMPU(R(0), 0x6u) == 0) {
                        R(3) = R(30);
                        BL(0x809E1A24u, hle_fn_3_3F940);
                        skip_76 = 1;
                    }
                    if (!skip_76) {
                        cr_cmp_u(ctx, 0, R(0), 0x4u);
                        int skip_71 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            if (CMPU(R(0), 0x7u) != 0) skip_71 = 1;
                        }
                        if (!skip_71) {
                            R(3) = R(30);
                            BL(0x809E1A40u, hle_fn_801625B0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            NV_R(27, R(3));
                            if (CR_BIT(ctx, 2)) {
                                skip_76 = 1;
                            }
                            if (!skip_76) {
                                LFS(31, R(31) + 88);
                                NV_R(29, 0x80350000u);
                                NV_R(28, 0x80350000u);
                                for (;;) {
                                    if (CMPS(R(27), 0) == 0) break;
                                    GM_LOOP();
                                    R(4) = R(27);
                                    R(3) = sp + 20;
                                    BL(0x809E1A68u, hle_fn_2_4F870);
                                    LFS(0, sp + 20);
                                    R(4) = R(27);
                                    R(3) = sp + 8;
                                    FS(0, F(31) + F(0));
                                    STFS(R(30) + AC_POS_X, 0);
                                    BL(0x809E1A80u, hle_fn_2_4F870);
                                    LFS(0, sp + 12);
                                    R(3) = R(30) + 916;
                                    FS(0, F(0) - F(31));
                                    STFS(R(30) + AC_POS_Y, 0);
                                    R(12) = gm_u32(R(30) + 916);
                                    R(12) = gm_u32(R(12) + 40);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x809E1AA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(12) = gm_u32(R(3) + 0);
                                    R(4) = R(28) + 10996;
                                    R(12) = gm_u32(R(12) + 20);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x809E1AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(0) = (uint32_t)-(int32_t)R(3);
                                    R(0) = R(0) | R(3);
                                    R(0) = rotl32(R(0), 1) & 0x1u;
                                    CR0(ctx, R(0));
                                    int skip_73 = 0;
                                    if (CR_BIT(ctx, 2)) {
                                        R(12) = gm_u32(R(30) + 916);
                                        R(3) = R(30) + 916;
                                        R(12) = gm_u32(R(12) + 40);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x809E1AD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(12) = gm_u32(R(3) + 0);
                                        R(4) = R(29) + 11060;
                                        R(12) = gm_u32(R(12) + 20);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x809E1AECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(0) = (uint32_t)-(int32_t)R(3);
                                        R(0) = R(0) | R(3);
                                        R(0) = rotl32(R(0), 1) & 0x1u;
                                        CR0(ctx, R(0));
                                        if (CR_BIT(ctx, 2)) skip_73 = 1;
                                    }
                                    if (!skip_73) {
                                        LFS(1, R(30) + AC_POS_Y);
                                        LFS(0, R(30) + 1564);
                                        FS(0, F(1) + F(0));
                                        STFS(R(30) + AC_POS_Y, 0);
                                    }
                                    LFS(0, R(30) + AC_POS_Y);
                                    R(3) = R(30) + 1688;
                                    LFS(1, R(30) + AC_POS_X);
                                    FS(0, F(31) + F(0));
                                    FS(1, F(1) - F(31));
                                    FU(2) = FU(0) ^ 0x8000000000000000ull;
                                    BL(0x809E1B28u, fn_800146A0);
                                    R(3) = R(27);
                                    BL(0x809E1B30u, hle_fn_801625D0);
                                    NV_R(27, R(3));
                                }
                                skip_76 = 1;
                            }
                        }
                        if (!skip_76) {
                            R(3) = R(30);
                            BL(0x809E1B48u, hle_fn_3_3F6B0);
                        }
                    }
                }
            }
        }
    }
    R(3) = R(30);
    BL(0x809E1B50u, hle_blockUpdate__15daEnBlockMain_cFv);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E1B64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353970;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E1B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    int skip_72 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1BA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE_D;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1BB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E1BDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = DAENBLOCKMAIN_C_STATEID_DOWNMOVE;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E1BF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) skip_72 = 1;
        }
    }
    int skip_77 = 0;
    if (!skip_72) {
        LFS(1, R(31) + 88);
        R(3) = R(30) + 1688;
        LFS(0, R(30) + AC_POS_Y);
        LFS(2, R(30) + AC_POS_X);
        FS(0, F(1) + F(0));
        LFS(3, R(30) + AC_POS_Z);
        FS(1, F(2) - F(1));
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        BL(0x809E1C28u, setPosition__12TileRendererFfff_800146B0);
        LFS(1, R(30) + AC_SCALE_X);
        R(3) = R(30) + 1688;
        BL(0x809E1C34u, setVars__12TileRendererFf_800146D0);
        skip_77 = 1;
    }
    if (!skip_77) {
        R(0) = gm_u32(R(30) + 2684);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E1C58u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80353930;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809E1C70u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                skip_77 = 1;
            }
            if (!skip_77) {
                R(0) = gm_u32(R(30) + 1820);
                if (CMPS(R(0), 0) == 0) {
                    skip_77 = 1;
                }
                if (!skip_77) {
                    LFS(1, R(31) + 88);
                    R(3) = R(30) + 1688;
                    LFS(0, R(30) + AC_POS_Y);
                    LFS(2, R(30) + AC_POS_X);
                    FS(0, F(1) + F(0));
                    FS(1, F(2) - F(1));
                    FU(2) = FU(0) ^ 0x8000000000000000ull;
                    BL(0x809E1CACu, fn_800146A0);
                    skip_77 = 1;
                }
            }
        }
        if (!skip_77) {
            if (CMPU(R(0), 0x10u) == 0) {
                LFS(1, R(31) + 128);
                R(3) = R(30) + 1688;
                LFS(0, R(30) + AC_POS_Y);
                LFS(2, R(30) + AC_POS_X);
                FS(0, F(1) + F(0));
                LFS(1, R(31) + 88);
                FS(1, F(2) - F(1));
                FU(2) = FU(0) ^ 0x8000000000000000ull;
                BL(0x809E1CDCu, fn_800146A0);
                R(0) = ld16(base, (R(30) + 1864));
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, R(31) + 84);
                    R(3) = R(30) + 1688;
                    BL(0x809E1CF4u, setVars__12TileRendererFf_800146D0);
                } else {
                    LFS(1, R(31) + 100);
                    R(3) = R(30) + 1688;
                    BL(0x809E1D04u, setVars__12TileRendererFf_800146D0);
                }
            }
        }
    }
    R(0) = gm_u32(R(30) + 2684);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_79 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0xDu) != 0) skip_79 = 1;
    }
    if (!skip_79) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1D2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EC5_SID_MOVE;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E1D44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        int skip_78 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 1820);
            if (CMPS(R(0), 0) != 0) {
                LFS(1, R(31) + 88);
                R(3) = R(30) + 1688;
                LFS(0, R(30) + AC_POS_Y);
                LFS(2, R(30) + AC_POS_X);
                FS(0, F(1) + F(0));
                FS(1, F(2) - F(1));
                FU(2) = FU(0) ^ 0x8000000000000000ull;
                BL(0x809E1D80u, fn_800146A0);
                skip_78 = 1;
            }
        }
        if (!skip_78) {
            R(0) = gm_u32(R(30) + 2724);
            if (CMPS(R(0), 0) != 0) {
                LFS(1, R(31) + 88);
                R(3) = R(30) + 1688;
                LFS(0, R(30) + AC_POS_Y);
                LFS(2, R(30) + AC_POS_X);
                FS(0, F(1) + F(0));
                FS(1, F(2) - F(1));
                FU(2) = FU(0) ^ 0x8000000000000000ull;
                BL(0x809E1DB0u, fn_800146A0);
                skip_78 = 1;
            }
            if (!skip_78) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x809E1DC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = D_80358084;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x809E1DE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + 916);
                    R(3) = R(30) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809E1E04u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = D_803580C4;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809E1E1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        skip_78 = 1;
                    }
                }
                if (!skip_78) {
                    LFS(1, R(31) + 88);
                    R(3) = R(30) + 1688;
                    LFS(0, R(30) + AC_POS_Y);
                    LFS(2, R(30) + AC_POS_X);
                    FS(0, F(1) + F(0));
                    LFS(1, R(31) + 132);
                    FS(1, F(2) - F(1));
                    FU(2) = FU(0) ^ 0x8000000000000000ull;
                    BL(0x809E1E50u, fn_800146A0);
                }
            }
        }
        R(0) = gm_u32(R(30) + 2684);
        if (CMPU(R(0), 0xDu) == 0) {
            R(3) = R(30);
            BL(0x809E1E64u, hle_GetObjectParent);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(29, R(3));
            if (!CR_BIT(ctx, 2)) {
                LFS(2, R(3) + 2272);
                R(4) = 0x80AD0000u;
                STFS(R(30) + AC_POS_X, 2);
                R(0) = gm_u8(R(30) + 2712);
                LFS(0, R(3) + 2276);
                STFS(R(30) + AC_POS_Y, 0);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                LFS(3, F_6);
                LFS(1, R(3) + 2280);
                FS(0, F(0) + F(3));
                STFS(R(30) + AC_POS_Z, 1);
                STFS(R(30) + AC_POS_Y, 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0x80AD0000u;
                    LFS(0, F_M8);
                    FS(0, F(2) + F(0));
                    STFS(R(30) + AC_POS_X, 0);
                } else {
                    R(3) = 0x80AD0000u;
                    LFS(0, F_8_D4A8);
                    FS(0, F(2) + F(0));
                    STFS(R(30) + AC_POS_X, 0);
                }
                LFS(1, R(31) + 88);
                R(3) = R(30) + 1688;
                LFS(0, R(30) + AC_POS_Y);
                LFS(2, R(30) + AC_POS_X);
                FS(0, F(1) + F(0));
                LFS(3, R(30) + AC_POS_Z);
                FS(1, F(2) - F(1));
                FU(2) = FU(0) ^ 0x8000000000000000ull;
                BL(0x809E1EECu, setPosition__12TileRendererFfff_800146B0);
                LFS(1, R(29) + 2296);
                R(3) = R(30) + 1688;
                BL(0x809E1EF8u, setVars__12TileRendererFf_800146D0);
            }
        }
    }
    R(3) = R(30);
    BL(0x809E1F00u, hle_fn_3_3F540);
    R(3) = R(30);
    BL(0x809E1F08u, hle_fn_3_3F5E0);
    R(0) = gm_u8(R(30) + 2715);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x809E1F20u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(0) = gm_u8(R(30) + 2714);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30) + 1332;
        BL(0x809E1F34u, hle_calc__9dBg_ctr_cFv);
    }
    R(3) = 1;
    R(11) = sp + 64;
}

/* 0x809E1F60: daEnCoin_c::draw (vtable 0x80AE1BB4 + 0x2C) */
static void ec5_draw(GM_CTX) {
    I2_FN(0x809E1F60u);
    R(0) = gm_u32(R(3) + 2684);
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(0), 0xDu) != 0) {
            if (CMPU(R(0), 0x10u) != 0) {
                R(0) = gm_u8(R(3) + 2714);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = 1;
                    return;
                }
                R(4) = gm_u32(R(3) + 2704);
                LFS(1, R(3) + 2676);
                BL(0x809E1FB0u, hle_fn_80027E00);
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 1;
}

/* 0x809E1FD0: daEnCoin_c::doDelete (vtable 0x80AE1BB4 + 0x14) */
static void ec5_doDelete(GM_CTX) {
    I2_FN(0x809E1FD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2684);
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(0), 0xDu) != 0) {
            if (CMPU(R(0), 0x10u) != 0) {
                R(3) = R(31) + 1332;
                BL(0x809E2024u, hle_release__9dBg_ctr_cFv);
                NV_R(31, gm_u32(sp + 12));
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = gm_u32(R(3) + 2636);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        BL(0x809E2014u, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x809E201Cu, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1332;
    BL(0x809E2024u, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E2040: not read further (by use): calls ec5_e3c80; fields + 172, + 176, + 180, + 2684, + 2711 */
static void ec5_e2040(GM_CTX) {
    I2_FN(0x809E2040u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x3u) != 0) {
        return;
    }
    R(0) = ld16(base, (R(4) + 8));
    if (CMPU(R(0), 0x200u) != 0) {
        if (CMPU(R(0), 0x202u) != 0) {
            if (CMPU(R(0), 0x205u) != 0) {
                if (CMPU(R(0), 0x206u) != 0) {
                    if (CMPU(R(0), 0x3Bu) != 0) {
                        if (CMPU(R(0), 0x47u) != 0) {
                            return;
                        }
                    }
                }
            }
        }
    }
    R(0) = gm_u8(R(3) + 2711);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(4) + 96);
        R(3) = R(4);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E20B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(4) = (int8_t)R(0);
        if (CMPS(R(4), -1) != 0) {
            R(0) = gm_u32(R(31) + 2684);
            if (CMPU(R(0), 0x10u) == 0) {
                R(5) = 0x80AD0000u;
                R(3) = 0x80AD0000u;
                LFS(0, F_16);
                R(3) = sp + 8;
                LFS(2, R(31) + AC_POS_Y);
                LFS(3, R(31) + AC_POS_X);
                LFS(1, F_8_F220);
                FS(0, F(2) + F(0));
                LFS(2, R(31) + AC_POS_Z);
                FS(1, F(3) - F(1));
                STFS(sp + 16, 2);
                STFS(sp + 8, 1);
                STFS(sp + 12, 0);
                BL(0x809E2108u, hle_fn_3_40EB0);
            }
            R(0) = 1;
            gm_set_u32(R(31) + 2720, R(0));
        }
    }
}

/* 0x809E2130: not read further (by use): calls fn_80036A70, CoinGetBitSet__5dBg_cFUsUsi; fields + 911, + 1768, + 1772, + 2684, + 2714, + 2724 */
static void ec5_e2130(GM_CTX) {
    I2_FN(0x809E2130u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2714);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x809E2154u, fn_80036A70);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 2684);
    R(4) = 0;
    if (CMPU(R(3), 0x10u) == 0) {
        R(0) = gm_u32(R(31) + 2724);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 2724);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 1;
        }
    }
    if (CMPU(R(3), 0xDu) == 0) {
        R(0) = gm_u32(R(31) + 2724);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        LFS(0, R(31) + 1772);
        R(3) = 0x80430000u;
        LFS(1, R(31) + 1768);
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
        BL(0x809E21F0u, hle_CoinGetBitSet__5dBg_cFUsUsi);
    }
    R(3) = 1;
}

/* 0x809E2210: daEnCoin_c::setEatGlupDown (vtable 0x80AE1BB4 + 0x90) */
static void ec5_setEatGlupDown(GM_CTX) {
    I2_FN(0x809E2210u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E2240u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, gm_u8(R(3) + 0));
    R(3) = (int8_t)R(30);
    BL(0x809E224Cu, hle_fn_80060250);
    R(4) = (int8_t)R(30);
    R(3) = 100;
    BL(0x809E2258u, hle_addScore__9daPyMng_cFii);
    R(3) = (int8_t)R(30);
    BL(0x809E2260u, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x809E2278u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = sp + 8;
    R(4) = 567;
    BL(0x809E228Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(29);
    BL(0x809E2294u, hle_Delete__7fBase_cFv);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809E22C0: daEnCoin_c::setDeathInfo_Quake (vtable 0x80AE1BB4 + 0x144; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec5_setDeathInfo_Quake(GM_CTX) {
    if (CMPS(R(4), 1) != 0) return;
    R(0) = gm_u32(R(3) + 1812);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + 2684);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 62;
    st16(base, (R(3) + 1696), R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EC5_SID_WAITDOWN;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809E2300: (empty; no StateID or vtable here refers to it) (by use) */
static void ec5_noop_e2300(GM_CTX) {
    return;
}

/* 0x809E2310: not read further (by use): calls fn_80027A60; fields + 2684 */
static void ec5_e2310(GM_CTX) {
    R(0) = gm_u32(R(3) + 2684);
    if (CMPS(R(0), 0) == 0) return;
    if (CMPU(R(0), 0xFu) == 0) return;
    if (CMPU(R(0), 0xDu) == 0) return;
    hle_fn_80027A60(ctx, base); return;
}

/* 0x809E2330: (empty; no StateID or vtable here refers to it) (by use) */
static void ec5_noop_e2330(GM_CTX) {
    return;
}

/* 0x809E2340: not read further (by use): calls SmoothRotation__FPsss; fields + 260, + 2710 */
static void ec5_e2340(GM_CTX) {
    I2_FN(0x809E2340u);
    gptr sp = gm_frame_sp;
    R(4) = 1820;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2710);
    if (CMPS(R(0), 0) != 0) {
        R(4) = -1820;
    }
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = sp + 8;
    st16(base, sp + 8, R(0));
    R(5) = 64;
    BL(0x809E237Cu, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 2710);
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + 2710, (uint8_t)R(0));
    }
    R(0) = (int16_t)ld16(base, sp + 8);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x809E23B0: not read further (by use): calls fn_800279F0; fields + 2704 */
static void ec5_e23b0(GM_CTX) {
    R(0) = gm_u32(R(3) + 2704);
    if (CMPS(R(0), 0) == 0) return;
    hle_fn_800279F0(ctx, base); return;
}

/* 0x809E23C0: (empty; no StateID or vtable here refers to it) (by use) */
static void ec5_noop_e23c0(GM_CTX) {
    return;
}

/* 0x809E23D0: not read further (by use): calls search__7fBase_cFUi, Delete__7fBase_cFv; fields + 1560, + 1564, + 1568, + 1724, + 1792, + 1796, + 1800 */
static void ec5_e23d0(GM_CTX) {
    I2_FN(0x809E23D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        BL(0x809E23F8u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x809E2408u, hle_Delete__7fBase_cFv);
        } else {
            LFS(3, R(3) + 180);
            LFS(1, R(31) + 1800);
            LFS(2, R(3) + 176);
            FS(3, F(3) + F(1));
            LFS(0, R(31) + 1796);
            LFS(1, R(31) + 1568);
            FS(4, F(2) + F(0));
            LFS(2, R(3) + 172);
            FS(5, F(3) + F(1));
            LFS(1, R(31) + 1792);
            LFS(0, R(31) + 1564);
            FS(1, F(2) + F(1));
            STFS(sp + 24, 4);
            FS(6, F(4) + F(0));
            LFS(0, R(31) + 1560);
            STFS(sp + 20, 1);
            FS(0, F(1) + F(0));
            STFS(sp + 28, 3);
            STFS(sp + 8, 0);
            STFS(sp + 12, 6);
            STFS(sp + 16, 5);
            STFS(R(31) + AC_POS_X, 0);
            STFS(R(31) + AC_POS_Y, 6);
            STFS(R(31) + AC_POS_Z, 5);
        }
    }
}

/* 0x809E2480: not read further (by use): calls search__7fBase_cFUi, Delete__7fBase_cFv, getLoopPosX__10dScStage_cFf; fields + 1564, + 1724, + 1780, + 1784, + 1824 */
static void ec5_e2480(GM_CTX) {
    I2_FN(0x809E2480u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        BL(0x809E24A8u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x809E24B8u, hle_Delete__7fBase_cFv);
        } else {
            R(0) = gm_u32(R(31) + 1824);
            LFS(2, R(3) + 1316);
            if (CMPS(R(0), 0) == 0) {
                LFS(0, R(31) + 1780);
                FS(1, F(0) + F(2));
                BL(0x809E24D8u, hle_getLoopPosX__10dScStage_cFf);
                LFS(2, R(31) + 1784);
                LFS(0, R(31) + 1564);
                STFS(R(31) + AC_POS_X, 1);
                FS(0, F(2) + F(0));
                STFS(R(31) + AC_POS_Y, 0);
            } else {
                LFS(1, R(31) + 1784);
                LFS(0, R(31) + 1564);
                FS(1, F(1) + F(2));
                FS(0, F(0) + F(1));
                STFS(R(31) + AC_POS_Y, 0);
            }
        }
    }
}

/* 0x809E2520: not read further (by use): calls search__7fBase_cFUi, Delete__7fBase_cFv; fields + 1724, + 1780, + 1784, + 1788 */
static void ec5_e2520(GM_CTX) {
    I2_FN(0x809E2520u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        BL(0x809E2548u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x809E2558u, hle_Delete__7fBase_cFv);
        } else {
            LFS(3, R(31) + 1788);
            LFS(0, R(3) + 1144);
            LFS(2, R(31) + 1784);
            FS(3, F(3) + F(0));
            LFS(1, R(3) + 1140);
            LFS(0, R(3) + 1136);
            FS(2, F(2) + F(1));
            LFS(1, R(31) + 1780);
            STFS(R(31) + 2656, 3);
            FS(0, F(1) + F(0));
            STFS(R(31) + 2652, 2);
            STFS(R(31) + 2648, 0);
            STFS(R(31) + AC_POS_X, 0);
            STFS(R(31) + AC_POS_Y, 2);
            STFS(R(31) + AC_POS_Z, 3);
            LFS(1, R(3) + 1180);
            STFS(sp + 8, 0);
            FS(0, F(2) + F(1));
            STFS(sp + 12, 2);
            STFS(sp + 16, 3);
            STFS(R(31) + AC_POS_Y, 0);
        }
    }
}

/* 0x809E25D0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 96, + 172 */
static void ec5_e25d0(GM_CTX) {
    I2_FN(0x809E25D0u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = 121;
    BL(0x809E25F0u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_80 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 920);
        LFS(0, F_4);
        FS(1, F(0) * F(1));
        FU(0) = FU(1) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        cr_fcmp(ctx, 0, F(0), F(0));
        if (!CR_BIT(ctx, 0)) {
            skip_80 = 1;
        }
        if (!skip_80) {
            skip_80 = 1;
        }
    }
    if (!skip_80) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 920);
        LFS(0, F_4);
        FS(1, F(0) * F(1));
    }
    FU(2) = FU(1) & ~0x8000000000000000ull;
    LFS(0, R(31) + AC_POS_X);
    R(3) = 0x80AD0000u;
    FS(1, F(0) + F(1));
    LFS(0, F_0_1);
    F(2) = frsp(F(2));
    STFS(R(31) + AC_POS_X, 1);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EC5_SID_WAITDOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x809E266Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809E2680: not read further (by use): calls search__7fBase_cFUi, Delete__7fBase_cFv; fields + 1724, + 1780, + 1784, + 1788 */
static void ec5_e2680(GM_CTX) {
    I2_FN(0x809E2680u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        BL(0x809E26A8u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x809E26B8u, hle_Delete__7fBase_cFv);
        } else {
            LFS(1, R(31) + 1788);
            LFS(0, R(3) + 1588);
            LFS(3, R(31) + 1784);
            FS(4, F(1) - F(0));
            LFS(2, R(3) + 1584);
            LFS(1, R(31) + 1780);
            LFS(0, R(3) + 1580);
            FS(2, F(3) - F(2));
            STFS(sp + 16, 4);
            FS(0, F(1) - F(0));
            STFS(sp + 12, 2);
            STFS(sp + 8, 0);
            STFS(R(31) + AC_POS_Y, 2);
        }
    }
}

/* 0x809E2710: not read further (by use): calls search__7fBase_cFUi, Delete__7fBase_cFv; fields + 1724, + 1780, + 1784, + 1788 */
static void ec5_e2710(GM_CTX) {
    I2_FN(0x809E2710u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        BL(0x809E2738u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x809E2748u, hle_Delete__7fBase_cFv);
        } else {
            LFS(1, R(31) + 1788);
            LFS(0, R(3) + 1588);
            LFS(3, R(31) + 1784);
            FS(4, F(1) - F(0));
            LFS(2, R(3) + 1584);
            LFS(1, R(31) + 1780);
            LFS(0, R(3) + 1580);
            FS(2, F(3) - F(2));
            STFS(sp + 16, 4);
            FS(0, F(1) - F(0));
            STFS(sp + 12, 2);
            STFS(sp + 8, 0);
            STFS(R(31) + AC_POS_Y, 2);
        }
    }
}

/* 0x809E27A0: not read further (by use): calls ec5_e2130; fields + 236, + 1856 */
static void ec5_e27a0(GM_CTX) {
    I2_FN(0x809E27A0u);
    R(5) = 0;
    R(0) = gm_u32(R(3) + 1856);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 236);
        LFS(0, F_0_F21C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(5) = 1;
        }
    }
    if (CMPS(R(5), 0) == 0) {
        BL(0x809E27E0u, hle_fn_3_3F360);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x809E2810: not read further (by use): calls ec5_e27a0; fields + 2696 */
static void ec5_e2810(GM_CTX) {
    R(4) = ld16(base, (R(3) + 2696));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 2696), R(0));
    }
    R(0) = ld16(base, (R(3) + 2696));
    if (CMPS(R(0), 0) == 0) {
        hle_fn_3_3F9D0(ctx, base); return;
    }
    R(3) = 0;
}

/* 0x809E2840: daEnCoin_c::initializeState_Move (its StateID's, sinit) */
static void ec5_initializeState_Move(GM_CTX) {
    return;
}

/* 0x809E2850: daEnCoin_c::finalizeState_Move (its StateID's, sinit) */
static void ec5_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x809E2860: daEnCoin_c::executeState_Move (its StateID's, sinit) */
static void ec5_executeState_Move(GM_CTX) {
    I2_FN(0x809E2860u);
    NV_R(31, R(3));
    BL(0x809E2878u, hle_fn_3_3F360);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 1117);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x809E2894u, hle_fn_3_3F570);
        }
        R(3) = 0x80430000u;
        R(0) = gm_u32(DAPYMNG_C_MNUM);
        if (CMPS(R(0), 2) != 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25136);
            R(3) = R(3) + 0x90000u;
            R(0) = gm_u8(R(3) + 44);
            if (CMPU(R(0), 0x3u) == 0) {
                LFS(1, R(3) - 316);
                LFS(0, R(31) + AC_POS_Y);
                if (wm_fge(GM_PASS, 1, 0)) {
                    R(3) = R(31) + 1332;
                    BL(0x809E28D8u, hle_release__9dBg_ctr_cFv);
                    R(3) = R(31);
                    R(4) = 1;
                    BL(0x809E28E4u, hle_Delete__13dStageActor_cFUc);
                }
            }
        }
    }
}

/* 0x809E2900: daEnCoin_c::initializeState_WaitDown (its StateID's, sinit) */
static void ec5_initializeState_WaitDown(GM_CTX) {
    I2_FN(0x809E2900u);
    R(4) = 0;
    R(0) = 16;
    NV_R(31, EC5_RO_F1C8);
    NV_R(30, R(3));
    LFS(1, R(31) + 140);
    gm_set_u32(R(3) + 2684, R(0));
    R(3) = R(3) + 1332;
    LFS(2, R(31) + 128);
    LFS(3, R(31) + 88);
    LFS(4, R(31) + 100);
    BL(0x809E2944u, hle_setOfs__9dBg_ctr_cFffffP7mVec3_c);
    LFS(2, R(31) + 84);
    R(3) = R(30);
    LFS(1, R(31) + 144);
    R(4) = 1;
    LFS(0, R(31) + 148);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + AC_ACCEL_Y, 0);
    BL(0x809E296Cu, hle_fn_80027470);
    R(3) = 2;
    BL(0x809E2974u, rndInt__8dGameComFUl_800B2EE0);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
}

/* 0x809E2990: daEnCoin_c::finalizeState_WaitDown (its StateID's, sinit) */
static void ec5_finalizeState_WaitDown(GM_CTX) {
    return;
}

/* 0x809E29A0: daEnCoin_c::executeState_WaitDown (its StateID's, sinit) */
static void ec5_executeState_WaitDown(GM_CTX) {
    I2_FN(0x809E29A0u);
    NV_R(31, EC5_RO_F1C8);
    NV_R(30, R(3));
    BL(0x809E29C4u, hle_fn_3_3F9D0);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(3) = R(30);
    BL(0x809E29D4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809E29DCu, hle_doSpriteMovement);
    LFS(1, R(31) + 84);
    R(3) = R(30);
    R(4) = 0;
    R(5) = 1;
    BL(0x809E29F0u, hle_fn_80027B00);
    if (CMPS(R(3), 1) == 0) {
        R(0) = gm_u32(R(30) + 1856);
        if (CMPS(R(0), 1) == 0) {
            LFS(1, R(31) + 156);
            BL(0x809E2A0Cu, fn_800B2F10);
            LFS(0, R(31) + 152);
            R(0) = gm_u8(R(30) + 840);
            FS(0, F(0) + F(1));
            if (CMPS(R(0), 0) != 0) {
                FU(0) = FU(0) ^ 0x8000000000000000ull;
            }
            STFS(R(30) + AC_SPEED_X, 0);
        }
    }
    R(3) = R(30);
    BL(0x809E2A30u, hle_fn_80027D70);
}

/* 0x809E2A50: daEnCoin_c::initializeState_Jump (its StateID's, sinit) */
static void ec5_initializeState_Jump(GM_CTX) {
    I2_FN(0x809E2A50u);
    gptr sp = gm_frame_sp;
    NV_R(31, EC5_RO_F1C8);
    NV_R(30, R(3));
    BL(0x809E2A74u, hle_fn_80027DD0);
    R(0) = gm_u32(R(30) + 2684);
    R(3) = gm_u32(R(30) + FB_PARAM);
    cr_cmp_u(ctx, 0, R(0), 0x5u);
    R(4) = rotl32(R(3), 28) & 0xFu;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = R(4) & 0x6u;
        R(5) = rotl32(R(4), 31) & 0xCu;
        R(4) = R(31) + 192;
        R(0) = R(3) + R(0);
        LFS(0, R(31) + 84);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + 160;
        LFS(2, R(4) + R(5));
        LFS(1, R(3) + R(0));
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_SPEED_Y, 2);
        STFS(R(30) + AC_SPEED_Z, 0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809E2B78u, hle_fn_80027470);
        return;
    }
    R(3) = 0x10000u;
    BL(0x809E2AC8u, rndInt__8dGameComFUl_800B2EE0);
    R(4) = gm_u32(R(30) + 2680);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = R(3) & R(4);
    { uint32_t ea_ = (R(31) + 248); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    LFS(1, R(31) + 240);
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    LFS(0, R(30) + 2664);
    FS(2, F(2) - F(3));
    FS(3, F(2) / F(1));
    if (wm_fge(GM_PASS, 3, 0)) {
        LFS(0, R(30) + 2660);
        FS(3, F(3) - F(0));
    }
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        FU(3) = FU(3) ^ 0x8000000000000000ull;
    }
    R(0) = gm_u32(R(30) + 2684);
    if (CMPU(R(0), 0xBu) == 0) {
        R(0) = rotl32(R(3), 30) & 0x1Cu;
        R(3) = R(31) + 208;
        LFS(2, R(31) + 244);
        LFS(1, R(3) + R(0));
        LFS(0, R(31) + 84);
        FS(1, F(2) + F(1));
        STFS(R(30) + AC_SPEED_X, 3);
        STFS(R(30) + AC_SPEED_Y, 1);
        STFS(R(30) + AC_SPEED_Z, 0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809E2B78u, hle_fn_80027470);
        return;
    }
    R(0) = rotl32(R(3), 30) & 0x1Cu;
    R(3) = R(31) + 208;
    LFS(2, R(31) + 100);
    LFS(1, R(3) + R(0));
    LFS(0, R(31) + 84);
    FS(1, F(2) + F(1));
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
    R(3) = R(30);
    R(4) = 0;
    BL(0x809E2B78u, hle_fn_80027470);
}

/* 0x809E2B90: daEnCoin_c::finalizeState_Jump (its StateID's, sinit) */
static void ec5_finalizeState_Jump(GM_CTX) {
    return;
}

/* 0x809E2BA0: daEnCoin_c::executeState_Jump (its StateID's, sinit) */
static void ec5_executeState_Jump(GM_CTX) {
    I2_FN(0x809E2BA0u);
    NV_R(31, R(3));
    BL(0x809E2BB8u, hle_fn_3_3F9D0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x809E2BC8u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x809E2BD0u, hle_doSpriteMovement);
        R(4) = 0x80AD0000u;
        R(3) = R(31);
        LFS(1, F_0_F21C);
        R(4) = 0;
        R(5) = 0;
        BL(0x809E2BE8u, hle_fn_80027B00);
        R(3) = R(31);
        BL(0x809E2BF0u, hle_fn_80027D70);
    }
}

/* 0x809E2C10: daEnCoin_c::initializeState_Down (its StateID's, sinit) */
static void ec5_initializeState_Down(GM_CTX) {
    I2_FN(0x809E2C10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809E2C28u, hle_fn_80027DD0);
    R(3) = 0x10000u;
    BL(0x809E2C30u, rndInt__8dGameComFUl_800B2EE0);
    R(6) = gm_u32(R(31) + 2680);
    R(0) = 0x43300000u;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(6) = R(3) & R(6);
    gm_set_u32(sp + 12, R(6));
    { uint32_t ea_ = (R(5) - 3392); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(1, R(4) - 3400);
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    LFS(0, R(31) + 2664);
    FS(2, F(2) - F(3));
    FS(1, F(2) / F(1));
    if (wm_fge(GM_PASS, 1, 0)) {
        LFS(0, R(31) + 2660);
        FS(1, F(1) - F(0));
    }
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    R(3) = 0x80AD0000u;
    STFS(R(31) + AC_SPEED_X, 1);
    LFS(0, F_0_F21C);
    R(3) = R(31);
    STFS(R(31) + AC_SPEED_Y, 0);
    R(4) = 1;
    STFS(R(31) + AC_SPEED_Z, 0);
    STFS(R(31) + AC_ACCEL_F, 0);
    BL(0x809E2CA8u, hle_fn_80027470);
}

/* 0x809E2CC0: daEnCoin_c::finalizeState_Down (its StateID's, sinit) */
static void ec5_finalizeState_Down(GM_CTX) {
    return;
}

/* 0x809E2CD0: daEnCoin_c::executeState_Down (its StateID's, sinit) */
static void ec5_executeState_Down(GM_CTX) {
    I2_FN(0x809E2CD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EC5_RO_F1C8);
    NV_R(30, R(3));
    BL(0x809E2CF8u, hle_fn_3_3F360);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(3) = R(30);
    BL(0x809E2D08u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x809E2D10u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809E2D18u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x809E2D20u, hle_fn_80096F60);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(30) + 1856);
        LFS(0, R(31) + 84);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
        STFS(R(30) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 0)) {
            R(0) = R(4) + 1;
            gm_set_u32(R(30) + 1856, R(0));
            if (CMPS(R(0), 1) == 0) {
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(30) + AC_POS_X;
                BL(0x809E2D60u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(29);
                R(5) = sp + 8;
                R(4) = 570;
                R(6) = 0;
                BL(0x809E2D74u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
            R(0) = gm_u32(R(30) + 1856);
            LFS(1, R(30) + AC_SPEED_X);
            R(3) = D_802EE4E0;
            LFS(0, R(31) + 276);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(2, R(3) + R(0));
            FS(0, F(1) * F(0));
            STFS(R(30) + AC_SPEED_Y, 2);
            STFS(R(30) + AC_SPEED_X, 0);
        } else {
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) + 1;
                gm_set_u32(R(30) + 1856, R(0));
                STFS(R(30) + AC_SPEED_X, 0);
            } else {
                R(0) = R(3) & 0x8000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(29, (int16_t)ld16(base, (R(30) + 776)));
                } else {
                    R(3) = R(30) + 492;
                    R(4) = 0;
                    BL(0x809E2DD0u, getSakaAngle__5dBc_cFUc_800708C0);
                    NV_R(29, R(3));
                }
                R(3) = (int16_t)R(29);
                BL(0x809E2DDCu, abs_802DE514);
                R(0) = R(3) & 0xFFFFu;
                cr_cmp_u(ctx, 0, R(0), 0x2D16u);
                int skip_81 = 0;
                if (!CR_BIT(ctx, 0)) {
                    R(3) = 0;
                    skip_81 = 1;
                }
                if (!skip_81) {
                    if (CMPU(R(0), 0x2000u) >= 0) {
                        R(3) = 1;
                        skip_81 = 1;
                    }
                    if (!skip_81) {
                        if (CMPU(R(0), 0x12EAu) >= 0) {
                            R(3) = 2;
                            skip_81 = 1;
                        }
                        if (!skip_81) {
                            R(3) = 2555;
                            { uint64_t t_ = (uint64_t)(~R(3)) + (R(0)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
                            { uint64_t t_ = (uint64_t)(R(3)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
                            { uint32_t a_ = R(0); R(3) = 0x9FBu - a_; ctx->xer_ca = 0x9FBu >= a_; }
                            R(3) = R(3) + 4;
                        }
                    }
                }
                LFS(0, R(31) + 280);
                R(0) = (int16_t)R(29);
                CR0(ctx, R(0));
                STFS(R(30) + AC_ACCEL_F, 0);
                if (CR_BIT(ctx, 0)) {
                    R(0) = rotl32(R(3), 2) & 0x3FCu;
                    R(3) = R(31) + 256;
                    LFS(0, R(3) + R(0));
                    STFS(R(30) + AC_SPEED_MAX_X, 0);
                } else {
                    R(0) = rotl32(R(3), 2) & 0x3FCu;
                    R(3) = R(31) + 256;
                    LFS(0, R(3) + R(0));
                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                    STFS(R(30) + AC_SPEED_MAX_X, 0);
                }
            }
        }
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x809E2E68u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 0);
    }
    LFS(1, R(31) + 100);
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x809E2E8Cu, hle_DoStuffAndMarkDead);
    R(3) = R(30);
    BL(0x809E2E94u, hle_fn_80027D70);
}

/* 0x809E2EB0: daEnCoin_c::initializeState_SwimDown (its StateID's, sinit) */
static void ec5_initializeState_SwimDown(GM_CTX) {
    I2_FN(0x809E2EB0u);
    NV_R(31, R(3));
    BL(0x809E2EC8u, hle_fn_80027DD0);
    R(3) = R(31);
    R(4) = 1;
    BL(0x809E2ED4u, hle_fn_80027470);
}

/* 0x809E2EF0: daEnCoin_c::finalizeState_SwimDown (its StateID's, sinit) */
static void ec5_finalizeState_SwimDown(GM_CTX) {
    return;
}

/* 0x809E2F00: daEnCoin_c::executeState_SwimDown (its StateID's, sinit) */
static void ec5_executeState_SwimDown(GM_CTX) {
    I2_FN(0x809E2F00u);
    NV_R(31, R(3));
    BL(0x809E2F18u, hle_fn_3_3F360);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x809E2F28u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x809E2F30u, hle_doSpriteMovement);
        R(4) = 0x80AD0000u;
        R(3) = R(31);
        LFS(1, F_0_F21C);
        R(4) = 0;
        R(5) = 1;
        BL(0x809E2F48u, hle_fn_80027B00);
        R(3) = R(31);
        BL(0x809E2F50u, hle_fn_80027D70);
    }
}

/* 0x809E2F70: daEnCoin_c::initializeState_Swim (its StateID's, sinit) */
static void ec5_initializeState_Swim(GM_CTX) {
    I2_FN(0x809E2F70u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 10;
    NV_R(30, EC5_RO_F1C8);
    NV_R(31, R(30) + 284);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 2709);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(31) + R(0)));
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 292);
    FS(1, F(0) * F(1));
    BL(0x809E2FBCu, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + 276);
    R(3) = sp + 8;
    R(0) = gm_u8(R(29) + 2709);
    FS(0, F(0) * F(1));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    STFS(R(29) + AC_SPEED_X, 0);
    R(0) = (int16_t)ld16(base, (R(31) + R(0)));
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 292);
    FS(1, F(0) * F(1));
    BL(0x809E2FECu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + 276);
    R(0) = gm_u8(R(29) + 840);
    FS(0, F(0) * F(1));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(29) + AC_SPEED_Y, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(29) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(29) + AC_SPEED_X, 0);
    }
    LFS(2, R(29) + AC_POS_X);
    LFS(1, R(30) + 88);
    LFS(3, R(29) + AC_POS_Y);
    FS(1, F(2) - F(1));
    LFS(0, R(30) + 128);
    LFS(2, R(29) + AC_POS_Z);
    FS(0, F(3) + F(0));
    STFS(R(29) + 1776, 2);
    STFS(R(29) + 1768, 1);
    STFS(R(29) + 1772, 0);
}

/* 0x809E3060: daEnCoin_c::finalizeState_Swim (its StateID's, sinit) */
static void ec5_finalizeState_Swim(GM_CTX) {
    return;
}

/* 0x809E3070: daEnCoin_c::executeState_Swim (its StateID's, sinit) */
static void ec5_executeState_Swim(GM_CTX) {
    I2_FN(0x809E3070u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809E3088u, hle_fn_3_3F360);
    R(3) = R(31);
    BL(0x809E3090u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x809E3098u, hle_fn_3_3F570);
    R(4) = gm_u8(R(31) + 2708);
    if (CMPS(R(4), 0) != 0) {
        LFS(0, R(31) + 1776);
        LFS(1, R(31) + 1772);
        LFS(2, R(31) + 1768);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        R(0) = gm_u8(R(31) + 840);
        if (CMPS(R(0), 0) != 0) {
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = EC5_RO_F2F0;
            LFS(0, R(3) + R(0));
            FS(0, F(2) + F(0));
            STFS(sp + 8, 0);
        } else {
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = EC5_RO_F2F0;
            LFS(0, R(3) + R(0));
            FS(0, F(2) - F(0));
            STFS(sp + 8, 0);
        }
        R(5) = gm_u8(R(31) + 2708);
        R(3) = EC5_RO_F2FC;
        LFS(1, sp + 12);
        R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(0) = R(5) - 1;
        LFS(0, R(3) + R(4));
        R(0) = rotl32(R(0), 8) & 0xFFFFFF00u;
        R(4) = R(0) | 0x1u;
        R(5) = sp + 8;
        FS(0, F(1) + F(0));
        R(3) = 401;
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 12, 0);
        BL(0x809E313Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        R(3) = gm_u8(R(31) + 2708);
        R(0) = R(3) - 1;
        gm_set_u8(R(31) + 2708, (uint8_t)R(0));
    }
}

/* 0x809E3160: daEnCoin_c::initializeState_FiveBlockWait (its StateID's, sinit) */
static void ec5_initializeState_FiveBlockWait(GM_CTX) {
    return;
}

/* 0x809E3170: daEnCoin_c::finalizeState_FiveBlockWait (its StateID's, sinit) */
static void ec5_finalizeState_FiveBlockWait(GM_CTX) {
    return;
}

/* 0x809E3180: daEnCoin_c::executeState_FiveBlockWait (its StateID's, sinit) */
static void ec5_executeState_FiveBlockWait(GM_CTX) {
    I2_FN(0x809E3180u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 2644);
    BL(0x809E319Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EC5_SID_FIVEBLOCKMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809E31C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809E31E0: daEnCoin_c::initializeState_FiveBlockMove (its StateID's, sinit) */
static void ec5_initializeState_FiveBlockMove(GM_CTX) {
    R(4) = 1;
    R(0) = 32;
    gm_set_u8(R(3) + AC_VISIBLE, (uint8_t)R(4));
    st16(base, (R(3) + 2694), R(0));
}

/* 0x809E3200: daEnCoin_c::finalizeState_FiveBlockMove (its StateID's, sinit) */
static void ec5_finalizeState_FiveBlockMove(GM_CTX) {
    return;
}

/* 0x809E3210: daEnCoin_c::executeState_FiveBlockMove (its StateID's, sinit) */
static void ec5_executeState_FiveBlockMove(GM_CTX) {
    I2_FN(0x809E3210u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1548);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809E3234u, hle_Delete__7fBase_cFv);
        return;
    }
    BL(0x809E323Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = ld16(base, (R(31) + 2694));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(31) + 2694), R(0));
    } else {
        R(3) = R(31) + 1332;
        BL(0x809E325Cu, hle_entry__9dBg_ctr_cFv);
        R(4) = 0x80AD0000u;
        R(3) = R(31);
        LFS(1, F_1_F22C);
        R(4) = R(31) + AC_POS_X;
        BL(0x809E3270u, hle_DoStuffAndMarkDead);
    }
    R(0) = ld16(base, (R(31) + 2694));
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = 1;
        R(0) = 0;
        gm_set_u8(R(31) + 1117, (uint8_t)R(3));
        gm_set_u8(R(31) + 1116, (uint8_t)R(0));
    }
    R(3) = R(31);
    BL(0x809E3294u, hle_fn_3_3F570);
}

/* 0x809E32B0: daEnCoin_c::initializeState_DemoUp (its StateID's, sinit) */
static void ec5_initializeState_DemoUp(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(7) = 0x80AD0000u;
    LFS(0, F_0_F21C);
    R(6) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, F_M8_110C);
    R(0) = 28;
    LFS(2, F_1_1108);
    LFS(3, F_M0_1875_1110);
    LFS(4, F_3_1120);
    st16(base, (R(3) + 2698), R(0));
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + 252, 0);
    STFS(R(3) + AC_ACCEL_Y, 3);
    STFS(R(3) + AC_SPEED_Y, 4);
    STFS(R(3) + 2672, 0);
}

/* 0x809E3300: daEnCoin_c::finalizeState_DemoUp (its StateID's, sinit) */
static void ec5_finalizeState_DemoUp(GM_CTX) {
    return;
}

/* 0x809E3310: daEnCoin_c::executeState_DemoUp (its StateID's, sinit) */
static void ec5_executeState_DemoUp(GM_CTX) {
    I2_FN(0x809E3310u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x809E332Cu, hle_HandleYSpeed);
    R(0) = gm_u8(R(30) + 840);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = gm_u8(R(30) + 2713);
        R(3) = (int8_t)R(3);
        BL(0x809E3344u, hle_getPlayer__9daPyMng_cFi);
        R(12) = gm_u32(R(3) + 96);
        NV_R(31, R(3));
        R(12) = gm_u32(R(12) + 960);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E3358u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(30) + 2672);
        LFS(0, R(30) + AC_SPEED_Y);
        LFS(2, R(3) + 8);
        LFS(3, R(3) + 4);
        FS(1, F(1) + F(0));
        LFS(0, R(3) + 0);
        STFS(sp + 8, 0);
        FS(0, F(1) + F(3));
        STFS(R(30) + 2672, 1);
        LFS(1, R(31) + 172);
        STFS(sp + 12, 3);
        STFS(sp + 16, 2);
        STFS(R(30) + AC_POS_X, 1);
        STFS(R(30) + AC_POS_Y, 0);
    } else {
        R(3) = R(30);
        BL(0x809E339Cu, hle_doSpriteMovement);
    }
    R(0) = gm_u32(R(30) + 2684);
    if (CMPU(R(0), 0x9u) == 0) {
        R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        R(0) = R(3) + 2048;
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
    }
    R(3) = ld16(base, (R(30) + 2698));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(30) + 2698), R(0));
    } else {
        R(3) = gm_u8(R(30) + 2713);
        R(3) = (int8_t)R(3);
        BL(0x809E33D8u, hle_fn_80060250);
        R(3) = 0x80AD0000u;
        R(6) = gm_u8(R(30) + 2713);
        LFS(1, F_0_F21C);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24496);
        R(4) = R(30);
        FU(2) = FU(1);
        R(6) = (int8_t)R(6);
        R(5) = 0;
        BL(0x809E3400u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        R(3) = R(30);
        BL(0x809E3408u, hle_Delete__7fBase_cFv);
    }
}

/* 0x809E3420: daEnCoin_c::initializeState_EggBlock (its StateID's, sinit) */
static void ec5_initializeState_EggBlock(GM_CTX) {
    I2_FN(0x809E3420u);
    NV_R(31, EC5_RO_F1C8);
    NV_R(30, R(3));
    BL(0x809E3444u, hle_fn_80027DD0);
    R(0) = gm_u8(R(30) + 840);
    R(4) = R(31) + 320;
    LFS(1, R(31) + 328);
    R(3) = R(30);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(31) + 84);
    LFS(2, R(4) + R(0));
    R(4) = 0;
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x809E3474u, hle_fn_80027470);
    R(3) = 0;
    R(0) = 6;
    st16(base, (R(30) + 2702), R(3));
    st16(base, (R(30) + 2700), R(0));
}

/* 0x809E34A0: daEnCoin_c::finalizeState_EggBlock (its StateID's, sinit) */
static void ec5_finalizeState_EggBlock(GM_CTX) {
    return;
}

/* 0x809E34B0: daEnCoin_c::executeState_EggBlock (its StateID's, sinit) */
static void ec5_executeState_EggBlock(GM_CTX) {
    I2_FN(0x809E34B0u);
    NV_R(31, R(3));
    BL(0x809E34C8u, hle_fn_3_3F360);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(3) = R(31);
    BL(0x809E34D8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809E34E0u, hle_doSpriteMovement);
    R(0) = ld16(base, (R(31) + 2702));
    if (CMPS(R(0), 0) == 0) {
        R(3) = ld16(base, (R(31) + 2700));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            st16(base, (R(31) + 2700), R(0));
        }
        R(0) = ld16(base, (R(31) + 2700));
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            st16(base, (R(31) + 2702), R(0));
        }
    }
    R(0) = ld16(base, (R(31) + 2702));
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(31);
        LFS(1, F_0_F21C);
        R(4) = 0;
        R(5) = 0;
        BL(0x809E3538u, hle_fn_80027B00);
    }
    R(3) = R(31);
    BL(0x809E3540u, hle_fn_80027D70);
}

/* 0x809E3560: daEnCoin_c::initializeState_BlockJump (its StateID's, sinit) */
static void ec5_initializeState_BlockJump(GM_CTX) {
    I2_FN(0x809E3560u);
    NV_R(31, EC5_RO_F1C8);
    R(4) = R(31) + 336;
    LFS(1, R(31) + 400);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    NV_R(30, rotl32(R(0), 30) & 0x3Cu);
    LFS(0, R(4) + R(30));
    STFS(R(3) + AC_SPEED_X, 0);
    BL(0x809E35A0u, fn_800B2F10);
    R(3) = R(31) + 368;
    LFS(2, R(31) + 84);
    LFS(4, R(3) + R(30));
    LFS(3, R(31) + 400);
    LFS(0, R(29) + AC_SPEED_X);
    FS(3, F(4) - F(3));
    STFS(R(29) + AC_SPEED_Z, 2);
    cr_fcmp(ctx, 0, F(0), F(2));
    FS(0, F(3) + F(1));
    STFS(R(29) + AC_SPEED_Y, 0);
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(31) + 404);
        BL(0x809E35D4u, fn_800B2F10);
        LFS(2, R(31) + 276);
        LFS(0, R(29) + AC_SPEED_X);
        FS(0, F(2) + F(0));
        FS(0, F(0) - F(1));
        STFS(R(29) + AC_SPEED_X, 0);
    } else {
        LFS(1, R(31) + 404);
        BL(0x809E35F4u, fn_800B2F10);
        LFS(2, R(29) + AC_SPEED_X);
        LFS(0, R(31) + 276);
        FS(0, F(2) - F(0));
        FS(0, F(0) + F(1));
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(3) = R(29);
    BL(0x809E3610u, hle_fn_80027DD0);
    LFS(0, R(31) + 408);
    R(3) = R(29);
    STFS(R(29) + AC_ACCEL_Y, 0);
    R(4) = 2;
    BL(0x809E3624u, hle_fn_80027510);
    R(3) = R(29);
    R(4) = R(29) + AC_POS_X;
    BL(0x809E3630u, hle_fn_800976B0);
    R(0) = gm_u8(R(29) + 1117);
    if (CMPS(R(0), 0) != 0) {
        LFS(3, R(29) + AC_SPEED_X);
        LFS(1, R(31) + 412);
        LFS(2, R(29) + AC_SPEED_Y);
        FS(3, F(3) * F(1));
        LFS(0, R(31) + 244);
        LFS(1, R(29) + AC_ACCEL_Y);
        FS(2, F(2) * F(0));
        LFS(0, R(29) + AC_SPEED_MAX_Y);
        STFS(R(29) + AC_SPEED_X, 3);
        STFS(R(29) + AC_SPEED_Y, 2);
        STFS(R(29) + 1264, 1);
        STFS(R(29) + 1268, 0);
    }
    LFS(0, R(31) + 416);
    R(3) = 16;
    R(0) = 0;
    STFS(R(29) + 2676, 0);
    st16(base, (R(29) + 2696), R(3));
    gm_set_u8(R(29) + 1866, (uint8_t)R(0));
}

/* 0x809E36A0: daEnCoin_c::finalizeState_BlockJump (its StateID's, sinit) */
static void ec5_finalizeState_BlockJump(GM_CTX) {
    return;
}

/* 0x809E36B0: daEnCoin_c::executeState_BlockJump (its StateID's, sinit) */
static void ec5_executeState_BlockJump(GM_CTX) {
    I2_FN(0x809E36B0u);
    NV_R(31, R(3));
    BL(0x809E36C8u, hle_fn_3_3FA40);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(3) = R(31);
    BL(0x809E36D8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809E36E0u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x809E36E8u, hle_fn_80027A70);
    if (CMPS(R(3), 0) == 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(31);
        LFS(1, F_0_F21C);
        R(4) = 1;
        R(5) = 0;
        BL(0x809E3708u, hle_fn_80027B00);
        R(3) = R(31);
        BL(0x809E3710u, hle_fn_80065110);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x809E3720u, hle_fn_80027D00);
        }
    }
    R(3) = R(31);
    BL(0x809E3728u, hle_fn_80027D70);
}

/* 0x809E3740: daEnCoin_c::initializeState_BlockDownJump (its StateID's, sinit) */
static void ec5_initializeState_BlockDownJump(GM_CTX) {
    I2_FN(0x809E3740u);
    R(6) = 1;
    R(5) = 8;
    NV_R(31, EC5_RO_F1C8);
    R(4) = R(31) + 424;
    LFS(0, R(31) + 84);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    gm_set_u8(R(3) + 2714, (uint8_t)R(6));
    R(0) = rotl32(R(0), 30) & 0x3Cu;
    LFS(1, R(4) + R(0));
    gm_set_u32(R(3) + 2728, R(5));
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(31) + 136);
        BL(0x809E37A0u, fn_800B2F10);
        LFS(2, R(31) + 276);
        LFS(0, R(30) + AC_SPEED_X);
        FS(0, F(2) + F(0));
        FS(0, F(0) - F(1));
        STFS(R(30) + AC_SPEED_X, 0);
    } else {
        LFS(1, R(31) + 136);
        BL(0x809E37C0u, fn_800B2F10);
        LFS(2, R(30) + AC_SPEED_X);
        LFS(0, R(31) + 276);
        FS(0, F(2) - F(0));
        FS(0, F(0) + F(1));
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(3) = R(30);
    BL(0x809E37DCu, hle_fn_80027DD0);
    LFS(0, R(31) + 408);
    R(3) = R(30);
    STFS(R(30) + AC_ACCEL_Y, 0);
    R(4) = 2;
    BL(0x809E37F0u, hle_fn_80027510);
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x809E37FCu, hle_fn_800976B0);
    R(0) = gm_u8(R(30) + 1117);
    if (CMPS(R(0), 0) != 0) {
        LFS(3, R(30) + AC_SPEED_X);
        LFS(1, R(31) + 412);
        LFS(2, R(30) + AC_SPEED_Y);
        FS(3, F(3) * F(1));
        LFS(0, R(31) + 244);
        LFS(1, R(30) + AC_ACCEL_Y);
        FS(2, F(2) * F(0));
        LFS(0, R(30) + AC_SPEED_MAX_Y);
        STFS(R(30) + AC_SPEED_X, 3);
        STFS(R(30) + AC_SPEED_Y, 2);
        STFS(R(30) + 1264, 1);
        STFS(R(30) + 1268, 0);
    }
    LFS(0, R(31) + 416);
    R(4) = 16;
    R(0) = 0;
    STFS(R(30) + 2676, 0);
    R(3) = R(30);
    st16(base, (R(30) + 2696), R(4));
    gm_set_u8(R(30) + 1866, (uint8_t)R(0));
    BL(0x809E3858u, hle_fn_80027A70);
}

/* 0x809E3870: daEnCoin_c::finalizeState_BlockDownJump (its StateID's, sinit) */
static void ec5_finalizeState_BlockDownJump(GM_CTX) {
    hle_fn_3_408D0(ctx, base); return;
}

/* 0x809E3880: daEnCoin_c::executeState_BlockDownJump (its StateID's, sinit) */
static void ec5_executeState_BlockDownJump(GM_CTX) {
    I2_FN(0x809E3880u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2728);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2728, R(0));
    }
    R(0) = gm_u32(R(3) + 2728);
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u32(R(3) + 4);
        R(4) = 0;
        gm_set_u8(R(3) + 2714, (uint8_t)R(4));
        R(0) = rotl32(R(0), 28) & 0xFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(30) + AC_POS_X;
            BL(0x809E38E0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 568;
            R(6) = 0;
            BL(0x809E38F4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
    }
    R(3) = R(30);
    BL(0x809E38FCu, hle_fn_3_408E0);
}

/* 0x809E3920: daEnCoin_c::initializeState_EatOut (vtable 0x80AE1BB4 + 0x1E4; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec5_initializeState_EatOut(GM_CTX) {
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x809E3930: daEnCoin_c::finalizeState_EatOut (vtable 0x80AE1BB4 + 0x1EC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec5_finalizeState_EatOut(GM_CTX) {
    return;
}

/* 0x809E3940: daEnCoin_c::executeState_EatOut (vtable 0x80AE1BB4 + 0x1E8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec5_executeState_EatOut(GM_CTX) {
    return;
}

/* 0x809E3950: daEnCoin_c::initializeState_WaterStream (its StateID's, sinit) */
static void ec5_initializeState_WaterStream(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_0_F21C);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x809E3970: daEnCoin_c::finalizeState_WaterStream (its StateID's, sinit) */
static void ec5_finalizeState_WaterStream(GM_CTX) {
    return;
}

/* 0x809E3980: daEnCoin_c::executeState_WaterStream (its StateID's, sinit) */
static void ec5_executeState_WaterStream(GM_CTX) {
    I2_FN(0x809E3980u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = R(4) + 1024;
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    BL(0x809E39B0u, hle_fn_3_3F360);
    R(3) = 0x80430000u;
    LFS(0, R(30) + AC_POS_Y);
    R(3) = gm_u32(R(3) - 25136);
    R(3) = R(3) + 0x90000u;
    LFS(2, R(3) - 316);
    if (wm_fge(GM_PASS, 2, 0)) {
        R(3) = 0x80430000u;
        NV_R(31, 0x80AD0000u);
        R(3) = gm_u32(R(3) - 24320);
        R(4) = sp + 8;
        LFS(0, F_4);
        LFS(3, R(3) + 2240);
        LFS(1, R(30) + AC_POS_X);
        FS(31, F(2) - F(0));
        R(0) = (int16_t)ld16(base, (R(30) + 2692));
        FS(0, F(1) + F(3));
        STFS(R(30) + AC_POS_X, 0);
        st16(base, sp + 8, R(0));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        R(3) = 0x80AD0000u;
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x809E3A14u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, R(31) - 3508);
        R(3) = (int16_t)ld16(base, (R(30) + 2692));
        FS(0, F(0) * F(1));
        R(0) = R(3) + 1024;
        st16(base, (R(30) + 2692), R(0));
        FS(0, F(31) + F(0));
        STFS(R(30) + AC_POS_Y, 0);
    }
}

/* 0x809E3A50: daEnCoin_c::initializeState_IceWait (its StateID's, sinit) */
static void ec5_initializeState_IceWait(GM_CTX) {
    return;
}

/* 0x809E3A60: daEnCoin_c::finalizeState_IceWait (its StateID's, sinit) */
static void ec5_finalizeState_IceWait(GM_CTX) {
    return;
}

/* 0x809E3A70: daEnCoin_c::executeState_IceWait (its StateID's, sinit) */
static void ec5_executeState_IceWait(GM_CTX) {
    I2_FN(0x809E3A70u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x809E3A90u, hle_fn_801625B0);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(3) + 1364);
            R(0) = (uint32_t)-(int32_t)R(4);
            R(0) = R(0) | R(4);
            R(4) = rotl32(R(0), 1) & 0x1u;
            NV_R(31, R(4) + 1);
        }
        BL(0x809E3AB4u, hle_fn_801625D0);
    }
    if (CMPS(R(31), 2) == 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_1_F22C);
        STFS(R(30) + AC_SCALE_X, 0);
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        return;
    }
    LFS(0, R(30) + 1772);
    NV_R(31, 0x80430000u);
    LFS(1, R(30) + 1768);
    R(6) = 2;
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(3) = gm_u32(DBG_C_M_BG_P);
    FU(1) = fctiw_bits(F(1), 1);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    R(5) = gm_u32(sp + 20);
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    BL(0x809E3B1Cu, hle_CoinGetBitSet__5dBg_cFUsUsi);
    NV_R(31, gm_u32(R(31) - 25136));
    R(3) = gm_u32(R(30) + 2636);
    if (CMPU(R(31), R(3)) != 0) {
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 2636;
            BL(0x809E3B4Cu, hle_fn_80161800);
        }
        if (CMPS(R(31), 0) != 0) {
            { uint32_t a_ = R(31); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(31) + 100;
            R(4) = R(30) + 2636;
            BL(0x809E3B6Cu, hle_fn_80161750);
        }
    }
    R(3) = gm_u32(R(30) + 2636);
    R(4) = 0;
    BL(0x809E3B78u, hle_getTileRendererList__7dBgGm_cFi);
    R(4) = R(30) + 1688;
    BL(0x809E3B80u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
    LFS(0, R(30) + 1772);
    R(0) = 30;
    st16(base, (R(30) + 1696), R(0));
    R(3) = R(30) + 1688;
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    LFS(1, R(30) + 1768);
    LFS(3, R(30) + AC_POS_Z);
    BL(0x809E3BA0u, setPosition__12TileRendererFfff_800146B0);
    R(0) = 0;
    gm_set_u32(R(30) + 2684, R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = EC5_SID_MOVE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E3BC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809E3BE0: daEnCoin_c::initializeState_DieGoal (vtable 0x80AE1BB4 + 0x1B4; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec5_initializeState_DieGoal(GM_CTX) {
    hle_dieGoal_Begin__5dEn_cFv(ctx, base); return;
}

/* 0x809E3BF0: daEnCoin_c::finalizeState_DieGoal (vtable 0x80AE1BB4 + 0x1BC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec5_finalizeState_DieGoal(GM_CTX) {
    hle_dieGoal_End__5dEn_cFv(ctx, base); return;
}

/* 0x809E3C00: daEnCoin_c::executeState_DieGoal (vtable 0x80AE1BB4 + 0x1B8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec5_executeState_DieGoal(GM_CTX) {
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x809E3C10: not read further (by use): no calls */
static void ec5_e3c10(GM_CTX) {
    gm_set_u32(R(3) + 2644, R(4));
}

/* 0x809E3C20: not read further (by use): no calls; fields + 96, + 1584 */
static void ec5_e3c20(GM_CTX) {
    LFS(0, R(3) + 1584);
    R(0) = 0;
    STFS(R(3) + AC_POS_Y, 0);
    R(4) = D_80353970;
    gm_set_u8(R(3) + 1653, (uint8_t)R(0));
    gm_set_u8(R(3) + 1654, (uint8_t)R(0));
    gm_set_u8(R(3) + 1655, (uint8_t)R(0));
    gm_set_u8(R(3) + 1656, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809E3C60: a tail call to fn_3_40E50 (no StateID or vtable here refers to it) (by use) */
static void ec5_thunk_e3c60(GM_CTX) {
    hle_fn_3_40E50(ctx, base); return;
}

/* 0x809E3C70: a tail call to fn_3_40E50 (no StateID or vtable here refers to it) (by use) */
static void ec5_thunk_e3c70(GM_CTX) {
    hle_fn_3_40E50(ctx, base); return;
}

/* 0x809E3C80: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc */
static void ec5_e3c80(GM_CTX) {
    R(0) = rotl32(R(4), 12) & 0xFF000u;
    R(5) = R(3);
    R(4) = R(0) | 0x9u;
    R(3) = 401;
    R(6) = 0;
    R(7) = 0;
    hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc(ctx, base); return;
}

/* 0x809E3CA0: daEnCoin_c::block_hit_init (vtable 0x80AE1BB4 + 0x64) */
static void ec5_block_hit_init(GM_CTX) {
    return;
}

/* 0x809E3CB0: daEnCoin_c::checkDispIn (vtable 0x80AE1BB4 + 0x218; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec5_checkDispIn(GM_CTX) {
    R(3) = 1;
}

/* 0x809E3CC0: daEnCoin_c::isQuakeDamage (vtable 0x80AE1BB4 + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec5_isQuakeDamage(GM_CTX) {
    R(3) = 1;
}

/* 0x809E3CD0: daEnCoin_c::reviveCc (vtable 0x80AE1BB4 + 0x9C) */
static void ec5_reviveCc(GM_CTX) {
    return;
}

/* 0x809E3CE0: daEnCoin_c::removeCc (vtable 0x80AE1BB4 + 0x98) */
static void ec5_removeCc(GM_CTX) {
    return;
}

/* 0x809E3CF0: daEnCoin_c::dtor (vtable 0x80AE1BB4 + 0x48) */
static void ec5_dtor(GM_CTX) {
    I2_FN(0x809E3CF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0xA4Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 2636);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 2636;
            BL(0x809E3D40u, hle_fn_80161800);
        }
    }
    R(3) = R(30) + 2592;
    R(4) = -1;
    BL(0x809E3D4Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
    { uint32_t a_ = R(30); R(3) = a_ + 0x9E8u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809E3D5Cu, hle___dt__Q23m3d6fanm_cFv);
    }
    { uint32_t a_ = R(30); R(3) = a_ + 0x9B0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809E3D6Cu, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(30) + 2416;
    R(4) = -1;
    BL(0x809E3D78u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(30) + 2352;
    R(4) = -1;
    BL(0x809E3D84u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(30) + 2288;
    R(4) = -1;
    BL(0x809E3D90u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(30) + 2256;
    R(4) = -1;
    BL(0x809E3D9Cu, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 2204;
        R(4) = -1;
        BL(0x809E3DB0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E3DC0u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E3DD0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 2028;
        R(4) = -1;
        BL(0x809E3DDCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1964;
        R(4) = -1;
        BL(0x809E3DE8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1900;
        R(4) = -1;
        BL(0x809E3DF4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1868;
        R(4) = -1;
        BL(0x809E3E00u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1688;
            R(4) = -1;
            BL(0x809E3E14u, __dt__12TileRendererFv_800145F0);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30) + 1332;
                R(4) = -1;
                BL(0x809E3E28u, hle___dt__9dBg_ctr_cFv);
                R(3) = R(30);
                R(4) = 0;
                BL(0x809E3E34u, hle___dt__5dEn_cFv);
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809E3E44u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809E3E60: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ec5_sinit(GM_CTX) {
    I2_FN(0x809E3E60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 608;
    NV_R(28, EC5_PROFILE);
    R(3) = R(28) + 1600;
    NV_R(26, gm_u32(R(28) + 1600));
    R(6) = R(28) + 1612;
    R(5) = R(28) + 1624;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, EC5_BSS_3638);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 2176;
    R(10) = gm_u32(R(28) + 1612);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1624);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 548, R(26));
    gm_set_u32(sp + 552, R(12));
    gm_set_u32(sp + 556, R(11));
    gm_set_u32(sp + 560, R(10));
    gm_set_u32(sp + 564, R(9));
    gm_set_u32(sp + 568, R(8));
    gm_set_u32(sp + 572, R(7));
    gm_set_u32(sp + 576, R(6));
    gm_set_u32(sp + 580, R(0));
    BL(0x809E3EE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(26, gm_u32(sp + 572));
    NV_R(31, EC5_DATA_2608);
    R(12) = gm_u32(sp + 576);
    NV_R(30, 0x809E0000u);
    R(11) = gm_u32(sp + 580);
    R(4) = R(30) + 19104;
    R(10) = gm_u32(sp + 560);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(R(29) + 16, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E3F4Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 1636;
    R(6) = R(28) + 1648;
    R(5) = R(28) + 1660;
    NV_R(26, gm_u32(R(28) + 1636));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2204;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 1648);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1660);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 512, R(26));
    gm_set_u32(sp + 516, R(12));
    gm_set_u32(sp + 520, R(11));
    gm_set_u32(sp + 524, R(10));
    gm_set_u32(sp + 528, R(9));
    gm_set_u32(sp + 532, R(8));
    gm_set_u32(sp + 536, R(7));
    gm_set_u32(sp + 540, R(6));
    gm_set_u32(sp + 544, R(0));
    BL(0x809E3FACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(26, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 544);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(R(29) + 80, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E4008u, __register_global_object_809A2E40);
    R(3) = R(28) + 1672;
    R(6) = R(28) + 1684;
    R(5) = R(28) + 1696;
    NV_R(26, gm_u32(R(28) + 1672));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2236;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 1684);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1696);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 476, R(26));
    gm_set_u32(sp + 480, R(12));
    gm_set_u32(sp + 484, R(11));
    gm_set_u32(sp + 488, R(10));
    gm_set_u32(sp + 492, R(9));
    gm_set_u32(sp + 496, R(8));
    gm_set_u32(sp + 500, R(7));
    gm_set_u32(sp + 504, R(6));
    gm_set_u32(sp + 508, R(0));
    BL(0x809E4068u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(26, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 508);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(29) + 144, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E40C4u, __register_global_object_809A2E40);
    R(3) = R(28) + 1708;
    R(6) = R(28) + 1720;
    R(5) = R(28) + 1732;
    NV_R(26, gm_u32(R(28) + 1708));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2264;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 1720);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1732);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 440, R(26));
    gm_set_u32(sp + 444, R(12));
    gm_set_u32(sp + 448, R(11));
    gm_set_u32(sp + 452, R(10));
    gm_set_u32(sp + 456, R(9));
    gm_set_u32(sp + 460, R(8));
    gm_set_u32(sp + 464, R(7));
    gm_set_u32(sp + 468, R(6));
    gm_set_u32(sp + 472, R(0));
    BL(0x809E4124u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(26, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 472);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(29) + 208, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E4180u, __register_global_object_809A2E40);
    R(3) = R(28) + 1744;
    R(6) = R(28) + 1756;
    R(5) = R(28) + 1768;
    NV_R(26, gm_u32(R(28) + 1744));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2292;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 1756);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1768);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 404, R(26));
    gm_set_u32(sp + 408, R(12));
    gm_set_u32(sp + 412, R(11));
    gm_set_u32(sp + 416, R(10));
    gm_set_u32(sp + 420, R(9));
    gm_set_u32(sp + 424, R(8));
    gm_set_u32(sp + 428, R(7));
    gm_set_u32(sp + 432, R(6));
    gm_set_u32(sp + 436, R(0));
    BL(0x809E41E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(26, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 436);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(29) + 272, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E423Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 1780;
    R(6) = R(28) + 1792;
    R(5) = R(28) + 1804;
    NV_R(26, gm_u32(R(28) + 1780));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2324;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 1792);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1804);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 368, R(26));
    gm_set_u32(sp + 372, R(12));
    gm_set_u32(sp + 376, R(11));
    gm_set_u32(sp + 380, R(10));
    gm_set_u32(sp + 384, R(9));
    gm_set_u32(sp + 388, R(8));
    gm_set_u32(sp + 392, R(7));
    gm_set_u32(sp + 396, R(6));
    gm_set_u32(sp + 400, R(0));
    BL(0x809E429Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(26, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 400);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(29) + 336, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E42F8u, __register_global_object_809A2E40);
    R(3) = R(28) + 1816;
    R(6) = R(28) + 1828;
    R(5) = R(28) + 1840;
    NV_R(26, gm_u32(R(28) + 1816));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2352;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 1828);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1840);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 332, R(26));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x809E4358u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(26, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 364);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(29) + 400, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E43B4u, __register_global_object_809A2E40);
    R(3) = R(28) + 1852;
    R(6) = R(28) + 1864;
    R(5) = R(28) + 1876;
    NV_R(26, gm_u32(R(28) + 1852));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2388;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 1864);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1876);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 296, R(26));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x809E4414u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(26, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 328);
    R(5) = R(29) + 448;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(29) + 464, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E4470u, __register_global_object_809A2E40);
    R(3) = R(28) + 1888;
    R(6) = R(28) + 1900;
    R(5) = R(28) + 1912;
    NV_R(26, gm_u32(R(28) + 1888));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 528;
    R(10) = gm_u32(R(28) + 1900);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1912);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 260, R(26));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x809E44D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 528;
    NV_R(26, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 512;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(29) + 528, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E452Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 1924;
    R(6) = R(28) + 1936;
    R(5) = R(28) + 1948;
    NV_R(26, gm_u32(R(28) + 1924));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2452;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 592;
    R(10) = gm_u32(R(28) + 1936);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1948);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 224, R(26));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x809E458Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 592;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 576;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(29) + 592, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E45E8u, __register_global_object_809A2E40);
    R(3) = R(28) + 1960;
    R(6) = R(28) + 1972;
    R(5) = R(28) + 1984;
    NV_R(26, gm_u32(R(28) + 1960));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2484;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 656;
    R(10) = gm_u32(R(28) + 1972);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1984);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x809E4648u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 656;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 640;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(29) + 656, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E46A4u, __register_global_object_809A2E40);
    R(3) = R(28) + 1996;
    R(6) = R(28) + 2008;
    R(5) = R(28) + 2020;
    NV_R(26, gm_u32(R(28) + 1996));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2516;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 720;
    R(10) = gm_u32(R(28) + 2008);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2020);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x809E4704u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 720;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 704;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(29) + 720, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E4760u, __register_global_object_809A2E40);
    R(3) = R(28) + 2032;
    R(6) = R(28) + 2044;
    R(5) = R(28) + 2056;
    NV_R(26, gm_u32(R(28) + 2032));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2552;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 784;
    R(10) = gm_u32(R(28) + 2044);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2056);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x809E47C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 784;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 768;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 784, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E481Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 2068;
    R(6) = R(28) + 2080;
    R(5) = R(28) + 2092;
    NV_R(26, gm_u32(R(28) + 2068));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2584;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 848;
    R(10) = gm_u32(R(28) + 2080);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2092);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x809E487Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 848;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) + 19104;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 832;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 848, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E48D8u, __register_global_object_809A2E40);
    R(5) = R(28) + 2104;
    R(4) = R(28) + 2116;
    R(3) = R(28) + 2128;
    R(11) = gm_u32(R(28) + 2104);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 2612);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2116);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2128);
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
    BL(0x809E4934u, hle_fn_3_41DA0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 908;
    BL(0x809E4944u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 908;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EC5_DATA_25D4);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x809E0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) + 19200;
    R(8) = gm_u32(sp + 64);
    R(5) = R(29) + 896;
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
    gm_set_u32(R(29) + 908, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x809E49B0u, __register_global_object_809A2E40);
    R(5) = R(28) + 2140;
    R(4) = R(28) + 2152;
    R(3) = R(28) + 2164;
    R(11) = gm_u32(R(28) + 2140);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 2640);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2152);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2164);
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
    BL(0x809E4A0Cu, hle_fn_3_41D90);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = R(29) + 972;
    BL(0x809E4A1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 972;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 19200;
    R(11) = gm_u32(sp + 40);
    R(5) = R(29) + 960;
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
    gm_set_u32(R(29) + 972, R(30));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809E4A7Cu, __register_global_object_809A2E40);
    R(11) = sp + 608;
}

/* 0x809E4B60: not read further (by use): no calls */
static void ec5_e4b60(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEGOAL;
}

/* 0x809E4B70: not read further (by use): no calls */
static void ec5_e4b70(GM_CTX) {
    R(3) = D_80358104;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void e4_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=en04) */
GM_HLE_INT (fn_3_2D1E0, A(0), EB_SIZE) { eb_build(GM_PASS); }
GM_HLE_INT (fn_3_2D230, A(0), EB_SIZE) { eb_create(GM_PASS); }
GM_HLE_INT (fn_3_2D260, A(0), EB_SIZE) { eb_execute(GM_PASS); }
GM_HLE_INT (fn_3_2D270, A(0), EB_SIZE) { eb_draw(GM_PASS); }
GM_HLE_VOID(fn_3_2D280, A(0), EB_SIZE) { eb_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_2D290, A(0), EB_SIZE) { eb_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_2D2A0, A(0), EB_SIZE) { eb_dtor(GM_PASS); }
GM_HLE_INT (fn_3_2D300, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_VOID(fn_3_2D360, A(0), EN_SIZE) { en_block_hit_init(GM_PASS); }
GM_HLE_VOID(fn_3_2D370, A(0), EN_SIZE) { en_d0140(GM_PASS); }
GM_HLE_INT (fn_3_2D390, A(0), EN_SIZE) { en_create(GM_PASS); }
GM_HLE_INT (fn_3_2D570, A(0), EN_SIZE) { en_execute(GM_PASS); }
GM_HLE_INT (fn_3_2D600, A(0), EN_SIZE) { en_draw(GM_PASS); }
GM_HLE_INT (fn_3_2D610, A(0), EN_SIZE) { en_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_2D650, A(0), EN_SIZE) { en_dtor(GM_PASS); }
GM_HLE_INT (fn_3_2D6C0, A(0), ENB_SIZE) { enb_build(GM_PASS); }
GM_HLE_INT (fn_3_2D810, A(0), ENB_SIZE) { enb_mvtF2E8_dtor(GM_PASS); }
GM_HLE_INT (fn_3_2D850, A(0), ENB_SIZE) { enb_d0620(GM_PASS); }
GM_HLE_INT (fn_3_2D8C0, A(0), ENB_SIZE) { enb_d0690(GM_PASS); }
GM_HLE_INT (fn_3_2D930, A(0), ENB_SIZE) { enb_create(GM_PASS); }
GM_HLE_INT (fn_3_2DA10, A(0), ENB_SIZE) { enb_execute(GM_PASS); }
GM_HLE_INT (fn_3_2DA80, A(0), ENB_SIZE) { enb_draw(GM_PASS); }
GM_HLE_INT (fn_3_2DB00, A(0), ENB_SIZE) { enb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_2DB10, A(0), ENB_SIZE) { enb_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_2DB38, A(0), ENB_SIZE) { enb_noop_d0908(GM_PASS); }
GM_HLE_VOID(fn_3_2DB40, A(0), ENB_SIZE) { enb_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_2DB68, A(0), ENB_SIZE) { enb_noop_d0938(GM_PASS); }
GM_HLE_INT (fn_3_2DB70, A(0), ENB_SIZE) { enb_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_2DBA0, A(0), ENB_SIZE) { enb_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_2DBD0, A(0), ENB_SIZE) { enb_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_2DCD0, A(0), ENB_SIZE) { enb_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_2DD50, A(0), ENB_SIZE) { enb_hitCallback_Star(GM_PASS); }
GM_HLE_VOID(fn_3_2DEF0, A(0), ENB_SIZE) { enb_createModel_cc0(GM_PASS); }
GM_HLE_VOID(fn_3_2E2A0, A(0), ENB_SIZE) { enb_mvtF2E8_C(GM_PASS); }
GM_HLE_VOID(fn_3_2E360, A(0), ENB_SIZE) { enb_d1130(GM_PASS); }
GM_HLE_VOID(fn_3_2E620, A(0), ENB_SIZE) { enb_d13f0(GM_PASS); }
GM_HLE_VOID(fn_3_2E6F0, A(0), ENB_SIZE) { enb_calcModel_14c0(GM_PASS); }
GM_HLE_VOID(fn_3_2E800, A(0), ENB_SIZE) { enb_d15d0(GM_PASS); }
GM_HLE_VOID(fn_3_2E880, A(0), ENB_SIZE) { enb_d1650(GM_PASS); }
GM_HLE_VOID(fn_3_2E970, A(0), ENB_SIZE) { enb_d1740(GM_PASS); }
GM_HLE_INT (fn_3_2EA50, A(0), ENB_SIZE) { enb_d1820(GM_PASS); }
GM_HLE_VOID(fn_3_2EB10, A(0), ENB_SIZE) { enb_effect_18e0(GM_PASS); }
GM_HLE_VOID(fn_3_2ECF0, A(0), ENB_SIZE) { enb_d1ac0(GM_PASS); }
GM_HLE_VOID(fn_3_2ED80, A(0), ENB_SIZE) { enb_d1b50(GM_PASS); }
GM_HLE_VOID(fn_3_2EE30, A(0), ENB_SIZE) { enb_initializeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_3_2EE70, A(0), ENB_SIZE) { enb_finalizeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_3_2EE80, A(0), ENB_SIZE) { enb_executeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_3_2F080, A(0), ENB_SIZE) { enb_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_2F0E0, A(0), ENB_SIZE) { enb_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_2F0F0, A(0), ENB_SIZE) { enb_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_2F1B0, A(0), ENB_SIZE) { enb_initializeState_DieBigFall(GM_PASS); }
GM_HLE_VOID(fn_3_2F1C0, A(0), ENB_SIZE) { enb_finalizeState_DieBigFall(GM_PASS); }
GM_HLE_VOID(fn_3_2F1D0, A(0), ENB_SIZE) { enb_executeState_DieBigFall(GM_PASS); }
GM_HLE_INT (fn_3_2F1E0, A(0), ENB_SIZE) { enb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_2F2D0, A(0), ENB_SIZE) { enb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_2F640, A(0), ENB_SIZE) { enb_d2410(GM_PASS); }
GM_HLE_INT (fn_3_2F650, A(0), ENB_SIZE) { enb_d2420(GM_PASS); }
GM_HLE_INT (fn_3_2F940, A(0), EBC_SIZE) { ebc_build(GM_PASS); }
GM_HLE_INT (fn_3_2FA80, A(0), EBC_SIZE) { ebc_m3d_scnLeaf_dtor_2850(GM_PASS); }
GM_HLE_INT (fn_3_2FAE0, A(0), EBC_SIZE) { ebc_m3d_scnLeaf_dtor_28b0(GM_PASS); }
GM_HLE_VOID(fn_3_2FB40, A(0), EBC_SIZE) { ebc_noop_d2910(GM_PASS); }
GM_HLE_VOID(fn_3_2FB50, A(0), EBC_SIZE) { ebc_d2920(GM_PASS); }
GM_HLE_VOID(fn_3_2FB60, A(0), EBC_SIZE) { ebc_noop_d2930(GM_PASS); }
GM_HLE_INT (fn_3_2FB70, A(0), EBC_SIZE) { ebc_m3d_scnLeaf_dtor_2940(GM_PASS); }
GM_HLE_INT (fn_3_2FC50, A(0), EBC_SIZE) { ebc_create(GM_PASS); }
GM_HLE_VOID(fn_3_2FDB0, A(0), EBC_SIZE) { ebc_execute(GM_PASS); }
GM_HLE_INT (fn_3_30BC0, A(0), EBC_SIZE) { ebc_draw(GM_PASS); }
GM_HLE_INT (fn_3_30BF0, A(0), EBC_SIZE) { ebc_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_30C40, A(0), EBC_SIZE) { ebc_m3d_scnLeaf_getType_3a10(GM_PASS); }
GM_HLE_INT (fn_3_30C50, A(0), EBC_SIZE) { ebc_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_30D70, A(0), EBC_SIZE) { ebc_thunk_d3b40(GM_PASS); }
GM_HLE_VOID(fn_3_30D80, A(0), EBC_SIZE) { ebc_thunk_d3b50(GM_PASS); }
GM_HLE_VOID(fn_3_30D90, A(0), EBC_SIZE) { ebc_noop_d3b60(GM_PASS); }
GM_HLE_VOID(fn_3_30DA0, A(0), EBC_SIZE) { ebc_noop_d3b70(GM_PASS); }
GM_HLE_INT (fn_3_30DB0, A(0), ECB_SIZE) { ecb_build(GM_PASS); }
GM_HLE_INT (fn_3_30E20, A(0), ECB_SIZE) { ecb_create(GM_PASS); }
GM_HLE_INT (fn_3_31000, A(0), ECB_SIZE) { ecb_execute(GM_PASS); }
GM_HLE_INT (fn_3_31060, A(0), ECB_SIZE) { ecb_draw(GM_PASS); }
GM_HLE_INT (fn_3_31090, A(0), ECB_SIZE) { ecb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_310A0, A(0), ECB_SIZE) { ecb_calcModel_3e70(GM_PASS); }
GM_HLE_VOID(fn_3_31180, A(0), ECB_SIZE) { ecb_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_312C0, A(0), ECB_SIZE) { ecb_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_312D0, A(0), ECB_SIZE) { ecb_createModel_40a0(GM_PASS); }
GM_HLE_VOID(fn_3_31380, A(0), ECB_SIZE) { ecb_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_313F0, A(0), ECB_SIZE) { ecb_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_31400, A(0), ECB_SIZE) { e4_selftest(GM_PASS); ecb_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_3_31520, A(0), ECB_SIZE) { ecb_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_31550, A(0), ECB_SIZE) { ecb_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_31580, A(0), ECB_SIZE) { ecb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_31600, A(0), ECB_SIZE) { ecb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_31890, A(0), EC_SIZE) { ec_build(GM_PASS); }
GM_HLE_VOID(fn_3_31930, A(0), EC_SIZE) { ec_createModel_4700(GM_PASS); }
GM_HLE_VOID(fn_3_319F0, A(0), EC_SIZE) { ec_setAnim_47c0(GM_PASS); }
GM_HLE_VOID(fn_3_31A70, A(0), EC_SIZE) { ec_d4840(GM_PASS); }
GM_HLE_VOID(fn_3_31AC0, A(0), EC_SIZE) { ec_d4890(GM_PASS); }
GM_HLE_VOID(fn_3_31B10, A(0), EC_SIZE) { ec_d48e0(GM_PASS); }
GM_HLE_VOID(fn_3_31B50, A(0), EC_SIZE) { ec_d4920(GM_PASS); }
GM_HLE_VOID(fn_3_31B90, A(0), EC_SIZE) { ec_d4960(GM_PASS); }
GM_HLE_VOID(fn_3_31BE0, A(0), EC_SIZE) { ec_noop_d49b0(GM_PASS); }
GM_HLE_INT (fn_3_31BF0, A(0), EC_SIZE) { ec_ActorDrawCullCheck(GM_PASS); }
GM_HLE_INT (fn_3_31C00, A(0), EC_SIZE) { ec_d49d0(GM_PASS); }
GM_HLE_VOID(fn_3_31C10, A(0), EC_SIZE) { ec_d49e0(GM_PASS); }
GM_HLE_VOID(fn_3_31C70, A(0), EC_SIZE) { ec_playSound_4a40(GM_PASS); }
GM_HLE_VOID(fn_3_31CC0, A(0), EC_SIZE) { ec_playSound_4a90(GM_PASS); }
GM_HLE_INT (fn_3_31D10, A(0), EC_SIZE) { ec_d4ae0(GM_PASS); }
GM_HLE_INT (fn_3_31D60, A(0), EC_SIZE) { ec_dtor(GM_PASS); }
GM_HLE_INT (fn_3_31DF0, A(0), ENCB_SIZE) { encb_build(GM_PASS); }
GM_HLE_INT (fn_3_31E90, A(0), ENCB_SIZE) { encb_create(GM_PASS); }
GM_HLE_VOID(fn_3_32050, A(0), ENCB_SIZE) { encb_execute(GM_PASS); }
GM_HLE_INT (fn_3_320C0, A(0), ENCB_SIZE) { encb_draw(GM_PASS); }
GM_HLE_INT (fn_3_32200, A(0), ENCB_SIZE) { encb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_32230, A(0), ENCB_SIZE) { encb_createModel_5000(GM_PASS); }
GM_HLE_VOID(fn_3_32380, A(0), ENCB_SIZE) { encb_d5150(GM_PASS); }
GM_HLE_VOID(fn_3_323F0, A(0), ENCB_SIZE) { encb_d51c0(GM_PASS); }
GM_HLE_INT (fn_3_32570, A(0), ENCB_SIZE) { encb_d5340(GM_PASS); }
GM_HLE_VOID(fn_3_32600, A(0), ENCB_SIZE) { encb_d53d0(GM_PASS); }
GM_HLE_VOID(fn_3_32660, A(0), ENCB_SIZE) { encb_d5430(GM_PASS); }
GM_HLE_VOID(fn_3_326A0, A(0), ENCB_SIZE) { encb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_326C0, A(0), ENCB_SIZE) { encb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_326D0, A(0), ENCB_SIZE) { encb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_327C0, A(0), ENCB_SIZE) { encb_initializeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_327D0, A(0), ENCB_SIZE) { encb_finalizeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_327E0, A(0), ENCB_SIZE) { encb_executeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_328A0, A(0), ENCB_SIZE) { encb_initializeState_ZoomUp(GM_PASS); }
GM_HLE_VOID(fn_3_328B0, A(0), ENCB_SIZE) { encb_finalizeState_ZoomUp(GM_PASS); }
GM_HLE_VOID(fn_3_328C0, A(0), ENCB_SIZE) { encb_executeState_ZoomUp(GM_PASS); }
GM_HLE_INT (fn_3_32990, A(0), ENCB_SIZE) { encb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_32A20, A(0), ENCB_SIZE) { encb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_32E20, A(0), ECA_SIZE) { eca_build(GM_PASS); }
GM_HLE_INT (fn_3_32F60, A(0), ECA_SIZE) { eca_create(GM_PASS); }
GM_HLE_VOID(fn_3_33140, A(0), ECA_SIZE) { eca_createModel_5f10(GM_PASS); }
GM_HLE_INT (fn_3_33260, A(0), ECA_SIZE) { eca_execute(GM_PASS); }
GM_HLE_INT (fn_3_33300, A(0), ECA_SIZE) { eca_draw(GM_PASS); }
GM_HLE_INT (fn_3_33370, A(0), ECA_SIZE) { eca_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_33380, A(0), ECA_SIZE) { eca_d6150(GM_PASS); }
GM_HLE_VOID(fn_3_333E0, A(0), ECA_SIZE) { eca_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_33540, A(0), ECA_SIZE) { eca_calcModel_6310(GM_PASS); }
GM_HLE_VOID(fn_3_336C0, A(0), ECA_SIZE) { eca_thunk_d6490(GM_PASS); }
GM_HLE_VOID(fn_3_336D0, A(0), ECA_SIZE) { eca_d64a0(GM_PASS); }
GM_HLE_VOID(fn_3_336F0, A(0), ECA_SIZE) { eca_d64c0(GM_PASS); }
GM_HLE_INT (fn_3_33710, A(0), ECA_SIZE) { eca_createIceActor(GM_PASS); }
GM_HLE_INT (fn_3_33830, A(0), ECA_SIZE) { eca_d6600(GM_PASS); }
GM_HLE_VOID(fn_3_33880, A(0), ECA_SIZE) { eca_d6650(GM_PASS); }
GM_HLE_VOID(fn_3_33900, A(0), ECA_SIZE) { eca_d66d0(GM_PASS); }
GM_HLE_VOID(fn_3_339C0, A(0), ECA_SIZE) { eca_setAnim_6790(GM_PASS); }
GM_HLE_VOID(fn_3_33A30, A(0), ECA_SIZE) { eca_initializeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_33AD0, A(0), ECA_SIZE) { eca_finalizeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_33AE0, A(0), ECA_SIZE) { eca_executeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_33B80, A(0), ECA_SIZE) { eca_initializeState_LrSwim(GM_PASS); }
GM_HLE_VOID(fn_3_33CC0, A(0), ECA_SIZE) { eca_finalizeState_LrSwim(GM_PASS); }
GM_HLE_VOID(fn_3_33CD0, A(0), ECA_SIZE) { eca_executeState_LrSwim(GM_PASS); }
GM_HLE_VOID(fn_3_33DC0, A(0), ECA_SIZE) { eca_initializeState_LrTurnSwim(GM_PASS); }
GM_HLE_VOID(fn_3_33DF0, A(0), ECA_SIZE) { eca_finalizeState_LrTurnSwim(GM_PASS); }
GM_HLE_VOID(fn_3_33E00, A(0), ECA_SIZE) { eca_executeState_LrTurnSwim(GM_PASS); }
GM_HLE_VOID(fn_3_33EA0, A(0), ECA_SIZE) { eca_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_33F00, A(0), ECA_SIZE) { eca_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_33F10, A(0), ECA_SIZE) { eca_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_33F80, A(0), ECA_SIZE) { eca_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_34070, A(0), ECA_SIZE) { eca_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_34080, A(0), ECA_SIZE) { eca_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_34150, A(0), ECA_SIZE) { eca_createModel_6f20(GM_PASS); }
GM_HLE_VOID(fn_3_342C0, A(0), ECA_SIZE) { eca_calcModel_7090(GM_PASS); }
GM_HLE_VOID(fn_3_34350, A(0), ECA_SIZE) { eca_setIceAnm(GM_PASS); }
GM_HLE_VOID(fn_3_343A0, A(0), ECA_SIZE) { eca_boyonBegin(GM_PASS); }
GM_HLE_INT (fn_3_343B0, A(0), ECA_SIZE) { eca_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_34480, A(0), ECA_SIZE) { eca_sinit(GM_PASS); }
GM_HLE_INT (fn_3_34950, A(0), ENC_SIZE) { enc_build(GM_PASS); }
GM_HLE_INT (fn_3_349E0, A(0), ENC_SIZE) { enc_create(GM_PASS); }
GM_HLE_VOID(fn_3_34B50, A(0), ENC_SIZE) { enc_createModel_7920(GM_PASS); }
GM_HLE_INT (fn_3_34C40, A(0), ENC_SIZE) { enc_execute(GM_PASS); }
GM_HLE_VOID(fn_3_34CD0, A(0), ENC_SIZE) { enc_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_34CE0, A(0), ENC_SIZE) { enc_calcModel_7ab0(GM_PASS); }
GM_HLE_INT (fn_3_34DE0, A(0), ENC_SIZE) { enc_draw(GM_PASS); }
GM_HLE_INT (fn_3_34E10, A(0), ENC_SIZE) { enc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_34E80, A(0), ENC_SIZE) { enc_setIceAnm(GM_PASS); }
GM_HLE_INT (fn_3_34E90, A(0), ENC_SIZE) { enc_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_34FF0, A(0), ENC_SIZE) { enc_d7dc0(GM_PASS); }
GM_HLE_VOID(fn_3_35080, A(0), ENC_SIZE) { enc_d7e50(GM_PASS); }
GM_HLE_VOID(fn_3_35250, A(0), ENC_SIZE) { enc_YoshiFumiJumpSet(GM_PASS); }
GM_HLE_VOID(fn_3_35280, A(0), ENC_SIZE) { enc_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_35370, A(0), ENC_SIZE) { enc_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_35380, A(0), ENC_SIZE) { enc_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_353D0, A(0), ENC_SIZE) { enc_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_35420, A(0), ENC_SIZE) { enc_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_35430, A(0), ENC_SIZE) { enc_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_35480, A(0), ENC_SIZE) { enc_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_354A0, A(0), ENC_SIZE) { enc_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_354D0, A(0), ENC_SIZE) { enc_hitCallback_Screw(GM_PASS); }
GM_HLE_INT (fn_3_35500, A(0), ENC_SIZE) { enc_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_VOID(fn_3_35530, A(0), ENC_SIZE) { enc_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_35590, A(0), ENC_SIZE) { enc_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_355E0, A(0), ENC_SIZE) { enc_initializeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_355F0, A(0), ENC_SIZE) { enc_finalizeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_35600, A(0), ENC_SIZE) { enc_executeState_Ice(GM_PASS); }
GM_HLE_INT (fn_3_35640, A(0), ENC_SIZE) { enc_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_35650, A(0), ENC_SIZE) { enc_hitCallback_Spin(GM_PASS); }
GM_HLE_VOID(fn_3_35660, A(0), ENC_SIZE) { enc_YoshiFumiScoreSet(GM_PASS); }
GM_HLE_INT (fn_3_35670, A(0), ENC_SIZE) { enc_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_35770, A(0), ENC_SIZE) { enc_sinit(GM_PASS); }
GM_HLE_INT (fn_3_35AE0, A(0), ENC_SIZE) { enc_d88b0(GM_PASS); }
GM_HLE_INT (fn_3_35AF0, A(0), ENC_SIZE) { enc_d88c0(GM_PASS); }
GM_HLE_INT (fn_3_35DE0, A(0), EC2_SIZE) { ec2_build(GM_PASS); }
GM_HLE_INT (fn_3_35ED0, A(0), EC2_SIZE) { ec2_create(GM_PASS); }
GM_HLE_VOID(fn_3_35FE0, A(0), EC2_SIZE) { ec2_createModel_8db0(GM_PASS); }
GM_HLE_INT (fn_3_360D0, A(0), EC2_SIZE) { ec2_execute(GM_PASS); }
GM_HLE_VOID(fn_3_36120, A(0), EC2_SIZE) { ec2_calcModel_8ef0(GM_PASS); }
GM_HLE_INT (fn_3_36260, A(0), EC2_SIZE) { ec2_draw(GM_PASS); }
GM_HLE_VOID(fn_3_36290, A(0), EC2_SIZE) { ec2_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_3_362A0, A(0), EC2_SIZE) { ec2_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_36310, A(0), EC2_SIZE) { ec2_preDraw(GM_PASS); }
GM_HLE_VOID(fn_3_36360, A(0), EC2_SIZE) { ec2_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_364C0, A(0), EC2_SIZE) { ec2_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_36580, A(0), EC2_SIZE) { ec2_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_36610, A(0), EC2_SIZE) { ec2_d93e0(GM_PASS); }
GM_HLE_INT (fn_3_367C0, A(0), EC2_SIZE) { ec2_d9590(GM_PASS); }
GM_HLE_INT (fn_3_368C0, A(0), EC2_SIZE) { ec2_d9690(GM_PASS); }
GM_HLE_VOID(fn_3_36960, A(0), EC2_SIZE) { ec2_d9730(GM_PASS); }
GM_HLE_VOID(fn_3_36980, A(0), EC2_SIZE) { ec2_d9750(GM_PASS); }
GM_HLE_VOID(fn_3_36A00, A(0), EC2_SIZE) { ec2_initializeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_36A10, A(0), EC2_SIZE) { ec2_finalizeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_36A20, A(0), EC2_SIZE) { ec2_executeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_36AA0, A(0), EC2_SIZE) { ec2_initializeState_AppearReady(GM_PASS); }
GM_HLE_VOID(fn_3_36B10, A(0), EC2_SIZE) { ec2_finalizeState_AppearReady(GM_PASS); }
GM_HLE_VOID(fn_3_36B20, A(0), EC2_SIZE) { ec2_executeState_AppearReady(GM_PASS); }
GM_HLE_VOID(fn_3_36D80, A(0), EC2_SIZE) { ec2_initializeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_36E30, A(0), EC2_SIZE) { ec2_finalizeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_36E40, A(0), EC2_SIZE) { ec2_executeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_36ED0, A(0), EC2_SIZE) { ec2_initializeState_LandOn(GM_PASS); }
GM_HLE_VOID(fn_3_36FD0, A(0), EC2_SIZE) { ec2_finalizeState_LandOn(GM_PASS); }
GM_HLE_VOID(fn_3_36FE0, A(0), EC2_SIZE) { ec2_executeState_LandOn(GM_PASS); }
GM_HLE_VOID(fn_3_37110, A(0), EC2_SIZE) { ec2_initializeState_Run(GM_PASS); }
GM_HLE_VOID(fn_3_371A0, A(0), EC2_SIZE) { ec2_finalizeState_Run(GM_PASS); }
GM_HLE_VOID(fn_3_371B0, A(0), EC2_SIZE) { ec2_executeState_Run(GM_PASS); }
GM_HLE_VOID(fn_3_37370, A(0), EC2_SIZE) { ec2_initializeState_Crash(GM_PASS); }
GM_HLE_VOID(fn_3_37460, A(0), EC2_SIZE) { ec2_finalizeState_Crash(GM_PASS); }
GM_HLE_VOID(fn_3_37470, A(0), EC2_SIZE) { ec2_executeState_Crash(GM_PASS); }
GM_HLE_VOID(fn_3_375A0, A(0), EC2_SIZE) { ec2_initializeState_CrashAfter(GM_PASS); }
GM_HLE_VOID(fn_3_37600, A(0), EC2_SIZE) { ec2_finalizeState_CrashAfter(GM_PASS); }
GM_HLE_VOID(fn_3_37610, A(0), EC2_SIZE) { ec2_executeState_CrashAfter(GM_PASS); }
GM_HLE_VOID(fn_3_37710, A(0), EC2_SIZE) { ec2_initializeState_SlipTurn(GM_PASS); }
GM_HLE_VOID(fn_3_37720, A(0), EC2_SIZE) { ec2_finalizeState_SlipTurn(GM_PASS); }
GM_HLE_VOID(fn_3_37740, A(0), EC2_SIZE) { ec2_executeState_SlipTurn(GM_PASS); }
GM_HLE_VOID(fn_3_37BC0, A(0), EC2_SIZE) { ec2_da990(GM_PASS); }
GM_HLE_INT (fn_3_37CF0, A(0), EC2_SIZE) { ec2_daac0(GM_PASS); }
GM_HLE_VOID(fn_3_37D60, A(0), EC2_SIZE) { ec2_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_37E00, A(0), EC2_SIZE) { ec2_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_37E10, A(0), EC2_SIZE) { ec2_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_37E60, A(0), EC2_SIZE) { ec2_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_37F00, A(0), EC2_SIZE) { ec2_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_37F10, A(0), EC2_SIZE) { ec2_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_37F60, A(0), EC2_SIZE) { ec2_dad30(GM_PASS); }
GM_HLE_INT (fn_3_37FD0, A(0), EC2_SIZE) { ec2_createIceActor(GM_PASS); }
GM_HLE_INT (fn_3_38150, A(0), EC2_SIZE) { ec2_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_381F0, A(0), EC2_SIZE) { ec2_setIceAnm(GM_PASS); }
GM_HLE_VOID(fn_3_38260, A(0), EC2_SIZE) { ec2_returnAnm_Ice(GM_PASS); }
GM_HLE_INT (fn_3_382D0, A(0), EC2_SIZE) { ec2_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_383D0, A(0), EC2_SIZE) { ec2_sinit(GM_PASS); }
GM_HLE_INT (fn_3_38C60, A(0), EC2_SIZE) { ec2_dba30(GM_PASS); }
GM_HLE_INT (fn_3_38C70, A(0), EC2_SIZE) { ec2_dba40(GM_PASS); }
GM_HLE_INT (fn_3_38F60, A(0), ECCB_SIZE) { eccb_build(GM_PASS); }
GM_HLE_INT (fn_3_39000, A(0), ECCB_SIZE) { eccb_create(GM_PASS); }
GM_HLE_VOID(fn_3_39130, A(0), ECCB_SIZE) { eccb_execute(GM_PASS); }
GM_HLE_INT (fn_3_391B0, A(0), ECCB_SIZE) { eccb_draw(GM_PASS); }
GM_HLE_INT (fn_3_392F0, A(0), ECCB_SIZE) { eccb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_39320, A(0), ECCB_SIZE) { eccb_createModel_c0f0(GM_PASS); }
GM_HLE_VOID(fn_3_39470, A(0), ECCB_SIZE) { eccb_dc240(GM_PASS); }
GM_HLE_VOID(fn_3_394B0, A(0), ECCB_SIZE) { eccb_dc280(GM_PASS); }
GM_HLE_VOID(fn_3_39510, A(0), ECCB_SIZE) { eccb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_39550, A(0), ECCB_SIZE) { eccb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_39560, A(0), ECCB_SIZE) { eccb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_396A0, A(0), ECCB_SIZE) { eccb_initializeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_396B0, A(0), ECCB_SIZE) { eccb_finalizeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_396C0, A(0), ECCB_SIZE) { eccb_executeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_397B0, A(0), ECCB_SIZE) { eccb_initializeState_ZoomUp(GM_PASS); }
GM_HLE_VOID(fn_3_397C0, A(0), ECCB_SIZE) { eccb_finalizeState_ZoomUp(GM_PASS); }
GM_HLE_VOID(fn_3_397D0, A(0), ECCB_SIZE) { eccb_executeState_ZoomUp(GM_PASS); }
GM_HLE_INT (fn_3_39860, A(0), ECCB_SIZE) { eccb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_398F0, A(0), ECCB_SIZE) { eccb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_39CF0, A(0), EC3_SIZE) { ec3_build(GM_PASS); }
GM_HLE_INT (fn_3_39E30, A(0), EC3_SIZE) { ec3_stateIf17D8_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_39F10, A(0), EC3_SIZE) { ec3_dcce0(GM_PASS); }
GM_HLE_VOID(fn_3_39FB0, A(0), EC3_SIZE) { ec3_dcd80(GM_PASS); }
GM_HLE_VOID(fn_3_3A010, A(0), EC3_SIZE) { ec3_create(GM_PASS); }
GM_HLE_VOID(fn_3_3A3B0, A(0), EC3_SIZE) { ec3_dd180(GM_PASS); }
GM_HLE_VOID(Cloud_death_execute, A(0), EC3_SIZE) { ec3_ddbc0(GM_PASS); }
GM_HLE_VOID(fn_3_3BBA0, A(0), EC3_SIZE) { ec3_calcModel_e970(GM_PASS); }
GM_HLE_VOID(fn_3_3C3B0, A(0), EC3_SIZE) { ec3_calcModel_f180(GM_PASS); }
GM_HLE_INT (fn_3_3C8A0, A(0), EC3_SIZE) { ec3_execute(GM_PASS); }
GM_HLE_VOID(fn_3_3C908, A(0), EC3_SIZE) { ec3_noop_df6d8(GM_PASS); }
GM_HLE_INT (fn_3_3C910, A(0), EC3_SIZE) { ec3_draw(GM_PASS); }
GM_HLE_INT (fn_3_3C940, A(0), EC3_SIZE) { ec3_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_3C990, A(0), EC3_SIZE) { ec3_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_3CAB0, A(0), EC3_SIZE) { ec3_thunk_df880(GM_PASS); }
GM_HLE_VOID(fn_3_3CAC0, A(0), EC3_SIZE) { ec3_thunk_df890(GM_PASS); }
GM_HLE_INT (fn_3_3CAD0, A(0), EC4_SIZE) { ec4_build(GM_PASS); }
GM_HLE_INT (fn_3_3CC00, A(0), EC4_SIZE) { ec4_stateIf1B08_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_3CCE0, A(0), EC4_SIZE) { ec4_dfab0(GM_PASS); }
GM_HLE_VOID(fn_3_3CD80, A(0), EC4_SIZE) { ec4_dfb50(GM_PASS); }
GM_HLE_INT (fn_3_3CDE0, A(0), EC4_SIZE) { ec4_create(GM_PASS); }
GM_HLE_VOID(Cloud_execute, A(0), EC4_SIZE) { ec4_dfd80(GM_PASS); }
GM_HLE_VOID(fn_3_3DA60, A(0), EC4_SIZE) { ec4_execute(GM_PASS); }
GM_HLE_INT (fn_3_3DA70, A(0), EC4_SIZE) { ec4_draw(GM_PASS); }
GM_HLE_INT (fn_3_3DAA0, A(0), EC4_SIZE) { ec4_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_3DAF0, A(0), EC4_SIZE) { ec4_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_3DC10, A(0), EC4_SIZE) { ec4_thunk_e09e0(GM_PASS); }
GM_HLE_VOID(fn_3_3DC20, A(0), EC4_SIZE) { ec4_thunk_e09f0(GM_PASS); }
GM_HLE_INT (fn_3_3DC30, A(0), EC5_SIZE) { ec5_build(GM_PASS); }
GM_HLE_VOID(fn_3_3DDA0, A(0), EC5_SIZE) { ec5_e0b70(GM_PASS); }
GM_HLE_VOID(fn_3_3DDB0, A(0), EC5_SIZE) { ec5_create(GM_PASS); }
GM_HLE_VOID(fn_3_3E930, A(0), EC5_SIZE) { ec5_execute(GM_PASS); }
GM_HLE_INT (fn_3_3F190, A(0), EC5_SIZE) { ec5_draw(GM_PASS); }
GM_HLE_INT (fn_3_3F200, A(0), EC5_SIZE) { ec5_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_3F270, A(0), EC5_SIZE) { ec5_e2040(GM_PASS); }
GM_HLE_INT (fn_3_3F360, A(0), EC5_SIZE) { ec5_e2130(GM_PASS); }
GM_HLE_INT (fn_3_3F440, A(0), EC5_SIZE) { ec5_setEatGlupDown(GM_PASS); }
GM_HLE_VOID(fn_3_3F4F0, A(0), EC5_SIZE) { ec5_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_3F530, A(0), EC5_SIZE) { ec5_noop_e2300(GM_PASS); }
GM_HLE_VOID(fn_3_3F540, A(0), EC5_SIZE) { ec5_e2310(GM_PASS); }
GM_HLE_VOID(fn_3_3F560, A(0), EC5_SIZE) { ec5_noop_e2330(GM_PASS); }
GM_HLE_VOID(fn_3_3F570, A(0), EC5_SIZE) { ec5_e2340(GM_PASS); }
GM_HLE_VOID(fn_3_3F5E0, A(0), EC5_SIZE) { ec5_e23b0(GM_PASS); }
GM_HLE_VOID(fn_3_3F5F0, A(0), EC5_SIZE) { ec5_noop_e23c0(GM_PASS); }
GM_HLE_VOID(fn_3_3F600, A(0), EC5_SIZE) { ec5_e23d0(GM_PASS); }
GM_HLE_VOID(fn_3_3F6B0, A(0), EC5_SIZE) { ec5_e2480(GM_PASS); }
GM_HLE_VOID(fn_3_3F750, A(0), EC5_SIZE) { ec5_e2520(GM_PASS); }
GM_HLE_VOID(fn_3_3F800, A(0), EC5_SIZE) { ec5_e25d0(GM_PASS); }
GM_HLE_VOID(fn_3_3F8B0, A(0), EC5_SIZE) { ec5_e2680(GM_PASS); }
GM_HLE_VOID(fn_3_3F940, A(0), EC5_SIZE) { ec5_e2710(GM_PASS); }
GM_HLE_INT (fn_3_3F9D0, A(0), EC5_SIZE) { ec5_e27a0(GM_PASS); }
GM_HLE_INT (fn_3_3FA40, A(0), EC5_SIZE) { ec5_e2810(GM_PASS); }
GM_HLE_VOID(fn_3_3FA70, A(0), EC5_SIZE) { ec5_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_3FA80, A(0), EC5_SIZE) { ec5_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_3FA90, A(0), EC5_SIZE) { ec5_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_3FB30, A(0), EC5_SIZE) { ec5_initializeState_WaitDown(GM_PASS); }
GM_HLE_VOID(fn_3_3FBC0, A(0), EC5_SIZE) { ec5_finalizeState_WaitDown(GM_PASS); }
GM_HLE_VOID(fn_3_3FBD0, A(0), EC5_SIZE) { ec5_executeState_WaitDown(GM_PASS); }
GM_HLE_VOID(fn_3_3FC80, A(0), EC5_SIZE) { ec5_initializeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_3FDC0, A(0), EC5_SIZE) { ec5_finalizeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_3FDD0, A(0), EC5_SIZE) { ec5_executeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_3FE40, A(0), EC5_SIZE) { ec5_initializeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_3FEF0, A(0), EC5_SIZE) { ec5_finalizeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_3FF00, A(0), EC5_SIZE) { ec5_executeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_400E0, A(0), EC5_SIZE) { ec5_initializeState_SwimDown(GM_PASS); }
GM_HLE_VOID(fn_3_40120, A(0), EC5_SIZE) { ec5_finalizeState_SwimDown(GM_PASS); }
GM_HLE_VOID(fn_3_40130, A(0), EC5_SIZE) { ec5_executeState_SwimDown(GM_PASS); }
GM_HLE_VOID(fn_3_401A0, A(0), EC5_SIZE) { ec5_initializeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_40290, A(0), EC5_SIZE) { ec5_finalizeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_402A0, A(0), EC5_SIZE) { ec5_executeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_40390, A(0), EC5_SIZE) { ec5_initializeState_FiveBlockWait(GM_PASS); }
GM_HLE_VOID(fn_3_403A0, A(0), EC5_SIZE) { ec5_finalizeState_FiveBlockWait(GM_PASS); }
GM_HLE_VOID(fn_3_403B0, A(0), EC5_SIZE) { ec5_executeState_FiveBlockWait(GM_PASS); }
GM_HLE_VOID(fn_3_40410, A(0), EC5_SIZE) { ec5_initializeState_FiveBlockMove(GM_PASS); }
GM_HLE_VOID(fn_3_40430, A(0), EC5_SIZE) { ec5_finalizeState_FiveBlockMove(GM_PASS); }
GM_HLE_VOID(fn_3_40440, A(0), EC5_SIZE) { ec5_executeState_FiveBlockMove(GM_PASS); }
GM_HLE_VOID(fn_3_404E0, A(0), EC5_SIZE) { ec5_initializeState_DemoUp(GM_PASS); }
GM_HLE_VOID(fn_3_40530, A(0), EC5_SIZE) { ec5_finalizeState_DemoUp(GM_PASS); }
GM_HLE_VOID(fn_3_40540, A(0), EC5_SIZE) { ec5_executeState_DemoUp(GM_PASS); }
GM_HLE_VOID(fn_3_40650, A(0), EC5_SIZE) { ec5_initializeState_EggBlock(GM_PASS); }
GM_HLE_VOID(fn_3_406D0, A(0), EC5_SIZE) { ec5_finalizeState_EggBlock(GM_PASS); }
GM_HLE_VOID(fn_3_406E0, A(0), EC5_SIZE) { ec5_executeState_EggBlock(GM_PASS); }
GM_HLE_VOID(fn_3_40790, A(0), EC5_SIZE) { ec5_initializeState_BlockJump(GM_PASS); }
GM_HLE_VOID(fn_3_408D0, A(0), EC5_SIZE) { ec5_finalizeState_BlockJump(GM_PASS); }
GM_HLE_VOID(fn_3_408E0, A(0), EC5_SIZE) { ec5_executeState_BlockJump(GM_PASS); }
GM_HLE_VOID(fn_3_40970, A(0), EC5_SIZE) { ec5_initializeState_BlockDownJump(GM_PASS); }
GM_HLE_VOID(fn_3_40AA0, A(0), EC5_SIZE) { ec5_finalizeState_BlockDownJump(GM_PASS); }
GM_HLE_VOID(fn_3_40AB0, A(0), EC5_SIZE) { ec5_executeState_BlockDownJump(GM_PASS); }
GM_HLE_VOID(fn_3_40B50, A(0), EC5_SIZE) { ec5_initializeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_40B60, A(0), EC5_SIZE) { ec5_finalizeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_40B70, A(0), EC5_SIZE) { ec5_executeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_40B80, A(0), EC5_SIZE) { ec5_initializeState_WaterStream(GM_PASS); }
GM_HLE_VOID(fn_3_40BA0, A(0), EC5_SIZE) { ec5_finalizeState_WaterStream(GM_PASS); }
GM_HLE_VOID(fn_3_40BB0, A(0), EC5_SIZE) { ec5_executeState_WaterStream(GM_PASS); }
GM_HLE_VOID(fn_3_40C80, A(0), EC5_SIZE) { ec5_initializeState_IceWait(GM_PASS); }
GM_HLE_VOID(fn_3_40C90, A(0), EC5_SIZE) { ec5_finalizeState_IceWait(GM_PASS); }
GM_HLE_VOID(fn_3_40CA0, A(0), EC5_SIZE) { ec5_executeState_IceWait(GM_PASS); }
GM_HLE_VOID(fn_3_40E10, A(0), EC5_SIZE) { ec5_initializeState_DieGoal(GM_PASS); }
GM_HLE_VOID(fn_3_40E20, A(0), EC5_SIZE) { ec5_finalizeState_DieGoal(GM_PASS); }
GM_HLE_VOID(fn_3_40E30, A(0), EC5_SIZE) { ec5_executeState_DieGoal(GM_PASS); }
GM_HLE_VOID(fn_3_40E40, A(0), EC5_SIZE) { ec5_e3c10(GM_PASS); }
GM_HLE_VOID(fn_3_40E50, A(0), EC5_SIZE) { ec5_e3c20(GM_PASS); }
GM_HLE_VOID(fn_3_40E90, A(0), EC5_SIZE) { ec5_thunk_e3c60(GM_PASS); }
GM_HLE_VOID(fn_3_40EA0, A(0), EC5_SIZE) { ec5_thunk_e3c70(GM_PASS); }
GM_HLE_VOID(fn_3_40EB0, A(0), EC5_SIZE) { ec5_e3c80(GM_PASS); }
GM_HLE_VOID(fn_3_40ED0, A(0), EC5_SIZE) { ec5_block_hit_init(GM_PASS); }
GM_HLE_INT (fn_3_40EE0, A(0), EC5_SIZE) { ec5_checkDispIn(GM_PASS); }
GM_HLE_INT (fn_3_40EF0, A(0), EC5_SIZE) { ec5_isQuakeDamage(GM_PASS); }
GM_HLE_VOID(fn_3_40F00, A(0), EC5_SIZE) { ec5_reviveCc(GM_PASS); }
GM_HLE_VOID(fn_3_40F10, A(0), EC5_SIZE) { ec5_removeCc(GM_PASS); }
GM_HLE_INT (fn_3_40F20, A(0), EC5_SIZE) { ec5_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_41090, A(0), EC5_SIZE) { ec5_sinit(GM_PASS); }
GM_HLE_INT (fn_3_41D90, A(0), EC5_SIZE) { ec5_e4b60(GM_PASS); }
GM_HLE_INT (fn_3_41DA0, A(0), EC5_SIZE) { ec5_e4b70(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en04)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_en-04.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define E4_SCRATCH          0x80380000u
#define E4_SCRATCH_LEN      0x2000
#define E4_S_PTR            (E4_SCRATCH + 0x1FF0)
#define E4_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E4_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E4_LOWMEM_LEN       0x20000
static const gm_test_t e4_tests[] = {
    GM_TEST(fn_3_2D260, 0, ""), GM_TEST(fn_3_2D270, 0, ""), GM_TEST(fn_3_2D280, 0, ""), GM_TEST(fn_3_2D290, 0, ""),
    GM_TEST(fn_3_2D360, 0, ""), GM_TEST(fn_3_2D600, 0, ""), GM_TEST(fn_3_2DB00, 0, ""), GM_TEST(fn_3_2DB38, 0, ""),
    GM_TEST(fn_3_2DB68, 0, ""), GM_TEST(fn_3_2EE70, 0, ""), GM_TEST(fn_3_2F0E0, 0, ""), GM_TEST(fn_3_2F1C0, 0, ""),
    GM_TEST(fn_3_2F640, 0, ""), GM_TEST(fn_3_2F650, 0, ""), GM_TEST(fn_3_2FB40, 0, ""), GM_TEST(fn_3_2FB50, 0, ""),
    GM_TEST(fn_3_2FB60, 0, ""), GM_TEST(fn_3_30C40, 0, ""), GM_TEST(fn_3_30D90, 0, ""), GM_TEST(fn_3_30DA0, 0, ""),
    GM_TEST(fn_3_31090, 0, ""), GM_TEST(fn_3_313F0, 0, ""), GM_TEST(fn_3_31BE0, 0, ""), GM_TEST(fn_3_31BF0, 0, ""),
    GM_TEST(fn_3_31C00, 0, ""), GM_TEST(fn_3_326C0, 0, ""), GM_TEST(fn_3_327C0, 0, "i"), GM_TEST(fn_3_327D0, 0, ""),
    GM_TEST(fn_3_328A0, 0, ""), GM_TEST(fn_3_328B0, 0, ""), GM_TEST(fn_3_33370, 0, ""), GM_TEST(fn_3_336F0, 0, ""),
    GM_TEST(fn_3_33AD0, 0, ""), GM_TEST(fn_3_33CC0, 0, ""), GM_TEST(fn_3_33DC0, 0, "ii"), GM_TEST(fn_3_33DF0, 0, ""),
    GM_TEST(fn_3_33F00, 0, ""), GM_TEST(fn_3_34070, 0, ""), GM_TEST(fn_3_343A0, 0, ""), GM_TEST(fn_3_35370, 0, ""),
    GM_TEST(fn_3_35640, 0, ""), GM_TEST(fn_3_35650, 0, ""), GM_TEST(fn_3_35660, 0, ""), GM_TEST(fn_3_35AE0, 0, ""),
    GM_TEST(fn_3_35AF0, 0, ""), GM_TEST(fn_3_36A00, 0, ""), GM_TEST(fn_3_36A10, 0, ""), GM_TEST(fn_3_36B10, 0, ""),
    GM_TEST(fn_3_36E30, 0, ""), GM_TEST(fn_3_36FD0, 0, ""), GM_TEST(fn_3_371A0, 0, ""), GM_TEST(fn_3_37460, 0, ""),
    GM_TEST(fn_3_37600, 0, ""), GM_TEST(fn_3_37710, 0, ""), GM_TEST(fn_3_37720, 0, "i"), GM_TEST(fn_3_38C60, 0, ""),
    GM_TEST(fn_3_38C70, 0, ""), GM_TEST(fn_3_39510, 0, "ii"), GM_TEST(fn_3_39550, 0, ""), GM_TEST(fn_3_396A0, 0, "i"),
    GM_TEST(fn_3_396B0, 0, ""), GM_TEST(fn_3_397B0, 0, ""), GM_TEST(fn_3_397C0, 0, ""), GM_TEST(fn_3_3C908, 0, ""),
    GM_TEST(fn_3_3DDA0, 0, ""), GM_TEST(fn_3_3F530, 0, ""), GM_TEST(fn_3_3F560, 0, ""), GM_TEST(fn_3_3F5F0, 0, ""),
    GM_TEST(fn_3_3FA70, 0, ""), GM_TEST(fn_3_3FA80, 0, ""), GM_TEST(fn_3_3FBC0, 0, ""), GM_TEST(fn_3_3FDC0, 0, ""),
    GM_TEST(fn_3_3FEF0, 0, ""), GM_TEST(fn_3_40120, 0, ""), GM_TEST(fn_3_40290, 0, ""), GM_TEST(fn_3_40390, 0, ""),
    GM_TEST(fn_3_403A0, 0, ""), GM_TEST(fn_3_40430, 0, ""), GM_TEST(fn_3_40530, 0, ""), GM_TEST(fn_3_406D0, 0, ""),
    GM_TEST(fn_3_408D0, 0, ""), GM_TEST(fn_3_40B60, 0, ""), GM_TEST(fn_3_40B70, 0, ""), GM_TEST(fn_3_40B80, 0, "i"),
    GM_TEST(fn_3_40BA0, 0, ""), GM_TEST(fn_3_40C80, 0, ""), GM_TEST(fn_3_40C90, 0, ""), GM_TEST(fn_3_40E40, 0, "i"),
    GM_TEST(fn_3_40ED0, 0, ""), GM_TEST(fn_3_40EE0, 0, ""), GM_TEST(fn_3_40EF0, 0, ""), GM_TEST(fn_3_40F00, 0, ""),
    GM_TEST(fn_3_40F10, 0, ""), GM_TEST(fn_3_41D90, 0, ""), GM_TEST(fn_3_41DA0, 0, ""),
};
static void e4_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E4_SCRATCH_LEN; a += 4)
        gm_set_u32(E4_SCRATCH + a, gm_rand() % 2 ? E4_SCRATCH + (gm_rand() % E4_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e4_arg(char k) {
    if (k == 'P') return E4_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void e4_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en04")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E4_SCRATCH, E4_SCRATCH_LEN, E4_LOWMEM, E4_LOWMEM_LEN };
    const gm_selftest_t t = { "en04", e4_tests, (int)(sizeof e4_tests / sizeof *e4_tests), 300, r, 2, e4_randomize, e4_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
