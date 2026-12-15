/* gm_en_03.c - d_enemiesNP's enemy units (linked 0x809BEDC0-0x809CFFAF), the profiles built at
 * 0x809BEDC0-0x809CE710: daEnBlock_c (EN_BLOCK), daEnBlockAngle_c (EN_BLOCK_HATENA_ANGLE,
 * EN_BLOCK_RENGA_ANGLE), daEnBlockCloud_c (EN_BLOCK_CLOUD), daEnBlockHatenaPlayer_c
 * (EN_BLOCK_HATENA_PLAYER, EN_BLOCK_RENGA_PLAYER), daEnBlockSoroban_c (EN_BLOCK_SOROBAN),
 * daEnBlockStaffRoll_c (EN_BLOCK_STAFFROLL), daEnBlockSwich_c (EN_BLSWICH, EN_BLPSWICH,
 * EN_BLQSWICH), daEnBlockWater_c (EN_BLOCK_HATENA_WATER), daEnBlueCoin_c (EN_BLUE_COIN),
 * daEnBlur_c (EN_BLUR), daEnBomhei_c (EN_BOMHEI), daEnBoomerangbros_c (EN_BOOMERANGBROS),
 * daEnBounceBall_c (EN_BOUNCE_BALL): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md
 * stage 6; HANDOFF_en-03.md). Functions that were in gm_en_enemies.c (the module's
 * transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daEnBlur_c, daEnBoomerangbros_c); the virtuals by their vtable slots (fBase_c ..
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

#define EB_SIZE             2088        /* daEnBlock_c */
#define EBHA_SIZE           1840        /* daEnBlockAngle_c */
#define EBC_SIZE            1968        /* daEnBlockCloud_c */
#define EBHP_SIZE           1800        /* daEnBlockHatenaPlayer_c */
#define EBS_SIZE            1944        /* daEnBlockSoroban_c */
#define EN_SIZE             2056        /* daEnBlockStaffRoll_c */
#define ENB_SIZE            1792        /* daEnBlockSwich_c */
#define EBHW_SIZE           1824        /* daEnBlockWater_c */
#define ENBC_SIZE           2368        /* daEnBlueCoin_c */
#define EB2_SIZE            1344        /* daEnBlur_c */
#define EB3_SIZE            1888        /* daEnBomhei_c */
#define EB4_SIZE            2136        /* daEnBoomerangbros_c */
#define EBB_SIZE            1800        /* daEnBounceBall_c */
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
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define ACTORMNG_P          0x80429D40u /* dActorMng_c::m_instance */
#define DAENBLOCKMAIN_C_OPHYSICSCALLBACK 0x80020BF0u /* daEnBlockMain_c::OPhysicsCallback1 */
#define DAENBLOCKMAIN_C_OPHYSICSCA_0E70 0x80020E70u /* daEnBlockMain_c::OPhysicsCallback2 */
#define DAENBLOCKMAIN_C_OPHYSICSCA_1010 0x80021010u /* daEnBlockMain_c::OPhysicsCallback3 */
#define DAENBLOCKMAIN_C_PHYSICSCALLBACK1 0x80021180u /* daEnBlockMain_c::PhysicsCallback1 */
#define DAENBLOCKMAIN_C_PHYSICSCALLBACK2 0x80021170u /* daEnBlockMain_c::PhysicsCallback2 */
#define DAENBLOCKMAIN_C_PHYSICSCALLBACK3 0x800211A0u /* daEnBlockMain_c::PhysicsCallback3 */
#define DAENBLOCKMAIN_C_STATEID_DOWNMOVE 0x80352A74u /* daEnBlockMain_c::StateID_DownMove */
#define DAENBLOCKMAIN_C_STATEID_DO_2AB4 0x80352AB4u /* daEnBlockMain_c::StateID_DownMoveEnd */
#define DAENBLOCKMAIN_C_STATEID_DO_2B34 0x80352B34u /* daEnBlockMain_c::StateID_DownMove_Diff */
#define DAENBLOCKMAIN_C_STATEID_DO_2B74 0x80352B74u /* daEnBlockMain_c::StateID_DownMove_DiffEnd */
#define DAENBLOCKMAIN_C_STATEID_UPMOVE 0x80352A34u /* daEnBlockMain_c::StateID_UpMove */
#define DAENBLOCKMAIN_C_STATEID_UPMOVE_D 0x80352AF4u /* daEnBlockMain_c::StateID_UpMove_Diff */
#define DAENBLOCKMAIN_C___VT 0x80301EA8u /* daEnBlockMain_c::__vt */
#define DAPYMNG_C_MNUM      0x80429CA0u /* daPyMng_c::mNum */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DINFO_C_M_STARTGAMEINFO 0x80315B90u /* dInfo_c::m_startGameInfo */
#define D_80020D60          0x80020D60u /* (by use) */
#define D_80020EA0          0x80020EA0u /* (by use) */
#define D_800210F0          0x800210F0u /* (by use) */
#define D_80021100          0x80021100u /* (by use) */
#define D_80302414          0x80302414u /* (by use) */
#define D_80302738          0x80302738u /* (by use) */
#define D_80302D78          0x80302D78u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80350068          0x80350068u /* (by use) */
#define D_80352BB4          0x80352BB4u /* (by use) */
#define D_80352BF4          0x80352BF4u /* (by use) */
#define D_80352CF4          0x80352CF4u /* (by use) */
#define D_80352DB4          0x80352DB4u /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80358104          0x80358104u /* (by use) */
#define D_80429D18          0x80429D18u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_80429E18          0x80429E18u /* (by use) */
#define D_80429F30          0x80429F30u /* (by use) */
#define D_80429FC8          0x80429FC8u /* (by use) */
#define D_8042A000          0x8042A000u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042BB18          0x8042BB18u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042C1B0          0x8042C1B0u /* (by use) */
#define D_80962F10          0x80962F10u /* (by use) */
#define D_8099A268          0x8099A268u /* (by use) */
#define D_8099A3A4          0x8099A3A4u /* (by use) */
#define D_809AE280          0x809AE280u /* (by use) */
#define D_809C0630          0x809C0630u /* (by use) */
#define D_809C4C70          0x809C4C70u /* (by use) */
#define D_809CFC60          0x809CFC60u /* (by use) */
#define EB2_VTABLE          0x80ADD8E0u /* daEnBlur_c's vtable */
#define EB3_BSS_2A78        0x80B12A78u /* (daEnBomhei_c's bss, by use) */
#define EB3_DATA_5DC0       0x80AD5DC0u /* (daEnBomhei_c's data, by use) */
#define EB3_DATA_DB88       0x80ADDB88u /* (daEnBomhei_c's data, by use) */
#define EB3_DATA_DB90       0x80ADDB90u /* (daEnBomhei_c's data, by use) */
#define EB3_DATA_DB9C       0x80ADDB9Cu /* (daEnBomhei_c's data, by use) */
#define EB3_DATA_DBA4       0x80ADDBA4u /* (daEnBomhei_c's data, by use) */
#define EB3_DATA_DBB8       0x80ADDBB8u /* (daEnBomhei_c's data, by use) */
#define EB3_DATA_DBC0       0x80ADDBC0u /* (daEnBomhei_c's data, by use) */
#define EB3_DATA_E248       0x80ADE248u /* (daEnBomhei_c's data, by use) */
#define EB3_DATA_E27C       0x80ADE27Cu /* (daEnBomhei_c's data, by use) */
#define EB3_DATA_E2B0       0x80ADE2B0u /* (daEnBomhei_c's data, by use) */
#define EB3_DATA_E2C8       0x80ADE2C8u /* (daEnBomhei_c's data, by use) */
#define EB3_PROFILE         0x80ADDB60u /* the profile EN_BOMHEI (its build first) and the unit's data after it */
#define EB3_RO_E548         0x80ACE548u /* (daEnBomhei_c's rodata, by use) */
#define EB3_RO_E690         0x80ACE690u /* (daEnBomhei_c's rodata, by use) */
#define EB3_SID_AFTERICE    0x80B12D48u /* daEnBomhei_c StateID_AfterIce (sFStateID_c, its static init) */
#define EB3_SID_CARRY       0x80B12B04u /* daEnBomhei_c StateID_Carry (sFStateID_c, its static init) */
#define EB3_SID_EXPLODE     0x80B12C48u /* daEnBomhei_c StateID_Explode (sFStateID_c, its static init) */
#define EB3_SID_INICELUMP   0x80B12D88u /* daEnBomhei_c StateID_InIceLump (sFStateID_c, its static init) */
#define EB3_SID_SLEEP       0x80B12AC8u /* daEnBomhei_c StateID_Sleep (sFStateID_c, its static init) */
#define EB3_SID_SLIDE       0x80B12B48u /* daEnBomhei_c StateID_Slide (sFStateID_c, its static init) */
#define EB3_SID_TURN        0x80B12C88u /* daEnBomhei_c StateID_Turn (sFStateID_c, its static init) */
#define EB3_SID_WAKIDASHI   0x80B12C08u /* daEnBomhei_c StateID_Wakidashi (sFStateID_c, its static init) */
#define EB3_SID_WALK        0x80B12A88u /* daEnBomhei_c StateID_Walk (sFStateID_c, its static init) */
#define EB3_VTABLE          0x80ADDBD8u /* daEnBomhei_c's vtable */
#define EB4_DATA_5DC0       0x80AD5DC0u /* (daEnBoomerangbros_c's data, by use) */
#define EB4_RO_E7C0         0x80ACE7C0u /* (daEnBoomerangbros_c's rodata, by use) */
#define EB4_RO_E7C8         0x80ACE7C8u /* (daEnBoomerangbros_c's rodata, by use) */
#define EB4_RO_E7E4         0x80ACE7E4u /* (daEnBoomerangbros_c's rodata, by use) */
#define EB4_RO_E7E8         0x80ACE7E8u /* (daEnBoomerangbros_c's rodata, by use) */
#define EB4_VTABLE          0x80ADE2E4u /* daEnBoomerangbros_c's vtable */
#define EBB_BSS_2DF8        0x80B12DF8u /* (daEnBounceBall_c's bss, by use) */
#define EBB_BSS_2E30        0x80B12E30u /* (daEnBounceBall_c's bss, by use) */
#define EBB_DATA_5DC0       0x80AD5DC0u /* (daEnBounceBall_c's data, by use) */
#define EBB_DATA_E614       0x80ADE614u /* (daEnBounceBall_c's data, by use) */
#define EBB_DATA_E9C0       0x80ADE9C0u /* (daEnBounceBall_c's data, by use) */
#define EBB_DATA_EA28       0x80ADEA28u /* (daEnBounceBall_c's data, by use) */
#define EBB_DATA_EA34       0x80ADEA34u /* (daEnBounceBall_c's data, by use) */
#define EBB_PROFILE         0x80ADE608u /* the profile EN_BOUNCE_BALL (its build first) and the unit's data after it */
#define EBB_RO_E820         0x80ACE820u /* (daEnBounceBall_c's rodata, by use) */
#define EBB_VTABLE          0x80ADE650u /* daEnBounceBall_c's vtable */
#define EBC_BSS_2728        0x80B12728u /* (daEnBlockCloud_c's bss, by use) */
#define EBC_DATA_5DC0       0x80AD5DC0u /* (daEnBlockCloud_c's data, by use) */
#define EBC_DATA_B910       0x80ADB910u /* (daEnBlockCloud_c's data, by use) */
#define EBC_DATA_BCB4       0x80ADBCB4u /* (daEnBlockCloud_c's data, by use) */
#define EBC_PROFILE         0x80ADB8D8u /* the profile EN_BLOCK_CLOUD (its build first) and the unit's data after it */
#define EBC_RO_E3D8         0x80ACE3D8u /* (daEnBlockCloud_c's rodata, by use) */
#define EBC_SID_HITWAIT     0x80B12778u /* daEnBlockCloud_c StateID_HitWait (sFStateID_c, its static init) */
#define EBC_SID_WAIT        0x80B12738u /* daEnBlockCloud_c StateID_Wait (sFStateID_c, its static init) */
#define EBC_VTABLE          0x80ADB924u /* daEnBlockCloud_c's vtable */
#define EBHA_BSS_2628       0x80B12628u /* (daEnBlockAngle_c's bss, by use) */
#define EBHA_DATA_B8A4      0x80ADB8A4u /* (daEnBlockAngle_c's data, by use) */
#define EBHA_PROFILE        0x80ADB480u /* the profile EN_BLOCK_HATENA_ANGLE (its build first) and the unit's data after it */
#define EBHA_RO_E3A8        0x80ACE3A8u /* (daEnBlockAngle_c's rodata, by use) */
#define EBHA_SID_HITWAIT    0x80B126F8u /* daEnBlockAngle_c StateID_HitWait (sFStateID_c, its static init) */
#define EBHA_SID_NONMOVEWAIT 0x80B126B8u /* daEnBlockAngle_c StateID_NonMoveWait (sFStateID_c, its static init) */
#define EBHA_SID_WAIT       0x80B12678u /* daEnBlockAngle_c StateID_Wait (sFStateID_c, its static init) */
#define EBHA_VTABLE         0x80ADB498u /* daEnBlockAngle_c's vtable */
#define EBHP_BSS_27A8       0x80B127A8u /* (daEnBlockHatenaPlayer_c's bss, by use) */
#define EBHP_DATA_BCE8      0x80ADBCE8u /* (daEnBlockHatenaPlayer_c's data, by use) */
#define EBHP_DATA_BCF8      0x80ADBCF8u /* (daEnBlockHatenaPlayer_c's data, by use) */
#define EBHP_DATA_C0BC      0x80ADC0BCu /* (daEnBlockHatenaPlayer_c's data, by use) */
#define EBHP_RO_E400        0x80ACE400u /* (daEnBlockHatenaPlayer_c's rodata, by use) */
#define EBHP_SID_HITWAIT    0x80B12808u /* daEnBlockHatenaPlayer_c StateID_HitWait (sFStateID_c, its static init) */
#define EBHP_SID_WAIT       0x80B127C8u /* daEnBlockHatenaPlayer_c StateID_Wait (sFStateID_c, its static init) */
#define EBHP_VTABLE         0x80ADBD34u /* daEnBlockHatenaPlayer_c's vtable */
#define EBHW_BSS_2978       0x80B12978u /* (daEnBlockWater_c's bss, by use) */
#define EBHW_DATA_D1AC      0x80ADD1ACu /* (daEnBlockWater_c's data, by use) */
#define EBHW_PROFILE        0x80ADCE28u /* the profile EN_BLOCK_HATENA_WATER (its build first) and the unit's data after it */
#define EBHW_RO_E4E8        0x80ACE4E8u /* (daEnBlockWater_c's rodata, by use) */
#define EBHW_SID_HITWAIT    0x80B129C8u /* daEnBlockWater_c StateID_HitWait (sFStateID_c, its static init) */
#define EBHW_SID_WAIT       0x80B12988u /* daEnBlockWater_c StateID_Wait (sFStateID_c, its static init) */
#define EBHW_VTABLE         0x80ADCE34u /* daEnBlockWater_c's vtable */
#define EBS_BSS_2838        0x80B12838u /* (daEnBlockSoroban_c's bss, by use) */
#define EBS_DATA_5DC0       0x80AD5DC0u /* (daEnBlockSoroban_c's data, by use) */
#define EBS_DATA_C148       0x80ADC148u /* (daEnBlockSoroban_c's data, by use) */
#define EBS_DATA_C4A8       0x80ADC4A8u /* (daEnBlockSoroban_c's data, by use) */
#define EBS_PROFILE         0x80ADC0F0u /* the profile EN_BLOCK_SOROBAN (its build first) and the unit's data after it */
#define EBS_RO_E460         0x80ACE460u /* (daEnBlockSoroban_c's rodata, by use) */
#define EBS_SID_WAIT        0x80B12848u /* daEnBlockSoroban_c StateID_Wait (sFStateID_c, its static init) */
#define EBS_VTABLE          0x80ADC158u /* daEnBlockSoroban_c's vtable */
#define EB_BSS_25E8         0x80B125E8u /* (daEnBlock_c's bss, by use) */
#define EB_DATA_B014        0x80ADB014u /* (daEnBlock_c's data, by use) */
#define EB_DATA_B0A0        0x80ADB0A0u /* (daEnBlock_c's data, by use) */
#define EB_DATA_B44C        0x80ADB44Cu /* (daEnBlock_c's data, by use) */
#define EB_PROFILE          0x80ADB008u /* the profile EN_BLOCK (its build first) and the unit's data after it */
#define EB_RO_E290          0x80ACE290u /* (daEnBlock_c's rodata, by use) */
#define EB_RO_E2C0          0x80ACE2C0u /* (daEnBlock_c's rodata, by use) */
#define EB_RO_E348          0x80ACE348u /* (daEnBlock_c's rodata, by use) */
#define EB_RO_E350          0x80ACE350u /* (daEnBlock_c's rodata, by use) */
#define EB_RO_E358          0x80ACE358u /* (daEnBlock_c's rodata, by use) */
#define EB_RO_E368          0x80ACE368u /* (daEnBlock_c's rodata, by use) */
#define EB_RO_E390          0x80ACE390u /* (daEnBlock_c's rodata, by use) */
#define EB_SID_EGGMOVE      0x80B125F8u /* daEnBlock_c StateID_EggMove (sFStateID_c, its static init) */
#define EB_VTABLE           0x80ADB11Cu /* daEnBlock_c's vtable */
#define ENBC_BSS_29F8       0x80B129F8u /* (daEnBlueCoin_c's bss, by use) */
#define ENBC_DATA_5DC0      0x80AD5DC0u /* (daEnBlueCoin_c's data, by use) */
#define ENBC_DATA_D508      0x80ADD508u /* (daEnBlueCoin_c's data, by use) */
#define ENBC_DATA_D898      0x80ADD898u /* (daEnBlueCoin_c's data, by use) */
#define ENBC_PROFILE        0x80ADD1E0u /* the profile EN_BLUE_COIN (its build first) and the unit's data after it */
#define ENBC_RO_E528        0x80ACE528u /* (daEnBlueCoin_c's rodata, by use) */
#define ENBC_SID_DEMOUP     0x80B12A48u /* daEnBlueCoin_c StateID_DemoUp (sFStateID_c, its static init) */
#define ENBC_SID_WAIT       0x80B12A08u /* daEnBlueCoin_c StateID_Wait (sFStateID_c, its static init) */
#define ENBC_VTABLE         0x80ADD21Cu /* daEnBlueCoin_c's vtable */
#define ENB_BSS_28F8        0x80B128F8u /* (daEnBlockSwich_c's bss, by use) */
#define ENB_DATA_CA6C       0x80ADCA6Cu /* (daEnBlockSwich_c's data, by use) */
#define ENB_DATA_CDF4       0x80ADCDF4u /* (daEnBlockSwich_c's data, by use) */
#define ENB_PROFILE         0x80ADCA48u /* the profile EN_BLSWICH (its build first) and the unit's data after it */
#define ENB_RO_E4B8         0x80ACE4B8u /* (daEnBlockSwich_c's rodata, by use) */
#define ENB_SID_ENDWAIT     0x80B12948u /* daEnBlockSwich_c StateID_EndWait (sFStateID_c, its static init) */
#define ENB_SID_WAIT        0x80B12908u /* daEnBlockSwich_c StateID_Wait (sFStateID_c, its static init) */
#define ENB_VTABLE          0x80ADCA7Cu /* daEnBlockSwich_c's vtable */
#define ENEMYMNG_P          0x80429F10u /* dEnemyMng_c::m_instance */
#define EN_BSS_2878         0x80B12878u /* (daEnBlockStaffRoll_c's bss, by use) */
#define EN_DATA_CA14        0x80ADCA14u /* (daEnBlockStaffRoll_c's data, by use) */
#define EN_PROFILE          0x80ADC4E0u /* the profile EN_BLOCK_STAFFROLL (its build first) and the unit's data after it */
#define EN_RO_E488          0x80ACE488u /* (daEnBlockStaffRoll_c's rodata, by use) */
#define EN_RO_E4A0          0x80ACE4A0u /* (daEnBlockStaffRoll_c's rodata, by use) */
#define EN_SID_HITWAIT      0x80B128C8u /* daEnBlockStaffRoll_c StateID_HitWait (sFStateID_c, its static init) */
#define EN_SID_WAIT         0x80B12888u /* daEnBlockStaffRoll_c StateID_Wait (sFStateID_c, its static init) */
#define EN_VTABLE           0x80ADC694u /* daEnBlockStaffRoll_c's vtable */
#define FN_EB3_CB270        0x809CB270u /* eb3_cb270 (a function pointer) */
#define FN_EBB_CE7C0        0x809CE7C0u /* ebb_ce7c0 (a function pointer) */
#define FN_EBB_CE8A0        0x809CE8A0u /* ebb_ce8a0 (a function pointer) */
#define FN_EBB_CE930        0x809CE930u /* ebb_ce930 (a function pointer) */
#define FN_EBB_CFB30        0x809CFB30u /* ebb_cfb30 (a function pointer) */
#define FN_EBB_CFBE0        0x809CFBE0u /* ebb_cfbe0 (a function pointer) */
#define FN_EBB_STATEIFEA28_DTOR 0x809CFAC0u /* ebb_stateIfEA28_dtor (a function pointer) */
#define FN_EBB_STATEIFEA34_DTOR 0x809CFB80u /* ebb_stateIfEA34_dtor (a function pointer) */
#define FN_EBHP_C3EA0       0x809C3EA0u /* ebhp_c3ea0 (a function pointer) */
#define FN_EBHP_C3EC0       0x809C3EC0u /* ebhp_c3ec0 (a function pointer) */
#define F_0                 0x80ACE304u /* 0f */
#define F_0_00390625        0x80ACE384u /* 0.00390625f */
#define F_0_00390625_E3D0   0x80ACE3D0u /* 0.00390625f */
#define F_0_00390625_E444   0x80ACE444u /* 0.00390625f */
#define F_0_05              0x80ACE3F8u /* 0.05f */
#define F_0_E3DC            0x80ACE3DCu /* 0f */
#define F_0_E478            0x80ACE478u /* 0f */
#define F_0_E4AC            0x80ACE4ACu /* 0f */
#define F_0_E53C            0x80ACE53Cu /* 0f */
#define F_0_E61C            0x80ACE61Cu /* 0f */
#define F_0_E7E0            0x80ACE7E0u /* 0f */
#define F_0_E858            0x80ACE858u /* 0f */
#define F_1                 0x80ACE2FCu /* 1f */
#define F_12                0x80ACE360u /* 12f */
#define F_12_E3F4           0x80ACE3F4u /* 12f */
#define F_1500              0x80ACE720u /* 1500f */
#define F_16                0x80ACE2F8u /* 16f */
#define F_16_E3C4           0x80ACE3C4u /* 16f */
#define F_16_E438           0x80ACE438u /* 16f */
#define F_16_E4C4           0x80ACE4C4u /* 16f */
#define F_16_E518           0x80ACE518u /* 16f */
#define F_16_E7DC           0x80ACE7DCu /* 16f */
#define F_1_1108            0x80AD1108u /* 1f */
#define F_1_E3E8            0x80ACE3E8u /* 1f */
#define F_1_E464            0x80ACE464u /* 1f */
#define F_1_E490            0x80ACE490u /* 1f */
#define F_1_E51C            0x80ACE51Cu /* 1f */
#define F_1_E618            0x80ACE618u /* 1f */
#define F_1_E85C            0x80ACE85Cu /* 1f */
#define F_2                 0x80ACE684u /* 2f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_2_E7D8            0x80ACE7D8u /* 2f */
#define F_3                 0x80AD1120u /* 3f */
#define F_32                0x80ACE388u /* 32f */
#define F_3_9               0x8042C2D4u /* 3.9f */
#define F_3_E818            0x80ACE818u /* 3f */
#define F_4                 0x80ACE800u /* 4f */
#define F_5500              0x80ACE47Cu /* 5500f */
#define F_8                 0x80ACE2F4u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_8_E3BC            0x80ACE3BCu /* 8f */
#define F_8_E3E4            0x80ACE3E4u /* 8f */
#define F_8_E43C            0x80ACE43Cu /* 8f */
#define F_8_E49C            0x80ACE49Cu /* 8f */
#define F_8_E4C8            0x80ACE4C8u /* 8f */
#define F_8_E504            0x80ACE504u /* 8f */
#define F_8_E52C            0x80ACE52Cu /* 8f */
#define F_M0_1875           0x80AD1110u /* -0.1875f */
#define F_M0_24375          0x8042C2D0u /* -0.24375f */
#define F_M4                0x8042C2D8u /* -4f */
#define F_M8                0x80AD110Cu /* -8f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define OBJ_INIT_G          0x8042CF84u /* (the static init's constant, as gm_py_demo.c names it) */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */

/* 0x809BEDC0: the profile's build (EN_BLOCK): new daEnBlock_c, its constructor inlined (the vtable 0x80ADB11C) */
static void eb_build(GM_CTX) {
    I2_FN(0x809BEDC0u);
    R(3) = 2088;
    BL(0x809BEDD8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809BEDE8u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809BEDFCu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1688;
        R(4) = EB_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809BEE10u, __ct__12TileRendererFv_800145B0);
        R(0) = 0;
        gm_set_u32(R(31) + 1724, R(0));
        R(3) = R(31) + 1732;
        gm_set_u32(R(31) + 1728, R(0));
        BL(0x809BEE24u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x809BEE40: daEnBlock_c::create (vtable 0x80ADB11C + 0x8) */
static void eb_create(GM_CTX) {
    I2_FN(0x809BEE40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, EB_RO_E290);
    NV_R(30, R(3));
    NV_R(29, gm_u32(DBG_C_M_BG_P));
    R(3) = gm_u32(R(3) + 1724);
    if (CMPU(R(29), R(3)) != 0) {
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 1724;
            BL(0x809BEE9Cu, hle_fn_80161800);
        }
        if (CMPS(R(29), 0) != 0) {
            { uint32_t a_ = R(29); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(29) + 100;
            R(4) = R(30) + 1724;
            BL(0x809BEEBCu, hle_fn_80161750);
        }
    }
    R(3) = gm_u32(R(30) + 1724);
    R(4) = 0;
    BL(0x809BEEC8u, hle_getTileRendererList__7dBgGm_cFi);
    R(4) = R(30) + 1688;
    BL(0x809BEED0u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
    NV_R(28, gm_u32(R(30) + FB_PARAM));
    R(3) = R(31) + 8;
    LFS(2, R(30) + AC_POS_X);
    NV_R(29, 8);
    LFS(1, R(30) + AC_POS_Y);
    R(11) = R(28) & 0x1Fu;
    LFS(0, R(30) + AC_POS_Z);
    R(10) = rotl32(R(28), 27) & 0x7u;
    LFS(5, R(3) + 4);
    R(9) = rotl32(R(28), 24) & 0x3u;
    LFS(6, R(31) + 8);
    R(8) = rotl32(R(28), 1) & 0x1u;
    LFS(3, R(3) + 12);
    R(7) = R(28) & 0x8000u;
    LFS(4, R(3) + 8);
    R(6) = rotl32(R(28), 14) & 0x3u;
    R(5) = rotl32(R(28), 8) & 0x3u;
    R(0) = 1;
    st16(base, (R(30) + 868), R(29));
    R(3) = 0x80430000u;
    R(4) = 0;
    STFS(R(30) + 2016, 2);
    STFS(R(30) + 2020, 1);
    STFS(R(30) + 2024, 0);
    gm_set_u32(R(30) + 2048, R(11));
    gm_set_u32(R(30) + 2052, R(10));
    gm_set_u32(R(30) + 2056, R(9));
    gm_set_u8(R(30) + 840, (uint8_t)R(8));
    gm_set_u32(R(30) + 2044, R(7));
    gm_set_u8(R(30) + 2084, (uint8_t)R(6));
    gm_set_u8(R(30) + 1638, (uint8_t)R(5));
    STFS(R(30) + 800, 6);
    STFS(R(30) + 804, 5);
    STFS(R(30) + 792, 4);
    STFS(R(30) + 796, 3);
    gm_set_u32(R(30) + 308, R(0));
    R(3) = gm_u32(R(3) - 24576);
    BL(0x809BEF68u, fn_800D87B0);
    R(0) = rotl32(R(28), 9) & 0x1u;
    CR0(ctx, R(0));
    gm_set_u8(R(30) + 2080, (uint8_t)R(3));
    R(0) = rotl32(R(28), 16) & 0x3u;
    gm_set_u8(R(30) + 2083, (uint8_t)R(0));
    gm_set_u8(R(30) + 909, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(30) + 2052, R(29));
    }
    R(3) = gm_u8(R(30) + 2083);
    BL(0x809BEF8Cu, hle_getPlayer__9daPyMng_cFi);
    LFS(2, R(3) + 172);
    R(0) = 1;
    LFS(1, R(30) + AC_POS_X);
    LFS(0, R(31) + 100);
    FS(1, F(2) - F(1));
    gm_set_u8(R(30) + 2077, (uint8_t)R(0));
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = 0;
        gm_set_u8(R(30) + 2077, (uint8_t)R(0));
    }
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(6) = R(31) + 36;
    R(5) = 0;
    R(7) = 0;
    BL(0x809BEFD0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u32(R(30) + 2052);
    R(4) = R(31) + 80;
    LFS(0, R(30) + AC_POS_Y);
    R(3) = R(30) + 1688;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = gm_u8(R(30) + 2083);
    R(0) = ld16(base, (R(4) + R(0)));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    LFS(1, R(30) + AC_POS_X);
    R(4) = 0;
    gm_set_u8(R(30) + 644, (uint8_t)R(5));
    st16(base, (R(30) + 1696), R(0));
    STFS(R(30) + 1700, 1);
    STFS(R(30) + 1704, 0);
    BL(0x809BF00Cu, fn_80014660);
    LFS(1, R(30) + AC_POS_Y);
    NV_R(29, 0);
    LFS(0, R(31) + 104);
    R(0) = 2;
    LFS(2, R(30) + AC_POS_X);
    R(3) = R(30);
    FS(1, F(1) - F(0));
    LFS(0, R(31) + 100);
    gm_set_u8(R(30) + 2079, (uint8_t)R(0));
    FS(0, F(2) + F(0));
    STFS(R(30) + AC_POS_Y, 1);
    STFS(R(30) + AC_POS_X, 0);
    STFS(R(30) + 1584, 1);
    st16(base, (R(30) + 2070), R(29));
    st16(base, (R(30) + 2060), R(29));
    st16(base, (R(30) + 2066), R(29));
    gm_set_u8(R(30) + 2076, (uint8_t)R(29));
    BL(0x809BF054u, hle_blockInit__15daEnBlockMain_cFf);
    R(3) = gm_u32(R(30) + 2048);
    R(0) = 1;
    gm_set_u8(R(30) + 1663, (uint8_t)R(0));
    cr_cmp_u(ctx, 0, R(3), 0x2u);
    gm_set_u8(R(30) + 2082, (uint8_t)R(29));
    gm_set_u32(R(30) + 1608, R(29));
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(3), 0x4u) != 0) skip_1 = 1;
    }
    int skip_2 = 0;
    if (!skip_1) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x809BF084u, hle_fn_3_1C800);
        R(0) = gm_u32(R(30) + 2048);
        R(3) = 1;
        gm_set_u8(R(30) + 2082, (uint8_t)R(3));
        if (CMPU(R(0), 0x2u) == 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            R(0) = 8;
            st16(base, (R(30) + 1280), R(0));
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        if (CMPU(R(3), 0x1Au) == 0) {
            R(3) = 5;
            R(0) = 15;
            st16(base, (R(30) + 2060), R(3));
            gm_set_u32(R(30) + 2048, R(0));
            skip_2 = 1;
        }
        if (!skip_2) {
            if (CMPU(R(3), 0x15u) == 0) {
                R(0) = gm_u8(R(30) + 2083);
                R(3) = R(30);
                R(4) = (int8_t)R(0);
                BL(0x809BF0D8u, hle_fn_80022180);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x809BF0ECu, hle_fn_3_1C800);
                } else {
                    R(0) = 8;
                    gm_set_u32(R(30) + 2048, R(0));
                }
            }
        }
    }
    R(0) = gm_u32(R(30) + 2048);
    R(3) = R(31) + 48;
    R(4) = 0;
    R(0) = gm_u8(R(3) + R(0));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(30) + 2084);
        if (CMPU(R(0), 0x3u) == 0) {
            R(4) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int skip_3 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(30);
        R(3) = R(30) + 492;
        R(5) = R(31) + 24;
        R(6) = 0;
        R(7) = 0;
        BL(0x809BF140u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = DAENBLOCKMAIN_C_STATEID_DOWNMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809BF15Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        skip_3 = 1;
    }
    if (!skip_3) {
        R(0) = gm_u32(R(30) + 2056);
        if (CMPU(R(0), 0x1u) == 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB_SID_EGGMOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x809BF188u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_3 = 1;
        }
        if (!skip_3) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x809BF1A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = gm_u8(R(30) + 2084);
    LFS(0, R(31) + 108);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(30) + 1673, (uint8_t)R(0));
        gm_set_u8(R(30) + 1674, (uint8_t)R(0));
    }
    LFS(6, R(30) + AC_SCALE_X);
    LFS(5, R(30) + AC_SCALE_Y);
    LFS(4, R(30) + AC_SCALE_Z);
    R(10) = D_80020D60;
    LFS(3, R(31) + 112);
    R(9) = D_80020EA0;
    LFS(2, R(31) + 104);
    R(0) = 0;
    LFS(1, R(31) + 100);
    R(4) = R(30);
    LFS(0, R(31) + 116);
    R(3) = R(30) + 1732;
    STFS(R(30) + 2004, 6);
    R(5) = R(30) + 1960;
    R(7) = gm_u8(R(30) + 911);
    R(8) = R(30) + 2004;
    STFS(R(30) + 2008, 5);
    R(6) = 3;
    STFS(R(30) + 2012, 4);
    gm_set_u32(R(30) + 1976, R(10));
    gm_set_u32(R(30) + 1980, R(9));
    gm_set_u32(R(30) + 1984, R(0));
    STFS(R(30) + 1960, 3);
    STFS(R(30) + 1964, 2);
    STFS(R(30) + 1968, 1);
    STFS(R(30) + 1972, 0);
    BL(0x809BF244u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = 3;
    R(6) = DAENBLOCKMAIN_C_PHYSICSCALLBACK1;
    R(5) = DAENBLOCKMAIN_C_PHYSICSCALLBACK2;
    R(4) = DAENBLOCKMAIN_C_PHYSICSCALLBACK3;
    R(0) = 608;
    gm_set_u8(R(30) + 1953, (uint8_t)R(3));
    R(3) = R(30) + 1732;
    gm_set_u32(R(30) + 1940, R(0));
    gm_set_u32(R(30) + 1808, R(6));
    gm_set_u32(R(30) + 1812, R(5));
    gm_set_u32(R(30) + 1816, R(4));
    BL(0x809BF280u, hle_entry__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809BF2B0: daEnBlock_c::execute (vtable 0x80ADB11C + 0x20) */
static void eb_execute(GM_CTX) {
    I2_FN(0x809BF2B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1948);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(3) + 909);
        R(3) = (int8_t)R(3);
        BL(0x809BF2DCu, hle_getPlayer__9daPyMng_cFi);
        R(0) = gm_u32(R(3) + 4240);
        R(0) = (int8_t)R(0);
        if (CMPS(R(0), 3) == 0) {
            LFS(1, R(31) + 2020);
            R(3) = 0x80430000u;
            LFS(0, R(31) + 2016);
            R(6) = 0;
            FU(1) = FU(1) ^ 0x8000000000000000ull;
            R(3) = gm_u32(R(3) - 25136);
            FU(0) = fctiw_bits(F(0), 1);
            R(7) = 0;
            FU(1) = fctiw_bits(F(1), 1);
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
            R(0) = gm_u32(sp + 20);
            R(5) = gm_u32(sp + 12);
            R(4) = R(0) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x809BF32Cu, hle_placeTile__8BgGmBaseFUsUsii);
        }
        R(3) = R(31);
        BL(0x809BF334u, hle_Delete__7fBase_cFv);
        R(3) = 1;
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809BF34Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1732;
    BL(0x809BF354u, hle_calc__9dBg_ctr_cFv);
    R(3) = ld16(base, (R(31) + 1632));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(31) + 1632), R(0));
    }
    R(0) = -1;
    R(3) = 0;
    gm_set_u8(R(31) + 1664, (uint8_t)R(3));
    R(3) = R(31);
    gm_set_u8(R(31) + 1640, (uint8_t)R(0));
    gm_set_u8(R(31) + 1644, (uint8_t)R(0));
    gm_set_u8(R(31) + 1641, (uint8_t)R(0));
    gm_set_u8(R(31) + 1645, (uint8_t)R(0));
    gm_set_u8(R(31) + 1642, (uint8_t)R(0));
    gm_set_u8(R(31) + 1646, (uint8_t)R(0));
    gm_set_u8(R(31) + 1643, (uint8_t)R(0));
    gm_set_u8(R(31) + 1647, (uint8_t)R(0));
    BL(0x809BF39Cu, hle_fn_3_1CBF0);
    R(3) = R(31);
    BL(0x809BF3A4u, hle_fn_3_1CC80);
    R(3) = 0x80AD0000u;
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, F_16);
    R(4) = 0x80AD0000u;
    LFS(2, R(31) + AC_POS_X);
    R(3) = R(31) + 1688;
    FS(0, F(1) + F(0));
    LFS(1, F_8);
    FS(1, F(2) - F(1));
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809BF3D0u, fn_800146A0);
    LFS(1, R(31) + AC_SCALE_X);
    R(3) = R(31) + 1688;
    BL(0x809BF3DCu, setVars__12TileRendererFf_800146D0);
    R(3) = 1;
}

/* 0x809BF400: daEnBlock_c::draw (vtable 0x80ADB11C + 0x2C) */
static void eb_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809BF410: daEnBlock_c::doDelete (vtable 0x80ADB11C + 0x14) */
static void eb_doDelete(GM_CTX) {
    I2_FN(0x809BF410u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x809BF43Cu, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x809BF444u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1732;
    BL(0x809BF44Cu, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809BF470: not read further (by use): no calls */
static void eb_bf470(GM_CTX) {
    R(4) = EB_RO_E2C0;
    R(3) = gm_u8(R(4) + R(3));
}

/* 0x809BF480: not read further (by use): calls eb_bf850, getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, fn_80021600, fn_800214F0; fields + 236, + 1280, + 1638, + 1644, + 1645, + 1646, + 1647, + 1664 */
static void eb_bf480(GM_CTX) {
    I2_FN(0x809BF480u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 1664);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = ld16(base, (R(3) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(3) + 2048);
            if (CMPU(R(0), 0x4u) == 0) {
                R(0) = ld16(base, (R(3) + 2066));
                if (CMPS(R(0), 0) == 0) {
                    R(4) = gm_u8(R(3) + 1644);
                    NV_R(30, 0);
                    R(0) = (int8_t)R(4);
                    if (CMPS(R(0), -1) != 0) {
                        NV_R(30, R(4));
                    }
                    R(4) = gm_u8(R(3) + 1645);
                    R(0) = (int8_t)R(4);
                    if (CMPS(R(0), -1) != 0) {
                        NV_R(30, R(4));
                    }
                    R(4) = gm_u8(R(3) + 1646);
                    R(0) = (int8_t)R(4);
                    if (CMPS(R(0), -1) != 0) {
                        NV_R(30, R(4));
                    }
                    R(4) = gm_u8(R(3) + 1647);
                    R(0) = (int8_t)R(4);
                    if (CMPS(R(0), -1) != 0) {
                        NV_R(30, R(4));
                    }
                    R(4) = (int8_t)R(30);
                    R(3) = R(29);
                    R(4) = R(4) & 0xFFFFu;
                    BL(0x809BF530u, hle_fn_3_1CA80);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = (int8_t)R(30);
                        BL(0x809BF540u, getRemotePlayer__6dAudioFi_80069530);
                        R(4) = 0x80430000u;
                        NV_R(31, R(3));
                        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                        R(3) = sp + 8;
                        R(4) = R(29) + AC_POS_X;
                        BL(0x809BF558u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(30);
                        R(6) = R(31);
                        R(5) = sp + 8;
                        R(4) = 567;
                        BL(0x809BF56Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                        R(3) = 0x80AD0000u;
                        R(0) = 8;
                        LFS(1, R(29) + AC_SPEED_Y);
                        LFS(0, F_0);
                        st16(base, (R(29) + 1280), R(0));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            FU(0) = FU(1) ^ 0x8000000000000000ull;
                            STFS(R(29) + AC_SPEED_Y, 0);
                        }
                    }
                }
            }
        }
    }
    R(0) = gm_u8(R(29) + 1638);
    if (CMPU(R(0), 0x2u) == 0) {
        R(3) = R(29);
        BL(0x809BF5A4u, hle_fn_80021600);
    } else {
        R(3) = R(29);
        BL(0x809BF5B0u, hle_fn_800214F0);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 0;
}

/* 0x809BF5D0: not read further (by use): calls fn_80022180, fn_80022390, fn_800221E0, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, fn_80022490; fields + 911, + 1608, + 2048, + 2052, + 2076, + 2083, + 2084 */
static void eb_bf5d0(GM_CTX) {
    I2_FN(0x809BF5D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u32(R(3) + 1608);
    NV_R(31, R(3));
    NV_R(25, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(29, EB_RO_E290);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        R(11) = sp + 64;
        return;
    }
    R(6) = gm_u32(R(3) + 4);
    R(5) = 0xF1000000u;
    LFS(0, R(3) + 180);
    R(0) = R(5) - 129;
    LFS(1, R(3) + 176);
    NV_R(28, R(6) & R(0));
    LFS(2, R(3) + 172);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(0) = gm_u32(R(3) + 2048);
    if (CMPU(R(0), 0x15u) == 0) {
        if (CMPS(R(4), 1) == 0) {
            R(0) = gm_u8(R(3) + 2083);
            R(4) = (int8_t)R(0);
            BL(0x809BF650u, hle_fn_80022180);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0;
                R(11) = sp + 64;
                return;
            }
        }
    }
    R(0) = gm_u32(R(31) + 2048);
    NV_R(27, 0);
    if (CMPU(R(0), 0x1Eu) <= 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = EB_DATA_B014;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x809BF688u: {
            NV_R(27, 1);
        }
        case 0x809BF68Cu: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = R(31);
    BL(0x809BF694u, hle_fn_80022390);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 2052);
        if (CMPS(R(0), 0) == 0) {
            if (CMPS(R(27), 0) == 0) {
                R(3) = R(31);
                R(4) = R(28) & 0x1Fu;
                BL(0x809BF6C0u, hle_fn_800221E0);
                R(0) = gm_u8(R(31) + 2084);
                if (CMPU(R(0), 0x3u) != 0) {
                    LFS(1, sp + 12);
                    NV_R(27, 0xB000000u);
                    LFS(0, R(29) + 104);
                    FS(0, F(1) + F(0));
                    STFS(sp + 12, 0);
                } else {
                    LFS(1, sp + 12);
                    NV_R(27, 0xC000000u);
                    LFS(0, R(29) + 100);
                    FS(0, F(1) - F(0));
                    STFS(sp + 12, 0);
                }
                NV_R(26, R(30) + 1);
                NV_R(30, R(29) + 144);
                NV_R(28, R(31));
                NV_R(29, R(29) + 128);
                NV_R(25, 0);
                for (;;) {
                    if (CMPS(R(25), R(26)) >= 0) break;
                    GM_LOOP();
                    R(8) = gm_u32(R(28) + 1616);
                    R(5) = sp + 8;
                    R(4) = gm_u32(R(30) + 0);
                    R(3) = 60;
                    R(0) = gm_u32(R(29) + 0);
                    R(6) = 0;
                    R(8) = R(8) | R(4);
                    R(7) = gm_u8(R(31) + 911);
                    R(8) = R(8) | R(0);
                    R(4) = R(8) | R(27);
                    BL(0x809BF73Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                    R(0) = gm_u8(R(31) + 2083);
                    R(3) = R(31);
                    R(5) = gm_u32(R(28) + 1616);
                    R(4) = sp + 8;
                    R(6) = (int8_t)R(0);
                    R(7) = 1;
                    R(8) = 0;
                    BL(0x809BF75Cu, hle_fn_80022490);
                    NV_R(28, R(28) + 4);
                    NV_R(30, R(30) + 4);
                    NV_R(29, R(29) + 4);
                    NV_R(25, R(25) + 1);
                }
                R(0) = 1;
                gm_set_u32(R(31) + 1608, R(0));
                R(3) = 1;
                R(11) = sp + 64;
                return;
            }
        }
    }
    R(0) = gm_u32(R(31) + 2048);
    if (CMPU(R(0), 0x15u) == 0) {
        if (CMPS(R(25), 0) == 0) {
            R(0) = gm_u8(R(31) + 2083);
            R(3) = R(31);
            R(4) = (int8_t)R(0);
            BL(0x809BF7A4u, hle_fn_80022180);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, sp + 12);
                LFS(0, R(29) + 100);
                FS(0, F(1) - F(0));
                STFS(sp + 12, 0);
            }
        }
    }
    R(0) = gm_u8(R(31) + 2076);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80030000u;
        R(5) = sp + 8;
        R(0) = R(3) + 31;
        R(6) = 0;
        R(0) = R(28) & R(0);
        R(3) = 60;
        R(4) = R(0) | 0x3000000u;
        R(7) = 0;
        BL(0x809BF7ECu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    } else {
        R(4) = R(28);
        R(5) = sp + 8;
        R(3) = 60;
        R(6) = 0;
        R(7) = 0;
        BL(0x809BF808u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    }
    R(0) = gm_u8(R(31) + 2083);
    R(3) = 1;
    gm_set_u32(R(31) + 1608, R(3));
    R(3) = R(31);
    R(5) = gm_u32(R(31) + 2048);
    R(4) = sp + 8;
    R(6) = (int8_t)R(0);
    R(7) = 0;
    R(8) = 0;
    BL(0x809BF830u, hle_fn_80022490);
    R(3) = 1;
    R(11) = sp + 64;
}

/* 0x809BF850: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 4, + 172, + 176, + 180 */
static void eb_bf850(GM_CTX) {
    I2_FN(0x809BF850u);
    gptr sp = gm_frame_sp;
    R(4) = rotl32(R(4), 16) & 0xFFFF0000u;
    R(6) = 0;
    R(5) = sp + 8;
    R(7) = 0;
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(0, R(3) + AC_POS_Z);
    R(0) = R(0) & 0xFFFCFFFFu;
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(4) = R(4) | R(0);
    STFS(sp + 8, 2);
    R(3) = 60;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x809BF898u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(3) = 0;
}

/* 0x809BF8B0: probably a sound at a position (startSound / holdSound); calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 2084 (by use) */
static void eb_playSound_f8b0(GM_CTX) {
    I2_FN(0x809BF8B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB_RO_E290);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(4) = gm_u8(R(3) + 2084);
    R(0) = R(4) - 2;
    R(4) = R(0) & 0xFFu;
    R(0) = (int8_t)R(4);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 1;
        gm_set_u8(R(3) + 2084, (uint8_t)R(0));
    }
    NV_R(30, rotl32(R(4), 2) & 0x3FCu);
    R(5) = R(31) + 160;
    LFS(0, R(5) + R(30));
    R(4) = 0x80AE0000u;
    LFS(1, R(3) + 176);
    R(5) = sp + 16;
    LFS(2, R(3) + 172);
    R(3) = R(4) - 20336;
    FS(1, F(1) + F(0));
    LFS(0, R(31) + 176);
    STFS(sp + 16, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x809BF944u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(31) + 168;
    LFS(0, R(31) + 180);
    LFS(1, R(3) + R(30));
    R(5) = 0x80430000u;
    LFS(2, sp + 32);
    R(3) = sp + 8;
    STFS(sp + 36, 0);
    R(4) = sp + 28;
    FS(0, F(2) + F(1));
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    STFS(sp + 32, 0);
    BL(0x809BF974u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 662;
    R(6) = 0;
    BL(0x809BF988u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(5) = sp + 28;
    R(3) = 497;
    R(4) = 0x10000000u;
    R(6) = 0;
    R(7) = 0;
    BL(0x809BF9A0u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x809BF9C0: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, fn_3_40E40; fields + 0, + 2016, + 2020, + 2024, + 2060 */
static void eb_bf9c0(GM_CTX) {
    I2_FN(0x809BF9C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 2060));
    if (CMPS(R(4), 0) != 0) {
        LFS(0, R(3) + 2024);
        R(0) = R(4) - 1;
        LFS(1, R(3) + 2020);
        R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
        LFS(2, R(3) + 2016);
        R(4) = R(0) | 0x7u;
        STFS(sp + 8, 2);
        R(5) = sp + 8;
        R(3) = 401;
        R(6) = 0;
        STFS(sp + 12, 1);
        R(7) = 0;
        STFS(sp + 16, 0);
        BL(0x809BFA18u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(31) + 0);
            BL(0x809BFA28u, hle_fn_3_40E40);
        }
        R(3) = ld16(base, (R(31) + 2060));
        R(0) = R(3) - 1;
        st16(base, (R(31) + 2060), R(0));
    }
}

/* 0x809BFA50: not read further (by use): calls eb_bf5d0; fields + 1632, + 2048, + 2060, + 2082 */
static void eb_bfa50(GM_CTX) {
    I2_FN(0x809BFA50u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2048);
    if (CMPU(R(0), 0x2u) == 0) {
        R(0) = ld16(base, (R(3) + 2060));
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 2082);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 0x80430000u;
                R(0) = gm_u32(DAPYMNG_C_MNUM);
                if (CMPS(R(0), 1) != 0) {
                    R(0) = ld16(base, (R(3) + 1632));
                    if (CMPS(R(0), 0) == 0) {
                        R(4) = 0;
                        BL(0x809BFAACu, hle_fn_3_1C800);
                        R(0) = 1;
                        gm_set_u8(R(31) + 2082, (uint8_t)R(0));
                    }
                }
            }
        }
    }
}

/* 0x809BFAD0: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 2084 */
static void eb_bfad0(GM_CTX) {
    I2_FN(0x809BFAD0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    R(3) = gm_u8(R(3) + 2084);
    STFS(sp + 8, 2);
    R(0) = R(3) - 2;
    R(5) = R(0) & 0xFFu;
    STFS(sp + 12, 1);
    R(0) = (int8_t)R(5);
    CR0(ctx, R(0));
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 0)) {
        R(5) = 1;
    }
    R(0) = rotl32(R(5), 2) & 0x3FCu;
    LFS(3, sp + 12);
    R(3) = EB_RO_E348;
    R(4) = EB_RO_E350;
    LFS(2, R(3) + R(0));
    R(5) = sp + 20;
    LFS(0, R(4) + R(0));
    R(3) = 176;
    LFS(1, sp + 24);
    FS(2, F(3) + F(2));
    R(4) = 0;
    R(6) = 0;
    FS(0, F(1) + F(0));
    STFS(sp + 12, 2);
    R(7) = 0;
    STFS(sp + 24, 0);
    BL(0x809BFB64u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x809BFB80: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 4, + 172, + 176, + 180, + 840 */
static void eb_bfb80(GM_CTX) {
    I2_FN(0x809BFB80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0x81000000u;
    R(0) = R(5) - 129;
    LFS(0, F_12);
    R(6) = gm_u32(R(3) + FB_PARAM);
    R(8) = EB_RO_E358;
    LFS(2, R(3) + AC_POS_Y);
    R(5) = sp + 8;
    LFS(1, R(3) + AC_POS_Z);
    R(0) = R(6) & R(0);
    LFS(3, R(3) + AC_POS_X);
    R(4) = R(0) | 0x4000000u;
    STFS(sp + 8, 3);
    FS(0, F(2) + F(0));
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    R(0) = gm_u8(R(3) + 840);
    R(3) = 60;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(sp + 12, 0);
    LFS(0, R(8) + R(0));
    FS(0, F(3) + F(0));
    STFS(sp + 8, 0);
    BL(0x809BFBF8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x809BFC10: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 840 */
static void eb_bfc10(GM_CTX) {
    I2_FN(0x809BFC10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(8) = EB_RO_E368;
    LFS(0, F_12);
    R(5) = sp + 8;
    LFS(2, R(3) + AC_POS_Y);
    R(6) = 0;
    LFS(1, R(3) + AC_POS_Z);
    R(7) = 0;
    LFS(3, R(3) + AC_POS_X);
    FS(0, F(2) + F(0));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    R(0) = gm_u8(R(3) + 840);
    R(3) = 401;
    R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(sp + 12, 0);
    LFS(1, R(8) + R(4));
    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(4) = R(0) | 0xAu;
    FS(0, F(3) + F(1));
    STFS(sp + 8, 0);
    BL(0x809BFC7Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x809BFC90: not read further (by use): no calls; fields + 2048, + 2052 */
static void eb_bfc90(GM_CTX) {
    R(0) = gm_u32(R(3) + 2052);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u32(R(3) + 2048);
        if (CMPU(R(0), 0x4u) == 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x809BFCC0: not read further (by use): calls fn_800D87B0, placeTile__8BgGmBaseFUsUsii; fields + 172, + 176, + 2044, + 2048, + 2052, + 2080 */
static void eb_bfcc0(GM_CTX) {
    I2_FN(0x809BFCC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB_RO_E290);
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(3) + 2052));
    if (CMPU(R(29), 0x1u) == 0) {
        R(0) = gm_u32(R(3) + 2048);
        if (CMPU(R(0), 0xFu) == 0) {
            R(3) = 0x80430000u;
            R(4) = 0;
            NV_R(30, gm_u32(D_8042A000));
            R(3) = R(30);
            BL(0x809BFD14u, fn_800D87B0);
            R(0) = gm_u8(R(28) + 2080);
            if (CMPU(R(0), R(3)) != 0) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x809BFD2Cu, fn_800D87B0);
                if (CMPS(R(3), 0) == 0) {
                    NV_R(29, 7);
                }
            }
        }
        R(0) = gm_u32(R(28) + 2048);
        cr_cmp_u(ctx, 0, R(0), 0x4u);
        int skip_4 = 0;
        if (CR_BIT(ctx, 2)) {
            R(0) = 15;
            gm_set_u32(R(28) + 2048, R(0));
            NV_R(29, 6);
            skip_4 = 1;
        }
        if (!skip_4) {
            if (CMPU(R(0), 0x2u) == 0) {
                R(0) = 15;
                gm_set_u32(R(28) + 2048, R(0));
                NV_R(29, 0);
                skip_4 = 1;
            }
            if (!skip_4) {
                if (CMPU(R(0), 0xFu) != 0) {
                    NV_R(29, 0);
                }
            }
        }
        R(0) = gm_u32(R(28) + 2044);
        if (CMPS(R(0), 0) != 0) {
            NV_R(29, 0);
        }
    }
    R(0) = gm_u32(R(28) + 2052);
    if (CMPU(R(0), 0x8u) == 0) {
        NV_R(29, 0);
    }
    LFS(2, R(31) + 104);
    R(3) = 0x80430000u;
    LFS(0, R(28) + AC_POS_Y);
    R(0) = rotl32(R(29), 1) & 0xFFFFFFFEu;
    R(4) = R(31) + 224;
    LFS(1, R(28) + AC_POS_X);
    FS(2, F(2) + F(0));
    LFS(0, R(31) + 100);
    R(7) = ld16(base, (R(4) + R(0)));
    R(6) = 0;
    FS(0, F(1) - F(0));
    R(3) = gm_u32(R(3) - 25136);
    FU(1) = FU(2) ^ 0x8000000000000000ull;
    FU(0) = fctiw_bits(F(0), 1);
    FU(1) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 20);
    R(5) = gm_u32(sp + 12);
    R(4) = R(0) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    BL(0x809BFDF0u, hle_placeTile__8BgGmBaseFUsUsii);
}

/* 0x809BFE10: not read further (by use): calls fn_80022390, fn_80021BD0, fn_80021C80, fn_80021EA0, fn_80021F50, eb_bfad0 ..; fields + 4, + 2048, + 2052 */
static void eb_bfe10(GM_CTX) {
    I2_FN(0x809BFE10u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2048);
    if (CMPU(R(0), 0xFu) == 0) {
        return;
    }
    cr_cmp_u(ctx, 0, R(0), 0x1Eu);
    NV_R(31, 0);
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = EB_DATA_B0A0;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x809BFE5Cu: {
            NV_R(31, 1);
            break;
        }
        case 0x809BFE64u: {
            NV_R(31, 1);
            BL(0x809BFE6Cu, hle_fn_80022390);
            R(0) = R(3) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            int skip_5 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 2052);
                if (CMPU(R(0), 0x1u) != 0) skip_5 = 1;
            }
            if (!skip_5) {
                R(0) = gm_u32(R(30) + FB_PARAM);
                R(3) = R(30);
                R(4) = rotl32(R(0), 14) & 0x3u;
                BL(0x809BFE94u, hle_fn_80021BD0);
                break;
            }
            R(0) = gm_u32(R(30) + FB_PARAM);
            R(3) = R(30);
            R(4) = rotl32(R(0), 14) & 0x3u;
            BL(0x809BFEA8u, hle_fn_80021C80);
            break;
        }
        case 0x809BFEACu: {
            NV_R(31, 1);
            BL(0x809BFEB4u, hle_fn_80022390);
            R(0) = R(3) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            int skip_6 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 2052);
                if (CMPU(R(0), 0x1u) != 0) skip_6 = 1;
            }
            if (!skip_6) {
                R(0) = gm_u32(R(30) + FB_PARAM);
                R(3) = R(30);
                R(4) = rotl32(R(0), 14) & 0x3u;
                BL(0x809BFEDCu, hle_fn_80021EA0);
                break;
            }
            R(0) = gm_u32(R(30) + FB_PARAM);
            R(3) = R(30);
            R(4) = rotl32(R(0), 14) & 0x3u;
            BL(0x809BFEF0u, hle_fn_80021F50);
            break;
        }
        case 0x809BFEF4u: {
            BL(0x809BFEF8u, hle_fn_3_1CD00);
            NV_R(31, 1);
            break;
        }
        case 0x809BFF00u: {
            BL(0x809BFF04u, hle_fn_3_1CAE0);
            NV_R(31, 1);
            break;
        }
        case 0x809BFF0Cu: {
            R(5) = gm_u8(R(3) + 2084);
            R(4) = 0;
            BL(0x809BFF18u, hle_fn_80021A20);
            NV_R(31, 1);
            break;
        }
        case 0x809BFF20u: {
            NV_R(31, 1);
            break;
        }
        case 0x809BFF28u: {
            LFS(0, R(3) + 180);
            NV_R(31, 1);
            LFS(1, R(3) + 176);
            LFS(2, R(3) + 172);
            STFS(sp + 16, 2);
            STFS(sp + 20, 1);
            STFS(sp + 24, 0);
            R(0) = gm_u8(R(3) + 2076);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int skip_7 = 0;
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 2084);
                if (CMPU(R(0), 0x2u) != 0) skip_7 = 1;
            }
            if (!skip_7) {
                R(5) = 0x80AD0000u;
                R(3) = 0x80430000u;
                LFS(0, F_16);
                R(4) = sp + 16;
                LFS(1, sp + 20);
                R(5) = 5;
                R(3) = gm_u32(R(3) - 25280);
                R(6) = 0;
                FS(0, F(1) + F(0));
                STFS(sp + 20, 0);
                BL(0x809BFF88u, fn_80066740);
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(30) + AC_POS_X;
                BL(0x809BFF9Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(29);
                R(5) = sp + 8;
                R(4) = 568;
                R(6) = 0;
                BL(0x809BFFB0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                break;
            }
            R(4) = 0x80AD0000u;
            R(3) = 0x80430000u;
            LFS(0, F_8);
            R(4) = sp + 16;
            R(3) = gm_u32(R(3) - 25280);
            R(5) = 5;
            FS(0, F(1) - F(0));
            R(6) = 0;
            STFS(sp + 20, 0);
            BL(0x809BFFDCu, fn_800667B0);
        }
        case 0x809BFFDCu: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = R(30);
        R(4) = 1;
        BL(0x809BFFF0u, hle_fn_3_1C800);
    }
}

/* 0x809C0010: not read further (by use): calls eb_bfcc0, eb_bfe10 */
static void eb_c0010(GM_CTX) {
    I2_FN(0x809C0010u);
    NV_R(31, R(3));
    BL(0x809C0028u, hle_fn_3_1CEF0);
    R(3) = R(31);
    BL(0x809C0030u, hle_fn_3_1D040);
}

/* 0x809C0050: not read further (by use): calls eb_bf480, checkHead__5dBc_cFUl, eb_c0010, Delete__7fBase_cFv; fields + 176, + 1584, + 2016 */
static void eb_c0050(GM_CTX) {
    I2_FN(0x809C0050u);
    NV_R(31, R(3));
    BL(0x809C0068u, hle_fn_3_1C6B0);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x809C0074u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = 0x80AD0000u;
    LFS(2, R(31) + 2016);
    LFS(3, F_8);
    LFS(1, R(31) + 1584);
    LFS(0, R(31) + AC_POS_Y);
    FS(2, F(3) + F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(31) + AC_POS_X, 2);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        STFS(R(31) + AC_POS_Y, 1);
        LFS(0, F_1);
        R(3) = R(31);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        BL(0x809C00B8u, hle_fn_3_1D240);
        R(3) = R(31);
        BL(0x809C00C0u, hle_Delete__7fBase_cFv);
    }
}

/* 0x809C00E0: not read further (by use): no calls */
static void eb_c00e0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2076, (uint8_t)R(0));
}

/* 0x809C00F0: not read further (by use): calls eb_bf480, eb_bfc90, eb_bfe10, eb_c0010, Delete__7fBase_cFv, checkFoot__5dBc_cFv; fields + 96, + 176, + 1584, + 2016 */
static void eb_c00f0(GM_CTX) {
    I2_FN(0x809C00F0u);
    NV_R(30, R(3));
    BL(0x809C010Cu, hle_fn_3_1C6B0);
    R(3) = 0x80AD0000u;
    LFS(2, R(30) + 2016);
    LFS(3, F_8);
    NV_R(31, 0);
    LFS(1, R(30) + 1584);
    LFS(0, R(30) + AC_POS_Y);
    FS(2, F(3) + F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(30) + AC_POS_X, 2);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        STFS(R(30) + AC_POS_Y, 1);
        LFS(0, F_1);
        R(3) = R(30);
        STFS(R(30) + AC_SCALE_X, 0);
        NV_R(31, 1);
        STFS(R(30) + AC_SCALE_Y, 0);
        BL(0x809C0158u, hle_fn_3_1CEC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x809C0168u, hle_fn_3_1D040);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = DAENBLOCKMAIN_C_STATEID_DO_2AB4;
            ctx->ctr = R(12);
            { ctx->lr = 0x809C0184u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(3) = R(30);
            BL(0x809C0190u, hle_fn_3_1D240);
            R(3) = R(30);
            BL(0x809C0198u, hle_Delete__7fBase_cFv);
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = R(30) + 492;
        BL(0x809C01A8u, checkFoot__5dBc_cFv_8006DB30);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(30) + 2076, (uint8_t)R(0));
        }
    }
}

/* 0x809C01D0: not read further (by use): calls eb_bfcc0, Delete__7fBase_cFv */
static void eb_c01d0(GM_CTX) {
    I2_FN(0x809C01D0u);
    NV_R(31, R(3));
    BL(0x809C01E8u, hle_fn_3_1CEF0);
    R(3) = R(31);
    BL(0x809C01F0u, hle_Delete__7fBase_cFv);
}

/* 0x809C0210: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 840, + 2028, + 2032, + 2070, + 2072, + 2074 */
static void eb_c0210(GM_CTX) {
    I2_FN(0x809C0210u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(3) + 2074));
        st16(base, (R(3) + 2072), R(0));
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(3) + 2070), R(0));
    } else {
        R(0) = (int16_t)ld16(base, (R(3) + 2074));
        st16(base, (R(3) + 2070), R(0));
        { uint32_t a_ = R(0); R(0) = 0xFFFF8000u - a_; ctx->xer_ca = 0xFFFF8000u >= a_; }
        st16(base, (R(3) + 2072), R(0));
    }
    R(0) = (int16_t)ld16(base, (R(3) + 2072));
    R(3) = sp + 10;
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(30, 0x80AD0000u);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x809C027Cu, hle_CosFIdx__Q24nw4r4mathFf);
    NV_R(31, 0x80AD0000u);
    LFS(0, R(29) + 2028);
    LFS(2, F_32);
    R(3) = sp + 8;
    R(0) = (int16_t)ld16(base, (R(29) + 2072));
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(29) + AC_POS_X, 0);
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) - 7292);
    FS(1, F(0) * F(1));
    BL(0x809C02B0u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) - 7288);
    LFS(0, R(29) + 2032);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(29) + AC_POS_Y, 0);
}

/* 0x809C02E0: daEnBlock_c::initializeState_EggMove (its StateID's, sinit) */
static void eb_initializeState_EggMove(GM_CTX) {
    I2_FN(0x809C02E0u);
    R(4) = EB_RO_E390;
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(0, R(3) + AC_POS_Y);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(3) + 2032, 0);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(4) + R(0));
    st16(base, (R(3) + 2072), R(31));
    FS(0, F(1) + F(0));
    st16(base, (R(3) + 2074), R(31));
    STFS(R(3) + 2028, 0);
    gm_set_u8(R(3) + 2078, (uint8_t)R(31));
    BL(0x809C0334u, hle_fn_3_1D440);
    gm_set_u8(R(30) + 1663, (uint8_t)R(31));
    st16(base, (R(30) + 2068), R(31));
}

/* 0x809C0360: daEnBlock_c::finalizeState_EggMove (its StateID's, sinit) */
static void eb_finalizeState_EggMove(GM_CTX) {
    return;
}

/* 0x809C0370: daEnBlock_c::executeState_EggMove (its StateID's, sinit) */
static void eb_executeState_EggMove(GM_CTX) {
    I2_FN(0x809C0370u);
    NV_R(31, R(3));
    BL(0x809C0388u, hle_fn_3_1C6B0);
    R(0) = gm_u8(R(31) + 2078);
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + 2074));
        R(0) = R(3) + 768;
        st16(base, (R(31) + 2074), R(0));
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), 4096) >= 0) {
            R(0) = ld16(base, (R(31) + 2068));
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u32(R(31) + 2048);
                R(3) = 1;
                st16(base, (R(31) + 2068), R(3));
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(31);
                    BL(0x809C03D4u, hle_fn_3_1CDB0);
                } else {
                    R(3) = R(31);
                    BL(0x809C03E0u, hle_fn_3_1CE40);
                }
            }
        }
        R(0) = (int16_t)ld16(base, (R(31) + 2074));
        if (CMPS(R(0), 6144) < 0) {
            R(3) = R(31);
            BL(0x809C0430u, hle_fn_3_1D440);
            return;
        }
        R(3) = gm_u8(R(31) + 2078);
        R(0) = 6144;
        st16(base, (R(31) + 2074), R(0));
        R(0) = R(3) + 1;
        gm_set_u8(R(31) + 2078, (uint8_t)R(0));
        R(3) = R(31);
        BL(0x809C0430u, hle_fn_3_1D440);
        return;
    }
    R(3) = (int16_t)ld16(base, (R(31) + 2074));
    R(0) = R(3) - 768;
    st16(base, (R(31) + 2074), R(0));
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        st16(base, (R(31) + 2074), R(0));
        R(3) = R(31);
        BL(0x809C0428u, hle_Delete__7fBase_cFv);
    }
    R(3) = R(31);
    BL(0x809C0430u, hle_fn_3_1D440);
}

/* 0x809C0450: daEnBlock_c::isQuakeDamage (vtable 0x80ADB11C + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb_isQuakeDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x809C0460: daEnBlock_c::dtor (vtable 0x80ADB11C + 0x48) */
static void eb_dtor(GM_CTX) {
    I2_FN(0x809C0460u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 1732;
    BL(0x809C0490u, hle___dt__9dBg_ctr_cFv);
    { uint32_t a_ = R(30); R(0) = a_ + 0x6BCu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 1724);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 1724;
            BL(0x809C04BCu, hle_fn_80161800);
        }
    }
    R(3) = R(30) + 1688;
    R(4) = -1;
    BL(0x809C04C8u, __dt__12TileRendererFv_800145F0);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 1332;
        R(4) = -1;
        BL(0x809C04DCu, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809C04E8u, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809C04F8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809C0520: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eb_sinit(GM_CTX) {
    I2_FN(0x809C0520u);
    gptr sp = gm_frame_sp;
    R(7) = EB_PROFILE;
    R(3) = R(7) + 1024;
    R(6) = R(7) + 1036;
    R(5) = R(7) + 1048;
    R(4) = R(7) + 1060;
    NV_R(29, 0x80B10000u);
    NV_R(30, gm_u32(R(7) + 1024));
    R(10) = gm_u32(R(7) + 1036);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 9720;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 1048);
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
    BL(0x809C05A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 9720;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, EB_DATA_B44C);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_809C0630;
    R(9) = gm_u32(sp + 24);
    R(5) = EB_BSS_25E8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 9720, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809C0610u, __register_global_object_809A2E40);
}

/* 0x809C07B0: the profile's build (EN_BLOCK_HATENA_ANGLE): new daEnBlockAngle_c, its constructor inlined (the vtable 0x80ADB498) */
static void ebha_build(GM_CTX) {
    I2_FN(0x809C07B0u);
    R(3) = 1840;
    BL(0x809C07C8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C07D8u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C07ECu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1688;
        R(4) = EBHA_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C0800u, __ct__12TileRendererFv_800145B0);
        R(0) = 0;
        gm_set_u32(R(31) + 1724, R(0));
        gm_set_u32(R(31) + 1728, R(0));
    }
    R(3) = R(31);
}

/* 0x809C0830: the profile's build (EN_BLOCK_RENGA_ANGLE): new daEnBlockAngle_c, as 0x809C07B0's (the same code) */
static void ebha_build_angle(GM_CTX) {
    I2_FN(0x809C0830u);
    R(3) = 1840;
    BL(0x809C0848u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C0858u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C086Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1688;
        R(4) = EBHA_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C0880u, __ct__12TileRendererFv_800145B0);
        R(0) = 0;
        gm_set_u32(R(31) + 1724, R(0));
        gm_set_u32(R(31) + 1728, R(0));
    }
    R(3) = R(31);
}

/* 0x809C08B0: daEnBlockAngle_c::create (vtable 0x80ADB498 + 0x8) */
static void ebha_create(GM_CTX) {
    I2_FN(0x809C08B0u);
    R(4) = 0;
    NV_R(31, EBHA_RO_E3A8);
    NV_R(30, EBHA_BSS_2628);
    NV_R(29, R(3));
    R(0) = ld16(base, (R(3) + FB_PROF_NAME));
    gm_set_u32(R(3) + 1796, R(4));
    if (CMPU(R(0), 0x215u) == 0) {
        R(0) = 2;
        gm_set_u32(R(3) + 1796, R(0));
    }
    R(10) = gm_u32(R(3) + 4);
    R(9) = 0;
    LFS(2, R(31) + 8);
    R(5) = 0x80430000u;
    R(6) = gm_u32(R(3) + 1796);
    R(4) = rotl32(R(10), 20) & 0xFu;
    R(0) = rotl32(R(10), 22) & 0x3Cu;
    LFS(1, R(3) + 172);
    R(7) = R(0) - R(4);
    LFS(0, R(3) + 176);
    R(8) = rotl32(R(10), 24) & 0xFu;
    R(0) = rotl32(R(10), 16) & 0xFu;
    gm_set_u32(R(3) + 1800, R(6));
    R(6) = 0x80430000u;
    R(4) = R(29) + 1772;
    STFS(R(3) + 180, 2);
    STFS(R(3) + 1772, 1);
    STFS(R(3) + 1776, 0);
    STFS(R(3) + 1780, 2);
    STFS(R(3) + 1792, 2);
    gm_set_u32(R(3) + 1820, R(9));
    gm_set_u8(R(3) + 1832, (uint8_t)R(10));
    gm_set_u32(R(3) + 1804, R(8));
    st16(base, (R(3) + 1814), R(7));
    gm_set_u8(R(3) + 1816, (uint8_t)R(0));
    R(5) = gm_u32(R(5) - 24120);
    R(3) = gm_u32(D_80429FC8);
    R(5) = gm_u8(R(5) + 4622);
    BL(0x809C0970u, fn_800D0520);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    int skip_9 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = 3;
        gm_set_u32(R(29) + 1796, R(0));
        skip_9 = 1;
    }
    if (!skip_9) {
        if (CMPS(R(3), 2) == 0) {
            R(0) = 1;
            gm_set_u32(R(29) + 1804, R(0));
            skip_9 = 1;
        }
        if (!skip_9) {
            R(0) = R(3) - 3;
            if (CMPU(R(0), 0x2u) <= 0) {
                R(3) = 2;
                return;
            }
        }
    }
    LFS(3, R(31) + 12);
    R(3) = R(29);
    LFS(2, R(31) + 16);
    LFS(0, R(31) + 20);
    STFS(R(29) + AC_SCALE_X, 3);
    LFS(1, R(29) + AC_POS_Y);
    STFS(R(29) + AC_SCALE_Y, 3);
    STFS(R(29) + AC_SCALE_Z, 3);
    STFS(R(29) + 208, 2);
    STFS(R(29) + 212, 0);
    BL(0x809C09D8u, hle_blockInit__15daEnBlockMain_cFf);
    R(3) = R(29);
    BL(0x809C09E0u, hle_fn_80021740);
    R(0) = gm_u32(R(29) + 1796);
    LFS(4, R(31) + 12);
    LFS(3, R(31) + 24);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    LFS(2, R(31) + 28);
    LFS(1, R(31) + 32);
    LFS(0, R(31) + 16);
    STFS(R(29) + 1760, 4);
    STFS(R(29) + 1764, 4);
    STFS(R(29) + 1768, 4);
    STFS(R(29) + 1732, 3);
    STFS(R(29) + 1736, 2);
    STFS(R(29) + 1740, 1);
    STFS(R(29) + 1744, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        R(3) = D_80021100;
        gm_set_u32(R(29) + 1748, R(0));
        gm_set_u32(R(29) + 1752, R(0));
        gm_set_u32(R(29) + 1756, R(3));
    } else {
        R(5) = DAENBLOCKMAIN_C_OPHYSICSCALLBACK;
        R(4) = DAENBLOCKMAIN_C_OPHYSICSCA_0E70;
        R(3) = DAENBLOCKMAIN_C_OPHYSICSCA_1010;
        gm_set_u32(R(29) + 1748, R(5));
        gm_set_u32(R(29) + 1752, R(4));
        gm_set_u32(R(29) + 1756, R(3));
    }
    R(7) = gm_u8(R(29) + 911);
    R(4) = R(29);
    R(3) = R(29) + 1332;
    R(5) = R(29) + 1732;
    R(8) = R(29) + 1760;
    R(6) = 3;
    BL(0x809C0A78u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = gm_u32(R(29) + 1796);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    int skip_8 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 1804);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 224;
            skip_8 = 1;
        }
    }
    if (!skip_8) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
        R(0) = 608;
        if (CR_BIT(ctx, 2)) {
            R(0) = 96;
        }
    }
    R(0) = R(0) | 0x1u;
    R(6) = DAENBLOCKMAIN_C_PHYSICSCALLBACK1;
    R(5) = DAENBLOCKMAIN_C_PHYSICSCALLBACK2;
    R(4) = DAENBLOCKMAIN_C_PHYSICSCALLBACK3;
    gm_set_u32(R(29) + 1540, R(0));
    R(3) = R(29) + 1332;
    gm_set_u32(R(29) + 1408, R(6));
    gm_set_u32(R(29) + 1412, R(5));
    gm_set_u32(R(29) + 1416, R(4));
    BL(0x809C0ADCu, hle_entry__9dBg_ctr_cFv);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(29) + 1724);
    NV_R(28, gm_u32(DBG_C_M_BG_P));
    if (CMPU(R(28), R(4)) != 0) {
        if (CMPS(R(4), 0) != 0) {
            { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(4) + 100;
            R(4) = R(29) + 1724;
            BL(0x809C0B10u, hle_fn_80161800);
        }
        if (CMPS(R(28), 0) != 0) {
            { uint32_t a_ = R(28); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(28) + 100;
            R(4) = R(29) + 1724;
            BL(0x809C0B30u, hle_fn_80161750);
        }
    }
    R(3) = gm_u32(R(29) + 1724);
    R(4) = 0;
    BL(0x809C0B3Cu, hle_getTileRendererList__7dBgGm_cFi);
    R(4) = R(29) + 1688;
    BL(0x809C0B44u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
    LFS(2, R(31) + 28);
    R(3) = R(31) + 0;
    LFS(1, R(29) + AC_POS_Y);
    LFS(0, R(31) + 36);
    FS(1, F(2) + F(1));
    R(0) = gm_u32(R(29) + 1796);
    R(4) = (int16_t)ld16(base, (R(29) + 1814));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(4, R(29) + AC_POS_X);
    FU(2) = FU(1) ^ 0x8000000000000000ull;
    LFS(3, R(31) + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = ld16(base, (R(3) + R(0)));
    FS(3, F(4) - F(3));
    LFS(1, R(29) + AC_POS_Z);
    st16(base, (R(29) + 1696), R(0));
    STFS(R(29) + 1700, 3);
    STFS(R(29) + 1704, 2);
    STFS(R(29) + 1708, 1);
    STFS(R(29) + 792, 0);
    STFS(R(29) + 796, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 1816);
        R(3) = ((int32_t)R(4) * 182);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        st16(base, (R(29) + AC_ANGLE_Z), R(3));
        if (CR_BIT(ctx, 2)) {
            R(0) = (int16_t)R(3);
            R(0) = (uint32_t)-(int32_t)R(0);
            st16(base, (R(29) + AC_ANGLE_Z), R(0));
        }
        R(3) = R(29);
        BL(0x809C0BC4u, hle_fn_3_1E010);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(4) = R(30) + 144;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C0BDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(3) = R(29);
    BL(0x809C0BECu, hle_fn_3_1E6F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(4) = R(30) + 16;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C0C10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(29);
        BL(0x809C0C1Cu, hle_fn_3_1E790);
        R(3) = R(29);
        BL(0x809C0C24u, hle_fn_3_1E8A0);
        R(3) = R(29);
        BL(0x809C0C2Cu, hle_fn_3_1E010);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(4) = R(30) + 80;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C0C44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x809C0C70: daEnBlockAngle_c::execute (vtable 0x80ADB498 + 0x20) */
static void ebha_execute(GM_CTX) {
    I2_FN(0x809C0C70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1820);
    if (CMPS(R(0), 0) != 0) {
        BL(0x809C0C94u, hle_fn_3_1E8A0);
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C0CA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1332;
    BL(0x809C0CB0u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809C0CB8u, hle_blockUpdate__15daEnBlockMain_cFv);
    R(0) = gm_u32(R(31) + 1820);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 1810));
        st16(base, (R(31) + 1808), R(0));
    }
    R(3) = R(31);
    BL(0x809C0CD4u, hle_fn_3_1E010);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C0CE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBHA_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C0D00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C0D24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EBHA_SID_NONMOVEWAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C0D3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, gm_u32(sp + 12));
            R(3) = 1;
            return;
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809C0D58u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C0D70: daEnBlockAngle_c::draw (vtable 0x80ADB498 + 0x2C) */
static void ebha_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809C0D80: daEnBlockAngle_c::doDelete (vtable 0x80ADB498 + 0x14) */
static void ebha_doDelete(GM_CTX) {
    I2_FN(0x809C0D80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x809C0DACu, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x809C0DB4u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1332;
    BL(0x809C0DBCu, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C0DE0: not read further (by use): calls setPosition__12TileRendererFfff, fn_800146F0; fields + 172, + 176, + 180, + 220, + 260 */
static void ebha_c0de0(GM_CTX) {
    I2_FN(0x809C0DE0u);
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(1, F_16_E3C4);
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    LFS(1, F_8_E3BC);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 1688;
    FS(1, F(2) - F(1));
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809C0E24u, setPosition__12TileRendererFfff_800146B0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 1688;
    LFS(1, R(31) + AC_SCALE_X);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(4) = (int16_t)R(0);
    BL(0x809C0E3Cu, fn_800146F0);
}

/* 0x809C0E50: not read further (by use): calls fn_800E76A0; fields + 1804 */
static void ebha_c0e50(GM_CTX) {
    I2_FN(0x809C0E50u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1804);
    if (CMPS(R(0), 10) == 0) {
        R(3) = 0x80430000u;
        R(4) = R(31) + 1772;
        R(3) = gm_u32(R(3) - 24368);
        R(5) = 0;
        R(6) = 0;
        BL(0x809C0E88u, fn_800E76A0);
        R(0) = R(3) - 2;
        if (CMPU(R(0), 0x1u) <= 0) {
            if (CMPS(R(3), 3) == 0) {
                R(0) = 16;
                gm_set_u32(R(31) + 1804, R(0));
            } else {
                R(0) = 1;
                gm_set_u32(R(31) + 1804, R(0));
            }
            R(3) = 1;
            return;
        }
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x809C0EE0: not read further (by use): calls fn_80088030, release__9dBg_ctr_cFv, Delete__13dStageActor_cFUc; fields + 172, + 176, + 1661, + 1662 */
static void ebha_c0ee0(GM_CTX) {
    I2_FN(0x809C0EE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1661);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80AD0000u;
        LFS(0, R(3) + 172);
        LFS(1, F_8_E3BC);
        R(6) = 0x80430000u;
        R(0) = 0;
        R(4) = sp + 8;
        FS(0, F(0) - F(1));
        R(5) = 0;
        STFS(sp + 8, 0);
        LFS(0, R(3) + 176);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
        R(3) = gm_u8(R(3) + 1662);
        gm_set_u8(sp + 16, (uint8_t)R(3));
        R(3) = gm_u32(D_80429E18);
        gm_set_u8(sp + 17, (uint8_t)R(0));
        st16(base, sp + 18, R(0));
        BL(0x809C0F48u, fn_80088030);
        R(3) = R(31) + 1332;
        BL(0x809C0F50u, hle_release__9dBg_ctr_cFv);
        R(3) = R(31);
        R(4) = 1;
        BL(0x809C0F5Cu, hle_Delete__13dStageActor_cFUc);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x809C0F80: not read further (by use): calls ebha_c0ee0, blockResult__15daEnBlockMain_cFv, fn_80087F40, fn_800D0470, release__9dBg_ctr_cFv, Delete__13dStageActor_cFUc ..; fields + 96, + 172, + 176, + 180, + 916, + 1548, + 1677, + 1684 */
static void ebha_c0f80(GM_CTX) {
    I2_FN(0x809C0F80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EBHA_RO_E3A8);
    BL(0x809C0FA4u, hle_fn_3_1E110);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C0FC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBHA_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C0FD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C0FFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EBHA_SID_NONMOVEWAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C1014u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(3) = R(31);
    BL(0x809C102Cu, hle_blockResult__15daEnBlockMain_cFv);
    R(4) = R(3) & 0xFFu;
    CR0(ctx, R(4));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u32(R(31) + 1796);
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(31) + 1804);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 1548);
            R(0) = R(0) & 0x8u;
            CR0(ctx, R(0));
            int skip_10 = 0;
            if (CR_BIT(ctx, 2)) {
                if (CMPU(R(4), 0x3u) != 0) skip_10 = 1;
            }
            if (!skip_10) {
                LFS(2, R(31) + AC_POS_X);
                R(3) = 0x80430000u;
                LFS(0, R(30) + 20);
                R(5) = 1;
                LFS(1, R(30) + 28);
                R(0) = 0;
                FS(0, F(2) - F(0));
                R(3) = gm_u32(R(3) - 25064);
                R(4) = sp + 8;
                STFS(sp + 8, 0);
                LFS(0, R(31) + AC_POS_Y);
                FS(0, F(1) + F(0));
                STFS(sp + 12, 0);
                R(6) = gm_u8(R(31) + 1677);
                gm_set_u8(sp + 16, (uint8_t)R(6));
                gm_set_u8(sp + 17, (uint8_t)R(5));
                gm_set_u8(sp + 18, (uint8_t)R(5));
                R(5) = gm_u8(R(31) + 1684);
                gm_set_u8(sp + 19, (uint8_t)R(5));
                st16(base, sp + 20, R(0));
                BL(0x809C10B4u, fn_80087F40);
                R(3) = 0x80430000u;
                R(6) = 0x80430000u;
                R(5) = gm_u32(SCSTAGE_P);
                R(4) = R(31) + 1772;
                R(3) = gm_u32(D_80429FC8);
                R(6) = 3;
                R(5) = gm_u8(R(5) + 4622);
                R(7) = gm_u32(R(31) + 1800);
                BL(0x809C10D8u, fn_800D0470);
                R(3) = R(31) + 1332;
                BL(0x809C10E0u, hle_release__9dBg_ctr_cFv);
                R(3) = R(31);
                R(4) = 1;
                BL(0x809C10ECu, hle_Delete__13dStageActor_cFUc);
                return;
            }
            R(0) = 17;
            gm_set_u32(R(31) + 1804, R(0));
        }
    }
    LFS(1, R(31) + AC_POS_Z);
    R(0) = R(3) & 0xFFu;
    LFS(0, R(30) + 12);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Z, 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE_D;
        ctx->ctr = R(12);
        { ctx->lr = 0x809C1130u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 2;
        R(0) = 0;
        gm_set_u8(R(31) + 1674, (uint8_t)R(3));
        gm_set_u8(R(31) + 1673, (uint8_t)R(0));
    } else {
        if (CMPU(R(0), 0x2u) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = DAENBLOCKMAIN_C_STATEID_DO_2B34;
            ctx->ctr = R(12);
            { ctx->lr = 0x809C1168u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 1;
            gm_set_u8(R(31) + 1674, (uint8_t)R(0));
            gm_set_u8(R(31) + 1673, (uint8_t)R(0));
        }
    }
    R(0) = gm_u8(R(31) + 1684);
    R(3) = R(31);
    gm_set_u8(R(31) + 909, (uint8_t)R(0));
    NV_R(30, 1);
    BL(0x809C1188u, hle_fn_3_1E080);
    if (CMPS(R(3), 0) == 0) {
        NV_R(30, 0);
    }
    R(0) = gm_u32(R(31) + 1796);
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(31) + 1804);
        if (CMPS(R(0), 17) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = 0x80430000u;
        R(6) = 0x80430000u;
        R(5) = gm_u32(SCSTAGE_P);
        R(4) = R(31) + 1772;
        R(3) = gm_u32(D_80429FC8);
        R(6) = 0;
        R(5) = gm_u8(R(5) + 4622);
        R(7) = gm_u32(R(31) + 1800);
        BL(0x809C11DCu, fn_800D0470);
    }
    R(0) = gm_u8(R(31) + 1684);
    R(3) = R(31);
    R(4) = R(31) + 1804;
    R(5) = (int8_t)R(0);
    BL(0x809C11F0u, hle_fn_80022100);
    LFS(0, R(31) + AC_POS_X);
    R(0) = 0;
    STFS(sp + 24, 0);
    R(3) = R(31);
    R(4) = sp + 24;
    LFS(0, R(31) + AC_POS_Y);
    STFS(sp + 28, 0);
    LFS(0, R(31) + AC_POS_Z);
    STFS(sp + 32, 0);
    R(5) = gm_u8(R(31) + 1684);
    gm_set_u8(sp + 36, (uint8_t)R(5));
    R(5) = gm_u32(R(31) + 1804);
    gm_set_u32(sp + 40, R(5));
    gm_set_u8(sp + 44, (uint8_t)R(0));
    gm_set_u8(sp + 45, (uint8_t)R(0));
    gm_set_u8(sp + 46, (uint8_t)R(0));
    BL(0x809C1234u, hle_fn_80022600);
}

/* 0x809C1250: not read further (by use): calls fn_80022770, fn_80022390, ebha_c18a0, fn_80022780; fields + 96, + 260, + 1540, + 1684, + 1696, + 1792, + 1796, + 1800 */
static void ebha_c1250(GM_CTX) {
    I2_FN(0x809C1250u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    NV_R(31, R(3));
    NV_R(29, R(4));
    R(0) = gm_u32(R(3) + 1796);
    LFS(0, R(3) + 1792);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    STFS(R(3) + AC_POS_Z, 0);
    gm_set_u8(R(3) + 1653, (uint8_t)R(5));
    gm_set_u8(R(3) + 1654, (uint8_t)R(5));
    gm_set_u8(R(3) + 1655, (uint8_t)R(5));
    gm_set_u8(R(3) + 1656, (uint8_t)R(5));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1804);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(3) + 96);
            R(4) = EBHA_SID_WAIT;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809C12BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(4) = gm_u32(R(31) + 1804);
    R(3) = R(31);
    BL(0x809C12CCu, hle_fn_80022770);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809C12DCu, hle_fn_80022390);
        NV_R(30, R(3));
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x809C12ECu, hle_fn_3_1EAD0);
        LFS(2, sp + 8);
        R(0) = 0;
        LFS(1, sp + 12);
        R(6) = 0;
        LFS(0, sp + 16);
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(sp + 32, 0);
        R(3) = gm_u8(R(31) + 1684);
        gm_set_u8(sp + 36, (uint8_t)R(3));
        R(3) = gm_u32(R(31) + 1804);
        gm_set_u32(sp + 40, R(3));
        gm_set_u8(sp + 44, (uint8_t)R(0));
        gm_set_u8(sp + 45, (uint8_t)R(0));
        gm_set_u8(sp + 46, (uint8_t)R(0));
        R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        if (CMPS(R(0), 0) > 0) {
            R(6) = 1;
        }
        R(0) = gm_u32(R(31) + 1800);
        if (CMPS(R(0), 2) == 0) {
            NV_R(30, 0);
        }
        R(3) = R(31);
        R(5) = R(30);
        R(4) = sp + 24;
        BL(0x809C1358u, hle_fn_80022780);
    }
    R(0) = gm_u32(R(31) + 1804);
    if (CMPS(R(0), 17) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBHA_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809C1380u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u32(R(31) + 1804, R(0));
        R(0) = 0;
        gm_set_u8(R(31) + 1674, (uint8_t)R(0));
        return;
    }
    if (CMPS(R(0), 10) == 0) {
        if (CMPS(R(29), 1) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = DAENBLOCKMAIN_C_STATEID_DO_2B74;
            ctx->ctr = R(12);
            { ctx->lr = 0x809C13B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u8(R(31) + 1674, (uint8_t)R(0));
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBHA_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809C13D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u8(R(31) + 1674, (uint8_t)R(0));
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBHA_SID_HITWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809C13F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1540);
    R(4) = 0;
    R(5) = 3;
    R(0) = R(0) & 0x200u;
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1796, R(5));
    R(3) = D_80021100;
    R(0) = 50;
    st16(base, (R(31) + 1696), R(0));
    gm_set_u32(R(31) + 1748, R(4));
    gm_set_u32(R(31) + 1752, R(4));
    gm_set_u32(R(31) + 1756, R(3));
    gm_set_u32(R(31) + 1396, R(4));
    gm_set_u32(R(31) + 1400, R(4));
    gm_set_u32(R(31) + 1404, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1540);
        R(0) = R(0) & 0xFFFFFDFFu;
        gm_set_u32(R(31) + 1540, R(0));
        R(0) = 0;
        gm_set_u8(R(31) + 1674, (uint8_t)R(0));
        return;
    }
    R(0) = gm_u32(R(31) + 1540);
    R(0) = R(0) & 0xFFFFFF7Fu;
    gm_set_u32(R(31) + 1540, R(0));
    R(0) = 0;
    gm_set_u8(R(31) + 1674, (uint8_t)R(0));
}

/* 0x809C1480: not read further (by use): calls ebha_c1250 */
static void ebha_c1480(GM_CTX) {
    R(4) = 0;
    hle_fn_3_1E480(ctx, base); return;
}

/* 0x809C1490: not read further (by use): calls ebha_c1250 */
static void ebha_c1490(GM_CTX) {
    R(4) = 1;
    hle_fn_3_1E480(ctx, base); return;
}

/* 0x809C14A0: not read further (by use): no calls; fields + 96 */
static void ebha_c14a0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBHA_SID_WAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809C14C0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 1832 */
static void ebha_c14c0(GM_CTX) {
    I2_FN(0x809C14C0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 419;
        BL(0x809C1504u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 1832);
        R(0) = gm_u8(R(3) + 924);
        if (CMPU(R(4), R(0)) == 0) {
            R(0) = 0;
            gm_set_u8(R(31) + 1812, (uint8_t)R(0));
            return;
        }
    }
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 420;
        BL(0x809C153Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 1832);
        R(0) = gm_u8(R(3) + 994);
        if (CMPU(R(4), R(0)) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 1812, (uint8_t)R(0));
            return;
        }
    }
    R(3) = 0;
}

/* 0x809C1560: not read further (by use): calls Actor_GetVec3WithValuesAdded, sqrt__Q23EGG7Math_f_Ff, fn_80237ED0, fn_2_1072B0; fields + 260, + 1808, + 1812, + 1828, + 1830 */
static void ebha_c1560(GM_CTX) {
    I2_FN(0x809C1560u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 1820, R(0));
    R(3) = sp + 16;
    LFS(0, R(4) + 180);
    LFS(1, R(4) + 176);
    LFS(2, R(4) + 172);
    R(4) = R(30);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    BL(0x809C15A8u, hle_Actor_GetVec3WithValuesAdded);
    R(0) = gm_u8(R(30) + 1812);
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
        BL(0x809C15E4u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        LFS(0, sp + 8);
        LFS(3, sp + 12);
        STFS(R(30) + 1824, 1);
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        FU(1) = FU(3) ^ 0x8000000000000000ull;
        BL(0x809C15FCu, hle_fn_80237ED0);
        st16(base, (R(30) + 1830), R(3));
        R(3) = R(31);
        BL(0x809C1608u, hle_fn_2_1072B0);
        R(0) = (int16_t)ld16(base, (R(30) + 1830));
        R(4) = (int16_t)R(3);
        R(3) = R(31);
        R(0) = R(0) - R(4);
        st16(base, (R(30) + 1830), R(0));
        BL(0x809C1620u, hle_fn_2_1072B0);
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        R(0) = R(0) - R(3);
        st16(base, (R(30) + 1828), R(0));
        R(0) = (int16_t)ld16(base, (R(31) + 260));
        st16(base, (R(30) + 1808), R(0));
    } else {
        LFS(3, sp + 20);
        LFS(2, sp + 32);
        LFS(1, sp + 16);
        LFS(0, sp + 28);
        FS(2, F(3) - F(2));
        FS(0, F(1) - F(0));
        STFS(R(30) + 1788, 2);
        STFS(R(30) + 1784, 0);
    }
}

/* 0x809C1670: not read further (by use): calls search__7fBase_cFUi, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 180, + 208, + 212, + 216, + 260, + 1560, + 1564, + 1568 */
static void ebha_c1670(GM_CTX) {
    I2_FN(0x809C1670u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 1820);
    BL(0x809C169Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(29) + 1812);
        LFS(0, R(3) + 180);
        LFS(1, R(3) + 176);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        LFS(2, R(3) + 172);
        STFS(sp + 76, 2);
        NV_R(30, (int16_t)ld16(base, (R(3) + 260)));
        STFS(sp + 80, 1);
        STFS(sp + 84, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = (int16_t)ld16(base, (R(29) + 1828));
            R(4) = sp + 14;
            R(0) = (int16_t)ld16(base, (R(29) + 1830));
            R(3) = R(3) + R(30);
            st16(base, (R(29) + 1810), R(30));
            R(0) = R(30) + R(0);
            st16(base, (R(29) + AC_ANGLE_Z), R(3));
            NV_R(30, (int16_t)R(0));
            st16(base, sp + 14, R(0));
            { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            NV_R(31, 0x80AD0000u);
            LFS(0, F_0_00390625_E3D0);
            FS(1, F(0) * F(1));
            BL(0x809C1704u, hle_CosFIdx__Q24nw4r4mathFf);
            LFS(2, R(29) + 1824);
            R(3) = sp + 12;
            LFS(0, sp + 76);
            FS(1, F(2) * F(1));
            st16(base, sp + 12, R(30));
            FS(0, F(0) + F(1));
            STFS(sp + 64, 0);
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, R(31) - 7216);
            FS(1, F(0) * F(1));
            BL(0x809C1730u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(0, R(29) + 1824);
            LFS(4, R(29) + AC_POS_Z);
            FS(1, F(0) * F(1));
            LFS(0, sp + 80);
            LFS(2, R(29) + 216);
            LFS(3, R(29) + 212);
            FS(5, F(0) + F(1));
            LFS(1, sp + 64);
            LFS(0, R(29) + 208);
            FS(6, F(4) - F(2));
            LFS(2, R(29) + 1568);
            FS(7, F(1) - F(0));
            FS(3, F(5) - F(3));
            LFS(1, R(29) + 1564);
            LFS(0, R(29) + 1560);
            FS(2, F(6) + F(2));
            STFS(sp + 68, 5);
            FS(1, F(3) + F(1));
            FS(0, F(7) + F(0));
            STFS(sp + 72, 4);
            STFS(sp + 52, 7);
            STFS(sp + 56, 3);
            STFS(sp + 60, 6);
            STFS(sp + 40, 0);
            STFS(sp + 44, 1);
            STFS(sp + 48, 2);
            STFS(R(29) + AC_POS_X, 0);
            STFS(R(29) + AC_POS_Y, 1);
            STFS(R(29) + AC_POS_Z, 2);
        } else {
            NV_R(30, R(30) + 16384);
            st16(base, (R(29) + AC_ANGLE_Z), R(30));
            R(3) = sp + 10;
            st16(base, sp + 10, R(30));
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            NV_R(31, 0x80AD0000u);
            LFS(0, F_0_00390625_E3D0);
            FS(1, F(0) * F(1));
            BL(0x809C17CCu, hle_CosFIdx__Q24nw4r4mathFf);
            st16(base, sp + 8, R(30));
            R(3) = sp + 8;
            FU(31) = FU(1);
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, R(31) - 7216);
            FS(1, F(0) * F(1));
            BL(0x809C17E8u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(3, R(29) + 1784);
            LFS(6, R(29) + 1788);
            FS(4, F(3) * F(31));
            LFS(5, R(29) + AC_POS_Z);
            FS(2, F(6) * F(1));
            LFS(0, R(29) + 216);
            FS(3, F(3) * F(1));
            LFS(8, sp + 76);
            FS(9, F(4) - F(2));
            LFS(2, R(29) + 1568);
            FS(1, F(6) * F(31));
            LFS(6, sp + 80);
            FS(10, F(5) - F(0));
            LFS(4, R(29) + 212);
            FS(7, F(3) + F(1));
            LFS(3, R(29) + 208);
            FS(8, F(8) + F(9));
            LFS(1, R(29) + 1564);
            FS(9, F(10) + F(2));
            LFS(0, R(29) + 1560);
            FS(2, F(6) + F(7));
            STFS(sp + 64, 8);
            FS(3, F(8) - F(3));
            STFS(sp + 68, 2);
            FS(2, F(2) - F(4));
            FS(4, F(3) + F(0));
            STFS(sp + 72, 5);
            FS(0, F(2) + F(1));
            STFS(sp + 28, 3);
            STFS(sp + 32, 2);
            STFS(sp + 36, 10);
            STFS(sp + 16, 4);
            STFS(sp + 20, 0);
            STFS(sp + 24, 9);
            STFS(R(29) + AC_POS_X, 4);
            STFS(R(29) + AC_POS_Y, 0);
            STFS(R(29) + AC_POS_Z, 9);
        }
    }
}

/* 0x809C18A0: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, search__7fBase_cFUi; fields + 172, + 176, + 180, + 260, + 1784, + 1788, + 1812, + 1814 */
static void ebha_c18a0(GM_CTX) {
    I2_FN(0x809C18A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBHA_RO_E3A8);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + 1814));
    if (CMPS(R(0), 0) != 0) {
        NV_R(30, (int16_t)ld16(base, (R(3) + 260)));
        R(3) = sp + 18;
        st16(base, sp + 18, R(30));
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 40);
        FS(1, F(0) * F(1));
        BL(0x809C18FCu, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(2, R(31) + 20);
        R(3) = sp + 16;
        LFS(0, R(28) + AC_POS_X);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(29) + 0, 0);
        st16(base, sp + 16, R(30));
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 40);
        FS(1, F(0) * F(1));
        BL(0x809C1928u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(2, R(31) + 20);
        LFS(0, R(28) + AC_POS_Y);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(29) + 4, 0);
        LFS(0, R(28) + AC_POS_Z);
        STFS(R(29) + 8, 0);
        return;
    }
    R(3) = gm_u32(R(3) + 1820);
    BL(0x809C1950u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(28) + 1812);
        LFS(0, R(3) + 180);
        LFS(1, R(3) + 176);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        LFS(2, R(3) + 172);
        STFS(sp + 20, 2);
        NV_R(30, (int16_t)ld16(base, (R(3) + 260)));
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = (int16_t)ld16(base, (R(28) + 1830));
            R(3) = sp + 14;
            R(0) = R(30) + R(0);
            st16(base, sp + 14, R(0));
            NV_R(30, (int16_t)R(0));
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, R(31) + 40);
            FS(1, F(0) * F(1));
            BL(0x809C19A4u, hle_CosFIdx__Q24nw4r4mathFf);
            LFS(2, R(28) + 1824);
            R(3) = sp + 12;
            LFS(0, sp + 20);
            FS(1, F(2) * F(1));
            FS(0, F(0) + F(1));
            STFS(R(29) + 0, 0);
            st16(base, sp + 12, R(30));
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, R(31) + 40);
            FS(1, F(0) * F(1));
            BL(0x809C19D0u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(2, R(28) + 1824);
            LFS(0, sp + 24);
            FS(1, F(2) * F(1));
            FS(0, F(0) + F(1));
            STFS(R(29) + 4, 0);
            LFS(0, R(28) + AC_POS_Z);
            STFS(R(29) + 8, 0);
        } else {
            NV_R(30, R(30) + 16384);
            st16(base, sp + 10, R(30));
            R(3) = sp + 10;
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, R(31) + 40);
            FS(1, F(0) * F(1));
            BL(0x809C1A0Cu, hle_CosFIdx__Q24nw4r4mathFf);
            st16(base, sp + 8, R(30));
            R(3) = sp + 8;
            FU(31) = FU(1);
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, R(31) + 40);
            FS(1, F(0) * F(1));
            BL(0x809C1A28u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(2, R(31) + 20);
            LFS(0, R(28) + 1788);
            LFS(4, R(28) + 1784);
            FS(6, F(2) + F(0));
            LFS(3, sp + 20);
            FS(5, F(4) * F(31));
            LFS(0, sp + 24);
            FS(2, F(4) * F(1));
            FS(4, F(6) * F(1));
            FS(1, F(6) * F(31));
            FS(4, F(5) - F(4));
            FS(1, F(2) + F(1));
            FS(2, F(3) + F(4));
            FS(0, F(0) + F(1));
            STFS(R(29) + 0, 2);
            STFS(R(29) + 4, 0);
            LFS(0, R(28) + AC_POS_Z);
            STFS(R(29) + 8, 0);
        }
        LFS(1, R(29) + 4);
        LFS(0, R(31) + 28);
        FS(0, F(1) - F(0));
        STFS(R(29) + 4, 0);
    }
}

/* 0x809C1AB0: daEnBlockAngle_c::initializeState_SearchID (its StateID's, sinit) */
static void ebha_initializeState_SearchID(GM_CTX) {
    return;
}

/* 0x809C1AC0: daEnBlockAngle_c::finalizeState_SearchID (its StateID's, sinit) */
static void ebha_finalizeState_SearchID(GM_CTX) {
    return;
}

/* 0x809C1AD0: daEnBlockAngle_c::executeState_SearchID (its StateID's, sinit) */
static void ebha_executeState_SearchID(GM_CTX) {
    I2_FN(0x809C1AD0u);
    NV_R(31, R(3));
    BL(0x809C1AE8u, hle_fn_3_1E6F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809C1AFCu, hle_fn_3_1E790);
        R(3) = R(31);
        BL(0x809C1B04u, hle_fn_3_1E8A0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBHA_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809C1B20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809C1B40: daEnBlockAngle_c::initializeState_Wait (its StateID's, sinit) */
static void ebha_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809C1B50: daEnBlockAngle_c::finalizeState_Wait (its StateID's, sinit) */
static void ebha_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809C1B60: daEnBlockAngle_c::executeState_Wait (its StateID's, sinit) */
static void ebha_executeState_Wait(GM_CTX) {
    I2_FN(0x809C1B60u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1820);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 1812);
        if (CMPU(R(0), 0x1u) == 0) {
            R(4) = (int16_t)ld16(base, (R(3) + 1810));
            R(0) = (int16_t)ld16(base, (R(3) + 1808));
            if (CMPS(R(0), R(4)) != 0) {
                return;
            }
            if (CMPS(R(4), 0) != 0) {
                if (CMPS(R(4), 16384) != 0) {
                    if (CMPS(R(4), -16384) != 0) {
                        if (CMPS(R(4), -32768) != 0) {
                            R(3) = R(31);
                            BL(0x809C1BDCu, hle_fn_80021780);
                            return;
                        }
                    }
                }
            }
            R(3) = R(31);
            BL(0x809C1BC4u, hle_fn_3_1E1B0);
            R(3) = R(31);
            BL(0x809C1BDCu, hle_fn_80021780);
            return;
        }
        BL(0x809C1BCCu, hle_fn_3_1E1B0);
        R(3) = R(31);
        BL(0x809C1BDCu, hle_fn_80021780);
        return;
    }
    BL(0x809C1BD4u, hle_fn_3_1E1B0);
    R(3) = R(31);
    BL(0x809C1BDCu, hle_fn_80021780);
}

/* 0x809C1BF0: daEnBlockAngle_c::initializeState_NonMoveWait (its StateID's, sinit) */
static void ebha_initializeState_NonMoveWait(GM_CTX) {
    return;
}

/* 0x809C1C00: daEnBlockAngle_c::finalizeState_NonMoveWait (its StateID's, sinit) */
static void ebha_finalizeState_NonMoveWait(GM_CTX) {
    return;
}

/* 0x809C1C10: daEnBlockAngle_c::executeState_NonMoveWait (its StateID's, sinit) */
static void ebha_executeState_NonMoveWait(GM_CTX) {
    I2_FN(0x809C1C10u);
    NV_R(31, R(3));
    BL(0x809C1C28u, hle_fn_3_1E1B0);
    R(3) = R(31);
    BL(0x809C1C30u, hle_fn_80021780);
}

/* 0x809C1C50: daEnBlockAngle_c::initializeState_HitWait (its StateID's, sinit) */
static void ebha_initializeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C1C60: daEnBlockAngle_c::finalizeState_HitWait (its StateID's, sinit) */
static void ebha_finalizeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C1C70: daEnBlockAngle_c::executeState_HitWait (its StateID's, sinit) */
static void ebha_executeState_HitWait(GM_CTX) {
    hle_fn_3_1E1B0(ctx, base); return;
}

/* 0x809C1C80: daEnBlockAngle_c::dtor (vtable 0x80ADB498 + 0x48) */
static void ebha_dtor(GM_CTX) {
    I2_FN(0x809C1C80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x6BCu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1724);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 1724;
            BL(0x809C1CD0u, hle_fn_80161800);
        }
    }
    R(3) = R(30) + 1688;
    R(4) = -1;
    BL(0x809C1CDCu, __dt__12TileRendererFv_800145F0);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 1332;
        R(4) = -1;
        BL(0x809C1CF0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809C1CFCu, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809C1D0Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809C1D30: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebha_sinit(GM_CTX) {
    I2_FN(0x809C1D30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(28, EBHA_PROFILE);
    R(3) = R(28) + 772;
    NV_R(27, gm_u32(R(28) + 772));
    R(6) = R(28) + 784;
    R(5) = R(28) + 796;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, EBHA_BSS_2628);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 916;
    R(10) = gm_u32(R(28) + 784);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 796);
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
    BL(0x809C1DB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, EBHA_DATA_B8A4);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x809C0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 8304;
    R(10) = gm_u32(sp + 128);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x809C1E1Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 808;
    R(6) = R(28) + 820;
    R(5) = R(28) + 832;
    NV_R(27, gm_u32(R(28) + 808));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 952;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 820);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 832);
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
    BL(0x809C1E7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 8304;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x809C1ED8u, __register_global_object_809A2E40);
    R(3) = R(28) + 844;
    R(6) = R(28) + 856;
    R(5) = R(28) + 868;
    NV_R(27, gm_u32(R(28) + 844));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 984;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 856);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 868);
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
    BL(0x809C1F38u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 8304;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x809C1F94u, __register_global_object_809A2E40);
    R(3) = R(28) + 880;
    R(6) = R(28) + 892;
    R(5) = R(28) + 904;
    NV_R(27, gm_u32(R(28) + 880));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1024;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 892);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 904);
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
    BL(0x809C1FF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 8304;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 192;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 208, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809C2050u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* 0x809C21F0: the profile's build (EN_BLOCK_CLOUD): new daEnBlockCloud_c, its constructor inlined (the vtable 0x80ADB924) */
static void ebc_build(GM_CTX) {
    I2_FN(0x809C21F0u);
    R(3) = 1968;
    BL(0x809C220Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C221Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C2230u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1688;
        R(4) = EBC_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C2244u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1716, R(0));
        R(3) = R(31) + 1720;
        BL(0x809C2254u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1784);
        R(3) = R(30);
        BL(0x809C2260u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EBC_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x809C2290: daEnBlockCloud_c::create (vtable 0x80ADB924 + 0x8) */
static void ebc_create(GM_CTX) {
    I2_FN(0x809C2290u);
    R(5) = 0x80430000u;
    R(6) = 0x80430000u;
    R(0) = 0;
    NV_R(31, EBC_RO_E3D8);
    NV_R(30, R(3));
    LFS(0, R(31) + 4);
    R(4) = R(30) + 1928;
    LFS(4, R(3) + AC_POS_X);
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Z);
    gm_set_u32(R(3) + 1956, R(0));
    gm_set_u32(R(3) + 1960, R(0));
    STFS(R(3) + 1928, 4);
    STFS(R(3) + 1932, 3);
    STFS(R(3) + 1936, 2);
    STFS(R(3) + 1952, 1);
    STFS(R(3) + 1560, 0);
    STFS(R(3) + 1564, 0);
    STFS(R(3) + 1568, 0);
    R(5) = gm_u32(R(5) - 24120);
    R(3) = gm_u32(D_80429FC8);
    R(5) = gm_u8(R(5) + 4622);
    BL(0x809C2308u, fn_800D0520);
    if (CMPS(R(3), 1) == 0) {
        R(3) = 2;
        return;
    }
    R(0) = R(3) - 3;
    if (CMPU(R(0), 0x2u) <= 0) {
        R(3) = 2;
        return;
    }
    R(3) = R(30);
    BL(0x809C2334u, hle_fn_3_1F860);
    LFS(3, R(31) + 8);
    R(3) = R(30);
    LFS(0, R(31) + 12);
    LFS(2, R(31) + 4);
    FS(0, F(0) * F(3));
    STFS(R(30) + AC_SCALE_X, 3);
    LFS(1, R(30) + AC_POS_Y);
    STFS(R(30) + AC_SCALE_Y, 3);
    STFS(R(30) + AC_SCALE_Z, 3);
    STFS(R(30) + 208, 2);
    STFS(R(30) + 212, 0);
    BL(0x809C2364u, hle_blockInit__15daEnBlockMain_cFf);
    LFS(4, R(31) + 16);
    LFS(3, R(31) + 20);
    LFS(2, R(31) + 24);
    LFS(1, R(31) + 28);
    R(11) = DAENBLOCKMAIN_C_OPHYSICSCALLBACK;
    LFS(0, R(31) + 4);
    R(10) = DAENBLOCKMAIN_C_OPHYSICSCA_0E70;
    R(9) = DAENBLOCKMAIN_C_OPHYSICSCA_1010;
    STFS(R(30) + 1916, 4);
    R(7) = gm_u8(R(30) + 911);
    R(4) = R(30);
    STFS(R(30) + 1920, 4);
    R(3) = R(30) + 1332;
    R(5) = R(30) + 1888;
    R(8) = R(30) + 1916;
    STFS(R(30) + 1924, 4);
    R(6) = 3;
    STFS(R(30) + 1888, 3);
    STFS(R(30) + 1892, 2);
    STFS(R(30) + 1896, 1);
    STFS(R(30) + 1900, 0);
    gm_set_u32(R(30) + 1904, R(11));
    gm_set_u32(R(30) + 1908, R(10));
    gm_set_u32(R(30) + 1912, R(9));
    BL(0x809C23D4u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 609;
    R(6) = DAENBLOCKMAIN_C_PHYSICSCALLBACK1;
    R(5) = DAENBLOCKMAIN_C_PHYSICSCALLBACK2;
    R(4) = DAENBLOCKMAIN_C_PHYSICSCALLBACK3;
    gm_set_u32(R(30) + 1540, R(0));
    R(3) = R(30) + 1332;
    gm_set_u32(R(30) + 1408, R(6));
    gm_set_u32(R(30) + 1412, R(5));
    gm_set_u32(R(30) + 1416, R(4));
    BL(0x809C2408u, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBC_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809C2424u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809C2440: daEnBlockCloud_c::execute (vtable 0x80ADB924 + 0x20) */
static void ebc_execute(GM_CTX) {
    I2_FN(0x809C2440u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C2468u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 1932);
    R(3) = R(31) + 1332;
    LFS(0, R(31) + 1564);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
    BL(0x809C2480u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809C2488u, hle_blockUpdate__15daEnBlockMain_cFv);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C249Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBC_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C24B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x809C24D0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C24F0: daEnBlockCloud_c::draw (vtable 0x80ADB924 + 0x2C) */
static void ebc_draw(GM_CTX) {
    I2_FN(0x809C24F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, F_12_E3F4);
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    FS(2, F(2) + F(0));
    LFS(3, R(3) + AC_POS_Z);
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = R(3) + 1840;
    STFS(sp + 28, 1);
    STFS(sp + 36, 3);
    STFS(sp + 32, 2);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x809C2548u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 1840;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809C255Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 1840;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809C2570u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 1840;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809C2584u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1720;
    R(4) = R(31) + 1840;
    BL(0x809C2590u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1720;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809C259Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1720;
    R(4) = 0;
    BL(0x809C25A8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1720;
    R(5) = sp + 40;
    R(4) = 0;
    BL(0x809C25B8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 84);
    R(3) = R(31) + 1720;
    LFS(1, sp + 68);
    LFS(0, sp + 52);
    STFS(R(31) + 1940, 0);
    STFS(R(31) + 1944, 1);
    STFS(R(31) + 1948, 2);
    R(12) = gm_u32(R(31) + 1720);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C25E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 92));
    R(3) = 1;
}

/* 0x809C2600: daEnBlockCloud_c::doDelete (vtable 0x80ADB924 + 0x14) */
static void ebc_doDelete(GM_CTX) {
    I2_FN(0x809C2600u);
    R(3) = R(3) + 1332;
    BL(0x809C2614u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x809C2630: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ebc_createModel_2630(GM_CTX) {
    I2_FN(0x809C2630u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EBC_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1688;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809C2670u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x809C2688u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1716, R(3));
    R(3) = R(29) + 1716;
    R(4) = R(31) + 36;
    BL(0x809C2698u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1720;
    R(4) = sp + 16;
    R(5) = R(29) + 1688;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809C26BCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1720;
    BL(0x809C26C4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1716;
    R(4) = R(31) + 48;
    BL(0x809C26D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1784;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1688;
    R(7) = 0;
    BL(0x809C26F4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1784;
    R(4) = R(29) + 1720;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x809C270Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1720;
    LFS(1, F_1_E3E8);
    R(4) = R(29) + 1784;
    BL(0x809C2720u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1688;
    BL(0x809C2728u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809C2750: probably an effect created; calls blockResult__15daEnBlockMain_cFv, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, fn_800D0470, fn_80068BC0 ..; fields + 4, + 96, + 172, + 176, + 180, + 916, + 1960 (by use) */
static void ebc_effect_2750(GM_CTX) {
    I2_FN(0x809C2750u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C277Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBC_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C2794u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x809C27ACu, hle_blockResult__15daEnBlockMain_cFv);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x1u) == 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE_D;
                ctx->ctr = R(12);
                { ctx->lr = 0x809C27D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 2;
                R(0) = 0;
                gm_set_u8(R(30) + 1674, (uint8_t)R(3));
                gm_set_u8(R(30) + 1673, (uint8_t)R(0));
            } else {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = DAENBLOCKMAIN_C_STATEID_DO_2B34;
                ctx->ctr = R(12);
                { ctx->lr = 0x809C2808u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 1;
                gm_set_u8(R(30) + 1674, (uint8_t)R(0));
                gm_set_u8(R(30) + 1673, (uint8_t)R(0));
            }
            R(5) = R(30) + 1940;
            R(3) = EBC_DATA_B910;
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            BL(0x809C2830u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(30) + AC_POS_X;
            BL(0x809C2844u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 634;
            R(6) = 0;
            BL(0x809C2858u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(3) = 0x80430000u;
            R(6) = 0x80430000u;
            R(5) = gm_u32(SCSTAGE_P);
            R(4) = R(30) + 1928;
            R(3) = gm_u32(D_80429FC8);
            R(6) = 0;
            R(5) = gm_u8(R(5) + 4622);
            R(7) = gm_u32(R(30) + 1960);
            BL(0x809C287Cu, fn_800D0470);
            R(0) = 4;
            gm_set_u32(R(30) + 1964, R(0));
            R(3) = 0x80430000u;
            LFS(0, R(30) + AC_POS_Z);
            LFS(1, R(30) + AC_POS_Y);
            LFS(2, R(30) + AC_POS_X);
            STFS(sp + 16, 2);
            R(3) = gm_u32(R(3) - 25272);
            STFS(sp + 20, 1);
            STFS(sp + 24, 0);
            BL(0x809C28A8u, hle_fn_80068BC0);
            R(3) = 0x80AD0000u;
            LFS(2, sp + 20);
            LFS(0, F_8_E3E4);
            R(3) = sp + 16;
            STFS(sp + 24, 1);
            FS(0, F(2) + F(0));
            STFS(sp + 20, 0);
            R(0) = gm_u32(R(30) + FB_PARAM);
            R(4) = R(0) & 0xFu;
            R(5) = rotl32(R(0), 28) & 0xFu;
            BL(0x809C28D4u, hle_fn_3_932F0);
        }
    }
}

/* 0x809C28F0: not read further (by use): calls Delete__13dStageActor_cFUc; fields + 220, + 1964 */
static void ebc_c28f0(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + AC_SCALE_X);
    LFS(1, F_0_05);
    LFS(0, F_0_E3DC);
    FS(1, F(2) - F(1));
    STFS(R(3) + AC_SCALE_X, 1);
    if (wm_fle(GM_PASS, 1, 0)) {
        STFS(R(3) + 220, 0);
    }
    R(4) = gm_u32(R(3) + 1964);
    LFS(0, R(3) + 220);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    STFS(R(3) + 224, 0);
    STFS(R(3) + 228, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1964, R(0));
    }
    R(0) = gm_u32(R(3) + 1964);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x809C2950: (empty; no StateID or vtable here refers to it) (by use) */
static void ebc_noop_c2950(GM_CTX) {
    return;
}

/* 0x809C2960: not read further (by use): no calls; fields + 96 */
static void ebc_c2960(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBC_SID_HITWAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809C2980: a tail call to fn_3_1FB90 (no StateID or vtable here refers to it) (by use) */
static void ebc_thunk_c2980(GM_CTX) {
    hle_fn_3_1FB90(ctx, base); return;
}

/* 0x809C2990: a tail call to fn_3_1FB90 (no StateID or vtable here refers to it) (by use) */
static void ebc_thunk_c2990(GM_CTX) {
    hle_fn_3_1FB90(ctx, base); return;
}

/* 0x809C29A0: daEnBlockCloud_c::initializeState_Wait (its StateID's, sinit) */
static void ebc_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809C29B0: daEnBlockCloud_c::finalizeState_Wait (its StateID's, sinit) */
static void ebc_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809C29C0: daEnBlockCloud_c::executeState_Wait (its StateID's, sinit) */
static void ebc_executeState_Wait(GM_CTX) {
    I2_FN(0x809C29C0u);
    NV_R(31, R(3));
    BL(0x809C29D8u, hle_fn_3_1F980);
    R(12) = gm_u32(R(31) + 1720);
    R(3) = R(31) + 1720;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C29ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809C2A00: daEnBlockCloud_c::initializeState_HitWait (its StateID's, sinit) */
static void ebc_initializeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C2A10: daEnBlockCloud_c::finalizeState_HitWait (its StateID's, sinit) */
static void ebc_finalizeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C2A20: daEnBlockCloud_c::executeState_HitWait (its StateID's, sinit) */
static void ebc_executeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C2A30: daEnBlockCloud_c::dtor (vtable 0x80ADB924 + 0x48) */
static void ebc_dtor(GM_CTX) {
    I2_FN(0x809C2A30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x6F8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809C2A64u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1720;
        R(4) = -1;
        BL(0x809C2A70u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1688;
        R(4) = -1;
        BL(0x809C2A7Cu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x809C2A90u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809C2A9Cu, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809C2AACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809C2AD0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebc_sinit(GM_CTX) {
    I2_FN(0x809C2AD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, EBC_PROFILE);
    R(3) = R(29) + 848;
    NV_R(27, gm_u32(R(29) + 848));
    R(6) = R(29) + 860;
    R(5) = R(29) + 872;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EBC_BSS_2728);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 920;
    R(10) = gm_u32(R(29) + 860);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 872);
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
    BL(0x809C2B54u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, EBC_DATA_BCB4);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809C0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 11408;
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
    BL(0x809C2BBCu, __register_global_object_809A2E40);
    R(3) = R(29) + 884;
    R(6) = R(29) + 896;
    R(5) = R(29) + 908;
    NV_R(27, gm_u32(R(29) + 884));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 952;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 896);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 908);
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
    BL(0x809C2C1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 11408;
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
    BL(0x809C2C78u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809C2E10: the profile's build (EN_BLOCK_HATENA_PLAYER): new daEnBlockHatenaPlayer_c, its constructor inlined (the vtable 0x80ADBD34) */
static void ebhp_build(GM_CTX) {
    I2_FN(0x809C2E10u);
    R(3) = 1800;
    BL(0x809C2E28u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C2E38u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C2E4Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1688;
        R(4) = EBHP_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C2E60u, __ct__12TileRendererFv_800145B0);
        R(0) = 0;
        gm_set_u32(R(31) + 1724, R(0));
        gm_set_u32(R(31) + 1728, R(0));
    }
    R(3) = R(31);
}

/* 0x809C2E90: the profile's build (EN_BLOCK_RENGA_PLAYER): new daEnBlockHatenaPlayer_c, as 0x809C2E10's (the same code) */
static void ebhp_build_player(GM_CTX) {
    I2_FN(0x809C2E90u);
    R(3) = 1800;
    BL(0x809C2EA8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C2EB8u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C2ECCu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1688;
        R(4) = EBHP_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C2EE0u, __ct__12TileRendererFv_800145B0);
        R(0) = 0;
        gm_set_u32(R(31) + 1724, R(0));
        gm_set_u32(R(31) + 1728, R(0));
    }
    R(3) = R(31);
}

/* 0x809C2F10: daEnBlockHatenaPlayer_c::create (vtable 0x80ADBD34 + 0x8) */
static void ebhp_create(GM_CTX) {
    I2_FN(0x809C2F10u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, EBHP_RO_E400);
    NV_R(30, R(3));
    R(0) = ld16(base, (R(3) + FB_PROF_NAME));
    gm_set_u32(R(3) + 1788, R(4));
    if (CMPU(R(0), 0x234u) == 0) {
        R(0) = 2;
        gm_set_u32(R(3) + 1788, R(0));
    }
    LFS(1, R(31) + 44);
    R(5) = 0x80430000u;
    LFS(0, R(31) + 48);
    R(6) = 0x80430000u;
    LFS(4, R(31) + 40);
    R(4) = R(30) + 1772;
    R(0) = gm_u32(R(3) + 1788);
    LFS(3, R(3) + 172);
    LFS(2, R(3) + 176);
    gm_set_u32(R(3) + 1792, R(0));
    STFS(R(3) + 180, 4);
    STFS(R(3) + 1772, 3);
    STFS(R(3) + 1776, 2);
    STFS(R(3) + 1780, 4);
    STFS(R(3) + 1560, 1);
    STFS(R(3) + 1564, 1);
    STFS(R(3) + 1568, 1);
    STFS(R(3) + 220, 0);
    STFS(R(3) + 224, 0);
    STFS(R(3) + 228, 0);
    R(5) = gm_u32(R(5) - 24120);
    R(3) = gm_u32(D_80429FC8);
    R(5) = gm_u8(R(5) + 4622);
    BL(0x809C2FB0u, fn_800D0520);
    R(0) = R(3) - 1;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(0) = 3;
        gm_set_u32(R(30) + 1788, R(0));
    } else {
        R(0) = R(3) - 3;
        if (CMPU(R(0), 0x2u) <= 0) {
            R(3) = 2;
            return;
        }
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24708);
        R(0) = gm_u8(R(3) + 36);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 3;
            gm_set_u32(R(30) + 1788, R(0));
        }
    }
    LFS(1, R(30) + AC_POS_Y);
    R(3) = R(30);
    BL(0x809C3004u, hle_blockInit__15daEnBlockMain_cFf);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = R(31) + 24;
    R(0) = rotl32(R(0), 2) & 0x4u;
    R(0) = gm_u32(R(3) + R(0));
    gm_set_u32(R(30) + 1784, R(0));
    BL(0x809C301Cu, hle_getEntryNum__9daPyMng_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(30) + 1784, R(0));
    }
    R(0) = gm_u8(R(31) + 4);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(SCSTAGE_P);
        R(3) = gm_u8(R(4) + 4620);
        R(4) = gm_u8(R(4) + 4621);
        cr_cmp_u(ctx, 0, R(3), 0xAu);
        int skip_11 = 0;
        if (CR_BIT(ctx, 0)) {
            if (CMPU(R(4), 0x2Au) < 0) skip_11 = 1;
        }
        if (!skip_11) {
            R(0) = 0;
            gm_set_u32(R(30) + 1784, R(0));
        } else {
            BL(0x809C3074u, hle_fn_800FD030);
            if (CMPS(R(3), 0) == 0) {
                R(0) = 0;
                gm_set_u32(R(30) + 1784, R(0));
            }
        }
        R(3) = R(30);
        BL(0x809C308Cu, hle_fn_3_20680);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 1784, R(0));
        }
        R(3) = DINFO_C_M_STARTGAMEINFO;
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 1784, R(0));
        }
    }
    R(0) = gm_u32(R(30) + 1788);
    LFS(6, R(30) + AC_SCALE_X);
    LFS(5, R(30) + AC_SCALE_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    LFS(4, R(30) + AC_SCALE_Z);
    LFS(3, R(31) + 52);
    LFS(2, R(31) + 56);
    LFS(1, R(31) + 60);
    LFS(0, R(31) + 44);
    STFS(R(30) + 1760, 6);
    STFS(R(30) + 1764, 5);
    STFS(R(30) + 1768, 4);
    STFS(R(30) + 1732, 3);
    STFS(R(30) + 1736, 2);
    STFS(R(30) + 1740, 1);
    STFS(R(30) + 1744, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(30) + 1748, R(0));
        gm_set_u32(R(30) + 1752, R(0));
        gm_set_u32(R(30) + 1756, R(0));
    } else {
        R(5) = DAENBLOCKMAIN_C_OPHYSICSCALLBACK;
        R(4) = DAENBLOCKMAIN_C_OPHYSICSCA_0E70;
        R(3) = D_800210F0;
        gm_set_u32(R(30) + 1748, R(5));
        gm_set_u32(R(30) + 1752, R(4));
        gm_set_u32(R(30) + 1756, R(3));
    }
    R(0) = 3;
    gm_set_u32(R(30) + 1680, R(0));
    R(7) = gm_u8(R(30) + 911);
    R(4) = R(30);
    R(3) = R(30) + 1332;
    R(5) = R(30) + 1732;
    R(8) = R(30) + 1760;
    R(6) = 3;
    BL(0x809C3158u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = gm_u32(R(30) + 1788);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    int skip_12 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1784);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 224;
            skip_12 = 1;
        }
    }
    if (!skip_12) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
        R(0) = 608;
        if (CR_BIT(ctx, 2)) {
            R(0) = 96;
        }
    }
    gm_set_u32(R(30) + 1540, R(0));
    R(3) = DAENBLOCKMAIN_C_PHYSICSCALLBACK1;
    R(5) = DAENBLOCKMAIN_C_PHYSICSCALLBACK2;
    R(4) = DAENBLOCKMAIN_C_PHYSICSCALLBACK3;
    gm_set_u32(R(30) + 1408, R(3));
    R(3) = R(30) + 1332;
    gm_set_u32(R(30) + 1412, R(5));
    gm_set_u32(R(30) + 1416, R(4));
    BL(0x809C31B8u, hle_entry__9dBg_ctr_cFv);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 1724);
    NV_R(29, gm_u32(DBG_C_M_BG_P));
    if (CMPU(R(29), R(4)) != 0) {
        if (CMPS(R(4), 0) != 0) {
            { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(4) + 100;
            R(4) = R(30) + 1724;
            BL(0x809C31ECu, hle_fn_80161800);
        }
        if (CMPS(R(29), 0) != 0) {
            { uint32_t a_ = R(29); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(29) + 100;
            R(4) = R(30) + 1724;
            BL(0x809C320Cu, hle_fn_80161750);
        }
    }
    R(3) = gm_u32(R(30) + 1724);
    R(4) = 0;
    BL(0x809C3218u, hle_getTileRendererList__7dBgGm_cFi);
    R(4) = R(30) + 1688;
    BL(0x809C3220u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
    LFS(1, R(31) + 56);
    R(5) = R(31) + 8;
    LFS(0, R(30) + AC_POS_Y);
    R(4) = 0x80430000u;
    LFS(4, R(30) + AC_POS_X);
    R(3) = 0x80430000u;
    FS(3, F(1) + F(0));
    LFS(0, R(31) + 60);
    R(7) = gm_u32(R(30) + 1788);
    R(6) = R(31) + 32;
    FS(4, F(4) - F(0));
    LFS(2, R(31) + 64);
    LFS(1, F_256);
    R(0) = rotl32(R(7), 1) & 0xFFFFFFFEu;
    LFS(0, F_80);
    FU(3) = FU(3) ^ 0x8000000000000000ull;
    FS(1, F(2) + F(1));
    R(0) = ld16(base, (R(6) + R(0)));
    FS(0, F(2) + F(0));
    LFS(2, R(30) + AC_POS_Z);
    LFS(7, R(5) + 4);
    LFS(8, R(31) + 8);
    LFS(5, R(5) + 12);
    cr_cmp_s(ctx, 0, (int32_t)R(7), 3);
    LFS(6, R(5) + 8);
    st16(base, (R(30) + 1696), R(0));
    STFS(R(30) + 1700, 4);
    STFS(R(30) + 1704, 3);
    STFS(R(30) + 1708, 2);
    STFS(R(30) + 800, 8);
    STFS(R(30) + 804, 7);
    STFS(R(30) + 792, 6);
    STFS(R(30) + 796, 5);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(30) + 824, 1);
    STFS(R(30) + 828, 1);
    STFS(R(30) + 832, 0);
    STFS(R(30) + 836, 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBHP_SID_HITWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809C32E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBHP_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809C3304u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x809C3330: daEnBlockHatenaPlayer_c::execute (vtable 0x80ADBD34 + 0x20) */
static void ebhp_execute(GM_CTX) {
    I2_FN(0x809C3330u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C3358u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 1776);
    R(3) = R(31) + 1332;
    LFS(0, R(31) + 1564);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
    BL(0x809C3370u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809C3378u, hle_blockUpdate__15daEnBlockMain_cFv);
    R(3) = 0x80AD0000u;
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, F_16_E438);
    R(4) = 0x80AD0000u;
    LFS(2, R(31) + AC_POS_X);
    R(3) = R(31) + 1688;
    FS(0, F(1) + F(0));
    LFS(1, F_8_E43C);
    LFS(3, R(31) + AC_POS_Z);
    FS(1, F(2) - F(1));
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809C33A8u, setPosition__12TileRendererFfff_800146B0);
    LFS(1, R(31) + AC_SCALE_X);
    R(3) = R(31) + 1688;
    BL(0x809C33B4u, setVars__12TileRendererFf_800146D0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809C33C0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C33E0: daEnBlockHatenaPlayer_c::draw (vtable 0x80ADBD34 + 0x2C) */
static void ebhp_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809C33F0: daEnBlockHatenaPlayer_c::doDelete (vtable 0x80ADBD34 + 0x14) */
static void ebhp_doDelete(GM_CTX) {
    I2_FN(0x809C33F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x809C341Cu, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x809C3424u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1332;
    BL(0x809C342Cu, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C3450: not read further (by use): calls getCtrlPlayer__9daPyMng_cFi */
static void ebhp_c3450(GM_CTX) {
    I2_FN(0x809C3450u);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x809C346Cu, hle_getCtrlPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 224);
            ctx->ctr = R(12);
            { ctx->lr = 0x809C3484u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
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

/* 0x809C34C0: not read further (by use): calls fn_801611C0 */
static void ebhp_c34c0(GM_CTX) {
    I2_FN(0x809C34C0u);
    LFS(1, R(4) + 0);
    LFS(2, R(4) + 4);
    BL(0x809C34D8u, hle_fn_801611C0);
    R(3) = (int16_t)R(3);
}

/* 0x809C34F0: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, sqrt__Q23EGG7Math_f_Ff */
static void ebhp_c34f0(GM_CTX) {
    I2_FN(0x809C34F0u);
    gptr sp = gm_frame_sp;
    R(3) = sp + 10;
    FU(31) = FU(1);
    NV_R(30, R(5));
    NV_R(29, R(4));
    st16(base, sp + 10, R(5));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80AD0000u);
    LFS(0, F_0_00390625_E444);
    FS(1, F(0) * F(1));
    BL(0x809C3538u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(0, F(31) * F(1));
    st16(base, sp + 8, R(30));
    R(3) = sp + 8;
    STFS(sp + 16, 0);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 7100);
    FS(1, F(0) * F(1));
    BL(0x809C3558u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(2, F(31) * F(1));
    LFS(0, sp + 16);
    FS(1, F(0) * F(0));
    STFS(sp + 20, 2);
    FS(0, F(2) * F(2));
    FS(1, F(1) + F(0));
    BL(0x809C3574u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    LFS(0, R(29) + 0);
    FU(3) = FU(1) & ~0x8000000000000000ull;
    LFS(2, R(29) + 4);
    FS(1, F(0) * F(0));
    STFS(sp + 16, 0);
    FS(0, F(2) * F(2));
    F(31) = frsp(F(3));
    STFS(sp + 20, 2);
    FS(1, F(1) + F(0));
    BL(0x809C359Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FU(0) = FU(1) & ~0x8000000000000000ull;
    F(0) = frsp(F(0));
    cr_fcmp(ctx, 0, F(31), F(0));
    R(3) = ctx->cr;
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x809C35E0: not read further (by use): calls getPlayer__9daPyMng_cFi, ebhp_c34c0, ebhp_c34f0, sqrt__Q23EGG7Math_f_Ff, getRemotePlayer__6dAudioFi, cvtSndObjctPos__6dAudioFRC7mVec3_c ..; fields + 0, + 172, + 176, + 916 */
static void ebhp_c35e0(GM_CTX) {
    I2_FN(0x809C35E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(28, R(3));
    NV_R(30, 1);
    NV_R(29, 0);
    NV_R(23, 0x80AD0000u);
    NV_R(26, 0x80350000u);
    NV_R(24, 0x80430000u);
    NV_R(25, 0x80350000u);
    NV_R(27, 0x80430000u);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(0) = gm_u8(R(31) - 25432);
        R(0) = R(30) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x809C3634u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(20, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 224);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C3650u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    LFS(2, R(20) + 172);
                    R(3) = R(28);
                    LFS(0, R(28) + AC_POS_X);
                    R(4) = sp + 16;
                    LFS(1, R(20) + 176);
                    FS(3, F(2) - F(0));
                    STFS(sp + 24, 2);
                    LFS(0, R(20) + 180);
                    STFS(sp + 32, 0);
                    FU(2) = FU(3) & ~0x8000000000000000ull;
                    STFS(sp + 28, 1);
                    F(0) = frsp(F(2));
                    STFS(sp + 16, 0);
                    LFS(0, R(28) + AC_POS_Y);
                    FS(0, F(1) - F(0));
                    FU(0) = FU(0) & ~0x8000000000000000ull;
                    F(0) = frsp(F(0));
                    STFS(sp + 20, 0);
                    BL(0x809C36A4u, hle_fn_3_206F0);
                    R(0) = R(3);
                    LFS(1, R(23) - 7096);
                    R(3) = R(28);
                    R(4) = sp + 16;
                    R(5) = (int16_t)R(0);
                    BL(0x809C36BCu, hle_fn_3_20720);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(1, sp + 16);
                        LFS(0, sp + 20);
                        FS(1, F(1) * F(1));
                        FS(0, F(0) * F(0));
                        FS(1, F(1) + F(0));
                        BL(0x809C36DCu, sqrt__Q23EGG7Math_f_Ff_802BE470);
                        FU(0) = FU(1) & ~0x8000000000000000ull;
                        R(3) = R(29);
                        F(31) = frsp(F(0));
                        BL(0x809C36ECu, getRemotePlayer__6dAudioFi_80069530);
                        NV_R(22, gm_u32(R(28) + 0));
                        NV_R(21, R(3));
                        NV_R(20, gm_u32(R(24) - 25248));
                        R(3) = sp + 8;
                        R(4) = R(28) + AC_POS_X;
                        BL(0x809C3704u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        FU(0) = fctiw_bits(F(31), 1);
                        R(3) = R(20);
                        R(5) = R(22);
                        R(8) = R(21);
                        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
                        R(6) = sp + 8;
                        R(7) = gm_u32(sp + 44);
                        R(4) = 1083;
                        R(7) = (int16_t)R(7);
                        BL(0x809C372Cu, fn_801995A0);
                        R(12) = gm_u32(R(28) + 916);
                        R(3) = R(28) + 916;
                        R(12) = gm_u32(R(12) + 40);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x809C3740u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = R(25) + 10996;
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x809C3754u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = (uint32_t)-(int32_t)R(3);
                        R(0) = R(0) | R(3);
                        R(0) = rotl32(R(0), 1) & 0x1u;
                        CR0(ctx, R(0));
                        int skip_13 = 0;
                        if (CR_BIT(ctx, 2)) {
                            R(12) = gm_u32(R(28) + 916);
                            R(3) = R(28) + 916;
                            R(12) = gm_u32(R(12) + 40);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x809C3778u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(12) = gm_u32(R(3) + 0);
                            R(4) = R(26) + 11060;
                            R(12) = gm_u32(R(12) + 20);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x809C378Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = (uint32_t)-(int32_t)R(3);
                            R(0) = R(0) | R(3);
                            R(0) = rotl32(R(0), 1) & 0x1u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) skip_13 = 1;
                        }
                        if (!skip_13) {
                            LFS(31, R(23) - 7096);
                        }
                        FU(0) = fctiw_bits(F(31), 1);
                        R(3) = gm_u32(R(27) - 23416);
                        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
                        R(4) = gm_u32(sp + 44);
                        R(4) = (int16_t)R(4);
                        BL(0x809C37B8u, fn_80196EB0);
                    }
                }
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, rotl32(R(30), 1) & 0xFEu);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 96;
}

/* 0x809C37F0: not read further (by use): calls fn_80087F40, fn_800D0470, release__9dBg_ctr_cFv, Delete__13dStageActor_cFUc; fields + 172, + 176, + 1677, + 1684, + 1792 */
static void ebhp_c37f0(GM_CTX) {
    I2_FN(0x809C37F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(6) = 1;
    R(5) = 0x80430000u;
    LFS(1, F_8_E43C);
    R(0) = 0;
    NV_R(31, R(3));
    R(4) = sp + 8;
    LFS(0, R(3) + AC_POS_X);
    FS(0, F(0) - F(1));
    STFS(sp + 8, 0);
    LFS(0, R(3) + AC_POS_Y);
    FS(0, F(1) + F(0));
    STFS(sp + 12, 0);
    R(7) = gm_u8(R(3) + 1677);
    gm_set_u8(sp + 16, (uint8_t)R(7));
    gm_set_u8(sp + 17, (uint8_t)R(6));
    gm_set_u8(sp + 18, (uint8_t)R(6));
    R(3) = gm_u8(R(3) + 1684);
    gm_set_u8(sp + 19, (uint8_t)R(3));
    R(3) = gm_u32(D_80429E18);
    st16(base, sp + 20, R(0));
    BL(0x809C3858u, fn_80087F40);
    R(3) = 0x80430000u;
    R(6) = 0x80430000u;
    R(5) = gm_u32(SCSTAGE_P);
    R(4) = R(31) + 1772;
    R(3) = gm_u32(D_80429FC8);
    R(6) = 3;
    R(5) = gm_u8(R(5) + 4622);
    R(7) = gm_u32(R(31) + 1792);
    BL(0x809C387Cu, fn_800D0470);
    R(3) = R(31) + 1332;
    BL(0x809C3884u, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    R(4) = 1;
    BL(0x809C3890u, hle_Delete__13dStageActor_cFUc);
}

/* 0x809C38B0: not read further (by use): calls ebhp_c37f0, blockResult__15daEnBlockMain_cFv, fn_800D0470, fn_80022600, fn_80022080; fields + 96, + 172, + 176, + 180, + 1548, + 1673, + 1684, + 1784 */
static void ebhp_c38b0(GM_CTX) {
    I2_FN(0x809C38B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1548);
    R(0) = R(0) & 0xEu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 3;
        R(0) = -1;
        gm_set_u8(R(3) + 1677, (uint8_t)R(4));
        gm_set_u8(R(3) + 1684, (uint8_t)R(0));
        BL(0x809C38E4u, hle_fn_3_20A20);
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C38F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBHP_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C3910u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809C3928u, hle_blockResult__15daEnBlockMain_cFv);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x1u) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE_D;
                ctx->ctr = R(12);
                { ctx->lr = 0x809C3954u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 2;
                R(0) = 0;
                gm_set_u8(R(31) + 1674, (uint8_t)R(3));
                gm_set_u8(R(31) + 1673, (uint8_t)R(0));
            } else {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = DAENBLOCKMAIN_C_STATEID_DO_2B34;
                ctx->ctr = R(12);
                { ctx->lr = 0x809C3984u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 1;
                gm_set_u8(R(31) + 1674, (uint8_t)R(0));
                gm_set_u8(R(31) + 1673, (uint8_t)R(0));
            }
            R(3) = 0x80430000u;
            R(6) = 0x80430000u;
            R(5) = gm_u32(SCSTAGE_P);
            R(4) = R(31) + 1772;
            R(3) = gm_u32(D_80429FC8);
            R(6) = 0;
            R(5) = gm_u8(R(5) + 4622);
            R(7) = gm_u32(R(31) + 1792);
            BL(0x809C39B4u, fn_800D0470);
            R(4) = gm_u32(R(31) + 1784);
            if (CMPS(R(4), 0) == 0) {
                LFS(0, R(31) + AC_POS_X);
                R(5) = 1;
                STFS(sp + 48, 0);
                R(0) = 0;
                R(3) = R(31);
                R(4) = sp + 48;
                LFS(0, R(31) + AC_POS_Y);
                STFS(sp + 52, 0);
                LFS(0, R(31) + AC_POS_Z);
                STFS(sp + 56, 0);
                R(6) = gm_u8(R(31) + 1684);
                gm_set_u8(sp + 60, (uint8_t)R(6));
                gm_set_u32(sp + 64, R(5));
                gm_set_u8(sp + 68, (uint8_t)R(0));
                gm_set_u8(sp + 69, (uint8_t)R(0));
                gm_set_u8(sp + 70, (uint8_t)R(0));
                BL(0x809C3A04u, hle_fn_80022600);
            } else {
                LFS(0, R(31) + AC_POS_Z);
                R(3) = R(31);
                LFS(1, R(31) + AC_POS_Y);
                LFS(2, R(31) + AC_POS_X);
                STFS(sp + 32, 2);
                R(5) = gm_u8(R(31) + 1673);
                STFS(sp + 12, 1);
                STFS(sp + 28, 0);
                BL(0x809C3A2Cu, hle_fn_80022080);
            }
        }
    }
}

/* 0x809C3A40: not read further (by use): no calls; fields + 96, + 1540, + 1696, + 1784, + 1788 */
static void ebhp_c3a40(GM_CTX) {
    I2_FN(0x809C3A40u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1788);
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(3) + 1784);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(3) + 96);
            R(4) = EBHP_SID_WAIT;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809C3A84u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBHP_SID_HITWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809C3AA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1540);
    R(3) = 0;
    R(5) = 50;
    R(4) = 3;
    R(0) = R(0) & 0x200u;
    CR0(ctx, R(0));
    st16(base, (R(31) + 1696), R(5));
    gm_set_u32(R(31) + 1788, R(4));
    gm_set_u32(R(31) + 1748, R(3));
    gm_set_u32(R(31) + 1752, R(3));
    gm_set_u32(R(31) + 1756, R(3));
    gm_set_u32(R(31) + 1396, R(3));
    gm_set_u32(R(31) + 1400, R(3));
    gm_set_u32(R(31) + 1404, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1540);
        R(0) = R(0) & 0xFFFFFDFFu;
        gm_set_u32(R(31) + 1540, R(0));
        return;
    }
    R(0) = gm_u32(R(31) + 1540);
    R(0) = R(0) & 0xFFFFFF7Fu;
    gm_set_u32(R(31) + 1540, R(0));
}

/* 0x809C3B10: a tail call to fn_3_20C70 (no StateID or vtable here refers to it) (by use) */
static void ebhp_thunk_c3b10(GM_CTX) {
    hle_fn_3_20C70(ctx, base); return;
}

/* 0x809C3B20: a tail call to fn_3_20C70 (no StateID or vtable here refers to it) (by use) */
static void ebhp_thunk_c3b20(GM_CTX) {
    hle_fn_3_20C70(ctx, base); return;
}

/* 0x809C3B30: daEnBlockHatenaPlayer_c::initializeState_Wait (its StateID's, sinit) */
static void ebhp_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809C3B40: daEnBlockHatenaPlayer_c::finalizeState_Wait (its StateID's, sinit) */
static void ebhp_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809C3B50: daEnBlockHatenaPlayer_c::executeState_Wait (its StateID's, sinit) */
static void ebhp_executeState_Wait(GM_CTX) {
    I2_FN(0x809C3B50u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1788);
    if (CMPS(R(0), 3) != 0) {
        BL(0x809C3B74u, hle_fn_3_20AE0);
        R(0) = gm_u32(R(31) + 1784);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x809C3B88u, hle_fn_3_20810);
        }
    }
}

/* 0x809C3BA0: daEnBlockHatenaPlayer_c::initializeState_HitWait (its StateID's, sinit) */
static void ebhp_initializeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C3BB0: daEnBlockHatenaPlayer_c::finalizeState_HitWait (its StateID's, sinit) */
static void ebhp_finalizeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C3BC0: daEnBlockHatenaPlayer_c::executeState_HitWait (its StateID's, sinit) */
static void ebhp_executeState_HitWait(GM_CTX) {
    hle_fn_3_20AE0(ctx, base); return;
}

/* 0x809C3BD0: daEnBlockHatenaPlayer_c::dtor (vtable 0x80ADBD34 + 0x48) */
static void ebhp_dtor(GM_CTX) {
    I2_FN(0x809C3BD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x6BCu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1724);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 1724;
            BL(0x809C3C20u, hle_fn_80161800);
        }
    }
    R(3) = R(30) + 1688;
    R(4) = -1;
    BL(0x809C3C2Cu, __dt__12TileRendererFv_800145F0);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 1332;
        R(4) = -1;
        BL(0x809C3C40u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809C3C4Cu, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809C3C5Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809C3C80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebhp_sinit(GM_CTX) {
    I2_FN(0x809C3C80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(4) = EBHP_RO_E400;
    R(3) = 0x80430000u;
    NV_R(29, EBHP_DATA_BCE8);
    LFS(2, R(4) + 76);
    R(6) = R(29) + 16;
    LFS(1, R(4) + 80);
    LFS(0, R(4) + 84);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(28, EBHP_BSS_27A8);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_EBHP_C3EA0;
    R(5) = R(28) + 0;
    STFS(sp + 80, 2);
    R(3) = 0;
    STFS(sp + 84, 1);
    STFS(sp + 88, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x809C3CF4u, __register_global_object_809A2E40);
    R(7) = R(29) + 824;
    R(6) = R(29) + 836;
    R(5) = R(29) + 848;
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(OBJ_INIT_G));
    R(4) = R(29) + 896;
    NV_R(27, gm_u32(R(29) + 824));
    R(3) = R(28) + 32;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 836);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 848);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x809C3D60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 32;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, EBHP_DATA_C0BC);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809C0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 16128;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 16;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x809C3DC8u, __register_global_object_809A2E40);
    R(3) = R(29) + 860;
    R(6) = R(29) + 872;
    R(5) = R(29) + 884;
    NV_R(27, gm_u32(R(29) + 860));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 936;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 96;
    R(10) = gm_u32(R(29) + 872);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 884);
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
    BL(0x809C3E28u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 96;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 16128;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 80;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 96, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809C3E84u, __register_global_object_809A2E40);
    R(11) = sp + 128;
}

/* 0x809C3EA0: not read further (by use): calls __destroy_arr */
static void ebhp_c3ea0(GM_CTX) {
    R(3) = EBHP_DATA_BCF8;
    R(5) = 36;
    R(4) = FN_EBHP_C3EC0;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x809C3EC0: not read further (by use): calls __dl__FPv */
static void ebhp_c3ec0(GM_CTX) {
    I2_FN(0x809C3EC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809C3EE8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x809C4080: the profile's build (EN_BLOCK_SOROBAN): new daEnBlockSoroban_c, its constructor inlined (the vtable 0x80ADC158) */
static void ebs_build(GM_CTX) {
    I2_FN(0x809C4080u);
    R(3) = 1944;
    BL(0x809C40A0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C40B0u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809C40C4u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(30) + 1688;
        R(4) = EBS_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809C40D8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1716, R(31));
        R(3) = R(30) + 1720;
        BL(0x809C40E8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1784);
        R(3) = R(29);
        BL(0x809C40F4u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EBS_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1840, R(31));
        R(3) = R(30) + 1856;
        gm_set_u32(R(30) + 1844, R(4));
        gm_set_u32(R(30) + 1848, R(31));
        gm_set_u32(R(30) + 1852, R(31));
        BL(0x809C4120u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1844, R(3));
        gm_set_u32(R(30) + 1884, R(31));
    }
    R(3) = R(30);
}

/* 0x809C4150: daEnBlockSoroban_c::create (vtable 0x80ADC158 + 0x8) */
static void ebs_create(GM_CTX) {
    I2_FN(0x809C4150u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBS_RO_E460);
    NV_R(30, R(3));
    BL(0x809C4174u, hle_fn_3_216C0);
    LFS(0, R(31) + 4);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    LFS(1, R(30) + AC_POS_Y);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x809C4190u, hle_blockInit__15daEnBlockMain_cFf);
    LFS(2, R(31) + 4);
    LFS(1, R(31) + 8);
    LFS(0, R(31) + 12);
    R(11) = DAENBLOCKMAIN_C_OPHYSICSCALLBACK;
    R(10) = DAENBLOCKMAIN_C_OPHYSICSCA_0E70;
    R(9) = DAENBLOCKMAIN_C_OPHYSICSCA_1010;
    STFS(R(30) + 1916, 2);
    R(7) = gm_u8(R(30) + 911);
    R(4) = R(30);
    STFS(R(30) + 1920, 2);
    R(3) = R(30) + 1332;
    R(5) = R(30) + 1888;
    R(8) = R(30) + 1916;
    STFS(R(30) + 1924, 2);
    R(6) = 3;
    STFS(R(30) + 1888, 1);
    STFS(R(30) + 1892, 0);
    STFS(R(30) + 1896, 0);
    STFS(R(30) + 1900, 1);
    gm_set_u32(R(30) + 1904, R(11));
    gm_set_u32(R(30) + 1908, R(10));
    gm_set_u32(R(30) + 1912, R(9));
    BL(0x809C41F8u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 608;
    R(6) = DAENBLOCKMAIN_C_PHYSICSCALLBACK1;
    R(5) = DAENBLOCKMAIN_C_PHYSICSCALLBACK2;
    R(4) = DAENBLOCKMAIN_C_PHYSICSCALLBACK3;
    gm_set_u32(R(30) + 1540, R(0));
    R(3) = R(30) + 1332;
    gm_set_u32(R(30) + 1408, R(6));
    gm_set_u32(R(30) + 1412, R(5));
    gm_set_u32(R(30) + 1416, R(4));
    BL(0x809C422Cu, hle_entry__9dBg_ctr_cFv);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(0) = gm_u8(R(3) + 13);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        R(3) = R(30) + 1844;
        { uint32_t ea_ = (R(31) + 16); FU(1) = ld64(base, ea_); }
        R(4) = 0;
        gm_set_u32(sp + 8, R(0));
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(1, F(0) - F(1));
        BL(0x809C4268u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, R(30) + 1824);
        R(3) = R(30) + 1784;
        BL(0x809C4274u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBS_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809C4290u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809C42B0: daEnBlockSoroban_c::execute (vtable 0x80ADC158 + 0x20) */
static void ebs_execute(GM_CTX) {
    I2_FN(0x809C42B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809C42C8u, hle_fn_3_21940);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C42DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809C42E4u, hle_fn_3_21870);
    R(3) = R(31) + 1332;
    BL(0x809C42ECu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809C42F4u, hle_fn_3_215B0);
    R(3) = R(31);
    BL(0x809C42FCu, hle_blockUpdate__15daEnBlockMain_cFv);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809C4308u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C4320: daEnBlockSoroban_c::draw (vtable 0x80ADC158 + 0x2C) */
static void ebs_draw(GM_CTX) {
    I2_FN(0x809C4320u);
    { uint32_t ea_ = R(3) + 1720; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C433Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809C4350: daEnBlockSoroban_c::doDelete (vtable 0x80ADC158 + 0x14) */
static void ebs_doDelete(GM_CTX) {
    I2_FN(0x809C4350u);
    R(3) = R(3) + 1332;
    BL(0x809C4364u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x809C4380: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebs_calcModel_4380(GM_CTX) {
    I2_FN(0x809C4380u);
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
    BL(0x809C43D4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809C43E8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809C43FCu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809C4410u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809C4424u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1720;
    R(4) = R(31) + 124;
    BL(0x809C4430u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1720;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x809C443Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1720;
    R(4) = 0;
    BL(0x809C4448u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1720;
    R(5) = sp + 40;
    R(4) = 1;
    BL(0x809C4458u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 84);
    LFS(1, sp + 68);
    LFS(0, sp + 52);
    STFS(R(31) + 1928, 0);
    STFS(R(31) + 1932, 1);
    STFS(R(31) + 1936, 2);
}

/* 0x809C4490: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1720, + 1824, + 1840 (by use) */
static void ebs_createModel_4490(GM_CTX) {
    I2_FN(0x809C4490u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, EBS_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1688;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809C44D4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 40;
    R(3) = R(3) + 4;
    BL(0x809C44ECu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1716, R(3));
    R(3) = R(28) + 1716;
    R(4) = R(29) + 60;
    BL(0x809C44FCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1720;
    R(4) = sp + 24;
    R(5) = R(28) + 1688;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x809C4520u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1720;
    BL(0x809C4528u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1716;
    R(4) = R(29) + 72;
    BL(0x809C4534u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1784;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1688;
    R(7) = 0;
    BL(0x809C4558u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28) + 1784;
    R(4) = R(28) + 1720;
    R(5) = sp + 32;
    R(6) = 1;
    BL(0x809C4570u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1720;
    LFS(1, F_1_E464);
    R(4) = R(28) + 1784;
    BL(0x809C4584u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(28) + 1824);
    R(3) = R(28) + 1784;
    BL(0x809C4590u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(28) + 1716;
    R(4) = R(29) + 60;
    BL(0x809C459Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1840, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 1688;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1844;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x809C45C4u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1840);
    R(3) = R(28) + 1844;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(28) + 1720;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x809C45E4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1720);
    R(3) = R(28) + 1720;
    R(4) = R(28) + 1844;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C45FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1844;
    LFS(1, F_0_E478);
    R(4) = 0;
    BL(0x809C4610u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1688;
    BL(0x809C4618u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809C4640: probably an effect created; calls getFrameForEntry__Q23m3d11anmTexPat_cFi, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, setFrameForEntry__Q23m3d11anmTexPat_cFfi; fields + 1928, + 1932 (by use) */
static void ebs_effect_4640(GM_CTX) {
    I2_FN(0x809C4640u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    R(3) = R(3) + 1844;
    R(5) = gm_u32(ACTORMNG_P);
    R(4) = 0x80AD0000u;
    gm_set_u32(sp + 24, R(0));
    R(0) = gm_u8(R(5) + 13);
    { uint32_t ea_ = (R(4) - 7056); FU(1) = ld64(base, ea_); }
    R(4) = 0;
    R(0) = (int8_t)R(0);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x809C4698u, hle_getFrameForEntry__Q23m3d11anmTexPat_cFi);
    cr_fcmp(ctx, 0, F(31), F(1));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(1, R(31) + 1932);
        LFS(2, R(31) + 1928);
        LFS(0, F_5500);
        R(3) = EBS_DATA_C148;
        STFS(sp + 8, 2);
        R(5) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        STFS(sp + 12, 1);
        R(7) = 0;
        STFS(sp + 16, 0);
        BL(0x809C46D8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        FU(1) = FU(31);
        R(3) = R(31) + 1844;
        R(4) = 0;
        BL(0x809C46E8u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
}

/* 0x809C4710: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv; fields + 1940 */
static void ebs_c4710(GM_CTX) {
    I2_FN(0x809C4710u);
    NV_R(31, 0x80AD0000u);
    LFS(0, F_0_E478);
    NV_R(30, R(3));
    LFS(1, R(3) + 1940);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 1720; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C474Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + 1784;
        BL(0x809C4754u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(31) - 7048);
            STFS(R(30) + 1940, 0);
        }
    }
}

/* 0x809C4780: probably an effect created; calls blockResult__15daEnBlockMain_cFv, getPlayer__9daPyMng_cFi, getFrameForEntry__Q23m3d11anmTexPat_cFi, setFrameForEntry__Q23m3d11anmTexPat_cFfi, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, setCurrentFrame__Q23m3d6fanm_cFf ..; fields + 96, + 916, + 1684, + 1928, + 1932 (by use) */
static void ebs_effect_4780(GM_CTX) {
    I2_FN(0x809C4780u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBS_RO_E460);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C47C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBS_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C47DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x809C47F4u, hle_blockResult__15daEnBlockMain_cFv);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x1u) == 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE;
                ctx->ctr = R(12);
                { ctx->lr = 0x809C4820u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 2;
                R(0) = 0;
                gm_set_u8(R(30) + 1674, (uint8_t)R(3));
                gm_set_u8(R(30) + 1673, (uint8_t)R(0));
            } else {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = DAENBLOCKMAIN_C_STATEID_DOWNMOVE;
                ctx->ctr = R(12);
                { ctx->lr = 0x809C4850u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 1;
                gm_set_u8(R(30) + 1674, (uint8_t)R(0));
                gm_set_u8(R(30) + 1673, (uint8_t)R(0));
            }
            R(3) = gm_u8(R(30) + 1684);
            R(3) = (int8_t)R(3);
            BL(0x809C4868u, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0x80430000u;
                R(4) = gm_u32(R(4) - 25280);
                R(0) = gm_u8(R(4) + 13);
                R(0) = (int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(R(4) + 15, (uint8_t)R(0));
                }
                R(5) = gm_u32(R(3) + 5332);
                R(3) = R(30) + 1844;
                R(4) = 0;
                R(0) = R(5) + 1;
                NV_R(28, (int8_t)R(0));
                BL(0x809C48A4u, hle_getFrameForEntry__Q23m3d11anmTexPat_cFi);
                R(0) = R(28) ^ 0x80000000u;
                NV_R(29, 0x43300000u);
                gm_set_u32(sp + 44, R(0));
                FU(31) = FU(1);
                { uint32_t ea_ = (R(31) + 16); FU(1) = ld64(base, ea_); }
                R(3) = R(30) + 1844;
                gm_set_u32(sp + 40, R(29));
                R(4) = 0;
                { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
                FS(1, F(0) - F(1));
                BL(0x809C48D0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
                R(0) = R(28) ^ 0x80000000u;
                gm_set_u32(sp + 52, R(0));
                R(4) = 0x80430000u;
                { uint32_t ea_ = (R(31) + 16); FU(1) = ld64(base, ea_); }
                gm_set_u32(sp + 48, R(29));
                R(3) = gm_u32(R(4) - 25280);
                { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
                gm_set_u8(R(3) + 13, (uint8_t)R(28));
                FS(0, F(0) - F(1));
                R(3) = gm_u32(R(4) - 25280);
                R(0) = gm_u8(R(30) + 1684);
                cr_fcmp(ctx, 0, F(31), F(0));
                gm_set_u8(R(3) + 14, (uint8_t)R(0));
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, R(30) + 1932);
                    LFS(2, R(30) + 1928);
                    R(3) = EBS_DATA_C148;
                    LFS(0, R(31) + 28);
                    R(5) = sp + 24;
                    STFS(sp + 24, 2);
                    R(4) = 0;
                    R(6) = 0;
                    R(7) = 0;
                    STFS(sp + 28, 1);
                    STFS(sp + 32, 0);
                    BL(0x809C493Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                    LFS(1, R(31) + 24);
                    cr_fcmp(ctx, 0, F(31), F(1));
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, R(31) + 4);
                        R(3) = R(30) + 1784;
                        STFS(R(30) + 1940, 0);
                        BL(0x809C4958u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    } else {
                        R(3) = gm_u8(R(30) + 1684);
                        R(3) = (int8_t)R(3);
                        BL(0x809C4968u, getRemotePlayer__6dAudioFi_80069530);
                        R(4) = 0x80430000u;
                        NV_R(29, R(3));
                        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                        R(3) = sp + 16;
                        R(4) = R(30) + AC_POS_X;
                        BL(0x809C4980u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(31);
                        R(6) = R(29);
                        R(5) = sp + 16;
                        R(4) = 679;
                        BL(0x809C4994u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    }
                    R(3) = gm_u8(R(30) + 1684);
                    R(3) = (int8_t)R(3);
                    BL(0x809C49A0u, getRemotePlayer__6dAudioFi_80069530);
                    R(4) = 0x80430000u;
                    NV_R(29, R(3));
                    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(3) = sp + 8;
                    R(4) = R(30) + AC_POS_X;
                    BL(0x809C49B8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(31);
                    R(6) = R(29);
                    R(5) = sp + 8;
                    R(4) = 678;
                    BL(0x809C49CCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                }
            }
        }
    }
}

/* 0x809C4A00: not read further (by use): no calls; fields + 96, + 1584 */
static void ebs_c4a00(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 1584);
    LFS(0, F_1_E464);
    STFS(R(3) + AC_POS_Y, 1);
    R(4) = EBS_SID_WAIT;
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809C4A40: not read further (by use): calls ebs_c4a00; fields + 176, + 1584 */
static void ebs_c4a40(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    if (!wm_fge(GM_PASS, 1, 0)) return;
    hle_fn_3_21C30(ctx, base); return;
}

/* 0x809C4A58: (empty; no StateID or vtable here refers to it) (by use) */
static void ebs_noop_c4a58(GM_CTX) {
    return;
}

/* 0x809C4A60: not read further (by use): calls ebs_c4a00; fields + 176, + 1584 */
static void ebs_c4a60(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    if (!wm_fle(GM_PASS, 1, 0)) return;
    hle_fn_3_21C30(ctx, base); return;
}

/* 0x809C4A78: (empty; no StateID or vtable here refers to it) (by use) */
static void ebs_noop_c4a78(GM_CTX) {
    return;
}

/* 0x809C4A80: daEnBlockSoroban_c::initializeState_Wait (its StateID's, sinit) */
static void ebs_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809C4A90: daEnBlockSoroban_c::finalizeState_Wait (its StateID's, sinit) */
static void ebs_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809C4AA0: daEnBlockSoroban_c::executeState_Wait (its StateID's, sinit) */
static void ebs_executeState_Wait(GM_CTX) {
    hle_fn_3_219B0(ctx, base); return;
}

/* 0x809C4AB0: daEnBlockSoroban_c::dtor (vtable 0x80ADC158 + 0x48) */
static void ebs_dtor(GM_CTX) {
    I2_FN(0x809C4AB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1844;
        BL(0x809C4AE0u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x6F8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809C4AF0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1720;
        R(4) = -1;
        BL(0x809C4AFCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1688;
        R(4) = -1;
        BL(0x809C4B08u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x809C4B1Cu, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809C4B28u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809C4B38u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809C4B60: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebs_sinit(GM_CTX) {
    I2_FN(0x809C4B60u);
    gptr sp = gm_frame_sp;
    R(7) = EBS_PROFILE;
    R(3) = R(7) + 880;
    R(6) = R(7) + 892;
    R(5) = R(7) + 904;
    R(4) = R(7) + 916;
    NV_R(29, 0x80B10000u);
    NV_R(30, gm_u32(R(7) + 880));
    R(10) = gm_u32(R(7) + 892);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 10312;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 904);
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
    BL(0x809C4BE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 10312;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, EBS_DATA_C4A8);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_809C4C70;
    R(9) = gm_u32(sp + 24);
    R(5) = EBS_BSS_2838;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 10312, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809C4C50u, __register_global_object_809A2E40);
}

/* 0x809C4DF0: the profile's build (EN_BLOCK_STAFFROLL): new daEnBlockStaffRoll_c, its constructor inlined (the vtable 0x80ADC694) */
static void en_build(GM_CTX) {
    I2_FN(0x809C4DF0u);
    gptr sp = gm_frame_sp;
    R(3) = 2056;
    BL(0x809C4E10u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C4E20u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809C4E34u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(29) + 1688;
        R(4) = EN_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809C4E48u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1716, R(30));
        R(3) = R(29) + 1724;
        gm_set_u32(R(29) + 1720, R(30));
        BL(0x809C4E5Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1788;
        BL(0x809C4E64u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1852, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1868;
        gm_set_u32(R(29) + 1856, R(31));
        gm_set_u32(R(29) + 1860, R(30));
        gm_set_u32(R(29) + 1864, R(30));
        BL(0x809C4E84u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1856, R(3));
        R(3) = R(29) + 1912;
        gm_set_u32(R(29) + 1896, R(30));
        gm_set_u32(R(29) + 1900, R(31));
        gm_set_u32(R(29) + 1904, R(30));
        gm_set_u32(R(29) + 1908, R(30));
        BL(0x809C4EA8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1900, R(3));
        gm_set_u32(R(29) + 1940, R(30));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809C4EE0: daEnBlockStaffRoll_c::create (vtable 0x80ADC694 + 0x8) */
static void en_create(GM_CTX) {
    I2_FN(0x809C4EE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EN_RO_E488);
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(2, R(3) + AC_POS_X);
    R(5) = R(0) & 0xFu;
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    cr_cmp_u(ctx, 0, R(5), 0x1u);
    R(4) = rotl32(R(0), 28) & 0xFFFFFFu;
    R(0) = rotl32(R(0), 4) & 0xFu;
    STFS(R(3) + 1996, 2);
    STFS(R(3) + 2000, 1);
    STFS(R(3) + 2004, 0);
    STFS(R(3) + 1984, 2);
    STFS(R(3) + 1988, 1);
    STFS(R(3) + 1992, 0);
    gm_set_u32(R(3) + 2044, R(4));
    gm_set_u32(R(3) + 2028, R(0));
    int skip_15 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = 10;
        gm_set_u32(R(3) + 2040, R(0));
        skip_15 = 1;
    }
    if (!skip_15) {
        if (CMPU(R(5), 0x2u) == 0) {
            R(0) = 0;
            gm_set_u32(R(3) + 2040, R(0));
            skip_15 = 1;
        }
        if (!skip_15) {
            if (CMPS(R(5), 0) == 0) {
                R(3) = 101;
                BL(0x809C4F74u, rndInt__8dGameComFUl_800B2EE0);
                if (CMPS(R(3), 2) <= 0) {
                    R(0) = 10;
                    gm_set_u32(R(31) + 2040, R(0));
                    skip_15 = 1;
                }
                if (!skip_15) {
                    if (CMPS(R(3), 22) <= 0) {
                        R(0) = 1;
                        gm_set_u32(R(31) + 2040, R(0));
                        skip_15 = 1;
                    }
                    if (!skip_15) {
                        R(0) = 0;
                        gm_set_u32(R(31) + 2040, R(0));
                        skip_15 = 1;
                    }
                }
            }
            if (!skip_15) {
                R(4) = 0;
                R(0) = 1;
                gm_set_u32(R(3) + 2040, R(4));
                gm_set_u32(R(3) + 2048, R(0));
            }
        }
    }
    R(3) = R(31);
    BL(0x809C4FC0u, hle_fn_3_22730);
    LFS(0, R(30) + 8);
    R(3) = R(31);
    STFS(R(31) + AC_SCALE_X, 0);
    LFS(1, R(31) + AC_POS_Y);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    BL(0x809C4FDCu, hle_blockInit__15daEnBlockMain_cFf);
    R(0) = gm_u32(R(31) + 2040);
    if (CMPS(R(0), 10) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 1675, (uint8_t)R(0));
    }
    LFS(2, R(30) + 8);
    LFS(3, R(30) + 12);
    LFS(1, R(30) + 16);
    LFS(0, R(30) + 20);
    R(11) = DAENBLOCKMAIN_C_OPHYSICSCALLBACK;
    R(10) = DAENBLOCKMAIN_C_OPHYSICSCA_0E70;
    R(9) = DAENBLOCKMAIN_C_OPHYSICSCA_1010;
    STFS(R(31) + 792, 3);
    R(4) = R(31);
    R(7) = gm_u8(R(31) + 911);
    R(3) = R(31) + 1332;
    STFS(R(31) + 796, 3);
    R(5) = R(31) + 1944;
    R(8) = R(31) + 1972;
    R(6) = 3;
    STFS(R(31) + 1972, 2);
    STFS(R(31) + 1976, 2);
    STFS(R(31) + 1980, 2);
    STFS(R(31) + 1944, 1);
    STFS(R(31) + 1948, 0);
    STFS(R(31) + 1952, 0);
    STFS(R(31) + 1956, 1);
    gm_set_u32(R(31) + 1960, R(11));
    gm_set_u32(R(31) + 1964, R(10));
    gm_set_u32(R(31) + 1968, R(9));
    BL(0x809C5064u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 608;
    R(6) = DAENBLOCKMAIN_C_PHYSICSCALLBACK1;
    R(5) = DAENBLOCKMAIN_C_PHYSICSCALLBACK2;
    R(4) = DAENBLOCKMAIN_C_PHYSICSCALLBACK3;
    gm_set_u32(R(31) + 1540, R(0));
    R(3) = R(31) + 1332;
    gm_set_u32(R(31) + 1408, R(6));
    gm_set_u32(R(31) + 1412, R(5));
    gm_set_u32(R(31) + 1416, R(4));
    BL(0x809C5098u, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EN_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809C50B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C50D0: daEnBlockStaffRoll_c::execute (vtable 0x80ADC694 + 0x20) */
static void en_execute(GM_CTX) {
    I2_FN(0x809C50D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2020);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 11;
        R(5) = 1;
        R(3) = R(3) + 1724;
        BL(0x809C5100u, hle_fn_8016A0F0);
    }
    R(0) = gm_u32(R(31) + 2024);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 1788;
        R(4) = 11;
        R(5) = 1;
        BL(0x809C511Cu, hle_fn_8016A0F0);
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C5130u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1900);
    R(3) = R(31) + 1900;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C5144u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809C514Cu, hle_GetObjectParent);
    LFS(2, R(3) + 1016);
    R(3) = R(31) + 1332;
    LFS(1, R(31) + 2000);
    LFS(0, R(31) + 1564);
    FS(1, F(1) + F(2));
    STFS(R(31) + 2000, 1);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
    BL(0x809C5170u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809C5178u, hle_fn_3_224B0);
    R(3) = R(31);
    BL(0x809C5180u, hle_blockUpdate__15daEnBlockMain_cFv);
    R(3) = R(31);
    BL(0x809C5188u, hle_fn_3_22A30);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C51A0: daEnBlockStaffRoll_c::draw (vtable 0x80ADC694 + 0x2C) */
static void en_draw(GM_CTX) {
    I2_FN(0x809C51A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C51C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EN_SID_HITWAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C51E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1724);
        R(3) = R(31) + 1724;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C5204u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 1;
        gm_set_u32(R(31) + 2020, R(0));
    } else {
        R(12) = gm_u32(R(31) + 1788);
        R(3) = R(31) + 1788;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C5224u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 1;
        gm_set_u32(R(31) + 2024, R(0));
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C5250: daEnBlockStaffRoll_c::doDelete (vtable 0x80ADC694 + 0x14) */
static void en_doDelete(GM_CTX) {
    I2_FN(0x809C5250u);
    R(3) = R(3) + 1332;
    BL(0x809C5264u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x809C5280: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 916, + 2028 (by use) */
static void en_calcModel_5280(GM_CTX) {
    I2_FN(0x809C5280u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 24;
    NV_R(31, R(3));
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
    BL(0x809C52D4u, hle_fn_80064AF0);
    LFS(3, sp + 40);
    R(3) = R(31) + 124;
    LFS(2, sp + 36);
    LFS(1, sp + 32);
    BL(0x809C52E8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 26);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809C52FCu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809C5310u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 28);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809C5324u, hle_applyRotationZ__4mMtxFPs);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C5338u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EN_SID_HITWAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C5350u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1788;
        R(4) = R(31) + 124;
        BL(0x809C536Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1788;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x809C5378u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1788;
        R(4) = 0;
        BL(0x809C5384u, hle_calcWorld__Q23m3d5mdl_cFb);
    } else {
        R(3) = R(31) + 1724;
        R(4) = R(31) + 124;
        BL(0x809C5394u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1724;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x809C53A0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1724;
        R(4) = 0;
        BL(0x809C53ACu, hle_calcWorld__Q23m3d5mdl_cFb);
        R(0) = gm_u32(R(31) + 2028);
        R(4) = EN_RO_E4A0;
        R(3) = R(31);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = sp + 20;
        R(0) = gm_u32(R(4) + R(0));
        R(4) = 1;
        gm_set_u32(sp + 20, R(0));
        BL(0x809C53D4u, hle_fn_3_22620);
    }
}

/* 0x809C53F0: not read further (by use): calls fn_80168400, GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv, fn_80168480, fn_8023D300, fn_801685E0 */
static void en_c53f0(GM_CTX) {
    I2_FN(0x809C53F0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(3) + 1724;
    BL(0x809C5420u, hle_fn_80168400);
    gm_set_u32(sp + 20, R(3));
    NV_R(31, 0);
    for (;;) {
        R(3) = sp + 20;
        BL(0x809C54CCu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(31);
        R(3) = R(28) + 1724;
        BL(0x809C5438u, hle_fn_80168480);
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
        BL(0x809C5468u, hle_fn_8023D300);
        R(0) = gm_u8(R(30) + 0);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u8(sp + 12, (uint8_t)R(0));
        }
        R(0) = gm_u8(R(30) + 1);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u8(sp + 13, (uint8_t)R(0));
        }
        R(0) = gm_u8(R(30) + 2);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u8(sp + 14, (uint8_t)R(0));
        }
        R(0) = gm_u8(R(30) + 3);
        R(4) = R(31);
        gm_set_u8(sp + 15, (uint8_t)R(0));
        R(5) = R(29);
        R(3) = R(28) + 1724;
        R(6) = sp + 8;
        R(0) = gm_u32(sp + 12);
        R(7) = 0;
        gm_set_u32(sp + 8, R(0));
        BL(0x809C54C0u, hle_fn_801685E0);
        NV_R(31, R(31) + 1);
    }
}

/* 0x809C5500: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8000F1B0, fn_8000F0F0, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi ..; fields + 1724, + 2044 (by use) */
static void en_createModel_5500(GM_CTX) {
    I2_FN(0x809C5500u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(28, R(3));
    NV_R(30, EN_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1688;
    BL(0x809C5544u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    NV_R(31, 0x80430000u);
    R(5) = R(30) + 352;
    R(3) = gm_u32(D_8042A038);
    R(4) = R(30) + 380;
    R(3) = R(3) + 4;
    BL(0x809C555Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(6) = gm_u32(R(28) + 2044);
    R(0) = 0x43300000u;
    gm_set_u32(R(28) + 1716, R(3));
    R(4) = 0x80AD0000u;
    R(3) = rotl32(R(6), 28) & 0xF0000000u;
    R(5) = rotl32(R(6), 1) & 0x1u;
    R(3) = R(3) - R(5);
    gm_set_u32(sp + 64, R(0));
    R(3) = rotl32(R(3), 4) & 0xFFFFFFFFu;
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(6) = (v_ >> 4); }
    R(0) = R(3) + R(5);
    { uint32_t ea_ = (R(4) - 6992); FU(1) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 68, R(0));
    { uint64_t t_ = (uint64_t)(R(6)) + (0) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
    NV_R(29, rotl32(R(3), 2) & 0xFFFFFFFCu);
    R(3) = R(30) + 184;
    FS(31, F(0) - F(1));
    R(4) = gm_u32(R(3) + R(29));
    R(3) = R(28) + 1716;
    BL(0x809C55B4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = 105;
    R(4) = 95;
    NV_R(27, 0);
    gm_set_u8(sp + 52, (uint8_t)R(4));
    R(5) = sp + 56;
    NV_R(26, R(3));
    gm_set_u32(sp + 60, R(3));
    R(3) = sp + 60;
    R(4) = 3;
    gm_set_u8(sp + 53, (uint8_t)R(0));
    gm_set_u8(sp + 54, (uint8_t)R(0));
    gm_set_u8(sp + 55, (uint8_t)R(27));
    R(0) = gm_u32(sp + 52);
    gm_set_u32(sp + 56, R(0));
    BL(0x809C55F0u, fn_8000F1B0);
    R(4) = 30;
    R(3) = 45;
    R(0) = 40;
    gm_set_u8(sp + 40, (uint8_t)R(4));
    R(5) = sp + 44;
    R(4) = 2;
    gm_set_u8(sp + 41, (uint8_t)R(3));
    R(3) = sp + 48;
    gm_set_u8(sp + 42, (uint8_t)R(0));
    gm_set_u8(sp + 43, (uint8_t)R(27));
    R(0) = gm_u32(sp + 40);
    gm_set_u32(sp + 44, R(0));
    gm_set_u32(sp + 48, R(26));
    BL(0x809C5628u, fn_8000F0F0);
    gm_set_u32(sp + 28, R(26));
    R(3) = R(28) + 1724;
    R(4) = sp + 28;
    R(5) = R(28) + 1688;
    R(6) = 807;
    R(7) = 1;
    R(8) = 0;
    BL(0x809C5648u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1724;
    BL(0x809C5650u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(4) = R(30) + 240;
    R(3) = R(28) + 1716;
    R(4) = gm_u32(R(4) + R(29));
    BL(0x809C5660u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(27, R(3));
    R(3) = R(28) + 1856;
    R(4) = sp + 24;
    gm_set_u32(sp + 24, R(26));
    R(5) = sp + 20;
    R(6) = R(28) + 1688;
    R(7) = 0;
    R(8) = 1;
    BL(0x809C5688u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 36, R(27));
    R(3) = R(28) + 1856;
    R(4) = R(28) + 1724;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 1;
    BL(0x809C56A4u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1724;
    LFS(1, F_0_E4AC);
    R(4) = R(28) + 1856;
    BL(0x809C56B8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(31);
    R(3) = R(28) + 1856;
    R(4) = 0;
    BL(0x809C56C8u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(4) = R(30) + 296;
    R(3) = R(28) + 1716;
    R(4) = gm_u32(R(4) + R(29));
    BL(0x809C56D8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 1900;
    R(4) = sp + 16;
    gm_set_u32(sp + 16, R(26));
    R(5) = sp + 12;
    R(6) = R(28) + 1688;
    R(7) = 0;
    R(8) = 1;
    BL(0x809C5700u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 32, R(29));
    R(3) = R(28) + 1900;
    R(4) = R(28) + 1724;
    R(5) = sp + 32;
    R(6) = 0;
    R(7) = 0;
    BL(0x809C571Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1724);
    R(3) = R(28) + 1724;
    R(4) = R(28) + 1900;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C5734u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1900;
    LFS(1, F_1_E490);
    R(4) = 0;
    BL(0x809C5748u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = gm_u32(R(31) - 24520);
    R(5) = R(30) + 396;
    R(4) = R(30) + 420;
    R(3) = R(3) + 4;
    BL(0x809C575Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1720, R(3));
    R(3) = R(28) + 1720;
    R(4) = R(30) + 420;
    BL(0x809C576Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1788;
    R(4) = sp + 8;
    R(5) = R(28) + 1688;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809C578Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1788;
    BL(0x809C5794u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1688;
    BL(0x809C579Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 96;
}

/* 0x809C57C0: not read further (by use): calls __dl__FPv */
static void en_c57c0(GM_CTX) {
    I2_FN(0x809C57C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809C57E8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x809C5800: not read further (by use): calls Delete__7fBase_cFv; fields + 176 */
static void en_c5800(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80AD0000u;
    R(5) = gm_u32(R(5) - 25088);
    LFS(1, F_8_E49C);
    LFS(2, R(5) + 60);
    LFS(0, R(3) + AC_POS_Y);
    FS(1, F(1) + F(2));
    if (!wm_fge(GM_PASS, 0, 1)) return;
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x809C582C: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_c582c(GM_CTX) {
    return;
}

/* 0x809C5830: not read further (by use): calls fn_800E76A0; fields + 2040, + 2052 */
static void en_c5830(GM_CTX) {
    I2_FN(0x809C5830u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2040);
    if (CMPS(R(0), 10) == 0) {
        R(3) = 0x80430000u;
        R(5) = gm_u32(R(31) + 2052);
        R(3) = gm_u32(R(3) - 24368);
        R(4) = R(31) + 1984;
        R(6) = 1;
        BL(0x809C5868u, fn_800E76A0);
        R(0) = R(3) - 2;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(0) = 1;
            gm_set_u32(R(31) + 2040, R(0));
            R(3) = 1;
            return;
        }
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x809C58B0: not read further (by use): calls blockResult__15daEnBlockMain_cFv, GetObjectParent, fn_80087F40, fn_800D0470, release__9dBg_ctr_cFv, Delete__7fBase_cFv ..; fields + 96, + 172, + 176, + 180, + 916, + 1677, + 1684, + 2036 */
static void en_c58b0(GM_CTX) {
    I2_FN(0x809C58B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C58DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EN_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C58F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809C590Cu, hle_blockResult__15daEnBlockMain_cFv);
        NV_R(30, R(3));
        R(3) = R(31);
        BL(0x809C5918u, hle_GetObjectParent);
        R(0) = gm_u32(R(3) + 1040);
        if (CMPS(R(0), 0) != 0) {
            NV_R(30, 0);
        }
        R(3) = R(30) & 0xFFu;
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 2040);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 0x80AD0000u;
                R(3) = 0x80430000u;
                LFS(1, F_8_E49C);
                R(5) = 1;
                LFS(0, R(31) + AC_POS_X);
                R(0) = 0;
                R(3) = gm_u32(R(3) - 25064);
                R(4) = sp + 8;
                FS(0, F(0) - F(1));
                STFS(sp + 8, 0);
                LFS(0, R(31) + AC_POS_Y);
                FS(0, F(1) + F(0));
                STFS(sp + 12, 0);
                R(6) = gm_u8(R(31) + 1677);
                gm_set_u8(sp + 16, (uint8_t)R(6));
                gm_set_u8(sp + 17, (uint8_t)R(5));
                gm_set_u8(sp + 18, (uint8_t)R(5));
                R(5) = gm_u8(R(31) + 1684);
                gm_set_u8(sp + 19, (uint8_t)R(5));
                st16(base, sp + 20, R(0));
                BL(0x809C5990u, fn_80087F40);
                R(3) = 0x80430000u;
                R(6) = 0x80430000u;
                R(5) = gm_u32(SCSTAGE_P);
                R(4) = R(31) + 1984;
                R(3) = gm_u32(D_80429FC8);
                R(6) = 3;
                R(5) = gm_u8(R(5) + 4622);
                R(7) = gm_u32(R(31) + 2036);
                BL(0x809C59B4u, fn_800D0470);
                R(3) = R(31) + 1332;
                BL(0x809C59BCu, hle_release__9dBg_ctr_cFv);
                R(3) = R(31);
                BL(0x809C59C4u, hle_Delete__7fBase_cFv);
            } else {
                if (CMPU(R(3), 0x1u) == 0) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE_D;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809C59ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = 2;
                    R(0) = 0;
                    gm_set_u8(R(31) + 1674, (uint8_t)R(3));
                    gm_set_u8(R(31) + 1673, (uint8_t)R(0));
                } else {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = DAENBLOCKMAIN_C_STATEID_DO_2B34;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809C5A1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 1;
                    gm_set_u8(R(31) + 1674, (uint8_t)R(0));
                    gm_set_u8(R(31) + 1673, (uint8_t)R(0));
                }
                R(3) = R(31);
                BL(0x809C5A30u, hle_fn_3_22A60);
                LFS(0, R(31) + AC_POS_X);
                R(0) = 0;
                STFS(sp + 24, 0);
                R(3) = R(31);
                R(4) = sp + 24;
                LFS(0, R(31) + AC_POS_Y);
                STFS(sp + 28, 0);
                LFS(0, R(31) + AC_POS_Z);
                STFS(sp + 32, 0);
                R(5) = gm_u8(R(31) + 1684);
                gm_set_u8(sp + 36, (uint8_t)R(5));
                R(5) = gm_u32(R(31) + 2040);
                gm_set_u32(sp + 40, R(5));
                gm_set_u8(sp + 44, (uint8_t)R(0));
                gm_set_u8(sp + 45, (uint8_t)R(0));
                gm_set_u8(sp + 46, (uint8_t)R(0));
                BL(0x809C5A74u, hle_fn_80022600);
            }
        }
    }
}

/* 0x809C5A90: not read further (by use): calls GetObjectParent, release__9dBg_ctr_cFv, Delete__7fBase_cFv; fields + 96, + 1584, + 2040 */
static void en_c5a90(GM_CTX) {
    I2_FN(0x809C5A90u);
    R(4) = 0x80AD0000u;
    LFS(0, F_1_E490);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2040);
    LFS(1, R(3) + 1584);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
    STFS(R(3) + AC_POS_Y, 1);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    int skip_16 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_16 = 1;
    }
    int skip_17 = 0;
    if (!skip_16) {
        BL(0x809C5AD8u, hle_GetObjectParent);
        R(0) = gm_u32(R(3) + 1040);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, 1);
            skip_17 = 1;
        }
        if (!skip_17) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EN_SID_WAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x809C5B08u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_17 = 1;
        }
    }
    if (!skip_17) {
        NV_R(31, 1);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(30) + 1332;
        BL(0x809C5B20u, hle_release__9dBg_ctr_cFv);
        R(3) = R(30);
        BL(0x809C5B28u, hle_Delete__7fBase_cFv);
    }
}

/* 0x809C5B40: not read further (by use): no calls; fields + 96 */
static void en_c5b40(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EN_SID_WAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809C5B60: not read further (by use): calls en_c5a90 */
static void en_c5b60(GM_CTX) {
    R(4) = 0;
    hle_fn_3_22CC0(ctx, base); return;
}

/* 0x809C5B70: not read further (by use): calls en_c5a90 */
static void en_c5b70(GM_CTX) {
    R(4) = 1;
    hle_fn_3_22CC0(ctx, base); return;
}

/* 0x809C5B80: daEnBlockStaffRoll_c::initializeState_Wait (its StateID's, sinit) */
static void en_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809C5B90: daEnBlockStaffRoll_c::finalizeState_Wait (its StateID's, sinit) */
static void en_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809C5BA0: daEnBlockStaffRoll_c::executeState_Wait (its StateID's, sinit) */
static void en_executeState_Wait(GM_CTX) {
    R(0) = gm_u32(R(3) + 2048);
    if (CMPS(R(0), 0) != 0) return;
    hle_fn_3_22AE0(ctx, base); return;
}

/* 0x809C5BB0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_c5bb0(GM_CTX) {
    return;
}

/* 0x809C5BC0: daEnBlockStaffRoll_c::initializeState_HitWait (its StateID's, sinit) */
static void en_initializeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C5BD0: daEnBlockStaffRoll_c::finalizeState_HitWait (its StateID's, sinit) */
static void en_finalizeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C5BE0: daEnBlockStaffRoll_c::executeState_HitWait (its StateID's, sinit) */
static void en_executeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C5BF0: daEnBlockStaffRoll_c::dtor (vtable 0x80ADC694 + 0x48) */
static void en_dtor(GM_CTX) {
    I2_FN(0x809C5BF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1900;
        BL(0x809C5C20u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1856;
        R(4) = -1;
        BL(0x809C5C2Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1788;
        R(4) = -1;
        BL(0x809C5C38u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1724;
        R(4) = -1;
        BL(0x809C5C44u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1688;
        R(4) = -1;
        BL(0x809C5C50u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x809C5C64u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809C5C70u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809C5C80u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809C5CA0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void en_sinit(GM_CTX) {
    I2_FN(0x809C5CA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, EN_PROFILE);
    R(3) = R(29) + 1184;
    NV_R(27, gm_u32(R(29) + 1184));
    R(6) = R(29) + 1196;
    R(5) = R(29) + 1208;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EN_BSS_2878);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1256;
    R(10) = gm_u32(R(29) + 1196);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1208);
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
    BL(0x809C5D24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, EN_DATA_CA14);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809C0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 24160;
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
    BL(0x809C5D8Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 1220;
    R(6) = R(29) + 1232;
    R(5) = R(29) + 1244;
    NV_R(27, gm_u32(R(29) + 1220));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1292;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1232);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1244);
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
    BL(0x809C5DECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 24160;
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
    BL(0x809C5E48u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809C5FE0: the profile's build (EN_BLSWICH): new daEnBlockSwich_c, its constructor inlined (the vtable 0x80ADCA7C) */
static void enb_build(GM_CTX) {
    I2_FN(0x809C5FE0u);
    R(3) = 1792;
    BL(0x809C5FF8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C6008u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C601Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1688;
        R(4) = ENB_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C6030u, __ct__12TileRendererFv_800145B0);
        R(0) = 0;
        gm_set_u32(R(31) + 1724, R(0));
        gm_set_u32(R(31) + 1728, R(0));
    }
    R(3) = R(31);
}

/* 0x809C6060: the profile's build (EN_BLPSWICH): new daEnBlockSwich_c, as 0x809C5FE0's (the same code) */
static void enb_build_blpswich(GM_CTX) {
    I2_FN(0x809C6060u);
    R(3) = 1792;
    BL(0x809C6078u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C6088u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C609Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1688;
        R(4) = ENB_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C60B0u, __ct__12TileRendererFv_800145B0);
        R(0) = 0;
        gm_set_u32(R(31) + 1724, R(0));
        gm_set_u32(R(31) + 1728, R(0));
    }
    R(3) = R(31);
}

/* 0x809C60E0: the profile's build (EN_BLQSWICH): new daEnBlockSwich_c, as 0x809C5FE0's (the same code) */
static void enb_build_blqswich(GM_CTX) {
    I2_FN(0x809C60E0u);
    R(3) = 1792;
    BL(0x809C60F8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C6108u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C611Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1688;
        R(4) = ENB_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C6130u, __ct__12TileRendererFv_800145B0);
        R(0) = 0;
        gm_set_u32(R(31) + 1724, R(0));
        gm_set_u32(R(31) + 1728, R(0));
    }
    R(3) = R(31);
}

/* 0x809C6160: daEnBlockSwich_c::create (vtable 0x80ADCA7C + 0x8) */
static void enb_create(GM_CTX) {
    I2_FN(0x809C6160u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, ENB_RO_E4B8);
    NV_R(30, R(3));
    R(4) = ld16(base, (R(3) + FB_PROF_NAME));
    gm_set_u32(R(3) + 1784, R(0));
    if (CMPU(R(4), 0x4Eu) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1784, R(0));
    } else {
        if (CMPU(R(4), 0x4Fu) == 0) {
            R(0) = 2;
            gm_set_u32(R(3) + 1784, R(0));
        }
    }
    LFS(0, R(31) + 4);
    LFS(4, R(31) + 0);
    LFS(3, R(3) + 172);
    LFS(2, R(3) + 176);
    STFS(R(3) + 180, 4);
    LFS(1, R(30) + AC_POS_Y);
    STFS(R(3) + 1772, 3);
    STFS(R(3) + 1776, 2);
    STFS(R(3) + 1780, 4);
    STFS(R(3) + 220, 0);
    STFS(R(3) + 224, 0);
    STFS(R(3) + 228, 0);
    R(3) = R(30);
    BL(0x809C61ECu, hle_blockInit__15daEnBlockMain_cFf);
    R(3) = 0x80430000u;
    R(6) = 0x80430000u;
    R(5) = gm_u32(SCSTAGE_P);
    R(4) = R(30) + 1772;
    R(3) = gm_u32(D_80429FC8);
    R(5) = gm_u8(R(5) + 4622);
    BL(0x809C6208u, fn_800D0520);
    if (CMPS(R(3), 1) == 0) {
        R(0) = 3;
        gm_set_u32(R(30) + 1784, R(0));
    }
    R(3) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(SCSTAGE_P);
    R(3) = gm_u32(D_80429F30);
    R(4) = gm_u8(R(4) + 4622);
    LFS(1, R(30) + AC_POS_X);
    LFS(2, R(30) + AC_POS_Y);
    BL(0x809C6238u, RestoreObjectState_800B0FD0);
    R(0) = R(3) & 0xFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 3;
        gm_set_u32(R(30) + 1784, R(0));
    }
    R(0) = gm_u32(R(30) + 1784);
    LFS(4, R(31) + 4);
    LFS(3, R(31) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    LFS(2, R(31) + 12);
    LFS(1, R(31) + 16);
    LFS(0, R(31) + 20);
    STFS(R(30) + 1760, 4);
    STFS(R(30) + 1764, 4);
    STFS(R(30) + 1768, 4);
    STFS(R(30) + 1732, 3);
    STFS(R(30) + 1736, 2);
    STFS(R(30) + 1740, 1);
    STFS(R(30) + 1744, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(30) + 1748, R(0));
        gm_set_u32(R(30) + 1752, R(0));
        gm_set_u32(R(30) + 1756, R(0));
    } else {
        R(5) = DAENBLOCKMAIN_C_OPHYSICSCALLBACK;
        R(4) = DAENBLOCKMAIN_C_OPHYSICSCA_0E70;
        R(3) = DAENBLOCKMAIN_C_OPHYSICSCA_1010;
        gm_set_u32(R(30) + 1748, R(5));
        gm_set_u32(R(30) + 1752, R(4));
        gm_set_u32(R(30) + 1756, R(3));
    }
    R(7) = gm_u8(R(30) + 911);
    R(4) = R(30);
    R(3) = R(30) + 1332;
    R(5) = R(30) + 1732;
    R(8) = R(30) + 1760;
    R(6) = 3;
    BL(0x809C62D8u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u32(R(30) + 1784);
    R(6) = 608;
    if (CMPS(R(0), 3) == 0) {
        R(6) = 96;
    }
    gm_set_u32(R(30) + 1540, R(6));
    R(3) = DAENBLOCKMAIN_C_PHYSICSCALLBACK1;
    R(5) = DAENBLOCKMAIN_C_PHYSICSCALLBACK2;
    R(4) = DAENBLOCKMAIN_C_PHYSICSCALLBACK3;
    gm_set_u32(R(30) + 1408, R(3));
    R(3) = R(30) + 1332;
    gm_set_u32(R(30) + 1412, R(5));
    gm_set_u32(R(30) + 1416, R(4));
    BL(0x809C631Cu, hle_entry__9dBg_ctr_cFv);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 1724);
    NV_R(29, gm_u32(DBG_C_M_BG_P));
    if (CMPU(R(29), R(4)) != 0) {
        if (CMPS(R(4), 0) != 0) {
            { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(4) + 100;
            R(4) = R(30) + 1724;
            BL(0x809C6350u, hle_fn_80161800);
        }
        if (CMPS(R(29), 0) != 0) {
            { uint32_t a_ = R(29); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(29) + 100;
            R(4) = R(30) + 1724;
            BL(0x809C6370u, hle_fn_80161750);
        }
    }
    R(3) = gm_u32(R(30) + 1724);
    R(4) = 0;
    BL(0x809C637Cu, hle_getTileRendererList__7dBgGm_cFi);
    R(4) = R(30) + 1688;
    BL(0x809C6384u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
    LFS(1, R(31) + 12);
    LFS(0, R(30) + AC_POS_Y);
    R(0) = gm_u32(R(30) + 1784);
    FS(0, F(1) + F(0));
    LFS(2, R(30) + AC_POS_X);
    LFS(1, R(31) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    FS(1, F(2) - F(1));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(30) + 1700, 1);
    STFS(R(30) + 1704, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 50;
        st16(base, (R(30) + 1696), R(0));
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = ENB_SID_ENDWAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C63D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = 48;
        st16(base, (R(30) + 1696), R(0));
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = ENB_SID_WAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C6400u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809C6420: daEnBlockSwich_c::execute (vtable 0x80ADCA7C + 0x20) */
static void enb_execute(GM_CTX) {
    I2_FN(0x809C6420u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C6448u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1332;
    BL(0x809C6450u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x809C6458u, hle_blockUpdate__15daEnBlockMain_cFv);
    R(3) = 0x80AD0000u;
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, F_16_E4C4);
    R(4) = 0x80AD0000u;
    LFS(2, R(31) + AC_POS_X);
    R(3) = R(31) + 1688;
    FS(0, F(1) + F(0));
    LFS(1, F_8_E4C8);
    LFS(3, R(31) + AC_POS_Z);
    FS(1, F(2) - F(1));
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809C6488u, setPosition__12TileRendererFfff_800146B0);
    LFS(1, R(31) + AC_SCALE_X);
    R(3) = R(31) + 1688;
    BL(0x809C6494u, setVars__12TileRendererFf_800146D0);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C64A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ENB_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C64C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C64E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = ENB_SID_ENDWAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C64FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, gm_u32(sp + 12));
            R(3) = 1;
            return;
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x809C6518u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C6530: daEnBlockSwich_c::doDelete (vtable 0x80ADCA7C + 0x14) */
static void enb_doDelete(GM_CTX) {
    I2_FN(0x809C6530u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x809C655Cu, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x809C6564u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1332;
    BL(0x809C656Cu, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C6590: probably a sound at a position (startSound / holdSound); calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 4, + 172, + 176, + 180, + 852, + 856, + 860, + 911 (by use) */
static void enb_playSound_6590(GM_CTX) {
    I2_FN(0x809C6590u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(7) = gm_u32(R(3) + FB_PARAM);
    NV_R(30, 0x80430000u);
    R(0) = ld16(base, (R(3) + 852));
    NV_R(29, 0x80430000u);
    st16(base, (D_80429D18), R(0));
    NV_R(28, ENB_RO_E4B8);
    NV_R(31, R(30) - 25312);
    R(0) = gm_u32(R(3) + 856);
    R(8) = R(28) + 24;
    R(5) = gm_u32(R(3) + 860);
    R(6) = R(4) | 0x10000u;
    gm_set_u32(R(31) + 4, R(5));
    NV_R(26, R(3));
    NV_R(27, R(4));
    R(4) = R(7) | R(6);
    gm_set_u32(D_80429D20, R(0));
    R(5) = R(26) + AC_POS_X;
    R(6) = 0;
    R(0) = gm_u32(R(3) + 1784);
    R(7) = gm_u8(R(3) + 911);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = ld16(base, (R(8) + R(0)));
    BL(0x809C6604u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = ld16(base, (R(29) - 25320));
        st16(base, (R(3) + 852), R(0));
        R(0) = gm_u32(R(30) - 25312);
        R(4) = gm_u32(R(31) + 4);
        gm_set_u32(R(3) + 860, R(4));
        gm_set_u32(R(3) + 856, R(0));
    }
    LFS(0, R(26) + AC_POS_Z);
    cr_cmp_s(ctx, 0, (int32_t)R(27), 1);
    LFS(1, R(26) + AC_POS_Y);
    LFS(2, R(26) + AC_POS_X);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(28) + 16);
        FS(0, F(1) - F(0));
        STFS(sp + 20, 0);
    } else {
        LFS(0, R(28) + 32);
        FS(0, F(1) + F(0));
        STFS(sp + 20, 0);
    }
    LFS(0, R(28) + 36);
    STFS(sp + 24, 0);
    R(3) = ENB_DATA_CA6C;
    R(5) = sp + 16;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809C6684u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 16;
    BL(0x809C6698u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 8;
    R(4) = 649;
    R(6) = 0;
    BL(0x809C66ACu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(11) = sp + 64;
}

/* 0x809C66D0: not read further (by use): calls blockResult__15daEnBlockMain_cFv; fields + 96, + 916 */
static void enb_c66d0(GM_CTX) {
    I2_FN(0x809C66D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C66F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ENB_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C6710u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809C6728u, hle_blockResult__15daEnBlockMain_cFv);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x1u) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE;
                ctx->ctr = R(12);
                { ctx->lr = 0x809C6754u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 2;
                R(0) = 0;
                gm_set_u8(R(31) + 1674, (uint8_t)R(3));
                gm_set_u8(R(31) + 1673, (uint8_t)R(0));
            } else {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = DAENBLOCKMAIN_C_STATEID_DOWNMOVE;
                ctx->ctr = R(12);
                { ctx->lr = 0x809C6784u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 1;
                gm_set_u8(R(31) + 1674, (uint8_t)R(0));
                gm_set_u8(R(31) + 1673, (uint8_t)R(0));
            }
        }
    }
}

/* 0x809C67B0: not read further (by use): calls fn_800D0470, enb_playSound_6590, setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv; fields + 96, + 911, + 1540, + 1584, + 1696 */
static void enb_c67b0(GM_CTX) {
    I2_FN(0x809C67B0u);
    R(5) = 0x80430000u;
    R(8) = 0x80430000u;
    R(0) = 50;
    R(6) = 0;
    R(7) = 2;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(4) = R(30) + 1772;
    LFS(0, R(3) + 1584);
    STFS(R(3) + AC_POS_Y, 0);
    st16(base, (R(3) + 1696), R(0));
    R(5) = gm_u32(R(5) - 24120);
    R(3) = gm_u32(D_80429FC8);
    R(5) = gm_u8(R(5) + 4622);
    BL(0x809C6800u, fn_800D0470);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x809C680Cu, hle_fn_3_237C0);
    R(0) = 0;
    gm_set_u32(R(30) + 1748, R(0));
    R(7) = gm_u8(R(30) + 911);
    R(4) = R(30);
    gm_set_u32(R(30) + 1752, R(0));
    R(3) = R(30) + 1332;
    R(5) = R(30) + 1732;
    R(8) = R(30) + 1760;
    gm_set_u32(R(30) + 1756, R(0));
    R(6) = 3;
    BL(0x809C6838u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u32(R(30) + 1540);
    R(3) = R(30) + 1332;
    R(0) = R(0) & 0xFFFFFDFFu;
    gm_set_u32(R(30) + 1540, R(0));
    BL(0x809C684Cu, hle_entry__9dBg_ctr_cFv);
    R(0) = 3;
    gm_set_u32(R(30) + 1784, R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = ENB_SID_ENDWAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C6870u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809C6890: not read further (by use): calls enb_c67b0; fields + 176, + 1584 */
static void enb_c6890(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    if (!wm_fge(GM_PASS, 1, 0)) return;
    R(4) = 0;
    hle_fn_3_239E0(ctx, base); return;
}

/* 0x809C68AC: (empty; no StateID or vtable here refers to it) (by use) */
static void enb_noop_c68ac(GM_CTX) {
    return;
}

/* 0x809C68B0: not read further (by use): calls enb_c67b0; fields + 176, + 1584 */
static void enb_c68b0(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    if (!wm_fle(GM_PASS, 1, 0)) return;
    R(4) = 1;
    hle_fn_3_239E0(ctx, base); return;
}

/* 0x809C68CC: (empty; no StateID or vtable here refers to it) (by use) */
static void enb_noop_c68cc(GM_CTX) {
    return;
}

/* 0x809C68D0: daEnBlockSwich_c::initializeState_Wait (its StateID's, sinit) */
static void enb_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809C68E0: daEnBlockSwich_c::finalizeState_Wait (its StateID's, sinit) */
static void enb_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809C68F0: daEnBlockSwich_c::executeState_Wait (its StateID's, sinit) */
static void enb_executeState_Wait(GM_CTX) {
    hle_fn_3_23900(ctx, base); return;
}

/* 0x809C6900: daEnBlockSwich_c::initializeState_EndWait (its StateID's, sinit) */
static void enb_initializeState_EndWait(GM_CTX) {
    return;
}

/* 0x809C6910: daEnBlockSwich_c::finalizeState_EndWait (its StateID's, sinit) */
static void enb_finalizeState_EndWait(GM_CTX) {
    return;
}

/* 0x809C6920: daEnBlockSwich_c::executeState_EndWait (its StateID's, sinit) */
static void enb_executeState_EndWait(GM_CTX) {
    return;
}

/* 0x809C6930: daEnBlockSwich_c::dtor (vtable 0x80ADCA7C + 0x48) */
static void enb_dtor(GM_CTX) {
    I2_FN(0x809C6930u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x6BCu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1724);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 1724;
            BL(0x809C6980u, hle_fn_80161800);
        }
    }
    R(3) = R(30) + 1688;
    R(4) = -1;
    BL(0x809C698Cu, __dt__12TileRendererFv_800145F0);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 1332;
        R(4) = -1;
        BL(0x809C69A0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809C69ACu, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809C69BCu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809C69E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void enb_sinit(GM_CTX) {
    I2_FN(0x809C69E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, ENB_PROFILE);
    R(3) = R(29) + 800;
    NV_R(27, gm_u32(R(29) + 800));
    R(6) = R(29) + 812;
    R(5) = R(29) + 824;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENB_BSS_28F8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 872;
    R(10) = gm_u32(R(29) + 812);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 824);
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
    BL(0x809C6A64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, ENB_DATA_CDF4);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809C0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 27552;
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
    BL(0x809C6ACCu, __register_global_object_809A2E40);
    R(3) = R(29) + 836;
    R(6) = R(29) + 848;
    R(5) = R(29) + 860;
    NV_R(27, gm_u32(R(29) + 836));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 904;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 848);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 860);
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
    BL(0x809C6B2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 27552;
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
    BL(0x809C6B88u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809C6D20: the profile's build (EN_BLOCK_HATENA_WATER): new daEnBlockWater_c, its constructor inlined (the vtable 0x80ADCE34) */
static void ebhw_build(GM_CTX) {
    I2_FN(0x809C6D20u);
    R(3) = 1824;
    BL(0x809C6D38u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C6D48u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C6D5Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1688;
        R(4) = EBHW_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C6D70u, __ct__12TileRendererFv_800145B0);
        R(0) = 0;
        gm_set_u32(R(31) + 1724, R(0));
        gm_set_u32(R(31) + 1728, R(0));
    }
    R(3) = R(31);
}

/* 0x809C6DA0: daEnBlockWater_c::create (vtable 0x80ADCE34 + 0x8) */
static void ebhw_create(GM_CTX) {
    I2_FN(0x809C6DA0u);
    R(7) = 0;
    R(5) = 0x80430000u;
    R(6) = 0x80430000u;
    NV_R(31, EBHW_RO_E4E8);
    NV_R(30, R(3));
    LFS(2, R(31) + 16);
    R(4) = R(30) + 1772;
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + AC_POS_Y);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1796, R(7));
    gm_set_u32(R(3) + 1800, R(7));
    STFS(R(3) + AC_POS_Z, 2);
    STFS(R(3) + 1772, 1);
    STFS(R(3) + 1776, 0);
    STFS(R(3) + 1780, 2);
    STFS(R(3) + 1792, 2);
    gm_set_u32(R(3) + 1804, R(0));
    R(5) = gm_u32(R(5) - 24120);
    R(3) = gm_u32(D_80429FC8);
    R(5) = gm_u8(R(5) + 4622);
    BL(0x809C6E18u, fn_800D0520);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    int skip_18 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = 3;
        gm_set_u32(R(30) + 1796, R(0));
        skip_18 = 1;
    }
    if (!skip_18) {
        if (CMPS(R(3), 2) == 0) {
            R(0) = 1;
            gm_set_u32(R(30) + 1804, R(0));
            skip_18 = 1;
        }
        if (!skip_18) {
            R(0) = R(3) - 3;
            if (CMPU(R(0), 0x2u) <= 0) {
                R(3) = 2;
                return;
            }
        }
    }
    LFS(3, R(31) + 20);
    R(3) = R(30);
    LFS(2, R(31) + 24);
    LFS(0, R(31) + 28);
    STFS(R(30) + AC_SCALE_X, 3);
    LFS(1, R(30) + AC_POS_Y);
    STFS(R(30) + AC_SCALE_Y, 3);
    STFS(R(30) + AC_SCALE_Z, 3);
    STFS(R(30) + 208, 2);
    STFS(R(30) + 212, 0);
    BL(0x809C6E80u, hle_blockInit__15daEnBlockMain_cFf);
    R(0) = gm_u32(R(30) + 1796);
    LFS(5, R(31) + 20);
    LFS(4, R(31) + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    LFS(3, R(31) + 36);
    LFS(2, R(31) + 40);
    LFS(1, R(31) + 28);
    LFS(0, R(31) + 44);
    STFS(R(30) + 1592, 5);
    STFS(R(30) + 1600, 4);
    STFS(R(30) + 1760, 5);
    STFS(R(30) + 1764, 5);
    STFS(R(30) + 1768, 5);
    STFS(R(30) + 1732, 3);
    STFS(R(30) + 1736, 2);
    STFS(R(30) + 1740, 1);
    STFS(R(30) + 1744, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        R(3) = D_80021100;
        gm_set_u32(R(30) + 1748, R(0));
        NV_R(29, 96);
        gm_set_u32(R(30) + 1752, R(0));
        gm_set_u32(R(30) + 1756, R(3));
    } else {
        NV_R(29, 608);
        R(5) = DAENBLOCKMAIN_C_OPHYSICSCALLBACK;
        R(4) = DAENBLOCKMAIN_C_OPHYSICSCA_0E70;
        R(3) = DAENBLOCKMAIN_C_OPHYSICSCA_1010;
        gm_set_u32(R(30) + 1748, R(5));
        gm_set_u32(R(30) + 1752, R(4));
        gm_set_u32(R(30) + 1756, R(3));
    }
    R(7) = gm_u8(R(30) + 911);
    R(4) = R(30);
    R(3) = R(30) + 1332;
    R(5) = R(30) + 1732;
    R(8) = R(30) + 1760;
    R(6) = 3;
    BL(0x809C6F2Cu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = R(29) | 0x11u;
    R(6) = DAENBLOCKMAIN_C_PHYSICSCALLBACK1;
    R(5) = DAENBLOCKMAIN_C_PHYSICSCALLBACK2;
    R(4) = DAENBLOCKMAIN_C_PHYSICSCALLBACK3;
    gm_set_u32(R(30) + 1540, R(0));
    R(3) = R(30) + 1332;
    gm_set_u32(R(30) + 1408, R(6));
    gm_set_u32(R(30) + 1412, R(5));
    gm_set_u32(R(30) + 1416, R(4));
    BL(0x809C6F60u, hle_entry__9dBg_ctr_cFv);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 1724);
    NV_R(29, gm_u32(DBG_C_M_BG_P));
    if (CMPU(R(29), R(4)) != 0) {
        if (CMPS(R(4), 0) != 0) {
            { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(4) + 100;
            R(4) = R(30) + 1724;
            BL(0x809C6F94u, hle_fn_80161800);
        }
        if (CMPS(R(29), 0) != 0) {
            { uint32_t a_ = R(29); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(29) + 100;
            R(4) = R(30) + 1724;
            BL(0x809C6FB4u, hle_fn_80161750);
        }
    }
    R(3) = gm_u32(R(30) + 1724);
    R(4) = 0;
    BL(0x809C6FC0u, hle_getTileRendererList__7dBgGm_cFi);
    R(4) = R(30) + 1688;
    BL(0x809C6FC8u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
    LFS(1, R(31) + 48);
    LFS(0, R(30) + AC_POS_Y);
    R(5) = R(31) + 8;
    R(0) = gm_u32(R(30) + 1796);
    R(3) = R(30);
    FS(1, F(1) + F(0));
    LFS(2, R(30) + AC_POS_X);
    LFS(0, R(31) + 28);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = ld16(base, (R(5) + R(0)));
    R(4) = EBHW_SID_WAIT;
    FS(2, F(2) - F(0));
    LFS(0, R(30) + AC_POS_Z);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    st16(base, (R(30) + 1696), R(0));
    STFS(R(30) + 1700, 2);
    STFS(R(30) + 1704, 1);
    STFS(R(30) + 1708, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C7024u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809C7050: daEnBlockWater_c::execute (vtable 0x80ADCE34 + 0x20) */
static void ebhw_execute(GM_CTX) {
    I2_FN(0x809C7050u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C7078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809C7080u, hle_blockUpdate__15daEnBlockMain_cFv);
    R(3) = R(31);
    BL(0x809C7088u, hle_fn_3_249E0);
    R(3) = R(31);
    BL(0x809C7090u, hle_fn_3_243A0);
    R(3) = R(31) + 1332;
    BL(0x809C7098u, hle_calc__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C70ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBHW_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C70C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x809C70E0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C7100: daEnBlockWater_c::draw (vtable 0x80ADCE34 + 0x2C) */
static void ebhw_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809C7110: daEnBlockWater_c::doDelete (vtable 0x80ADCE34 + 0x14) */
static void ebhw_doDelete(GM_CTX) {
    I2_FN(0x809C7110u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x809C713Cu, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x809C7144u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1332;
    BL(0x809C714Cu, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C7170: not read further (by use): calls setPosition__12TileRendererFfff, fn_800146F0; fields + 172, + 176, + 180, + 220, + 260 */
static void ebhw_c7170(GM_CTX) {
    I2_FN(0x809C7170u);
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(1, F_16_E518);
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    LFS(1, F_8_E504);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 1688;
    FS(1, F(2) - F(1));
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x809C71B4u, setPosition__12TileRendererFfff_800146B0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 1688;
    LFS(1, R(31) + AC_SCALE_X);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(4) = (int16_t)R(0);
    BL(0x809C71CCu, fn_800146F0);
}

/* 0x809C71E0: not read further (by use): no calls; fields + 260, + 1812 */
static void ebhw_c71e0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(4) = 0;
    int skip_19 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        if (CMPS(R(0), 1024) < 0) {
            skip_19 = 1;
        }
        if (!skip_19) {
            R(4) = 1;
            skip_19 = 1;
        }
    }
    if (!skip_19) {
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        if (CMPS(R(0), -1024) <= 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(4) = (int16_t)ld16(base, (R(3) + 1812));
        R(0) = R(4) - 16;
        st16(base, (R(3) + 1812), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if ((CR_BIT(ctx, 1))) return;
        R(0) = 0;
        st16(base, (R(3) + 1812), R(0));
        return;
    }
    R(4) = (int16_t)ld16(base, (R(3) + 1812));
    R(0) = R(4) + 16;
    st16(base, (R(3) + 1812), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), 256) < 0) return;
    R(0) = 256;
    st16(base, (R(3) + 1812), R(0));
}

/* 0x809C7260: not read further (by use): calls ebhw_c71e0; fields + 260, + 1812, + 1814 */
static void ebhw_c7260(GM_CTX) {
    I2_FN(0x809C7260u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 1814);
    BL(0x809C727Cu, hle_fn_3_24410);
    R(0) = gm_u8(R(31) + 1814);
    if (CMPS(R(0), 0) == 0) {
        R(0) = (int16_t)ld16(base, (R(31) + 1812));
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = R(3) + R(0);
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(31) + 1814, (uint8_t)R(0));
        return;
    }
    R(3) = (int16_t)ld16(base, (R(31) + 1812));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(0) - R(3);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 1814, (uint8_t)R(0));
    }
}

/* 0x809C72E0: not read further (by use): calls fn_80088030, release__9dBg_ctr_cFv, Delete__13dStageActor_cFUc; fields + 172, + 176, + 1661, + 1662 */
static void ebhw_c72e0(GM_CTX) {
    I2_FN(0x809C72E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1661);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80AD0000u;
        LFS(0, R(3) + 172);
        LFS(1, F_8_E504);
        R(6) = 0x80430000u;
        R(0) = 0;
        R(4) = sp + 8;
        FS(0, F(0) - F(1));
        R(5) = 0;
        STFS(sp + 8, 0);
        LFS(0, R(3) + 176);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
        R(3) = gm_u8(R(3) + 1662);
        gm_set_u8(sp + 16, (uint8_t)R(3));
        R(3) = gm_u32(D_80429E18);
        gm_set_u8(sp + 17, (uint8_t)R(0));
        st16(base, sp + 18, R(0));
        BL(0x809C7348u, fn_80088030);
        R(3) = R(31) + 1332;
        BL(0x809C7350u, hle_release__9dBg_ctr_cFv);
        R(3) = R(31);
        R(4) = 1;
        BL(0x809C735Cu, hle_Delete__13dStageActor_cFUc);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x809C7380: not read further (by use): calls ebhw_c72e0, blockResult__15daEnBlockMain_cFv, fn_80087F40, fn_800D0470, release__9dBg_ctr_cFv, Delete__13dStageActor_cFUc ..; fields + 96, + 172, + 176, + 180, + 916, + 1548, + 1677, + 1684 */
static void ebhw_c7380(GM_CTX) {
    I2_FN(0x809C7380u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809C7398u, hle_fn_3_24510);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C73B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EBHW_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C73CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    BL(0x809C73E4u, hle_blockResult__15daEnBlockMain_cFv);
    R(4) = R(3) & 0xFFu;
    CR0(ctx, R(4));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u32(R(31) + 1796);
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(31) + 1804);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 1548);
            R(0) = R(0) & 0x8u;
            CR0(ctx, R(0));
            int skip_20 = 0;
            if (CR_BIT(ctx, 2)) {
                if (CMPU(R(4), 0x3u) != 0) skip_20 = 1;
            }
            if (!skip_20) {
                R(4) = 0x80AD0000u;
                R(3) = 0x80430000u;
                LFS(1, F_8_E504);
                R(5) = 1;
                LFS(0, R(31) + AC_POS_X);
                R(0) = 0;
                R(3) = gm_u32(R(3) - 25064);
                R(4) = sp + 8;
                FS(0, F(0) - F(1));
                STFS(sp + 8, 0);
                LFS(0, R(31) + AC_POS_Y);
                FS(0, F(1) + F(0));
                STFS(sp + 12, 0);
                R(6) = gm_u8(R(31) + 1677);
                gm_set_u8(sp + 16, (uint8_t)R(6));
                gm_set_u8(sp + 17, (uint8_t)R(5));
                gm_set_u8(sp + 18, (uint8_t)R(5));
                R(5) = gm_u8(R(31) + 1684);
                gm_set_u8(sp + 19, (uint8_t)R(5));
                st16(base, sp + 20, R(0));
                BL(0x809C746Cu, fn_80087F40);
                R(3) = 0x80430000u;
                R(6) = 0x80430000u;
                R(5) = gm_u32(SCSTAGE_P);
                R(4) = R(31) + 1772;
                R(3) = gm_u32(D_80429FC8);
                R(6) = 3;
                R(5) = gm_u8(R(5) + 4622);
                R(7) = gm_u32(R(31) + 1800);
                BL(0x809C7490u, fn_800D0470);
                R(3) = R(31) + 1332;
                BL(0x809C7498u, hle_release__9dBg_ctr_cFv);
                R(3) = R(31);
                R(4) = 1;
                BL(0x809C74A4u, hle_Delete__13dStageActor_cFUc);
                return;
            }
            R(0) = 17;
            gm_set_u32(R(31) + 1804, R(0));
        }
    }
    R(4) = 0x80AD0000u;
    R(0) = R(3) & 0xFFu;
    LFS(1, R(31) + AC_POS_Z);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(0, F_1_E51C);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Z, 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE_D;
        ctx->ctr = R(12);
        { ctx->lr = 0x809C74ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 2;
        R(0) = 0;
        gm_set_u8(R(31) + 1674, (uint8_t)R(3));
        gm_set_u8(R(31) + 1673, (uint8_t)R(0));
    } else {
        if (CMPU(R(0), 0x2u) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = DAENBLOCKMAIN_C_STATEID_DO_2B34;
            ctx->ctr = R(12);
            { ctx->lr = 0x809C7524u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 1;
            gm_set_u8(R(31) + 1674, (uint8_t)R(0));
            gm_set_u8(R(31) + 1673, (uint8_t)R(0));
        }
    }
    R(3) = 0x80430000u;
    R(6) = 0x80430000u;
    R(5) = gm_u32(SCSTAGE_P);
    R(4) = R(31) + 1772;
    R(3) = gm_u32(D_80429FC8);
    R(6) = 0;
    R(5) = gm_u8(R(5) + 4622);
    R(7) = gm_u32(R(31) + 1800);
    BL(0x809C7554u, fn_800D0470);
    R(0) = gm_u8(R(31) + 1684);
    R(3) = R(31);
    R(4) = R(31) + 1804;
    R(5) = (int8_t)R(0);
    BL(0x809C7568u, hle_fn_80022100);
    LFS(0, R(31) + AC_POS_X);
    R(0) = 0;
    STFS(sp + 24, 0);
    R(3) = R(31);
    R(4) = sp + 24;
    LFS(0, R(31) + AC_POS_Y);
    STFS(sp + 28, 0);
    LFS(0, R(31) + AC_POS_Z);
    STFS(sp + 32, 0);
    R(5) = gm_u8(R(31) + 1684);
    gm_set_u8(sp + 36, (uint8_t)R(5));
    R(5) = gm_u32(R(31) + 1804);
    gm_set_u32(sp + 40, R(5));
    gm_set_u8(sp + 44, (uint8_t)R(0));
    gm_set_u8(sp + 45, (uint8_t)R(0));
    gm_set_u8(sp + 46, (uint8_t)R(0));
    BL(0x809C75ACu, hle_fn_80022600);
}

/* 0x809C75C0: not read further (by use): calls fn_80022770, fn_80022390, fn_80022780; fields + 96, + 172, + 176, + 180, + 260, + 1540, + 1684, + 1696 */
static void ebhw_c75c0(GM_CTX) {
    I2_FN(0x809C75C0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    NV_R(31, R(3));
    NV_R(30, R(4));
    R(0) = gm_u32(R(3) + 1796);
    LFS(0, R(3) + 1792);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    STFS(R(3) + AC_POS_Z, 0);
    gm_set_u8(R(3) + 1653, (uint8_t)R(5));
    gm_set_u8(R(3) + 1654, (uint8_t)R(5));
    gm_set_u8(R(3) + 1655, (uint8_t)R(5));
    gm_set_u8(R(3) + 1656, (uint8_t)R(5));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1804);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(3) + 96);
            R(4) = EBHW_SID_WAIT;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809C7628u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(4) = gm_u32(R(31) + 1804);
    R(3) = R(31);
    BL(0x809C7638u, hle_fn_80022770);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809C7648u, hle_fn_80022390);
        LFS(0, R(31) + AC_POS_Z);
        R(5) = R(3);
        LFS(1, R(31) + AC_POS_Y);
        R(0) = 0;
        LFS(2, R(31) + AC_POS_X);
        R(6) = 0;
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(sp + 32, 0);
        R(3) = gm_u8(R(31) + 1684);
        gm_set_u8(sp + 36, (uint8_t)R(3));
        R(3) = gm_u32(R(31) + 1804);
        gm_set_u32(sp + 40, R(3));
        gm_set_u8(sp + 44, (uint8_t)R(0));
        gm_set_u8(sp + 45, (uint8_t)R(0));
        gm_set_u8(sp + 46, (uint8_t)R(0));
        R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        STFS(sp + 8, 2);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        if (CR_BIT(ctx, 1)) {
            R(6) = 1;
        }
        R(3) = R(31);
        R(4) = sp + 24;
        BL(0x809C76B0u, hle_fn_80022780);
    }
    R(0) = gm_u32(R(31) + 1804);
    if (CMPS(R(0), 17) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBHW_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809C76D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u32(R(31) + 1804, R(0));
        R(0) = 0;
        gm_set_u8(R(31) + 1674, (uint8_t)R(0));
        return;
    }
    if (CMPS(R(0), 10) == 0) {
        if (CMPS(R(30), 1) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = DAENBLOCKMAIN_C_STATEID_DO_2B74;
            ctx->ctr = R(12);
            { ctx->lr = 0x809C7710u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u8(R(31) + 1674, (uint8_t)R(0));
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBHW_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809C7730u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u8(R(31) + 1674, (uint8_t)R(0));
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EBHW_SID_HITWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809C7750u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1540);
    R(4) = 0;
    R(6) = 3;
    R(3) = D_80021100;
    R(0) = R(0) & 0xFFFFFDFFu;
    R(5) = 50;
    gm_set_u32(R(31) + 1796, R(6));
    st16(base, (R(31) + 1696), R(5));
    gm_set_u32(R(31) + 1748, R(4));
    gm_set_u32(R(31) + 1752, R(4));
    gm_set_u32(R(31) + 1756, R(3));
    gm_set_u32(R(31) + 1396, R(4));
    gm_set_u32(R(31) + 1400, R(4));
    gm_set_u32(R(31) + 1404, R(3));
    gm_set_u32(R(31) + 1540, R(0));
    R(0) = 0;
    gm_set_u8(R(31) + 1674, (uint8_t)R(0));
}

/* 0x809C77B0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf, ebhw_c7260; fields + 1564, + 1808, + 1810, + 1816, + 1820 */
static void ebhw_c77b0(GM_CTX) {
    I2_FN(0x809C77B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, EBHW_RO_E4E8);
    NV_R(30, R(3));
    LFS(1, R(31) + 56);
    R(5) = gm_u32(DBG_C_M_BG_P);
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25280);
    R(5) = R(5) + 0x90000u;
    LFS(0, R(5) - 316);
    R(0) = gm_u32(R(4) + 44);
    FS(0, F(0) - F(1));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(31, F(0) - F(1));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 1816);
        if (CMPS(R(4), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(3) + 1820, R(4));
            st16(base, (R(3) + 1810), R(0));
            st16(base, (R(3) + 1808), R(0));
        }
    }
    R(0) = gm_u32(R(3) + 1820);
    LFS(1, R(31) + 24);
    if (CMPS(R(0), 0) != 0) {
        if (CR_BIT(ctx, 0)) {
            R(4) = (int16_t)ld16(base, (R(3) + 1810));
            R(0) = R(4) - 1024;
            st16(base, (R(3) + 1810), R(0));
        } else {
            R(4) = (int16_t)ld16(base, (R(3) + 1810));
            R(0) = R(4) + 1024;
            st16(base, (R(3) + 1810), R(0));
        }
        R(4) = ld16(base, (R(3) + 1808));
        R(0) = R(4) + 1024;
        st16(base, (R(3) + 1808), R(0));
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x8000u) >= 0) {
            R(0) = 0;
            st16(base, (R(3) + 1808), R(0));
            gm_set_u32(R(3) + 1820, R(0));
            st16(base, (R(3) + 1810), R(0));
        }
        R(0) = (int16_t)ld16(base, (R(3) + 1810));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 60);
        FS(1, F(0) * F(1));
        BL(0x809C7898u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, R(31) + 28);
        FS(1, F(0) * F(1));
    }
    LFS(0, R(30) + 1564);
    R(3) = R(30);
    FS(0, F(31) + F(0));
    FS(0, F(1) + F(0));
    STFS(R(30) + AC_POS_Y, 0);
    BL(0x809C78B8u, hle_fn_3_24490);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(0) = gm_u32(R(3) + 44);
    gm_set_u32(R(30) + 1816, R(0));
}

/* 0x809C78F0: not read further (by use): calls ebhw_c75c0 */
static void ebhw_c78f0(GM_CTX) {
    R(4) = 0;
    hle_fn_3_247F0(ctx, base); return;
}

/* 0x809C7900: not read further (by use): calls ebhw_c75c0 */
static void ebhw_c7900(GM_CTX) {
    R(4) = 1;
    hle_fn_3_247F0(ctx, base); return;
}

/* 0x809C7910: not read further (by use): no calls; fields + 96 */
static void ebhw_c7910(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBHW_SID_WAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809C7930: daEnBlockWater_c::initializeState_Wait (its StateID's, sinit) */
static void ebhw_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809C7940: daEnBlockWater_c::finalizeState_Wait (its StateID's, sinit) */
static void ebhw_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809C7950: daEnBlockWater_c::executeState_Wait (its StateID's, sinit) */
static void ebhw_executeState_Wait(GM_CTX) {
    hle_fn_3_245B0(ctx, base); return;
}

/* 0x809C7960: daEnBlockWater_c::initializeState_HitWait (its StateID's, sinit) */
static void ebhw_initializeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C7970: daEnBlockWater_c::finalizeState_HitWait (its StateID's, sinit) */
static void ebhw_finalizeState_HitWait(GM_CTX) {
    return;
}

/* 0x809C7980: daEnBlockWater_c::executeState_HitWait (its StateID's, sinit) */
static void ebhw_executeState_HitWait(GM_CTX) {
    hle_fn_3_245B0(ctx, base); return;
}

/* 0x809C7990: daEnBlockWater_c::dtor (vtable 0x80ADCE34 + 0x48) */
static void ebhw_dtor(GM_CTX) {
    I2_FN(0x809C7990u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x6BCu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1724);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 1724;
            BL(0x809C79E0u, hle_fn_80161800);
        }
    }
    R(3) = R(30) + 1688;
    R(4) = -1;
    BL(0x809C79ECu, __dt__12TileRendererFv_800145F0);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 1332;
        R(4) = -1;
        BL(0x809C7A00u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809C7A0Cu, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809C7A1Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809C7A40: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebhw_sinit(GM_CTX) {
    I2_FN(0x809C7A40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, EBHW_PROFILE);
    R(3) = R(29) + 760;
    NV_R(27, gm_u32(R(29) + 760));
    R(6) = R(29) + 772;
    R(5) = R(29) + 784;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EBHW_BSS_2978);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 832;
    R(10) = gm_u32(R(29) + 772);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 784);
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
    BL(0x809C7AC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, EBHW_DATA_D1AC);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809C0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 31744;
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
    BL(0x809C7B2Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 796;
    R(6) = R(29) + 808;
    R(5) = R(29) + 820;
    NV_R(27, gm_u32(R(29) + 796));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 864;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 808);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 820);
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
    BL(0x809C7B8Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 31744;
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
    BL(0x809C7BE8u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809C7D80: the profile's build (EN_BLUE_COIN): new daEnBlueCoin_c, its constructor inlined (the vtable 0x80ADD21C) */
static void enbc_build(GM_CTX) {
    I2_FN(0x809C7D80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2368;
    BL(0x809C7D9Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C7DACu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809C7DC0u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(29) + 1688;
        R(4) = ENBC_DATA_D508;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809C7DD4u, __ct__12TileRendererFv_800145B0);
        R(3) = R(29) + 1868;
        R(4) = D_80302D78;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809C7DE8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1896, R(30));
        R(3) = R(29) + 1900;
        BL(0x809C7DF8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1964;
        BL(0x809C7E00u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2028;
        BL(0x809C7E08u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 2092);
        R(3) = R(28);
        BL(0x809C7E14u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(27, R(29) + 2148);
        NV_R(31, ENBC_DATA_5DC0);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        BL(0x809C7E2Cu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 2204, R(3));
        R(3) = R(29) + 2216;
        gm_set_u32(R(29) + 2208, R(30));
        gm_set_u32(R(29) + 2212, R(30));
        BL(0x809C7E4Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 2204, R(3));
        R(4) = ENBC_VTABLE;
        gm_set_u32(R(29) + 2244, R(30));
        R(3) = R(29) + 2256;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x809C7E70u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 2284, R(30));
        R(3) = R(29) + 2288;
        BL(0x809C7E7Cu, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 2352, R(30));
        gm_set_u32(R(29) + 2356, R(30));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x809C7EA0: not read further (by use): calls __dt__12TileRendererFv, __dt__9dBg_ctr_cFv, __dt__5dEn_cFv, _Z17FreeFromGameHeap1Pv */
static void enbc_c7ea0(GM_CTX) {
    I2_FN(0x809C7EA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1688;
        BL(0x809C7ED0u, __dt__12TileRendererFv_800145F0);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x809C7EE4u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809C7EF0u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809C7F00u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809C7F20: daEnBlueCoin_c::create (vtable 0x80ADD21C + 0x8) */
static void enbc_create(GM_CTX) {
    I2_FN(0x809C7F20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, ENBC_RO_E528);
    LFS(2, R(30) + 4);
    LFS(1, R(3) + AC_POS_X);
    R(5) = gm_u32(R(3) + FB_PARAM);
    LFS(0, R(3) + AC_POS_Y);
    FS(1, F(1) + F(2));
    LFS(4, R(3) + AC_POS_X);
    NV_R(29, rotl32(R(5), 16) & 0xFu);
    CR0(ctx, R(29));
    LFS(3, R(3) + AC_POS_Y);
    FS(0, F(0) - F(2));
    LFS(2, R(3) + AC_POS_Z);
    R(4) = R(5) & 0xFu;
    R(0) = rotl32(R(5), 20) & 0xFu;
    STFS(R(3) + 1768, 4);
    NV_R(28, rotl32(R(5), 24) & 0x1u);
    STFS(R(3) + 1772, 3);
    STFS(R(3) + 1776, 2);
    STFS(R(3) + AC_POS_X, 1);
    STFS(R(3) + AC_POS_Y, 0);
    gm_set_u32(R(3) + 2360, R(4));
    gm_set_u8(R(3) + 2366, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        FU(0) = FU(3) ^ 0x8000000000000000ull;
        R(4) = 0x80430000u;
        FU(1) = fctiw_bits(F(4), 1);
        R(3) = 0x80430000u;
        R(6) = gm_u8(D_80429D28);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(3) = gm_u32(R(3) - 25136);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 12);
        R(5) = gm_u32(sp + 20);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x809C7FD4u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80430000u;
            R(3) = 2;
            R(4) = gm_u32(R(4) - 25324);
            R(0) = gm_u8(R(4) + 0);
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(4) + 0, (uint8_t)R(0));
            return;
        }
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(D_80429D28);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(30) + 8);
        STFS(R(31) + AC_POS_Z, 0);
    } else {
        LFS(0, R(30) + 12);
        STFS(R(31) + AC_POS_Z, 0);
    }
    if (CMPS(R(28), 0) != 0) {
        LFS(0, R(30) + 8);
        STFS(R(31) + AC_POS_Z, 0);
        STFS(R(31) + 1776, 0);
    }
    LFS(0, R(30) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(0) = 0;
    gm_set_u8(R(31) + 877, (uint8_t)R(0));
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(31) + 2352);
        NV_R(29, gm_u32(DBG_C_M_BG_P));
        if (CMPU(R(29), R(4)) != 0) {
            if (CMPS(R(4), 0) != 0) {
                { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(4) + 100;
                R(4) = R(31) + 2352;
                BL(0x809C8084u, hle_fn_80161800);
            }
            if (CMPS(R(29), 0) != 0) {
                { uint32_t a_ = R(29); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(29) + 100;
                R(4) = R(31) + 2352;
                BL(0x809C80A4u, hle_fn_80161750);
            }
        }
        R(3) = gm_u32(R(31) + 2352);
        R(4) = 0;
        BL(0x809C80B0u, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x809C80B8u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
        LFS(0, R(31) + 1772);
        R(0) = 0;
        st16(base, (R(31) + 1696), R(0));
        R(3) = R(31) + 1688;
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        LFS(1, R(31) + 1768);
        LFS(3, R(31) + AC_POS_Z);
        BL(0x809C80D8u, setPosition__12TileRendererFfff_800146B0);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        R(3) = R(31);
        if (!CR_BIT(ctx, 2)) {
            R(4) = D_8042BB18;
            R(4) = gm_u8(R(4) + R(28));
        } else {
            R(4) = 1;
        }
        BL(0x809C80FCu, hle_fn_80027310);
        LFS(0, R(30) + 24);
        R(5) = 0;
        LFS(2, R(30) + 20);
        R(0) = 7;
        LFS(1, R(30) + 4);
        gm_set_u32(R(31) + 1744, R(5));
        R(3) = R(31);
        R(4) = ENBC_SID_WAIT;
        gm_set_u32(R(31) + 1748, R(5));
        gm_set_u32(R(31) + 1752, R(5));
        gm_set_u32(R(31) + 1396, R(5));
        gm_set_u32(R(31) + 1400, R(5));
        gm_set_u32(R(31) + 1404, R(5));
        gm_set_u32(R(31) + 1536, R(0));
        STFS(R(31) + 800, 2);
        STFS(R(31) + 804, 1);
        STFS(R(31) + 792, 0);
        STFS(R(31) + 796, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C8158u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31);
        BL(0x809C8164u, hle_fn_3_25640);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENBC_SID_DEMOUP;
        ctx->ctr = R(12);
        { ctx->lr = 0x809C8180u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x809C81B0: daEnBlueCoin_c::execute (vtable 0x80ADD21C + 0x20) */
static void enbc_execute(GM_CTX) {
    I2_FN(0x809C81B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C81D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ENBC_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C81F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1332;
        BL(0x809C8208u, hle_release__9dBg_ctr_cFv);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C821Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1332;
        BL(0x809C8224u, hle_calc__9dBg_ctr_cFv);
        R(3) = 0x80AD0000u;
        LFS(0, R(31) + AC_POS_Y);
        LFS(1, F_8_E52C);
        R(3) = R(31) + 1688;
        LFS(2, R(31) + AC_POS_X);
        FS(0, F(1) + F(0));
        LFS(3, R(31) + AC_POS_Z);
        FS(1, F(2) - F(1));
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        BL(0x809C824Cu, setPosition__12TileRendererFfff_800146B0);
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C8264u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C8280: daEnBlueCoin_c::draw (vtable 0x80ADD21C + 0x2C) */
static void enbc_draw(GM_CTX) {
    I2_FN(0x809C8280u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C82A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = ENBC_SID_DEMOUP;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C82C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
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
        BL(0x809C8310u, hle_fn_80064AF0);
        LFS(3, sp + 36);
        R(3) = R(31) + 124;
        LFS(2, sp + 32);
        LFS(1, sp + 28);
        BL(0x809C8324u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, sp + 22);
        R(3) = R(31) + 124;
        st16(base, sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x809C8338u, hle_applyRotationY__4mMtxFPs);
        R(0) = ld16(base, sp + 20);
        R(3) = R(31) + 124;
        st16(base, sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x809C834Cu, hle_applyRotationX__4mMtxFPs);
        R(0) = ld16(base, sp + 24);
        R(3) = R(31) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x809C8360u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(31) + 2288;
        R(4) = R(31) + 124;
        BL(0x809C836Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 2288;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x809C8378u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 2288;
        R(4) = 0;
        BL(0x809C8384u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(31) + 2288);
        R(3) = R(31) + 2288;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C8398u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x809C83B0: daEnBlueCoin_c::doDelete (vtable 0x80ADD21C + 0x14) */
static void enbc_doDelete(GM_CTX) {
    I2_FN(0x809C83B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2352);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x809C83DCu, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x809C83E4u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1332;
    BL(0x809C83ECu, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C8410: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void enbc_createModel_8410(GM_CTX) {
    I2_FN(0x809C8410u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, ENBC_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 2256;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809C844Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x809C8464u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 2284, R(3));
    R(3) = R(30) + 2284;
    R(4) = R(31) + 44;
    BL(0x809C8474u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 2288;
    R(4) = sp + 8;
    R(5) = R(30) + 2256;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809C8494u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 2288;
    BL(0x809C849Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 2256;
    BL(0x809C84A4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809C84C0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 2360 */
static void enbc_c84c0(GM_CTX) {
    I2_FN(0x809C84C0u);
    R(4) = 0;
    NV_R(31, R(3));
    for (;;) {
        R(3) = 592;
        BL(0x809C8504u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(5) = gm_u32(R(31) + 2360);
        R(0) = gm_u32(R(3) + 976);
        if (CMPS(R(5), R(0)) == 0) {
            R(4) = gm_u32(R(3) + 1000);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 1000, R(0));
            return;
        }
    }
    R(4) = 0;
    for (;;) {
        R(3) = 593;
        BL(0x809C8540u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(5) = gm_u32(R(31) + 2360);
        R(0) = gm_u32(R(3) + 976);
        if (CMPS(R(5), R(0)) == 0) {
            R(4) = gm_u32(R(3) + 1000);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 1000, R(0));
            break;
        }
    }
}

/* 0x809C8560: daEnBlueCoin_c::initializeState_Wait (its StateID's, sinit) */
static void enbc_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x809C8570: daEnBlueCoin_c::finalizeState_Wait (its StateID's, sinit) */
static void enbc_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x809C8580: daEnBlueCoin_c::executeState_Wait (its StateID's, sinit) */
static void enbc_executeState_Wait(GM_CTX) {
    I2_FN(0x809C8580u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809C8598u, hle_fn_80081BA0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 47;
        st16(base, (R(31) + 1696), R(0));
        R(3) = R(31);
        BL(0x809C85B0u, fn_80036A70);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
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
        BL(0x809C85F4u, hle_CoinGetBitSet__5dBg_cFUsUsi);
        R(0) = gm_u32(R(31) + 2360);
        if (CMPS(R(0), 0) == 0) {
            return;
        }
        R(3) = R(31);
        BL(0x809C8608u, hle_fn_3_256F0);
        return;
    }
    R(0) = 0;
    st16(base, (R(31) + 1696), R(0));
}

/* 0x809C8630: daEnBlueCoin_c::initializeState_DemoUp (its StateID's, sinit) */
static void enbc_initializeState_DemoUp(GM_CTX) {
    I2_FN(0x809C8630u);
    gptr sp = gm_frame_sp;
    R(8) = 0x80AD0000u;
    R(7) = 0x80AD0000u;
    R(6) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(0) = 28;
    LFS(1, F_M8);
    LFS(2, F_1_1108);
    NV_R(29, R(3));
    LFS(0, F_0_E53C);
    LFS(3, F_M0_1875);
    LFS(4, F_3);
    st16(base, (R(3) + 2364), R(0));
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + 252, 0);
    STFS(R(3) + AC_ACCEL_Y, 3);
    STFS(R(3) + AC_SPEED_Y, 4);
    R(3) = gm_u8(R(3) + 2366);
    R(3) = (int8_t)R(3);
    BL(0x809C869Cu, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x809C86B4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = sp + 8;
    R(4) = 567;
    BL(0x809C86C8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x809C86F0: daEnBlueCoin_c::finalizeState_DemoUp (its StateID's, sinit) */
static void enbc_finalizeState_DemoUp(GM_CTX) {
    return;
}

/* 0x809C8700: daEnBlueCoin_c::executeState_DemoUp (its StateID's, sinit) */
static void enbc_executeState_DemoUp(GM_CTX) {
    I2_FN(0x809C8700u);
    NV_R(31, R(3));
    BL(0x809C8718u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809C8720u, hle_doSpriteMovement);
    R(3) = ld16(base, (R(31) + 2364));
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(4) + 2048;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        st16(base, (R(31) + 2364), R(0));
    } else {
        R(3) = gm_u8(R(31) + 2366);
        R(3) = (int8_t)R(3);
        BL(0x809C8750u, hle_fn_80060250);
        R(3) = 0x80AD0000u;
        R(6) = gm_u8(R(31) + 2366);
        LFS(1, F_0_E53C);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24496);
        R(4) = R(31);
        FU(2) = FU(1);
        R(6) = (int8_t)R(6);
        R(5) = 0;
        BL(0x809C8778u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        R(3) = R(31);
        BL(0x809C8780u, hle_Delete__7fBase_cFv);
    }
}

/* 0x809C87A0: daEnBlueCoin_c::dtor (vtable 0x80ADD21C + 0x48) */
static void enbc_dtor(GM_CTX) {
    I2_FN(0x809C87A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x930u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 2352);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(3) + 100;
            R(4) = R(30) + 2352;
            BL(0x809C87F0u, hle_fn_80161800);
        }
    }
    R(3) = R(30) + 2288;
    R(4) = -1;
    BL(0x809C87FCu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(30) + 2256;
    R(4) = -1;
    BL(0x809C8808u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 2204;
        R(4) = -1;
        BL(0x809C881Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809C882Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809C883Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 2028;
        R(4) = -1;
        BL(0x809C8848u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1964;
        R(4) = -1;
        BL(0x809C8854u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1900;
        R(4) = -1;
        BL(0x809C8860u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1868;
        R(4) = -1;
        BL(0x809C886Cu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1688;
            R(4) = -1;
            BL(0x809C8880u, __dt__12TileRendererFv_800145F0);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30) + 1332;
                R(4) = -1;
                BL(0x809C8894u, hle___dt__9dBg_ctr_cFv);
                R(3) = R(30);
                R(4) = 0;
                BL(0x809C88A0u, hle___dt__5dEn_cFv);
            }
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809C88B0u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809C88D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void enbc_sinit(GM_CTX) {
    I2_FN(0x809C88D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, ENBC_PROFILE);
    R(3) = R(29) + 1584;
    NV_R(27, gm_u32(R(29) + 1584));
    R(6) = R(29) + 1596;
    R(5) = R(29) + 1608;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENBC_BSS_29F8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1656;
    R(10) = gm_u32(R(29) + 1596);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1608);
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
    BL(0x809C8954u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, ENBC_DATA_D898);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x809D0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 30064;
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
    BL(0x809C89BCu, __register_global_object_809A2E40);
    R(3) = R(29) + 1620;
    R(6) = R(29) + 1632;
    R(5) = R(29) + 1644;
    NV_R(27, gm_u32(R(29) + 1620));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1688;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1632);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1644);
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
    BL(0x809C8A1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 30064;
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
    BL(0x809C8A78u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x809C8C10: the profile's build (EN_BLUR): new daEnBlur_c, its constructor inlined (the vtable 0x80ADD8E0) */
static void eb2_build(GM_CTX) {
    I2_FN(0x809C8C10u);
    R(3) = 1344;
    BL(0x809C8C28u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C8C38u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = EB2_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x809C8C4Cu, __ct__16dHeapAllocator_cFv_80069020);
    }
    R(3) = R(31);
}

/* 0x809C8C70: daEnBlur_c::create (vtable 0x80ADD8E0 + 0x8) */
static void eb2_create(GM_CTX) {
    I2_FN(0x809C8C70u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809C8CA4u, hle_fn_8016A960);
    R(3) = R(31) + 1316;
    BL(0x809C8CACu, hle_fn_8016A9B0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C8CD0: daEnBlur_c::execute (vtable 0x80ADD8E0 + 0x20) */
static void eb2_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x809C8CE0: daEnBlur_c::draw (vtable 0x80ADD8E0 + 0x2C) */
static void eb2_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809C8CF0: daEnBlur_c::doDelete (vtable 0x80ADD8E0 + 0x14) */
static void eb2_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809C8D00: daEnBlur_c::dtor (vtable 0x80ADD8E0 + 0x48) */
static void eb2_dtor(GM_CTX) {
    I2_FN(0x809C8D00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1316;
        BL(0x809C8D30u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809C8D3Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809C8D4Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809C8D70: the profile's build (EN_BOMHEI): new daEnBomhei_c, its constructor inlined (the vtable 0x80ADDBD8) */
static void eb3_build(GM_CTX) {
    I2_FN(0x809C8D70u);
    R(3) = 1888;
    BL(0x809C8D90u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809C8DA0u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1320;
        R(4) = EB3_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809C8DB4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x809C8DC4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1416);
        R(3) = R(29);
        BL(0x809C8DD0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EB3_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1472, R(3));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x809C8DF8u, hle___ct__12mAllocator_cFv);
        R(4) = -1;
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1472, R(3));
        NV_R(29, R(30) + 1592);
        R(0) = 3;
        gm_set_u32(R(30) + 1512, R(31));
        R(3) = R(29);
        gm_set_u32(R(30) + 1516, R(4));
        gm_set_u32(R(30) + 1520, R(4));
        gm_set_u32(R(30) + 1568, R(0));
        BL(0x809C8E28u, hle___ct__Q23EGG6EffectFv);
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

/* 0x809C8E70: daEnBomhei_c::create (vtable 0x80ADDBD8 + 0x8) */
static void eb3_create(GM_CTX) {
    I2_FN(0x809C8E70u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_RO_E548);
    NV_R(30, R(3));
    BL(0x809C8E94u, hle_fn_3_262D0);
    LFS(3, R(31) + 212);
    R(4) = R(30);
    LFS(4, R(31) + 208);
    R(3) = R(30) + 492;
    LFS(1, R(31) + 220);
    R(5) = R(31) + 32;
    LFS(0, R(31) + 224);
    R(6) = R(31) + 20;
    LFS(2, R(31) + 216);
    R(7) = R(31) + 48;
    STFS(R(30) + AC_SCALE_X, 4);
    STFS(R(30) + AC_SCALE_Y, 4);
    STFS(R(30) + AC_SCALE_Z, 4);
    STFS(R(30) + AC_SPEED_MAX_X, 3);
    STFS(R(30) + AC_SPEED_MAX_Y, 2);
    STFS(R(30) + 252, 3);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 1);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    STFS(R(30) + 208, 3);
    STFS(R(30) + 212, 1);
    STFS(R(30) + 216, 3);
    BL(0x809C8EF4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, R(30) + AC_POS_X);
    R(4) = R(30);
    STFS(R(30) + 568, 0);
    R(3) = R(30) + 328;
    R(5) = R(31) + 168;
    BL(0x809C8F0Cu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x809C8F14u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = 2;
    gm_set_u8(R(30) + 877, (uint8_t)R(3));
    R(0) = rotl32(R(0), 4) & 0x3u;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    gm_set_u32(R(30) + 1276, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(ENEMYMNG_P);
        R(3) = gm_u32(R(4) + 332);
        R(0) = R(3) + 1;
        gm_set_u32(R(4) + 332, R(0));
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C8F58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809C8F80: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 4, + 96, + 258 */
static void eb3_c8f80(GM_CTX) {
    I2_FN(0x809C8F80u);
    NV_R(31, EB3_BSS_2A78);
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(5), 4) & 0x3u;
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = R(31) + 400;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C8FC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = R(31) + 784;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C8FE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPU(R(0), 0x3u) == 0) {
        R(6) = rotl32(R(5), 28) & 0x3u;
        R(0) = rotl32(R(5), 29) & 0x2u;
        R(5) = rotl32(R(5), 28) & 0x1u;
        R(4) = D_8042C1A4;
        cr_cmp_u(ctx, 0, R(6), 0x1u);
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        gm_set_u32(R(3) + 1528, R(6));
        gm_set_u8(R(3) + 840, (uint8_t)R(5));
        st16(base, (R(3) + 258), R(0));
        if (!CR_BIT(ctx, 1)) {
            R(12) = gm_u32(R(3) + 96);
            R(4) = R(31) + 592;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809C9030u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(3) + 96);
        R(4) = R(31) + 656;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C9048u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(4) = R(3) + 172;
    BL(0x809C9054u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = D_8042C1A4;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(3) = R(30);
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    R(4) = R(31) + 16;
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9084u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809C90A0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 96, + 1352 (by use) */
static void eb3_createModel_90a0(GM_CTX) {
    I2_FN(0x809C90A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EB3_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1320;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809C90E0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 32;
    R(3) = R(3) + 4;
    BL(0x809C90F8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1348, R(3));
    R(3) = R(29) + 1348;
    R(4) = R(30) + 32;
    BL(0x809C9108u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1352;
    R(4) = sp + 24;
    R(5) = R(29) + 1320;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x809C912Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1352;
    BL(0x809C9134u, hle_sub_80064BD0);
    R(3) = R(29) + 1348;
    R(4) = R(30) + 40;
    BL(0x809C9140u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1416;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1320;
    R(7) = 0;
    BL(0x809C9160u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1348;
    R(4) = R(30) + 32;
    BL(0x809C916Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1320;
    R(7) = 0;
    R(8) = 1;
    BL(0x809C9190u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1352);
    R(3) = R(29) + 1352;
    R(4) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C91A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1472;
    R(4) = 1;
    R(5) = 0;
    BL(0x809C91B8u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1472;
    LFS(1, F_0_E61C);
    R(4) = 0;
    BL(0x809C91CCu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 660);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C91E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1320;
    BL(0x809C91E8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809C9210: (empty; no StateID or vtable here refers to it) (by use) */
static void eb3_noop_c9210(GM_CTX) {
    return;
}

/* 0x809C9220: daEnBomhei_c::execute (vtable 0x80ADDBD8 + 0x20) */
static void eb3_execute(GM_CTX) {
    I2_FN(0x809C9220u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C9250u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9264u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EB3_SID_INICELUMP;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C927Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C92A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C92B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    int skip_21 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 1516);
        if (CMPS(R(0), 0) > 0) {
            R(12) = gm_u32(R(29) + 1472);
            R(3) = R(29) + 1472;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809C92E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 0x80430000u;
            NV_R(31, gm_u32(R(29) + 0));
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(3) = sp + 8;
            R(4) = R(29) + AC_POS_X;
            BL(0x809C9300u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = R(31);
            R(6) = sp + 8;
            R(4) = 461;
            R(7) = 0;
            BL(0x809C9318u, fn_80198660);
        }
        R(3) = gm_u32(R(29) + 1576);
        if (CMPS(R(3), 0) > 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(29) + 1576, R(0));
        }
        R(3) = R(29);
        BL(0x809C9334u, hle_fn_80065110);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(29);
            R(4) = R(29) + AC_POS_X;
            BL(0x809C9348u, fn_800975F0);
            if (CMPS(R(3), 0) == 0) {
                skip_21 = 1;
            }
        }
        if (!skip_21) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB3_SID_EXPLODE;
            ctx->ctr = R(12);
            { ctx->lr = 0x809C936Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x809C9378u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809C93A0: daEnBomhei_c::preDraw (vtable 0x80ADDBD8 + 0x30) */
static void eb3_preDraw(GM_CTX) {
    I2_FN(0x809C93A0u);
    NV_R(31, R(3));
    BL(0x809C93B8u, hle_beforeDraw__5dEn_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C93DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EB3_SID_EXPLODE;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C93F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x809C9420: daEnBomhei_c::draw (vtable 0x80ADDBD8 + 0x2C) */
static void eb3_draw(GM_CTX) {
    I2_FN(0x809C9420u);
    { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C943Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809C9450: not read further (by use): calls fn_80097A20, fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs ..; fields + 0, + 172, + 176, + 180, + 256, + 258, + 260 */
static void eb3_c9450(GM_CTX) {
    I2_FN(0x809C9450u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_RO_E548);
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
    st16(base, sp + 24, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C94B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EB3_SID_CARRY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C94C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(30);
        R(3) = sp + 28;
        R(5) = R(30) + 1540;
        BL(0x809C94E8u, hle_fn_80097A20);
        LFS(1, sp + 32);
        LFS(0, sp + 36);
        LFS(2, sp + 28);
        STFS(sp + 44, 1);
        STFS(sp + 48, 0);
        STFS(sp + 40, 2);
        STFS(R(30) + AC_POS_X, 2);
        LFS(0, sp + 44);
        STFS(R(30) + AC_POS_Y, 0);
    }
    R(3) = sp + 40;
    R(4) = sp + 20;
    R(5) = 1;
    BL(0x809C951Cu, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(30) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x809C9530u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x809C9544u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 212);
    R(3) = sp + 200;
    LFS(2, R(31) + 220);
    FU(3) = FU(1);
    BL(0x809C9558u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 200;
    R(5) = R(3);
    BL(0x809C9568u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x809C957Cu, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 212);
    R(3) = sp + 152;
    LFS(2, R(31) + 228);
    FU(3) = FU(1);
    BL(0x809C9590u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 152;
    R(5) = R(3);
    BL(0x809C95A0u, PSMTXConcat_801C0540);
    LFS(1, R(31) + 212);
    R(3) = sp + 104;
    LFS(2, R(31) + 224);
    FU(3) = FU(1);
    BL(0x809C95B4u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x809C95C4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x809C95D8u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, R(31) + 212);
    R(3) = sp + 56;
    LFS(2, R(31) + 232);
    FU(3) = FU(1);
    BL(0x809C95ECu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x809C95FCu, PSMTXConcat_801C0540);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 124;
    BL(0x809C9608u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1352;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x809C9614u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1352;
    R(4) = 0;
    BL(0x809C9620u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30);
    BL(0x809C9628u, hle_fn_3_269D0);
}

/* 0x809C9640: daEnBomhei_c::deleteReady (vtable 0x80ADDBD8 + 0x38) */
static void eb3_deleteReady(GM_CTX) {
    return;
}

/* 0x809C9650: daEnBomhei_c::doDelete (vtable 0x80ADDBD8 + 0x14) */
static void eb3_doDelete(GM_CTX) {
    I2_FN(0x809C9650u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x809C9678u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 10872);
            BL(0x809C968Cu, hle_search__7fBase_cFUi);
            if (CMPU(R(3), R(29)) == 0) {
                R(3) = R(30);
                R(4) = R(29);
                BL(0x809C96A0u, hle_fn_8012E510);
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(29) + FB_PARAM);
    R(0) = rotl32(R(0), 4) & 0x3u;
    if (CMPU(R(0), 0x2u) != 0) {
        R(5) = 0x80430000u;
        R(4) = gm_u32(ENEMYMNG_P);
        R(3) = gm_u32(R(4) + 332);
        R(0) = R(3) - 1;
        gm_set_u32(R(4) + 332, R(0));
        R(3) = gm_u32(ENEMYMNG_P);
        R(0) = gm_u32(R(3) + 332);
        if (CMPS(R(0), 0) < 0) {
            R(0) = 0;
            gm_set_u32(R(3) + 332, R(0));
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809C9710: daEnBomhei_c::finalUpdate (vtable 0x80ADDBD8 + 0x5C) */
static void eb3_finalUpdate(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 656);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809C9720: daEnBomhei_c::ActorDrawCullCheck (vtable 0x80ADDBD8 + 0x60) */
static void eb3_ActorDrawCullCheck(GM_CTX) {
    I2_FN(0x809C9720u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809C9748u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EB3_SID_CARRY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9760u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x809C9780u, hle_isOutOfView__13dStageActor_cFv);
    }
}

/* 0x809C97A0: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void eb3_c97a0(GM_CTX) {
    I2_FN(0x809C97A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1352;
    BL(0x809C97BCu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = EB3_DATA_DB90;
    BL(0x809C97D0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1352;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 16;
    BL(0x809C97F0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 16;
    R(4) = R(31) + 1580;
    BL(0x809C97FCu, hle_fn_8016F130);
}

/* 0x809C9810: not read further (by use): calls Actor_GetVec3WithValuesAdded, checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c; fields + 172, + 258, + 911, + 1552, + 1556, + 1560, + 1564 */
static void eb3_c9810(GM_CTX) {
    I2_FN(0x809C9810u);
    gptr sp = gm_frame_sp;
    NV_R(30, EB3_RO_E548);
    NV_R(29, R(3));
    R(4) = R(29);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(3) = sp + 36;
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    BL(0x809C9848u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = R(29);
    R(3) = sp + 24;
    BL(0x809C9854u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = R(29);
    R(3) = sp + 12;
    BL(0x809C9860u, hle_Actor_GetVec3WithValuesAdded);
    LFS(5, sp + 20);
    R(3) = D_8042C1A0;
    LFS(4, sp + 28);
    R(3) = gm_u8(R(3) + R(31));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 72, R(0));
    R(6) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(0) = (int8_t)R(3);
    R(5) = R(30) + 240;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 76, R(0));
    LFS(3, R(5) + R(6));
    R(3) = sp + 60;
    { uint32_t ea_ = (R(30) + 256); FU(1) = ld64(base, ea_); }
    R(4) = sp + 48;
    { uint32_t ea_ = sp + 72; FU(0) = ld64(base, ea_); }
    R(5) = sp + 8;
    LFS(2, sp + 36);
    R(7) = 1;
    FS(1, F(0) - F(1));
    LFS(0, R(30) + 224);
    FS(2, F(3) + F(2));
    STFS(sp + 64, 4);
    R(8) = 0;
    FS(1, F(0) * F(1));
    STFS(sp + 60, 2);
    LFS(0, R(30) + 212);
    FS(1, F(2) + F(1));
    STFS(sp + 68, 5);
    STFS(sp + 52, 4);
    STFS(sp + 48, 1);
    STFS(sp + 56, 5);
    LFS(2, R(29) + 1556);
    LFS(1, R(29) + 1552);
    LFS(4, R(29) + 1564);
    LFS(3, R(29) + 1560);
    STFS(R(29) + 356, 1);
    STFS(R(29) + 360, 2);
    STFS(R(29) + 364, 3);
    STFS(R(29) + 368, 4);
    STFS(sp + 8, 0);
    R(6) = gm_u8(R(29) + 911);
    BL(0x809C9910u, checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c_80075FD0);
    if (CMPS(R(3), 0) != 0) {
        LFS(4, sp + 60);
        LFS(1, sp + 8);
        LFS(0, R(30) + 220);
        FS(2, F(4) - F(1));
        LFS(3, R(30) + 248);
        FS(4, F(4) + F(1));
        LFS(1, R(29) + AC_POS_X);
        STFS(R(29) + 360, 0);
        FS(2, F(3) * F(2));
        FS(3, F(3) * F(4));
        STFS(R(29) + 368, 0);
        FU(2) = FU(2) & ~0x8000000000000000ull;
        FS(0, F(3) - F(1));
        F(1) = frsp(F(2));
        STFS(R(29) + 356, 0);
        STFS(R(29) + 364, 1);
    }
}

/* 0x809C9980: daEnBomhei_c::setSpinLiftUpActor (vtable 0x80ADDBD8 + 0x78) */
static void eb3_setSpinLiftUpActor(GM_CTX) {
    I2_FN(0x809C9980u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C99A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = 0x80AD0000u;
    LFS(0, F_0_E61C);
    R(0) = (int8_t)R(0);
    gm_set_u8(R(31) + 909, (uint8_t)R(0));
    R(3) = R(31);
    R(4) = EB3_SID_CARRY;
    gm_set_u32(R(31) + 1572, R(0));
    STFS(R(31) + 1540, 0);
    STFS(R(31) + 1544, 0);
    STFS(R(31) + 1548, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C99E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809C9A00: daEnBomhei_c::Normal_VsPlHitCheck (vtable 0x80ADDBD8 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x809C9A00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(24, gm_u32(R(5) + 4));
    NV_R(25, R(3));
    R(3) = gm_u32(R(24) + 10872);
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(29, EB3_BSS_2A78);
    NV_R(30, EB3_RO_E548);
    BL(0x809C9A3Cu, hle_search__7fBase_cFUi);
    if (CMPU(R(3), R(25)) == 0) {
        R(11) = sp + 80;
        return;
    }
    LFS(1, R(26) + 80);
    LFS(0, R(30) + 212);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(12) = gm_u32(R(24) + 96);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = R(24);
    R(0) = cntlzw(R(0));
    R(12) = gm_u32(R(12) + 108);
    NV_R(28, rotl32(R(0), 27) & 0xFFu);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9A78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(25) + 916);
    NV_R(31, gm_u8(R(3) + 0));
    R(3) = R(25) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(29) + 80;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9AA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(25);
        R(4) = R(24);
        BL(0x809C9AC0u, hle_fn_80096330);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, R(30) + 212);
            R(3) = R(25);
            LFS(1, R(30) + 264);
            R(4) = R(29) + 140;
            LFS(0, R(30) + 268);
            gm_set_u32(R(25) + 1572, R(31));
            STFS(R(25) + 1540, 2);
            STFS(R(25) + 1544, 1);
            STFS(R(25) + 1548, 0);
            R(12) = gm_u32(R(25) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809C9AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 80;
            return;
        }
        R(0) = rotl32(R(31), 1) & 0x1FEu;
        gm_set_u8(R(25) + 840, (uint8_t)R(28));
        R(3) = R(25) + R(0);
        R(4) = R(25);
        R(0) = 32;
        st16(base, (R(3) + 1284), R(0));
        R(3) = sp + 36;
        BL(0x809C9B20u, hle_Actor_GetVec3WithValuesAdded);
        R(3) = R(31);
        BL(0x809C9B28u, getRemotePlayer__6dAudioFi_80069530);
        R(4) = 0x80430000u;
        NV_R(26, R(3));
        NV_R(27, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(3) = sp + 16;
        R(4) = sp + 36;
        BL(0x809C9B40u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(27);
        R(6) = R(26);
        R(5) = sp + 16;
        R(4) = 405;
        BL(0x809C9B54u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        gm_set_u8(R(25) + 909, (uint8_t)R(31));
        R(3) = R(25);
        R(4) = R(29) + 272;
        gm_set_u8(R(25) + 644, (uint8_t)R(31));
        R(12) = gm_u32(R(25) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C9B74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 80;
        return;
    }
    R(12) = gm_u32(R(25) + 916);
    R(3) = R(25) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9B8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(29) + 208;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9BA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(25) + 916);
        R(3) = R(25) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C9BC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(29) + 272;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C9BD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(25);
            R(4) = R(26);
            R(5) = R(27);
            R(6) = 0;
            BL(0x809C9C74u, hle_usedForDeterminingStatePress_or_playerCollision);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(25) + 916);
                R(3) = R(25) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C9C90u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(29) + 400;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C9CA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(11) = sp + 80;
                    return;
                }
                R(12) = gm_u32(R(25) + 916);
                R(3) = R(25) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C9CC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(29) + 140;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C9CDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(11) = sp + 80;
                    return;
                }
                R(3) = R(25);
                R(4) = R(26);
                R(5) = R(27);
                BL(0x809C9CFCu, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
                R(11) = sp + 80;
                return;
            }
            if (CMPS(R(3), 1) == 0) {
                gm_set_u8(R(25) + 909, (uint8_t)R(31));
                R(3) = R(25) + 916;
                gm_set_u8(R(25) + 644, (uint8_t)R(31));
                R(12) = gm_u32(R(25) + 916);
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C9D24u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(29) + 140;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C9D38u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(25) + FB_VTABLE);
                    R(3) = R(25);
                    R(4) = R(29) + 272;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x809C9D60u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(11) = sp + 80;
                    return;
                }
                R(12) = gm_u32(R(25) + FB_VTABLE);
                R(3) = R(25);
                R(12) = gm_u32(R(12) + 652);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C9D78u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(11) = sp + 80;
                return;
            }
            if (CMPS(R(3), 3) == 0) {
                R(0) = gm_u32(R(25) + 1516);
                gm_set_u8(R(25) + 840, (uint8_t)R(28));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                gm_set_u8(R(25) + 909, (uint8_t)R(31));
                gm_set_u8(R(25) + 644, (uint8_t)R(31));
                if (CR_BIT(ctx, 0)) {
                    R(0) = 240;
                    gm_set_u32(R(25) + 1516, R(0));
                    LFS(1, R(30) + 212);
                    R(3) = R(25) + 1472;
                    R(4) = 0;
                    BL(0x809C9DB4u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
                }
                R(12) = gm_u32(R(25) + FB_VTABLE);
                R(3) = R(25);
                R(12) = gm_u32(R(12) + 668);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C9DC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(25) + FB_VTABLE);
                R(3) = R(25);
                R(4) = R(29) + 208;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C9DE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(11) = sp + 80;
            return;
        }
    }
    R(0) = rotl32(R(31), 1) & 0x1FEu;
    gm_set_u8(R(25) + 840, (uint8_t)R(28));
    R(3) = R(25) + R(0);
    R(4) = R(25);
    R(0) = 32;
    st16(base, (R(3) + 1284), R(0));
    R(3) = sp + 24;
    BL(0x809C9C08u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = R(31);
    BL(0x809C9C10u, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(26, R(3));
    NV_R(27, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = sp + 24;
    BL(0x809C9C28u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(27);
    R(6) = R(26);
    R(5) = sp + 8;
    R(4) = 405;
    BL(0x809C9C3Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    gm_set_u8(R(25) + 909, (uint8_t)R(31));
    R(3) = R(25);
    R(4) = R(29) + 272;
    gm_set_u8(R(25) + 644, (uint8_t)R(31));
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9C5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 80;
}

/* 0x809C9E00: (empty; no StateID or vtable here refers to it) (by use) */
static void eb3_noop_c9e00(GM_CTX) {
    return;
}

/* 0x809C9E10: daEnBomhei_c::Normal_VsYoshiHitCheck (vtable 0x80ADDBD8 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x809C9E10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(6) = 0x80AD0000u;
    LFS(1, R(4) + 88);
    NV_R(28, R(3));
    LFS(0, F_0_E61C);
    NV_R(29, R(4));
    NV_R(26, gm_u32(R(5) + 4));
    NV_R(30, R(5));
    cr_fcmp(ctx, 0, F(1), F(0));
    NV_R(31, EB3_BSS_2A78);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(12) = gm_u32(R(26) + 96);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = R(26);
    R(0) = cntlzw(R(0));
    R(12) = gm_u32(R(12) + 108);
    NV_R(25, rotl32(R(0), 27) & 0xFFu);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9E74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(27, gm_u8(R(3) + 0));
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    R(6) = 0;
    BL(0x809C9E8Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C9EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 80;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C9EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + 916);
            R(3) = R(28) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x809C9EE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 208;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x809C9EF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C9F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(31) + 272;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x809C9F2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(28);
                    R(4) = R(29);
                    R(5) = R(30);
                    BL(0x809C9FCCu, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
                    R(11) = sp + 64;
                    return;
                }
            }
        }
        if (CMPU(R(27), 0x4u) >= 0) {
            R(11) = sp + 64;
            return;
        }
        R(0) = rotl32(R(27), 1) & 0x1FEu;
        gm_set_u8(R(28) + 840, (uint8_t)R(25));
        R(5) = R(28) + R(0);
        R(4) = R(28);
        gm_set_u8(R(28) + 909, (uint8_t)R(27));
        R(0) = 32;
        R(3) = sp + 16;
        st16(base, (R(5) + 1284), R(0));
        gm_set_u8(R(28) + 644, (uint8_t)R(27));
        BL(0x809C9F6Cu, hle_Actor_GetVec3WithValuesAdded);
        R(3) = R(27);
        BL(0x809C9F74u, getRemotePlayer__6dAudioFi_80069530);
        R(4) = 0x80430000u;
        NV_R(27, R(3));
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(3) = sp + 8;
        R(4) = sp + 16;
        BL(0x809C9F8Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(6) = R(27);
        R(5) = sp + 8;
        R(4) = 405;
        BL(0x809C9FA0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809C9FB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 64;
        return;
    }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9FE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 464;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809C9FF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(26);
        BL(0x809CA014u, fn_800A0FB0);
    }
    R(11) = sp + 64;
}

/* 0x809CA030: daEnBomhei_c::Normal_VsEnHitCheck (vtable 0x80ADDBD8 + 0xF4; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x809CA030u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(6) = ld16(base, (R(5) + 56));
    NV_R(27, gm_u32(R(5) + 4));
    NV_R(28, R(3));
    R(0) = R(6) & 0x200u;
    CR0(ctx, R(0));
    NV_R(29, R(4));
    NV_R(30, R(5));
    NV_R(31, EB3_BSS_2A78);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 161);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(4) + 161, (uint8_t)R(0));
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CA084u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 464;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CA098u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(11) = sp + 32;
            return;
        }
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(4) = R(31) + 464;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CA0C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u8(R(4) + 45);
    if (CMPU(R(0), 0x9u) == 0) {
        R(0) = R(6) & 0x100u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 300);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CA0E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(30) + 161);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(30) + 161, (uint8_t)R(0));
                R(0) = gm_u8(R(29) + 161);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(29) + 161, (uint8_t)R(0));
                R(11) = sp + 32;
                return;
            }
        }
    }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA120u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 140;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA134u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 52);
        R(0) = R(0) & 0x200u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = ld16(base, (R(27) + 8));
            if (CMPU(R(0), 0xDDu) != 0) {
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(3) = R(28);
                R(4) = R(29);
                R(5) = R(30);
                R(12) = gm_u32(R(12) + 300);
                ctx->ctr = R(12);
                { ctx->lr = 0x809CA178u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(30) + 161);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(30) + 161, (uint8_t)R(0));
                    R(11) = sp + 32;
                    return;
                }
            }
        }
    }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA1A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 16;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA1B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x809CA22Cu, spriteCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C10);
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u8(R(28) + 840);
    LFS(1, R(29) + 92);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_22 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_E61C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) skip_22 = 1;
    }
    if (!skip_22) {
        if (CMPS(R(0), 0) != 0) {
            R(11) = sp + 32;
            return;
        }
        R(3) = 0x80AD0000u;
        LFS(0, F_0_E61C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(11) = sp + 32;
            return;
        }
    }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(4) = R(31) + 528;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 32;
}

/* 0x809CA250: not read further (by use): calls checkWall__5dBc_cFPf, setFrameForEntry__Q23m3d8anmClrFfi; fields + 96, + 840, + 916, + 1516 */
static void eb3_ca250(GM_CTX) {
    I2_FN(0x809CA250u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809CA27Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EB3_SID_WAKIDASHI;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA294u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(30) + 840);
        R(0) = 0x43300000u;
        R(5) = 0x80AD0000u;
        R(4) = R(4) ^ 0x1u;
        R(3) = D_8042C1A0;
        R(6) = gm_u8(R(3) + R(4));
        R(3) = R(30) + 492;
        gm_set_u32(sp + 16, R(0));
        R(4) = sp + 8;
        R(0) = (int8_t)R(6);
        { uint32_t ea_ = (R(5) - 6584); FU(1) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        STFS(sp + 8, 0);
        BL(0x809CA2ECu, checkWall__5dBc_cFPf_8006FA40);
    }
    NV_R(31, 0x80AD0000u);
    R(3) = R(30);
    LFS(0, F_0_E61C);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA314u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1516);
    if (CMPS(R(0), 0) < 0) {
        R(0) = 240;
        gm_set_u32(R(30) + 1516, R(0));
        LFS(1, R(31) - 6628);
        R(3) = R(30) + 1472;
        R(4) = 0;
        BL(0x809CA338u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_SLEEP;
        ctx->ctr = R(12);
        { ctx->lr = 0x809CA354u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809CA370: daEnBomhei_c::block_hit_init (vtable 0x80ADDBD8 + 0x64) */
static void eb3_block_hit_init(GM_CTX) {
    I2_FN(0x809CA370u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 24;
    NV_R(31, EB3_RO_E548);
    LFS(0, R(31) + 272);
    NV_R(29, R(3));
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    STFS(sp + 16, 1);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    STFS(sp + 32, 0);
    BL(0x809CA3BCu, hle_fn_800954D0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(29) + AC_POS_X;
    BL(0x809CA3D0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x809CA3E4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(4) = gm_u8(R(29) + 1112);
    LFS(1, R(31) + 276);
    R(3) = D_8042C1B0;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(0, R(31) + 212);
    LFS(2, R(3) + R(0));
    R(3) = R(29);
    gm_set_u8(R(29) + 840, (uint8_t)R(4));
    STFS(R(29) + AC_SPEED_X, 2);
    STFS(R(29) + AC_SPEED_Y, 1);
    STFS(R(29) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA424u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 1516);
    if (CMPS(R(0), 0) < 0) {
        R(0) = 240;
        gm_set_u32(R(29) + 1516, R(0));
        LFS(1, R(31) + 212);
        R(3) = R(29) + 1472;
        R(4) = 0;
        BL(0x809CA448u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_SLEEP;
        ctx->ctr = R(12);
        { ctx->lr = 0x809CA464u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809CA480: daEnBomhei_c::hitCallback_Shell (vtable 0x80ADDBD8 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_hitCallback_Shell(GM_CTX) {
    I2_FN(0x809CA480u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(25, gm_u32(R(5) + 4));
    NV_R(28, R(3));
    LFS(1, R(3) + AC_POS_X);
    NV_R(26, R(4));
    LFS(0, R(3) + 208);
    LFS(3, R(25) + 172);
    LFS(2, R(25) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x809CA4BCu, hle_fn_80064A30);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(28);
    R(4) = R(25);
    BL(0x809CA4CCu, hle_fn_80026C00);
    NV_R(31, R(3));
    R(3) = R(28);
    R(4) = R(26);
    R(5) = R(25);
    BL(0x809CA4E0u, hle_fn_80026CA0);
    cr_cmp_u(ctx, 0, R(31), 0x4u);
    NV_R(29, -1);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(28) + 1296);
        R(3) = 0;
        if (CMPS(R(0), 2) == 0) {
            R(3) = 1;
        }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(4) = gm_u32(R(25) + 308);
        R(0) = R(0) | R(3);
        R(3) = R(25);
        R(5) = rotl32(R(0), 1) & 0x1u;
        BL(0x809CA518u, hle_fn_80065B80);
        R(3) = gm_u32(R(25) + 308);
        R(0) = R(3) + 1;
        gm_set_u32(R(25) + 308, R(0));
        if (CMPS(R(0), 8) >= 0) {
            R(0) = 8;
            gm_set_u32(R(25) + 308, R(0));
        }
        R(4) = gm_u32(R(25) + 308);
        R(3) = R(28) + 1296;
        BL(0x809CA540u, getComboScore__10dEnCombo_cFi_8009F710);
        NV_R(29, R(3));
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(25, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(28) + AC_POS_X;
        BL(0x809CA55Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(25);
        R(5) = sp + 8;
        R(4) = 379;
        R(6) = 0;
        BL(0x809CA570u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(3) = 0x80AD0000u;
    { uint32_t ea_ = R(3) - 6560; R(25) = ld32(base, ea_); R(3) = ea_; }
    R(6) = 0x80430000u;
    R(11) = gm_u32(R(3) + 16);
    R(5) = 0x80430000u;
    R(10) = gm_u32(R(3) + 24);
    R(4) = 0x80430000u;
    NV_R(26, gm_u32(R(3) + 4));
    R(0) = 1;
    NV_R(27, gm_u32(R(3) + 8));
    R(8) = rotl32(R(30), 2) & 0x3FCu;
    R(7) = D_8042C1B0;
    R(12) = gm_u32(R(3) + 12);
    R(9) = gm_u32(R(3) + 28);
    R(3) = 1;
    gm_set_u32(sp + 44, R(9));
    LFS(3, R(7) + R(8));
    LFS(2, F_3_9);
    LFS(1, F_M4);
    LFS(0, F_M0_24375);
    gm_set_u32(sp + 16, R(25));
    gm_set_u32(sp + 20, R(26));
    gm_set_u32(sp + 24, R(27));
    gm_set_u32(sp + 28, R(12));
    gm_set_u8(R(28) + 1074, (uint8_t)R(0));
    STFS(R(28) + 1044, 3);
    STFS(R(28) + 1048, 2);
    STFS(R(28) + 1052, 1);
    STFS(R(28) + 1056, 0);
    gm_set_u32(R(28) + 1060, R(11));
    gm_set_u32(sp + 32, R(11));
    R(11) = sp + 80;
    gm_set_u32(R(28) + 1064, R(29));
    gm_set_u32(R(28) + 1068, R(10));
    gm_set_u8(R(28) + 1072, (uint8_t)R(30));
    gm_set_u8(R(28) + 1073, (uint8_t)R(31));
    gm_set_u32(sp + 40, R(10));
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    gm_set_u32(sp + 36, R(29));
    gm_set_u8(sp + 44, (uint8_t)R(30));
    gm_set_u8(sp + 45, (uint8_t)R(31));
}

/* 0x809CA640: daEnBomhei_c::hitCallback_Fire (vtable 0x80ADDBD8 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_hitCallback_Fire(GM_CTX) {
    I2_FN(0x809CA640u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_RO_E548);
    NV_R(30, R(3));
    LFS(4, R(31) + 212);
    R(4) = gm_u32(R(5) + 4);
    LFS(0, R(4) + 232);
    cr_fcmp(ctx, 0, F(0), F(4));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(6) = 0x80430000u;
    R(5) = cntlzw(R(0));
    LFS(0, R(31) + 312);
    NV_R(28, rotl32(R(5), 27) & 0xFFu);
    R(4) = D_8042C1A0;
    R(4) = gm_u8(R(4) + R(28));
    R(0) = 0x43300000u;
    R(7) = rotl32(R(5), 28) & 0x1FEu;
    gm_set_u32(sp + 32, R(0));
    R(4) = (int8_t)R(4);
    { uint32_t ea_ = (R(31) + 256); FU(3) = ld64(base, ea_); }
    R(0) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(0));
    R(6) = R(6) - 15964;
    LFS(1, R(31) + 248);
    { uint32_t ea_ = sp + 32; FU(2) = ld64(base, ea_); }
    R(5) = 0x80430000u;
    R(0) = (int16_t)ld16(base, (R(6) + R(7)));
    R(4) = R(30) + AC_POS_X;
    FS(2, F(2) - F(3));
    gm_set_u8(R(3) + 840, (uint8_t)R(28));
    st16(base, (R(3) + 258), R(0));
    FS(1, F(1) * F(2));
    STFS(R(3) + 236, 0);
    STFS(R(3) + 232, 1);
    STFS(R(3) + 244, 4);
    R(3) = sp + 8;
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
    BL(0x809CA6FCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x809CA710u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = gm_u32(R(30) + 1568);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 1568, R(0));
    if (!CR_BIT(ctx, 0)) {
        R(4) = R(30);
        R(3) = sp + 16;
        BL(0x809CA72Cu, hle_Actor_GetVec3WithValuesAdded);
        R(3) = 0x80430000u;
        R(5) = R(28);
        R(3) = gm_u32(R(3) - 25280);
        R(4) = sp + 16;
        R(6) = 1;
        R(7) = 0;
        BL(0x809CA748u, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA75Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1516);
    if (CMPS(R(0), 0) < 0) {
        R(0) = 240;
        gm_set_u32(R(30) + 1516, R(0));
        LFS(1, R(31) + 212);
        R(3) = R(30) + 1472;
        R(4) = 0;
        BL(0x809CA780u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_SLEEP;
        ctx->ctr = R(12);
        { ctx->lr = 0x809CA79Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x809CA7C0: daEnBomhei_c::hitCallback_Ice (vtable 0x80ADDBD8 + 0x134; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_hitCallback_Ice(GM_CTX) {
    I2_FN(0x809CA7C0u);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1168);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    NV_R(31, gm_u32(R(5) + 4));
    R(4) = 0x80AD0000u;
    LFS(0, F_0_E61C);
    LFS(1, R(31) + 232);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = 0;
        gm_set_u8(R(3) + 1152, (uint8_t)R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(3) + 1152, (uint8_t)R(0));
    }
    R(4) = 0x80AD0000u;
    R(3) = R(3) + 1472;
    LFS(1, F_0_E61C);
    R(4) = 0;
    BL(0x809CA838u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(30);
        BL(0x809CA844u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 10872);
            BL(0x809CA858u, hle_search__7fBase_cFUi);
            if (CMPU(R(3), R(28)) == 0) {
                R(3) = R(29);
                R(4) = R(28);
                BL(0x809CA86Cu, hle_fn_8012E510);
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA88Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(28);
    R(0) = (int8_t)R(0);
    gm_set_u32(R(28) + 1204, R(0));
    R(4) = D_80358004;
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA8B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = -1;
    gm_set_u32(R(28) + 1516, R(0));
    R(3) = 1;
    gm_set_u8(R(28) + 909, (uint8_t)R(0));
}

/* 0x809CA8F0: daEnBomhei_c::returnState_Ice (vtable 0x80ADDBD8 + 0x238; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_returnState_Ice(GM_CTX) {
    R(0) = -1;
    gm_set_u8(R(3) + 909, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EB3_SID_AFTERICE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809CA910: daEnBomhei_c::hitCallback_HipAttk (vtable 0x80ADDBD8 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x809CA910u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA944u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(3) + 0);
    if (CMPU(R(4), 0x4u) >= 0) {
        R(3) = 1;
        return;
    }
    R(0) = rotl32(R(4), 1) & 0x1FEu;
    R(3) = R(31) + R(0);
    R(0) = ld16(base, (R(3) + 1284));
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    LFS(1, R(31) + AC_POS_X);
    LFS(0, R(29) + 172);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = 0;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    }
    gm_set_u8(R(31) + 909, (uint8_t)R(4));
    R(5) = 0x80430000u;
    R(3) = sp + 8;
    R(4) = R(31) + AC_POS_X;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    BL(0x809CA9B4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x809CA9C8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = R(29) + 172;
    R(12) = gm_u32(R(12) + 524);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CA9E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 909);
    R(4) = 16;
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(31) + R(0);
    st16(base, (R(3) + 1284), R(4));
    R(0) = gm_u32(R(31) + 1516);
    if (CMPS(R(0), 0) < 0) {
        R(4) = 0x80AD0000u;
        R(0) = 240;
        LFS(1, F_0_E61C);
        R(3) = R(31) + 1472;
        gm_set_u32(R(31) + 1516, R(0));
        R(4) = 0;
        BL(0x809CAA20u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CAA34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EB3_SID_SLIDE;
    ctx->ctr = R(12);
    { ctx->lr = 0x809CAA50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809CAA70: daEnBomhei_c::hitCallback_YoshiHipAttk (vtable 0x80ADDBD8 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x809CAA70u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809CAAA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EB3_SID_EXPLODE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CAABCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(29) + AC_POS_X;
        BL(0x809CAAE0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 404;
        R(6) = 0;
        BL(0x809CAAF4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(4) = gm_u32(R(30) + 4);
        R(3) = R(29);
        BL(0x809CAB00u, fn_800A0FB0);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x809CAB30: daEnBomhei_c::createIceActor (vtable 0x80ADDBD8 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_createIceActor(GM_CTX) {
    I2_FN(0x809CAB30u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_RO_E548);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809CAB64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EB3_SID_WALK;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CAB7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    int skip_23 = 0;
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CABA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EB3_SID_TURN;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CABB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_23 = 1;
    }
    if (!skip_23) {
        LFS(2, R(30) + AC_POS_Y);
        LFS(1, R(31) + 316);
        LFS(0, R(31) + 320);
        FS(2, F(2) - F(1));
        LFS(3, R(30) + AC_POS_Z);
        LFS(1, R(30) + AC_POS_X);
        STFS(sp + 20, 1);
        STFS(sp + 24, 2);
        STFS(sp + 28, 3);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
    } else {
        LFS(3, R(31) + 316);
        LFS(2, R(30) + AC_POS_Z);
        LFS(0, R(30) + AC_POS_Y);
        FS(4, F(3) + F(2));
        LFS(1, R(31) + 320);
        FS(3, F(0) - F(3));
        LFS(2, R(30) + AC_POS_X);
        LFS(0, R(31) + 312);
        STFS(sp + 20, 2);
        STFS(sp + 24, 3);
        STFS(sp + 28, 4);
        STFS(sp + 8, 1);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
    }
    R(0) = 0;
    gm_set_u32(sp + 36, R(0));
    LFS(3, sp + 20);
    R(3) = R(30) + 1156;
    gm_set_u32(sp + 40, R(0));
    R(4) = sp + 32;
    LFS(2, sp + 24);
    R(5) = 1;
    gm_set_u32(sp + 44, R(0));
    LFS(1, sp + 28);
    gm_set_u32(sp + 48, R(0));
    LFS(6, sp + 8);
    gm_set_u32(sp + 52, R(0));
    LFS(5, sp + 12);
    gm_set_u32(sp + 56, R(0));
    LFS(4, sp + 16);
    gm_set_u32(sp + 60, R(0));
    LFS(0, R(31) + 212);
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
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
    BL(0x809CACD8u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x809CACF4u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x809CAD10: daEnBomhei_c::EtcDamageCheck (vtable 0x80ADDBD8 + 0xF0; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_EtcDamageCheck(GM_CTX) {
    I2_FN(0x809CAD10u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    BL(0x809CAD34u, hle_stageActorCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = ld16(base, (R(30) + 56));
    NV_R(31, gm_u32(R(30) + 4));
    R(0) = R(0) & 0x200u;
    CR0(ctx, R(0));
    NV_R(30, gm_u32(R(29) + 4));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 161);
        R(3) = R(30) + 916;
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(29) + 161, (uint8_t)R(0));
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CAD78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        NV_R(31, 0x80B10000u);
        R(4) = R(31) + 11336;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CAD90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(4) = R(31) + 11336;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CADB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 1;
        return;
    }
    R(3) = ld16(base, (R(31) + 8));
    R(3) = R(3) + 0x10000u;
    R(0) = R(3) - 106;
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(0) = gm_u32(R(30) + 1516);
        if (CMPS(R(0), 0) < 0) {
            R(4) = 0x80AD0000u;
            R(0) = 240;
            LFS(1, F_0_E61C);
            R(3) = R(30) + 1472;
            gm_set_u32(R(30) + 1516, R(0));
            R(4) = 0;
            BL(0x809CAE00u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EB3_SID_SLEEP;
            ctx->ctr = R(12);
            { ctx->lr = 0x809CAE1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(31);
        BL(0x809CAE24u, fn_80040EC0);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x809CAE50: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 909 */
static void eb3_cae50(GM_CTX) {
    I2_FN(0x809CAE50u);
    R(7) = EB3_RO_E548;
    R(5) = R(7) + 72;
    NV_R(31, R(3));
    R(6) = R(7) + 60;
    R(7) = R(7) + 84;
    R(4) = R(31);
    R(3) = R(3) + 492;
    BL(0x809CAE84u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u8(R(31) + 909);
    gm_set_u8(R(31) + 644, (uint8_t)R(0));
}

/* 0x809CAEA0: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void eb3_caea0(GM_CTX) {
    R(4) = R(3);
    R(7) = EB3_RO_E548;
    R(3) = R(3) + 492;
    R(5) = R(7) + 32;
    R(6) = R(7) + 20;
    R(7) = R(7) + 48;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x809CAEC0: not read further (by use): no calls; fields + 840 */
static void eb3_caec0(GM_CTX) {
    I2_FN(0x809CAEC0u);
    gptr sp = gm_frame_sp;
    R(11) = EB3_RO_E690;
    R(10) = gm_u32(R(11) + 0);
    NV_R(31, R(3));
    R(9) = gm_u32(R(11) + 4);
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 96);
    R(4) = gm_u32(R(11) + 28);
    gm_set_u32(sp + 36, R(4));
    R(0) = gm_u8(R(31) + 840);
    R(8) = gm_u32(R(11) + 8);
    R(7) = gm_u32(R(11) + 12);
    R(6) = gm_u32(R(11) + 16);
    R(5) = gm_u32(R(11) + 20);
    R(4) = gm_u32(R(11) + 24);
    R(12) = gm_u32(R(12) + 108);
    gm_set_u32(sp + 8, R(10));
    gm_set_u32(sp + 12, R(9));
    gm_set_u32(sp + 16, R(8));
    gm_set_u32(sp + 20, R(7));
    gm_set_u32(sp + 24, R(6));
    gm_set_u32(sp + 28, R(5));
    gm_set_u32(sp + 32, R(4));
    gm_set_u8(sp + 36, (uint8_t)R(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x809CAF38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(7) = gm_u8(R(3) + 0);
    R(6) = 1;
    LFS(2, sp + 12);
    LFS(3, sp + 8);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(5) = gm_u32(sp + 24);
    R(4) = gm_u32(sp + 28);
    R(3) = gm_u32(sp + 32);
    R(0) = gm_u8(sp + 36);
    gm_set_u8(R(31) + 1074, (uint8_t)R(6));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(5));
    gm_set_u32(R(31) + 1064, R(4));
    gm_set_u32(R(31) + 1068, R(3));
    gm_set_u8(R(31) + 1072, (uint8_t)R(0));
    gm_set_u8(R(31) + 1073, (uint8_t)R(7));
    NV_R(31, gm_u32(sp + 44));
    gm_set_u8(sp + 37, (uint8_t)R(7));
}

/* 0x809CAFA0: not read further (by use): calls fn_800768D0; fields + 172, + 176, + 840 */
static void eb3_cafa0(GM_CTX) {
    I2_FN(0x809CAFA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_RO_E548);
    R(5) = R(31) + 360;
    LFS(1, R(31) + 376);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(3, R(3) + AC_POS_Y);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(5, R(3) + AC_POS_X);
    LFS(0, R(5) + R(0));
    FS(2, F(1) + F(3));
    R(4) = R(5) + R(0);
    R(5) = sp + 24;
    FS(1, F(5) + F(0));
    LFS(4, R(4) + 4);
    LFS(0, R(31) + 208);
    FS(4, F(5) + F(4));
    STFS(sp + 52, 2);
    FS(0, F(0) + F(3));
    STFS(sp + 48, 4);
    R(4) = sp + 32;
    R(3) = R(3) + 492;
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    STFS(sp + 32, 4);
    STFS(sp + 36, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    BL(0x809CB028u, hle_fn_800768D0);
    LFS(1, R(30) + AC_POS_X);
    R(3) = R(30) + 492;
    LFS(0, R(31) + 220);
    R(4) = sp + 16;
    LFS(2, R(31) + 380);
    R(5) = sp + 8;
    FS(4, F(1) - F(0));
    LFS(3, R(30) + AC_POS_Y);
    FS(1, F(0) + F(1));
    LFS(0, R(31) + 376);
    FS(2, F(2) + F(3));
    STFS(sp + 48, 4);
    FS(0, F(3) - F(0));
    STFS(sp + 52, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    STFS(sp + 16, 4);
    STFS(sp + 20, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x809CB07Cu, hle_fn_800768D0);
}

/* 0x809CB0A0: not read further (by use): calls eb3_cb1b0, getUnitType__5dBc_cFffUc, placeTile__8BgGmBaseFUsUsii; fields + 840, + 911 */
static void eb3_cb0a0(GM_CTX) {
    I2_FN(0x809CB0A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(27, R(3));
    R(3) = sp + 8;
    R(4) = R(27);
    BL(0x809CB0D4u, hle_fn_3_283E0);
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    NV_R(30, 0x80430000u);
    { uint32_t ea_ = (R(4) - 6584); FU(30) = ld64(base, ea_); }
    LFS(31, R(3) - 6616);
    NV_R(30, R(30) - 15968);
    NV_R(28, 0);
    NV_R(29, 0x80430000u);
    NV_R(31, 0x43300000u);
    for (;;) {
        LFS(1, sp + 8);
        LFS(2, sp + 12);
        R(3) = gm_u8(R(27) + 911);
        BL(0x809CB108u, hle_getUnitType__5dBc_cFffUc);
        R(0) = R(3) & 0x1Cu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, sp + 12);
            R(6) = 0;
            LFS(0, sp + 8);
            R(7) = 0;
            FU(1) = FU(1) ^ 0x8000000000000000ull;
            R(3) = gm_u32(R(29) - 25136);
            FU(0) = fctiw_bits(F(0), 1);
            FU(1) = fctiw_bits(F(1), 1);
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
            R(0) = gm_u32(sp + 28);
            R(5) = gm_u32(sp + 20);
            R(4) = R(0) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x809CB14Cu, hle_placeTile__8BgGmBaseFUsUsii);
        }
        R(0) = gm_u8(R(27) + 840);
        NV_R(28, R(28) + 1);
        gm_set_u32(sp + 24, R(31));
        cr_cmp_s(ctx, 0, (int32_t)R(28), 2);
        R(0) = gm_u8(R(30) + R(0));
        LFS(0, sp + 8);
        R(0) = (int8_t)R(0);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(30));
        FS(1, F(31) * F(1));
        FS(0, F(0) + F(1));
        STFS(sp + 8, 0);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x809CB1B0: not read further (by use): no calls */
static void eb3_cb1b0(GM_CTX) {
    GM_FN(0x809CB1B0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = EB3_RO_E548;
    R(5) = gm_u32(R(4) + 1520);
    if (CMPS(R(5), 9) >= 0) {
        LFS(0, R(6) + 212);
        STFS(R(3) + 0, 0);
        STFS(R(3) + 4, 0);
    } else {
        LFS(1, R(4) + 172);
        R(0) = 0x43300000u;
        LFS(2, R(6) + 456);
        R(7) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        LFS(0, R(4) + 176);
        R(5) = R(6) + 384;
        FS(1, F(1) * F(2));
        gm_set_u32(sp + 24, R(0));
        FS(0, F(0) * F(2));
        { uint32_t ea_ = (R(6) + 256); FU(5) = ld64(base, ea_); }
        gm_set_u32(sp + 32, R(0));
        R(4) = R(6) + 420;
        FU(1) = fctiw_bits(F(1), 1);
        LFS(3, R(6) + 224);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        LFS(1, R(5) + R(7));
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 12);
        R(5) = gm_u32(sp + 20);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        R(0) = R(5) ^ 0x80000000u;
        LFS(0, R(4) + R(7));
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 24; FU(4) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 32; FU(2) = ld64(base, ea_); }
        FS(4, F(4) - F(5));
        FS(2, F(2) - F(5));
        FS(4, F(3) * F(4));
        FS(2, F(3) * F(2));
        FS(4, F(4) + F(1));
        FS(2, F(2) + F(0));
        STFS(R(3) + 0, 4);
        STFS(R(3) + 4, 2);
    }
}

/* 0x809CB270: not read further (by use): no calls; fields + 4 */
static void eb3_cb270(GM_CTX) {
    R(5) = gm_u32(R(4) + 4);
    R(4) = gm_u32(R(3) + FB_PARAM);
    R(3) = gm_u8(R(5) + 908);
    R(0) = R(3) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) > 0) return;
    R(12) = gm_u32(R(5) + 96);
    R(3) = R(5);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809CB2A4: (empty; no StateID or vtable here refers to it) (by use) */
static void eb3_noop_cb2a4(GM_CTX) {
    return;
}

/* 0x809CB2B0: daEnBomhei_c::initializeState_Walk (its StateID's, sinit) */
static void eb3_initializeState_Walk(GM_CTX) {
    I2_FN(0x809CB2B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_RO_E548);
    NV_R(30, EB3_BSS_2A78);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x809CB2F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(30) + 720;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CB304u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CB320u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30) + 592;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CB334u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(12) = gm_u32(R(12) + 44);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CB350u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(30) + 656;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CB364u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(29) + 1348;
                R(4) = EB3_DATA_DB88;
                BL(0x809CB37Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 8, R(3));
                R(3) = R(29) + 1416;
                R(4) = R(29) + 1352;
                R(5) = sp + 8;
                R(6) = 0;
                BL(0x809CB394u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                LFS(1, R(31) + 316);
                R(3) = R(29) + 1352;
                R(4) = R(29) + 1416;
                BL(0x809CB3A4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                LFS(1, R(31) + 208);
                R(3) = R(29) + 1416;
                BL(0x809CB3B0u, hle_setUpdateRate__Q23m3d6banm_cFf);
            }
        }
    }
    R(4) = gm_u32(R(29) + FB_PARAM);
    R(0) = -1;
    R(3) = 0x43300000u;
    gm_set_u32(sp + 16, R(3));
    R(4) = rotl32(R(4), 8) & 0xFu;
    { uint32_t ea_ = (R(31) + 480); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(4));
    R(3) = R(31) + 464;
    R(5) = gm_u8(R(29) + 840);
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(6) = gm_u32(R(29) + 1276);
    FS(2, F(0) - F(2));
    LFS(1, R(31) + 224);
    LFS(3, R(3) + R(4));
    R(5) = R(6) & 0xFFFEFFFFu;
    LFS(0, R(31) + 472);
    FS(1, F(1) * F(2));
    gm_set_u32(R(29) + 1276, R(5));
    FS(0, F(0) + F(1));
    STFS(R(29) + AC_SPEED_X, 3);
    gm_set_u8(R(29) + 909, (uint8_t)R(0));
    STFS(R(29) + AC_POS_Z, 0);
    gm_set_u8(R(29) + 644, (uint8_t)R(0));
}

/* 0x809CB430: daEnBomhei_c::finalizeState_Walk (its StateID's, sinit) */
static void eb3_finalizeState_Walk(GM_CTX) {
    return;
}

/* 0x809CB440: daEnBomhei_c::executeState_Walk (its StateID's, sinit) */
static void eb3_executeState_Walk(GM_CTX) {
    I2_FN(0x809CB440u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x809CB468u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809CB470u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x809CB478u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x809CB480u, hle_fn_80096F60);
    R(3) = R(31) + 492;
    BL(0x809CB488u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80AD0000u;
        LFS(0, F_0_E61C);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x809CB4A8u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31);
    BL(0x809CB4B0u, hle_fn_80097050);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_E618);
    R(4) = R(31) + AC_POS_X;
    BL(0x809CB4C4u, hle_DoStuffAndMarkDead);
    R(0) = gm_u8(R(31) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(31) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_TURN;
        ctx->ctr = R(12);
        { ctx->lr = 0x809CB4F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809CB510: daEnBomhei_c::initializeState_Turn (its StateID's, sinit) */
static void eb3_initializeState_Turn(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    LFS(0, F_0_E61C);
    R(0) = R(0) ^ 0x1u;
    STFS(R(3) + AC_SPEED_X, 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x809CB530: daEnBomhei_c::finalizeState_Turn (its StateID's, sinit) */
static void eb3_finalizeState_Turn(GM_CTX) {
    return;
}

/* 0x809CB540: daEnBomhei_c::executeState_Turn (its StateID's, sinit) */
static void eb3_executeState_Turn(GM_CTX) {
    I2_FN(0x809CB540u);
    NV_R(31, EB3_RO_E548);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x809CB578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x809CB580u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x809CB588u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x809CB590u, hle_fn_80096F60);
    R(3) = R(29) + 492;
    BL(0x809CB598u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 208);
        R(3) = R(29) + 1416;
        BL(0x809CB5ACu, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(0, R(31) + 212);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(4) = gm_u32(R(29) + 628);
    R(3) = R(29) + 492;
    BL(0x809CB5C0u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(29);
    BL(0x809CB5C8u, hle_fn_80097050);
    LFS(1, R(31) + 208);
    R(3) = R(29);
    R(4) = R(29) + AC_POS_X;
    BL(0x809CB5D8u, hle_DoStuffAndMarkDead);
    R(0) = gm_u8(R(29) + 840);
    R(4) = R(31) + 204;
    R(6) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = D_8042C1A4;
    R(0) = (int16_t)ld16(base, (R(4) + R(5)));
    NV_R(30, (int16_t)ld16(base, (R(3) + R(5))));
    R(0) = R(6) + R(0);
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    R(3) = R(30);
    BL(0x809CB608u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    BL(0x809CB614u, abs_802DE514);
    if (CMPS(R(3), R(31)) >= 0) {
        st16(base, (R(29) + AC_ANGLE_Y), R(30));
        R(3) = R(29);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = EB3_SID_WALK;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CB63Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809CB660: daEnBomhei_c::initializeState_Sleep (its StateID's, sinit) */
static void eb3_initializeState_Sleep(GM_CTX) {
    I2_FN(0x809CB660u);
    gptr sp = gm_frame_sp;
    R(4) = EB3_DATA_DB9C;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x809CB684u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1416;
    R(4) = R(31) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809CB69Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1352;
    LFS(1, F_2);
    R(4) = R(31) + 1416;
    BL(0x809CB6B0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1416;
    LFS(1, F_1_E618);
    BL(0x809CB6C0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u8(R(31) + 840);
    R(4) = gm_u32(R(31) + 1276);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    R(3) = R(4) & 0xFFFEFFFFu;
    gm_set_u32(R(31) + 1276, R(3));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x809CB700: daEnBomhei_c::finalizeState_Sleep (its StateID's, sinit) */
static void eb3_finalizeState_Sleep(GM_CTX) {
    return;
}

/* 0x809CB710: daEnBomhei_c::executeState_Sleep (its StateID's, sinit) */
static void eb3_executeState_Sleep(GM_CTX) {
    I2_FN(0x809CB710u);
    NV_R(31, EB3_RO_E548);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x809CB744u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x809CB74Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809CB754u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x809CB75Cu, hle_fn_80096F60);
    R(3) = R(30) + 492;
    BL(0x809CB764u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(31) + 248);
        R(3) = R(30);
        LFS(1, R(31) + 488);
        FU(3) = FU(2);
        BL(0x809CB780u, hle_stuffRelatingToCollisions__5dEn_cFfff);
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x809CB78Cu, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(30);
    BL(0x809CB794u, hle_fn_80097050);
    R(0) = gm_u32(R(30) + 628);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 212);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(31) + 492);
            FS(0, F(0) * F(1));
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(0) = gm_u32(R(30) + 628);
    R(0) = R(0) & 0x3Fu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 212);
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(30) + 1592);
    R(3) = R(30) + 1592;
    R(6) = R(30) + 1580;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EB3_DATA_DBA4;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809CB7FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 1516);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 1516, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_EXPLODE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809CB828u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809CB840: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, getPlayer__9daPyMng_cFi, setRide__5dRc_cFP11dRide_ctr_c; fields + 288, + 356, + 360, + 364, + 368, + 376, + 913, + 1572 (by use) */
static void eb3_setAnim_b840(GM_CTX) {
    I2_FN(0x809CB840u);
    gptr sp = gm_frame_sp;
    R(4) = EB3_DATA_DBB8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x809CB864u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1416;
    R(4) = R(31) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809CB87Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1352;
    LFS(1, F_2);
    R(4) = R(31) + 1416;
    BL(0x809CB890u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1416;
    LFS(1, F_1_E618);
    BL(0x809CB8A0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(31) + 1572);
    gm_set_u8(R(31) + 909, (uint8_t)R(3));
    BL(0x809CB8ACu, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u8(R(3) + 4149);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 913, (uint8_t)R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 913, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 913);
    R(4) = D_8042BB18;
    R(3) = gm_u32(R(31) + 376);
    R(6) = gm_u8(R(4) + R(0));
    R(0) = 9;
    R(5) = R(3) | 0x90u;
    LFS(0, R(31) + 356);
    LFS(1, R(31) + 360);
    R(3) = R(31) + 732;
    LFS(2, R(31) + 364);
    R(4) = 0;
    LFS(3, R(31) + 368);
    STFS(R(31) + 1552, 0);
    STFS(R(31) + 1556, 1);
    STFS(R(31) + 1560, 2);
    STFS(R(31) + 1564, 3);
    gm_set_u8(R(31) + 487, (uint8_t)R(6));
    gm_set_u8(R(31) + 721, (uint8_t)R(6));
    gm_set_u32(R(31) + 376, R(5));
    gm_set_u8(R(31) + 373, (uint8_t)R(0));
    BL(0x809CB924u, setRide__5dRc_cFP11dRide_ctr_c_800D98F0);
    R(0) = gm_u32(R(31) + AC_PROPERTIES);
    R(0) = R(0) & 0xFFFFFFFDu;
    gm_set_u32(R(31) + AC_PROPERTIES, R(0));
}

/* 0x809CB950: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_8012E510, setRide__5dRc_cFP11dRide_ctr_c; fields + 258, + 288, + 300, + 376, + 840, + 1552, + 1556, + 1560 */
static void eb3_cb950(GM_CTX) {
    I2_FN(0x809CB950u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1572);
    BL(0x809CB970u, hle_getPlayer__9daPyMng_cFi);
    R(4) = R(30);
    BL(0x809CB978u, hle_fn_8012E510);
    R(0) = gm_u32(R(30) + 376);
    NV_R(31, 0);
    LFS(1, R(30) + 1556);
    R(3) = R(30) + 732;
    LFS(0, R(30) + 1552);
    R(0) = R(0) & 0xFFFFFF7Fu;
    LFS(3, R(30) + 1564);
    R(4) = 0;
    LFS(2, R(30) + 1560);
    gm_set_u32(R(30) + 376, R(0));
    gm_set_u8(R(30) + 373, (uint8_t)R(31));
    STFS(R(30) + 356, 0);
    STFS(R(30) + 360, 1);
    STFS(R(30) + 364, 2);
    STFS(R(30) + 368, 3);
    BL(0x809CB9B8u, setRide__5dRc_cFP11dRide_ctr_c_800D98F0);
    R(0) = gm_u8(R(30) + 840);
    R(5) = gm_u32(R(30) + 300);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = gm_u32(R(30) + AC_PROPERTIES);
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    R(5) = R(5) & 0xFFFFFFFCu;
    R(3) = R(4) | 0x2u;
    gm_set_u32(R(30) + 628, R(31));
    gm_set_u32(R(30) + 300, R(5));
    gm_set_u32(R(30) + AC_PROPERTIES, R(3));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
}

/* 0x809CBA10: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_800963B0, eb3_caec0, eb3_c9810, DoStuffAndMarkDead; fields + 96, + 172, + 258, + 300, + 304, + 628, + 840, + 1352 */
static void eb3_cba10(GM_CTX) {
    I2_FN(0x809CBA10u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_BSS_2A78);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1572);
    BL(0x809CBA3Cu, hle_getPlayer__9daPyMng_cFi);
    R(12) = gm_u32(R(30) + 1352);
    NV_R(29, R(3));
    R(3) = R(30) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CBA54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1592);
    R(3) = R(30) + 1592;
    R(6) = R(30) + 1580;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EB3_DATA_DBA4;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809CBA80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 1516);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 1516, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u8(R(29) + 840);
        R(3) = R(30);
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
        BL(0x809CBAA0u, hle_fn_800963B0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = R(29);
            BL(0x809CBAB4u, hle_fn_3_280F0);
            R(3) = R(30);
            BL(0x809CBBE4u, hle_fn_3_26A40);
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 464;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CBAD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x809CBBE4u, hle_fn_3_26A40);
        return;
    }
    R(0) = gm_u32(R(30) + 300);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 304);
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
        R(4) = D_8042C1A4;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(30);
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
        BL(0x809CBB04u, hle_fn_800963B0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = R(29);
            BL(0x809CBB18u, hle_fn_3_280F0);
            return;
        }
        R(5) = gm_u8(R(30) + 840);
        R(0) = 21;
        R(3) = gm_u32(R(30) + 628);
        { uint32_t s_ = R(5) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0x43300000u;
            R(3) = D_8042C1A0;
            R(4) = 0x80AD0000u;
            R(5) = gm_u8(R(3) + R(5));
            R(3) = 0x80AD0000u;
            gm_set_u32(sp + 8, R(0));
            R(0) = (int8_t)R(5);
            { uint32_t ea_ = (R(4) - 6584); FU(3) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            LFS(1, R(3) - 6572);
            { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
            LFS(0, R(30) + AC_POS_X);
            FS(2, F(2) - F(3));
            FS(1, F(1) * F(2));
            FS(0, F(0) + F(1));
            STFS(R(30) + AC_POS_X, 0);
        }
        R(0) = gm_u32(R(30) + 300);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = R(31) + 208;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CBBA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(30);
            BL(0x809CBBE4u, hle_fn_3_26A40);
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 80;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CBBBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x809CBBE4u, hle_fn_3_26A40);
        return;
    }
    R(0) = (int16_t)ld16(base, (R(29) + 258));
    R(4) = 0x80AD0000u;
    LFS(1, F_1_E618);
    R(3) = R(30);
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    R(4) = R(30) + AC_POS_X;
    BL(0x809CBBDCu, hle_DoStuffAndMarkDead);
    R(3) = R(30);
    BL(0x809CBBE4u, hle_fn_3_26A40);
}

/* 0x809CBC00: daEnBomhei_c::initializeState_Slide (its StateID's, sinit) */
static void eb3_initializeState_Slide(GM_CTX) {
    I2_FN(0x809CBC00u);
    gptr sp = gm_frame_sp;
    R(4) = EB3_DATA_DB9C;
    NV_R(31, EB3_RO_E548);
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x809CBC30u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809CBC48u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 316);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x809CBC58u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 208);
    R(3) = R(30) + 1416;
    BL(0x809CBC64u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30);
    BL(0x809CBC6Cu, hle_fn_80065CB0);
    R(6) = gm_u8(R(30) + 840);
    R(0) = gm_u8(R(30) + 909);
    R(4) = R(31) + 496;
    R(5) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(6) = rotl32(R(6), 1) & 0xFFFFFFFEu;
    LFS(1, R(4) + R(5));
    R(3) = D_8042C1A4;
    R(6) = (int16_t)ld16(base, (R(3) + R(6)));
    R(0) = (int8_t)R(0);
    LFS(2, R(31) + 456);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(0, R(31) + 212);
    R(4) = R(30) + R(0);
    STFS(R(30) + AC_ACCEL_F, 2);
    R(5) = 10;
    R(0) = 9;
    R(3) = R(30);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_MAX_X, 0);
    st16(base, (R(30) + AC_ANGLE_Y), R(6));
    st16(base, (R(4) + 1284), R(5));
    gm_set_u8(R(30) + 373, (uint8_t)R(0));
    BL(0x809CBCCCu, hle_fn_3_28080);
}

/* 0x809CBCF0: daEnBomhei_c::finalizeState_Slide (its StateID's, sinit) */
static void eb3_finalizeState_Slide(GM_CTX) {
    I2_FN(0x809CBCF0u);
    NV_R(31, R(3));
    BL(0x809CBD08u, hle_fn_80065CB0);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(0, F_0_E61C);
    STFS(R(31) + AC_ACCEL_F, 0);
    STFS(R(31) + AC_SPEED_MAX_X, 0);
    BL(0x809CBD20u, hle_fn_3_280D0);
    R(0) = 0;
    gm_set_u8(R(31) + 373, (uint8_t)R(0));
}

/* 0x809CBD40: daEnBomhei_c::executeState_Slide (its StateID's, sinit) */
static void eb3_executeState_Slide(GM_CTX) {
    I2_FN(0x809CBD40u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_RO_E548);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x809CBD78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x809CBD80u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x809CBD88u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x809CBD90u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x809CBD98u, hle_fn_80096F60);
    NV_R(30, R(3));
    R(3) = R(29) + 492;
    BL(0x809CBDA4u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 488);
        R(3) = R(29);
        LFS(2, R(31) + 208);
        LFS(3, R(31) + 248);
        BL(0x809CBDC0u, hle_stuffRelatingToCollisions__5dEn_cFfff);
        LFS(1, R(29) + AC_SPEED_X);
        LFS(0, R(31) + 504);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(2, R(29) + AC_POS_Y);
            LFS(1, R(29) + AC_POS_X);
            R(3) = EB3_DATA_DBC0;
            LFS(0, R(31) + 272);
            R(5) = sp + 8;
            STFS(sp + 8, 1);
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            STFS(sp + 12, 2);
            STFS(sp + 16, 0);
            BL(0x809CBE0Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
    }
    R(4) = R(30);
    R(3) = R(29) + 492;
    BL(0x809CBE18u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(29);
    BL(0x809CBE20u, hle_fn_80097050);
    R(3) = gm_u8(R(29) + 840);
    R(0) = 21;
    R(4) = gm_u32(R(29) + 628);
    { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(4) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(29) + AC_SPEED_X);
        R(4) = R(3) ^ 0x1u;
        LFS(0, R(31) + 248);
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
        R(3) = D_8042C1A4;
        gm_set_u8(R(29) + 840, (uint8_t)R(4));
        R(0) = (int16_t)ld16(base, (R(3) + R(0)));
        FS(0, F(0) * F(1));
        st16(base, (R(29) + AC_ANGLE_Y), R(0));
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(29) + 1592);
    R(3) = R(29) + 1592;
    R(6) = R(29) + 1580;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EB3_DATA_DBA4;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809CBE94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 208);
    R(3) = R(29);
    R(4) = R(29) + AC_POS_X;
    BL(0x809CBEA4u, hle_DoStuffAndMarkDead);
    R(3) = gm_u32(R(29) + 1516);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(29) + 1516, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_EXPLODE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809CBED0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 212);
    LFS(0, R(29) + AC_SPEED_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_SLEEP;
        ctx->ctr = R(12);
        { ctx->lr = 0x809CBF00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809CBF20: daEnBomhei_c::initializeState_Kick (its StateID's, sinit) */
static void eb3_initializeState_Kick(GM_CTX) {
    I2_FN(0x809CBF20u);
    R(4) = D_8042C1A4;
    NV_R(31, EB3_RO_E548);
    R(5) = R(31) + 512;
    LFS(1, R(31) + 316);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(0, R(31) + 212);
    R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(2, R(5) + R(6));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    BL(0x809CBF7Cu, hle_fn_80065CB0);
    LFS(0, R(31) + 520);
    R(0) = 9;
    STFS(R(30) + AC_ACCEL_Y, 0);
    gm_set_u8(R(30) + 373, (uint8_t)R(0));
}

/* 0x809CBFB0: daEnBomhei_c::finalizeState_Kick (its StateID's, sinit) */
static void eb3_finalizeState_Kick(GM_CTX) {
    I2_FN(0x809CBFB0u);
    NV_R(31, R(3));
    BL(0x809CBFC8u, hle_fn_80065CB0);
    R(0) = 0;
    gm_set_u8(R(31) + 373, (uint8_t)R(0));
}

/* 0x809CBFF0: daEnBomhei_c::executeState_Kick (its StateID's, sinit) */
static void eb3_executeState_Kick(GM_CTX) {
    I2_FN(0x809CBFF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_RO_E548);
    NV_R(29, R(3));
    BL(0x809CC018u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x809CC020u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x809CC028u, hle_fn_80096F60);
    NV_R(30, R(3));
    R(3) = R(29) + 492;
    BL(0x809CC034u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(31) + 248);
        R(3) = R(29);
        LFS(1, R(31) + 488);
        FU(3) = FU(2);
        BL(0x809CC050u, hle_stuffRelatingToCollisions__5dEn_cFfff);
    }
    R(4) = R(30);
    R(3) = R(29) + 492;
    BL(0x809CC05Cu, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(29);
    BL(0x809CC064u, hle_fn_80097050);
    if (CMPS(R(30), 0) != 0) {
        LFS(1, R(29) + AC_SPEED_X);
        LFS(0, R(31) + 504);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(2, R(29) + AC_POS_Y);
            LFS(1, R(29) + AC_POS_X);
            R(3) = EB3_DATA_DBC0;
            LFS(0, R(31) + 272);
            R(5) = sp + 8;
            STFS(sp + 8, 1);
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            STFS(sp + 12, 2);
            STFS(sp + 16, 0);
            BL(0x809CC0B8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
    }
    R(0) = gm_u32(R(29) + 628);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, R(31) + 212);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(31) + 492);
            FS(0, F(0) * F(1));
            STFS(R(29) + AC_SPEED_Y, 0);
        }
    }
    R(4) = gm_u8(R(29) + 840);
    R(0) = 21;
    R(3) = gm_u32(R(29) + 628);
    { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(3) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(29) + AC_SPEED_X);
        R(0) = R(4) ^ 0x1u;
        gm_set_u8(R(29) + 840, (uint8_t)R(0));
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = rotl32(R(0), 1) & 0x1FEu;
        R(3) = D_8042C1A4;
        R(0) = (int16_t)ld16(base, (R(3) + R(0)));
        st16(base, (R(29) + AC_ANGLE_Y), R(0));
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(29) + 1592);
    R(3) = R(29) + 1592;
    R(6) = R(29) + 1580;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EB3_DATA_DBA4;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809CC14Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 208);
    R(3) = R(29);
    R(4) = R(29) + AC_POS_X;
    BL(0x809CC15Cu, hle_DoStuffAndMarkDead);
    R(3) = gm_u32(R(29) + 1516);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(29) + 1516, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_EXPLODE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809CC188u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 212);
    LFS(0, R(29) + AC_SPEED_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_SLEEP;
        ctx->ctr = R(12);
        { ctx->lr = 0x809CC1B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809CC1E0: daEnBomhei_c::initializeState_KickBom (its StateID's, sinit) */
static void eb3_initializeState_KickBom(GM_CTX) {
    I2_FN(0x809CC1E0u);
    R(4) = D_8042C1A4;
    NV_R(31, EB3_RO_E548);
    R(5) = R(31) + 528;
    LFS(1, R(31) + 316);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(0, R(31) + 212);
    R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(2, R(5) + R(6));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    BL(0x809CC23Cu, hle_fn_80065CB0);
    LFS(0, R(31) + 520);
    R(3) = 9;
    R(0) = 1;
    STFS(R(30) + AC_ACCEL_Y, 0);
    gm_set_u8(R(30) + 373, (uint8_t)R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x809CC270: daEnBomhei_c::finalizeState_KickBom (its StateID's, sinit) */
static void eb3_finalizeState_KickBom(GM_CTX) {
    I2_FN(0x809CC270u);
    NV_R(31, R(3));
    BL(0x809CC288u, hle_fn_80065CB0);
    R(0) = 0;
    gm_set_u8(R(31) + 373, (uint8_t)R(0));
}

/* 0x809CC2B0: daEnBomhei_c::executeState_KickBom (its StateID's, sinit) */
static void eb3_executeState_KickBom(GM_CTX) {
    I2_FN(0x809CC2B0u);
    NV_R(29, R(3));
    BL(0x809CC2D0u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x809CC2D8u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x809CC2E0u, hle_fn_80096F60);
    NV_R(30, R(3));
    R(3) = R(29) + 492;
    R(4) = R(30);
    BL(0x809CC2F0u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(29);
    BL(0x809CC2F8u, hle_fn_80097050);
    R(4) = gm_u8(R(29) + 840);
    R(0) = 21;
    R(3) = gm_u32(R(29) + 628);
    { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(3) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(29) + AC_SPEED_X);
        R(0) = R(4) ^ 0x1u;
        gm_set_u8(R(29) + 840, (uint8_t)R(0));
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = rotl32(R(0), 1) & 0x1FEu;
        R(3) = D_8042C1A4;
        R(0) = (int16_t)ld16(base, (R(3) + R(0)));
        st16(base, (R(29) + AC_ANGLE_Y), R(0));
        STFS(R(29) + AC_SPEED_X, 0);
    }
    NV_R(31, 0x80AD0000u);
    R(3) = R(29);
    LFS(1, F_1_E618);
    R(4) = R(29) + AC_POS_X;
    BL(0x809CC34Cu, hle_DoStuffAndMarkDead);
    R(0) = gm_u32(R(29) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            if (CMPS(R(30), 0) != 0) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EB3_SID_EXPLODE;
                ctx->ctr = R(12);
                { ctx->lr = 0x809CC3A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    if (CMPS(R(30), 0) == 0) {
        return;
    }
    LFS(0, R(31) - 6632);
    R(0) = 2;
    STFS(R(29) + AC_SPEED_Y, 0);
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x809CC3C0: daEnBomhei_c::initializeState_Wakidashi (its StateID's, sinit) */
static void eb3_initializeState_Wakidashi(GM_CTX) {
    I2_FN(0x809CC3C0u);
    gptr sp = gm_frame_sp;
    R(4) = EB3_DATA_DB88;
    NV_R(31, EB3_RO_E548);
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x809CC3F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809CC40Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 316);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x809CC41Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 316);
    R(3) = R(30) + 1416;
    BL(0x809CC428u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(30) + FB_PARAM);
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    NV_R(29, R(3) & 0x3u);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(29) & 0x1u;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
    } else {
        R(3) = R(30);
        R(4) = R(30) + AC_POS_X;
        BL(0x809CC454u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(30) + 840, (uint8_t)R(3));
    }
    R(0) = gm_u8(R(30) + 840);
    R(5) = gm_u32(R(30) + 1276);
    R(4) = 32;
    R(7) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(6) = D_8042C1A4;
    R(8) = (int16_t)ld16(base, (R(6) + R(7)));
    R(9) = rotl32(R(29), 2) & 0x3FCu;
    R(3) = gm_u32(R(30) + 376);
    R(7) = R(31) + 552;
    R(0) = gm_u32(R(30) + 380);
    R(6) = R(31) + 536;
    LFS(0, R(31) + 212);
    R(5) = R(5) | 0x10000u;
    LFS(2, R(7) + R(9));
    R(3) = R(3) & 0xFFFFFFF7u;
    LFS(1, R(6) + R(9));
    R(0) = R(0) & 0xFFFFFFFDu;
    st16(base, (R(30) + AC_ANGLE_Y), R(8));
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 1276, R(5));
    gm_set_u32(R(30) + 1524, R(4));
    gm_set_u32(R(30) + 376, R(3));
    gm_set_u32(R(30) + 380, R(0));
}

/* 0x809CC4E0: daEnBomhei_c::finalizeState_Wakidashi (its StateID's, sinit) */
static void eb3_finalizeState_Wakidashi(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = gm_u32(R(3) + 380);
    LFS(0, F_1500);
    R(5) = gm_u32(R(3) + 376);
    R(0) = R(0) | 0x2u;
    STFS(R(3) + AC_POS_Z, 0);
    R(4) = R(5) | 0x8u;
    gm_set_u32(R(3) + 376, R(4));
    gm_set_u32(R(3) + 380, R(0));
}

/* 0x809CC510: daEnBomhei_c::executeState_Wakidashi (its StateID's, sinit) */
static void eb3_executeState_Wakidashi(GM_CTX) {
    I2_FN(0x809CC510u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x809CC538u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x809CC540u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(31) + 1524);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1524, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_WALK;
        ctx->ctr = R(12);
        { ctx->lr = 0x809CC56Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809CC580: daEnBomhei_c::initializeState_CannonHop_Upper (its StateID's, sinit) */
static void eb3_initializeState_CannonHop_Upper(GM_CTX) {
    I2_FN(0x809CC580u);
    gptr sp = gm_frame_sp;
    R(4) = EB3_DATA_DB88;
    NV_R(31, EB3_RO_E548);
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x809CC5B0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809CC5C8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 212);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x809CC5D8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 316);
    R(3) = R(30) + 1416;
    BL(0x809CC5E4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(30) + FB_PARAM);
    R(4) = R(31) + 568;
    R(0) = gm_u8(R(30) + 840);
    R(6) = R(31) + 584;
    R(5) = rotl32(R(3), 29) & 0x8u;
    R(7) = rotl32(R(3), 28) & 0x4u;
    R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(3, R(6) + R(7));
    R(0) = R(4) + R(5);
    LFS(1, R(31) + 520);
    LFS(2, R(3) + R(0));
    R(4) = R(30);
    LFS(0, R(31) + 212);
    R(3) = R(30) + 492;
    STFS(R(30) + AC_ACCEL_Y, 1);
    R(5) = R(31) + 120;
    R(6) = R(31) + 96;
    R(7) = R(31) + 144;
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x809CC63Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(3) = 8;
    R(0) = 1;
    gm_set_u32(R(30) + 1532, R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x809CC670: daEnBomhei_c::finalizeState_CannonHop_Upper (its StateID's, sinit) */
static void eb3_finalizeState_CannonHop_Upper(GM_CTX) {
    R(4) = R(3);
    R(7) = EB3_RO_E548;
    R(3) = R(3) + 492;
    R(5) = R(7) + 32;
    R(6) = R(7) + 20;
    R(7) = R(7) + 48;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x809CC690: daEnBomhei_c::executeState_CannonHop_Upper (its StateID's, sinit) */
static void eb3_executeState_CannonHop_Upper(GM_CTX) {
    I2_FN(0x809CC690u);
    NV_R(31, EB3_RO_E548);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x809CC6C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x809CC6CCu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809CC6D4u, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(30) + 492;
            BL(0x809CC740u, checkFootEnm__5dBc_cFv_80072BC0);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 208);
                R(3) = R(30) + 1416;
                BL(0x809CC754u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EB3_SID_WALK;
                ctx->ctr = R(12);
                { ctx->lr = 0x809CC770u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            R(3) = R(30) + 492;
            R(4) = 0;
            BL(0x809CC780u, checkWall__5dBc_cFPf_8006FA40);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(30) + AC_SPEED_X);
                R(3) = R(30);
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                R(4) = EB3_SID_TURN;
                STFS(R(30) + AC_SPEED_X, 0);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809CC7B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x809CC6F8u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x809CC704u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = gm_u32(R(30) + 1532);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 1532, R(0));
    if (CR_BIT(ctx, 1)) {
        return;
    }
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(31) + 32;
    R(6) = R(31) + 20;
    R(7) = R(31) + 48;
    BL(0x809CC72Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = 2;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x809CC7D0: daEnBomhei_c::initializeState_CannonHop_Under (its StateID's, sinit) */
static void eb3_initializeState_CannonHop_Under(GM_CTX) {
    I2_FN(0x809CC7D0u);
    gptr sp = gm_frame_sp;
    R(4) = EB3_DATA_DB88;
    NV_R(31, EB3_RO_E548);
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x809CC800u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809CC818u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 212);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x809CC828u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 208);
    R(3) = R(30) + 1416;
    BL(0x809CC834u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 316);
    R(3) = R(30) + 1416;
    BL(0x809CC840u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = gm_u8(R(30) + 840);
    R(0) = 8;
    LFS(2, R(31) + 520);
    R(3) = R(31) + 592;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(1, R(31) + 600);
    LFS(3, R(3) + R(4));
    R(4) = R(30);
    LFS(0, R(31) + 212);
    R(3) = R(30) + 492;
    STFS(R(30) + AC_ACCEL_Y, 2);
    R(5) = R(31) + 120;
    R(6) = R(31) + 96;
    R(7) = R(31) + 144;
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 1532, R(0));
    BL(0x809CC88Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x809CC8B0: daEnBomhei_c::finalizeState_CannonHop_Under (its StateID's, sinit) */
static void eb3_finalizeState_CannonHop_Under(GM_CTX) {
    R(4) = R(3);
    R(7) = EB3_RO_E548;
    R(3) = R(3) + 492;
    R(5) = R(7) + 32;
    R(6) = R(7) + 20;
    R(7) = R(7) + 48;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x809CC8D0: daEnBomhei_c::executeState_CannonHop_Under (its StateID's, sinit) */
static void eb3_executeState_CannonHop_Under(GM_CTX) {
    I2_FN(0x809CC8D0u);
    NV_R(31, EB3_RO_E548);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x809CC904u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x809CC90Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809CC914u, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(30) + 492;
            BL(0x809CC980u, checkFootEnm__5dBc_cFv_80072BC0);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 208);
                R(3) = R(30) + 1416;
                BL(0x809CC994u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EB3_SID_WALK;
                ctx->ctr = R(12);
                { ctx->lr = 0x809CC9B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            R(3) = R(30) + 492;
            R(4) = 0;
            BL(0x809CC9C0u, checkWall__5dBc_cFPf_8006FA40);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(30) + AC_SPEED_X);
                R(3) = R(30);
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                R(4) = EB3_SID_TURN;
                STFS(R(30) + AC_SPEED_X, 0);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x809CC9F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x809CC938u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x809CC944u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = gm_u32(R(30) + 1532);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 1532, R(0));
    if (CR_BIT(ctx, 1)) {
        return;
    }
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(31) + 32;
    R(6) = R(31) + 20;
    R(7) = R(31) + 48;
    BL(0x809CC96Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = 2;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x809CCA10: daEnBomhei_c::initializeState_AfterIce (its StateID's, sinit) */
static void eb3_initializeState_AfterIce(GM_CTX) {
    I2_FN(0x809CCA10u);
    R(4) = 0x80AD0000u;
    LFS(1, F_0_E61C);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1472;
    BL(0x809CCA38u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x809CCA60: daEnBomhei_c::finalizeState_AfterIce (its StateID's, sinit) */
static void eb3_finalizeState_AfterIce(GM_CTX) {
    return;
}

/* 0x809CCA70: daEnBomhei_c::executeState_AfterIce (its StateID's, sinit) */
static void eb3_executeState_AfterIce(GM_CTX) {
    I2_FN(0x809CCA70u);
    gptr sp = gm_frame_sp;
    NV_R(31, EB3_RO_E548);
    NV_R(30, R(3));
    BL(0x809CCA94u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809CCA9Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x809CCAA8u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(12) = gm_u32(R(30) + 1352);
            R(3) = R(30) + 1352;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CCB68u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(30) + 492;
            BL(0x809CCB70u, checkFootEnm__5dBc_cFv_80072BC0);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(31) + 212);
                STFS(R(30) + AC_SPEED_Y, 0);
            }
            R(0) = gm_u8(R(30) + 840);
            R(4) = D_8042C1A4;
            R(3) = R(30) + AC_ANGLE_Y;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(5) = 1024;
            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
            BL(0x809CCBA0u, hle_SmoothRotation__FPsss);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EB3_SID_WALK;
                ctx->ctr = R(12);
                { ctx->lr = 0x809CCBC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 492;
    BL(0x809CCADCu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30) + 1348;
    R(4) = EB3_DATA_DB88;
    BL(0x809CCAF4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809CCB0Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 604);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x809CCB1Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 208);
    R(3) = R(30) + 1416;
    BL(0x809CCB28u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 212);
    R(3) = R(30);
    STFS(R(30) + AC_SPEED_X, 0);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x809CCB44u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = 2;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x809CCBE0: daEnBomhei_c::initializeState_EatOut (vtable 0x80ADDBD8 + 0x1E4; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_initializeState_EatOut(GM_CTX) {
    I2_FN(0x809CCBE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809CCBF8u, hle_eatOut_Begin__5dEn_cFv);
    R(3) = R(31) + 1348;
    R(4) = EB3_DATA_DB9C;
    BL(0x809CCC08u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1416;
    R(4) = R(31) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x809CCC20u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1352;
    LFS(1, F_0_E61C);
    R(4) = R(31) + 1416;
    BL(0x809CCC34u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1416;
    LFS(1, F_1_E618);
    BL(0x809CCC44u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x809CCC60: daEnBomhei_c::finalizeState_EatOut (vtable 0x80ADDBD8 + 0x1EC; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_finalizeState_EatOut(GM_CTX) {
    hle_eatOut_End__5dEn_cFv(ctx, base); return;
}

/* 0x809CCC70: daEnBomhei_c::executeState_EatOut (vtable 0x80ADDBD8 + 0x1E8; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_executeState_EatOut(GM_CTX) {
    I2_FN(0x809CCC70u);
    R(6) = R(3) + 1580;
    R(4) = EB3_DATA_DBA4;
    R(5) = 0;
    R(7) = 0;
    NV_R(31, R(3));
    R(8) = 0;
    R(12) = gm_u32(R(3) + 1592);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    R(3) = R(3) + 1592;
    { ctx->lr = 0x809CCCB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 1516);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1516, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EB3_SID_EXPLODE;
        ctx->ctr = R(12);
        { ctx->lr = 0x809CCCDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31);
        BL(0x809CCCE8u, hle_eatOut_Execute__5dEn_cFv);
    }
}

/* 0x809CCD00: daEnBomhei_c::initializeState_Explode (its StateID's, sinit) */
static void eb3_initializeState_Explode(GM_CTX) {
    I2_FN(0x809CCD00u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    NV_R(31, EB3_RO_E548);
    NV_R(29, R(3));
    R(5) = R(29) + 1580;
    R(3) = EB3_DATA_E2C8;
    BL(0x809CCD40u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(5) = R(29) + 1580;
    R(3) = EB3_DATA_E2B0;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809CCD5Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(29) + AC_POS_X;
    BL(0x809CCD70u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 460;
    R(6) = 0;
    BL(0x809CCD84u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(0) = gm_u8(R(29) + 840);
    R(6) = 0;
    LFS(1, R(29) + AC_POS_Y);
    LFS(0, R(31) + 220);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(3, R(31) + 212);
    R(3) = D_8042C1A4;
    LFS(2, R(31) + 608);
    FS(0, F(1) + F(0));
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    R(7) = gm_u32(R(29) + 376);
    R(4) = FN_EB3_CB270;
    R(5) = ld16(base, (R(29) + 384));
    R(7) = R(7) | 0xCFu;
    R(8) = 9;
    R(5) = R(5) | 0x1u;
    STFS(R(29) + 356, 3);
    R(3) = R(29);
    STFS(R(29) + 360, 3);
    STFS(R(29) + 364, 2);
    STFS(R(29) + 368, 2);
    gm_set_u8(R(29) + 373, (uint8_t)R(8));
    gm_set_u32(R(29) + 376, R(7));
    gm_set_u32(R(29) + 380, R(6));
    st16(base, (R(29) + 384), R(5));
    gm_set_u32(R(29) + 388, R(4));
    gm_set_u32(R(29) + 1516, R(6));
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    STFS(R(29) + AC_POS_Y, 0);
    BL(0x809CCE04u, hle_fn_3_281D0);
}

/* 0x809CCE20: daEnBomhei_c::finalizeState_Explode (its StateID's, sinit) */
static void eb3_finalizeState_Explode(GM_CTX) {
    return;
}

/* 0x809CCE30: daEnBomhei_c::executeState_Explode (its StateID's, sinit) */
static void eb3_executeState_Explode(GM_CTX) {
    R(4) = gm_u32(R(3) + 1520);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1520, R(0));
    if (CMPS(R(0), 9) < 0) {
        hle_fn_3_282D0(ctx, base); return;
    }
    if (CMPS(R(0), 16) != 0) return;
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x809CCE58: (empty; no StateID or vtable here refers to it) (by use) */
static void eb3_noop_cce58(GM_CTX) {
    return;
}

/* 0x809CCE60: daEnBomhei_c::initializeState_InIceLump (its StateID's, sinit) */
static void eb3_initializeState_InIceLump(GM_CTX) {
    I2_FN(0x809CCE60u);
    NV_R(31, R(3));
    R(3) = 9;
    BL(0x809CCE7Cu, rndInt__8dGameComFUl_800B2EE0);
    R(4) = rotl32(R(3), 12) & 0xFFFFF000u;
    R(3) = 9;
    R(0) = R(4) - 16384;
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    BL(0x809CCE90u, rndInt__8dGameComFUl_800B2EE0);
    R(4) = rotl32(R(3), 12) & 0xFFFFF000u;
    R(3) = 9;
    R(0) = R(4) - 16384;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    BL(0x809CCEA4u, rndInt__8dGameComFUl_800B2EE0);
    R(4) = rotl32(R(3), 12) & 0xFFFFF000u;
    R(3) = R(31) + 328;
    R(0) = R(4) - 16384;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    BL(0x809CCEB8u, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x809CCED0: daEnBomhei_c::finalizeState_InIceLump (its StateID's, sinit) */
static void eb3_finalizeState_InIceLump(GM_CTX) {
    return;
}

/* 0x809CCEE0: daEnBomhei_c::executeState_InIceLump (its StateID's, sinit) */
static void eb3_executeState_InIceLump(GM_CTX) {
    return;
}

/* 0x809CCEF0: daEnBomhei_c::isSpinLiftUpEnable (vtable 0x80ADDBD8 + 0x74) */
static void eb3_isSpinLiftUpEnable(GM_CTX) {
    I2_FN(0x809CCEF0u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CCF0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EB3_SID_SLEEP;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CCF24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x809CCF40: daEnBomhei_c::boyonBegin (vtable 0x80ADDBD8 + 0x224; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_boyonBegin(GM_CTX) {
    return;
}

/* 0x809CCF50: daEnBomhei_c::hitCallback_Spin (vtable 0x80ADDBD8 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb3_hitCallback_Spin(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 280);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809CCF60: daEnBomhei_c::dtor (vtable 0x80ADDBD8 + 0x48) */
static void eb3_dtor(GM_CTX) {
    I2_FN(0x809CCF60u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x638u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x809CCFA4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809CCFB8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1472;
    R(4) = -1;
    BL(0x809CCFC4u, hle___dt__Q23m3d8anmClr_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809CCFD4u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1352;
    R(4) = -1;
    BL(0x809CCFE0u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1320;
    R(4) = -1;
    BL(0x809CCFECu, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x809CD000u, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809CD010u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809CD030: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eb3_sinit(GM_CTX) {
    I2_FN(0x809CD030u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 544;
    NV_R(26, EB3_PROFILE);
    R(3) = R(26) + 816;
    NV_R(24, gm_u32(R(26) + 816));
    R(6) = R(26) + 828;
    R(5) = R(26) + 840;
    R(12) = gm_u32(R(3) + 4);
    NV_R(27, EB3_BSS_2A78);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(26) + 1320;
    R(10) = gm_u32(R(26) + 828);
    R(3) = R(27) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 840);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 476, R(24));
    gm_set_u32(sp + 480, R(12));
    gm_set_u32(sp + 484, R(11));
    gm_set_u32(sp + 488, R(10));
    gm_set_u32(sp + 492, R(9));
    gm_set_u32(sp + 496, R(8));
    gm_set_u32(sp + 500, R(7));
    gm_set_u32(sp + 504, R(6));
    gm_set_u32(sp + 508, R(0));
    BL(0x809CD0B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 16;
    NV_R(24, gm_u32(sp + 500));
    NV_R(28, EB3_DATA_E27C);
    R(12) = gm_u32(sp + 504);
    NV_R(29, 0x809D0000u);
    R(11) = gm_u32(sp + 508);
    R(4) = R(29) - 9488;
    R(10) = gm_u32(sp + 488);
    R(5) = R(27) + 0;
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(27) + 16, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CD11Cu, __register_global_object_809A2E40);
    R(3) = R(26) + 852;
    R(6) = R(26) + 864;
    R(5) = R(26) + 876;
    NV_R(24, gm_u32(R(26) + 852));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1348;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 80;
    R(10) = gm_u32(R(26) + 864);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 876);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 440, R(24));
    gm_set_u32(sp + 444, R(12));
    gm_set_u32(sp + 448, R(11));
    gm_set_u32(sp + 452, R(10));
    gm_set_u32(sp + 456, R(9));
    gm_set_u32(sp + 460, R(8));
    gm_set_u32(sp + 464, R(7));
    gm_set_u32(sp + 468, R(6));
    gm_set_u32(sp + 472, R(0));
    BL(0x809CD17Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 80;
    NV_R(24, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(29) - 9488;
    R(11) = gm_u32(sp + 472);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(27) + 80, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CD1D8u, __register_global_object_809A2E40);
    R(5) = R(26) + 888;
    R(4) = R(26) + 900;
    R(3) = R(26) + 912;
    R(11) = gm_u32(R(26) + 888);
    R(10) = gm_u32(R(5) + 4);
    NV_R(30, R(26) + 1376);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(26) + 900);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(26) + 912);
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
    BL(0x809CD234u, hle_fn_3_2ADF0);
    NV_R(24, R(3));
    R(4) = R(30);
    R(3) = R(27) + 140;
    BL(0x809CD244u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 140;
    NV_R(25, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(11) = gm_u32(sp + 436);
    NV_R(30, EB3_DATA_E248);
    R(10) = gm_u32(sp + 416);
    NV_R(31, 0x809D0000u);
    R(9) = gm_u32(sp + 420);
    R(4) = R(31) - 9392;
    R(8) = gm_u32(sp + 424);
    R(5) = R(27) + 128;
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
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
    BL(0x809CD2B0u, __register_global_object_809A2E40);
    R(3) = R(26) + 924;
    R(6) = R(26) + 936;
    R(5) = R(26) + 948;
    NV_R(25, gm_u32(R(26) + 924));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1404;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 208;
    R(10) = gm_u32(R(26) + 936);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 948);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 368, R(25));
    gm_set_u32(sp + 372, R(12));
    gm_set_u32(sp + 376, R(11));
    gm_set_u32(sp + 380, R(10));
    gm_set_u32(sp + 384, R(9));
    gm_set_u32(sp + 388, R(8));
    gm_set_u32(sp + 392, R(7));
    gm_set_u32(sp + 396, R(6));
    gm_set_u32(sp + 400, R(0));
    BL(0x809CD310u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 208;
    NV_R(25, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(29) - 9488;
    R(11) = gm_u32(sp + 400);
    R(5) = R(27) + 192;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(27) + 208, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CD36Cu, __register_global_object_809A2E40);
    R(3) = R(26) + 960;
    R(6) = R(26) + 972;
    R(5) = R(26) + 984;
    NV_R(25, gm_u32(R(26) + 960));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1432;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 272;
    R(10) = gm_u32(R(26) + 972);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 984);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 332, R(25));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x809CD3CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 272;
    NV_R(25, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(29) - 9488;
    R(11) = gm_u32(sp + 364);
    R(5) = R(27) + 256;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(27) + 272, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CD428u, __register_global_object_809A2E40);
    R(3) = R(26) + 996;
    R(6) = R(26) + 1008;
    R(5) = R(26) + 1020;
    NV_R(25, gm_u32(R(26) + 996));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1460;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 336;
    R(10) = gm_u32(R(26) + 1008);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1020);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 296, R(25));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x809CD488u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 336;
    NV_R(25, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(29) - 9488;
    R(11) = gm_u32(sp + 328);
    R(5) = R(27) + 320;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(27) + 336, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CD4E4u, __register_global_object_809A2E40);
    R(3) = R(26) + 1032;
    R(6) = R(26) + 1044;
    R(5) = R(26) + 1056;
    NV_R(25, gm_u32(R(26) + 1032));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1496;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 400;
    R(10) = gm_u32(R(26) + 1044);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1056);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 260, R(25));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x809CD544u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 400;
    NV_R(25, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(29) - 9488;
    R(11) = gm_u32(sp + 292);
    R(5) = R(27) + 384;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(27) + 400, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CD5A0u, __register_global_object_809A2E40);
    R(3) = R(26) + 1068;
    R(6) = R(26) + 1080;
    R(5) = R(26) + 1092;
    NV_R(25, gm_u32(R(26) + 1068));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1528;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 464;
    R(10) = gm_u32(R(26) + 1080);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1092);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 224, R(25));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x809CD600u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 464;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(29) - 9488;
    R(11) = gm_u32(sp + 256);
    R(5) = R(27) + 448;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(27) + 464, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CD65Cu, __register_global_object_809A2E40);
    R(3) = R(26) + 1104;
    R(6) = R(26) + 1116;
    R(5) = R(26) + 1128;
    NV_R(25, gm_u32(R(26) + 1104));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1560;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 528;
    R(10) = gm_u32(R(26) + 1116);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1128);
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
    BL(0x809CD6BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 528;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(29) - 9488;
    R(11) = gm_u32(sp + 220);
    R(5) = R(27) + 512;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(27) + 528, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CD718u, __register_global_object_809A2E40);
    R(3) = R(26) + 1140;
    R(6) = R(26) + 1152;
    R(5) = R(26) + 1164;
    NV_R(25, gm_u32(R(26) + 1140));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1588;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 592;
    R(10) = gm_u32(R(26) + 1152);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1164);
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
    BL(0x809CD778u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 592;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(29) - 9488;
    R(11) = gm_u32(sp + 184);
    R(5) = R(27) + 576;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(27) + 592, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CD7D4u, __register_global_object_809A2E40);
    R(3) = R(26) + 1176;
    R(6) = R(26) + 1188;
    R(5) = R(26) + 1200;
    NV_R(25, gm_u32(R(26) + 1176));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1628;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 656;
    R(10) = gm_u32(R(26) + 1188);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1200);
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
    BL(0x809CD834u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 656;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(29) - 9488;
    R(11) = gm_u32(sp + 148);
    R(5) = R(27) + 640;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(27) + 656, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CD890u, __register_global_object_809A2E40);
    R(3) = R(26) + 1212;
    R(6) = R(26) + 1224;
    R(5) = R(26) + 1236;
    NV_R(25, gm_u32(R(26) + 1212));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1668;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 720;
    R(10) = gm_u32(R(26) + 1224);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1236);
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
    BL(0x809CD8F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 720;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(29) - 9488;
    R(11) = gm_u32(sp + 112);
    R(5) = R(27) + 704;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(27) + 720, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CD94Cu, __register_global_object_809A2E40);
    R(3) = R(26) + 1248;
    R(6) = R(26) + 1260;
    R(5) = R(26) + 1272;
    NV_R(25, gm_u32(R(26) + 1248));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1704;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 784;
    R(10) = gm_u32(R(26) + 1260);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1272);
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
    BL(0x809CD9ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 784;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(29) - 9488;
    R(11) = gm_u32(sp + 76);
    R(5) = R(27) + 768;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(27) + 784, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809CDA08u, __register_global_object_809A2E40);
    R(5) = R(26) + 1284;
    R(4) = R(26) + 1296;
    R(3) = R(26) + 1308;
    R(11) = gm_u32(R(26) + 1284);
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, R(26) + 1736);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(26) + 1296);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(26) + 1308);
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
    BL(0x809CDA64u, hle_fn_3_2ADE0);
    NV_R(29, R(3));
    R(4) = R(28);
    R(3) = R(27) + 844;
    BL(0x809CDA74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 844;
    NV_R(26, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 9392;
    R(11) = gm_u32(sp + 40);
    R(5) = R(27) + 832;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 844, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x809CDAD4u, __register_global_object_809A2E40);
    R(11) = sp + 544;
}

/* 0x809CDBB0: not read further (by use): no calls */
static void eb3_cdbb0(GM_CTX) {
    R(3) = D_80358104;
}

/* 0x809CDBC0: not read further (by use): no calls */
static void eb3_cdbc0(GM_CTX) {
    R(3) = D_80352DB4;
}

/* 0x809CDEB0: the profile's build (EN_BOOMERANGBROS): new daEnBoomerangbros_c, its constructor inlined (the vtable 0x80ADE2E4) */
static void eb4_build(GM_CTX) {
    I2_FN(0x809CDEB0u);
    R(3) = 2136;
    BL(0x809CDED0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809CDEE0u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = D_80302414;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809CDEF4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809CDF04u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x809CDF10u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EB4_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x809CDF3Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        NV_R(29, R(30) + 1828);
        R(4) = D_80302738;
        gm_set_u32(R(30) + 1512, R(31));
        R(3) = R(29);
        st16(base, (R(30) + 1796), R(31));
        st16(base, (R(30) + 1798), R(31));
        gm_set_u32(R(30) + 1816, R(31));
        gm_set_u32(R(30) + 1820, R(4));
        gm_set_u32(R(30) + 1824, R(30));
        BL(0x809CDF74u, hle___ct__Q23EGG6EffectFv);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = EB4_VTABLE;
        R(0) = 1;
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(30) + 96, R(3));
        gm_set_u32(R(30) + 2124, R(31));
        gm_set_u32(R(30) + 2128, R(0));
    }
    R(3) = R(30);
}

/* 0x809CDFD0: not read further (by use): no calls; fields + 176, + 792, + 796 */
static void eb4_cdfd0(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80AD0000u;
    R(6) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(5) = 0x80AD0000u;
    LFS(2, F_16_E7DC);
    LFS(3, R(6) + 60);
    LFS(4, R(6) + 68);
    FS(0, F(3) - F(2));
    LFS(1, R(3) + AC_POS_Y);
    FS(7, F(3) - F(4));
    LFS(5, R(6) + 56);
    LFS(6, R(6) + 64);
    LFS(4, F_2_E7D8);
    LFS(3, R(3) + 796);
    cr_fcmp(ctx, 0, F(1), F(0));
    FS(6, F(5) + F(6));
    LFS(8, R(3) + 792);
    FS(0, F(4) * F(3));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    FS(1, F(1) + F(0));
    FS(0, F(7) - F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(3) + 172);
    FS(0, F(1) + F(8));
    cr_fcmp(ctx, 0, F(0), F(5));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    FS(0, F(1) - F(8));
    cr_fcmp(ctx, 0, F(0), F(6));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 2) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x809CE070: (empty; no StateID or vtable here refers to it) (by use) */
static void eb4_noop_ce070(GM_CTX) {
    return;
}

/* 0x809CE080: (empty; no StateID or vtable here refers to it) (by use) */
static void eb4_noop_ce080(GM_CTX) {
    return;
}

/* 0x809CE090: not read further (by use): no calls; fields + 1812 */
static void eb4_ce090(GM_CTX) {
    R(0) = gm_u8(R(3) + 1812);
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = EB4_RO_E7C8;
    LFS(0, F_0_E7E0);
    LFS(1, R(5) + R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x809CE0C0: not read further (by use): no calls; fields + 2128 */
static void eb4_ce0c0(GM_CTX) {
    R(0) = gm_u32(R(3) + 2128);
    R(4) = EB4_RO_E7E4;
    R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = R(0) ^ 0x1u;
    R(4) = ld16(base, (R(4) + R(5)));
    gm_set_u32(R(3) + 1756, R(4));
    gm_set_u32(R(3) + 2128, R(0));
}

/* 0x809CE0F0: not read further (by use): calls rndInt__8dGameComFUl */
static void eb4_ce0f0(GM_CTX) {
    I2_FN(0x809CE0F0u);
    NV_R(31, R(3));
    R(3) = 4;
    BL(0x809CE10Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = EB4_RO_E7E8;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(31) + 1760, R(0));
}

/* 0x809CE140: not read further (by use): no calls */
static void eb4_ce140(GM_CTX) {
    GM_FN(0x809CE140u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(3) = 1;
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80AD0000u;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(3) - 6152); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
}

/* 0x809CE170: not read further (by use): no calls */
static void eb4_ce170(GM_CTX) {
    GM_FN(0x809CE170u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(3) = 27;
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80AD0000u;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(3) - 6152); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
}

/* 0x809CE1A0: not read further (by use): calls eb4_ce310, fn_8016F130, eb4_ce250 */
static void eb4_ce1a0(GM_CTX) {
    I2_FN(0x809CE1A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x809CE1C0u, hle_fn_3_2B540);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 1516;
        R(4) = sp + 16;
        BL(0x809CE1D8u, hle_fn_8016F130);
        R(3) = R(30);
        NV_R(29, (int16_t)ld16(base, (R(31) + 260)));
        NV_R(30, (int16_t)ld16(base, (R(31) + 258)));
        BL(0x809CE1E8u, hle_fn_3_2B480);
        R(4) = 0x80AD0000u;
        LFS(2, sp + 20);
        LFS(1, F_4);
        LFS(0, sp + 16);
        FS(1, F(2) - F(1));
        st16(base, sp + 8, R(3));
        STFS(sp + 20, 1);
        STFS(R(31) + 172, 0);
        LFS(0, sp + 20);
        STFS(R(31) + 176, 0);
        LFS(0, sp + 24);
        STFS(R(31) + 180, 0);
        st16(base, (R(31) + 256), R(3));
        st16(base, (R(31) + 258), R(30));
        st16(base, sp + 10, R(30));
        st16(base, sp + 12, R(29));
        st16(base, (R(31) + 260), R(29));
    }
}

/* 0x809CE250: not read further (by use): calls fn_8016F130, fn_801611C0 */
static void eb4_ce250(GM_CTX) {
    I2_FN(0x809CE250u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 20;
    NV_R(31, R(3));
    R(3) = R(3) + 1516;
    BL(0x809CE270u, hle_fn_8016F130);
    R(3) = R(31) + 1564;
    R(4) = sp + 8;
    BL(0x809CE27Cu, hle_fn_8016F130);
    LFS(3, sp + 24);
    LFS(1, sp + 12);
    LFS(2, sp + 20);
    LFS(0, sp + 8);
    FS(1, F(3) - F(1));
    FS(2, F(2) - F(0));
    BL(0x809CE298u, hle_fn_801611C0);
    R(0) = R(3) + 16384;
    NV_R(31, gm_u32(sp + 44));
    R(3) = (int16_t)R(0);
}

/* 0x809CE2C0: daEnBoomerangbros_c::setEatTongue (vtable 0x80ADE2E4 + 0x80) */
static void eb4_setEatTongue(GM_CTX) {
    I2_FN(0x809CE2C0u);
    NV_R(31, R(3));
    BL(0x809CE2D8u, hle_eatIn__5dEn_cFv);
    R(3) = R(31);
    BL(0x809CE2E0u, hle_fn_3_2B540);
    if (CMPS(R(3), 0) != 0) {
        BL(0x809CE2ECu, hle_Delete__7fBase_cFv);
        R(0) = 0;
        gm_set_u32(R(31) + 1816, R(0));
    }
}

/* 0x809CE310: not read further (by use): calls search__7fBase_cFUi; fields + 1816 */
static void eb4_ce310(GM_CTX) {
    I2_FN(0x809CE310u);
    R(3) = gm_u32(R(3) + 1816);
    if (CMPS(R(3), 0) != 0) {
        BL(0x809CE32Cu, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 1040);
            if (CMPS(R(0), 0) == 0) {
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x809CE360: not read further (by use): calls eb4_ce460; fields + 0 */
static void eb4_ce360(GM_CTX) {
    I2_FN(0x809CE360u);
    NV_R(31, R(3));
    BL(0x809CE378u, hle_fn_3_2B690);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(31) + 1816, R(0));
        R(4) = gm_u32(R(31) + 0);
        R(0) = gm_u32(R(3) + 1136);
        if (CMPS(R(0), 0) == 0) {
            gm_set_u32(R(3) + 1136, R(4));
        }
    }
}

/* 0x809CE3B0: daEnBoomerangbros_c::returnState_Ice (vtable 0x80ADE2E4 + 0x238; the slot's name from NSMBW-Decomp's dEn_c) */
static void eb4_returnState_Ice(GM_CTX) {
    I2_FN(0x809CE3B0u);
    R(4) = D_80352BB4;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CE3DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 1760);
    R(0) = gm_u32(R(31) + 1756);
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
    gm_set_u32(R(31) + 1760, R(3));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
    gm_set_u32(R(31) + 1756, R(0));
}

/* 0x809CE410: not read further (by use): calls eb4_ce310 */
static void eb4_ce410(GM_CTX) {
    I2_FN(0x809CE410u);
    NV_R(31, R(3));
    BL(0x809CE428u, hle_fn_3_2B540);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1040, R(0));
        R(0) = 0;
        gm_set_u32(R(31) + 1816, R(0));
    }
}

/* 0x809CE460: not read further (by use): calls fn_8016F130, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 840 */
static void eb4_ce460(GM_CTX) {
    I2_FN(0x809CE460u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1516;
    BL(0x809CE480u, hle_fn_8016F130);
    R(3) = 0x80AD0000u;
    R(0) = gm_u8(R(31) + 840);
    LFS(0, F_4);
    R(5) = sp + 8;
    LFS(1, sp + 12);
    R(4) = R(0) | 0xE0000u;
    R(3) = 108;
    R(6) = 0;
    FS(0, F(1) - F(0));
    R(7) = 0;
    STFS(sp + 12, 0);
    BL(0x809CE4B0u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x809CE4D0: not read further (by use): no calls */
static void eb4_ce4d0(GM_CTX) {
    R(0) = gm_u8(R(4) + 840);
    R(4) = EB4_RO_E7C0;
    LFS(0, R(4) + 32);
    R(5) = R(4) + 80;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + 72;
    LFS(2, R(5) + R(0));
    LFS(1, R(4) + R(0));
    STFS(R(3) + 0, 1);
    STFS(R(3) + FB_PARAM, 0);
    STFS(R(3) + FB_PROF_NAME, 2);
}

/* 0x809CE510: (empty; no StateID or vtable here refers to it) (by use) */
static void eb4_noop_ce510(GM_CTX) {
    return;
}

/* 0x809CE520: (empty; no StateID or vtable here refers to it) (by use) */
static void eb4_noop_ce520(GM_CTX) {
    return;
}

/* 0x809CE530: not read further (by use): no calls */
static void eb4_ce530(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1764, R(0));
}

/* 0x809CE540: not read further (by use): no calls; fields + 96 */
static void eb4_ce540(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 1776, R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = D_80352BF4;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809CE560: not read further (by use): no calls */
static void eb4_ce560(GM_CTX) {
    R(3) = 1;
}

/* 0x809CE570: not read further (by use): no calls */
static void eb4_ce570(GM_CTX) {
    R(3) = 0;
}

/* 0x809CE580: not read further (by use): no calls; fields + 96 */
static void eb4_ce580(GM_CTX) {
    I2_FN(0x809CE580u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 760);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CE5A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80352CF4;
    ctx->ctr = R(12);
    { ctx->lr = 0x809CE5C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809CE5E0: daEnBoomerangbros_c::finalUpdate (vtable 0x80ADE2E4 + 0x5C) */
static void eb4_finalUpdate(GM_CTX) {
    I2_FN(0x809CE5E0u);
    NV_R(31, R(3));
    BL(0x809CE5F8u, hle_fn_80024190);
    R(3) = R(31);
    BL(0x809CE600u, hle_fn_800242C0);
}

/* 0x809CE620: not read further (by use): no calls */
static void eb4_ce620(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, F_3_E818);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x809CE630: not read further (by use): no calls */
static void eb4_ce630(GM_CTX) {
    R(3) = 2;
}

/* 0x809CE640: daEnBoomerangbros_c::dtor (vtable 0x80ADE2E4 + 0x48) */
static void eb4_dtor(GM_CTX) {
    I2_FN(0x809CE640u);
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
        { uint32_t a_ = R(3); R(31) = a_ + 0x724u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x809CE688u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x809CE69Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1472;
        R(4) = -1;
        BL(0x809CE6A8u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809CE6B8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x809CE6C4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x809CE6D0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x809CE6DCu, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809CE6ECu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x809CE710: the profile's build (EN_BOUNCE_BALL): new daEnBounceBall_c, its constructor inlined (the vtable 0x80ADE650) */
static void ebb_build(GM_CTX) {
    I2_FN(0x809CE710u);
    R(3) = 1800;
    BL(0x809CE730u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x809CE740u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = D_80962F10;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x809CE754u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x809CE764u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x809CE770u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(30) + 1504;
        R(4) = EBB_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x809CE784u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(30) + 1740, R(31));
        R(3) = R(30) + 1756;
        gm_set_u32(R(30) + 1744, R(31));
        BL(0x809CE794u, fn_800E8130);
        R(3) = EBB_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
    }
    R(3) = R(30);
}

/* 0x809CE7C0: not read further (by use): calls fn_2_B4DB0, fn_2_B4E20; fields + 96 */
static void ebb_ce7c0(GM_CTX) {
    I2_FN(0x809CE7C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        NV_R(31, R(3));
        R(4) = 1;
        BL(0x809CE7F0u, hle_fn_2_B4DB0);
        R(0) = gm_u32(R(30) + 4240);
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 668);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CE810u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 664);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CE828u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        LFS(0, R(30) + 240);
        R(3) = R(31);
        LFS(2, R(30) + 232);
        STFS(sp + 8, 2);
        STFS(sp + 16, 0);
        STFS(sp + 12, 1);
        BL(0x809CE844u, hle_fn_2_B4E20);
        R(12) = gm_u32(R(30) + 96);
        R(5) = R(3);
        R(3) = R(30);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 1020);
        R(6) = 0;
        LFS(1, sp + 12);
        LFS(2, sp + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CE86Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 696);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CE880u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809CE8A0: not read further (by use): calls fn_2_B4DB0, ebb_ce930, ebb_ceef0; fields + 172 */
static void ebb_ce8a0(GM_CTX) {
    I2_FN(0x809CE8A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = 1;
        BL(0x809CE8D0u, hle_fn_2_B4DB0);
        LFS(2, R(30) + AC_POS_X);
        R(4) = 0x80AD0000u;
        LFS(1, R(31) + 172);
        R(3) = R(30);
        LFS(0, F_0_E858);
        R(4) = R(31);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        R(0) = cntlzw(R(0));
        R(5) = rotl32(R(0), 27) & 0xFFu;
        BL(0x809CE904u, hle_fn_3_2BB60);
        return;
    }
    if (CMPU(R(0), 0x3u) == 0) {
        R(4) = 1;
        BL(0x809CE918u, hle_fn_3_2C120);
    }
}

/* 0x809CE930: not read further (by use): calls fn_2_B4DB0, fn_80170980, fn_2_B4E20; fields + 96, + 172, + 176, + 1732 */
static void ebb_ce930(GM_CTX) {
    I2_FN(0x809CE930u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = 0;
        BL(0x809CE968u, hle_fn_2_B4DB0);
        LFS(2, R(31) + 176);
        R(3) = 0x80AD0000u;
        LFS(0, R(30) + AC_POS_Y);
        LFS(1, R(31) + 172);
        FS(2, F(2) - F(0));
        LFS(0, R(30) + AC_POS_X);
        LFS(3, F_0_E858);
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
        BL(0x809CE9ACu, hle_fn_80170980);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        LFS(31, R(30) + 1732);
        R(12) = gm_u32(R(12) + 672);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CE9C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x809CE9F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(3, sp + 32);
        R(3) = 0x80AD0000u;
        LFS(0, sp + 40);
        FS(4, F(3) * F(1));
        LFS(2, sp + 36);
        FS(0, F(0) * F(1));
        FS(3, F(2) * F(1));
        STFS(sp + 32, 4);
        LFS(2, F_1_E85C);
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
            { ctx->lr = 0x809CEA68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 664);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CEA80u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x809CEAA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x809CEAB0u, hle_fn_2_B4E20);
        R(12) = gm_u32(R(31) + 96);
        R(5) = R(3);
        R(3) = R(31);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 1020);
        R(6) = 0;
        LFS(1, sp + 36);
        LFS(2, sp + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CEAD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809CEB00: daEnBounceBall_c::execute (vtable 0x80ADE650 + 0x20) */
static void ebb_execute(GM_CTX) {
    R(4) = gm_u32(R(3) + 1792);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1792, R(0));
    }
    hle_fn_2_B54E0(ctx, base); return;
}

/* 0x809CEB20: daEnBounceBall_c::create (vtable 0x80ADE650 + 0x8) */
static void ebb_create(GM_CTX) {
    I2_FN(0x809CEB20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3));
    NV_R(29, EBB_RO_E820);
    BL(0x809CEB4Cu, hle_fn_2_B5060);
    R(4) = 0x80B10000u;
    NV_R(27, R(3));
    NV_R(30, R(4) + 11780);
    R(0) = gm_u32(R(30) + 24);
    if (CMPS(R(0), 0) == 0) {
        LFS(31, R(29) + 56);
        NV_R(28, EBB_BSS_2E30);
        LFS(8, R(29) + 60);
        LFS(13, R(29) + 64);
        NV_R(31, R(30) + 12);
        LFS(12, R(29) + 68);
        NV_R(26, 0);
        LFS(11, R(29) + 72);
        LFS(10, R(29) + 76);
        LFS(9, R(29) + 80);
        LFS(7, R(29) + 84);
        LFS(6, R(29) + 88);
        LFS(5, R(29) + 92);
        LFS(4, R(29) + 96);
        LFS(3, R(29) + 100);
        LFS(2, R(29) + 104);
        LFS(1, R(29) + 108);
        LFS(0, R(29) + 112);
        STFS(R(28) + 36, 31);
        STFS(R(28) + 76, 13);
        STFS(R(28) + 116, 12);
        STFS(R(28) + 156, 11);
        STFS(R(28) + 196, 10);
        STFS(R(28) + 236, 9);
        STFS(R(28) + 12, 8);
        STFS(R(28) + 16, 8);
        STFS(R(28) + 20, 31);
        STFS(R(28) + 52, 7);
        STFS(R(28) + 56, 6);
        STFS(R(28) + 60, 31);
        STFS(R(28) + 92, 5);
        STFS(R(28) + 96, 4);
        STFS(R(28) + 100, 31);
        STFS(R(28) + 132, 3);
        STFS(R(28) + 136, 2);
        STFS(R(28) + 140, 31);
        STFS(R(28) + 172, 1);
        STFS(R(28) + 176, 0);
        STFS(R(28) + 180, 31);
        STFS(R(28) + 212, 8);
        STFS(R(28) + 216, 8);
        STFS(R(28) + 220, 31);
        for (;;) {
            R(3) = R(31);
            R(4) = R(28);
            BL(0x809CEC1Cu, fn_802BE800);
            R(3) = gm_u32(R(30) + 24);
            NV_R(26, R(26) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 6);
            NV_R(28, R(28) + 40);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 24, R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    LFS(1, R(29) + 56);
    R(3) = R(25) + 1756;
    LFS(2, R(29) + 80);
    BL(0x809CEC48u, fn_800E81A0);
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(3) = R(25);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CEC5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(29) + 56);
    R(4) = 0;
    R(0) = 1;
    gm_set_u8(R(25) + 1783, (uint8_t)R(4));
    R(3) = R(27);
    gm_set_u32(R(25) + 1784, R(0));
    STFS(R(25) + 1788, 0);
    gm_set_u32(R(25) + 1792, R(4));
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x809CECA0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ebb_createModel_eca0(GM_CTX) {
    I2_FN(0x809CECA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x809CECD4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80AE0000u);
    R(5) = EBB_DATA_E614;
    R(4) = R(31) - 6612;
    R(3) = R(3) + 4;
    BL(0x809CECF4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) - 6612;
    BL(0x809CED04u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809CED24u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x809CED2Cu, fn_80064C00);
    R(3) = R(30) + 1316;
    BL(0x809CED34u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x809CED50: not read further (by use): calls fn_8007FB80, entry__9dBg_ctr_cFv; fields + 96, + 911 */
static void ebb_ced50(GM_CTX) {
    I2_FN(0x809CED50u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CED74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80AD0000u;
    FU(3) = FU(1);
    LFS(1, F_0_E858);
    FU(2) = FU(1);
    R(9) = gm_u8(R(31) + 911);
    R(4) = R(31);
    R(3) = R(31) + 1504;
    R(5) = FN_EBB_CE7C0;
    R(6) = FN_EBB_CE8A0;
    R(7) = FN_EBB_CE930;
    R(8) = 1;
    BL(0x809CEDB0u, hle_fn_8007FB80);
    R(3) = R(31) + 1504;
    BL(0x809CEDB8u, hle_entry__9dBg_ctr_cFv);
}

/* 0x809CEDD0: not read further (by use): no calls */
static void ebb_cedd0(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, F_1_E85C);
}

/* 0x809CEDE0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ebb_playSound_ede0(GM_CTX) {
    I2_FN(0x809CEDE0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x809CEE08u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1335;
    R(6) = 0;
    BL(0x809CEE1Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x809CEE30: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ebb_playSound_ee30(GM_CTX) {
    I2_FN(0x809CEE30u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x809CEE58u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1336;
    R(6) = 0;
    BL(0x809CEE6Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x809CEE80: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ebb_playSound_ee80(GM_CTX) {
    I2_FN(0x809CEE80u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x809CEEA8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1336;
    R(6) = 0;
    BL(0x809CEEBCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x809CEED0: not read further (by use): calls entry__9dBg_ctr_cFv */
static void ebb_ceed0(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 1740, R(0));
    gm_set_u32(R(3) + 1744, R(0));
    R(3) = R(3) + 1504;
    hle_entry__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x809CEEF0: not read further (by use): no calls */
static void ebb_ceef0(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1783, (uint8_t)R(0));
    gm_set_u32(R(3) + 1784, R(4));
}

/* 0x809CEF00: not read further (by use): no calls; fields + 1736 */
static void ebb_cef00(GM_CTX) {
    LFS(1, R(3) + 1736);
    R(4) = EBB_RO_E820;
    LFS(0, R(4) + 4);
    FS(1, F(1) * F(0));
}

/* 0x809CEF20: not read further (by use): no calls */
static void ebb_cef20(GM_CTX) {
    R(3) = EBB_RO_E820;
    LFS(1, R(3) + 32);
}

/* 0x809CEF30: not read further (by use): no calls */
static void ebb_cef30(GM_CTX) {
    R(3) = EBB_RO_E820;
    LFS(1, R(3) + 16);
}

/* 0x809CEF40: not read further (by use): no calls */
static void ebb_cef40(GM_CTX) {
    R(3) = EBB_RO_E820;
    LFS(1, R(3) + 20);
}

/* 0x809CEF50: not read further (by use): no calls */
static void ebb_cef50(GM_CTX) {
    R(3) = EBB_RO_E820;
    LFS(1, R(3) + 24);
}

/* 0x809CEF60: not read further (by use): no calls */
static void ebb_cef60(GM_CTX) {
    R(3) = EBB_RO_E820;
    LFS(1, R(3) + 40);
}

/* 0x809CEF70: not read further (by use): no calls */
static void ebb_cef70(GM_CTX) {
    R(3) = EBB_RO_E820;
    LFS(1, R(3) + 36);
}

/* 0x809CEF80: not read further (by use): no calls; fields + 232 */
static void ebb_cef80(GM_CTX) {
    GM_FN(0x809CEF80u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 4096;
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    R(4) = 0x80AD0000u;
    LFS(0, R(3) + AC_SPEED_X);
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = (R(4) - 5992); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(3) = (int16_t)R(0);
}

/* 0x809CEFD0: not read further (by use): no calls */
static void ebb_cefd0(GM_CTX) {
    R(3) = EBB_RO_E820;
    LFS(1, R(3) + 44);
}

/* 0x809CEFE0: not read further (by use): no calls; fields + 4, + 96, + 258, + 840, + 1748 */
static void ebb_cefe0(GM_CTX) {
    I2_FN(0x809CEFE0u);
    gptr sp = gm_frame_sp;
    R(6) = EBB_RO_E820;
    R(0) = 0x43300000u;
    { uint32_t ea_ = (R(6) + 136); FU(2) = ld64(base, ea_); }
    NV_R(31, R(3));
    LFS(1, R(6) + 132);
    R(4) = gm_u32(R(3) + 4);
    gm_set_u32(sp + 8, R(0));
    R(5) = rotl32(R(4), 4) & 0x1u;
    LFS(4, R(6) + 128);
    gm_set_u32(sp + 12, R(5));
    R(4) = R(6) + 0;
    LFS(3, R(6) + 60);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u8(R(3) + 840, (uint8_t)R(5));
    FS(5, F(0) - F(2));
    LFS(0, R(4) + 28);
    LFS(2, R(4) + 12);
    FU(6) = FU(0) ^ 0x8000000000000000ull;
    LFS(0, R(4) + 8);
    FS(4, F(4) * F(5));
    STFS(R(3) + 236, 2);
    FS(3, F(3) - F(4));
    STFS(R(3) + 248, 1);
    STFS(R(3) + 276, 6);
    FS(0, F(3) * F(0));
    STFS(R(3) + 232, 0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CF06Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    st16(base, (R(31) + 1748), R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 652);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CF084u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    R(4) = 0;
    R(0) = gm_u8(R(3) + R(0));
    STFS(R(31) + 1752, 1);
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(31) + 1716, R(4));
    R(0) = (uint32_t)-(int32_t)R(0);
    st16(base, (R(31) + 258), R(0));
    gm_set_u32(R(31) + 864, R(4));
}

/* 0x809CF0D0: a tail call to fn_2_B5CD0 (no StateID or vtable here refers to it) (by use) */
static void ebb_thunk_cf0d0(GM_CTX) {
    hle_fn_2_B5CD0(ctx, base); return;
}

/* 0x809CF0E0: not read further (by use): calls SmoothRotation__FPsss, doSpriteMovement, fn_8015F340, HandleYSpeed, checkFootEnm__5dBc_cFv, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc ..; fields + 96, + 172, + 176, + 180, + 224, + 232, + 236, + 240 */
static void ebb_cf0e0(GM_CTX) {
    I2_FN(0x809CF0E0u);
    gptr sp = gm_frame_sp;
    R(5) = 256;
    R(4) = D_8042C1A0;
    NV_R(31, EBB_RO_E820);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(3) = R(3) + AC_ANGLE_Y;
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    R(0) = (uint32_t)-(int32_t)R(0);
    R(4) = (int16_t)R(0);
    BL(0x809CF134u, hle_SmoothRotation__FPsss);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(30);
            BL(0x809CF48Cu, hle_doSpriteMovement);
            R(3) = (int16_t)ld16(base, (R(30) + 1748));
            R(0) = 0x43300000u;
            gm_set_u32(sp + 64, R(0));
            R(0) = R(3) ^ 0x80000000u;
            { uint32_t ea_ = (R(31) + 120); FU(2) = ld64(base, ea_); }
            gm_set_u32(sp + 68, R(0));
            LFS(0, R(31) + 56);
            { uint32_t ea_ = sp + 64; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(31) + 60);
            } else {
                LFS(0, R(31) + 144);
            }
            FU(1) = FU(0) ^ 0x8000000000000000ull;
            LFS(0, R(31) + 148);
            R(3) = R(30) + 1748;
            R(4) = 0;
            FS(0, F(0) * F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
            R(5) = gm_u32(sp + 60);
            R(5) = (int16_t)R(5);
            BL(0x809CF4ECu, hle_fn_8015F340);
            R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
            R(3) = R(30);
            R(0) = (int16_t)ld16(base, (R(30) + 1748));
            R(0) = R(4) + R(0);
            st16(base, (R(30) + AC_ANGLE_Z), R(0));
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 644);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CF510u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            FU(31) = FU(1);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 648);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CF528u; ppc_call_indirect(ctx, base, ctx->ctr); }
            FS(2, F(1) / F(31));
            LFS(1, R(30) + AC_SCALE_Y);
            LFS(0, R(30) + 1732);
            R(3) = D_8099A268;
            LFS(3, R(30) + 1756);
            FS(1, F(1) * F(2));
            FS(0, F(0) + F(1));
            STFS(R(30) + AC_POS_Y, 0);
            LFS(0, R(3) + 76);
            if (!wm_fge(GM_PASS, 3, 0)) {
                return;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 652);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CF570u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            STFS(R(30) + AC_SPEED_Y, 1);
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(30);
            BL(0x809CF588u, hle_doSpriteMovement);
            R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
            R(3) = R(30);
            R(0) = (int16_t)ld16(base, (R(30) + 1748));
            R(0) = R(4) + R(0);
            st16(base, (R(30) + AC_ANGLE_Z), R(0));
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 644);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CF5ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            FU(31) = FU(1);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 648);
            ctx->ctr = R(12);
            { ctx->lr = 0x809CF5C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            FS(2, F(1) / F(31));
            LFS(1, R(30) + AC_SCALE_Y);
            LFS(0, R(30) + 1732);
            R(3) = D_8099A268;
            LFS(3, R(30) + 1756);
            FS(1, F(1) * F(2));
            FS(0, F(0) - F(1));
            STFS(R(30) + AC_POS_Y, 0);
            LFS(0, R(3) + 76);
            if (wm_fge(GM_PASS, 3, 0)) {
                LFS(0, R(31) + 56);
                R(0) = 0;
                STFS(R(30) + AC_SPEED_Y, 0);
                gm_set_u32(R(30) + 864, R(0));
            }
            return;
        }
        return;
    }
    R(3) = R(30);
    BL(0x809CF15Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x809CF164u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CF178u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int16_t)ld16(base, (R(30) + 1748));
    R(0) = 0x43300000u;
    R(3) = (int16_t)R(3);
    gm_set_u32(sp + 56, R(0));
    R(0) = R(3) - R(4);
    { uint32_t ea_ = (R(31) + 120); FU(2) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 60, R(0));
    LFS(0, R(31) + 56);
    { uint32_t ea_ = sp + 56; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(31, R(31) + 60);
    } else {
        LFS(31, R(31) + 144);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CF1CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 148);
    R(0) = R(3);
    R(3) = R(30) + 1748;
    FS(0, F(0) * F(31));
    R(4) = (int16_t)R(0);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 64; st64(base, ea_, FU(0)); }
    R(5) = gm_u32(sp + 68);
    R(5) = (int16_t)R(5);
    BL(0x809CF1F4u, hle_fn_8015F340);
    R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = R(30) + 492;
    R(0) = (int16_t)ld16(base, (R(30) + 1748));
    R(0) = R(4) + R(0);
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    BL(0x809CF20Cu, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_24 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 56);
        if (wm_fle(GM_PASS, 1, 0)) skip_24 = 1;
    }
    int skip_26 = 0;
    if (!skip_24) {
        R(0) = gm_u8(R(30) + 1783);
        if (CMPS(R(0), 0) == 0) {
            skip_26 = 1;
        }
        if (!skip_26) {
            R(0) = gm_u32(R(30) + 1784);
            if (CMPS(R(0), 1) != 0) {
                skip_26 = 1;
            }
        }
    }
    if (!skip_26) {
        R(0) = 0;
        gm_set_u8(R(30) + 1783, (uint8_t)R(0));
        LFS(0, R(30) + AC_POS_Z);
        R(3) = R(30);
        LFS(1, R(30) + AC_POS_Y);
        LFS(2, R(30) + AC_POS_X);
        STFS(sp + 44, 2);
        STFS(sp + 48, 1);
        STFS(sp + 52, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 648);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CF274u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 48);
        R(3) = sp + 44;
        R(4) = R(30) + 1732;
        R(6) = 1;
        FS(0, F(0) - F(1));
        R(7) = -1;
        STFS(sp + 48, 0);
        R(5) = gm_u8(R(30) + 911);
        BL(0x809CF298u, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc_800757B0);
        R(3) = R(30);
        R(4) = 1;
        BL(0x809CF2A4u, hle_fn_2_B4DB0);
        R(0) = gm_u32(R(30) + 1792);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            BL(0x809CF2B8u, hle_fn_3_2C010);
            R(3) = R(30);
            BL(0x809CF2C0u, hle_fn_2_B4E70);
            R(0) = 4;
            gm_set_u32(R(30) + 1792, R(0));
        }
        R(0) = 1;
        gm_set_u32(R(30) + 864, R(0));
    }
    R(3) = R(30) + 492;
    R(4) = R(30) + AC_SPEED_X;
    BL(0x809CF2DCu, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_27 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 1783);
        if (CMPS(R(0), 0) == 0) {
            skip_27 = 1;
        }
        if (!skip_27) {
            R(0) = gm_u32(R(30) + 1784);
            if (CMPS(R(0), 0) != 0) {
                skip_27 = 1;
            }
        }
    }
    if (!skip_27) {
        R(0) = 0;
        gm_set_u8(R(30) + 1783, (uint8_t)R(0));
        LFS(4, R(30) + AC_POS_Z);
        LFS(5, R(30) + AC_POS_Y);
        LFS(6, R(30) + AC_POS_X);
        STFS(sp + 32, 6);
        LFS(0, R(31) + 56);
        STFS(sp + 36, 5);
        STFS(sp + 40, 4);
        LFS(3, R(30) + AC_SPEED_Z);
        LFS(2, R(30) + AC_SPEED_Y);
        LFS(1, R(30) + AC_SPEED_X);
        FS(3, F(4) + F(3));
        FS(2, F(5) + F(2));
        FS(1, F(6) + F(1));
        STFS(sp + 28, 3);
        STFS(sp + 20, 1);
        STFS(sp + 24, 2);
        LFS(1, R(30) + AC_SPEED_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(31, R(31) + 60);
        } else {
            LFS(31, R(31) + 144);
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 648);
        ctx->ctr = R(12);
        { ctx->lr = 0x809CF370u; ppc_call_indirect(ctx, base, ctx->ctr); }
        FS(1, F(31) * F(1));
        LFS(0, sp + 32);
        R(3) = sp + 32;
        R(4) = sp + 20;
        R(5) = R(30) + 1788;
        R(7) = 1;
        FS(0, F(0) + F(1));
        R(8) = 0;
        STFS(sp + 32, 0);
        R(6) = gm_u8(R(30) + 911);
        BL(0x809CF39Cu, checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c_80075FD0);
        R(3) = R(30);
        BL(0x809CF3A4u, hle_fn_3_2C060);
        LFS(0, R(30) + AC_SPEED_X);
        R(4) = 0;
        R(0) = gm_u8(R(30) + 840);
        R(3) = R(30);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        st16(base, (R(30) + 1748), R(4));
        R(0) = R(0) ^ 0x1u;
        R(4) = 0;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
        STFS(R(30) + AC_SPEED_X, 0);
        BL(0x809CF3D0u, hle_fn_2_B4DB0);
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x809CF3DCu, checkHead__5dBc_cFUl_8006EF40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_25 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 56);
        if (wm_fge(GM_PASS, 1, 0)) skip_25 = 1;
    }
    if (!skip_25) {
        R(0) = gm_u8(R(30) + 1783);
        if (CMPS(R(0), 0) == 0) {
            return;
        }
        R(0) = gm_u32(R(30) + 1784);
        if (CMPS(R(0), 1) != 0) {
            return;
        }
    }
    R(0) = 0;
    gm_set_u8(R(30) + 1783, (uint8_t)R(0));
    LFS(0, R(30) + AC_POS_Z);
    R(3) = R(30);
    LFS(1, R(30) + AC_POS_Y);
    LFS(2, R(30) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x809CF444u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, sp + 12);
    R(3) = sp + 8;
    R(4) = R(30) + 1732;
    R(6) = 1;
    FS(0, F(0) + F(1));
    STFS(sp + 12, 0);
    R(5) = gm_u8(R(30) + 911);
    BL(0x809CF464u, checkTenjou__5dBc_cFPC7mVec3_cPfUcUc_80075CA0);
    R(3) = R(30);
    R(4) = 1;
    BL(0x809CF470u, hle_fn_2_B4DB0);
    R(3) = R(30);
    BL(0x809CF478u, hle_fn_3_2C0B0);
    R(0) = 3;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x809CF630: daEnBounceBall_c::hitCallback_PenguinSlide (vtable 0x80ADE650 + 0x124; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebb_hitCallback_PenguinSlide(GM_CTX) {
    I2_FN(0x809CF630u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x809CF644u, hle_fn_2_B5880);
    R(3) = 1;
}

/* 0x809CF660: daEnBounceBall_c::hitCallback_Screw (vtable 0x80ADE650 + 0x120; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebb_hitCallback_Screw(GM_CTX) {
    I2_FN(0x809CF660u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x809CF674u, hle_fn_2_B5880);
    R(3) = 1;
}

/* 0x809CF690: daEnBounceBall_c::hitCallback_YoshiHipAttk (vtable 0x80ADE650 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebb_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x809CF690u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x809CF6A4u, hle_fn_2_B5880);
    R(3) = 1;
}

/* 0x809CF6C0: daEnBounceBall_c::hitCallback_HipAttk (vtable 0x80ADE650 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebb_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x809CF6C0u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x809CF6D4u, hle_fn_2_B5880);
    R(3) = 1;
}

/* 0x809CF6F0: daEnBounceBall_c::hitCallback_Rolling (vtable 0x80ADE650 + 0x110; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebb_hitCallback_Rolling(GM_CTX) {
    I2_FN(0x809CF6F0u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x809CF704u, hle_fn_2_B5880);
    R(3) = 1;
}

/* 0x809CF720: daEnBounceBall_c::hitCallback_Spin (vtable 0x80ADE650 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebb_hitCallback_Spin(GM_CTX) {
    I2_FN(0x809CF720u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x809CF734u, hle_fn_2_B5880);
    R(3) = 1;
}

/* 0x809CF750: daEnBounceBall_c::hitCallback_Large (vtable 0x80ADE650 + 0x108; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebb_hitCallback_Large(GM_CTX) {
    I2_FN(0x809CF750u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x809CF764u, hle_fn_2_B5880);
    R(3) = 1;
}

/* 0x809CF780: daEnBounceBall_c::hitCallback_Slip (vtable 0x80ADE650 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebb_hitCallback_Slip(GM_CTX) {
    I2_FN(0x809CF780u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x809CF794u, hle_fn_2_B5880);
    R(3) = 1;
}

/* 0x809CF7B0: daEnBounceBall_c::hitCallback_Star (vtable 0x80ADE650 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebb_hitCallback_Star(GM_CTX) {
    I2_FN(0x809CF7B0u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x809CF7C4u, hle_fn_2_B5880);
    R(3) = 1;
}

/* 0x809CF7E0: daEnBounceBall_c::FumiScoreSet (vtable 0x80ADE650 + 0x250; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebb_FumiScoreSet(GM_CTX) {
    return;
}

/* 0x809CF7F0: not read further (by use): no calls */
static void ebb_cf7f0(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, F_1_E85C);
}

/* 0x809CF800: daEnBounceBall_c::isQuakeDamage (vtable 0x80ADE650 + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebb_isQuakeDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x809CF810: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80ADE970) (by use) */
static void ebb_stateIfE970_dtor(GM_CTX) {
    I2_FN(0x809CF810u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 12;
        BL(0x809CF840u, fn_802BE7C0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x809CF84Cu, fn_802BE7C0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809CF85Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809CF880: daEnBounceBall_c::dtor (vtable 0x80ADE650 + 0x48) */
static void ebb_dtor(GM_CTX) {
    I2_FN(0x809CF880u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1756;
            BL(0x809CF8B4u, fn_800E8160);
            R(3) = R(30) + 1504;
            R(4) = -1;
            BL(0x809CF8C0u, hle___dt__9dBg_ctr_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809CF8D0u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x809CF8DCu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x809CF8E8u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809CF8F4u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809CF904u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809CF920: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebb_sinit(GM_CTX) {
    I2_FN(0x809CF920u);
    gptr sp = gm_frame_sp;
    R(7) = 0;
    R(5) = D_80350068;
    NV_R(31, EBB_BSS_2DF8);
    R(6) = EBB_DATA_EA28;
    R(3) = R(31) + 12;
    R(0) = R(3) + 12;
    R(4) = FN_EBB_STATEIFEA28_DTOR;
    NV_R(28, EBB_PROFILE);
    gm_set_u32(R(3) + 12, R(5));
    R(5) = R(31) + 0;
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 4, R(7));
    gm_set_u32(R(3) + 16, R(3));
    gm_set_u32(R(3) + 20, R(7));
    gm_set_u32(R(3) + 24, R(7));
    gm_set_u32(R(31) + 12, R(6));
    BL(0x809CF994u, __register_global_object_809A2E40);
    R(3) = R(31) + 56;
    R(6) = 40;
    R(4) = FN_EBB_CFB30;
    R(5) = FN_EBB_STATEIFEA34_DTOR;
    R(7) = 6;
    BL(0x809CF9B4u, __construct_array_802DC9A0);
    R(5) = R(31) + 40;
    R(4) = FN_EBB_CFBE0;
    R(3) = 0;
    BL(0x809CF9C8u, __register_global_object_809A2E40);
    R(5) = R(28) + 884;
    R(4) = R(28) + 896;
    R(3) = R(28) + 908;
    R(11) = gm_u32(R(28) + 884);
    R(10) = gm_u32(R(5) + 4);
    NV_R(29, R(28) + 920);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 896);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 908);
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
    BL(0x809CFA24u, hle_fn_3_2CEF0);
    NV_R(28, R(3));
    R(4) = R(29);
    R(3) = R(31) + 308;
    BL(0x809CFA34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(31) + 308;
    NV_R(29, gm_u32(sp + 32));
    NV_R(30, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EBB_DATA_E9C0;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_809CFC60;
    R(9) = gm_u32(sp + 28);
    R(5) = R(31) + 296;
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
    gm_set_u32(R(31) + 308, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x809CFAA0u, __register_global_object_809A2E40);
}

/* 0x809CFAC0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80ADEA28) (by use) */
static void ebb_stateIfEA28_dtor(GM_CTX) {
    I2_FN(0x809CFAC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 12;
            BL(0x809CFAF4u, fn_802BE7C0);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809CFB00u, fn_802BE7C0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809CFB10u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809CFB30: not read further (by use): calls fn_800E8340 */
static void ebb_cfb30(GM_CTX) {
    I2_FN(0x809CFB30u);
    R(0) = 0;
    R(4) = EBB_DATA_EA34;
    NV_R(31, R(3));
    gm_set_u32(R(3) + FB_PARAM, R(0));
    gm_set_u32(R(3) + FB_PROF_NAME, R(0));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 12;
    BL(0x809CFB64u, fn_800E8340);
    R(3) = R(31);
}

/* 0x809CFB80: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80ADEA34) (by use) */
static void ebb_stateIfEA34_dtor(GM_CTX) {
    I2_FN(0x809CFB80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x809CFBACu, fn_802BE7C0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809CFBBCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809CFBE0: not read further (by use): calls __destroy_arr */
static void ebb_cfbe0(GM_CTX) {
    R(3) = EBB_BSS_2E30;
    R(5) = 40;
    R(4) = FN_EBB_STATEIFEA34_DTOR;
    R(6) = 6;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x809CFCC0: not read further (by use): no calls */
static void ebb_cfcc0(GM_CTX) {
    R(3) = D_8099A3A4;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void e3_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=en03) */
GM_HLE_INT (fn_3_1BFF0, A(0), EB_SIZE) { eb_build(GM_PASS); }
GM_HLE_INT (fn_3_1C070, A(0), EB_SIZE) { eb_create(GM_PASS); }
GM_HLE_INT (fn_3_1C4E0, A(0), EB_SIZE) { eb_execute(GM_PASS); }
GM_HLE_INT (fn_3_1C630, A(0), EB_SIZE) { eb_draw(GM_PASS); }
GM_HLE_INT (fn_3_1C640, A(0), EB_SIZE) { eb_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_1C6A0, A(0), EB_SIZE) { eb_bf470(GM_PASS); }
GM_HLE_INT (fn_3_1C6B0, A(0), EB_SIZE) { eb_bf480(GM_PASS); }
GM_HLE_VOID(fn_3_1C800, A(0), EB_SIZE) { eb_bf5d0(GM_PASS); }
GM_HLE_INT (fn_3_1CA80, A(0), EB_SIZE) { eb_bf850(GM_PASS); }
GM_HLE_VOID(fn_3_1CAE0, A(0), EB_SIZE) { eb_playSound_f8b0(GM_PASS); }
GM_HLE_VOID(fn_3_1CBF0, A(0), EB_SIZE) { eb_bf9c0(GM_PASS); }
GM_HLE_VOID(fn_3_1CC80, A(0), EB_SIZE) { eb_bfa50(GM_PASS); }
GM_HLE_VOID(fn_3_1CD00, A(0), EB_SIZE) { eb_bfad0(GM_PASS); }
GM_HLE_VOID(fn_3_1CDB0, A(0), EB_SIZE) { eb_bfb80(GM_PASS); }
GM_HLE_VOID(fn_3_1CE40, A(0), EB_SIZE) { eb_bfc10(GM_PASS); }
GM_HLE_INT (fn_3_1CEC0, A(0), EB_SIZE) { eb_bfc90(GM_PASS); }
GM_HLE_VOID(fn_3_1CEF0, A(0), EB_SIZE) { eb_bfcc0(GM_PASS); }
GM_HLE_VOID(fn_3_1D040, A(0), EB_SIZE) { eb_bfe10(GM_PASS); }
GM_HLE_VOID(fn_3_1D240, A(0), EB_SIZE) { eb_c0010(GM_PASS); }
GM_HLE_VOID(fn_3_1D280, A(0), EB_SIZE) { eb_c0050(GM_PASS); }
GM_HLE_VOID(fn_3_1D310, A(0), EB_SIZE) { eb_c00e0(GM_PASS); }
GM_HLE_VOID(fn_3_1D320, A(0), EB_SIZE) { eb_c00f0(GM_PASS); }
GM_HLE_VOID(fn_3_1D400, A(0), EB_SIZE) { eb_c01d0(GM_PASS); }
GM_HLE_VOID(fn_3_1D440, A(0), EB_SIZE) { eb_c0210(GM_PASS); }
GM_HLE_VOID(fn_3_1D510, A(0), EB_SIZE) { eb_initializeState_EggMove(GM_PASS); }
GM_HLE_VOID(fn_3_1D590, A(0), EB_SIZE) { eb_finalizeState_EggMove(GM_PASS); }
GM_HLE_VOID(fn_3_1D5A0, A(0), EB_SIZE) { eb_executeState_EggMove(GM_PASS); }
GM_HLE_INT (fn_3_1D680, A(0), EB_SIZE) { eb_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_1D690, A(0), EB_SIZE) { eb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1D750, A(0), EB_SIZE) { eb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_1D9E0, A(0), EBHA_SIZE) { ebha_build(GM_PASS); }
GM_HLE_INT (fn_3_1DA60, A(0), EBHA_SIZE) { ebha_build_angle(GM_PASS); }
GM_HLE_INT (fn_3_1DAE0, A(0), EBHA_SIZE) { ebha_create(GM_PASS); }
GM_HLE_INT (fn_3_1DEA0, A(0), EBHA_SIZE) { ebha_execute(GM_PASS); }
GM_HLE_INT (fn_3_1DFA0, A(0), EBHA_SIZE) { ebha_draw(GM_PASS); }
GM_HLE_INT (fn_3_1DFB0, A(0), EBHA_SIZE) { ebha_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_1E010, A(0), EBHA_SIZE) { ebha_c0de0(GM_PASS); }
GM_HLE_INT (fn_3_1E080, A(0), EBHA_SIZE) { ebha_c0e50(GM_PASS); }
GM_HLE_INT (fn_3_1E110, A(0), EBHA_SIZE) { ebha_c0ee0(GM_PASS); }
GM_HLE_VOID(fn_3_1E1B0, A(0), EBHA_SIZE) { ebha_c0f80(GM_PASS); }
GM_HLE_VOID(fn_3_1E480, A(0), EBHA_SIZE) { ebha_c1250(GM_PASS); }
GM_HLE_VOID(fn_3_1E6B0, A(0), EBHA_SIZE) { ebha_c1480(GM_PASS); }
GM_HLE_VOID(fn_3_1E6C0, A(0), EBHA_SIZE) { ebha_c1490(GM_PASS); }
GM_HLE_VOID(fn_3_1E6D0, A(0), EBHA_SIZE) { ebha_c14a0(GM_PASS); }
GM_HLE_INT (fn_3_1E6F0, A(0), EBHA_SIZE) { ebha_c14c0(GM_PASS); }
GM_HLE_VOID(fn_3_1E790, A(0), EBHA_SIZE) { ebha_c1560(GM_PASS); }
GM_HLE_VOID(fn_3_1E8A0, A(0), EBHA_SIZE) { ebha_c1670(GM_PASS); }
GM_HLE_VOID(fn_3_1EAD0, A(0), EBHA_SIZE) { ebha_c18a0(GM_PASS); }
GM_HLE_VOID(fn_3_1ECE0, A(0), EBHA_SIZE) { ebha_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_1ECF0, A(0), EBHA_SIZE) { ebha_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_1ED00, A(0), EBHA_SIZE) { ebha_executeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_1ED70, A(0), EBHA_SIZE) { ebha_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1ED80, A(0), EBHA_SIZE) { ebha_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1ED90, A(0), EBHA_SIZE) { ebha_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1EE20, A(0), EBHA_SIZE) { ebha_initializeState_NonMoveWait(GM_PASS); }
GM_HLE_VOID(fn_3_1EE30, A(0), EBHA_SIZE) { ebha_finalizeState_NonMoveWait(GM_PASS); }
GM_HLE_VOID(fn_3_1EE40, A(0), EBHA_SIZE) { ebha_executeState_NonMoveWait(GM_PASS); }
GM_HLE_VOID(fn_3_1EE80, A(0), EBHA_SIZE) { ebha_initializeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_1EE90, A(0), EBHA_SIZE) { ebha_finalizeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_1EEA0, A(0), EBHA_SIZE) { ebha_executeState_HitWait(GM_PASS); }
GM_HLE_INT (fn_3_1EEB0, A(0), EBHA_SIZE) { ebha_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1EF60, A(0), EBHA_SIZE) { ebha_sinit(GM_PASS); }
GM_HLE_INT (fn_3_1F420, A(0), EBC_SIZE) { ebc_build(GM_PASS); }
GM_HLE_INT (fn_3_1F4C0, A(0), EBC_SIZE) { ebc_create(GM_PASS); }
GM_HLE_INT (fn_3_1F670, A(0), EBC_SIZE) { ebc_execute(GM_PASS); }
GM_HLE_INT (fn_3_1F720, A(0), EBC_SIZE) { ebc_draw(GM_PASS); }
GM_HLE_INT (fn_3_1F830, A(0), EBC_SIZE) { ebc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_1F860, A(0), EBC_SIZE) { ebc_createModel_2630(GM_PASS); }
GM_HLE_VOID(fn_3_1F980, A(0), EBC_SIZE) { ebc_effect_2750(GM_PASS); }
GM_HLE_VOID(fn_3_1FB20, A(0), EBC_SIZE) { ebc_c28f0(GM_PASS); }
GM_HLE_VOID(fn_3_1FB80, A(0), EBC_SIZE) { ebc_noop_c2950(GM_PASS); }
GM_HLE_VOID(fn_3_1FB90, A(0), EBC_SIZE) { ebc_c2960(GM_PASS); }
GM_HLE_VOID(fn_3_1FBB0, A(0), EBC_SIZE) { ebc_thunk_c2980(GM_PASS); }
GM_HLE_VOID(fn_3_1FBC0, A(0), EBC_SIZE) { ebc_thunk_c2990(GM_PASS); }
GM_HLE_VOID(fn_3_1FBD0, A(0), EBC_SIZE) { ebc_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1FBE0, A(0), EBC_SIZE) { ebc_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1FBF0, A(0), EBC_SIZE) { ebc_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1FC30, A(0), EBC_SIZE) { ebc_initializeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_1FC40, A(0), EBC_SIZE) { ebc_finalizeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_1FC50, A(0), EBC_SIZE) { ebc_executeState_HitWait(GM_PASS); }
GM_HLE_INT (fn_3_1FC60, A(0), EBC_SIZE) { ebc_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1FD00, A(0), EBC_SIZE) { ebc_sinit(GM_PASS); }
GM_HLE_INT (fn_3_20040, A(0), EBHP_SIZE) { ebhp_build(GM_PASS); }
GM_HLE_INT (fn_3_200C0, A(0), EBHP_SIZE) { ebhp_build_player(GM_PASS); }
GM_HLE_INT (fn_3_20140, A(0), EBHP_SIZE) { ebhp_create(GM_PASS); }
GM_HLE_INT (fn_3_20560, A(0), EBHP_SIZE) { ebhp_execute(GM_PASS); }
GM_HLE_INT (fn_3_20610, A(0), EBHP_SIZE) { ebhp_draw(GM_PASS); }
GM_HLE_INT (fn_3_20620, A(0), EBHP_SIZE) { ebhp_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_20680, A(0), EBHP_SIZE) { ebhp_c3450(GM_PASS); }
GM_HLE_INT (fn_3_206F0, A(0), EBHP_SIZE) { ebhp_c34c0(GM_PASS); }
GM_HLE_INT (fn_3_20720, A(0), EBHP_SIZE) { ebhp_c34f0(GM_PASS); }
GM_HLE_VOID(fn_3_20810, A(0), EBHP_SIZE) { ebhp_c35e0(GM_PASS); }
GM_HLE_VOID(fn_3_20A20, A(0), EBHP_SIZE) { ebhp_c37f0(GM_PASS); }
GM_HLE_VOID(fn_3_20AE0, A(0), EBHP_SIZE) { ebhp_c38b0(GM_PASS); }
GM_HLE_VOID(fn_3_20C70, A(0), EBHP_SIZE) { ebhp_c3a40(GM_PASS); }
GM_HLE_VOID(fn_3_20D40, A(0), EBHP_SIZE) { ebhp_thunk_c3b10(GM_PASS); }
GM_HLE_VOID(fn_3_20D50, A(0), EBHP_SIZE) { ebhp_thunk_c3b20(GM_PASS); }
GM_HLE_VOID(fn_3_20D60, A(0), EBHP_SIZE) { ebhp_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_20D70, A(0), EBHP_SIZE) { ebhp_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_20D80, A(0), EBHP_SIZE) { e3_selftest(GM_PASS); ebhp_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_20DD0, A(0), EBHP_SIZE) { ebhp_initializeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_20DE0, A(0), EBHP_SIZE) { ebhp_finalizeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_20DF0, A(0), EBHP_SIZE) { ebhp_executeState_HitWait(GM_PASS); }
GM_HLE_INT (fn_3_20E00, A(0), EBHP_SIZE) { ebhp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_20EB0, A(0), EBHP_SIZE) { ebhp_sinit(GM_PASS); }
GM_HLE_VOID(fn_3_210D0, A(0), EBHP_SIZE) { ebhp_c3ea0(GM_PASS); }
GM_HLE_INT (fn_3_210F0, A(0), EBHP_SIZE) { ebhp_c3ec0(GM_PASS); }
GM_HLE_INT (fn_3_212B0, A(0), EBS_SIZE) { ebs_build(GM_PASS); }
GM_HLE_INT (fn_3_21380, A(0), EBS_SIZE) { ebs_create(GM_PASS); }
GM_HLE_INT (fn_3_214E0, A(0), EBS_SIZE) { ebs_execute(GM_PASS); }
GM_HLE_INT (fn_3_21550, A(0), EBS_SIZE) { ebs_draw(GM_PASS); }
GM_HLE_INT (fn_3_21580, A(0), EBS_SIZE) { ebs_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_215B0, A(0), EBS_SIZE) { ebs_calcModel_4380(GM_PASS); }
GM_HLE_VOID(fn_3_216C0, A(0), EBS_SIZE) { ebs_createModel_4490(GM_PASS); }
GM_HLE_VOID(fn_3_21870, A(0), EBS_SIZE) { ebs_effect_4640(GM_PASS); }
GM_HLE_VOID(fn_3_21940, A(0), EBS_SIZE) { ebs_c4710(GM_PASS); }
GM_HLE_VOID(fn_3_219B0, A(0), EBS_SIZE) { ebs_effect_4780(GM_PASS); }
GM_HLE_VOID(fn_3_21C30, A(0), EBS_SIZE) { ebs_c4a00(GM_PASS); }
GM_HLE_VOID(fn_3_21C70, A(0), EBS_SIZE) { ebs_c4a40(GM_PASS); }
GM_HLE_VOID(fn_3_21C88, A(0), EBS_SIZE) { ebs_noop_c4a58(GM_PASS); }
GM_HLE_VOID(fn_3_21C90, A(0), EBS_SIZE) { ebs_c4a60(GM_PASS); }
GM_HLE_VOID(fn_3_21CA8, A(0), EBS_SIZE) { ebs_noop_c4a78(GM_PASS); }
GM_HLE_VOID(fn_3_21CB0, A(0), EBS_SIZE) { ebs_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_21CC0, A(0), EBS_SIZE) { ebs_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_21CD0, A(0), EBS_SIZE) { ebs_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_3_21CE0, A(0), EBS_SIZE) { ebs_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_21D90, A(0), EBS_SIZE) { ebs_sinit(GM_PASS); }
GM_HLE_INT (fn_3_22020, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_INT (fn_3_22110, A(0), EN_SIZE) { en_create(GM_PASS); }
GM_HLE_INT (fn_3_22300, A(0), EN_SIZE) { en_execute(GM_PASS); }
GM_HLE_INT (fn_3_223D0, A(0), EN_SIZE) { en_draw(GM_PASS); }
GM_HLE_INT (fn_3_22480, A(0), EN_SIZE) { en_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_224B0, A(0), EN_SIZE) { en_calcModel_5280(GM_PASS); }
GM_HLE_VOID(fn_3_22620, A(0), EN_SIZE) { en_c53f0(GM_PASS); }
GM_HLE_VOID(fn_3_22730, A(0), EN_SIZE) { en_createModel_5500(GM_PASS); }
GM_HLE_INT (fn_3_229F0, A(0), EN_SIZE) { en_c57c0(GM_PASS); }
GM_HLE_VOID(fn_3_22A30, A(0), EN_SIZE) { en_c5800(GM_PASS); }
GM_HLE_VOID(fn_3_22A5C, A(0), EN_SIZE) { en_noop_c582c(GM_PASS); }
GM_HLE_INT (fn_3_22A60, A(0), EN_SIZE) { en_c5830(GM_PASS); }
GM_HLE_VOID(fn_3_22AE0, A(0), EN_SIZE) { en_c58b0(GM_PASS); }
GM_HLE_VOID(fn_3_22CC0, A(0), EN_SIZE) { en_c5a90(GM_PASS); }
GM_HLE_VOID(fn_3_22D70, A(0), EN_SIZE) { en_c5b40(GM_PASS); }
GM_HLE_VOID(fn_3_22D90, A(0), EN_SIZE) { en_c5b60(GM_PASS); }
GM_HLE_VOID(fn_3_22DA0, A(0), EN_SIZE) { en_c5b70(GM_PASS); }
GM_HLE_VOID(fn_3_22DB0, A(0), EN_SIZE) { en_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_22DC0, A(0), EN_SIZE) { en_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_22DD0, A(0), EN_SIZE) { en_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_22DE0, A(0), EN_SIZE) { en_noop_c5bb0(GM_PASS); }
GM_HLE_VOID(fn_3_22DF0, A(0), EN_SIZE) { en_initializeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_22E00, A(0), EN_SIZE) { en_finalizeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_22E10, A(0), EN_SIZE) { en_executeState_HitWait(GM_PASS); }
GM_HLE_INT (fn_3_22E20, A(0), EN_SIZE) { en_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_22ED0, A(0), EN_SIZE) { en_sinit(GM_PASS); }
GM_HLE_INT (fn_3_23210, A(0), ENB_SIZE) { enb_build(GM_PASS); }
GM_HLE_INT (fn_3_23290, A(0), ENB_SIZE) { enb_build_blpswich(GM_PASS); }
GM_HLE_INT (fn_3_23310, A(0), ENB_SIZE) { enb_build_blqswich(GM_PASS); }
GM_HLE_INT (fn_3_23390, A(0), ENB_SIZE) { enb_create(GM_PASS); }
GM_HLE_INT (fn_3_23650, A(0), ENB_SIZE) { enb_execute(GM_PASS); }
GM_HLE_INT (fn_3_23760, A(0), ENB_SIZE) { enb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_237C0, A(0), ENB_SIZE) { enb_playSound_6590(GM_PASS); }
GM_HLE_VOID(fn_3_23900, A(0), ENB_SIZE) { enb_c66d0(GM_PASS); }
GM_HLE_VOID(fn_3_239E0, A(0), ENB_SIZE) { enb_c67b0(GM_PASS); }
GM_HLE_VOID(fn_3_23AC0, A(0), ENB_SIZE) { enb_c6890(GM_PASS); }
GM_HLE_VOID(fn_3_23ADC, A(0), ENB_SIZE) { enb_noop_c68ac(GM_PASS); }
GM_HLE_VOID(fn_3_23AE0, A(0), ENB_SIZE) { enb_c68b0(GM_PASS); }
GM_HLE_VOID(fn_3_23AFC, A(0), ENB_SIZE) { enb_noop_c68cc(GM_PASS); }
GM_HLE_VOID(fn_3_23B00, A(0), ENB_SIZE) { enb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_23B10, A(0), ENB_SIZE) { enb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_23B20, A(0), ENB_SIZE) { enb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_23B30, A(0), ENB_SIZE) { enb_initializeState_EndWait(GM_PASS); }
GM_HLE_VOID(fn_3_23B40, A(0), ENB_SIZE) { enb_finalizeState_EndWait(GM_PASS); }
GM_HLE_VOID(fn_3_23B50, A(0), ENB_SIZE) { enb_executeState_EndWait(GM_PASS); }
GM_HLE_INT (fn_3_23B60, A(0), ENB_SIZE) { enb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_23C10, A(0), ENB_SIZE) { enb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_23F50, A(0), EBHW_SIZE) { ebhw_build(GM_PASS); }
GM_HLE_INT (fn_3_23FD0, A(0), EBHW_SIZE) { ebhw_create(GM_PASS); }
GM_HLE_INT (fn_3_24280, A(0), EBHW_SIZE) { ebhw_execute(GM_PASS); }
GM_HLE_INT (fn_3_24330, A(0), EBHW_SIZE) { ebhw_draw(GM_PASS); }
GM_HLE_INT (fn_3_24340, A(0), EBHW_SIZE) { ebhw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_243A0, A(0), EBHW_SIZE) { ebhw_c7170(GM_PASS); }
GM_HLE_VOID(fn_3_24410, A(0), EBHW_SIZE) { ebhw_c71e0(GM_PASS); }
GM_HLE_VOID(fn_3_24490, A(0), EBHW_SIZE) { ebhw_c7260(GM_PASS); }
GM_HLE_INT (fn_3_24510, A(0), EBHW_SIZE) { ebhw_c72e0(GM_PASS); }
GM_HLE_VOID(fn_3_245B0, A(0), EBHW_SIZE) { ebhw_c7380(GM_PASS); }
GM_HLE_VOID(fn_3_247F0, A(0), EBHW_SIZE) { ebhw_c75c0(GM_PASS); }
GM_HLE_VOID(fn_3_249E0, A(0), EBHW_SIZE) { ebhw_c77b0(GM_PASS); }
GM_HLE_VOID(fn_3_24B20, A(0), EBHW_SIZE) { ebhw_c78f0(GM_PASS); }
GM_HLE_VOID(fn_3_24B30, A(0), EBHW_SIZE) { ebhw_c7900(GM_PASS); }
GM_HLE_VOID(fn_3_24B40, A(0), EBHW_SIZE) { ebhw_c7910(GM_PASS); }
GM_HLE_VOID(fn_3_24B60, A(0), EBHW_SIZE) { ebhw_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_24B70, A(0), EBHW_SIZE) { ebhw_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_24B80, A(0), EBHW_SIZE) { ebhw_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_24B90, A(0), EBHW_SIZE) { ebhw_initializeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_24BA0, A(0), EBHW_SIZE) { ebhw_finalizeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_24BB0, A(0), EBHW_SIZE) { ebhw_executeState_HitWait(GM_PASS); }
GM_HLE_INT (fn_3_24BC0, A(0), EBHW_SIZE) { ebhw_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_24C70, A(0), EBHW_SIZE) { ebhw_sinit(GM_PASS); }
GM_HLE_INT (fn_3_24FB0, A(0), ENBC_SIZE) { enbc_build(GM_PASS); }
GM_HLE_INT (fn_3_250D0, A(0), ENBC_SIZE) { enbc_c7ea0(GM_PASS); }
GM_HLE_INT (fn_3_25150, A(0), ENBC_SIZE) { enbc_create(GM_PASS); }
GM_HLE_INT (fn_3_253E0, A(0), ENBC_SIZE) { enbc_execute(GM_PASS); }
GM_HLE_INT (fn_3_254B0, A(0), ENBC_SIZE) { enbc_draw(GM_PASS); }
GM_HLE_INT (fn_3_255E0, A(0), ENBC_SIZE) { enbc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_25640, A(0), ENBC_SIZE) { enbc_createModel_8410(GM_PASS); }
GM_HLE_VOID(fn_3_256F0, A(0), ENBC_SIZE) { enbc_c84c0(GM_PASS); }
GM_HLE_VOID(fn_3_25790, A(0), ENBC_SIZE) { enbc_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_257A0, A(0), ENBC_SIZE) { enbc_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_257B0, A(0), ENBC_SIZE) { enbc_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_25860, A(0), ENBC_SIZE) { enbc_initializeState_DemoUp(GM_PASS); }
GM_HLE_VOID(fn_3_25920, A(0), ENBC_SIZE) { enbc_finalizeState_DemoUp(GM_PASS); }
GM_HLE_VOID(fn_3_25930, A(0), ENBC_SIZE) { enbc_executeState_DemoUp(GM_PASS); }
GM_HLE_INT (fn_3_259D0, A(0), ENBC_SIZE) { enbc_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_25B00, A(0), ENBC_SIZE) { enbc_sinit(GM_PASS); }
GM_HLE_INT (fn_3_25E40, A(0), EB2_SIZE) { eb2_build(GM_PASS); }
GM_HLE_INT (fn_3_25EA0, A(0), EB2_SIZE) { eb2_create(GM_PASS); }
GM_HLE_INT (fn_3_25F00, A(0), EB2_SIZE) { eb2_execute(GM_PASS); }
GM_HLE_INT (fn_3_25F10, A(0), EB2_SIZE) { eb2_draw(GM_PASS); }
GM_HLE_INT (fn_3_25F20, A(0), EB2_SIZE) { eb2_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_25F30, A(0), EB2_SIZE) { eb2_dtor(GM_PASS); }
GM_HLE_INT (fn_3_25FA0, A(0), EB3_SIZE) { eb3_build(GM_PASS); }
GM_HLE_INT (fn_3_260A0, A(0), EB3_SIZE) { eb3_create(GM_PASS); }
GM_HLE_VOID(fn_3_261B0, A(0), EB3_SIZE) { eb3_c8f80(GM_PASS); }
GM_HLE_VOID(fn_3_262D0, A(0), EB3_SIZE) { eb3_createModel_90a0(GM_PASS); }
GM_HLE_VOID(fn_3_26440, A(0), EB3_SIZE) { eb3_noop_c9210(GM_PASS); }
GM_HLE_INT (fn_3_26450, A(0), EB3_SIZE) { eb3_execute(GM_PASS); }
GM_HLE_INT (fn_3_265D0, A(0), EB3_SIZE) { eb3_preDraw(GM_PASS); }
GM_HLE_INT (fn_3_26650, A(0), EB3_SIZE) { eb3_draw(GM_PASS); }
GM_HLE_VOID(fn_3_26680, A(0), EB3_SIZE) { eb3_c9450(GM_PASS); }
GM_HLE_VOID(fn_3_26870, A(0), EB3_SIZE) { eb3_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_26880, A(0), EB3_SIZE) { eb3_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_26940, A(0), EB3_SIZE) { eb3_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_26950, A(0), EB3_SIZE) { eb3_ActorDrawCullCheck(GM_PASS); }
GM_HLE_VOID(fn_3_269D0, A(0), EB3_SIZE) { eb3_c97a0(GM_PASS); }
GM_HLE_VOID(fn_3_26A40, A(0), EB3_SIZE) { eb3_c9810(GM_PASS); }
GM_HLE_VOID(fn_3_26BB0, A(0), EB3_SIZE) { eb3_setSpinLiftUpActor(GM_PASS); }
GM_HLE_VOID(fn_3_26C30, A(0), EB3_SIZE) { eb3_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_27030, A(0), EB3_SIZE) { eb3_noop_c9e00(GM_PASS); }
GM_HLE_VOID(fn_3_27040, A(0), EB3_SIZE) { eb3_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_27260, A(0), EB3_SIZE) { eb3_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_27480, A(0), EB3_SIZE) { eb3_ca250(GM_PASS); }
GM_HLE_VOID(fn_3_275A0, A(0), EB3_SIZE) { eb3_block_hit_init(GM_PASS); }
GM_HLE_VOID(fn_3_276B0, A(0), EB3_SIZE) { eb3_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_27870, A(0), EB3_SIZE) { eb3_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_279F0, A(0), EB3_SIZE) { eb3_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_27B20, A(0), EB3_SIZE) { eb3_returnState_Ice(GM_PASS); }
GM_HLE_INT (fn_3_27B40, A(0), EB3_SIZE) { eb3_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_27CA0, A(0), EB3_SIZE) { eb3_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_27D60, A(0), EB3_SIZE) { eb3_createIceActor(GM_PASS); }
GM_HLE_INT (fn_3_27F40, A(0), EB3_SIZE) { eb3_EtcDamageCheck(GM_PASS); }
GM_HLE_VOID(fn_3_28080, A(0), EB3_SIZE) { eb3_cae50(GM_PASS); }
GM_HLE_VOID(fn_3_280D0, A(0), EB3_SIZE) { eb3_caea0(GM_PASS); }
GM_HLE_VOID(fn_3_280F0, A(0), EB3_SIZE) { eb3_caec0(GM_PASS); }
GM_HLE_VOID(fn_3_281D0, A(0), EB3_SIZE) { eb3_cafa0(GM_PASS); }
GM_HLE_VOID(fn_3_282D0, A(0), EB3_SIZE) { eb3_cb0a0(GM_PASS); }
GM_HLE_VOID(fn_3_283E0, A(0), EB3_SIZE) { eb3_cb1b0(GM_PASS); }
GM_HLE_VOID(fn_3_284A0, A(0), EB3_SIZE) { eb3_cb270(GM_PASS); }
GM_HLE_VOID(fn_3_284D4, A(0), EB3_SIZE) { eb3_noop_cb2a4(GM_PASS); }
GM_HLE_VOID(fn_3_284E0, A(0), EB3_SIZE) { eb3_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_28660, A(0), EB3_SIZE) { eb3_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_28670, A(0), EB3_SIZE) { eb3_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_28740, A(0), EB3_SIZE) { eb3_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_28760, A(0), EB3_SIZE) { eb3_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_28770, A(0), EB3_SIZE) { eb3_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_28890, A(0), EB3_SIZE) { eb3_initializeState_Sleep(GM_PASS); }
GM_HLE_VOID(fn_3_28930, A(0), EB3_SIZE) { eb3_finalizeState_Sleep(GM_PASS); }
GM_HLE_VOID(fn_3_28940, A(0), EB3_SIZE) { eb3_executeState_Sleep(GM_PASS); }
GM_HLE_VOID(fn_3_28A70, A(0), EB3_SIZE) { eb3_setAnim_b840(GM_PASS); }
GM_HLE_VOID(fn_3_28B80, A(0), EB3_SIZE) { eb3_cb950(GM_PASS); }
GM_HLE_VOID(fn_3_28C40, A(0), EB3_SIZE) { eb3_cba10(GM_PASS); }
GM_HLE_VOID(fn_3_28E30, A(0), EB3_SIZE) { eb3_initializeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_28F20, A(0), EB3_SIZE) { eb3_finalizeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_28F70, A(0), EB3_SIZE) { eb3_executeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_29150, A(0), EB3_SIZE) { eb3_initializeState_Kick(GM_PASS); }
GM_HLE_VOID(fn_3_291E0, A(0), EB3_SIZE) { eb3_finalizeState_Kick(GM_PASS); }
GM_HLE_VOID(fn_3_29220, A(0), EB3_SIZE) { eb3_executeState_Kick(GM_PASS); }
GM_HLE_VOID(fn_3_29410, A(0), EB3_SIZE) { eb3_initializeState_KickBom(GM_PASS); }
GM_HLE_VOID(fn_3_294A0, A(0), EB3_SIZE) { eb3_finalizeState_KickBom(GM_PASS); }
GM_HLE_VOID(fn_3_294E0, A(0), EB3_SIZE) { eb3_executeState_KickBom(GM_PASS); }
GM_HLE_VOID(fn_3_295F0, A(0), EB3_SIZE) { eb3_initializeState_Wakidashi(GM_PASS); }
GM_HLE_VOID(fn_3_29710, A(0), EB3_SIZE) { eb3_finalizeState_Wakidashi(GM_PASS); }
GM_HLE_VOID(fn_3_29740, A(0), EB3_SIZE) { eb3_executeState_Wakidashi(GM_PASS); }
GM_HLE_VOID(fn_3_297B0, A(0), EB3_SIZE) { eb3_initializeState_CannonHop_Upper(GM_PASS); }
GM_HLE_VOID(fn_3_298A0, A(0), EB3_SIZE) { eb3_finalizeState_CannonHop_Upper(GM_PASS); }
GM_HLE_VOID(fn_3_298C0, A(0), EB3_SIZE) { eb3_executeState_CannonHop_Upper(GM_PASS); }
GM_HLE_VOID(fn_3_29A00, A(0), EB3_SIZE) { eb3_initializeState_CannonHop_Under(GM_PASS); }
GM_HLE_VOID(fn_3_29AE0, A(0), EB3_SIZE) { eb3_finalizeState_CannonHop_Under(GM_PASS); }
GM_HLE_VOID(fn_3_29B00, A(0), EB3_SIZE) { eb3_executeState_CannonHop_Under(GM_PASS); }
GM_HLE_VOID(fn_3_29C40, A(0), EB3_SIZE) { eb3_initializeState_AfterIce(GM_PASS); }
GM_HLE_VOID(fn_3_29C90, A(0), EB3_SIZE) { eb3_finalizeState_AfterIce(GM_PASS); }
GM_HLE_VOID(fn_3_29CA0, A(0), EB3_SIZE) { eb3_executeState_AfterIce(GM_PASS); }
GM_HLE_VOID(fn_3_29E10, A(0), EB3_SIZE) { eb3_initializeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_29E90, A(0), EB3_SIZE) { eb3_finalizeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_29EA0, A(0), EB3_SIZE) { eb3_executeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_29F30, A(0), EB3_SIZE) { eb3_initializeState_Explode(GM_PASS); }
GM_HLE_VOID(fn_3_2A050, A(0), EB3_SIZE) { eb3_finalizeState_Explode(GM_PASS); }
GM_HLE_VOID(fn_3_2A060, A(0), EB3_SIZE) { eb3_executeState_Explode(GM_PASS); }
GM_HLE_VOID(fn_3_2A088, A(0), EB3_SIZE) { eb3_noop_cce58(GM_PASS); }
GM_HLE_VOID(fn_3_2A090, A(0), EB3_SIZE) { eb3_initializeState_InIceLump(GM_PASS); }
GM_HLE_VOID(fn_3_2A100, A(0), EB3_SIZE) { eb3_finalizeState_InIceLump(GM_PASS); }
GM_HLE_VOID(fn_3_2A110, A(0), EB3_SIZE) { eb3_executeState_InIceLump(GM_PASS); }
GM_HLE_INT (fn_3_2A120, A(0), EB3_SIZE) { eb3_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_VOID(fn_3_2A170, A(0), EB3_SIZE) { eb3_boyonBegin(GM_PASS); }
GM_HLE_VOID(fn_3_2A180, A(0), EB3_SIZE) { eb3_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_2A190, A(0), EB3_SIZE) { eb3_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_2A260, A(0), EB3_SIZE) { eb3_sinit(GM_PASS); }
GM_HLE_INT (fn_3_2ADE0, A(0), EB3_SIZE) { eb3_cdbb0(GM_PASS); }
GM_HLE_INT (fn_3_2ADF0, A(0), EB3_SIZE) { eb3_cdbc0(GM_PASS); }
GM_HLE_INT (fn_3_2B0E0, A(0), EB4_SIZE) { eb4_build(GM_PASS); }
GM_HLE_INT (fn_3_2B200, A(0), EB4_SIZE) { eb4_cdfd0(GM_PASS); }
GM_HLE_VOID(fn_3_2B2A0, A(0), EB4_SIZE) { eb4_noop_ce070(GM_PASS); }
GM_HLE_VOID(fn_3_2B2B0, A(0), EB4_SIZE) { eb4_noop_ce080(GM_PASS); }
GM_HLE_VOID(fn_3_2B2C0, A(0), EB4_SIZE) { eb4_ce090(GM_PASS); }
GM_HLE_VOID(fn_3_2B2F0, A(0), EB4_SIZE) { eb4_ce0c0(GM_PASS); }
GM_HLE_VOID(fn_3_2B320, A(0), EB4_SIZE) { eb4_ce0f0(GM_PASS); }
GM_HLE_VOID(fn_3_2B370, A(0), EB4_SIZE) { eb4_ce140(GM_PASS); }
GM_HLE_VOID(fn_3_2B3A0, A(0), EB4_SIZE) { eb4_ce170(GM_PASS); }
GM_HLE_VOID(fn_3_2B3D0, A(0), EB4_SIZE) { eb4_ce1a0(GM_PASS); }
GM_HLE_INT (fn_3_2B480, A(0), EB4_SIZE) { eb4_ce250(GM_PASS); }
GM_HLE_VOID(fn_3_2B4F0, A(0), EB4_SIZE) { eb4_setEatTongue(GM_PASS); }
GM_HLE_INT (fn_3_2B540, A(0), EB4_SIZE) { eb4_ce310(GM_PASS); }
GM_HLE_VOID(fn_3_2B590, A(0), EB4_SIZE) { eb4_ce360(GM_PASS); }
GM_HLE_VOID(fn_3_2B5E0, A(0), EB4_SIZE) { eb4_returnState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_2B640, A(0), EB4_SIZE) { eb4_ce410(GM_PASS); }
GM_HLE_VOID(fn_3_2B690, A(0), EB4_SIZE) { eb4_ce460(GM_PASS); }
GM_HLE_VOID(fn_3_2B700, A(0), EB4_SIZE) { eb4_ce4d0(GM_PASS); }
GM_HLE_VOID(fn_3_2B740, A(0), EB4_SIZE) { eb4_noop_ce510(GM_PASS); }
GM_HLE_VOID(fn_3_2B750, A(0), EB4_SIZE) { eb4_noop_ce520(GM_PASS); }
GM_HLE_VOID(fn_3_2B760, A(0), EB4_SIZE) { eb4_ce530(GM_PASS); }
GM_HLE_VOID(fn_3_2B770, A(0), EB4_SIZE) { eb4_ce540(GM_PASS); }
GM_HLE_INT (fn_3_2B790, A(0), EB4_SIZE) { eb4_ce560(GM_PASS); }
GM_HLE_INT (fn_3_2B7A0, A(0), EB4_SIZE) { eb4_ce570(GM_PASS); }
GM_HLE_VOID(fn_3_2B7B0, A(0), EB4_SIZE) { eb4_ce580(GM_PASS); }
GM_HLE_VOID(fn_3_2B810, A(0), EB4_SIZE) { eb4_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_2B850, A(0), EB4_SIZE) { eb4_ce620(GM_PASS); }
GM_HLE_INT (fn_3_2B860, A(0), EB4_SIZE) { eb4_ce630(GM_PASS); }
GM_HLE_INT (fn_3_2B870, A(0), EB4_SIZE) { eb4_dtor(GM_PASS); }
GM_HLE_INT (fn_3_2B940, A(0), EBB_SIZE) { ebb_build(GM_PASS); }
GM_HLE_VOID(fn_3_2B9F0, A(0), EBB_SIZE) { ebb_ce7c0(GM_PASS); }
GM_HLE_VOID(fn_3_2BAD0, A(0), EBB_SIZE) { ebb_ce8a0(GM_PASS); }
GM_HLE_VOID(fn_3_2BB60, A(0), EBB_SIZE) { ebb_ce930(GM_PASS); }
GM_HLE_VOID(fn_3_2BD30, A(0), EBB_SIZE) { ebb_execute(GM_PASS); }
GM_HLE_VOID(fn_3_2BD50, A(0), EBB_SIZE) { ebb_create(GM_PASS); }
GM_HLE_VOID(fn_3_2BED0, A(0), EBB_SIZE) { ebb_createModel_eca0(GM_PASS); }
GM_HLE_VOID(fn_3_2BF80, A(0), EBB_SIZE) { ebb_ced50(GM_PASS); }
GM_HLE_VOID(fn_3_2C000, A(0), EBB_SIZE) { ebb_cedd0(GM_PASS); }
GM_HLE_VOID(fn_3_2C010, A(0), EBB_SIZE) { ebb_playSound_ede0(GM_PASS); }
GM_HLE_VOID(fn_3_2C060, A(0), EBB_SIZE) { ebb_playSound_ee30(GM_PASS); }
GM_HLE_VOID(fn_3_2C0B0, A(0), EBB_SIZE) { ebb_playSound_ee80(GM_PASS); }
GM_HLE_VOID(fn_3_2C100, A(0), EBB_SIZE) { ebb_ceed0(GM_PASS); }
GM_HLE_VOID(fn_3_2C120, A(0), EBB_SIZE) { ebb_ceef0(GM_PASS); }
GM_HLE_VOID(fn_3_2C130, A(0), EBB_SIZE) { ebb_cef00(GM_PASS); }
GM_HLE_VOID(fn_3_2C150, A(0), EBB_SIZE) { ebb_cef20(GM_PASS); }
GM_HLE_VOID(fn_3_2C160, A(0), EBB_SIZE) { ebb_cef30(GM_PASS); }
GM_HLE_VOID(fn_3_2C170, A(0), EBB_SIZE) { ebb_cef40(GM_PASS); }
GM_HLE_VOID(fn_3_2C180, A(0), EBB_SIZE) { ebb_cef50(GM_PASS); }
GM_HLE_VOID(fn_3_2C190, A(0), EBB_SIZE) { ebb_cef60(GM_PASS); }
GM_HLE_VOID(fn_3_2C1A0, A(0), EBB_SIZE) { ebb_cef70(GM_PASS); }
GM_HLE_INT (fn_3_2C1B0, A(0), EBB_SIZE) { ebb_cef80(GM_PASS); }
GM_HLE_VOID(fn_3_2C200, A(0), EBB_SIZE) { ebb_cefd0(GM_PASS); }
GM_HLE_VOID(fn_3_2C210, A(0), EBB_SIZE) { ebb_cefe0(GM_PASS); }
GM_HLE_VOID(fn_3_2C300, A(0), EBB_SIZE) { ebb_thunk_cf0d0(GM_PASS); }
GM_HLE_VOID(fn_3_2C310, A(0), EBB_SIZE) { ebb_cf0e0(GM_PASS); }
GM_HLE_INT (fn_3_2C860, A(0), EBB_SIZE) { ebb_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT (fn_3_2C890, A(0), EBB_SIZE) { ebb_hitCallback_Screw(GM_PASS); }
GM_HLE_INT (fn_3_2C8C0, A(0), EBB_SIZE) { ebb_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_2C8F0, A(0), EBB_SIZE) { ebb_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_2C920, A(0), EBB_SIZE) { ebb_hitCallback_Rolling(GM_PASS); }
GM_HLE_INT (fn_3_2C950, A(0), EBB_SIZE) { ebb_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_2C980, A(0), EBB_SIZE) { ebb_hitCallback_Large(GM_PASS); }
GM_HLE_INT (fn_3_2C9B0, A(0), EBB_SIZE) { ebb_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_2C9E0, A(0), EBB_SIZE) { ebb_hitCallback_Star(GM_PASS); }
GM_HLE_VOID(fn_3_2CA10, A(0), EBB_SIZE) { ebb_FumiScoreSet(GM_PASS); }
GM_HLE_VOID(fn_3_2CA20, A(0), EBB_SIZE) { ebb_cf7f0(GM_PASS); }
GM_HLE_INT (fn_3_2CA30, A(0), EBB_SIZE) { ebb_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_2CA40, A(0), EBB_SIZE) { ebb_stateIfE970_dtor(GM_PASS); }
GM_HLE_INT (fn_3_2CAB0, A(0), EBB_SIZE) { ebb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_2CB50, A(0), EBB_SIZE) { ebb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_2CCF0, A(0), EBB_SIZE) { ebb_stateIfEA28_dtor(GM_PASS); }
GM_HLE_INT (fn_3_2CD60, A(0), EBB_SIZE) { ebb_cfb30(GM_PASS); }
GM_HLE_INT (fn_3_2CDB0, A(0), EBB_SIZE) { ebb_stateIfEA34_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_2CE10, A(0), EBB_SIZE) { ebb_cfbe0(GM_PASS); }
GM_HLE_INT (fn_3_2CEF0, A(0), EBB_SIZE) { ebb_cfcc0(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en03)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_en-03.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define E3_SCRATCH          0x80380000u
#define E3_SCRATCH_LEN      0x2000
#define E3_S_PTR            (E3_SCRATCH + 0x1FF0)
#define E3_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E3_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E3_LOWMEM_LEN       0x20000
static const gm_test_t e3_tests[] = {
    GM_TEST(fn_3_1C630, 0, ""), GM_TEST(fn_3_1C6A0, 0, "i"), GM_TEST(fn_3_1CEC0, 0, ""), GM_TEST(fn_3_1D310, 0, ""),
    GM_TEST(fn_3_1D590, 0, ""), GM_TEST(fn_3_1D680, 0, ""), GM_TEST(fn_3_1DFA0, 0, ""), GM_TEST(fn_3_1ECE0, 0, ""),
    GM_TEST(fn_3_1ECF0, 0, ""), GM_TEST(fn_3_1ED70, 0, ""), GM_TEST(fn_3_1ED80, 0, ""), GM_TEST(fn_3_1EE20, 0, ""),
    GM_TEST(fn_3_1EE30, 0, ""), GM_TEST(fn_3_1EE80, 0, ""), GM_TEST(fn_3_1EE90, 0, ""), GM_TEST(fn_3_1FB80, 0, ""),
    GM_TEST(fn_3_1FBD0, 0, ""), GM_TEST(fn_3_1FBE0, 0, ""), GM_TEST(fn_3_1FC30, 0, ""), GM_TEST(fn_3_1FC40, 0, ""),
    GM_TEST(fn_3_1FC50, 0, ""), GM_TEST(fn_3_20610, 0, ""), GM_TEST(fn_3_20D60, 0, ""), GM_TEST(fn_3_20D70, 0, ""),
    GM_TEST(fn_3_20DD0, 0, ""), GM_TEST(fn_3_20DE0, 0, ""), GM_TEST(fn_3_21C88, 0, ""), GM_TEST(fn_3_21CA8, 0, ""),
    GM_TEST(fn_3_21CB0, 0, ""), GM_TEST(fn_3_21CC0, 0, ""), GM_TEST(fn_3_22A5C, 0, ""), GM_TEST(fn_3_22DB0, 0, ""),
    GM_TEST(fn_3_22DC0, 0, ""), GM_TEST(fn_3_22DE0, 0, ""), GM_TEST(fn_3_22DF0, 0, ""), GM_TEST(fn_3_22E00, 0, ""),
    GM_TEST(fn_3_22E10, 0, ""), GM_TEST(fn_3_23ADC, 0, ""), GM_TEST(fn_3_23AFC, 0, ""), GM_TEST(fn_3_23B00, 0, ""),
    GM_TEST(fn_3_23B10, 0, ""), GM_TEST(fn_3_23B30, 0, ""), GM_TEST(fn_3_23B40, 0, ""), GM_TEST(fn_3_23B50, 0, ""),
    GM_TEST(fn_3_24330, 0, ""), GM_TEST(fn_3_24B60, 0, ""), GM_TEST(fn_3_24B70, 0, ""), GM_TEST(fn_3_24B90, 0, ""),
    GM_TEST(fn_3_24BA0, 0, ""), GM_TEST(fn_3_25790, 0, ""), GM_TEST(fn_3_257A0, 0, ""), GM_TEST(fn_3_25920, 0, ""),
    GM_TEST(fn_3_25F00, 0, ""), GM_TEST(fn_3_25F10, 0, ""), GM_TEST(fn_3_25F20, 0, ""), GM_TEST(fn_3_26440, 0, ""),
    GM_TEST(fn_3_26870, 0, ""), GM_TEST(fn_3_27030, 0, ""), GM_TEST(fn_3_284D4, 0, ""), GM_TEST(fn_3_28660, 0, ""),
    GM_TEST(fn_3_28740, 0, "i"), GM_TEST(fn_3_28760, 0, ""), GM_TEST(fn_3_28930, 0, ""), GM_TEST(fn_3_29710, 0, "ii"),
    GM_TEST(fn_3_29C90, 0, ""), GM_TEST(fn_3_2A050, 0, ""), GM_TEST(fn_3_2A088, 0, ""), GM_TEST(fn_3_2A100, 0, ""),
    GM_TEST(fn_3_2A110, 0, ""), GM_TEST(fn_3_2A170, 0, ""), GM_TEST(fn_3_2ADE0, 0, ""), GM_TEST(fn_3_2ADF0, 0, ""),
    GM_TEST(fn_3_2B200, 0, "ii"), GM_TEST(fn_3_2B2A0, 0, ""), GM_TEST(fn_3_2B2B0, 0, ""), GM_TEST(fn_3_2B2C0, 0, "ii"),
    GM_TEST(fn_3_2B2F0, 0, "ii"), GM_TEST(fn_3_2B700, 0, "Pi"), GM_TEST(fn_3_2B740, 0, ""), GM_TEST(fn_3_2B750, 0, ""),
    GM_TEST(fn_3_2B760, 0, ""), GM_TEST(fn_3_2B790, 0, ""), GM_TEST(fn_3_2B7A0, 0, ""), GM_TEST(fn_3_2B850, 0, "i"),
    GM_TEST(fn_3_2B860, 0, ""), GM_TEST(fn_3_2C000, 0, ""), GM_TEST(fn_3_2C120, 0, "i"), GM_TEST(fn_3_2C130, 0, "P"),
    GM_TEST(fn_3_2C150, 0, ""), GM_TEST(fn_3_2C160, 0, ""), GM_TEST(fn_3_2C170, 0, ""), GM_TEST(fn_3_2C180, 0, ""),
    GM_TEST(fn_3_2C190, 0, ""), GM_TEST(fn_3_2C1A0, 0, ""), GM_TEST(fn_3_2C200, 0, ""), GM_TEST(fn_3_2CA10, 0, ""),
    GM_TEST(fn_3_2CA20, 0, ""), GM_TEST(fn_3_2CA30, 0, ""), GM_TEST(fn_3_2CEF0, 0, ""),
};
static void e3_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E3_SCRATCH_LEN; a += 4)
        gm_set_u32(E3_SCRATCH + a, gm_rand() % 2 ? E3_SCRATCH + (gm_rand() % E3_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e3_arg(char k) {
    if (k == 'P') return E3_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void e3_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en03")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E3_SCRATCH, E3_SCRATCH_LEN, E3_LOWMEM, E3_LOWMEM_LEN };
    const gm_selftest_t t = { "en03", e3_tests, (int)(sizeof e3_tests / sizeof *e3_tests), 300, r, 2, e3_randomize, e3_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
