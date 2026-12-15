/* gm_en_05.c - d_enemiesNP's enemy units (linked 0x809E4E60-0x809F565F), the profiles built at
 * 0x809E4E60-0x809F4A60: daEnCoinAngle_c (EN_COIN_ANGLE), daEnCoinFloor_c (EN_COIN_FLOOR),
 * daEnCoinJugem_c (EN_COIN_JUGEM), daEnCoinJump_c (EN_COIN_JUMP), daEnCoinVolt_c (EN_COIN_VOLT),
 * daEnCoinWater_c (EN_COIN_WATER), daEnCoinWind_c (EN_COIN_WIND), daEnCrasher_c (EN_CRASHER),
 * daEnCrow_c (EN_CROW), daEnDokanFPakkunDown_c (EN_DOWN_DOKAN_FPAKKUN), daEnDokanFPakkunLeft_c
 * (EN_LEFT_DOKAN_FPAKKUN), daEnDokanFPakkunRight_c (EN_RIGHT_DOKAN_FPAKKUN), daEnDokanFPakkunUp_c
 * (EN_UP_DOKAN_FPAKKUN), daEnDokanPakkunDown_c (EN_DOWN_DOKAN_PAKKUN), daEnDokanPakkunLeft_c
 * (EN_LEFT_DOKAN_PAKKUN), daEnDokanPakkunRight_c (EN_RIGHT_DOKAN_PAKKUN), daEnDokanPakkunUp_c
 * (EN_UP_DOKAN_PAKKUN): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_en-05.md). Functions that were in gm_en_enemies.c (the module's transliteration) or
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

#define ECA_SIZE            2808        /* daEnCoinAngle_c */
#define ECF_SIZE            2328        /* daEnCoinFloor_c */
#define ECJ_SIZE            2560        /* daEnCoinJugem_c */
#define EN_SIZE             2280        /* daEnCoinJump_c */
#define ECV_SIZE            2792        /* daEnCoinVolt_c */
#define ECW_SIZE            2784        /* daEnCoinWater_c */
#define ENCW_SIZE           2792        /* daEnCoinWind_c */
#define EC_SIZE             1704        /* daEnCrasher_c */
#define ENC_SIZE            1816        /* daEnCrow_c */
#define EDDF_SIZE           1888        /* daEnDokanFPakkunDown_c */
#define ELDF_SIZE           1888        /* daEnDokanFPakkunLeft_c */
#define ERDF_SIZE           1888        /* daEnDokanFPakkunRight_c */
#define EUDF_SIZE           1888        /* daEnDokanFPakkunUp_c */
#define EDDP_SIZE           1768        /* daEnDokanPakkunDown_c */
#define ELDP_SIZE           1768        /* daEnDokanPakkunLeft_c */
#define ERDP_SIZE           1768        /* daEnDokanPakkunRight_c */
#define EUDP_SIZE           1768        /* daEnDokanPakkunUp_c */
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
#define AC_SPEED_F          268         /* dBaseActor_c: float mSpeedF (NSMBW-Decomp's member order) */
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_MAX_FALL_SPEED   280         /* dBaseActor_c: float mMaxFallSpeed (NSMBW-Decomp's member order) */
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define DAENBLOCKMAIN_C___VT 0x80301EA8u /* daEnBlockMain_c::__vt */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DEN_C_STATEID_DIEFALL 0x80357BF4u /* dEn_c::StateID_DieFall */
#define DEN_C_STATEID_DIEFUMI 0x80357BB4u /* dEn_c::StateID_DieFumi */
#define D_80302D78          0x80302D78u /* (by use) */
#define D_80303F48          0x80303F48u /* (by use) */
#define D_80304228          0x80304228u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80353930          0x80353930u /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80358084          0x80358084u /* (by use) */
#define D_803580C4          0x803580C4u /* (by use) */
#define D_80358B6C          0x80358B6Cu /* (by use) */
#define D_80358B78          0x80358B78u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A310          0x8042A310u /* (by use) */
#define D_8042BB18          0x8042BB18u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042C1A8          0x8042C1A8u /* (by use) */
#define D_809AE280          0x809AE280u /* (by use) */
#define D_809E2040          0x809E2040u /* (by use) */
#define D_809E7C60          0x809E7C60u /* (by use) */
#define D_809E8790          0x809E8790u /* (by use) */
#define D_809E93D0          0x809E93D0u /* (by use) */
#define D_809F0270          0x809F0270u /* (by use) */
#define D_809F0D90          0x809F0D90u /* (by use) */
#define D_809F1910          0x809F1910u /* (by use) */
#define D_809F25C0          0x809F25C0u /* (by use) */
#define D_809F3110          0x809F3110u /* (by use) */
#define D_809F3C10          0x809F3C10u /* (by use) */
#define D_809F4710          0x809F4710u /* (by use) */
#define D_809F5310          0x809F5310u /* (by use) */
#define ECA_BSS_3A38        0x80B13A38u /* (daEnCoinAngle_c's bss, by use) */
#define ECA_DATA_1BB4       0x80AE1BB4u /* (daEnCoinAngle_c's data, by use) */
#define ECA_DATA_2CD0       0x80AE2CD0u /* (daEnCoinAngle_c's data, by use) */
#define ECA_DATA_5DC0       0x80AD5DC0u /* (daEnCoinAngle_c's data, by use) */
#define ECA_DATA_D508       0x80ADD508u /* (daEnCoinAngle_c's data, by use) */
#define ECA_PROFILE         0x80AE2640u /* the profile EN_COIN_ANGLE (its build first) and the unit's data after it */
#define ECA_RO_F3A8         0x80ACF3A8u /* (daEnCoinAngle_c's rodata, by use) */
#define ECA_SID_SEARCHID    0x80B13A48u /* daEnCoinAngle_c StateID_SearchID (sFStateID_c, its static init) */
#define ECA_SID_WAITDOWN    0x80B13A88u /* daEnCoinAngle_c StateID_WaitDown (sFStateID_c, its static init) */
#define ECA_VTABLE          0x80AE264Cu /* daEnCoinAngle_c's vtable */
#define ECF_BSS_3AB8        0x80B13AB8u /* (daEnCoinFloor_c's bss, by use) */
#define ECF_DATA_339C       0x80AE339Cu /* (daEnCoinFloor_c's data, by use) */
#define ECF_DATA_5DC0       0x80AD5DC0u /* (daEnCoinFloor_c's data, by use) */
#define ECF_DATA_D508       0x80ADD508u /* (daEnCoinFloor_c's data, by use) */
#define ECF_PROFILE         0x80AE2D08u /* the profile EN_COIN_FLOOR (its build first) and the unit's data after it */
#define ECF_RO_F3D8         0x80ACF3D8u /* (daEnCoinFloor_c's rodata, by use) */
#define ECF_SID_ANGLEMOVE   0x80B13B08u /* daEnCoinFloor_c StateID_AngleMove (sFStateID_c, its static init) */
#define ECF_SID_FLOORSEARCH 0x80B13AC8u /* daEnCoinFloor_c StateID_FloorSearch (sFStateID_c, its static init) */
#define ECF_VTABLE          0x80AE2D14u /* daEnCoinFloor_c's vtable */
#define ECJ_BSS_3B38        0x80B13B38u /* (daEnCoinJugem_c's bss, by use) */
#define ECJ_DATA_33DC       0x80AE33DCu /* (daEnCoinJugem_c's data, by use) */
#define ECJ_DATA_3A68       0x80AE3A68u /* (daEnCoinJugem_c's data, by use) */
#define ECJ_DATA_5DC0       0x80AD5DC0u /* (daEnCoinJugem_c's data, by use) */
#define ECJ_DATA_D508       0x80ADD508u /* (daEnCoinJugem_c's data, by use) */
#define ECJ_PROFILE         0x80AE33D0u /* the profile EN_COIN_JUGEM (its build first) and the unit's data after it */
#define ECJ_SID_JUGEMHOLD   0x80B13B48u /* daEnCoinJugem_c StateID_JugemHold (sFStateID_c, its static init) */
#define ECJ_SID_JUGEMTHROW  0x80B13B88u /* daEnCoinJugem_c StateID_Jugemthrow (sFStateID_c, its static init) */
#define ECJ_VTABLE          0x80AE33E8u /* daEnCoinJugem_c's vtable */
#define ECV_BSS_3BF8        0x80B13BF8u /* (daEnCoinVolt_c's bss, by use) */
#define ECV_DATA_1BB4       0x80AE1BB4u /* (daEnCoinVolt_c's data, by use) */
#define ECV_DATA_4760       0x80AE4760u /* (daEnCoinVolt_c's data, by use) */
#define ECV_DATA_5DC0       0x80AD5DC0u /* (daEnCoinVolt_c's data, by use) */
#define ECV_DATA_D508       0x80ADD508u /* (daEnCoinVolt_c's data, by use) */
#define ECV_PROFILE         0x80AE4118u /* the profile EN_COIN_VOLT (its build first) and the unit's data after it */
#define ECV_RO_F460         0x80ACF460u /* (daEnCoinVolt_c's rodata, by use) */
#define ECV_SID_SEARCHID    0x80B13C08u /* daEnCoinVolt_c StateID_SearchID (sFStateID_c, its static init) */
#define ECV_VTABLE          0x80AE4124u /* daEnCoinVolt_c's vtable */
#define ECW_BSS_3C38        0x80B13C38u /* (daEnCoinWater_c's bss, by use) */
#define ECW_BSS_3C78        0x80B13C78u /* (daEnCoinWater_c's bss, by use) */
#define ECW_DATA_1BB4       0x80AE1BB4u /* (daEnCoinWater_c's data, by use) */
#define ECW_DATA_4DDC       0x80AE4DDCu /* (daEnCoinWater_c's data, by use) */
#define ECW_DATA_5DC0       0x80AD5DC0u /* (daEnCoinWater_c's data, by use) */
#define ECW_DATA_D508       0x80ADD508u /* (daEnCoinWater_c's data, by use) */
#define ECW_PROFILE         0x80AE4798u /* the profile EN_COIN_WATER (its build first) and the unit's data after it */
#define ECW_RO_F480         0x80ACF480u /* (daEnCoinWater_c's rodata, by use) */
#define ECW_SID_WAIT        0x80B13C48u /* daEnCoinWater_c StateID_Wait (sFStateID_c, its static init) */
#define ECW_VTABLE          0x80AE47A4u /* daEnCoinWater_c's vtable */
#define EC_BSS_3D18         0x80B13D18u /* (daEnCrasher_c's bss, by use) */
#define EC_BSS_3F58         0x80B13F58u /* (daEnCrasher_c's bss, by use) */
#define EC_BSS_3F7C         0x80B13F7Cu /* (daEnCrasher_c's bss, by use) */
#define EC_DATA_5530        0x80AE5530u /* (daEnCrasher_c's data, by use) */
#define EC_DATA_5A48        0x80AE5A48u /* (daEnCrasher_c's data, by use) */
#define EC_DATA_5A7C        0x80AE5A7Cu /* (daEnCrasher_c's data, by use) */
#define EC_DATA_5DC0        0x80AD5DC0u /* (daEnCrasher_c's data, by use) */
#define EC_PROFILE          0x80AE54D8u /* the profile EN_CRASHER (its build first) and the unit's data after it */
#define EC_RO_F500          0x80ACF500u /* (daEnCrasher_c's rodata, by use) */
#define EC_RO_F538          0x80ACF538u /* (daEnCrasher_c's rodata, by use) */
#define EC_RO_F548          0x80ACF548u /* (daEnCrasher_c's rodata, by use) */
#define EC_RO_F54C          0x80ACF54Cu /* (daEnCrasher_c's rodata, by use) */
#define EC_SID_ATTACKJUMP   0x80B13DE8u /* daEnCrasher_c StateID_AttackJump (sFStateID_c, its static init) */
#define EC_SID_ATTACKWALK   0x80B13E28u /* daEnCrasher_c StateID_AttackWalk (sFStateID_c, its static init) */
#define EC_SID_DAMEGE       0x80B13EA8u /* daEnCrasher_c StateID_Damege (sFStateID_c, its static init) */
#define EC_SID_TURN         0x80B13D68u /* daEnCrasher_c StateID_Turn (sFStateID_c, its static init) */
#define EC_SID_WALK         0x80B13D28u /* daEnCrasher_c StateID_Walk (sFStateID_c, its static init) */
#define EC_VTABLE           0x80AE5548u /* daEnCrasher_c's vtable */
#define EDDF_BSS_4180       0x80B14180u /* (daEnDokanFPakkunDown_c's bss, by use) */
#define EDDF_DATA_63AC      0x80AE63ACu /* (daEnDokanFPakkunDown_c's data, by use) */
#define EDDF_PROFILE        0x80AE6060u /* the profile EN_DOWN_DOKAN_FPAKKUN (its build first) and the unit's data after it */
#define EDDF_RO_F798        0x80ACF798u /* (daEnDokanFPakkunDown_c's rodata, by use) */
#define EDDF_VTABLE         0x80AE606Cu /* daEnDokanFPakkunDown_c's vtable */
#define EDDP_BSS_4280       0x80B14280u /* (daEnDokanPakkunDown_c's bss, by use) */
#define EDDP_DATA_5DC0      0x80AD5DC0u /* (daEnDokanPakkunDown_c's data, by use) */
#define EDDP_DATA_72A4      0x80AE72A4u /* (daEnDokanPakkunDown_c's data, by use) */
#define EDDP_PROFILE        0x80AE6F38u /* the profile EN_DOWN_DOKAN_PAKKUN (its build first) and the unit's data after it */
#define EDDP_RO_F888        0x80ACF888u /* (daEnDokanPakkunDown_c's rodata, by use) */
#define EDDP_VTABLE         0x80AE6F44u /* daEnDokanPakkunDown_c's vtable */
#define ELDF_BSS_41C0       0x80B141C0u /* (daEnDokanFPakkunLeft_c's bss, by use) */
#define ELDF_DATA_6764      0x80AE6764u /* (daEnDokanFPakkunLeft_c's data, by use) */
#define ELDF_PROFILE        0x80AE6418u /* the profile EN_LEFT_DOKAN_FPAKKUN (its build first) and the unit's data after it */
#define ELDF_RO_F7D0        0x80ACF7D0u /* (daEnDokanFPakkunLeft_c's rodata, by use) */
#define ELDF_VTABLE         0x80AE6424u /* daEnDokanFPakkunLeft_c's vtable */
#define ELDP_BSS_42C0       0x80B142C0u /* (daEnDokanPakkunLeft_c's bss, by use) */
#define ELDP_DATA_5DC0      0x80AD5DC0u /* (daEnDokanPakkunLeft_c's data, by use) */
#define ELDP_DATA_767C      0x80AE767Cu /* (daEnDokanPakkunLeft_c's data, by use) */
#define ELDP_PROFILE        0x80AE7310u /* the profile EN_LEFT_DOKAN_PAKKUN (its build first) and the unit's data after it */
#define ELDP_RO_F8B8        0x80ACF8B8u /* (daEnDokanPakkunLeft_c's rodata, by use) */
#define ELDP_VTABLE         0x80AE731Cu /* daEnDokanPakkunLeft_c's vtable */
#define ENCW_BSS_3C98       0x80B13C98u /* (daEnCoinWind_c's bss, by use) */
#define ENCW_DATA_1BB4      0x80AE1BB4u /* (daEnCoinWind_c's data, by use) */
#define ENCW_DATA_54A0      0x80AE54A0u /* (daEnCoinWind_c's data, by use) */
#define ENCW_DATA_5DC0      0x80AD5DC0u /* (daEnCoinWind_c's data, by use) */
#define ENCW_DATA_D508      0x80ADD508u /* (daEnCoinWind_c's data, by use) */
#define ENCW_PROFILE        0x80AE4E10u /* the profile EN_COIN_WIND (its build first) and the unit's data after it */
#define ENCW_RO_F4B0        0x80ACF4B0u /* (daEnCoinWind_c's rodata, by use) */
#define ENCW_SID_POWDOWN    0x80B13CE8u /* daEnCoinWind_c StateID_PowDown (sFStateID_c, its static init) */
#define ENCW_SID_WINDMOVE   0x80B13CA8u /* daEnCoinWind_c StateID_WindMove (sFStateID_c, its static init) */
#define ENCW_VTABLE         0x80AE4E1Cu /* daEnCoinWind_c's vtable */
#define ENC_BSS_3F80        0x80B13F80u /* (daEnCrow_c's bss, by use) */
#define ENC_DATA_5AE8       0x80AE5AE8u /* (daEnCrow_c's data, by use) */
#define ENC_DATA_5B08       0x80AE5B08u /* (daEnCrow_c's data, by use) */
#define ENC_DATA_5B0C       0x80AE5B0Cu /* (daEnCrow_c's data, by use) */
#define ENC_DATA_5B38       0x80AE5B38u /* (daEnCrow_c's data, by use) */
#define ENC_DATA_5B40       0x80AE5B40u /* (daEnCrow_c's data, by use) */
#define ENC_DATA_5B48       0x80AE5B48u /* (daEnCrow_c's data, by use) */
#define ENC_DATA_5DC0       0x80AD5DC0u /* (daEnCrow_c's data, by use) */
#define ENC_DATA_5FE8       0x80AE5FE8u /* (daEnCrow_c's data, by use) */
#define ENC_DATA_601C       0x80AE601Cu /* (daEnCrow_c's data, by use) */
#define ENC_DATA_6050       0x80AE6050u /* (daEnCrow_c's data, by use) */
#define ENC_PROFILE         0x80AE5AB0u /* the profile EN_CROW (its build first) and the unit's data after it */
#define ENC_RO_F690         0x80ACF690u /* (daEnCrow_c's rodata, by use) */
#define ENC_RO_F6C0         0x80ACF6C0u /* (daEnCrow_c's rodata, by use) */
#define ENC_RO_F6C8         0x80ACF6C8u /* (daEnCrow_c's rodata, by use) */
#define ENC_RO_F6D0         0x80ACF6D0u /* (daEnCrow_c's rodata, by use) */
#define ENC_SID_APPEAR      0x80B13F90u /* daEnCrow_c StateID_Appear (sFStateID_c, its static init) */
#define ENC_SID_ESCAPE      0x80B14050u /* daEnCrow_c StateID_Escape (sFStateID_c, its static init) */
#define ENC_SID_ESCAPE2     0x80B14090u /* daEnCrow_c StateID_Escape2 (sFStateID_c, its static init) */
#define ENC_SID_LOOP        0x80B13FD0u /* daEnCrow_c StateID_Loop (sFStateID_c, its static init) */
#define ENC_SID_SWOOP       0x80B14010u /* daEnCrow_c StateID_Swoop (sFStateID_c, its static init) */
#define ENC_VTABLE          0x80AE5B50u /* daEnCrow_c's vtable */
#define EN_BSS_3BB8         0x80B13BB8u /* (daEnCoinJump_c's bss, by use) */
#define EN_DATA_40E4        0x80AE40E4u /* (daEnCoinJump_c's data, by use) */
#define EN_DATA_5DC0        0x80AD5DC0u /* (daEnCoinJump_c's data, by use) */
#define EN_DATA_D508        0x80ADD508u /* (daEnCoinJump_c's data, by use) */
#define EN_PROFILE          0x80AE3AA0u /* the profile EN_COIN_JUMP (its build first) and the unit's data after it */
#define EN_RO_F410          0x80ACF410u /* (daEnCoinJump_c's rodata, by use) */
#define EN_SID_JUMP         0x80B13BC8u /* daEnCoinJump_c StateID_Jump (sFStateID_c, its static init) */
#define EN_VTABLE           0x80AE3AACu /* daEnCoinJump_c's vtable */
#define ERDF_BSS_4200       0x80B14200u /* (daEnDokanFPakkunRight_c's bss, by use) */
#define ERDF_DATA_6B1C      0x80AE6B1Cu /* (daEnDokanFPakkunRight_c's data, by use) */
#define ERDF_PROFILE        0x80AE67D0u /* the profile EN_RIGHT_DOKAN_FPAKKUN (its build first) and the unit's data after it */
#define ERDF_RO_F810        0x80ACF810u /* (daEnDokanFPakkunRight_c's rodata, by use) */
#define ERDF_VTABLE         0x80AE67DCu /* daEnDokanFPakkunRight_c's vtable */
#define ERDP_BSS_4300       0x80B14300u /* (daEnDokanPakkunRight_c's bss, by use) */
#define ERDP_DATA_5DC0      0x80AD5DC0u /* (daEnDokanPakkunRight_c's data, by use) */
#define ERDP_DATA_7A54      0x80AE7A54u /* (daEnDokanPakkunRight_c's data, by use) */
#define ERDP_PROFILE        0x80AE76E8u /* the profile EN_RIGHT_DOKAN_PAKKUN (its build first) and the unit's data after it */
#define ERDP_RO_F8F0        0x80ACF8F0u /* (daEnDokanPakkunRight_c's rodata, by use) */
#define ERDP_VTABLE         0x80AE76F4u /* daEnDokanPakkunRight_c's vtable */
#define EUDF_BSS_4240       0x80B14240u /* (daEnDokanFPakkunUp_c's bss, by use) */
#define EUDF_DATA_6ED0      0x80AE6ED0u /* (daEnDokanFPakkunUp_c's data, by use) */
#define EUDF_PROFILE        0x80AE6B88u /* the profile EN_UP_DOKAN_FPAKKUN (its build first) and the unit's data after it */
#define EUDF_RO_F850        0x80ACF850u /* (daEnDokanFPakkunUp_c's rodata, by use) */
#define EUDF_VTABLE         0x80AE6B94u /* daEnDokanFPakkunUp_c's vtable */
#define EUDP_BSS_4340       0x80B14340u /* (daEnDokanPakkunUp_c's bss, by use) */
#define EUDP_DATA_5DC0      0x80AD5DC0u /* (daEnDokanPakkunUp_c's data, by use) */
#define EUDP_DATA_7E28      0x80AE7E28u /* (daEnDokanPakkunUp_c's data, by use) */
#define EUDP_PROFILE        0x80AE7AC0u /* the profile EN_UP_DOKAN_PAKKUN (its build first) and the unit's data after it */
#define EUDP_RO_F928        0x80ACF928u /* (daEnDokanPakkunUp_c's rodata, by use) */
#define EUDP_VTABLE         0x80AE7ACCu /* daEnDokanPakkunUp_c's vtable */
#define F_0                 0x80ACF408u /* 0f */
#define F_0_00390625        0x80ACF3C0u /* 0.00390625f */
#define F_0_00390625_F3F8   0x80ACF3F8u /* 0.00390625f */
#define F_0_025             0x80ACF804u /* 0.025f */
#define F_0_025_F844        0x80ACF844u /* 0.025f */
#define F_0_025_F8E8        0x80ACF8E8u /* 0.025f */
#define F_0_025_F920        0x80ACF920u /* 0.025f */
#define F_0_03125           0x80ACF660u /* 0.03125f */
#define F_0_5               0x80ACF5A8u /* 0.5f */
#define F_0_7               0x80ACF808u /* 0.7f */
#define F_0_7_F848          0x80ACF848u /* 0.7f */
#define F_0_7_F8EC          0x80ACF8ECu /* 0.7f */
#define F_0_7_F924          0x80ACF924u /* 0.7f */
#define F_0_F414            0x80ACF414u /* 0f */
#define F_0_F5A4            0x80ACF5A4u /* 0f */
#define F_0_F6DC            0x80ACF6DCu /* 0f */
#define F_0_F7A0            0x80ACF7A0u /* 0f */
#define F_0_F81C            0x80ACF81Cu /* 0f */
#define F_0_F858            0x80ACF858u /* 0f */
#define F_0_F890            0x80ACF890u /* 0f */
#define F_0_F930            0x80ACF930u /* 0f */
#define F_1                 0x80ACF400u /* 1f */
#define F_1024              0x80ACF4C8u /* 1024f */
#define F_16                0x80ACF85Cu /* 16f */
#define F_16_F934           0x80ACF934u /* 16f */
#define F_1920              0x80ACF404u /* 1920f */
#define F_1_F584            0x80ACF584u /* 1f */
#define F_1_F6D8            0x80ACF6D8u /* 1f */
#define F_1e09              0x80ACF714u /* 1e+09f */
#define F_2                 0x80ACF4CCu /* 2f */
#define F_20                0x80ACF5E4u /* 20f */
#define F_28                0x80ACF86Cu /* 28f */
#define F_28_F94C           0x80ACF94Cu /* 28f */
#define F_2_F59C            0x80ACF59Cu /* 2f */
#define F_32                0x80ACF718u /* 32f */
#define F_4                 0x80ACF71Cu /* 4f */
#define F_7                 0x8042B350u /* 7f */
#define F_7_B354            0x8042B354u /* 7f */
#define F_8                 0x80ACF3ECu /* 8f */
#define F_80                0x80ACF7B4u /* 80f */
#define F_80_F830           0x80ACF830u /* 80f */
#define F_80_F870           0x80ACF870u /* 80f */
#define F_8_F40C            0x80ACF40Cu /* 8f */
#define F_8_F418            0x80ACF418u /* 8f */
#define F_8_F460            0x80ACF460u /* 8f */
#define F_8_F490            0x80ACF490u /* 8f */
#define F_M16               0x80ACF7A4u /* -16f */
#define F_M16_F894          0x80ACF894u /* -16f */
#define F_M80               0x80ACF7F0u /* -80f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */

/* 0x809E4E60: the profile's build (EN_COIN_ANGLE): new daEnCoinAngle_c, its constructor inlined (the vtable 0x80AE264C) */
static void eca_build(GM_CTX) {
    I2_FN(0x809E4E60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 2808;
    BL(0x809E4E7Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809E4E8Cu, hle___ct__5dEn_cFv);
        R(3) = R(27) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E4EA0u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(27) + 1688;
        R(4) = ECA_DATA_D508;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E4EB4u, __ct__12TileRendererFv_800145B0);
        R(3) = R(27) + 1868;
        R(4) = D_80302D78;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E4EC8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, 0);
        gm_set_u32(R(27) + 1896, R(28));
        R(3) = R(27) + 1900;
        BL(0x809E4ED8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 1964;
        BL(0x809E4EE0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2028;
        BL(0x809E4EE8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(31, R(27) + 2092);
        R(3) = R(31);
        BL(0x809E4EF4u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(30, R(27) + 2148);
        NV_R(29, ECA_DATA_5DC0);
        gm_set_u32(R(31) + 0, R(29));
        R(3) = R(30);
        BL(0x809E4F0Cu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(30) + 0, R(29));
        NV_R(30, D_803295D8);
        R(3) = R(27) + 2216;
        gm_set_u32(R(27) + 2204, R(30));
        gm_set_u32(R(27) + 2208, R(28));
        gm_set_u32(R(27) + 2212, R(28));
        BL(0x809E4F2Cu, hle___ct__12mAllocator_cFv);
        NV_R(31, D_80329578);
        gm_set_u32(R(27) + 2204, R(31));
        R(4) = ECA_DATA_1BB4;
        R(3) = R(27) + 2256;
        gm_set_u32(R(27) + 2244, R(28));
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E4F50u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(27) + 2284, R(28));
        R(3) = R(27) + 2288;
        BL(0x809E4F5Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2352;
        BL(0x809E4F64u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2416;
        BL(0x809E4F6Cu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(26, R(27) + 2480);
        R(3) = R(26);
        BL(0x809E4F78u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(25, R(27) + 2536);
        gm_set_u32(R(26) + 0, R(29));
        R(3) = R(25);
        BL(0x809E4F88u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(25) + 0, R(29));
        R(3) = R(27) + 2604;
        gm_set_u32(R(27) + 2592, R(30));
        gm_set_u32(R(27) + 2596, R(28));
        gm_set_u32(R(27) + 2600, R(28));
        BL(0x809E4FA0u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 2592, R(31));
        R(3) = ECA_VTABLE;
        gm_set_u32(R(27) + 2632, R(28));
        gm_set_u32(R(27) + 2636, R(28));
        gm_set_u32(R(27) + 2640, R(28));
        gm_set_u32(R(27) + 96, R(3));
        gm_set_u32(R(27) + 2756, R(28));
        gm_set_u32(R(27) + 2760, R(28));
    }
    R(11) = sp + 48;
    R(3) = R(27);
}

/* 0x809E4FE0: daEnCoinAngle_c::create (vtable 0x80AE264C + 0x8) */
static void eca_create(GM_CTX) {
    I2_FN(0x809E4FE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, ECA_RO_F3A8);
    NV_R(29, R(3));
    R(6) = gm_u8(D_80429D28);
    if (CMPS(R(6), 0) != 0) {
        LFS(0, R(30) + 0);
        STFS(R(3) + 180, 0);
    } else {
        LFS(0, R(30) + 4);
        STFS(R(3) + 180, 0);
    }
    LFS(3, R(3) + 176);
    NV_R(31, 0x80430000u);
    LFS(4, R(3) + 172);
    FU(0) = FU(3) ^ 0x8000000000000000ull;
    LFS(2, R(3) + 180);
    FU(1) = fctiw_bits(F(4), 1);
    STFS(R(3) + 1768, 4);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    R(5) = gm_u32(sp + 20);
    STFS(R(3) + 1772, 3);
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    STFS(R(3) + 1776, 2);
    R(3) = gm_u32(R(31) - 25136);
    BL(0x809E5070u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = 2;
        R(4) = gm_u32(R(4) - 25324);
        R(0) = gm_u8(R(4) + 0);
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 0, (uint8_t)R(0));
        return;
    }
    LFS(0, R(29) + AC_POS_X);
    R(5) = 0;
    LFS(4, R(30) + 8);
    R(0) = 3;
    LFS(2, R(29) + AC_POS_Y);
    R(3) = R(29);
    LFS(1, R(30) + 12);
    FS(3, F(0) + F(4));
    LFS(0, R(30) + 16);
    FS(2, F(2) - F(4));
    R(4) = gm_u32(R(29) + FB_PARAM);
    STFS(R(29) + AC_POS_X, 3);
    STFS(R(29) + AC_POS_Y, 2);
    gm_set_u32(R(29) + 1808, R(5));
    gm_set_u32(R(29) + 2788, R(5));
    gm_set_u8(R(29) + 2804, (uint8_t)R(4));
    STFS(R(29) + AC_SCALE_X, 1);
    STFS(R(29) + AC_SCALE_Y, 1);
    STFS(R(29) + AC_SCALE_Z, 1);
    STFS(R(29) + 208, 0);
    STFS(R(29) + 212, 0);
    gm_set_u32(R(29) + 1680, R(0));
    BL(0x809E50F0u, hle_fn_800272F0);
    R(4) = gm_u32(R(29) + 1680);
    R(3) = R(29);
    BL(0x809E50FCu, hle_fn_80027310);
    NV_R(31, gm_u32(R(31) - 25136));
    R(3) = gm_u32(R(29) + 2756);
    if (CMPU(R(31), R(3)) != 0) {
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(29) + 2756;
            BL(0x809E512Cu, hle_fn_80161800);
        }
        if (CMPS(R(31), 0) != 0) {
            { uint32_t a_ = R(31); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(31) + 100;
            R(4) = R(29) + 2756;
            BL(0x809E514Cu, hle_fn_80161750);
        }
    }
    R(3) = gm_u32(R(29) + 2756);
    R(4) = 0;
    BL(0x809E5158u, hle_getTileRendererList__7dBgGm_cFi);
    R(4) = R(29) + 1688;
    BL(0x809E5160u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
    LFS(1, R(30) + 8);
    R(0) = 30;
    LFS(0, R(29) + AC_POS_Y);
    R(3) = R(29) + 1688;
    LFS(2, R(29) + AC_POS_X);
    FS(0, F(1) + F(0));
    st16(base, (R(29) + 1696), R(0));
    FS(1, F(2) - F(1));
    LFS(3, R(29) + AC_POS_Z);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809E518Cu, setPosition__12TileRendererFfff_800146B0);
    R(3) = R(29);
    BL(0x809E5194u, hle_fn_3_42720);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ECA_SID_SEARCHID;
        ctx->ctr = R(12);
        { ctx->lr = 0x809E51BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(29);
        BL(0x809E51C8u, hle_fn_3_427C0);
        R(3) = R(29);
        BL(0x809E51D0u, hle_fn_3_428D0);
        R(3) = R(29);
        BL(0x809E51D8u, hle_fn_3_42600);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353930;
        ctx->ctr = R(12);
        { ctx->lr = 0x809E51F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x809E5220: daEnCoinAngle_c::execute (vtable 0x80AE264C + 0x20) */
static void eca_execute(GM_CTX) {
    I2_FN(0x809E5220u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1332;
    BL(0x809E523Cu, hle_release__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E5250u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353930;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E5268u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 2788);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x809E528Cu, hle_fn_3_428D0);
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E52A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1332;
    BL(0x809E52A8u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809E52B0u, hle_fn_3_42600);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E52D0: daEnCoinAngle_c::draw (vtable 0x80AE264C + 0x2C) */
static void eca_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809E52E0: daEnCoinAngle_c::doDelete (vtable 0x80AE264C + 0x14) */
static void eca_doDelete(GM_CTX) {
    I2_FN(0x809E52E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2756);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x809E530Cu, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x809E5314u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1332;
    BL(0x809E531Cu, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E5340: daEnCoinAngle_c::setDeathInfo_Quake (vtable 0x80AE264C + 0x144; the slot's name from NSMBW-Decomp's dEn_c) */
static void eca_setDeathInfo_Quake(GM_CTX) {
    I2_FN(0x809E5340u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E536Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80353930;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E5384u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = ECA_SID_WAITDOWN;
            ctx->ctr = R(12);
            { ctx->lr = 0x809E53B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809E53D0: not read further (by use): calls fn_800146A0, fn_800146F0, setPosition__12TileRendererFfff; fields + 172, + 176, + 180, + 220, + 260, + 916, + 1864 */
static void eca_e53d0(GM_CTX) {
    I2_FN(0x809E53D0u);
    NV_R(31, ECA_RO_F3A8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809E5404u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ECA_SID_WAITDOWN;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E541Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 20);
        R(3) = R(30) + 1688;
        LFS(0, R(30) + AC_POS_Y);
        LFS(2, R(30) + AC_POS_X);
        FS(0, F(1) + F(0));
        LFS(1, R(31) + 8);
        FS(1, F(2) - F(1));
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        BL(0x809E5450u, fn_800146A0);
        R(0) = ld16(base, (R(30) + 1864));
        if (CMPS(R(0), 0) != 0) {
            R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
            R(3) = R(30) + 1688;
            LFS(1, R(31) + 16);
            R(0) = (uint32_t)-(int32_t)R(0);
            R(4) = (int16_t)R(0);
            BL(0x809E5474u, fn_800146F0);
            return;
        }
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        R(3) = R(30) + 1688;
        LFS(1, R(31) + 12);
        R(0) = (uint32_t)-(int32_t)R(0);
        R(4) = (int16_t)R(0);
        BL(0x809E5490u, fn_800146F0);
        return;
    }
    LFS(1, R(31) + 8);
    R(3) = R(30) + 1688;
    LFS(0, R(30) + AC_POS_Y);
    LFS(2, R(30) + AC_POS_X);
    FS(0, F(1) + F(0));
    LFS(3, R(30) + AC_POS_Z);
    FS(1, F(2) - F(1));
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809E54B8u, setPosition__12TileRendererFfff_800146B0);
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = R(30) + 1688;
    LFS(1, R(30) + AC_SCALE_X);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(4) = (int16_t)R(0);
    BL(0x809E54D0u, fn_800146F0);
}

/* 0x809E54F0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 2804 */
static void eca_e54f0(GM_CTX) {
    I2_FN(0x809E54F0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 419;
        BL(0x809E5534u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 2804);
        R(0) = gm_u8(R(3) + 924);
        if (CMPU(R(4), R(0)) == 0) {
            R(0) = 0;
            gm_set_u8(R(31) + 2784, (uint8_t)R(0));
            return;
        }
    }
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 420;
        BL(0x809E556Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 2804);
        R(0) = gm_u8(R(3) + 994);
        if (CMPU(R(4), R(0)) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 2784, (uint8_t)R(0));
            return;
        }
    }
    R(3) = 0;
}

/* 0x809E5590: not read further (by use): calls Actor_GetVec3WithValuesAdded, sqrt__Q23EGG7Math_f_Ff, fn_80237ED0, fn_2_1072B0; fields + 260, + 2784, + 2800, + 2802 */
static void eca_e5590(GM_CTX) {
    I2_FN(0x809E5590u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 2788, R(0));
    R(3) = sp + 16;
    LFS(0, R(4) + 180);
    LFS(1, R(4) + 176);
    LFS(2, R(4) + 172);
    R(4) = R(30);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    BL(0x809E55D8u, hle_Actor_GetVec3WithValuesAdded);
    R(0) = gm_u8(R(30) + 2784);
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(2, sp + 32);
        LFS(0, sp + 20);
        LFS(1, sp + 28);
        FS(2, F(2) - F(0));
        LFS(0, sp + 16);
        FS(1, F(1) - F(0));
        STFS(sp + 12, 2);
        FS(0, F(2) * F(2));
        STFS(sp + 8, 1);
        FS(1, F(1) * F(1));
        FS(1, F(1) + F(0));
        BL(0x809E5614u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        LFS(0, sp + 8);
        LFS(3, sp + 12);
        STFS(R(30) + 2792, 1);
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        FU(1) = FU(3) ^ 0x8000000000000000ull;
        BL(0x809E562Cu, hle_fn_80237ED0);
        st16(base, (R(30) + 2802), R(3));
        R(3) = R(31);
        BL(0x809E5638u, hle_fn_2_1072B0);
        R(0) = (int16_t)ld16(base, (R(30) + 2802));
        R(4) = (int16_t)R(3);
        R(3) = R(31);
        R(0) = R(0) - R(4);
        st16(base, (R(30) + 2802), R(0));
        BL(0x809E5650u, hle_fn_2_1072B0);
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        R(0) = R(0) - R(3);
        st16(base, (R(30) + 2800), R(0));
    } else {
        LFS(3, sp + 20);
        LFS(2, sp + 32);
        LFS(1, sp + 16);
        LFS(0, sp + 28);
        FS(2, F(3) - F(2));
        FS(0, F(1) - F(0));
        STFS(R(30) + 2768, 2);
        STFS(R(30) + 2764, 0);
    }
}

/* 0x809E56A0: not read further (by use): calls search__7fBase_cFUi, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, fn_2_1072E0; fields + 180, + 208, + 212, + 216, + 260, + 2764, + 2768, + 2782 */
static void eca_e56a0(GM_CTX) {
    I2_FN(0x809E56A0u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    R(3) = gm_u32(R(3) + 2788);
    BL(0x809E56D0u, hle_search__7fBase_cFUi);
    R(0) = gm_u8(R(28) + 2784);
    NV_R(30, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(2, R(3) + 172);
    STFS(sp + 40, 2);
    NV_R(29, (int16_t)ld16(base, (R(3) + 260)));
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = (int16_t)ld16(base, (R(28) + 2800));
        R(4) = sp + 14;
        R(0) = (int16_t)ld16(base, (R(28) + 2802));
        R(3) = R(3) + R(29);
        st16(base, (R(28) + 2782), R(29));
        R(0) = R(29) + R(0);
        st16(base, (R(28) + AC_ANGLE_Z), R(3));
        NV_R(29, (int16_t)R(0));
        st16(base, sp + 14, R(0));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        NV_R(31, 0x80AD0000u);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x809E5734u, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(2, R(28) + 2792);
        R(3) = sp + 12;
        LFS(0, sp + 40);
        FS(1, F(2) * F(1));
        st16(base, sp + 12, R(29));
        FS(0, F(0) + F(1));
        STFS(sp + 28, 0);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) - 3136);
        FS(1, F(0) * F(1));
        BL(0x809E5760u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, R(28) + 2792);
        R(3) = R(30);
        LFS(4, R(28) + AC_POS_Z);
        FS(1, F(0) * F(1));
        LFS(0, sp + 44);
        LFS(3, R(28) + 216);
        LFS(2, R(28) + 212);
        FS(5, F(0) + F(1));
        LFS(1, sp + 28);
        LFS(0, R(28) + 208);
        FS(3, F(4) - F(3));
        STFS(sp + 32, 5);
        FS(2, F(5) - F(2));
        FS(0, F(1) - F(0));
        STFS(sp + 36, 4);
        STFS(sp + 16, 0);
        STFS(sp + 20, 2);
        STFS(sp + 24, 3);
        STFS(R(28) + AC_POS_X, 0);
        STFS(R(28) + AC_POS_Y, 2);
        STFS(R(28) + AC_POS_Z, 3);
        BL(0x809E57B8u, hle_fn_2_1072E0);
    } else {
        NV_R(29, R(29) + 16384);
        st16(base, (R(28) + AC_ANGLE_Z), R(29));
        R(3) = sp + 10;
        st16(base, sp + 10, R(29));
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        NV_R(31, 0x80AD0000u);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x809E57E0u, hle_CosFIdx__Q24nw4r4mathFf);
        st16(base, sp + 8, R(29));
        R(3) = sp + 8;
        FU(31) = FU(1);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) - 3136);
        FS(1, F(0) * F(1));
        BL(0x809E57FCu, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(2, R(28) + 2764);
        LFS(5, R(28) + 2768);
        FS(8, F(2) * F(31));
        LFS(7, sp + 40);
        FS(0, F(5) * F(1));
        LFS(4, sp + 44);
        FS(6, F(2) * F(1));
        LFS(1, R(28) + AC_POS_Z);
        FS(5, F(5) * F(31));
        LFS(3, R(28) + 208);
        FS(8, F(8) - F(0));
        LFS(0, R(28) + 216);
        LFS(2, R(28) + 212);
        FS(5, F(6) + F(5));
        FS(0, F(1) - F(0));
        FS(6, F(7) + F(8));
        FS(4, F(4) + F(5));
        STFS(R(28) + AC_POS_Z, 0);
        FS(1, F(6) - F(3));
        FS(0, F(4) - F(2));
        STFS(R(28) + AC_POS_X, 1);
        STFS(R(28) + AC_POS_Y, 0);
    }
}

/* 0x809E5880: daEnCoinAngle_c::initializeState_SearchID (its StateID's, sinit) */
static void eca_initializeState_SearchID(GM_CTX) {
    return;
}

/* 0x809E5890: daEnCoinAngle_c::finalizeState_SearchID (its StateID's, sinit) */
static void eca_finalizeState_SearchID(GM_CTX) {
    return;
}

/* 0x809E58A0: daEnCoinAngle_c::executeState_SearchID (its StateID's, sinit) */
static void eca_executeState_SearchID(GM_CTX) {
    I2_FN(0x809E58A0u);
    NV_R(31, R(3));
    BL(0x809E58B8u, hle_fn_3_42720);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809E58CCu, hle_fn_3_427C0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353930;
        ctx->ctr = R(12);
        { ctx->lr = 0x809E58E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809E5900: daEnCoinAngle_c::initializeState_WaitDown (its StateID's, sinit) */
static void eca_initializeState_WaitDown(GM_CTX) {
    I2_FN(0x809E5900u);
    R(4) = 0;
    NV_R(31, ECA_RO_F3A8);
    NV_R(30, R(3));
    LFS(1, R(31) + 28);
    R(3) = R(3) + 1332;
    LFS(2, R(31) + 20);
    LFS(3, R(31) + 8);
    LFS(4, R(31) + 12);
    BL(0x809E593Cu, hle_setOfs__9dBg_ctr_cFffffP7mVec3_c);
    LFS(2, R(31) + 16);
    R(3) = R(30);
    LFS(1, R(31) + 32);
    R(4) = 0;
    LFS(0, R(31) + 36);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + AC_ACCEL_Y, 0);
    BL(0x809E5964u, hle_fn_80027470);
    R(3) = 2;
    BL(0x809E596Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = 0;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    gm_set_u32(R(30) + 2776, R(0));
}

/* 0x809E5990: daEnCoinAngle_c::finalizeState_WaitDown (its StateID's, sinit) */
static void eca_finalizeState_WaitDown(GM_CTX) {
    return;
}

/* 0x809E59A0: daEnCoinAngle_c::executeState_WaitDown (its StateID's, sinit) */
static void eca_executeState_WaitDown(GM_CTX) {
    I2_FN(0x809E59A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ECA_RO_F3A8);
    NV_R(30, R(3));
    BL(0x809E59C4u, hle_fn_3_3F9D0);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(3) = R(30);
    BL(0x809E59D4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809E59DCu, hle_doSpriteMovement);
    LFS(1, R(31) + 16);
    R(3) = R(30);
    R(4) = 0;
    R(5) = 1;
    BL(0x809E59F0u, hle_fn_80027B00);
    if (CMPS(R(3), 1) == 0) {
        R(0) = gm_u32(R(30) + 1856);
        if (CMPS(R(0), 1) == 0) {
            LFS(1, R(31) + 44);
            BL(0x809E5A0Cu, fn_800B2F10);
            LFS(0, R(31) + 40);
            R(0) = gm_u8(R(30) + 840);
            FS(0, F(0) + F(1));
            if (CMPS(R(0), 0) != 0) {
                FU(0) = FU(0) ^ 0x8000000000000000ull;
            }
            R(0) = 1;
            STFS(R(30) + AC_SPEED_X, 0);
            gm_set_u32(R(30) + 2776, R(0));
        }
    }
    R(0) = gm_u32(R(30) + 2776);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        R(4) = 0;
        R(5) = 1024;
        BL(0x809E5A54u, hle_SmoothRotation__FPsss);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 2776, R(0));
            st16(base, sp + 8, R(0));
        }
        R(0) = (int16_t)ld16(base, sp + 8);
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
    }
    R(3) = R(30);
    BL(0x809E5A78u, hle_fn_80027D70);
}

/* 0x809E5A90: daEnCoinAngle_c::block_hit_init (vtable 0x80AE264C + 0x64) */
static void eca_block_hit_init(GM_CTX) {
    return;
}

/* 0x809E5AA0: daEnCoinAngle_c::checkDispIn (vtable 0x80AE264C + 0x218; the slot's name from NSMBW-Decomp's dEn_c) */
static void eca_checkDispIn(GM_CTX) {
    R(3) = 1;
}

/* 0x809E5AB0: daEnCoinAngle_c::isQuakeDamage (vtable 0x80AE264C + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void eca_isQuakeDamage(GM_CTX) {
    R(3) = 1;
}

/* 0x809E5AC0: daEnCoinAngle_c::dtor (vtable 0x80AE264C + 0x48) */
static void eca_dtor(GM_CTX) {
    I2_FN(0x809E5AC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0xAC4u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 2756);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 2756;
            BL(0x809E5B10u, hle_fn_80161800);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        { uint32_t a_ = R(30); R(0) = a_ + 0xA4Cu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 2636);
            if (CMPS(R(3), 0) != 0) {
                { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(3) + 100;
                R(4) = R(30) + 2636;
                BL(0x809E5B44u, hle_fn_80161800);
            }
        }
        R(3) = R(30) + 2592;
        R(4) = -1;
        BL(0x809E5B50u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x9E8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E5B60u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x9B0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E5B70u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 2416;
        R(4) = -1;
        BL(0x809E5B7Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2352;
        R(4) = -1;
        BL(0x809E5B88u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2288;
        R(4) = -1;
        BL(0x809E5B94u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2256;
        R(4) = -1;
        BL(0x809E5BA0u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 2204;
            R(4) = -1;
            BL(0x809E5BB4u, hle___dt__Q23m3d11anmTexSrt_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809E5BC4u, hle___dt__Q23m3d6fanm_cFv);
            }
            { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809E5BD4u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 2028;
            R(4) = -1;
            BL(0x809E5BE0u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1964;
            R(4) = -1;
            BL(0x809E5BECu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1900;
            R(4) = -1;
            BL(0x809E5BF8u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1868;
            R(4) = -1;
            BL(0x809E5C04u, __dt__16dHeapAllocator_cFv_80069060);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30) + 1688;
                R(4) = -1;
                BL(0x809E5C18u, __dt__12TileRendererFv_800145F0);
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(30) + 1332;
                    R(4) = -1;
                    BL(0x809E5C2Cu, hle___dt__9dBg_ctr_cFv);
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x809E5C38u, hle___dt__5dEn_cFv);
                }
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809E5C48u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809E5C70: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eca_sinit(GM_CTX) {
    I2_FN(0x809E5C70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, ECA_PROFILE);
    R(3) = R(29) + 1536;
    NV_R(27, gm_u32(R(29) + 1536));
    R(6) = R(29) + 1548;
    R(5) = R(29) + 1560;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ECA_BSS_3A38);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1608;
    R(10) = gm_u32(R(29) + 1548);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1560);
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
    BL(0x809E5CF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, ECA_DATA_2CD0);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809E0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 24112;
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
    BL(0x809E5D5Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 1572;
    R(6) = R(29) + 1584;
    R(5) = R(29) + 1596;
    NV_R(27, gm_u32(R(29) + 1572));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1644;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1584);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1596);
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
    BL(0x809E5DBCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 24112;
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
    BL(0x809E5E18u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809E5FB0: the profile's build (EN_COIN_FLOOR): new daEnCoinFloor_c, its constructor inlined (the vtable 0x80AE2D14) */
static void ecf_build(GM_CTX) {
    I2_FN(0x809E5FB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2328;
    BL(0x809E5FCCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809E5FDCu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809E5FF0u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(29) + 1688;
        R(4) = ECF_DATA_D508;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809E6004u, __ct__12TileRendererFv_800145B0);
        R(3) = R(29) + 1868;
        R(4) = D_80302D78;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809E6018u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1896, R(30));
        R(3) = R(29) + 1900;
        BL(0x809E6028u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1964;
        BL(0x809E6030u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2028;
        BL(0x809E6038u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 2092);
        R(3) = R(28);
        BL(0x809E6044u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(27, R(29) + 2148);
        NV_R(31, ECF_DATA_5DC0);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        BL(0x809E605Cu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 2204, R(3));
        R(3) = R(29) + 2216;
        gm_set_u32(R(29) + 2208, R(30));
        gm_set_u32(R(29) + 2212, R(30));
        BL(0x809E607Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 2204, R(3));
        R(4) = ECF_VTABLE;
        gm_set_u32(R(29) + 2244, R(30));
        R(3) = R(29) + 2256;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809E60A0u, __ct__12TileRendererFv_800145B0);
        gm_set_u32(R(29) + 2292, R(30));
        gm_set_u32(R(29) + 2296, R(30));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x809E60D0: daEnCoinFloor_c::create (vtable 0x80AE2D14 + 0x8) */
static void ecf_create(GM_CTX) {
    I2_FN(0x809E60D0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(0) = 0x43300000u;
    NV_R(31, ECF_RO_F3D8);
    { uint32_t ea_ = (R(31) + 24); FU(2) = ld64(base, ea_); }
    NV_R(29, R(3));
    LFS(1, R(31) + 4);
    R(6) = gm_u32(R(3) + 4);
    gm_set_u32(sp + 8, R(0));
    R(4) = rotl32(R(6), 16) & 0xFu;
    gm_set_u32(sp + 12, R(4));
    R(4) = R(6) & 0xFF00u;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(R(3) + 2304, R(5));
    FS(2, F(0) - F(2));
    LFS(0, R(31) + 8);
    gm_set_u8(R(3) + 2322, (uint8_t)R(6));
    FS(1, F(1) * F(2));
    st16(base, (R(3) + 2320), R(4));
    STFS(R(3) + 2300, 1);
    gm_set_u8(R(3) + 877, (uint8_t)R(5));
    STFS(R(3) + 220, 0);
    STFS(R(3) + 224, 0);
    STFS(R(3) + 228, 0);
    BL(0x809E614Cu, hle_fn_800272F0);
    R(3) = R(29);
    R(4) = 3;
    BL(0x809E6158u, hle_fn_80027310);
    LFS(2, R(31) + 12);
    R(3) = 0x80430000u;
    LFS(1, R(31) + 16);
    LFS(0, R(31) + 20);
    STFS(R(29) + 792, 2);
    R(4) = gm_u32(R(29) + 2292);
    STFS(R(29) + 796, 2);
    STFS(R(29) + 800, 1);
    STFS(R(29) + 804, 0);
    NV_R(30, gm_u32(DBG_C_M_BG_P));
    if (CMPU(R(30), R(4)) != 0) {
        if (CMPS(R(4), 0) != 0) {
            { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(4) + 100;
            R(4) = R(29) + 2292;
            BL(0x809E61A8u, hle_fn_80161800);
        }
        if (CMPS(R(30), 0) != 0) {
            { uint32_t a_ = R(30); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(30) + 100;
            R(4) = R(29) + 2292;
            BL(0x809E61C8u, hle_fn_80161750);
        }
    }
    R(3) = gm_u32(R(29) + 2292);
    R(4) = 0;
    BL(0x809E61D4u, hle_getTileRendererList__7dBgGm_cFi);
    R(4) = R(29) + 2256;
    BL(0x809E61DCu, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
    LFS(1, R(31) + 20);
    R(0) = 30;
    LFS(0, R(29) + 176);
    R(3) = R(29) + 2256;
    LFS(2, R(29) + 172);
    FS(0, F(1) + F(0));
    st16(base, (R(29) + 2264), R(0));
    FS(1, F(2) - F(1));
    LFS(3, R(29) + 180);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809E6208u, setPosition__12TileRendererFfff_800146B0);
    R(3) = R(29);
    BL(0x809E6210u, hle_fn_3_43570);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ECF_SID_FLOORSEARCH;
        ctx->ctr = R(12);
        { ctx->lr = 0x809E6238u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(3) = R(29);
    BL(0x809E6244u, hle_fn_3_435D0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 2;
        return;
    }
    R(3) = R(29);
    BL(0x809E625Cu, hle_fn_3_43720);
    R(3) = R(29);
    BL(0x809E6264u, hle_fn_3_43820);
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ECF_SID_ANGLEMOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x809E6280u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809E62A0: daEnCoinFloor_c::execute (vtable 0x80AE2D14 + 0x20) */
static void ecf_execute(GM_CTX) {
    I2_FN(0x809E62A0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E62BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809E62D0: daEnCoinFloor_c::draw (vtable 0x80AE2D14 + 0x2C) */
static void ecf_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809E62E0: daEnCoinFloor_c::doDelete (vtable 0x80AE2D14 + 0x14) */
static void ecf_doDelete(GM_CTX) {
    I2_FN(0x809E62E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2292);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x809E630Cu, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 2256;
        BL(0x809E6314u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1332;
    BL(0x809E631Cu, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E6340: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 2322 */
static void ecf_e6340(GM_CTX) {
    I2_FN(0x809E6340u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 609;
        BL(0x809E637Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 2322);
        R(0) = gm_u8(R(3) + 1268);
        if (CMPU(R(4), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x809E63A0: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, CoinGetBitCheck__5dBg_cFUsUsi; fields + 2300, + 2308, + 2320 */
static void ecf_e63a0(GM_CTX) {
    I2_FN(0x809E63A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(6) = sp + 10;
    LFS(0, F_8);
    NV_R(29, R(3));
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 2304, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 2320));
    LFS(2, R(4) + 1236);
    LFS(1, R(3) + 2300);
    { uint32_t a_ = R(0); R(0) = 0x4000u - a_; ctx->xer_ca = 0x4000u >= a_; }
    NV_R(30, (int16_t)R(0));
    FS(1, F(1) + F(2));
    FS(0, F(0) + F(1));
    STFS(R(3) + 2308, 0);
    LFS(0, R(4) + 1216);
    LFS(1, R(4) + 1212);
    LFS(2, R(4) + 1208);
    STFS(sp + 12, 2);
    st16(base, sp + 10, R(0));
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80AD0000u);
    LFS(0, F_0_00390625_F3F8);
    FS(1, F(0) * F(1));
    BL(0x809E6420u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, R(29) + 2308);
    R(3) = sp + 8;
    LFS(0, sp + 12);
    FS(1, F(2) * F(1));
    st16(base, sp + 8, R(30));
    FS(0, F(0) + F(1));
    STFS(sp + 12, 0);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 3080);
    FS(1, F(0) * F(1));
    BL(0x809E644Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(29) + 2308);
    R(5) = 0x80430000u;
    LFS(2, sp + 12);
    R(3) = 0x80430000u;
    FS(3, F(0) * F(1));
    LFS(1, sp + 16);
    FU(0) = fctiw_bits(F(2), 1);
    STFS(R(29) + 2312, 2);
    FS(1, F(1) + F(3));
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    STFS(R(29) + 2316, 1);
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    R(4) = gm_u32(sp + 28);
    R(6) = gm_u8(R(5) - 25304);
    STFS(sp + 16, 1);
    R(4) = R(4) & 0xFFFFu;
    FU(0) = fctiw_bits(F(0), 1);
    R(3) = gm_u32(R(3) - 25136);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(5) = gm_u32(sp + 36);
    R(5) = R(5) & 0xFFFFu;
    BL(0x809E64A4u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = 0;
        R(4) = gm_u32(R(4) - 25324);
        R(0) = gm_u8(R(4) + 0);
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 0, (uint8_t)R(0));
    } else {
        R(3) = 1;
    }
}

/* 0x809E64F0: not read further (by use): calls search__7fBase_cFUi, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, Delete__13dStageActor_cFUc; fields + 260, + 2304, + 2308, + 2320 */
static void ecf_e64f0(GM_CTX) {
    I2_FN(0x809E64F0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 2304);
    BL(0x809E6514u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = (int16_t)ld16(base, (R(3) + 260));
        R(5) = sp + 10;
        LFS(0, R(3) + 1216);
        LFS(1, R(3) + 1212);
        R(0) = R(4) + 16384;
        R(4) = (int16_t)ld16(base, (R(29) + 2320));
        LFS(2, R(3) + 1208);
        R(0) = R(0) - R(4);
        STFS(sp + 12, 2);
        NV_R(30, (int16_t)R(0));
        st16(base, sp + 10, R(0));
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        NV_R(31, 0x80AD0000u);
        LFS(0, F_0_00390625_F3F8);
        FS(1, F(0) * F(1));
        BL(0x809E6564u, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(2, R(29) + 2308);
        R(3) = sp + 8;
        LFS(0, sp + 12);
        FS(1, F(2) * F(1));
        st16(base, sp + 8, R(30));
        FS(0, F(0) + F(1));
        STFS(sp + 12, 0);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) - 3080);
        FS(1, F(0) * F(1));
        BL(0x809E6590u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, R(29) + 2308);
        R(0) = R(30) - 16384;
        LFS(2, sp + 12);
        FS(3, F(0) * F(1));
        LFS(1, sp + 16);
        LFS(0, sp + 20);
        STFS(R(29) + AC_POS_X, 2);
        FS(1, F(1) + F(3));
        STFS(R(29) + AC_POS_Z, 0);
        STFS(sp + 16, 1);
        STFS(R(29) + AC_POS_Y, 1);
        st16(base, (R(29) + AC_ANGLE_Z), R(0));
    } else {
        R(3) = R(29);
        R(4) = 0;
        BL(0x809E65D0u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x809E65F0: not read further (by use): calls setPosition__12TileRendererFfff, fn_800146F0; fields + 172, + 176, + 180, + 220, + 260 */
static void ecf_e65f0(GM_CTX) {
    I2_FN(0x809E65F0u);
    R(4) = 0x80AD0000u;
    LFS(1, F_8);
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    LFS(3, R(3) + AC_POS_Z);
    FS(1, F(2) - F(1));
    R(3) = R(3) + 2256;
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809E662Cu, setPosition__12TileRendererFfff_800146B0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 2256;
    LFS(1, R(31) + AC_SCALE_X);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(4) = (int16_t)R(0);
    BL(0x809E6644u, fn_800146F0);
}

/* 0x809E6660: daEnCoinFloor_c::initializeState_FloorSearch (its StateID's, sinit) */
static void ecf_initializeState_FloorSearch(GM_CTX) {
    return;
}

/* 0x809E6670: daEnCoinFloor_c::finalizeState_FloorSearch (its StateID's, sinit) */
static void ecf_finalizeState_FloorSearch(GM_CTX) {
    return;
}

/* 0x809E6680: daEnCoinFloor_c::executeState_FloorSearch (its StateID's, sinit) */
static void ecf_executeState_FloorSearch(GM_CTX) {
    I2_FN(0x809E6680u);
    NV_R(31, R(3));
    BL(0x809E6698u, hle_fn_3_43570);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809E66ACu, hle_fn_3_435D0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x809E66BCu, hle_Delete__7fBase_cFv);
        } else {
            R(3) = R(31);
            BL(0x809E66C8u, hle_fn_3_43720);
            R(3) = R(31);
            BL(0x809E66D0u, hle_fn_3_43820);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = ECF_SID_ANGLEMOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x809E66ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809E6700: daEnCoinFloor_c::initializeState_AngleMove (its StateID's, sinit) */
static void ecf_initializeState_AngleMove(GM_CTX) {
    return;
}

/* 0x809E6710: daEnCoinFloor_c::finalizeState_AngleMove (its StateID's, sinit) */
static void ecf_finalizeState_AngleMove(GM_CTX) {
    return;
}

/* 0x809E6720: daEnCoinFloor_c::executeState_AngleMove (its StateID's, sinit) */
static void ecf_executeState_AngleMove(GM_CTX) {
    I2_FN(0x809E6720u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1332;
    BL(0x809E673Cu, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809E6744u, hle_fn_3_43720);
    R(3) = R(31);
    BL(0x809E674Cu, fn_80036A70);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 2316);
        R(3) = 0x80430000u;
        LFS(1, R(31) + 2312);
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
        BL(0x809E6790u, hle_CoinGetBitSet__5dBg_cFUsUsi);
    }
    R(3) = R(31) + 1332;
    BL(0x809E6798u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809E67A0u, hle_fn_3_43820);
}

/* 0x809E67C0: daEnCoinFloor_c::dtor (vtable 0x80AE2D14 + 0x48) */
static void ecf_dtor(GM_CTX) {
    I2_FN(0x809E67C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x8F4u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 2292);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 2292;
            BL(0x809E6810u, hle_fn_80161800);
        }
    }
    R(3) = R(30) + 2256;
    R(4) = -1;
    BL(0x809E681Cu, __dt__12TileRendererFv_800145F0);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 2204;
        R(4) = -1;
        BL(0x809E6830u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E6840u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E6850u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 2028;
        R(4) = -1;
        BL(0x809E685Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1964;
        R(4) = -1;
        BL(0x809E6868u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1900;
        R(4) = -1;
        BL(0x809E6874u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1868;
        R(4) = -1;
        BL(0x809E6880u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1688;
            R(4) = -1;
            BL(0x809E6894u, __dt__12TileRendererFv_800145F0);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30) + 1332;
                R(4) = -1;
                BL(0x809E68A8u, hle___dt__9dBg_ctr_cFv);
                R(3) = R(30);
                R(4) = 0;
                BL(0x809E68B4u, hle___dt__5dEn_cFv);
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809E68C4u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809E68E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ecf_sinit(GM_CTX) {
    I2_FN(0x809E68E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, ECF_PROFILE);
    R(3) = R(29) + 1536;
    NV_R(27, gm_u32(R(29) + 1536));
    R(6) = R(29) + 1548;
    R(5) = R(29) + 1560;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ECF_BSS_3AB8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1608;
    R(10) = gm_u32(R(29) + 1548);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1560);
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
    BL(0x809E6964u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, ECF_DATA_339C);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809E0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 27296;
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
    BL(0x809E69CCu, __register_global_object_809A2E40);
    R(3) = R(29) + 1572;
    R(6) = R(29) + 1584;
    R(5) = R(29) + 1596;
    NV_R(27, gm_u32(R(29) + 1572));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1648;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1584);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1596);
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
    BL(0x809E6A2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 27296;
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
    BL(0x809E6A88u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809E6C20: the profile's build (EN_COIN_JUGEM): new daEnCoinJugem_c, its constructor inlined (the vtable 0x80AE33E8) */
static void ecj_build(GM_CTX) {
    I2_FN(0x809E6C20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2560;
    BL(0x809E6C3Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809E6C4Cu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809E6C60u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(29) + 1688;
        R(4) = ECJ_DATA_D508;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809E6C74u, __ct__12TileRendererFv_800145B0);
        R(3) = R(29) + 1868;
        R(4) = D_80302D78;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809E6C88u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1896, R(30));
        R(3) = R(29) + 1900;
        BL(0x809E6C98u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1964;
        BL(0x809E6CA0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2028;
        BL(0x809E6CA8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 2092);
        R(3) = R(28);
        BL(0x809E6CB4u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(27, R(29) + 2148);
        NV_R(31, ECJ_DATA_5DC0);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        BL(0x809E6CCCu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 2204, R(3));
        R(3) = R(29) + 2216;
        gm_set_u32(R(29) + 2208, R(30));
        gm_set_u32(R(29) + 2212, R(30));
        BL(0x809E6CECu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 2204, R(3));
        NV_R(31, R(29) + 2256);
        R(4) = ECJ_VTABLE;
        gm_set_u32(R(29) + 2244, R(30));
        R(3) = R(31);
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809E6D14u, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(3));
        gm_set_u32(R(31) + 276, R(30));
        gm_set_u32(R(31) + 280, R(30));
        gm_set_u8(R(31) + 284, (uint8_t)R(30));
        gm_set_u8(R(31) + 285, (uint8_t)R(30));
        gm_set_u32(R(31) + 288, R(30));
        gm_set_u32(R(31) + 292, R(30));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x809E6D60: daEnCoinJugem_c::create (vtable 0x80AE33E8 + 0x8) */
static void ecj_create(GM_CTX) {
    I2_FN(0x809E6D60u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x809E6D7Cu, hle_fn_800277A0);
    R(3) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, F_1);
    R(3) = R(31);
    gm_set_u8(R(31) + 877, (uint8_t)R(0));
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    BL(0x809E6DA0u, hle_fn_800272F0);
    R(3) = R(31);
    R(4) = 3;
    BL(0x809E6DACu, hle_fn_80027380);
    R(3) = R(31);
    BL(0x809E6DB4u, hle_fn_800273F0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ECJ_SID_JUGEMHOLD;
    ctx->ctr = R(12);
    { ctx->lr = 0x809E6DD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E6DF0: daEnCoinJugem_c::execute (vtable 0x80AE33E8 + 0x20) */
static void ecj_execute(GM_CTX) {
    I2_FN(0x809E6DF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809E6E18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809E6E24u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E6E40: daEnCoinJugem_c::draw (vtable 0x80AE33E8 + 0x2C) */
static void ecj_draw(GM_CTX) {
    I2_FN(0x809E6E40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809E6E58u, hle_fn_3_440F0);
    R(4) = 0x80430000u;
    R(3) = R(31);
    LFS(1, F_7);
    R(4) = 0;
    BL(0x809E6E6Cu, hle_fn_80027E00);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E6E90: daEnCoinJugem_c::doDelete (vtable 0x80AE33E8 + 0x14) */
static void ecj_doDelete(GM_CTX) {
    I2_FN(0x809E6E90u);
    R(3) = R(3) + 1332;
    BL(0x809E6EA4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x809E6EC0: not read further (by use): calls search__7fBase_cFUi; fields + 258, + 2552, + 2556 */
static void ecj_e6ec0(GM_CTX) {
    I2_FN(0x809E6EC0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2556);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(3) + 2552);
        BL(0x809E6EE8u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(3) + 2040);
            R(4) = 0x80430000u;
            STFS(R(31) + AC_POS_X, 0);
            LFS(0, F_7_B354);
            LFS(1, R(3) + 2044);
            STFS(R(31) + AC_POS_Y, 1);
            FS(0, F(1) - F(0));
            LFS(1, R(3) + 2048);
            STFS(R(31) + AC_POS_Z, 1);
            STFS(R(31) + AC_POS_Y, 0);
            R(0) = (int16_t)ld16(base, (R(3) + 258));
            st16(base, (R(31) + AC_ANGLE_Y), R(0));
        }
    }
}

/* 0x809E6F40: daEnCoinJugem_c::initializeState_JugemHold (its StateID's, sinit) */
static void ecj_initializeState_JugemHold(GM_CTX) {
    return;
}

/* 0x809E6F50: daEnCoinJugem_c::finalizeState_JugemHold (its StateID's, sinit) */
static void ecj_finalizeState_JugemHold(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_1920);
    STFS(R(3) + AC_POS_Z, 0);
}

/* 0x809E6F60: daEnCoinJugem_c::executeState_JugemHold (its StateID's, sinit) */
static void ecj_executeState_JugemHold(GM_CTX) {
    R(0) = gm_u8(R(3) + 2556);
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = ECJ_SID_JUGEMTHROW;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809E6F84: (empty; no StateID or vtable here refers to it) (by use) */
static void ecj_noop_e6f84(GM_CTX) {
    return;
}

/* 0x809E6F90: daEnCoinJugem_c::initializeState_Jugemthrow (its StateID's, sinit) */
static void ecj_initializeState_Jugemthrow(GM_CTX) {
    R(4) = 1;
    hle_fn_80027470(ctx, base); return;
}

/* 0x809E6FA0: daEnCoinJugem_c::finalizeState_Jugemthrow (its StateID's, sinit) */
static void ecj_finalizeState_Jugemthrow(GM_CTX) {
    return;
}

/* 0x809E6FB0: daEnCoinJugem_c::executeState_Jugemthrow (its StateID's, sinit) */
static void ecj_executeState_Jugemthrow(GM_CTX) {
    I2_FN(0x809E6FB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1332;
    BL(0x809E6FCCu, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809E6FD4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809E6FDCu, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_0);
    R(4) = 0;
    R(5) = 0;
    BL(0x809E6FF4u, hle_fn_80027B00);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        LFS(0, F_8_F40C);
        R(3) = R(31) + 2256;
        LFS(2, R(31) + AC_POS_Y);
        R(4) = ECJ_DATA_33DC;
        LFS(1, R(31) + AC_POS_Z);
        R(6) = sp + 8;
        LFS(3, R(31) + AC_POS_X);
        FS(0, F(2) + F(0));
        STFS(sp + 8, 3);
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 16, 1);
        STFS(sp + 12, 0);
        R(12) = gm_u32(R(31) + 2256);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E704Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x809E7054u, hle_fn_80027A60);
    R(3) = R(31);
    BL(0x809E705Cu, fn_80036A70);
    R(3) = R(31);
    BL(0x809E7064u, hle_fn_80027D70);
    R(3) = R(31) + 1332;
    BL(0x809E706Cu, hle_calc__9dBg_ctr_cFv);
}

/* 0x809E7080: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc */
static void ecj_e7080(GM_CTX) {
    R(5) = R(3);
    R(3) = 402;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc(ctx, base); return;
}

/* 0x809E70A0: daEnCoinJugem_c::block_hit_init (vtable 0x80AE33E8 + 0x64) */
static void ecj_block_hit_init(GM_CTX) {
    return;
}

/* 0x809E70B0: daEnCoinJugem_c::dtor (vtable 0x80AE33E8 + 0x48) */
static void ecj_dtor(GM_CTX) {
    I2_FN(0x809E70B0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x8D0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809E70F4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809E7108u, hle___dt__Q23EGG6EffectFv);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29) + 2204;
        R(4) = -1;
        BL(0x809E711Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E712Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E713Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 2028;
        R(4) = -1;
        BL(0x809E7148u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1964;
        R(4) = -1;
        BL(0x809E7154u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1900;
        R(4) = -1;
        BL(0x809E7160u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1868;
        R(4) = -1;
        BL(0x809E716Cu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29) + 1688;
            R(4) = -1;
            BL(0x809E7180u, __dt__12TileRendererFv_800145F0);
            if (CMPS(R(29), 0) != 0) {
                R(3) = R(29) + 1332;
                R(4) = -1;
                BL(0x809E7194u, hle___dt__9dBg_ctr_cFv);
                R(3) = R(29);
                R(4) = 0;
                BL(0x809E71A0u, hle___dt__5dEn_cFv);
            }
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809E71B0u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809E71D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ecj_sinit(GM_CTX) {
    I2_FN(0x809E71D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, ECJ_PROFILE);
    R(3) = R(29) + 1544;
    NV_R(27, gm_u32(R(29) + 1544));
    R(6) = R(29) + 1556;
    R(5) = R(29) + 1568;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ECJ_BSS_3B38);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1616;
    R(10) = gm_u32(R(29) + 1556);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1568);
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
    BL(0x809E7254u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, ECJ_DATA_3A68);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809E0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 29584;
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
    BL(0x809E72BCu, __register_global_object_809A2E40);
    R(3) = R(29) + 1580;
    R(6) = R(29) + 1592;
    R(5) = R(29) + 1604;
    NV_R(27, gm_u32(R(29) + 1580));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1652;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1592);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1604);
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
    BL(0x809E731Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 29584;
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
    BL(0x809E7378u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809E7510: the profile's build (EN_COIN_JUMP): new daEnCoinJump_c, its constructor inlined (the vtable 0x80AE3AAC) */
static void en_build(GM_CTX) {
    I2_FN(0x809E7510u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2280;
    BL(0x809E752Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809E753Cu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809E7550u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(29) + 1688;
        R(4) = EN_DATA_D508;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809E7564u, __ct__12TileRendererFv_800145B0);
        R(3) = R(29) + 1868;
        R(4) = D_80302D78;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809E7578u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1896, R(30));
        R(3) = R(29) + 1900;
        BL(0x809E7588u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1964;
        BL(0x809E7590u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2028;
        BL(0x809E7598u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 2092);
        R(3) = R(28);
        BL(0x809E75A4u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(27, R(29) + 2148);
        NV_R(31, EN_DATA_5DC0);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        BL(0x809E75BCu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 2204, R(3));
        R(3) = R(29) + 2216;
        gm_set_u32(R(29) + 2208, R(30));
        gm_set_u32(R(29) + 2212, R(30));
        BL(0x809E75DCu, hle___ct__12mAllocator_cFv);
        R(4) = D_80329578;
        gm_set_u32(R(29) + 2204, R(4));
        R(3) = EN_VTABLE;
        gm_set_u32(R(29) + 2244, R(30));
        gm_set_u32(R(29) + 96, R(3));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x809E7620: daEnCoinJump_c::create (vtable 0x80AE3AAC + 0x8) */
static void en_create(GM_CTX) {
    I2_FN(0x809E7620u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    LFS(0, F_7_B354);
    NV_R(31, EN_RO_F410);
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_Y);
    R(0) = gm_u32(R(3) + FB_PARAM);
    FS(0, F(1) - F(0));
    R(4) = R(0) & 0xFu;
    R(0) = rotl32(R(0), 28) & 0xFu;
    gm_set_u32(R(3) + 2268, R(4));
    R(4) = 0;
    gm_set_u32(R(3) + 2272, R(0));
    STFS(R(3) + AC_POS_Y, 0);
    BL(0x809E7670u, hle_fn_800277A0);
    LFS(2, R(31) + 0);
    R(0) = 0;
    LFS(1, R(31) + 4);
    R(3) = R(30);
    LFS(0, R(31) + 8);
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    STFS(R(30) + AC_SCALE_X, 2);
    STFS(R(30) + AC_SCALE_Y, 2);
    STFS(R(30) + AC_SCALE_Z, 2);
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    BL(0x809E76A4u, hle_fn_800272F0);
    R(3) = R(30);
    R(4) = 3;
    BL(0x809E76B0u, hle_fn_80027420);
    R(3) = R(30);
    R(4) = 3;
    BL(0x809E76BCu, hle_fn_80027380);
    R(3) = R(30);
    BL(0x809E76C4u, hle_fn_800273F0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(0) = gm_u32(R(3) + 56);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(31) + 12);
        LFS(0, R(31) + 16);
        STFS(R(30) + 792, 1);
        STFS(R(30) + 796, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EN_SID_JUMP;
    ctx->ctr = R(12);
    { ctx->lr = 0x809E7704u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E7720: daEnCoinJump_c::execute (vtable 0x80AE3AAC + 0x20) */
static void en_execute(GM_CTX) {
    I2_FN(0x809E7720u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2264);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2264, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E7758u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809E7764u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E7780: daEnCoinJump_c::draw (vtable 0x80AE3AAC + 0x2C) */
static void en_draw(GM_CTX) {
    I2_FN(0x809E7780u);
    R(5) = 0x80AD0000u;
    R(4) = 0;
    LFS(1, F_8_F418);
    BL(0x809E779Cu, hle_fn_80027E00);
    R(3) = 1;
}

/* 0x809E77B0: daEnCoinJump_c::doDelete (vtable 0x80AE3AAC + 0x14) */
static void en_doDelete(GM_CTX) {
    I2_FN(0x809E77B0u);
    R(3) = R(3) + 1332;
    BL(0x809E77C4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x809E77E0: daEnCoinJump_c::waterSplashEffect (vtable 0x80AE3AAC + 0xC8) */
static void en_waterSplashEffect(GM_CTX) {
    I2_FN(0x809E77E0u);
    R(5) = 0x80AD0000u;
    R(0) = 0;
    LFS(2, F_0_F414);
    NV_R(31, R(3));
    LFS(0, R(3) + 2260);
    cr_fcmp(ctx, 0, F(0), F(2));
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 236);
        R(6) = 0;
        cr_fcmp(ctx, 0, F(0), F(2));
        if (CR_BIT(ctx, 0)) {
            R(6) = 1;
        }
        R(5) = 0x80AD0000u;
        LFS(2, R(3) + 2260);
        LFS(0, F_0_F414);
        R(3) = 0;
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
        }
        if (CMPS(R(6), R(3)) == 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            R(0) = 1;
            skip_1 = 1;
        }
    }
    if (!skip_1) {
        R(0) = 1;
    }
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x809E7860u, hle__vfC8__13dStageActor_cFP7Point2df);
    }
    LFS(0, R(31) + AC_SPEED_Y);
    STFS(R(31) + 2260, 0);
}

/* 0x809E7880: daEnCoinJump_c::initializeState_Jump (its StateID's, sinit) */
static void en_initializeState_Jump(GM_CTX) {
    I2_FN(0x809E7880u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_F410);
    R(6) = R(31) + 56;
    LFS(1, R(31) + 4);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2268);
    R(5) = gm_u32(R(3) + 2272);
    R(0) = R(4) & 0x6u;
    R(7) = rotl32(R(4), 31) & 0xCu;
    R(0) = R(0) + R(5);
    LFS(2, R(6) + R(7));
    R(4) = R(31) + 24;
    STFS(R(3) + AC_SPEED_Y, 2);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(31) + 72;
    STFS(R(3) + AC_SPEED_X, 0);
    LFS(0, R(4) + R(0));
    R(4) = 0;
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + 2256, 0);
    BL(0x809E78F0u, hle_fn_80027510);
    LFS(0, R(31) + 4);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    LFS(1, R(30) + AC_POS_X);
    LFS(2, R(30) + AC_POS_Y);
    R(3) = gm_u8(R(30) + 911);
    BL(0x809E790Cu, checkWater__5dBc_cFffUcPf_80075270);
    R(0) = R(3) - 1;
    if (CMPU(R(0), 0x1u) <= 0) {
        LFS(1, R(30) + AC_ACCEL_Y);
        R(0) = 1;
        LFS(0, R(30) + AC_SPEED_MAX_Y);
        R(3) = R(30);
        gm_set_u8(R(30) + 1117, (uint8_t)R(0));
        STFS(R(30) + 1264, 1);
        STFS(R(30) + 1268, 0);
        BL(0x809E7938u, hle_fn_80027710);
    } else {
        R(0) = 0;
        gm_set_u8(R(30) + 1117, (uint8_t)R(0));
    }
    R(0) = 0;
    gm_set_u8(R(30) + 1866, (uint8_t)R(0));
    R(3) = R(30);
    BL(0x809E7954u, hle_fn_80027A70);
}

/* 0x809E7970: daEnCoinJump_c::finalizeState_Jump (its StateID's, sinit) */
static void en_finalizeState_Jump(GM_CTX) {
    return;
}

/* 0x809E7980: daEnCoinJump_c::executeState_Jump (its StateID's, sinit) */
static void en_executeState_Jump(GM_CTX) {
    I2_FN(0x809E7980u);
    NV_R(31, R(3));
    R(3) = R(3) + 1332;
    BL(0x809E799Cu, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809E79A4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809E79ACu, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x809E79B4u, hle_fn_80027A70);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(31) + 2256);
        R(3) = R(31);
        R(4) = 1;
        R(5) = 0;
        BL(0x809E79D0u, hle_fn_80027B00);
        R(0) = R(3) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(31) + 2256);
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                STFS(R(31) + 2256, 0);
            }
        }
        R(3) = R(31);
        BL(0x809E79F4u, hle_fn_80065110);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x809E7A04u, hle_fn_80027D00);
        }
    }
    R(3) = R(31);
    BL(0x809E7A0Cu, hle_fn_80027A60);
    R(3) = R(31);
    BL(0x809E7A14u, hle_fn_800276B0);
    R(3) = R(31);
    BL(0x809E7A1Cu, hle_fn_80027D70);
    R(3) = R(31) + 1332;
    BL(0x809E7A24u, hle_calc__9dBg_ctr_cFv);
}

/* 0x809E7A40: daEnCoinJump_c::block_hit_init (vtable 0x80AE3AAC + 0x64) */
static void en_block_hit_init(GM_CTX) {
    return;
}

/* 0x809E7A50: daEnCoinJump_c::isQuakeDamage (vtable 0x80AE3AAC + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void en_isQuakeDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x809E7A60: daEnCoinJump_c::dtor (vtable 0x80AE3AAC + 0x48) */
static void en_dtor(GM_CTX) {
    I2_FN(0x809E7A60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 2204;
        BL(0x809E7A94u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E7AA4u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E7AB4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 2028;
        R(4) = -1;
        BL(0x809E7AC0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1964;
        R(4) = -1;
        BL(0x809E7ACCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1900;
        R(4) = -1;
        BL(0x809E7AD8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1868;
        R(4) = -1;
        BL(0x809E7AE4u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1688;
            R(4) = -1;
            BL(0x809E7AF8u, __dt__12TileRendererFv_800145F0);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30) + 1332;
                R(4) = -1;
                BL(0x809E7B0Cu, hle___dt__9dBg_ctr_cFv);
                R(3) = R(30);
                R(4) = 0;
                BL(0x809E7B18u, hle___dt__5dEn_cFv);
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809E7B28u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809E7B50: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void en_sinit(GM_CTX) {
    I2_FN(0x809E7B50u);
    gptr sp = gm_frame_sp;
    R(7) = EN_PROFILE;
    R(3) = R(7) + 1536;
    R(6) = R(7) + 1548;
    R(5) = R(7) + 1560;
    R(4) = R(7) + 1572;
    NV_R(29, 0x80B10000u);
    NV_R(30, gm_u32(R(7) + 1536));
    R(10) = gm_u32(R(7) + 1548);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 15304;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 1560);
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
    BL(0x809E7BD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 15304;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, EN_DATA_40E4);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_809E7C60;
    R(9) = gm_u32(sp + 24);
    R(5) = EN_BSS_3BB8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 15304, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E7C40u, __register_global_object_809A2E40);
}

/* 0x809E7DE0: the profile's build (EN_COIN_VOLT): new daEnCoinVolt_c, its constructor inlined (the vtable 0x80AE4124) */
static void ecv_build(GM_CTX) {
    I2_FN(0x809E7DE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 2792;
    BL(0x809E7DFCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809E7E0Cu, hle___ct__5dEn_cFv);
        R(3) = R(27) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E7E20u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(27) + 1688;
        R(4) = ECV_DATA_D508;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E7E34u, __ct__12TileRendererFv_800145B0);
        R(3) = R(27) + 1868;
        R(4) = D_80302D78;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E7E48u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, 0);
        gm_set_u32(R(27) + 1896, R(28));
        R(3) = R(27) + 1900;
        BL(0x809E7E58u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 1964;
        BL(0x809E7E60u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2028;
        BL(0x809E7E68u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(31, R(27) + 2092);
        R(3) = R(31);
        BL(0x809E7E74u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(30, R(27) + 2148);
        NV_R(29, ECV_DATA_5DC0);
        gm_set_u32(R(31) + 0, R(29));
        R(3) = R(30);
        BL(0x809E7E8Cu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(30) + 0, R(29));
        NV_R(30, D_803295D8);
        R(3) = R(27) + 2216;
        gm_set_u32(R(27) + 2204, R(30));
        gm_set_u32(R(27) + 2208, R(28));
        gm_set_u32(R(27) + 2212, R(28));
        BL(0x809E7EACu, hle___ct__12mAllocator_cFv);
        NV_R(31, D_80329578);
        gm_set_u32(R(27) + 2204, R(31));
        R(4) = ECV_DATA_1BB4;
        R(3) = R(27) + 2256;
        gm_set_u32(R(27) + 2244, R(28));
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E7ED0u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(27) + 2284, R(28));
        R(3) = R(27) + 2288;
        BL(0x809E7EDCu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2352;
        BL(0x809E7EE4u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2416;
        BL(0x809E7EECu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(26, R(27) + 2480);
        R(3) = R(26);
        BL(0x809E7EF8u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(25, R(27) + 2536);
        gm_set_u32(R(26) + 0, R(29));
        R(3) = R(25);
        BL(0x809E7F08u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(25) + 0, R(29));
        R(3) = R(27) + 2604;
        gm_set_u32(R(27) + 2592, R(30));
        gm_set_u32(R(27) + 2596, R(28));
        gm_set_u32(R(27) + 2600, R(28));
        BL(0x809E7F20u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 2592, R(31));
        R(3) = ECV_VTABLE;
        gm_set_u32(R(27) + 2632, R(28));
        gm_set_u32(R(27) + 2636, R(28));
        gm_set_u32(R(27) + 2640, R(28));
        gm_set_u32(R(27) + 96, R(3));
        gm_set_u32(R(27) + 2756, R(28));
        gm_set_u32(R(27) + 2760, R(28));
    }
    R(11) = sp + 48;
    R(3) = R(27);
}

/* 0x809E7F60: daEnCoinVolt_c::create (vtable 0x80AE4124 + 0x8) */
static void ecv_create(GM_CTX) {
    I2_FN(0x809E7F60u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, 0x80430000u);
    NV_R(29, ECV_RO_F460);
    LFS(3, R(3) + AC_POS_Y);
    LFS(4, R(3) + AC_POS_X);
    FU(0) = FU(3) ^ 0x8000000000000000ull;
    LFS(2, R(3) + AC_POS_Z);
    FU(1) = fctiw_bits(F(4), 1);
    STFS(R(3) + 1768, 4);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    R(5) = gm_u32(sp + 20);
    STFS(R(3) + 1772, 3);
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    STFS(R(3) + 1776, 2);
    R(3) = gm_u32(R(6) - 25136);
    R(6) = gm_u8(R(30) - 25304);
    BL(0x809E7FD8u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = 2;
        R(4) = gm_u32(R(4) - 25324);
        R(0) = gm_u8(R(4) + 0);
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 0, (uint8_t)R(0));
        return;
    }
    R(5) = gm_u32(R(31) + FB_PARAM);
    R(4) = 0;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(0) = rotl32(R(5), 28) & 0x7u;
    LFS(0, R(31) + AC_POS_X);
    gm_set_u32(sp + 20, R(0));
    R(3) = R(5) & 0xFu;
    LFS(4, R(29) + 0);
    R(0) = rotl32(R(5), 4) & 0xFu;
    LFS(2, R(31) + AC_POS_Y);
    NV_R(28, rotl32(R(5), 24) & 0x1u);
    FS(3, F(0) + F(4));
    { uint32_t ea_ = (R(29) + 24); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(2, F(2) - F(4));
    STFS(R(31) + AC_POS_X, 3);
    FS(0, F(0) - F(1));
    STFS(R(31) + AC_POS_Y, 2);
    gm_set_u32(R(31) + 1808, R(4));
    gm_set_u32(R(31) + 2768, R(3));
    STFS(R(31) + 2776, 0);
    gm_set_u8(R(31) + 2780, (uint8_t)R(0));
    gm_set_u32(R(31) + 2764, R(4));
    R(0) = gm_u8(R(30) - 25304);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(29) + 4);
        STFS(R(31) + AC_POS_Z, 0);
    } else {
        LFS(0, R(29) + 8);
        STFS(R(31) + AC_POS_Z, 0);
    }
    if (CMPS(R(28), 0) != 0) {
        LFS(0, R(29) + 4);
        STFS(R(31) + AC_POS_Z, 0);
        STFS(R(31) + 1776, 0);
    }
    R(0) = gm_u32(R(31) + 2768);
    if (CMPU(R(0), 0x1u) <= 0) {
        LFS(0, R(31) + AC_POS_X);
        STFS(R(31) + 2772, 0);
    } else {
        LFS(0, R(31) + AC_POS_Y);
        STFS(R(31) + 2772, 0);
    }
    LFS(0, R(29) + 12);
    R(0) = 0;
    gm_set_u8(R(31) + 877, (uint8_t)R(0));
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(31) + 2756);
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    NV_R(30, gm_u32(DBG_C_M_BG_P));
    if (CMPU(R(30), R(4)) != 0) {
        if (CMPS(R(4), 0) != 0) {
            { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(4) + 100;
            R(4) = R(31) + 2756;
            BL(0x809E80FCu, hle_fn_80161800);
        }
        if (CMPS(R(30), 0) != 0) {
            { uint32_t a_ = R(30); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(30) + 100;
            R(4) = R(31) + 2756;
            BL(0x809E811Cu, hle_fn_80161750);
        }
    }
    R(3) = gm_u32(R(31) + 2756);
    R(4) = 0;
    BL(0x809E8128u, hle_getTileRendererList__7dBgGm_cFi);
    R(4) = R(31) + 1688;
    BL(0x809E8130u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
    LFS(0, R(31) + 1772);
    R(0) = 30;
    st16(base, (R(31) + 1696), R(0));
    R(3) = R(31) + 1688;
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    LFS(1, R(31) + 1768);
    LFS(3, R(31) + AC_POS_Z);
    BL(0x809E8150u, setPosition__12TileRendererFfff_800146B0);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    R(3) = R(31);
    if (!CR_BIT(ctx, 2)) {
        R(4) = D_8042BB18;
        R(4) = gm_u8(R(4) + R(28));
    } else {
        R(4) = 1;
    }
    BL(0x809E8174u, hle_fn_80027310);
    LFS(0, R(29) + 20);
    R(0) = 0;
    LFS(2, R(29) + 16);
    R(4) = D_809E2040;
    LFS(1, R(29) + 0);
    gm_set_u32(R(31) + 1744, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + 1748, R(4));
    gm_set_u32(R(31) + 1752, R(0));
    gm_set_u32(R(31) + 1396, R(0));
    gm_set_u32(R(31) + 1400, R(4));
    gm_set_u32(R(31) + 1404, R(0));
    STFS(R(31) + 800, 2);
    STFS(R(31) + 804, 1);
    STFS(R(31) + 792, 0);
    STFS(R(31) + 796, 0);
    BL(0x809E81BCu, hle_fn_3_45560);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ECV_SID_SEARCHID;
        ctx->ctr = R(12);
        { ctx->lr = 0x809E81E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31);
        BL(0x809E81F0u, hle_fn_3_455C0);
        R(3) = R(31);
        BL(0x809E81F8u, hle_fn_3_455D0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353930;
        ctx->ctr = R(12);
        { ctx->lr = 0x809E8214u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x809E8240: daEnCoinVolt_c::execute (vtable 0x80AE4124 + 0x20) */
static void ecv_execute(GM_CTX) {
    I2_FN(0x809E8240u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2764);
    if (CMPS(R(0), 0) != 0) {
        BL(0x809E8264u, hle_fn_3_455D0);
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E8278u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1332;
    BL(0x809E8280u, hle_calc__9dBg_ctr_cFv);
    R(3) = 0x80AD0000u;
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, F_8_F460);
    R(3) = R(31) + 1688;
    LFS(2, R(31) + AC_POS_X);
    FS(0, F(1) + F(0));
    LFS(3, R(31) + AC_POS_Z);
    FS(1, F(2) - F(1));
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809E82A8u, setPosition__12TileRendererFfff_800146B0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E82C0: daEnCoinVolt_c::draw (vtable 0x80AE4124 + 0x2C) */
static void ecv_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809E82D0: daEnCoinVolt_c::doDelete (vtable 0x80AE4124 + 0x14) */
static void ecv_doDelete(GM_CTX) {
    I2_FN(0x809E82D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2756);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x809E82FCu, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x809E8304u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1332;
    BL(0x809E830Cu, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E8330: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 2780 */
static void ecv_e8330(GM_CTX) {
    I2_FN(0x809E8330u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 572;
        BL(0x809E836Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 2780);
        R(0) = gm_u8(R(3) + 1080);
        if (CMPU(R(4), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x809E8390: not read further (by use): no calls */
static void ecv_e8390(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 2764, R(0));
}

/* 0x809E83A0: not read further (by use): calls search__7fBase_cFUi; fields + 2764, + 2768, + 2772, + 2776 */
static void ecv_e83a0(GM_CTX) {
    I2_FN(0x809E83A0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 2764);
    BL(0x809E83BCu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = gm_u32(R(31) + 2768);
    LFS(1, R(3) + 1076);
    LFS(0, R(31) + 2776);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(1, F(1) * F(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            LFS(0, R(31) + 2772);
            FS(0, F(0) - F(1));
            STFS(R(31) + AC_POS_X, 0);
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            LFS(0, R(31) + 2772);
            FS(0, F(0) + F(1));
            STFS(R(31) + AC_POS_Y, 0);
            return;
        }
        LFS(0, R(31) + 2772);
        FS(0, F(0) - F(1));
        STFS(R(31) + AC_POS_Y, 0);
        return;
    }
    LFS(0, R(31) + 2772);
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_X, 0);
}

/* 0x809E8440: daEnCoinVolt_c::initializeState_SearchID (its StateID's, sinit) */
static void ecv_initializeState_SearchID(GM_CTX) {
    return;
}

/* 0x809E8450: daEnCoinVolt_c::finalizeState_SearchID (its StateID's, sinit) */
static void ecv_finalizeState_SearchID(GM_CTX) {
    return;
}

/* 0x809E8460: daEnCoinVolt_c::executeState_SearchID (its StateID's, sinit) */
static void ecv_executeState_SearchID(GM_CTX) {
    I2_FN(0x809E8460u);
    NV_R(31, R(3));
    BL(0x809E8478u, hle_fn_3_45560);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809E848Cu, hle_fn_3_455C0);
        R(3) = R(31);
        BL(0x809E8494u, hle_fn_3_455D0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353930;
        ctx->ctr = R(12);
        { ctx->lr = 0x809E84B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809E84D0: daEnCoinVolt_c::dtor (vtable 0x80AE4124 + 0x48) */
static void ecv_dtor(GM_CTX) {
    I2_FN(0x809E84D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0xAC4u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 2756);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 2756;
            BL(0x809E8520u, hle_fn_80161800);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        { uint32_t a_ = R(30); R(0) = a_ + 0xA4Cu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 2636);
            if (CMPS(R(3), 0) != 0) {
                { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(3) + 100;
                R(4) = R(30) + 2636;
                BL(0x809E8554u, hle_fn_80161800);
            }
        }
        R(3) = R(30) + 2592;
        R(4) = -1;
        BL(0x809E8560u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x9E8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E8570u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x9B0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E8580u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 2416;
        R(4) = -1;
        BL(0x809E858Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2352;
        R(4) = -1;
        BL(0x809E8598u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2288;
        R(4) = -1;
        BL(0x809E85A4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2256;
        R(4) = -1;
        BL(0x809E85B0u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 2204;
            R(4) = -1;
            BL(0x809E85C4u, hle___dt__Q23m3d11anmTexSrt_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809E85D4u, hle___dt__Q23m3d6fanm_cFv);
            }
            { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809E85E4u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 2028;
            R(4) = -1;
            BL(0x809E85F0u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1964;
            R(4) = -1;
            BL(0x809E85FCu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1900;
            R(4) = -1;
            BL(0x809E8608u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1868;
            R(4) = -1;
            BL(0x809E8614u, __dt__16dHeapAllocator_cFv_80069060);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30) + 1688;
                R(4) = -1;
                BL(0x809E8628u, __dt__12TileRendererFv_800145F0);
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(30) + 1332;
                    R(4) = -1;
                    BL(0x809E863Cu, hle___dt__9dBg_ctr_cFv);
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x809E8648u, hle___dt__5dEn_cFv);
                }
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809E8658u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809E8680: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ecv_sinit(GM_CTX) {
    I2_FN(0x809E8680u);
    gptr sp = gm_frame_sp;
    R(7) = ECV_PROFILE;
    R(3) = R(7) + 1536;
    R(6) = R(7) + 1548;
    R(5) = R(7) + 1560;
    R(4) = R(7) + 1572;
    NV_R(29, 0x80B10000u);
    NV_R(30, gm_u32(R(7) + 1536));
    R(10) = gm_u32(R(7) + 1548);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 15368;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 1560);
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
    BL(0x809E8704u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 15368;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, ECV_DATA_4760);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_809E8790;
    R(9) = gm_u32(sp + 24);
    R(5) = ECV_BSS_3BF8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 15368, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E8770u, __register_global_object_809A2E40);
}

/* 0x809E8910: the profile's build (EN_COIN_WATER): new daEnCoinWater_c, its constructor inlined (the vtable 0x80AE47A4) */
static void ecw_build(GM_CTX) {
    I2_FN(0x809E8910u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 2784;
    BL(0x809E892Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809E893Cu, hle___ct__5dEn_cFv);
        R(3) = R(27) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E8950u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(27) + 1688;
        R(4) = ECW_DATA_D508;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E8964u, __ct__12TileRendererFv_800145B0);
        R(3) = R(27) + 1868;
        R(4) = D_80302D78;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E8978u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, 0);
        gm_set_u32(R(27) + 1896, R(28));
        R(3) = R(27) + 1900;
        BL(0x809E8988u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 1964;
        BL(0x809E8990u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2028;
        BL(0x809E8998u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(31, R(27) + 2092);
        R(3) = R(31);
        BL(0x809E89A4u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(30, R(27) + 2148);
        NV_R(29, ECW_DATA_5DC0);
        gm_set_u32(R(31) + 0, R(29));
        R(3) = R(30);
        BL(0x809E89BCu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(30) + 0, R(29));
        NV_R(30, D_803295D8);
        R(3) = R(27) + 2216;
        gm_set_u32(R(27) + 2204, R(30));
        gm_set_u32(R(27) + 2208, R(28));
        gm_set_u32(R(27) + 2212, R(28));
        BL(0x809E89DCu, hle___ct__12mAllocator_cFv);
        NV_R(31, D_80329578);
        gm_set_u32(R(27) + 2204, R(31));
        R(4) = ECW_DATA_1BB4;
        R(3) = R(27) + 2256;
        gm_set_u32(R(27) + 2244, R(28));
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E8A00u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(27) + 2284, R(28));
        R(3) = R(27) + 2288;
        BL(0x809E8A0Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2352;
        BL(0x809E8A14u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2416;
        BL(0x809E8A1Cu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(26, R(27) + 2480);
        R(3) = R(26);
        BL(0x809E8A28u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(25, R(27) + 2536);
        gm_set_u32(R(26) + 0, R(29));
        R(3) = R(25);
        BL(0x809E8A38u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(25) + 0, R(29));
        R(3) = R(27) + 2604;
        gm_set_u32(R(27) + 2592, R(30));
        gm_set_u32(R(27) + 2596, R(28));
        gm_set_u32(R(27) + 2600, R(28));
        BL(0x809E8A50u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 2592, R(31));
        R(3) = ECW_VTABLE;
        gm_set_u32(R(27) + 2632, R(28));
        gm_set_u32(R(27) + 2636, R(28));
        gm_set_u32(R(27) + 2640, R(28));
        gm_set_u32(R(27) + 96, R(3));
        gm_set_u32(R(27) + 2756, R(28));
        gm_set_u32(R(27) + 2760, R(28));
    }
    R(11) = sp + 48;
    R(3) = R(27);
}

/* 0x809E8A90: daEnCoinWater_c::create (vtable 0x80AE47A4 + 0x8) */
static void ecw_create(GM_CTX) {
    I2_FN(0x809E8A90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, ECW_RO_F480);
    NV_R(29, R(3));
    R(6) = gm_u8(D_80429D28);
    if (CMPS(R(6), 0) != 0) {
        LFS(0, R(30) + 8);
        STFS(R(3) + 180, 0);
    } else {
        LFS(0, R(30) + 12);
        STFS(R(3) + 180, 0);
    }
    LFS(3, R(3) + 176);
    NV_R(31, 0x80430000u);
    LFS(4, R(3) + 172);
    FU(0) = FU(3) ^ 0x8000000000000000ull;
    LFS(2, R(3) + 180);
    FU(1) = fctiw_bits(F(4), 1);
    STFS(R(3) + 1768, 4);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    R(5) = gm_u32(sp + 20);
    STFS(R(3) + 1772, 3);
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    STFS(R(3) + 1776, 2);
    R(3) = gm_u32(R(31) - 25136);
    BL(0x809E8B20u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = 2;
        R(4) = gm_u32(R(4) - 25324);
        R(0) = gm_u8(R(4) + 0);
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 0, (uint8_t)R(0));
        return;
    }
    LFS(0, R(29) + AC_POS_X);
    LFS(4, R(30) + 16);
    R(4) = R(29);
    LFS(2, R(29) + AC_POS_Y);
    R(3) = R(29) + 1332;
    LFS(1, R(30) + 20);
    FS(3, F(0) + F(4));
    LFS(0, R(30) + 24);
    FS(2, F(2) - F(4));
    STFS(R(29) + AC_POS_X, 3);
    R(5) = ECW_BSS_3C78;
    R(6) = 1;
    STFS(R(29) + AC_POS_Y, 2);
    R(7) = 0;
    R(8) = 0;
    STFS(R(29) + AC_SCALE_X, 1);
    STFS(R(29) + AC_SCALE_Y, 1);
    STFS(R(29) + AC_SCALE_Z, 1);
    STFS(R(29) + 208, 0);
    STFS(R(29) + 212, 0);
    BL(0x809E8B9Cu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 5;
    gm_set_u32(R(29) + 1536, R(0));
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(29) + 2756);
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(29) + 1554, (uint8_t)R(0));
    NV_R(31, gm_u32(R(31) - 25136));
    if (CMPU(R(31), R(4)) != 0) {
        if (CMPS(R(4), 0) != 0) {
            { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(4) + 100;
            R(4) = R(29) + 2756;
            BL(0x809E8BE0u, hle_fn_80161800);
        }
        if (CMPS(R(31), 0) != 0) {
            { uint32_t a_ = R(31); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(31) + 100;
            R(4) = R(29) + 2756;
            BL(0x809E8C00u, hle_fn_80161750);
        }
    }
    R(3) = gm_u32(R(29) + 2756);
    R(4) = 0;
    BL(0x809E8C0Cu, hle_getTileRendererList__7dBgGm_cFi);
    R(4) = R(29) + 1688;
    BL(0x809E8C14u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
    LFS(1, R(30) + 16);
    R(0) = 30;
    LFS(0, R(29) + AC_POS_Y);
    R(3) = R(29) + 1688;
    LFS(2, R(29) + AC_POS_X);
    FS(0, F(1) + F(0));
    st16(base, (R(29) + 1696), R(0));
    FS(1, F(2) - F(1));
    LFS(3, R(29) + AC_POS_Z);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809E8C40u, setPosition__12TileRendererFfff_800146B0);
    R(3) = R(29);
    BL(0x809E8C48u, hle_fn_3_45FA0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ECW_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809E8C64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809E8C90: daEnCoinWater_c::execute (vtable 0x80AE47A4 + 0x20) */
static void ecw_execute(GM_CTX) {
    I2_FN(0x809E8C90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1332;
    BL(0x809E8CACu, hle_release__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809E8CC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809E8CC8u, hle_fn_3_46110);
    R(3) = R(31) + 1332;
    BL(0x809E8CD0u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809E8CD8u, hle_fn_3_45FA0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809E8CE4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E8D00: daEnCoinWater_c::draw (vtable 0x80AE47A4 + 0x2C) */
static void ecw_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809E8D10: daEnCoinWater_c::doDelete (vtable 0x80AE47A4 + 0x14) */
static void ecw_doDelete(GM_CTX) {
    I2_FN(0x809E8D10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2756);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x809E8D3Cu, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x809E8D44u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1332;
    BL(0x809E8D4Cu, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E8D70: not read further (by use): calls setPosition__12TileRendererFfff, fn_800146F0; fields + 172, + 176, + 180, + 220, + 260 */
static void ecw_e8d70(GM_CTX) {
    I2_FN(0x809E8D70u);
    R(4) = 0x80AD0000u;
    LFS(1, F_8_F490);
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    LFS(3, R(3) + AC_POS_Z);
    FS(1, F(2) - F(1));
    R(3) = R(3) + 1688;
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809E8DACu, setPosition__12TileRendererFfff_800146B0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 1688;
    LFS(1, R(31) + AC_SCALE_X);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(4) = (int16_t)R(0);
    BL(0x809E8DC4u, fn_800146F0);
}

/* 0x809E8DE0: not read further (by use): no calls; fields + 260, + 2768 */
static void ecw_e8de0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(4) = 0;
    int skip_2 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        if (CMPS(R(0), 1024) < 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            R(4) = 1;
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        if (CMPS(R(0), -1024) <= 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(4) = (int16_t)ld16(base, (R(3) + 2768));
        R(0) = R(4) - 16;
        st16(base, (R(3) + 2768), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if ((CR_BIT(ctx, 1))) return;
        R(0) = 0;
        st16(base, (R(3) + 2768), R(0));
        return;
    }
    R(4) = (int16_t)ld16(base, (R(3) + 2768));
    R(0) = R(4) + 16;
    st16(base, (R(3) + 2768), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), 256) < 0) return;
    R(0) = 256;
    st16(base, (R(3) + 2768), R(0));
}

/* 0x809E8E60: not read further (by use): calls ecw_e8de0; fields + 260, + 2768, + 2770 */
static void ecw_e8e60(GM_CTX) {
    I2_FN(0x809E8E60u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 2770);
    BL(0x809E8E7Cu, hle_fn_3_46010);
    R(0) = gm_u8(R(31) + 2770);
    if (CMPS(R(0), 0) == 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 2768));
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = R(3) + R(0);
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(31) + 2770, (uint8_t)R(0));
        return;
    }
    R(3) = (int16_t)ld16(base, (R(31) + 2768));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(0) - R(3);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 2770, (uint8_t)R(0));
    }
}

/* 0x809E8EE0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf, ecw_e8e60; fields + 1564, + 2764, + 2766, + 2772, + 2776 */
static void ecw_e8ee0(GM_CTX) {
    I2_FN(0x809E8EE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, ECW_RO_F480);
    R(4) = gm_u32(R(4) - 25280);
    R(5) = gm_u32(R(5) - 25136);
    R(0) = gm_u32(R(4) + 44);
    R(4) = R(5) + 0x90000u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(31, R(4) - 316);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 2772);
        if (CMPS(R(4), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(3) + 2776, R(4));
            st16(base, (R(3) + 2766), R(0));
            st16(base, (R(3) + 2764), R(0));
        }
    }
    R(0) = gm_u32(R(3) + 2776);
    LFS(1, R(30) + 24);
    if (CMPS(R(0), 0) != 0) {
        if (CR_BIT(ctx, 0)) {
            R(4) = (int16_t)ld16(base, (R(3) + 2766));
            R(0) = R(4) - 1024;
            st16(base, (R(3) + 2766), R(0));
        } else {
            R(4) = (int16_t)ld16(base, (R(3) + 2766));
            R(0) = R(4) + 1024;
            st16(base, (R(3) + 2766), R(0));
        }
        R(4) = ld16(base, (R(3) + 2764));
        R(0) = R(4) + 1024;
        st16(base, (R(3) + 2764), R(0));
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x8000u) >= 0) {
            R(0) = 0;
            st16(base, (R(3) + 2764), R(0));
            gm_set_u32(R(3) + 2776, R(0));
            st16(base, (R(3) + 2766), R(0));
        }
        R(0) = (int16_t)ld16(base, (R(3) + 2766));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(30) + 28);
        FS(1, F(0) * F(1));
        BL(0x809E8FBCu, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, R(30) + 32);
        FS(1, F(0) * F(1));
    }
    LFS(0, R(31) + 1564);
    R(3) = R(31);
    FS(0, F(31) + F(0));
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
    BL(0x809E8FDCu, hle_fn_3_46090);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(0) = gm_u32(R(3) + 44);
    gm_set_u32(R(31) + 2772, R(0));
}

/* 0x809E9010: not read further (by use): calls CoinGetBitSet__5dBg_cFUsUsi, Delete__7fBase_cFv, entry__9dBg_ctr_cFv; fields + 911, + 1548, + 1768, + 1772 */
static void ecw_e9010(GM_CTX) {
    I2_FN(0x809E9010u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1548);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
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
        BL(0x809E906Cu, hle_CoinGetBitSet__5dBg_cFUsUsi);
        R(3) = R(31);
        BL(0x809E9074u, hle_Delete__7fBase_cFv);
    } else {
        R(3) = R(3) + 1332;
        BL(0x809E9080u, hle_entry__9dBg_ctr_cFv);
    }
}

/* 0x809E90A0: daEnCoinWater_c::initializeState_Wait (its StateID's, sinit) */
static void ecw_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809E90B0: daEnCoinWater_c::finalizeState_Wait (its StateID's, sinit) */
static void ecw_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809E90C0: daEnCoinWater_c::executeState_Wait (its StateID's, sinit) */
static void ecw_executeState_Wait(GM_CTX) {
    hle_fn_3_46240(ctx, base); return;
}

/* 0x809E90D0: daEnCoinWater_c::dtor (vtable 0x80AE47A4 + 0x48) */
static void ecw_dtor(GM_CTX) {
    I2_FN(0x809E90D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0xAC4u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 2756);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 2756;
            BL(0x809E9120u, hle_fn_80161800);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        { uint32_t a_ = R(30); R(0) = a_ + 0xA4Cu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 2636);
            if (CMPS(R(3), 0) != 0) {
                { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(3) + 100;
                R(4) = R(30) + 2636;
                BL(0x809E9154u, hle_fn_80161800);
            }
        }
        R(3) = R(30) + 2592;
        R(4) = -1;
        BL(0x809E9160u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x9E8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E9170u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x9B0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E9180u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 2416;
        R(4) = -1;
        BL(0x809E918Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2352;
        R(4) = -1;
        BL(0x809E9198u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2288;
        R(4) = -1;
        BL(0x809E91A4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2256;
        R(4) = -1;
        BL(0x809E91B0u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 2204;
            R(4) = -1;
            BL(0x809E91C4u, hle___dt__Q23m3d11anmTexSrt_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809E91D4u, hle___dt__Q23m3d6fanm_cFv);
            }
            { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809E91E4u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 2028;
            R(4) = -1;
            BL(0x809E91F0u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1964;
            R(4) = -1;
            BL(0x809E91FCu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1900;
            R(4) = -1;
            BL(0x809E9208u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1868;
            R(4) = -1;
            BL(0x809E9214u, __dt__16dHeapAllocator_cFv_80069060);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30) + 1688;
                R(4) = -1;
                BL(0x809E9228u, __dt__12TileRendererFv_800145F0);
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(30) + 1332;
                    R(4) = -1;
                    BL(0x809E923Cu, hle___dt__9dBg_ctr_cFv);
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x809E9248u, hle___dt__5dEn_cFv);
                }
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809E9258u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809E9280: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ecw_sinit(GM_CTX) {
    I2_FN(0x809E9280u);
    gptr sp = gm_frame_sp;
    R(7) = ECW_PROFILE;
    R(3) = R(7) + 1536;
    R(6) = R(7) + 1548;
    R(5) = R(7) + 1560;
    R(4) = R(7) + 1572;
    NV_R(31, ECW_RO_F480);
    NV_R(30, ECW_BSS_3C38);
    NV_R(28, gm_u32(R(7) + 1536));
    R(10) = gm_u32(R(7) + 1548);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(30) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 1560);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 24, R(28));
    gm_set_u32(sp + 28, R(12));
    gm_set_u32(sp + 32, R(11));
    gm_set_u32(sp + 36, R(10));
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(8));
    gm_set_u32(sp + 48, R(7));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(0));
    BL(0x809E9314u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 16;
    NV_R(29, gm_u32(sp + 48));
    NV_R(28, ECW_DATA_4DDC);
    R(12) = gm_u32(sp + 52);
    R(11) = gm_u32(sp + 56);
    R(4) = D_809E93D0;
    R(10) = gm_u32(sp + 36);
    R(5) = R(30) + 0;
    R(9) = gm_u32(sp + 40);
    R(8) = gm_u32(sp + 44);
    R(7) = gm_u32(sp + 24);
    R(6) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 32);
    gm_set_u32(R(30) + 16, R(28));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809E937Cu, __register_global_object_809A2E40);
    LFS(2, R(31) + 36);
    R(3) = R(30) + 64;
    LFS(1, R(31) + 16);
    LFS(0, R(31) + 40);
    STFS(R(30) + 64, 2);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 12, 0);
    NV_R(31, gm_u32(sp + 76));
    NV_R(30, gm_u32(sp + 72));
    NV_R(29, gm_u32(sp + 68));
    NV_R(28, gm_u32(sp + 64));
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
}

/* 0x809E9550: the profile's build (EN_COIN_WIND): new daEnCoinWind_c, its constructor inlined (the vtable 0x80AE4E1C) */
static void encw_build(GM_CTX) {
    I2_FN(0x809E9550u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 2792;
    BL(0x809E956Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809E957Cu, hle___ct__5dEn_cFv);
        R(3) = R(27) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E9590u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(27) + 1688;
        R(4) = ENCW_DATA_D508;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E95A4u, __ct__12TileRendererFv_800145B0);
        R(3) = R(27) + 1868;
        R(4) = D_80302D78;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E95B8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, 0);
        gm_set_u32(R(27) + 1896, R(28));
        R(3) = R(27) + 1900;
        BL(0x809E95C8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 1964;
        BL(0x809E95D0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2028;
        BL(0x809E95D8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(31, R(27) + 2092);
        R(3) = R(31);
        BL(0x809E95E4u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(30, R(27) + 2148);
        NV_R(29, ENCW_DATA_5DC0);
        gm_set_u32(R(31) + 0, R(29));
        R(3) = R(30);
        BL(0x809E95FCu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(30) + 0, R(29));
        NV_R(30, D_803295D8);
        R(3) = R(27) + 2216;
        gm_set_u32(R(27) + 2204, R(30));
        gm_set_u32(R(27) + 2208, R(28));
        gm_set_u32(R(27) + 2212, R(28));
        BL(0x809E961Cu, hle___ct__12mAllocator_cFv);
        NV_R(31, D_80329578);
        gm_set_u32(R(27) + 2204, R(31));
        R(4) = ENCW_DATA_1BB4;
        R(3) = R(27) + 2256;
        gm_set_u32(R(27) + 2244, R(28));
        gm_set_u32(R(27) + 96, R(4));
        BL(0x809E9640u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(27) + 2284, R(28));
        R(3) = R(27) + 2288;
        BL(0x809E964Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2352;
        BL(0x809E9654u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 2416;
        BL(0x809E965Cu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(26, R(27) + 2480);
        R(3) = R(26);
        BL(0x809E9668u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(25, R(27) + 2536);
        gm_set_u32(R(26) + 0, R(29));
        R(3) = R(25);
        BL(0x809E9678u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(25) + 0, R(29));
        R(3) = R(27) + 2604;
        gm_set_u32(R(27) + 2592, R(30));
        gm_set_u32(R(27) + 2596, R(28));
        gm_set_u32(R(27) + 2600, R(28));
        BL(0x809E9690u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 2592, R(31));
        R(3) = ENCW_VTABLE;
        gm_set_u32(R(27) + 2632, R(28));
        gm_set_u32(R(27) + 2636, R(28));
        gm_set_u32(R(27) + 2640, R(28));
        gm_set_u32(R(27) + 96, R(3));
    }
    R(11) = sp + 48;
    R(3) = R(27);
}

/* 0x809E96D0: daEnCoinWind_c::create (vtable 0x80AE4E1C + 0x8) */
static void encw_create(GM_CTX) {
    I2_FN(0x809E96D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENCW_RO_F4B0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 8);
        STFS(R(3) + 2784, 0);
    } else {
        LFS(0, R(31) + 12);
        STFS(R(3) + 2784, 0);
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x809E971Cu, hle_fn_800277A0);
    LFS(0, R(31) + 16);
    R(0) = 0;
    gm_set_u8(R(30) + 877, (uint8_t)R(0));
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x809E973Cu, hle_fn_800272F0);
    R(3) = R(30);
    R(4) = 3;
    BL(0x809E9748u, hle_fn_80027380);
    R(3) = R(30);
    BL(0x809E9750u, hle_fn_800273F0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ENCW_SID_WINDMOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x809E976Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E9790: daEnCoinWind_c::execute (vtable 0x80AE4E1C + 0x20) */
static void encw_execute(GM_CTX) {
    I2_FN(0x809E9790u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809E97B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809E97C4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809E97E0: daEnCoinWind_c::draw (vtable 0x80AE4E1C + 0x2C) */
static void encw_draw(GM_CTX) {
    I2_FN(0x809E97E0u);
    R(5) = 0x80430000u;
    R(4) = 0;
    LFS(1, F_7);
    BL(0x809E97FCu, hle_fn_80027E00);
    R(3) = 1;
}

/* 0x809E9810: daEnCoinWind_c::doDelete (vtable 0x80AE4E1C + 0x14) */
static void encw_doDelete(GM_CTX) {
    I2_FN(0x809E9810u);
    R(3) = R(3) + 1332;
    BL(0x809E9824u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x809E9840: daEnCoinWind_c::setDeathInfo_Quake (vtable 0x80AE4E1C + 0x144; the slot's name from NSMBW-Decomp's dEn_c) */
static void encw_setDeathInfo_Quake(GM_CTX) {
    I2_FN(0x809E9840u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E986Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = ENCW_SID_WINDMOVE;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809E9884u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = ENCW_SID_POWDOWN;
            ctx->ctr = R(12);
            { ctx->lr = 0x809E98B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809E98D0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 172, + 258, + 2784 */
static void encw_e98d0(GM_CTX) {
    I2_FN(0x809E98D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = 121;
    BL(0x809E98F0u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_3 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 920);
        LFS(0, R(31) + 2784);
        FS(3, F(0) * F(1));
        FU(0) = FU(3) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        cr_fcmp(ctx, 0, F(0), F(0));
        if (!CR_BIT(ctx, 0)) {
            skip_3 = 1;
        }
        if (!skip_3) {
            skip_3 = 1;
        }
    }
    if (!skip_3) {
        LFS(1, R(3) + 920);
        LFS(0, R(31) + 2784);
        FS(3, F(0) * F(1));
    }
    LFS(0, R(31) + AC_POS_X);
    R(5) = 0x80AD0000u;
    LFS(1, F_2);
    R(4) = 0x80AD0000u;
    FS(2, F(0) + F(3));
    LFS(0, F_1024);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    STFS(R(31) + AC_POS_X, 2);
    LFS(2, R(3) + 916);
    FS(1, F(1) + F(2));
    STFS(R(31) + AC_SPEED_X, 3);
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
    R(0) = R(0) + R(3);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x809E9980: daEnCoinWind_c::initializeState_WindMove (its StateID's, sinit) */
static void encw_initializeState_WindMove(GM_CTX) {
    return;
}

/* 0x809E9990: daEnCoinWind_c::finalizeState_WindMove (its StateID's, sinit) */
static void encw_finalizeState_WindMove(GM_CTX) {
    return;
}

/* 0x809E99A0: daEnCoinWind_c::executeState_WindMove (its StateID's, sinit) */
static void encw_executeState_WindMove(GM_CTX) {
    I2_FN(0x809E99A0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1332;
    BL(0x809E99BCu, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809E99C4u, fn_80036A70);
    R(3) = R(31);
    BL(0x809E99CCu, hle_fn_3_46B00);
    R(3) = R(31) + 1332;
    BL(0x809E99D4u, hle_calc__9dBg_ctr_cFv);
}

/* 0x809E99F0: daEnCoinWind_c::initializeState_PowDown (its StateID's, sinit) */
static void encw_initializeState_PowDown(GM_CTX) {
    I2_FN(0x809E99F0u);
    R(4) = 0;
    NV_R(30, ENCW_RO_F4B0);
    NV_R(29, R(3));
    LFS(1, R(30) + 32);
    R(3) = R(3) + 1332;
    LFS(2, R(30) + 36);
    LFS(3, R(30) + 40);
    LFS(4, R(30) + 16);
    BL(0x809E9A30u, hle_setOfs__9dBg_ctr_cFffffP7mVec3_c);
    LFS(2, R(30) + 20);
    R(3) = 0x10000u;
    R(0) = R(3) - 32768;
    R(9) = 0x80000000u;
    LFS(1, R(30) + 32);
    NV_R(31, 0);
    LFS(0, R(30) + 44);
    R(8) = 4096;
    STFS(R(29) + AC_SPEED_Y, 2);
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(29) + 2756;
    STFS(R(29) + AC_SPEED_MAX_Y, 1);
    R(7) = R(29) + 2768;
    R(6) = 0;
    STFS(R(29) + AC_ACCEL_Y, 0);
    gm_set_u32(R(29) + 2756, R(9));
    gm_set_u32(R(29) + 2760, R(31));
    gm_set_u32(R(29) + 2764, R(8));
    gm_set_u32(R(29) + 2768, R(9));
    gm_set_u32(R(29) + 2772, R(0));
    gm_set_u32(R(29) + 2776, R(0));
    BL(0x809E9A8Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, R(29) + AC_POS_X);
    R(3) = 2;
    STFS(R(29) + 568, 0);
    gm_set_u32(R(29) + 2780, R(31));
    BL(0x809E9AA0u, rndInt__8dGameComFUl_800B2EE0);
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
}

/* 0x809E9AC0: daEnCoinWind_c::finalizeState_PowDown (its StateID's, sinit) */
static void encw_finalizeState_PowDown(GM_CTX) {
    return;
}

/* 0x809E9AD0: daEnCoinWind_c::executeState_PowDown (its StateID's, sinit) */
static void encw_executeState_PowDown(GM_CTX) {
    I2_FN(0x809E9AD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENCW_RO_F4B0);
    NV_R(30, R(3));
    R(3) = R(3) + 1332;
    BL(0x809E9AF8u, hle_release__9dBg_ctr_cFv);
    R(3) = R(30);
    BL(0x809E9B00u, fn_80036A70);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(0) = gm_u32(R(30) + 1856);
    if (CMPS(R(0), 0) == 0) {
        LFS(2, R(30) + AC_SPEED_X);
        LFS(0, R(31) + 56);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(1, R(31) + 60);
            LFS(0, R(31) + 64);
            FS(1, F(2) - F(1));
            STFS(R(30) + AC_SPEED_X, 1);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(0, R(31) + 20);
                STFS(R(30) + AC_SPEED_X, 0);
            }
        }
    }
    R(3) = R(30);
    BL(0x809E9B4Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809E9B54u, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + 2780);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_4 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 16);
        R(3) = R(30) + 492;
        LFS(0, R(31) + 68);
        STFS(sp + 12, 1);
        STFS(sp + 8, 0);
        BL(0x809E9B78u, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            skip_4 = 1;
        }
        if (!skip_4) {
            R(3) = R(30) + 492;
            R(4) = sp + 12;
            BL(0x809E9B8Cu, checkWall__5dBc_cFPf_8006FA40);
            if (CMPS(R(3), 0) != 0) {
                skip_4 = 1;
            }
            if (!skip_4) {
                R(3) = R(30) + 492;
                R(4) = sp + 8;
                BL(0x809E9BA0u, checkWall__5dBc_cFPf_8006FA40);
                if (CMPS(R(3), 0) != 0) {
                    skip_4 = 1;
                }
                if (!skip_4) {
                    R(3) = 1;
                    R(0) = 0;
                    gm_set_u32(R(30) + 2780, R(3));
                    gm_set_u32(R(30) + 2756, R(0));
                    skip_4 = 1;
                }
            }
        }
    }
    if (!skip_4) {
        LFS(1, R(31) + 20);
        R(3) = R(30);
        R(4) = 0;
        R(5) = 1;
        BL(0x809E9BD0u, hle_fn_80027B00);
        if (CMPS(R(3), 1) == 0) {
            R(0) = gm_u32(R(30) + 1856);
            if (CMPS(R(0), 1) == 0) {
                LFS(1, R(31) + 76);
                BL(0x809E9BECu, fn_800B2F10);
                LFS(0, R(31) + 72);
                R(0) = gm_u8(R(30) + 840);
                FS(0, F(0) + F(1));
                if (CMPS(R(0), 0) != 0) {
                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                }
                STFS(R(30) + AC_SPEED_X, 0);
            }
        }
    }
    R(3) = R(30);
    BL(0x809E9C10u, hle_fn_80027D70);
    R(3) = R(30) + 1332;
    BL(0x809E9C18u, hle_calc__9dBg_ctr_cFv);
    R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
    R(0) = R(3) + 1024;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
}

/* 0x809E9C40: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc */
static void encw_e9c40(GM_CTX) {
    R(5) = R(3);
    R(3) = 406;
    R(6) = 0;
    R(7) = 0;
    hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc(ctx, base); return;
}

/* 0x809E9C60: daEnCoinWind_c::isQuakeDamage (vtable 0x80AE4E1C + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void encw_isQuakeDamage(GM_CTX) {
    R(3) = 1;
}

/* 0x809E9C70: daEnCoinWind_c::dtor (vtable 0x80AE4E1C + 0x48) */
static void encw_dtor(GM_CTX) {
    I2_FN(0x809E9C70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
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
                BL(0x809E9CC4u, hle_fn_80161800);
            }
        }
        R(3) = R(30) + 2592;
        R(4) = -1;
        BL(0x809E9CD0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x9E8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E9CE0u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x9B0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809E9CF0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 2416;
        R(4) = -1;
        BL(0x809E9CFCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2352;
        R(4) = -1;
        BL(0x809E9D08u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2288;
        R(4) = -1;
        BL(0x809E9D14u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2256;
        R(4) = -1;
        BL(0x809E9D20u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 2204;
            R(4) = -1;
            BL(0x809E9D34u, hle___dt__Q23m3d11anmTexSrt_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809E9D44u, hle___dt__Q23m3d6fanm_cFv);
            }
            { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809E9D54u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 2028;
            R(4) = -1;
            BL(0x809E9D60u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1964;
            R(4) = -1;
            BL(0x809E9D6Cu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1900;
            R(4) = -1;
            BL(0x809E9D78u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1868;
            R(4) = -1;
            BL(0x809E9D84u, __dt__16dHeapAllocator_cFv_80069060);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30) + 1688;
                R(4) = -1;
                BL(0x809E9D98u, __dt__12TileRendererFv_800145F0);
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(30) + 1332;
                    R(4) = -1;
                    BL(0x809E9DACu, hle___dt__9dBg_ctr_cFv);
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x809E9DB8u, hle___dt__5dEn_cFv);
                }
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809E9DC8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809E9DF0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void encw_sinit(GM_CTX) {
    I2_FN(0x809E9DF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, ENCW_PROFILE);
    R(3) = R(29) + 1536;
    NV_R(27, gm_u32(R(29) + 1536));
    R(6) = R(29) + 1548;
    R(5) = R(29) + 1560;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENCW_BSS_3C98);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1608;
    R(10) = gm_u32(R(29) + 1548);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1560);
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
    BL(0x809E9E74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, ENCW_DATA_54A0);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809F0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 24656;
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
    BL(0x809E9EDCu, __register_global_object_809A2E40);
    R(3) = R(29) + 1572;
    R(6) = R(29) + 1584;
    R(5) = R(29) + 1596;
    NV_R(27, gm_u32(R(29) + 1572));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1648;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1584);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1596);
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
    BL(0x809E9F3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 24656;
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
    BL(0x809E9F98u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809EA130: the profile's build (EN_CRASHER): new daEnCrasher_c, its constructor inlined (the vtable 0x80AE5548) */
static void ec_build(GM_CTX) {
    I2_FN(0x809EA130u);
    R(3) = 1704;
    BL(0x809EA150u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809EA160u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EC_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809EA174u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809EA184u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x809EA190u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EC_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1480;
        gm_set_u32(R(30) + 1472, R(31));
        gm_set_u32(R(30) + 1476, R(31));
        BL(0x809EA1B8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1468, R(3));
        gm_set_u32(R(30) + 1508, R(31));
    }
    R(3) = R(30);
}

/* 0x809EA1F0: daEnCrasher_c::create (vtable 0x80AE5548 + 0x8) */
static void ec_create(GM_CTX) {
    I2_FN(0x809EA1F0u);
    gptr sp = gm_frame_sp;
    NV_R(29, EC_RO_F500);
    NV_R(28, R(3));
    BL(0x809EA21Cu, hle_fn_3_482A0);
    LFS(1, R(29) + 132);
    R(3) = 0x10000u;
    NV_R(31, 0);
    R(10) = 0x20000u;
    NV_R(30, 1);
    LFS(0, R(28) + AC_POS_X);
    R(11) = R(3) - 32768;
    R(0) = R(3) - 16384;
    R(8) = R(10) - 16384;
    R(12) = -32768;
    R(9) = 8192;
    STFS(R(28) + AC_SCALE_X, 1);
    R(4) = R(28);
    R(3) = R(28) + 492;
    STFS(R(28) + AC_SCALE_Y, 1);
    R(5) = R(28) + 1576;
    R(6) = R(28) + 1592;
    R(7) = R(28) + 1604;
    STFS(R(28) + AC_SCALE_Z, 1);
    STFS(R(28) + 1656, 0);
    gm_set_u32(R(28) + 1576, R(30));
    gm_set_u32(R(28) + 1580, R(12));
    gm_set_u32(R(28) + 1584, R(11));
    gm_set_u32(R(28) + 1588, R(31));
    gm_set_u32(R(28) + 1592, R(31));
    gm_set_u32(R(28) + 1596, R(31));
    gm_set_u32(R(28) + 1600, R(10));
    gm_set_u32(R(28) + 1604, R(30));
    gm_set_u32(R(28) + 1608, R(9));
    gm_set_u32(R(28) + 1612, R(8));
    gm_set_u32(R(28) + 1616, R(0));
    BL(0x809EA29Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(28);
    R(3) = R(28) + 328;
    R(5) = R(29) + 96;
    BL(0x809EA2ACu, hle_ActivePhysics_InitWithStruct);
    LFS(1, R(29) + 4);
    R(3) = R(28) + 328;
    LFS(4, R(28) + AC_SCALE_X);
    LFS(0, R(29) + 140);
    FS(3, F(1) * F(4));
    LFS(2, R(29) + 136);
    LFS(1, R(28) + AC_SCALE_Y);
    FS(0, F(0) * F(4));
    STFS(R(28) + 1560, 3);
    FS(1, F(2) * F(1));
    STFS(R(28) + 1568, 0);
    STFS(R(28) + 1564, 1);
    STFS(R(28) + 1572, 1);
    BL(0x809EA2E4u, hle_ActivePhysics_AddToList);
    R(5) = R(29) + 80;
    LFS(9, R(28) + 1560);
    LFS(8, R(28) + 1564);
    R(3) = R(28);
    LFS(7, R(28) + 1568);
    R(4) = R(28) + AC_POS_X;
    LFS(6, R(28) + 1572);
    LFS(5, R(29) + 144);
    LFS(12, R(5) + 4);
    LFS(13, R(29) + 80);
    LFS(10, R(5) + 12);
    LFS(11, R(5) + 8);
    LFS(4, R(29) + 148);
    LFS(3, R(29) + 152);
    LFS(2, R(29) + 156);
    LFS(1, R(29) + 160);
    LFS(0, R(29) + 164);
    STFS(R(28) + 356, 9);
    STFS(R(28) + 360, 8);
    STFS(R(28) + 364, 7);
    STFS(R(28) + 368, 6);
    STFS(R(28) + AC_ACCEL_Y, 5);
    STFS(R(28) + 800, 13);
    STFS(R(28) + 804, 12);
    STFS(R(28) + 792, 11);
    STFS(R(28) + 796, 10);
    STFS(R(28) + 808, 4);
    STFS(R(28) + 812, 3);
    STFS(R(28) + AC_SPEED_MAX_X, 2);
    STFS(R(28) + AC_SPEED_MAX_Y, 1);
    STFS(R(28) + 252, 0);
    BL(0x809EA364u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = D_8042C1A4;
    gm_set_u8(R(28) + 840, (uint8_t)R(3));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(3) = R(28);
    gm_set_u32(R(28) + 1620, R(31));
    R(4) = 0;
    st16(base, (R(28) + AC_ANGLE_Y), R(0));
    BL(0x809EA38Cu, hle_fn_3_48430);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EC_SID_WALK;
    ctx->ctr = R(12);
    { ctx->lr = 0x809EA3A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809EA3D0: daEnCrasher_c::execute (vtable 0x80AE5548 + 0x20) */
static void ec_execute(GM_CTX) {
    I2_FN(0x809EA3D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1644);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1644, R(0));
    }
    R(0) = gm_u8(R(3) + 1696);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EA414u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358004;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EA42Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x809EA444u, hle_fn_3_47CA0);
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EA458u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809EA464u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809EA480: daEnCrasher_c::draw (vtable 0x80AE5548 + 0x2C) */
static void ec_draw(GM_CTX) {
    I2_FN(0x809EA480u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EA49Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809EA4B0: daEnCrasher_c::doDelete (vtable 0x80AE5548 + 0x14) */
static void ec_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809EA4C0: daEnCrasher_c::finalUpdate (vtable 0x80AE5548 + 0x5C) */
static void ec_finalUpdate(GM_CTX) {
    hle_fn_3_47700(ctx, base); return;
}

/* 0x809EA4D0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1124, + 1128 (by use) */
static void ec_calcModel_a4d0(GM_CTX) {
    I2_FN(0x809EA4D0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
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
    BL(0x809EA528u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(30) + 1512;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x809EA53Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 1512;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809EA550u, hle_applyRotationY__4mMtxFPs);
    NV_R(31, 0x80AD0000u);
    LFS(2, R(30) + 1660);
    LFS(1, F_0_F5A4);
    R(3) = sp + 104;
    FU(3) = FU(1);
    BL(0x809EA568u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 1512;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x809EA578u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 1512;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809EA58Cu, hle_applyRotationX__4mMtxFPs);
    LFS(0, R(30) + 1660);
    R(3) = sp + 56;
    LFS(1, R(31) - 2652);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FU(3) = FU(1);
    BL(0x809EA5A4u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 1512;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x809EA5B4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 1512;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809EA5C8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1512;
    BL(0x809EA5D4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(30) + 1132);
    R(3) = R(30) + 1348;
    LFS(1, R(30) + 1128);
    R(4) = sp + 28;
    LFS(0, R(30) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x809EA5F8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x809EA604u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x809EA620: daEnCrasher_c::Normal_VsPlHitCheck (vtable 0x80AE5548 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x809EA620u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x809EA64Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 2) == 0) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(29) + 1696, (uint8_t)R(0));
        gm_set_u32(R(29) + 1620, R(31));
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = R(29);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EA688u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EA6A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EC_SID_TURN;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EA6BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EC_SID_WALK;
            ctx->ctr = R(12);
            { ctx->lr = 0x809EA6E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 0x80AD0000u;
        LFS(1, R(29) + AC_POS_X);
        LFS(0, F_0_F5A4);
        STFS(R(29) + AC_SPEED_X, 0);
        LFS(0, R(29) + 208);
        R(3) = gm_u32(R(30) + 4);
        FS(2, F(1) + F(0));
        LFS(1, R(3) + 172);
        LFS(0, R(3) + 208);
        FS(1, F(1) + F(0));
        BL(0x809EA714u, hle_fn_80064A30);
        R(0) = rotl32(R(3), 1) & 0x1FEu;
        R(4) = D_8042C1A4;
        gm_set_u8(R(29) + 840, (uint8_t)R(3));
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        st16(base, (R(29) + AC_ANGLE_Y), R(0));
    }
}

/* 0x809EA750: daEnCrasher_c::Normal_VsYoshiHitCheck (vtable 0x80AE5548 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x809EA750u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x809EA77Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(29) + 1696, (uint8_t)R(0));
        gm_set_u32(R(29) + 1620, R(31));
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(4) = R(29);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EA7B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EA7CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EC_SID_TURN;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EA7E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EC_SID_WALK;
            ctx->ctr = R(12);
            { ctx->lr = 0x809EA810u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 0x80AD0000u;
        LFS(1, R(29) + AC_POS_X);
        LFS(0, F_0_F5A4);
        STFS(R(29) + AC_SPEED_X, 0);
        LFS(0, R(29) + 208);
        R(3) = gm_u32(R(30) + 4);
        FS(2, F(1) + F(0));
        LFS(1, R(3) + 172);
        LFS(0, R(3) + 208);
        FS(1, F(1) + F(0));
        BL(0x809EA83Cu, hle_fn_80064A30);
        R(0) = rotl32(R(3), 1) & 0x1FEu;
        R(4) = D_8042C1A4;
        gm_set_u8(R(29) + 840, (uint8_t)R(3));
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        st16(base, (R(29) + AC_ANGLE_Y), R(0));
    }
}

/* 0x809EA870: daEnCrasher_c::EtcDamageCheck (vtable 0x80AE5548 + 0xF0; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_EtcDamageCheck(GM_CTX) {
    I2_FN(0x809EA870u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(0) = ld16(base, (R(31) + 8));
    if (CMPU(R(0), 0x1A2u) == 0) {
        R(5) = 0x80AD0000u;
        R(6) = gm_u32(R(4) + 4);
        LFS(31, R(4) + 92);
        LFS(1, F_0_5);
        LFS(0, R(6) + 172);
        FS(1, F(1) * F(31));
        FS(0, F(0) + F(1));
        STFS(R(6) + 172, 0);
        BL(0x809EA8D4u, hle_fn_3_486F0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80AD0000u;
            R(4) = 1;
            LFS(0, F_0_F5A4);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (CR_BIT(ctx, 0)) {
                R(4) = 0;
            }
            R(3) = R(31);
            BL(0x809EA8FCu, hle_fn_2_54F90);
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(28) + AC_POS_X;
                BL(0x809EA918u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 721;
                R(6) = 0;
                BL(0x809EA92Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
            R(3) = 0x80AD0000u;
            R(4) = 4;
            LFS(0, F_0_F5A4);
            R(3) = 8;
            R(0) = 48;
            gm_set_u32(R(28) + 1644, R(4));
            st16(base, (R(28) + 1680), R(3));
            STFS(R(28) + 1652, 0);
            STFS(R(28) + AC_SPEED_X, 0);
            st16(base, (R(28) + 1690), R(0));
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x809EA964u, hle_stageActorCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
}

/* 0x809EA990: not read further (by use): calls ec_eb200 */
static void ec_ea990(GM_CTX) {
    R(4) = 4;
    hle_fn_3_48430(ctx, base); return;
}

/* 0x809EA9A0: not read further (by use): no calls; fields + 840, + 1620 */
static void ec_ea9a0(GM_CTX) {
    I2_FN(0x809EA9A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1620);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EA9C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = 0x80AD0000u;
    { uint32_t ea_ = R(11) - 2640; R(4) = ld32(base, ea_); R(11) = ea_; }
    gm_set_u32(sp + 8, R(4));
    R(0) = 1;
    R(10) = gm_u32(R(11) + 4);
    R(9) = gm_u32(R(11) + 8);
    R(12) = gm_u8(R(3) + 0);
    R(7) = gm_u32(R(11) + 16);
    R(6) = gm_u32(R(11) + 20);
    R(5) = gm_u32(R(11) + 24);
    R(8) = gm_u32(R(11) + 12);
    gm_set_u32(sp + 12, R(10));
    R(3) = gm_u8(R(31) + 840);
    gm_set_u32(sp + 16, R(9));
    LFS(3, sp + 8);
    gm_set_u32(sp + 20, R(8));
    LFS(2, sp + 12);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(4) = gm_u32(R(11) + 28);
    gm_set_u32(sp + 36, R(4));
    gm_set_u8(R(31) + 1074, (uint8_t)R(0));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(7));
    gm_set_u32(R(31) + 1064, R(6));
    gm_set_u32(R(31) + 1068, R(5));
    gm_set_u8(R(31) + 1072, (uint8_t)R(3));
    gm_set_u8(R(31) + 1073, (uint8_t)R(12));
    NV_R(31, gm_u32(sp + 44));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u8(sp + 36, (uint8_t)R(3));
    gm_set_u8(sp + 37, (uint8_t)R(12));
}

/* 0x809EAA70: not read further (by use): calls playEnemyDownComboSound__5dEn_cFPv, ec_ea9a0, removeFromList__13ActivePhysicsFv, ec_ea990, ec_eb300; fields + 96, + 172, + 1620, + 1678, + 1682 */
static void ec_eaa70(GM_CTX) {
    I2_FN(0x809EAA70u);
    gptr sp = gm_frame_sp;
    NV_R(31, EC_RO_F500);
    NV_R(30, R(3));
    R(4) = ld16(base, (R(3) + 1678));
    R(0) = R(4) + 1;
    st16(base, (R(3) + 1678), R(0));
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0x3u) >= 0) {
        R(4) = gm_u32(R(3) + 1620);
        BL(0x809EAAB0u, playEnemyDownComboSound__5dEn_cFPv_800A1C80);
        R(3) = R(30);
        BL(0x809EAAB8u, hle_fn_3_47BD0);
        R(3) = R(30) + 328;
        BL(0x809EAAC0u, hle_removeFromList__13ActivePhysicsFv);
        R(3) = R(30);
        BL(0x809EAAC8u, hle_fn_3_47BC0);
    } else {
        R(4) = gm_u32(R(3) + 1620);
        BL(0x809EAAD4u, hle_fn_3_48530);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EC_SID_DAMEGE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809EAAF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 17;
        st16(base, (R(30) + 1682), R(0));
    }
    R(3) = gm_u32(R(30) + 1620);
    R(6) = 0x80430000u;
    LFS(0, D_8042A310);
    R(4) = 1;
    R(12) = gm_u32(R(3) + 96);
    R(5) = 0;
    LFS(1, R(31) + 208);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 1020);
    FS(1, F(1) + F(0));
    LFS(2, R(3) + 268);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EAB2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 1620);
    LFS(0, R(30) + AC_POS_X);
    LFS(3, R(3) + 172);
    LFS(1, R(3) + 180);
    LFS(2, R(3) + 176);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(31) + 216);
    } else {
        LFS(0, R(31) + 132);
    }
    STFS(R(3) + 268, 0);
    R(0) = 0;
    R(3) = gm_u32(R(30) + 1620);
    STFS(R(3) + 232, 0);
    gm_set_u8(R(30) + 1696, (uint8_t)R(0));
    gm_set_u32(R(30) + 1620, R(0));
}

/* 0x809EAB90: daEnCrasher_c::hitCallback_Fire (vtable 0x80AE5548 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_hitCallback_Fire(GM_CTX) {
    I2_FN(0x809EAB90u);
    BL(0x809EABA0u, collisionCat1_Fireball_E_Explosion__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A08D0);
    R(3) = 1;
}

/* 0x809EABC0: daEnCrasher_c::hitCallback_Star (vtable 0x80AE5548 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_hitCallback_Star(GM_CTX) {
    I2_FN(0x809EABC0u);
    BL(0x809EABD0u, collisionCat3_StarPower__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009F840);
    R(3) = 1;
}

/* 0x809EABF0: daEnCrasher_c::hitCallback_Large (vtable 0x80AE5548 + 0x108; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_hitCallback_Large(GM_CTX) {
    I2_FN(0x809EABF0u);
    BL(0x809EAC00u, _vf108__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009FE40);
    R(3) = 1;
}

/* 0x809EAC20: daEnCrasher_c::hitCallback_Shell (vtable 0x80AE5548 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_hitCallback_Shell(GM_CTX) {
    I2_FN(0x809EAC20u);
    R(0) = gm_u32(R(3) + 1644);
    if (CMPS(R(0), 0) == 0) {
        BL(0x809EAC3Cu, collisionCat9_RollingObject__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0700);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x809EAC60: daEnCrasher_c::hitCallback_Slip (vtable 0x80AE5548 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_hitCallback_Slip(GM_CTX) {
    I2_FN(0x809EAC60u);
    BL(0x809EAC70u, collisionCat5_Mario__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009FB50);
    R(3) = 1;
}

/* 0x809EAC90: daEnCrasher_c::hitCallback_HipAttk (vtable 0x80AE5548 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x809EAC90u);
    BL(0x809EACA0u, collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0150);
    R(3) = 1;
}

/* 0x809EACC0: daEnCrasher_c::hitCallback_YoshiHipAttk (vtable 0x80AE5548 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x809EACC0u);
    BL(0x809EACD0u, collisionCat7_GroundPoundYoshi__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A02D0);
    R(3) = 1;
}

/* 0x809EACF0: daEnCrasher_c::quakeAction (vtable 0x80AE5548 + 0x214; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_quakeAction(GM_CTX) {
    return;
}

/* 0x809EAD00: daEnCrasher_c::setEatSpitOut (vtable 0x80AE5548 + 0x8C) */
static void ec_setEatSpitOut(GM_CTX) {
    I2_FN(0x809EAD00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809EAD18u, _vf8C__5dEn_cFPv_80097D30);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(0, F_20);
    R(4) = 1;
    STFS(R(31) + 1660, 0);
    BL(0x809EAD30u, hle_fn_3_48430);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EAD44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809EAD60: daEnCrasher_c::createIceActor (vtable 0x80AE5548 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_createIceActor(GM_CTX) {
    I2_FN(0x809EAD60u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    R(7) = EC_RO_F500;
    R(4) = gm_u32(R(3) + 1624);
    gm_set_u8(R(3) + 1696, (uint8_t)R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    int skip_5 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 176);
        LFS(0, R(7) + 232);
        LFS(5, R(3) + 180);
        FS(4, F(1) - F(0));
        LFS(3, R(3) + 172);
        LFS(2, R(7) + 236);
        LFS(1, R(7) + 240);
        LFS(0, R(7) + 132);
        STFS(sp + 32, 3);
        STFS(sp + 36, 4);
        STFS(sp + 40, 5);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        skip_5 = 1;
    }
    if (!skip_5) {
        if (CMPS(R(4), 0) == 0) {
            LFS(1, R(3) + 176);
            LFS(0, R(7) + 232);
            R(0) = gm_u8(R(3) + 840);
            FS(2, F(1) - F(0));
            LFS(1, R(3) + 172);
            LFS(0, R(7) + 132);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(sp + 36, 2);
            FS(2, F(1) - F(0));
            LFS(3, R(3) + 180);
            STFS(sp + 40, 3);
            STFS(sp + 32, 2);
            if (CR_BIT(ctx, 2)) {
                FS(0, F(0) + F(1));
                STFS(sp + 32, 0);
            }
            LFS(2, R(7) + 244);
            LFS(1, R(7) + 240);
            LFS(0, R(7) + 132);
            STFS(sp + 20, 2);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            skip_5 = 1;
        }
        if (!skip_5) {
            LFS(1, R(3) + 176);
            LFS(0, R(7) + 232);
            LFS(5, R(3) + 180);
            FS(4, F(1) - F(0));
            LFS(3, R(3) + 172);
            LFS(2, R(7) + 248);
            LFS(1, R(7) + 240);
            LFS(0, R(7) + 132);
            STFS(sp + 32, 3);
            STFS(sp + 36, 4);
            STFS(sp + 40, 5);
            STFS(sp + 20, 2);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
        }
    }
    R(6) = 0;
    gm_set_u32(sp + 48, R(6));
    LFS(3, sp + 32);
    R(0) = 3;
    LFS(6, sp + 28);
    R(4) = sp + 44;
    gm_set_u32(sp + 68, R(6));
    R(5) = 1;
    LFS(5, sp + 24);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 64, R(6));
    LFS(4, sp + 20);
    gm_set_u32(sp + 60, R(6));
    LFS(1, sp + 40);
    gm_set_u32(sp + 56, R(6));
    LFS(2, sp + 36);
    gm_set_u32(sp + 52, R(6));
    LFS(0, R(7) + 164);
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 92, R(6));
    gm_set_u32(sp + 96, R(6));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 44, R(0));
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 8, 4);
    STFS(sp + 12, 5);
    STFS(sp + 16, 6);
    STFS(sp + 60, 4);
    STFS(sp + 64, 5);
    STFS(sp + 68, 6);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    STFS(sp + 100, 0);
    BL(0x809EAF14u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 44;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809EAF30u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809EAF50: daEnCrasher_c::setIceAnm (vtable 0x80AE5548 + 0x230; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_setIceAnm(GM_CTX) {
    I2_FN(0x809EAF50u);
    NV_R(31, R(3));
    NV_R(30, EC_RO_F500);
    R(0) = ld16(base, (R(3) + 1670));
    NV_R(29, gm_u8(R(3) + 840));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_7 = 0;
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EAF94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EC_SID_TURN;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EAFACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_7 = 1;
    }
    if (!skip_7) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        int skip_6 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
            if (CMPS(R(0), 0) <= 0) {
                skip_6 = 1;
            }
            if (!skip_6) {
                NV_R(29, R(29) ^ 0x1u);
                skip_6 = 1;
            }
        }
        if (!skip_6) {
            R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
            if (CMPS(R(0), 0) < 0) {
                NV_R(29, R(29) ^ 0x1u);
            }
        }
        R(0) = rotl32(R(29), 1) & 0x1FEu;
        R(3) = R(30) + 72;
        R(0) = (int16_t)ld16(base, (R(3) + R(0)));
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    }
    R(0) = gm_u32(R(31) + 1624);
    if (CMPS(R(0), 1) == 0) {
        R(0) = 0;
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    }
    R(0) = R(29) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1624);
        R(4) = R(30) + 252;
        R(3) = R(31) + 1412;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(4) + R(0));
        BL(0x809EB02Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    } else {
        R(0) = gm_u32(R(31) + 1624);
        R(4) = R(30) + 272;
        R(3) = R(31) + 1412;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(4) + R(0));
        BL(0x809EB048u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
}

/* 0x809EB070: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348 (by use) */
static void ec_createModel_b070(GM_CTX) {
    I2_FN(0x809EB070u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, EC_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809EB0B4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 32;
    R(3) = R(3) + 4;
    BL(0x809EB0CCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(29) + 32;
    BL(0x809EB0DCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 24;
    R(5) = R(28) + 1316;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x809EB100u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x809EB108u, hle_sub_80064BD0);
    R(3) = R(28) + 1344;
    R(4) = R(29) + 40;
    BL(0x809EB114u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x809EB138u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 28;
    R(6) = 1;
    BL(0x809EB150u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1348;
    LFS(1, F_1_F584);
    R(4) = R(28) + 1412;
    BL(0x809EB164u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1344;
    R(4) = R(29) + 44;
    BL(0x809EB170u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1468;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(30));
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x809EB194u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EB1ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1468;
    R(4) = 1;
    R(5) = 0;
    BL(0x809EB1BCu, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1468;
    LFS(1, F_0_F5A4);
    R(4) = 0;
    BL(0x809EB1D0u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = R(28) + 1316;
    BL(0x809EB1D8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809EB200: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, setFrameForEntry__Q23m3d8anmClrFfi; fields + 1624 (by use) */
static void ec_setAnim_b200(GM_CTX) {
    I2_FN(0x809EB200u);
    gptr sp = gm_frame_sp;
    NV_R(31, EC_RO_F500);
    LFS(31, R(31) + 132);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1624);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_8 = 0;
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 2) == 0) skip_8 = 1;
    }
    int skip_9 = 0;
    if (!skip_8) {
        if (CMPS(R(0), 2) != 0) {
            skip_9 = 1;
        }
        if (!skip_9) {
            if (CMPS(R(4), 0) != 0) {
                skip_9 = 1;
            }
        }
    }
    if (!skip_9) {
        LFS(31, R(31) + 312);
    }
    NV_R(30, rotl32(R(4), 2) & 0xFFFFFFFCu);
    R(5) = EC_DATA_5530;
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(5) + R(30));
    BL(0x809EB278u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = R(31) + 292;
    gm_set_u32(sp + 8, R(3));
    R(6) = gm_u32(R(4) + R(30));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 8;
    BL(0x809EB294u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1412;
    BL(0x809EB2A4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 132);
    R(3) = R(28) + 1412;
    BL(0x809EB2B0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    if (CMPS(R(29), 3) == 0) {
        LFS(1, R(31) + 164);
        R(3) = R(28) + 1468;
        R(4) = 0;
        BL(0x809EB2C8u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    }
    gm_set_u32(R(28) + 1624, R(29));
}

/* 0x809EB300: probably a sound at a position (startSound / holdSound); calls OneofManySoundPlayers, Actor_GetVec3WithValuesAdded, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ec_playSound_b300(GM_CTX) {
    I2_FN(0x809EB300u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, 0x80B10000u);
    R(0) = gm_u8(EC_BSS_3F7C);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(11) = 0x80B10000u;
        R(12) = 372;
        R(9) = R(11) + 16216;
        R(3) = 378;
        R(10) = 373;
        R(8) = 374;
        R(7) = 375;
        R(6) = 376;
        R(5) = 377;
        R(0) = 1;
        gm_set_u32(EC_BSS_3F58, R(12));
        gm_set_u32(R(9) + 4, R(10));
        gm_set_u32(R(9) + 8, R(8));
        gm_set_u32(R(9) + 12, R(7));
        gm_set_u32(R(9) + 16, R(6));
        gm_set_u32(R(9) + 20, R(5));
        gm_set_u32(R(9) + 24, R(3));
        gm_set_u32(R(9) + 28, R(3));
        gm_set_u32(R(9) + 32, R(3));
        gm_set_u8(R(30) + 16252, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(4) + 4224);
    R(3) = (int8_t)R(0);
    NV_R(29, R(3) - 1);
    if (CMPU(R(29), 0x9u) >= 0) {
        NV_R(29, 8);
    }
    if (CMPS(R(29), 7) >= 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24656);
        BL(0x809EB3A8u, OneofManySoundPlayers_800CE8C0);
    }
    R(4) = R(31);
    R(3) = sp + 16;
    BL(0x809EB3B4u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = sp + 16;
    BL(0x809EB3C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    R(4) = EC_BSS_3F58;
    R(3) = R(30);
    R(4) = gm_u32(R(4) + R(0));
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809EB3E8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x809EB410: probably a sound at a position (startSound / holdSound); calls getCurrentFrame__Q23m3d6banm_cFv, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul; fields + 1648 (by use) */
static void ec_playSound_b410(GM_CTX) {
    I2_FN(0x809EB410u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1648);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1648, R(0));
    }
    R(3) = R(3) + 1412;
    BL(0x809EB444u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FU(0) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 12) != 0) {
            return;
        }
    }
    R(0) = gm_u32(R(30) + 1648);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(30) + AC_POS_X;
        BL(0x809EB480u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 536;
        R(6) = 0;
        BL(0x809EB494u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(0) = 8;
        gm_set_u32(R(30) + 1648, R(0));
    }
}

/* 0x809EB4C0: not read further (by use): calls getCurrentFrame__Q23m3d6banm_cFv; fields + 916 */
static void ec_eb4c0(GM_CTX) {
    I2_FN(0x809EB4C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809EB4E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EC_SID_ATTACKJUMP;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EB500u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EB524u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EC_SID_ATTACKWALK;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EB53Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
    }
    R(3) = R(31) + 1412;
    BL(0x809EB554u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FU(0) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 12) != 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x809EB590: not read further (by use): calls screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc; fields + 796, + 800, + 804, + 841 */
static void ec_eb590(GM_CTX) {
    I2_FN(0x809EB590u);
    gptr sp = gm_frame_sp;
    R(6) = EC_RO_F500;
    LFS(3, R(6) + 168);
    R(4) = sp + 24;
    LFS(0, R(3) + 800);
    R(5) = sp + 8;
    STFS(sp + 24, 0);
    LFS(0, R(6) + 316);
    LFS(1, R(3) + 804);
    STFS(sp + 28, 1);
    LFS(1, R(6) + 148);
    STFS(sp + 32, 0);
    LFS(0, R(6) + 320);
    LFS(2, R(3) + 796);
    FS(2, F(3) * F(2));
    STFS(sp + 8, 1);
    STFS(sp + 36, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(3) + 841);
    R(3) = R(3) + AC_POS_X;
    BL(0x809EB5F8u, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x809EB620: not read further (by use): calls setUpdateRate__Q23m3d6banm_cFf; fields + 1652 */
static void ec_eb620(GM_CTX) {
    LFS(2, R(3) + 1652);
    R(4) = 0x80AD0000u;
    LFS(0, F_1_F584);
    FS(1, F(2) + F(1));
    STFS(R(3) + 1652, 1);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(3) + 1652, 0);
    }
    LFS(1, R(3) + 1652);
    R(3) = R(3) + 1412;
    hle_setUpdateRate__Q23m3d6banm_cFf(ctx, base); return;
}

/* 0x809EB650: not read further (by use): calls fn_80097B30; fields + 1670 */
static void ec_eb650(GM_CTX) {
    I2_FN(0x809EB650u);
    NV_R(30, R(3));
    R(0) = ld16(base, (R(3) + 1670));
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, 0);
    int skip_10 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = D_8042C1A4;
        R(5) = D_8042C1A8;
        BL(0x809EB694u, hle_fn_80097B30);
        if (CMPS(R(3), 0) == 0) {
            skip_10 = 1;
        }
        if (!skip_10) {
            NV_R(31, 1);
            skip_10 = 1;
        }
    }
    if (!skip_10) {
        R(4) = EC_RO_F548;
        R(5) = EC_RO_F54C;
        BL(0x809EB6B8u, hle_fn_80097B30);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, 1);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(0) = 0;
        st16(base, (R(30) + 1670), R(0));
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x809EB700: not read further (by use): calls SmoothRotation__FPsss; fields + 258, + 1628 */
static void ec_eb700(GM_CTX) {
    I2_FN(0x809EB700u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1628);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        BL(0x809EB730u, hle_SmoothRotation__FPsss);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 1628, R(0));
        }
        R(0) = (int16_t)ld16(base, sp + 8);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    }
}

/* 0x809EB760: not read further (by use): no calls; fields + 224, + 1636 */
static void ec_eb760(GM_CTX) {
    R(0) = gm_u32(R(3) + 1636);
    R(4) = EC_RO_F500;
    if (CMPS(R(0), 2) >= 0) return;
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    R(0) = 0;
    int skip_11 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 224);
        LFS(1, R(4) + 324);
        LFS(0, R(4) + 328);
        FS(1, F(2) - F(1));
        STFS(R(3) + 224, 1);
        if (!wm_fle(GM_PASS, 1, 0)) {
            skip_11 = 1;
        }
        if (!skip_11) {
            LFS(0, R(4) + 332);
            R(0) = 1;
            STFS(R(3) + 224, 0);
            skip_11 = 1;
        }
    }
    if (!skip_11) {
        LFS(2, R(3) + 224);
        LFS(1, R(4) + 324);
        LFS(0, R(4) + 336);
        FS(1, F(2) + F(1));
        STFS(R(3) + 224, 1);
        if (wm_fge(GM_PASS, 1, 0)) {
            LFS(0, R(4) + 132);
            R(0) = 1;
            STFS(R(3) + 224, 0);
        }
    }
    if (CMPS(R(0), 0) == 0) return;
    R(4) = gm_u32(R(3) + 1636);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1636, R(0));
}

/* 0x809EB800: daEnCrasher_c::initializeState_Walk (its StateID's, sinit) */
static void ec_initializeState_Walk(GM_CTX) {
    I2_FN(0x809EB800u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1624);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0;
        BL(0x809EB828u, hle_fn_3_48430);
    }
    R(0) = gm_u8(R(31) + 840);
    R(4) = EC_RO_F538;
    R(3) = 64;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    STFS(R(31) + AC_SPEED_X, 0);
    BL(0x809EB848u, rndInt__8dGameComFUl_800B2EE0);
    R(3) = R(3) & 0x3Fu;
    R(0) = 0;
    R(3) = R(3) + 96;
    st16(base, (R(31) + 1672), R(3));
    st16(base, (R(31) + 1686), R(0));
}

/* 0x809EB870: daEnCrasher_c::finalizeState_Walk (its StateID's, sinit) */
static void ec_finalizeState_Walk(GM_CTX) {
    return;
}

/* 0x809EB880: daEnCrasher_c::executeState_Walk (its StateID's, sinit) */
static void ec_executeState_Walk(GM_CTX) {
    I2_FN(0x809EB880u);
    NV_R(31, EC_BSS_3D18);
    NV_R(30, R(3));
    NV_R(29, EC_RO_F500);
    BL(0x809EB8B0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809EB8B8u, hle_doSpriteMovement);
    R(0) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A4;
    R(3) = R(30);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 1024;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x809EB8D8u, hle_fn_3_48930);
    R(3) = R(30) + 492;
    BL(0x809EB8E0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + 164);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x809EB8FCu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 80;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EB91Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(29) + 340);
    R(3) = R(30);
    LFS(2, R(29) + 320);
    BL(0x809EB92Cu, CheckIfPlayerBelow__5dEn_cFff_800978C0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EB948u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 16;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EB95Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = R(31) + 208;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809EB984u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    LFS(1, R(30) + 1656);
    R(0) = 0;
    LFS(0, R(29) + 344);
    LFS(2, R(30) + AC_POS_X);
    FS(0, F(1) - F(0));
    if (wm_fle(GM_PASS, 2, 0)) {
        STFS(R(30) + AC_POS_X, 0);
        R(0) = 1;
    }
    LFS(1, R(29) + 344);
    LFS(0, R(30) + 1656);
    LFS(2, R(30) + AC_POS_X);
    FS(0, F(1) + F(0));
    if (wm_fge(GM_PASS, 2, 0)) {
        STFS(R(30) + AC_POS_X, 0);
        R(0) = 1;
    }
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EB9ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 16;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EBA00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = R(31) + 80;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809EBA28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = ld16(base, (R(30) + 1672));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(30) + 1672), R(0));
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EBA54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 16;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EBA68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 64;
            BL(0x809EBA80u, rndInt__8dGameComFUl_800B2EE0);
            R(4) = R(3) & 0x3Fu;
            R(3) = R(30);
            R(0) = R(4) + 32;
            st16(base, (R(30) + 1672), R(0));
            R(4) = R(31) + 144;
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809EBAA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EBAB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809EBAE0: daEnCrasher_c::initializeState_Turn (its StateID's, sinit) */
static void ec_initializeState_Turn(GM_CTX) {
    R(4) = gm_u8(R(3) + 840);
    R(5) = 0x80AD0000u;
    LFS(0, F_0_F5A4);
    R(5) = 0;
    R(0) = R(4) ^ 0x1u;
    st16(base, (R(3) + 1686), R(5));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    gm_set_u8(R(3) + 1698, (uint8_t)R(4));
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x809EBB10: daEnCrasher_c::finalizeState_Turn (its StateID's, sinit) */
static void ec_finalizeState_Turn(GM_CTX) {
    return;
}

/* 0x809EBB20: daEnCrasher_c::executeState_Turn (its StateID's, sinit) */
static void ec_executeState_Turn(GM_CTX) {
    I2_FN(0x809EBB20u);
    NV_R(31, R(3));
    BL(0x809EBB38u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809EBB40u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809EBB48u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_F5A4);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x809EBB68u, checkWall__5dBc_cFPf_8006FA40);
    R(0) = gm_u32(R(31) + 1628);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 1698);
        R(4) = D_8042C1A4;
        R(3) = R(31);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(5) = 2048;
        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
        BL(0x809EBB94u, hle_fn_3_48930);
    } else {
        R(3) = R(31);
        R(4) = D_8042C1A4;
        R(5) = D_8042C1A8;
        BL(0x809EBBB0u, hle_fn_80097B30);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EC_SID_WALK;
            ctx->ctr = R(12);
            { ctx->lr = 0x809EBBD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EBBE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809EBC00: daEnCrasher_c::initializeState_Wait (its StateID's, sinit) */
static void ec_initializeState_Wait(GM_CTX) {
    I2_FN(0x809EBC00u);
    R(4) = 0x80AD0000u;
    LFS(0, F_0_F5A4);
    R(4) = 1;
    NV_R(31, 0);
    NV_R(30, R(3));
    st16(base, (R(3) + 1686), R(31));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    BL(0x809EBC38u, hle_fn_3_48430);
    st16(base, (R(30) + 1676), R(31));
    st16(base, (R(30) + 1674), R(31));
}

/* 0x809EBC60: daEnCrasher_c::finalizeState_Wait (its StateID's, sinit) */
static void ec_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809EBC70: daEnCrasher_c::executeState_Wait (its StateID's, sinit) */
static void ec_executeState_Wait(GM_CTX) {
    I2_FN(0x809EBC70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EC_RO_F500);
    BL(0x809EBC94u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809EBC9Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809EBCA4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + 164);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x809EBCC0u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = ld16(base, (R(31) + 1674));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_14 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        st16(base, (R(31) + 1674), R(0));
        skip_14 = 1;
    }
    if (!skip_14) {
        R(0) = ld16(base, (R(31) + 1676));
        if (CMPS(R(0), 0) == 0) {
            R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
            R(3) = sp + 8;
            st16(base, sp + 8, R(0));
            R(4) = 0;
            R(5) = 1024;
            BL(0x809EBCFCu, hle_SmoothRotation__FPsss);
            R(0) = (int16_t)ld16(base, sp + 8);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            st16(base, (R(31) + AC_ANGLE_Y), R(0));
            if (CR_BIT(ctx, 2)) {
                skip_14 = 1;
            }
            if (!skip_14) {
                R(4) = 1;
                R(3) = 0;
                R(0) = 8;
                st16(base, (R(31) + 1676), R(4));
                st16(base, (R(31) + 1666), R(3));
                st16(base, (R(31) + 1674), R(0));
                gm_set_u8(R(31) + 1697, (uint8_t)R(4));
                skip_14 = 1;
            }
        }
        if (!skip_14) {
            if (CMPU(R(0), 0x1u) == 0) {
                R(3) = ld16(base, (R(31) + 1666));
                R(0) = R(3) + 1024;
                st16(base, (R(31) + 1666), R(0));
                R(0) = R(0) & 0xFFFFu;
                if (CMPU(R(0), 0x8000u) >= 0) {
                    R(4) = 0;
                    R(3) = 16;
                    R(0) = 2;
                    st16(base, (R(31) + 1664), R(4));
                    st16(base, (R(31) + 1666), R(4));
                    st16(base, (R(31) + 1674), R(3));
                    st16(base, (R(31) + 1676), R(0));
                    skip_14 = 1;
                }
                if (!skip_14) {
                    if (CMPU(R(0), 0x4000u) > 0) {
                        LFS(1, R(30) + 340);
                        R(3) = R(31);
                        LFS(2, R(30) + 320);
                        BL(0x809EBD84u, CheckIfPlayerBelow__5dEn_cFff_800978C0);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = R(31);
                            R(4) = R(31) + AC_POS_X;
                            BL(0x809EBD98u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
                            if (CMPS(R(3), 0) == 0) {
                                R(3) = 3;
                                R(0) = 32;
                                st16(base, (R(31) + 1676), R(3));
                                st16(base, (R(31) + 1674), R(0));
                            }
                        }
                        R(3) = 0x10000u;
                        R(4) = ld16(base, (R(31) + 1666));
                        R(0) = R(3) - 32768;
                        R(0) = R(0) - R(4);
                        st16(base, (R(31) + 1664), R(0));
                        skip_14 = 1;
                    }
                    if (!skip_14) {
                        st16(base, (R(31) + 1664), R(0));
                        skip_14 = 1;
                    }
                }
            }
            if (!skip_14) {
                if (CMPU(R(0), 0x2u) == 0) {
                    R(3) = ld16(base, (R(31) + 1666));
                    R(0) = R(3) + 1024;
                    st16(base, (R(31) + 1666), R(0));
                    R(0) = R(0) & 0xFFFFu;
                    if (CMPU(R(0), 0x8000u) >= 0) {
                        R(4) = 0;
                        R(3) = 16;
                        R(0) = 4;
                        st16(base, (R(31) + 1664), R(4));
                        st16(base, (R(31) + 1674), R(3));
                        st16(base, (R(31) + 1676), R(0));
                        skip_14 = 1;
                    }
                    if (!skip_14) {
                        if (CMPU(R(0), 0x4000u) > 0) {
                            LFS(1, R(30) + 340);
                            R(3) = R(31);
                            LFS(2, R(30) + 320);
                            BL(0x809EBE24u, CheckIfPlayerBelow__5dEn_cFff_800978C0);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = R(31);
                                R(4) = R(31) + AC_POS_X;
                                BL(0x809EBE38u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
                                if (CMPS(R(3), 0) != 0) {
                                    R(3) = 3;
                                    R(0) = 32;
                                    st16(base, (R(31) + 1676), R(3));
                                    st16(base, (R(31) + 1674), R(0));
                                }
                            }
                            R(3) = 0x10000u;
                            R(4) = ld16(base, (R(31) + 1666));
                            R(0) = R(3) - 32768;
                            R(0) = R(0) - R(4);
                            R(0) = (uint32_t)-(int32_t)R(0);
                            st16(base, (R(31) + 1664), R(0));
                            skip_14 = 1;
                        }
                        if (!skip_14) {
                            R(0) = (uint32_t)-(int32_t)R(0);
                            st16(base, (R(31) + 1664), R(0));
                            skip_14 = 1;
                        }
                    }
                }
                if (!skip_14) {
                    if (CMPU(R(0), 0x3u) == 0) {
                        R(0) = 0;
                        R(3) = 1;
                        st16(base, (R(31) + 1670), R(3));
                        R(3) = R(31);
                        gm_set_u8(R(31) + 1697, (uint8_t)R(0));
                        R(4) = EC_SID_ATTACKJUMP;
                        st16(base, (R(31) + 1664), R(0));
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x809EBEB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_14 = 1;
                    }
                    if (!skip_14) {
                        R(0) = 0;
                        gm_set_u8(R(31) + 1697, (uint8_t)R(0));
                        R(3) = R(31);
                        st16(base, (R(31) + 1664), R(0));
                        R(4) = EC_SID_TURN;
                        NV_R(30, gm_u8(R(31) + 840));
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x809EBEE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        gm_set_u8(R(31) + 840, (uint8_t)R(30));
                    }
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EBEF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809EBF10: daEnCrasher_c::initializeState_AttackJump (its StateID's, sinit) */
static void ec_initializeState_AttackJump(GM_CTX) {
    I2_FN(0x809EBF10u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(0, F_2_F59C);
    R(4) = 2;
    NV_R(31, 1);
    LFS(1, F_0_F5A4);
    NV_R(30, R(3));
    st16(base, (R(3) + 1686), R(31));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    BL(0x809EBF50u, hle_fn_3_48430);
    R(3) = 0;
    R(5) = 4;
    R(0) = 5;
    gm_set_u32(R(30) + 1648, R(3));
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    gm_set_u32(R(30) + 1592, R(5));
    gm_set_u32(R(30) + 1604, R(0));
    BL(0x809EBF74u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = gm_u8(R(30) + 840);
    if (CMPS(R(0), R(3)) == 0) {
        gm_set_u32(R(30) + 1628, R(31));
    }
}

/* 0x809EBFA0: daEnCrasher_c::finalizeState_AttackJump (its StateID's, sinit) */
static void ec_finalizeState_AttackJump(GM_CTX) {
    return;
}

/* 0x809EBFB0: daEnCrasher_c::executeState_AttackJump (its StateID's, sinit) */
static void ec_executeState_AttackJump(GM_CTX) {
    I2_FN(0x809EBFB0u);
    R(4) = R(3) + AC_POS_X;
    NV_R(31, EC_RO_F500);
    NV_R(29, R(3));
    NV_R(30, gm_u8(R(3) + 840));
    BL(0x809EBFE0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = R(3) & 0xFFu;
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    if (CMPU(R(30), R(0)) != 0) {
        R(3) = 1;
        R(0) = 0;
        st16(base, (R(29) + 1670), R(3));
        gm_set_u32(R(29) + 1628, R(0));
    }
    R(3) = R(29);
    BL(0x809EC008u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x809EC010u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    BL(0x809EC018u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 164);
        STFS(R(29) + AC_SPEED_Y, 0);
        R(3) = R(29);
        R(4) = EC_SID_ATTACKWALK;
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EC048u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = R(30);
    R(3) = R(29) + 492;
    BL(0x809EC054u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 348);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x809EC070u, checkWall__5dBc_cFPf_8006FA40);
    R(0) = gm_u8(R(29) + 840);
    R(4) = R(31) + 72;
    R(3) = R(29);
    R(5) = 1024;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x809EC08Cu, hle_fn_3_48930);
    R(3) = R(29);
    R(4) = 1;
    BL(0x809EC098u, hle_fn_3_48880);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EC0ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x809EC0B4u, hle_fn_3_48640);
}

/* 0x809EC0D0: daEnCrasher_c::initializeState_AttackWalk (its StateID's, sinit) */
static void ec_initializeState_AttackWalk(GM_CTX) {
    I2_FN(0x809EC0D0u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(0) = 96;
    LFS(1, F_0_F5A4);
    R(5) = 1;
    NV_R(31, 0);
    LFS(0, F_0_03125);
    R(4) = 2;
    NV_R(30, R(3));
    st16(base, (R(3) + 1686), R(5));
    STFS(R(3) + 1652, 1);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    st16(base, (R(3) + 1680), R(31));
    st16(base, (R(3) + 1690), R(0));
    STFS(R(3) + AC_ACCEL_F, 0);
    BL(0x809EC128u, hle_fn_3_48430);
    gm_set_u32(R(30) + 1648, R(31));
    R(3) = R(30) + 1412;
    LFS(1, R(30) + 1652);
    BL(0x809EC138u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x809EC150: daEnCrasher_c::finalizeState_AttackWalk (its StateID's, sinit) */
static void ec_finalizeState_AttackWalk(GM_CTX) {
    R(4) = 1;
    R(0) = 0;
    gm_set_u32(R(3) + 1604, R(4));
    gm_set_u32(R(3) + 1592, R(0));
}

/* 0x809EC170: daEnCrasher_c::executeState_AttackWalk (its StateID's, sinit) */
static void ec_executeState_AttackWalk(GM_CTX) {
    I2_FN(0x809EC170u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x11800000u;
    R(0) = R(4) + 16641;
    gm_set_u32(R(3) + 1604, R(0));
    NV_R(29, R(3));
    NV_R(30, EC_BSS_3D18);
    NV_R(31, EC_RO_F500);
    R(4) = R(3) + AC_POS_X;
    BL(0x809EC1ACu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = gm_u8(R(29) + 840);
    if (CMPS(R(0), R(3)) != 0) {
        R(0) = ld16(base, (R(29) + 1692));
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(29);
            BL(0x809EC1CCu, hle_fn_3_487C0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                st16(base, (R(29) + 1692), R(0));
            } else {
                R(0) = 32;
                st16(base, (R(29) + 1692), R(0));
            }
        }
    }
    R(3) = ld16(base, (R(29) + 1692));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(29) + 1692), R(0));
        R(0) = R(0) & 0xFFFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(28, gm_u8(R(29) + 840));
            R(3) = R(29);
            R(4) = R(29) + AC_POS_X;
            BL(0x809EC214u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
            R(0) = R(3) & 0xFFu;
            gm_set_u8(R(29) + 840, (uint8_t)R(3));
            if (CMPU(R(28), R(0)) != 0) {
                R(0) = 1;
                st16(base, (R(29) + 1670), R(0));
            }
        }
    }
    R(3) = ld16(base, (R(29) + 1680));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(29) + 1680), R(0));
    }
    R(3) = ld16(base, (R(29) + 1690));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(29) + 1690), R(0));
    } else {
        R(0) = 96;
        st16(base, (R(29) + 1690), R(0));
    }
    R(0) = ld16(base, (R(29) + 1680));
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(31) + 356);
        R(3) = R(29);
        BL(0x809EC278u, hle_fn_3_48850);
    }
    R(4) = gm_u8(R(29) + 840);
    R(3) = R(31) + 64;
    R(0) = ld16(base, (R(29) + 1680));
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(29) + AC_SPEED_MAX_X, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x809EC2A0u, hle_HandleXSpeed);
    }
    R(3) = R(29);
    BL(0x809EC2A8u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x809EC2B0u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    BL(0x809EC2B8u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 164);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x809EC2D4u, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0x100u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 164);
            R(0) = 8;
            st16(base, (R(29) + 1680), R(0));
            STFS(R(29) + 1652, 0);
        }
        LFS(0, R(31) + 164);
        R(0) = 48;
        STFS(R(29) + AC_SPEED_X, 0);
        st16(base, (R(29) + 1690), R(0));
    }
    R(0) = ld16(base, (R(29) + 1670));
    NV_R(27, 0);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(31) + 340);
        R(3) = R(29);
        LFS(2, R(31) + 320);
        BL(0x809EC328u, CheckIfPlayerBelow__5dEn_cFff_800978C0);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809EC344u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(30) + 272;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809EC358u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                R(0) = 1;
                gm_set_u32(R(29) + 1628, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(4) = R(30) + 336;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809EC390u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(4) = R(30) + 16;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809EC3ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                LFS(0, R(29) + AC_POS_X);
                NV_R(27, 1);
                STFS(R(29) + 1656, 0);
            }
        }
    }
    if (CMPS(R(27), 0) == 0) {
        R(0) = gm_u8(R(29) + 840);
        R(4) = R(31) + 72;
        R(3) = R(29);
        R(5) = 1024;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
        BL(0x809EC3DCu, hle_fn_3_48930);
        R(3) = R(29);
        R(4) = 1;
        BL(0x809EC3E8u, hle_fn_3_48880);
    }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EC3FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(27), 0) == 0) {
        R(3) = R(29);
        BL(0x809EC40Cu, hle_fn_3_48640);
    }
    R(11) = sp + 32;
}

/* 0x809EC430: daEnCrasher_c::initializeState_ChangeWalkWait (its StateID's, sinit) */
static void ec_initializeState_ChangeWalkWait(GM_CTX) {
    I2_FN(0x809EC430u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x809EC44Cu, hle_fn_3_48430);
    R(0) = 4;
    gm_set_u32(R(31) + 1632, R(0));
}

/* 0x809EC470: daEnCrasher_c::finalizeState_ChangeWalkWait (its StateID's, sinit) */
static void ec_finalizeState_ChangeWalkWait(GM_CTX) {
    return;
}

/* 0x809EC480: daEnCrasher_c::executeState_ChangeWalkWait (its StateID's, sinit) */
static void ec_executeState_ChangeWalkWait(GM_CTX) {
    I2_FN(0x809EC480u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809EC4A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 1632);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 1632, R(0));
    }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A4;
    R(3) = R(31);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 1024;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x809EC4DCu, hle_fn_3_48930);
    R(3) = R(31) + 492;
    BL(0x809EC4E4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_F5A4);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x809EC504u, checkWall__5dBc_cFPf_8006FA40);
    R(0) = gm_u32(R(31) + 1632);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EC_SID_WALK;
        ctx->ctr = R(12);
        { ctx->lr = 0x809EC52Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809EC540: daEnCrasher_c::initializeState_Damege (its StateID's, sinit) */
static void ec_initializeState_Damege(GM_CTX) {
    I2_FN(0x809EC540u);
    R(4) = 3;
    NV_R(31, R(3));
    BL(0x809EC55Cu, hle_fn_3_48430);
    R(3) = 0x80AD0000u;
    R(4) = 0;
    LFS(0, F_0_F5A4);
    R(0) = 8;
    st16(base, (R(31) + AC_ANGLE_Y), R(4));
    st16(base, (R(31) + 1694), R(0));
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
}

/* 0x809EC590: daEnCrasher_c::finalizeState_Damege (its StateID's, sinit) */
static void ec_finalizeState_Damege(GM_CTX) {
    return;
}

/* 0x809EC5A0: daEnCrasher_c::executeState_Damege (its StateID's, sinit) */
static void ec_executeState_Damege(GM_CTX) {
    I2_FN(0x809EC5A0u);
    NV_R(31, R(3));
    BL(0x809EC5B8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809EC5C0u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x809EC5C8u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_F5A4);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1412;
    BL(0x809EC5E4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 1468;
        R(4) = 0;
        BL(0x809EC5F8u, hle_isEntryAnimationDone__Q23m3d8anmClrFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = ld16(base, (R(31) + 1694));
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(3) - 1;
                st16(base, (R(31) + 1694), R(0));
            }
            R(0) = ld16(base, (R(31) + 1694));
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31) + 328;
                BL(0x809EC628u, hle_ActivePhysics_AddToList);
                R(0) = 1;
                gm_set_u32(R(31) + 1628, R(0));
                R(3) = R(31);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = EC_SID_ATTACKWALK;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809EC64Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EC660u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EC674u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809EC690: daEnCrasher_c::initializeState_DieFumi (vtable 0x80AE5548 + 0x16C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x809EC690u);
    NV_R(31, R(3));
    BL(0x809EC6A8u, hle_dieFall_Begin__5dEn_cFv);
    R(5) = 0;
    R(0) = 9;
    st16(base, (R(31) + AC_ANGLE_Y), R(5));
    R(3) = R(31) + 1468;
    R(4) = 0;
    gm_set_u32(R(31) + 1636, R(5));
    gm_set_u32(R(31) + 1640, R(0));
    BL(0x809EC6C8u, fn_80166110);
}

/* 0x809EC6E0: daEnCrasher_c::finalizeState_DieFumi (vtable 0x80AE5548 + 0x174; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_finalizeState_DieFumi(GM_CTX) {
    return;
}

/* 0x809EC6F0: daEnCrasher_c::executeState_DieFumi (vtable 0x80AE5548 + 0x170; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_executeState_DieFumi(GM_CTX) {
    I2_FN(0x809EC6F0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1640);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1640, R(0));
    }
    R(0) = gm_u32(R(3) + 1640);
    if (CMPS(R(0), 0) == 0) {
        R(4) = (int16_t)ld16(base, (R(3) + 256));
        R(0) = R(4) - 1024;
        st16(base, (R(3) + 256), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), -5461) <= 0) {
            R(0) = -5461;
            st16(base, (R(3) + 256), R(0));
        }
        R(3) = R(31);
        BL(0x809EC74Cu, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x809EC754u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    }
    R(3) = R(31);
    BL(0x809EC75Cu, hle_fn_3_48990);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EC770u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809EC790: daEnCrasher_c::initializeState_DieFall (vtable 0x80AE5548 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_initializeState_DieFall(GM_CTX) {
    I2_FN(0x809EC790u);
    NV_R(31, R(3));
    BL(0x809EC7A8u, hle_fn_3_47BC0);
    R(3) = R(31);
    BL(0x809EC7B0u, hle_dieFall_Begin__5dEn_cFv);
    R(0) = gm_u8(R(31) + 840);
    R(5) = D_8042C1A4;
    R(3) = R(31) + 1468;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = 0;
    R(0) = (int16_t)ld16(base, (R(5) + R(0)));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    BL(0x809EC7D4u, fn_80166110);
}

/* 0x809EC7F0: daEnCrasher_c::finalizeState_DieFall (vtable 0x80AE5548 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_finalizeState_DieFall(GM_CTX) {
    return;
}

/* 0x809EC800: daEnCrasher_c::executeState_DieFall (vtable 0x80AE5548 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_executeState_DieFall(GM_CTX) {
    I2_FN(0x809EC800u);
    NV_R(31, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(0) = R(4) - 1024;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), -8192) <= 0) {
        R(0) = -8192;
        st16(base, (R(3) + 256), R(0));
    }
    R(3) = R(31);
    BL(0x809EC83Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809EC844u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_F584);
    R(4) = R(31) + AC_POS_X;
    BL(0x809EC858u, hle_DoStuffAndMarkDead);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809EC86Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809EC880: daEnCrasher_c::yoshifumiSE (vtable 0x80AE5548 + 0x278; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_yoshifumiSE(GM_CTX) {
    return;
}

/* 0x809EC890: daEnCrasher_c::spinfumiSE (vtable 0x80AE5548 + 0x268; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_spinfumiSE(GM_CTX) {
    return;
}

/* 0x809EC8A0: daEnCrasher_c::fumiSE (vtable 0x80AE5548 + 0x260; the slot's name from NSMBW-Decomp's dEn_c) */
static void ec_fumiSE(GM_CTX) {
    return;
}

/* 0x809EC8B0: daEnCrasher_c::dtor (vtable 0x80AE5548 + 0x48) */
static void ec_dtor(GM_CTX) {
    I2_FN(0x809EC8B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1468;
        BL(0x809EC8E0u, hle___dt__Q23m3d8anmClr_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809EC8F0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x809EC8FCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x809EC908u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809EC914u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809EC924u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809EC940: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ec_sinit(GM_CTX) {
    I2_FN(0x809EC940u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 368;
    NV_R(29, EC_PROFILE);
    R(3) = R(29) + 776;
    NV_R(26, gm_u32(R(29) + 776));
    R(6) = R(29) + 788;
    R(5) = R(29) + 800;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EC_BSS_3D18);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1100;
    R(10) = gm_u32(R(29) + 788);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 800);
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
    BL(0x809EC9C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 320));
    NV_R(31, EC_DATA_5A7C);
    R(12) = gm_u32(sp + 324);
    NV_R(30, 0x809F0000u);
    R(11) = gm_u32(sp + 328);
    R(4) = R(30) - 12208;
    R(10) = gm_u32(sp + 308);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x809ECA2Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 812;
    R(6) = R(29) + 824;
    R(5) = R(29) + 836;
    NV_R(26, gm_u32(R(29) + 812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1128;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 836);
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
    BL(0x809ECA8Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(30) - 12208;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x809ECAE8u, __register_global_object_809A2E40);
    R(3) = R(29) + 848;
    R(6) = R(29) + 860;
    R(5) = R(29) + 872;
    NV_R(26, gm_u32(R(29) + 848));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1156;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 860);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 872);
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
    BL(0x809ECB48u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(30) - 12208;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x809ECBA4u, __register_global_object_809A2E40);
    R(3) = R(29) + 884;
    R(6) = R(29) + 896;
    R(5) = R(29) + 908;
    NV_R(26, gm_u32(R(29) + 884));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1184;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 896);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 908);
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
    BL(0x809ECC04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(30) - 12208;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x809ECC60u, __register_global_object_809A2E40);
    R(3) = R(29) + 920;
    R(6) = R(29) + 932;
    R(5) = R(29) + 944;
    NV_R(26, gm_u32(R(29) + 920));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1220;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 932);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 944);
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
    BL(0x809ECCC0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(30) - 12208;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x809ECD1Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 956;
    R(6) = R(29) + 968;
    R(5) = R(29) + 980;
    NV_R(26, gm_u32(R(29) + 956));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1256;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 968);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 980);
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
    BL(0x809ECD7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) - 12208;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x809ECDD8u, __register_global_object_809A2E40);
    R(3) = R(29) + 992;
    R(6) = R(29) + 1004;
    R(5) = R(29) + 1016;
    NV_R(26, gm_u32(R(29) + 992));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1296;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1004);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1016);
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
    BL(0x809ECE38u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) - 12208;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x809ECE94u, __register_global_object_809A2E40);
    R(5) = R(29) + 1028;
    R(4) = R(29) + 1040;
    R(3) = R(29) + 1052;
    R(11) = gm_u32(R(29) + 1028);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1328);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1040);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1052);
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
    BL(0x809ECEF0u, hle_fn_3_4A350);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x809ECF00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EC_DATA_5A48);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x809F0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 12112;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 448;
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
    gm_set_u32(R(28) + 460, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x809ECF6Cu, __register_global_object_809A2E40);
    R(5) = R(29) + 1064;
    R(4) = R(29) + 1076;
    R(3) = R(29) + 1088;
    R(11) = gm_u32(R(29) + 1064);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1360);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1076);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1088);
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
    BL(0x809ECFC8u, hle_fn_3_4A340);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 524;
    BL(0x809ECFD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 524;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 12112;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 512;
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
    gm_set_u32(R(28) + 524, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x809ED038u, __register_global_object_809A2E40);
    R(11) = sp + 368;
}

/* 0x809ED110: not read further (by use): no calls */
static void ec_ed110(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809ED120: not read further (by use): no calls */
static void ec_ed120(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFUMI;
}

/* 0x809ED410: the profile's build (EN_CROW): new daEnCrow_c, its constructor inlined (the vtable 0x80AE5B50) */
static void enc_build(GM_CTX) {
    I2_FN(0x809ED410u);
    R(3) = 1816;
    BL(0x809ED434u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809ED444u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = ENC_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809ED458u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809ED468u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(30) + 1412);
        R(3) = R(28);
        BL(0x809ED474u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(29, R(30) + 1516);
        R(3) = ENC_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(29);
        BL(0x809ED48Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(3));
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
    }
    R(3) = R(30);
}

/* 0x809ED4E0: daEnCrow_c::create (vtable 0x80AE5B50 + 0x8) */
static void enc_create(GM_CTX) {
    I2_FN(0x809ED4E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENC_RO_F690);
    NV_R(30, R(3));
    BL(0x809ED504u, hle_fn_3_4A7E0);
    LFS(0, R(31) + 72);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x809ED520u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(5) = R(31) + 64;
    LFS(1, R(31) + 76);
    R(4) = R(30);
    R(0) = (int16_t)ld16(base, (R(5) + R(0)));
    R(5) = R(31) + 8;
    LFS(0, R(31) + 80);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30) + 328;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 1);
    STFS(R(30) + 216, 1);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 1);
    STFS(R(30) + AC_POS_Z, 0);
    BL(0x809ED564u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x809ED56Cu, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + 1276);
    R(3) = R(30);
    R(0) = R(0) | 0x20000u;
    gm_set_u32(R(30) + 1276, R(0));
    R(4) = ENC_SID_APPEAR;
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809ED594u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809ED5B0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void enc_createModel_d5b0(GM_CTX) {
    I2_FN(0x809ED5B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, ENC_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809ED5F0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 64;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 80;
    R(3) = R(3) + 4;
    BL(0x809ED608u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 80;
    BL(0x809ED618u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809ED63Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x809ED644u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 88;
    BL(0x809ED650u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x809ED670u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x809ED678u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809ED6A0: daEnCrow_c::execute (vtable 0x80AE5B50 + 0x20) */
static void enc_execute(GM_CTX) {
    I2_FN(0x809ED6A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809ED6C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 912);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809ED6E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358004;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809ED700u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809ED724u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358084;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809ED73Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + 1516);
                R(3) = R(31) + 1516;
                R(6) = R(31) + 1504;
                R(12) = gm_u32(R(12) + 160);
                R(4) = ENC_DATA_5B0C;
                R(5) = 0;
                R(7) = 0;
                R(8) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x809ED778u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809ED784u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809ED7A0: daEnCrow_c::draw (vtable 0x80AE5B50 + 0x2C) */
static void enc_draw(GM_CTX) {
    I2_FN(0x809ED7A0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809ED7BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809ED7D0: daEnCrow_c::deleteReady (vtable 0x80AE5B50 + 0x38) */
static void enc_deleteReady(GM_CTX) {
    return;
}

/* 0x809ED7E0: daEnCrow_c::doDelete (vtable 0x80AE5B50 + 0x14) */
static void enc_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809ED7F0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void enc_calcModel_d7f0(GM_CTX) {
    I2_FN(0x809ED7F0u);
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
    BL(0x809ED844u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809ED858u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809ED86Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809ED880u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809ED894u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x809ED8A0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809ED8ACu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x809ED8B8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x809ED8C0u, hle_fn_3_4AB10);
}

/* 0x809ED8E0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void enc_ed8e0(GM_CTX) {
    I2_FN(0x809ED8E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x809ED904u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1504;
    BL(0x809ED910u, hle_fn_8016F130);
}

/* 0x809ED930: daEnCrow_c::Normal_VsPlHitCheck (vtable 0x80AE5B50 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x809ED930u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(31, ENC_RO_F690);
    LFS(1, R(3) + 408);
    LFS(0, R(31) + 76);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    cr_fcmp(ctx, 0, F(1), F(0));
    NV_R(30, ENC_PROFILE);
    NV_R(29, gm_u32(R(5) + 4));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(6) = 0;
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = cntlzw(R(0));
    NV_R(28, rotl32(R(0), 27) & 0xFFu);
    BL(0x809ED98Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x809ED9A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(11) = sp + 80;
            return;
        }
        R(0) = rotl32(R(28), 2) & 0x3FCu;
        R(3) = R(30) + 56;
        R(3) = gm_u32(R(3) + R(0));
        R(5) = R(25) + 1504;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x809ED9D0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = R(25);
        R(4) = R(26);
        R(5) = R(27);
        BL(0x809ED9E0u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
        R(11) = sp + 80;
        return;
    }
    if (CMPS(R(3), 1) == 0) {
        R(0) = 0x43300000u;
        R(3) = D_8042C1A0;
        LFS(0, R(29) + 172);
        R(4) = gm_u8(R(3) + R(28));
        R(3) = R(30) + 108;
        STFS(sp + 24, 0);
        R(5) = sp + 24;
        R(4) = (int8_t)R(4);
        LFS(2, R(31) + 76);
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(4));
        LFS(1, R(29) + 176);
        R(4) = 0;
        gm_set_u32(sp + 40, R(0));
        R(6) = 0;
        { uint32_t ea_ = (R(31) + 96); FU(4) = ld64(base, ea_); }
        R(7) = 0;
        { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
        LFS(3, R(31) + 84);
        FS(4, F(0) - F(4));
        STFS(sp + 20, 2);
        LFS(0, R(31) + 88);
        STFS(sp + 28, 1);
        FS(2, F(3) * F(4));
        STFS(sp + 32, 0);
        STFS(sp + 16, 2);
        BL(0x809EDA5Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = R(30) + 120;
        R(5) = R(25) + 1504;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x809EDA74u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        LFS(0, sp + 20);
        LFS(1, sp + 16);
        R(3) = R(25);
        STFS(sp + 8, 1);
        R(4) = R(29);
        R(5) = sp + 8;
        R(6) = DEN_C_STATEID_DIEFUMI;
        STFS(sp + 12, 0);
        R(7) = 1;
        BL(0x809EDAA0u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
        R(11) = sp + 80;
        return;
    }
    if (CMPS(R(3), 3) == 0) {
        R(3) = R(25);
        R(4) = R(29);
        R(5) = 1;
        BL(0x809EDABCu, killByDieFall__5dEn_cFP13dStageActor_c_800A1190);
    }
    R(11) = sp + 80;
}

/* 0x809EDAE0: daEnCrow_c::Normal_VsYoshiHitCheck (vtable 0x80AE5B50 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x809EDAE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(6) = 0x80AD0000u;
    LFS(1, R(3) + 416);
    LFS(0, F_0_F6DC);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    cr_fcmp(ctx, 0, F(1), F(0));
    NV_R(31, gm_u32(R(5) + 4));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(6) = 0;
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = cntlzw(R(0));
    NV_R(30, rotl32(R(0), 27) & 0xFFu);
    BL(0x809EDB30u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EDB4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(11) = sp + 32;
            return;
        }
        R(0) = rotl32(R(30), 2) & 0x3FCu;
        R(3) = ENC_DATA_5AE8;
        R(5) = R(27) + 1504;
        R(3) = gm_u32(R(3) + R(0));
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x809EDB78u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        BL(0x809EDB88u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
        R(11) = sp + 32;
        return;
    }
    if (CMPS(R(3), 1) == 0) {
        R(3) = R(27);
        R(4) = R(31);
        BL(0x809EDBA0u, fn_800A0FB0);
    }
    R(11) = sp + 32;
}

/* 0x809EDBC0: daEnCrow_c::createIceActor (vtable 0x80AE5B50 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_createIceActor(GM_CTX) {
    I2_FN(0x809EDBC0u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = ENC_RO_F690;
    LFS(0, R(7) + 112);
    R(4) = R(7) + 104;
    R(5) = 1;
    LFS(2, R(7) + 116);
    R(0) = gm_u8(R(3) + 840);
    LFS(1, R(3) + 1512);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(3, R(3) + 1508);
    FS(6, F(1) - F(0));
    LFS(1, R(3) + 1504);
    LFS(0, R(4) + R(0));
    FS(5, F(3) - F(2));
    gm_set_u32(sp + 40, R(6));
    R(0) = 2;
    FS(4, F(1) + F(0));
    gm_set_u32(sp + 36, R(6));
    LFS(3, R(7) + 72);
    R(4) = sp + 32;
    gm_set_u32(sp + 44, R(6));
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 48, R(6));
    LFS(2, R(7) + 120);
    gm_set_u32(sp + 52, R(6));
    LFS(1, R(7) + 124);
    gm_set_u32(sp + 56, R(6));
    LFS(0, R(7) + 76);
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
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 4);
    STFS(sp + 40, 5);
    STFS(sp + 44, 6);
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
    BL(0x809EDCBCu, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809EDCD8u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809EDCF0: daEnCrow_c::setIceAnm (vtable 0x80AE5B50 + 0x230; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_setIceAnm(GM_CTX) {
    I2_FN(0x809EDCF0u);
    R(5) = 1;
    R(4) = ENC_DATA_5B38;
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0_F6DC);
    NV_R(30, R(3));
    BL(0x809EDD20u, hle_fn_3_4AFC0);
    LFS(1, R(31) - 2340);
    R(3) = R(30) + 1412;
    BL(0x809EDD2Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(31) - 2340);
    R(3) = R(30) + 1412;
    BL(0x809EDD38u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(30) + AC_SPEED_X);
    R(0) = 0;
    LFS(0, R(31) - 2340);
    st16(base, (R(30) + AC_ANGLE_X), R(0));
    if (wm_fge(GM_PASS, 1, 0)) {
        R(3) = 12288;
        R(0) = 6144;
        st16(base, (R(30) + AC_ANGLE_Y), R(3));
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
    } else {
        R(3) = -12288;
        R(0) = -6144;
        st16(base, (R(30) + AC_ANGLE_Y), R(3));
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
    }
}

/* 0x809EDD90: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void enc_setAnim_dd90(GM_CTX) {
    I2_FN(0x809EDD90u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x809EDDC0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x809EDDD8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x809EDDE8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1412;
    LFS(1, F_1_F6D8);
    BL(0x809EDDF8u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x809EDE20: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172, + 176 */
static void enc_ede20(GM_CTX) {
    I2_FN(0x809EDE20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80AD0000u;
    NV_R(26, R(3));
    LFS(31, F_1e09);
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(30, 0x80430000u);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(28);
        BL(0x809EDE60u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(27, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(28) & 0xFFu;
            R(4) = gm_u8(R(30) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(4) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 224);
                ctx->ctr = R(12);
                { ctx->lr = 0x809EDE90u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    LFS(3, R(27) + 172);
                    LFS(2, R(27) + 208);
                    LFS(1, R(27) + 176);
                    LFS(0, R(27) + 212);
                    FS(3, F(3) + F(2));
                    LFS(2, R(26) + AC_POS_X);
                    FS(1, F(1) + F(0));
                    LFS(0, R(26) + AC_POS_Y);
                    FS(2, F(3) - F(2));
                    FS(0, F(1) - F(0));
                    FS(1, F(2) * F(2));
                    FS(0, F(0) * F(0));
                    FS(0, F(1) + F(0));
                    cr_fcmp(ctx, 0, F(31), F(0));
                    if (CR_BIT(ctx, 1)) {
                        NV_R(29, R(27));
                        FU(31) = FU(0);
                    }
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(29);
    { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 32;
}

/* 0x809EDF10: daEnCrow_c::initializeState_Appear (its StateID's, sinit) */
static void enc_initializeState_Appear(GM_CTX) {
    I2_FN(0x809EDF10u);
    R(5) = 0;
    R(4) = ENC_DATA_5B08;
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0_F6DC);
    NV_R(30, R(3));
    BL(0x809EDF40u, hle_fn_3_4AFC0);
    R(0) = gm_u8(R(30) + 840);
    LFS(0, R(31) - 2340);
    R(3) = ENC_RO_F6C8;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(30) + AC_SPEED_Y, 0);
    LFS(1, R(3) + R(0));
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x809EDF80: daEnCrow_c::finalizeState_Appear (its StateID's, sinit) */
static void enc_finalizeState_Appear(GM_CTX) {
    return;
}

/* 0x809EDF90: daEnCrow_c::executeState_Appear (its StateID's, sinit) */
static void enc_executeState_Appear(GM_CTX) {
    I2_FN(0x809EDF90u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809EDFB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809EDFC0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25136);
    R(3) = gm_u32(R(3) - 25088);
    R(4) = R(4) + 0x90000u;
    LFS(0, R(31) + AC_POS_X);
    LFS(1, R(4) - 344);
    LFS(2, R(3) + 56);
    FS(1, F(2) - F(1));
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_X, 0);
    BL(0x809EDFF0u, fn_800B30C0);
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_15 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(2, R(31) + AC_POS_X);
        LFS(0, F_32);
        FS(0, F(0) + F(1));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) skip_15 = 1;
    }
    if (!skip_15) {
        if (CMPU(R(0), 0x1u) != 0) {
            return;
        }
        R(3) = 0x80AD0000u;
        LFS(2, R(31) + AC_POS_X);
        LFS(0, F_32);
        FS(0, F(1) - F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
    }
    R(3) = R(31);
    BL(0x809EE03Cu, hle_fn_3_4B050);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EE054u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        gm_set_u8(R(31) + 1488, (uint8_t)R(0));
        R(3) = R(31);
        R(4) = ENC_SID_LOOP;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EE078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809EE090: daEnCrow_c::initializeState_Loop (its StateID's, sinit) */
static void enc_initializeState_Loop(GM_CTX) {
    I2_FN(0x809EE090u);
    R(5) = 0x80AD0000u;
    R(4) = ENC_DATA_5B40;
    LFS(1, F_4);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x809EE0BCu, hle_fn_3_4AFC0);
    R(4) = gm_u8(R(31) + 840);
    R(0) = 0;
    gm_set_u32(R(31) + 1468, R(0));
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = ENC_RO_F6C8;
    LFS(0, R(3) + R(0));
    STFS(R(31) + AC_SPEED_F, 0);
}

/* 0x809EE0F0: daEnCrow_c::finalizeState_Loop (its StateID's, sinit) */
static void enc_finalizeState_Loop(GM_CTX) {
    return;
}

/* 0x809EE100: daEnCrow_c::executeState_Loop (its StateID's, sinit) */
static void enc_executeState_Loop(GM_CTX) {
    I2_FN(0x809EE100u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENC_RO_F690);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809EE13Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 840);
    R(4) = R(31) + 48;
    LFS(2, R(31) + 144);
    R(3) = R(30) + AC_SPEED_F;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(4) + R(0));
    BL(0x809EE158u, fn_8015F470);
    R(4) = gm_u32(R(30) + 1468);
    R(3) = R(31) + 64;
    R(0) = gm_u8(R(30) + 840);
    R(4) = R(4) + 0xA0000u;
    R(5) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    gm_set_u32(R(30) + 1468, R(4));
    R(4) = rotl32(R(4), 20) & 0xFFFFFu;
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    NV_R(29, (int16_t)R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(5), -16384);
    R(0) = R(29) + R(0);
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    if (!CR_BIT(ctx, 2)) {
        st16(base, sp + 12, R(5));
        R(3) = sp + 12;
        R(4) = -16384;
        R(5) = 64;
        R(6) = 512;
        R(7) = 64;
        BL(0x809EE1ACu, hle_fn_8015F200);
        R(0) = (int16_t)R(3);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = -16384;
            st16(base, (R(30) + AC_ANGLE_Z), R(0));
        } else {
            R(0) = (int16_t)ld16(base, sp + 12);
            st16(base, (R(30) + AC_ANGLE_Z), R(0));
        }
    }
    st16(base, sp + 10, R(29));
    R(3) = sp + 10;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 148);
    FS(1, F(0) * F(1));
    BL(0x809EE1E0u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + AC_SPEED_F);
    R(3) = sp + 8;
    FS(0, F(0) * F(1));
    STFS(R(30) + AC_SPEED_X, 0);
    st16(base, sp + 8, R(29));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 148);
    FS(1, F(0) * F(1));
    BL(0x809EE204u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 152);
    R(3) = R(30);
    FS(0, F(0) * F(1));
    STFS(R(30) + AC_SPEED_Y, 0);
    BL(0x809EE218u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    R(5) = gm_u32(DBG_C_M_BG_P);
    R(0) = 0xC000000u;
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(5) = R(5) + 0x90000u;
    R(3) = gm_u32(R(30) + 1468);
    LFS(1, R(5) - 344);
    LFS(2, R(4) + 56);
    cr_cmp_u(ctx, 0, R(3), R(0));
    LFS(0, R(30) + AC_POS_X);
    FS(1, F(2) - F(1));
    FS(0, F(0) + F(1));
    STFS(R(30) + AC_POS_X, 0);
    if (CR_BIT(ctx, 0)) {
        return;
    }
    R(3) = gm_u8(R(30) + 1488);
    R(3) = (int8_t)R(3);
    BL(0x809EE260u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    NV_R(29, 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(28);
        R(3) = sp + 28;
        BL(0x809EE27Cu, hle_Actor_GetVec3WithValuesAdded);
        LFS(1, R(31) + 156);
        LFS(0, sp + 32);
        LFS(2, R(30) + AC_POS_Y);
        FS(0, F(1) + F(0));
        if (wm_fge(GM_PASS, 2, 0)) {
            NV_R(29, 1);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(4) = R(28);
        R(3) = sp + 16;
        BL(0x809EE2B0u, hle_Actor_GetVec3WithValuesAdded);
        LFS(0, sp + 16);
        STFS(R(30) + 1492, 0);
        R(3) = R(30);
        R(4) = ENC_SID_SWOOP;
        LFS(0, sp + 20);
        STFS(R(30) + 1496, 0);
        LFS(0, sp + 24);
        STFS(R(30) + 1500, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EE2E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ENC_SID_ESCAPE2;
    ctx->ctr = R(12);
    { ctx->lr = 0x809EE304u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809EE330: daEnCrow_c::initializeState_Swoop (its StateID's, sinit) */
static void enc_initializeState_Swoop(GM_CTX) {
    I2_FN(0x809EE330u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = ENC_DATA_5B38;
    NV_R(31, ENC_RO_F690);
    NV_R(30, R(3));
    LFS(1, R(31) + 76);
    BL(0x809EE364u, hle_fn_3_4AFC0);
    LFS(2, R(30) + AC_POS_Y);
    LFS(0, R(30) + 1496);
    LFS(1, R(31) + 156);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + 160);
    FS(1, F(2) - F(1));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_16 = 0;
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        st16(base, (R(30) + 1480), R(0));
        skip_16 = 1;
    }
    if (!skip_16) {
        if (CMPS(R(0), 7) > 0) {
            R(0) = 7;
            st16(base, (R(30) + 1480), R(0));
            skip_16 = 1;
        }
        if (!skip_16) {
            st16(base, (R(30) + 1480), R(0));
        }
    }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x809EE3CCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 495;
    R(6) = 0;
    BL(0x809EE3E0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = 0;
    R(0) = 56;
    gm_set_u32(R(30) + 1472, R(3));
    st16(base, (R(30) + 1280), R(0));
}

/* 0x809EE410: daEnCrow_c::finalizeState_Swoop (its StateID's, sinit) */
static void enc_finalizeState_Swoop(GM_CTX) {
    return;
}

/* 0x809EE420: daEnCrow_c::executeState_Swoop (its StateID's, sinit) */
static void enc_executeState_Swoop(GM_CTX) {
    I2_FN(0x809EE420u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENC_RO_F690);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809EE454u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(30) + 1468);
    R(0) = 0x10000000u;
    if (CMPU(R(4), R(0)) < 0) {
        R(0) = ld16(base, (R(30) + 1480));
        R(3) = R(31) + 208;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = (int16_t)ld16(base, (R(3) + R(0)));
        R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
        R(0) = R(4) + R(0);
        gm_set_u32(R(30) + 1468, R(0));
    }
    R(4) = ld16(base, (R(30) + 1480));
    R(3) = R(31) + 224;
    R(5) = gm_u32(R(30) + 1472);
    R(0) = 0x8000000u;
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(3) = (int16_t)ld16(base, (R(3) + R(4)));
    R(3) = rotl32(R(3), 12) & 0xFFFFF000u;
    R(3) = R(5) + R(3);
    gm_set_u32(R(30) + 1472, R(3));
    if (CMPU(R(3), R(0)) > 0) {
        gm_set_u32(R(30) + 1472, R(0));
    }
    R(0) = ld16(base, (R(30) + 1280));
    if (CMPS(R(0), 0) != 0) {
        R(3) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        R(0) = R(3) - 2048;
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
    } else {
        R(0) = gm_u8(R(30) + 840);
        R(4) = R(31) + 164;
        R(3) = R(30) + AC_ANGLE_Z;
        R(5) = 512;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
        BL(0x809EE4E8u, hle_SmoothRotation__FPsss);
        R(0) = gm_u8(R(30) + 840);
        R(4) = R(31) + 168;
        R(3) = R(30) + AC_ANGLE_Y;
        R(5) = 1024;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
        BL(0x809EE504u, hle_SmoothRotation__FPsss);
    }
    R(0) = gm_u32(R(30) + 1468);
    R(3) = sp + 10;
    R(0) = rotl32(R(0), 20) & 0xFFFFFu;
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 148);
    FS(1, F(0) * F(1));
    BL(0x809EE524u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + AC_SPEED_F);
    R(3) = sp + 8;
    R(0) = gm_u32(R(30) + 1472);
    FS(0, F(0) * F(1));
    R(0) = rotl32(R(0), 20) & 0xFFFFFu;
    STFS(R(30) + AC_SPEED_X, 0);
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 148);
    FS(1, F(0) * F(1));
    BL(0x809EE550u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = ld16(base, (R(30) + 1480));
    R(4) = R(31) + 176;
    R(3) = R(30);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    FS(0, F(0) * F(1));
    STFS(R(30) + AC_SPEED_Y, 0);
    BL(0x809EE574u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u8(R(30) + 840);
    R(3) = D_8042C1A0;
    R(5) = 0x80430000u;
    R(3) = gm_u8(R(3) + R(0));
    R(4) = 0x80430000u;
    R(5) = gm_u32(R(5) - 25136);
    R(0) = 0x43300000u;
    R(4) = gm_u32(R(4) - 25088);
    R(3) = (int8_t)R(3);
    R(5) = R(5) + 0x90000u;
    gm_set_u32(sp + 16, R(0));
    R(0) = R(3) ^ 0x80000000u;
    LFS(2, R(5) - 344);
    gm_set_u32(sp + 20, R(0));
    LFS(3, R(4) + 56);
    { uint32_t ea_ = (R(31) + 96); FU(1) = ld64(base, ea_); }
    FS(5, F(3) - F(2));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    LFS(4, R(30) + AC_POS_X);
    FS(2, F(0) - F(1));
    LFS(3, R(30) + AC_SPEED_Y);
    LFS(0, R(30) + AC_SPEED_X);
    FS(4, F(4) + F(5));
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    FS(2, F(0) * F(2));
    STFS(R(30) + AC_POS_X, 4);
    BL(0x809EE5E4u, hle_fn_801611C0);
    R(0) = R(3);
    R(3) = R(30) + AC_ANGLE_X;
    R(4) = (int16_t)R(0);
    R(5) = 512;
    BL(0x809EE5F8u, hle_SmoothRotation__FPsss);
    R(3) = gm_u8(R(30) + 1488);
    R(3) = (int8_t)R(3);
    BL(0x809EE604u, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u8(R(30) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_17 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 240);
        LFS(0, R(3) + 172);
        LFS(2, R(30) + AC_POS_X);
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) skip_17 = 1;
    }
    if (!skip_17) {
        if (CMPU(R(0), 0x1u) != 0) {
            return;
        }
        LFS(1, R(3) + 172);
        LFS(0, R(31) + 240);
        LFS(2, R(30) + AC_POS_X);
        FS(0, F(1) - F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ENC_SID_ESCAPE;
    ctx->ctr = R(12);
    { ctx->lr = 0x809EE664u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809EE680: daEnCrow_c::initializeState_Escape (its StateID's, sinit) */
static void enc_initializeState_Escape(GM_CTX) {
    I2_FN(0x809EE680u);
    R(5) = 0;
    R(4) = ENC_DATA_5B08;
    NV_R(31, ENC_RO_F690);
    NV_R(30, R(3));
    LFS(1, R(31) + 140);
    BL(0x809EE6B4u, hle_fn_3_4AFC0);
    R(0) = gm_u8(R(30) + 840);
    R(3) = R(31) + 248;
    LFS(1, R(31) + 140);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(31) + 256);
    LFS(2, R(3) + R(0));
    STFS(R(30) + AC_SPEED_MAX_X, 2);
    STFS(R(30) + AC_MAX_FALL_SPEED, 1);
    STFS(R(30) + AC_ACCEL_Y, 0);
}

/* 0x809EE6F0: daEnCrow_c::finalizeState_Escape (its StateID's, sinit) */
static void enc_finalizeState_Escape(GM_CTX) {
    return;
}

/* 0x809EE700: daEnCrow_c::executeState_Escape (its StateID's, sinit) */
static void enc_executeState_Escape(GM_CTX) {
    I2_FN(0x809EE700u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809EE728u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809EE730u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(5) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(31);
    R(4) = gm_u32(R(4) - 25088);
    R(5) = R(5) + 0x90000u;
    LFS(0, R(31) + AC_POS_X);
    LFS(1, R(5) - 344);
    LFS(2, R(4) + 56);
    FS(1, F(2) - F(1));
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_X, 0);
    BL(0x809EE764u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x809EE76Cu, hle_fn_8006CE70);
    R(4) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(3) + R(4));
    R(5) = 0x80AD0000u;
    gm_set_u32(sp + 8, R(0));
    R(3) = 0x80AD0000u;
    R(0) = (int8_t)R(4);
    LFS(3, R(31) + AC_SPEED_Y);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFS(0, F_1_F6D8);
    { uint32_t ea_ = (R(3) - 2320); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(3, F(3) - F(0));
    LFS(0, R(31) + AC_SPEED_X);
    FS(2, F(1) - F(2));
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    FS(2, F(0) * F(2));
    BL(0x809EE7C0u, hle_fn_801611C0);
    R(0) = R(3);
    R(3) = R(31) + AC_ANGLE_X;
    R(4) = (int16_t)R(0);
    R(5) = 8;
    R(6) = 1024;
    BL(0x809EE7D8u, hle_fn_8015F2E0);
    R(4) = gm_u8(R(31) + 840);
    R(3) = ENC_RO_F6D0;
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(3) + R(4)));
    if (CMPS(R(4), R(0)) != 0) {
        R(3) = R(31) + AC_ANGLE_Y;
        R(5) = 16;
        R(6) = 1024;
        BL(0x809EE808u, hle_fn_8015F2E0);
    }
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + AC_ANGLE_Z;
        R(4) = 0;
        R(5) = 16;
        R(6) = 1024;
        BL(0x809EE828u, hle_fn_8015F2E0);
    }
}

/* 0x809EE840: daEnCrow_c::initializeState_Escape2 (its StateID's, sinit) */
static void enc_initializeState_Escape2(GM_CTX) {
    I2_FN(0x809EE840u);
    R(5) = 0x80AD0000u;
    R(4) = ENC_DATA_5B08;
    LFS(1, F_0_F6DC);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x809EE86Cu, hle_fn_3_4AFC0);
    R(0) = gm_u8(R(31) + 840);
    R(3) = ENC_RO_F6C0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + R(0));
    STFS(R(31) + AC_SPEED_F, 0);
}

/* 0x809EE8A0: daEnCrow_c::finalizeState_Escape2 (its StateID's, sinit) */
static void enc_finalizeState_Escape2(GM_CTX) {
    return;
}

/* 0x809EE8B0: daEnCrow_c::executeState_Escape2 (its StateID's, sinit) */
static void enc_executeState_Escape2(GM_CTX) {
    I2_FN(0x809EE8B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, ENC_RO_F690);
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809EE8E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 1468);
    R(0) = 0x10000000u;
    R(3) = R(3) + 0x100000u;
    gm_set_u32(R(31) + 1468, R(3));
    if (CMPU(R(3), R(0)) > 0) {
        gm_set_u32(R(31) + 1468, R(0));
    }
    R(0) = gm_u32(R(31) + 1468);
    R(3) = sp + 10;
    R(0) = rotl32(R(0), 20) & 0xFFFFFu;
    st16(base, sp + 10, R(0));
    NV_R(29, (int16_t)R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 148);
    FS(1, F(0) * F(1));
    BL(0x809EE928u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + AC_SPEED_F);
    R(3) = sp + 8;
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_SPEED_X, 0);
    st16(base, sp + 8, R(29));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 148);
    FS(1, F(0) * F(1));
    BL(0x809EE94Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + 152);
    R(3) = R(31);
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_SPEED_Y, 0);
    BL(0x809EE960u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(5) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(30) + 64;
    R(4) = gm_u32(R(4) - 25088);
    R(5) = R(5) + 0x90000u;
    R(0) = gm_u8(R(31) + 840);
    LFS(1, R(4) + 56);
    LFS(0, R(5) - 344);
    R(4) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    FS(1, F(1) - F(0));
    LFS(0, R(31) + AC_POS_X);
    R(3) = (int16_t)ld16(base, (R(3) + R(4)));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(0, F(0) + F(1));
    R(0) = R(29) + R(3);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    STFS(R(31) + AC_POS_X, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + AC_ANGLE_Z;
        R(4) = 0;
        R(5) = 16;
        R(6) = 1024;
        BL(0x809EE9C4u, hle_fn_8015F2E0);
    }
}

/* 0x809EE9E0: daEnCrow_c::initializeState_Escape3 (its StateID's, sinit) */
static void enc_initializeState_Escape3(GM_CTX) {
    I2_FN(0x809EE9E0u);
    R(5) = 0x80AD0000u;
    R(4) = ENC_DATA_5B08;
    LFS(1, F_0_F6DC);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x809EEA0Cu, hle_fn_3_4AFC0);
    R(0) = gm_u8(R(31) + 840);
    R(3) = ENC_RO_F6C0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + R(0));
    STFS(R(31) + AC_SPEED_F, 0);
}

/* 0x809EEA40: daEnCrow_c::finalizeState_Escape3 (its StateID's, sinit) */
static void enc_finalizeState_Escape3(GM_CTX) {
    return;
}

/* 0x809EEA50: daEnCrow_c::executeState_Escape3 (its StateID's, sinit) */
static void enc_executeState_Escape3(GM_CTX) {
    I2_FN(0x809EEA50u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809EEA78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_SPEED_F);
    LFS(0, F_0_F6DC);
    R(3) = R(31);
    STFS(R(31) + AC_SPEED_X, 1);
    STFS(R(31) + AC_SPEED_Y, 0);
    BL(0x809EEA94u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25136);
    R(3) = gm_u32(R(3) - 25088);
    R(4) = R(4) + 0x90000u;
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    LFS(1, R(4) - 344);
    LFS(2, R(3) + 56);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(31) + AC_POS_X);
    FS(1, F(2) - F(1));
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_X, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + AC_ANGLE_Z;
        R(4) = 0;
        R(5) = 16;
        R(6) = 1024;
        BL(0x809EEAE0u, hle_fn_8015F2E0);
    }
}

/* 0x809EEB00: daEnCrow_c::initializeState_DieFumi (vtable 0x80AE5B50 + 0x16C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x809EEB00u);
    R(5) = 0x80AD0000u;
    R(4) = ENC_DATA_5B48;
    LFS(1, F_0_F6DC);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x809EEB2Cu, hle_fn_3_4AFC0);
    R(3) = R(31);
    BL(0x809EEB34u, dieFumi_Begin__5dEn_cFv_800A1470);
    R(0) = 21;
    gm_set_u32(R(31) + 1484, R(0));
}

/* 0x809EEB50: daEnCrow_c::finalizeState_DieFumi (vtable 0x80AE5B50 + 0x174; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_finalizeState_DieFumi(GM_CTX) {
    return;
}

/* 0x809EEB60: daEnCrow_c::executeState_DieFumi (vtable 0x80AE5B50 + 0x170; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_executeState_DieFumi(GM_CTX) {
    I2_FN(0x809EEB60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809EEB88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = R(3) + 4920;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    } else {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = R(3) - 4920;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    }
    R(3) = gm_u32(R(31) + 1484);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1484, R(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
        R(0) = R(3) + 768;
        st16(base, (R(31) + AC_ANGLE_X), R(0));
    }
    R(3) = R(31);
    BL(0x809EEBD4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809EEBDCu, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_F6D8);
    R(4) = R(31) + AC_POS_X;
    BL(0x809EEBF0u, hle_DoStuffAndMarkDead);
}

/* 0x809EEC10: daEnCrow_c::initializeState_DieFall (vtable 0x80AE5B50 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_initializeState_DieFall(GM_CTX) {
    I2_FN(0x809EEC10u);
    R(5) = 0x80AD0000u;
    R(4) = ENC_DATA_5B48;
    LFS(1, F_0_F6DC);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x809EEC3Cu, hle_fn_3_4AFC0);
    R(3) = R(31);
    BL(0x809EEC44u, hle_dieFall_Begin__5dEn_cFv);
    R(3) = gm_u8(R(31) + 840);
    R(0) = gm_u8(R(31) + 1113);
    if (CMPU(R(3), R(0)) == 0) {
        R(0) = 16;
        gm_set_u32(R(31) + 1484, R(0));
    } else {
        R(3) = -16384;
        R(0) = 32;
        st16(base, (R(31) + AC_ANGLE_X), R(3));
        gm_set_u32(R(31) + 1484, R(0));
    }
}

/* 0x809EEC90: daEnCrow_c::finalizeState_DieFall (vtable 0x80AE5B50 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_finalizeState_DieFall(GM_CTX) {
    return;
}

/* 0x809EECA0: daEnCrow_c::executeState_DieFall (vtable 0x80AE5B50 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_executeState_DieFall(GM_CTX) {
    I2_FN(0x809EECA0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x809EECC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 1484);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1484, R(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = gm_u8(R(31) + 840);
        R(0) = gm_u8(R(31) + 1113);
        if (CMPU(R(3), R(0)) == 0) {
            R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
            R(0) = R(3) + 1024;
            st16(base, (R(31) + AC_ANGLE_X), R(0));
        } else {
            R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
            R(0) = R(3) - 1024;
            st16(base, (R(31) + AC_ANGLE_X), R(0));
        }
    }
    R(0) = gm_u8(R(31) + 1113);
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = R(3) + 4920;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    } else {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(0) = R(3) - 4920;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    }
    R(3) = R(31);
    BL(0x809EED34u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809EED3Cu, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_F6D8);
    R(4) = R(31) + AC_POS_X;
    BL(0x809EED50u, hle_DoStuffAndMarkDead);
}

/* 0x809EED70: daEnCrow_c::fumiEffect (vtable 0x80AE5B50 + 0x264; the slot's name from NSMBW-Decomp's dEn_c) */
static void enc_fumiEffect(GM_CTX) {
    R(5) = R(3);
    R(3) = ENC_DATA_6050;
    R(4) = 0;
    R(5) = R(5) + 1504;
    R(6) = 0;
    R(7) = 0;
    hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ctx, base); return;
}

/* 0x809EED90: daEnCrow_c::finalUpdate (vtable 0x80AE5B50 + 0x5C) */
static void enc_finalUpdate(GM_CTX) {
    hle_fn_3_4AA20(ctx, base); return;
}

/* 0x809EEDA0: daEnCrow_c::dtor (vtable 0x80AE5B50 + 0x48) */
static void enc_dtor(GM_CTX) {
    I2_FN(0x809EEDA0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x5ECu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809EEDE4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809EEDF8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809EEE08u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x809EEE14u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x809EEE20u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x809EEE2Cu, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809EEE3Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809EEE60: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void enc_sinit(GM_CTX) {
    I2_FN(0x809EEE60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(29, ENC_PROFILE);
    R(3) = R(29) + 824;
    NV_R(26, gm_u32(R(29) + 824));
    R(6) = R(29) + 836;
    R(5) = R(29) + 848;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENC_BSS_3F80);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1112;
    R(10) = gm_u32(R(29) + 836);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 848);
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
    BL(0x809EEEE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 284));
    NV_R(31, ENC_DATA_601C);
    R(12) = gm_u32(sp + 288);
    NV_R(30, 0x809F0000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(30) - 2880;
    R(10) = gm_u32(sp + 272);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x809EEF4Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 860;
    R(6) = R(29) + 872;
    R(5) = R(29) + 884;
    NV_R(26, gm_u32(R(29) + 860));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1140;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 872);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 884);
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
    BL(0x809EEFACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(30) - 2880;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x809EF008u, __register_global_object_809A2E40);
    R(3) = R(29) + 896;
    R(6) = R(29) + 908;
    R(5) = R(29) + 920;
    NV_R(26, gm_u32(R(29) + 896));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1168;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 908);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 920);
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
    BL(0x809EF068u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(30) - 2880;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x809EF0C4u, __register_global_object_809A2E40);
    R(3) = R(29) + 932;
    R(6) = R(29) + 944;
    R(5) = R(29) + 956;
    NV_R(26, gm_u32(R(29) + 932));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1196;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 944);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 956);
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
    BL(0x809EF124u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(30) - 2880;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x809EF180u, __register_global_object_809A2E40);
    R(3) = R(29) + 968;
    R(6) = R(29) + 980;
    R(5) = R(29) + 992;
    NV_R(26, gm_u32(R(29) + 968));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1224;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 980);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 992);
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
    BL(0x809EF1E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) - 2880;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x809EF23Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 1004;
    R(6) = R(29) + 1016;
    R(5) = R(29) + 1028;
    NV_R(26, gm_u32(R(29) + 1004));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1252;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1016);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1028);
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
    BL(0x809EF29Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) - 2880;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x809EF2F8u, __register_global_object_809A2E40);
    R(5) = R(29) + 1040;
    R(4) = R(29) + 1052;
    R(3) = R(29) + 1064;
    R(11) = gm_u32(R(29) + 1040);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1280);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1052);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1064);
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
    BL(0x809EF354u, hle_fn_3_4C7C0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x809EF364u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, ENC_DATA_5FE8);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x809F0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 2784;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 384;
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
    gm_set_u32(R(28) + 396, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x809EF3D0u, __register_global_object_809A2E40);
    R(5) = R(29) + 1076;
    R(4) = R(29) + 1088;
    R(3) = R(29) + 1100;
    R(11) = gm_u32(R(29) + 1076);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1308);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1088);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1100);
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
    BL(0x809EF42Cu, hle_fn_3_4C7B0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x809EF43Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 2784;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 448;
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
    gm_set_u32(R(28) + 460, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x809EF49Cu, __register_global_object_809A2E40);
    R(11) = sp + 320;
}

/* 0x809EF580: not read further (by use): no calls */
static void enc_ef580(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x809EF590: not read further (by use): no calls */
static void enc_ef590(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFUMI;
}

/* 0x809EF880: the profile's build (EN_DOWN_DOKAN_FPAKKUN): new daEnDokanFPakkunDown_c, its constructor inlined (the vtable 0x80AE606C) */
static void eddf_build(GM_CTX) {
    I2_FN(0x809EF880u);
    R(3) = 1888;
    BL(0x809EF898u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809EF8A8u, fn_800281C0);
        R(3) = EDDF_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x809EF8D0: not read further (by use): calls fn_80028490, ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 260 */
static void eddf_ef8d0(GM_CTX) {
    I2_FN(0x809EF8D0u);
    NV_R(29, R(3));
    BL(0x809EF8F0u, fn_80028490);
    R(3) = 0x80AD0000u;
    NV_R(30, 0x80AD0000u);
    LFS(1, F_0_F7A0);
    R(0) = -32768;
    LFS(0, F_M16);
    NV_R(31, 0x802F0000u);
    STFS(R(29) + 208, 1);
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = R(31) - 6896;
    STFS(R(29) + 212, 0);
    STFS(R(29) + 216, 1);
    STFS(R(29) + 800, 1);
    STFS(R(29) + 804, 0);
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    BL(0x809EF930u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x809EF938u, hle_ActivePhysics_AddToList);
    R(4) = R(29);
    R(3) = R(29) + 1536;
    R(5) = R(31) - 6896;
    BL(0x809EF948u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(31) - 6896;
    LFS(2, R(31) - 6896);
    LFS(1, R(30) - 2140);
    R(3) = R(29) + 1536;
    LFS(0, R(4) + 4);
    STFS(R(29) + 1564, 2);
    FS(0, F(1) + F(0));
    STFS(R(29) + 1568, 0);
    BL(0x809EF96Cu, hle_ActivePhysics_AddToList);
}

/* 0x809EF990: not read further (by use): calls removeFromList__13ActivePhysicsFv, ActivePhysics_AddToList; fields + 172, + 176, + 1524, + 1528, + 1740 */
static void eddf_ef990(GM_CTX) {
    LFS(3, R(3) + 1740);
    R(4) = EDDF_RO_F798;
    LFS(1, R(3) + 1528);
    LFS(0, R(4) + 20);
    R(0) = 0;
    LFS(2, R(4) + 16);
    FS(4, F(0) + F(1));
    FS(7, F(3) - F(2));
    FS(2, F(1) - F(0));
    cr_fcmp(ctx, 0, F(4), F(7));
    if (CR_BIT(ctx, 1)) {
        FU(4) = FU(7);
        R(0) = 1;
    }
    FS(0, F(2) - F(4));
    LFS(1, R(4) + 20);
    FS(4, F(2) + F(4));
    LFS(5, R(4) + 24);
    LFS(3, R(3) + 176);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FU(6) = FU(0) & ~0x8000000000000000ull;
    LFS(2, R(3) + 1524);
    FS(4, F(5) * F(4));
    LFS(0, R(3) + 172);
    STFS(R(3) + 364, 1);
    F(6) = frsp(F(6));
    FS(0, F(2) - F(0));
    FS(4, F(4) - F(3));
    FS(2, F(5) * F(6));
    STFS(R(3) + 356, 0);
    STFS(R(3) + 360, 4);
    STFS(R(3) + 368, 2);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 8);
        STFS(R(3) + 1564, 0);
        STFS(R(3) + 1568, 0);
        STFS(R(3) + 1572, 0);
        STFS(R(3) + 1576, 0);
        R(3) = R(3) + 1536;
        hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
    }
    FS(0, F(3) - F(1));
    FS(3, F(1) + F(0));
    FS(2, F(0) - F(1));
    cr_fcmp(ctx, 0, F(3), F(7));
    if (CR_BIT(ctx, 1)) {
        FU(3) = FU(7);
    }
    FS(1, F(2) - F(3));
    LFS(0, R(4) + 20);
    FS(2, F(2) + F(3));
    LFS(5, R(4) + 24);
    LFS(3, R(3) + 176);
    FU(6) = FU(1) & ~0x8000000000000000ull;
    FS(4, F(5) * F(2));
    LFS(2, R(3) + 1524);
    LFS(1, R(3) + 172);
    F(6) = frsp(F(6));
    STFS(R(3) + 1572, 0);
    FS(0, F(2) - F(1));
    FS(3, F(4) - F(3));
    FS(1, F(5) * F(6));
    STFS(R(3) + 1564, 0);
    STFS(R(3) + 1568, 3);
    STFS(R(3) + 1576, 1);
    R(3) = R(3) + 1536;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x809EFAA0: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer */
static void eddf_efaa0(GM_CTX) {
    I2_FN(0x809EFAA0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    BL(0x809EFAB4u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
        return;
    }
    LFS(1, sp + 8);
    R(3) = 0x80AD0000u;
    LFS(0, F_80);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0x80AD0000u;
        LFS(1, sp + 12);
        LFS(0, F_0_F7A0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
        R(3) = 0;
        return;
    }
    R(3) = 0x80AD0000u;
    LFS(1, sp + 12);
    LFS(0, F_0_F7A0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 3;
        return;
    }
    R(3) = 2;
}

/* 0x809EFB40: not read further (by use): calls SmoothRotation__FPsss, SmoothRotation__FPsss, SmoothRotation__FPsss, SmoothRotation__FPsss, SmoothRotation__FPsss; fields + 1864 */
static void eddf_efb40(GM_CTX) {
    R(0) = gm_u32(R(3) + 1864);
    R(4) = 0;
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = -7000;
            R(5) = 192;
            R(3) = R(3) + 1728;
            hle_SmoothRotation__FPsss(ctx, base);
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(4) = 2000;
            R(5) = 192;
            R(3) = R(3) + 1728;
            hle_SmoothRotation__FPsss(ctx, base);
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(4) = -3500;
            R(5) = 192;
            R(3) = R(3) + 1728;
            hle_SmoothRotation__FPsss(ctx, base);
            return;
        }
        R(5) = 192;
        R(3) = R(3) + 1728;
        hle_SmoothRotation__FPsss(ctx, base);
        return;
    }
    R(4) = 4920;
    R(5) = 192;
    R(3) = R(3) + 1728;
    hle_SmoothRotation__FPsss(ctx, base);
}

/* 0x809EFBA0: not read further (by use): calls createIce__9dIceMng_cFP8dIceInfoi, __destroy_arr; fields + 172, + 180, + 1492, + 1740 */
static void eddf_efba0(GM_CTX) {
    I2_FN(0x809EFBA0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80360000u;
    R(7) = EDDF_RO_F798;
    LFS(0, R(7) + 32);
    R(4) = R(5) - 29844;
    R(6) = 0;
    LFS(2, R(7) + 16);
    R(0) = 4097;
    LFS(3, R(3) + 1492);
    LFS(1, R(3) + 1740);
    FS(6, F(3) - F(0));
    LFS(0, D_80358B6C);
    FS(3, F(1) - F(2));
    LFS(1, R(7) + 36);
    FS(4, F(2) / F(0));
    LFS(2, R(4) + 4);
    gm_set_u32(sp + 36, R(6));
    R(4) = sp + 32;
    LFS(0, R(7) + 8);
    R(5) = 1;
    FS(3, F(3) - F(6));
    gm_set_u32(sp + 40, R(6));
    gm_set_u32(sp + 44, R(6));
    FS(2, F(3) / F(2));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    FU(2) = FU(2) & ~0x8000000000000000ull;
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    F(5) = frsp(F(2));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    R(3) = R(3) + 1156;
    STFS(sp + 20, 4);
    STFS(sp + 24, 5);
    STFS(sp + 28, 1);
    STFS(sp + 8, 2);
    STFS(sp + 12, 6);
    STFS(sp + 16, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 6);
    STFS(sp + 44, 3);
    STFS(sp + 48, 4);
    STFS(sp + 52, 5);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x809EFCA8u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809EFCC4u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809EFCE0: not read further (by use): no calls; fields + 840, + 1864 */
static void eddf_efce0(GM_CTX) {
    R(4) = gm_u32(R(3) + 1864);
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(3) = R(0) ^ 0x1u;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 3) != 0) return;
    }
    R(3) = R(3) | 0x2u;
}

/* 0x809EFD10: daEnDokanFPakkunDown_c::eatMove (vtable 0x80AE606C + 0x94) */
static void eddf_eatMove(GM_CTX) {
    I2_FN(0x809EFD10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = sp + 32;
    BL(0x809EFD30u, hle_getTongueTipMtx__9daYoshi_cFP6mMtx_c);
    LFS(1, R(31) + 1512);
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 44);
    FS(0, F(1) - F(0));
    LFS(4, sp + 60);
    LFS(5, sp + 76);
    LFS(2, R(31) + 1516);
    FS(0, F(3) - F(0));
    LFS(1, R(31) + AC_POS_Y);
    STFS(sp + 20, 3);
    FS(6, F(2) - F(1));
    STFS(R(31) + AC_POS_X, 0);
    LFS(2, sp + 60);
    LFS(1, sp + 44);
    LFS(3, sp + 76);
    FS(0, F(2) - F(6));
    STFS(sp + 24, 4);
    STFS(R(31) + AC_POS_Y, 0);
    NV_R(31, gm_u32(sp + 92));
    STFS(sp + 28, 5);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
}

/* 0x809EFDA0: not read further (by use): calls fn_80028D90; fields + 1716, + 1718, + 1720, + 1722, + 1724, + 1726, + 1728, + 1730 */
static void eddf_efda0(GM_CTX) {
    I2_FN(0x809EFDA0u);
    R(4) = 0x80AD0000u;
    LFS(1, F_0_F7A0);
    NV_R(31, R(3));
    BL(0x809EFDC0u, fn_80028D90);
    R(0) = 0;
    st16(base, (R(31) + 1716), R(0));
    st16(base, (R(31) + 1718), R(0));
    st16(base, (R(31) + 1720), R(0));
    st16(base, (R(31) + 1722), R(0));
    st16(base, (R(31) + 1724), R(0));
    st16(base, (R(31) + 1726), R(0));
    st16(base, (R(31) + 1728), R(0));
    st16(base, (R(31) + 1730), R(0));
    st16(base, (R(31) + 1732), R(0));
}

/* 0x809EFE00: (empty; no StateID or vtable here refers to it) (by use) */
static void eddf_noop_efe00(GM_CTX) {
    return;
}

/* 0x809EFE10: not read further (by use): calls search__7fBase_cFUi, SmoothRotation__FPsss, fn_8015F200; fields + 96, + 172, + 220, + 872, + 876, + 1716, + 1722, + 1724 */
static void eddf_efe10(GM_CTX) {
    I2_FN(0x809EFE10u);
    NV_R(31, EDDF_RO_F798);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_803580C4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809EFE54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(3) + 872);
    BL(0x809EFE60u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(3) + 172);
        R(3) = R(30) + AC_ANGLE_Y;
        LFS(0, R(30) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(4) = R(31) + 40;
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(5) = 8192;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 28) & 0x1FEu;
        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
        BL(0x809EFE9Cu, hle_SmoothRotation__FPsss);
        R(3) = R(30) + 1882;
        R(4) = 12288;
        R(5) = 2;
        R(6) = 4096;
        R(7) = 256;
        BL(0x809EFEB4u, hle_fn_8015F200);
        LFS(2, R(30) + AC_SCALE_X);
        R(6) = (int16_t)ld16(base, (R(30) + 1882));
        LFS(1, R(31) + 44);
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
        LFS(0, R(31) + 48);
        FS(2, F(2) - F(1));
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(3) = (v_ >> 2); }
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        R(5) = (uint32_t)-(int32_t)R(4);
        R(4) = (uint32_t)-(int32_t)R(3);
        R(3) = (uint32_t)-(int32_t)R(6);
        R(0) = (uint32_t)-(int32_t)R(0);
        cr_fcmp(ctx, 0, F(2), F(0));
        st16(base, (R(30) + 1716), R(6));
        st16(base, (R(30) + 1722), R(5));
        st16(base, (R(30) + 1724), R(4));
        st16(base, (R(30) + 1726), R(3));
        st16(base, (R(30) + 1728), R(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
        STFS(R(30) + AC_SCALE_X, 2);
        STFS(R(30) + AC_SCALE_Y, 2);
        STFS(R(30) + AC_SCALE_Z, 2);
    }
}

/* 0x809EFF30: daEnDokanFPakkunDown_c::finalUpdate (vtable 0x80AE606C + 0x5C) */
static void eddf_finalUpdate(GM_CTX) {
    fn_8002D0C0(ctx, base); return;
}

/* 0x809EFF40: daEnDokanFPakkunDown_c::reviveCc (vtable 0x80AE606C + 0x9C) */
static void eddf_reviveCc(GM_CTX) {
    I2_FN(0x809EFF40u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x809EFF5Cu, hle_ActivePhysics_AddToList);
    R(3) = R(31) + 1536;
    BL(0x809EFF64u, hle_ActivePhysics_AddToList);
}

/* 0x809EFF80: daEnDokanFPakkunDown_c::removeCc (vtable 0x80AE606C + 0x98) */
static void eddf_removeCc(GM_CTX) {
    I2_FN(0x809EFF80u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x809EFF9Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1536;
    BL(0x809EFFA4u, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x809EFFC0: (empty; no StateID or vtable here refers to it) (by use) */
static void eddf_noop_effc0(GM_CTX) {
    return;
}

/* 0x809EFFD0: not read further (by use): calls fn_800A0DC0 */
static void eddf_effd0(GM_CTX) {
    I2_FN(0x809EFFD0u);
    R(4) = 0;
    BL(0x809EFFE4u, hle_fn_800A0DC0);
    R(3) = 1;
}

/* 0x809F0000: not read further (by use): no calls */
static void eddf_f0000(GM_CTX) {
    R(3) = 0;
}

/* 0x809F0010: not read further (by use): no calls */
static void eddf_f0010(GM_CTX) {
    R(3) = 0;
}

/* 0x809F0020: not read further (by use): no calls */
static void eddf_f0020(GM_CTX) {
    R(3) = 0;
}

/* 0x809F0030: not read further (by use): no calls */
static void eddf_f0030(GM_CTX) {
    R(3) = 1;
}

/* 0x809F0040: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3 */
static void eddf_f0040(GM_CTX) {
    I2_FN(0x809F0040u);
    R(4) = R(3) + AC_POS_X;
    BL(0x809F0054u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(3) = R(3) ^ 0x1u;
}

/* 0x809F0070: not read further (by use): no calls */
static void eddf_f0070(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 1704, R(0));
}

/* 0x809F0080: daEnDokanFPakkunDown_c::dtor (vtable 0x80AE606C + 0x48) */
static void eddf_dtor(GM_CTX) {
    I2_FN(0x809F0080u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809F00ACu, fn_800283D0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809F00BCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809F00E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eddf_sinit(GM_CTX) {
    I2_FN(0x809F00E0u);
    gptr sp = gm_frame_sp;
    R(12) = EDDF_PROFILE;
    R(5) = R(12) + 768;
    R(4) = R(12) + 780;
    R(3) = R(12) + 792;
    NV_R(30, R(12) + 804);
    R(11) = gm_u32(R(12) + 768);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 780);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 792);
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
    BL(0x809F0160u, hle_fn_3_4D500);
    NV_R(29, 0x80B10000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 16780;
    BL(0x809F0174u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16780;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EDDF_DATA_63AC;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_809F0270;
    R(8) = gm_u32(sp + 8);
    R(5) = EDDF_BSS_4180;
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
    gm_set_u32(R(29) + 16780, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809F01E4u, __register_global_object_809A2E40);
}

/* 0x809F02D0: not read further (by use): no calls */
static void eddf_f02d0(GM_CTX) {
    R(3) = D_80358084;
}

/* 0x809F05C0: the profile's build (EN_LEFT_DOKAN_FPAKKUN): new daEnDokanFPakkunLeft_c, its constructor inlined (the vtable 0x80AE6424) */
static void eldf_build(GM_CTX) {
    I2_FN(0x809F05C0u);
    R(3) = 1888;
    BL(0x809F05D8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F05E8u, fn_800281C0);
        R(3) = ELDF_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x809F0610: not read further (by use): calls fn_80028490, ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 260 */
static void eldf_f0610(GM_CTX) {
    I2_FN(0x809F0610u);
    NV_R(30, ELDF_RO_F7D0);
    NV_R(29, R(3));
    BL(0x809F0638u, fn_80028490);
    LFS(0, R(30) + 12);
    R(0) = 16384;
    LFS(1, R(30) + 8);
    NV_R(31, 0x802F0000u);
    STFS(R(29) + 208, 1);
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = R(31) - 6896;
    STFS(R(29) + 212, 0);
    STFS(R(29) + 216, 0);
    STFS(R(29) + 800, 1);
    STFS(R(29) + 804, 0);
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    BL(0x809F0670u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x809F0678u, hle_ActivePhysics_AddToList);
    R(4) = R(29);
    R(3) = R(29) + 1536;
    R(5) = R(31) - 6896;
    BL(0x809F0688u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) - 6896;
    LFS(2, R(30) + 16);
    LFS(1, R(3) + 4);
    R(3) = R(29) + 1536;
    LFS(0, R(31) - 6896);
    FS(1, F(2) + F(1));
    FS(0, F(2) + F(0));
    STFS(R(29) + 1568, 1);
    STFS(R(29) + 1564, 0);
    BL(0x809F06B0u, hle_ActivePhysics_AddToList);
}

/* 0x809F06D0: not read further (by use): calls removeFromList__13ActivePhysicsFv, ActivePhysics_AddToList; fields + 172, + 176, + 1524, + 1528, + 1736 */
static void eldf_f06d0(GM_CTX) {
    LFS(3, R(3) + 1736);
    R(4) = ELDF_RO_F7D0;
    LFS(1, R(3) + 1524);
    LFS(0, R(4) + 24);
    R(0) = 0;
    LFS(2, R(4) + 20);
    FS(4, F(0) + F(1));
    FS(7, F(3) - F(2));
    FS(2, F(1) - F(0));
    cr_fcmp(ctx, 0, F(4), F(7));
    if (CR_BIT(ctx, 1)) {
        FU(4) = FU(7);
        R(0) = 1;
    }
    FS(0, F(2) - F(4));
    LFS(1, R(4) + 24);
    FS(2, F(2) + F(4));
    LFS(3, R(4) + 28);
    LFS(5, R(3) + 1528);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FU(6) = FU(0) & ~0x8000000000000000ull;
    LFS(4, R(3) + 176);
    FS(2, F(3) * F(2));
    LFS(0, R(3) + 172);
    FS(4, F(5) - F(4));
    STFS(R(3) + 368, 1);
    F(5) = frsp(F(6));
    STFS(R(3) + 360, 4);
    FS(2, F(2) - F(0));
    FS(3, F(3) * F(5));
    STFS(R(3) + 356, 2);
    STFS(R(3) + 364, 3);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 12);
        STFS(R(3) + 1564, 0);
        STFS(R(3) + 1568, 0);
        STFS(R(3) + 1572, 0);
        STFS(R(3) + 1576, 0);
        R(3) = R(3) + 1536;
        hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
    }
    FS(0, F(0) - F(1));
    FS(3, F(1) + F(0));
    FS(2, F(0) - F(1));
    cr_fcmp(ctx, 0, F(3), F(7));
    if (CR_BIT(ctx, 1)) {
        FU(3) = FU(7);
    }
    FS(1, F(2) - F(3));
    LFS(0, R(4) + 24);
    FS(2, F(2) + F(3));
    LFS(3, R(4) + 28);
    LFS(5, R(3) + 1528);
    FU(6) = FU(1) & ~0x8000000000000000ull;
    LFS(4, R(3) + 176);
    FS(2, F(3) * F(2));
    LFS(1, R(3) + 172);
    F(6) = frsp(F(6));
    STFS(R(3) + 1576, 0);
    FS(0, F(2) - F(1));
    FS(4, F(5) - F(4));
    FS(1, F(3) * F(6));
    STFS(R(3) + 1564, 0);
    STFS(R(3) + 1568, 4);
    STFS(R(3) + 1572, 1);
    R(3) = R(3) + 1536;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x809F07E0: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer */
static void eldf_f07e0(GM_CTX) {
    I2_FN(0x809F07E0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    BL(0x809F07F4u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(3) = 0x80AD0000u;
    LFS(1, sp + 8);
    LFS(0, F_M80);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 3;
        return;
    }
    R(3) = 1;
}

/* 0x809F0840: not read further (by use): no calls; fields + 840 */
static void eldf_f0840(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(0) | 0x1u;
}

/* 0x809F0850: not read further (by use): calls SmoothRotation__FPsss, SmoothRotation__FPsss, SmoothRotation__FPsss; fields + 1864 */
static void eldf_f0850(GM_CTX) {
    R(0) = gm_u32(R(3) + 1864);
    R(4) = 0;
    if (CMPS(R(0), 3) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = -8448;
            R(5) = 256;
            R(3) = R(3) + 1728;
            hle_SmoothRotation__FPsss(ctx, base);
            return;
        }
        R(5) = 256;
        R(3) = R(3) + 1728;
        hle_SmoothRotation__FPsss(ctx, base);
        return;
    }
    R(4) = -7000;
    R(5) = 256;
    R(3) = R(3) + 1728;
    hle_SmoothRotation__FPsss(ctx, base);
}

/* 0x809F0890: not read further (by use): calls createIce__9dIceMng_cFP8dIceInfoi, __destroy_arr; fields + 176, + 180, + 1488, + 1736 */
static void eldf_f0890(GM_CTX) {
    I2_FN(0x809F0890u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80360000u;
    R(7) = ELDF_RO_F7D0;
    LFS(4, R(7) + 44);
    R(4) = R(5) - 29832;
    R(6) = 0;
    LFS(2, R(7) + 36);
    R(0) = 4098;
    LFS(3, R(3) + 1488);
    LFS(1, R(3) + 1736);
    FS(7, F(3) - F(2));
    LFS(0, R(7) + 40);
    LFS(2, D_80358B78);
    R(5) = 1;
    FS(8, F(1) - F(0));
    LFS(0, R(4) + 4);
    LFS(1, R(7) + 20);
    R(4) = sp + 32;
    FS(6, F(8) - F(7));
    gm_set_u32(sp + 36, R(6));
    FS(5, F(1) / F(0));
    LFS(1, R(7) + 28);
    gm_set_u32(sp + 40, R(6));
    LFS(3, R(7) + 48);
    gm_set_u32(sp + 44, R(6));
    LFS(0, R(7) + 12);
    FS(2, F(6) / F(2));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    FU(6) = FU(2) & ~0x8000000000000000ull;
    gm_set_u32(sp + 68, R(6));
    FS(2, F(7) + F(8));
    gm_set_u32(sp + 72, R(6));
    F(7) = frsp(F(6));
    FS(1, F(1) * F(2));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    LFS(2, R(3) + AC_POS_Y);
    LFS(6, R(3) + AC_POS_Z);
    R(3) = R(3) + 1156;
    FS(2, F(2) - F(3));
    STFS(sp + 20, 7);
    STFS(sp + 24, 5);
    STFS(sp + 28, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 6);
    STFS(sp + 36, 1);
    STFS(sp + 40, 2);
    STFS(sp + 44, 6);
    STFS(sp + 48, 7);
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
    BL(0x809F09B0u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809F09CCu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809F09F0: daEnDokanFPakkunLeft_c::eatMove (vtable 0x80AE6424 + 0x94) */
static void eldf_eatMove(GM_CTX) {
    I2_FN(0x809F09F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = sp + 32;
    BL(0x809F0A10u, hle_getTongueTipMtx__9daYoshi_cFP6mMtx_c);
    LFS(1, R(31) + 1512);
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 44);
    FS(0, F(1) - F(0));
    LFS(4, sp + 60);
    LFS(5, sp + 76);
    LFS(2, R(31) + 1516);
    FS(0, F(3) - F(0));
    LFS(1, R(31) + AC_POS_Y);
    STFS(sp + 20, 3);
    FS(6, F(2) - F(1));
    STFS(R(31) + AC_POS_X, 0);
    LFS(2, sp + 60);
    LFS(1, sp + 44);
    LFS(3, sp + 76);
    FS(0, F(2) - F(6));
    STFS(sp + 24, 4);
    STFS(R(31) + AC_POS_Y, 0);
    NV_R(31, gm_u32(sp + 92));
    STFS(sp + 28, 5);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
}

/* 0x809F0A80: not read further (by use): no calls; fields + 258, + 1716, + 1718, + 1720, + 1722, + 1724, + 1726, + 1728 */
static void eldf_f0a80(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1716), R(0));
    st16(base, (R(3) + 1718), R(0));
    st16(base, (R(3) + 1720), R(0));
    st16(base, (R(3) + 1722), R(0));
    st16(base, (R(3) + 1724), R(0));
    st16(base, (R(3) + 1726), R(0));
    st16(base, (R(3) + 1728), R(0));
    st16(base, (R(3) + 1730), R(0));
    st16(base, (R(3) + 1732), R(0));
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
}

/* 0x809F0AB0: (empty; no StateID or vtable here refers to it) (by use) */
static void eldf_noop_f0ab0(GM_CTX) {
    return;
}

/* 0x809F0AC0: not read further (by use): calls search__7fBase_cFUi, SmoothRotation__FPsss; fields + 96, + 220, + 872, + 876 */
static void eldf_f0ac0(GM_CTX) {
    I2_FN(0x809F0AC0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_803580C4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F0AF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(3) + 872);
    BL(0x809F0B04u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + AC_ANGLE_Y;
        R(4) = -16384;
        R(5) = 4096;
        BL(0x809F0B1Cu, hle_SmoothRotation__FPsss);
        R(3) = R(31) + 1716;
        R(4) = 4096;
        R(5) = 512;
        BL(0x809F0B2Cu, hle_SmoothRotation__FPsss);
        R(3) = R(31) + 1726;
        R(4) = 22528;
        R(5) = 3072;
        BL(0x809F0B3Cu, hle_SmoothRotation__FPsss);
        R(4) = 0x80AD0000u;
        R(3) = 0x80AD0000u;
        LFS(2, R(31) + AC_SCALE_X);
        LFS(1, F_0_025);
        LFS(0, F_0_7);
        FS(2, F(2) - F(1));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
        STFS(R(31) + AC_SCALE_X, 2);
        STFS(R(31) + AC_SCALE_Y, 2);
        STFS(R(31) + AC_SCALE_Z, 2);
    }
}

/* 0x809F0B80: not read further (by use): calls fn_800962A0 */
static void eldf_f0b80(GM_CTX) {
    R(4) = R(3) + AC_POS_X;
    fn_800962A0(ctx, base); return;
}

/* 0x809F0B90: not read further (by use): no calls */
static void eldf_f0b90(GM_CTX) {
    R(0) = 3;
    gm_set_u32(R(3) + 1704, R(0));
}

/* 0x809F0BA0: daEnDokanFPakkunLeft_c::dtor (vtable 0x80AE6424 + 0x48) */
static void eldf_dtor(GM_CTX) {
    I2_FN(0x809F0BA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809F0BCCu, fn_800283D0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809F0BDCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809F0C00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eldf_sinit(GM_CTX) {
    I2_FN(0x809F0C00u);
    gptr sp = gm_frame_sp;
    R(12) = ELDF_PROFILE;
    R(5) = R(12) + 768;
    R(4) = R(12) + 780;
    R(3) = R(12) + 792;
    NV_R(30, R(12) + 804);
    R(11) = gm_u32(R(12) + 768);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 780);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 792);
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
    BL(0x809F0C80u, hle_fn_3_4E020);
    NV_R(29, 0x80B10000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 16844;
    BL(0x809F0C94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16844;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = ELDF_DATA_6764;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_809F0D90;
    R(8) = gm_u32(sp + 8);
    R(5) = ELDF_BSS_41C0;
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
    gm_set_u32(R(29) + 16844, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809F0D04u, __register_global_object_809A2E40);
}

/* 0x809F0DF0: not read further (by use): no calls */
static void eldf_f0df0(GM_CTX) {
    R(3) = D_80358084;
}

/* 0x809F10E0: the profile's build (EN_RIGHT_DOKAN_FPAKKUN): new daEnDokanFPakkunRight_c, its constructor inlined (the vtable 0x80AE67DC) */
static void erdf_build(GM_CTX) {
    I2_FN(0x809F10E0u);
    R(3) = 1888;
    BL(0x809F10F8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F1108u, fn_800281C0);
        R(3) = ERDF_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x809F1130: not read further (by use): calls fn_80028490, ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 260 */
static void erdf_f1130(GM_CTX) {
    I2_FN(0x809F1130u);
    NV_R(30, ERDF_RO_F810);
    NV_R(29, R(3));
    BL(0x809F1158u, fn_80028490);
    LFS(0, R(30) + 12);
    R(0) = -16384;
    LFS(1, R(30) + 8);
    NV_R(31, 0x802F0000u);
    STFS(R(29) + 208, 1);
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = R(31) - 6896;
    STFS(R(29) + 212, 0);
    STFS(R(29) + 216, 0);
    STFS(R(29) + 800, 1);
    STFS(R(29) + 804, 0);
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    BL(0x809F1190u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x809F1198u, hle_ActivePhysics_AddToList);
    R(4) = R(29);
    R(3) = R(29) + 1536;
    R(5) = R(31) - 6896;
    BL(0x809F11A8u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) - 6896;
    LFS(3, R(30) + 16);
    LFS(2, R(3) + 4);
    R(3) = R(29) + 1536;
    LFS(1, R(30) + 20);
    LFS(0, R(31) - 6896);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(29) + 1568, 2);
    STFS(R(29) + 1564, 0);
    BL(0x809F11D4u, hle_ActivePhysics_AddToList);
}

/* 0x809F11F0: not read further (by use): calls removeFromList__13ActivePhysicsFv, ActivePhysics_AddToList; fields + 172, + 176, + 1524, + 1528, + 1736 */
static void erdf_f11f0(GM_CTX) {
    LFS(2, R(3) + 1736);
    R(4) = ERDF_RO_F810;
    LFS(0, R(3) + 1524);
    LFS(1, R(4) + 20);
    R(0) = 0;
    LFS(3, R(4) + 24);
    FS(4, F(0) - F(1));
    FS(7, F(3) + F(2));
    FS(2, F(1) + F(0));
    cr_fcmp(ctx, 0, F(4), F(7));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(7);
        R(0) = 1;
    }
    FS(0, F(2) - F(4));
    LFS(1, R(4) + 20);
    FS(2, F(2) + F(4));
    LFS(3, R(4) + 28);
    LFS(5, R(3) + 1528);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FU(6) = FU(0) & ~0x8000000000000000ull;
    LFS(4, R(3) + 176);
    FS(2, F(3) * F(2));
    LFS(0, R(3) + 172);
    FS(4, F(5) - F(4));
    STFS(R(3) + 368, 1);
    F(5) = frsp(F(6));
    STFS(R(3) + 360, 4);
    FS(2, F(2) - F(0));
    FS(3, F(3) * F(5));
    STFS(R(3) + 356, 2);
    STFS(R(3) + 364, 3);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 12);
        STFS(R(3) + 1564, 0);
        STFS(R(3) + 1568, 0);
        STFS(R(3) + 1572, 0);
        STFS(R(3) + 1576, 0);
        R(3) = R(3) + 1536;
        hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
    }
    FS(0, F(1) + F(0));
    FS(3, F(0) - F(1));
    FS(2, F(1) + F(0));
    cr_fcmp(ctx, 0, F(3), F(7));
    if (CR_BIT(ctx, 0)) {
        FU(3) = FU(7);
    }
    FS(1, F(2) - F(3));
    LFS(0, R(4) + 20);
    FS(2, F(2) + F(3));
    LFS(3, R(4) + 28);
    LFS(5, R(3) + 1528);
    FU(6) = FU(1) & ~0x8000000000000000ull;
    LFS(4, R(3) + 176);
    FS(2, F(3) * F(2));
    LFS(1, R(3) + 172);
    F(6) = frsp(F(6));
    STFS(R(3) + 1576, 0);
    FS(0, F(2) - F(1));
    FS(4, F(5) - F(4));
    FS(1, F(3) * F(6));
    STFS(R(3) + 1564, 0);
    STFS(R(3) + 1568, 4);
    STFS(R(3) + 1572, 1);
    R(3) = R(3) + 1536;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x809F1300: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer */
static void erdf_f1300(GM_CTX) {
    I2_FN(0x809F1300u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    BL(0x809F1314u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(3) = 0x80AD0000u;
    LFS(1, sp + 8);
    LFS(0, F_80_F830);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 3;
        return;
    }
    R(3) = 1;
}

/* 0x809F1360: not read further (by use): no calls; fields + 840 */
static void erdf_f1360(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(0) = R(0) ^ 0x1u;
    R(3) = rotl32(R(0), 1) & 0xFFFFFFFEu;
}

/* 0x809F1370: not read further (by use): calls SmoothRotation__FPsss, SmoothRotation__FPsss, SmoothRotation__FPsss; fields + 1864 */
static void erdf_f1370(GM_CTX) {
    R(0) = gm_u32(R(3) + 1864);
    R(4) = 0;
    if (CMPS(R(0), 3) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = -8448;
            R(5) = 256;
            R(3) = R(3) + 1728;
            hle_SmoothRotation__FPsss(ctx, base);
            return;
        }
        R(5) = 256;
        R(3) = R(3) + 1728;
        hle_SmoothRotation__FPsss(ctx, base);
        return;
    }
    R(4) = -7000;
    R(5) = 256;
    R(3) = R(3) + 1728;
    hle_SmoothRotation__FPsss(ctx, base);
}

/* 0x809F13B0: not read further (by use): calls createIce__9dIceMng_cFP8dIceInfoi, __destroy_arr; fields + 176, + 180, + 1488, + 1736 */
static void erdf_f13b0(GM_CTX) {
    I2_FN(0x809F13B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80360000u;
    R(7) = ERDF_RO_F810;
    LFS(4, R(7) + 44);
    R(4) = R(5) - 29832;
    R(6) = 0;
    LFS(3, R(7) + 36);
    R(0) = 4098;
    LFS(2, R(3) + 1488);
    LFS(0, R(3) + 1736);
    FS(7, F(3) + F(2));
    LFS(1, R(7) + 40);
    LFS(2, D_80358B78);
    R(5) = 1;
    FS(8, F(1) + F(0));
    LFS(0, R(4) + 4);
    LFS(1, R(7) + 24);
    R(4) = sp + 32;
    FS(6, F(8) - F(7));
    gm_set_u32(sp + 36, R(6));
    FS(5, F(1) / F(0));
    LFS(1, R(7) + 28);
    gm_set_u32(sp + 40, R(6));
    LFS(3, R(7) + 48);
    gm_set_u32(sp + 44, R(6));
    LFS(0, R(7) + 12);
    FS(2, F(6) / F(2));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    FU(6) = FU(2) & ~0x8000000000000000ull;
    gm_set_u32(sp + 68, R(6));
    FS(2, F(7) + F(8));
    gm_set_u32(sp + 72, R(6));
    F(7) = frsp(F(6));
    FS(1, F(1) * F(2));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    LFS(2, R(3) + AC_POS_Y);
    LFS(6, R(3) + AC_POS_Z);
    R(3) = R(3) + 1156;
    FS(2, F(2) - F(3));
    STFS(sp + 20, 7);
    STFS(sp + 24, 5);
    STFS(sp + 28, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 6);
    STFS(sp + 36, 1);
    STFS(sp + 40, 2);
    STFS(sp + 44, 6);
    STFS(sp + 48, 7);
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
    BL(0x809F14D0u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809F14ECu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809F1510: daEnDokanFPakkunRight_c::eatMove (vtable 0x80AE67DC + 0x94) */
static void erdf_eatMove(GM_CTX) {
    I2_FN(0x809F1510u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = sp + 32;
    BL(0x809F1530u, hle_getTongueTipMtx__9daYoshi_cFP6mMtx_c);
    LFS(1, R(31) + 1512);
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 44);
    FS(0, F(1) - F(0));
    LFS(4, sp + 60);
    LFS(5, sp + 76);
    LFS(2, R(31) + 1516);
    FS(0, F(3) - F(0));
    LFS(1, R(31) + AC_POS_Y);
    STFS(sp + 20, 3);
    FS(6, F(2) - F(1));
    STFS(R(31) + AC_POS_X, 0);
    LFS(2, sp + 60);
    LFS(1, sp + 44);
    LFS(3, sp + 76);
    FS(0, F(2) - F(6));
    STFS(sp + 24, 4);
    STFS(R(31) + AC_POS_Y, 0);
    NV_R(31, gm_u32(sp + 92));
    STFS(sp + 28, 5);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
}

/* 0x809F15A0: not read further (by use): calls fn_80028D90; fields + 258, + 1716, + 1718, + 1720, + 1722, + 1724, + 1726, + 1728 */
static void erdf_f15a0(GM_CTX) {
    I2_FN(0x809F15A0u);
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(1, F_0_F81C);
    NV_R(31, 0);
    NV_R(30, R(3));
    st16(base, (R(3) + 1716), R(0));
    st16(base, (R(3) + 1718), R(0));
    st16(base, (R(3) + 1720), R(0));
    st16(base, (R(3) + 1722), R(0));
    st16(base, (R(3) + 1724), R(0));
    st16(base, (R(3) + 1726), R(0));
    st16(base, (R(3) + 1728), R(0));
    st16(base, (R(3) + 1730), R(0));
    st16(base, (R(3) + 1732), R(0));
    BL(0x809F15F0u, fn_80028D90);
    st16(base, (R(30) + AC_ANGLE_Y), R(31));
}

/* 0x809F1610: (empty; no StateID or vtable here refers to it) (by use) */
static void erdf_noop_f1610(GM_CTX) {
    return;
}

/* 0x809F1620: not read further (by use): calls search__7fBase_cFUi, SmoothRotation__FPsss; fields + 96, + 220, + 872, + 876 */
static void erdf_f1620(GM_CTX) {
    I2_FN(0x809F1620u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_803580C4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F1658u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(3) + 872);
    BL(0x809F1664u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + AC_ANGLE_Y;
        R(4) = 16384;
        R(5) = 4096;
        BL(0x809F167Cu, hle_SmoothRotation__FPsss);
        R(3) = R(31) + 1716;
        R(4) = 4096;
        R(5) = 512;
        BL(0x809F168Cu, hle_SmoothRotation__FPsss);
        R(3) = R(31) + 1726;
        R(4) = 22528;
        R(5) = 3072;
        BL(0x809F169Cu, hle_SmoothRotation__FPsss);
        R(4) = 0x80AD0000u;
        R(3) = 0x80AD0000u;
        LFS(2, R(31) + AC_SCALE_X);
        LFS(1, F_0_025_F844);
        LFS(0, F_0_7_F848);
        FS(2, F(2) - F(1));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
        STFS(R(31) + AC_SCALE_X, 2);
        STFS(R(31) + AC_SCALE_Y, 2);
        STFS(R(31) + AC_SCALE_Z, 2);
    }
}

/* 0x809F16E0: not read further (by use): calls fn_800962A0 */
static void erdf_f16e0(GM_CTX) {
    I2_FN(0x809F16E0u);
    R(4) = R(3) + AC_POS_X;
    BL(0x809F16F4u, fn_800962A0);
    R(3) = R(3) ^ 0x1u;
}

/* 0x809F1710: not read further (by use): no calls */
static void erdf_f1710(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + 1704, R(0));
}

/* 0x809F1720: daEnDokanFPakkunRight_c::dtor (vtable 0x80AE67DC + 0x48) */
static void erdf_dtor(GM_CTX) {
    I2_FN(0x809F1720u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809F174Cu, fn_800283D0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809F175Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809F1780: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void erdf_sinit(GM_CTX) {
    I2_FN(0x809F1780u);
    gptr sp = gm_frame_sp;
    R(12) = ERDF_PROFILE;
    R(5) = R(12) + 768;
    R(4) = R(12) + 780;
    R(3) = R(12) + 792;
    NV_R(30, R(12) + 804);
    R(11) = gm_u32(R(12) + 768);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 780);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 792);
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
    BL(0x809F1800u, hle_fn_3_4EBA0);
    NV_R(29, 0x80B10000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 16908;
    BL(0x809F1814u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16908;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = ERDF_DATA_6B1C;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_809F1910;
    R(8) = gm_u32(sp + 8);
    R(5) = ERDF_BSS_4200;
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
    gm_set_u32(R(29) + 16908, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809F1884u, __register_global_object_809A2E40);
}

/* 0x809F1970: not read further (by use): no calls */
static void erdf_f1970(GM_CTX) {
    R(3) = D_80358084;
}

/* 0x809F1C60: the profile's build (EN_UP_DOKAN_FPAKKUN): new daEnDokanFPakkunUp_c, its constructor inlined (the vtable 0x80AE6B94) */
static void eudf_build(GM_CTX) {
    I2_FN(0x809F1C60u);
    R(3) = 1888;
    BL(0x809F1C78u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F1C88u, fn_800281C0);
        R(3) = EUDF_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x809F1CB0: not read further (by use): calls fn_80028490, ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 260, + 1882 */
static void eudf_f1cb0(GM_CTX) {
    I2_FN(0x809F1CB0u);
    NV_R(30, R(3));
    BL(0x809F1CCCu, fn_80028490);
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    LFS(1, F_0_F858);
    R(0) = 0;
    LFS(0, F_16);
    NV_R(31, 0x802F0000u);
    STFS(R(30) + 208, 1);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) - 6896;
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 0);
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    st16(base, (R(30) + 1882), R(0));
    BL(0x809F1D10u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x809F1D18u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 1536;
    R(5) = R(31) - 6896;
    BL(0x809F1D28u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) - 6896;
    LFS(0, R(31) - 6896);
    LFS(1, R(3) + 4);
    R(3) = R(30) + 1536;
    STFS(R(30) + 1564, 0);
    STFS(R(30) + 1568, 1);
    BL(0x809F1D44u, hle_ActivePhysics_AddToList);
}

/* 0x809F1D60: not read further (by use): calls removeFromList__13ActivePhysicsFv, ActivePhysics_AddToList; fields + 172, + 176, + 1524, + 1528, + 1740 */
static void eudf_f1d60(GM_CTX) {
    LFS(2, R(3) + 1740);
    R(4) = EUDF_RO_F850;
    LFS(0, R(3) + 1528);
    LFS(1, R(4) + 20);
    R(0) = 0;
    LFS(3, R(4) + 16);
    FS(4, F(0) - F(1));
    FS(7, F(3) + F(2));
    FS(2, F(1) + F(0));
    cr_fcmp(ctx, 0, F(4), F(7));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(7);
        R(0) = 1;
    }
    FS(0, F(2) - F(4));
    LFS(1, R(4) + 20);
    FS(4, F(2) + F(4));
    LFS(5, R(4) + 24);
    LFS(3, R(3) + 176);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FU(6) = FU(0) & ~0x8000000000000000ull;
    LFS(2, R(3) + 1524);
    FS(4, F(5) * F(4));
    LFS(0, R(3) + 172);
    STFS(R(3) + 364, 1);
    F(6) = frsp(F(6));
    FS(0, F(2) - F(0));
    FS(4, F(4) - F(3));
    FS(2, F(5) * F(6));
    STFS(R(3) + 356, 0);
    STFS(R(3) + 360, 4);
    STFS(R(3) + 368, 2);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 8);
        STFS(R(3) + 1564, 0);
        STFS(R(3) + 1568, 0);
        STFS(R(3) + 1572, 0);
        STFS(R(3) + 1576, 0);
        R(3) = R(3) + 1536;
        hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
    }
    FS(0, F(1) + F(3));
    FS(3, F(0) - F(1));
    FS(2, F(1) + F(0));
    cr_fcmp(ctx, 0, F(3), F(7));
    if (CR_BIT(ctx, 0)) {
        FU(3) = FU(7);
    }
    FS(1, F(2) - F(3));
    LFS(0, R(4) + 20);
    FS(2, F(2) + F(3));
    LFS(5, R(4) + 24);
    LFS(3, R(3) + 176);
    FU(6) = FU(1) & ~0x8000000000000000ull;
    FS(4, F(5) * F(2));
    LFS(2, R(3) + 1524);
    LFS(1, R(3) + 172);
    F(6) = frsp(F(6));
    STFS(R(3) + 1572, 0);
    FS(0, F(2) - F(1));
    FS(3, F(4) - F(3));
    FS(1, F(5) * F(6));
    STFS(R(3) + 1564, 0);
    STFS(R(3) + 1568, 3);
    STFS(R(3) + 1576, 1);
    R(3) = R(3) + 1536;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x809F1E70: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172 */
static void eudf_f1e70(GM_CTX) {
    I2_FN(0x809F1E70u);
    R(4) = 0x80AD0000u;
    LFS(31, F_28);
    NV_R(31, 1);
    NV_R(30, 0x80430000u);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(29);
        BL(0x809F1EB4u, hle_getPlayer__9daPyMng_cFi);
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
                if (wm_fle(GM_PASS, 0, 31)) {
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

/* 0x809F1F30: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer */
static void eudf_f1f30(GM_CTX) {
    I2_FN(0x809F1F30u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    BL(0x809F1F44u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
        return;
    }
    LFS(1, sp + 8);
    R(3) = 0x80AD0000u;
    LFS(0, F_80_F870);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0x80AD0000u;
        LFS(1, sp + 12);
        LFS(0, F_0_F858);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    R(3) = 0x80AD0000u;
    LFS(1, sp + 12);
    LFS(0, F_0_F858);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 2;
        return;
    }
    R(3) = 3;
}

/* 0x809F1FD0: not read further (by use): calls createIce__9dIceMng_cFP8dIceInfoi, __destroy_arr; fields + 172, + 180, + 1492, + 1740 */
static void eudf_f1fd0(GM_CTX) {
    I2_FN(0x809F1FD0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80360000u;
    R(7) = EUDF_RO_F850;
    LFS(3, R(7) + 16);
    R(4) = R(5) - 29844;
    R(6) = 0;
    LFS(2, R(7) + 36);
    R(0) = 4097;
    LFS(0, R(3) + 1740);
    LFS(1, R(3) + 1492);
    FS(6, F(3) + F(0));
    LFS(0, D_80358B6C);
    FS(5, F(2) + F(1));
    LFS(2, R(4) + 4);
    FS(4, F(3) / F(0));
    LFS(1, R(7) + 40);
    gm_set_u32(sp + 36, R(6));
    R(4) = sp + 32;
    LFS(0, R(7) + 8);
    R(5) = 1;
    FS(3, F(5) - F(6));
    gm_set_u32(sp + 40, R(6));
    gm_set_u32(sp + 44, R(6));
    FS(2, F(3) / F(2));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    FU(2) = FU(2) & ~0x8000000000000000ull;
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    F(5) = frsp(F(2));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    R(3) = R(3) + 1156;
    STFS(sp + 20, 4);
    STFS(sp + 24, 5);
    STFS(sp + 28, 1);
    STFS(sp + 8, 2);
    STFS(sp + 12, 6);
    STFS(sp + 16, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 6);
    STFS(sp + 44, 3);
    STFS(sp + 48, 4);
    STFS(sp + 52, 5);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x809F20D8u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809F20F4u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809F2110: not read further (by use): calls SmoothRotation__FPsss, SmoothRotation__FPsss, SmoothRotation__FPsss, SmoothRotation__FPsss, SmoothRotation__FPsss; fields + 1864 */
static void eudf_f2110(GM_CTX) {
    R(0) = gm_u32(R(3) + 1864);
    R(4) = 0;
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = -7000;
            R(5) = 192;
            R(3) = R(3) + 1728;
            hle_SmoothRotation__FPsss(ctx, base);
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(4) = 2800;
            R(5) = 192;
            R(3) = R(3) + 1728;
            hle_SmoothRotation__FPsss(ctx, base);
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(4) = -3500;
            R(5) = 192;
            R(3) = R(3) + 1728;
            hle_SmoothRotation__FPsss(ctx, base);
            return;
        }
        R(5) = 192;
        R(3) = R(3) + 1728;
        hle_SmoothRotation__FPsss(ctx, base);
        return;
    }
    R(4) = 4920;
    R(5) = 192;
    R(3) = R(3) + 1728;
    hle_SmoothRotation__FPsss(ctx, base);
}

/* 0x809F2170: not read further (by use): no calls; fields + 840, + 1864 */
static void eudf_f2170(GM_CTX) {
    R(0) = gm_u32(R(3) + 1864);
    R(3) = gm_u8(R(3) + 840);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 2) != 0) return;
    }
    R(3) = R(3) | 0x2u;
}

/* 0x809F2190: daEnDokanFPakkunUp_c::eatMove (vtable 0x80AE6B94 + 0x94) */
static void eudf_eatMove(GM_CTX) {
    I2_FN(0x809F2190u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = sp + 32;
    BL(0x809F21B0u, hle_getTongueTipMtx__9daYoshi_cFP6mMtx_c);
    LFS(1, R(31) + 1512);
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 44);
    FS(0, F(1) - F(0));
    LFS(4, sp + 60);
    LFS(5, sp + 76);
    LFS(2, R(31) + 1516);
    FS(0, F(3) - F(0));
    LFS(1, R(31) + AC_POS_Y);
    STFS(sp + 20, 3);
    FS(6, F(2) - F(1));
    STFS(R(31) + AC_POS_X, 0);
    LFS(2, sp + 60);
    LFS(1, sp + 44);
    LFS(3, sp + 76);
    FS(0, F(2) - F(6));
    STFS(sp + 24, 4);
    STFS(R(31) + AC_POS_Y, 0);
    NV_R(31, gm_u32(sp + 92));
    STFS(sp + 28, 5);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
}

/* 0x809F2220: not read further (by use): calls fn_80028D90; fields + 1716, + 1718, + 1720, + 1722, + 1724, + 1726, + 1728, + 1730 */
static void eudf_f2220(GM_CTX) {
    I2_FN(0x809F2220u);
    R(4) = 0x80AD0000u;
    LFS(1, F_0_F858);
    NV_R(31, R(3));
    BL(0x809F2240u, fn_80028D90);
    R(0) = 0;
    st16(base, (R(31) + 1716), R(0));
    st16(base, (R(31) + 1718), R(0));
    st16(base, (R(31) + 1720), R(0));
    st16(base, (R(31) + 1722), R(0));
    st16(base, (R(31) + 1724), R(0));
    st16(base, (R(31) + 1726), R(0));
    st16(base, (R(31) + 1728), R(0));
    st16(base, (R(31) + 1730), R(0));
    st16(base, (R(31) + 1732), R(0));
}

/* 0x809F2280: (empty; no StateID or vtable here refers to it) (by use) */
static void eudf_noop_f2280(GM_CTX) {
    return;
}

/* 0x809F2290: not read further (by use): calls search__7fBase_cFUi, SmoothRotation__FPsss, fn_8015F200; fields + 96, + 172, + 220, + 872, + 876, + 1716, + 1722, + 1724 */
static void eudf_f2290(GM_CTX) {
    I2_FN(0x809F2290u);
    NV_R(31, EUDF_RO_F850);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_803580C4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F22D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(3) + 872);
    BL(0x809F22E0u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(3) + 172);
        R(3) = R(30) + AC_ANGLE_Y;
        LFS(0, R(30) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(4) = R(31) + 44;
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(5) = 8192;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 28) & 0x1FEu;
        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
        BL(0x809F231Cu, hle_SmoothRotation__FPsss);
        R(3) = R(30) + 1882;
        R(4) = 13312;
        R(5) = 2;
        R(6) = 4096;
        R(7) = 256;
        BL(0x809F2334u, hle_fn_8015F200);
        LFS(2, R(30) + AC_SCALE_X);
        R(6) = (int16_t)ld16(base, (R(30) + 1882));
        LFS(1, R(31) + 48);
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
        LFS(0, R(31) + 52);
        FS(2, F(2) - F(1));
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(3) = (v_ >> 2); }
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        R(5) = (uint32_t)-(int32_t)R(4);
        R(4) = (uint32_t)-(int32_t)R(3);
        R(3) = (uint32_t)-(int32_t)R(6);
        R(0) = (uint32_t)-(int32_t)R(0);
        cr_fcmp(ctx, 0, F(2), F(0));
        st16(base, (R(30) + 1716), R(6));
        st16(base, (R(30) + 1722), R(5));
        st16(base, (R(30) + 1724), R(4));
        st16(base, (R(30) + 1726), R(3));
        st16(base, (R(30) + 1728), R(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
        STFS(R(30) + AC_SCALE_X, 2);
        STFS(R(30) + AC_SCALE_Y, 2);
        STFS(R(30) + AC_SCALE_Z, 2);
    }
}

/* 0x809F23B0: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3 */
static void eudf_f23b0(GM_CTX) {
    R(4) = R(3) + AC_POS_X;
    hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3(ctx, base); return;
}

/* 0x809F23C0: not read further (by use): no calls */
static void eudf_f23c0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1704, R(0));
}

/* 0x809F23D0: daEnDokanFPakkunUp_c::dtor (vtable 0x80AE6B94 + 0x48) */
static void eudf_dtor(GM_CTX) {
    I2_FN(0x809F23D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809F23FCu, fn_800283D0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809F240Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809F2430: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eudf_sinit(GM_CTX) {
    I2_FN(0x809F2430u);
    gptr sp = gm_frame_sp;
    R(12) = EUDF_PROFILE;
    R(5) = R(12) + 768;
    R(4) = R(12) + 780;
    R(3) = R(12) + 792;
    NV_R(30, R(12) + 804);
    R(11) = gm_u32(R(12) + 768);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 780);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 792);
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
    BL(0x809F24B0u, hle_fn_3_4F850);
    NV_R(29, 0x80B10000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 16972;
    BL(0x809F24C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16972;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EUDF_DATA_6ED0;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_809F25C0;
    R(8) = gm_u32(sp + 8);
    R(5) = EUDF_BSS_4240;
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
    gm_set_u32(R(29) + 16972, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809F2534u, __register_global_object_809A2E40);
}

/* 0x809F2620: not read further (by use): no calls */
static void eudf_f2620(GM_CTX) {
    R(3) = D_80358084;
}

/* 0x809F2910: the profile's build (EN_DOWN_DOKAN_PAKKUN): new daEnDokanPakkunDown_c, its constructor inlined (the vtable 0x80AE6F44) */
static void eddp_build(GM_CTX) {
    I2_FN(0x809F2910u);
    R(3) = 1768;
    BL(0x809F292Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F293Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = D_80303F48;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809F2950u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809F2960u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x809F296Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(31) + 1536;
        R(4) = EDDP_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x809F2980u, hle___ct__13ActivePhysicsFv);
        R(4) = D_80304228;
        gm_set_u32(R(31) + 1752, R(4));
        R(3) = EDDP_VTABLE;
        gm_set_u32(R(31) + 1756, R(31));
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x809F29C0: not read further (by use): calls fn_8002BE40, ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 260 */
static void eddp_f29c0(GM_CTX) {
    I2_FN(0x809F29C0u);
    NV_R(29, R(3));
    BL(0x809F29E0u, fn_8002BE40);
    R(3) = 0x80AD0000u;
    NV_R(30, 0x80AD0000u);
    LFS(1, F_0_F890);
    R(0) = -32768;
    LFS(0, F_M16_F894);
    NV_R(31, 0x802F0000u);
    STFS(R(29) + 208, 1);
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = R(31) - 6896;
    STFS(R(29) + 212, 0);
    STFS(R(29) + 216, 1);
    STFS(R(29) + 800, 1);
    STFS(R(29) + 804, 0);
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    BL(0x809F2A20u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x809F2A28u, hle_ActivePhysics_AddToList);
    R(4) = R(29);
    R(3) = R(29) + 1536;
    R(5) = R(31) - 6896;
    BL(0x809F2A38u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(31) - 6896;
    LFS(2, R(31) - 6896);
    LFS(1, R(30) - 1900);
    R(3) = R(29) + 1536;
    LFS(0, R(4) + 4);
    STFS(R(29) + 1564, 2);
    FS(0, F(1) + F(0));
    STFS(R(29) + 1568, 0);
    BL(0x809F2A5Cu, hle_ActivePhysics_AddToList);
}

/* 0x809F2A80: not read further (by use): calls removeFromList__13ActivePhysicsFv, ActivePhysics_AddToList; fields + 172, + 176, + 1524, + 1528, + 1740 */
static void eddp_f2a80(GM_CTX) {
    LFS(3, R(3) + 1740);
    R(4) = EDDP_RO_F888;
    LFS(1, R(3) + 1528);
    LFS(0, R(4) + 20);
    R(0) = 0;
    LFS(2, R(4) + 16);
    FS(4, F(0) + F(1));
    FS(7, F(3) - F(2));
    FS(2, F(1) - F(0));
    cr_fcmp(ctx, 0, F(4), F(7));
    if (CR_BIT(ctx, 1)) {
        FU(4) = FU(7);
        R(0) = 1;
    }
    FS(0, F(2) - F(4));
    LFS(1, R(4) + 20);
    FS(4, F(2) + F(4));
    LFS(5, R(4) + 24);
    LFS(3, R(3) + 176);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FU(6) = FU(0) & ~0x8000000000000000ull;
    LFS(2, R(3) + 1524);
    FS(4, F(5) * F(4));
    LFS(0, R(3) + 172);
    STFS(R(3) + 364, 1);
    F(6) = frsp(F(6));
    FS(0, F(2) - F(0));
    FS(4, F(4) - F(3));
    FS(2, F(5) * F(6));
    STFS(R(3) + 356, 0);
    STFS(R(3) + 360, 4);
    STFS(R(3) + 368, 2);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 8);
        STFS(R(3) + 1564, 0);
        STFS(R(3) + 1568, 0);
        STFS(R(3) + 1572, 0);
        STFS(R(3) + 1576, 0);
        R(3) = R(3) + 1536;
        hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
    }
    FS(0, F(3) - F(1));
    FS(3, F(1) + F(0));
    FS(2, F(0) - F(1));
    cr_fcmp(ctx, 0, F(3), F(7));
    if (CR_BIT(ctx, 1)) {
        FU(3) = FU(7);
    }
    FS(1, F(2) - F(3));
    LFS(0, R(4) + 20);
    FS(2, F(2) + F(3));
    LFS(5, R(4) + 24);
    LFS(3, R(3) + 176);
    FU(6) = FU(1) & ~0x8000000000000000ull;
    FS(4, F(5) * F(2));
    LFS(2, R(3) + 1524);
    LFS(1, R(3) + 172);
    F(6) = frsp(F(6));
    STFS(R(3) + 1572, 0);
    FS(0, F(2) - F(1));
    FS(3, F(4) - F(3));
    FS(1, F(5) * F(6));
    STFS(R(3) + 1564, 0);
    STFS(R(3) + 1568, 3);
    STFS(R(3) + 1576, 1);
    R(3) = R(3) + 1536;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x809F2B90: daEnDokanPakkunDown_c::createIceActor (vtable 0x80AE6F44 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eddp_createIceActor(GM_CTX) {
    I2_FN(0x809F2B90u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80360000u;
    R(7) = EDDP_RO_F888;
    LFS(0, R(7) + 28);
    R(4) = R(5) - 29844;
    R(6) = 0;
    LFS(2, R(7) + 16);
    R(0) = 4097;
    LFS(3, R(3) + 1492);
    LFS(1, R(3) + 1740);
    FS(6, F(3) - F(0));
    LFS(0, D_80358B6C);
    FS(3, F(1) - F(2));
    LFS(1, R(7) + 32);
    FS(4, F(2) / F(0));
    LFS(2, R(4) + 4);
    gm_set_u32(sp + 36, R(6));
    R(4) = sp + 32;
    LFS(0, R(7) + 8);
    R(5) = 1;
    FS(3, F(3) - F(6));
    gm_set_u32(sp + 40, R(6));
    gm_set_u32(sp + 44, R(6));
    FS(2, F(3) / F(2));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    FU(2) = FU(2) & ~0x8000000000000000ull;
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    F(5) = frsp(F(2));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    R(3) = R(3) + 1156;
    STFS(sp + 20, 4);
    STFS(sp + 24, 5);
    STFS(sp + 28, 1);
    STFS(sp + 8, 2);
    STFS(sp + 12, 6);
    STFS(sp + 16, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 6);
    STFS(sp + 44, 3);
    STFS(sp + 48, 4);
    STFS(sp + 52, 5);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x809F2C98u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809F2CB4u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809F2CD0: daEnDokanPakkunDown_c::eatMove (vtable 0x80AE6F44 + 0x94) */
static void eddp_eatMove(GM_CTX) {
    I2_FN(0x809F2CD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = sp + 32;
    BL(0x809F2CF0u, hle_getTongueTipMtx__9daYoshi_cFP6mMtx_c);
    LFS(1, R(31) + 1512);
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 44);
    FS(0, F(1) - F(0));
    LFS(4, sp + 60);
    LFS(5, sp + 76);
    LFS(2, R(31) + 1516);
    FS(0, F(3) - F(0));
    LFS(1, R(31) + AC_POS_Y);
    STFS(sp + 20, 3);
    FS(6, F(2) - F(1));
    STFS(R(31) + AC_POS_X, 0);
    LFS(2, sp + 60);
    LFS(1, sp + 44);
    LFS(3, sp + 76);
    FS(0, F(2) - F(6));
    STFS(sp + 24, 4);
    STFS(R(31) + AC_POS_Y, 0);
    NV_R(31, gm_u32(sp + 92));
    STFS(sp + 28, 5);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
}

/* 0x809F2D60: daEnDokanPakkunDown_c::initializeState_EatIn (vtable 0x80AE6F44 + 0x1CC; the slot's name from NSMBW-Decomp's dEn_c) */
static void eddp_initializeState_EatIn(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1716), R(0));
    st16(base, (R(3) + 1718), R(0));
    st16(base, (R(3) + 1720), R(0));
    st16(base, (R(3) + 1722), R(0));
    st16(base, (R(3) + 1724), R(0));
    st16(base, (R(3) + 1726), R(0));
    st16(base, (R(3) + 1728), R(0));
    st16(base, (R(3) + 1730), R(0));
    st16(base, (R(3) + 1732), R(0));
}

/* 0x809F2D90: daEnDokanPakkunDown_c::finalizeState_EatIn (vtable 0x80AE6F44 + 0x1D4; the slot's name from NSMBW-Decomp's dEn_c) */
static void eddp_finalizeState_EatIn(GM_CTX) {
    return;
}

/* 0x809F2DA0: daEnDokanPakkunDown_c::executeState_EatIn (vtable 0x80AE6F44 + 0x1D0; the slot's name from NSMBW-Decomp's dEn_c) */
static void eddp_executeState_EatIn(GM_CTX) {
    I2_FN(0x809F2DA0u);
    NV_R(31, EDDP_RO_F888);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_803580C4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F2DE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(3) + 872);
    BL(0x809F2DF0u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(3) + 172);
        R(3) = R(30) + AC_ANGLE_Y;
        LFS(0, R(30) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(4) = R(31) + 36;
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(5) = 8192;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 28) & 0x1FEu;
        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
        BL(0x809F2E2Cu, hle_SmoothRotation__FPsss);
        R(3) = R(30) + 1760;
        R(4) = 12288;
        R(5) = 2;
        R(6) = 4096;
        R(7) = 256;
        BL(0x809F2E44u, hle_fn_8015F200);
        LFS(2, R(30) + AC_SCALE_X);
        R(6) = (int16_t)ld16(base, (R(30) + 1760));
        LFS(1, R(31) + 40);
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
        LFS(0, R(31) + 44);
        FS(2, F(2) - F(1));
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(3) = (v_ >> 2); }
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        R(5) = (uint32_t)-(int32_t)R(4);
        R(4) = (uint32_t)-(int32_t)R(3);
        R(3) = (uint32_t)-(int32_t)R(6);
        R(0) = (uint32_t)-(int32_t)R(0);
        cr_fcmp(ctx, 0, F(2), F(0));
        st16(base, (R(30) + 1716), R(6));
        st16(base, (R(30) + 1722), R(5));
        st16(base, (R(30) + 1724), R(4));
        st16(base, (R(30) + 1726), R(3));
        st16(base, (R(30) + 1728), R(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
        STFS(R(30) + AC_SCALE_X, 2);
        STFS(R(30) + AC_SCALE_Y, 2);
        STFS(R(30) + AC_SCALE_Z, 2);
    }
}

/* 0x809F2EC0: not read further (by use): no calls */
static void eddp_f2ec0(GM_CTX) {
    R(3) = 1;
}

/* 0x809F2ED0: not read further (by use): no calls */
static void eddp_f2ed0(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 1704, R(0));
}

/* 0x809F2EE0: daEnDokanPakkunDown_c::dtor (vtable 0x80AE6F44 + 0x48) */
static void eddp_dtor(GM_CTX) {
    I2_FN(0x809F2EE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1536;
            BL(0x809F2F18u, hle___dt__13ActivePhysicsFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809F2F28u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x809F2F34u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x809F2F40u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809F2F4Cu, hle___dt__5dEn_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809F2F5Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809F2F80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eddp_sinit(GM_CTX) {
    I2_FN(0x809F2F80u);
    gptr sp = gm_frame_sp;
    R(12) = EDDP_PROFILE;
    R(5) = R(12) + 800;
    R(4) = R(12) + 812;
    R(3) = R(12) + 824;
    NV_R(30, R(12) + 836);
    R(11) = gm_u32(R(12) + 800);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 812);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 824);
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
    BL(0x809F3000u, hle_fn_3_503A0);
    NV_R(29, 0x80B10000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 17036;
    BL(0x809F3014u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 17036;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EDDP_DATA_72A4;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_809F3110;
    R(8) = gm_u32(sp + 8);
    R(5) = EDDP_BSS_4280;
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
    gm_set_u32(R(29) + 17036, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809F3084u, __register_global_object_809A2E40);
}

/* 0x809F3170: not read further (by use): no calls */
static void eddp_f3170(GM_CTX) {
    R(3) = D_80358084;
}

/* 0x809F3460: the profile's build (EN_LEFT_DOKAN_PAKKUN): new daEnDokanPakkunLeft_c, its constructor inlined (the vtable 0x80AE731C) */
static void eldp_build(GM_CTX) {
    I2_FN(0x809F3460u);
    R(3) = 1768;
    BL(0x809F347Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F348Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = D_80303F48;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809F34A0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809F34B0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x809F34BCu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(31) + 1536;
        R(4) = ELDP_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x809F34D0u, hle___ct__13ActivePhysicsFv);
        R(4) = D_80304228;
        gm_set_u32(R(31) + 1752, R(4));
        R(3) = ELDP_VTABLE;
        gm_set_u32(R(31) + 1756, R(31));
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x809F3510: not read further (by use): calls fn_8002BE40, ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 260 */
static void eldp_f3510(GM_CTX) {
    I2_FN(0x809F3510u);
    NV_R(30, ELDP_RO_F8B8);
    NV_R(29, R(3));
    BL(0x809F3538u, fn_8002BE40);
    LFS(0, R(30) + 12);
    R(0) = 16384;
    LFS(1, R(30) + 8);
    NV_R(31, 0x802F0000u);
    STFS(R(29) + 208, 1);
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = R(31) - 6896;
    STFS(R(29) + 212, 0);
    STFS(R(29) + 216, 0);
    STFS(R(29) + 800, 1);
    STFS(R(29) + 804, 0);
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    BL(0x809F3570u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x809F3578u, hle_ActivePhysics_AddToList);
    R(4) = R(29);
    R(3) = R(29) + 1536;
    R(5) = R(31) - 6896;
    BL(0x809F3588u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) - 6896;
    LFS(2, R(30) + 16);
    LFS(1, R(3) + 4);
    R(3) = R(29) + 1536;
    LFS(0, R(31) - 6896);
    FS(1, F(2) + F(1));
    FS(0, F(2) + F(0));
    STFS(R(29) + 1568, 1);
    STFS(R(29) + 1564, 0);
    BL(0x809F35B0u, hle_ActivePhysics_AddToList);
}

/* 0x809F35D0: not read further (by use): calls removeFromList__13ActivePhysicsFv, ActivePhysics_AddToList; fields + 172, + 176, + 1524, + 1528, + 1736 */
static void eldp_f35d0(GM_CTX) {
    LFS(3, R(3) + 1736);
    R(4) = ELDP_RO_F8B8;
    LFS(1, R(3) + 1524);
    LFS(0, R(4) + 24);
    R(0) = 0;
    LFS(2, R(4) + 20);
    FS(4, F(0) + F(1));
    FS(7, F(3) - F(2));
    FS(2, F(1) - F(0));
    cr_fcmp(ctx, 0, F(4), F(7));
    if (CR_BIT(ctx, 1)) {
        FU(4) = FU(7);
        R(0) = 1;
    }
    FS(0, F(2) - F(4));
    LFS(1, R(4) + 24);
    FS(2, F(2) + F(4));
    LFS(3, R(4) + 28);
    LFS(5, R(3) + 1528);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FU(6) = FU(0) & ~0x8000000000000000ull;
    LFS(4, R(3) + 176);
    FS(2, F(3) * F(2));
    LFS(0, R(3) + 172);
    FS(4, F(5) - F(4));
    STFS(R(3) + 368, 1);
    F(5) = frsp(F(6));
    STFS(R(3) + 360, 4);
    FS(2, F(2) - F(0));
    FS(3, F(3) * F(5));
    STFS(R(3) + 356, 2);
    STFS(R(3) + 364, 3);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 12);
        STFS(R(3) + 1564, 0);
        STFS(R(3) + 1568, 0);
        STFS(R(3) + 1572, 0);
        STFS(R(3) + 1576, 0);
        R(3) = R(3) + 1536;
        hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
    }
    FS(0, F(0) - F(1));
    FS(3, F(1) + F(0));
    FS(2, F(0) - F(1));
    cr_fcmp(ctx, 0, F(3), F(7));
    if (CR_BIT(ctx, 1)) {
        FU(3) = FU(7);
    }
    FS(1, F(2) - F(3));
    LFS(0, R(4) + 24);
    FS(2, F(2) + F(3));
    LFS(3, R(4) + 28);
    LFS(5, R(3) + 1528);
    FU(6) = FU(1) & ~0x8000000000000000ull;
    LFS(4, R(3) + 176);
    FS(2, F(3) * F(2));
    LFS(1, R(3) + 172);
    F(6) = frsp(F(6));
    STFS(R(3) + 1576, 0);
    FS(0, F(2) - F(1));
    FS(4, F(5) - F(4));
    FS(1, F(3) * F(6));
    STFS(R(3) + 1564, 0);
    STFS(R(3) + 1568, 4);
    STFS(R(3) + 1572, 1);
    R(3) = R(3) + 1536;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x809F36E0: daEnDokanPakkunLeft_c::createIceActor (vtable 0x80AE731C + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eldp_createIceActor(GM_CTX) {
    I2_FN(0x809F36E0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80360000u;
    R(7) = ELDP_RO_F8B8;
    LFS(4, R(7) + 40);
    R(4) = R(5) - 29832;
    R(6) = 0;
    LFS(2, R(7) + 32);
    R(0) = 4098;
    LFS(3, R(3) + 1488);
    LFS(1, R(3) + 1736);
    FS(7, F(3) - F(2));
    LFS(0, R(7) + 36);
    LFS(2, D_80358B78);
    R(5) = 1;
    FS(8, F(1) - F(0));
    LFS(0, R(4) + 4);
    LFS(1, R(7) + 20);
    R(4) = sp + 32;
    FS(6, F(8) - F(7));
    gm_set_u32(sp + 36, R(6));
    FS(5, F(1) / F(0));
    LFS(1, R(7) + 28);
    gm_set_u32(sp + 40, R(6));
    LFS(3, R(7) + 44);
    gm_set_u32(sp + 44, R(6));
    LFS(0, R(7) + 12);
    FS(2, F(6) / F(2));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    FU(6) = FU(2) & ~0x8000000000000000ull;
    gm_set_u32(sp + 68, R(6));
    FS(2, F(7) + F(8));
    gm_set_u32(sp + 72, R(6));
    F(7) = frsp(F(6));
    FS(1, F(1) * F(2));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    LFS(2, R(3) + AC_POS_Y);
    LFS(6, R(3) + AC_POS_Z);
    R(3) = R(3) + 1156;
    FS(2, F(2) - F(3));
    STFS(sp + 20, 7);
    STFS(sp + 24, 5);
    STFS(sp + 28, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 6);
    STFS(sp + 36, 1);
    STFS(sp + 40, 2);
    STFS(sp + 44, 6);
    STFS(sp + 48, 7);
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
    BL(0x809F3800u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809F381Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809F3840: daEnDokanPakkunLeft_c::eatMove (vtable 0x80AE731C + 0x94) */
static void eldp_eatMove(GM_CTX) {
    I2_FN(0x809F3840u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = sp + 32;
    BL(0x809F3860u, hle_getTongueTipMtx__9daYoshi_cFP6mMtx_c);
    LFS(1, R(31) + 1512);
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 44);
    FS(0, F(1) - F(0));
    LFS(4, sp + 60);
    LFS(5, sp + 76);
    LFS(2, R(31) + 1516);
    FS(0, F(3) - F(0));
    LFS(1, R(31) + AC_POS_Y);
    STFS(sp + 20, 3);
    FS(6, F(2) - F(1));
    STFS(R(31) + AC_POS_X, 0);
    LFS(2, sp + 60);
    LFS(1, sp + 44);
    LFS(3, sp + 76);
    FS(0, F(2) - F(6));
    STFS(sp + 24, 4);
    STFS(R(31) + AC_POS_Y, 0);
    NV_R(31, gm_u32(sp + 92));
    STFS(sp + 28, 5);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
}

/* 0x809F38D0: daEnDokanPakkunLeft_c::initializeState_EatIn (vtable 0x80AE731C + 0x1CC; the slot's name from NSMBW-Decomp's dEn_c) */
static void eldp_initializeState_EatIn(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1716), R(0));
    st16(base, (R(3) + 1718), R(0));
    st16(base, (R(3) + 1720), R(0));
    st16(base, (R(3) + 1722), R(0));
    st16(base, (R(3) + 1724), R(0));
    st16(base, (R(3) + 1726), R(0));
    st16(base, (R(3) + 1728), R(0));
    st16(base, (R(3) + 1730), R(0));
    st16(base, (R(3) + 1732), R(0));
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
}

/* 0x809F3900: daEnDokanPakkunLeft_c::finalizeState_EatIn (vtable 0x80AE731C + 0x1D4; the slot's name from NSMBW-Decomp's dEn_c) */
static void eldp_finalizeState_EatIn(GM_CTX) {
    return;
}

/* 0x809F3910: daEnDokanPakkunLeft_c::executeState_EatIn (vtable 0x80AE731C + 0x1D0; the slot's name from NSMBW-Decomp's dEn_c) */
static void eldp_executeState_EatIn(GM_CTX) {
    I2_FN(0x809F3910u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_803580C4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F3948u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(3) + 872);
    BL(0x809F3954u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + AC_ANGLE_Y;
        R(4) = -16384;
        R(5) = 4096;
        BL(0x809F396Cu, hle_SmoothRotation__FPsss);
        R(3) = R(31) + 1716;
        R(4) = 4096;
        R(5) = 512;
        BL(0x809F397Cu, hle_SmoothRotation__FPsss);
        R(3) = R(31) + 1726;
        R(4) = 22528;
        R(5) = 3072;
        BL(0x809F398Cu, hle_SmoothRotation__FPsss);
        R(4) = 0x80AD0000u;
        R(3) = 0x80AD0000u;
        LFS(2, R(31) + AC_SCALE_X);
        LFS(1, F_0_025_F8E8);
        LFS(0, F_0_7_F8EC);
        FS(2, F(2) - F(1));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
        STFS(R(31) + AC_SCALE_X, 2);
        STFS(R(31) + AC_SCALE_Y, 2);
        STFS(R(31) + AC_SCALE_Z, 2);
    }
}

/* 0x809F39D0: not read further (by use): no calls */
static void eldp_f39d0(GM_CTX) {
    R(0) = 3;
    gm_set_u32(R(3) + 1704, R(0));
}

/* 0x809F39E0: daEnDokanPakkunLeft_c::dtor (vtable 0x80AE731C + 0x48) */
static void eldp_dtor(GM_CTX) {
    I2_FN(0x809F39E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1536;
            BL(0x809F3A18u, hle___dt__13ActivePhysicsFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809F3A28u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x809F3A34u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x809F3A40u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809F3A4Cu, hle___dt__5dEn_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809F3A5Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809F3A80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eldp_sinit(GM_CTX) {
    I2_FN(0x809F3A80u);
    gptr sp = gm_frame_sp;
    R(12) = ELDP_PROFILE;
    R(5) = R(12) + 800;
    R(4) = R(12) + 812;
    R(3) = R(12) + 824;
    NV_R(30, R(12) + 836);
    R(11) = gm_u32(R(12) + 800);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 812);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 824);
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
    BL(0x809F3B00u, hle_fn_3_50EA0);
    NV_R(29, 0x80B10000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 17100;
    BL(0x809F3B14u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 17100;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = ELDP_DATA_767C;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_809F3C10;
    R(8) = gm_u32(sp + 8);
    R(5) = ELDP_BSS_42C0;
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
    gm_set_u32(R(29) + 17100, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809F3B84u, __register_global_object_809A2E40);
}

/* 0x809F3C70: not read further (by use): no calls */
static void eldp_f3c70(GM_CTX) {
    R(3) = D_80358084;
}

/* 0x809F3F60: the profile's build (EN_RIGHT_DOKAN_PAKKUN): new daEnDokanPakkunRight_c, its constructor inlined (the vtable 0x80AE76F4) */
static void erdp_build(GM_CTX) {
    I2_FN(0x809F3F60u);
    R(3) = 1768;
    BL(0x809F3F7Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F3F8Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = D_80303F48;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809F3FA0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809F3FB0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x809F3FBCu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(31) + 1536;
        R(4) = ERDP_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x809F3FD0u, hle___ct__13ActivePhysicsFv);
        R(4) = D_80304228;
        gm_set_u32(R(31) + 1752, R(4));
        R(3) = ERDP_VTABLE;
        gm_set_u32(R(31) + 1756, R(31));
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x809F4010: not read further (by use): calls fn_8002BE40, ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 260 */
static void erdp_f4010(GM_CTX) {
    I2_FN(0x809F4010u);
    NV_R(30, ERDP_RO_F8F0);
    NV_R(29, R(3));
    BL(0x809F4038u, fn_8002BE40);
    LFS(0, R(30) + 12);
    R(0) = -16384;
    LFS(1, R(30) + 8);
    NV_R(31, 0x802F0000u);
    STFS(R(29) + 208, 1);
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = R(31) - 6896;
    STFS(R(29) + 212, 0);
    STFS(R(29) + 216, 0);
    STFS(R(29) + 800, 1);
    STFS(R(29) + 804, 0);
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    BL(0x809F4070u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x809F4078u, hle_ActivePhysics_AddToList);
    R(4) = R(29);
    R(3) = R(29) + 1536;
    R(5) = R(31) - 6896;
    BL(0x809F4088u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) - 6896;
    LFS(3, R(30) + 16);
    LFS(2, R(3) + 4);
    R(3) = R(29) + 1536;
    LFS(1, R(30) + 20);
    LFS(0, R(31) - 6896);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(29) + 1568, 2);
    STFS(R(29) + 1564, 0);
    BL(0x809F40B4u, hle_ActivePhysics_AddToList);
}

/* 0x809F40D0: not read further (by use): calls removeFromList__13ActivePhysicsFv, ActivePhysics_AddToList; fields + 172, + 176, + 1524, + 1528, + 1736 */
static void erdp_f40d0(GM_CTX) {
    LFS(2, R(3) + 1736);
    R(4) = ERDP_RO_F8F0;
    LFS(0, R(3) + 1524);
    LFS(1, R(4) + 20);
    R(0) = 0;
    LFS(3, R(4) + 24);
    FS(4, F(0) - F(1));
    FS(7, F(3) + F(2));
    FS(2, F(1) + F(0));
    cr_fcmp(ctx, 0, F(4), F(7));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(7);
        R(0) = 1;
    }
    FS(0, F(2) - F(4));
    LFS(1, R(4) + 20);
    FS(2, F(2) + F(4));
    LFS(3, R(4) + 28);
    LFS(5, R(3) + 1528);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FU(6) = FU(0) & ~0x8000000000000000ull;
    LFS(4, R(3) + 176);
    FS(2, F(3) * F(2));
    LFS(0, R(3) + 172);
    FS(4, F(5) - F(4));
    STFS(R(3) + 368, 1);
    F(5) = frsp(F(6));
    STFS(R(3) + 360, 4);
    FS(2, F(2) - F(0));
    FS(3, F(3) * F(5));
    STFS(R(3) + 356, 2);
    STFS(R(3) + 364, 3);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 12);
        STFS(R(3) + 1564, 0);
        STFS(R(3) + 1568, 0);
        STFS(R(3) + 1572, 0);
        STFS(R(3) + 1576, 0);
        R(3) = R(3) + 1536;
        hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
    }
    FS(0, F(1) + F(0));
    FS(3, F(0) - F(1));
    FS(2, F(1) + F(0));
    cr_fcmp(ctx, 0, F(3), F(7));
    if (CR_BIT(ctx, 0)) {
        FU(3) = FU(7);
    }
    FS(1, F(2) - F(3));
    LFS(0, R(4) + 20);
    FS(2, F(2) + F(3));
    LFS(3, R(4) + 28);
    LFS(5, R(3) + 1528);
    FU(6) = FU(1) & ~0x8000000000000000ull;
    LFS(4, R(3) + 176);
    FS(2, F(3) * F(2));
    LFS(1, R(3) + 172);
    F(6) = frsp(F(6));
    STFS(R(3) + 1576, 0);
    FS(0, F(2) - F(1));
    FS(4, F(5) - F(4));
    FS(1, F(3) * F(6));
    STFS(R(3) + 1564, 0);
    STFS(R(3) + 1568, 4);
    STFS(R(3) + 1572, 1);
    R(3) = R(3) + 1536;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x809F41E0: daEnDokanPakkunRight_c::createIceActor (vtable 0x80AE76F4 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void erdp_createIceActor(GM_CTX) {
    I2_FN(0x809F41E0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80360000u;
    R(7) = ERDP_RO_F8F0;
    LFS(4, R(7) + 40);
    R(4) = R(5) - 29832;
    R(6) = 0;
    LFS(3, R(7) + 32);
    R(0) = 4098;
    LFS(2, R(3) + 1488);
    LFS(0, R(3) + 1736);
    FS(7, F(3) + F(2));
    LFS(1, R(7) + 36);
    LFS(2, D_80358B78);
    R(5) = 1;
    FS(8, F(1) + F(0));
    LFS(0, R(4) + 4);
    LFS(1, R(7) + 24);
    R(4) = sp + 32;
    FS(6, F(8) - F(7));
    gm_set_u32(sp + 36, R(6));
    FS(5, F(1) / F(0));
    LFS(1, R(7) + 28);
    gm_set_u32(sp + 40, R(6));
    LFS(3, R(7) + 44);
    gm_set_u32(sp + 44, R(6));
    LFS(0, R(7) + 12);
    FS(2, F(6) / F(2));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    FU(6) = FU(2) & ~0x8000000000000000ull;
    gm_set_u32(sp + 68, R(6));
    FS(2, F(7) + F(8));
    gm_set_u32(sp + 72, R(6));
    F(7) = frsp(F(6));
    FS(1, F(1) * F(2));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    LFS(2, R(3) + AC_POS_Y);
    LFS(6, R(3) + AC_POS_Z);
    R(3) = R(3) + 1156;
    FS(2, F(2) - F(3));
    STFS(sp + 20, 7);
    STFS(sp + 24, 5);
    STFS(sp + 28, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 6);
    STFS(sp + 36, 1);
    STFS(sp + 40, 2);
    STFS(sp + 44, 6);
    STFS(sp + 48, 7);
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
    BL(0x809F4300u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809F431Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809F4340: daEnDokanPakkunRight_c::eatMove (vtable 0x80AE76F4 + 0x94) */
static void erdp_eatMove(GM_CTX) {
    I2_FN(0x809F4340u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = sp + 32;
    BL(0x809F4360u, hle_getTongueTipMtx__9daYoshi_cFP6mMtx_c);
    LFS(1, R(31) + 1512);
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 44);
    FS(0, F(1) - F(0));
    LFS(4, sp + 60);
    LFS(5, sp + 76);
    LFS(2, R(31) + 1516);
    FS(0, F(3) - F(0));
    LFS(1, R(31) + AC_POS_Y);
    STFS(sp + 20, 3);
    FS(6, F(2) - F(1));
    STFS(R(31) + AC_POS_X, 0);
    LFS(2, sp + 60);
    LFS(1, sp + 44);
    LFS(3, sp + 76);
    FS(0, F(2) - F(6));
    STFS(sp + 24, 4);
    STFS(R(31) + AC_POS_Y, 0);
    NV_R(31, gm_u32(sp + 92));
    STFS(sp + 28, 5);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
}

/* 0x809F43D0: daEnDokanPakkunRight_c::initializeState_EatIn (vtable 0x80AE76F4 + 0x1CC; the slot's name from NSMBW-Decomp's dEn_c) */
static void erdp_initializeState_EatIn(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1716), R(0));
    st16(base, (R(3) + 1718), R(0));
    st16(base, (R(3) + 1720), R(0));
    st16(base, (R(3) + 1722), R(0));
    st16(base, (R(3) + 1724), R(0));
    st16(base, (R(3) + 1726), R(0));
    st16(base, (R(3) + 1728), R(0));
    st16(base, (R(3) + 1730), R(0));
    st16(base, (R(3) + 1732), R(0));
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
}

/* 0x809F4400: daEnDokanPakkunRight_c::finalizeState_EatIn (vtable 0x80AE76F4 + 0x1D4; the slot's name from NSMBW-Decomp's dEn_c) */
static void erdp_finalizeState_EatIn(GM_CTX) {
    return;
}

/* 0x809F4410: daEnDokanPakkunRight_c::executeState_EatIn (vtable 0x80AE76F4 + 0x1D0; the slot's name from NSMBW-Decomp's dEn_c) */
static void erdp_executeState_EatIn(GM_CTX) {
    I2_FN(0x809F4410u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_803580C4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F4448u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(3) + 872);
    BL(0x809F4454u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + AC_ANGLE_Y;
        R(4) = 16384;
        R(5) = 4096;
        BL(0x809F446Cu, hle_SmoothRotation__FPsss);
        R(3) = R(31) + 1716;
        R(4) = 4096;
        R(5) = 512;
        BL(0x809F447Cu, hle_SmoothRotation__FPsss);
        R(3) = R(31) + 1726;
        R(4) = 22528;
        R(5) = 3072;
        BL(0x809F448Cu, hle_SmoothRotation__FPsss);
        R(4) = 0x80AD0000u;
        R(3) = 0x80AD0000u;
        LFS(2, R(31) + AC_SCALE_X);
        LFS(1, F_0_025_F920);
        LFS(0, F_0_7_F924);
        FS(2, F(2) - F(1));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
        STFS(R(31) + AC_SCALE_X, 2);
        STFS(R(31) + AC_SCALE_Y, 2);
        STFS(R(31) + AC_SCALE_Z, 2);
    }
}

/* 0x809F44D0: not read further (by use): no calls */
static void erdp_f44d0(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + 1704, R(0));
}

/* 0x809F44E0: daEnDokanPakkunRight_c::dtor (vtable 0x80AE76F4 + 0x48) */
static void erdp_dtor(GM_CTX) {
    I2_FN(0x809F44E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1536;
            BL(0x809F4518u, hle___dt__13ActivePhysicsFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809F4528u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x809F4534u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x809F4540u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809F454Cu, hle___dt__5dEn_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809F455Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809F4580: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void erdp_sinit(GM_CTX) {
    I2_FN(0x809F4580u);
    gptr sp = gm_frame_sp;
    R(12) = ERDP_PROFILE;
    R(5) = R(12) + 800;
    R(4) = R(12) + 812;
    R(3) = R(12) + 824;
    NV_R(30, R(12) + 836);
    R(11) = gm_u32(R(12) + 800);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 812);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 824);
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
    BL(0x809F4600u, hle_fn_3_519A0);
    NV_R(29, 0x80B10000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 17164;
    BL(0x809F4614u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 17164;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = ERDP_DATA_7A54;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_809F4710;
    R(8) = gm_u32(sp + 8);
    R(5) = ERDP_BSS_4300;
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
    gm_set_u32(R(29) + 17164, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809F4684u, __register_global_object_809A2E40);
}

/* 0x809F4770: not read further (by use): no calls */
static void erdp_f4770(GM_CTX) {
    R(3) = D_80358084;
}

/* 0x809F4A60: the profile's build (EN_UP_DOKAN_PAKKUN): new daEnDokanPakkunUp_c, its constructor inlined (the vtable 0x80AE7ACC) */
static void eudp_build(GM_CTX) {
    I2_FN(0x809F4A60u);
    R(3) = 1768;
    BL(0x809F4A7Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809F4A8Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = D_80303F48;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809F4AA0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x809F4AB0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x809F4ABCu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(31) + 1536;
        R(4) = EUDP_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x809F4AD0u, hle___ct__13ActivePhysicsFv);
        R(4) = D_80304228;
        gm_set_u32(R(31) + 1752, R(4));
        R(3) = EUDP_VTABLE;
        gm_set_u32(R(31) + 1756, R(31));
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x809F4B10: not read further (by use): calls fn_8002BE40, ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 260, + 1760 */
static void eudp_f4b10(GM_CTX) {
    I2_FN(0x809F4B10u);
    NV_R(30, R(3));
    BL(0x809F4B2Cu, fn_8002BE40);
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    LFS(1, F_0_F930);
    R(0) = 0;
    LFS(0, F_16_F934);
    NV_R(31, 0x802F0000u);
    STFS(R(30) + 208, 1);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) - 6896;
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 0);
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    st16(base, (R(30) + 1760), R(0));
    BL(0x809F4B70u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x809F4B78u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 1536;
    R(5) = R(31) - 6896;
    BL(0x809F4B88u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) - 6896;
    LFS(0, R(31) - 6896);
    LFS(1, R(3) + 4);
    R(3) = R(30) + 1536;
    STFS(R(30) + 1564, 0);
    STFS(R(30) + 1568, 1);
    BL(0x809F4BA4u, hle_ActivePhysics_AddToList);
}

/* 0x809F4BC0: not read further (by use): calls removeFromList__13ActivePhysicsFv, ActivePhysics_AddToList; fields + 172, + 176, + 1524, + 1528, + 1740 */
static void eudp_f4bc0(GM_CTX) {
    LFS(2, R(3) + 1740);
    R(4) = EUDP_RO_F928;
    LFS(0, R(3) + 1528);
    LFS(1, R(4) + 20);
    R(0) = 0;
    LFS(3, R(4) + 16);
    FS(4, F(0) - F(1));
    FS(7, F(3) + F(2));
    FS(2, F(1) + F(0));
    cr_fcmp(ctx, 0, F(4), F(7));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(7);
        R(0) = 1;
    }
    FS(0, F(2) - F(4));
    LFS(1, R(4) + 20);
    FS(4, F(2) + F(4));
    LFS(5, R(4) + 24);
    LFS(3, R(3) + 176);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FU(6) = FU(0) & ~0x8000000000000000ull;
    LFS(2, R(3) + 1524);
    FS(4, F(5) * F(4));
    LFS(0, R(3) + 172);
    STFS(R(3) + 364, 1);
    F(6) = frsp(F(6));
    FS(0, F(2) - F(0));
    FS(4, F(4) - F(3));
    FS(2, F(5) * F(6));
    STFS(R(3) + 356, 0);
    STFS(R(3) + 360, 4);
    STFS(R(3) + 368, 2);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 8);
        STFS(R(3) + 1564, 0);
        STFS(R(3) + 1568, 0);
        STFS(R(3) + 1572, 0);
        STFS(R(3) + 1576, 0);
        R(3) = R(3) + 1536;
        hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
    }
    FS(0, F(1) + F(3));
    FS(3, F(0) - F(1));
    FS(2, F(1) + F(0));
    cr_fcmp(ctx, 0, F(3), F(7));
    if (CR_BIT(ctx, 0)) {
        FU(3) = FU(7);
    }
    FS(1, F(2) - F(3));
    LFS(0, R(4) + 20);
    FS(2, F(2) + F(3));
    LFS(5, R(4) + 24);
    LFS(3, R(3) + 176);
    FU(6) = FU(1) & ~0x8000000000000000ull;
    FS(4, F(5) * F(2));
    LFS(2, R(3) + 1524);
    LFS(1, R(3) + 172);
    F(6) = frsp(F(6));
    STFS(R(3) + 1572, 0);
    FS(0, F(2) - F(1));
    FS(3, F(4) - F(3));
    FS(1, F(5) * F(6));
    STFS(R(3) + 1564, 0);
    STFS(R(3) + 1568, 3);
    STFS(R(3) + 1576, 1);
    R(3) = R(3) + 1536;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x809F4CD0: daEnDokanPakkunUp_c::createIceActor (vtable 0x80AE7ACC + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eudp_createIceActor(GM_CTX) {
    I2_FN(0x809F4CD0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80360000u;
    R(7) = EUDP_RO_F928;
    LFS(3, R(7) + 16);
    R(4) = R(5) - 29844;
    R(6) = 0;
    LFS(2, R(7) + 28);
    R(0) = 4097;
    LFS(0, R(3) + 1740);
    LFS(1, R(3) + 1492);
    FS(6, F(3) + F(0));
    LFS(0, D_80358B6C);
    FS(5, F(2) + F(1));
    LFS(2, R(4) + 4);
    FS(4, F(3) / F(0));
    LFS(1, R(7) + 32);
    gm_set_u32(sp + 36, R(6));
    R(4) = sp + 32;
    LFS(0, R(7) + 8);
    R(5) = 1;
    FS(3, F(5) - F(6));
    gm_set_u32(sp + 40, R(6));
    gm_set_u32(sp + 44, R(6));
    FS(2, F(3) / F(2));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    FU(2) = FU(2) & ~0x8000000000000000ull;
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    F(5) = frsp(F(2));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    R(3) = R(3) + 1156;
    STFS(sp + 20, 4);
    STFS(sp + 24, 5);
    STFS(sp + 28, 1);
    STFS(sp + 8, 2);
    STFS(sp + 12, 6);
    STFS(sp + 16, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 6);
    STFS(sp + 44, 3);
    STFS(sp + 48, 4);
    STFS(sp + 52, 5);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x809F4DD8u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809F4DF4u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809F4E10: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172 */
static void eudp_f4e10(GM_CTX) {
    I2_FN(0x809F4E10u);
    R(4) = 0x80AD0000u;
    LFS(31, F_28_F94C);
    NV_R(31, 1);
    NV_R(30, 0x80430000u);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(29);
        BL(0x809F4E54u, hle_getPlayer__9daPyMng_cFi);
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
                if (wm_fle(GM_PASS, 0, 31)) {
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

/* 0x809F4ED0: daEnDokanPakkunUp_c::eatMove (vtable 0x80AE7ACC + 0x94) */
static void eudp_eatMove(GM_CTX) {
    I2_FN(0x809F4ED0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = sp + 32;
    BL(0x809F4EF0u, hle_getTongueTipMtx__9daYoshi_cFP6mMtx_c);
    LFS(1, R(31) + 1512);
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 44);
    FS(0, F(1) - F(0));
    LFS(4, sp + 60);
    LFS(5, sp + 76);
    LFS(2, R(31) + 1516);
    FS(0, F(3) - F(0));
    LFS(1, R(31) + AC_POS_Y);
    STFS(sp + 20, 3);
    FS(6, F(2) - F(1));
    STFS(R(31) + AC_POS_X, 0);
    LFS(2, sp + 60);
    LFS(1, sp + 44);
    LFS(3, sp + 76);
    FS(0, F(2) - F(6));
    STFS(sp + 24, 4);
    STFS(R(31) + AC_POS_Y, 0);
    NV_R(31, gm_u32(sp + 92));
    STFS(sp + 28, 5);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
}

/* 0x809F4F60: daEnDokanPakkunUp_c::initializeState_EatIn (vtable 0x80AE7ACC + 0x1CC; the slot's name from NSMBW-Decomp's dEn_c) */
static void eudp_initializeState_EatIn(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1716), R(0));
    st16(base, (R(3) + 1718), R(0));
    st16(base, (R(3) + 1720), R(0));
    st16(base, (R(3) + 1722), R(0));
    st16(base, (R(3) + 1724), R(0));
    st16(base, (R(3) + 1726), R(0));
    st16(base, (R(3) + 1728), R(0));
    st16(base, (R(3) + 1730), R(0));
    st16(base, (R(3) + 1732), R(0));
}

/* 0x809F4F90: daEnDokanPakkunUp_c::finalizeState_EatIn (vtable 0x80AE7ACC + 0x1D4; the slot's name from NSMBW-Decomp's dEn_c) */
static void eudp_finalizeState_EatIn(GM_CTX) {
    return;
}

/* 0x809F4FA0: daEnDokanPakkunUp_c::executeState_EatIn (vtable 0x80AE7ACC + 0x1D0; the slot's name from NSMBW-Decomp's dEn_c) */
static void eudp_executeState_EatIn(GM_CTX) {
    I2_FN(0x809F4FA0u);
    NV_R(31, EUDP_RO_F928);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 876);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_803580C4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809F4FE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(3) + 872);
    BL(0x809F4FF4u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(3) + 172);
        LFS(0, R(29) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(4) = R(31) + 40;
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(3) = R(29) + AC_ANGLE_Y;
        R(0) = cntlzw(R(0));
        R(5) = 8192;
        NV_R(30, rotl32(R(0), 28) & 0x1FEu);
        R(4) = (int16_t)ld16(base, (R(4) + R(30)));
        BL(0x809F5030u, hle_SmoothRotation__FPsss);
        R(4) = R(31) + 44;
        R(3) = R(29) + 1760;
        R(4) = (int16_t)ld16(base, (R(4) + R(30)));
        R(5) = 2;
        R(6) = 4096;
        R(7) = 256;
        BL(0x809F504Cu, hle_fn_8015F200);
        LFS(2, R(29) + AC_SCALE_X);
        R(6) = (int16_t)ld16(base, (R(29) + 1760));
        LFS(1, R(31) + 48);
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
        LFS(0, R(31) + 52);
        FS(2, F(2) - F(1));
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(3) = (v_ >> 2); }
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        R(5) = (uint32_t)-(int32_t)R(4);
        R(4) = (uint32_t)-(int32_t)R(3);
        R(3) = (uint32_t)-(int32_t)R(6);
        R(0) = (uint32_t)-(int32_t)R(0);
        cr_fcmp(ctx, 0, F(2), F(0));
        st16(base, (R(29) + 1716), R(6));
        st16(base, (R(29) + 1722), R(5));
        st16(base, (R(29) + 1724), R(4));
        st16(base, (R(29) + 1726), R(3));
        st16(base, (R(29) + 1728), R(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
        STFS(R(29) + AC_SCALE_X, 2);
        STFS(R(29) + AC_SCALE_Y, 2);
        STFS(R(29) + AC_SCALE_Z, 2);
    }
}

/* 0x809F50D0: not read further (by use): no calls */
static void eudp_f50d0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1704, R(0));
}

/* 0x809F50E0: daEnDokanPakkunUp_c::dtor (vtable 0x80AE7ACC + 0x48) */
static void eudp_dtor(GM_CTX) {
    I2_FN(0x809F50E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1536;
            BL(0x809F5118u, hle___dt__13ActivePhysicsFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809F5128u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x809F5134u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x809F5140u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809F514Cu, hle___dt__5dEn_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809F515Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809F5180: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eudp_sinit(GM_CTX) {
    I2_FN(0x809F5180u);
    gptr sp = gm_frame_sp;
    R(12) = EUDP_PROFILE;
    R(5) = R(12) + 800;
    R(4) = R(12) + 812;
    R(3) = R(12) + 824;
    NV_R(30, R(12) + 836);
    R(11) = gm_u32(R(12) + 800);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 812);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 824);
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
    BL(0x809F5200u, hle_fn_3_525A0);
    NV_R(29, 0x80B10000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 17228;
    BL(0x809F5214u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 17228;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EUDP_DATA_7E28;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_809F5310;
    R(8) = gm_u32(sp + 8);
    R(5) = EUDP_BSS_4340;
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
    gm_set_u32(R(29) + 17228, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809F5284u, __register_global_object_809A2E40);
}

/* 0x809F5370: not read further (by use): no calls */
static void eudp_f5370(GM_CTX) {
    R(3) = D_80358084;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void e5_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=en05) */
GM_HLE_INT (fn_3_42090, A(0), ECA_SIZE) { eca_build(GM_PASS); }
GM_HLE_INT (fn_3_42210, A(0), ECA_SIZE) { eca_create(GM_PASS); }
GM_HLE_INT (fn_3_42450, A(0), ECA_SIZE) { eca_execute(GM_PASS); }
GM_HLE_INT (fn_3_42500, A(0), ECA_SIZE) { eca_draw(GM_PASS); }
GM_HLE_INT (fn_3_42510, A(0), ECA_SIZE) { eca_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_42570, A(0), ECA_SIZE) { eca_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_42600, A(0), ECA_SIZE) { eca_e53d0(GM_PASS); }
GM_HLE_INT (fn_3_42720, A(0), ECA_SIZE) { eca_e54f0(GM_PASS); }
GM_HLE_VOID(fn_3_427C0, A(0), ECA_SIZE) { eca_e5590(GM_PASS); }
GM_HLE_VOID(fn_3_428D0, A(0), ECA_SIZE) { eca_e56a0(GM_PASS); }
GM_HLE_VOID(fn_3_42AB0, A(0), ECA_SIZE) { eca_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_42AC0, A(0), ECA_SIZE) { eca_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_42AD0, A(0), ECA_SIZE) { eca_executeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_42B30, A(0), ECA_SIZE) { eca_initializeState_WaitDown(GM_PASS); }
GM_HLE_VOID(fn_3_42BC0, A(0), ECA_SIZE) { eca_finalizeState_WaitDown(GM_PASS); }
GM_HLE_VOID(fn_3_42BD0, A(0), ECA_SIZE) { eca_executeState_WaitDown(GM_PASS); }
GM_HLE_VOID(fn_3_42CC0, A(0), ECA_SIZE) { eca_block_hit_init(GM_PASS); }
GM_HLE_INT (fn_3_42CD0, A(0), ECA_SIZE) { eca_checkDispIn(GM_PASS); }
GM_HLE_INT (fn_3_42CE0, A(0), ECA_SIZE) { eca_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_42CF0, A(0), ECA_SIZE) { eca_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_42EA0, A(0), ECA_SIZE) { eca_sinit(GM_PASS); }
GM_HLE_INT (fn_3_431E0, A(0), ECF_SIZE) { ecf_build(GM_PASS); }
GM_HLE_INT (fn_3_43300, A(0), ECF_SIZE) { ecf_create(GM_PASS); }
GM_HLE_INT (fn_3_434D0, A(0), ECF_SIZE) { ecf_execute(GM_PASS); }
GM_HLE_INT (fn_3_43500, A(0), ECF_SIZE) { ecf_draw(GM_PASS); }
GM_HLE_INT (fn_3_43510, A(0), ECF_SIZE) { ecf_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_43570, A(0), ECF_SIZE) { ecf_e6340(GM_PASS); }
GM_HLE_INT (fn_3_435D0, A(0), ECF_SIZE) { ecf_e63a0(GM_PASS); }
GM_HLE_VOID(fn_3_43720, A(0), ECF_SIZE) { ecf_e64f0(GM_PASS); }
GM_HLE_VOID(fn_3_43820, A(0), ECF_SIZE) { ecf_e65f0(GM_PASS); }
GM_HLE_VOID(fn_3_43890, A(0), ECF_SIZE) { ecf_initializeState_FloorSearch(GM_PASS); }
GM_HLE_VOID(fn_3_438A0, A(0), ECF_SIZE) { ecf_finalizeState_FloorSearch(GM_PASS); }
GM_HLE_VOID(fn_3_438B0, A(0), ECF_SIZE) { ecf_executeState_FloorSearch(GM_PASS); }
GM_HLE_VOID(fn_3_43930, A(0), ECF_SIZE) { ecf_initializeState_AngleMove(GM_PASS); }
GM_HLE_VOID(fn_3_43940, A(0), ECF_SIZE) { ecf_finalizeState_AngleMove(GM_PASS); }
GM_HLE_VOID(fn_3_43950, A(0), ECF_SIZE) { ecf_executeState_AngleMove(GM_PASS); }
GM_HLE_INT (fn_3_439F0, A(0), ECF_SIZE) { ecf_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_43B10, A(0), ECF_SIZE) { ecf_sinit(GM_PASS); }
GM_HLE_INT (fn_3_43E50, A(0), ECJ_SIZE) { ecj_build(GM_PASS); }
GM_HLE_INT (fn_3_43F90, A(0), ECJ_SIZE) { ecj_create(GM_PASS); }
GM_HLE_INT (fn_3_44020, A(0), ECJ_SIZE) { ecj_execute(GM_PASS); }
GM_HLE_INT (fn_3_44070, A(0), ECJ_SIZE) { ecj_draw(GM_PASS); }
GM_HLE_INT (fn_3_440C0, A(0), ECJ_SIZE) { ecj_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_440F0, A(0), ECJ_SIZE) { ecj_e6ec0(GM_PASS); }
GM_HLE_VOID(fn_3_44170, A(0), ECJ_SIZE) { ecj_initializeState_JugemHold(GM_PASS); }
GM_HLE_VOID(fn_3_44180, A(0), ECJ_SIZE) { ecj_finalizeState_JugemHold(GM_PASS); }
GM_HLE_VOID(fn_3_44190, A(0), ECJ_SIZE) { ecj_executeState_JugemHold(GM_PASS); }
GM_HLE_VOID(fn_3_441B4, A(0), ECJ_SIZE) { ecj_noop_e6f84(GM_PASS); }
GM_HLE_VOID(fn_3_441C0, A(0), ECJ_SIZE) { ecj_initializeState_Jugemthrow(GM_PASS); }
GM_HLE_VOID(fn_3_441D0, A(0), ECJ_SIZE) { ecj_finalizeState_Jugemthrow(GM_PASS); }
GM_HLE_VOID(fn_3_441E0, A(0), ECJ_SIZE) { ecj_executeState_Jugemthrow(GM_PASS); }
GM_HLE_VOID(fn_3_442B0, A(0), ECJ_SIZE) { ecj_e7080(GM_PASS); }
GM_HLE_VOID(fn_3_442D0, A(0), ECJ_SIZE) { ecj_block_hit_init(GM_PASS); }
GM_HLE_INT (fn_3_442E0, A(0), ECJ_SIZE) { ecj_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_44400, A(0), ECJ_SIZE) { ecj_sinit(GM_PASS); }
GM_HLE_INT (fn_3_44740, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_INT (fn_3_44850, A(0), EN_SIZE) { en_create(GM_PASS); }
GM_HLE_INT (fn_3_44950, A(0), EN_SIZE) { en_execute(GM_PASS); }
GM_HLE_INT (fn_3_449B0, A(0), EN_SIZE) { en_draw(GM_PASS); }
GM_HLE_INT (fn_3_449E0, A(0), EN_SIZE) { en_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_44A10, A(0), EN_SIZE) { en_waterSplashEffect(GM_PASS); }
GM_HLE_VOID(fn_3_44AB0, A(0), EN_SIZE) { en_initializeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_44BA0, A(0), EN_SIZE) { en_finalizeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_44BB0, A(0), EN_SIZE) { e5_selftest(GM_PASS); en_executeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_44C70, A(0), EN_SIZE) { en_block_hit_init(GM_PASS); }
GM_HLE_INT (fn_3_44C80, A(0), EN_SIZE) { en_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_44C90, A(0), EN_SIZE) { en_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_44D80, A(0), EN_SIZE) { en_sinit(GM_PASS); }
GM_HLE_INT (fn_3_45010, A(0), ECV_SIZE) { ecv_build(GM_PASS); }
GM_HLE_INT (fn_3_45190, A(0), ECV_SIZE) { ecv_create(GM_PASS); }
GM_HLE_INT (fn_3_45470, A(0), ECV_SIZE) { ecv_execute(GM_PASS); }
GM_HLE_INT (fn_3_454F0, A(0), ECV_SIZE) { ecv_draw(GM_PASS); }
GM_HLE_INT (fn_3_45500, A(0), ECV_SIZE) { ecv_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_45560, A(0), ECV_SIZE) { ecv_e8330(GM_PASS); }
GM_HLE_VOID(fn_3_455C0, A(0), ECV_SIZE) { ecv_e8390(GM_PASS); }
GM_HLE_VOID(fn_3_455D0, A(0), ECV_SIZE) { ecv_e83a0(GM_PASS); }
GM_HLE_VOID(fn_3_45670, A(0), ECV_SIZE) { ecv_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_45680, A(0), ECV_SIZE) { ecv_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_45690, A(0), ECV_SIZE) { ecv_executeState_SearchID(GM_PASS); }
GM_HLE_INT (fn_3_45700, A(0), ECV_SIZE) { ecv_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_458B0, A(0), ECV_SIZE) { ecv_sinit(GM_PASS); }
GM_HLE_INT (fn_3_45B40, A(0), ECW_SIZE) { ecw_build(GM_PASS); }
GM_HLE_INT (fn_3_45CC0, A(0), ECW_SIZE) { ecw_create(GM_PASS); }
GM_HLE_INT (fn_3_45EC0, A(0), ECW_SIZE) { ecw_execute(GM_PASS); }
GM_HLE_INT (fn_3_45F30, A(0), ECW_SIZE) { ecw_draw(GM_PASS); }
GM_HLE_INT (fn_3_45F40, A(0), ECW_SIZE) { ecw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_45FA0, A(0), ECW_SIZE) { ecw_e8d70(GM_PASS); }
GM_HLE_VOID(fn_3_46010, A(0), ECW_SIZE) { ecw_e8de0(GM_PASS); }
GM_HLE_VOID(fn_3_46090, A(0), ECW_SIZE) { ecw_e8e60(GM_PASS); }
GM_HLE_VOID(fn_3_46110, A(0), ECW_SIZE) { ecw_e8ee0(GM_PASS); }
GM_HLE_VOID(fn_3_46240, A(0), ECW_SIZE) { ecw_e9010(GM_PASS); }
GM_HLE_VOID(fn_3_462D0, A(0), ECW_SIZE) { ecw_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_462E0, A(0), ECW_SIZE) { ecw_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_462F0, A(0), ECW_SIZE) { ecw_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_3_46300, A(0), ECW_SIZE) { ecw_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_464B0, A(0), ECW_SIZE) { ecw_sinit(GM_PASS); }
GM_HLE_INT (fn_3_46780, A(0), ENCW_SIZE) { encw_build(GM_PASS); }
GM_HLE_INT (fn_3_46900, A(0), ENCW_SIZE) { encw_create(GM_PASS); }
GM_HLE_INT (fn_3_469C0, A(0), ENCW_SIZE) { encw_execute(GM_PASS); }
GM_HLE_INT (fn_3_46A10, A(0), ENCW_SIZE) { encw_draw(GM_PASS); }
GM_HLE_INT (fn_3_46A40, A(0), ENCW_SIZE) { encw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_46A70, A(0), ENCW_SIZE) { encw_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_46B00, A(0), ENCW_SIZE) { encw_e98d0(GM_PASS); }
GM_HLE_VOID(fn_3_46BB0, A(0), ENCW_SIZE) { encw_initializeState_WindMove(GM_PASS); }
GM_HLE_VOID(fn_3_46BC0, A(0), ENCW_SIZE) { encw_finalizeState_WindMove(GM_PASS); }
GM_HLE_VOID(fn_3_46BD0, A(0), ENCW_SIZE) { encw_executeState_WindMove(GM_PASS); }
GM_HLE_VOID(fn_3_46C20, A(0), ENCW_SIZE) { encw_initializeState_PowDown(GM_PASS); }
GM_HLE_VOID(fn_3_46CF0, A(0), ENCW_SIZE) { encw_finalizeState_PowDown(GM_PASS); }
GM_HLE_VOID(fn_3_46D00, A(0), ENCW_SIZE) { encw_executeState_PowDown(GM_PASS); }
GM_HLE_VOID(fn_3_46E70, A(0), ENCW_SIZE) { encw_e9c40(GM_PASS); }
GM_HLE_INT (fn_3_46E90, A(0), ENCW_SIZE) { encw_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_46EA0, A(0), ENCW_SIZE) { encw_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_47020, A(0), ENCW_SIZE) { encw_sinit(GM_PASS); }
GM_HLE_INT (fn_3_47360, A(0), EC_SIZE) { ec_build(GM_PASS); }
GM_HLE_INT (fn_3_47420, A(0), EC_SIZE) { ec_create(GM_PASS); }
GM_HLE_INT (fn_3_47600, A(0), EC_SIZE) { ec_execute(GM_PASS); }
GM_HLE_INT (fn_3_476B0, A(0), EC_SIZE) { ec_draw(GM_PASS); }
GM_HLE_INT (fn_3_476E0, A(0), EC_SIZE) { ec_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_476F0, A(0), EC_SIZE) { ec_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_47700, A(0), EC_SIZE) { ec_calcModel_a4d0(GM_PASS); }
GM_HLE_VOID(fn_3_47850, A(0), EC_SIZE) { ec_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_47980, A(0), EC_SIZE) { ec_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_47AA0, A(0), EC_SIZE) { ec_EtcDamageCheck(GM_PASS); }
GM_HLE_VOID(fn_3_47BC0, A(0), EC_SIZE) { ec_ea990(GM_PASS); }
GM_HLE_VOID(fn_3_47BD0, A(0), EC_SIZE) { ec_ea9a0(GM_PASS); }
GM_HLE_VOID(fn_3_47CA0, A(0), EC_SIZE) { ec_eaa70(GM_PASS); }
GM_HLE_INT (fn_3_47DC0, A(0), EC_SIZE) { ec_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_47DF0, A(0), EC_SIZE) { ec_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_47E20, A(0), EC_SIZE) { ec_hitCallback_Large(GM_PASS); }
GM_HLE_INT (fn_3_47E50, A(0), EC_SIZE) { ec_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_47E90, A(0), EC_SIZE) { ec_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_47EC0, A(0), EC_SIZE) { ec_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_47EF0, A(0), EC_SIZE) { ec_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_47F20, A(0), EC_SIZE) { ec_quakeAction(GM_PASS); }
GM_HLE_INT (fn_3_47F30, A(0), EC_SIZE) { ec_setEatSpitOut(GM_PASS); }
GM_HLE_INT (fn_3_47F90, A(0), EC_SIZE) { ec_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_48180, A(0), EC_SIZE) { ec_setIceAnm(GM_PASS); }
GM_HLE_VOID(fn_3_482A0, A(0), EC_SIZE) { ec_createModel_b070(GM_PASS); }
GM_HLE_VOID(fn_3_48430, A(0), EC_SIZE) { ec_setAnim_b200(GM_PASS); }
GM_HLE_VOID(fn_3_48530, A(0), EC_SIZE) { ec_playSound_b300(GM_PASS); }
GM_HLE_VOID(fn_3_48640, A(0), EC_SIZE) { ec_playSound_b410(GM_PASS); }
GM_HLE_INT (fn_3_486F0, A(0), EC_SIZE) { ec_eb4c0(GM_PASS); }
GM_HLE_INT (fn_3_487C0, A(0), EC_SIZE) { ec_eb590(GM_PASS); }
GM_HLE_VOID(fn_3_48850, A(0), EC_SIZE) { ec_eb620(GM_PASS); }
GM_HLE_INT (fn_3_48880, A(0), EC_SIZE) { ec_eb650(GM_PASS); }
GM_HLE_VOID(fn_3_48930, A(0), EC_SIZE) { ec_eb700(GM_PASS); }
GM_HLE_VOID(fn_3_48990, A(0), EC_SIZE) { ec_eb760(GM_PASS); }
GM_HLE_VOID(fn_3_48A30, A(0), EC_SIZE) { ec_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_48AA0, A(0), EC_SIZE) { ec_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_48AB0, A(0), EC_SIZE) { ec_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_48D10, A(0), EC_SIZE) { ec_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_48D40, A(0), EC_SIZE) { ec_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_48D50, A(0), EC_SIZE) { ec_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_48E30, A(0), EC_SIZE) { ec_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_48E90, A(0), EC_SIZE) { ec_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_48EA0, A(0), EC_SIZE) { ec_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_49140, A(0), EC_SIZE) { ec_initializeState_AttackJump(GM_PASS); }
GM_HLE_VOID(fn_3_491D0, A(0), EC_SIZE) { ec_finalizeState_AttackJump(GM_PASS); }
GM_HLE_VOID(fn_3_491E0, A(0), EC_SIZE) { ec_executeState_AttackJump(GM_PASS); }
GM_HLE_VOID(fn_3_49300, A(0), EC_SIZE) { ec_initializeState_AttackWalk(GM_PASS); }
GM_HLE_VOID(fn_3_49380, A(0), EC_SIZE) { ec_finalizeState_AttackWalk(GM_PASS); }
GM_HLE_VOID(fn_3_493A0, A(0), EC_SIZE) { ec_executeState_AttackWalk(GM_PASS); }
GM_HLE_VOID(fn_3_49660, A(0), EC_SIZE) { ec_initializeState_ChangeWalkWait(GM_PASS); }
GM_HLE_VOID(fn_3_496A0, A(0), EC_SIZE) { ec_finalizeState_ChangeWalkWait(GM_PASS); }
GM_HLE_VOID(fn_3_496B0, A(0), EC_SIZE) { ec_executeState_ChangeWalkWait(GM_PASS); }
GM_HLE_VOID(fn_3_49770, A(0), EC_SIZE) { ec_initializeState_Damege(GM_PASS); }
GM_HLE_VOID(fn_3_497C0, A(0), EC_SIZE) { ec_finalizeState_Damege(GM_PASS); }
GM_HLE_VOID(fn_3_497D0, A(0), EC_SIZE) { ec_executeState_Damege(GM_PASS); }
GM_HLE_VOID(fn_3_498C0, A(0), EC_SIZE) { ec_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_49910, A(0), EC_SIZE) { ec_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_49920, A(0), EC_SIZE) { ec_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_499C0, A(0), EC_SIZE) { ec_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_49A20, A(0), EC_SIZE) { ec_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_49A30, A(0), EC_SIZE) { ec_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_49AB0, A(0), EC_SIZE) { ec_yoshifumiSE(GM_PASS); }
GM_HLE_VOID(fn_3_49AC0, A(0), EC_SIZE) { ec_spinfumiSE(GM_PASS); }
GM_HLE_VOID(fn_3_49AD0, A(0), EC_SIZE) { ec_fumiSE(GM_PASS); }
GM_HLE_INT (fn_3_49AE0, A(0), EC_SIZE) { ec_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_49B70, A(0), EC_SIZE) { ec_sinit(GM_PASS); }
GM_HLE_INT (fn_3_4A340, A(0), EC_SIZE) { ec_ed110(GM_PASS); }
GM_HLE_INT (fn_3_4A350, A(0), EC_SIZE) { ec_ed120(GM_PASS); }
GM_HLE_INT (fn_3_4A640, A(0), ENC_SIZE) { enc_build(GM_PASS); }
GM_HLE_INT (fn_3_4A710, A(0), ENC_SIZE) { enc_create(GM_PASS); }
GM_HLE_VOID(fn_3_4A7E0, A(0), ENC_SIZE) { enc_createModel_d5b0(GM_PASS); }
GM_HLE_INT (fn_3_4A8D0, A(0), ENC_SIZE) { enc_execute(GM_PASS); }
GM_HLE_INT (fn_3_4A9D0, A(0), ENC_SIZE) { enc_draw(GM_PASS); }
GM_HLE_VOID(fn_3_4AA00, A(0), ENC_SIZE) { enc_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_4AA10, A(0), ENC_SIZE) { enc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_4AA20, A(0), ENC_SIZE) { enc_calcModel_d7f0(GM_PASS); }
GM_HLE_VOID(fn_3_4AB10, A(0), ENC_SIZE) { enc_ed8e0(GM_PASS); }
GM_HLE_VOID(fn_3_4AB60, A(0), ENC_SIZE) { enc_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_4AD10, A(0), ENC_SIZE) { enc_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_4ADF0, A(0), ENC_SIZE) { enc_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_4AF20, A(0), ENC_SIZE) { enc_setIceAnm(GM_PASS); }
GM_HLE_VOID(fn_3_4AFC0, A(0), ENC_SIZE) { enc_setAnim_dd90(GM_PASS); }
GM_HLE_VOID(fn_3_4B050, A(0), ENC_SIZE) { enc_ede20(GM_PASS); }
GM_HLE_VOID(fn_3_4B140, A(0), ENC_SIZE) { enc_initializeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_4B1B0, A(0), ENC_SIZE) { enc_finalizeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_4B1C0, A(0), ENC_SIZE) { enc_executeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_4B2C0, A(0), ENC_SIZE) { enc_initializeState_Loop(GM_PASS); }
GM_HLE_VOID(fn_3_4B320, A(0), ENC_SIZE) { enc_finalizeState_Loop(GM_PASS); }
GM_HLE_VOID(fn_3_4B330, A(0), ENC_SIZE) { enc_executeState_Loop(GM_PASS); }
GM_HLE_VOID(fn_3_4B560, A(0), ENC_SIZE) { enc_initializeState_Swoop(GM_PASS); }
GM_HLE_VOID(fn_3_4B640, A(0), ENC_SIZE) { enc_finalizeState_Swoop(GM_PASS); }
GM_HLE_VOID(fn_3_4B650, A(0), ENC_SIZE) { enc_executeState_Swoop(GM_PASS); }
GM_HLE_VOID(fn_3_4B8B0, A(0), ENC_SIZE) { enc_initializeState_Escape(GM_PASS); }
GM_HLE_VOID(fn_3_4B920, A(0), ENC_SIZE) { enc_finalizeState_Escape(GM_PASS); }
GM_HLE_VOID(fn_3_4B930, A(0), ENC_SIZE) { enc_executeState_Escape(GM_PASS); }
GM_HLE_VOID(fn_3_4BA70, A(0), ENC_SIZE) { enc_initializeState_Escape2(GM_PASS); }
GM_HLE_VOID(fn_3_4BAD0, A(0), ENC_SIZE) { enc_finalizeState_Escape2(GM_PASS); }
GM_HLE_VOID(fn_3_4BAE0, A(0), ENC_SIZE) { enc_executeState_Escape2(GM_PASS); }
GM_HLE_VOID(fn_3_4BC10, A(0), ENC_SIZE) { enc_initializeState_Escape3(GM_PASS); }
GM_HLE_VOID(fn_3_4BC70, A(0), ENC_SIZE) { enc_finalizeState_Escape3(GM_PASS); }
GM_HLE_VOID(fn_3_4BC80, A(0), ENC_SIZE) { enc_executeState_Escape3(GM_PASS); }
GM_HLE_VOID(fn_3_4BD30, A(0), ENC_SIZE) { enc_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_4BD80, A(0), ENC_SIZE) { enc_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_4BD90, A(0), ENC_SIZE) { enc_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_4BE40, A(0), ENC_SIZE) { enc_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_4BEC0, A(0), ENC_SIZE) { enc_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_4BED0, A(0), ENC_SIZE) { enc_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_4BFA0, A(0), ENC_SIZE) { enc_fumiEffect(GM_PASS); }
GM_HLE_VOID(fn_3_4BFC0, A(0), ENC_SIZE) { enc_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_3_4BFD0, A(0), ENC_SIZE) { enc_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_4C090, A(0), ENC_SIZE) { enc_sinit(GM_PASS); }
GM_HLE_INT (fn_3_4C7B0, A(0), ENC_SIZE) { enc_ef580(GM_PASS); }
GM_HLE_INT (fn_3_4C7C0, A(0), ENC_SIZE) { enc_ef590(GM_PASS); }
GM_HLE_INT (fn_3_4CAB0, A(0), EDDF_SIZE) { eddf_build(GM_PASS); }
GM_HLE_VOID(fn_3_4CB00, A(0), EDDF_SIZE) { eddf_ef8d0(GM_PASS); }
GM_HLE_VOID(fn_3_4CBC0, A(0), EDDF_SIZE) { eddf_ef990(GM_PASS); }
GM_HLE_INT (fn_3_4CCD0, A(0), EDDF_SIZE) { eddf_efaa0(GM_PASS); }
GM_HLE_INT (fn_3_4CD70, A(0), EDDF_SIZE) { eddf_efb40(GM_PASS); }
GM_HLE_INT (fn_3_4CDD0, A(0), EDDF_SIZE) { eddf_efba0(GM_PASS); }
GM_HLE_INT (fn_3_4CF10, A(0), EDDF_SIZE) { eddf_efce0(GM_PASS); }
GM_HLE_VOID(fn_3_4CF40, A(0), EDDF_SIZE) { eddf_eatMove(GM_PASS); }
GM_HLE_VOID(fn_3_4CFD0, A(0), EDDF_SIZE) { eddf_efda0(GM_PASS); }
GM_HLE_VOID(fn_3_4D030, A(0), EDDF_SIZE) { eddf_noop_efe00(GM_PASS); }
GM_HLE_VOID(fn_3_4D040, A(0), EDDF_SIZE) { eddf_efe10(GM_PASS); }
GM_HLE_VOID(fn_3_4D160, A(0), EDDF_SIZE) { eddf_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_4D170, A(0), EDDF_SIZE) { eddf_reviveCc(GM_PASS); }
GM_HLE_VOID(fn_3_4D1B0, A(0), EDDF_SIZE) { eddf_removeCc(GM_PASS); }
GM_HLE_VOID(fn_3_4D1F0, A(0), EDDF_SIZE) { eddf_noop_effc0(GM_PASS); }
GM_HLE_INT (fn_3_4D200, A(0), EDDF_SIZE) { eddf_effd0(GM_PASS); }
GM_HLE_INT (fn_3_4D230, A(0), EDDF_SIZE) { eddf_f0000(GM_PASS); }
GM_HLE_INT (fn_3_4D240, A(0), EDDF_SIZE) { eddf_f0010(GM_PASS); }
GM_HLE_INT (fn_3_4D250, A(0), EDDF_SIZE) { eddf_f0020(GM_PASS); }
GM_HLE_INT (fn_3_4D260, A(0), EDDF_SIZE) { eddf_f0030(GM_PASS); }
GM_HLE_INT (fn_3_4D270, A(0), EDDF_SIZE) { eddf_f0040(GM_PASS); }
GM_HLE_VOID(fn_3_4D2A0, A(0), EDDF_SIZE) { eddf_f0070(GM_PASS); }
GM_HLE_INT (fn_3_4D2B0, A(0), EDDF_SIZE) { eddf_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_4D310, A(0), EDDF_SIZE) { eddf_sinit(GM_PASS); }
GM_HLE_INT (fn_3_4D500, A(0), EDDF_SIZE) { eddf_f02d0(GM_PASS); }
GM_HLE_INT (fn_3_4D7F0, A(0), ELDF_SIZE) { eldf_build(GM_PASS); }
GM_HLE_VOID(fn_3_4D840, A(0), ELDF_SIZE) { eldf_f0610(GM_PASS); }
GM_HLE_VOID(fn_3_4D900, A(0), ELDF_SIZE) { eldf_f06d0(GM_PASS); }
GM_HLE_INT (fn_3_4DA10, A(0), ELDF_SIZE) { eldf_f07e0(GM_PASS); }
GM_HLE_INT (fn_3_4DA70, A(0), ELDF_SIZE) { eldf_f0840(GM_PASS); }
GM_HLE_INT (fn_3_4DA80, A(0), ELDF_SIZE) { eldf_f0850(GM_PASS); }
GM_HLE_INT (fn_3_4DAC0, A(0), ELDF_SIZE) { eldf_f0890(GM_PASS); }
GM_HLE_VOID(fn_3_4DC20, A(0), ELDF_SIZE) { eldf_eatMove(GM_PASS); }
GM_HLE_VOID(fn_3_4DCB0, A(0), ELDF_SIZE) { eldf_f0a80(GM_PASS); }
GM_HLE_VOID(fn_3_4DCE0, A(0), ELDF_SIZE) { eldf_noop_f0ab0(GM_PASS); }
GM_HLE_VOID(fn_3_4DCF0, A(0), ELDF_SIZE) { eldf_f0ac0(GM_PASS); }
GM_HLE_VOID(fn_3_4DDB0, A(0), ELDF_SIZE) { eldf_f0b80(GM_PASS); }
GM_HLE_VOID(fn_3_4DDC0, A(0), ELDF_SIZE) { eldf_f0b90(GM_PASS); }
GM_HLE_INT (fn_3_4DDD0, A(0), ELDF_SIZE) { eldf_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_4DE30, A(0), ELDF_SIZE) { eldf_sinit(GM_PASS); }
GM_HLE_INT (fn_3_4E020, A(0), ELDF_SIZE) { eldf_f0df0(GM_PASS); }
GM_HLE_INT (fn_3_4E310, A(0), ERDF_SIZE) { erdf_build(GM_PASS); }
GM_HLE_VOID(fn_3_4E360, A(0), ERDF_SIZE) { erdf_f1130(GM_PASS); }
GM_HLE_VOID(fn_3_4E420, A(0), ERDF_SIZE) { erdf_f11f0(GM_PASS); }
GM_HLE_INT (fn_3_4E530, A(0), ERDF_SIZE) { erdf_f1300(GM_PASS); }
GM_HLE_INT (fn_3_4E590, A(0), ERDF_SIZE) { erdf_f1360(GM_PASS); }
GM_HLE_INT (fn_3_4E5A0, A(0), ERDF_SIZE) { erdf_f1370(GM_PASS); }
GM_HLE_INT (fn_3_4E5E0, A(0), ERDF_SIZE) { erdf_f13b0(GM_PASS); }
GM_HLE_VOID(fn_3_4E740, A(0), ERDF_SIZE) { erdf_eatMove(GM_PASS); }
GM_HLE_VOID(fn_3_4E7D0, A(0), ERDF_SIZE) { erdf_f15a0(GM_PASS); }
GM_HLE_VOID(fn_3_4E840, A(0), ERDF_SIZE) { erdf_noop_f1610(GM_PASS); }
GM_HLE_VOID(fn_3_4E850, A(0), ERDF_SIZE) { erdf_f1620(GM_PASS); }
GM_HLE_INT (fn_3_4E910, A(0), ERDF_SIZE) { erdf_f16e0(GM_PASS); }
GM_HLE_VOID(fn_3_4E940, A(0), ERDF_SIZE) { erdf_f1710(GM_PASS); }
GM_HLE_INT (fn_3_4E950, A(0), ERDF_SIZE) { erdf_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_4E9B0, A(0), ERDF_SIZE) { erdf_sinit(GM_PASS); }
GM_HLE_INT (fn_3_4EBA0, A(0), ERDF_SIZE) { erdf_f1970(GM_PASS); }
GM_HLE_INT (fn_3_4EE90, A(0), EUDF_SIZE) { eudf_build(GM_PASS); }
GM_HLE_VOID(fn_3_4EEE0, A(0), EUDF_SIZE) { eudf_f1cb0(GM_PASS); }
GM_HLE_VOID(fn_3_4EF90, A(0), EUDF_SIZE) { eudf_f1d60(GM_PASS); }
GM_HLE_INT (fn_3_4F0A0, A(0), EUDF_SIZE) { eudf_f1e70(GM_PASS); }
GM_HLE_INT (fn_3_4F160, A(0), EUDF_SIZE) { eudf_f1f30(GM_PASS); }
GM_HLE_INT (fn_3_4F200, A(0), EUDF_SIZE) { eudf_f1fd0(GM_PASS); }
GM_HLE_INT (fn_3_4F340, A(0), EUDF_SIZE) { eudf_f2110(GM_PASS); }
GM_HLE_INT (fn_3_4F3A0, A(0), EUDF_SIZE) { eudf_f2170(GM_PASS); }
GM_HLE_VOID(fn_3_4F3C0, A(0), EUDF_SIZE) { eudf_eatMove(GM_PASS); }
GM_HLE_VOID(fn_3_4F450, A(0), EUDF_SIZE) { eudf_f2220(GM_PASS); }
GM_HLE_VOID(fn_3_4F4B0, A(0), EUDF_SIZE) { eudf_noop_f2280(GM_PASS); }
GM_HLE_VOID(fn_3_4F4C0, A(0), EUDF_SIZE) { eudf_f2290(GM_PASS); }
GM_HLE_VOID(fn_3_4F5E0, A(0), EUDF_SIZE) { eudf_f23b0(GM_PASS); }
GM_HLE_VOID(fn_3_4F5F0, A(0), EUDF_SIZE) { eudf_f23c0(GM_PASS); }
GM_HLE_INT (fn_3_4F600, A(0), EUDF_SIZE) { eudf_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_4F660, A(0), EUDF_SIZE) { eudf_sinit(GM_PASS); }
GM_HLE_INT (fn_3_4F850, A(0), EUDF_SIZE) { eudf_f2620(GM_PASS); }
GM_HLE_INT (fn_3_4FB40, A(0), EDDP_SIZE) { eddp_build(GM_PASS); }
GM_HLE_VOID(fn_3_4FBF0, A(0), EDDP_SIZE) { eddp_f29c0(GM_PASS); }
GM_HLE_VOID(fn_3_4FCB0, A(0), EDDP_SIZE) { eddp_f2a80(GM_PASS); }
GM_HLE_INT (fn_3_4FDC0, A(0), EDDP_SIZE) { eddp_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_4FF00, A(0), EDDP_SIZE) { eddp_eatMove(GM_PASS); }
GM_HLE_VOID(fn_3_4FF90, A(0), EDDP_SIZE) { eddp_initializeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_4FFC0, A(0), EDDP_SIZE) { eddp_finalizeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_4FFD0, A(0), EDDP_SIZE) { eddp_executeState_EatIn(GM_PASS); }
GM_HLE_INT (fn_3_500F0, A(0), EDDP_SIZE) { eddp_f2ec0(GM_PASS); }
GM_HLE_VOID(fn_3_50100, A(0), EDDP_SIZE) { eddp_f2ed0(GM_PASS); }
GM_HLE_INT (fn_3_50110, A(0), EDDP_SIZE) { eddp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_501B0, A(0), EDDP_SIZE) { eddp_sinit(GM_PASS); }
GM_HLE_INT (fn_3_503A0, A(0), EDDP_SIZE) { eddp_f3170(GM_PASS); }
GM_HLE_INT (fn_3_50690, A(0), ELDP_SIZE) { eldp_build(GM_PASS); }
GM_HLE_VOID(fn_3_50740, A(0), ELDP_SIZE) { eldp_f3510(GM_PASS); }
GM_HLE_VOID(fn_3_50800, A(0), ELDP_SIZE) { eldp_f35d0(GM_PASS); }
GM_HLE_INT (fn_3_50910, A(0), ELDP_SIZE) { eldp_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_50A70, A(0), ELDP_SIZE) { eldp_eatMove(GM_PASS); }
GM_HLE_VOID(fn_3_50B00, A(0), ELDP_SIZE) { eldp_initializeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_50B30, A(0), ELDP_SIZE) { eldp_finalizeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_50B40, A(0), ELDP_SIZE) { eldp_executeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_50C00, A(0), ELDP_SIZE) { eldp_f39d0(GM_PASS); }
GM_HLE_INT (fn_3_50C10, A(0), ELDP_SIZE) { eldp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_50CB0, A(0), ELDP_SIZE) { eldp_sinit(GM_PASS); }
GM_HLE_INT (fn_3_50EA0, A(0), ELDP_SIZE) { eldp_f3c70(GM_PASS); }
GM_HLE_INT (fn_3_51190, A(0), ERDP_SIZE) { erdp_build(GM_PASS); }
GM_HLE_VOID(fn_3_51240, A(0), ERDP_SIZE) { erdp_f4010(GM_PASS); }
GM_HLE_VOID(fn_3_51300, A(0), ERDP_SIZE) { erdp_f40d0(GM_PASS); }
GM_HLE_INT (fn_3_51410, A(0), ERDP_SIZE) { erdp_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_51570, A(0), ERDP_SIZE) { erdp_eatMove(GM_PASS); }
GM_HLE_VOID(fn_3_51600, A(0), ERDP_SIZE) { erdp_initializeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_51630, A(0), ERDP_SIZE) { erdp_finalizeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_51640, A(0), ERDP_SIZE) { erdp_executeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_51700, A(0), ERDP_SIZE) { erdp_f44d0(GM_PASS); }
GM_HLE_INT (fn_3_51710, A(0), ERDP_SIZE) { erdp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_517B0, A(0), ERDP_SIZE) { erdp_sinit(GM_PASS); }
GM_HLE_INT (fn_3_519A0, A(0), ERDP_SIZE) { erdp_f4770(GM_PASS); }
GM_HLE_INT (fn_3_51C90, A(0), EUDP_SIZE) { eudp_build(GM_PASS); }
GM_HLE_VOID(fn_3_51D40, A(0), EUDP_SIZE) { eudp_f4b10(GM_PASS); }
GM_HLE_VOID(fn_3_51DF0, A(0), EUDP_SIZE) { eudp_f4bc0(GM_PASS); }
GM_HLE_INT (fn_3_51F00, A(0), EUDP_SIZE) { eudp_createIceActor(GM_PASS); }
GM_HLE_INT (fn_3_52040, A(0), EUDP_SIZE) { eudp_f4e10(GM_PASS); }
GM_HLE_VOID(fn_3_52100, A(0), EUDP_SIZE) { eudp_eatMove(GM_PASS); }
GM_HLE_VOID(fn_3_52190, A(0), EUDP_SIZE) { eudp_initializeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_521C0, A(0), EUDP_SIZE) { eudp_finalizeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_521D0, A(0), EUDP_SIZE) { eudp_executeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_52300, A(0), EUDP_SIZE) { eudp_f50d0(GM_PASS); }
GM_HLE_INT (fn_3_52310, A(0), EUDP_SIZE) { eudp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_523B0, A(0), EUDP_SIZE) { eudp_sinit(GM_PASS); }
GM_HLE_INT (fn_3_525A0, A(0), EUDP_SIZE) { eudp_f5370(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en05)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_en-05.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define E5_SCRATCH          0x80380000u
#define E5_SCRATCH_LEN      0x2000
#define E5_S_PTR            (E5_SCRATCH + 0x1FF0)
#define E5_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E5_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E5_LOWMEM_LEN       0x20000
static const gm_test_t e5_tests[] = {
    GM_TEST(fn_3_42500, 0, ""), GM_TEST(fn_3_42AB0, 0, ""), GM_TEST(fn_3_42AC0, 0, ""), GM_TEST(fn_3_42BC0, 0, ""),
    GM_TEST(fn_3_42CC0, 0, ""), GM_TEST(fn_3_42CD0, 0, ""), GM_TEST(fn_3_42CE0, 0, ""), GM_TEST(fn_3_43500, 0, ""),
    GM_TEST(fn_3_43890, 0, ""), GM_TEST(fn_3_438A0, 0, ""), GM_TEST(fn_3_43930, 0, ""), GM_TEST(fn_3_43940, 0, ""),
    GM_TEST(fn_3_44170, 0, ""), GM_TEST(fn_3_44180, 0, "i"), GM_TEST(fn_3_441B4, 0, ""), GM_TEST(fn_3_441D0, 0, ""),
    GM_TEST(fn_3_442D0, 0, ""), GM_TEST(fn_3_44BA0, 0, ""), GM_TEST(fn_3_44C70, 0, ""), GM_TEST(fn_3_44C80, 0, ""),
    GM_TEST(fn_3_454F0, 0, ""), GM_TEST(fn_3_455C0, 0, "P"), GM_TEST(fn_3_45670, 0, ""), GM_TEST(fn_3_45680, 0, ""),
    GM_TEST(fn_3_45F30, 0, ""), GM_TEST(fn_3_462D0, 0, ""), GM_TEST(fn_3_462E0, 0, ""), GM_TEST(fn_3_46BB0, 0, ""),
    GM_TEST(fn_3_46BC0, 0, ""), GM_TEST(fn_3_46CF0, 0, ""), GM_TEST(fn_3_46E90, 0, ""), GM_TEST(fn_3_476E0, 0, ""),
    GM_TEST(fn_3_47F20, 0, ""), GM_TEST(fn_3_48990, 0, "P"), GM_TEST(fn_3_48AA0, 0, ""), GM_TEST(fn_3_48D40, 0, ""),
    GM_TEST(fn_3_48E90, 0, ""), GM_TEST(fn_3_491D0, 0, ""), GM_TEST(fn_3_49380, 0, "i"), GM_TEST(fn_3_496A0, 0, ""),
    GM_TEST(fn_3_497C0, 0, ""), GM_TEST(fn_3_49910, 0, ""), GM_TEST(fn_3_49A20, 0, ""), GM_TEST(fn_3_49AB0, 0, ""),
    GM_TEST(fn_3_49AC0, 0, ""), GM_TEST(fn_3_49AD0, 0, ""), GM_TEST(fn_3_4A340, 0, ""), GM_TEST(fn_3_4A350, 0, ""),
    GM_TEST(fn_3_4AA00, 0, ""), GM_TEST(fn_3_4AA10, 0, ""), GM_TEST(fn_3_4B1B0, 0, ""), GM_TEST(fn_3_4B320, 0, ""),
    GM_TEST(fn_3_4B640, 0, ""), GM_TEST(fn_3_4B920, 0, ""), GM_TEST(fn_3_4BAD0, 0, ""), GM_TEST(fn_3_4BC70, 0, ""),
    GM_TEST(fn_3_4BD80, 0, ""), GM_TEST(fn_3_4BEC0, 0, ""), GM_TEST(fn_3_4C7B0, 0, ""), GM_TEST(fn_3_4C7C0, 0, ""),
    GM_TEST(fn_3_4CF10, 0, "i"), GM_TEST(fn_3_4D030, 0, ""), GM_TEST(fn_3_4D1F0, 0, ""), GM_TEST(fn_3_4D230, 0, ""),
    GM_TEST(fn_3_4D240, 0, ""), GM_TEST(fn_3_4D250, 0, ""), GM_TEST(fn_3_4D260, 0, ""), GM_TEST(fn_3_4D2A0, 0, ""),
    GM_TEST(fn_3_4D500, 0, ""), GM_TEST(fn_3_4DA70, 0, ""), GM_TEST(fn_3_4DCE0, 0, ""), GM_TEST(fn_3_4DDC0, 0, ""),
    GM_TEST(fn_3_4E020, 0, ""), GM_TEST(fn_3_4E590, 0, ""), GM_TEST(fn_3_4E840, 0, ""), GM_TEST(fn_3_4E940, 0, ""),
    GM_TEST(fn_3_4EBA0, 0, ""), GM_TEST(fn_3_4F3A0, 0, ""), GM_TEST(fn_3_4F4B0, 0, ""), GM_TEST(fn_3_4F5F0, 0, ""),
    GM_TEST(fn_3_4F850, 0, ""), GM_TEST(fn_3_4FFC0, 0, ""), GM_TEST(fn_3_500F0, 0, ""), GM_TEST(fn_3_50100, 0, ""),
    GM_TEST(fn_3_503A0, 0, ""), GM_TEST(fn_3_50B30, 0, ""), GM_TEST(fn_3_50C00, 0, ""), GM_TEST(fn_3_50EA0, 0, ""),
    GM_TEST(fn_3_51630, 0, ""), GM_TEST(fn_3_51700, 0, ""), GM_TEST(fn_3_519A0, 0, ""), GM_TEST(fn_3_521C0, 0, ""),
    GM_TEST(fn_3_52300, 0, ""), GM_TEST(fn_3_525A0, 0, ""),
};
static void e5_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E5_SCRATCH_LEN; a += 4)
        gm_set_u32(E5_SCRATCH + a, gm_rand() % 2 ? E5_SCRATCH + (gm_rand() % E5_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e5_arg(char k) {
    if (k == 'P') return E5_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void e5_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en05")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E5_SCRATCH, E5_SCRATCH_LEN, E5_LOWMEM, E5_LOWMEM_LEN };
    const gm_selftest_t t = { "en05", e5_tests, (int)(sizeof e5_tests / sizeof *e5_tests), 300, r, 2, e5_randomize, e5_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
